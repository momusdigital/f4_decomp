#include <algorithm>
#include <cstring>

struct LessByText
{
    bool operator()(const char* left, const char* right) const
    {
        return std::strcmp(left, right) < 0;
    }
};

extern void std_Median_char_NVFlex_printTimerInfo_6_compCharStar(const char** first, const char** middle, const char** last, LessByText less);

namespace std
{
    template <>
    inline void _Median(const char** first, const char** middle, const char** last, LessByText less)
    {
        std_Median_char_NVFlex_printTimerInfo_6_compCharStar(first, middle, last, less);
    }
}

// src: VC11 standard library partition with a lexical comparison.
template std::pair<const char**, const char**>
std::_Unguarded_partition(const char**, const char**, LessByText);
