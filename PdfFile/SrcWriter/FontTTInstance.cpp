/*
 * Copyright (C) Ascensio System SIA, 2009-2026
 *
 * This program is a free software product. You can redistribute it and/or
 * modify it under the terms of the GNU Affero General Public License (AGPL)
 * version 3 as published by the Free Software Foundation, together with the
 * additional terms provided in the LICENSE file.
 *
 * This program is distributed WITHOUT ANY WARRANTY; without even the implied
 * warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. For
 * details, see the GNU AGPL at: https://www.gnu.org/licenses/agpl-3.0.html
 *
 * You can contact Ascensio System SIA by email at info@onlyoffice.com
 * or by postal mail at 20A-6 Ernesta Birznieka-Upisha Street, Riga,
 * LV-1050, Latvia, European Union.
 *
 * The interactive user interfaces in modified versions of the Program
 * are required to display Appropriate Legal Notices in accordance with
 * Section 5 of the GNU AGPL version 3.
 *
 * No trademark rights are granted under this License.
 *
 * All non-code elements of the Product, including illustrations,
 * icon sets, and technical writing content, are licensed under the
 * Creative Commons Attribution-ShareAlike 4.0 International License:
 * https://creativecommons.org/licenses/by-sa/4.0/legalcode
 *
 * This license applies only to such non-code elements and does not
 * modify or replace the licensing terms applicable to the Program's
 * source code, which remains licensed under the GNU Affero General
 * Public License v3.
 *
 * SPDX-License-Identifier: AGPL-3.0-only
 */
#include "FontTTInstance.h"

#include <ft2build.h>
#include FT_FREETYPE_H
#include FT_OUTLINE_H
#include FT_MULTIPLE_MASTERS_H

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <vector>

#include "../../DesktopEditor/fontengine/FontVariation.h"

namespace PdfWriter
{
	namespace
	{
		typedef std::vector<unsigned char> CBytes;

		unsigned int MakeTag(char a, char b, char c, char d)
		{
			return ((unsigned int)(unsigned char)a << 24) | ((unsigned int)(unsigned char)b << 16) | ((unsigned int)(unsigned char)c << 8) | (unsigned int)(unsigned char)d;
		}

		unsigned int ReadU16(const unsigned char* p) { return ((unsigned int)p[0] << 8) | p[1]; }
		unsigned int ReadU32(const unsigned char* p) { return ((unsigned int)p[0] << 24) | ((unsigned int)p[1] << 16) | ((unsigned int)p[2] << 8) | p[3]; }

		void WriteU16(unsigned char* p, unsigned int v) { p[0] = (unsigned char)(v >> 8); p[1] = (unsigned char)v; }
		void WriteU32(unsigned char* p, unsigned int v) { p[0] = (unsigned char)(v >> 24); p[1] = (unsigned char)(v >> 16); p[2] = (unsigned char)(v >> 8); p[3] = (unsigned char)v; }

		void PushU8(CBytes& b, unsigned int v)  { b.push_back((unsigned char)v); }
		void PushU16(CBytes& b, unsigned int v) { b.push_back((unsigned char)(v >> 8)); b.push_back((unsigned char)v); }
		void PushU32(CBytes& b, unsigned int v) { PushU16(b, v >> 16); PushU16(b, v & 0xFFFF); }

		unsigned int CalcChecksum(const unsigned char* p, size_t nLen)
		{
			unsigned int unSum = 0;
			size_t i = 0;
			for (; i + 4 <= nLen; i += 4)
				unSum += ReadU32(p + i);
			if (i < nLen)
			{
				unsigned char arTail[4] = { 0, 0, 0, 0 };
				memcpy(arTail, p + i, nLen - i);
				unSum += ReadU32(arTail);
			}
			return unSum;
		}

		struct CTable
		{
			unsigned int Tag;
			CBytes       Data;
		};

		struct CSourceTable
		{
			const unsigned char* Data;
			unsigned int         Len;
		};

