// hkbEventDrivenModifierInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkbEventDrivenModifierInternalState : public hkReferencedObject
{
public:
    virtual ~hkbEventDrivenModifierInternalState();

    hkBool m_isActive;   // 0x10
};   // 0x18
