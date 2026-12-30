// hknpCharacterSurfaceInfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"

class hkBool;

struct hknpCharacterSurfaceInfo
{
public:
    // src: PC_PDB_2019
    enum SupportedState
    {
        UNSUPPORTED,
        SLIDING,
        SUPPORTED,
    };

    hkBool isValid() const;

    hkBool m_isSurfaceDynamic;   // 0x0
    uint8_t m_supportedState[0x1];   // hkEnum<enum hknpCharacterSurfaceInfo::SupportedState,unsigned char>, 0x1
    float m_surfaceDistanceExcess;   // 0x4
    hkVector4f m_surfaceNormal;   // 0x10
    hkVector4f m_surfaceVelocity;   // 0x20
};   // 0x30
