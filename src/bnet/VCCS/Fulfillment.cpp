// Functions of bnet/VCCS/Fulfillment in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <algorithm>
#include <cstring>
#include <memory>
#include <vector>
#include <type_traits>
#include <cstdint>
#include "BSSpinLock.h"

// @f4 0x142612380
void bnet_VCCS_Fulfillment_Entitlement_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_VCCS_Fulfillment_Entitlement_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_VCCS_Fulfillment_Entitlement_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x142612800
namespace ns_bnet_VCCS_Fulfillment_StatusStringToEnum {
int bnet_impl_StringUtil_AsciiCaseCompare(const char* str, const char* ref);

extern const char str_A[];
extern const char str_I[];
extern const char str_All[];

struct Match {
    int result;
    uint8_t matched;
};

struct Scratch {
    volatile int v;
    int a;
    int b;
    int c;
};

void* bnet_VCCS_Fulfillment_StatusStringToEnum(void* self, const char* ref)
{
    Match* match = (Match*)self;
    Scratch s;
    s.v = 0;
    int r;

    r = bnet_impl_StringUtil_AsciiCaseCompare(str_A, ref);
    if (r == 0) {
        match->matched = 1;
        (&match->result)[0] = r;
        return match;
    }

    r = bnet_impl_StringUtil_AsciiCaseCompare(str_I, ref);
    if (r == 0) {
        (&match->matched)[0] = 1;
        match->result = 1;
        return match;
    }

    r = bnet_impl_StringUtil_AsciiCaseCompare(str_All, ref);
    if (r == 0) {
        (&match->matched)[0] = 1;
        match->result = 2;
        return match;
    }

    match->matched = 0;
    return match;
}
}   // namespace ns_bnet_VCCS_Fulfillment_StatusStringToEnum

// @f4 0x1426128e0
namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlements_ExternalAuthInfo {
void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    void* value;
    ~AsyncOperationProxy();
};
}

extern void* (*bnet_impl_Memory_s_allocator)(size_t size);   // bnet allocator hook
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* memory);   // bnet free hook

// Empty tag object (no data).
struct Tag {
    char* bnet_GlobalInfo_GetProduct() const;
};

class UpdateFirstPartyEntitlementRequest {
public:
    UpdateFirstPartyEntitlementRequest(void* target, void* tag, unsigned int id, void* data, void* context, void* data2);
    static void* operator new(size_t size, void* memory) { return memory; }
    char storage[0x22668];
};

struct JobHolder {
    ~JobHolder()
    {
        if (destroy)
            destroy(object);
    }
    void* object;
    void (*destroy)(void*);
};

struct JobPtr {
    JobPtr(JobHolder&& other) : object(other.object), destroy(other.destroy)
    {
        other.object = 0;
        other.destroy = 0;
    }
    ~JobPtr()
    {
        if (destroy)
            destroy(object);
        object = 0;
    }
    void* object;
    void (*destroy)(void*);
};

struct Service {
    bnet::AsyncOperationProxy bnet_Network_Push(JobPtr&& job);
};

extern Service* bnet_g_bnet;

uint32_t bnet_GetCurrentPlatform();
void* bnet_User_GetSessionId(void* source);
JobHolder bnet_impl_UniquePtrFactory_Create_Fulfillment(UpdateFirstPartyEntitlementRequest* job);

bnet::AsyncOperationProxy bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlements_ExternalAuthInfo(void* source, void* data, void* data2)
{
    Tag tag;
    char* base = tag.bnet_GlobalInfo_GetProduct();
    void* context = base + 0xb0;
    uint32_t id = bnet_GetCurrentPlatform();
    void* target = bnet_User_GetSessionId(source);
    void* memory = bnet_impl_Memory_s_allocator(sizeof(UpdateFirstPartyEntitlementRequest));
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_Fulfillment(new (memory) UpdateFirstPartyEntitlementRequest(target, &tag, id, data, context, data2)));
}
}   // namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlements_ExternalAuthInfo

// @f4 0x142612a10
namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlements {
void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    void* value;
    ~AsyncOperationProxy();
};
}

extern void* (*bnet_impl_Memory_s_allocator)(size_t size);   // bnet allocator hook
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* memory);   // bnet free hook

// Empty tag object (no data).
struct Tag {
    char* bnet_GlobalInfo_GetProduct() const;
};

class Job_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor {
public:
    Job_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor(void* target, const Tag& tag, uint32_t id, void* context, void* data);
    static void* operator new(size_t size, void* memory) { return memory; }
    char storage[0x22668];
};

struct JobHolder {
    ~JobHolder()
    {
        if (destroy)
            destroy(object);
    }
    void* object;
    void (*destroy)(void*);
};

struct JobPtr {
    JobPtr(JobHolder&& other) : object(other.object), destroy(other.destroy)
    {
        other.object = 0;
        other.destroy = 0;
    }
    ~JobPtr()
    {
        if (destroy)
            destroy(object);
        object = 0;
    }
    void* object;
    void (*destroy)(void*);
};

struct Service {
    bnet::AsyncOperationProxy bnet_Network_Push(JobPtr&& job);
};

extern Service* bnet_g_bnet;

uint32_t bnet_GetCurrentPlatform();
void* bnet_User_GetSessionId(void* source);
JobHolder bnet_impl_UniquePtrFactory_Create_Fulfillment(Job_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor* job);

bnet::AsyncOperationProxy bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlements(void* source, void* data)
{
    Tag tag;
    char* base = tag.bnet_GlobalInfo_GetProduct();
    void* context = base + 0xb0;
    uint32_t id = bnet_GetCurrentPlatform();
    void* target = bnet_User_GetSessionId(source);
    void* memory = bnet_impl_Memory_s_allocator(sizeof(Job_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor));
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_Fulfillment(new (memory) Job_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest_ctor(target, tag, id, context, data)));
}
}   // namespace ns_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlements

// @f4 0x14268a8a0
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

// @f4 0x1426e2070
namespace ns_bnet_VCCS_Fulfillment_ItemDetailsTypeStringToEnum {
extern "C" int bnet_impl_StringUtil_AsciiCaseCompare(const char*, const char*);

struct Result {
    int value;
    uint8_t valid;
};

struct Scratch {
    volatile int v;
    int a;
    int b;
    int c;
};

void* bnet_VCCS_Fulfillment_ItemDetailsTypeStringToEnum(Result* result, const char* ref)
{
    Scratch scratch;
    scratch.v = 0;

    int cmp = bnet_impl_StringUtil_AsciiCaseCompare(ref, "ENTITLEMENT_BY_BUSINESS");
    if (cmp == 0) {
        result->valid = 1;
        (&result->value)[0] = cmp;
        return result;
    }

    cmp = bnet_impl_StringUtil_AsciiCaseCompare(ref, "ENTITLEMENT_BY_ID");
    if (cmp == 0) {
        result->valid = 1;
        (&result->value)[0] = 0;
        return result;
    }

    cmp = bnet_impl_StringUtil_AsciiCaseCompare(ref, "CURRENCY");
    if (cmp == 0) {
        result->valid = 1;
        (&result->value)[0] = 1;
        return result;
    }

    result->valid = 0;
    return result;
}
}   // namespace ns_bnet_VCCS_Fulfillment_ItemDetailsTypeStringToEnum
