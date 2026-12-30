// Functions of bssystem/BSBasicStreamer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <utility>
#include <windows.h>
#include <intrin.h>

// @f4 0x141b47f50  bssystem/BSBasicStreamer.cpp:34
namespace ns_BSStreamer_ScrapAllocator_Allocate {
struct ScrapHeap;

// The game's memory manager; hands out per-thread scrap heaps.
struct MemoryManager
{
    ScrapHeap* MemoryManager_GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Returns the memory manager, setting it up first if needed.
inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

void* ScrapHeap_Allocate(ScrapHeap* heap, uint32_t size, uint32_t alignment);

// Buffer allocated from the thread's scrap heap.
struct ScrapAllocator
{
    void* BufferA;
    uint32_t uiSize;  // 0x08

    void BSStreamer_ScrapAllocator_Allocate();
};

// Allocates the buffer's block (8-byte aligned) from the scrap heap, setting the heap up first if needed.
void ScrapAllocator::BSStreamer_ScrapAllocator_Allocate()
{
    MemoryManager* manager = GetMemoryManager();
    uint32_t count = uiSize;
    BufferA = ScrapHeap_Allocate(manager->MemoryManager_GetThreadScrapHeap(), count, 8);
}
}   // namespace ns_BSStreamer_ScrapAllocator_Allocate

// @f4 0x141b47fb0  bssystem/BSBasicStreamer.cpp:43
namespace ns_BSStreamer_ScrapAllocator_Free {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void ScrapHeap_Deallocate(void* self, void* ptr);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct ScrapAllocator {
    void* BufferA;
};

extern "C" void BSStreamer_ScrapAllocator_Free(ScrapAllocator* self)
{
    if (self->BufferA == nullptr) {
        return;
    }
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* p = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(p, self->BufferA);
}
}   // namespace ns_BSStreamer_ScrapAllocator_Free
