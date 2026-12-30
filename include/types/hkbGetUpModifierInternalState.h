// hkbGetUpModifierInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkbGetUpModifierInternalState : public hkReferencedObject
{
public:
    virtual ~hkbGetUpModifierInternalState();

    float m_timeSinceBegin;   // 0x10
    float m_timeStep;   // 0x14
    hkBool m_initNextModify;   // 0x18
};   // 0x20
