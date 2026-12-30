// Functions of bnet/Session in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <ctype.h>

// @f4 0x14264c430
namespace ns_bnet_Session_Refresh {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}

        struct Settings* bnet_GlobalInfo_GetProduct();
    };

    struct Settings
    {
        char header[0x1f8];
        char options[1];
    };

    int GetCurrentPlatform();

    struct Session
    {
        char header[0x578];
        const char* pName;
        char pad580[8];
        const char* pNameEnd;
        char pad590[8];
        char acNameBuffer[1];

        const char* GetName() const
        {
            const char* pResult = pName;
            if (pNameEnd == pResult)
                pResult = acNameBuffer;
            return pResult;
        }
    };

    namespace bnet_SessionRefreshRequest_ctor
    {
        struct Job
        {
            Job(const char* apName, const Tag& arTag, char* apOptions, int aiValue, const void* apArg);

            static __forceinline Job* Create(Session* apSession, const Tag& arTag, char* apOptions, int aiValue, const void* apArg)
            {
                const char* pName = apSession->GetName();
                return new (bnet_impl_Memory_s_allocator(sizeof(Job))) Job(pName, arTag, apOptions, aiValue, apArg);
            }

            char data[0x22670];
        };
    }
    using bnet_SessionRefreshRequest_ctor::Job;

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
AsyncOperationProxy bnet_Session_Refresh(Session* apSession, const void* apArg)
{
    Tag kTag;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(Job::Create(apSession, kTag, kTag.bnet_GlobalInfo_GetProduct()->options,
        GetCurrentPlatform(), apArg)));
}
}
}   // namespace ns_bnet_Session_Refresh

// @f4 0x14264c520
namespace ns_bnet_Session_Resume {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned __int64 size);

namespace bnet
{
    struct Tag
    {
        Tag() {}
        Tag(const Tag&) {}
    };

    struct Session
    {
        char header[0x15e0];
        const char* pName;
        char pad15e8[8];
        const char* pNameEnd;
        char pad15f8[8];
        char acNameBuffer[1];

        const char* GetName() const
        {
            const char* pResult = pName;
            if (pNameEnd == pResult)
                pResult = acNameBuffer;
            return pResult;
        }
    };

    namespace bnet_SessionResumeRequest_ctor
    {
        struct Job
        {
            Job(const char* apName, const Tag& arTag, const void* apArg);

            static __forceinline Job* Create(Session* apSession, const Tag& arTag, const void* apArg)
            {
                const char* pName = apSession->GetName();
                return new (bnet_impl_Memory_s_allocator(sizeof(Job))) Job(pName, arTag, apArg);
            }

            char data[0x22670];
        };
    }
    using bnet_SessionResumeRequest_ctor::Job;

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
AsyncOperationProxy bnet_Session_Resume(Session* apSession, const void* apArg)
{
    Tag kTag;
    return bnet_g_bnet->bnet_Network_Push(JobPtr(Job::Create(apSession, kTag, apArg)));
}
}
}   // namespace ns_bnet_Session_Resume

// @f4 0x1426c3a10
namespace ns_bnet_Session_GameCodeAuthRequest_scalar_deleting_dtor {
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
}   // namespace ns_bnet_Session_GameCodeAuthRequest_scalar_deleting_dtor

// @f4 0x1426c8530
namespace ns_bnet_Session_GameAccountGameCodeAuthRequest_scalar_deleting_dtor {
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
}   // namespace ns_bnet_Session_GameAccountGameCodeAuthRequest_scalar_deleting_dtor
