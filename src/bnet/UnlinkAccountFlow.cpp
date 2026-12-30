// Functions of bnet/UnlinkAccountFlow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "shared/QueueEntry.h"

// @f4 0x14265c060
namespace ns_bnet_UnlinkAccountFlow_dtor {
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
class bnet_UnlinkAccountFlow_dtor : public ImplStorage, public ObservableStorage { public: unsigned __int64 field148; CallbackHandle callback; virtual ~bnet_UnlinkAccountFlow_dtor(); };
// src: RTTI UnlinkAccountFlow destructor and its Job, IJobCollection and operation vtables, 0x14265c060
bnet_UnlinkAccountFlow_dtor::~bnet_UnlinkAccountFlow_dtor(){ObservableStorage::field20=static_cast<unsigned __int64>(_InterlockedOr64(&this->JobStorage::field08,0));bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(static_cast<ObservableStorage*>(this));}
}   // namespace ns_bnet_UnlinkAccountFlow_dtor

// @f4 0x14265c450
// The block whose flag byte at offset 0x41 this accessor sets.
struct OwnedBlockQ {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    unsigned char unk40;
    unsigned char unk41;
};

// Sets the block's flag byte at offset 0x41.
void bnet_UnlinkAccountFlow_Cancel(OwnedBlockQ* self)
{
    self->unk41 = 1;
}

// @f4 0x14265c520
extern "C" {
    void bnet_Job_Abort(void* self);
    void bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump(void* self);
}

struct TargetObject {
    uint8_t unk000[0x161];
    uint8_t flag_161;
};

void bnet_UnlinkAccountFlow_DoPump(TargetObject* self) {
    if (self->flag_161 != 0) {
        bnet_Job_Abort(self);
    }
    bnet_Sequence_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_DoPump(self);
}

// @f4 0x14265c580
extern "C" float real_3f800000;

struct VTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    bool (*func28)(void*);
};

struct Obj {
    uint8_t unk00[0x44];
    float unk44;
};

extern "C" float bnet_UnlinkAccountFlow_GetProgress(Obj* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x120;
    VTable* vtbl = *reinterpret_cast<VTable**>(base);
    if (vtbl->func28(base)) {
        return real_3f800000;
    }
    return self->unk44;
}

// @f4 0x14265c710
namespace ns_bnet_UnlinkAccountFlow_OnAccountUnlinked {
struct Field150 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct Invocable {
    virtual void unk00();
    virtual void invoke();
};

struct Field150;
struct Holder;
Holder* bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(Holder* holder, Field150** field);

struct Holder {
    Invocable* target;
    void (*callback)(void* target);
    Holder(Field150** field, Holder*& out) { out = bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(this, field); }
    ~Holder()
    {
        if (callback != 0)
            callback(target);
    }
};

struct Dispatcher {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void dispatch(Holder* holder);
};

struct Object {
    uint8_t unk000[0x148];
    Dispatcher* dispatcher;
    Field150* field150;
    uint8_t unk158[9];
    uint8_t flag161;
};


void bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_SetStatus(Field150* field, void* data);

// src: PC_PDB_2019 0x14265c710
void bnet_UnlinkAccountFlow_OnAccountUnlinked(Object* object, void* arg2, void* arg3, void* arg4, void* arg5)
{
    if (arg4 != 0)
    {
        object->field150->unk18 = arg4;
        bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_SetStatus(object->field150, arg5);
    }

    if (object->flag161 != 0)
        object->field150->unk18 = (void*)0x3000000000008ULL;

    Holder* result;
    Holder holder(&object->field150, result);

    if (object->dispatcher != 0)
        object->dispatcher->dispatch(result);
    else
        result->target->invoke();
}
}   // namespace ns_bnet_UnlinkAccountFlow_OnAccountUnlinked

// @f4 0x14265c7b0
namespace ns_bnet_UnlinkAccountFlow_OnCompletion {
// src: reasoned from the bnet HttpRequest/CallbackBind symbols in the same
// translation unit (f4blk); the target itself has no PDB name.
namespace bnet {
struct HeldObject { char pad[0x18]; unsigned long long flags; };
struct VT3 { void (*s[4])(void*, void*); };
struct VO3 { void* vtable; };
struct VT1 { void (*s[2])(void*); };
struct VO1 { void* vtable; };
struct Target { char pad0[0x148]; VO3* receiver; HeldObject* obj; char pad158[9]; char flag161; };
struct ScopedPtr { void* obj; void (*release)(void*); ~ScopedPtr(){if(release)release(obj);} };
ScopedPtr bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(void* src);

// The held object goes to the receiver, or straight back when there is none.
static __forceinline void Dispatch(Target* self, const ScopedPtr& held)
{
    VO3* receiver = self->receiver;
    if (receiver) { VT3* vt = (VT3*)receiver->vtable; vt->s[3](receiver, (void*)&held); }
    else { VO1* o = (VO1*)held.obj; VT1* vt = (VT1*)o->vtable; vt->s[1](o); }
}

void bnet_UnlinkAccountFlow_OnCompletion(Target* self)
{
    if (self->flag161) self->obj->flags = 0x3000000000008ull;
    Dispatch(self, bnet_impl_UniquePtrFactory_StaticCast_bnet_std_void_t(&self->obj));
}
}
}   // namespace ns_bnet_UnlinkAccountFlow_OnCompletion
