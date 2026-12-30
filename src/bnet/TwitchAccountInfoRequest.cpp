// Functions of bnet/TwitchAccountInfoRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x14265db00
// src: RTTI (??_7TwitchAccountInfoRequest@bnet@@6B@; an HttpRequest<Callback<UniquePtr<TwitchAccountInfoResult>,
// HttpResponseInfo>> over BaseHttpRequest). Hands the "/accounts/me" path to the HttpRequest base (request kind 1),
// then fills the request.

struct CbBase;

namespace bnet
{
    class TwitchAccountInfoResult;
    class HttpResponseInfo;
    template <class T> class UniquePtr;
    template <class TResult, class TInfo> class Callback;

    class BaseHttpRequest;
    void bnet_BaseHttpRequest_AddBNETorBEAMKey(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddFingerprint(BaseHttpRequest* apThis);
    void bnet_BaseHttpRequest_AddUserToken_User(BaseHttpRequest* apThis, const char* apAccessToken);

    // "/accounts/me"
    extern const char* bnet_ENDPOINT_7;

    class __declspec(novtable) BaseHttpRequest
    {
    public:
        virtual ~BaseHttpRequest();
    };

    template <class TCallback>
    class __declspec(novtable) HttpRequest : public BaseHttpRequest
    {
    public:
        HttpRequest(unsigned int auiKind, const void* apSession, const void* apPath, unsigned int auiFlags,
            const CbBase& akCallback, bool abFlag);
    };

    class TwitchAccountInfoRequest : public HttpRequest<Callback<UniquePtr<TwitchAccountInfoResult>, HttpResponseInfo> >
    {
    public:
        TwitchAccountInfoRequest(const void* apSession, const char* apAccessToken, const CbBase& akCallback);
        virtual ~TwitchAccountInfoRequest();
    };

    TwitchAccountInfoRequest::TwitchAccountInfoRequest(const void* apSession, const char* apAccessToken,
        const CbBase& akCallback) :
        HttpRequest<Callback<UniquePtr<TwitchAccountInfoResult>, HttpResponseInfo> >(1, apSession, bnet_ENDPOINT_7, 0, akCallback, false)
    {
        bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
        bnet_BaseHttpRequest_AddFingerprint(this);
        bnet_BaseHttpRequest_AddUserToken_User(this, apAccessToken);
    }
}

// @f4 0x14265dd70
namespace ns_bnet_TwitchAccountInfoRequest_dtor {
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
}   // namespace ns_bnet_TwitchAccountInfoRequest_dtor

// @f4 0x14265e350
extern uint8_t str_Possible_causes_Invalid_or_missing_X_Cli_3;

struct GameData {
    uint8_t unk22648[0x258];
};

void* bnet_BaseHttpRequest_GetAdditionalInfo(void* gameData, int index);

void* bnet_TwitchAccountInfoRequest_GetAdditionalInfo(GameData* gameData, int index)
{
    if (index == 0x191)
        return &str_Possible_causes_Invalid_or_missing_X_Cli_3;

    void* result = *(void**)(gameData->unk22648 + 0x22648);
    if (result != 0)
        return (char*)result + 0x258;

    return bnet_BaseHttpRequest_GetAdditionalInfo(gameData, index);
}
