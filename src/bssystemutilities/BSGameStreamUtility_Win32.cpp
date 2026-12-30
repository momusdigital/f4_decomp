// Functions of bssystemutilities/BSGameStreamUtility_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <string>
#include <sstream>
#include <stdlib.h>

// @f4 0x14292d0e0  bssystemutilities/BSGameStreamUtility_Win32.cpp:18
namespace ns_BSGameStreamUtility_QInstance {
extern int S1_BSGameStreamUtility_Win32;
extern unsigned char BSGameStreamUtility_vftable[];
extern void* gameStreamUtilityS;
void* atexit_atonexit(void (*)());
void atexit_BSGameStreamUtility_QInstance_gameStreamUtilityS();

void* BSGameStreamUtility_QInstance()
{
    if ((S1_BSGameStreamUtility_Win32 & 1) == 0)
    {
        S1_BSGameStreamUtility_Win32 = S1_BSGameStreamUtility_Win32 | 1;
        gameStreamUtilityS = BSGameStreamUtility_vftable;
        atexit_atonexit(atexit_BSGameStreamUtility_QInstance_gameStreamUtilityS);
    }
    return &gameStreamUtilityS;
}
}   // namespace ns_BSGameStreamUtility_QInstance

// @f4 0x14292d130
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSGameStreamUtility_dtor(void*, int);

void* BSGameStreamUtility_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSGameStreamUtility_dtor(apArg1, apArg2);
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

// @f4 0x142c0bdd0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char gameStreamUtilityS;
void BSGameStreamUtility_dtor(void *object);

void atexit_BSGameStreamUtility_QInstance_gameStreamUtilityS() { BSGameStreamUtility_dtor(&gameStreamUtilityS); }
