// Functions of bnet/Entitlements in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <vector>
#include <stdexcept>
#include <stddef.h>
#include <algorithm>
#include <cstring>
#include <string.h>
#include <utility>

// @f4 0x142606220
namespace ns_bnet_Entitlements_ConsumeMapping_Item {
extern "C" void* bnet_Entitlements_ConsumeMapping_int_char(void* a1, void* a2, int a3, int a4, void* a5);

struct Item
{
    char pad00[8];
    int field;
};

struct ZeroLocal
{
    volatile int value;
    char pad[12];
};

// src: PDB 1.10.155
void* bnet_Entitlements_ConsumeMapping_Item(void* a1, void* a2, Item* a3, void* a4)
{
    ZeroLocal zero;
    zero.value = 0;
    bnet_Entitlements_ConsumeMapping_int_char(a1, a2, a3->field, 0, a4);
    return a1;
}
}   // namespace ns_bnet_Entitlements_ConsumeMapping_Item

// @f4 0x142606250
namespace ns_bnet_Entitlements_ConsumeMapping_Item_char {
struct Buffer {
    const void* data;
    uint32_t size;
};

struct Handle {
    void* object;
    ~Handle();
};

Handle bnet_Entitlements_ConsumeMapping_int_char(void* owner, uint32_t size, void* context, void* callback);

Handle bnet_Entitlements_ConsumeMapping_Item_char(void* owner, const Buffer& buffer, void* context, void* callback)
{
    return bnet_Entitlements_ConsumeMapping_int_char(owner, buffer.size, context, callback);
}
}   // namespace ns_bnet_Entitlements_ConsumeMapping_Item_char

// @f4 0x142606280
namespace ns_bnet_Entitlements_ConsumeMapping_int {
struct RequestHandle
{
    void* request;
    ~RequestHandle();
};

RequestHandle bnet_Entitlements_ConsumeMapping_int_char(void* owner, uint32_t size, void* context, void* callback);

RequestHandle bnet_Entitlements_ConsumeMapping_int(void* owner, uint32_t size, void* callback)
{
    return bnet_Entitlements_ConsumeMapping_int_char(owner, size, 0, callback);
}
}   // namespace ns_bnet_Entitlements_ConsumeMapping_int

// @f4 0x1426062b0
namespace ns_bnet_Entitlements_ConsumeMapping_int_char {
// src: inferred bnet request helper 0x1426062b0
namespace bnet {
class AsyncOperationProxy {
public:
    void* a;
    void* b;
    void* c;
    void* d;
    ~AsyncOperationProxy();
};
}

namespace {
struct Temp {
    Temp() {}
};
}

namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest {
struct Holder {
    void* obj;
    void (*fn)(void*);
    Holder(void* p);
    ~Holder() { if (fn) fn(obj); obj = 0; }
};
}

extern "C" {
    extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long);
}

struct Global {
    bnet::AsyncOperationProxy bnet_Network_Push(const bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::Holder& r);
};
extern Global* bnet_g_bnet;

namespace bnet_Entitlements_ConsumeRequest_ctor {
struct Obj {
    Obj(void* b, const Temp& t, unsigned int c, void* d, void* e);
};
}

bnet::AsyncOperationProxy bnet_Entitlements_ConsumeMapping_int_char(void* b, unsigned int c, void* d, void* e)
{
    return bnet_g_bnet->bnet_Network_Push(
        bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::Holder(
            new (bnet_impl_Memory_s_allocator(0x22668)) bnet_Entitlements_ConsumeRequest_ctor::Obj(b, Temp(), c, d, e)));
}
}   // namespace ns_bnet_Entitlements_ConsumeMapping_int_char

// @f4 0x1426063d0
namespace ns_bnet_Entitlements_List {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t data[2];

    ~AsyncOperationProxy();
};
}

struct EmptyTag {
};

namespace bnet_Entitlements_ListRequest_ctor {
struct RequestObject {
    uint8_t storage[0x22668];

