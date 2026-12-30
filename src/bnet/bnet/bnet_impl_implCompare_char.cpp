#include "f4_common.h"
#include <string>
#include <algorithm>

// Compares two strings, terminators included (memcmp order).
// Name unknown: no symbol for this address in the development build.
int bnet_impl_implCompare_char(const char* apLeft, const char* apRight)
{
    typedef std::char_traits<char> Traits;
    const size_t uiLeftSize = Traits::length(apLeft) + 1;
    const size_t uiRightSize = Traits::length(apRight) + 1;
    return Traits::compare(apLeft, apRight, std::min(uiLeftSize, uiRightSize));
}
