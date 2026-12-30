// Functions of bnet/ResumeFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <vector>
#include <stdint.h>
#include <cstdint>
#include <atomic>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <type_traits>
#include "shared/QueueEntry.h"

// @f4 0x1425fe820
namespace ns_bnet_ResumeFlow_ctor {
// bnet::ResumeFlow constructor (class and vtable names from RTTI): a Sequence<NonThreadSafe, ErrorPropagation> job
// with a second polymorphic base at +0x120, a cloned callback, a copied 8-byte value and an atomic flag.

// vtables  src: RTTI
extern const void* const bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_Job[];   // Sequence<NonThreadSafe, ErrorPropagation>, Job part
extern const void* const bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_IJobCollection[];   // Sequence<NonThreadSafe, ErrorPropagation>, IJobCollection part
extern const void* const bnet_ResumeFlow_vftable_Job[];   // ResumeFlow, Job part
extern const void* const bnet_ResumeFlow_vftable_IJobCollection[];   // ResumeFlow, IJobCollection part
extern const void* const bnet_ResumeFlow_vftable[];   // ResumeFlow, base at +0x120

void bnet_Composite_bnet_ta_NonThreadSafe_ctor(void* job);
void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_ctor(void* base);
void bnet_ResumeFlow_PushResumeSteps(void* flow, void* context);

// The job collection the sequence builds on (constructed out of line).
struct ResumeFlowJobBase
{
    ResumeFlowJobBase() { bnet_Composite_bnet_ta_NonThreadSafe_ctor(this); }
    ~ResumeFlowJobBase();

    const void* const* vftableJob;             // 00
    char m_unk08[0x10];
    const void* const* vftableJobCollection;   // 18
    char m_unk20[0x100];
};

// bnet::Sequence<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation>
struct ResumeFlowSequence : ResumeFlowJobBase
{
    ResumeFlowSequence()
    {
        vftableJob = bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_Job;
        vftableJobCollection = bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_IJobCollection;
    }
};

// The second base at +0x120 (constructed out of line).
struct ResumeFlowSecondBase
{
    ResumeFlowSecondBase() { bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_ctor(this); }
    ~ResumeFlowSecondBase();

    const void* const* vftable;   // 00
    void* owner;                  // 08
    char m_unk10[0x18];
};

struct ResumeFlowCallback
{
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void CloneInto(ResumeFlowCallback** apDest) const;   // slot 4

    void* owner;   // 08
};

// Holds a clone of the callback it is built from.
struct ResumeFlowCallbackHolder
{
    ResumeFlowCallbackHolder(const ResumeFlowCallback& aCallback) { aCallback.CloneInto(&pCallback); }
    ~ResumeFlowCallbackHolder();

    ResumeFlowCallback* pCallback;   // 00
    void* pStorage;                  // 08
};

// bnet::ResumeFlow
struct ResumeFlow : ResumeFlowSequence, ResumeFlowSecondBase
{
    // Installs ResumeFlow's vtables once its bases are built; returns the callback to clone.
    const ResumeFlowCallback& InstallVtables(const ResumeFlowCallback& aCallback)
    {
        vftableJob = bnet_ResumeFlow_vftable_Job;
        vftableJobCollection = bnet_ResumeFlow_vftable_IJobCollection;
        vftable = bnet_ResumeFlow_vftable;
        return aCallback;
    }

    ResumeFlow(void* apContext, const unsigned __int64& aValue, const ResumeFlowCallback& aCallback);

    ResumeFlowCallbackHolder callback;   // 148
    unsigned __int64 value;              // 158
    unsigned __int64 pending;            // 160
    volatile long state;                 // 168
};

ResumeFlow::ResumeFlow(void* apContext, const unsigned __int64& aValue, const ResumeFlowCallback& aCallback)
    : callback(InstallVtables(aCallback)), value(aValue), pending(0)
{
    _InterlockedExchange(&state, 0);
    void* pOwner = owner;
    callback.pCallback->owner = pOwner;
    bnet_ResumeFlow_PushResumeSteps(this, apContext);
}
}   // namespace ns_bnet_ResumeFlow_ctor

