// Functions of gamebryo/corelibs/nianimation/NiRotKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "shared/NiAnimationKey.h"

// @f4 0x141c2dbf0  gamebryo/corelibs/nianimation/NiRotKey.cpp:21
namespace ns_NiRotKey_RegisterLoader {
extern void (*NiAnimationKey_ms_loaders_12)();
extern void* NiAnimationKey_ms_curves_12;
extern void (*NiAnimationKey_ms_interps_12)();
extern void* NiAnimationKey_ms_interpd1s_12;
extern void* NiAnimationKey_ms_interpd2s_12;
extern void (*NiAnimationKey_ms_equals_12)();
extern void (*NiAnimationKey_ms_copies_12)();
extern void (*NiAnimationKey_ms_arrays_12)();
extern void (*NiAnimationKey_ms_deletes_12)();
extern void* NiAnimationKey_ms_inserts_12;
extern void (*NiAnimationKey_ms_saves_12)();
extern void (*NiAnimationKey_ms_fillderived_12)();
extern uint8_t NiAnimationKey_ms_keysizes_12;
extern bool bRegistered_NiRotKey;

void NiRotKey_CreateFromStream();
void NiRotKey_SaveToStream();
void NiRotKey_Interpolate();
void NiRotKey_Equal();
void NiRotKey_FillDerivedVals();
void NiRotKey_Copy();
void NiRotKey_CreateArray();
void NiRotKey_DeleteArray();

int NiRotKey_RegisterLoader()
{
    if (bRegistered_NiRotKey) {
        return 0;
    }
    bRegistered_NiRotKey = true;
    NiAnimationKey_ms_loaders_12 = NiRotKey_CreateFromStream;
    NiAnimationKey_ms_keysizes_12 = 20;
    NiAnimationKey_ms_saves_12 = NiRotKey_SaveToStream;
    NiAnimationKey_ms_curves_12 = 0;
    NiAnimationKey_ms_copies_12 = NiRotKey_Copy;
    NiAnimationKey_ms_interpd1s_12 = 0;
    NiAnimationKey_ms_arrays_12 = NiRotKey_CreateArray;
    NiAnimationKey_ms_interpd2s_12 = 0;
    NiAnimationKey_ms_deletes_12 = NiRotKey_DeleteArray;
    NiAnimationKey_ms_inserts_12 = 0;
    NiAnimationKey_ms_interps_12 = NiRotKey_Interpolate;
    NiAnimationKey_ms_equals_12 = NiRotKey_Equal;
    NiAnimationKey_ms_fillderived_12 = NiRotKey_FillDerivedVals;
    return 1;
}
}   // namespace ns_NiRotKey_RegisterLoader

// @f4 0x141c2dcb0  gamebryo/corelibs/nianimation/NiRotKey.cpp:27
extern void* NiAnimationKey_ms_interps[];
extern unsigned __int64 NiAnimationKey_ms_curves[];
extern void* NiAnimationKey_ms_equals[];
extern unsigned __int64 NiAnimationKey_ms_interpd1s[];
extern unsigned __int64 NiAnimationKey_ms_interpd2s[];
extern unsigned __int64 NiAnimationKey_ms_inserts[];
extern void* NiAnimationKey_ms_fillderived[];
void NiRotKey_Interpolate();
void NiRotKey_Equal();
void NiRotKey_FillDerivedVals();

