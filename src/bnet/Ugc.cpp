// Functions of bnet/Ugc in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include <type_traits>
#include <stdarg.h>
#include <vector>
#include <xutility>
#include <cstdarg>
#include <memory>
#include <stdexcept>
#include <intrin.h>
#include <utility>
#include "shared/CbBase.h"

// @f4 0x1425e2a60
namespace ns_bnet_Ugc_AcknowledgeNotification {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_UgcNotificationAcknowledgeRequest_ctor
    {
        struct Job
        {
            Job(const void* apArg1, Tag akTag, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_UgcNotificationAcknowledgeRequest_ctor::Job;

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
AsyncOperationProxy bnet_Ugc_AcknowledgeNotification(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(apArg1, Tag(), apArg2, apArg3)));
}
}
}   // namespace ns_bnet_Ugc_AcknowledgeNotification

// @f4 0x1425e2b20
namespace ns_bnet_Ugc_AddReleaseNote {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;

    namespace bnet_UgcAddReleaseNoteRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const void* apArg2, int aiArg3, const void* apArg4);

            char data[0x22668];
        };
    }
    using bnet_UgcAddReleaseNoteRequest_ctor::Job;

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
AsyncOperationProxy bnet_Ugc_AddReleaseNote(Session* apSession, const void* apArg1, const void* apArg2, int aiArg3, const void* apArg4)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(apSession, Tag(), apArg1, apArg2, aiArg3, apArg4)));
}
}
}   // namespace ns_bnet_Ugc_AddReleaseNote

// @f4 0x1425e2bf0
namespace ns_bnet_Ugc_AddVideo {
struct _bnet_UgcAddVideoRequest_ctor;
struct _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest;
struct InitTag {
    InitTag() {}
};

namespace bnet {
class AsyncOperationProxy {
public:
    void* ptr;
    void (*deleter)(void*);
    ~AsyncOperationProxy();
};
}

struct ObjectManager {
    bnet::AsyncOperationProxy bnet_Network_Push(const _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest& handle);
};

extern "C" {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern ObjectManager* bnet_g_bnet;
}

void operator delete(void*, void*) throw();

struct _bnet_UgcAddVideoRequest_ctor {
    uint8_t data[0x22668];

    _bnet_UgcAddVideoRequest_ctor(void* a1, const InitTag& a2, void* a3, void* a4, void* a5);

    static void* operator new(size_t, void* p) {
        return p;
    }
};

struct _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest {
    void* ptr;
    void (*dtor)(void*);

    _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(_bnet_UgcAddVideoRequest_ctor* obj);
    ~_bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest() {
        if (dtor) {
            dtor(ptr);
        }
    }
};

// src: PC_PDB_2019 0x1425e2bf0
bnet::AsyncOperationProxy bnet_Ugc_AddVideo(void* a1, void* a2, void* a3, void* a4) {
    return bnet_g_bnet->bnet_Network_Push(
        _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(new (bnet_impl_Memory_s_allocator(sizeof(_bnet_UgcAddVideoRequest_ctor))) _bnet_UgcAddVideoRequest_ctor(a1, InitTag(), a2, a3, a4)));
}
}   // namespace ns_bnet_Ugc_AddVideo

// @f4 0x1425e2cd0
namespace ns_bnet_Ugc_Browse {
// src: string "/ugc-workshop/list" in 0x1425e2cd0
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
    };

    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

    struct OwnerBase
    {
        char header[0x1258];
    };
    struct OwnerContext
    {
        char context[0x60];
    };
    struct OwnerListener
    {
        void* listener;
    };
    struct Owner : public OwnerBase, public OwnerContext, public OwnerListener
    {
    };

    namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest
    {
        struct JobPtr
        {
            JobPtr(UgcBrowseRequest* apJob);
            ~JobPtr()
            {
                if (pDeleter)
                    pDeleter(pJob);
                pJob = 0;
            }

            UgcBrowseRequest* pJob;
            void (*pDeleter)(UgcBrowseRequest*);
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
    AsyncOperationProxy bnet_Ugc_Browse(void* apSession, Owner* apOwner, void* apCallback)
    {
        Tag kTag;
        return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(UgcBrowseRequest)))
            UgcBrowseRequest(apSession, &kTag, ("/ugc-workshop/list"), static_cast<OwnerListener*>(apOwner), apOwner,
                static_cast<OwnerContext*>(apOwner), apCallback)));
    }
}
}   // namespace ns_bnet_Ugc_Browse

// @f4 0x1425e2dc0
namespace ns_bnet_Ugc_Create {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_UgcCreationRequest_ctor
    {
        struct Job
        {
            Job(const void* apArg1, Tag akTag, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_UgcCreationRequest_ctor::Job;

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
AsyncOperationProxy bnet_Ugc_Create(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(apArg1, Tag(), apArg2, apArg3)));
}
}
}   // namespace ns_bnet_Ugc_Create

// @f4 0x1425e2e80
namespace ns_bnet_Ugc_Delete {
// src: string in the exe ("/ugc-content/remove"), reasoned name bnet::UgcContentRemove (0x1425e2e80)
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    namespace bnet_UgcArgLessRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const char* apPath, int aiMethod, const void* apArg2);

            char data[0x22668];
        };
    }
    using bnet_UgcArgLessRequest_ctor::Job;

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
AsyncOperationProxy bnet_Ugc_Delete(const SessionRef& arSession, const void* apArg1, const void* apArg2)
{
    Session* pSession = arSession.pSession;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(pSession, Tag(), apArg1, "/ugc-content/remove", 3, apArg2)));
}
}
}   // namespace ns_bnet_Ugc_Delete

// @f4 0x1425e3170
namespace ns_bnet_Ugc_DownloadPreview {
void operator delete(void*, void*) throw();

// src: symbol map for Source and Handle.
struct Source
{
    std::aligned_storage<0x2e8, 8>::type state;
};

class Handle
{
public:
    Handle(Source* source);
    ~Handle();

private:
    Source* source;
};

// src: reasoned names for the request interfaces and their shared context.
struct RequestContext
{
};

struct Submission;

class RequestClock
{
public:
    virtual void ReservedOperation0();
    virtual void ReservedOperation1();
    virtual void ReservedOperation2();
    virtual int64_t GetRequestTime();
};

class RequestQueue
{
public:
    virtual void Submit(const Submission& submission);
};

struct RequestServices
{
    void* serviceTable;
    RequestClock clock;
    RequestQueue queue;
    std::aligned_storage<0x398, 8>::type serviceState;
    RequestContext context;
};

// src: reasoned name for the request with the constructor at 0x14261f260.
class Request_bnet_FileDownloader_ctor
{
public:
    Request_bnet_FileDownloader_ctor(int64_t requestData, int64_t options, int64_t userData, int64_t callback,
        int64_t extraData, RequestContext* const& context, int64_t requestTime);

    void* operator new(size_t, void* storage)
    {
        return storage;
    }


    Source* GetSource()
    {
        return &source;
    }

private:
    std::aligned_storage<0x120, 8>::type requestState;
    Source source;
};

// src: reasoned name for the object passed to the submission queue.
struct Submission
{
    Submission(const Submission& other);

    Request_bnet_FileDownloader_ctor* request;
    void* ownership;
};

extern RequestServices* bnet_g_bnet;
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
Submission bnet_impl_UniquePtrFactory_Create_bnet_Job(Request_bnet_FileDownloader_ctor* request);

// src: reasoned signature for constructing, submitting and returning a request handle.
Handle bnet_Ugc_DownloadPreview(int64_t, int64_t requestData, int64_t callback, int64_t options,
    int64_t userData, int64_t extraData)
{
    RequestServices& services = *bnet_g_bnet;
    // Q14: Bind the clock before taking the address of the context.
    RequestClock& clock = services.clock;
    RequestContext* context = &services.context;
    const int64_t requestTime = clock.GetRequestTime();

    void* storage = bnet_impl_Memory_s_allocator(sizeof(Request_bnet_FileDownloader_ctor));
    Request_bnet_FileDownloader_ctor* request = new (storage) Request_bnet_FileDownloader_ctor(
        requestData, options, userData, callback, extraData, context, requestTime);

    RequestServices& submitServices = *bnet_g_bnet;
    RequestQueue& queue = submitServices.queue;
    // Q14: Form the submission before dispatching the queue operation.
    [&queue](const Submission& submission) { queue.Submit(submission); }(bnet_impl_UniquePtrFactory_Create_bnet_Job(request));

    return Handle(request ? request->GetSource() : nullptr);
}
}   // namespace ns_bnet_Ugc_DownloadPreview

