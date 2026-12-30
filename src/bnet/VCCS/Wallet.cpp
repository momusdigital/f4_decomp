// Functions of bnet/VCCS/Wallet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <utility>
#include <memory>
#include <vector>
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1426112b0
namespace ns_bnet_VCCS_Wallet_GetBalance_char {
namespace bnet {
class AsyncOperationProxy {
public:

    ~AsyncOperationProxy();
};
}

// What the factory hands back, before it becomes a plain request.
struct NewRequest
{
    void* object;
    void (*destroy)(void*);

    ~NewRequest()
    {
        if (destroy)
            destroy(object);
        object = nullptr;
    }
};

namespace bnet
{
    namespace VCCS
    {
        namespace Wallet
        {
            // src: RTTI
            class BalanceRequest
            {
            public:
                BalanceRequest(const void*, const void*, const void*, const void*, const void*);
            };
        }
    }

    // src: reasoned name for the type-erased request and its deleter
    class Request
    {
    public:
        Request(NewRequest&& other)
            : object(other.object), destroy(other.destroy)
        {
            other.object = nullptr;
            other.destroy = nullptr;
        }

        ~Request()
        {
            if (destroy)
                destroy(object);
            object = nullptr;
        }

    private:
        void* object;
        void (*destroy)(void*);
    };

    // src: reasoned names for the dispatch interface and its result


    class RequestDispatcher
    {
    public:
        bnet::AsyncOperationProxy bnet_Network_Push(Request&& request);
    };
}

// src: reasoned name for the constructor argument with no initialization
struct RequestContext
{
};

extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t);
extern "C" bnet::RequestDispatcher* bnet_g_bnet;

extern "C" unsigned int bnet_GetCurrentPlatform();
NewRequest bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_BalanceRequest(bnet::VCCS::Wallet::BalanceRequest* request);

// src: reasoned interpretation as the wallet balance request dispatcher
bnet::AsyncOperationProxy bnet_VCCS_Wallet_GetBalance_char(const void* account, const void* successCallback, const void* errorCallback)
{
    RequestContext context;
    const void* requestId = reinterpret_cast<const void*>(static_cast<uintptr_t>(bnet_GetCurrentPlatform()));
    return bnet_g_bnet->bnet_Network_Push(bnet::Request(std::move(bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_BalanceRequest(new (bnet_impl_Memory_s_allocator(0x22668)) bnet::VCCS::Wallet::BalanceRequest(
        account, &context, requestId, successCallback,
        errorCallback)))));
}
}   // namespace ns_bnet_VCCS_Wallet_GetBalance_char

// @f4 0x1426113c0
namespace ns_bnet_VCCS_Wallet_GetBalance_Currency {
namespace bnet {
class AsyncOperationProxy {
public:
    void* pSource;
    ~AsyncOperationProxy();
};
}

class Base
{
public:
    virtual ~Base();
};

struct Source;

// the value every factory of this unit returns; constructed by the manager


// allocation hooks of the library (malloc/free function pointers)
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct CbBase;

namespace bnet { namespace VCCS { namespace Wallet {
// the 0x22668-byte request object
class BalanceRequest : public Base
{
public:
    BalanceRequest(const void* a1, const void* a2, const void* a3, int a4, const CbBase& arCallback);
    ~BalanceRequest();

    char pad008[0x22668 - 8];
};
}}}

// owning pointer with a function deleter {object, deleter} (bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_PurchaseRequest = virtual dtor + bnet_impl_detail_ToValue_ctor_helper free);
// moved from, the source is cleared. The ctor stand-in in the map types the out flag as __int64, hence the cast.
template <class T>
struct OwnerPtr
{
    template <class U>
    OwnerPtr(OwnerPtr<U>&& arOther) : pObject(arOther.pObject), pfnDelete((void (*)(T*))arOther.pfnDelete) { arOther.pObject = 0; arOther.pfnDelete = 0; }
    OwnerPtr(OwnerPtr&& arOther) : pObject(arOther.pObject), pfnDelete(arOther.pfnDelete) { arOther.pObject = 0; arOther.pfnDelete = 0; }
    ~OwnerPtr() { if (pfnDelete) pfnDelete(pObject); pObject = 0; }

