// Functions of gamebryo/corelibs/nianimation/NiPosKey in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "shared/NiAnimationKey.h"
#include "types/NiPosKey.h"

// @f4 0x141c2e480  gamebryo/corelibs/nianimation/NiPosKey.cpp:21

typedef void (*Handler_141c2e480)();

extern uint8_t bRegistered_NiPosKey;
extern uint8_t NiAnimationKey_ms_keysizes_6;
extern void* NiAnimationKey_ms_loaders_6;
extern void* NiAnimationKey_ms_inserts_6;
extern void* NiAnimationKey_ms_saves_6;
extern void* NiAnimationKey_ms_copies_6;
extern void* NiAnimationKey_ms_arrays_6;
extern void* NiAnimationKey_ms_deletes_6;
extern void* NiAnimationKey_ms_curves_6;
extern void* NiAnimationKey_ms_interps_6;
extern void* NiAnimationKey_ms_interpd1s_6;
extern void* NiAnimationKey_ms_interpd2s_6;
extern void* NiAnimationKey_ms_equals_6;
extern void* NiAnimationKey_ms_fillderived_6;

int NiPosKey_CreateFromStream();
void NiPosKey_Equal();
extern uint8_t NiPosKey_SaveToStream_address[];
extern uint8_t NiPosKey_Copy_address[];
extern uint8_t NiPosKey_CreateArray_address[];
extern uint8_t NiPosKey_DeleteArray_address[];
extern uint8_t NiPosKey_ComputeMaxCurvature_address[];
extern uint8_t NiPosKey_Interpolate[];
extern uint8_t NiPosKey_InterpolateD1[];
extern uint8_t NiPosKey_InterpolateD2[];
extern uint8_t NiPosKey_FillDerivedVals_address[];

// Fills the dispatch tables once; returns 1 when this call did the setup.
int NiPosKey::RegisterLoader()
{
    if (bRegistered_NiPosKey)
        return 0;
    bRegistered_NiPosKey = 1;
    NiAnimationKey_ms_keysizes_6 = 0x10;
    NiAnimationKey_ms_loaders_6 = NiPosKey_CreateFromStream;
    NiAnimationKey_ms_inserts_6 = 0;
    NiAnimationKey_ms_saves_6 = NiPosKey_SaveToStream_address;
    NiAnimationKey_ms_copies_6 = NiPosKey_Copy_address;
    NiAnimationKey_ms_arrays_6 = NiPosKey_CreateArray_address;
    NiAnimationKey_ms_deletes_6 = NiPosKey_DeleteArray_address;
    NiAnimationKey_ms_curves_6 = NiPosKey_ComputeMaxCurvature_address;
    NiAnimationKey_ms_interps_6 = NiPosKey_Interpolate;
    NiAnimationKey_ms_interpd1s_6 = NiPosKey_InterpolateD1;
    NiAnimationKey_ms_interpd2s_6 = NiPosKey_InterpolateD2;
    NiAnimationKey_ms_equals_6 = NiPosKey_Equal;
    NiAnimationKey_ms_fillderived_6 = NiPosKey_FillDerivedVals_address;
    return 1;
}


// @f4 0x141c2e550  gamebryo/corelibs/nianimation/NiPosKey.cpp:31
namespace ns_NiPosKey_RegisterSupportedFunctions {
extern void* NiAnimationKey_ms_curves[];
extern char NiPosKey_ComputeMaxCurvature_address[];
extern unsigned __int64 NiAnimationKey_ms_inserts[];
extern void* NiAnimationKey_ms_interps[];
extern char NiPosKey_Interpolate[];
extern void* NiAnimationKey_ms_interpd1s[];
extern char NiPosKey_InterpolateD1[];
extern void* NiAnimationKey_ms_interpd2s[];
extern char NiPosKey_InterpolateD2[];
extern void* NiAnimationKey_ms_equals[];
extern void* NiAnimationKey_ms_fillderived[];
extern char NiPosKey_FillDerivedVals_address[];
void NiPosKey_Equal();

void NiPosKey_RegisterSupportedFunctions(unsigned int eContent, unsigned int eType)
{
	NiAnimationKey_ms_curves[(int)((unsigned int)eType) + (((int)((unsigned int)eContent) * 3) * 2)] = NiPosKey_ComputeMaxCurvature_address;
	NiAnimationKey_ms_inserts[(int)((unsigned int)eType) + (((int)((unsigned int)eContent) * 3) * 2)] = 0;
	NiAnimationKey_ms_interps[(int)((unsigned int)eType) + (((int)((unsigned int)eContent) * 3) * 2)] = NiPosKey_Interpolate;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)eType) + (((int)((unsigned int)eContent) * 3) * 2)] = NiPosKey_InterpolateD1;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)eType) + (((int)((unsigned int)eContent) * 3) * 2)] = NiPosKey_InterpolateD2;
	NiAnimationKey_ms_equals[(int)((unsigned int)eType) + (((int)((unsigned int)eContent) * 3) * 2)] = NiPosKey_Equal;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)eType) + (((int)((unsigned int)eContent) * 3) * 2)] = NiPosKey_FillDerivedVals_address;
}
}   // namespace ns_NiPosKey_RegisterSupportedFunctions

