// Functions of bnet/Ugc/ListProductsRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>

// @f4 0x1426358a0
struct Request;

void bnet_BaseHttpRequest_AddBNETKey(Request* request);
void bnet_HttpRequest_ctor_128_8(Request* request, int32_t method, void* client, const char* path, int32_t flags, void* callback, bool post);
void bnet_BaseHttpRequest_AddFingerprint(Request* request);

// src: RTTI ListProductsRequest
extern void* bnet_Ugc_ListProductsRequest_vftable[];

// A bnet web request.  src: reasoned name
struct Request {
    void** vtable;
    Request(int32_t method, void* client, const char* path, int32_t flags, void* callback, bool post)
    {
        bnet_HttpRequest_ctor_128_8(this, method, client, path, flags, callback, post);
    }
    ~Request();
};

// src: RTTI ListProductsRequest
struct ListProductsHead : Request {
    ListProductsHead(void* client, void* callback)
        : Request(6, client, "/ugc-static/list/products", 0, callback, false)
    {
        vtable = bnet_Ugc_ListProductsRequest_vftable;
    }
};

// src: RTTI ListProductsRequest
struct ListProductsRequest : Request {
    ListProductsRequest(void* client, void* callback);
};

ListProductsRequest::ListProductsRequest(void* client, void* callback)
    : Request(6, client, "/ugc-static/list/products", 0, callback, false)
{
    vtable = bnet_Ugc_ListProductsRequest_vftable;
    bnet_BaseHttpRequest_AddBNETKey(this);
    bnet_BaseHttpRequest_AddFingerprint(this);
}

// @f4 0x142635a30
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
