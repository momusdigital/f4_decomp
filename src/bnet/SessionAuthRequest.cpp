// Functions of bnet/SessionAuthRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426c2c90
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

class SessionAuthRequest : public SessionTokenRequest {
public:
    SessionAuthRequest(const void* apContext, const char* apUsername, const char* apPassword, const char* apClientId,
                       const char* apUnused, const CbBase& arCallback);
    virtual ~SessionAuthRequest();
};

}  // namespace bnet

bool bnet_BaseHttpRequest_HasBNETKey(bnet::SessionAuthRequest* apRequest);
void bnet_BaseHttpRequest_AddBEAMKey(bnet::SessionAuthRequest* apRequest);
void bnet_BaseHttpRequest_AddPlatform(bnet::SessionAuthRequest* apRequest);

// src: reasoned name 0x1426c2c90: the constructor that stores SessionAuthRequest's vftable (named in the shared map),
// shaped like its sibling SessionExternalAuthRequest's. It posts the username, password, client id and language to /login.
bnet::SessionAuthRequest::SessionAuthRequest(const void* apContext, const char* apUsername, const char* apPassword,
                                             const char* apClientId, const char* apUnused,
                                             const CbBase& arCallback)
    : SessionTokenRequest(apContext, "/login", arCallback) {
    if (!bnet_BaseHttpRequest_HasBNETKey(this) && *apClientId == '\0') {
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
    if (apClientId && *apClientId)
        bnet_impl_JsonBuilder_AddKeyValue_char(&rJson, "client_id", apClientId);
    bnet_impl_JsonBuilder_AddKeyValue_char(&rJson, "language", bnet_LanguageEnumToString(RemapCodes8And11(bnet_GlobalInfo_GetLanguage(apContext))));
    bnet_impl_JsonBuilder_ObjectEnd(&rJson);
}

// @f4 0x1426c2e10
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
