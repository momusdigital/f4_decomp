// Functions of gamebryo/corelibs/nianimation/NiLinFloatKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>

// @f4 0x141c4ea20  gamebryo/corelibs/nianimation/NiLinFloatKey.cpp:23
namespace ns_NiLinFloatKey_RegisterLoader {
extern void (*NiAnimationKey_ms_loaders_1)();
extern void* NiAnimationKey_ms_curves_1;
extern void (*NiAnimationKey_ms_interps_1)();
extern void* NiAnimationKey_ms_interpd1s_1;
extern void* NiAnimationKey_ms_interpd2s_1;
extern void (*NiAnimationKey_ms_equals_1)();
extern void (*NiAnimationKey_ms_copies_1)();
extern void (*NiAnimationKey_ms_arrays_1)();
extern void (*NiAnimationKey_ms_deletes_1)();
extern void (*NiAnimationKey_ms_inserts_1)();
extern void (*NiAnimationKey_ms_saves_1)();
extern void (*NiAnimationKey_ms_fillderived_1)();
extern uint8_t NiAnimationKey_ms_keysizes_1;
extern bool bRegistered_NiLinFloatKey;

void NiLinFloatKey_CreateFromStream();
void NiLinFloatKey_SaveToStream();
void NiLinFloatKey_Copy();
void NiLinFloatKey_CreateArray();
void NiLinFloatKey_DeleteArray();
void NiLinFloatKey_Insert();
void NiLinFloatKey_Interpolate();
void NiLinFloatKey_Equal();
void NiLinFloatKey_FillDerivedVals();

uint32_t NiLinFloatKey_RegisterLoader()
{
    if (bRegistered_NiLinFloatKey) {
        return 0;
    }
    bRegistered_NiLinFloatKey = true;
    NiAnimationKey_ms_loaders_1 = NiLinFloatKey_CreateFromStream;
    NiAnimationKey_ms_keysizes_1 = 8;
    NiAnimationKey_ms_saves_1 = NiLinFloatKey_SaveToStream;
    NiAnimationKey_ms_curves_1 = 0;
    NiAnimationKey_ms_copies_1 = NiLinFloatKey_Copy;
    NiAnimationKey_ms_interpd1s_1 = 0;
    NiAnimationKey_ms_arrays_1 = NiLinFloatKey_CreateArray;
    NiAnimationKey_ms_interpd2s_1 = 0;
    NiAnimationKey_ms_deletes_1 = NiLinFloatKey_DeleteArray;
    NiAnimationKey_ms_interps_1 = NiLinFloatKey_Interpolate;
    NiAnimationKey_ms_equals_1 = NiLinFloatKey_Equal;
    NiAnimationKey_ms_fillderived_1 = NiLinFloatKey_FillDerivedVals;
    NiAnimationKey_ms_inserts_1 = NiLinFloatKey_Insert;
    return 1;
}
}   // namespace ns_NiLinFloatKey_RegisterLoader

// @f4 0x141c4eae0  gamebryo/corelibs/nianimation/NiLinFloatKey.cpp:28
namespace ns_NiLinFloatKey_RegisterSupportedFunctions {
extern "C" {
void NiLinFloatKey_Interpolate(void);
void NiLinFloatKey_Equal(void);
void NiLinFloatKey_FillDerivedVals(void);
void NiLinFloatKey_Insert(void);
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
void RegisterHandlerSlot(int eContent, int eType) {
    intptr_t idx = (intptr_t)eContent * 6 + eType;
    NiAnimationKey_ms_interps[idx] = (void*)&NiLinFloatKey_Interpolate;
    NiAnimationKey_ms_curves[idx] = 0;
    NiAnimationKey_ms_equals[idx] = (void*)&NiLinFloatKey_Equal;
    NiAnimationKey_ms_interpd1s[idx] = 0;
    NiAnimationKey_ms_fillderived[idx] = (void*)&NiLinFloatKey_FillDerivedVals;
    NiAnimationKey_ms_interpd2s[idx] = 0;
    NiAnimationKey_ms_inserts[idx] = (void*)&NiLinFloatKey_Insert;
}
}   // namespace ns_NiLinFloatKey_RegisterSupportedFunctions

// @f4 0x141c4ec60  gamebryo/corelibs/nianimation/NiLinFloatKey.cpp:144
void NiFloatKey_SaveBinary(void* self, void** e);
void ProcessElements(void* self, void** p, uint32_t count) { for (uint32_t i = 0; i < count; i++) NiFloatKey_SaveBinary(self, p + i); }

// @f4 0x141c4ecc0  gamebryo/corelibs/nianimation/NiLinFloatKey.cpp:63
namespace ns_NiLinFloatKey_Copy {
void NiLinFloatKey_Copy(unsigned* pkNewKey, const unsigned* pkOrigKey)
{
    pkNewKey[0] = pkOrigKey[0];
    pkNewKey[1] = pkOrigKey[1];
}
}   // namespace ns_NiLinFloatKey_Copy

// @f4 0x141c4ed80  gamebryo/corelibs/nianimation/NiLinFloatKey.cpp:77
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiLinFloatKey_DeleteArray(void* apArg1)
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

// @f4 0x141c4ef80  gamebryo/corelibs/nianimation/NiLinFloatKey.cpp:52
namespace ns_NiLinFloatKey_Interpolate {
float NiInterpScalar_Linear(uint64_t, float, float);

float NiLinFloatKey_Interpolate(uint64_t fTime, uint64_t pKey0, uint64_t pKey1, uint64_t pResult)
{
    const float value1 = *reinterpret_cast<const float*>(pKey1 + 0x4);
    const float value2 = *reinterpret_cast<const float*>(pKey0 + 0x4);
    const float callResult1 = NiInterpScalar_Linear(fTime, value2, value1);
    *reinterpret_cast<float*>(pResult) = callResult1;
    return callResult1;
}
}   // namespace ns_NiLinFloatKey_Interpolate

// @f4 0x141c4efb0  gamebryo/corelibs/nianimation/NiLinFloatKey.cpp:46
// Same code as 0x14019c020 (matched). Original name unknown.
void NiFloatKey_Equal();

void NiLinFloatKey_Equal(void)
{
    NiFloatKey_Equal();
    return;
}

// @f4 0x141c4efc0  gamebryo/corelibs/nianimation/NiLinFloatKey.cpp:40
namespace ns_NiLinFloatKey_FillDerivedVals {
// Same code as 0x140043a30 (matched). Original name unknown.

void NiLinFloatKey_FillDerivedVals()
{
}
}   // namespace ns_NiLinFloatKey_FillDerivedVals

// @f4 0x141c4efd0  gamebryo/corelibs/nianimation/NiLinFloatKey.cpp:23
extern int NiLinFloatKeyautoloaderresult;
int NiLinFloatKey_RegisterLoader(void*);

void* NiLinFloatKeyautoloader_ctor(void* apArg1)
{
    NiLinFloatKeyautoloaderresult = NiLinFloatKey_RegisterLoader(apArg1);
    return apArg1;
}

// @f4 0x142af2080  gamebryo/corelibs/nianimation/NiLinFloatKey.cpp:23
namespace ns_init_theNiLinFloatKeyautoloader {
extern uint32_t NiLinFloatKeyautoloaderresult;
uint32_t NiLinFloatKey_RegisterLoader();

void init_theNiLinFloatKeyautoloader()
{
    NiLinFloatKeyautoloaderresult = NiLinFloatKey_RegisterLoader();
}
}   // namespace ns_init_theNiLinFloatKeyautoloader