// @f4 0x1425e3270
namespace ns_bnet_Ugc_EditContent {
struct _bnet_UgcEditRequest_ctor;
struct _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest;
struct InitTag {
    InitTag() {}
};


namespace bnet {
class AsyncOperationProxy {
public:
    void* ptr;
    void (*deleter)(void*);
    ~AsyncOperationProxy();
};
}

void operator delete(void*, void*) throw();

struct ObjectManager {
    bnet::AsyncOperationProxy bnet_Network_Push(const _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest& handle);
};

extern "C" {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern ObjectManager* bnet_g_bnet;
}

struct _bnet_UgcEditRequest_ctor {
    uint8_t data[0x22668];

    _bnet_UgcEditRequest_ctor(void* a1, const InitTag& a2, void* a3, void* a4, void* a5);

    static void* operator new(size_t, void* p) {
        return p;
    }
};

struct _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest {
    void* ptr;
    void (*dtor)(void*);

    _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(_bnet_UgcEditRequest_ctor* obj);
    ~_bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest() {
        if (dtor) {
            dtor(ptr);
        }
    }
};


// src: reasoned name 0x1425e3270
bnet::AsyncOperationProxy CreateAndRegisterObject(void* a1, void* a2, void* a3, void* a4) {
    return bnet_g_bnet->bnet_Network_Push(
        _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(new (bnet_impl_Memory_s_allocator(sizeof(_bnet_UgcEditRequest_ctor))) _bnet_UgcEditRequest_ctor(a1, InitTag(), a2, a3, a4)));
}
}   // namespace ns_bnet_Ugc_EditContent

// @f4 0x1425e3340
namespace ns_bnet_Ugc_Flag {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;

    namespace bnet_UgcFlagRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const void* apArg2, int aiArg3, const void* apArg4);

            char data[0x22668];
        };
    }
    using bnet_UgcFlagRequest_ctor::Job;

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
AsyncOperationProxy bnet_Ugc_Flag(Session* apSession, const void* apArg1, const void* apArg2, int aiArg3, const void* apArg4)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(apSession, Tag(), apArg1, apArg2, aiArg3, apArg4)));
}
}
}   // namespace ns_bnet_Ugc_Flag

// @f4 0x1425e3410
namespace ns_bnet_Ugc_Follow {
// src: string "/ugc-content/follow" in 0x1425e3410
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    namespace bnet_UgcArgLessRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const char* apPath, int aiMethod, const void* apArg2);

            char data[0x22668];
        };
    }
    using bnet_UgcArgLessRequest_ctor::Job;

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
AsyncOperationProxy bnet_Ugc_Follow(const SessionRef& arSession, const void* apArg1, const void* apArg2)
{
    Session* pSession = arSession.pSession;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(pSession, Tag(), apArg1, "/ugc-content/follow", 1, apArg2)));
}
}
}   // namespace ns_bnet_Ugc_Follow

// @f4 0x1425e3860
namespace ns_bnet_Ugc_GetDetailedContent {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_UgcContentRequest_ctor
    {
        struct Job
        {
            Job(const void* apArg1, Tag akTag, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_UgcContentRequest_ctor::Job;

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
AsyncOperationProxy bnet_Ugc_GetDetailedContent(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(apArg1, Tag(), apArg2, apArg3)));
}
}
}   // namespace ns_bnet_Ugc_GetDetailedContent

// @f4 0x1425e3960
namespace ns_bnet_Ugc_GetUploadDetails {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_UgcContentUploadDetailsRequest_ctor
    {
        struct Job
        {
            Job(const void* apArg1, Tag akTag, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_UgcContentUploadDetailsRequest_ctor::Job;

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
AsyncOperationProxy bnet_Ugc_GetUploadDetails(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(apArg1, Tag(), apArg2, apArg3)));
}
}
}   // namespace ns_bnet_Ugc_GetUploadDetails

// @f4 0x1425e3a40
namespace ns_bnet_Ugc_ListAuthoredContent_FixedVector {
// src: string "/ugc-content/list/me" in 0x1425e3a40
struct RequestOwner
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

struct AllocatorTag
{
    AllocatorTag() {}
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };
}

struct RequestManager
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner& a_request);
};

struct CbBase;

namespace bnet
{
    class User;

    class UgcListContentRequest
    {
    public:
        UgcListContentRequest(const void* a_user, const void* a_tag, const void* a_path, const CbBase& a_callback);
    };
}

struct MemoryFourArgs
{
    template <class T, class A, class B, class C, class D>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third, D a_fourth)
    {
        return ::new (a_memory) T(a_first, a_second, a_third, a_fourth);
    }
};

extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager* bnet_g_bnet;

RequestOwner bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListAuthoredContent_FixedVector(const bnet::User& a_user, const CbBase& a_callback)
{
    AllocatorTag tag;
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MemoryFourArgs::PlacementNew<bnet::UgcListContentRequest, const void*, const void*, const void*, const CbBase&>(bnet_impl_Memory_s_allocator(0x22668), &a_user, &tag, "/ugc-content/list/me", a_callback)));
}
}   // namespace ns_bnet_Ugc_ListAuthoredContent_FixedVector

// @f4 0x1425e3b00
namespace ns_bnet_Ugc_ListAuthoredContent_UgcBrowseSelfInfo {
void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t val;
    ~AsyncOperationProxy();
};
}

typedef void* (*BnetAllocFn)(size_t size);
typedef void (*BnetFreeFn)(void* ptr);
extern BnetAllocFn bnet_impl_Memory_s_allocator;

struct BrowseBase {
    uint8_t pad00[0x1258];
};

struct BrowseListener {
    uint8_t dummy;
};

struct BrowseCallback : BrowseBase, BrowseListener {};

namespace bnet_UgcBrowseRequest_ctor_detail {
struct UgcBrowseRequest {
    uint8_t data[0x22668];

    void* operator new(size_t, void* p) {
        return p;
    }

    UgcBrowseRequest(
        void* a1,
        void* a2,
        const char* endpoint,
        BrowseListener* listener,
        BrowseCallback* callback,
        void* reserved,
        void* userData);
};
}

namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest {
struct SmartPtr {
    void* ptr;
    void (*deleter)(void*);

    SmartPtr(void* p);
    ~SmartPtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};
}

struct RequestMgr {
    bnet::AsyncOperationProxy bnet_Network_Push(const bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::SmartPtr& sp);
};

extern RequestMgr* bnet_g_bnet;

bnet::AsyncOperationProxy bnet_Ugc_ListAuthoredContent_UgcBrowseSelfInfo(void* a1, BrowseCallback* callback, void* userData) {
    uint8_t tag;
    void* mem = bnet_impl_Memory_s_allocator(sizeof(bnet_UgcBrowseRequest_ctor_detail::UgcBrowseRequest));
    return bnet_g_bnet->bnet_Network_Push(
        bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::SmartPtr(
            new (mem) bnet_UgcBrowseRequest_ctor_detail::UgcBrowseRequest(
                a1, &tag, "/ugc-content/list/me", callback, callback, 0, userData)));
}
}   // namespace ns_bnet_Ugc_ListAuthoredContent_UgcBrowseSelfInfo

