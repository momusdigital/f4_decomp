// Functions of bnet/Entitlements/SearchRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include "shared/BNetHttpResponse.h"

// @f4 0x142674510
namespace ns_bnet_Entitlements_SearchRequest_ctor {
struct CbBase;
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
RequestString bnet_Entitlements_EntitlementsUtil_BuildSearchUrl(const char*, const void*);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
namespace Entitlements { class Item; }
namespace _impl { template<class T> class Vector; }
typedef _impl::Vector<Entitlements::Item> Items;
typedef UniquePtr<Items> ItemsCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<ItemsCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase&, bool);
    virtual ~HttpRequest();
    void bnet_BaseHttpRequest_AddBNETKey();
    void bnet_BaseHttpRequest_AddFingerprint();
    void bnet_BaseHttpRequest_AddContentType(const char* contentType);
    void bnet_BaseHttpRequest_AddUserToken_User(const void* options);
};
typedef HttpRequest<Callback<ItemsCallbackValue,HttpResponseInfo> > ItemsRequestBase;
namespace Entitlements {
class SearchRequest : public ItemsRequestBase {
public:
    SearchRequest(const void* options, const void* service, const void* query, const CbBase& callback);
};

// src: bnet::Entitlements::SearchRequest RTTI and the bound HTTP base constructor.
SearchRequest::SearchRequest(const void* options, const void* service, const void* query, const CbBase& callback)
    : ItemsRequestBase(4, service, bnet_Entitlements_EntitlementsUtil_BuildSearchUrl("/entitlements/search", query).Data(), 0, callback, false)
{
    bnet_BaseHttpRequest_AddBNETKey();
    bnet_BaseHttpRequest_AddUserToken_User(options);
    bnet_BaseHttpRequest_AddFingerprint();
    bnet_BaseHttpRequest_AddContentType("application/json");
}
}
}
}   // namespace ns_bnet_Entitlements_SearchRequest_ctor

// @f4 0x1426746f0
namespace ns_bnet_Entitlements_SearchRequest_ApplyResponse {
struct BNetResponseData;

namespace bnet {
class BaseCallback;
template <class T>
class UniquePtr {
public:
    void* ptr;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}

typedef bnet::UniquePtr<bnet::BaseCallback> BNetResultPtr;

struct BNetEntitlementTmp {
    uint8_t raw[0x518];
    __forceinline BNetEntitlementTmp(BNetEntitlementTmp*& out);
    __forceinline ~BNetEntitlementTmp();
};

struct BNetVec {
    BNetEntitlementTmp* first;
    BNetEntitlementTmp* last;
    BNetEntitlementTmp* end;

    __forceinline void PushDefault();
    __forceinline BNetEntitlementTmp* Back() {
        BNetEntitlementTmp* p = last;
        p += -1;
        return p;
    }
};

struct BNetScopedData {
    BNetVec* ptr;
    void (*deleter)(void*);

    BNetScopedData(BNetVec* p);
    ~BNetScopedData() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct BNetErrorBuf {
    uint64_t f0;
    uint64_t f8;
    char msg[0x200];
};

struct BNetResponseData {
    uint8_t pad0[0x10];
    uint8_t hasData;
    uint8_t pad11[7];
    BNetScopedData data;
    uint64_t statusCode;
};

struct BNetJsonItem {
    uint8_t raw[0x48];
};

struct BNetJsonArray {
    uint8_t pad00[0x30];
    size_t count;
    BNetJsonItem* items;
};

struct BNetHandler {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bnet::UniquePtr<bnet::BaseCallback> MakeError(uint64_t errCode);
    virtual void v5();
    virtual void LogError(const char* msg);

    uint8_t pad[0x22648 - 8];
    BNetResponseData* result;