    T* pObject;
    void (*pfnDelete)(T*);
};

// bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_BalanceRequest: wraps a new request with its deleter
OwnerPtr<bnet::VCCS::Wallet::BalanceRequest> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_BalanceRequest(bnet::VCCS::Wallet::BalanceRequest* apObject);

unsigned int bnet_GetCurrentPlatform();

class Manager
{
public:
    bnet::AsyncOperationProxy bnet_Network_Push(OwnerPtr<Base>&& arObject);
};
extern Manager* bnet_g_bnet;

// src: unknown (no PDB entry) 0x1426113c0
bnet::AsyncOperationProxy bnet_VCCS_Wallet_GetBalance_Currency(const void* a1, int a2, const CbBase& arCallback)
{
    bool bResult;
    const void* pValue = (const void*)bnet_GetCurrentPlatform();
    return bnet_g_bnet->bnet_Network_Push(OwnerPtr<Base>(bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_BalanceRequest(new (bnet_impl_Memory_s_allocator(sizeof(bnet::VCCS::Wallet::BalanceRequest))) bnet::VCCS::Wallet::BalanceRequest(a1, &bResult, pValue, a2, arCallback))));
}
}   // namespace ns_bnet_VCCS_Wallet_GetBalance_Currency

// @f4 0x1426114d0
namespace ns_bnet_VCCS_Wallet_Purchase {
void operator delete(void*, void*) throw();


// src: reasoned from the stored resource and its cleanup function.
// What the factory hands back, before it becomes a plain request.
struct NewRequest
{
    void* object;
    void (*destroy)(void*);

    ~NewRequest()
    {
        if (destroy)
            destroy(object);
        object = nullptr;
    }
};

struct RequestOwner {
    void* request;
    void (*destroy)(void*);

    RequestOwner(NewRequest&& other) : request(other.object), destroy(other.destroy)
    {
        other.object = nullptr;
        other.destroy = nullptr;
    }

    ~RequestOwner()
    {
        if (destroy)
            destroy(request);
        request = nullptr;
    }
};

// src: reasoned from the result constructed by the request dispatcher.

// src: reasoned from the global request dispatcher.

namespace bnet {
class AsyncOperationProxy {
public:
    ~AsyncOperationProxy();
};
}

struct RequestDispatcher {
    bnet::AsyncOperationProxy bnet_Network_Push(RequestOwner&& request);
};

extern "C" {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern RequestDispatcher* bnet_g_bnet;
}

NewRequest bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_PurchaseRequest(void* request);

struct LocalC {
    LocalC(int64_t source, int64_t status, int flags, int64_t payload);

    static void* operator new(size_t, void* allocation) throw()
    {
        return allocation;
    }

};

// src: reasoned from the allocation and handoff of an owned request.
bnet::AsyncOperationProxy bnet_VCCS_Wallet_Purchase(void* source, int flags, void* payload)
{
    unsigned char status;
    return bnet_g_bnet->bnet_Network_Push(RequestOwner(std::move(bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_PurchaseRequest(
        new (bnet_impl_Memory_s_allocator(0x22668))
            LocalC(reinterpret_cast<int64_t>(source), reinterpret_cast<int64_t>(&status),
                flags, reinterpret_cast<int64_t>(payload))))));
}
}   // namespace ns_bnet_VCCS_Wallet_Purchase

// @f4 0x1426115c0
namespace ns_bnet_VCCS_Wallet_Purchase_char {
class Base;

// owning pointer with a function deleter {object, deleter}; moved from, the source is cleared.
template <class T>
struct OwnerPtr
{
    template <class U>
    OwnerPtr(OwnerPtr<U>&& arOther) : pObject(arOther.pObject), pfnDelete((void (*)(T*))arOther.pfnDelete) { arOther.pObject = 0; arOther.pfnDelete = 0; }
    OwnerPtr(OwnerPtr&& arOther) : pObject(arOther.pObject), pfnDelete(arOther.pfnDelete) { arOther.pObject = 0; arOther.pfnDelete = 0; }
    ~OwnerPtr() { if (pfnDelete) pfnDelete(pObject); pObject = 0; }

    T* pObject;
    void (*pfnDelete)(T*);
};

namespace bnet
{
class User
{
};
class HttpResponseInfo
{
};
class GlobalInfo
{
};

template <class T>
class UniquePtr
{
};

template <class Result, class Info>
class Callback
{
};

// src: PDB 1.10.155 the operation handle the request queue hands back
class AsyncOperationProxy
{
public:
    ~AsyncOperationProxy();

