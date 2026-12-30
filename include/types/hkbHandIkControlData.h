// hkbHandIkControlData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"

class hkbHandle;

struct hkbHandIkControlData
{
public:
    hkVector4f m_targetPosition;   // 0x0
    hkQuaternionf m_targetRotation;   // 0x10
    hkVector4f m_targetNormal;   // 0x20
    hkbHandle *m_targetHandle;   // 0x30
    float m_transformOnFraction;   // 0x38
    float m_normalOnFraction;   // 0x3c
    float m_fadeInDuration;   // 0x40
    float m_fadeOutDuration;   // 0x44
    float m_extrapolationTimeStep;   // 0x48
    float m_handleChangeSpeed;   // 0x4c
    uint8_t m_handleChangeMode[0x1];   // hkEnum<enum hkbHandIkControlData::HandleChangeMode,signed char>, 0x50
    hkBool m_fixUp;   // 0x51
};   // 0x60
