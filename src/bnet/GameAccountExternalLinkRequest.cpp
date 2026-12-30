// Functions of bnet/GameAccountExternalLinkRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <ctype.h>
#include <stdint.h>

// @f4 0x1426c8150
struct CbBase;
struct WRef { void* p; };
struct ErrorText { char* data; size_t length; char local[16]; };
struct SessionError { char state[0xc60]; ErrorText message; };
bool bnet_BaseHttpRequest_HasBNETKey(void*);
size_t bnet_impl_StringUtil_CodePointLength_char(const char*);
void bnet_impl_detail_FixedString_Append_char_512_0_uint64(ErrorText*,const char*,size_t);
void bnet_BaseHttpRequest_AddBEAMKey(void*);
void bnet_BaseHttpRequest_AddPlatform(void*);
void bnet_impl_JsonBuilder_ObjectBegin(void*);
void bnet_impl_JsonBuilder_AddKeyValue_char(void*,const char*,const char*);
void bnet_impl_JsonBuilder_ObjectEnd(void*);
int bnet_GetUnlocalizedLanguage(int);
const char* bnet_LanguageEnumToString(int);
extern const char str_xb1[], str_ps4[], str_empty[];
struct ExternalCredentials { void* provider; unsigned scheme; const char* token; size_t length; const char* inlineMarker; size_t capacity; char inlineToken[16]; };
struct OptionalLanguage { int code; bool present; OptionalLanguage(const OptionalLanguage& other):code(other.code),present(other.present) {} ~OptionalLanguage() { if (present) present=false; } };
namespace bnet {
class SessionTokenRequest {
public:
    SessionTokenRequest(const void*,const void*,const CbBase&);
    virtual ~SessionTokenRequest();
protected:
    char requestData[0x215d0];
    char payload[0x1070];
    SessionError* error;
    char responseData[16];
    unsigned __int64 status;
};
// What 0x14264bc40 returns for the session: only its OAuth client id (a char array at +0x1f8) is read here.
struct SessionConfig { char pad[0x1f8]; char clientId[1]; };
SessionConfig* bnet_GlobalInfo_GetProduct(const void* session);
void bnet_BaseHttpRequest_AddUserToken_User(void* request, const void* extra);
extern const char str_Missing_OAuth_client_id[];          // "Missing OAuth client id"
extern const char str_game_account_external_link[];          // "/game-account/external-link"
extern unsigned char bnet_GameAccountExternalLinkRequest_vftable[];       // GameAccountExternalLinkRequest's vtable

// The external-link request: the external-login request's body plus a flag set when it is built, and an extra
// argument handed to 0x14267ebd0. The client id comes from the session instead of a parameter.
class LocalGameAccountExternalLinkRequest : public SessionTokenRequest {
public:
    LocalGameAccountExternalLinkRequest(const void* session, const void* extra, const ExternalCredentials& credentials, const void*, OptionalLanguage language, const CbBase& callback);
    bool built;
};
LocalGameAccountExternalLinkRequest::LocalGameAccountExternalLinkRequest(const void* session, const void* extra, const ExternalCredentials& credentials, const void*, OptionalLanguage language, const CbBase& callback)
: SessionTokenRequest(session,str_game_account_external_link,callback) {
    *(void**)this = bnet_GameAccountExternalLinkRequest_vftable;
    SessionConfig* config = bnet_GlobalInfo_GetProduct(session);
    const char* clientId = config->clientId;
    if (bnet_BaseHttpRequest_HasBNETKey(this) || *clientId) {
        built = true;
        bnet_BaseHttpRequest_AddBEAMKey(this);
        bnet_BaseHttpRequest_AddPlatform(this);
        bnet_BaseHttpRequest_AddUserToken_User(this, extra);
        WRef writer={payload};
        bnet_impl_JsonBuilder_ObjectBegin(writer.p);
        const char* scheme;
        switch(credentials.scheme) {
        case 0: scheme=str_xb1; break;
        case 1: scheme=str_ps4; break;
        case 2: scheme="steam"; break;
        case 3: scheme="google"; break;
        default: scheme=str_empty; break;
        }
        bnet_impl_JsonBuilder_AddKeyValue_char(writer.p,"scheme",scheme);
        bnet_impl_JsonBuilder_AddKeyValue_char(writer.p,"token",credentials.inlineMarker==credentials.token ? credentials.inlineToken : credentials.token);
        if (clientId && *clientId) bnet_impl_JsonBuilder_AddKeyValue_char(writer.p,"client_id",clientId);
        if (language.present) bnet_impl_JsonBuilder_AddKeyValue_char(writer.p,"language",bnet_LanguageEnumToString(bnet_GetUnlocalizedLanguage(language.code)));
        bnet_impl_JsonBuilder_ObjectEnd(writer.p);
    } else {
        status = 0x1000000000002ull;
        ErrorText& message=error->message;
        if (!message.length) {
            message.length=0;
            message.local[0]=0;
            bnet_impl_detail_FixedString_Append_char_512_0_uint64(&message,str_Missing_OAuth_client_id,bnet_impl_StringUtil_CodePointLength_char(str_Missing_OAuth_client_id));
        }
    }
}
}

// @f4 0x1426c8340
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
