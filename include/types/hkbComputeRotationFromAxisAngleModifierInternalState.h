// hkbComputeRotationFromAxisAngleModifierInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkQuaternionf.h"

class hkbComputeRotationFromAxisAngleModifierInternalState : public hkReferencedObject
{
public:
    virtual ~hkbComputeRotationFromAxisAngleModifierInternalState();

    hkQuaternionf m_rotationOut;   // 0x10
};   // 0x20
