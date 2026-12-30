// Functions of gamebryo/corelibs/nianimation/NiAnimationKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "shared/VirtualObject.h"
#include "shared/NiQuaternion.h"
#include "types/NiFloatKey.h"
#include "shared/NiAnimationKey.h"

// @f4 0x141c2bf80  gamebryo/corelibs/nianimation/NiAnimationKey.cpp:65
int NiAnimationKey_CreateFromStream()
{
    return 0;
}

// @f4 0x141c2bf90  gamebryo/corelibs/nianimation/NiAnimationKey.cpp:72
// The object reached through the owner has a vtable; its sixth virtual method
// accumulates a value derived from the two arguments and returns the delta.
struct AccumTarget {
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual uint64_t accum(uint64_t value, uint32_t kind) = 0;

    uint64_t total;
};

void NiAnimationKey_LoadBinary(uint64_t value, void* owner)
{
    AccumTarget* target = *(AccumTarget**)((char*)owner + 0x398);
    uint64_t delta = target->accum(value, 4);
    target->total += delta;
}

// @f4 0x141c2bfd0  gamebryo/corelibs/nianimation/NiAnimationKey.cpp:84
struct NiStream
{
    uint8_t unknown000[0x3a0];
    VirtualObject* m_pkOstr;
};

void NiAnimationKey_SaveBinary(NiStream& object, NiAnimationKey* context)
{
    VirtualObject* vo = object.m_pkOstr;
    uint64_t value = vo->unknown030(context, 4);
    vo->total += value;
}

// @f4 0x141c2c060  gamebryo/corelibs/nianimation/NiAnimationKey.cpp:122
// Does nothing (an empty override or callback).
void NiAnimationKey_FillDerivedVals()
{
}

// @f4 0x141c2c610  gamebryo/corelibs/nianimation/NiAnimationKey.cpp:129
namespace ns_NiAnimationKey_OkayToInsert {
// Base of every animation keyframe: keys of one type are stored back to back,
// each ucSize bytes long, starting with the key time.
class NiAnimationKey
{
public:
    float GetTime() const { return m_fTime; }

    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiAnimationKey*)((char*)this + uiIndex * ucKeySize);
    }

    static bool OkayToInsert(float fTime, NiAnimationKey const* pkKeys,
        unsigned int uiNumKeys, unsigned int& uiInsertAt, unsigned char ucSize);

    float m_fTime;
};

// Finds where a key at fTime would go in the sorted key array; refuses a
// time that is already present.
// src: PC_PDB_2019 0x141c2c610
bool NiAnimationKey::OkayToInsert(float fTime, NiAnimationKey const* pkKeys,
    unsigned int uiNumKeys, unsigned int& uiInsertAt, unsigned char ucSize)
{
    bool bOkay = true;
    for (uiInsertAt = 0; uiInsertAt < uiNumKeys; uiInsertAt++)
    {
        NiAnimationKey* pkKey = pkKeys->GetKeyAt(uiInsertAt, ucSize);
        if (fTime > pkKey->GetTime())
            continue;
        if (fTime >= pkKey->GetTime())
            bOkay = false;
        break;
    }
    return bOkay;
}
}   // namespace ns_NiAnimationKey_OkayToInsert

// @f4 0x141c2c670  gamebryo/corelibs/nianimation/NiEulerRotKey.inl:17
namespace ns_NiEulerRotKey_ctor {
struct NiQuaternion
{
    float m_fW, m_fX, m_fY, m_fZ;
    NiQuaternion(float fW, float fX, float fY, float fZ);
};

class NiEulerRotKey
{
    float m_fPad;
    NiQuaternion m_kRot;
    unsigned int m_uiNumKeys[3];
    unsigned int m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];
public:
    NiEulerRotKey();
};

