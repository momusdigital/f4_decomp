// hkbRagdollControllerData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkQsTransformf;
struct hkbPoweredRagdollControlData;
struct hkbRigidBodyRagdollControlData;

struct hkbRagdollControllerData
{
public:
    union
    {
        const hkbPoweredRagdollControlData *m_poweredControlData;   // 0x0
        const hkbRigidBodyRagdollControlData *m_rigidBodyControlData;   // 0x0
    };
    signed char m_numControlDatas;   // 0x8
    const int *m_boneIndexToDataIndex;   // 0x10
    const float *m_boneWeights;   // 0x18
    const hkQsTransformf *m_poseLocalSpace;   // 0x20
    const hkQsTransformf *m_worldFromModel;   // 0x28
};   // 0x30
