// Functions of bnet/SessionAnonymousAccountCreateRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426c2760
// src: RTTI (??_7SessionAnonymousAccountCreateRequest@bnet@@6B@) + the "/create-anonymous-account" string.
// Builds the HTTP request that creates an anonymous Bethesda.net account: the JSON body carries the session's
// language and, when the session has one, its client id.

namespace bnet
{
    class Session;
    class AnonymousAccountCallback;

    struct SessionConfig
    {
        char unk000[0x1f8];
        char acClientId[0x40];  // 1f8
    };

    class JsonWriter;
    void bnet_impl_JsonBuilder_ObjectBegin(JsonWriter* apThis);                                         // begins the body object
    void bnet_impl_JsonBuilder_AddKeyValue_char(JsonWriter* apThis, const char* apName, const char* apValue); // adds a string member
    void bnet_impl_JsonBuilder_ObjectEnd(JsonWriter* apThis);                                         // ends the body object

    int bnet_GlobalInfo_GetLanguage(const Session* apSession);                     // the session's language id
    const char* bnet_LanguageEnumToString(int aeLanguage);                       // the language id's code
    const SessionConfig* bnet_GlobalInfo_GetProduct(const Session* apSession);    // the session's configuration

    class BaseHttpRequest;
    class HttpRequestAnonymousAccount_bnet_SessionTokenRequest_ctor;
    void bnet_BaseHttpRequest_AddPlatform(BaseHttpRequest* apThis);

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    class __declspec(novtable) HttpRequestAnonymousAccount_bnet_SessionTokenRequest_ctor : public BaseHttpRequest
    {
    public:
        HttpRequestAnonymousAccount_bnet_SessionTokenRequest_ctor(const Session* apSession, const char* apPath, const AnonymousAccountCallback& akCallback);

        char m_acRequest[0x215d8 - 0x8];
    };

    class SessionAnonymousAccountCreateRequest : public HttpRequestAnonymousAccount_bnet_SessionTokenRequest_ctor
    {
    public:
        SessionAnonymousAccountCreateRequest(const Session* apSession, const AnonymousAccountCallback& akCallback);
        virtual ~SessionAnonymousAccountCreateRequest();

        JsonWriter& Body() { return *(JsonWriter*)m_acBody; }

        char m_acBody[0x40];  // 215d8
    };

    SessionAnonymousAccountCreateRequest::SessionAnonymousAccountCreateRequest(const Session* apSession,
        const AnonymousAccountCallback& akCallback) :
        HttpRequestAnonymousAccount_bnet_SessionTokenRequest_ctor(apSession, "/create-anonymous-account", akCallback)
    {
        bnet_BaseHttpRequest_AddPlatform(this);
        bnet_impl_JsonBuilder_ObjectBegin(&Body());
        bnet_impl_JsonBuilder_AddKeyValue_char(&Body(), "language", bnet_LanguageEnumToString(bnet_GlobalInfo_GetLanguage(apSession)));
        if (bnet_GlobalInfo_GetProduct(apSession)->acClientId[0])
            bnet_impl_JsonBuilder_AddKeyValue_char(&Body(), "client_id", bnet_GlobalInfo_GetProduct(apSession)->acClientId);
        bnet_impl_JsonBuilder_ObjectEnd(&Body());
    }
}

// @f4 0x1426c2830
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
