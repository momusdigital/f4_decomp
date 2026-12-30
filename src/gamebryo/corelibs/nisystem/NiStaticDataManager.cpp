// Functions of gamebryo/corelibs/nisystem/NiStaticDataManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141b3fb20  gamebryo/corelibs/nisystem/NiStaticDataManager.cpp:73
namespace ns_NiStaticDataManager_Shutdown {
extern "C" void NiSystemSDM_Shutdown();
extern "C" void NiInitOptions_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* arg);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" uint32_t NiStaticDataManager_ms_uiNumLibraries;
extern "C" void* NiStaticDataManager_ms_pfnRootShutdownFunction;
extern "C" uint8_t NiStaticDataManager_ms_bAutoCreatedInitOptions;
extern "C" void* NiStaticDataManager_ms_pkInitOptions;
extern "C" uint8_t NiStaticDataManager_ms_bInitialized;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" void* NiStaticDataManager_ms_apfnShutdownFunctions[];

extern "C" void NiStaticDataManager_Shutdown()
{
    uint32_t i = 0;
    if (NiStaticDataManager_ms_uiNumLibraries > 0) {
        do {
            reinterpret_cast<void(*)()>(NiStaticDataManager_ms_apfnShutdownFunctions[i])();
            ++i;
        } while (i < NiStaticDataManager_ms_uiNumLibraries);
    }
    void* fn = NiStaticDataManager_ms_pfnRootShutdownFunction;
    if (fn != nullptr) {
        reinterpret_cast<void(*)()>(fn)();
    }
    NiSystemSDM_Shutdown();
    if (NiStaticDataManager_ms_bAutoCreatedInitOptions != 0) {
        void* ptr = NiStaticDataManager_ms_pkInitOptions;
        if (ptr != nullptr) {
            NiInitOptions_dtor(ptr);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
        }
    }
    NiStaticDataManager_ms_bInitialized = 0;
}
}   // namespace ns_NiStaticDataManager_Shutdown

// @f4 0x141b3fbd0  gamebryo/corelibs/nisystem/NiStaticDataManager.cpp:96
extern void* NiStaticDataManager_ms_pfnRootInitFunction;
extern void* NiStaticDataManager_ms_pfnRootShutdownFunction;

void NiStaticDataManager_SetRootLibrary(void* value, void* value2)
{
    NiStaticDataManager_ms_pfnRootInitFunction = value;
    NiStaticDataManager_ms_pfnRootShutdownFunction = value2;
}

// @f4 0x141b3fbf0  gamebryo/corelibs/nisystem/NiStaticDataManager.cpp:103
namespace ns_NiStaticDataManager_AddLibrary {
typedef void (*Callback)();

extern Callback NiStaticDataManager_ms_apfnInitFunctions[16];
extern void* NiStaticDataManager_ms_apfnShutdownFunctions[16];
extern uint32_t NiStaticDataManager_ms_uiNumLibraries;
extern char NiStaticDataManager_ms_bInitialized;

void NiStaticDataManager_AddLibrary(Callback pfnInit, void* pfnShutdown)
{
    NiStaticDataManager_ms_apfnInitFunctions[NiStaticDataManager_ms_uiNumLibraries] = pfnInit;
    NiStaticDataManager_ms_apfnShutdownFunctions[NiStaticDataManager_ms_uiNumLibraries] = pfnShutdown;
    ++NiStaticDataManager_ms_uiNumLibraries;
    if (NiStaticDataManager_ms_bInitialized)
        pfnInit();
}
}   // namespace ns_NiStaticDataManager_AddLibrary

// @f4 0x141b3fc30  gamebryo/corelibs/nisystem/NiStaticDataManager.cpp:117
namespace ns_NiStaticDataManager_RemoveLibrary {
// src: PC_PDB_2019 (class name and RemoveLibrary)
class NiStaticDataManager {
public:
    typedef void (*InitFunction)();
    typedef void (*ShutdownFunction)();

    static void RemoveLibrary(InitFunction pfnInit, ShutdownFunction pfnShutdown);
};

// The registered libraries: init and shutdown functions in parallel, their count, and whether shutdown has started.
// Reasoned names.
extern NiStaticDataManager::InitFunction NiStaticDataManager_ms_apfnInitFunctions[16];
extern NiStaticDataManager::ShutdownFunction NiStaticDataManager_ms_apfnShutdownFunctions[16];
extern unsigned int NiStaticDataManager_ms_uiNumLibraries;
extern bool NiStaticDataManager_ms_bInitialized;

// src: PC_PDB_2019 0x141b3fc30
void NiStaticDataManager::RemoveLibrary(InitFunction pfnInit, ShutdownFunction pfnShutdown)
{
    unsigned int i;
    for (i = 0; i < NiStaticDataManager_ms_uiNumLibraries; i++) {
        if (NiStaticDataManager_ms_apfnInitFunctions[i] == pfnInit && NiStaticDataManager_ms_apfnShutdownFunctions[i] == pfnShutdown) {
            break;
        }
    }

    if (NiStaticDataManager_ms_bInitialized) {
        pfnShutdown();
    }

    for (; i < NiStaticDataManager_ms_uiNumLibraries - 1; i++) {
        NiStaticDataManager_ms_apfnInitFunctions[i] = NiStaticDataManager_ms_apfnInitFunctions[i + 1];
        NiStaticDataManager_ms_apfnShutdownFunctions[i] = NiStaticDataManager_ms_apfnShutdownFunctions[i + 1];
    }
    NiStaticDataManager_ms_uiNumLibraries--;
}
}   // namespace ns_NiStaticDataManager_RemoveLibrary

// @f4 0x141b3fd10
namespace ns_NiInitOptions_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiInitOptions_dtor(void*, int);

void* NiInitOptions_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiInitOptions_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NiInitOptions_scalar_deleting_dtor
