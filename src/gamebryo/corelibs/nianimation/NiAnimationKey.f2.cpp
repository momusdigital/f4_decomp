// Functions of gamebryo/corelibs/nianimation/NiAnimationKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <cmath>
#include <math.h>
#include "shared/NiQuaternion.h"

// @f4 0x141c2c040  gamebryo/corelibs/nianimation/NiAnimationKey.cpp:116
bool NiAnimationKey_Equal(float* key0, float* key1)
{
    return *key0 == *key1;
}

// @f4 0x141c2c4b0  gamebryo/corelibs/nianimation/NiAnimationKey.cpp:260
class NiAnimationKey
{
public:
    enum KeyContent
    {
        FLOATKEY,
        POSKEY,
        ROTKEY,
        COLORKEY,
        TEXTKEY,
        BOOLKEY,
        NUMKEYCONTENTS
    };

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

    typedef void (*InsertFunction)(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);

    static void GuaranteeKeyAtStartAndEnd(KeyContent eContent, KeyType eType, NiAnimationKey*& pkKeys,
        unsigned int& uiNumKeys, float fStartTime, float fEndTime);

    float m_fTime;  // +0x0
};

// Per content/type insert functions and key sizes.
extern NiAnimationKey::InsertFunction NiAnimationKey_ms_inserts[];
extern unsigned char NiAnimationKey_ms_keysizes[];

class NiFloatKey : public NiAnimationKey
{
public:
    float m_fValue;  // +0x4
};


class NiRotKey : public NiAnimationKey
{
public:
    NiQuaternion m_quat;  // +0x4
};

class NiEulerRotKey : public NiRotKey
{
public:
    unsigned int m_uiNumKeys[3];        // +0x14
    NiAnimationKey::KeyType m_eType[3]; // +0x20
    unsigned char m_ucSizes[3];         // +0x2c
    NiFloatKey* m_apkKeys[3];           // +0x30
    unsigned int m_uiLastIdx[3];        // +0x48
};

// src: PC_PDB_2019 0x141c2c4b0
void NiAnimationKey::GuaranteeKeyAtStartAndEnd(KeyContent eContent, KeyType eType, NiAnimationKey*& pkKeys,
    unsigned int& uiNumKeys, float fStartTime, float fEndTime)
{
    if (eType == EULERKEY)
    {
        // Euler keys hold three float key arrays; fix each one up.
        NiEulerRotKey* pkEuler = (NiEulerRotKey*)pkKeys;
        for (unsigned int i = 0; i < 3; i++)
        {
            NiAnimationKey* pkERKeys = pkEuler->m_apkKeys[i];
            unsigned int uiNumERKeys = pkEuler->m_uiNumKeys[i];
            KeyType eERType = pkEuler->m_eType[i];
            if (uiNumERKeys)
            {
                GuaranteeKeyAtStartAndEnd(FLOATKEY, eERType, pkERKeys, uiNumERKeys, fStartTime, fEndTime);
            }
            pkEuler->m_apkKeys[i] = (NiFloatKey*)pkERKeys;
            pkEuler->m_uiNumKeys[i] = uiNumERKeys;
            pkEuler->m_eType[i] = eERType;
            pkEuler->m_uiLastIdx[i] = 0;
            pkEuler->m_ucSizes[i] = NiAnimationKey_ms_keysizes[FLOATKEY * NUMKEYTYPES + eERType];
        }
        return;
    }

    InsertFunction pfnInsert = NiAnimationKey_ms_inserts[eContent * NUMKEYTYPES + eType];
    if (uiNumKeys == 1 && pkKeys->m_fTime == fStartTime)
        return;

    pfnInsert(fStartTime, pkKeys, uiNumKeys);
    pfnInsert(fEndTime, pkKeys, uiNumKeys);
}

// @f4 0x142af1150  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiAnimationKey;

void init_ISQRT_ADDITIVE_CONSTANT_NiAnimationKey()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiAnimationKey = result;
}

// @f4 0x142af1170  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiAnimationKey;

void init_ISQRT_FACTOR_NiAnimationKey()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiAnimationKey = result;
}
