// Functions of bnet/LogoutFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <cstdint>
#include "shared/QueueEntry.h"

// @f4 0x142614a10
namespace ns_bnet_LogoutFlow_ctor {
// src: reasoned — bnet::LogoutFlow constructor.
extern "C" void bnet_Composite_bnet_ta_NonThreadSafe_ctor(void* p) throw(...);
extern "C" long _InterlockedExchange(volatile long* target, long value);
extern "C" char bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_Job[];
extern "C" char bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_IJobCollection[];
extern "C" char bnet_LogoutFlow_vftable_Job[];
extern "C" char bnet_LogoutFlow_vftable_IJobCollection[];
extern "C" char bnet_LogoutFlow_vftable[];
typedef void (*Fn20)(void* self, void* out);

namespace bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_ctor { struct Obj { Obj() throw(...); ~Obj(); }; }

struct Base {
    void* vptr_job;
    char pad08[0x10];
    void* vptr_collection;
    char pad20[0x100];
    Base() {
        bnet_Composite_bnet_ta_NonThreadSafe_ctor(this);
        vptr_job = bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_Job;
        vptr_collection = bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_vftable_IJobCollection;
    }
    ~Base();
};

struct LogoutFlow : Base {
    bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_ctor::Obj m_obs;
    void* field_128;
    char pad130[0x18];
    void* result_148;
    char pad150[8];
    void* src_158;
    unsigned long long scale_160;
    long flags_168;
    LogoutFlow(void* arg2, void** arg3);
};

LogoutFlow::LogoutFlow(void* arg2, void** arg3) : m_obs()
{
    vptr_job = bnet_LogoutFlow_vftable_Job;
    vptr_collection = bnet_LogoutFlow_vftable_IJobCollection;
    *(void**)&m_obs = bnet_LogoutFlow_vftable;
    void** vtable = *(void***)arg3;
    ((Fn20)vtable[4])(arg3, &result_148);
    src_158 = *(void**)arg2;
    scale_160 = 0x3f800000ULL;
    _InterlockedExchange(&flags_168, 0);
    void* srcField = field_128;
    void* dst = result_148;
    *(void**)((char*)dst + 8) = srcField;
}
}   // namespace ns_bnet_LogoutFlow_ctor

// @f4 0x142614ae0
namespace ns_bnet_LogoutFlow_ctor_User {
namespace bnet {

enum BNetError { BNET_OK = 0 };

namespace ta {
struct NonThreadSafe;
struct ErrorPropagation;
}

namespace _impl {
class AsyncOperation;

template <class T, class E>
class Observable
{
public:
    Observable();
    virtual ~Observable();
    void* m_pFirst;        // 0x08
    void* m_pUnk10;        // 0x10
    void* m_pUnk18;        // 0x18
    void* m_pUnk20;        // 0x20
};
}

class Job;
}

// The job base constructor body: sets up a job from the flow arguments.
void bnet_Composite_bnet_ta_NonThreadSafe_ctor(bnet::Job* apJob, void* a, void* b, void* c);

namespace bnet {

class __declspec(novtable) Job
{
public:
    Job(void* a, void* b, void* c) { bnet_Composite_bnet_ta_NonThreadSafe_ctor(this, a, b, c); }
    virtual ~Job();
    virtual void Tick();
    void* m_pUnk08;
    void* m_pUnk10;
};

class __declspec(novtable) IJobCollection
{
public:
    virtual ~IJobCollection();
};

struct JobState
{
    void* pOwner;      // 0x00
    void* pSource;     // 0x08
};

class JobStatePtr
{
public:
    ~JobStatePtr();
    JobState* operator->() const { return m_pState; }
    JobState* m_pState;     // 0x00
    void* m_pControl;       // 0x08
};

struct JobOwner
{
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual JobStatePtr CreateState();
};

}

namespace bnet {

template <class TS, class EP>
class Sequence : public Job, public IJobCollection
{
public:
    Sequence(void* a, void* b, void* c) : Job(a, b, c) {}
    virtual ~Sequence();
    virtual void Tick();
    void* m_pUnk20;
    void* m_pUnk28;
    void* m_pUnk30;
    void* m_pUnk38;
    void* m_pUnk40;
    void* m_pUnk48;
    void* m_pUnk50;
    void* m_pUnk58;
    void* m_pUnk60;
    void* m_pUnk68;
    void* m_pUnk70;
    void* m_pUnk78;
    void* m_pUnk80;
    void* m_pUnk88;
    void* m_pUnk90;
    void* m_pUnk98;
    void* m_pUnkA0;
    void* m_pUnkA8;
    void* m_pUnkB0;
    void* m_pUnkB8;
    void* m_pUnkC0;
    void* m_pUnkC8;
    void* m_pUnkD0;
    void* m_pUnkD8;
    void* m_pUnkE0;
    void* m_pUnkE8;
    void* m_pUnkF0;
    void* m_pUnkF8;
    void* m_pUnk100;
    void* m_pUnk108;
    void* m_pUnk110;
    void* m_pUnk118;
};

class LogoutFlow : public Sequence<ta::NonThreadSafe, ta::ErrorPropagation>, public _impl::Observable<_impl::AsyncOperation, BNetError>
{
public:
    LogoutFlow(void* a, void* b, void* c, void** apValue, JobOwner* apOwner);
    virtual ~LogoutFlow();
    virtual void Tick();
    void PushLogoutSteps(void* a, void* b, void* c);

