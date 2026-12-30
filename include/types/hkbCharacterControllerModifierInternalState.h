// hkbCharacterControllerModifierInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"
#include "types/hkVector4f.h"

class hkClass;

class hkbCharacterControllerModifierInternalState : public hkReferencedObject
{
public:
    virtual ~hkbCharacterControllerModifierInternalState();
    static const hkClass &staticClass();

    hkVector4f m_gravity;   // 0x10
    hkBool m_isInitialVelocityAdded;   // 0x20
    hkBool m_isTouchingGround;   // 0x21
};   // 0x30
