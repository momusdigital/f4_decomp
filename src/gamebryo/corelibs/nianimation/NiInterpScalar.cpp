// Functions of gamebryo/corelibs/nianimation/NiInterpScalar in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include "types/NiInterpScalar.h"

// @f4 0x141c56c80  gamebryo/corelibs/nianimation/NiInterpScalar.cpp:22
float NiInterpScalar::Linear(float fTime, float fP, float fQ)
{

	return ((1.0f - fTime) * fP) + (fTime * fQ);
}

// @f4 0x141c56cb0  gamebryo/corelibs/nianimation/NiInterpScalar.cpp:28
float NiInterpScalar::Bezier(float fTime, float fP, float fDP, float fQ, float fDQ)
{
    const float value331 = 2.0f;
    const float value491 = 3.0f;
    const float value631 = 2.0f;
    return ((((((((fDP + fDQ) - ((fQ - fP) * value631)) * fTime) + (((fQ - fP) * value491) - ((fDP * value331) + fDQ))) * fTime) + fDP) * fTime) + fP);
}

// @f4 0x141c56d30  gamebryo/corelibs/nianimation/NiInterpScalar.cpp:40
float NiInterpScalar::TCB(float fTime, float fP, float fPDD, float fQ, float fQDS)
{
    const float value331 = 2.0f;
    const float value491 = 3.0f;
    const float value631 = 2.0f;
    return ((((((((fPDD + fQDS) - ((fQ - fP) * value631)) * fTime) + (((fQ - fP) * value491) - ((fPDD * value331) + fQDS))) * fTime) + fPDD) * fTime) + fP);
}