void NiRotKey_RegisterSupportedFunctions(unsigned int auiArg0, unsigned int auiArg1)
{
	NiAnimationKey_ms_interps[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiRotKey_Interpolate;
	NiAnimationKey_ms_curves[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_equals[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiRotKey_Equal;
	NiAnimationKey_ms_interpd1s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_interpd2s[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_inserts[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = 0;
	NiAnimationKey_ms_fillderived[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = NiRotKey_FillDerivedVals;
}

// @f4 0x141c2dd20  gamebryo/corelibs/nianimation/NiRotKey.cpp:196
namespace ns_NiRotKey_CreateFromStream {
// Reports that no special handling is requested.
int NiRotKey_CreateFromStream()
{
    return 0;
}
}   // namespace ns_NiRotKey_CreateFromStream

// @f4 0x141c2dd30  gamebryo/corelibs/nianimation/NiRotKey.cpp:203
// The two halves of the object updated here.  src: reasoned name
struct UpdateState {
    uint32_t m_uiField0;        // 0x00
    uint32_t m_uiField4;        // 0x04
};

extern "C" void NiAnimationKey_LoadBinary(UpdateState* state, void* argument);
extern "C" void NiQuaternion_LoadBinary(void* part, void* argument);

// Updates both halves of the state from the same argument.  src: reasoned name
void NiRotKey_LoadBinary(UpdateState* state, void* argument)
{
    NiAnimationKey_LoadBinary(state, argument);
    NiQuaternion_LoadBinary((char*)state + 4, argument);
}

// @f4 0x141c2dd70  gamebryo/corelibs/nianimation/NiRotKey.cpp:211
// Same code as 0x140043a30 (matched). Original name unknown.

void NiRotKey_SaveToStream()
{
}

// @f4 0x141c2dd80  gamebryo/corelibs/nianimation/NiRotKey.cpp:219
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
void NiQuaternion_SaveBinary(void*, unsigned __int64);

void NiRotKey_SaveBinary(unsigned __int64 auiArg0, Arg1* apArg1)
{
	NiAnimationKey_SaveBinary();
	NiQuaternion_SaveBinary(&apArg1->k4, auiArg0);
}

// @f4 0x141c2ddc0  gamebryo/corelibs/nianimation/NiRotKey.cpp:146
// src: PC_PDB_2019 0x141c2ddc0

extern float real_3f800000;

class NiQuaternion
{
public:
    float m_fw;
    float m_fx;
    float m_fy;
    float m_fz;

    NiQuaternion(float fw, float fx, float fy, float fz);
};


class NiRotKey
{
protected:
    // src: PC_PDB_2019 0x141c2ddc0
    static void Interpolate(float fTime, const NiAnimationKey* pKey0,
                            const NiAnimationKey* pKey1, void* pResult);
};

void NiRotKey::Interpolate(float fTime, const NiAnimationKey* pKey0,
                           const NiAnimationKey* pKey1, void* pResult)
{
    *static_cast<NiQuaternion*>(pResult) = NiQuaternion(real_3f800000, 0.0f, 0.0f, 0.0f);
}

// @f4 0x141c2e340  gamebryo/corelibs/nianimation/NiRotKey.cpp:118
namespace ns_NiRotKey_GenInterpDefault {
// src: PC_PDB_2019 0x141c2e340
class NiQuaternion
{
public:
    NiQuaternion() {}
    NiQuaternion(float fW, float fX, float fY, float fZ) : m_fW(fW), m_fX(fX), m_fY(fY), m_fZ(fZ) {}

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// NiQuaternion::IDENTITY
extern const NiQuaternion NiRotKey_ms_kDefault;

class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };

    float GetTime() const { return m_fTime; }

    float m_fTime;
};

class NiRotKey : public NiAnimationKey
{
public:
    const NiQuaternion& GetQuaternion() const { return m_quat; }
    NiRotKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return (NiRotKey*)((char*)this + uiIndex * ucKeySize);
    }

    static NiQuaternion GenInterp(float fTime, NiRotKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned int& uiLastIdx, unsigned char ucSize);
    static NiQuaternion GenInterpDefault(float fTime, NiRotKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned char ucSize);

    NiQuaternion m_quat;
};

NiQuaternion NiRotKey::GenInterpDefault(float fTime, NiRotKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
    unsigned char ucSize)
{
    if (uiNumKeys)
    {
        if (!(fTime >= pkKeys->GetTime()))
            return pkKeys->GetQuaternion();

        if (fTime > pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->GetTime())
            return pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->GetQuaternion();

        unsigned int uiLastIdx = 0;
        return GenInterp(fTime, pkKeys, eType, uiNumKeys, uiLastIdx, ucSize);
    }

    return NiRotKey_ms_kDefault;
}
}   // namespace ns_NiRotKey_GenInterpDefault

// @f4 0x141c2e420  gamebryo/corelibs/nianimation/NiRotKey.cpp:21
namespace ns_NiRotKeyautoloader_ctor {
struct NiRotKeyautoloader;
extern int NiRotKeyautoloaderresult;
int NiRotKey_RegisterLoader(void*);

void* NiRotKeyautoloader_ctor(NiRotKeyautoloader* apArg1)
{
    NiRotKeyautoloaderresult = NiRotKey_RegisterLoader(apArg1);
    return apArg1;
}
}   // namespace ns_NiRotKeyautoloader_ctor

// @f4 0x141c2e440  gamebryo/corelibs/nianimation/NiRotKey.inl:49
// Same code as 0x140043a30 (matched). Original name unknown.

void NiRotKey_Copy()
{
}

// @f4 0x141c2e450  gamebryo/corelibs/nianimation/NiRotKey.inl:55
namespace ns_NiRotKey_CreateArray {
// Same code as 0x1416dcfd0 (matched). Original name unknown.
int NiRotKey_CreateArray()
{
    return 0;
}
}   // namespace ns_NiRotKey_CreateArray

// @f4 0x141c2e460  gamebryo/corelibs/nianimation/NiRotKey.inl:62
// Same code as 0x140043a30 (matched). Original name unknown.

void NiRotKey_DeleteArray()
{
}

// @f4 0x142af1290  gamebryo/corelibs/nianimation/NiRotKey.cpp:22
namespace ns_init_NiRotKey_ms_kDefault {
extern int NiQuaternion_IDENTITY;
extern int NiQuaternion_IDENTITY_m_fX;
extern int NiQuaternion_IDENTITY_m_fY;
extern int NiQuaternion_IDENTITY_m_fZ;
extern int NiRotKey_ms_kDefault;
extern int NiRotKey_ms_kDefault_m_fX;
extern int NiRotKey_ms_kDefault_m_fY;
extern int NiRotKey_ms_kDefault_m_fZ;

int init_NiRotKey_ms_kDefault()
{
    NiRotKey_ms_kDefault = NiQuaternion_IDENTITY;
    NiRotKey_ms_kDefault_m_fX = NiQuaternion_IDENTITY_m_fX;
    NiRotKey_ms_kDefault_m_fY = NiQuaternion_IDENTITY_m_fY;
    NiRotKey_ms_kDefault_m_fZ = NiQuaternion_IDENTITY_m_fZ;
    return NiQuaternion_IDENTITY_m_fZ;
}
}   // namespace ns_init_NiRotKey_ms_kDefault

// @f4 0x142af1320  gamebryo/corelibs/nianimation/NiRotKey.cpp:21
extern uint32_t NiRotKeyautoloaderresult;

uint32_t NiRotKey_RegisterLoader();

// Startup initializer: caches the value computed once at load.
void init_theNiRotKeyautoloader()
{
    NiRotKeyautoloaderresult = NiRotKey_RegisterLoader();
}
