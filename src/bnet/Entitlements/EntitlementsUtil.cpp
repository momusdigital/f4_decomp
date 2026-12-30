// Functions of bnet/Entitlements/EntitlementsUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <vector>
#include <new>
#include <algorithm>
#include <cstring>
#include <stdlib.h>

// @f4 0x1426ccf40
namespace ns_bnet_Entitlements_EntitlementsUtil_BuildDenuvoSearchUrl {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_QuerySeparator(Url* url, const char* text, char separator);
void bnet_Url_AppendPath(Url* url, const char* segment);

namespace bnet
{
namespace Entitlements
{
class SearchParameters;
}
}

void bnet_Entitlements_AppendSearchParams(Url* url, const bnet::Entitlements::SearchParameters& parameters);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text, char separator) { bnet_Url_ctor_QuerySeparator(this, text, separator); }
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
namespace Entitlements
{
namespace EntitlementsUtil
{
// src: PDB 1.10.155 0x1426ccf40
Url BuildDenuvoSearchUrl(const char* basePath, const char* segment, const SearchParameters& parameters)
{
    Url url(basePath, '&');
    bnet_Url_AppendPath(&url, segment);
    bnet_Entitlements_AppendSearchParams(&url, parameters);
    return url;
}
}
}
}
}   // namespace ns_bnet_Entitlements_EntitlementsUtil_BuildDenuvoSearchUrl

// @f4 0x1426ccfb0
namespace ns_bnet_Entitlements_EntitlementsUtil_BuildDenuvoSearchUrl_2 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_QuerySeparator(Url* url, const char* text, char separator);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text, char separator) { bnet_Url_ctor_QuerySeparator(this, text, separator); }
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
namespace Entitlements
{
class SearchParameters;
}
}

void bnet_Entitlements_AppendSearchParams(Url* url, const bnet::Entitlements::SearchParameters& parameters);

namespace bnet
{
namespace Entitlements
{
namespace EntitlementsUtil
{
// src: PDB 1.10.155 0x1426ccfb0
Url BuildDenuvoSearchUrl(const char* basePath, const SearchParameters& parameters)
{
    Url url(basePath, '&');
    bnet_Entitlements_AppendSearchParams(&url, parameters);
    return url;
}
}
}
}
}   // namespace ns_bnet_Entitlements_EntitlementsUtil_BuildDenuvoSearchUrl_2

// @f4 0x1426cd000
namespace ns_bnet_Entitlements_EntitlementsUtil_BuildSearchUrl {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);

namespace bnet
{
namespace Entitlements
{
class SearchParameters;
}
}

void bnet_Entitlements_AppendSearchParams(Url* url, const bnet::Entitlements::SearchParameters& parameters);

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
namespace Entitlements
{
namespace EntitlementsUtil
{
// src: PDB 1.10.155 0x1426cd000
Url BuildSearchUrl(const char* basePath, const SearchParameters& parameters)
{
    Url url(basePath);
    bnet_Entitlements_AppendSearchParams(&url, parameters);
    return url;
}
}
}
}
}   // namespace ns_bnet_Entitlements_EntitlementsUtil_BuildSearchUrl
