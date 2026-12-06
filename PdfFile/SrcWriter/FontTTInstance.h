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
#ifndef _PDF_WRITER_SRC_FONT_TT_INSTANCE_H
#define _PDF_WRITER_SRC_FONT_TT_INSTANCE_H

namespace PdfWriter
{
	// Variable TrueType fonts cannot be embedded as they are: PDF viewers ignore
	// the variation tables and always draw the default instance (usually Regular).
	//
	// When <unFaceIndex> selects a named instance of a variable TrueType font
	// (bits 16-30 hold the instance number, as in FreeType), builds a static
	// TrueType font with the glyph outlines and advance widths of this instance.
	// The result is allocated with malloc and must be released with free.
	//
	// Returns false (and leaves the outputs untouched) when the face is not a
	// named instance, or when the font cannot be instantiated (CFF2 outlines...):
	// the caller then embeds the original font.
	bool CreateTrueTypeNamedInstance(const unsigned char* pFontData, int nFontDataLen, unsigned int unFaceIndex, char** ppInstanceData, int* pnInstanceDataLen);
}

#endif // _PDF_WRITER_SRC_FONT_TT_INSTANCE_H
