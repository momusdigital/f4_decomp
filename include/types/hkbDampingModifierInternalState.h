// hkbDampingModifierInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkVector4f.h"

class hkbDampingModifierInternalState : public hkReferencedObject
{
public:
    virtual ~hkbDampingModifierInternalState();

    hkVector4f m_dampedVector;   // 0x10
    hkVector4f m_vecErrorSum;   // 0x20
    hkVector4f m_vecPreviousError;   // 0x30
    float m_dampedValue;   // 0x40
    float m_errorSum;   // 0x44
    float m_previousError;   // 0x48
};   // 0x50
