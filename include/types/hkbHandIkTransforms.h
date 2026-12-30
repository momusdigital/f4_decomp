// hkbHandIkTransforms: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkQsTransformf.h"

struct hkbHandIkTransforms
{
public:
    hkQsTransformf m_shoulderTransform;   // 0x0
    hkQsTransformf m_shoulderSiblingTransform;   // 0x30
    hkQsTransformf m_elbowTransform;   // 0x60
    hkQsTransformf m_elbowSiblingTransform;   // 0x90
    hkQsTransformf m_wristTransform;   // 0xc0
};   // 0xf0
