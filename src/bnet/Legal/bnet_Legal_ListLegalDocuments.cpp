#include "f4_common.h"

void operator delete(void*, void*) throw();

extern void* (*bnet_impl_Memory_s_allocator)(size_t size);

struct Source {
    void* pVtable;
};

struct Handle {
    void* pSource;
    void* pReserved;
    void* pState;
    void* pCallback;

    Handle(Source* apSource);
    ~Handle();
};

struct JobBase {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0a0;
    void* unk0a8;
    void* unk0b0;
    void* unk0b8;
    void* unk0c0;
    void* unk0c8;
    void* unk0d0;
    void* unk0d8;
    void* unk0e0;
    void* unk0e8;
    void* unk0f0;
    void* unk0f8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
};

namespace bnet {
    struct SessionContext { uint32_t uiValue; };
    struct Completion;
    class ListLegalDocumentsFlow : public JobBase, public Source {
    public:
        static void* operator new(size_t, void* apMem) {
            return apMem;
        }

        ListLegalDocumentsFlow(
            void* apOptions,
            int aiDocumentType,
            bool abIncludeOptional,
            const void* const& arpTarget,
            const Completion& arDone);

        void* unk128;
        void* unk130;
        void* unk138;
        void* unk140;
        void* unk148;
        void* unk150;
        void* unk158;
        void* unk160;
        void* unk168;
        void* unk170;
    };
}

class JobRunner;
namespace bnet_impl_UniquePtrFactory_Create_bnet_Job {
    struct JobPtr {
        void* pObj;
        void (*pDeleter)(void*);

        explicit JobPtr(bnet::ListLegalDocumentsFlow* apFlow);
        void Enqueue(::JobRunner& arRunner) const;
    };
}

class JobRunner {
public:
    virtual void Submit(const bnet_impl_UniquePtrFactory_Create_bnet_Job::JobPtr& arJob);
};

inline void bnet_impl_UniquePtrFactory_Create_bnet_Job::JobPtr::Enqueue(JobRunner& arRunner) const {
    arRunner.Submit(*this);
}

struct RuntimeBlock {
    uint64_t m_q0;
    uint64_t m_q1;
    uint64_t m_q2;
    uint64_t m_q3;
    uint64_t m_q4;
    uint64_t m_q5;
    uint64_t m_q6;
    uint64_t m_q7;
};

struct BNetClient {
    uint64_t m_header0;
    uint64_t m_header8;
    JobRunner m_runner;
    uint64_t m_after18;
    RuntimeBlock m_blk0;
    RuntimeBlock m_blk1;
    RuntimeBlock m_blk2;
    RuntimeBlock m_blk3;
    RuntimeBlock m_blk4;
    RuntimeBlock m_blk5;
    RuntimeBlock m_blk6;
    RuntimeBlock m_blk7;
    RuntimeBlock m_blk8;
    RuntimeBlock m_blk9;
    RuntimeBlock m_blk10;
    RuntimeBlock m_blk11;
    RuntimeBlock m_blk12;
    uint64_t m_tail0;
    uint64_t m_tail1;
    uint64_t m_tail2;
    uint64_t m_tail3;
    uint64_t m_tail4;
    uint64_t m_tail5;
    uint64_t m_tail6;
    uint64_t m_tail7;
    uint64_t m_tail8;
    uint64_t m_tail9;
    void* pTargetSlot;
};

extern BNetClient* bnet_g_bnet;

// lists the account's legal documents and returns a handle to the flow's source
Handle bnet_Legal_ListLegalDocuments(int aiDocumentType, bool abIncludeOptional, const bnet::Completion& arDone) {
    bnet::SessionContext kContext;
    const void* pTargetSlot = &bnet_g_bnet->pTargetSlot;
    void* pMem = bnet_impl_Memory_s_allocator(sizeof(bnet::ListLegalDocumentsFlow));
    bnet::ListLegalDocumentsFlow* pFlow =
        new (pMem) bnet::ListLegalDocumentsFlow(&kContext, aiDocumentType, abIncludeOptional, pTargetSlot, arDone);
    BNetClient* pClient = bnet_g_bnet;
    bnet_impl_UniquePtrFactory_Create_bnet_Job::JobPtr(pFlow).Enqueue(pClient->m_runner);
    return Handle(pFlow);
}
