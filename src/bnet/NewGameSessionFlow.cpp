// Functions of bnet/NewGameSessionFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <memory>
#include "shared/QueueEntry.h"

// @f4 0x14266f9b0
namespace ns_bnet_NewGameSessionFlow_dtor {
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
class bnet_NewGameSessionFlow_dtor : public ImplStorage, public ObservableStorage { public: CallbackHandle callback; virtual ~bnet_NewGameSessionFlow_dtor(); };
// src: RTTI SuspendFlow destructor and its Job, IJobCollection and operation vtables, 0x14266f9b0
// src: RTTI 0x14266f9b0 (vtables in the code)
// The destructor of bnet::NewGameSessionFlow: removes its observers, releases its result, destroys the
// Observable<AsyncOperation, BNetError> base and the job queue, then runs the base destructor.
bnet_NewGameSessionFlow_dtor::~bnet_NewGameSessionFlow_dtor(){bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(static_cast<ObservableStorage*>(this));}
}   // namespace ns_bnet_NewGameSessionFlow_dtor

// @f4 0x14266fb50
// The record that holds this part at 0x120 (virtual 0x20).
class bnet_NewGameSessionFlow_Cancel_Outer
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Send(uint64_t message); // 0x20
};

struct bnet_NewGameSessionFlow_Cancel_Inner
{
    void bnet_NewGameSessionFlow_Cancel();
};

// Sends message 0x3000000000008 to the record.
void bnet_NewGameSessionFlow_Cancel_Inner::bnet_NewGameSessionFlow_Cancel()
{
    reinterpret_cast<bnet_NewGameSessionFlow_Cancel_Outer*>(reinterpret_cast<char*>(this) - 0x120)->Send(0x3000000000008ull);
}

// @f4 0x14266fbd0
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

bool bnet_NewGameSessionFlow_DoIsCompleted(TargetObject* self) {
    if (bnet_detail_Composite_DoIsCompleted(self)) {
        if (self->unk_field_148 == 0) {
            return true;
        }
    }
    return false;
}

// @f4 0x14266fc00
namespace ns_bnet_NewGameSessionFlow_DoPump {
struct SourceObject;
struct ListenerObject;
struct ResolvedHandle;
struct Cleanup;

struct ResolvedHandle
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
};

struct Cleanup
{
    ResolvedHandle* context;
    void (*callback)(void*);

    ~Cleanup()
    {
        if (callback != nullptr)
            callback(context);
    }
};

struct SourceObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void* unk18() = 0;

    uint64_t unk08Data;
    uint64_t unk10Data;
    uint64_t unk18Data;
};

struct ListenerObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18(const Cleanup& resolved) = 0;
};

struct NewGameSessionFlow
{
    uint64_t unk00;
    volatile long long refFlag;
    uint8_t unk10[0x130];
    void* cachedResult;
    SourceObject* source;
    uint64_t unk150;
    ListenerObject* listener;
    uint32_t unk160;
    volatile long state;

    void DoPump();
};

void bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump(NewGameSessionFlow* owner);
Cleanup bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(SourceObject** src);

static inline void DispatchResolved(ListenerObject* listener, const Cleanup& resolved)
{
    if (listener) {
        listener->unk18(resolved);
    } else {
        resolved.context->unk08();
    }
}

void NewGameSessionFlow::DoPump()
{
    bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump(this);

    if ((_InterlockedOr(&this->state, 0)) != 0)
        return;

    if (this->source == 0)
        return;

    long long oldRef = _InterlockedOr64(&this->refFlag, 0);
    if (0x3000000000008i64 == oldRef)
        this->source->unk18Data = 0x3000000000008i64;

    this->cachedResult = this->source->unk18();

    DispatchResolved(this->listener, bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(&this->source));
}
}   // namespace ns_bnet_NewGameSessionFlow_DoPump

// @f4 0x14266fcf0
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

extern "C" float bnet_NewGameSessionFlow_GetProgress(TargetStruct* self)
{
    float val = self->unk40;
    float threshold = real_3f7d70a4;

    if (val > threshold)
    {
        return real_3f800000;
    }

    return val;
}

// @f4 0x14266fd70
namespace ns_bnet_NewGameSessionFlow_OnEventLogged {
namespace bnet {

class NewGameSessionFlow
{
public:
    void OnEventLogged();

private:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158;
    float progress;                   // 0x160
    volatile long pendingRequests;    // 0x164
};

// Completion of one of the flow's two first requests: half of the work is done and one request less is pending.
void NewGameSessionFlow::OnEventLogged()
{
    progress += 0.5;
    _InterlockedExchangeAdd(&pendingRequests, -1);
}

}
}   // namespace ns_bnet_NewGameSessionFlow_OnEventLogged
