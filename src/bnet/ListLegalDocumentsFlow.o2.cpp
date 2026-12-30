// Functions of bnet/ListLegalDocumentsFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <memory>
#include <new>
#include <stdint.h>
#include "shared/QueueEntry.h"

// @f4 0x14264ee00
namespace ns_bnet_ListLegalDocumentsFlow_dtor {
extern void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(void*);
extern void bnet_ProducerConsumerQueue_QueueInternal_dtor(void*);
extern void eh_vector_destructor_iterator(void*,unsigned __int64,int,void(*)(void*));
namespace bnet { class Job; template<class T> class UniquePtr; template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; }; }
struct JobStorage { virtual ~JobStorage(); __int64 field08; unsigned __int64 field10; };
struct JobCollectionStorage { virtual ~JobCollectionStorage(); unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; };
struct JobBase_bnet_detail_Composite_dtor : JobStorage, JobCollectionStorage { virtual ~JobBase_bnet_detail_Composite_dtor(); };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){eh_vector_destructor_iterator(entries,sizeof(QueueEntry),2,bnet_ProducerConsumerQueue_QueueInternal_dtor);} };
// Never final classes, so they have no tables of their own.
struct __declspec(novtable) FlowStorage : JobBase_bnet_detail_Composite_dtor { virtual ~FlowStorage() {} };
struct __declspec(novtable) ImplStorage : FlowStorage { Queue queue; virtual ~ImplStorage() {} };
struct AsyncOperationStorage { virtual ~AsyncOperationStorage() {} };
struct ObservableStorage : public AsyncOperationStorage {
    unsigned __int64 field08, field10, field18, field20;
    virtual ~ObservableStorage() { bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(this); }
};
struct CallbackHandle { void* pointer; void(*destroy)(void*); ~CallbackHandle(){if(destroy)destroy(pointer);pointer=0;} };
class bnet_ListLegalDocumentsFlow_dtor : public ImplStorage, public ObservableStorage { public: unsigned __int64 field148; CallbackHandle callback; virtual ~bnet_ListLegalDocumentsFlow_dtor(); };
// src: RTTI ListLegalDocumentsFlow destructor and its Job, IJobCollection and operation vtables, 0x14264ee00
bnet_ListLegalDocumentsFlow_dtor::~bnet_ListLegalDocumentsFlow_dtor(){ObservableStorage::field20=static_cast<unsigned __int64>(_InterlockedOr64(&this->JobStorage::field08,0));bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(static_cast<ObservableStorage*>(this));}
}   // namespace ns_bnet_ListLegalDocumentsFlow_dtor

// @f4 0x14264f0f0
// A block with a pointer area followed by a byte flag at offset 0x41.
struct OwnedBlockG {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    uint8_t unk40;
    uint8_t flag41;
};

// Marks the block's flag at 0x41.
void bnet_ListLegalDocumentsFlow_Cancel(OwnedBlockG* self)
{
    self->flag41 = 1;
}

// @f4 0x14264f1c0
namespace ns_bnet_ListLegalDocumentsFlow_DoIsCompleted {
extern "C" bool bnet_detail_Composite_DoIsCompleted(void* obj);

namespace bnet
{
    class ListLegalDocumentsFlow
    {
    public:
        bool DoIsCompleted();

        uint8_t unk000[0x170];
        std::atomic<long long> pending;
    };
}

// src: PDB 1.10.155  bnet::ListLegalDocumentsFlow::DoIsCompleted
bool bnet::ListLegalDocumentsFlow::DoIsCompleted()
{
    if (bnet_detail_Composite_DoIsCompleted(this))
    {
        long long value = pending.load();
        if (value == 0)
            return true;
    }
    return false;
}
}   // namespace ns_bnet_ListLegalDocumentsFlow_DoIsCompleted

// @f4 0x14264f210
extern "C" {
    void bnet_Job_Abort(void* self);
    void bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump(void* self);
}

struct TargetObject {
    uint8_t unk000[0x161];
    uint8_t flag_161;
};

void bnet_ListLegalDocumentsFlow_DoPump(TargetObject* self) {
    if (self->flag_161 != 0) {
        bnet_Job_Abort(self);
    }
    bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump(self);
}

// @f4 0x14264f250
namespace ns_bnet_ListLegalDocumentsFlow_GetProgress {
extern "C" float real_3f800000;
extern "C" float real_3f733333;

struct VTable {
    void* pTraits;
    void* VTMethods_Data_Data;
    void* VTMethods_Data_Size;
    void* VTMethods_Data_Policy_Capacity;
    void* unk20;
    bool (*unk28)(void*);
};

struct Obj {
    uint8_t pTraits[0x44];
    float unk44;
};

extern "C" float bnet_ListLegalDocumentsFlow_GetProgress(Obj* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x120;
    VTable* vtbl = *reinterpret_cast<VTable**>(base);
    if (vtbl->unk28(base)) {
        return real_3f800000;
    }
    float value = self->unk44;
    float limit = real_3f733333;
    if (value > limit) {
        value = limit;
    }
    return value;
}
}   // namespace ns_bnet_ListLegalDocumentsFlow_GetProgress

