// NiRTTI: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiRTTI
{
public:
    const char *GetName() const;
    const NiRTTI *GetBaseRTTI() const;

    const char *m_pcName;   // 0x0
    const NiRTTI *m_pkBaseRTTI;   // 0x8
};   // 0x10
