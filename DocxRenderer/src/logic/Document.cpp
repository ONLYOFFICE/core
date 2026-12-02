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

#include "Document.h"

#include "../../../DesktopEditor/common/StringExt.h"

#ifndef DISABLE_FULL_DOCUMENT_CREATION
#include "./../resources/resources.h"
#include "./../resources/Constants.h"
#endif

#define CLAMP(x, low, high) (((x) > (high)) ? (high) : (((x) < (low)) ? (low) : (x)))
#define CLAMP_ALPHA(x) CLAMP(x, 0, 255)

namespace NSDocxRenderer
{
	CDocument::CDocument(IRenderer* pRenderer, NSFonts::IApplicationFonts* pFonts) :
	    m_pAppFonts(pFonts),
	    m_oFontManager(pFonts),
	    m_oFontSelector(pFonts),
	    m_oCurrentPage(pFonts, {&m_oImageManager, &m_oFontStyleManager, &m_oParagraphStyleManager, &m_oFontManager, &m_oFontSelector})
	{
		m_oSimpleGraphicsConverter.SetRenderer(pRenderer);
	}
	void CDocument::Clear()
	{
		m_oPageBuilder.Clear();
		NewPage();

		m_arXmlString.clear();
		m_lCurrentCommandType = 0;
		m_oImageManager.Clear();
		m_oFontStyleManager.Clear();
	}

	CDocument::~CDocument()
	{
		Clear();
		RELEASEINTERFACE(m_pBaseFontManager);
	}

