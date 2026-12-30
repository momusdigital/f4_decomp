// Functions of bnet/VCCS/Catalog in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <memory>
#include <vector>
#include <type_traits>
#include <stdint.h>
#include <cstdint>
#include "shared/CbBase.h"

// @f4 0x1426133c0
namespace ns_bnet_VCCS_Catalog_GetItem_char {
namespace bnet {
class AsyncOperationProxy {
public:
    void* m0;
    void* m8;
    ~AsyncOperationProxy();
};
}

struct CbBase;

// src: the object whose address the request takes; its default construction needs no code
struct RequestContext
{
    RequestContext() {}
};

struct UniquePtr2
{
    void* ptr;
    void (*dtor)(void*);

    ~UniquePtr2()
    {
        if (dtor)
        {
            dtor(ptr);
        }
        ptr = 0;
    }
};

struct UniquePtr
{
    void* ptr;
    void (*dtor)(void*);

    UniquePtr(const UniquePtr2& other)
    {
        ptr = other.ptr;
        dtor = other.dtor;
        const_cast<UniquePtr2&>(other).ptr = 0;
        const_cast<UniquePtr2&>(other).dtor = 0;
    }

    ~UniquePtr()
    {
        if (dtor)
        {
            dtor(ptr);
        }
        ptr = 0;
    }
};

namespace bnet
{
    struct CatalogAddress
    {
        CatalogAddress() {}
    };

    namespace VCCS
    {
        class Catalog
        {
        public:
            class GetItemRequest
            {
            public:
                GetItemRequest(const void* data, const CatalogAddress& address, unsigned __int64 size, const CbBase& callback);
                // src: the game's class-specific placement forms of this class
                void* operator new(size_t size, void* p) { return p; }
            };

            // src: the operation maker of the catalog service (no symbol-map name)
            bnet::AsyncOperationProxy bnet_Network_Push(const UniquePtr& request);
        };
    }
}

// src: the game's global operator new, reached through its import slot
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern bnet::VCCS::Catalog* bnet_g_bnet;

// src: wraps a request in the unique pointer of the catalog service (no symbol-map name)
UniquePtr2 bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest(bnet::VCCS::Catalog::GetItemRequest* request);

// src: PC_PDB_2019 0x1426133c0 (no symbol-map name)
bnet::AsyncOperationProxy bnet_VCCS_Catalog_GetItem_char(const bnet::CatalogAddress& a, unsigned __int64 b, const CbBase& c)
{
    RequestContext context;
    // src: sizeof(bnet::VCCS::Catalog::GetItemRequest) in the game's build
    return bnet_g_bnet->bnet_Network_Push(UniquePtr(bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest(
        new ((*bnet_impl_Memory_s_allocator)(0x22668)) bnet::VCCS::Catalog::GetItemRequest(&context, a, b, c))));
}
}   // namespace ns_bnet_VCCS_Catalog_GetItem_char

// @f4 0x1426134b0
namespace ns_bnet_VCCS_Catalog_GetItem_char_IncludeFulfillmentsT {
// src: reasoned bnet request factory 0x1426134b0
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    class Job;

    struct Option
    {
        bool bValue;
    };

    namespace bnet_VCCS_Catalog_GetItemRequest_ctor_char_IncludeFulfillmentsT
    {
        struct Request
        {
            Request(Tag akTag, const void* apFirst, const void* apSecond, Option akOption, const void* apExtra);

            char data[0x22668];
        };
    }
    using bnet_VCCS_Catalog_GetItemRequest_ctor_char_IncludeFulfillmentsT::Request;

    namespace bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest
    {
        struct RequestPtr
        {
            RequestPtr(Request* apRequest);
            ~RequestPtr()
            {
                if (pDeleter)
                    pDeleter(pRequest);
                pRequest = 0;
            }

            Request* pRequest;
            void (*pDeleter)(Request*);
        };
    }
    using bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest::RequestPtr;

    struct JobPtr
    {
        JobPtr(RequestPtr&& arPtr) :
            pJob((Job*)arPtr.pRequest),
            pDeleter((void (*)(Job*))arPtr.pDeleter)
        {
            arPtr.pRequest = 0;
            arPtr.pDeleter = 0;
        }
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };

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
AsyncOperationProxy bnet_VCCS_Catalog_GetItem_char_IncludeFulfillmentsT(const void* apFirst, const void* apSecond, Option akOption, const void* apExtra)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(RequestPtr(new (bnet_impl_Memory_s_allocator(sizeof(Request))) Request(Tag(), apFirst, apSecond, akOption, apExtra))));
}
}
}   // namespace ns_bnet_VCCS_Catalog_GetItem_char_IncludeFulfillmentsT

