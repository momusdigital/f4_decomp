// Functions of gamebryo/corelibs/nianimation/NiLinColorKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>
#include "shared/NiAnimationKey.h"

// @f4 0x141c4e350  gamebryo/corelibs/nianimation/NiLinColorKey.cpp:20
namespace ns_NiLinColorKey_RegisterLoader {
extern void (*NiAnimationKey_ms_loaders_19)();
extern void* NiAnimationKey_ms_curves_19;
extern void (*NiAnimationKey_ms_interps_19)();
extern void* NiAnimationKey_ms_interpd1s_19;
extern void* NiAnimationKey_ms_interpd2s_19;
extern void (*NiAnimationKey_ms_equals_19)();
extern void (*NiAnimationKey_ms_copies_19)();
extern void (*NiAnimationKey_ms_arrays_19)();
extern void (*NiAnimationKey_ms_deletes_19)();
extern void* NiAnimationKey_ms_fillderived_19;
extern void (*NiAnimationKey_ms_saves_19)();
extern void (*NiAnimationKey_ms_inserts_19)();
extern uint8_t NiAnimationKey_ms_keysizes_19;
extern bool bRegistered_NiLinColorKey;

void NiLinColorKey_CreateFromStream();
void NiLinColorKey_SaveToStream();
void NiLinColorKey_Interpolate();
void NiLinColorKey_Equal_address();
void NiLinColorKey_Insert();
void NiLinColorKey_Copy();
void NiLinColorKey_CreateArray();
void NiLinColorKey_DeleteArray();

int NiLinColorKey_RegisterLoader()
{
    if (bRegistered_NiLinColorKey) {
        return 0;
    }
    bRegistered_NiLinColorKey = true;
    NiAnimationKey_ms_loaders_19 = NiLinColorKey_CreateFromStream;
    NiAnimationKey_ms_keysizes_19 = 20;
    NiAnimationKey_ms_saves_19 = NiLinColorKey_SaveToStream;
    NiAnimationKey_ms_curves_19 = 0;
    NiAnimationKey_ms_copies_19 = NiLinColorKey_Copy;
    NiAnimationKey_ms_interpd1s_19 = 0;
    NiAnimationKey_ms_arrays_19 = NiLinColorKey_CreateArray;
    NiAnimationKey_ms_interpd2s_19 = 0;
    NiAnimationKey_ms_deletes_19 = NiLinColorKey_DeleteArray;
    NiAnimationKey_ms_fillderived_19 = 0;
    NiAnimationKey_ms_interps_19 = NiLinColorKey_Interpolate;
    NiAnimationKey_ms_equals_19 = NiLinColorKey_Equal_address;
    NiAnimationKey_ms_inserts_19 = NiLinColorKey_Insert;
    return 1;
}
}   // namespace ns_NiLinColorKey_RegisterLoader

// @f4 0x141c4e410  gamebryo/corelibs/nianimation/NiLinColorKey.cpp:25
extern void* NiAnimationKey_ms_interps[];
extern unsigned __int64 NiAnimationKey_ms_curves[];
extern void* NiAnimationKey_ms_equals[];
extern char NiLinColorKey_Equal_address[];
extern unsigned __int64 NiAnimationKey_ms_interpd1s[];
extern unsigned __int64 NiAnimationKey_ms_interpd2s[];
extern unsigned __int64 NiAnimationKey_ms_fillderived[];
extern void* NiAnimationKey_ms_inserts[];
void NiLinColorKey_Interpolate();
void NiLinColorKey_Insert();

