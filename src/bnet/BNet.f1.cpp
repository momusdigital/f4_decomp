// Functions of bnet/BNet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x1425b03d0
namespace ns_bnet_BNet_Initialize_ServerInfo_Allocator_Callback {
// src: reasoned from construction and forwarding of a request.
struct RequestContext
{
    ~RequestContext() { requestStorage[0] = '\0'; }

    uintptr_t requestKind;
    const void* requestData;
    const void* requestOptions;
    void* callback;
    void* callbackContext;
    uint64_t userData;
    char requestStorage[0x330];
};

RequestContext bnet_BNetOption_ctor_Allocator(const void* request, const void* options, unsigned int flags, bool asynchronous);

// src: reasoned from the one-byte dispatch status.
struct RequestStatus
{
    bool completed;
};

// src: reasoned from dispatching the request.
class RequestDispatcher
{
public:
    void bnet_BNet_Initialize_Allocator(int operation, void* result, const void* request, void* destination, void* completion,
                      const void* options, uint64_t userData, unsigned int flags, bool asynchronous);

private:
    void bnet_BNet_DoInitialize(int operation, void* result, void* destination, void* completion, RequestContext* context,
                      bool* completed);
};

void RequestDispatcher::bnet_BNet_Initialize_Allocator(int operation, void* result, const void* request, void* destination,
                                    void* completion, const void* options, uint64_t userData, unsigned int flags,
                                    bool asynchronous)
{
    RequestContext context = bnet_BNetOption_ctor_Allocator(request, options, flags, asynchronous);
    context.userData = userData;
    RequestStatus status = RequestStatus();
    bnet_BNet_DoInitialize(operation, result, destination, completion, &context, &status.completed);
}
}   // namespace ns_bnet_BNet_Initialize_ServerInfo_Allocator_Callback

// @f4 0x1425b04a0
namespace ns_bnet_BNet_Initialize_ServerInfo_Allocator_Callback_2 {
// src: reasoned from construction and forwarding of a request.
struct RequestContext
{
    ~RequestContext() { requestStorage[0] = '\0'; }

    uintptr_t requestKind;
    const void* requestData;
    const void* requestOptions;
    void* callback;
    void* callbackContext;
    uint64_t userData;
    char requestStorage[0x330];
};

RequestContext bnet_BNetOption_ctor_Allocator(const void* request, const void* options, unsigned int flags, bool asynchronous);

// src: reasoned from the one-byte dispatch status.
struct RequestStatus
{
    bool completed;
};

// src: reasoned from dispatching the request.
class RequestDispatcher
{
public:
    void bnet_BNet_Initialize_Allocator(int operation, void* result, const void* request, void* destination, void* completion,
                      const void* options, uint64_t userData, unsigned int flags, bool asynchronous);

private:
    void bnet_BNet_DoInitialize(int operation, void* result, void* destination, void* completion, RequestContext* context,
                      bool* completed);
};

void RequestDispatcher::bnet_BNet_Initialize_Allocator(int operation, void* result, const void* request, void* destination,
                                    void* completion, const void* options, uint64_t userData, unsigned int flags,
                                    bool asynchronous)
{
    RequestContext context = bnet_BNetOption_ctor_Allocator(request, options, flags, asynchronous);
    context.userData = userData;
    RequestStatus status = RequestStatus();
    bnet_BNet_DoInitialize(operation, result, destination, completion, &context, &status.completed);
}
}   // namespace ns_bnet_BNet_Initialize_ServerInfo_Allocator_Callback_2

// @f4 0x1425b0570
extern "C" {
    void* bnet_ServerInfo_ctor_char(void* dst, const char* host, uint16_t port) throw(...);
    void* bnet_Allocator_ctor_uint64(void* dst, void* allocFn, void* freeFn);
    void bnet_BNetOption_ctor_Allocator(void* dst, void* alloc, void* a3, uint32_t a4, uint8_t a5) throw(...);
    int bnet_BNet_DoInitialize(void* a1, uint32_t a2, void* arr, void* cb, void* a5, void* opt, uint8_t* a7) throw(...);
    bool bnet_DefaultAssertHandler(void* a1, void* a2);
}

namespace bnet {
struct Sub8 {
    int64_t f8;
    uint8_t f10;
    uint8_t pad[15];

    Sub8() : f8(-1), f10(0) {}
};

struct BaseCallback {
    virtual void v0() {}
    Sub8 s8;
    void* f20;
    int64_t f28;
    uint8_t pad30[8];
    void* f38;
    uint8_t f40;
    uint8_t pad41[0x207];
    void* f248;
    uint8_t f250;
    uint8_t pad251[0x1ff];

    BaseCallback() : s8() {
        for (int i = 0; i < 8; ++i) {
            reinterpret_cast<uint8_t*>(&f20)[i] = 0;
        }
        f28 = -1;
        f38 = 0;
        f40 = 0;
        f248 = 0;
        f250 = 0;
    }
    virtual ~BaseCallback() throw() {}
};

struct EmptyTerminationCB : public BaseCallback {
    EmptyTerminationCB() : BaseCallback() {}
    virtual ~EmptyTerminationCB() throw() {}
};

struct ServerInfo {
    struct UrlPort {
        uint8_t data[0x230];
        ~UrlPort();
    };
};

struct ServerInfoWrap {
    ServerInfo::UrlPort ports[0x14];
    uint8_t pad[0x10];
};

struct Allocator {
    void* allocFn;
    void* freeFn;
};

struct BNetOption {
    uint8_t pad0[0x28];
    bool (*cb)(void*, void*);
    uint8_t pad30[0x8];
    uint64_t q38;
    uint8_t pad40[0x100];
    uint64_t q140;
    uint8_t pad148[0xb8];
    uint8_t b200;
    uint8_t pad201[0x15f];

    BNetOption(Allocator* alloc) {
        void* a = bnet_Allocator_ctor_uint64(alloc, (void*)&malloc, (void*)&free);
        bnet_BNetOption_ctor_Allocator(this, a, 0, 4, 0);
    }
    BNetOption* setCb(bool (*fn)(void*, void*)) {
        cb = fn;
        return this;
    }
    ~BNetOption() {
        if (b200 && !b200) {
            q38 = 0;
        }
    }
};
}

static __forceinline int CallStart(void* a1, uint32_t a2, void* sv, void* cb, void* a5, bnet::BNetOption* opt) {
    uint8_t flag;
    memset(&flag, 0, sizeof(flag));
    return bnet_BNet_DoInitialize(a1, a2, sv, cb, a5, opt, &flag);
}

// Initializes BNet termination callback, server list, and option block, then runs the request helper.
// src: reasoned name
int BNetInitHelper(void* a1, uint32_t a2, const char* host, uint16_t port) {
    bnet::EmptyTerminationCB cb;
    bnet::ServerInfoWrap servers;
    void* sv = bnet_ServerInfo_ctor_char(&servers, host, port);
    bnet::Allocator alloc;
    return CallStart(a1, a2, sv, &cb, 0, bnet::BNetOption(&alloc).setCb(&bnet_DefaultAssertHandler));
}
