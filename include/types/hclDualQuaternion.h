// hclDualQuaternion: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkQuaternionf.h"

struct hclDualQuaternion
{
public:
    hkQuaternionf m_nondualQuaternion;   // 0x0
    hkQuaternionf m_dualQuaternion;   // 0x10
};   // 0x20
