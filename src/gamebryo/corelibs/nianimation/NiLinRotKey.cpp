// Functions of gamebryo/corelibs/nianimation/NiLinRotKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "shared/NiQuaternion.h"

// @f4 0x141c4f770  gamebryo/corelibs/nianimation/NiLinRotKey.cpp:20
namespace ns_NiLinRotKey_RegisterLoader {
extern void (*NiAnimationKey_ms_loaders_13)();
extern void* NiAnimationKey_ms_curves_13;
extern void (*NiAnimationKey_ms_interps_13)();
extern void* NiAnimationKey_ms_interpd1s_13;
extern void* NiAnimationKey_ms_interpd2s_13;
extern void (*NiAnimationKey_ms_equals_13)();
extern void (*NiAnimationKey_ms_copies_13)();
extern void (*NiAnimationKey_ms_arrays_13)();
extern void (*NiAnimationKey_ms_deletes_13)();
extern void (*NiAnimationKey_ms_inserts_13)();
extern void (*NiAnimationKey_ms_saves_13)();
extern void (*NiAnimationKey_ms_fillderived_13)();
extern uint8_t NiAnimationKey_ms_keysizes_13;
extern bool bRegistered_NiLinRotKey;

void NiLinRotKey_CreateFromStream();
void NiLinRotKey_SaveToStream();
void NiLinRotKey_Copy();
void NiLinRotKey_CreateArray();
void NiLinRotKey_DeleteArray();
void NiLinRotKey_Insert();
void NiLinRotKey_Interpolate();
void NiLinRotKey_FillDerivedVals();
void NiLinRotKey_Equal();

uint32_t NiLinRotKey_RegisterLoader()
{
    if (bRegistered_NiLinRotKey) {
        return 0;
    }
    bRegistered_NiLinRotKey = true;
    NiAnimationKey_ms_loaders_13 = NiLinRotKey_CreateFromStream;
    NiAnimationKey_ms_keysizes_13 = 20;
    NiAnimationKey_ms_saves_13 = NiLinRotKey_SaveToStream;
    NiAnimationKey_ms_curves_13 = 0;
    NiAnimationKey_ms_copies_13 = NiLinRotKey_Copy;
    NiAnimationKey_ms_interpd1s_13 = 0;
    NiAnimationKey_ms_arrays_13 = NiLinRotKey_CreateArray;
    NiAnimationKey_ms_interpd2s_13 = 0;
    NiAnimationKey_ms_deletes_13 = NiLinRotKey_DeleteArray;
    NiAnimationKey_ms_interps_13 = NiLinRotKey_Interpolate;
    NiAnimationKey_ms_equals_13 = NiLinRotKey_Equal;
    NiAnimationKey_ms_fillderived_13 = NiLinRotKey_FillDerivedVals;
    NiAnimationKey_ms_inserts_13 = NiLinRotKey_Insert;
    return 1;
}
}   // namespace ns_NiLinRotKey_RegisterLoader

// @f4 0x141c4f830  gamebryo/corelibs/nianimation/NiLinRotKey.cpp:25
extern "C" {
void NiLinRotKey_Interpolate(void);
void NiLinRotKey_Equal(void);
void NiLinRotKey_FillDerivedVals(void);
void NiLinRotKey_Insert(void);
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
    NiAnimationKey_ms_interps[idx] = (void*)&NiLinRotKey_Interpolate;
    NiAnimationKey_ms_curves[idx] = 0;
    NiAnimationKey_ms_equals[idx] = (void*)&NiLinRotKey_Equal;
    NiAnimationKey_ms_interpd1s[idx] = 0;
    NiAnimationKey_ms_fillderived[idx] = (void*)&NiLinRotKey_FillDerivedVals;
    NiAnimationKey_ms_interpd2s[idx] = 0;
    NiAnimationKey_ms_inserts[idx] = (void*)&NiLinRotKey_Insert;
}

