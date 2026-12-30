#include "f4_common.h"
#include "MemoryManager.h"
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
// The engine's heap.  src: modding community (MemoryManager)
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

inline void* operator new[](size_t size) {
    return GetMemoryManager().Allocate(size, 0, false);
}

struct Owner;

#pragma pack(push, 4)
struct WeightSlot {
    WeightSlot() : weight(-1.0f), first(0), second(0) {}
    ~WeightSlot();

    float weight;
    void* first;
    void* second;
};
#pragma pack(pop)

void NiColorKey_LoadBinary(WeightSlot* slot, Owner* owner);

// Allocates count slots and binds each to the owner.
WeightSlot* NiLinColorKey_CreateFromStream(Owner* kStream, uint32_t uiNumKeys) {
    WeightSlot* slots = new WeightSlot[uiNumKeys];
    for (uint32_t i = 0; i < uiNumKeys; ++i) {
        NiColorKey_LoadBinary(&slots[i], kStream);
    }
    return slots;
}
