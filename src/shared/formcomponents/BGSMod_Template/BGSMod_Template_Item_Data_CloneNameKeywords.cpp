#include "f4_common.h"

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* LocalAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

void* operator new[](size_t size)
{
    return LocalAllocate(size);
}

struct Data
{
    char pad00[0x18];
    void** pNameKeywordA;        // 0x18
    char pad20[8];
    uint8_t cKeywords;      // 0x28

    void BGSMod_Template_Item_Data_CloneNameKeywords();
};

// Reallocates the pointer array and copies the old contents into it.
void Data::BGSMod_Template_Item_Data_CloneNameKeywords()
{
    if (cKeywords)
    {
        void** old = pNameKeywordA;
        pNameKeywordA = new void*[cKeywords];
        for (uint32_t i = 0; i < cKeywords; ++i)
            pNameKeywordA[i] = old[i];
    }
}