// @f4 0x14264f370
namespace ns_bnet_ListLegalDocumentsFlow_OnCompletion {
extern "C" {
    extern void* bnet_Logger_s_logFct;
    extern int32_t bnet_Logger_s_minSeverity;
    extern int32_t bnet_Logger_s_maxDetail;
    extern const char str_Call_to_OnCompletion_with_m_callback_nul[];
    void bnet_Logger_Log_bnet_BdkNetworkLogT_char(int32_t level, const char* msg);
}

struct TargetObj {
    virtual void v0();
    virtual void v1();
};

struct Guard {
    TargetObj* obj;
    void (*cleanup)(TargetObj*);

    ~Guard() {
        if (cleanup) {
            cleanup(obj);
        }
    }
};

Guard bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_5(void** ptr);

struct HandlerInterface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(const Guard* guard);
};

struct StreamProcessor {
    uint8_t pad00[0x148];
    HandlerInterface* handler;
    void* target;
    uint8_t pad158[0x09];
    uint8_t flag161;

    void Invoke(const Guard& guard) {
        if (handler) {
            handler->v3(&guard);
        } else {
            guard.obj->v1();
        }
    }

    void DispatchOrClose();
};

// src: reasoned name 0x14264f370
void StreamProcessor::DispatchOrClose() {
    if (!target) {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 5 && bnet_Logger_s_maxDetail >= 0) {
            bnet_Logger_Log_bnet_BdkNetworkLogT_char(5, str_Call_to_OnCompletion_with_m_callback_nul);
        }
        return;
    }

    if (flag161) {
        *reinterpret_cast<uint64_t*>(static_cast<char*>(target) + 0x28) = 0x3000000000008ULL;
    }

    Invoke(bnet_impl_UniquePtrFactory_StaticCast_LegalDocument_5(&target));
}
}   // namespace ns_bnet_ListLegalDocumentsFlow_OnCompletion

// @f4 0x14264f420
namespace ns_bnet_ListLegalDocumentsFlow_OnLegalDocumentsDownloaded {
// src: PDB 1.10.155  bnet::ListLegalDocumentsFlow::OnLegalDocumentsDownloaded

extern "C" {
    void bnet_Job_Abort(void* self);
    void bnet_Callback_SetStatus_UniquePtr_FixedVector_LegalDocument(void* self, void* arg);
    extern float real_3f000000;
    extern float real_3f800000;
}

struct StreamProcessor {
    void DispatchOrClose();
};

struct DownloadState {
    char pad00[0x18];
    unsigned __int64 count;
};

struct FlowContext {
    char pad00[0x10];
    DownloadState* state;
    char pad20[0x08];
    void* field28;
    virtual void* slot0();
    virtual void* slot1();
    virtual void* slot2();
    virtual void* slot3();
};

struct ListLegalDocumentsFlow {
    char pad00[0x150];
    FlowContext* context;
    char pad158[0x0c];
    float progress;
    char pad168[0x08];
    std::atomic<unsigned __int64> refs;
};

static inline void release_refs(ListLegalDocumentsFlow* self)
{
    _InterlockedOr64((__int64*)&self->refs, 0);
    unsigned __int64 v = self->refs.load();
    if (v == 1)
        ((StreamProcessor*)self)->DispatchOrClose();
    _InterlockedExchangeAdd64((__int64*)&self->refs, -1);
}

extern "C" void OnLegalDocumentsDownloaded(ListLegalDocumentsFlow* self,
                                           unsigned __int64 arg2,
                                           void* arg3,
                                           void* response,
                                           void* stackArg)
{
    if (!response) {
        DownloadState* state = self->context->state;
        unsigned __int64 total = state->count;
        unsigned __int64 refs = self->refs.load();
        if (--refs != 0)
            self->progress = real_3f800000 - float(refs) / float(total) * real_3f000000;
        else
            self->progress = 1.0f;
    } else {
        FlowContext* ctx = self->context;
        if (ctx) {
            if (!ctx->slot3()) {
                self->context->field28 = response;
                bnet_Callback_SetStatus_UniquePtr_FixedVector_LegalDocument(self->context, stackArg);
            }
        }
        bnet_Job_Abort(self);
    }
    release_refs(self);
}
}   // namespace ns_bnet_ListLegalDocumentsFlow_OnLegalDocumentsDownloaded