	HRESULT CDocument::NewPage()
	{
		m_oCurrentPage.Clear();
		return S_OK;
	}
	HRESULT CDocument::get_Height(double* dHeight)
	{
		*dHeight = m_dHeight;
		return S_OK;
	}
	HRESULT CDocument::put_Height(double dHeight)
	{
		m_dHeight                = dHeight;
		m_oCurrentPage.m_dHeight = dHeight;
		return S_OK;
	}
	HRESULT CDocument::get_Width(double* dWidth)
	{
		*dWidth = m_dWidth;
		return S_OK;
	}
	HRESULT CDocument::put_Width(double dWidth)
	{
		m_dWidth                = dWidth;
		m_oCurrentPage.m_dWidth = dWidth;
		return S_OK;
	}
	HRESULT CDocument::get_DpiX(double* dDpiX)
	{
		*dDpiX = m_dDpiX;
		return S_OK;
	}
	HRESULT CDocument::get_DpiY(double* dDpiY)
	{
		*dDpiY = m_dDpiY;
		return S_OK;
	}
	//-------- Functions for setting text properties --------------------------------------------
	// pen --------------------------------------------------------------------------------------
	HRESULT CDocument::get_PenColor(LONG* lColor)
	{
		*lColor = m_oCurrentPage.m_oPen.Color;
		return S_OK;
	}
	HRESULT CDocument::put_PenColor(LONG lColor)
	{
		m_oCurrentPage.m_oPen.Color = lColor;
		return S_OK;
	}
	HRESULT CDocument::get_PenAlpha(LONG* lAlpha)
	{
		*lAlpha = m_oCurrentPage.m_oPen.Alpha;
		return S_OK;
	}
	HRESULT CDocument::put_PenAlpha(LONG lAlpha)
	{
		m_oCurrentPage.m_oPen.Alpha = CLAMP_ALPHA(lAlpha);
		return S_OK;
	}
	HRESULT CDocument::get_PenSize(double* dSize)
	{
		*dSize = m_oCurrentPage.m_oPen.Size;
		return S_OK;
	}
	HRESULT CDocument::put_PenSize(double dSize)
	{
		m_oCurrentPage.m_oPen.Size = dSize;
		return S_OK;
	}
	HRESULT CDocument::get_PenDashStyle(BYTE* val)
	{
		*val = m_oCurrentPage.m_oPen.DashStyle;
		return S_OK;
	}
	HRESULT CDocument::put_PenDashStyle(BYTE val)
	{
		m_oCurrentPage.m_oPen.DashStyle = val;
		return S_OK;
	}
	HRESULT CDocument::get_PenLineStartCap(BYTE* val)
	{
		*val = m_oCurrentPage.m_oPen.LineStartCap;
		return S_OK;
	}
	HRESULT CDocument::put_PenLineStartCap(BYTE val)
	{
		m_oCurrentPage.m_oPen.LineStartCap = val;
		return S_OK;
	}
	HRESULT CDocument::get_PenLineEndCap(BYTE* val)
	{
		*val = m_oCurrentPage.m_oPen.LineEndCap;
		return S_OK;
	}
	HRESULT CDocument::put_PenLineEndCap(BYTE val)
	{
		m_oCurrentPage.m_oPen.LineEndCap = val;
		return S_OK;
	}
	HRESULT CDocument::get_PenLineJoin(BYTE* val)
	{
		*val = m_oCurrentPage.m_oPen.LineJoin;
		return S_OK;
	}
	HRESULT CDocument::put_PenLineJoin(BYTE val)
	{
		m_oCurrentPage.m_oPen.LineJoin = val;
		return S_OK;
	}
	HRESULT CDocument::get_PenDashOffset(double* val)
	{
		*val = m_oCurrentPage.m_oPen.DashOffset;
		return S_OK;
	}
	HRESULT CDocument::put_PenDashOffset(double val)
	{
		m_oCurrentPage.m_oPen.DashOffset = val;
		return S_OK;
	}
	HRESULT CDocument::get_PenAlign(LONG* val)
	{
		*val = m_oCurrentPage.m_oPen.Align;
		return S_OK;
	}
	HRESULT CDocument::put_PenAlign(LONG val)
	{
		m_oCurrentPage.m_oPen.Align = val;
		return S_OK;
	}
	HRESULT CDocument::get_PenMiterLimit(double* val)
	{
		*val = m_oCurrentPage.m_oPen.MiterLimit;
		return S_OK;
	}
	HRESULT CDocument::put_PenMiterLimit(double val)
	{
		m_oCurrentPage.m_oPen.MiterLimit = val;
		return S_OK;
	}
	HRESULT CDocument::PenDashPattern(double* pPattern, LONG lCount)
	{
		if (nullptr != pPattern)
		{
			m_oCurrentPage.m_oPen.SetDashPattern(pPattern, lCount);
		}

		return S_OK;
	}
	// brush ------------------------------------------------------------------------------------
	HRESULT CDocument::get_BrushType(LONG* lType)
	{
		*lType = m_oCurrentPage.m_oBrush.Type;
		return S_OK;
	}
	HRESULT CDocument::put_BrushType(LONG lType)
	{
		m_oCurrentPage.m_oBrush.Type = lType;
		return S_OK;
	}
	HRESULT CDocument::get_BrushColor1(LONG* lColor)
	{
		*lColor = m_oCurrentPage.m_oBrush.Color1;
		return S_OK;
	}
	HRESULT CDocument::put_BrushColor1(LONG lColor)
	{
		m_oCurrentPage.m_oBrush.Color1 = lColor;
		return S_OK;
	}
	HRESULT CDocument::get_BrushAlpha1(LONG* lAlpha)
	{
		*lAlpha = m_oCurrentPage.m_oBrush.Alpha1;
		return S_OK;
	}
	HRESULT CDocument::put_BrushAlpha1(LONG lAlpha)
	{
		m_oCurrentPage.m_oBrush.Alpha1 = CLAMP_ALPHA(lAlpha);;
		return S_OK;
	}
	HRESULT CDocument::get_BrushColor2(LONG* lColor)
	{
		*lColor = m_oCurrentPage.m_oBrush.Color2;
		return S_OK;
	}
	HRESULT CDocument::put_BrushColor2(LONG lColor)
	{
		m_oCurrentPage.m_oBrush.Color2 = lColor;
		return S_OK;
	}
	HRESULT CDocument::get_BrushAlpha2(LONG* lAlpha)
	{
		*lAlpha = m_oCurrentPage.m_oBrush.Alpha2;
		return S_OK;
	}
	HRESULT CDocument::put_BrushAlpha2(LONG lAlpha)
	{
		m_oCurrentPage.m_oBrush.Alpha2 = CLAMP_ALPHA(lAlpha);;
		return S_OK;
	}
	HRESULT CDocument::get_BrushTexturePath(std::wstring* sPath)
	{
		*sPath = m_oCurrentPage.m_oBrush.TexturePath;
		return S_OK;
	}
	HRESULT CDocument::put_BrushTexturePath(const std::wstring& sPath)
	{
		m_oCurrentPage.m_oBrush.TexturePath = sPath;
		return S_OK;
	}
	HRESULT CDocument::get_BrushTextureMode(LONG* lMode)
	{
		*lMode = m_oCurrentPage.m_oBrush.TextureMode;
		return S_OK;
	}
	HRESULT CDocument::put_BrushTextureMode(LONG lMode)
	{
		m_oCurrentPage.m_oBrush.TextureMode = lMode;
		return S_OK;
	}
	HRESULT CDocument::get_BrushTextureAlpha(LONG* lTxAlpha)
	{
		*lTxAlpha = m_oCurrentPage.m_oBrush.TextureAlpha;
		return S_OK;
	}
	HRESULT CDocument::put_BrushTextureAlpha(LONG lTxAlpha)
	{
		m_oCurrentPage.m_oBrush.TextureAlpha = CLAMP_ALPHA(lTxAlpha);
		return S_OK;
	}
	HRESULT CDocument::get_BrushLinearAngle(double* dAngle)
	{
		*dAngle = m_oCurrentPage.m_oBrush.LinearAngle;
		return S_OK;
	}
	HRESULT CDocument::put_BrushLinearAngle(double dAngle)
	{
		m_oCurrentPage.m_oBrush.LinearAngle = dAngle;
		return S_OK;
	}
	HRESULT CDocument::BrushRect(bool val, double left, double top, double width, double height)
	{
		m_oCurrentPage.m_oBrush.Rectable = val ? 1 : 0;
		m_oCurrentPage.m_oBrush.Rect.X = (float)left;
		m_oCurrentPage.m_oBrush.Rect.Y = (float)top;
		m_oCurrentPage.m_oBrush.Rect.Width  = (float)width;
		m_oCurrentPage.m_oBrush.Rect.Height = (float)height;

		return S_OK;
	}
	HRESULT CDocument::BrushBounds(const double& dLeft, const double& dTop, const double& dWidth, const double& dHeight)
	{
		m_oCurrentPage.m_oBrush.Bounds.left = dLeft;
		m_oCurrentPage.m_oBrush.Bounds.top = dTop;
		m_oCurrentPage.m_oBrush.Bounds.right = dLeft + dWidth;
		m_oCurrentPage.m_oBrush.Bounds.bottom = dTop + dHeight;
		return S_OK;
	}
	HRESULT CDocument::put_BrushGradientColors(LONG* pColors, double* pPositions, LONG lCount)
	{
		m_oCurrentPage.m_oBrush.m_arrSubColors.clear();
		for (LONG i = 0; i < lCount; ++i)
		{
			NSStructures::CBrush::TSubColor color;
			color.color = pColors[i];
			color.position = (long)(pPositions[i] * 65536);
			m_oCurrentPage.m_oBrush.m_arrSubColors.push_back(color);
		}
		m_oCurrentPage.m_bIsGradient = true;
		return S_OK;
	}
	HRESULT CDocument::put_BrushGradInfo(void* pGradInfo)
	{
		m_oCurrentPage.m_oBrush.m_oGradientInfo = *((NSStructures::GradientInfo*)pGradInfo);
		m_oCurrentPage.m_oBrush.m_oGradientInfo.transform(m_oCurrentPage.m_oTransform);
		m_oCurrentPage.m_bIsGradient = true;
		return S_OK;
	}
	// font -------------------------------------------------------------------------------------
	HRESULT CDocument::get_FontName(std::wstring* sName)
	{
		*sName = m_oCurrentPage.m_oFont.Name;
		return S_OK;
	}
	HRESULT CDocument::put_FontName(std::wstring sName)
	{
		m_oCurrentPage.m_oFont.Name = sName;
		m_oCurrentPage.m_bFontSubstitution = false;
		return S_OK;
	}
	HRESULT CDocument::get_FontPath(std::wstring* sPath)
	{
		*sPath = m_oCurrentPage.m_oFont.Path;
		return S_OK;
	}
	HRESULT CDocument::put_FontPath(std::wstring sPath)
	{
		m_oCurrentPage.m_oFont.Path = sPath;
		return S_OK;
	}
	HRESULT CDocument::get_FontSize(double* dSize)
	{
		*dSize = m_oCurrentPage.m_oFont.Size;
		return S_OK;
	}
	HRESULT CDocument::put_FontSize(double dSize)
	{
		m_oCurrentPage.m_oFont.Size = dSize;
		m_oCurrentPage.m_bIsRecalcFontSize = true;
		return S_OK;
	}
	HRESULT CDocument::get_FontStyle(LONG* lStyle)
	{
		*lStyle = m_oCurrentPage.m_oFont.GetStyle();
		return S_OK;
	}
	HRESULT CDocument::put_FontStyle(LONG lStyle)
	{
		m_oCurrentPage.m_oFont.SetStyle(lStyle);
		return S_OK;
	}
	HRESULT CDocument::get_FontStringGID(INT* bGID)
	{
		*bGID = m_oCurrentPage.m_oFont.StringGID;
		return S_OK;
	}
	HRESULT CDocument::put_FontStringGID(INT bGID)
	{
		m_oCurrentPage.m_oFont.StringGID = bGID;
		return S_OK;
	}
	HRESULT CDocument::get_FontCharSpace(double* dSpace)
	{
		*dSpace = m_oCurrentPage.m_oFont.CharSpace;
		return S_OK;
	}
	HRESULT CDocument::put_FontCharSpace(double dSpace)
	{
		m_oCurrentPage.m_oFont.CharSpace = dSpace;
		return S_OK;
	}
	HRESULT CDocument::get_FontFaceIndex(int* lFaceIndex)
	{
		*lFaceIndex = m_oCurrentPage.m_oFont.FaceIndex;
		return S_OK;
	}
	HRESULT CDocument::put_FontFaceIndex(const int& lFaceIndex)
	{
		m_oCurrentPage.m_oFont.FaceIndex = lFaceIndex;
		return S_OK;
	}
	// shadow -----------------------------------------------------------------------------------
	HRESULT CDocument::get_ShadowDistanceX(double* val)
	{
		*val = m_oCurrentPage.m_oShadow.DistanceX;
		return S_OK;
	}
	HRESULT CDocument::put_ShadowDistanceX(double val)
	{
		m_oCurrentPage.m_oShadow.DistanceX = val;
		return S_OK;
	}
	HRESULT CDocument::get_ShadowDistanceY(double* val)
	{
		*val = m_oCurrentPage.m_oShadow.DistanceY;
		return S_OK;
	}
	HRESULT CDocument::put_ShadowDistanceY(double val)
	{
		m_oCurrentPage.m_oShadow.DistanceY = val;
		return S_OK;
	}
	HRESULT CDocument::get_ShadowBlurSize(double* val)
	{
		*val = m_oCurrentPage.m_oShadow.BlurSize;
		return S_OK;
	}
	HRESULT CDocument::put_ShadowBlurSize(double val)
	{
		m_oCurrentPage.m_oShadow.BlurSize = val;
		return S_OK;
	}
	HRESULT CDocument::get_ShadowColor(LONG* val)
	{
		*val = m_oCurrentPage.m_oShadow.Color;
		return S_OK;
	}
	HRESULT CDocument::put_ShadowColor(LONG val)
	{
		m_oCurrentPage.m_oShadow.Color = val;
		return S_OK;
	}
	HRESULT CDocument::get_ShadowAlpha(LONG* val)
	{
		*val = m_oCurrentPage.m_oShadow.Alpha;
		return S_OK;
	}
	HRESULT CDocument::put_ShadowAlpha(LONG val)
	{
		m_oCurrentPage.m_oShadow.Alpha = val;
		return S_OK;
	}
	HRESULT CDocument::get_ShadowVisible(INT* val)
	{
		*val = m_oCurrentPage.m_oShadow.Visible;
		return S_OK;
	}
	HRESULT CDocument::put_ShadowVisible(INT val)
	{
		m_oCurrentPage.m_oShadow.Visible = val;
		return S_OK;
	}
	// edge -------------------------------------------------------------------------------------
	HRESULT CDocument::get_EdgeVisible(LONG* val)
	{
		*val = m_oCurrentPage.m_oEdgeText.Visible;
		return S_OK;
	}
	HRESULT CDocument::put_EdgeVisible(LONG val)
	{
		m_oCurrentPage.m_oEdgeText.Visible = val;
		return S_OK;
	}
	HRESULT CDocument::get_EdgeColor(LONG* val)
	{
		*val = m_oCurrentPage.m_oEdgeText.Color;
		return S_OK;
	}
	HRESULT CDocument::put_EdgeColor(LONG val)
	{
		m_oCurrentPage.m_oEdgeText.Color = val;
		return S_OK;
	}
	HRESULT CDocument::get_EdgeAlpha(LONG* val)
	{
		*val = m_oCurrentPage.m_oEdgeText.Alpha;
		return S_OK;
	}
	HRESULT CDocument::put_EdgeAlpha(LONG val)
	{
		m_oCurrentPage.m_oEdgeText.Alpha = val;
		return S_OK;
	}
	HRESULT CDocument::get_EdgeDist(double* val)
	{
		*val = m_oCurrentPage.m_oEdgeText.Dist;
		return S_OK;
	}
	HRESULT CDocument::put_EdgeDist(double val)
	{
		m_oCurrentPage.m_oEdgeText.Dist = val;
		return S_OK;
	}

