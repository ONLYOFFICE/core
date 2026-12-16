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

#include "ConvertXls2Xlsx.h"
#include "XlsConverter.h"

#include "../../../Common/OfficeFileErrorDescription.h"

#include <cstdlib>
#include <new>

namespace
{
	// A failed allocation does not always reach the caller: text streams and catch(...) blocks swallow it,
	// and the rest of the text or the record is silently lost. So remember that it happened.
	class OutOfMemoryGuard
	{
	public:
		OutOfMemoryGuard() : previous_(std::set_new_handler(on_failed_allocation))
		{
			happened_ = false;
		}
		~OutOfMemoryGuard()
		{
			std::set_new_handler(previous_);
		}
		static bool happened() { return happened_; }

	private:
		static void on_failed_allocation()
		{
			// A size read from a damaged file can be absurd. Such a request fails with plenty of memory left,
			// and its reader skips the record, so it is not counted.
			const size_t plenty = 256 * 1024 * 1024;
			void * volatile probe = std::malloc(plenty); // volatile: the pair must not be optimized out
			if (!probe)
				happened_ = true;
			std::free(probe);

			throw std::bad_alloc();
		}
		static bool happened_;
		std::new_handler previous_;
	};
	bool OutOfMemoryGuard::happened_ = false;
}

_UINT32 ConvertXls2Xlsx(const std::wstring & srcFile, const std::wstring & dstPath, const std::wstring & password, const std::wstring & fontsPath, const std::wstring & tempPath, const int lcid_user, bool &bMacros)
{
	OutOfMemoryGuard memory_guard;
	try
	{
		XlsConverter converter(srcFile, dstPath, password, fontsPath, tempPath, lcid_user, bMacros);

		if (converter.isError())
		{
			if (memory_guard.happened())
				return  AVS_FILEUTILS_ERROR_CONVERT;
			if (converter.is_older_version)
				return  AVS_MSFILE_ERROR_OLDER;
			if (converter.is_encrypted)
			{
				if (password.empty())	return  AVS_ERROR_DRM;
				else					return  AVS_ERROR_PASSWORD;
			}
			else return AVS_ERROR_FILEFORMAT;
		}

		converter.convertDocument();
	
		converter.write();

		return memory_guard.happened() ? AVS_FILEUTILS_ERROR_CONVERT : 0;
	}
	catch (const std::bad_alloc &)
	{
		return AVS_FILEUTILS_ERROR_CONVERT;
	}
}