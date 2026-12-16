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

#include "xlsx_output_xml.h"
#include <boost/make_shared.hpp>

#include "xlsx_package.h"
#include "../../Common/Utils/simple_xml_writer.h"

namespace oox {


class xlsx_xml_worksheet::Impl
{
public:
    Impl() 
	{
	}
	void clear()
	{
		cols_.clear();
		sheetPr_.clear();
		sheetFormatPr_.clear();
		sheetData_.clear();
		mergeCells_.clear();
		ole_objects_.clear();
		activeXs_.clear();
		drawing_.clear();
		hyperlinks_.clear();
		comments_.clear();
		dimension_.clear();
		sheetViews_.clear();
		pageProperties_.clear();
		sortAndFilters_.clear();
		customViews_.clear();
		conditionalFormatting_.clear();
		picture_background_.clear();
		dataValidations_.clear();
		protection_.clear();
		tableParts_.clear();
	}

	std::wstringstream  cols_;
	std::wstringstream  sheetPr_;
	std::wstringstream  sheetFormatPr_;
	std::string			cells_;
    std::wstringstream  sheetData_;
    std::wstringstream  mergeCells_;
	std::wstringstream  ole_objects_;
	std::wstringstream  activeXs_;
    std::wstringstream  drawing_;
    std::wstringstream  hyperlinks_;
    std::wstringstream  comments_;
    std::wstringstream  dimension_;
    std::wstringstream  sheetViews_;
	std::wstringstream  pageProperties_;
	std::wstringstream  sortAndFilters_;
	std::wstringstream  customViews_;
	std::wstringstream  conditionalFormatting_;
	std::wstringstream  picture_background_;
	std::wstringstream  dataValidations_;
	std::wstringstream  protection_;
	std::wstringstream  tableParts_;
	std::wstringstream  sheetCalcPr_;

	rels rels_;

    std::wstring drawingName_;
    std::wstring drawingId_;

    std::wstring commentsName_;
    std::wstring commentsId_;

	std::wstring vml_drawingName_;
	std::wstring vml_drawingId_;