		// Finds a table in the sfnt directory of the face <unFaceIndex> (low 16 bits) of the font file.
		bool FindTable(const unsigned char* pData, int nLen, unsigned int unFaceIndex, unsigned int unTag, CSourceTable& oTable)
		{
			if (nLen < 12)
				return false;

			unsigned int unOffset = 0;
			if (ReadU32(pData) == MakeTag('t', 't', 'c', 'f'))
			{
				unsigned int unFonts = ReadU32(pData + 8);
				unsigned int unSubFont = unFaceIndex & 0xFFFF;
				if (unSubFont >= unFonts || 12 + 4 * (unSubFont + 1) > (unsigned int)nLen)
					return false;
				unOffset = ReadU32(pData + 12 + 4 * unSubFont);
			}

			if (unOffset + 12 > (unsigned int)nLen)
				return false;

			unsigned int unTables = ReadU16(pData + unOffset + 4);
			for (unsigned int i = 0; i < unTables; ++i)
			{
				unsigned int unRecord = unOffset + 12 + 16 * i;
				if (unRecord + 16 > (unsigned int)nLen)
					return false;
				if (ReadU32(pData + unRecord) != unTag)
					continue;

				unsigned int unTableOffset = ReadU32(pData + unRecord + 8);
				unsigned int unTableLen    = ReadU32(pData + unRecord + 12);
				if (unTableOffset > (unsigned int)nLen || unTableLen > (unsigned int)nLen - unTableOffset)
					return false;

				oTable.Data = pData + unTableOffset;
				oTable.Len  = unTableLen;
				return true;
			}
			return false;
		}

		// Encodes a FreeType outline (font units) as a simple 'glyf' glyph without instructions.
		void EncodeSimpleGlyph(const FT_Outline& oOutline, const FT_BBox& oBox, CBytes& oGlyph)
		{
			oGlyph.clear();
			if (oOutline.n_contours <= 0 || oOutline.n_points <= 0)
				return;

			PushU16(oGlyph, (unsigned int)oOutline.n_contours);
			PushU16(oGlyph, (unsigned int)(short)oBox.xMin);
			PushU16(oGlyph, (unsigned int)(short)oBox.yMin);
			PushU16(oGlyph, (unsigned int)(short)oBox.xMax);
			PushU16(oGlyph, (unsigned int)(short)oBox.yMax);

			for (int i = 0; i < oOutline.n_contours; ++i)
				PushU16(oGlyph, (unsigned int)oOutline.contours[i]);

			PushU16(oGlyph, 0); // instructionLength

			CBytes oFlags, oX, oY;
			long nPrevX = 0, nPrevY = 0;
			for (int i = 0; i < oOutline.n_points; ++i)
			{
				long nX = oOutline.points[i].x;
				long nY = oOutline.points[i].y;
				long nDX = nX - nPrevX;
				long nDY = nY - nPrevY;
				nPrevX = nX;
				nPrevY = nY;

				unsigned char unFlag = (FT_CURVE_TAG(oOutline.tags[i]) == FT_CURVE_TAG_ON) ? 0x01 : 0x00;
				if (0 == i)
					unFlag |= 0x40; // OVERLAP_SIMPLE: outlines of variable fonts usually overlap

				if (0 == nDX)
					unFlag |= 0x10; // same x
				else if (nDX >= -255 && nDX <= 255)
				{
					unFlag |= 0x02; // short x
					if (nDX > 0)
						unFlag |= 0x10; // positive
					PushU8(oX, (unsigned int)(nDX > 0 ? nDX : -nDX));
				}
				else
					PushU16(oX, (unsigned int)(short)nDX);

				if (0 == nDY)
					unFlag |= 0x20; // same y
				else if (nDY >= -255 && nDY <= 255)
				{
					unFlag |= 0x04; // short y
					if (nDY > 0)
						unFlag |= 0x20; // positive
					PushU8(oY, (unsigned int)(nDY > 0 ? nDY : -nDY));
				}
				else
					PushU16(oY, (unsigned int)(short)nDY);

				oFlags.push_back(unFlag);
			}

			oGlyph.insert(oGlyph.end(), oFlags.begin(), oFlags.end());
			oGlyph.insert(oGlyph.end(), oX.begin(), oX.end());
			oGlyph.insert(oGlyph.end(), oY.begin(), oY.end());

			while (oGlyph.size() % 4)
				oGlyph.push_back(0);
		}

