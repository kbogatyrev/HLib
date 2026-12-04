#ifndef HLIB_UTF_H_INCLUDED
#define HLIB_UTF_H_INCLUDED

//
//           *** Claude ***
//
// Unicode conversions between wchar_t strings and UTF-8 / UTF-16 byte data.
// Replaces std::wstring_convert and the <codecvt> facets, which were
// deprecated in C++17 and removed in C++26.
//
// wchar_t is UTF-16 on Windows and UTF-32 everywhere else; the functions
// below pick the right encoding at compile time.
//
// All functions throw an exception derived from std::exception
// (utf8::exception or std::runtime_error) on malformed input.
//

#include <cstdint>
#include <iterator>
#include <stdexcept>
#include <string>
#include <string_view>

#include <utf8.h>

namespace Hlib::Utf
{
    static_assert(sizeof(wchar_t) == 2 || sizeof(wchar_t) == 4, "Unsupported wchar_t size");

    inline std::string sToUtf8(std::wstring_view wsvSource)
    {
        std::string sResult;
        sResult.reserve(wsvSource.size());
        if constexpr (sizeof(wchar_t) == 2)
        {
            utf8::utf16to8(wsvSource.begin(), wsvSource.end(), std::back_inserter(sResult));
        }
        else
        {
            utf8::utf32to8(wsvSource.begin(), wsvSource.end(), std::back_inserter(sResult));
        }
        return sResult;
    }

    inline std::wstring wsFromUtf8(std::string_view svSource)
    {
        std::wstring wsResult;
        wsResult.reserve(svSource.size());
        if constexpr (sizeof(wchar_t) == 2)
        {
            utf8::utf8to16(svSource.begin(), svSource.end(), std::back_inserter(wsResult));
        }
        else
        {
            utf8::utf8to32(svSource.begin(), svSource.end(), std::back_inserter(wsResult));
        }
        return wsResult;
    }

    //
    // Decodes raw UTF-16 bytes (e.g. file contents). A leading BOM selects the
    // byte order and is dropped; without a BOM, big-endian is assumed. This
    // matches std::codecvt_utf16 with std::consume_header.
    //
    inline std::wstring wsFromUtf16Bytes(std::string_view svBytes)
    {
        bool bBigEndian = true;
        if (svBytes.size() >= 2)
        {
            auto b0 = static_cast<unsigned char>(svBytes[0]);
            auto b1 = static_cast<unsigned char>(svBytes[1]);
            if (0xFF == b0 && 0xFE == b1)
            {
                bBigEndian = false;
                svBytes.remove_prefix(2);
            }
            else if (0xFE == b0 && 0xFF == b1)
            {
                svBytes.remove_prefix(2);
            }
        }

        if (svBytes.size() % 2 != 0)
        {
            throw std::runtime_error("UTF-16 data has an odd number of bytes");
        }

        std::u16string u16sUnits;
        u16sUnits.reserve(svBytes.size() / 2);
        for (std::size_t uiAt = 0; uiAt < svBytes.size(); uiAt += 2)
        {
            auto uiFirst = static_cast<unsigned char>(svBytes[uiAt]);
            auto uiSecond = static_cast<unsigned char>(svBytes[uiAt + 1]);
            u16sUnits.push_back(bBigEndian
                ? static_cast<char16_t>((uiFirst << 8) | uiSecond)
                : static_cast<char16_t>((uiSecond << 8) | uiFirst));
        }

        // Round-trip through UTF-8 so unpaired surrogates are rejected on both platforms
        std::string sUtf8;
        sUtf8.reserve(u16sUnits.size());
        utf8::utf16to8(u16sUnits.begin(), u16sUnits.end(), std::back_inserter(sUtf8));
        return wsFromUtf8(sUtf8);
    }

}   // namespace Hlib::Utf

#endif  // HLIB_UTF_H_INCLUDED
