// Functions of bnet/AccountUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <new>

// @f4 0x1426bc5b0
namespace ns_bnet_AccountUtil_GenerateAddFingerprintUrl {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);
extern const char str_fingerprints[];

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
class AccountUtil
{
public:
    static Url GenerateAddFingerprintUrl(const char* basePath, const char* account);
};
}

// src: PDB 1.10.155 0x1426bc5b0
Url bnet::AccountUtil::GenerateAddFingerprintUrl(const char* basePath, const char* account)
{
    Url url(basePath);
    bnet_Url_AppendPath(&url, account);
    bnet_Url_AppendPath(&url, str_fingerprints);
    return url;
}
}   // namespace ns_bnet_AccountUtil_GenerateAddFingerprintUrl

// @f4 0x1426bc610
namespace ns_bnet_AccountUtil_GenerateAuthUrl {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);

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
class AccountUtil
{
public:
    static Url GenerateAuthUrl(const char* basePath, const char* account);
};
}

// src: PDB 1.10.155 0x1426bc610
Url bnet::AccountUtil::GenerateAuthUrl(const char* basePath, const char* account)
{
    Url url(basePath);
    bnet_Url_AppendPath(&url, account);
    return url;
}
}   // namespace ns_bnet_AccountUtil_GenerateAuthUrl

// @f4 0x1426bc660
namespace ns_bnet_AccountUtil_GenerateDeletionUrl {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);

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
class AccountUtil
{
public:
    static Url GenerateDeletionUrl(const char* basePath, const char* account);
};
}

// src: PDB 1.10.155 0x1426bc660
Url bnet::AccountUtil::GenerateDeletionUrl(const char* basePath, const char* account)
{
    Url url(basePath);
    bnet_Url_AppendPath(&url, account);
    return url;
}
}   // namespace ns_bnet_AccountUtil_GenerateDeletionUrl

// @f4 0x1426bc6b0
struct Source {
    char pad00[8];
    uint32_t id;  // 08
};
void bnet_AccountUtil_GenerateLinkAccountUrl_AuthScheme(void* result, void* a, uint32_t id, void* b, uint32_t c);

// Builds the result from a and the source's id.
void* bnet_AccountUtil_GenerateLinkAccountUrl_ExternalAuthInfo(void* result, void* a, Source* source, void* b)
{
    bnet_AccountUtil_GenerateLinkAccountUrl_AuthScheme(result, a, source->id, b, 0);
    return result;
}

// @f4 0x1426bc6e0
namespace ns_bnet_AccountUtil_GenerateLinkAccountUrl_AuthScheme {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);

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
enum AuthScheme
{
    AuthScheme_Xb1,
    AuthScheme_Ps4,
    AuthScheme_Steam,
    AuthScheme_Google
};

class AccountUtil
{
public:
    static Url GenerateLinkAccountUrl(const char* basePath, AuthScheme scheme);
};
}

// src: PDB 1.10.155 0x1426bc6e0
Url bnet::AccountUtil::GenerateLinkAccountUrl(const char* basePath, AuthScheme scheme)
{
    Url url(basePath);
    const char* name;
    switch (scheme)
    {
    case AuthScheme_Xb1: name = "xb1"; break;
    case AuthScheme_Ps4: name = "ps4"; break;
    case AuthScheme_Steam: name = "steam"; break;
    case AuthScheme_Google: name = "google"; break;
    default: name = ""; break;
    }
    bnet_Url_AppendPath(&url, name);
    return url;
}
}   // namespace ns_bnet_AccountUtil_GenerateLinkAccountUrl_AuthScheme

// @f4 0x1426bc770
namespace ns_bnet_AccountUtil_GenerateUnlinkAccountUrl {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

extern const char str_empty[];
extern const char str_ps4[];
extern const char str_xb1[];

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendPath(Url* url, const char* segment);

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
enum AuthScheme
{
    AuthScheme_0,
    AuthScheme_1,
    AuthScheme_Steam,
    AuthScheme_Google
};

class AccountUtil
{
public:
    static Url GenerateUnlinkAccountUrl(const char* basePath, const AuthScheme& scheme);
};
}

// src: PDB 1.10.155 0x1426bc770
Url bnet::AccountUtil::GenerateUnlinkAccountUrl(const char* basePath, const AuthScheme& scheme)
{
    Url url(basePath);
    const char* name;
    switch (scheme)
    {
    case AuthScheme_0: name = str_xb1; break;
    case AuthScheme_1: name = str_ps4; break;
    case AuthScheme_Steam: name = "steam"; break;
    case AuthScheme_Google: name = "google"; break;
    default: name = str_empty; break;
    }
    bnet_Url_AppendPath(&url, name);
    return url;
}
}   // namespace ns_bnet_AccountUtil_GenerateUnlinkAccountUrl
