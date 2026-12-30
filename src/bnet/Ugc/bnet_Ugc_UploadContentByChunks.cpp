#include "f4_common.h"

void operator delete(void*, void*) throw();

extern void* (*bnet_impl_Memory_s_allocator)(size_t uiSize);

// src: PDB 1.10.155 the operation source a proxy refers to (the flow's observable base)
struct Source
{
    void* pVtable;
};

// src: PDB 1.10.155 bnet::AsyncOperationProxy
struct Handle
{
    void* pSource;
    void* pReserved08;
    void* pState10;
    void* pCallback18;

    Handle(Source* apSource);
    ~Handle();
};

// src: PDB 1.10.155 bnet::Job
struct Job
{
    char m_body[0x18];
};

// src: PDB 1.10.155 bnet::IJobCollection
struct IJobCollection
{
    char m_body[0x160];
};

// src: PDB 1.10.155 bnet::OperationQueue
class OperationQueue
{
public:
    char m_body[0x10];
};

// src: PDB 1.10.155 bnet::OnOperationCompleted: the queue a finished operation is handed to
class OnOperationCompleted
{
public:
    OnOperationCompleted(OperationQueue& arQueue) : pQueue(&arQueue) {}

    OperationQueue* pQueue;
};

class JobRunner;

// src: PDB 1.10.155 bnet::_impl::UniquePtrFactory::Create<bnet::Job>
namespace bnet_impl_UniquePtrFactory_Create_bnet_Job
{
struct JobHandle
{
    void* pObject;
    void (*pDeleter)(void*);

    explicit JobHandle(Job* apJob);
    void Enqueue(class JobRunner& arRunner) const;
};
}

class JobRunner
{
public:
    virtual void Submit(const bnet_impl_UniquePtrFactory_Create_bnet_Job::JobHandle& arJob);
};

inline void bnet_impl_UniquePtrFactory_Create_bnet_Job::JobHandle::Enqueue(JobRunner& arRunner) const
{
    arRunner.Submit(*this);
}

// src: PDB 1.10.155 bnet::InternalBNet: the job runner at 0x10, the finished-job queue at 0x3b0
class BNetClient
{
public:
    char m_reserved00[0x10];
    JobRunner m_runner;
    char m_reserved18[0x3b0 - 0x18];
    OperationQueue m_callbacks;
};

extern BNetClient* bnet_g_bnet;

namespace bnet
{
class User;
class HttpResponseInfo;
class UgcChunkUploadResult;

// src: PDB 1.10.155 bnet::Platform
enum Platform : int;

// src: PDB 1.10.155 bnet::BNetError
enum BNetError : __int64;

template<class T> class UniquePtr;
template<class Result, class Info> class Callback;

// src: PDB 1.10.155 bnet::Optional<bnet::Platform,1>
template<class T, unsigned N> class Optional
{
public:
    Optional() : isSet(false) {}

    T value;
    bool isSet;
};

// src: PDB 1.10.155 bnet::GlobalInfo
struct GlobalInfo
{
};
}

// src: PDB 1.10.155 bnet::ChunkedUploadFlow: the job that uploads the content in chunks
namespace bnet_ChunkedUploadFlow_ctor
{
class ChunkedUploadFlow : public Job, public IJobCollection, public Source
{
public:
    static void* operator new(size_t, void* apMemory) { return apMemory; }

    ChunkedUploadFlow(const bnet::GlobalInfo& arInfo, bnet::User& arUser, char* pszContentName,
        const bnet::Optional<bnet::Platform, 1>& arPlatform, char* pszContentPath, unsigned __int64 uiTotalSize,
        unsigned char* pucData, unsigned __int64 uiOffset, unsigned __int64 uiChunkSize,
        const OnOperationCompleted& arCompleted,
        bnet::Callback<bnet::UniquePtr<bnet::UgcChunkUploadResult>, bnet::HttpResponseInfo>& arCallback);

    char m_tail[0x1f0];
};
}

namespace bnet
{
// src: PDB 1.10.155 bnet::Ugc
class Ugc
{
public:
    static ::Handle UploadContentByChunks(User& arUser, char* pszContentName, char* pszContentPath,
        unsigned __int64 uiTotalSize, unsigned char* pucData, unsigned __int64 uiOffset, unsigned __int64 uiChunkSize,
        Callback<UniquePtr<UgcChunkUploadResult>, HttpResponseInfo>& arCallback);
};

// src: PDB 1.10.155 0x1425e57f0 bnet::Ugc::UploadContentByChunks
::Handle Ugc::UploadContentByChunks(User& arUser, char* pszContentName, char* pszContentPath,
    unsigned __int64 uiTotalSize, unsigned char* pucData, unsigned __int64 uiOffset, unsigned __int64 uiChunkSize,
    Callback<UniquePtr<UgcChunkUploadResult>, HttpResponseInfo>& arCallback)
{
    GlobalInfo kInfo;
    OnOperationCompleted kCompleted(bnet_g_bnet->m_callbacks);
    void* pMemory = bnet_impl_Memory_s_allocator(sizeof(bnet_ChunkedUploadFlow_ctor::ChunkedUploadFlow));
    bnet_ChunkedUploadFlow_ctor::ChunkedUploadFlow* pFlow = new (pMemory) bnet_ChunkedUploadFlow_ctor::ChunkedUploadFlow(kInfo, arUser,
        pszContentName, Optional<Platform, 1>(), pszContentPath, uiTotalSize, pucData, uiOffset, uiChunkSize,
        kCompleted, arCallback);
    BNetClient* pClient = bnet_g_bnet;

    bnet_impl_UniquePtrFactory_Create_bnet_Job::JobHandle(pFlow).Enqueue(pClient->m_runner);
    return ::Handle(pFlow);
}
}