    JobStatePtr m_spState;   // 0x148
    void* m_pValue;          // 0x158
    void* m_pUnk160;         // 0x160
    long m_lFlag;            // 0x168
};

// src: RTTI (LogoutFlow and its vftables; constructor of bnet::LogoutFlow)
LogoutFlow::LogoutFlow(void* a, void* b, void* c, void** apValue, JobOwner* apOwner)
    : Sequence<ta::NonThreadSafe, ta::ErrorPropagation>(a, b, c)
    , m_spState(apOwner->CreateState())
    , m_pValue(*apValue)
    , m_pUnk160(0)
{
    _InterlockedExchange(&m_lFlag, 0);
    void* pFirst = m_pFirst;
    m_spState->pSource = pFirst;
    PushLogoutSteps(a, b, c);
}

}
}   // namespace ns_bnet_LogoutFlow_ctor_User

// @f4 0x142614c30
namespace ns_bnet_LogoutFlow_dtor {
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
class bnet_LogoutFlow_dtor : public ImplStorage, public ObservableStorage { public: CallbackHandle callback; virtual ~bnet_LogoutFlow_dtor(); };
// src: RTTI LogoutFlow destructor and its Job, IJobCollection and operation vtables, 0x142614c30
bnet_LogoutFlow_dtor::~bnet_LogoutFlow_dtor(){bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(static_cast<ObservableStorage*>(this));}
}   // namespace ns_bnet_LogoutFlow_dtor

// @f4 0x142614e60
// The record that holds this part at 0x120 (virtual 0x20).
class bnet_LogoutFlow_Cancel_Outer
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Send(uint64_t message); // 0x20
};

struct bnet_LogoutFlow_Cancel_Inner
{
    void bnet_LogoutFlow_Cancel();
};

// Sends message 0x3000000000008 to the record.
void bnet_LogoutFlow_Cancel_Inner::bnet_LogoutFlow_Cancel()
{
    reinterpret_cast<bnet_LogoutFlow_Cancel_Outer*>(reinterpret_cast<char*>(this) - 0x120)->Send(0x3000000000008ull);
}

// @f4 0x142614ee0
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

bool bnet_LogoutFlow_DoIsCompleted(TargetObject* self) {
    if (bnet_detail_Composite_DoIsCompleted(self)) {
        if (self->unk_field_148 == 0) {
            return true;
        }
    }
    return false;
}

// @f4 0x142614f10
namespace ns_bnet_LogoutFlow_DoPump {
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
}   // namespace ns_bnet_LogoutFlow_DoPump

// @f4 0x142615010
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

extern "C" float bnet_LogoutFlow_GetProgress(TargetStruct* self)
{
    float val = self->unk40;
    float threshold = real_3f7d70a4;

    if (val > threshold)
    {
        return real_3f800000;
    }

    return val;
}
