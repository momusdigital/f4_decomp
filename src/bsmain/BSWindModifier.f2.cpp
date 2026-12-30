// Functions of bsmain/BSWindModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "types/NiPSysModifier.h"
#include "types/BSWindModifier.h"

// @f4 0x141cbba00  bsmain/BSWindModifier.cpp:168
// src: PC_PDB_2019 0x141cbba00
// Wind particle modifier equality: the base modifier comparison must pass,
// then the strength values must be equal.



bool BSWindModifier::IsEqual(NiObject* apObject)
{
    bool bResult = NiPSysModifier::IsEqual(apObject);
    if (bResult)
        bResult = fStrength == static_cast<BSWindModifier*>(apObject)->fStrength;
    return bResult;
}
