// hkbFootIkTransforms: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkQsTransformf.h"

struct hkbFootIkTransforms
{
public:
    hkQsTransformf m_hipTransform;   // 0x0
    hkQsTransformf m_kneeTransform;   // 0x30
    hkQsTransformf m_ankleTransform;   // 0x60
};   // 0x90
