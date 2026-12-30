// hkbComputeRotationToTargetModifierInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkQuaternionf.h"

class hkbComputeRotationToTargetModifierInternalState : public hkReferencedObject
{
public:
    virtual ~hkbComputeRotationToTargetModifierInternalState();

    hkQuaternionf m_rotationOut;   // 0x10
};   // 0x20
