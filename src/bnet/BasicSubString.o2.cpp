// Functions of bnet/BasicSubString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <cstring>
#include <new>
#include <type_traits>

// @f4 0x1426820a0
// Character compare over `count` characters (memcmp-like); not named in the map yet.
extern int bnet_impl_StringUtil_Compare_char_uint64(const char* lhs, const char* rhs, unsigned __int64 count);

namespace bnet
{
    // Non-owning view of a character range (data pointer + length), as used by bnet::HttpHeader.
    template <class T>
    class BasicSubString
    {
    public:
        const T*         m_data;    // 00
        unsigned __int64 m_length;  // 08

        unsigned __int64 Length() const { return m_length; }

        int Compare(const BasicSubString& rhs) const
        {
            int result = bnet_impl_StringUtil_Compare_char_uint64(m_data, rhs.m_data, std::min(Length(), rhs.Length()));
            if (result == 0 && Length() != rhs.Length())
                return Length() > rhs.Length() ? 1 : -1;
            return result;
        }
    };
}

// Equality of two bnet::BasicSubString<char>: same length and same characters.
bool bnet_BasicSubString_char_operator_eq(const bnet::BasicSubString<char>& lhs, const bnet::BasicSubString<char>& rhs)
{
    return lhs.Length() == rhs.Length() && lhs.Compare(rhs) == 0;
}