	//-------- Functions for text output --------------------------------------------------------
	HRESULT CDocument::CommandDrawTextPrivate(const int* pUnicodes, const int* pGids, int nCount,
	                                          const double& dX, const double& dY, const double& dW,
	                                          const double& dH, const double& dBaseLineOffset)
	{
		double dAngleMatrix = m_oCurrentPage.m_oTransform.z_Rotation();
		if (fabs(dAngleMatrix) > 1 || m_oCurrentPage.m_oTransform.sx() < 0 || m_oCurrentPage.m_oTransform.sy() < 0)
		{
			//note Rotated characters don't receive coordinates.
			_SetFont();
			PathCommandEnd();
			BeginCommand(c_nPathType);
			// code points that continue a ligature glyph have no glyph to draw
			int nGlyphs = nCount;
			if (nullptr != pGids)
				while (nGlyphs > 1 && c_unLIGATURE_CONTINUE_GID == (unsigned int)pGids[nGlyphs - 1])
					--nGlyphs;
			m_oSimpleGraphicsConverter.PathCommandText2(pUnicodes, pGids, nGlyphs, m_pBaseFontManager, dX, dY, dW, dH);
			DrawPath(c_nWindingFillMode);
			EndCommand(c_nPathType);
			PathCommandEnd();
			return S_OK;
		}

		m_oCurrentPage.AddText((unsigned int*)pUnicodes, (unsigned int*)pGids, nCount, dX, dY, dW, dH, 0);
		return S_OK;
	}

	HRESULT CDocument::CommandDrawTextCHAR(const int& lUnicode, const double& dX, const double& dY, const double& dW, const double& dH)
	{
		return CommandDrawTextPrivate(&lUnicode, nullptr, 1, dX, dY, dW, dH);
	}
	HRESULT CDocument::CommandDrawTextExCHAR(const int& lUnicode, const int& lGid, const double& dX, const double& dY, const double& dW, const double& dH)
	{
		return CommandDrawTextPrivate(&lUnicode, &lGid, 1, dX, dY, dW, dH);
	}
	HRESULT CDocument::CommandDrawText(const std::wstring& wsUnicodeText, const double& dX, const double& dY, const double& dW, const double& dH)
	{
		unsigned int nLen = 0;
		unsigned int* pUnicodes = NSStringExt::CConverter::GetUtf32FromUnicode(wsUnicodeText, nLen);
		if (nLen == 0)
			return S_OK;
		CommandDrawTextPrivate((int*)pUnicodes, nullptr, nLen, dX, dY, dW, dH);
		delete [] pUnicodes;
		return S_OK;
	}
	HRESULT CDocument::CommandDrawTextEx(const std::wstring& wsUnicodeText, const unsigned int* pGids, const unsigned int nGidsCount, const double& dX, const double& dY, const double& dW, const double& dH)
	{
		unsigned int nLen = 0;
		unsigned int* pUnicodes = NSStringExt::CConverter::GetUtf32FromUnicode(wsUnicodeText, nLen);
		if (nLen == 0)
			return S_OK;
		if (1 == nGidsCount && nLen > 1)
		{
			// One glyph for several code points: a ligature such as "ti" whose ToUnicode maps to both
			// letters. The first code point carries the glyph, the others are marked as its continuation.
			std::vector<unsigned int> arGids(nLen, c_unLIGATURE_CONTINUE_GID);
			arGids[0] = pGids[0];
			CommandDrawTextPrivate((int*)pUnicodes, (int*)arGids.data(), (int)nLen, dX, dY, dW, dH);
			delete [] pUnicodes;
			return S_OK;
		}
		if (nLen != nGidsCount && 0 != nGidsCount)
		{
			delete [] pUnicodes;
			return S_OK;
		}

		CommandDrawTextPrivate((int*)pUnicodes, (0 == nGidsCount) ? nullptr : (int*)pGids, (int)nLen, dX, dY, dW, dH);
		delete [] pUnicodes;
		return S_OK;
	}
	//-------- Command markers ------------------------------------------------------------------
	HRESULT CDocument::BeginCommand(DWORD lType)
	{
		if (c_nPageType == lType && m_bIsDisablePageCommand)
			return S_OK;

		m_lCurrentCommandType = static_cast<LONG>(lType);
		m_oCurrentPage.BeginCommand(lType);

		return S_OK;
	}
	HRESULT CDocument::EndCommand(DWORD lType)
	{
		if (lType == c_nPageType)
		{
			if (m_bIsDisablePageCommand)
				return S_OK;

			m_lCurrentCommandType = -1;
			m_oCurrentPage.m_lCurrentCommand = m_lCurrentCommandType;

			if (0 == m_oPageBuilder.GetSize())
				m_oPageBuilder.AddSize(100000);
			m_oPageBuilder.ClearNoAttack();

			m_oCurrentPage.Analyze();
			if (m_bIsRecord)
			{
				m_oCurrentPage.Record(m_oPageBuilder, m_lPageNum >= m_lNumberPages - 1);
				m_arXmlString.push_back(NSFile::CUtf8Converter::GetUtf8StringFromUnicode2(m_oPageBuilder.GetBuffer(), (LONG)m_oPageBuilder.GetCurSize()));
			}

			if (m_oPageBuilder.GetCurSize() > 100000000/*100Mb*/)
				m_oPageBuilder.Clear();
		}
		else
			m_oCurrentPage.EndCommand(lType);

		return S_OK;
	}
	//-------- Functions for working with Graphics Path -----------------------------------------
	HRESULT CDocument::PathCommandMoveTo(double fX, double fY)
	{
		if (c_nSimpleGraphicType == m_lCurrentCommandType)
			m_oCurrentPage.PathMoveTo(fX, fY);
		else
			m_oSimpleGraphicsConverter.PathCommandMoveTo(fX, fY);
		return S_OK;
	}
	HRESULT CDocument::PathCommandLineTo(double fX, double fY)
	{
		if (c_nSimpleGraphicType == m_lCurrentCommandType)
			m_oCurrentPage.PathLineTo(fX, fY);
		else
			m_oSimpleGraphicsConverter.PathCommandLineTo(fX, fY);
		return S_OK;
	}
	HRESULT CDocument::PathCommandLinesTo(double* pPoints, LONG lCount)
	{
		m_oSimpleGraphicsConverter.PathCommandLinesTo(pPoints, lCount);
		return S_OK;
	}
	HRESULT CDocument::PathCommandCurveTo(double fX1, double fY1, double fX2, double fY2, double fX3, double fY3)
	{
		if (c_nSimpleGraphicType == m_lCurrentCommandType)
			m_oCurrentPage.PathCurveTo(fX1, fY1, fX2, fY2, fX3, fY3);
		else
			m_oSimpleGraphicsConverter.PathCommandCurveTo(fX1, fY1, fX2, fY2, fX3, fY3);
		return S_OK;
	}
	HRESULT CDocument::PathCommandCurvesTo(double* pPoints, LONG lCount)
	{
		m_oSimpleGraphicsConverter.PathCommandCurvesTo(pPoints, lCount);
		return S_OK;
	}
	HRESULT CDocument::PathCommandArcTo(double fX, double fY, double fWidth, double fHeight, double fStartAngle, double fSweepAngle)
	{
		m_oSimpleGraphicsConverter.PathCommandArcTo(fX, fY, fWidth, fHeight, fStartAngle, fSweepAngle);
		return S_OK;
	}
	HRESULT CDocument::PathCommandClose()
	{
		if (c_nSimpleGraphicType == m_lCurrentCommandType)
			m_oCurrentPage.PathClose();
		else
			m_oSimpleGraphicsConverter.PathCommandClose();
		return S_OK;
	}
	HRESULT CDocument::PathCommandEnd()
	{
		if (c_nSimpleGraphicType == m_lCurrentCommandType)
			m_oCurrentPage.PathEnd();
		else
			m_oSimpleGraphicsConverter.PathCommandEnd();
		return S_OK;
	}
	HRESULT CDocument::DrawPath(long nType)
	{
		std::shared_ptr<CImageInfo> pInfo = nullptr;
		if ((nType > 0xFF) && (c_BrushTypeTexture == m_oCurrentPage.m_oBrush.Type))
		{
			double x = 0, y = 0, w = 0, h = 0;
			if (m_oCurrentPage.IsCurrVectorClockwise())
				h = -1; // to flip image later

			if (m_oCurrentPage.m_oBrush.Image)
				pInfo = m_oImageManager.WriteImage(m_oCurrentPage.m_oBrush.Image, x, y, w, h);
			else
				pInfo = m_oImageManager.WriteImage(m_oCurrentPage.m_oBrush.TexturePath);
		}

		m_oCurrentPage.DrawPath(nType, pInfo);
		return S_OK;
	}
	HRESULT CDocument::PathCommandStart()
	{
		if (c_nSimpleGraphicType == m_lCurrentCommandType)
			m_oCurrentPage.PathStart();
		else
			m_oSimpleGraphicsConverter.PathCommandStart();
		return S_OK;
	}
	HRESULT CDocument::PathCommandGetCurrentPoint(double* fX, double* fY)
	{
		m_oSimpleGraphicsConverter.PathCommandGetCurrentPoint(fX, fY);
		return S_OK;
	}

