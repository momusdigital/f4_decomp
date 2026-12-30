// Functions of gamebryo/corelibs/nisystem/NiStaticDataManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "types/NiAllocator.h"

// @f4 0x141b3fa00  gamebryo/corelibs/nisystem/NiStaticDataManager.cpp:37
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

enum MEM_CONTEXT { kNetImmerseContext = 0x3b };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
    MEM_CONTEXT previous;

public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previous; }
};

class NiInitOptions {
    NiAllocator* allocator;
    bool ownsAllocator;

public:
    NiInitOptions();
};

class NiStaticDataManager {
public:
    static void Init(const NiInitOptions* options);
};

typedef void (*InitCallback)();
extern "C" InitCallback NiStaticDataManager_ms_pfnRootInitFunction;
extern "C" InitCallback NiStaticDataManager_ms_apfnInitFunctions[16];
extern "C" unsigned int NiStaticDataManager_ms_uiNumLibraries;
extern "C" bool NiStaticDataManager_ms_bAutoCreatedInitOptions;
extern "C" bool NiStaticDataManager_ms_bInitialized;
extern "C" const NiInitOptions* NiStaticDataManager_ms_pkInitOptions;
extern "C" void NiSystemSDM_Init(); // Initializes the core memory manager and system description.

// src: PC_PDB_2019 0x141b3fa00
void NiStaticDataManager::Init(const NiInitOptions* pkOptions)
{
    {
        AutoMemContext context(kNetImmerseContext);
        if (!pkOptions && !NiStaticDataManager_ms_pkInitOptions) {
            void* storage = MemoryManager::GetSingleton().Allocate(sizeof(NiInitOptions), 0, false);
            pkOptions = storage ? new (storage) NiInitOptions : nullptr;
            NiStaticDataManager_ms_bAutoCreatedInitOptions = true;
        } else {
            if (NiStaticDataManager_ms_pkInitOptions)
                pkOptions = NiStaticDataManager_ms_pkInitOptions;
            NiStaticDataManager_ms_bAutoCreatedInitOptions = false;
        }
        NiStaticDataManager_ms_pkInitOptions = pkOptions;
        NiSystemSDM_Init();
        if (NiStaticDataManager_ms_pfnRootInitFunction)
            NiStaticDataManager_ms_pfnRootInitFunction();
        for (unsigned int i = 0; i < NiStaticDataManager_ms_uiNumLibraries; ++i)
            NiStaticDataManager_ms_apfnInitFunctions[i]();
    }
    NiStaticDataManager_ms_bInitialized = true;
}
