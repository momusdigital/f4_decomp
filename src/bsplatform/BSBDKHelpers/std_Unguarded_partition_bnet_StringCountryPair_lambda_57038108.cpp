#include <algorithm>

extern int bnet_impl_StringUtil_Compare_char(const char* left, const char* right);

struct NamedEntry {
    const char* name;
    const char* value;

    bool operator<(const NamedEntry& other) const
    {
        return bnet_impl_StringUtil_Compare_char(name, other.name) < 0;
    }
};

extern void std_Median_bnet_StringCountryPair_lambda_57038108(NamedEntry* first, NamedEntry* middle, NamedEntry* last);

namespace std {
    template <>
    inline void _Median(NamedEntry* first, NamedEntry* middle, NamedEntry* last)
    {
        std_Median_bnet_StringCountryPair_lambda_57038108(first, middle, last);
    }
}

// src: Standard library partition of entries ordered by name.
template std::pair<NamedEntry*, NamedEntry*> std::_Unguarded_partition(NamedEntry*, NamedEntry*);
