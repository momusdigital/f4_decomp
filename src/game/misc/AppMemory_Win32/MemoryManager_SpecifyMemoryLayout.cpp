#include <stddef.h>
#include <string.h>

struct MemoryHeap;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
MemoryHeap* MemoryHeap_ctor_bool(void*, size_t, size_t, const char*, bool, bool);
MemoryHeap* ZeroOverheadHeap_ctor(void*, size_t, const char*, bool);

struct MemoryManager {
    unsigned short flags;
    unsigned short iNumHeaps;
    unsigned short iNumPhysicalHeaps;
    MemoryHeap** ppHeaps;
    MemoryHeap** pAllowOtherContextAllocs;
    MemoryHeap* contexts[127];
    void SpecifyMemoryLayout();
};

static inline void* allocateHeapMemory(MemoryManager& heap, size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&heap, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&heap, size, 0, false);
}

inline void* operator new[](size_t size, MemoryManager& heap)
{
    return allocateHeapMemory(heap, size);
}

void MemoryManager::SpecifyMemoryLayout()
{
    memset(contexts, 0, sizeof(contexts));
    iNumHeaps = 3;
    ppHeaps = new (MemoryManager_Instance_cbuffer) MemoryHeap*[iNumHeaps];

    void* memory = allocateHeapMemory(MemoryManager_Instance_cbuffer, 0x2b0);
    ppHeaps[0] = memory ? MemoryHeap_ctor_bool(memory, 0x80000000, 0x5500000, "Default Heap", false, true) : 0;
    contexts[2] = ppHeaps[0];

    memory = allocateHeapMemory(MemoryManager_Instance_cbuffer, 0x38);
    ppHeaps[1] = memory ? ZeroOverheadHeap_ctor(memory, 0x200000, "Static Heap", false) : 0;
    contexts[1] = ppHeaps[1];
    contexts[99] = ppHeaps[1];
    contexts[3] = ppHeaps[1];

    memory = allocateHeapMemory(MemoryManager_Instance_cbuffer, 0x2b0);
    ppHeaps[2] = memory ? MemoryHeap_ctor_bool(memory, 0x20000000, 0x200000, "File Heap", false, true) : 0;
    contexts[9] = ppHeaps[2];
    contexts[79] = ppHeaps[2];
    contexts[80] = ppHeaps[2];
    contexts[78] = ppHeaps[2];
    contexts[77] = ppHeaps[2];
    contexts[9] = ppHeaps[2];
    contexts[14] = ppHeaps[2];
    contexts[10] = ppHeaps[2];
    contexts[16] = ppHeaps[2];
    contexts[103] = ppHeaps[2];
    contexts[98] = ppHeaps[2];
    contexts[95] = ppHeaps[2];
    contexts[97] = ppHeaps[2];
    contexts[108] = ppHeaps[2];
    contexts[100] = ppHeaps[2];
    contexts[88] = ppHeaps[2];
    contexts[105] = ppHeaps[2];
    contexts[104] = ppHeaps[2];
    contexts[115] = ppHeaps[2];
    contexts[82] = ppHeaps[2];
    contexts[81] = ppHeaps[2];
    contexts[67] = ppHeaps[2];
    contexts[70] = ppHeaps[2];
    contexts[68] = ppHeaps[2];
    contexts[71] = ppHeaps[2];
    contexts[72] = ppHeaps[2];
    contexts[73] = ppHeaps[2];
    contexts[75] = ppHeaps[2];
    iNumPhysicalHeaps = 0;
}
