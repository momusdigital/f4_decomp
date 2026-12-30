// hkbMirrorModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbModifier.h"

class hkbMirrorModifier : public hkbModifier
{
public:
    virtual ~hkbMirrorModifier();

    hkBool m_isAdditive;   // 0x58
};   // 0x60
