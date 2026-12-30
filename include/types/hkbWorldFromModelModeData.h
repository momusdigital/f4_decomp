// hkbWorldFromModelModeData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
struct hkbWorldFromModelModeData
{
public:
    // src: PC_PDB_2019
    enum WorldFromModelMode
    {
        WORLD_FROM_MODEL_MODE_USE_OLD,
        WORLD_FROM_MODEL_MODE_USE_INPUT,
        WORLD_FROM_MODEL_MODE_COMPUTE,
        WORLD_FROM_MODEL_MODE_NONE,
    };

    short m_poseMatchingBone0;   // 0x0
    short m_poseMatchingBone1;   // 0x2
    short m_poseMatchingBone2;   // 0x4
    uint8_t m_mode[0x1];   // hkEnum<enum hkbWorldFromModelModeData::WorldFromModelMode,signed char>, 0x6

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x8
