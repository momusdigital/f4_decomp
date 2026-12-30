// Functions of bnet/TokenUpgradeRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x1426c3f30
struct CbBase;
extern const char* bnet_TokenUpgradeRequest_ENDPOINT;
struct RequestBodyWriter {
    void bnet_impl_JsonBuilder_ObjectBegin();
    void bnet_impl_JsonBuilder_AddKeyValue_char(const char* name, const char* value);
    void bnet_impl_JsonBuilder_AddKeyValue_bnet_SecretQuestion(const char* name, int value);
    void bnet_impl_JsonBuilder_ObjectEnd();
};

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UpgradeTokenResult;
typedef UniquePtr<UpgradeTokenResult> TokenUpgradeResultValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<TokenUpgradeResultValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETorBEAMKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddContentType(const char*);
    void bnet_BaseHttpRequest_AddUserToken_User_bool(const void*, bool);
    void bnet_BaseHttpRequest_AddPlatform();
};
typedef HttpRequest<Callback<TokenUpgradeResultValue,HttpResponseInfo> > TokenUpgradeBase;
struct UpgradeDetails {
    int desiredTokenType;
    const char* username;
    const char* password;
    int securityQuestion;
    const char* securityAnswer;
};
const char* bnet_TokenUpgradeRequest_GetTokenTypeName(int tokenType);
class TokenUpgradeRequest : public TokenUpgradeBase {
public:
    TokenUpgradeRequest(const void* service, const void* session, const UpgradeDetails& details, int, const CbBase& callback);
private:
    unsigned char beforeWriter[0x215d8 - sizeof(TokenUpgradeBase)];
    RequestBodyWriter writer;
    unsigned char afterWriter[0x22668 - 0x215d8 - sizeof(RequestBodyWriter)];
    int desiredTokenType;
};
// src: TokenUpgradeRequest RTTI, the bound base constructor and its JSON field names.
TokenUpgradeRequest::TokenUpgradeRequest(const void* service, const void* session, const UpgradeDetails& details, int, const CbBase& callback)
    : TokenUpgradeBase(1, service, bnet_TokenUpgradeRequest_ENDPOINT, 1, callback, false),
      desiredTokenType(details.desiredTokenType)
{
    bnet_BaseHttpRequest_AddBNETorBEAMKey();
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddContentType("application/json");
    bnet_BaseHttpRequest_AddUserToken_User_bool(session, true);
    bnet_BaseHttpRequest_AddPlatform();
    writer.bnet_impl_JsonBuilder_ObjectBegin();
    writer.bnet_impl_JsonBuilder_AddKeyValue_char("desired_token_type", bnet_TokenUpgradeRequest_GetTokenTypeName(details.desiredTokenType));
    writer.bnet_impl_JsonBuilder_AddKeyValue_char("username", details.username);
    writer.bnet_impl_JsonBuilder_AddKeyValue_char("password", details.password);
    writer.bnet_impl_JsonBuilder_AddKeyValue_bnet_SecretQuestion("security_question", details.securityQuestion);
    writer.bnet_impl_JsonBuilder_AddKeyValue_char("security_answer", details.securityAnswer);
    writer.bnet_impl_JsonBuilder_ObjectEnd();
}
}

// @f4 0x1426c4110
namespace ns_bnet_TokenUpgradeRequest_dtor {
struct Member {
    ~Member();   // 0x14260c2a0
};

struct Base {
    virtual ~Base();   // 0x14260c030
};

struct HttpRequest : public Base {
    char unk08[0x215d0];
    Member m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest();
};

// src: PDB 1.10.155
HttpRequest::~HttpRequest() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace ns_bnet_TokenUpgradeRequest_dtor

// @f4 0x1426c4700
const char* bnet_BaseHttpRequest_GetAdditionalInfo(void*, int, void*);

const void* bnet_TokenUpgradeRequest_GetAdditionalInfo(void* apArg1, int apArg2, void* apArg3)
{
    bool is409 = false;
    switch (apArg2)
    {
    case 203:
        return "Possible causes:\012    - This login is valid but further actions are required from the client\012";
    case 400:
        return "Possible causes:\012    - Empty or malformed JSON request body\012    - Invalid security question/answer or password if requesting secure token\012";
    case 401:
        return "Possible causes:\012    - Invalid or missing X-Client-API-key header\012    - Invalid X-Access-Token header\012";
    case 404:
        return "Possible causes:\012    - No account found matching account ID\012    - Multiple accounts found matching account ID\012";
    case 409:
        is409 = true;
        break;
    }
    if (is409)
    {
        return "Possible causes:\012    - Error in credential parameters\012";
    }
    uint8_t* field = *(uint8_t**)((uint8_t*)apArg1 + 0x22648);
    if (field != 0)
    {
        return field + 0x258;
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(apArg1, apArg2, apArg3);
}

// @f4 0x1426c47c0
extern const char str_otp[];
extern const char str_empty[];

const char* bnet_TokenUpgradeRequest_GetTokenTypeName(int32_t securityType)
{
    switch (securityType)
    {
    case 0: return "basic";
    case 1: return "high-security";
    case 2: return "security-questions";
    case 3: return "grace-period";
    case 4: return "legal-document";
    case 5: return str_otp;
    case 6: return "undefined";
    default: return str_empty;
    }
}
