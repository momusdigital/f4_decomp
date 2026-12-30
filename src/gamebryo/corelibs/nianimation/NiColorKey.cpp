// Functions of gamebryo/corelibs/nianimation/NiColorKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "shared/NiAnimationKey.h"
#include "shared/NiColorA.h"

// @f4 0x141c2d620  gamebryo/corelibs/nianimation/NiColorKey.cpp:22
namespace ns_NiColorKey_RegisterLoader {
extern uint8_t bRegistered_NiColorKey;
extern unsigned char NiColorKey_CreateFromStream_address[];
extern uint64_t NiAnimationKey_ms_loaders_18;
extern unsigned char NiColorKey_SaveToStream_address[];
extern uint8_t NiAnimationKey_ms_keysizes_18;
extern uint64_t NiAnimationKey_ms_saves_18;
extern unsigned char NiColorKey_Copy_address[];
extern uint64_t NiAnimationKey_ms_curves_18;
extern uint64_t NiAnimationKey_ms_copies_18;
extern unsigned char NiColorKey_CreateArray_address[];
extern uint64_t NiAnimationKey_ms_interpd1s_18;
extern uint64_t NiAnimationKey_ms_arrays_18;
extern unsigned char NiColorKey_DeleteArray_address[];
extern uint64_t NiAnimationKey_ms_interpd2s_18;
extern uint64_t NiAnimationKey_ms_deletes_18;
extern unsigned char NiColorKey_Interpolate[];
extern uint64_t NiAnimationKey_ms_fillderived_18;
extern uint64_t NiAnimationKey_ms_interps_18;
extern unsigned char NiColorKey_Equal_address[];
extern uint64_t NiAnimationKey_ms_inserts_18;
extern uint64_t NiAnimationKey_ms_equals_18;

uint32_t NiColorKey_RegisterLoader()
{
    const uint8_t value1 = bRegistered_NiColorKey;
    if (!(value1 == 0)) {
        return 0;
    }
    bRegistered_NiColorKey = 1;
    NiAnimationKey_ms_loaders_18 = reinterpret_cast<uintptr_t>(NiColorKey_CreateFromStream_address);
    NiAnimationKey_ms_keysizes_18 = 0x14;
    NiAnimationKey_ms_saves_18 = reinterpret_cast<uintptr_t>(NiColorKey_SaveToStream_address);
    NiAnimationKey_ms_curves_18 = static_cast<uint64_t>(0);
    NiAnimationKey_ms_copies_18 = reinterpret_cast<uintptr_t>(NiColorKey_Copy_address);
    NiAnimationKey_ms_interpd1s_18 = static_cast<uint64_t>(0);
    NiAnimationKey_ms_arrays_18 = reinterpret_cast<uintptr_t>(NiColorKey_CreateArray_address);
    NiAnimationKey_ms_interpd2s_18 = static_cast<uint64_t>(0);
    NiAnimationKey_ms_deletes_18 = reinterpret_cast<uintptr_t>(NiColorKey_DeleteArray_address);
    NiAnimationKey_ms_fillderived_18 = static_cast<uint64_t>(0);
    NiAnimationKey_ms_interps_18 = reinterpret_cast<uintptr_t>(NiColorKey_Interpolate);
    NiAnimationKey_ms_inserts_18 = static_cast<uint64_t>(0);
    NiAnimationKey_ms_equals_18 = reinterpret_cast<uintptr_t>(NiColorKey_Equal_address);
    return static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1);
}
}   // namespace ns_NiColorKey_RegisterLoader

// @f4 0x141c2d6d0  gamebryo/corelibs/nianimation/NiColorKey.cpp:29
namespace ns_NiColorKey_RegisterSupportedFunctions {
typedef void (*Handler)();
typedef Handler HandlerTable[6][6];

extern HandlerTable NiAnimationKey_ms_interps;
extern HandlerTable NiAnimationKey_ms_curves;
extern HandlerTable NiAnimationKey_ms_interpd1s;
extern HandlerTable NiAnimationKey_ms_interpd2s;
extern HandlerTable NiAnimationKey_ms_fillderived;
extern HandlerTable NiAnimationKey_ms_equals;
extern HandlerTable NiAnimationKey_ms_inserts;

void NiColorKey_Interpolate();
void NiColorKey_Equal();

void NiColorKey_RegisterSupportedFunctions(int32_t eContent, int32_t eType)
{
    NiAnimationKey_ms_interps[eContent][eType] = NiColorKey_Interpolate;
    NiAnimationKey_ms_curves[eContent][eType] = nullptr;
    NiAnimationKey_ms_interpd1s[eContent][eType] = nullptr;
    NiAnimationKey_ms_interpd2s[eContent][eType] = nullptr;
    NiAnimationKey_ms_fillderived[eContent][eType] = nullptr;
    NiAnimationKey_ms_equals[eContent][eType] = NiColorKey_Equal;
    NiAnimationKey_ms_inserts[eContent][eType] = nullptr;
}
}   // namespace ns_NiColorKey_RegisterSupportedFunctions

