// Functions of bshavok/bhkWorldM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include "types/NiRTTI.h"

// @f4 0x141db5050  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:691
// Returns the vector with the sign bit of every 32-bit lane cleared.
__m128i hkMath_quadFabs_bhkWorldM(const __m128i* value)
{
    return _mm_srli_epi32(_mm_slli_epi32(*value, 1), 1);
}

// @f4 0x141db5070  bshavok/bhkWorldM.cpp:18
namespace ns_bhkWorldM_ctor {
// src: PC_PDB_2019 0x141db5070 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hknpWorldCinfo;

class bhkWorld
{
public:
    bhkWorld(hknpWorldCinfo const&);
    virtual ~bhkWorld();
    uint8_t pad08[0x178];
};


struct hkVector4f
{
    hkVector4f(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

struct hkVector4f_1A0
{
    hkVector4f_1A0(__m128 aunk00) : unk00(aunk00) {}

    __m128 unk00;   // 00
};

class bhkWorldM : public bhkWorld
{
public:
    bhkWorldM(hknpWorldCinfo const&, hkVector4f const&, hkVector4f const&);

    hkVector4f WorldTotalSize;   // 180 hkVector4f
    hkVector4f BorderSize;   // 190 hkVector4f
    hkVector4f_1A0 BroadPhaseSize;   // 1A0 hkVector4f
};

bhkWorldM::bhkWorldM(hknpWorldCinfo const& arInfo, hkVector4f const& arWorldSize, hkVector4f const& arBorderSize)
    : bhkWorld(arInfo), WorldTotalSize(*(const __m128*)((const uint8_t*)&arWorldSize + 0x0)), BorderSize(*(const __m128*)((const uint8_t*)&arBorderSize + 0x0)), BroadPhaseSize(*(const __m128*)((const uint8_t*)&arInfo + 0x90))
{
}
}   // namespace ns_bhkWorldM_ctor

// @f4 0x141db52c0
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char bhkWorldM_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* bhkWorld_dtor(Object*, int);

void* bhkWorldM_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = bhkWorldM_vftable;
    bhkWorld_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}

// @f4 0x141db5320  bshavok/bhkWorldM.h:32
namespace ns_bhkWorldM_GetRTTI {
extern const NiRTTI bhkWorldM_ms_RTTI;

class bhkWorldM {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* bhkWorldM::GetRTTI() const
{
    return &bhkWorldM_ms_RTTI;
}
}   // namespace ns_bhkWorldM_GetRTTI

// @f4 0x142af83d0  bshavok/bhkWorldM.cpp:12
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkWorldM_ms_RTTI;
extern TypeInfo bhkWorld_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkWorldM type by name.  src: STRING "bhkWorldM"
void init_bhkWorldM_ms_RTTI()
{
    NiRTTI_ctor(&bhkWorldM_ms_RTTI, "bhkWorldM", &bhkWorld_ms_RTTI);
}

// @f4 0x142af83f0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_bhkWorldM;
extern float fBS2HkScaleSC_bhkWorldM;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkWorldM()
{
    fBS2HkScaleSC_bhkWorldM = 1.0f / fHk2BSScaleSC_bhkWorldM;
}

// @f4 0x142af8410  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_bhkWorldM;
extern float vBS2HkScaleSC_bhkWorldM;
extern float vBS2HkScaleSC_m128_f32_1_bhkWorldM;
extern float vBS2HkScaleSC_m128_f32_2_bhkWorldM;

void init_bhkConvert_vBS2HkScaleSC_bhkWorldM()
{
    const float component = fBS2HkScaleSC_bhkWorldM;
    vBS2HkScaleSC_bhkWorldM = component;
    vBS2HkScaleSC_m128_f32_1_bhkWorldM = component;
    vBS2HkScaleSC_m128_f32_2_bhkWorldM = component;
}
