// Functions of bnet/SessionResumeTokenRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <memory>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426dd6a0
namespace bnet {

struct HttpRequestBase_bnet_HttpRequest_ctor_FixedString_40
{
    HttpRequestBase_bnet_HttpRequest_ctor_FixedString_40(int kind, void* a, const char* path, int flag, void* extra, bool c);
    virtual void v0();
    virtual ~HttpRequestBase_bnet_HttpRequest_ctor_FixedString_40();
    char pad[0x215d8 - 8];
};

void bnet_BaseHttpRequest_AddBNETKey(void* r);
void bnet_BaseHttpRequest_AddFingerprint(void* r);
void bnet_BaseHttpRequest_AddUserToken_User(void* r, void* x);

// src: PC_PDB_2019 (vtable ??_7SessionResumeTokenRequest@bnet@@6B@)
struct SessionResumeTokenRequest : HttpRequestBase_bnet_HttpRequest_ctor_FixedString_40
{
    SessionResumeTokenRequest(void* a, void* b, void* extra);
    virtual void v0();
};

SessionResumeTokenRequest::SessionResumeTokenRequest(void* a, void* b, void* extra)
    : HttpRequestBase_bnet_HttpRequest_ctor_FixedString_40(2, a, "/get-login-token", 0, extra, false)
{
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
    bnet_BaseHttpRequest_AddUserToken_User(this, b);
}

}

// @f4 0x1426dd780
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