    void* pSource;
};

class Manager
{
public:
    AsyncOperationProxy bnet_Network_Push(OwnerPtr<Base>&& arRequest);
};

extern Manager* bnet_g_bnet;

namespace VCCS
{
struct Price
{
    typedef unsigned int Id;
};

class Wallet
{
public:
    class PurchaseResult
    {
    };

    static AsyncOperationProxy Purchase(User& arUser, Price::Id id, char* pch,
        Callback<UniquePtr<PurchaseResult>, HttpResponseInfo>& arCallback);
};
} // namespace VCCS
} // namespace bnet

extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// the 0x22668-byte request the factory builds (stand-in name bound in the symbol map)
class Base
{
public:
    virtual ~Base();
};

class LocalC : public Base
{
public:
    LocalC(__int64 a1, __int64 a2, int a3, __int64 a4, __int64 a5);
    ~LocalC();

    char pad008[0x22668 - 8];
};

// bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_PurchaseRequest: wraps a new object with its deleter (bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_PurchaseRequest)
OwnerPtr<LocalC> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_PurchaseRequest(LocalC* apObject);

// src: PDB 1.10.155
bnet::AsyncOperationProxy bnet::VCCS::Wallet::Purchase(bnet::User& arUser, bnet::VCCS::Price::Id id, char* pch,
    bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult>, bnet::HttpResponseInfo>& arCallback)
{
    bnet::GlobalInfo kInfo;
    return bnet::bnet_g_bnet->bnet_Network_Push(OwnerPtr<Base>(bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_PurchaseRequest(
        new (bnet_impl_Memory_s_allocator(sizeof(LocalC))) LocalC((__int64)&arUser, (__int64)&kInfo, id, (__int64)pch, (__int64)&arCallback))));
}
}   // namespace ns_bnet_VCCS_Wallet_Purchase_char

// @f4 0x1426116c0
namespace ns_bnet_VCCS_Wallet_UgcPurchase {
// The function keeps its placeholder name: no string or symbol names it.
// Creates a Bethesda.net object (0x2e0 bytes) owned by the global manager, hands a smart pointer to the
// manager's registry and returns a handle to the new object.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Interface;

    namespace bnet_impl_UniquePtrFactory_Create_bnet_Job
    {
        // Owning pointer handed to the registry by value.
        struct ObjectPtr
        {
            ObjectPtr(Interface* apObject);
            ObjectPtr(const ObjectPtr& arOther);
            ~ObjectPtr();
            void* pObject;
            void* pControl;
        };
    }
    using bnet_impl_UniquePtrFactory_Create_bnet_Job::ObjectPtr;

    struct ManagerBase
    {
        virtual ~ManagerBase();
    };

    struct Registry
    {
        virtual void Register(ObjectPtr apObject);
    };

    struct ContextBase
    {
        virtual ~ContextBase();
    };

    struct ManagerContext : ContextBase
    {
        Registry kRegistry;
    };

    struct HeapSource
    {
        void* pImpl;
    };

    struct Manager : ManagerBase, ManagerContext
    {
        char pad18[0x3b0 - 0x18];
        HeapSource kHeapSource;
    };

    struct Handle
    {
        void* pTarget;
    };

    struct Interface : Handle
    {
    };

    namespace bnet_AsyncOperationProxy_ctor_Observable
    {
        struct Result
        {
            Result(Handle* apHandle);
            Result(const Result& arOther);
            ~Result();
            void* pData;
            void* pControl;
        };
    }
    using bnet_AsyncOperationProxy_ctor_Observable::Result;

    struct Params
    {
        void* pFirst;
        void* pSecond;
    };

    namespace bnet_UgcMtxPurchaseFlow_ctor
    {
        struct Object : Interface
        {
            Object(const void* apArg1, const Tag& arTag, int aiValue, Params akParams, HeapSource* const& arHeapSource,
                   const void* apArg2);
            char data[0x120 - 8];
            Handle kHandle;
            char tail[0x2e0 - 0x128];
        };
    }
    using bnet_UgcMtxPurchaseFlow_ctor::Object;
}

extern bnet::Manager* bnet_g_bnet;

