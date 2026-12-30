#include <algorithm>

extern int bnet_impl_StringUtil_Compare_char(const char*, const char*);

template <size_t N>
struct AccountText {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char inlineText[N];

    size_t capacity() const { return limit - first; }
    const char* text() const {
        return capacity() ? first : inlineText;
    }
};

struct ExternalAccount {
    AccountText<40> accountID;
    AccountText<64> externalID;
    bool operator<(const ExternalAccount& other) const {
        return bnet_impl_StringUtil_Compare_char(externalID.text(), other.externalID.text()) < 0;
    }
};
extern void std_Median_bnet_ExternalIdAccountInfo(ExternalAccount* first, ExternalAccount* pivot, ExternalAccount* last);
extern void std_swap_bnet_ExternalIdAccountInfo(ExternalAccount& left, ExternalAccount& right);

namespace std {
    template<> inline void _Median(ExternalAccount* first, ExternalAccount* pivot, ExternalAccount* last) {
        std_Median_bnet_ExternalIdAccountInfo(first, pivot, last);
    }
    template<> inline void iter_swap(ExternalAccount* left, ExternalAccount* right) {
        std_swap_bnet_ExternalIdAccountInfo(*left, *right);
    }
}

// src: Partition of account records returned by ExternalServiceRetrieveAccountRequest.
template std::pair<ExternalAccount*, ExternalAccount*> std::_Unguarded_partition(ExternalAccount*, ExternalAccount*);