// @f4 0x141c2e5e0  gamebryo/corelibs/nianimation/NiPosKey.cpp:202
namespace ns_NiPosKey_CreateFromStream {
// Reports that no special handling is requested.
int NiPosKey_CreateFromStream()
{
    return 0;
}
}   // namespace ns_NiPosKey_CreateFromStream

// @f4 0x141c2e5f0  gamebryo/corelibs/nianimation/NiPosKey.cpp:209
struct Object;

struct Member4_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x4];
	Member4_Object k4;
};

void NiAnimationKey_LoadBinary();
void NiPoint3_LoadBinary(void*, unsigned __int64);

void NiPosKey_LoadBinary(Object* apThis, unsigned __int64 auiArg1)
{
	NiAnimationKey_LoadBinary();
	NiPoint3_LoadBinary(&apThis->k4, auiArg1);
}

// @f4 0x141c2e630  gamebryo/corelibs/nianimation/NiPosKey.cpp:217
// Same code as 0x140043a30 (matched). Original name unknown.

void NiPosKey_SaveToStream()
{
}

// @f4 0x141c2e640  gamebryo/corelibs/nianimation/NiPosKey.cpp:225
struct Arg1;

struct Member4_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x4];
	Member4_Arg1 k4;
};

void NiAnimationKey_SaveBinary();
void NiPoint3_SaveBinary(void*, unsigned __int64);

void NiPosKey_SaveBinary(unsigned __int64 auiArg0, Arg1* apArg1)
{
	NiAnimationKey_SaveBinary();
	NiPoint3_SaveBinary(&apArg1->k4, auiArg0);
}

// @f4 0x141c2ebf0  gamebryo/corelibs/nianimation/NiPosKey.cpp:108
namespace ns_NiPosKey_GenInterpDefault {
struct Vec3_141c2ebf0
{
    float x, y, z;
};

struct Key_141c2ebf0
{
    float time;
    float x, y, z;
};

extern float NiPosKey_ms_kDefault;
extern float NiPosKey_ms_kDefault_y;
extern float NiPosKey_ms_kDefault_z;

Vec3_141c2ebf0* NiPosKey_GenInterp(Vec3_141c2ebf0* out, float t, const char* keys, uint32_t a, uint32_t count, uint32_t* index, uint8_t stride);

Vec3_141c2ebf0* NiPosKey_GenInterpDefault(Vec3_141c2ebf0* out, float fTime, const char* pkKeys, uint32_t eType, uint32_t count, uint8_t ucSize)
{
    if (count != 0)
    {
        const Key_141c2ebf0* first = (const Key_141c2ebf0*)pkKeys;
        if (!(fTime >= first->time))
        {
            out->x = first->x;
            out->y = first->y;
            out->z = first->z;
            return out;
        }
        uint32_t offset = (count - 1) * ucSize;
        if (fTime > ((const Key_141c2ebf0*)(pkKeys + offset))->time)
        {
            out->x = ((const Key_141c2ebf0*)(pkKeys + offset))->x;
            out->y = ((const Key_141c2ebf0*)(pkKeys + offset))->y;
            out->z = ((const Key_141c2ebf0*)(pkKeys + offset))->z;
            return out;
        }
        uint32_t index = 0;
        NiPosKey_GenInterp(out, fTime, pkKeys, eType, count, &index, ucSize);
        return out;
    }
    out->x = NiPosKey_ms_kDefault;
    out->y = NiPosKey_ms_kDefault_y;
    out->z = NiPosKey_ms_kDefault_z;
    return out;
}
}   // namespace ns_NiPosKey_GenInterpDefault