bnet::Result bnet_VCCS_Wallet_UgcPurchase(const void* apArg1, int aiValue, bnet::Params akParams, const void* apArg2)
{
    bnet::Tag kTag;
    bnet::HeapSource* pHeapSource = &bnet_g_bnet->kHeapSource;
    bnet::Object* pObject = new (bnet_impl_Memory_s_allocator(sizeof(bnet::Object))) bnet::Object(apArg1, kTag, aiValue, akParams, pHeapSource, apArg2);
    bnet::Registry& kRegistry = bnet_g_bnet->kRegistry;
    kRegistry.Register(pObject);
    return bnet::Result(pObject ? &pObject->kHandle : 0);
}
}   // namespace ns_bnet_VCCS_Wallet_UgcPurchase

// @f4 0x142685280
namespace ns_bnet_VCCS_Wallet_Balance_scalar_deleting_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void* block);
struct Object {
    char pad00[8];
    void* first;  // 08
    void* last;   // 10
    void* end;    // 18
};
void operator_delete_BGSAIWorldLocation(void* memory);

// Frees the object's block (through the function at 0x1465a34c0), freeing the object when flags bit 0 is set.
Object* bnet_VCCS_Wallet_Balance_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    if (object->first) {
        bnet_impl_detail_ToValue_ctor_helper_address(object->first);
        object->first = 0;
        object->last = 0;
        object->end = 0;
    }
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_bnet_VCCS_Wallet_Balance_scalar_deleting_dtor

// @f4 0x1426852d0
namespace ns_bnet_VCCS_Wallet_BalanceRequest_scalar_deleting_dtor {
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
}   // namespace ns_bnet_VCCS_Wallet_BalanceRequest_scalar_deleting_dtor

// @f4 0x142685630
namespace ns_bnet_VCCS_Wallet_BuildUrl_char {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor_char(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor_char(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace VCCS
{
namespace Wallet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace WalletBalanceFile
{
// src: PDB 1.10.155 0x142685630
Url BuildUrl(const char* currencyExternalId)
{
    Url url("/wallet/balance");
    bnet_Url_AppendQuery(&url, "currency_external_id", currencyExternalId);
    return url;
}
}
}
}
}
}   // namespace ns_bnet_VCCS_Wallet_BuildUrl_char

// @f4 0x142686340
namespace ns_bnet_VCCS_Wallet_PurchaseRequest_scalar_deleting_dtor {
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
}   // namespace ns_bnet_VCCS_Wallet_PurchaseRequest_scalar_deleting_dtor

// @f4 0x1426863c0
namespace ns_bnet_VCCS_Wallet_PurchaseResult_scalar_deleting_dtor {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);
extern void operator_delete_BGSAIWorldLocation(void* apBlock);

struct ManagedHandle {
    void* pValue;
    void (*pRelease)(void*);

    ~ManagedHandle() {
        if (pRelease) {
            pRelease(pValue);
        }
        pValue = 0;
    }
};

struct ManagedBuffer {
    void* pFirst;
    void* pLast;
    void* pEnd;

    ~ManagedBuffer() {
        if (pFirst) {
            bnet_impl_detail_ToValue_ctor_helper_address(pFirst);
            pFirst = 0;
            pLast = 0;
            pEnd = 0;
        }
    }
};

struct ManagedResource {
    ManagedHandle kHandle;
    ManagedBuffer kBuffer;

    ~ManagedResource() {}

    void* bnet_VCCS_Wallet_PurchaseResult_scalar_deleting_dtor(uint32_t auiFlags);
};

void* ManagedResource::bnet_VCCS_Wallet_PurchaseResult_scalar_deleting_dtor(uint32_t auiFlags) {
    this->~ManagedResource();
    if (auiFlags & 1) {
        operator_delete_BGSAIWorldLocation(this);
    }
    return this;
}
}   // namespace ns_bnet_VCCS_Wallet_PurchaseResult_scalar_deleting_dtor

// @f4 0x142686730
void bnet_impl_JsonBuilder_AddKeyValue_char(void*, const char*, void*);
void bnet_impl_JsonBuilder_AddKeyValue_bnet_VCCS_Price_Id(void*, const char*, int);

void bnet_VCCS_Wallet_FillBody(void* apArg1, int apArg2, void* apArg3)
{
    bnet_impl_JsonBuilder_AddKeyValue_bnet_VCCS_Price_Id(apArg1, "price_id", apArg2);
    bnet_impl_JsonBuilder_AddKeyValue_char(apArg1, "annotation", apArg3);
}
