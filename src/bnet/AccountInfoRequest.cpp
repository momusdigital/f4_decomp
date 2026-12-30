// Functions of bnet/AccountInfoRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include "shared/CbBase.h"

// @f4 0x1426604e0
extern const void* bnet_ENDPOINT_9;


void bnet_BaseHttpRequest_AddBNETorBEAMKey(void* request);
void bnet_BaseHttpRequest_AddFingerprint(void* request);
void bnet_BaseHttpRequest_AddUserToken_User(void* request, void* value);

namespace bnet {

class AccountInfoResult;

template <class T>
class UniquePtr;

class HttpResponseInfo;

template <class T, class U>
class Callback;

template <class T>
class HttpRequest {
public:
    HttpRequest(
        unsigned int method,
        const void* url,
        const void* host,
        unsigned int flags,
        const CbBase& callback,
        bool useCache);
    virtual ~HttpRequest();
};

class AccountInfoRequest
    : public HttpRequest<Callback<UniquePtr<AccountInfoResult>, HttpResponseInfo> > {
public:
    // src: RTTI 0x1426604e0
    AccountInfoRequest(
        const void* url,
        void* accountData,
        const CbBase& callback);
};

// src: RTTI 0x1426604e0
AccountInfoRequest::AccountInfoRequest(
    const void* url,
    void* accountData,
    const CbBase& callback)
    : HttpRequest<Callback<UniquePtr<AccountInfoResult>, HttpResponseInfo> >(
          1,
          url,
          bnet_ENDPOINT_9,
          0,
          callback,
          false) {
    bnet_BaseHttpRequest_AddBNETorBEAMKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken_User(this, accountData);
}

} // namespace bnet

// @f4 0x1426606b0
namespace ns_bnet_AccountInfoRequest_dtor {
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
}   // namespace ns_bnet_AccountInfoRequest_dtor

// @f4 0x142660c50
extern uint8_t str_Possible_causes_Invalid_or_missing_X_Cli_3;

struct GameData {
    uint8_t unk22648[0x258];
};

void* bnet_BaseHttpRequest_GetAdditionalInfo(void* gameData, int index);

void* bnet_AccountInfoRequest_GetAdditionalInfo(GameData* gameData, int index)
{
    if (index == 0x191)
        return &str_Possible_causes_Invalid_or_missing_X_Cli_3;

    void* result = *(void**)(gameData->unk22648 + 0x22648);
    if (result != 0)
        return (char*)result + 0x258;

    return bnet_BaseHttpRequest_GetAdditionalInfo(gameData, index);
}