// @f4 0x1425e3be0
namespace ns_bnet_Ugc_ListBlacklistedContent {
// src: reasoned UgcListBlacklistedRequest wrapper 0x1425e3be0
struct RequestOwner
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };

    class Session
    {
    public:
        Session() {}
    };
    class BlacklistCallback;

    class UgcListBlacklistedRequest
    {
    public:
        UgcListBlacklistedRequest(const Session* a_session, const BlacklistCallback& a_callback);
    };

    namespace _impl
    {
        struct Memory
        {
            template <class T, class A, class B>
            static T* PlacementNew(void* a_memory, A a_first, B a_second)
            {
                return ::new (a_memory) T(a_first, a_second);
            }
        };
    }
}

struct RequestManager
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner& a_request);
};

extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager* bnet_g_bnet;

RequestOwner bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListBlacklistedContent(const bnet::BlacklistCallback& a_callback)
{
    bnet::Session session;
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet::_impl::Memory::PlacementNew<bnet::UgcListBlacklistedRequest, const bnet::Session*, const bnet::BlacklistCallback&>(bnet_impl_Memory_s_allocator(0x22668), &session, a_callback)));
}
}   // namespace ns_bnet_Ugc_ListBlacklistedContent

// @f4 0x1425e3c80
namespace ns_bnet_Ugc_ListCategories {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);


struct RequestTag
{
    uint8_t m_tag;
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* pImpl;
        ~AsyncOperationProxy();
    };

    class UgcListCategoriesRequest
    {
    public:
        UgcListCategoriesRequest(const void* apTag, bool abFlag, const CbBase& arCallback);

        uint8_t m_requestData[0x22668];
    };

    struct Ugc
    {
        static AsyncOperationProxy ListCategories(const CbBase& arCallback);
    };
}

namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest
{
    struct RequestPtr
    {
        void* pObj;
        void (*pDeleter)(void*);

        explicit RequestPtr(bnet::UgcListCategoriesRequest* apRequest);

        ~RequestPtr()
        {
            if (pDeleter)
            {
                pDeleter(pObj);
            }
        }
    };
}

class RequestDispatcher
{
public:
    bnet::AsyncOperationProxy bnet_Network_Push(const bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::RequestPtr& arRequest);
};

extern RequestDispatcher* bnet_g_bnet;

// src: reasoned from bnet::UgcListCategoriesRequest (0x14262f850)
bnet::AsyncOperationProxy bnet::Ugc::ListCategories(const CbBase& arCallback)
{
    RequestTag kTag;
    void* pMem = bnet_impl_Memory_s_allocator(sizeof(bnet::UgcListCategoriesRequest));
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::RequestPtr(new (pMem) bnet::UgcListCategoriesRequest(&kTag, false, arCallback)));
}
}   // namespace ns_bnet_Ugc_ListCategories

// @f4 0x1425e3d20
namespace ns_bnet_Ugc_ListCategoryCounts {
// src: RTTI UgcCategoryCountRequest in 0x1425e3d20
namespace bnet
{
    struct GlobalInfo
    {
    };

    struct HttpResponseInfo;

    template <class Result, class Response>
    struct Callback;

    extern void* (*bnet_impl_Memory_s_allocator)(size_t bytes);

    class bnet_UgcCategoryCountRequest_ctor_
    {
    public:
        bnet_UgcCategoryCountRequest_ctor_(const GlobalInfo& globalInfo, const char* category,
            Callback<bool, HttpResponseInfo>& callback);

        enum StorageSize
        {
            RequestStorageSize = 0x22668
        };
    };

    struct OwnedRequest
    {
        bnet_UgcCategoryCountRequest_ctor_* request;
        void (*destroy)(bnet_UgcCategoryCountRequest_ctor_* request);

        ~OwnedRequest()
        {
            if (destroy)
                destroy(request);
            request = 0;
        }
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

    private:
        void* requestState;
    };

    struct RequestDispatcher
    {
        AsyncOperationProxy bnet_Network_Push(OwnedRequest&& request);
    };

    extern RequestDispatcher* bnet_g_bnet;
    OwnedRequest bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet_UgcCategoryCountRequest_ctor_* request);

    AsyncOperationProxy bnet_Ugc_ListCategoryCounts(const char* category, Callback<bool, HttpResponseInfo>& callback)
    {
        GlobalInfo globalInfo;
        return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(
            new (bnet_impl_Memory_s_allocator(bnet_UgcCategoryCountRequest_ctor_::RequestStorageSize))
                bnet_UgcCategoryCountRequest_ctor_(globalInfo, category, callback)));
    }
}
}   // namespace ns_bnet_Ugc_ListCategoryCounts

// @f4 0x1425e3dd0
namespace ns_bnet_Ugc_ListContentByAuthorId {
// src: string "/ugc-workshop/list" in 0x1425e3dd0
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;

    namespace bnet_UgcBrowseRequest_ctor_UgcBrowseInfo
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const char* apPath, const void* apArg1, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_UgcBrowseRequest_ctor_UgcBrowseInfo::Job;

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
AsyncOperationProxy bnet_Ugc_ListContentByAuthorId(Session* apSession, const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(apSession, Tag(), "/ugc-workshop/list", apArg1, apArg2, apArg3)));
}
}
}   // namespace ns_bnet_Ugc_ListContentByAuthorId

// @f4 0x1425e3ea0
namespace ns_bnet_Ugc_ListContentByVccsEntitlementIds {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    namespace bnet_UgcListByEntitlementIdsRequest_ctor
    {
        struct Job
        {
            Job(Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3);

            char data[0x22668];
        };
    }
    using bnet_UgcListByEntitlementIdsRequest_ctor::Job;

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
AsyncOperationProxy bnet_Ugc_ListContentByVccsEntitlementIds(const void* apArg1, const void* apArg2, const void* apArg3)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(Tag(), apArg1, apArg2, apArg3)));
}
}
}   // namespace ns_bnet_Ugc_ListContentByVccsEntitlementIds

// @f4 0x1425e3f60
namespace ns_bnet_Ugc_ListContentByVccsEntitlementIds_User {
struct _bnet_UgcListByEntitlementIdsRequest_ctor_User;
struct _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest;
struct InitTag {
    InitTag() {}
};


namespace bnet {
class AsyncOperationProxy {
public:
    void* ptr;
    void (*deleter)(void*);
    ~AsyncOperationProxy();
};
}

void operator delete(void*, void*) throw();

struct ObjectManager {
    bnet::AsyncOperationProxy bnet_Network_Push(const _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest& handle);
};

extern "C" {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern ObjectManager* bnet_g_bnet;
}

struct _bnet_UgcListByEntitlementIdsRequest_ctor_User {
    uint8_t data[0x22668];

    _bnet_UgcListByEntitlementIdsRequest_ctor_User(void* a1, const InitTag& a2, void* a3, void* a4, void* a5);

    static void* operator new(size_t, void* p) {
        return p;
    }
};

struct _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest {
    void* ptr;
    void (*dtor)(void*);

    _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(_bnet_UgcListByEntitlementIdsRequest_ctor_User* obj);
    ~_bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest() {
        if (dtor) {
            dtor(ptr);
        }
    }
};


// src: reasoned name 0x1425e3f60
bnet::AsyncOperationProxy bnet_Ugc_ListContentByVccsEntitlementIds_User(void* a1, void* a2, void* a3, void* a4) {
    return bnet_g_bnet->bnet_Network_Push(
        _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(new (bnet_impl_Memory_s_allocator(sizeof(_bnet_UgcListByEntitlementIdsRequest_ctor_User))) _bnet_UgcListByEntitlementIdsRequest_ctor_User(a1, InitTag(), a2, a3, a4)));
}
}   // namespace ns_bnet_Ugc_ListContentByVccsEntitlementIds_User

// @f4 0x1425e4030
namespace ns_bnet_Ugc_ListCreationClubCategories {
extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
void operator delete(void*, void*) throw();


namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* pImpl;
        ~AsyncOperationProxy();
    };
}


struct RequestTag
{
    uint8_t unused;
};

namespace bnet
{
    class UgcListCategoriesRequest
    {
    public:
        static void* operator new(size_t, void* apMem)
        {
            return apMem;
        }


        UgcListCategoriesRequest(const void* apTag, bool abFlag, const CbBase& arCallback);

        uint8_t data[0x22668];
    };
}


namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest
{
    struct RequestPtr
    {
        void* pObj;
        void (*pDeleter)(void*);

        explicit RequestPtr(bnet::UgcListCategoriesRequest* apRequest);

        ~RequestPtr()
        {
            if (pDeleter)
            {
                pDeleter(pObj);
            }
        }
    };
}

class RequestDispatcher
{
public:
    bnet::AsyncOperationProxy bnet_Network_Push(const bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::RequestPtr& arRequest);
};

extern RequestDispatcher* bnet_g_bnet;

bnet::AsyncOperationProxy bnet_Ugc_ListCreationClubCategories(const CbBase& arCallback)
{
    RequestTag kTag;
    void* pMem = bnet_impl_Memory_s_allocator(sizeof(bnet::UgcListCategoriesRequest));
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::RequestPtr(new (pMem) bnet::UgcListCategoriesRequest(&kTag, true, arCallback)));
}
}   // namespace ns_bnet_Ugc_ListCreationClubCategories

// @f4 0x1425e40d0
namespace ns_bnet_Ugc_ListDlc {
// src: reasoned UgcListDlcRequest wrapper 0x1425e40d0
struct RequestOwner
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

struct AllocatorTag
{
    AllocatorTag() {}
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };
}

struct RequestManager
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner& a_request);
};

struct CbBase;

namespace bnet
{
    struct UgcListDlcRequest
    {
        UgcListDlcRequest(const void* a_tag, const CbBase& a_callback);
    };

    namespace _impl
    {
        struct Memory
        {
            template <class T, class A, class B>
            static T* PlacementNew(void* a_memory, A a_first, B a_second)
            {
                return ::new (a_memory) T(a_first, a_second);
            }
        };
    }
}

extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager* bnet_g_bnet;

RequestOwner bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListDlc(const CbBase& a_callback)
{
    AllocatorTag tag;
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet::_impl::Memory::PlacementNew<bnet::UgcListDlcRequest, const void*, const CbBase&>(bnet_impl_Memory_s_allocator(0x22668), &tag, a_callback)));
}
}   // namespace ns_bnet_Ugc_ListDlc

// @f4 0x1425e4170
namespace ns_bnet_Ugc_ListFeatured_ListFeaturedParams {
extern void* (*bnet_impl_Memory_s_allocator)(size_t aSize);
extern const char str_ugc_workshop_list_featured_mods[];

namespace bnet
{
    class Session
    {
    };

    struct UgcListFeaturedContentOptions;
    class UgcContentListCallback;

    class Request
    {
    public:
        virtual ~Request();

        static void* operator new(size_t, void* apMemory) { return apMemory; }
        static void operator delete(void*, void*) {}
    };

    class UgcListFeaturedContentRequest : public Request
    {
    public:
        UgcListFeaturedContentRequest(const Session* apSession, const char* apPath, const UgcListFeaturedContentOptions& arOptions, const UgcContentListCallback& arCallback);

        unsigned char pad08[0x22668 - 8];
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData;
    };
}

struct RequestHandle
{
    ~RequestHandle()
    {
        if (pfnDestroy)
        {
            pfnDestroy(pRequest);
        }
        pRequest = 0;
    }

    bnet::Request* pRequest;
    void (*pfnDestroy)(bnet::Request* apRequest);
};

RequestHandle bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet::Request* apRequest);

class RequestManager
{
public:
    bnet::AsyncOperationProxy bnet_Network_Push(RequestHandle&& arHandle);
};

extern RequestManager* bnet_g_bnet;

bnet::AsyncOperationProxy bnet_Ugc_ListFeatured_ListFeaturedParams(const bnet::UgcListFeaturedContentOptions& arOptions, const bnet::UgcContentListCallback& arCallback)
{
    bnet::Session session;
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(new (bnet_impl_Memory_s_allocator(sizeof(bnet::UgcListFeaturedContentRequest))) bnet::UgcListFeaturedContentRequest(&session, str_ugc_workshop_list_featured_mods, arOptions, arCallback)));
}
}   // namespace ns_bnet_Ugc_ListFeatured_ListFeaturedParams

// @f4 0x1425e4230
namespace ns_bnet_Ugc_ListFeatured {
// src: string "/ugc-workshop/list/featured-mods" in 0x1425e4230
struct RequestOwner
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };

    class Session
    {
    public:
        Session() {}
    };
    class UgcContentListCallback;

    class UgcListFeaturedContentRequest
    {
    public:
        UgcListFeaturedContentRequest(const Session* a_session, const char* a_path, const UgcContentListCallback& a_callback);
    };
}

struct RequestManager
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner& a_request);
};

struct MemoryThreeArgs
{
    template <class T, class A, class B, class C>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third)
    {
        return ::new (a_memory) T(a_first, a_second, a_third);
    }
};

extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager* bnet_g_bnet;

RequestOwner bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListFeatured(const bnet::UgcContentListCallback& a_callback)
{
    bnet::Session session;
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MemoryThreeArgs::PlacementNew<bnet::UgcListFeaturedContentRequest, const bnet::Session*, const char*, const bnet::UgcContentListCallback&>(bnet_impl_Memory_s_allocator(0x22668), &session, "/ugc-workshop/list/featured-mods", a_callback)));
}
}   // namespace ns_bnet_Ugc_ListFeatured

// @f4 0x1425e42d0
namespace ns_bnet_Ugc_ListFeaturedCreationClub_ListFeaturedParams {
extern "C" void* (*bnet_impl_Memory_s_allocator_global)(size_t aSize);

// src: string "/ugc-workshop/list/featured-cc-mods" in 0x1425e42d0
namespace bnet
{
    class Session
    {
    };

    struct UgcListFeaturedContentOptions;
    class UgcContentListCallback;

    class Request
    {
    public:
        virtual ~Request();

        static void* operator new(size_t, void* apMemory) { return apMemory; }
        static void operator delete(void*, void*) {}
    };

    class UgcListFeaturedContentRequest : public Request
    {
    public:
        UgcListFeaturedContentRequest(const Session* apSession, const char* apPath, const UgcListFeaturedContentOptions& arOptions, const UgcContentListCallback& arCallback);

        unsigned char pad08[0x22668 - 8];
    };

    class AsyncOperationProxy
    {
    public:
        ~AsyncOperationProxy();

        void* pData;
    };
}

struct RequestHandle
{
    ~RequestHandle()
    {
        if (pfnDestroy)
        {
            pfnDestroy(pRequest);
        }
        pRequest = 0;
    }

    bnet::Request* pRequest;
    void (*pfnDestroy)(bnet::Request* apRequest);
};

RequestHandle bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet::Request* apRequest);

class RequestManager
{
public:
    bnet::AsyncOperationProxy bnet_Network_Push(RequestHandle&& arHandle);
};

extern RequestManager* bnet_g_bnet_global;

bnet::AsyncOperationProxy bnet_Ugc_ListFeaturedCreationClub_ListFeaturedParams(const bnet::UgcListFeaturedContentOptions& arOptions, const bnet::UgcContentListCallback& arCallback)
{
    bnet::Session session;
    return bnet_g_bnet_global->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(new (bnet_impl_Memory_s_allocator_global(sizeof(bnet::UgcListFeaturedContentRequest))) bnet::UgcListFeaturedContentRequest(&session, "/ugc-workshop/list/featured-cc-mods", arOptions, arCallback)));
}
}   // namespace ns_bnet_Ugc_ListFeaturedCreationClub_ListFeaturedParams

// @f4 0x1425e4390
namespace ns_bnet_Ugc_ListFeaturedCreationClub {
// src: string "/ugc-workshop/list/featured-cc-mods" in 0x1425e4390
struct RequestOwner
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };

    class Session
    {
    public:
        Session() {}
    };
    class UgcContentListCallback;

    class UgcListFeaturedContentRequest
    {
    public:
        UgcListFeaturedContentRequest(const Session* a_session, const char* a_path, const UgcContentListCallback& a_callback);
    };
}

struct RequestManager
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner& a_request);
};