	std::wstring vml_HF_drawingName_;
	std::wstring vml_HF_drawingId_;
};

xlsx_xml_worksheet_ptr xlsx_xml_worksheet::create()
{
    return boost::make_shared<xlsx_xml_worksheet>();
}

xlsx_xml_worksheet::xlsx_xml_worksheet() : impl_(new xlsx_xml_worksheet::Impl()), type(1), id(0)
{
}

xlsx_xml_worksheet::~xlsx_xml_worksheet()
{
}

std::wostream & xlsx_xml_worksheet::cols()
{
    return impl_->cols_;
}
std::wostream & xlsx_xml_worksheet::dimension()
{
    return impl_->dimension_;
}
std::wostream & xlsx_xml_worksheet::sheetViews()
{
    return impl_->sheetViews_;
}
std::wostream & xlsx_xml_worksheet::sheetFormat()
{
    return impl_->sheetFormatPr_;
}
std::wostream & xlsx_xml_worksheet::sheetProperties()
{
    return impl_->sheetPr_;
}
std::wostream & xlsx_xml_worksheet::sheetData()
{
    return impl_->sheetData_;
}

std::wostream & xlsx_xml_worksheet::mergeCells()
{
    return impl_->mergeCells_;
}
std::wostream & xlsx_xml_worksheet::ole_objects()
{
    return impl_->ole_objects_;
}
std::wostream & xlsx_xml_worksheet::activeXs()
{
    return impl_->activeXs_;
}

std::wostream & xlsx_xml_worksheet::drawing()
{
    return impl_->drawing_;
}
std::wostream & xlsx_xml_worksheet::pageProperties()
{
	return impl_->pageProperties_;
}
//std::wostream & xlsx_xml_worksheet::comments()
//{
//    return impl_->comments_;
//}
std::wostream & xlsx_xml_worksheet::hyperlinks()
{
    return impl_->hyperlinks_;
}
std::wostream & xlsx_xml_worksheet::sheetSortAndFilters()
{
	return impl_->sortAndFilters_;
}
std::wostream & xlsx_xml_worksheet::customViews()
{
    return impl_->customViews_;
}
std::wostream & xlsx_xml_worksheet::conditionalFormatting()
{
    return impl_->conditionalFormatting_;
}
std::wostream & xlsx_xml_worksheet::picture_background()
{
    return impl_->picture_background_;
}
std::wostream & xlsx_xml_worksheet::dataValidations()
{
    return impl_->dataValidations_;
}
std::wostream & xlsx_xml_worksheet::protection()
{
    return impl_->protection_;
}
std::wostream & xlsx_xml_worksheet::tableParts()
{
    return impl_->tableParts_;
}
std::wostream & xlsx_xml_worksheet::sheetCalcPr()
{
	return impl_->sheetCalcPr_;
}

//-----------------------------------------------------------------
rels & xlsx_xml_worksheet::sheet_rels()
{
    return impl_->rels_;
}
void xlsx_xml_worksheet::set_cells(std::string && xml_utf8)
{
	impl_->cells_ = std::move(xml_utf8);
}
void xlsx_xml_worksheet::write_to(package::sheet_content & content)
{
	std::wostream & strm = content.content();

	std::wstring node_name;
	switch(type)
	{
	case 2: node_name = L"dialogsheet";		break;
	case 3: node_name = L"chartsheet";		break;
	case 4: node_name = L"xm:macrosheet";	break;
	case 1:
	default: node_name = L"worksheet";		break;
	}
    CP_XML_WRITER(strm)
    {
        CP_XML_NODE(node_name)
        {
            CP_XML_ATTR(L"xmlns", L"http://schemas.openxmlformats.org/spreadsheetml/2006/main");        
            CP_XML_ATTR(L"xmlns:r", L"http://schemas.openxmlformats.org/officeDocument/2006/relationships");
			if (type == 4)
			{
				CP_XML_ATTR(L"xmlns:xm", L"http://schemas.microsoft.com/office/excel/2006/main");
			}
            CP_XML_ATTR(L"xmlns:mc", L"http://schemas.openxmlformats.org/markup-compatibility/2006");
			CP_XML_ATTR(L"xmlns:xdr", L"http://schemas.openxmlformats.org/drawingml/2006/spreadsheetDrawing");
			CP_XML_ATTR(L"xmlns:x14", L"http://schemas.microsoft.com/office/spreadsheetml/2009/9/main");
            CP_XML_ATTR(L"mc:Ignorable", L"x14ac");
            CP_XML_ATTR(L"xmlns:x14ac", L"http://schemas.microsoft.com/office/spreadsheetml/2009/9/ac");

			CP_XML_STREAM() << impl_->sheetPr_.str();
			CP_XML_STREAM() << impl_->dimension_.str();
			CP_XML_STREAM() << impl_->sheetViews_.str();
			CP_XML_STREAM() << impl_->sheetFormatPr_.str();

            CP_XML_STREAM() << impl_->cols_.str();

            CP_XML_NODE(L"sheetData")
            {
				if (!impl_->cells_.empty())
				{
					CP_XML_STREAM(); // closes the <sheetData> tag
					content.insert_utf8(std::move(impl_->cells_));
				}
				if (impl_->sheetData_.rdbuf()->in_avail() != 0)
				{
					impl_->sheetData_.flush();
					CP_XML_STREAM() << impl_->sheetData_.rdbuf();
					std::wstringstream().swap(impl_->sheetData_); // clear() only resets the state flags, the text stays in memory
				}
            }
			CP_XML_STREAM() << impl_->sheetCalcPr_.str();

			CP_XML_STREAM() << impl_->protection_.str();

			CP_XML_STREAM() << impl_->sortAndFilters_.str();
           
			CP_XML_STREAM() << impl_->customViews_.str();
			
			CP_XML_STREAM() << impl_->mergeCells_.str();
			
			CP_XML_STREAM() << impl_->conditionalFormatting_.str();

			CP_XML_STREAM() << impl_->dataValidations_.str();

			CP_XML_STREAM() << impl_->hyperlinks_.str();
  	
			CP_XML_STREAM() << impl_->pageProperties_.str();

            CP_XML_STREAM() << impl_->drawing_.str();
		
			if (!impl_->vml_drawingId_.empty())
			{
				CP_XML_NODE(L"legacyDrawing")
				{
					CP_XML_ATTR(L"r:id", impl_->vml_drawingId_);
				}
			}
			if (!impl_->vml_HF_drawingId_.empty())
			{
				CP_XML_NODE(L"legacyDrawingHF")
				{
					CP_XML_ATTR(L"r:id", impl_->vml_HF_drawingId_);
				}
			}
			if (!impl_->ole_objects_.str().empty())
            {
                CP_XML_NODE(L"oleObjects")
                {
					CP_XML_STREAM() << impl_->ole_objects_.str();
                }
            }	
			
			CP_XML_STREAM() << impl_->picture_background_.str();
			
			if (!impl_->activeXs_.str().empty())
			{
                CP_XML_NODE(L"controls")
                {
					CP_XML_STREAM() << impl_->activeXs_.str();
                }
			}

			if (!impl_->tableParts_.str().empty())
			{
                CP_XML_NODE(L"tableParts")
                {
					CP_XML_STREAM() << impl_->tableParts_.str();
                }
			}

			//CP_XML_NODE(L"rowBreaks){}

			//CP_XML_NODE(L"colBreaks){}
		}
    }
}

void xlsx_xml_worksheet::set_drawing_link(std::wstring const & fileName, std::wstring const & id)
{
    impl_->drawingName_		= fileName;
    impl_->drawingId_		= id;      
}
void xlsx_xml_worksheet::set_comments_link(std::wstring const & fileName, std::wstring const & id)
{
    impl_->commentsName_	= fileName;
    impl_->commentsId_		= id;      
}
void xlsx_xml_worksheet::set_vml_drawing_link(std::wstring const & fileName, std::wstring const & id)
{
    impl_->vml_drawingName_		= fileName;
    impl_->vml_drawingId_		= id;      
}
void xlsx_xml_worksheet::set_vml_HF_drawing_link(std::wstring const & fileName, std::wstring const & id)
{
    impl_->vml_HF_drawingName_	= fileName;
    impl_->vml_HF_drawingId_	= id;      
}
std::pair<std::wstring, std::wstring> xlsx_xml_worksheet::get_drawing_link() const
{
    return std::pair<std::wstring, std::wstring>(impl_->drawingName_, impl_->drawingId_);
}
std::pair<std::wstring, std::wstring> xlsx_xml_worksheet::get_comments_link() const
{
    return std::pair<std::wstring, std::wstring>(impl_->commentsName_, impl_->commentsId_);
}
std::pair<std::wstring, std::wstring> xlsx_xml_worksheet::get_vml_drawing_link() const
{
    return std::pair<std::wstring, std::wstring>(impl_->vml_drawingName_, impl_->vml_drawingId_);
}
std::pair<std::wstring, std::wstring> xlsx_xml_worksheet::get_vml_drawing_HF_link() const
{
    return std::pair<std::wstring, std::wstring>(impl_->vml_HF_drawingName_, impl_->vml_HF_drawingId_);
}

}

