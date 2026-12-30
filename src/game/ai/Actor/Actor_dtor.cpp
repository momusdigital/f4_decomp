#include "f4_common.h"
#include <intrin.h>
#include "fields/Actor.h"
typedef uint64_t vfunc_t(...);

class Actor;
class BSTSmallArrayHeapAllocatorCore;
class MemoryManager;
void Actor_dtor(uint8_t *self);
class Actor {
public:
    virtual void Predestroy();
};
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};
class MemoryManager {
    friend void ::Actor_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t BSTEventSink_BSTransformDeltaEvent_vftable;
extern uint8_t IMovementState_vftable;
extern uint8_t BSTEventSink_BSMovementDataChangedEvent_vftable;
extern uint8_t BSTEventSink_BSSubGraphActivationUpdate_vftable;
extern uint8_t BSTEventSink_bhkCharacterMoveFinishEvent_vftable;
extern uint8_t BSTEventSink_bhkNonSupportContactEvent_vftable;
extern uint8_t BSTEventSink_bhkCharacterStateChangeEvent_vftable;
extern uint8_t Actor_vftable_TESForm;
extern uint8_t Actor_vftable_BSHandleRefObject;
extern uint8_t Actor_vftable_BSActiveGraphIfInactiveEvent;
extern uint8_t Actor_vftable_BSAnimationGraphEvent;
extern uint8_t Actor_vftable_BGSInventoryListEvent;
extern uint8_t Actor_vftable_IAnimationGraphManagerHolder;
extern uint8_t Actor_vftable_IKeywordFormBase;
extern uint8_t Actor_vftable_ActorValueOwner;
extern uint8_t Actor_vftable_MagicTarget;
extern uint8_t Actor_vftable_ActorState;
extern uint8_t Actor_vftable_BSMovementDataChangedEvent;
extern uint8_t Actor_vftable_BSTransformDeltaEvent;
extern uint8_t Actor_vftable_BSSubGraphActivationUpdate;
extern uint8_t Actor_vftable_bhkCharacterMoveFinishEvent;
extern uint8_t Actor_vftable_bhkNonSupportContactEvent;
extern uint8_t Actor_vftable_bhkCharacterStateChangeEvent;
extern uint8_t Actor_vftable_IPostAnimationChannelUpdateFunctor;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void BipedAnim_dtor(uint8_t *);
void TESObjectREFR_dtor(uint8_t *);
void MagicTarget_dtor(uint8_t *);

void BSTEventSource_ActorCPMEvent_dtor(uint8_t *);
void BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_dtor(uint8_t *);
void BSTEventSource_PerkValueEvents_PerkValueChangedEvent_dtor(uint8_t *);
void BSTEventSource_MovementMessageUpdateRequestImmediate_dtor(uint8_t *);
void ActorValueStorage_dtor(uint8_t *);
void IPostAnimationChannelUpdateFunctor_dtor(uint8_t *);

void BSTArrayBase_dtor(uint8_t *);

uint8_t IMovementInterface_dtor(uint8_t *);

struct SmallArrayCore {
    uint32_t flags;
    uint32_t pad;
    uint8_t *heap;
    uint8_t *Data() { return (flags & 0x80000000) ? (uint8_t *)&heap : heap; }
};
struct SmallArray {
    SmallArrayCore alloc;
    uint32_t size;
    void Destroy()
    {
        if (alloc.Data() != 0) {
            ((::BSTSmallArrayHeapAllocatorCore *)((uint8_t *)&alloc))->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor((uint8_t *)&size);
    }
};

void Actor_dtor(uint8_t *self)
{
    int *v1;
    uint8_t *this_00;
    uint64_t *v2;

    uint8_t loaded = self[0x10b];
    *(uint8_t ***)self = (uint8_t **)(&Actor_vftable_TESForm);
    *(uint8_t ***)(self + 0x20) = (uint8_t **)(&Actor_vftable_BSHandleRefObject);
    *(uint8_t ***)(self + 0x30) = (uint8_t **)(&Actor_vftable_BSActiveGraphIfInactiveEvent);
    *(uint8_t ***)(self + 0x38) = (uint8_t **)(&Actor_vftable_BSAnimationGraphEvent);
    *(uint8_t ***)(self + 0x40) = (uint8_t **)(&Actor_vftable_BGSInventoryListEvent);
    *(uint8_t ***)(self + 0x48) = (uint8_t **)(&Actor_vftable_IAnimationGraphManagerHolder);
    *(uint8_t ***)(self + 0x50) = (uint8_t **)(&Actor_vftable_IKeywordFormBase);
    *(uint8_t ***)(self + 0x58) = (uint8_t **)(&Actor_vftable_ActorValueOwner);
    *(uint8_t ***)(self + 0x110) = (uint8_t **)(&Actor_vftable_MagicTarget);
    *(uint8_t ***)(self + 0x128) = (uint8_t **)(&Actor_vftable_ActorState);
    *(uint8_t ***)(self + 0x138) = (uint8_t **)(&Actor_vftable_BSMovementDataChangedEvent);
    *(uint8_t ***)(self + 0x140) = (uint8_t **)(&Actor_vftable_BSTransformDeltaEvent);
    *(uint8_t ***)(self + 0x148) = (uint8_t **)(&Actor_vftable_BSSubGraphActivationUpdate);
    *(uint8_t ***)(self + 0x150) = (uint8_t **)(&Actor_vftable_bhkCharacterMoveFinishEvent);
    *(uint8_t ***)(self + 0x158) = (uint8_t **)(&Actor_vftable_bhkNonSupportContactEvent);
    *(uint8_t ***)(self + 0x160) = (uint8_t **)(&Actor_vftable_bhkCharacterStateChangeEvent);
    *(uint8_t ***)(self + 0x168) = (uint8_t **)(&Actor_vftable_IPostAnimationChannelUpdateFunctor);
    if (loaded == (uint8_t)0x0) {
        ((::Actor *)(self))->Actor::Predestroy();
    }
    this_00 = *(uint8_t * *)&((fields::Actor *)self)->spBiped_pPtr;
    if (this_00 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*this_00) == 0) {
            BipedAnim_dtor(this_00);
            if (MemoryManager_Instance_uiinitFence != 2) {
                ::MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((::MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(this_00), false);
        }
    }
    ((SmallArray *)(self + 0x3b0))->Destroy();
    ActorValueStorage_dtor((uint8_t *)(self + 0x338));
    v2 = *(uint64_t * *)&((fields::Actor *)self)->spMovementController_pPtr;
    if (v2 != (uint64_t *)0x0) {
        v1 = (int *)(v2 + 1);
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(vfunc_t *)(*(vfunc_t **)*v2))(v2,1);
        }
    }
    BSTEventSource_ActorCPMEvent_dtor((uint8_t *)(self + 0x278));
    BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_dtor ((uint8_t *)(self + 0x220));
    BSTEventSource_PerkValueEvents_PerkValueChangedEvent_dtor ((uint8_t *)(self + 0x1c8));
    BSTEventSource_MovementMessageUpdateRequestImmediate_dtor ((uint8_t *)(self + 0x170));
    IPostAnimationChannelUpdateFunctor_dtor((uint8_t *)(self + 0x168));
    *(uint8_t ***)(self + 0x160) = (uint8_t **)(&BSTEventSink_bhkCharacterStateChangeEvent_vftable);
    *(uint8_t ***)(self + 0x158) = (uint8_t **)(&BSTEventSink_bhkNonSupportContactEvent_vftable);
    *(uint8_t ***)(self + 0x150) = (uint8_t **)(&BSTEventSink_bhkCharacterMoveFinishEvent_vftable);
    *(uint8_t ***)(self + 0x148) = (uint8_t **)(&BSTEventSink_BSSubGraphActivationUpdate_vftable);
    *(uint8_t ***)(self + 0x140) = (uint8_t **)(&BSTEventSink_BSTransformDeltaEvent_vftable);
    *(uint8_t ***)(self + 0x138) = (uint8_t **)(&BSTEventSink_BSMovementDataChangedEvent_vftable);
    *(uint8_t ***)(self + 0x128) = (uint8_t **)(&IMovementState_vftable);
    IMovementInterface_dtor(self + 0x128);
    MagicTarget_dtor((uint8_t *)(self + 0x110));
    TESObjectREFR_dtor(self);
    return;
}
