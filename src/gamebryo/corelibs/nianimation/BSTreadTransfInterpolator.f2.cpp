// Functions of gamebryo/corelibs/nianimation/BSTreadTransfInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>
#include "types/NiFloatKey.h"
#include "types/NiFloatData.h"
#include "types/NiKeyBasedInterpolator.h"
#include "types/BSTreadTransfInterpolator.h"

class NiObjectNET;
// @f4 0x141c4a3b0  gamebryo/corelibs/nianimation/BSTreadTransfInterpolator.cpp:172



extern const float real_3f800000;

float __fastcall NiFloatKey_GenInterp(float afTime, void* pkKeys, int eType, unsigned int numKeys, unsigned int* pLastIdx, unsigned char ucSize); // NiFloatKey::GenInterp  // src: PDB 1.10.155

// BSTreadTransfInterpolator::Update  // src: PC_PDB_2019 0x141c4a3b0
bool __fastcall BSTreadTransfInterpolator_Update_NiQuatTransform(BSTreadTransfInterpolator* thisPtr, float afTime, NiObjectNET* pTarget, void* pValue)
{
    NiFloatData* data = thisPtr->spLerpData;
    unsigned int numKeys = data->m_uiNumKeys;
    int eType = data->m_eType;
    unsigned char ucSize = data->m_ucKeySize;
    float currentTime = afTime;
    void* keys = data->m_pkKeys;

    if (numKeys != 0)
    {
        unsigned int uitempLast = thisPtr->uiLastLerpIdx;
        float interp = NiFloatKey_GenInterp(afTime, keys, eType, numKeys, &uitempLast, ucSize);
        bool wentBack = currentTime < thisPtr->m_fLastTime;
        thisPtr->uiLastLerpIdx = uitempLast;
        float result = interp;
        if (wentBack)
        {
            float curr = thisPtr->fCurrLerp;
            if (result < curr)
                thisPtr->fDiffLerp = (real_3f800000 - curr) + result;
            else
                thisPtr->fDiffLerp = result - curr;
        }
        else
        {
            thisPtr->fDiffLerp = result - thisPtr->fCurrLerp;
        }
        thisPtr->fCurrLerp = result;
    }
    thisPtr->m_fLastTime = currentTime;
    return true;
}

// @f4 0x142af1e60  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_ADDITIVE_CONSTANT_BSTreadTransfInterpolator;

// Dynamic initializer: the scale is the numerator over the square root of the base value.
void init_ISQRT_ADDITIVE_CONSTANT_BSTreadTransfInterpolator()
{
    ISQRT_ADDITIVE_CONSTANT_BSTreadTransfInterpolator = real_3f800a31 / sqrtf(real_3f758559);
}

// @f4 0x142af1e80  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_BSTreadTransfInterpolator;

void init_ISQRT_FACTOR_BSTreadTransfInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSTreadTransfInterpolator = result;
}