// @f4 0x1426135b0
namespace ns_bnet_VCCS_Catalog_GetItem_char_CatalogId {
void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    void* value;
    ~AsyncOperationProxy();
};
}

extern void* (*bnet_impl_Memory_s_allocator)(size_t size);   // bnet allocator hook
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);   // bnet free hook

struct CbBase;

// Empty tag object (no data); its address is passed to the request.
struct Tag {
};

namespace bnet { namespace VCCS { namespace Catalog {
class GetItemRequest {
public:
    GetItemRequest(const void* tag, const char* id, unsigned int count, const CbBase& callback);
    static void* operator new(size_t size, void* memory) { return memory; }
    char storage[0x22668];
};
} } }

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

JobHolder bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest(bnet::VCCS::Catalog::GetItemRequest* request);

bnet::AsyncOperationProxy bnet_VCCS_Catalog_GetItem_char_CatalogId(const char* id, unsigned int count, const CbBase& callback)
{
    Tag tag;
    void* memory = bnet_impl_Memory_s_allocator(sizeof(bnet::VCCS::Catalog::GetItemRequest));
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest(new (memory) bnet::VCCS::Catalog::GetItemRequest(&tag, id, count, callback)));
}
}   // namespace ns_bnet_VCCS_Catalog_GetItem_char_CatalogId

// @f4 0x1426136a0
namespace ns_bnet_VCCS_Catalog_GetItem_CatalogId_IncludeFulfillmentsT {
// src: PC_PDB_2019 0x1426136a0

struct CbBase;

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet {
class AsyncOperationProxy {
public:
    void* unk00;
    AsyncOperationProxy(const AsyncOperationProxy& arOther);
    ~AsyncOperationProxy();
};

namespace VCCS {
namespace Catalog {
class GetItemRequest {
public:
    GetItemRequest(const void* apOwner, const char* apItemId, unsigned int auiCount, bool abFlag, const CbBase& arCallback);
    static void* operator new(size_t, void* apMem) { return apMem; }
    static void operator delete(void*, void*) {}
    char aRequestData[0x22668];
};
}
}
}

struct ItemRequestHolder {
    void* pObject;
    void (*pfnRelease)(void* apObject);
    ~ItemRequestHolder()
    {
        if (pfnRelease)
            pfnRelease(pObject);
        pObject = 0;
    }
};

struct RequestHolder {
    void* pObject;
    void (*pfnRelease)(void* apObject);
    RequestHolder(ItemRequestHolder&& arOther) : pObject(arOther.pObject), pfnRelease(arOther.pfnRelease)
    {
        arOther.pObject = 0;
        arOther.pfnRelease = 0;
    }
    ~RequestHolder()
    {
        if (pfnRelease)
            pfnRelease(pObject);
        pObject = 0;
    }
};

ItemRequestHolder bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest(bnet::VCCS::Catalog::GetItemRequest* apRequest);

class Context {
public:
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestHolder& arHolder);
};
extern Context* bnet_g_bnet;

struct OptionalBool {
    bool bValue;
    operator bool() const { return bValue; }
};

bnet::AsyncOperationProxy bnet_VCCS_Catalog_GetItem_CatalogId_IncludeFulfillmentsT(const char* apItemId, unsigned int auiCount, OptionalBool abFlag, const CbBase& arCallback)
{
    char kUnused;
    return bnet_g_bnet->bnet_Network_Push(RequestHolder(bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest(new (bnet_impl_Memory_s_allocator(sizeof(bnet::VCCS::Catalog::GetItemRequest))) bnet::VCCS::Catalog::GetItemRequest(&kUnused, apItemId, auiCount, abFlag, arCallback))));
}
}   // namespace ns_bnet_VCCS_Catalog_GetItem_CatalogId_IncludeFulfillmentsT

// @f4 0x1426137a0
namespace ns_bnet_VCCS_Catalog_GetItem_ItemId {
// src: reasoned bnet request factory 0x1426137a0
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    class Job;

    namespace bnet_VCCS_Catalog_GetItemRequest_ctor_ItemId
    {
        struct Request
        {
            Request(Tag akTag, int aiType, const void* apData);

