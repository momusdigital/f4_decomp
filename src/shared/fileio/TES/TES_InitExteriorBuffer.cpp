#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>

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

extern int32_t uGridsToLoad_uValue_str;
extern int32_t iExteriorBufferSize_uValue_str;

struct TES {
    void TES_InitExteriorBuffer();

    uint8_t unk00[0x68];
    void** pExteriorBuffer;
};

// Reallocates the slot table for the current grid size.
void TES::TES_InitExteriorBuffer() {
    void** old = pExteriorBuffer;
    if (old) {
        GetMemoryManager().Deallocate(old, false);
    }
    uint32_t needed = (uGridsToLoad_uValue_str + 4) * uGridsToLoad_uValue_str + 2;
    if (static_cast<uint32_t>(iExteriorBufferSize_uValue_str) < needed) {
        iExteriorBufferSize_uValue_str = needed;
    }
    if (iExteriorBufferSize_uValue_str) {
        pExteriorBuffer = new void*[iExteriorBufferSize_uValue_str];
        memset(pExteriorBuffer, 0, iExteriorBufferSize_uValue_str * sizeof(void*));
    }
}
