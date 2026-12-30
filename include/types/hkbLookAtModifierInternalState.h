// hkbLookAtModifierInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"

class hkbLookAtModifierInternalState : public hkReferencedObject
{
public:
    virtual ~hkbLookAtModifierInternalState();

    hkVector4f m_lookAtLastTargetWS;   // 0x10
    float m_lookAtWeight;   // 0x20
    hkBool m_isTargetInsideLimitCone;   // 0x24
};   // 0x30