            char data[0x22668];
        };
    }
    using bnet_VCCS_Catalog_GetItemRequest_ctor_ItemId::Request;

    namespace bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest
    {
        struct RequestPtr
        {
            RequestPtr(Request* apRequest);
            ~RequestPtr()
            {
                if (pDeleter)
                    pDeleter(pRequest);
                pRequest = 0;
            }

            Request* pRequest;
            void (*pDeleter)(Request*);
        };
    }
    using bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest::RequestPtr;

    struct JobPtr
    {
        JobPtr(RequestPtr&& arPtr) :
            pJob((Job*)arPtr.pRequest),
            pDeleter((void (*)(Job*))arPtr.pDeleter)
        {
            arPtr.pRequest = 0;
            arPtr.pDeleter = 0;
        }
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };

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
AsyncOperationProxy bnet_VCCS_Catalog_GetItem_ItemId(int aiType, const void* apData)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(RequestPtr(new (bnet_impl_Memory_s_allocator(sizeof(Request))) Request(Tag(), aiType, apData))));
}
}
}   // namespace ns_bnet_VCCS_Catalog_GetItem_ItemId

// @f4 0x142613880
namespace ns_bnet_VCCS_Catalog_GetItem_ItemId_IncludeFulfillmentsT {
namespace bnet {
class AsyncOperationProxy {
public:
    void* pData[4];
    ~AsyncOperationProxy();
};
}

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);


namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    class Job;

    namespace VCCS
    {
        namespace Catalog
        {
            struct GetItemFlag
            {
                bool bValue;
            };

            struct GetItemRequest
            {
                GetItemRequest(const void* apData, unsigned int auiType, bool abFlag, const CbBase& arCb);

                char data[0x22668];
            };
        }
    }

    namespace bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest
    {
        struct RequestPtr
        {
            RequestPtr(VCCS::Catalog::GetItemRequest* apRequest);
            ~RequestPtr()
            {
                if (pDeleter)
                    pDeleter(pRequest);
            }

            VCCS::Catalog::GetItemRequest* pRequest;
            void (*pDeleter)(VCCS::Catalog::GetItemRequest*);
        };
    }
    using bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest::RequestPtr;

    struct JobPtr
    {
        JobPtr(RequestPtr&& arPtr) :
            pJob((Job*)arPtr.pRequest),
            pDeleter((void (*)(Job*))arPtr.pDeleter)
        {
            arPtr.pRequest = 0;
            arPtr.pDeleter = 0;
        }
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };

    struct JobManager
    {
        bnet::AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

// src: reasoned (allocates bnet::VCCS::Catalog::GetItemRequest, wraps in RequestPtr/JobPtr, and queues on JobManager)
bnet::AsyncOperationProxy bnet_VCCS_Catalog_GetItem_ItemId_IncludeFulfillmentsT(unsigned int auiType, bnet::VCCS::Catalog::GetItemFlag akFlag, const CbBase& arCb)
{
    bnet::Tag kTag;
    return bnet_g_bnet->bnet_Network_Push(
        bnet::JobPtr(
            bnet::RequestPtr(
                new (bnet_impl_Memory_s_allocator(sizeof(bnet::VCCS::Catalog::GetItemRequest)))
                    bnet::VCCS::Catalog::GetItemRequest(&kTag, auiType, akFlag.bValue, arCb)
            )
        )
    );
}
}   // namespace ns_bnet_VCCS_Catalog_GetItem_ItemId_IncludeFulfillmentsT

// @f4 0x142613970
namespace ns_bnet_VCCS_Catalog_ListItems_char {
// src: RTTI (bnet::VCCS::Catalog::ListItemsRequest) and the string "/catalog/v4/catalog-item/list" in its constructor;
// reasoned name bnet::VCCS::Catalog::ListItems.
// Queues a Bethesda.net catalog item list request (0x22678 bytes) on the global job manager and returns its proxy.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Job;

    struct JobPtr
    {
        template <class P>
        JobPtr(P&& arOther) : pJob((Job*)arOther.pRequest), pDeleter((void (*)(Job*))arOther.pDeleter)
        {
            arOther.pRequest = 0;
            arOther.pDeleter = 0;
        }
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };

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

    namespace VCCS { namespace Catalog {
        // src: RTTI (bnet::VCCS::Catalog::ListItemsRequest)
        namespace bnet_VCCS_Catalog_ListItemsRequest_ctor_char
        {
            struct ListItemsRequest
            {
                ListItemsRequest(Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3);

