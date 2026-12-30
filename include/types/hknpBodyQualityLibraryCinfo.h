// hknpBodyQualityLibraryCinfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"

struct hknpBodyQualityLibraryCinfo
{
public:
    float m_unitScale;   // 0x0
    hkBool m_enableWeldingForDefaultObjects;   // 0x4
    hkBool m_enableWeldingForCriticalObjects;   // 0x5
    hkBool m_enableContactCaching;   // 0x6
};   // 0x8
