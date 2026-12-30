// twin propagate: copied from matched 0x141405f60 (imm-masked-identical body), references renamed positionally; constants substituted
#include "f4_common.h"
#include <intrin.h>

// Papyrus ObjectReference native (name is context only). Builds a deferred functor holding the
// object's handle, the stack id and a counted VM reference, and queues it with the VM singleton.

extern char MemoryManager_Instance_cbuffer;      // memory manager heap
extern uint32_t MemoryManager_Instance_uiinitFence;  // memory manager init state
extern void *BSTSingletonSDMBase_pinstanceS_GameVM;     // VM singleton pointer

inline void *operator new(size_t, void *p) { return p; }
inline void operator delete(void *, void *) {}

struct RefCounted {
    void *vtable;               // +0x00
    int32_t refCount;           // +0x08
};

struct RefCountedPtr {
    RefCounted *ptr;
    RefCountedPtr(RefCounted *p) : ptr(p) {
        if (ptr != 0) {
            _InterlockedIncrement(reinterpret_cast<long *>(&ptr->refCount));
        }
    }
};

void MemoryManager_UpdateInitState(char *memoryManager, uint32_t *initState);
void *MemoryManager_Allocate(void *memoryManager, uint64_t size, uint32_t align, bool aligned);
uint32_t *TESObjectREFR_GetHandle(void *object, uint32_t *handleStorage);

namespace GameScript {

class DelayFunctor {
public:
    virtual ~DelayFunctor();
    int32_t refCount;           // +0x08
    uint32_t stackId;           // +0x0c

    DelayFunctor(uint32_t id) : refCount(0), stackId(id) {}
};

namespace {

class ForceAddRemoveRagdollFunctor : public DelayFunctor {
public:
    uint32_t handle;              // +0x10
    uint32_t field_14;            // +0x14
    RefCountedPtr virtualMachine; // +0x18
    uint8_t enableFlag;           // +0x20

    virtual ~ForceAddRemoveRagdollFunctor();

    ForceAddRemoveRagdollFunctor(uint32_t id, uint32_t *handlePtr, RefCounted *vm, uint8_t flag)
        : DelayFunctor(id)
        , handle(*handlePtr)
        , virtualMachine(vm)
        , enableFlag(flag)
    {
    }
};

} // namespace
} // namespace GameScript

bool GameVM_QueuePostRenderCall(void *gameVM, GameScript::DelayFunctor **pending);

// Papyrus native body: returns the result of queueing the functor.
bool GameScript_latentMem_ObjectReference_ForceAddRagdollToWorld(RefCounted *apVM, uint32_t auiStackID, void *apSelf)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void *raw = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, false);
    GameScript::DelayFunctor *functor;
    if (raw != 0) {
        uint32_t handleStorage;
        uint32_t *handle = TESObjectREFR_GetHandle(apSelf, &handleStorage);
        functor = new (raw) GameScript::ForceAddRemoveRagdollFunctor(auiStackID, handle, apVM, 1);
    } else {
        functor = 0;
    }
    GameScript::DelayFunctor *pending = functor;
    if (pending != 0) {
        _InterlockedIncrement(reinterpret_cast<long *>(&pending->refCount));
    }
    bool queued = GameVM_QueuePostRenderCall(BSTSingletonSDMBase_pinstanceS_GameVM, &pending);
    GameScript::DelayFunctor *released = pending;
    if (released != 0 && _InterlockedDecrement(reinterpret_cast<long *>(&released->refCount)) == 0) {
        delete released;
    }
    return queued;
}