                char data[0x22678];
            };
        }
        using bnet_VCCS_Catalog_ListItemsRequest_ctor_char::ListItemsRequest;

        namespace bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_ListItemsRequest
        {
            struct RequestPtr
            {
                RequestPtr(ListItemsRequest* apRequest);
                ~RequestPtr()
                {
                    if (pDeleter)
                        pDeleter(pRequest);
                    pRequest = 0;
                }

                ListItemsRequest* pRequest;
                void (*pDeleter)(ListItemsRequest*);
            };
        }
        using bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_ListItemsRequest::RequestPtr;
    }}
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet { namespace VCCS { namespace Catalog {

AsyncOperationProxy ListItems(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(RequestPtr(new (bnet_impl_Memory_s_allocator(sizeof(ListItemsRequest)))
        ListItemsRequest(Tag(), apArg1, apArg2, apArg3))));
}

}}}
}   // namespace ns_bnet_VCCS_Catalog_ListItems_char

// @f4 0x142613a60
namespace ns_bnet_VCCS_Catalog_ListItems_char_IncludeFulfillmentsT {
namespace bnet
{
    class AsyncOperationProxy
    {
     public:
        void* m_handle;
        ~AsyncOperationProxy();
    };

    class HttpResponseInfo;

    template <class TResult, class TError>
    class Callback;

    namespace VCCS
    {
        namespace Catalog
        {
            class PageInfo;
            class ListItemsResult;

            struct IncludeFulfillmentsT
            {
                uint8_t value;
            };
        }
    }
}

struct Tag
{
    Tag() {}
};

struct TempPtr
{
    void* obj;
    void (*fn)(void*);

    ~TempPtr()
    {
        if (fn)
        {
            fn(obj);
        }
    }
};

struct MovePtr
{
    void* obj;
    void (*fn)(void*);

    MovePtr(TempPtr&& other) : obj(other.obj), fn(other.fn)
    {
        other.obj = 0;
        other.fn = 0;
    }

    ~MovePtr()
    {
        if (fn)
        {
            fn(obj);
        }
        obj = 0;
    }
};

struct CatalogManager
{
    bnet::AsyncOperationProxy bnet_Network_Push(MovePtr&&);
};

extern "C" {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern CatalogManager* bnet_g_bnet;
}

struct bnet_VCCS_Catalog_ListItemsRequest_ctor_char_IncludeFulfillmentsT_
{
    uint8_t unk00[0x22678];

    bnet_VCCS_Catalog_ListItemsRequest_ctor_char_IncludeFulfillmentsT_(
        const Tag&,
        const char*,
        const bnet::VCCS::Catalog::PageInfo&,
        bnet::VCCS::Catalog::IncludeFulfillmentsT,
        const bnet::Callback<bnet::VCCS::Catalog::ListItemsResult, bnet::HttpResponseInfo>&);

    void* operator new(size_t, void* p)
    {
        return p;
    }

    void operator delete(void*, void*)
    {
    }
};

TempPtr bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_ListItemsRequest(bnet_VCCS_Catalog_ListItemsRequest_ctor_char_IncludeFulfillmentsT_*);

namespace bnet
{
    namespace VCCS
    {
        namespace Catalog
        {
            // src: PDB 1.10.155
            AsyncOperationProxy ListItems(
                const char* path,
                const PageInfo& pageInfo,
                IncludeFulfillmentsT includeFulfillments,
                const Callback<ListItemsResult, HttpResponseInfo>& callback)
            {
                return bnet_g_bnet->bnet_Network_Push(MovePtr(bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_ListItemsRequest(
                    new (bnet_impl_Memory_s_allocator(sizeof(bnet_VCCS_Catalog_ListItemsRequest_ctor_char_IncludeFulfillmentsT_)))
                        bnet_VCCS_Catalog_ListItemsRequest_ctor_char_IncludeFulfillmentsT_(Tag(), path, pageInfo, includeFulfillments, callback))));
            }
        }
    }
}
}   // namespace ns_bnet_VCCS_Catalog_ListItems_char_IncludeFulfillmentsT

// @f4 0x142613b60
namespace ns_bnet_VCCS_Catalog_ListItems_CatalogId {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Job;

