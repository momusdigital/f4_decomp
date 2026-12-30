// Functions of gamebryo/corelibs/nianimation/NiStepBoolKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x141c4fef0  gamebryo/corelibs/nianimation/NiStepBoolKey.cpp:23
namespace ns_NiStepBoolKey_RegisterLoader {
extern void (*NiAnimationKey_ms_loaders_35)();
extern void* NiAnimationKey_ms_curves_35;
extern void (*NiAnimationKey_ms_interps_35)();
extern void* NiAnimationKey_ms_interpd1s_35;
extern void* NiAnimationKey_ms_interpd2s_35;
extern void (*NiAnimationKey_ms_equals_35)();
extern void (*NiAnimationKey_ms_copies_35)();
extern void (*NiAnimationKey_ms_arrays_35)();
extern void (*NiAnimationKey_ms_deletes_35)();
extern void (*NiAnimationKey_ms_inserts_35)();
extern void (*NiAnimationKey_ms_saves_35)();
extern void (*NiAnimationKey_ms_fillderived_35)();
extern uint8_t NiAnimationKey_ms_keysizes_35;
extern bool bRegistered_NiStepBoolKey;

void NiStepBoolKey_CreateFromStream();
void NiStepBoolKey_SaveToStream();
void NiStepBoolKey_Copy();
void NiStepBoolKey_CreateArray();
void NiStepBoolKey_DeleteArray();
void NiStepBoolKey_Insert();
void NiStepBoolKey_Interpolate_address();
void NiStepBoolKey_Equal();
void NiStepBoolKey_FillDerivedVals();

uint32_t NiStepBoolKey_RegisterLoader()
{
    if (bRegistered_NiStepBoolKey) {
        return 0;
    }
    bRegistered_NiStepBoolKey = true;
    NiAnimationKey_ms_loaders_35 = NiStepBoolKey_CreateFromStream;
    NiAnimationKey_ms_keysizes_35 = 8;
    NiAnimationKey_ms_saves_35 = NiStepBoolKey_SaveToStream;
    NiAnimationKey_ms_curves_35 = 0;
    NiAnimationKey_ms_copies_35 = NiStepBoolKey_Copy;
    NiAnimationKey_ms_interpd1s_35 = 0;
    NiAnimationKey_ms_arrays_35 = NiStepBoolKey_CreateArray;
    NiAnimationKey_ms_interpd2s_35 = 0;
    NiAnimationKey_ms_deletes_35 = NiStepBoolKey_DeleteArray;
    NiAnimationKey_ms_interps_35 = NiStepBoolKey_Interpolate_address;
    NiAnimationKey_ms_equals_35 = NiStepBoolKey_Equal;
    NiAnimationKey_ms_fillderived_35 = NiStepBoolKey_FillDerivedVals;
    NiAnimationKey_ms_inserts_35 = NiStepBoolKey_Insert;
    return 1;
}
}   // namespace ns_NiStepBoolKey_RegisterLoader

// @f4 0x141c4ffb0  gamebryo/corelibs/nianimation/NiStepBoolKey.cpp:28
extern "C" {
void NiStepBoolKey_Interpolate(void);
void NiStepBoolKey_Equal(void);
void NiStepBoolKey_FillDerivedVals(void);
void NiStepBoolKey_Insert(void);
extern void* NiAnimationKey_ms_interps[];
extern void* NiAnimationKey_ms_curves[];
extern void* NiAnimationKey_ms_equals[];
extern void* NiAnimationKey_ms_interpd1s[];
extern void* NiAnimationKey_ms_fillderived[];
extern void* NiAnimationKey_ms_interpd2s[];
extern void* NiAnimationKey_ms_inserts[];
}

