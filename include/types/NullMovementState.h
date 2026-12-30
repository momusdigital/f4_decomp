// NullMovementState: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonImplicit.h"
#include "IMovementState.h"

class NiPoint3;

struct NullMovementState : public IMovementState, public BSTSingletonImplicit<NullMovementState>
{
public:
    virtual ~NullMovementState();
    virtual void DoGetFaceTargetSource(NiPoint3 &, NiPoint3 &) const;
    virtual void DoGetMaxAngles(NiPoint3 &) const;
    virtual void DoGetLookingLocation(NiPoint3 &) const;
};   // 0x8