void NiLinColorKey_RegisterSupportedFunctions(unsigned int auiArg0, unsigned int auiArg1)
{
	NiAnimationKey_ms_interps[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiLinColorKey_Interpolate;
	NiAnimationKey_ms_curves[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_equals[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiLinColorKey_Equal_address;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_inserts[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiLinColorKey_Insert;
}

// @f4 0x141c4e590  gamebryo/corelibs/nianimation/NiLinColorKey.cpp:127
struct Element20 { uint32_t v[5]; };
void NiColorKey_SaveBinary(void* self, Element20* e);
void ProcessElements(void* self, Element20* p, uint32_t count) { for (uint32_t i = 0; i < count; i++) NiColorKey_SaveBinary(self, p + i); }

// @f4 0x141c4e5f0  gamebryo/corelibs/nianimation/NiLinColorKey.cpp:37
namespace ns_NiLinColorKey_Copy {
// Same code as 0x1420863b0 (matched). Original name unknown.

void NiLinColorKey_Copy(uint32_t *pkNewKey,uint32_t *pkOrigKey)
{
  *pkNewKey = *pkOrigKey;
  pkNewKey[1] = pkOrigKey[1];
  pkNewKey[2] = pkOrigKey[2];
  pkNewKey[3] = pkOrigKey[3];
  pkNewKey[4] = pkOrigKey[4];
  return;
}
}   // namespace ns_NiLinColorKey_Copy

// @f4 0x141c4e6e0  gamebryo/corelibs/nianimation/NiLinColorKey.cpp:51
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void NiLinColorKey_DeleteArray(void* apArg1)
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

// @f4 0x141c4e920  gamebryo/corelibs/nianimation/NiLinColorKey.cpp:58
// src: PC_PDB_2019 0x141c4e920


class NiColor {
public:
    float r;                                                // 0x00
    float g;                                                // 0x04
    float b;                                                // 0x08
    float a;                                                // 0x0c

    NiColor operator*(float f) const
    {
        NiColor out(*this);
        out.r *= f;
        out.g *= f;
        out.b *= f;
        out.a *= f;
        return out;
    }

    NiColor operator+(const NiColor& other) const
    {
        NiColor out(*this);
        out.r += other.r;
        out.g += other.g;
        out.b += other.b;
        out.a += other.a;
        return out;
    }
};

class NiColorKey : public NiAnimationKey {
public:
    NiColor m_Color;                                        // 0x04
};

class NiLinColorKey : public NiColorKey {
public:
    static void Interpolate(float fTime, NiAnimationKey const* pkKey0,
                            NiAnimationKey const* pkKey1, void* pvResult);
};

void NiLinColorKey::Interpolate(float fTime, NiAnimationKey const* pkKey0,
                                NiAnimationKey const* pkKey1, void* pvResult)
{
    const NiColorKey* key0 = (const NiColorKey*)pkKey0;
    const NiColorKey* key1 = (const NiColorKey*)pkKey1;
    NiColor* result = (NiColor*)pvResult;

    *result = key1->m_Color * fTime + key0->m_Color * (1.0f - fTime);
}

// @f4 0x141c4e9f0  gamebryo/corelibs/nianimation/NiLinColorKey.cpp:20
namespace ns_NiLinColorKeyautoloader_ctor {
struct NiLinColorKeyautoloader;
extern int NiLinColorKeyautoloaderresult;
int NiLinColorKey_RegisterLoader(void*);

void* NiLinColorKeyautoloader_ctor(NiLinColorKeyautoloader* apArg1)
{
    NiLinColorKeyautoloaderresult = NiLinColorKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace ns_NiLinColorKeyautoloader_ctor

// @f4 0x141c4ea10  gamebryo/corelibs/nianimation/NiLinColorKey.inl:28
// Same code as 0x14019c020 (matched). Original name unknown.
void NiColorKey_Equal();

void NiLinColorKey_Equal(void)
{
    NiColorKey_Equal();
    return;
}

// @f4 0x142af2060  gamebryo/corelibs/nianimation/NiLinColorKey.cpp:20
namespace ns_init_theNiLinColorKeyautoloader {
extern uint32_t NiLinColorKeyautoloaderresult;
uint32_t NiLinColorKey_RegisterLoader();

void init_theNiLinColorKeyautoloader()
{
    NiLinColorKeyautoloaderresult = NiLinColorKey_RegisterLoader();
}
}   // namespace ns_init_theNiLinColorKeyautoloader
