// BSTransformDeltaEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiTransform.h"
#include "types/hkQsTransformf.h"

class BSTransformDeltaEvent
{
public:
    const NiTransform nimTransformC;   // 0x0
    const hkQsTransformf StartTransformC;   // 0x40
    const hkQsTransformf EndTransformC;   // 0x70
};   // 0xa0
