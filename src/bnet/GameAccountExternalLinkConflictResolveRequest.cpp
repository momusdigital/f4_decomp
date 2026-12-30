// Functions of bnet/GameAccountExternalLinkConflictResolveRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>

// @f4 0x1426c7a00
struct CbBase;

// src: RTTI
class JsonWriter
{
public:
    void BeginObject();

private:
    std::aligned_storage<8, 8>::type state;
};

// src: reasoned from the OAuth client identifier access
struct OAuthClientSettings
{
    std::aligned_storage<0x1f8, 8>::type settings;
    char clientId[1];
};

// src: reasoned from the empty message check and assignment
struct ErrorMessage
{
    char* buffer;
    size_t length;
    char firstCharacter;
};

// src: reasoned from the request's error message access
struct RequestError
{
    std::aligned_storage<0xc60, 8>::type details;
    ErrorMessage message;
};

namespace bnet
{
// src: reasoned from the selected and rejected token strings
class SessionToken;

// src: reasoned from the missing client identifier path
enum class RequestStatus : uint64_t
{
    MissingOAuthClientId = 0x1000000000002ULL
};

// src: RTTI
class SessionTokenRequest
{
public:
    SessionTokenRequest(const void* context, const void* endpoint,
                        const CbBase& callback);
    virtual ~SessionTokenRequest();

protected:
    std::aligned_storage<0x215d0, 8>::type requestState;
    JsonWriter json;
    std::aligned_storage<0x1068, 8>::type responseState;
    RequestError* error;
    std::aligned_storage<0x10, 8>::type resultState;
    RequestStatus status;
};

// src: RTTI
class GameAccountExternalLinkConflictResolveRequest : public SessionTokenRequest
{
public:
    GameAccountExternalLinkConflictResolveRequest(const void* context,
                                          const SessionToken& selectedToken,
                                          const SessionToken& rejectedToken,
                                          const CbBase& callback);
    virtual ~GameAccountExternalLinkConflictResolveRequest();
};
}

OAuthClientSettings* bnet_GlobalInfo_GetProduct(const void* context);
bool bnet_BaseHttpRequest_HasBNETKey(bnet::SessionTokenRequest* request);
void bnet_BaseHttpRequest_AddBEAMKey(bnet::SessionTokenRequest* request);
void bnet_BaseHttpRequest_AddPlatform(bnet::SessionTokenRequest* request);
const char* bnet_User_GetSessionId(const bnet::SessionToken& token);
void bnet_impl_JsonBuilder_AddKeyValue_char(JsonWriter* writer, const char* name, const char* value);
void bnet_impl_JsonBuilder_ObjectEnd(JsonWriter* writer);
size_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
void bnet_impl_detail_FixedString_Append_char_512_0_uint64(ErrorMessage* message, const char* text, size_t length);

// src: RTTI and the game account external link resolution endpoint
bnet::GameAccountExternalLinkConflictResolveRequest::GameAccountExternalLinkConflictResolveRequest(
    const void* context, const SessionToken& selectedToken, const SessionToken& rejectedToken,
    const CbBase& callback)
    : SessionTokenRequest(context, "/game-account/external-link/resolve", callback)
{
    const char* clientId = bnet_GlobalInfo_GetProduct(context)->clientId;
    if (!bnet_BaseHttpRequest_HasBNETKey(this) && !clientId[0])
    {
        status = RequestStatus::MissingOAuthClientId;
        ErrorMessage& message = error->message;
        if (!message.length)
        {
            message.length = 0;
            message.firstCharacter = '\0';
            const char* text = "Missing OAuth client id";
            bnet_impl_detail_FixedString_Append_char_512_0_uint64(&message, text, bnet_impl_StringUtil_CodePointLength_char(text));
        }
    }
    else
    {
        if (!bnet_BaseHttpRequest_HasBNETKey(this))
            bnet_BaseHttpRequest_AddBEAMKey(this);
        bnet_BaseHttpRequest_AddPlatform(this);
        json.BeginObject();
        bnet_impl_JsonBuilder_AddKeyValue_char(&json, "selected_token", bnet_User_GetSessionId(selectedToken));
        bnet_impl_JsonBuilder_AddKeyValue_char(&json, "rejected_token", bnet_User_GetSessionId(rejectedToken));
        if (clientId && clientId[0])
            bnet_impl_JsonBuilder_AddKeyValue_char(&json, "client_id", clientId);
        bnet_impl_JsonBuilder_ObjectEnd(&json);
    }
}

// @f4 0x1426c7b70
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