struct MemoryThreeArgs
{
    template <class T, class A, class B, class C>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third)
    {
        return ::new (a_memory) T(a_first, a_second, a_third);
    }
};

extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager* bnet_g_bnet;

RequestOwner bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListFeaturedCreationClub(const bnet::UgcContentListCallback& a_callback)
{
    bnet::Session session;
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MemoryThreeArgs::PlacementNew<bnet::UgcListFeaturedContentRequest, const bnet::Session*, const char*, const bnet::UgcContentListCallback&>(bnet_impl_Memory_s_allocator(0x22668), &session, "/ugc-workshop/list/featured-cc-mods", a_callback)));
}
}   // namespace ns_bnet_Ugc_ListFeaturedCreationClub

// @f4 0x1425e4430
namespace ns_bnet_Ugc_ListFeaturedCreationClub_User_ListFeaturedParams {
// src: string "/ugc-workshop/list/featured-cc-mods" in 0x1425e4430
namespace bnet
{
    template <class T> class UniquePtr
    {
    public:
        T* ptr;
        void (*release)(T*);

        ~UniquePtr()
        {
            if (release)
                release(ptr);
            ptr = 0;
        }
    };

    class Session;
    struct UgcListFeaturedContentOptions;
    class UgcContentListCallback;

    struct HttpRequestBase
    {
    };

    class AsyncOperationProxy
    {
    public:
        void* value;
        ~AsyncOperationProxy();
    };

    struct HttpClient
    {
        AsyncOperationProxy bnet_Network_Push(const UniquePtr<HttpRequestBase>& request);
    };

    extern void* (*bnet_impl_Memory_s_allocator)(size_t size);
    extern HttpClient* bnet_g_bnet;

    class UgcListFeaturedContentRequest : public HttpRequestBase
    {
    public:
        UgcListFeaturedContentRequest(const char* apEndpoint, const Session* apSession, const char* apPath,
                                      const UgcListFeaturedContentOptions& arOptions, const UgcContentListCallback& arCallback);
    };

    UniquePtr<HttpRequestBase> bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(UgcListFeaturedContentRequest* apRequest);

    class Session
    {
    public:
        Session() {}
    };

    AsyncOperationProxy bnet_Ugc_ListFeaturedCreationClub_User_ListFeaturedParams(const char* apEndpoint, const UgcListFeaturedContentOptions& arOptions, const UgcContentListCallback& arCallback)
    {
        Session session;
        return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(new (bnet_impl_Memory_s_allocator(0x22668)) UgcListFeaturedContentRequest(
            apEndpoint, &session, "/ugc-workshop/list/featured-cc-mods", arOptions, arCallback)));
    }
}
}   // namespace ns_bnet_Ugc_ListFeaturedCreationClub_User_ListFeaturedParams

// @f4 0x1425e44f0
namespace ns_bnet_Ugc_ListFeaturedCreationClub_User {
// src: string "/ugc-workshop/list/featured-cc-mods" in 0x1425e44f0
struct RequestOwner
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };

    class User;
    class Session
    {
    public:
        Session() {}
    };
    class UgcContentListCallback;

    class UgcListFeaturedContentRequest
    {
    public:
        UgcListFeaturedContentRequest(const char* a_user, const Session* a_tag, const char* a_path, const UgcContentListCallback& a_callback);
    };
}

struct RequestManager
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner& a_request);
};

struct MemoryFourArgs
{
    template <class T, class A, class B, class C, class D>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third, D a_fourth)
    {
        return ::new (a_memory) T(a_first, a_second, a_third, a_fourth);
    }
};

extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager* bnet_g_bnet;

RequestOwner bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListFeaturedCreationClub_User(const bnet::User& a_user, const bnet::UgcContentListCallback& a_callback)
{
    bnet::Session tag;
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MemoryFourArgs::PlacementNew<bnet::UgcListFeaturedContentRequest, const char*, const bnet::Session*, const char*, const bnet::UgcContentListCallback&>(bnet_impl_Memory_s_allocator(0x22668), reinterpret_cast<const char*>(&a_user), &tag, "/ugc-workshop/list/featured-cc-mods", a_callback)));
}
}   // namespace ns_bnet_Ugc_ListFeaturedCreationClub_User

// @f4 0x1425e45b0
namespace ns_bnet_Ugc_ListFollowed_FixedVector {
// src: string "/ugc-content/list/followed" in 0x1425e45b0
struct RequestOwner
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

struct AllocatorTag
{
    AllocatorTag() {}
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };
}

struct RequestManager
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner& a_request);
};

struct CbBase;

namespace bnet
{
    class User;

    class UgcListContentRequest
    {
    public:
        UgcListContentRequest(const void* a_user, const void* a_tag, const void* a_path, const CbBase& a_callback);
    };
}

struct MemoryFourArgs
{
    template <class T, class A, class B, class C, class D>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third, D a_fourth)
    {
        return ::new (a_memory) T(a_first, a_second, a_third, a_fourth);
    }
};

extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager* bnet_g_bnet;

RequestOwner bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListFollowed_FixedVector(const bnet::User& a_user, const CbBase& a_callback)
{
    AllocatorTag tag;
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MemoryFourArgs::PlacementNew<bnet::UgcListContentRequest, const void*, const void*, const void*, const CbBase&>(bnet_impl_Memory_s_allocator(0x22668), &a_user, &tag, "/ugc-content/list/followed", a_callback)));
}
}   // namespace ns_bnet_Ugc_ListFollowed_FixedVector

// @f4 0x1425e4670
namespace ns_bnet_Ugc_ListFollowed_UgcBrowseInfo {
// src: string in the exe ("/ugc-content/list/followed") in 0x1425e4670
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
    };

    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

    struct OwnerBase
    {
        char header[0x1258];
    };
    struct OwnerContext
    {
        char context[0x60];
    };
    struct OwnerListener
    {
        void* listener;
    };
    struct Owner : public OwnerBase, public OwnerContext, public OwnerListener
    {
    };

    namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest
    {
        struct JobPtr
        {
            JobPtr(UgcBrowseRequest* apJob);
            ~JobPtr()
            {
                if (pDeleter)
                    pDeleter(pJob);
                pJob = 0;
            }

            UgcBrowseRequest* pJob;
            void (*pDeleter)(UgcBrowseRequest*);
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
    AsyncOperationProxy bnet_Ugc_ListFollowed_UgcBrowseInfo(void* apSession, Owner* apOwner, void* apCallback)
    {
        Tag kTag;
        return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(UgcBrowseRequest)))
            UgcBrowseRequest(apSession, &kTag, ("/ugc-content/list/followed"), static_cast<OwnerListener*>(apOwner), apOwner,
                static_cast<OwnerContext*>(apOwner), apCallback)));
    }
}
}   // namespace ns_bnet_Ugc_ListFollowed_UgcBrowseInfo

// @f4 0x1425e4760
namespace ns_bnet_Ugc_ListFollowedAuthors {
// src: inferred bnet request helper 0x1425e4760
extern void* (*bnet_impl_Memory_s_allocator)(size_t auiSize);

struct EmptyArg {
    EmptyArg() {}
};

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t uiData;
    ~AsyncOperationProxy();
};
}

namespace bnet_UgcListFollowedAuthorRequest_ctor {
struct DerivedRequest {
    uint8_t ucData[0x22668];
    DerivedRequest(const void* apArg1, const EmptyArg& arArg3, const void* apArg2);
};
}

namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest {
struct ManagedPtr {
    void* pPtr;
    void (*pDeleter)(void*);

    explicit ManagedPtr(bnet_UgcListFollowedAuthorRequest_ctor::DerivedRequest* apReq);
    ~ManagedPtr() {
        if (pDeleter) {
            pDeleter(pPtr);
        }
        pPtr = 0;
    }
};
}

struct RequestManager {
    bnet::AsyncOperationProxy bnet_Network_Push(const bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::ManagedPtr& arReq);
};

extern RequestManager* bnet_g_bnet;