	HRESULT CDocument::PathCommandTextCHAR(const int& lUnicode, const double& dX, const double& dY, const double& dW, const double& dH)
	{
		_SetFont();
		m_oSimpleGraphicsConverter.PathCommandText2(&lUnicode, nullptr, 1, m_pBaseFontManager, dX, dY, dW, dH);
		return S_OK;
	}
	HRESULT CDocument::PathCommandTextExCHAR(const int& lUnicode, const int& lGid, const double& dX, const double& dY, const double& dW, const double& dH)
	{
		_SetFont();
		m_oSimpleGraphicsConverter.PathCommandText2(&lUnicode, &lGid, 1, m_pBaseFontManager, dX, dY, dW, dH);
		return S_OK;
	}
	HRESULT CDocument::PathCommandText(const std::wstring& wsUnicodeText, const double& dX, const double& dY, const double& dW, const double& dH)
	{
		_SetFont();
		m_oSimpleGraphicsConverter.PathCommandText(wsUnicodeText, m_pBaseFontManager, dX, dY, dW, dH, 0);
		return S_OK;
	}
	HRESULT CDocument::PathCommandTextEx(const std::wstring& wsUnicodeText, const unsigned int* pGids, const unsigned int nGidsCount, const double& dX, const double& dY, const double& dW, const double& dH)
	{
		_SetFont();
		m_oSimpleGraphicsConverter.PathCommandText2(wsUnicodeText, (const int*)pGids, nGidsCount, m_pBaseFontManager, dX, dY, dW, dH);
		return S_OK;
	}

	HRESULT CDocument::GetCommandParams(double* dAngle, double* dLeft, double* dTop, double* dWidth, double* dHeight, DWORD* lFlags)
	{
		return S_OK;
	}
	HRESULT CDocument::SetCommandParams(double dAngle, double dLeft, double dTop, double dWidth, double dHeight, DWORD lFlags)
	{
		ApplyTransform2(dAngle, dLeft, dTop, dWidth, dHeight, lFlags);
		return S_OK;
	}
	//-------- Functions for image output -------------------------------------------------------
	HRESULT CDocument::DrawImage(IGrObject* pImage, double fX, double fY, double fWidth, double fHeight)
	{
		m_oCurrentPage.WriteImage(m_oImageManager.WriteImage((Aggplus::CImage*)pImage, fX, fY, fWidth, fHeight), fX, fY, fWidth, fHeight);
		return S_OK;
	}
	HRESULT CDocument::DrawImageFromFile(const std::wstring& sVal, double fX, double fY, double fWidth, double fHeight)
	{
		m_oCurrentPage.WriteImage(m_oImageManager.WriteImage(sVal), fX, fY, fWidth, fHeight);
		return S_OK;
	}
	//------------------------------------------------------------------------------------------
	HRESULT CDocument::SetTransform(double dA, double dB, double dC, double dD, double dE, double dF)
	{
		ApplyTransform(dA, dB, dC, dD, dE, dF);
		return S_OK;
	}
	HRESULT CDocument::GetTransform(double *pdA, double *pdB, double *pdC, double *pdD, double *pdE, double *pdF)
	{
		return S_OK;
	}
	HRESULT CDocument::ResetTransform(void)
	{
		m_oCurrentPage.m_oTransform.Reset();
		return S_OK;
	}
	HRESULT CDocument::get_ClipMode(LONG* plMode)
	{
		*plMode = m_oCurrentPage.m_lClipMode;
		return S_OK;
	}
	HRESULT CDocument::put_ClipMode(LONG lMode)
	{
		m_oCurrentPage.m_lClipMode = lMode;
		return S_OK;
	}

	void CDocument::ApplyTransform(double d1, double d2, double d3, double d4, double d5, double d6)
	{
		m_oCurrentPage.m_oTransform.SetElements(d1, d2, d3, d4, d5, d6);
	}

	void CDocument::ApplyTransform2(double dAngle, double dLeft, double dTop, double dWidth, double dHeight, DWORD lFlags)
	{
		if ((dWidth <= 1) || (dHeight <= 1))
			lFlags = 0;

		bool bFlipX = (0 != (c_nParamFlipX & lFlags));
		bool bFlipY = (0 != (c_nParamFlipY & lFlags));

		double m11 = bFlipX ? -1.0 : 1.0;
		double m22 = bFlipY ? -1.0 : 1.0;

		Aggplus::CMatrix oMatrix(1, 0, 0, 1, 0, 0);

		if ((0 != dAngle) || (0 != lFlags))
		{
			double dCentreX = (dLeft + dWidth / 2.0);
			double dCentreY = (dTop + dHeight / 2.0);

			oMatrix.Translate(-dCentreX, -dCentreY, Aggplus::MatrixOrderAppend);
			oMatrix.Rotate(dAngle, Aggplus::MatrixOrderAppend);
			oMatrix.Scale(m11, m22, Aggplus::MatrixOrderAppend);
			oMatrix.Translate(dCentreX, dCentreY, Aggplus::MatrixOrderAppend);
		}

		m_oCurrentPage.m_oTransform = oMatrix;
	}

