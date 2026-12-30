// hkbDetectCloseToGroundModifierInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkbDetectCloseToGroundModifierInternalState : public hkReferencedObject
{
public:
    virtual ~hkbDetectCloseToGroundModifierInternalState();

    hkBool m_isCloseToGround;   // 0x10
};   // 0x18
