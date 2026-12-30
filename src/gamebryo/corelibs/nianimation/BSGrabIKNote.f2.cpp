// Functions of gamebryo/corelibs/nianimation/BSGrabIKNote in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "types/BSGrabIKNote.h"

// @f4 0x141c48540  gamebryo/corelibs/nianimation/BSGrabIKNote.cpp:141

// BSAnimNote::IsEqual // src: PDB 1.10.155
bool BSAnimNote_IsEqual(void* pThis, NiObject* apObject);


// BSGrabIKNote::IsEqual // src: PDB 1.10.155
bool BSGrabIKNote_IsEqual(BSGrabIKNote* pThis, NiObject* apObject)
{
    BSGrabIKNote* pOther = reinterpret_cast<BSGrabIKNote*>(apObject);
    return BSAnimNote_IsEqual(pThis, apObject)
        && pThis->eArm == pOther->eArm
        && pThis->fGain == pOther->fGain
        && pThis->eState == pOther->eState;
}
