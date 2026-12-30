// Functions of gamebryo/corelibs/nisystem/NiMemManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "types/NiAllocator.h"
#include "types/NiInitOptions.h"

// @f4 0x141b3f360  gamebryo/corelibs/nisystem/NiMemManager.cpp:30
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* state);
    friend class NiMemManager;
};

extern char MemoryManager_Instance_cbuffer;              // cbuffer: the memory manager storage
extern uint32_t MemoryManager_Instance_uiinitFence;          // uiinitFence



class NiMemManager {
public:
    NiMemManager() : m_pkAllocator(0) {}
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    static void _SDMInit();

    NiAllocator* m_pkAllocator;
};

extern NiMemManager* NiMemManager_ms_pkMemManager;     // NiMemManager_ms_pkMemManager
extern NiInitOptions* NiStaticDataManager_ms_pkInitOptions;    // NiStaticDataManager_ms_pkInitOptions

// src: PC_PDB_2019 0x141b3f360
void NiMemManager::_SDMInit()
{
    NiMemManager_ms_pkMemManager = new NiMemManager;
    NiMemManager_ms_pkMemManager->m_pkAllocator = NiStaticDataManager_ms_pkInitOptions->GetAllocator();
    NiMemManager_ms_pkMemManager->m_pkAllocator->Initialize();
}
