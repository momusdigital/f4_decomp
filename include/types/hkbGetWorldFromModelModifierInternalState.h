// hkbGetWorldFromModelModifierInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"

class hkbGetWorldFromModelModifierInternalState : public hkReferencedObject
{
public:
    virtual ~hkbGetWorldFromModelModifierInternalState();

    hkVector4f m_translationOut;   // 0x10
    hkQuaternionf m_rotationOut;   // 0x20
};   // 0x30
