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

#include "STYLES.h"

#include "../Biff_records/Style.h"
#include "../Biff_records/StyleExt.h"
#include "../../../../../OOXML/Base/Unit.h"

namespace XLS
{

class Parenthesis_STYLES_1 : public CompositeObject //: public ABNFParenthesis
{
	BASE_OBJECT_DEFINE_CLASS_NAME(Parenthesis_STYLES_1)
public:
	BaseObjectPtr clone()
	{
		return BaseObjectPtr(new Parenthesis_STYLES_1(*this));
	}

	const bool loadContent(BinProcessor& proc)
	{	
		bool res = false;
		if(proc.optional<Style>())
		{
			m_Style = elements_.back();
			elements_.pop_back();

			res = true;
		}

	
		if (proc.optional<StyleExt>())
		{
			m_StyleEx = elements_.back();
			elements_.pop_back();
			
			res = true;
		}
		return res;
	};

	BaseObjectPtr m_StyleEx;
	BaseObjectPtr m_Style;

};

BaseObjectPtr STYLES::clone()
{
	return BaseObjectPtr(new STYLES(*this));
}


// STYLES = 1*(Style [StyleExt]) 
const bool STYLES::loadContent(BinProcessor& proc)
{
	global_info_ = proc.getGlobalWorkbookInfo();

	styles_count = proc.repeated<Parenthesis_STYLES_1>(0, 0);
	
	for (std::list<XLS::BaseObjectPtr>::iterator it = elements_.begin(); it != elements_.end(); ++it)
	{
		Parenthesis_STYLES_1 * style_1 = dynamic_cast<Parenthesis_STYLES_1*>(it->get());

		if (style_1)
		{		
			m_arStyles.push_back(std::make_pair(style_1->m_Style, style_1->m_StyleEx));
		}
	}
	elements_.clear();

	if (styles_count > 0)	return true;
	else					return false;
}

const bool STYLES::saveContent(BinProcessor& proc)
{
    for(auto i : m_arStyles)
    {
        if(i.first != nullptr)
            proc.mandatory(*i.first);
        if(i.second != nullptr)
            proc.mandatory(*i.second);
    }
	if(m_arStyles.empty())
	{
		proc.mandatory<Style>();
	}
    return true;
}

int STYLES::serialize(std::wostream & stream)
{
	const std::wstring istyBuiltInStyles[54] = {L"Normal", L"RowLevel_", L"ColLevel_", L"Comma", L"Currency", L"Percent", 
		L"Comma [0]", L"Currency[0]", L"Hyperlink", L"Followed Hyperlink", L"Note", L"Warning Text", L"Title",
		L"Heading 1", L"Heading 2", L"Heading 3", L"Heading 4", L"Input", L"Output", L"Calculation", L"Check Cell",
		L"Linked Cell", L"Total", L"Good", L"Bad", L"Neutral",
		L"Accent1", L"20 % -Accent1", L"40 % -Accent1", L"60 % -Accent1",
		L"Accent2", L"20 % -Accent2", L"40 % -Accent2", L"60 % -Accent2",
		L"Accent3", L"20 % -Accent3", L"40 % -Accent3", L"60 % -Accent3",
		L"Accent4", L"20 % -Accent4", L"40 % -Accent4", L"60 % -Accent4",
		L"Accent5", L"20 % -Accent5", L"40 % -Accent5", L"60 % -Accent5",
		L"Accent6", L"20 % -Accent6", L"40 % -Accent6", L"60 % -Accent6",
		L"Explanatory Text" };
	int istyBuiltInStylesCount[54] = {};

    CP_XML_WRITER(stream)    
    {
		CP_XML_NODE(L"cellStyles")
		{
			if (styles_count > 0)
			{
				CP_XML_ATTR(L"count", styles_count);

				for (size_t i = 0; i < m_arStyles.size(); i++)
				{
					CP_XML_NODE(L"cellStyle")
					{
						XLS::Style		* style		= dynamic_cast<Style*> (m_arStyles[i].first.get());
						XLS::StyleExt	* styleExt	= dynamic_cast<StyleExt*> (m_arStyles[i].second.get());
						
						if (styleExt)
						{
							std::wstring name = styleExt->stName.value();

							if (name.empty() && style)
							{
								name = style->user.value();
							}
							if (name.empty())
							{
								if (styleExt->fBuiltIn && styleExt->builtInData.istyBuiltIn < 54)
								{
									name = istyBuiltInStyles[styleExt->builtInData.istyBuiltIn];
									if (istyBuiltInStylesCount[styleExt->builtInData.istyBuiltIn] > 0)
										name += L" [" + std::to_wstring(istyBuiltInStylesCount[styleExt->builtInData.istyBuiltIn]) + L"]";

									istyBuiltInStylesCount[styleExt->builtInData.istyBuiltIn]++;
								}
								else
									name = L"Style " + std::to_wstring( i + 1);
							}
							CP_XML_ATTR(L"name", XmlUtils::EncodeXmlString(name, true));
						
							if (styleExt->fBuiltIn && styleExt->builtInData.istyBuiltIn < 255)
							{
								CP_XML_ATTR(L"builtinId", styleExt->builtInData.istyBuiltIn);
								
								if (styleExt->builtInData.iLevel > 0 && styleExt->builtInData.iLevel < 255)
								{
									CP_XML_ATTR(L"iLevel", styleExt->builtInData.iLevel);
								}
							}
						}
						else if (style)
						{
							std::wstring name = style->user.value();
							
							if (name.empty())
							{
								if (style->fBuiltIn && style->builtInData.istyBuiltIn < 10)
								{
									name = istyBuiltInStyles[style->builtInData.istyBuiltIn];
									if (istyBuiltInStylesCount[style->builtInData.istyBuiltIn] > 0)
										name += L" [" + std::to_wstring(istyBuiltInStylesCount[style->builtInData.istyBuiltIn] + 1) + L"]";
									
									istyBuiltInStylesCount[style->builtInData.istyBuiltIn]++;
								}
								else
									name = L"Style " + std::to_wstring( i + 1);
							}
							else
							{
								XmlUtils::replace_all(name, L"\x01", L"_x0001_");
								XmlUtils::replace_all(name, L"\x0d", L"_x000d_");
								XmlUtils::replace_all(name, L"\x0a", L"_x000a_");
							}

							CP_XML_ATTR(L"name", XmlUtils::EncodeXmlString(name, true));
								
							if (style->fBuiltIn)
							{
								CP_XML_ATTR(L"builtinId", style->builtInData.istyBuiltIn);
								if (style->builtInData.iLevel > 0 && style->builtInData.iLevel < 255)
								{
									CP_XML_ATTR(L"iLevel", style->builtInData.iLevel);
								}
							}
						}

						if (style)
						{
							CP_XML_ATTR(L"xfId", global_info_ ? global_info_->StyleXfPosition(style->ixfe) : 0);
						}
					}
				}
			}
			else
			{
				CP_XML_ATTR(L"count",1);
				CP_XML_NODE(L"cellStyle")
				{
					CP_XML_ATTR(L"xfId", 0);
					CP_XML_ATTR(L"builtinId", 0);
                    CP_XML_ATTR(L"name", L"Common");
				}
			}
		}
	}
	return 0;
}
} // namespace XLS

