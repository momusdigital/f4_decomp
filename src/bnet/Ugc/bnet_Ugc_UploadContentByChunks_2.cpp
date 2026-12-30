#include "f4_common.h"

inline void* operator new(size_t, void* apMem)
{
    return apMem;
}
void operator delete(void*, void*);

extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

struct Source
{
    void* pVtable;
    uint8_t m_sourceData[0x1f8 - 8];
};

struct Handle
{
    void* pSource;
    void* pReserved;
    void* pState;
    void* pCallback;

    Handle(Source* apSource);
    ~Handle();
};

struct JobBase
{
    uint8_t m_baseData[0x178];
};

struct __declspec(align(8)) OptionalPlatform
{
    int m_value;
    bool m_hasValue;

    OptionalPlatform(int aiValue, bool abHasValue)
    {
        m_hasValue = abHasValue;
        m_value = aiValue;
    }
};

struct SessionContext
{
    uint32_t uiValue;
};

struct _bnet_ChunkedUploadFlow_ctor : public JobBase, public Source
{
    _bnet_ChunkedUploadFlow_ctor(
        const SessionContext& arContext,
        void* apUser,
        const void* apMeta,
        const OptionalPlatform& arPlatform,
        const void* apPayload,
        void* apStream,
        void* apTransferData,
        size_t auiSize,
        void* apUserContext,
        const void* const& arpUploader,
        void* apCallback);
};

class JobRunner;
namespace bnet_impl_UniquePtrFactory_Create_bnet_Job
{
    struct JobPtr
    {
        void* pObj;
        void (*pDeleter)(void*);

        explicit JobPtr(_bnet_ChunkedUploadFlow_ctor* apFlow);
        void Enqueue(::JobRunner& arRunner) const;
    };
}

class JobRunner
{
public:
    virtual void Submit(const bnet_impl_UniquePtrFactory_Create_bnet_Job::JobPtr& arJob);
};

inline void bnet_impl_UniquePtrFactory_Create_bnet_Job::JobPtr::Enqueue(JobRunner& arRunner) const
{
    arRunner.Submit(*this);
}

struct BNetClient
{
    void* m_header[2];
    JobRunner m_runner;
    uint8_t m_clientState[0x3b0 - 0x18];
    void* pTargetSlot;
};

extern BNetClient* bnet_g_bnet;

namespace bnet
{
    struct Ugc
    {
        static Handle UploadContentByChunks(
            void* apUser,
            const void* apMeta,
            int aiPlatform,
            const void* apPayload,
            void* apStream,
            void* apTransferData,
            size_t auiSize,
            void* apUserContext,
            void* apCallback);
    };
}

// src: sibling overload of 0x1425e57f0 (bnet::Ugc::UploadContentByChunks)
Handle bnet::Ugc::UploadContentByChunks(
    void* apUser,
    const void* apMeta,
    int aiPlatform,
    const void* apPayload,
    void* apStream,
    void* apTransferData,
    size_t auiSize,
    void* apUserContext,
    void* apCallback)
{
    SessionContext kContext;
    const void* pTargetSlot = &bnet_g_bnet->pTargetSlot;
    void* pMem = bnet_impl_Memory_s_allocator(sizeof(_bnet_ChunkedUploadFlow_ctor));
    _bnet_ChunkedUploadFlow_ctor* pFlow =
        new (pMem) _bnet_ChunkedUploadFlow_ctor(kContext, apUser, apMeta, OptionalPlatform(aiPlatform, true),
                                  apPayload, apStream, apTransferData, auiSize, apUserContext, pTargetSlot, apCallback);
    BNetClient* pClient = bnet_g_bnet;
    bnet_impl_UniquePtrFactory_Create_bnet_Job::JobPtr(pFlow).Enqueue(pClient->m_runner);
    return Handle(pFlow);
}