// @f4 0x141c2d740  gamebryo/corelibs/nianimation/NiColorKey.cpp:143
// Returns zero.
int NiColorKey_CreateFromStream()
{
    return 0;
}

// @f4 0x141c2d750  gamebryo/corelibs/nianimation/NiColorKey.cpp:150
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
void NiColorA_LoadBinary(void*, unsigned __int64);

void NiColorKey_LoadBinary(Object* apThis, unsigned __int64 auiArg1)
{
	NiAnimationKey_LoadBinary();
	NiColorA_LoadBinary(&apThis->k4, auiArg1);
}

// @f4 0x141c2d790  gamebryo/corelibs/nianimation/NiColorKey.cpp:158
// Same code as 0x140043a30 (matched). Original name unknown.

void NiColorKey_SaveToStream()
{
}

// @f4 0x141c2d7a0  gamebryo/corelibs/nianimation/NiColorKey.cpp:166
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
void NiColorA_SaveBinary(void*, unsigned __int64);

void NiColorKey_SaveBinary(unsigned __int64 auiArg0, Arg1* apArg1)
{
	NiAnimationKey_SaveBinary();
	NiColorA_SaveBinary(&apArg1->k4, auiArg0);
}

// @f4 0x141c2db60  gamebryo/corelibs/nianimation/NiColorKey.cpp:22
extern int NiColorKeyautoloaderresult;
int NiColorKey_RegisterLoader(void*);

void* NiColorKeyautoloader_ctor(void* apArg1)
{
    NiColorKeyautoloaderresult = NiColorKey_RegisterLoader(apArg1);
    return apArg1;
}

// @f4 0x141c2db80  gamebryo/corelibs/nianimation/NiColorKey.inl:44
// Same code as 0x140043a30 (matched). Original name unknown.

void NiColorKey_Copy()
{
}

// @f4 0x141c2db90  gamebryo/corelibs/nianimation/NiColorKey.inl:50
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int NiColorKey_CreateArray()
{
    return 0;
}

// @f4 0x141c2dba0  gamebryo/corelibs/nianimation/NiColorKey.inl:57
// Same code as 0x140043a30 (matched). Original name unknown.

void NiColorKey_DeleteArray()
{
}

// @f4 0x141c2dbc0  gamebryo/corelibs/nianimation/NiColorKey.inl:64
namespace ns_NiColorKey_Interpolate {
extern const NiColorA NiColorA_BLACK;    // black with full alpha

class NiColorKey : public NiAnimationKey
{
protected:
    NiColorA color;     // 0x04
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiColorKey::Interpolate(float /*fraction*/, const NiAnimationKey* /*startKey*/, const NiAnimationKey* /*endKey*/, void* pResult)
{
    *static_cast<NiColorA*>(pResult) = NiColorA_BLACK;
}
}   // namespace ns_NiColorKey_Interpolate

// @f4 0x142af1230  gamebryo/corelibs/nianimation/NiColorKey.cpp:24
extern int NiColorA_BLACK;
extern int NiColorA_BLACK_g;
extern int NiColorA_BLACK_b;
extern int NiColorA_BLACK_a;
extern int NiColorKey_ms_kDefault;
extern int NiColorKey_ms_kDefault_g;
extern int NiColorKey_ms_kDefault_b;
extern int NiColorKey_ms_kDefault_a;

int init_NiColorKey_ms_kDefault()
{
    NiColorKey_ms_kDefault = NiColorA_BLACK;
    NiColorKey_ms_kDefault_g = NiColorA_BLACK_g;
    NiColorKey_ms_kDefault_b = NiColorA_BLACK_b;
    NiColorKey_ms_kDefault_a = NiColorA_BLACK_a;
    return NiColorA_BLACK_a;
}

// @f4 0x142af1270  gamebryo/corelibs/nianimation/NiColorKey.cpp:22
namespace ns_init_theNiColorKeyautoloader {
extern uint32_t NiColorKeyautoloaderresult;
uint32_t NiColorKey_RegisterLoader();

void init_theNiColorKeyautoloader()
{
    NiColorKeyautoloaderresult = NiColorKey_RegisterLoader();
}
}   // namespace ns_init_theNiColorKeyautoloader
