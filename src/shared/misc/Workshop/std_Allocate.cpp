#include "f4_common.h"
#include <memory>

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

inline void* operator new(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Allocates raw storage for a number of elements.
Element* std_Allocate_lambda_a3113fde(size_t _Count)
{
    std::allocator<Element> allocator;
    return allocator.allocate(_Count);
}
