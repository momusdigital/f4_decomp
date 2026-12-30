// hkbMoveCharacterModifierInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbMoveCharacterModifierInternalState : public hkReferencedObject
{
public:
    virtual ~hkbMoveCharacterModifierInternalState();

    float m_timeSinceLastModify;   // 0x10
};   // 0x18