	void CDocument::_SetFont()
	{
		if (nullptr == m_pBaseFontManager)
		{
			m_pBaseFontManager = m_pAppFonts->GenerateFontManager();
			m_pBaseFontManager->CreateOwnerCache(8);
		}

		double dPix = m_oCurrentPage.m_oFont.CharSpace * m_dDpiX / 25.4;
		if (m_oInstalledFont.IsEqual(&m_oCurrentPage.m_oFont))
		{
			if (1 < m_dWidth)
			{
				m_pBaseFontManager->SetCharSpacing(dPix);
			}
			return;
		}

		m_pBaseFontManager->SetStringGID(m_oCurrentPage.m_oFont.StringGID);
		if (1 < m_dWidth)
			m_pBaseFontManager->SetCharSpacing(dPix);

		if (m_oCurrentPage.m_oFont.Path.empty())
			m_pBaseFontManager->LoadFontByName(m_oCurrentPage.m_oFont.Name, (float)m_oCurrentPage.m_oFont.Size, m_oCurrentPage.m_oFont.GetStyle(), m_dDpiX, m_dDpiY);
		else
			m_pBaseFontManager->LoadFontFromFile(m_oCurrentPage.m_oFont.Path, m_oCurrentPage.m_oFont.FaceIndex, (float)m_oCurrentPage.m_oFont.Size, m_dDpiX, m_dDpiY);
		m_oInstalledFont = m_oCurrentPage.m_oFont;
	}

	void CDocument::Init(bool bIsClearStreams)
	{
		Clear();

		// Clear font cache. In theory, we could keep the cache for fonts "by name",
		// but not for fonts from temp folders. The temp folder for Reader (PDF/XPS/DJVU)
		// may be the same. And creating files there using the temp file creation function
		// may return the same path. And the font will be taken from an old file.
		m_oFontSelector.ClearCache();
		m_oFontManager.ClearCache();
		if (m_pAppFonts && bIsClearStreams) m_pAppFonts->GetStreams()->Clear();
	}

#ifndef DISABLE_FULL_DOCUMENT_CREATION
	void CDocument::CreateTemplates()
	{
		CreateTemplate(m_strTempDirectory);
		m_oImageManager.m_strDstMedia = m_strTempDirectory + L"/word/media";
		NSDirectory::CreateDirectory(m_oImageManager.m_strDstMedia);
	}

	void CDocument::Write()
	{
		BuildDocumentXml();
		BuildDocumentXmlRels();
		BuildFontTableXml();
		BuildStylesXml();
	}

	void CDocument::BuildDocumentXml()
	{
		NSFile::CFileBinary oDocumentStream;

		oDocumentStream.CreateFileW(m_strTempDirectory + L"/word/document.xml");
		oDocumentStream.WriteStringUTF8(L"<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\
		                                <w:document xmlns:wpc=\"http://schemas.microsoft.com/office/word/2010/wordprocessingCanvas\" \
		        xmlns:cx=\"http://schemas.microsoft.com/office/drawing/2014/chartex\" \
		        xmlns:cx1=\"http://schemas.microsoft.com/office/drawing/2015/9/8/chartex\" \
		        xmlns:cx2=\"http://schemas.microsoft.com/office/drawing/2015/10/21/chartex\" \
		        xmlns:cx3=\"http://schemas.microsoft.com/office/drawing/2016/5/9/chartex\" \
		        xmlns:cx4=\"http://schemas.microsoft.com/office/drawing/2016/5/10/chartex\" \
		        xmlns:cx5=\"http://schemas.microsoft.com/office/drawing/2016/5/11/chartex\" \
		        xmlns:cx6=\"http://schemas.microsoft.com/office/drawing/2016/5/12/chartex\" \
		        xmlns:cx7=\"http://schemas.microsoft.com/office/drawing/2016/5/13/chartex\" \
		        xmlns:cx8=\"http://schemas.microsoft.com/office/drawing/2016/5/14/chartex\" \
		        xmlns:mc=\"http://schemas.openxmlformats.org/markup-compatibility/2006\" \
		        xmlns:aink=\"http://schemas.microsoft.com/office/drawing/2016/ink\" \
		        xmlns:am3d=\"http://schemas.microsoft.com/office/drawing/2017/model3d\" \
		        xmlns:o=\"urn:schemas-microsoft-com:office:office\" \
		        xmlns:r=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships\" \
		        xmlns:m=\"http://schemas.openxmlformats.org/officeDocument/2006/math\" \
		        xmlns:v=\"urn:schemas-microsoft-com:vml\" \
		        xmlns:a=\"http://schemas.openxmlformats.org/drawingml/2006/main\" \
		        xmlns:pic=\"http://schemas.openxmlformats.org/drawingml/2006/picture\" \
		        xmlns:wp14=\"http://schemas.microsoft.com/office/word/2010/wordprocessingDrawing\" \
		        xmlns:wp=\"http://schemas.openxmlformats.org/drawingml/2006/wordprocessingDrawing\" \
		        xmlns:w10=\"urn:schemas-microsoft-com:office:word\" \
		        xmlns:w=\"http://schemas.openxmlformats.org/wordprocessingml/2006/main\" \
		        xmlns:w14=\"http://schemas.microsoft.com/office/word/2010/wordml\" \
		        xmlns:w15=\"http://schemas.microsoft.com/office/word/2012/wordml\" \
		        xmlns:w16cex=\"http://schemas.microsoft.com/office/word/2018/wordml/cex\" \
		        xmlns:w16cid=\"http://schemas.microsoft.com/office/word/2016/wordml/cid\" \
		        xmlns:w16=\"http://schemas.microsoft.com/office/word/2018/wordml\" \
		        xmlns:w16sdtdh=\"http://schemas.microsoft.com/office/word/2020/wordml/sdtdatahash\" \
		        xmlns:w16se=\"http://schemas.microsoft.com/office/word/2015/wordml/symex\" \
		        xmlns:wpg=\"http://schemas.microsoft.com/office/word/2010/wordprocessingGroup\" \
		        xmlns:wpi=\"http://schemas.microsoft.com/office/word/2010/wordprocessingInk\" \
		        xmlns:wne=\"http://schemas.microsoft.com/office/word/2006/wordml\" \
		        xmlns:wps=\"http://schemas.microsoft.com/office/word/2010/wordprocessingShape\" \
		        mc:Ignorable=\"w14 w15 w16se w16cid w16 w16cex w16sdtdh wp14\">\
		        <w:body>");

		for (std::list<std::string>::const_iterator i = m_arXmlString.cbegin(); i != m_arXmlString.cend(); ++i)
		{
			oDocumentStream.WriteFile((const BYTE*)i->c_str(), (LONG)i->length());
		}

		oDocumentStream.WriteStringUTF8(L"</w:body></w:document>");

		oDocumentStream.CloseFile();
	}

	void CDocument::BuildDocumentXmlRels()
	{
		// save rels (images & docs)
		NSStringUtils::CStringBuilder oWriter;

		oWriter.WriteString(L"<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\
		                    <Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">\
		        <Relationship Id=\"rId1\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/styles\" Target=\"styles.xml\"/>\
		        <Relationship Id=\"rId2\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/settings\" Target=\"settings.xml\"/>\
		        <Relationship Id=\"rId3\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/webSettings\" Target=\"webSettings.xml\"/>\
		        <Relationship Id=\"rId4\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/fontTable\" Target=\"fontTable.xml\"/>\
		        <Relationship Id=\"rId5\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/theme\" Target=\"theme/theme.xml\"/>");

		for (const auto& pImage : m_oImageManager.m_mapImageData)
		{
			auto pInfo = pImage.second;

			oWriter.WriteString(L"<Relationship Id=\"rId");
			oWriter.AddInt(c_iStartingIdForImages + pInfo->m_nId);
			oWriter.WriteString(L"\" Type=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships/image\" Target=\"media/");
			oWriter.WriteString(pInfo->m_strFileName);
			oWriter.WriteString(L"\"/>");
		}

		oWriter.WriteString(L"</Relationships>");

		NSFile::CFileBinary::SaveToFile(m_strTempDirectory + L"/word/_rels/document.xml.rels", oWriter.GetData());
		oWriter.ClearNoAttack();
	}