bnet::AsyncOperationProxy bnet_Ugc_ListFollowedAuthors(const void* apArg1, const void* apArg2) {
    return bnet_g_bnet->bnet_Network_Push(
        bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::ManagedPtr(
            new (bnet_impl_Memory_s_allocator(sizeof(bnet_UgcListFollowedAuthorRequest_ctor::DerivedRequest)))
                bnet_UgcListFollowedAuthorRequest_ctor::DerivedRequest(apArg1, EmptyArg(), apArg2)));
}
}   // namespace ns_bnet_Ugc_ListFollowedAuthors

// @f4 0x1425e4810
namespace ns_bnet_Ugc_ListNotification {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);

struct EmptyTag {
};

namespace bnet_UgcListNotificationRequest_ctor {
struct RequestObject {
    uint8_t storage[0x22668];

    void* operator new(size_t, void* memory) {
        return memory;
    }

    RequestObject(const void* requestData, const EmptyTag* tag, uint32_t flags, const void* callback);
};
}

void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t data[2];

    ~AsyncOperationProxy();
};
}

namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest {
struct ScopedRequest {
    void* ptr;
    void (*deleter)(void*);

    ScopedRequest(bnet_UgcListNotificationRequest_ctor::RequestObject* obj);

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

bnet::AsyncOperationProxy bnet_Ugc_ListNotification(const void* requestData, uint32_t flags, const void* callback) {
    EmptyTag tag;
    return bnet_g_bnet->bnet_Network_Push(
        bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::ScopedRequest(
            new (bnet_impl_Memory_s_allocator(sizeof(bnet_UgcListNotificationRequest_ctor::RequestObject)))
                bnet_UgcListNotificationRequest_ctor::RequestObject(requestData, &tag, flags, callback)));
}
}   // namespace ns_bnet_Ugc_ListNotification

// @f4 0x1425e48d0
namespace ns_bnet_Ugc_ListPlatforms {
// src: reasoned ListPlatformsRequest wrapper 0x1425e48d0
struct RequestOwner
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

struct AllocatorTag
{
    AllocatorTag() {}
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };
}

struct RequestManager
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner& a_request);
};

namespace bnet_Ugc_ListPlatformsRequest_ctor
{
    struct ListPlatformsRequest
    {
        ListPlatformsRequest(void* a_tag, void* a_callback);
    };
}

namespace bnet
{
    namespace _impl
    {
        struct Memory
        {
            template <class T>
            static T* PlacementNew(void* a_memory, void* a_tag, void* a_callback)
            {
                return ::new (a_memory) T(a_tag, a_callback);
            }
        };
    }
}

extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager* bnet_g_bnet;

RequestOwner bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListPlatforms(void* a_callback)
{
    AllocatorTag tag;
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet::_impl::Memory::PlacementNew<bnet_Ugc_ListPlatformsRequest_ctor::ListPlatformsRequest>(bnet_impl_Memory_s_allocator(0x22668), &tag, a_callback)));
}
}   // namespace ns_bnet_Ugc_ListPlatforms

// @f4 0x1425e4970
namespace ns_bnet_Ugc_ListProducts {
// src: reasoned ListProducts wrapper 0x1425e4970
struct RequestOwner
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

struct AllocatorTag
{
    AllocatorTag() {}
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };
}

struct RequestManager
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner& a_request);
};

struct ListProductsRequest
{
    ListProductsRequest(void* a_tag, void* a_callback);
};

namespace bnet
{
    namespace _impl
    {
        struct Memory
        {
            template <class T>
            static T* PlacementNew(void* a_memory, void* a_tag, void* a_callback)
            {
                return ::new (a_memory) T(a_tag, a_callback);
            }
        };
    }
}

extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager* bnet_g_bnet;

RequestOwner bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListProducts(void* a_callback)
{
    AllocatorTag tag;
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet::_impl::Memory::PlacementNew<ListProductsRequest>(bnet_impl_Memory_s_allocator(0x22668), &tag, a_callback)));
}
}   // namespace ns_bnet_Ugc_ListProducts

// @f4 0x1425e4a10
namespace ns_bnet_Ugc_ListSubscribed_FixedVector {
// src: string "/ugc-content/list/subscribe" in 0x1425e4a10
struct RequestOwner
{
    void* m_object;
    void (*m_deleter)(void*);
    ~RequestOwner()
    {
        if (m_deleter)
            m_deleter(m_object);
        m_object = 0;
    }
};

struct AllocatorTag
{
    AllocatorTag() {}
};

namespace bnet
{
    class AsyncOperationProxy
    {
    public:
        void* m_observer;
        ~AsyncOperationProxy();
    };
}

struct RequestManager
{
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestOwner& a_request);
};

struct CbBase;

namespace bnet
{
    class User;

    class UgcListContentRequest
    {
    public:
        UgcListContentRequest(const void* a_user, const void* a_tag, const void* a_path, const CbBase& a_callback);
    };
}

struct MemoryFourArgs
{
    template <class T, class A, class B, class C, class D>
    static T* PlacementNew(void* a_memory, A a_first, B a_second, C a_third, D a_fourth)
    {
        return ::new (a_memory) T(a_first, a_second, a_third, a_fourth);
    }
};

extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long a_size);
extern RequestManager* bnet_g_bnet;

RequestOwner bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(void* a_object);

bnet::AsyncOperationProxy bnet_Ugc_ListSubscribed_FixedVector(const bnet::User& a_user, const CbBase& a_callback)
{
    AllocatorTag tag;
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(MemoryFourArgs::PlacementNew<bnet::UgcListContentRequest, const void*, const void*, const void*, const CbBase&>(bnet_impl_Memory_s_allocator(0x22668), &a_user, &tag, "/ugc-content/list/subscribe", a_callback)));
}
}   // namespace ns_bnet_Ugc_ListSubscribed_FixedVector

// @f4 0x1425e4ad0
namespace ns_bnet_Ugc_ListSubscribed_UgcBrowseInfo {
// src: string in the exe ("/ugc-content/list/subscribe") in 0x1425e4ad0
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
    };

    class UgcBrowseRequest
    {
    public:
        UgcBrowseRequest(void* apSession, void* apTag, void* apPath, void* apListener, void* apOwner, void* apContext,
            void* apCallback);

        char data[0x22668];
    };

    struct OwnerBase
    {
        char header[0x1258];
    };
    struct OwnerContext
    {
        char context[0x60];
    };
    struct OwnerListener
    {
        void* listener;
    };
    struct Owner : public OwnerBase, public OwnerContext, public OwnerListener
    {
    };

    namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest
    {
        struct JobPtr
        {
            JobPtr(UgcBrowseRequest* apJob);
            ~JobPtr()
            {
                if (pDeleter)
                    pDeleter(pJob);
                pJob = 0;
            }

            UgcBrowseRequest* pJob;
            void (*pDeleter)(UgcBrowseRequest*);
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
    AsyncOperationProxy bnet_Ugc_ListSubscribed_UgcBrowseInfo(void* apSession, Owner* apOwner, void* apCallback)
    {
        Tag kTag;
        return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(UgcBrowseRequest)))
            UgcBrowseRequest(apSession, &kTag, ("/ugc-content/list/subscribe"), static_cast<OwnerListener*>(apOwner), apOwner,
                static_cast<OwnerContext*>(apOwner), apCallback)));
    }
}
}   // namespace ns_bnet_Ugc_ListSubscribed_UgcBrowseInfo