// @f4 0x1425fef70
namespace ns_bnet_ResumeFlow_dtor {
extern void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(void*);
extern void bnet_ProducerConsumerQueue_QueueInternal_dtor(void*);
extern void eh_vector_destructor_iterator(void*,unsigned __int64,int,void(*)(void*));
namespace bnet { class Job; template<class T> class UniquePtr; template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; }; }
struct JobStorage { virtual ~JobStorage(); unsigned __int64 field08,field10; };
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
class bnet_ResumeFlow_dtor : public ImplStorage, public ObservableStorage { public: CallbackHandle callback; virtual ~bnet_ResumeFlow_dtor(); };
// src: RTTI ResumeFlow destructor and its Job, IJobCollection and operation vtables, 0x1425fef70
bnet_ResumeFlow_dtor::~bnet_ResumeFlow_dtor(){bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(static_cast<ObservableStorage*>(this));}
}   // namespace ns_bnet_ResumeFlow_dtor

// @f4 0x1425ffe20
// The record that holds this part at 0x120 (virtual 0x20).
class bnet_ResumeFlow_Cancel_Outer
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Send(uint64_t message); // 0x20
};

struct bnet_ResumeFlow_Cancel_Inner
{
    void bnet_ResumeFlow_Cancel();
};

// Sends message 0x3000000000008 to the record.
void bnet_ResumeFlow_Cancel_Inner::bnet_ResumeFlow_Cancel()
{
    reinterpret_cast<bnet_ResumeFlow_Cancel_Outer*>(reinterpret_cast<char*>(this) - 0x120)->Send(0x3000000000008ull);
}

// @f4 0x1425fff70
extern "C" {
    bool bnet_detail_Composite_DoIsCompleted(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_148;
};

bool bnet_ResumeFlow_DoIsCompleted(TargetObject* self) {
    if (bnet_detail_Composite_DoIsCompleted(self)) {
        if (self->unk_field_148 == 0) {
            return true;
        }
    }
    return false;
}

// @f4 0x1425fffa0
namespace ns_bnet_ResumeFlow_DoPump {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace bnet {

struct LogoutResult {
    virtual void VFunc0();
    virtual void Release();
    virtual void VFunc2();
    virtual uint64_t GetResult();

    uint64_t pad08;
    uint64_t pad10;
    uint64_t m_status;
};

struct LogoutGuard {
    LogoutResult* m_ptr;
    void (*m_dtor)(LogoutResult*);

    ~LogoutGuard() {
        if (m_dtor) {
            m_dtor(m_ptr);
        }
    }
};

struct LogoutHandler {
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void OnComplete(const LogoutGuard& guard);
};

extern "C" void bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump(void* self);
LogoutGuard bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(LogoutResult** ppResult);

class LogoutFlow {
public:
    virtual ~LogoutFlow();
    virtual void VFunc1();
    virtual void Update();

    __forceinline void Dispatch(const LogoutGuard& guard) {
        if (m_handler != nullptr) {
            m_handler->OnComplete(guard);
        } else {
            guard.m_ptr->Release();
        }
    }

    std::atomic<uint64_t> m_state;
    uint8_t pad10[0x130];
    uint64_t m_result;
    LogoutResult* m_logoutResult;
    uint64_t pad150;
    LogoutHandler* m_handler;
    uint64_t pad160;
    std::atomic<uint32_t> m_completed;
};

// src: reasoned name 0x142614f10
void LogoutFlow::Update() {
    bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump(this);
    if (m_completed.load() == 0 && m_logoutResult != nullptr) {
        if (m_state.load() == 0x3000000000008ULL) {
            m_logoutResult->m_status = 0x3000000000008ULL;
        }
        m_result = m_logoutResult->GetResult();
        Dispatch(bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(&m_logoutResult));
    }
}

} // namespace bnet
}   // namespace ns_bnet_ResumeFlow_DoPump

// @f4 0x1426000b0
extern "C" float real_3f7d70a4;
extern "C" float real_3f800000;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" float bnet_ResumeFlow_GetProgress(TargetStruct* self)
{
    float val = self->unk40;
    float threshold = real_3f7d70a4;

    if (val > threshold)
    {
        return real_3f800000;
    }

    return val;
}
