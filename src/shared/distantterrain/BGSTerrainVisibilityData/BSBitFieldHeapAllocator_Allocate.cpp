#include "f4_common.h"

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, uint32_t);
void* MemoryManager_Allocate(void*, size_t, uint32_t, uint32_t);

inline void* operator new[](size_t n)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, n, 0, 0);
}

void BSBitFieldHeapAllocator_Allocate(void** self, unsigned int auiNewSize)
{
    void* old = *self;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, 0);
    *self = 0;
    *self = new int[auiNewSize];
}