// Registers handler slot callbacks in global dispatch tables.
// src: reasoned name
void RegisterHandlerSlot(int a, int b) {
    intptr_t idx = (intptr_t)a * 6 + b;
    NiAnimationKey_ms_interps[idx] = (void*)&NiStepBoolKey_Interpolate;
    NiAnimationKey_ms_curves[idx] = 0;
    NiAnimationKey_ms_equals[idx] = (void*)&NiStepBoolKey_Equal;
    NiAnimationKey_ms_interpd1s[idx] = 0;
    NiAnimationKey_ms_fillderived[idx] = (void*)&NiStepBoolKey_FillDerivedVals;
    NiAnimationKey_ms_interpd2s[idx] = 0;
    NiAnimationKey_ms_inserts[idx] = (void*)&NiStepBoolKey_Insert;
}

// @f4 0x141c50130  gamebryo/corelibs/nianimation/NiStepBoolKey.cpp:132
void NiBoolKey_SaveBinary(void* self, void** e);
void ProcessElements(void* self, void** p, uint32_t count) { for (uint32_t i = 0; i < count; i++) NiBoolKey_SaveBinary(self, p + i); }

// @f4 0x141c50190  gamebryo/corelibs/nianimation/NiStepBoolKey.cpp:51
namespace ns_NiStepBoolKey_Copy {
struct Record { unsigned id; unsigned char flag; };

void NiStepBoolKey_Copy(Record* pkNewKey, const Record* pkOrigKey)
{
    pkNewKey->id = pkOrigKey->id;
    pkNewKey->flag = pkOrigKey->flag;
}
}   // namespace ns_NiStepBoolKey_Copy

// @f4 0x141c50250  gamebryo/corelibs/nianimation/NiStepBoolKey.cpp:65
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiStepBoolKey_DeleteArray(void* apArg1)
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

// @f4 0x141c50450  gamebryo/corelibs/nianimation/NiStepBoolKey.cpp:40
namespace ns_NiStepBoolKey_Interpolate {
struct Entry { unsigned unknown; unsigned char value; };
extern const float real_3f800000;

void NiStepBoolKey_Interpolate(float fTime, const Entry* pKey0, const Entry* pKey1, unsigned char* pResult)
{
    if (!(fTime >= real_3f800000))
        *pResult = pKey0->value;
    else
        *pResult = pKey1->value;
}
}   // namespace ns_NiStepBoolKey_Interpolate

// @f4 0x141c50490  gamebryo/corelibs/nianimation/NiStepBoolKey.cpp:23
namespace ns_NiStepBoolKeyautoloader_ctor {
struct NiStepBoolKeyautoloader;
extern int NiStepBoolKeyautoloaderresult;
int NiStepBoolKey_RegisterLoader(void*);

void* NiStepBoolKeyautoloader_ctor(NiStepBoolKeyautoloader* apArg1)
{
    NiStepBoolKeyautoloaderresult = NiStepBoolKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace ns_NiStepBoolKeyautoloader_ctor

// @f4 0x141c504c0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiStepBoolKey_vector_deleting_dtor(void* apArg1, unsigned char apArg2)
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

// @f4 0x141c50550  gamebryo/corelibs/nianimation/NiStepBoolKey.inl:28
namespace ns_NiStepBoolKey_Equal {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiBoolKey_Equal();

void NiStepBoolKey_Equal(void)
{
    NiBoolKey_Equal();
    return;
}
}   // namespace ns_NiStepBoolKey_Equal

// @f4 0x141c50560  gamebryo/corelibs/nianimation/NiStepBoolKey.inl:34
namespace ns_NiStepBoolKey_FillDerivedVals {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiStepBoolKey_FillDerivedVals()
{
}
}   // namespace ns_NiStepBoolKey_FillDerivedVals

// @f4 0x142af2130  gamebryo/corelibs/nianimation/NiStepBoolKey.cpp:23
namespace ns_init_theNiStepBoolKeyautoloader {
extern uint32_t NiStepBoolKeyautoloaderresult;
uint32_t NiStepBoolKey_RegisterLoader();

void init_theNiStepBoolKeyautoloader()
{
    NiStepBoolKeyautoloaderresult = NiStepBoolKey_RegisterLoader();
}
}   // namespace ns_init_theNiStepBoolKeyautoloader