    struct JobPtr
    {
        template <class P>
        JobPtr(P&& arOther) : pJob((Job*)arOther.pRequest), pDeleter((void (*)(Job*))arOther.pDeleter)
        {
            arOther.pRequest = 0;
            arOther.pDeleter = 0;
        }
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
            pJob = 0;
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };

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

    namespace VCCS { namespace Catalog {
        namespace bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId
        {
            struct CatalogRequest
            {
                CatalogRequest(Tag akTag, unsigned int auiArg1, const void* apArg2, const void* apArg3);

                char data[0x22678];
            };
        }

        namespace bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_ListItemsRequest
        {
            struct CatalogRequestPtr
            {
                CatalogRequestPtr(bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId::CatalogRequest* apRequest);
                ~CatalogRequestPtr()
                {
                    if (pDeleter)
                        pDeleter(pRequest);
                    pRequest = 0;
                }

                bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId::CatalogRequest* pRequest;
                void (*pDeleter)(bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId::CatalogRequest*);
            };
        }
    }}
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet { namespace VCCS { namespace Catalog {

AsyncOperationProxy ListItems(unsigned int auiArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_ListItemsRequest::CatalogRequestPtr(new (bnet_impl_Memory_s_allocator(sizeof(bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId::CatalogRequest)))
        bnet_VCCS_Catalog_ListItemsRequest_ctor_CatalogId::CatalogRequest(Tag(), auiArg1, apArg2, apArg3))));
}

}}}
}   // namespace ns_bnet_VCCS_Catalog_ListItems_CatalogId

// @f4 0x142613c50
namespace ns_bnet_VCCS_Catalog_ListItems_CatalogId_IncludeFulfillmentsT {
struct Items; // src: constructor symbol

namespace bnet
{
    class AsyncOperationProxy // src: catalog function symbols
    {
    public:
        ~AsyncOperationProxy();
    };

    namespace VCCS
    {
        namespace Catalog
        {
            struct IncludeFulfillmentsT // src: neighboring ListItems overload symbol
            {
                bool value;
            };

            class ListItemsRequest // src: RTTI
            {
            public:
                ListItemsRequest(void* context, int count, const Items& items, bool flag, void* options);
            };
        }
    }
}

using bnet::AsyncOperationProxy;
using bnet::VCCS::Catalog::ListItemsRequest;

// src: reasoned names for typed ownership with a type-erased deleter
template <class Request>
struct RequestOwner
{
    Request* request;
    void (*destroy)(void*);

    template <class OtherRequest>
    RequestOwner(RequestOwner<OtherRequest>&& source)
        : request(source.request), destroy(source.destroy)
    {
        source.request = nullptr;
        source.destroy = nullptr;
    }

    ~RequestOwner()
    {
        if (destroy)
            destroy(request);
        request = nullptr;
    }
};

// src: reasoned name for the service that dispatches the request
struct RequestDispatcher
{
    AsyncOperationProxy bnet_Network_Push(const RequestOwner<void>& request);
};

extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t size);
extern "C" RequestDispatcher* bnet_g_bnet;

RequestOwner<ListItemsRequest> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_ListItemsRequest(ListItemsRequest* request);

namespace bnet
{
    namespace VCCS
    {
        namespace Catalog
        {
            // src: reasoned overload name from the ListItemsRequest constructor and neighboring ListItems symbol
            AsyncOperationProxy ListItems(int count, const Items& items, IncludeFulfillmentsT includeFulfillments,
                                          void* options)
            {
                struct RequestContext {} context; // src: reasoned name for the constructor context
                const size_t requestSize = 0x22678;
                void* storage = bnet_impl_Memory_s_allocator(requestSize);
                return bnet_g_bnet->bnet_Network_Push(RequestOwner<void>(bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_ListItemsRequest(
                    new (storage) ListItemsRequest(&context, count, items, includeFulfillments.value, options))));
            }
        }
    }
}
}   // namespace ns_bnet_VCCS_Catalog_ListItems_CatalogId_IncludeFulfillmentsT

