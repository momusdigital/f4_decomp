#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"

extern __declspec(thread) uint32_t etMemContextS;


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* operator new[](size_t size, MemoryManager& manager)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&manager, &MemoryManager_Instance_uiinitFence);
    }
    return manager.Allocate(size, 0, false);
}

inline void operator delete[](void* block, MemoryManager& manager)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&manager, &MemoryManager_Instance_uiinitFence);
    }
    manager.Deallocate(block, false);
}

struct Unknown_ContextScope {
    Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class Unknown_Item;

class BGSIdleCollection {
public:
    void* unk00;
    uint8_t cIdleFlags;
    uint8_t cIdleCount;
    Unknown_Item** pIdleArray;

    void BGSIdleCollection_RemoveIdleAtIndex(uint32_t index);
};

// Removes the entry at index from the pointer array, reallocating the array one smaller.
void BGSIdleCollection::BGSIdleCollection_RemoveIdleAtIndex(uint32_t aiIndex)
{
    Unknown_ContextScope context(0x62);
    if (aiIndex < cIdleCount) {
        if (cIdleCount == 1) {
            Unknown_Item** old = pIdleArray;
            cIdleCount = 0;
            operator delete[](old, MemoryManager_Instance_cbuffer);
            pIdleArray = nullptr;
        } else {
            --cIdleCount;
            Unknown_Item** items = new (MemoryManager_Instance_cbuffer) Unknown_Item*[cIdleCount];
            int32_t before = aiIndex;
            if (before > 0) {
                memcpy(items, pIdleArray, before * sizeof(Unknown_Item*));
            }
            int32_t after = cIdleCount - aiIndex;
            if (after > 0) {
                memcpy(&items[aiIndex], &pIdleArray[aiIndex + 1], after * sizeof(Unknown_Item*));
            }
            operator delete[](pIdleArray, MemoryManager_Instance_cbuffer);
            pIdleArray = items;
        }
    }
}