	void CDocument::BuildFontTableXml()
	{
		NSStringUtils::CStringBuilder oWriter;
		// save fontTable
		oWriter.WriteString(L"<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\
		                    <w:fonts xmlns:mc=\"http://schemas.openxmlformats.org/markup-compatibility/2006\" \
		        xmlns:r=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships\" \
		        xmlns:w=\"http://schemas.openxmlformats.org/wordprocessingml/2006/main\" \
		        xmlns:w14=\"http://schemas.microsoft.com/office/word/2010/wordml\" \
		        xmlns:w15=\"http://schemas.microsoft.com/office/word/2012/wordml\" \
		        xmlns:w16cex=\"http://schemas.microsoft.com/office/word/2018/wordml/cex\" \
		        xmlns:w16cid=\"http://schemas.microsoft.com/office/word/2016/wordml/cid\" \
		        xmlns:w16=\"http://schemas.microsoft.com/office/word/2018/wordml\" \
		        xmlns:w16sdtdh=\"http://schemas.microsoft.com/office/word/2020/wordml/sdtdatahash\" \
		        xmlns:w16se=\"http://schemas.microsoft.com/office/word/2015/wordml/symex\" \
		        mc:Ignorable=\"w14 w15 w16se w16cid w16 w16cex w16sdtdh\">");

		const auto& cache = m_oFontSelector.GetCache();
		std::list<CFontSelector::CFontSelectInfo> font_table;
		std::map<std::wstring, bool> ar_is_written;
		for (const auto& info : cache)
		{
			if (!ar_is_written[info.wsSelectedName])
			{
				font_table.push_back(info);
				ar_is_written[info.wsSelectedName] = true;
			}
		}

		for (auto& val : font_table)
		{
			if (val.wsSelectedName.empty())
				continue;

			oWriter.WriteString(L"<w:font w:name=\"");
			oWriter.WriteEncodeXmlString(val.wsSelectedName);
			oWriter.WriteString(L"\">");

			oWriter.WriteString(L"<w:panose1 w:val=\"");
			std::wstring strPANOSE = L"";
			for(auto& uc : val.oFontSelectParams.arPANOSE)
			{
				char c1 = (char)(uc >> 4);
				char c2 = (char)(uc & 0x0F);
				strPANOSE += (wchar_t)((c1 < 10) ? ('0' + c1) : ('A' + c1 - 10));
				strPANOSE += (wchar_t)((c2 < 10) ? ('0' + c2) : ('A' + c2 - 10));
			}
			oWriter.WriteString(strPANOSE);
			oWriter.WriteString(L"\"/>");

			if (val.oFontSelectParams.bIsFixedWidth)
				oWriter.WriteString(L"<w:pitch w:val=\"fixed\" />");
			else
				oWriter.WriteString(L"<w:pitch w:val=\"variable\" />");

			oWriter.WriteString(L"<w:charset w:val=\"00\"/>");

			if (!val.oFontSelectParams.arSignature.empty())
			{
				oWriter.WriteString(L"<w:sig w:usb0=\"");
				oWriter.WriteHexInt4(val.oFontSelectParams.arSignature[0]);
				oWriter.WriteString(L"\" w:usb1=\"");
				oWriter.WriteHexInt4(val.oFontSelectParams.arSignature[1]);
				oWriter.WriteString(L"\" w:usb2=\"");
				oWriter.WriteHexInt4(val.oFontSelectParams.arSignature[2]);
				oWriter.WriteString(L"\" w:usb3=\"");
				oWriter.WriteHexInt4(val.oFontSelectParams.arSignature[3]);
				oWriter.WriteString(L"\" w:csb0=\"");
				oWriter.WriteHexInt4(val.oFontSelectParams.arSignature[4]);
				oWriter.WriteString(L"\" w:csb1=\"");
				oWriter.WriteHexInt4(val.oFontSelectParams.arSignature[5]);
				oWriter.WriteString(L"\"/>");
			}

			oWriter.WriteString(L"</w:font>");
		}

		oWriter.WriteString(L"</w:fonts>");
		NSFile::CFileBinary::SaveToFile(m_strTempDirectory + L"/word/fontTable.xml", oWriter.GetData());
	}

