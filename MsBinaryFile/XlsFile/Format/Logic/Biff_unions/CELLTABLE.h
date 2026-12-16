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
#pragma once

#include "../CompositeObject.h"

namespace XLS
{

class CellRef;

class CELLTABLE: public CompositeObject
{
	BASE_OBJECT_DEFINE_CLASS_NAME(CELLTABLE)
public:
	CELLTABLE(std::vector<CellRangeRef>& shared_formulas_locations_ref);
	~CELLTABLE();

	BaseObjectPtr clone();

	virtual const bool loadContent(BinProcessor& proc);
    virtual const bool saveContent(BinProcessor& proc);

	static const ElementType type = typeCELLTABLE;

	// Writes the cells as UTF-8 xml and frees them. The xml takes many times less memory than the parsed cells.
	void convertCells();
	// The xml of all rows, handed over to the caller
	std::string takeXml();

	std::vector<CellRangeRef>& shared_formulas_locations_ref_;
   
	std::vector<BaseObjectPtr>	m_arEntExU2;

    std::vector<BaseObjectPtr>	m_arCellGroups;

	GlobalWorkbookInfoPtr		global_info_;
	int							index_sheet_info_;
	bool						isConcatinate_;

private:
	void serializeRow(std::wostream & stream, int row_index, GlobalWorkbookInfo::_row_info & row_info);

	std::string					xml_;
	bool						out_of_memory_ = false;
};

class CELL_GROUP : public CompositeObject
{
    BASE_OBJECT_DEFINE_CLASS_NAME(CELL_GROUP)
public:
    CELL_GROUP(std::vector<CellRangeRef>& shared_formulas_locations_ref) :
                            shared_formulas_locations_ref_(shared_formulas_locations_ref)
    {
    }

    BaseObjectPtr clone()
    {
        return BaseObjectPtr(new CELL_GROUP(*this));
    }

    const bool loadContent(BinProcessor& proc);
    const bool saveContent(BinProcessor& proc);


    static const ElementType type = typeCELL_GROUP;

//---------------------------------------------------------------------------
    std::vector<BaseObjectPtr>	m_arRows;//for xls writing
    std::vector<BaseObjectPtr>	m_arCells;

    std::list<BaseObjectPtr>    m_DBCells;

private:
    std::vector<CellRangeRef>& shared_formulas_locations_ref_;

    GlobalWorkbookInfoPtr global_info_;
};

} // namespace XLS

