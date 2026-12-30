// hkbDelayedModifierInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkbDelayedModifierInternalState : public hkReferencedObject
{
public:
    virtual ~hkbDelayedModifierInternalState();

    float m_secondsElapsed;   // 0x10
    hkBool m_isActive;   // 0x14
};   // 0x18
