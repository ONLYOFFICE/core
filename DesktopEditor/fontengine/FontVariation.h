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
#ifndef _BUILD_FONT_VARIATION_H_
#define _BUILD_FONT_VARIATION_H_

#include <string>

#include <ft2build.h>
#include FT_FREETYPE_H
#include FT_MULTIPLE_MASTERS_H
#include FT_TRUETYPE_TABLES_H
#include FT_TRUETYPE_TAGS_H

// Helpers for TrueType/OpenType variable fonts.
//
// A variable font file contains a single face whose design can be moved along
// axes such as weight ('wght'), width ('wdth') or italic ('ital'). The font
// usually also defines named instances (Thin, Regular, Bold, ...). FreeType
// opens a named instance when bits 16-30 of the face index hold the instance
// number (starting at 1); the glyph outlines and metrics it returns are then
// those of the instance.
//
// FreeType reports the same style flags (taken from the OS/2 table of the
// default instance) for every named instance, so they cannot be used to know
// whether an instance is bold or italic: the axis coordinates are used instead.
namespace NSFontVariation
{
	struct CNamedInstanceStyle
	{
		bool  IsDefault; // coordinates equal to the default instance of the font
		int   Weight;    // 'wght' axis value, or -1 when the font has no such axis
		bool  Italic;    // 'ital' axis set, or 'slnt' axis not zero
	};

	// True when the face has TrueType outlines ('glyf' table).
	inline bool HasTrueTypeOutlines(FT_Face pFace)
	{
		FT_ULong ulLength = 0;
		return pFace && FT_IS_SFNT(pFace) && (0 == FT_Load_Sfnt_Table(pFace, TTAG_glyf, 0, NULL, &ulLength)) && (0 != ulLength);
	}

	// Number of named instances of the face that can be used (0 for a non-variable face).
	// Only variable fonts with TrueType outlines are supported: the PDF writer
	// cannot yet build static instances of CFF2 fonts, and would embed the
	// default outlines with the metrics of another instance.
	inline int GetNamedInstancesCount(FT_Face pFace)
	{
		if (!pFace || !FT_HAS_MULTIPLE_MASTERS(pFace) || !HasTrueTypeOutlines(pFace))
			return 0;
		return (int)((pFace->style_flags >> 16) & 0x7FFF);
	}

	// Face index that opens the named instance <nInstance> (1-based) of face <nFaceIndex>.
	inline long GetNamedInstanceFaceIndex(long nFaceIndex, int nInstance)
	{
		return (nFaceIndex & 0xFFFF) | ((long)nInstance << 16);
	}

	// Reads the style of the named instance currently opened in <pFace>.
	// Returns false when <pFace> is not a named instance of a variable font.
	inline bool GetNamedInstanceStyle(FT_Face pFace, CNamedInstanceStyle& oStyle)
	{
		oStyle.IsDefault = true;
		oStyle.Weight    = -1;
		oStyle.Italic    = false;

		if (!pFace || !FT_IS_NAMED_INSTANCE(pFace))
			return false;

		FT_MM_Var* pMM = NULL;
		if (0 != FT_Get_MM_Var(pFace, &pMM) || !pMM)
			return false;

		FT_UInt unAxes = pMM->num_axis;
		FT_Fixed* pCoords = new FT_Fixed[unAxes > 0 ? unAxes : 1];
		bool bResult = (0 == FT_Get_Var_Design_Coordinates(pFace, unAxes, pCoords));

		if (bResult)
		{
			for (FT_UInt i = 0; i < unAxes; ++i)
			{
				const FT_Var_Axis& oAxis = pMM->axis[i];
				if (pCoords[i] != oAxis.def)
					oStyle.IsDefault = false;

				if (oAxis.tag == FT_MAKE_TAG('w', 'g', 'h', 't'))
					oStyle.Weight = (int)((pCoords[i] + 0x8000) >> 16);
				else if (oAxis.tag == FT_MAKE_TAG('i', 't', 'a', 'l') && pCoords[i] >= 0x8000)
					oStyle.Italic = true;
				else if (oAxis.tag == FT_MAKE_TAG('s', 'l', 'n', 't') && pCoords[i] != 0)
					oStyle.Italic = true;
			}
		}

		delete [] pCoords;
		FT_Done_MM_Var(pFace->glyph->library, pMM);
		return bResult;
	}

	// Bold/italic detection that also works for named instances. Returns false
	// when <pFace> is not a named instance: the caller then keeps its usual logic.
	// An instance is bold from weight 700 on, as static fonts are (Bold has
	// usWeightClass 700, ExtraBold and Black are seen as bold by their weight).
	inline bool GetNamedInstanceBoldItalic(FT_Face pFace, bool& bBold, bool& bItalic)
	{
		CNamedInstanceStyle oStyle;
		if (!GetNamedInstanceStyle(pFace, oStyle))
			return false;

		bBold   = (oStyle.Weight >= 700);
		bItalic = oStyle.Italic || (0 != (pFace->style_flags & FT_STYLE_FLAG_ITALIC));
		return true;
	}

	// Style part of a PostScript-like font name for a named instance, e.g.
	// "SemiBold Italic" -> "SemiBoldItalic". Empty when <pFace> is not a named instance.
	inline std::string GetNamedInstanceStyleSuffix(FT_Face pFace)
	{
		std::string sSuffix;
		if (!pFace || !FT_IS_NAMED_INSTANCE(pFace) || !pFace->style_name)
			return sSuffix;

		for (const char* pChar = pFace->style_name; *pChar; ++pChar)
		{
			if (' ' != *pChar)
				sSuffix += *pChar;
		}
		return sSuffix;
	}
}

#endif // _BUILD_FONT_VARIATION_H_