// @f4 0x1425e4bc0
namespace ns_bnet_Ugc_Rate {
void operator delete(void*, void*) throw();

namespace bnet {
class AsyncOperationProxy {
public:
    uint64_t val;
    ~AsyncOperationProxy();
};
}

typedef void* (*BnetAllocFn)(size_t size);
typedef void (*BnetFreeFn)(void* ptr);
extern BnetAllocFn bnet_impl_Memory_s_allocator;


namespace bnet_UgcRateRequest_ctor {
struct RequestObj {
    uint8_t data[0x22668];
    void* operator new(size_t, void* p) { return p; }
    RequestObj(void* context, void* tag, void* argument, int32_t id, void* options);
};
}

namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest {
struct SmartPtr {
    void* ptr;
    void (*deleter)(void*);

    SmartPtr(void* p);
    ~SmartPtr() {
        if (deleter) {
            deleter(ptr);
        }
    }
};
}

struct RequestMgr {
    bnet::AsyncOperationProxy bnet_Network_Push(const bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::SmartPtr& sp);
};

extern RequestMgr* bnet_g_bnet;

bnet::AsyncOperationProxy bnet_Ugc_Rate(void* context, void* argument, int32_t id, void* options) {
    uint8_t tag;
    void* mem = bnet_impl_Memory_s_allocator(sizeof(bnet_UgcRateRequest_ctor::RequestObj));
    return bnet_g_bnet->bnet_Network_Push(
        bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::SmartPtr(new (mem) bnet_UgcRateRequest_ctor::RequestObj(context, &tag, argument, id, options)));
}
}   // namespace ns_bnet_Ugc_Rate

// @f4 0x1425e4c90
namespace ns_bnet_Ugc_RefreshEntitlement {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    struct Arg
    {
        void* p0;
        void* p1;
    };

    namespace bnet_Ugc_RefreshEntitlementRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, Arg akArg, const void* apArg1);

            char data[0x22668];
        };
    }
    using bnet_Ugc_RefreshEntitlementRequest_ctor::Job;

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
AsyncOperationProxy bnet_Ugc_RefreshEntitlement(const SessionRef& arSession, const Arg* apArg, const void* apArg1)
{
    Session* pSession = arSession.pSession;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(pSession, Tag(), *apArg, apArg1)));
}
}
}   // namespace ns_bnet_Ugc_RefreshEntitlement

// @f4 0x1425e4d60
namespace ns_bnet_Ugc_RemoveReleaseNote {
struct _bnet_UgcRemoveReleaseNoteRequest_ctor;
struct _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest;
struct InitTag {
    InitTag() {}
};


namespace bnet {
class AsyncOperationProxy {
public:
    void* ptr;
    void (*deleter)(void*);
    ~AsyncOperationProxy();
};
}

void operator delete(void*, void*) throw();

struct ObjectManager {
    bnet::AsyncOperationProxy bnet_Network_Push(const _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest& handle);
};

extern "C" {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern ObjectManager* bnet_g_bnet;
}

struct _bnet_UgcRemoveReleaseNoteRequest_ctor {
    uint8_t data[0x22668];

    _bnet_UgcRemoveReleaseNoteRequest_ctor(void* a1, const InitTag& a2, void* a3, void* a4, void* a5);

    static void* operator new(size_t, void* p) {
        return p;
    }
};

struct _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest {
    void* ptr;
    void (*dtor)(void*);

    _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(_bnet_UgcRemoveReleaseNoteRequest_ctor* obj);
    ~_bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest() {
        if (dtor) {
            dtor(ptr);
        }
    }
};


// src: reasoned name 0x1425e4d60
bnet::AsyncOperationProxy bnet_Ugc_RemoveReleaseNote(void* a1, void* a2, void* a3, void* a4) {
    return bnet_g_bnet->bnet_Network_Push(
        _bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(new (bnet_impl_Memory_s_allocator(sizeof(_bnet_UgcRemoveReleaseNoteRequest_ctor))) _bnet_UgcRemoveReleaseNoteRequest_ctor(a1, InitTag(), a2, a3, a4)));
}
}   // namespace ns_bnet_Ugc_RemoveReleaseNote

// @f4 0x1425e4e30
namespace ns_bnet_Ugc_ReplaceImage {
namespace bnet {
class AsyncOperationProxy {
public:
    void* pData[4];
    ~AsyncOperationProxy();
};
}

// The function keeps its placeholder name: no string or symbol names it.
// Queues a Bethesda.net request job (0x22680 bytes) on the global job manager and returns its handle.
// The job and job-pointer constructors are unnamed in the symbol map, so their classes sit in FUN_<address> namespaces.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    namespace bnet_UgcImageUploadRequest_ctor
    {
        // The request job; its constructor is unnamed in the symbol map.
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3,
                const void* apArg4, const void* apArg5, const void* apArg6);

            char data[0x22680];
        };
    }
    using bnet_UgcImageUploadRequest_ctor::Job;

    // Owning job pointer with its deleter function.
    namespace bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest
    {
    struct JobPtr
    {
        JobPtr(Job* apJob);
        ~JobPtr()
        {
            if (pDeleter)
                pDeleter(pJob);
        }

        Job* pJob;
        void (*pDeleter)(Job*);
    };
    }
    using bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::JobPtr;

    struct JobManager
    {
        bnet::AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::JobManager* bnet_g_bnet;

namespace bnet
{
bnet::AsyncOperationProxy bnet_Ugc_ReplaceImage(Session* apSession, const void* apArg1, const void* apArg2, const void* apArg3,
    const void* apArg4, const void* apArg5, const void* apArg6)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(apSession, Tag(), apArg1, apArg2, apArg3, apArg4, apArg5, apArg6)));
}
}
}   // namespace ns_bnet_Ugc_ReplaceImage

// @f4 0x1425e4f30
namespace ns_bnet_Ugc_Subscribe {
// src: string "/ugc-content/add-subscription" in 0x1425e4f30
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    namespace bnet_UgcArgLessRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const char* apPath, int aiMethod, const void* apArg2);

            char data[0x22668];
        };
    }
    using bnet_UgcArgLessRequest_ctor::Job;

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
AsyncOperationProxy bnet_Ugc_Subscribe(const SessionRef& arSession, const void* apArg1, const void* apArg2)
{
    Session* pSession = arSession.pSession;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(pSession, Tag(), apArg1, "/ugc-content/add-subscription", 1, apArg2)));
}
}
}   // namespace ns_bnet_Ugc_Subscribe

// @f4 0x1425e5000
namespace ns_bnet_Ugc_Unfollow {
// src: string "/ugc-content/unfollow", reasoned name bnet::UgcContentUnfollow (0x1425e5000)
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    namespace bnet_UgcArgLessRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const char* apPath, int aiMethod, const void* apArg2);

            char data[0x22668];
        };
    }
    using bnet_UgcArgLessRequest_ctor::Job;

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
AsyncOperationProxy UgcContentUnfollow(const SessionRef& arSession, const void* apArg1, const void* apArg2)
{
    Session* pSession = arSession.pSession;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(pSession, Tag(), apArg1, "/ugc-content/unfollow", 3, apArg2)));
}
}
}   // namespace ns_bnet_Ugc_Unfollow

// @f4 0x1425e5450
namespace ns_bnet_Ugc_Unsubscribe {
// src: string in the exe ("/ugc-content/unsubscribe"), reasoned name bnet::UgcContentUnsubscribe.
// Queues the Bethesda.net unsubscribe request job (0x22668 bytes) on the global job manager and returns its proxy.

extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;
    struct SessionRef
    {
        Session* pSession;
    };

    namespace bnet_UgcArgLessRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const char* apPath, int aiMethod, const void* apArg2);

            char data[0x22668];
        };
    }
    using bnet_UgcArgLessRequest_ctor::Job;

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

    class Network
    {
    public:
        AsyncOperationProxy bnet_Network_Push(const JobPtr& arJob);
    };
}

extern bnet::Network* bnet_g_bnet;

namespace bnet
{
AsyncOperationProxy UgcContentUnsubscribe(const SessionRef& arSession, const void* apArg1, const void* apArg2)
{
    Session* pSession = arSession.pSession;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(pSession, Tag(), apArg1, "/ugc-content/unsubscribe", 3, apArg2)));
}
}
}   // namespace ns_bnet_Ugc_Unsubscribe