		bool CopyTable(const unsigned char* pData, int nLen, unsigned int unFaceIndex, unsigned int unTag, std::vector<CTable>& arTables, bool bRequired)
		{
			CSourceTable oSource;
			if (!FindTable(pData, nLen, unFaceIndex, unTag, oSource))
				return !bRequired;

			CTable oTable;
			oTable.Tag = unTag;
			oTable.Data.assign(oSource.Data, oSource.Data + oSource.Len);
			arTables.push_back(oTable);
			return true;
		}

		CTable* GetTable(std::vector<CTable>& arTables, unsigned int unTag)
		{
			for (size_t i = 0; i < arTables.size(); ++i)
			{
				if (arTables[i].Tag == unTag)
					return &arTables[i];
			}
			return NULL;
		}

		bool CreateInstance(FT_Face pFace, const unsigned char* pData, int nLen, unsigned int unFaceIndex, char** ppInstanceData, int* pnInstanceDataLen)
		{
			// Only TrueType outlines ('glyf') are instantiated
			CSourceTable oGlyfSource;
			if (!FindTable(pData, nLen, unFaceIndex, MakeTag('g', 'l', 'y', 'f'), oGlyfSource))
				return false;

			std::vector<CTable> arTables;
			const unsigned int arCopiedTables[] = {
				MakeTag('O', 'S', '/', '2'), MakeTag('c', 'm', 'a', 'p'), MakeTag('h', 'e', 'a', 'd'),
				MakeTag('h', 'h', 'e', 'a'), MakeTag('m', 'a', 'x', 'p'), MakeTag('n', 'a', 'm', 'e'),
				MakeTag('p', 'o', 's', 't')
			};
			for (size_t i = 0; i < sizeof(arCopiedTables) / sizeof(arCopiedTables[0]); ++i)
			{
				bool bRequired = (arCopiedTables[i] == MakeTag('h', 'e', 'a', 'd') || arCopiedTables[i] == MakeTag('h', 'h', 'e', 'a') ||
								  arCopiedTables[i] == MakeTag('m', 'a', 'x', 'p') || arCopiedTables[i] == MakeTag('c', 'm', 'a', 'p'));
				if (!CopyTable(pData, nLen, unFaceIndex, arCopiedTables[i], arTables, bRequired))
					return false;
			}

			CTable* pHead = GetTable(arTables, MakeTag('h', 'e', 'a', 'd'));
			CTable* pHhea = GetTable(arTables, MakeTag('h', 'h', 'e', 'a'));
			CTable* pMaxp = GetTable(arTables, MakeTag('m', 'a', 'x', 'p'));
			if (pHead->Data.size() < 54 || pHhea->Data.size() < 36 || pMaxp->Data.size() < 6)
				return false;

			unsigned int unGlyphs = ReadU16(&pMaxp->Data[4]);
			if (0 == unGlyphs)
				return false;

			CTable oGlyf, oLoca, oHmtx;
			oGlyf.Tag = MakeTag('g', 'l', 'y', 'f');
			oLoca.Tag = MakeTag('l', 'o', 'c', 'a');
			oHmtx.Tag = MakeTag('h', 'm', 't', 'x');

			long nFontXMin = 0x7FFF, nFontYMin = 0x7FFF, nFontXMax = -0x8000, nFontYMax = -0x8000;
			long nAdvanceMax = 0, nMinLsb = 0x7FFF, nMinRsb = 0x7FFF, nMaxExtent = -0x8000;
			int nMaxPoints = 0, nMaxContours = 0;
			bool bHasOutlines = false;

			CBytes oGlyph;
			for (unsigned int unGID = 0; unGID < unGlyphs; ++unGID)
			{
				PushU32(oLoca.Data, (unsigned int)oGlyf.Data.size());

				long nAdvance = 0, nLsb = 0;
				oGlyph.clear();

				// FT_LOAD_NO_SCALE: font units, no hinting; composite glyphs are flattened
				if (0 == FT_Load_Glyph(pFace, unGID, FT_LOAD_NO_SCALE | FT_LOAD_NO_BITMAP | FT_LOAD_IGNORE_TRANSFORM))
				{
					FT_GlyphSlot pSlot = pFace->glyph;
					nAdvance = pSlot->metrics.horiAdvance;

					if (FT_GLYPH_FORMAT_OUTLINE == pSlot->format && pSlot->outline.n_points > 0)
					{
						FT_BBox oBox;
						FT_Outline_Get_CBox(&pSlot->outline, &oBox);
						EncodeSimpleGlyph(pSlot->outline, oBox, oGlyph);

						bHasOutlines = true;
						nFontXMin = std::min(nFontXMin, (long)oBox.xMin);
						nFontYMin = std::min(nFontYMin, (long)oBox.yMin);
						nFontXMax = std::max(nFontXMax, (long)oBox.xMax);
						nFontYMax = std::max(nFontYMax, (long)oBox.yMax);
						nMinLsb    = std::min(nMinLsb, (long)oBox.xMin);
						nMinRsb    = std::min(nMinRsb, nAdvance - (long)oBox.xMax);
						nMaxExtent = std::max(nMaxExtent, (long)oBox.xMax);
						nMaxPoints   = std::max(nMaxPoints, (int)pSlot->outline.n_points);
						nMaxContours = std::max(nMaxContours, (int)pSlot->outline.n_contours);
						nLsb = oBox.xMin;
					}
				}

				PushU16(oHmtx.Data, (unsigned int)std::max(0L, nAdvance));
				PushU16(oHmtx.Data, (unsigned int)(short)nLsb);

				nAdvanceMax = std::max(nAdvanceMax, nAdvance);
				oGlyf.Data.insert(oGlyf.Data.end(), oGlyph.begin(), oGlyph.end());
			}
			PushU32(oLoca.Data, (unsigned int)oGlyf.Data.size());

			if (!bHasOutlines)
				return false;

			// head: long 'loca' offsets, new bounding box
			WriteU32(&pHead->Data[8], 0); // checkSumAdjustment, set at the end
			WriteU16(&pHead->Data[36], (unsigned int)(short)nFontXMin);
			WriteU16(&pHead->Data[38], (unsigned int)(short)nFontYMin);
			WriteU16(&pHead->Data[40], (unsigned int)(short)nFontXMax);
			WriteU16(&pHead->Data[42], (unsigned int)(short)nFontYMax);
			WriteU16(&pHead->Data[50], 1);

			// hhea: one metric per glyph
			WriteU16(&pHhea->Data[10], (unsigned int)nAdvanceMax);
			WriteU16(&pHhea->Data[12], (unsigned int)(short)nMinLsb);
			WriteU16(&pHhea->Data[14], (unsigned int)(short)nMinRsb);
			WriteU16(&pHhea->Data[16], (unsigned int)(short)nMaxExtent);
			WriteU16(&pHhea->Data[34], unGlyphs);

			// maxp: composite glyphs were flattened and instructions removed
			if (pMaxp->Data.size() >= 32 && ReadU32(&pMaxp->Data[0]) == 0x00010000)
			{
				WriteU16(&pMaxp->Data[6], (unsigned int)nMaxPoints);
				WriteU16(&pMaxp->Data[8], (unsigned int)nMaxContours);
				WriteU16(&pMaxp->Data[10], 0); // maxCompositePoints
				WriteU16(&pMaxp->Data[12], 0); // maxCompositeContours
				WriteU16(&pMaxp->Data[26], 0); // maxSizeOfInstructions
				WriteU16(&pMaxp->Data[28], 0); // maxComponentElements
				WriteU16(&pMaxp->Data[30], 0); // maxComponentDepth
			}

			// OS/2: weight and style of the instance
			CTable* pOS2 = GetTable(arTables, MakeTag('O', 'S', '/', '2'));
			NSFontVariation::CNamedInstanceStyle oStyle;
			if (pOS2 && pOS2->Data.size() >= 64 && NSFontVariation::GetNamedInstanceStyle(pFace, oStyle))
			{
				if (oStyle.Weight > 0)
					WriteU16(&pOS2->Data[4], (unsigned int)oStyle.Weight);

				bool bBold = false, bItalic = false;
				NSFontVariation::GetNamedInstanceBoldItalic(pFace, bBold, bItalic);
				unsigned int unSelection = ReadU16(&pOS2->Data[62]) & ~(0x0001u | 0x0020u | 0x0040u);
				if (bItalic)
					unSelection |= 0x0001;
				if (bBold)
					unSelection |= 0x0020;
				if (!bItalic && !bBold)
					unSelection |= 0x0040;
				WriteU16(&pOS2->Data[62], unSelection);
			}

			arTables.push_back(oGlyf);
			arTables.push_back(oLoca);
			arTables.push_back(oHmtx);

			std::sort(arTables.begin(), arTables.end(), [](const CTable& a, const CTable& b) { return a.Tag < b.Tag; });

			// Write the sfnt file
			unsigned int unTables = (unsigned int)arTables.size();
			unsigned int unSearchRange = 1, unEntrySelector = 0;
			while (unSearchRange * 2 <= unTables)
			{
				unSearchRange *= 2;
				++unEntrySelector;
			}
			unSearchRange *= 16;

			CBytes oFile;
			PushU32(oFile, 0x00010000);
			PushU16(oFile, unTables);
			PushU16(oFile, unSearchRange);
			PushU16(oFile, unEntrySelector);
			PushU16(oFile, unTables * 16 - unSearchRange);

			size_t nOffset = 12 + 16 * unTables;
			for (size_t i = 0; i < arTables.size(); ++i)
			{
				const CBytes& oData = arTables[i].Data;
				PushU32(oFile, arTables[i].Tag);
				PushU32(oFile, CalcChecksum(oData.data(), oData.size()));
				PushU32(oFile, (unsigned int)nOffset);
				PushU32(oFile, (unsigned int)oData.size());
				nOffset += (oData.size() + 3) & ~(size_t)3;
			}

			size_t nHeadOffset = 0;
			for (size_t i = 0; i < arTables.size(); ++i)
			{
				if (arTables[i].Tag == MakeTag('h', 'e', 'a', 'd'))
					nHeadOffset = oFile.size();
				oFile.insert(oFile.end(), arTables[i].Data.begin(), arTables[i].Data.end());
				while (oFile.size() % 4)
					oFile.push_back(0);
			}

			WriteU32(&oFile[nHeadOffset + 8], 0xB1B0AFBA - CalcChecksum(oFile.data(), oFile.size()));

			char* pResult = (char*)malloc(oFile.size());
			if (!pResult)
				return false;
			memcpy(pResult, oFile.data(), oFile.size());

			*ppInstanceData    = pResult;
			*pnInstanceDataLen = (int)oFile.size();
			return true;
		}
	}

	bool CreateTrueTypeNamedInstance(const unsigned char* pFontData, int nFontDataLen, unsigned int unFaceIndex, char** ppInstanceData, int* pnInstanceDataLen)
	{
		if (!pFontData || nFontDataLen <= 0 || !ppInstanceData || !pnInstanceDataLen)
			return false;

		// Not a named instance: nothing to do
		if (0 == (unFaceIndex >> 16))
			return false;

		FT_Library pLibrary = NULL;
		if (0 != FT_Init_FreeType(&pLibrary))
			return false;

		bool bResult = false;
		FT_Face pFace = NULL;
		if (0 == FT_New_Memory_Face(pLibrary, pFontData, nFontDataLen, (FT_Long)unFaceIndex, &pFace))
		{
			if (FT_IS_SFNT(pFace) && FT_IS_NAMED_INSTANCE(pFace))
				bResult = CreateInstance(pFace, pFontData, nFontDataLen, unFaceIndex, ppInstanceData, pnInstanceDataLen);
			FT_Done_Face(pFace);
		}

		FT_Done_FreeType(pLibrary);
		return bResult;
	}
}
