// Functions of bsmain/BSPSysStripUpdateModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "types/NiPSysModifier.h"
#include "types/BSPSysStripUpdateModifier.h"

// @f4 0x141cfd730  bsmain/BSPSysStripUpdateModifier.cpp:133
// src: PC_PDB_2019 0x141cfd730
// Strip-update particle modifier equality: the base modifier comparison must
// pass, then the update delta times must be equal.



bool BSPSysStripUpdateModifier::IsEqual(NiObject* pkObject)
{
    BSPSysStripUpdateModifier* pkOther = static_cast<BSPSysStripUpdateModifier*>(pkObject);
    return NiPSysModifier::IsEqual(pkObject) && pkOther->fUpdateDeltaTime == fUpdateDeltaTime;
}
