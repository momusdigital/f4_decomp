#include "f4_common.h"
#include <algorithm>

extern const char str_Source_is_bigger_than_available_space_on[];   // "Source is bigger than available space on buffer"
extern const char str_FixedString_Warning_s_Add_BNET_FIXED_STR[];   // "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert."
extern int bnet_Logger_s_minSeverity;            // log level
extern int bnet_Logger_s_maxDetail;            // log level
extern unsigned __int64 bnet_Logger_s_logFct;  // log sink

// bnet::_impl::Logger::Log<bnet::BdkMemoryLogT>  // src: PDB 1.10.155
void bnet_Logger_Log_bnet_BdkMemoryLogT(int level, const char* format, const char* detail);
// bnet::_impl::_detail::FixedString<char, 256, 0, 1, bnet::_impl::StdAllocator<char> >::Append  // src: PDB 1.10.155
void bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(void* dest, const char* src, unsigned __int64 len);

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155
unsigned short bnet_impl_StringUtil_ConvertUTF16toUTF8Code(const char* hexDigits);

// memcpy  // src: PDB 1.10.155
void memcpy_2(void* dest, const void* src, unsigned __int64 count);

namespace bnet {
namespace _impl {

// src: PDB 1.10.155
class StdAllocator
{
};

// src: PDB 1.10.155
template <unsigned int Size, unsigned int FlagDynamic, unsigned int FlagTerminated, class Allocator>
class FixedString
{
public:
    void* m_pBuffer;                // 0x00
    unsigned __int64 m_Length;      // 0x08
    char m_Data[Size];              // 0x10

    // bnet::_impl::FixedString<...>::Append  // src: PDB 1.10.155
    void Append(char const* src, unsigned __int64 len);

    // Appends a character array's text, keeping what does not fit out and the terminator in place.
    template <size_t N>
    __forceinline void Append(const char (&src)[N])
    {
        const unsigned __int64 len = N - 1;
        if (m_Length + len > Size - 1 && bnet_Logger_s_logFct != 0 && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log_bnet_BdkMemoryLogT(4, str_FixedString_Warning_s_Add_BNET_FIXED_STR, str_Source_is_bigger_than_available_space_on);
        const unsigned __int64 avail = Size - 1 - m_Length;
        const unsigned __int64 copy = std::min(avail, len);
        memcpy_2(&m_Data[m_Length], src, copy);
        m_Length += copy;
        m_Data[m_Length] = 0;
    }
};

// src: PDB 1.10.155
class StringUtil
{
public:
    // bnet::_impl::StringUtil::UTF16toUTF8<FixedString<256,0,1,StdAllocator<char> >>
    // src: PDB 1.10.155
    static unsigned __int64 UTF16toUTF8(char const* text, unsigned __int64 length,
                                        FixedString<256, 0, 1, StdAllocator>& dest);
};

}  // namespace _impl
}  // namespace bnet

unsigned __int64 bnet::_impl::StringUtil::UTF16toUTF8(char const* text, unsigned __int64 length,
                                                      FixedString<256, 0, 1, StdAllocator>& dest)
{
    char const* const end = text + length;
    for (char const* cur = text; cur != end; ++cur)
    {
        if (*cur == '\\' && (unsigned __int64)(end - cur) >= 6 && cur[1] == 'u')
        {
            char const* hex = cur + 2;
            unsigned int code = bnet_impl_StringUtil_ConvertUTF16toUTF8Code(hex);
            unsigned int& codeRef = code;
            if ((unsigned short)codeRef < 0x80)
            {
                char utf8[2] = { (char)code, 0 };
                dest.Append(utf8);
            }
            else if ((unsigned short)code < 0x800)
            {
                char utf8[3] = { (char)(((unsigned short)code >> 6) | 0xC0), (char)(((unsigned short)code & 0x3F) | 0x80), 0 };
                dest.Append(utf8);
            }
            else if ((unsigned short)(code - 0xD800) > 0x7FF)
            {
                char utf8[4] = { (char)(((unsigned short)code >> 12) | 0xE0), (char)((((unsigned short)code >> 6) & 0x3F) | 0x80),
                                 (char)(((unsigned short)code & 0x3F) | 0x80), 0 };
                dest.Append(utf8);
            }
            cur = hex + 3;
        }
        else
        {
            bnet_impl_detail_FixedString_Append_char_256_0_1_uint64(&dest, cur, 1);
        }
    }
    return (unsigned __int64)(end - text);
}