// src: PC_PDB_2019 0x141c2c670
NiEulerRotKey::NiEulerRotKey() : m_fPad(-1.0f), m_kRot(0.0f, 0.0f, 0.0f, 0.0f)
{
    m_uiNumKeys[0] = 0;
    m_uiNumKeys[1] = 0;
    m_uiNumKeys[2] = 0;
    m_eType[0] = 0;
    m_apkKeys[0] = 0;
    m_apkKeys[1] = 0;
    m_apkKeys[2] = 0;
    m_eType[1] = 0;
    m_eType[2] = 0;
    m_uiLastIdx[0] = 0;
    m_uiLastIdx[1] = 0;
    m_uiLastIdx[2] = 0;
    m_ucSizes[0] = 0;
    m_ucSizes[1] = 0;
    m_ucSizes[2] = 0;
}
}   // namespace ns_NiEulerRotKey_ctor

// @f4 0x141c2c6d0  gamebryo/corelibs/nianimation/NiRotKey.inl:21
namespace ns_NiRotKey_ctor {
void NiQuaternion_ctor(float* object, float first, float second, float third, float fourth);

struct NiRotKey
{
    float m_fTime;
    float m_quat_m_fW;
};

NiRotKey* NiRotKey_ctor(NiRotKey* object)
{
    object->m_fTime = -1.0f;
    NiQuaternion_ctor(&object->m_quat_m_fW, 0.0f, 0.0f, 0.0f, 0.0f);
    return object;
}
}   // namespace ns_NiRotKey_ctor

// @f4 0x141c2c720
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NiEulerRotKey_vector_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)apArg1 - 8, 0);
        }
        return (uint8_t*)apArg1 - 8;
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

// @f4 0x141c2c840  gamebryo/corelibs/nianimation/NiEulerRotKey.inl:74
namespace ns_NiEulerRotKey_Initialize {
extern "C" unsigned char NiAnimationKey_ms_keysizes[];

class NiAnimationKey {
public:
    enum KeyType { NOINTERP, LINKEY, BEZKEY, TCBKEY, EULERKEY, STEPKEY, NUMKEYTYPES };
    float m_fTime;
};

class NiFloatKey : public NiAnimationKey {
public:
    static unsigned char GetKeySize(KeyType eType) { return NiAnimationKey_ms_keysizes[eType]; }
    float m_fValue;
};


class NiRotKey : public NiAnimationKey {
public:
    NiQuaternion m_quat;
};

class NiEulerRotKey : public NiRotKey {
public:
    void Initialize(NiFloatKey* pkX, unsigned int uiNumX, NiAnimationKey::KeyType eTypeX,
        NiFloatKey* pkY, unsigned int uiNumY, NiAnimationKey::KeyType eTypeY,
        NiFloatKey* pkZ, unsigned int uiNumZ, NiAnimationKey::KeyType eTypeZ);
    void CleanUp();

    unsigned int m_uiNumKeys[3];
    NiAnimationKey::KeyType m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];
};

// src: PC_PDB_2019 0x141c2c840
void NiEulerRotKey::Initialize(NiFloatKey* pkX, unsigned int uiNumX, NiAnimationKey::KeyType eTypeX,
    NiFloatKey* pkY, unsigned int uiNumY, NiAnimationKey::KeyType eTypeY,
    NiFloatKey* pkZ, unsigned int uiNumZ, NiAnimationKey::KeyType eTypeZ)
{
    CleanUp();

    m_uiNumKeys[0] = uiNumX;
    m_apkKeys[0] = pkX;
    m_eType[0] = eTypeX;
    m_uiNumKeys[1] = uiNumY;
    m_apkKeys[1] = pkY;
    m_eType[1] = eTypeY;
    m_uiNumKeys[2] = uiNumZ;
    m_apkKeys[2] = pkZ;
    m_eType[2] = eTypeZ;

    m_uiLastIdx[0] = 0;
    m_uiLastIdx[1] = 0;
    m_uiLastIdx[2] = 0;

    for (unsigned char uc = 0; uc < 3; uc++) {
        if (m_uiNumKeys[uc])
            m_ucSizes[uc] = NiFloatKey::GetKeySize(m_eType[uc]);
        else
            m_ucSizes[uc] = 0;
    }
}
}   // namespace ns_NiEulerRotKey_Initialize
