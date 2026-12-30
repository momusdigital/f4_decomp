// Functions of gamebryo/corelibs/nianimation/NiStepColorKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <new>
#include "shared/NiAnimationKey.h"
#include "shared/NiColorA.h"
#include "types/NiStream.h"
#include "types/NiColorKey.h"

// @f4 0x141c50570  gamebryo/corelibs/nianimation/NiStepColorKey.cpp:20
namespace ns_NiStepColorKey_RegisterLoader {
extern void (*NiAnimationKey_ms_loaders_23)();
extern void* NiAnimationKey_ms_curves_23;
extern void (*NiAnimationKey_ms_interps_23)();
extern void* NiAnimationKey_ms_interpd1s_23;
extern void* NiAnimationKey_ms_interpd2s_23;
extern void (*NiAnimationKey_ms_equals_23)();
extern void (*NiAnimationKey_ms_copies_23)();
extern void (*NiAnimationKey_ms_arrays_23)();
extern void (*NiAnimationKey_ms_deletes_23)();
extern void* NiAnimationKey_ms_fillderived_23;
extern void (*NiAnimationKey_ms_saves_23)();
extern void (*NiAnimationKey_ms_inserts_23)();
extern uint8_t NiAnimationKey_ms_keysizes_23;
extern bool bRegistered_NiStepColorKey;

void NiStepColorKey_CreateFromStream();
void NiStepColorKey_SaveToStream();
void NiStepColorKey_Interpolate();
void NiStepColorKey_Equal_address();
void NiStepColorKey_Insert();
void NiStepColorKey_Copy();
void NiStepColorKey_CreateArray();
void NiStepColorKey_DeleteArray();

int NiStepColorKey_RegisterLoader()
{
    if (bRegistered_NiStepColorKey) {
        return 0;
    }
    bRegistered_NiStepColorKey = true;
    NiAnimationKey_ms_loaders_23 = NiStepColorKey_CreateFromStream;
    NiAnimationKey_ms_keysizes_23 = 20;
    NiAnimationKey_ms_saves_23 = NiStepColorKey_SaveToStream;
    NiAnimationKey_ms_curves_23 = 0;
    NiAnimationKey_ms_copies_23 = NiStepColorKey_Copy;
    NiAnimationKey_ms_interpd1s_23 = 0;
    NiAnimationKey_ms_arrays_23 = NiStepColorKey_CreateArray;
    NiAnimationKey_ms_interpd2s_23 = 0;
    NiAnimationKey_ms_deletes_23 = NiStepColorKey_DeleteArray;
    NiAnimationKey_ms_fillderived_23 = 0;
    NiAnimationKey_ms_interps_23 = NiStepColorKey_Interpolate;
    NiAnimationKey_ms_equals_23 = NiStepColorKey_Equal_address;
    NiAnimationKey_ms_inserts_23 = NiStepColorKey_Insert;
    return 1;
}
}   // namespace ns_NiStepColorKey_RegisterLoader

// @f4 0x141c50630  gamebryo/corelibs/nianimation/NiStepColorKey.cpp:25
extern void* NiAnimationKey_ms_interps[];
extern char NiStepColorKey_Interpolate[];
extern unsigned __int64 NiAnimationKey_ms_curves[];
extern void* NiAnimationKey_ms_equals[];
extern char NiStepColorKey_Equal_address[];
extern unsigned __int64 NiAnimationKey_ms_interpd1s[];
extern unsigned __int64 NiAnimationKey_ms_interpd2s[];
extern unsigned __int64 NiAnimationKey_ms_fillderived[];
extern void* NiAnimationKey_ms_inserts[];
void NiStepColorKey_Insert();

void NiStepColorKey_RegisterSupportedFunctions(unsigned int auiArg0, unsigned int auiArg1)
{
	NiAnimationKey_ms_interps[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiStepColorKey_Interpolate;
	NiAnimationKey_ms_curves[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_equals[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiStepColorKey_Equal_address;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_inserts[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiStepColorKey_Insert;
}

// @f4 0x141c507b0  gamebryo/corelibs/nianimation/NiStepColorKey.cpp:128
// NiStream, declared as an opaque stream object.




// src: PDB 1.10.155
struct NiStepColorKey : NiColorKey
{
    // Saves a run of step colour keys; every key of the run is written one after the other.
    static void SaveToStream(NiStream* stream, NiAnimationKey* pkKeys, unsigned int uiNumKeys);
};

// Saves one colour key (a time plus a colour) to the stream.
void NiColorKey_SaveBinary(NiStream* stream, NiColorKey* pkKey);

void NiStepColorKey::SaveToStream(NiStream* stream, NiAnimationKey* pkKeys, unsigned int uiNumKeys)
{
    if (uiNumKeys != 0)
    {
        __int64 uiRemaining = uiNumKeys;
        do
        {
            NiColorKey_SaveBinary(stream, (NiColorKey*)pkKeys);
            pkKeys += 5;
        } while (--uiRemaining != 0);
    }
}

// @f4 0x141c50810  gamebryo/corelibs/nianimation/NiStepColorKey.cpp:37
namespace ns_NiStepColorKey_Copy {
// Same code as 0x1420863b0 (matched). Original name unknown.

void NiStepColorKey_Copy(uint32_t *pkNewKey,uint32_t *pkOrigKey)
{
  *pkNewKey = *pkOrigKey;
  pkNewKey[1] = pkOrigKey[1];
  pkNewKey[2] = pkOrigKey[2];
  pkNewKey[3] = pkOrigKey[3];
  pkNewKey[4] = pkOrigKey[4];
  return;
}
}   // namespace ns_NiStepColorKey_Copy

// @f4 0x141c50900  gamebryo/corelibs/nianimation/NiStepColorKey.cpp:51
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiStepColorKey_DeleteArray(void* apArg1)
{
    if (apArg1 != 0)
    {
        void* rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) - 4);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
    }
}

// @f4 0x141c50bb0  gamebryo/corelibs/nianimation/NiStepColorKey.cpp:20
namespace ns_NiStepColorKeyautoloader_ctor {
struct NiStepColorKeyautoloader;
extern int NiStepColorKeyautoloaderresult;
int NiStepColorKey_RegisterLoader(void*);

void* NiStepColorKeyautoloader_ctor(NiStepColorKeyautoloader* apArg1)
{
    NiStepColorKeyautoloaderresult = NiStepColorKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace ns_NiStepColorKeyautoloader_ctor

// @f4 0x141c50be0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiStepColorKey_vector_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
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

// @f4 0x141c50c70  gamebryo/corelibs/nianimation/NiStepColorKey.inl:28
// Same code as 0x14019c020 (matched). Original name unknown.
void NiColorKey_Equal();

void NiStepColorKey_Equal(void)
{
    NiColorKey_Equal();
    return;
}

// @f4 0x142af2150  gamebryo/corelibs/nianimation/NiStepColorKey.cpp:20
extern uint32_t NiStepColorKeyautoloaderresult;
uint32_t NiStepColorKey_RegisterLoader();

void init_theNiStepColorKeyautoloader()
{
    NiStepColorKeyautoloaderresult = NiStepColorKey_RegisterLoader();
}
