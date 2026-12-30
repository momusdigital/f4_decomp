// Functions of bnet/Ugc/ListPlatformsRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <memory>
#include <stdexcept>
#include <intrin.h>

// @f4 0x142633a70

struct RequestBase
{
    RequestBase(int kind, void* params, const char* path, int flags, void* context, bool retry);
    virtual ~RequestBase();
};

struct ListPlatformsRequest;
void bnet_BaseHttpRequest_AddBNETKey(ListPlatformsRequest* self);
void bnet_BaseHttpRequest_AddFingerprint(ListPlatformsRequest* self);

struct ListPlatformsRequest : RequestBase
{
    __forceinline ListPlatformsRequest(void* params, void* context)
        : RequestBase(6, params, "/ugc-static/list/platforms", 0, context, false)
    {
        bnet_BaseHttpRequest_AddBNETKey(this);
        bnet_BaseHttpRequest_AddFingerprint(this);
    }
    virtual ~ListPlatformsRequest();
};

// src: RTTI
ListPlatformsRequest* ListPlatformsRequest_ctor(ListPlatformsRequest* self, void* params, void* context)
{
    self->ListPlatformsRequest::ListPlatformsRequest(params, context);
    return self;
}


// @f4 0x142633c10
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