// @f4 0x1425e5520
namespace ns_bnet_Ugc_UpdateReleaseNote {
struct OptionalCharPtr {
    const char* pValue;
    bool bHasValue;
    OptionalCharPtr(const char* apValue) { bHasValue = true; pValue = apValue; }
    OptionalCharPtr(const OptionalCharPtr& arOther) : pValue(arOther.pValue), bHasValue(arOther.bHasValue) {}
};

extern void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet {
class AsyncOperationProxy {
public:
    void* unk00;
    AsyncOperationProxy(const AsyncOperationProxy& arOther);
    ~AsyncOperationProxy();
};

class UgcUpdateReleaseNoteRequest {
public:
    UgcUpdateReleaseNoteRequest(const void* a1, const void* a2, const char* a3, const char* a4, const char* a5, OptionalCharPtr a6, const void* a7);
    static void* operator new(size_t, void* apMem) { return apMem; }
    static void operator delete(void*, void*) {}
    char aRequestData[0x22668];
};
}

struct RequestHolder {
    void* pObject;
    void (*pfnRelease)(void* apObject);
    ~RequestHolder()
    {
        if (pfnRelease)
            pfnRelease(pObject);
        pObject = 0;
    }
};

RequestHolder bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(bnet::UgcUpdateReleaseNoteRequest* apRequest);

class Context {
public:
    bnet::AsyncOperationProxy bnet_Network_Push(const RequestHolder& arHolder);
};
extern Context* bnet_g_bnet;

struct Empty4 {
    char unk00;
};

bnet::AsyncOperationProxy bnet_Ugc_UpdateReleaseNote(const void* a1, const char* a3, const char* a4, const char* a5, const char* a6, const void* a7)
{
    Empty4 kUnused;
    return bnet_g_bnet->bnet_Network_Push(bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(new (bnet_impl_Memory_s_allocator(sizeof(bnet::UgcUpdateReleaseNoteRequest))) bnet::UgcUpdateReleaseNoteRequest(a1, &kUnused, a3, a4, a5, a6, a7)));
}
}   // namespace ns_bnet_Ugc_UpdateReleaseNote

// @f4 0x1425e5620
namespace ns_bnet_Ugc_UpdateReleaseNote_2 {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Optional
    {
        Optional() : bHasValue(false) {}
        Optional(const Optional& arOther) : pValue(arOther.pValue), bHasValue(arOther.bHasValue) {}

        void* pValue;
        bool bHasValue;
    };

    struct Session;

    namespace bnet_UgcUpdateReleaseNoteRequest_ctor
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3,
                Optional akOptional, const void* apArg4);

            char data[0x22668];
        };
    }
    using bnet_UgcUpdateReleaseNoteRequest_ctor::Job;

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
AsyncOperationProxy bnet_Ugc_UpdateReleaseNote_2(Session* apSession, const void* apArg1, const void* apArg2, const void* apArg3,
    const void* apArg4)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(apSession, Tag(), apArg1, apArg2, apArg3, Optional(), apArg4)));
}
}
}   // namespace ns_bnet_Ugc_UpdateReleaseNote_2

// @f4 0x1425e5710
namespace ns_bnet_Ugc_UploadContent {
// src: reasoned (bnet::UgcContentUploadRequest builder, 0x1425e5710)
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

namespace bnet_UgcContentUploadRequest_ctor {
struct Obj {
    Obj(void* b, const Temp& t, void* c, void* d, void* e, void* f, void* g);
};
}

bnet::AsyncOperationProxy bnet_Ugc_UploadContent(void* b, void* c, void* d, void* e, void* f, void* g)
{
    return bnet_g_bnet->bnet_Network_Push(
        bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::Holder(
            new (bnet_impl_Memory_s_allocator(0x22680)) bnet_UgcContentUploadRequest_ctor::Obj(b, Temp(), c, d, e, f, g)));
}
}   // namespace ns_bnet_Ugc_UploadContent

// @f4 0x1425e5a80
namespace ns_bnet_Ugc_UploadImage {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session;

    namespace bnet_UgcImageUploadRequest_ctor_2
    {
        struct Job
        {
            Job(Session* apSession, Tag akTag, const void* apArg1, const void* apArg2, const void* apArg3,
                const void* apArg4, const void* apArg5);

            char data[0x22680];
        };
    }
    using bnet_UgcImageUploadRequest_ctor_2::Job;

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
AsyncOperationProxy bnet_Ugc_UploadImage(Session* apSession, const void* apArg1, const void* apArg2, const void* apArg3,
    const void* apArg4, const void* apArg5)
{
    return bnet_g_bnet->bnet_Network_Push(JobPtr(new (bnet_impl_Memory_s_allocator(sizeof(Job)))
        Job(apSession, Tag(), apArg1, apArg2, apArg3, apArg4, apArg5)));
}
}
}   // namespace ns_bnet_Ugc_UploadImage

// @f4 0x1425e5b60
namespace ns_bnet_Ugc_UploadPreview {
// src: reasoned (bnet request builder, 0x1425e5b60)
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

namespace bnet_UgcPreviewUploadRequest_ctor {
struct Obj {
    Obj(void* a, const Temp& t, unsigned long long b, void* c, void* d, void* e, void* f);
};
}

bnet::AsyncOperationProxy bnet_Ugc_UploadPreview(void* a, unsigned long long b, void* c, void* d, void* e, void* f)
{
    return bnet_g_bnet->bnet_Network_Push(
        bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest::Holder(
            new (bnet_impl_Memory_s_allocator(0x22680)) bnet_UgcPreviewUploadRequest_ctor::Obj(a, Temp(), b, c, d, e, f)));
}
}   // namespace ns_bnet_Ugc_UploadPreview

// @f4 0x14262cb30
void bnet_Ugc_CreationClubAuthorData_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* bnet_Ugc_CreationClubAuthorData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bnet_Ugc_CreationClubAuthorData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x142633e80
namespace ns_bnet_Ugc_ListPlatformsRequest_scalar_deleting_dtor {
// HttpRequest vftable installed while the base subobjects are destroyed.  // src: PDB 1.10.155
extern const unsigned char bnet_HttpRequest_vftable_FixedVector[];

extern "C" {
// MemoryManager deallocation used by the deleting destructor path.
void operator_delete_BGSAIWorldLocation(void* block);
// bnet::BaseHttpRequest::~BaseHttpRequest  // src: PDB 1.10.155
void bnet_BaseHttpRequest_dtor(void* self);
// bnet::_impl::JsonBuilder::~JsonBuilder  // src: PDB 1.10.155
void bnet_impl_JsonBuilder_dtor(void* self);
}

// bnet::Ugc::ListPlatformsRequest layout.  // src: PDB 1.10.155
struct ListPlatformsRequest {
    const unsigned char* vftable;                       // 0x0000
    char pad0[0x215d8 - 0x08];                          // 0x0008
    char jsonBuilder[0x22648 - 0x215d8];                // 0x215d8
    void* callbackArgument;                             // 0x22648
    void* callbackFunction;                             // 0x22650
};

// bnet::Ugc::ListPlatformsRequest::`vector_deleting_destructor'  // src: PDB 1.10.155
ListPlatformsRequest* bnet_Ugc_ListPlatformsRequest_scalar_deleting_dtor(ListPlatformsRequest* self, int flags)
{
    try {
        self->vftable = bnet_HttpRequest_vftable_FixedVector;

        void (*callback)(void*) = (void (*)(void*))self->callbackFunction;
        if (callback != nullptr)
            callback(self->callbackArgument);
        self->callbackArgument = nullptr;

        bnet_impl_JsonBuilder_dtor(&self->jsonBuilder);
        __nop();
        bnet_BaseHttpRequest_dtor(self);

        if ((flags & 1) != 0)
            operator_delete_BGSAIWorldLocation(self);

        return self;
    } catch (...) {
        operator_delete_BGSAIWorldLocation(self);
        throw;
    }
}
}   // namespace ns_bnet_Ugc_ListPlatformsRequest_scalar_deleting_dtor

// @f4 0x142635d90
namespace ns_bnet_Ugc_ListProductsRequest_scalar_deleting_dtor {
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
}   // namespace ns_bnet_Ugc_ListProductsRequest_scalar_deleting_dtor

// @f4 0x14263fcb0
namespace ns_bnet_Ugc_RefreshEntitlementRequest_scalar_deleting_dtor {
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
}   // namespace ns_bnet_Ugc_RefreshEntitlementRequest_scalar_deleting_dtor
