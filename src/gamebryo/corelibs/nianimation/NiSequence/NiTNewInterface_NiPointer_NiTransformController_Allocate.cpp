#include "f4_common.h"

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* allocator, int* state);
void* MemoryManager_Allocate(void* allocator, size_t size, uint32_t alignment, bool flag);

inline void* operator new[](size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

inline void operator delete[](void*)
{
}

struct Slot
{
    uint64_t value;
    Slot() : value(0) {}
    ~Slot() {}
};

// Allocates and zero-initialises an array of slots.
Slot* NiTNewInterface_NiPointer_NiTransformController_Allocate(uint32_t uiNumElements)
{
    return new Slot[uiNumElements];
}
