// Functions of bnet/GameAccountAuthenticationRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>

// @f4 0x1426c7c50
struct CbBase;

class JsonWriter {
public:
    void BeginObject();
};

// A string with its characters in place: the length at +8 and room for 511 characters from +0x10.
struct FixedString512 {
    void* unk00;
    size_t uiLength;
    char acBuffer[0x200];

    void Clear() {
        uiLength = 0;
        acBuffer[0] = '\0';
    }
    void Assign(const char* apText);
};

size_t bnet_impl_StringUtil_CodePointLength_char(const char* apText);                                      // length of a C string (0 when empty)
void bnet_impl_detail_FixedString_Append_char_512_0_uint64(FixedString512* apString, const char* apText, size_t auiLength); // appends to a FixedString

inline void FixedString512::Assign(const char* apText) {
    Clear();
    bnet_impl_detail_FixedString_Append_char_512_0_uint64(this, apText, bnet_impl_StringUtil_CodePointLength_char(apText));
}

void bnet_impl_JsonBuilder_AddKeyValue_char(JsonWriter* apWriter, const char* apKey, const char* apValue);   // writes "key": "value"
void bnet_impl_JsonBuilder_ObjectEnd(JsonWriter* apWriter);
int bnet_GlobalInfo_GetLanguage(const void* apContext);       // the context's language
char* bnet_GlobalInfo_GetProduct(const void* apContext);     // the context's client settings
int RemapCodes8And11(int aiLanguage);
const char* bnet_LanguageEnumToString(int aiLanguage);      // the language's code

namespace bnet {

class SessionTokenRequest {
public:
    SessionTokenRequest(const void* apContext, const void* apPath, const CbBase& arCallback);
    virtual ~SessionTokenRequest();

protected:
    // Fields of the HTTP request base that this constructor uses; the layout before them is not known yet.
    JsonWriter& Json() { return *reinterpret_cast<JsonWriter*>(reinterpret_cast<char*>(this) + 0x215d8); }
    char* ResponseInfo() { return *reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0x22648); }
    uint64_t& Result() { return *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x22660); }
};

class GameAccountAuthenticationRequest : public SessionTokenRequest {
public:
    GameAccountAuthenticationRequest(const void* apContext, const char* apUsername, const char* apPassword,
                                     const char* apUnused, const CbBase& arCallback);
    virtual ~GameAccountAuthenticationRequest();
};

}  // namespace bnet

bool bnet_BaseHttpRequest_HasBNETKey(bnet::GameAccountAuthenticationRequest* apRequest);
void bnet_BaseHttpRequest_AddBEAMKey(bnet::GameAccountAuthenticationRequest* apRequest);
void bnet_BaseHttpRequest_AddPlatform(bnet::GameAccountAuthenticationRequest* apRequest);

// src: reasoned name 0x1426c7c50: the constructor that stores GameAccountAuthenticationRequest's vftable (named in the
// shared map), shaped like SessionAuthRequest's. It posts the username, password, the configured client id and the
// language to /game-account/login.
bnet::GameAccountAuthenticationRequest::GameAccountAuthenticationRequest(const void* apContext, const char* apUsername,
                                                                         const char* apPassword, const char* apUnused,
                                                                         const CbBase& arCallback)
    : SessionTokenRequest(apContext, "/game-account/login", arCallback) {
    if (!bnet_BaseHttpRequest_HasBNETKey(this) && reinterpret_cast<FixedString512*>(bnet_GlobalInfo_GetProduct(apContext) + 0x1e8)->uiLength == 0) {
        Result() = 0x1000000000002;
        if (reinterpret_cast<FixedString512*>(ResponseInfo() + 0xc60)->uiLength == 0)
            reinterpret_cast<FixedString512*>(ResponseInfo() + 0xc60)->Assign("Missing OAuth client id");
        return;
    }
    bnet_BaseHttpRequest_AddBEAMKey(this);
    bnet_BaseHttpRequest_AddPlatform(this);
    JsonWriter& rJson = Json();
    rJson.BeginObject();
    bnet_impl_JsonBuilder_AddKeyValue_char(&rJson, "username", apUsername);
    bnet_impl_JsonBuilder_AddKeyValue_char(&rJson, "password", apPassword);
    if (reinterpret_cast<FixedString512*>(bnet_GlobalInfo_GetProduct(apContext) + 0x1e8)->uiLength != 0)
        bnet_impl_JsonBuilder_AddKeyValue_char(&rJson, "client_id", reinterpret_cast<FixedString512*>(bnet_GlobalInfo_GetProduct(apContext) + 0x1e8)->acBuffer);
    bnet_impl_JsonBuilder_AddKeyValue_char(&rJson, "language", bnet_LanguageEnumToString(RemapCodes8And11(bnet_GlobalInfo_GetLanguage(apContext))));
    bnet_impl_JsonBuilder_ObjectEnd(&rJson);
}

// @f4 0x1426c7dd0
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