// @f4 0x14268ab80
namespace ns_bnet_VCCS_Catalog_BuildUrl_char {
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

// bnet::Optional<IncludeFulfillmentsT, 1>: a value and whether it is present.
struct OptionalBool
{
    bool value;
    bool present;
    OptionalBool(const OptionalBool&);
    ~OptionalBool()
    {
        if (present)
            present = false;
    }
};

namespace bnet
{
namespace VCCS
{
namespace Catalog
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CatalogItemFile
{
template <class Id>
Url BuildUrl(const char* itemExternalId, Id catalogId, OptionalBool includeFulfillments);

// src: PDB 1.10.155 0x14268ab80
template <>
Url BuildUrl<const char*&>(const char* itemExternalId, const char*& catalogId, OptionalBool includeFulfillments)
{
    Url url("/catalog/v4/catalog-item");
    if (includeFulfillments.present)
        bnet_Url_AppendQuery(&url, "include_fulfillments", includeFulfillments.value ? "true" : "false");
    bnet_Url_AppendQuery(&url, "catalog_item_external_id", itemExternalId);
    bnet_Url_AppendQuery(&url, "catalog_external_id", catalogId);
    return url;
}
}
}
}
}
}   // namespace ns_bnet_VCCS_Catalog_BuildUrl_char

// @f4 0x14268ac40
namespace ns_bnet_VCCS_Catalog_BuildUrl_bnet_VCCS_Catalog_CatalogId_char {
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

// bnet::Optional<IncludeFulfillmentsT, 1>: a value and whether it is present.
struct OptionalBool
{
    bool value;
    bool present;
    OptionalBool(const OptionalBool&);
    ~OptionalBool()
    {
        if (present)
            present = false;
    }
};

namespace bnet
{
namespace VCCS
{
namespace Catalog
{
enum CatalogId : int;
}
}
}

void bnet_VCCS_Catalog_AppendCatalogId(Url* url, bnet::VCCS::Catalog::CatalogId catalogId);

namespace bnet
{
namespace VCCS
{
namespace Catalog
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CatalogItemFile
{
template <class Id>
Url BuildUrl(const char* itemExternalId, Id catalogId, OptionalBool includeFulfillments);

// src: PDB 1.10.155 0x14268ac40
template <>
Url BuildUrl<CatalogId&>(const char* itemExternalId, CatalogId& catalogId, OptionalBool includeFulfillments)
{
    Url url("/catalog/v4/catalog-item");
    if (includeFulfillments.present)
        bnet_Url_AppendQuery(&url, "include_fulfillments", includeFulfillments.value ? "true" : "false");
    bnet_Url_AppendQuery(&url, "catalog_item_external_id", itemExternalId);
    bnet_VCCS_Catalog_AppendCatalogId(&url, catalogId);
    return url;
}
}
}
}
}
}   // namespace ns_bnet_VCCS_Catalog_BuildUrl_bnet_VCCS_Catalog_CatalogId_char

// @f4 0x14268c2d0
namespace ns_bnet_VCCS_Catalog_GetItemRequest_scalar_deleting_dtor {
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
}   // namespace ns_bnet_VCCS_Catalog_GetItemRequest_scalar_deleting_dtor

// @f4 0x14268c350
void bnet_VCCS_Catalog_Item_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_VCCS_Catalog_Item_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_VCCS_Catalog_Item_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x14268c820
namespace ns_bnet_VCCS_Catalog_BuildUrl {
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

// bnet::Optional<IncludeFulfillmentsT, 1>: a value and whether it is present.
struct OptionalBool
{
    bool value;
    bool present;
    OptionalBool(const OptionalBool&);
    ~OptionalBool()
    {
        if (present)
            present = false;
    }
};

namespace bnet
{
namespace VCCS
{
namespace Catalog
{
enum ItemId : int;
}
}
}

void bnet_VCCS_Catalog_AppendItemId(Url* url, bnet::VCCS::Catalog::ItemId itemId);

namespace bnet
{
namespace VCCS
{
namespace Catalog
{
// The original function is local to its source file; this namespace stands in for that file.
namespace CatalogItemFile
{
// src: PDB 1.10.155 0x14268c820
Url BuildUrl(ItemId itemId, OptionalBool includeFulfillments)
{
    Url url("/catalog/v4/catalog-item");
    if (includeFulfillments.present)
        bnet_Url_AppendQuery(&url, "include_fulfillments", includeFulfillments.value ? "true" : "false");
    bnet_VCCS_Catalog_AppendItemId(&url, itemId);
    return url;
}
}
}
}
}
}   // namespace ns_bnet_VCCS_Catalog_BuildUrl

// @f4 0x142690df0
namespace ns_bnet_VCCS_Catalog_ListItemsRequest_scalar_deleting_dtor {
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
}   // namespace ns_bnet_VCCS_Catalog_ListItemsRequest_scalar_deleting_dtor
