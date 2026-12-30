// hkbManualSelectorTransitionEffectInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbManualSelectorTransitionEffectInternalState : public hkReferencedObject
{
public:
    virtual ~hkbManualSelectorTransitionEffectInternalState();

    unsigned char m_currentTransitionEffectIndex;   // 0x10
};   // 0x18