// @f4 0x141c4f9c0  gamebryo/corelibs/nianimation/NiLinRotKey.cpp:133
struct Element20 { uint32_t v[5]; };
void NiRotKey_SaveBinary(void* self, Element20* e);
void ProcessElements(void* self, Element20* p, uint32_t count) { for (uint32_t i = 0; i < count; i++) NiRotKey_SaveBinary(self, p + i); }

// @f4 0x141c4fa20  gamebryo/corelibs/nianimation/NiLinRotKey.cpp:43
namespace ns_NiLinRotKey_Copy {
// Same code as 0x1420863b0 (matched). Original name unknown.

void NiLinRotKey_Copy(uint32_t *pkNewKey,uint32_t *pkOrigKey)
{
  *pkNewKey = *pkOrigKey;
  pkNewKey[1] = pkOrigKey[1];
  pkNewKey[2] = pkOrigKey[2];
  pkNewKey[3] = pkOrigKey[3];
  pkNewKey[4] = pkOrigKey[4];
  return;
}
}   // namespace ns_NiLinRotKey_Copy

// @f4 0x141c4fb20  gamebryo/corelibs/nianimation/NiLinRotKey.cpp:57
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiLinRotKey_DeleteArray(void* apArg1)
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

// @f4 0x141c4fdc0  gamebryo/corelibs/nianimation/NiLinRotKey.cpp:64
namespace ns_NiLinRotKey_Interpolate {
struct RotationKey { float time; NiQuaternion value; };

void NiLinRotKey_Interpolate(float fTime, const RotationKey* pKey0, const RotationKey* pKey1, NiQuaternion* pResult)
{
    pResult->Slerp(fTime, pKey0->value, pKey1->value);
}
}   // namespace ns_NiLinRotKey_Interpolate

// @f4 0x141c4fde0  gamebryo/corelibs/nianimation/NiLinRotKey.cpp:37
namespace ns_NiLinRotKey_FillDerivedVals {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiRotKey_FillDerivedVals();

void NiLinRotKey_FillDerivedVals(void)
{
    NiRotKey_FillDerivedVals();
    return;
}
}   // namespace ns_NiLinRotKey_FillDerivedVals

// @f4 0x141c4fdf0  gamebryo/corelibs/nianimation/NiLinRotKey.inl:17
void NiQuaternion_ctor(float* object, float first, float second, float third, float fourth);

struct Object
{
    float unknown000;
    float unknown004;
};

Object* NiLinRotKey_ctor(Object* object)
{
    object->unknown000 = -1.0f;
    NiQuaternion_ctor(&object->unknown004, 0.0f, 0.0f, 0.0f, 0.0f);
    return object;
}

// @f4 0x141c4fe20  gamebryo/corelibs/nianimation/NiLinRotKey.cpp:20
extern int NiLinRotKeyautoloaderresult;
int NiLinRotKey_RegisterLoader(void*);

void* NiLinRotKeyautoloader_ctor(void* apArg1)
{
    NiLinRotKeyautoloaderresult = NiLinRotKey_RegisterLoader(apArg1);
    return apArg1;
}

// @f4 0x141c4fe50
namespace ns_NiLinRotKey_vector_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiLinRotKey_vector_deleting_dtor(void* apArg1, unsigned char apArg2)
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
}   // namespace ns_NiLinRotKey_vector_deleting_dtor

// @f4 0x141c4fee0  gamebryo/corelibs/nianimation/NiLinRotKey.inl:35
namespace ns_NiLinRotKey_Equal {
// Same code as 0x14019c020 (matched). Original name unknown.
void NiRotKey_Equal();

void NiLinRotKey_Equal(void)
{
    NiRotKey_Equal();
    return;
}
}   // namespace ns_NiLinRotKey_Equal

// @f4 0x142af2110  gamebryo/corelibs/nianimation/NiLinRotKey.cpp:20
namespace ns_init_theNiLinRotKeyautoloader {
extern uint32_t NiLinRotKeyautoloaderresult;
uint32_t NiLinRotKey_RegisterLoader();

void init_theNiLinRotKeyautoloader()
{
    NiLinRotKeyautoloaderresult = NiLinRotKey_RegisterLoader();
}
}   // namespace ns_init_theNiLinRotKeyautoloader