	void CDocument::BuildStylesXml()
	{
		NSStringUtils::CStringBuilder oWriter;

		// save styles
		oWriter.WriteString(L"<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"yes\"?>\
		                    <w:styles xmlns:mc=\"http://schemas.openxmlformats.org/markup-compatibility/2006\" \
		        xmlns:r=\"http://schemas.openxmlformats.org/officeDocument/2006/relationships\" \
		        xmlns:w=\"http://schemas.openxmlformats.org/wordprocessingml/2006/main\" \
		        xmlns:w14=\"http://schemas.microsoft.com/office/word/2010/wordml\" \
		        xmlns:w15=\"http://schemas.microsoft.com/office/word/2012/wordml\" \
		        xmlns:w16cex=\"http://schemas.microsoft.com/office/word/2018/wordml/cex\" \
		        xmlns:w16cid=\"http://schemas.microsoft.com/office/word/2016/wordml/cid\" \
		        xmlns:w16=\"http://schemas.microsoft.com/office/word/2018/wordml\" \
		        xmlns:w16sdtdh=\"http://schemas.microsoft.com/office/word/2020/wordml/sdtdatahash\" \
		        xmlns:w16se=\"http://schemas.microsoft.com/office/word/2015/wordml/symex\" \
		        mc:Ignorable=\"w14 w15 w16se w16cid w16 w16cex w16sdtdh\">");

		oWriter.WriteString(L"<w:docDefaults>");
		oWriter.WriteString(L"<w:rPrDefault><w:rPr>");
		oWriter.WriteString(L"<w:lang w:val=\"en-US\" w:eastAsia=\"en-US\" w:bidi=\"ar-SA\"/><w:rFonts w:eastAsiaTheme=\"minorHAnsi\" w:ascii=\"Times New Roman\" w:hAnsi=\"Times New Roman\" w:cs=\"Times New Roman\"/>");
		oWriter.WriteString(L"</w:rPr></w:rPrDefault>");
		oWriter.WriteString(L"<w:pPrDefault><w:pPr/></w:pPrDefault>");
		oWriter.WriteString(L"</w:docDefaults>");

		oWriter.WriteString(L"<w:latentStyles w:defLockedState=\"0\" w:defUIPriority=\"99\" w:defSemiHidden=\"1\" w:defUnhideWhenUsed=\"1\" w:defQFormat=\"0\" w:count=\"267\">");
		oWriter.WriteString(L"<w:lsdException w:name=\"Normal\" w:semiHidden=\"0\" w:uiPriority=\"0\" w:unhideWhenUsed=\"0\" w:qFormat=\"1\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"heading 1\" w:semiHidden=\"0\" w:uiPriority=\"9\" w:unhideWhenUsed=\"0\" w:qFormat=\"1\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"heading 2\" w:uiPriority=\"9\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"heading 3\" w:uiPriority=\"9\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"heading 4\" w:uiPriority=\"9\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"heading 5\" w:uiPriority=\"9\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"heading 6\" w:uiPriority=\"9\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"heading 7\" w:uiPriority=\"9\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"heading 8\" w:uiPriority=\"9\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"heading 9\" w:uiPriority=\"9\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"toc 1\" w:uiPriority=\"39\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"toc 2\" w:uiPriority=\"39\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"toc 3\" w:uiPriority=\"39\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"toc 4\" w:uiPriority=\"39\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"toc 5\" w:uiPriority=\"39\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"toc 6\" w:uiPriority=\"39\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"toc 7\" w:uiPriority=\"39\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"toc 8\" w:uiPriority=\"39\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"toc 9\" w:uiPriority=\"39\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"caption\" w:uiPriority=\"35\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Title\" w:semiHidden=\"false\" w:uiPriority=\"10\" w:unhideWhenUsed=\"false\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Default Paragraph Font\" w:uiPriority=\"1\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Subtitle\" w:semiHidden=\"false\" w:uiPriority=\"11\" w:unhideWhenUsed=\"false\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Strong\" w:semiHidden=\"false\" w:uiPriority=\"22\" w:unhideWhenUsed=\"false\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Emphasis\" w:semiHidden=\"false\" w:uiPriority=\"20\" w:unhideWhenUsed=\"false\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Table Grid\" w:semiHidden=\"false\" w:uiPriority=\"59\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Placeholder Text\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"No Spacing\" w:semiHidden=\"false\" w:uiPriority=\"1\" w:unhideWhenUsed=\"false\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light Shading\" w:semiHidden=\"false\" w:uiPriority=\"60\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light List\" w:semiHidden=\"false\" w:uiPriority=\"61\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light Grid\" w:semiHidden=\"false\" w:uiPriority=\"62\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Shading 1\" w:semiHidden=\"false\" w:uiPriority=\"63\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Shading 2\" w:semiHidden=\"false\" w:uiPriority=\"64\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium List 1\" w:semiHidden=\"false\" w:uiPriority=\"65\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium List 2\" w:semiHidden=\"false\" w:uiPriority=\"66\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 1\" w:semiHidden=\"false\" w:uiPriority=\"67\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 2\" w:semiHidden=\"false\" w:uiPriority=\"68\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 3\" w:semiHidden=\"false\" w:uiPriority=\"69\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Dark List\" w:semiHidden=\"false\" w:uiPriority=\"70\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful Shading\" w:semiHidden=\"false\" w:uiPriority=\"71\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful List\" w:semiHidden=\"false\" w:uiPriority=\"72\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful Grid\" w:semiHidden=\"false\" w:uiPriority=\"73\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light Shading Accent 1\" w:semiHidden=\"false\" w:uiPriority=\"60\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light List Accent 1\" w:semiHidden=\"false\" w:uiPriority=\"61\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light Grid Accent 1\" w:semiHidden=\"false\" w:uiPriority=\"62\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Shading 1 Accent 1\" w:semiHidden=\"false\" w:uiPriority=\"63\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Shading 2 Accent 1\" w:semiHidden=\"false\" w:uiPriority=\"64\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium List 1 Accent 1\" w:semiHidden=\"false\" w:uiPriority=\"65\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Revision\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"List Paragraph\" w:semiHidden=\"false\" w:uiPriority=\"34\" w:unhideWhenUsed=\"false\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Quote\" w:semiHidden=\"false\" w:uiPriority=\"29\" w:unhideWhenUsed=\"false\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Intense Quote\" w:semiHidden=\"false\" w:uiPriority=\"30\" w:unhideWhenUsed=\"false\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium List 2 Accent 1\" w:semiHidden=\"false\" w:uiPriority=\"66\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 1 Accent 1\" w:semiHidden=\"false\" w:uiPriority=\"67\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 2 Accent 1\" w:semiHidden=\"false\" w:uiPriority=\"68\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 3 Accent 1\" w:semiHidden=\"false\" w:uiPriority=\"69\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Dark List Accent 1\" w:semiHidden=\"false\" w:uiPriority=\"70\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful Shading Accent 1\" w:semiHidden=\"false\" w:uiPriority=\"71\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful List Accent 1\" w:semiHidden=\"false\" w:uiPriority=\"72\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful Grid Accent 1\" w:semiHidden=\"false\" w:uiPriority=\"73\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light Shading Accent 2\" w:semiHidden=\"false\" w:uiPriority=\"60\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light List Accent 2\" w:semiHidden=\"false\" w:uiPriority=\"61\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light Grid Accent 2\" w:semiHidden=\"false\" w:uiPriority=\"62\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Shading 1 Accent 2\" w:semiHidden=\"false\" w:uiPriority=\"63\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Shading 2 Accent 2\" w:semiHidden=\"false\" w:uiPriority=\"64\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium List 1 Accent 2\" w:semiHidden=\"false\" w:uiPriority=\"65\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium List 2 Accent 2\" w:semiHidden=\"false\" w:uiPriority=\"66\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 1 Accent 2\" w:semiHidden=\"false\" w:uiPriority=\"67\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 2 Accent 2\" w:semiHidden=\"false\" w:uiPriority=\"68\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 3 Accent 2\" w:semiHidden=\"false\" w:uiPriority=\"69\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Dark List Accent 2\" w:semiHidden=\"false\" w:uiPriority=\"70\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful Shading Accent 2\" w:semiHidden=\"false\" w:uiPriority=\"71\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful List Accent 2\" w:semiHidden=\"false\" w:uiPriority=\"72\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful Grid Accent 2\" w:semiHidden=\"false\" w:uiPriority=\"73\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light Shading Accent 3\" w:semiHidden=\"false\" w:uiPriority=\"60\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light List Accent 3\" w:semiHidden=\"false\" w:uiPriority=\"61\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light Grid Accent 3\" w:semiHidden=\"false\" w:uiPriority=\"62\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Shading 1 Accent 3\" w:semiHidden=\"false\" w:uiPriority=\"63\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Shading 2 Accent 3\" w:semiHidden=\"false\" w:uiPriority=\"64\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium List 1 Accent 3\" w:semiHidden=\"false\" w:uiPriority=\"65\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium List 2 Accent 3\" w:semiHidden=\"false\" w:uiPriority=\"66\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 1 Accent 3\" w:semiHidden=\"false\" w:uiPriority=\"67\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 2 Accent 3\" w:semiHidden=\"false\" w:uiPriority=\"68\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 3 Accent 3\" w:semiHidden=\"false\" w:uiPriority=\"69\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Dark List Accent 3\" w:semiHidden=\"false\" w:uiPriority=\"70\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful Shading Accent 3\" w:semiHidden=\"false\" w:uiPriority=\"71\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful List Accent 3\" w:semiHidden=\"false\" w:uiPriority=\"72\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful Grid Accent 3\" w:semiHidden=\"false\" w:uiPriority=\"73\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light Shading Accent 4\" w:semiHidden=\"false\" w:uiPriority=\"60\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light List Accent 4\" w:semiHidden=\"false\" w:uiPriority=\"61\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light Grid Accent 4\" w:semiHidden=\"false\" w:uiPriority=\"62\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Shading 1 Accent 4\" w:semiHidden=\"false\" w:uiPriority=\"63\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Shading 2 Accent 4\" w:semiHidden=\"false\" w:uiPriority=\"64\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium List 1 Accent 4\" w:semiHidden=\"false\" w:uiPriority=\"65\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium List 2 Accent 4\" w:semiHidden=\"false\" w:uiPriority=\"66\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 1 Accent 4\" w:semiHidden=\"false\" w:uiPriority=\"67\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 2 Accent 4\" w:semiHidden=\"false\" w:uiPriority=\"68\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 3 Accent 4\" w:semiHidden=\"false\" w:uiPriority=\"69\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Dark List Accent 4\" w:semiHidden=\"false\" w:uiPriority=\"70\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful Shading Accent 4\" w:semiHidden=\"false\" w:uiPriority=\"71\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful List Accent 4\" w:semiHidden=\"false\" w:uiPriority=\"72\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful Grid Accent 4\" w:semiHidden=\"false\" w:uiPriority=\"73\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light Shading Accent 5\" w:semiHidden=\"false\" w:uiPriority=\"60\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light List Accent 5\" w:semiHidden=\"false\" w:uiPriority=\"61\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light Grid Accent 5\" w:semiHidden=\"false\" w:uiPriority=\"62\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Shading 1 Accent 5\" w:semiHidden=\"false\" w:uiPriority=\"63\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Shading 2 Accent 5\" w:semiHidden=\"false\" w:uiPriority=\"64\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium List 1 Accent 5\" w:semiHidden=\"false\" w:uiPriority=\"65\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium List 2 Accent 5\" w:semiHidden=\"false\" w:uiPriority=\"66\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 1 Accent 5\" w:semiHidden=\"false\" w:uiPriority=\"67\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 2 Accent 5\" w:semiHidden=\"false\" w:uiPriority=\"68\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 3 Accent 5\" w:semiHidden=\"false\" w:uiPriority=\"69\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Dark List Accent 5\" w:semiHidden=\"false\" w:uiPriority=\"70\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful Shading Accent 5\" w:semiHidden=\"false\" w:uiPriority=\"71\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful List Accent 5\" w:semiHidden=\"false\" w:uiPriority=\"72\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful Grid Accent 5\" w:semiHidden=\"false\" w:uiPriority=\"73\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light Shading Accent 6\" w:semiHidden=\"false\" w:uiPriority=\"60\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light List Accent 6\" w:semiHidden=\"false\" w:uiPriority=\"61\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Light Grid Accent 6\" w:semiHidden=\"false\" w:uiPriority=\"62\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Shading 1 Accent 6\" w:semiHidden=\"false\" w:uiPriority=\"63\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Shading 2 Accent 6\" w:semiHidden=\"false\" w:uiPriority=\"64\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium List 1 Accent 6\" w:semiHidden=\"false\" w:uiPriority=\"65\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium List 2 Accent 6\" w:semiHidden=\"false\" w:uiPriority=\"66\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 1 Accent 6\" w:semiHidden=\"false\" w:uiPriority=\"67\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 2 Accent 6\" w:semiHidden=\"false\" w:uiPriority=\"68\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Medium Grid 3 Accent 6\" w:semiHidden=\"false\" w:uiPriority=\"69\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Dark List Accent 6\" w:semiHidden=\"false\" w:uiPriority=\"70\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful Shading Accent 6\" w:semiHidden=\"false\" w:uiPriority=\"71\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful List Accent 6\" w:semiHidden=\"false\" w:uiPriority=\"72\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Colorful Grid Accent 6\" w:semiHidden=\"false\" w:uiPriority=\"73\" w:unhideWhenUsed=\"false\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Subtle Emphasis\" w:semiHidden=\"false\" w:uiPriority=\"19\" w:unhideWhenUsed=\"false\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Intense Emphasis\" w:semiHidden=\"false\" w:uiPriority=\"21\" w:unhideWhenUsed=\"false\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Subtle Reference\" w:semiHidden=\"false\" w:uiPriority=\"31\" w:unhideWhenUsed=\"false\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Intense Reference\" w:semiHidden=\"false\" w:uiPriority=\"32\" w:unhideWhenUsed=\"false\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Book Title\" w:semiHidden=\"false\" w:uiPriority=\"33\" w:unhideWhenUsed=\"false\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"Bibliography\" w:uiPriority=\"37\"/>");
		oWriter.WriteString(L"<w:lsdException w:name=\"TOC Heading\" w:uiPriority=\"39\" w:qFormat=\"true\"/>");
		oWriter.WriteString(L"</w:latentStyles>");

		oWriter.WriteString(L"<w:style w:type=\"character\" w:default=\"1\" w:styleId=\"DefaultParagraphFont\">");
		oWriter.WriteString(L"<w:name w:val=\"Default Paragraph Font\"/>");
		oWriter.WriteString(L"<w:uiPriority w:val=\"1\"/>");
		oWriter.WriteString(L"<w:semiHidden/>");
		oWriter.WriteString(L"<w:unhideWhenUsed/>");
		oWriter.WriteString(L"<w:noProof/>"); // disable spell checking
		oWriter.WriteString(L"<w:b w:val=\"0\"/>");
		oWriter.WriteString(L"<w:bCs w:val=\"0\"/>");
		oWriter.WriteString(L"<w:i w:val=\"0\"/>");
		oWriter.WriteString(L"<w:iCs w:val=\"0\"/>");
		oWriter.WriteString(L"<w:color w:val=\"111111\"/>");
		oWriter.WriteString(L"</w:style>");

		oWriter.WriteString(L"<w:style w:type=\"table\" w:default=\"1\" w:styleId=\"TableNormal\">");
		oWriter.WriteString(L"<w:name w:val=\"Normal Table\"/>");
		oWriter.WriteString(L"<w:semiHidden/>");
		oWriter.WriteString(L"<w:unhideWhenUsed/>");
		oWriter.WriteString(L"<w:qFormat/>");
		oWriter.WriteString(L"<w:tblPr>");
		oWriter.WriteString(L"<w:tblInd w:w=\"0\" w:type=\"dxa\"/>");
		oWriter.WriteString(L"<w:tblCellMar>");
		oWriter.WriteString(L"<w:top w:w=\"0\" w:type=\"dxa\"/>");
		oWriter.WriteString(L"<w:left w:w=\"108\" w:type=\"dxa\"/>");
		oWriter.WriteString(L"<w:bottom w:w=\"0\" w:type=\"dxa\"/>");
		oWriter.WriteString(L"<w:right w:w=\"108\" w:type=\"dxa\"/>");
		oWriter.WriteString(L"</w:tblCellMar>");
		oWriter.WriteString(L"</w:tblPr>");
		oWriter.WriteString(L"</w:style>");

		oWriter.WriteString(L"<w:style w:type=\"numbering\" w:default=\"1\" w:styleId=\"NoList\">");
		oWriter.WriteString(L"<w:name w:val=\"No List\"/>");
		oWriter.WriteString(L"<w:semiHidden/>");
		oWriter.WriteString(L"<w:unhideWhenUsed/>");
		oWriter.WriteString(L"<w:uiPriority w:val=\"99\"/>");
		oWriter.WriteString(L"</w:style>");

		oWriter.WriteString(L"<w:style w:type=\"table\" w:styleId=\"TableGrid\">");
		oWriter.WriteString(L"<w:name w:val=\"Table Grid\"/>");
		oWriter.WriteString(L"<w:basedOn w:val=\"TableNormal\"/>");
		oWriter.WriteString(L"<w:tblPr>");
		oWriter.WriteString(L"<w:tblBorders>");
		oWriter.WriteString(L"<w:top w:val=\"single\" w:sz=\"4\" w:space=\"0\" w:color=\"auto\"/>");
		oWriter.WriteString(L"<w:left w:val=\"single\" w:sz=\"4\" w:space=\"0\" w:color=\"auto\"/>");
		oWriter.WriteString(L"<w:bottom w:val=\"single\" w:sz=\"4\" w:space=\"0\" w:color=\"auto\"/>");
		oWriter.WriteString(L"<w:right w:val=\"single\" w:sz=\"4\" w:space=\"0\" w:color=\"auto\"/>");
		oWriter.WriteString(L"<w:insideH w:val=\"single\" w:sz=\"4\" w:space=\"0\" w:color=\"auto\"/>");
		oWriter.WriteString(L"<w:insideV w:val=\"single\" w:sz=\"4\" w:space=\"0\" w:color=\"auto\"/>");
		oWriter.WriteString(L"</w:tblBorders>");
		oWriter.WriteString(L"</w:tblPr>");
		oWriter.WriteString(L"</w:style>");

		//oWriter.WriteString(L"<w:style w:type=\"paragraph\" w:default=\"1\" w:styleId=\"Normal\"><w:name w:val=\"Normal\"/>");
		//oWriter.WriteString(L"</w:style>");

		m_oFontStyleManager.ToXml(oWriter);
		m_oParagraphStyleManager.ToXml(oWriter);

		oWriter.WriteString(L"</w:styles>");

		NSFile::CFileBinary::SaveToFile(m_strTempDirectory + L"/word/styles.xml", oWriter.GetData());
	}
#endif
}
