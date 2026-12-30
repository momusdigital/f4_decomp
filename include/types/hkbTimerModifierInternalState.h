// hkbTimerModifierInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbTimerModifierInternalState : public hkReferencedObject
{
public:
    virtual ~hkbTimerModifierInternalState();

    float m_secondsElapsed;   // 0x10
};   // 0x18
