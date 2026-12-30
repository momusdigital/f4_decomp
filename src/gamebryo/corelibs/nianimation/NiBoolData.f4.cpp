// Functions of gamebryo/corelibs/nianimation/NiBoolData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x141c33810  gamebryo/corelibs/nianimation/NiBoolData.cpp:24
namespace ns_NiBoolData_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

extern volatile long NiRefObject_ms_uiObjects;

// src: RTTI
class NiRefObject {
public:
    __forceinline virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }

    volatile long refCount;
};

// src: RTTI
class NiBoolData : public NiRefObject {
public:
    __forceinline virtual ~NiBoolData() {
        if (keys) {
            void* block = keys - 4;
            GetMemoryManager()->Deallocate(block, false);
        }
    }

    uint64_t unk10;
    uint8_t* keys;
};

// Destroys the bool data (non-deleting).
void NiBoolData_dtor(NiBoolData* data) {
    data->NiBoolData::~NiBoolData();
}
}   // namespace ns_NiBoolData_dtor