    bnet::UniquePtr<bnet::BaseCallback> HandleResponse(BNetHttpResponse* resp);
};

extern "C" {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
void __fastcall bnet_HttpRequest_SetResponseInfo_Vector(BNetHandler* self, BNetHttpResponse* resp);
uint32_t __fastcall bnet_HttpResponse_GetCode(BNetHttpResponse* resp);
uint64_t __fastcall bnet_StatusCodeToUslError(uint32_t status, uint32_t sub);
bool __fastcall bnet_HttpResponse_HasError(BNetHttpResponse* resp);
void* __fastcall bnet_HttpResponse_GetData(BNetHttpResponse* resp);
int __fastcall bnet_ElementNode_GetNode(void* json, const char* key, BNetJsonArray** outNode);
__declspec(noalias) void __fastcall bnet_impl_UniquePtrFactory_Create_Vector(BNetScopedData* self, void* ptr) throw(...);
BNetEntitlementTmp* __fastcall bnet_Entitlements_Item_ctor_2(BNetEntitlementTmp* self) throw(...);
void __fastcall std_vector_push_back_Entitlements_Item(BNetVec* vec, const BNetEntitlementTmp& item) throw(...);
void __fastcall bnet_Entitlements_Item_dtor(BNetEntitlementTmp* self);
void __fastcall bnet_Entitlements_Converter_ConvertItem(BNetJsonItem* src, void* dst, uint64_t* errCode, BNetErrorBuf* errBuf);
void __fastcall bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_Vector_Entitlements_Item(bnet::UniquePtr<bnet::BaseCallback>* out, BNetResponseData** src) throw(...);
}
template <class T>
inline bnet::UniquePtr<T>::UniquePtr(const bnet::UniquePtr<T>& other) {
    bnet_impl_UniquePtrFactory_StaticCast_BaseCallback_Vector_Entitlements_Item(this, (BNetResponseData**)&other);
}

__forceinline BNetEntitlementTmp::BNetEntitlementTmp(BNetEntitlementTmp*& out) {
    out = bnet_Entitlements_Item_ctor_2(this);
}

__forceinline BNetEntitlementTmp::~BNetEntitlementTmp() {
    bnet_Entitlements_Item_dtor(this);
}

__forceinline void BNetVec::PushDefault() {
    BNetEntitlementTmp* ptr;
    BNetEntitlementTmp tmp(ptr);
    std_vector_push_back_Entitlements_Item(this, *ptr);
}

inline BNetScopedData::BNetScopedData(BNetVec* p) {
    bnet_impl_UniquePtrFactory_Create_Vector(this, p);
}

static inline BNetVec* AllocVec() {
    void* mem = bnet_impl_Memory_s_allocator(sizeof(BNetVec));
    if (mem) {
        BNetVec* v = static_cast<BNetVec*>(mem);
        v->first = 0;
        v->last = 0;
        v->end = 0;
        return v;
    }
    return 0;
}

// Parses a BNet JSON response payload, logs errors on failure, and stores the parsed object in the result holder.
// src: reasoned name
bnet::UniquePtr<bnet::BaseCallback> BNetHandler::HandleResponse(BNetHttpResponse* resp) {
    bnet_HttpRequest_SetResponseInfo_Vector(this, resp);
    uint32_t status = resp->statusCode;
    uint32_t sub = bnet_HttpResponse_GetCode(resp);
    uint64_t errCode = bnet_StatusCodeToUslError(status, sub);
    if (bnet_HttpResponse_HasError(resp)) {
        return this->MakeError(errCode);
    }

    BNetJsonArray* node;
    if (bnet_ElementNode_GetNode(bnet_HttpResponse_GetData(resp), "platform.response", &node) != 0) {
        this->LogError("\"platform.response\" not found in Json");
        return this->MakeError(0x2000000000005ULL);
    }

    BNetScopedData holder(AllocVec());
    BNetVec* vec = holder.ptr;
    BNetJsonItem* cur = node->items;
    BNetJsonItem* end = cur + node->count;
    for (; cur != end; ++cur) {
        vec->PushDefault();
        uint64_t parseErr = 0;
        BNetErrorBuf errBuf;
        errBuf.f8 = 0;
        errBuf.msg[0] = 0;
        std::vector<BNetEntitlementTmp>* svec = reinterpret_cast<std::vector<BNetEntitlementTmp>*>(vec);
        bnet_Entitlements_Converter_ConvertItem(cur, &svec->back(), &parseErr, &errBuf);
        if (parseErr != 0) {
            this->LogError(errBuf.msg);
            return this->MakeError(parseErr);
        }
    }

    this->result->statusCode = errCode;
    BNetResponseData* res = this->result;
    res->hasData = 1;
    void (*tmpDel)(void*) = res->data.deleter;
    res->data.deleter = holder.deleter;
    holder.deleter = tmpDel;
    BNetVec* tmpPtr = res->data.ptr;
    res->data.ptr = vec;
    holder.ptr = tmpPtr;
    if (holder.deleter) {
        holder.deleter(holder.ptr);
    }
    holder.ptr = 0;
    return *reinterpret_cast<bnet::UniquePtr<bnet::BaseCallback>*>(&this->result);
}
}   // namespace ns_bnet_Entitlements_SearchRequest_ApplyResponse
