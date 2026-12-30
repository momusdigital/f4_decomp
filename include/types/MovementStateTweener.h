// MovementStateTweener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementAgent.h"
#include "types/MovementStateTransformOverride.h"

class BSFixedString;
class IMovementControllerRegisterInterface;
class NiPoint3;

class NiTransform;
class MovementStateTweener : public MovementAgent, public MovementStateTransformOverride
{
public:
    virtual ~MovementStateTweener();
    static const BSFixedString &QClassAgentType();
    virtual void DoGetLocation(NiPoint3 &) const;
    virtual void DoGetEulerAngles(NiPoint3 &) const;
    virtual void DoGetMovementRotation(NiPoint3 &) const;

    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned char QClassAgentSaveType();
    void MakeActorCCXform(NiTransform &) const;
};   // 0x28