// @f4 0x141c2ecd0  gamebryo/corelibs/nianimation/NiPosKey.cpp:21
namespace ns_NiPosKeyautoloader_ctor {
struct NiPosKeyautoloader;
extern int NiPosKeyautoloaderresult;
int NiPosKey_RegisterLoader(void*);

void* NiPosKeyautoloader_ctor(NiPosKeyautoloader* apArg1)
{
    NiPosKeyautoloaderresult = NiPosKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace ns_NiPosKeyautoloader_ctor

// @f4 0x141c2ecf0  gamebryo/corelibs/nianimation/NiPosKey.inl:75
// Same code as 0x14104dbb0 (matched). Original name unknown.
float NiPosKey_ComputeMaxCurvature()
{
    return 0.0f;
}

// @f4 0x141c2ed00  gamebryo/corelibs/nianimation/NiPosKey.inl:82
// Same code as 0x140043a30 (matched). Original name unknown.

void NiPosKey_Copy()
{
}

// @f4 0x141c2ed10  gamebryo/corelibs/nianimation/NiPosKey.inl:88
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int NiPosKey_CreateArray()
{
    return 0;
}

// @f4 0x141c2ed20  gamebryo/corelibs/nianimation/NiPosKey.inl:95
// Same code as 0x140043a30 (matched). Original name unknown.

void NiPosKey_DeleteArray()
{
}

// @f4 0x141c2ed30  gamebryo/corelibs/nianimation/NiPosKey.inl:69
// Same code as 0x140043a30 (matched). Original name unknown.

void NiPosKey_FillDerivedVals()
{
}

// @f4 0x141c2ed70  gamebryo/corelibs/nianimation/NiPosKey.inl:45
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS


// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiPosKey::Interpolate(float /*fraction*/, const NiAnimationKey* /*startKey*/, const NiAnimationKey* /*endKey*/, void* result)
{
    *static_cast<NiPoint3*>(result) = NiPoint3::ZERO;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141c2eda0  gamebryo/corelibs/nianimation/NiPosKey.inl:53
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS


// src: TABLE (InterpolateD1 slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiPosKey::InterpolateD1(float /*fraction*/, const NiAnimationKey* /*startKey*/, const NiAnimationKey* /*endKey*/, void* result)
{
    *static_cast<NiPoint3*>(result) = NiPoint3::ZERO;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141c2edd0  gamebryo/corelibs/nianimation/NiPosKey.inl:61
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS


// src: TABLE (InterpolateD2 slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiPosKey::InterpolateD2(float /*fraction*/, const NiAnimationKey* /*startKey*/, const NiAnimationKey* /*endKey*/, void* result)
{
    *static_cast<NiPoint3*>(result) = NiPoint3::ZERO;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x142af1340  gamebryo/corelibs/nianimation/NiPosKey.cpp:25
extern int32_t NiPosKey_ms_iSampleSize;
extern float real_3f800000;
extern float NiPosKey_ms_fSampleDelta;

// Stores the constant at 0x142c48d60 divided by the count at 0x14384ab00.
void init_NiPosKey_ms_fSampleDelta()
{
    NiPosKey_ms_fSampleDelta = real_3f800000 / static_cast<float>(NiPosKey_ms_iSampleSize);
}

// @f4 0x142af1360  gamebryo/corelibs/nianimation/NiPosKey.cpp:26
namespace ns_init_NiPosKey_ms_kDefault {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float NiPosKey_ms_kDefault;
extern float NiPosKey_ms_kDefault_y;
extern float NiPosKey_ms_kDefault_z;

void init_NiPosKey_ms_kDefault()
{
    NiPosKey_ms_kDefault = NiPoint3_ZERO;
    NiPosKey_ms_kDefault_y = NiPoint3_ZERO_y;
    NiPosKey_ms_kDefault_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_NiPosKey_ms_kDefault

// @f4 0x142af13a0  gamebryo/corelibs/nianimation/NiPosKey.cpp:21
namespace ns_init_theNiPosKeyautoloader {
extern uint32_t NiPosKeyautoloaderresult;
uint32_t NiPosKey_RegisterLoader();

void init_theNiPosKeyautoloader()
{
    NiPosKeyautoloaderresult = NiPosKey_RegisterLoader();
}
}   // namespace ns_init_theNiPosKeyautoloader
