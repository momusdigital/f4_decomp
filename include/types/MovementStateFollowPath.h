// MovementStateFollowPath: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/MovementAgent.h"
#include "types/MovementStateTransformOverride.h"

class IMovementControllerRegisterInterface;
class NiPoint3;

class BSFixedString;
class MovementStateFollowPath : public MovementAgent, public MovementStateTransformOverride
{
public:
    virtual ~MovementStateFollowPath();
    virtual void DoGetLocation(NiPoint3 &) const;
    virtual void DoGetEulerAngles(NiPoint3 &) const;
    virtual float DoGetMovementSpeed() const;
    virtual void DoGetRotationSpeed(NiPoint3 &) const;
    virtual void DoGetMovementRotation(NiPoint3 &) const;

    IMovementControllerRegisterInterface *pRegisterInterface;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassAgentType();
    static unsigned char QClassAgentSaveType();
};   // 0x28