    void* operator new(size_t, void* memory) {
        return memory;
    }

    RequestObject(const void* requestData, const EmptyTag* tag, uint32_t flags, const void* callback);
};
}

namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest {
struct ScopedRequest {
    void* ptr;
    void (*deleter)(void*);

    ScopedRequest(bnet_Entitlements_ListRequest_ctor::RequestObject* obj);

    ~ScopedRequest() {
        if (deleter) {
            deleter(ptr);
        }
    }
};
}


struct FlowManager {
    bnet::AsyncOperationProxy bnet_Network_Push(const bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::ScopedRequest& request);
};

extern FlowManager* bnet_g_bnet;

bnet::AsyncOperationProxy bnet_Entitlements_List(const void* requestData, uint32_t flags, const void* callback) {
    EmptyTag tag;
    return bnet_g_bnet->bnet_Network_Push(
        bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::ScopedRequest(
            new (bnet_impl_Memory_s_allocator(sizeof(bnet_Entitlements_ListRequest_ctor::RequestObject)))
                bnet_Entitlements_ListRequest_ctor::RequestObject(requestData, &tag, flags, callback)));
}
}   // namespace ns_bnet_Entitlements_List

// @f4 0x142606490
namespace ns_bnet_Entitlements_Search {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_Entitlements_SearchRequest_ctor
    {
        struct Job
        {
            Job(const void* apArg1, Tag akTag, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_Entitlements_SearchRequest_ctor::Job;

    namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::JobPtr;

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData[4];
    };

    struct JobManager
    {
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy bnet_Entitlements_Search(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(apArg1, Tag(), apArg2, apArg3)));
}
}
}   // namespace ns_bnet_Entitlements_Search

// @f4 0x142671460
void bnet_Entitlements_Item_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_Entitlements_Item_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_Entitlements_Item_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x142671490
namespace ns_bnet_Entitlements_ListRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_Entitlements_ListRequest_scalar_deleting_dtor

// @f4 0x142673aa0
namespace ns_bnet_Entitlements_ConsumeRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_Entitlements_ConsumeRequest_scalar_deleting_dtor

// @f4 0x142674670
namespace ns_bnet_Entitlements_SearchRequest_scalar_deleting_dtor {
extern "C" {
    void operator_delete_BGSAIWorldLocation(void* p);
}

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

    virtual ~HttpRequest() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor(HttpRequest* p, unsigned int flags) {
    p->HttpRequest::~HttpRequest();
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(p);
    }
    return p;
}
}   // namespace ns_bnet_Entitlements_SearchRequest_scalar_deleting_dtor

// @f4 0x1426cbe20
extern const char str_empty[]; // ""

// The request: its name and arguments.
struct Request
{
    const char* name;
    void*       a;
    void**      out;
    void*       d;
};

void bnet_ConversionUtil_ConvertIntegerT_operator_call(Request* request, const char* text, void* b, void* extra);

void bnet_Entitlements_ConvertPlatformId(void* a, void* b, void** out, void* d)
{
    Request request;
    request.out = out;
    *out = NULL;
    request.name = "ConvertEntitlement-PlatformId";
    request.a = a;
    request.d = d;
    bnet_ConversionUtil_ConvertIntegerT_operator_call(&request, str_empty, b, NULL);
}

// @f4 0x1426cc240
void bnet_EntitlementsType_StatusStringToEnum(void* result, void* a, void* b, void* c, uint32_t d);

// Calls bnet_EntitlementsType_StatusStringToEnum with a zero last argument and returns the result.
void* bnet_Entitlements_ItemStatusStringToEnum(void* result, void* a, void* b, void* c)
{
    bnet_EntitlementsType_StatusStringToEnum(result, a, b, c, 0);
    return result;
}

// @f4 0x1426cf610
void bnet_EntitlementsType_BaseMapping_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_Entitlements_Mapping_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_EntitlementsType_BaseMapping_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
