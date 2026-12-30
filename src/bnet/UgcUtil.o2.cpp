// Functions of bnet/UgcUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stdio.h>
#include <algorithm>

// @f4 0x1426b51e0
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor_char(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace _detail
{
class UgcFilterInfo;
class UgcAuthorFilterInfo;
}
}

void bnet_UgcUtil_AppendFilterParameters(const bnet::_detail::UgcFilterInfo* filter, const bnet::_detail::UgcAuthorFilterInfo* authorFilter, Url* url);

namespace bnet
{
class UgcUtil
{
public:
    static Url GenerateFilterUrl(const char* basePath, const _detail::UgcFilterInfo* filter, const _detail::UgcAuthorFilterInfo* authorFilter);
};
}

// src: PDB 1.10.155 0x1426b51e0
Url bnet::UgcUtil::GenerateFilterUrl(const char* basePath, const _detail::UgcFilterInfo* filter, const _detail::UgcAuthorFilterInfo* authorFilter)
{
    Url url(basePath);
    bnet_UgcUtil_AppendFilterParameters(filter, authorFilter, &url);
    return url;
}

// @f4 0x1426b5240
// Returns the static label associated with a sort/order selector.
const char* bnet_UgcUtil_GetBrowseSortString(int selector)
{
    switch (selector)
    {
    case 0:  return "";
    case 1:  return "popular";
    case 2:  return "popular-day";
    case 3:  return "popular-week";
    case 4:  return "popular-month";
    case 5:  return "download-all";
    case 6:  return "follow";
    case 7:  return "follow-day";
    case 8:  return "follow-week";
    case 9:  return "follow-month";
    case 10: return "rating";
    case 11: return "rating-day";
    case 12: return "rating-week";
    case 13: return "rating-month";
    case 14: return "published";
    case 15: return "updated";
    case 16: return "alpha";
    default: return "";
    }
}
