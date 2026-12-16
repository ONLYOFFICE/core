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

#include "WorkbookStreamObject.h"
#include "../Binary/CFStream.h"
#include "AnyObject.h"

#include "GlobalsSubstream.h"
#include "WorksheetSubstream.h"
#include "MacroSheetSubstream.h"
#include "ChartSheetSubstream.h"
#include "Biff_records/BOF.h"
#include "Biff_records/EOF.h"
#include "Biff_unions/CELLTABLE.h"


namespace XLS
{;

WorkbookStreamObject::WorkbookStreamObject() : code_page_(DefaultCodePage)
{
}


WorkbookStreamObject::WorkbookStreamObject(const unsigned short code_page) : code_page_(code_page)
{
}

void WorkbookStreamObject::set_code_page(const unsigned short code_page) 
{
	code_page_ = code_page;
}

WorkbookStreamObject::~WorkbookStreamObject()
{
}

BaseObjectPtr WorkbookStreamObject::clone()
{
	return BaseObjectPtr(new WorkbookStreamObject(*this));
}

// Everything the cells refer to (names, styles, sheet names, strings) is in the globals substream, which comes first,
// so the cells of a sheet can be converted and freed before the next sheet is read
static void convertCellsEarly(BaseObjectPtr & worksheet, GlobalWorkbookInfo & global_info)
{
	WorksheetSubstream *sheet = dynamic_cast<WorksheetSubstream*>(worksheet.get());
	CELLTABLE *cells = sheet ? dynamic_cast<CELLTABLE*>(sheet->m_CELLTABLE.get()) : NULL;
	if (!cells) return;

	const bool macros_exist = global_info.bMacrosExist;
	cells->convertCells();
	global_info.bMacrosExist = macros_exist; // add-in functions in formulas set it, but they do not make a file with macros
}

const bool WorkbookStreamObject::loadContent(BinProcessor& proc)
{
	GlobalWorkbookInfoPtr global_info_ = proc.getGlobalWorkbookInfo();
	
	bool GlobalsSubstream_found		= false;
	bool WorksheetSubstream_found	= false;
	
	size_t ws_index = 0;

	GlobalWorkbookInfo::_sheet_info sheet_info;

	while(true)
	{
		unsigned short substream_type = 0;
		
		if (!proc.getNextSubstreamType(substream_type))
			break;

		switch(substream_type)
		{
			case BOF::st_Workbook:
			{
				if(GlobalsSubstream_found)
				{
					Log::error("Multiple GLOBALS substreams found");
					return true;
				}
				else
				{
					Log::event("Globals substream detected");
				}
                GlobalsSubstream global_substream(code_page_);
                if((proc.mandatory(global_substream)) && (elements_.size() > 0))
				{
					GlobalsSubstream_found = true;
					m_GlobalsSubstream = elements_.back();

					elements_.pop_back();
				}
				if (!GlobalsSubstream_found) return false;
			}
			break;
			case BOF::st_Worksheet:
			{
				if(!GlobalsSubstream_found)
				{
					Log::error("GLOBALS substream is not the first substream");
					return false;
				}
				Log::event("Worksheet or Dialog substream detected");
                
				if (ws_index >= global_info_->sheets_info.size())
					global_info_->sheets_info.push_back(sheet_info);

				WorksheetSubstream worksheet_substream(ws_index++);
                if ((proc.mandatory(worksheet_substream)) && (elements_.size() > 0))
				{
					WorksheetSubstream_found = true;
					
					m_arWorksheetSubstream.push_back(elements_.back()); elements_.pop_back();				

					convertCellsEarly(m_arWorksheetSubstream.back(), *global_info_);
				}
			}
			break;
			case BOF::st_Chart:
			{
				if(!GlobalsSubstream_found)
				{
					Log::error("GLOBALS substream is not the first substream in intermediate XML.");
					return false;
				}
				Log::event("Chart substream detected");

				if (ws_index >= global_info_->sheets_info.size())
					global_info_->sheets_info.push_back(sheet_info);

				ChartSheetSubstream chartsheet_substream(ws_index++);
				if ((proc.mandatory(chartsheet_substream))  && (elements_.size() > 0))
				{
					WorksheetSubstream_found = true;

					m_arChartSheetSubstream.push_back(elements_.back()); elements_.pop_back();
				}
			}
			break;
			case BOF::st_Macro:
			{
				if(!GlobalsSubstream_found)
				{
					Log::error("GLOBALS substream is not the first substream in intermediate XML.");
					return false;
				}
				Log::event("Macro substream detected");

				if (ws_index >= global_info_->sheets_info.size())
					global_info_->sheets_info.push_back(sheet_info);

				MacroSheetSubstream macrosheet_substream(ws_index++);
				if ((proc.mandatory(macrosheet_substream)) && (elements_.size() > 0))
				{
					WorksheetSubstream_found = true;

					m_arMacroSheetSubstream.push_back(elements_.back()); elements_.pop_back();
				}
			}
			break;
			default:
				if (substream_type != 0)
				{
					Log::warning("WARNING: Substream of unsupported type " + STR::int2str(substream_type, 10) +
						"  The substream is skipped!");
				}
				proc.SeekToEOF();
				proc.optional<EOF_T>();
		
		}
	}


	if(!GlobalsSubstream_found)
	{
		Log::error("GLOBALS substream hasn't been found in intermediate XML.");
		return false;
	}
	if(!WorksheetSubstream_found)
	{
		Log::error("There is no any sheet substream found in intermediate XML.");
			return false;
	}
	return true;
}

const bool WorkbookStreamObject::saveContent(BinProcessor& proc)
{
    if(m_GlobalsSubstream == nullptr || m_arWorksheetSubstream.empty())
        return false;
	auto globalInfo = proc.getGlobalWorkbookInfo();
    proc.mandatory(*m_GlobalsSubstream);
    for(auto i : m_arWorksheetSubstream)
        if(i == nullptr)
        {
            Log::warning("Worksheet substream is corrupted");
        }
        else
		{
            proc.mandatory(*i);
			globalInfo->current_sheet++;
		}
    return true;
}

} // namespace XLS
