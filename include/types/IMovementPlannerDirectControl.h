// IMovementPlannerDirectControl: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

class NiPoint3;

class BSFixedString;
class IMovementPlannerDirectControl : public IMovementInterface
{
public:
    virtual ~IMovementPlannerDirectControl();
    virtual void SetPlannerDirectControl();
    virtual void SetTargetDirection(const NiPoint3 &);
    virtual void SetTargetSpeed(float);
    virtual void SetTargetAngle(const NiPoint3 &);
    virtual void ClearPlannerDirectControl();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassType();
};   // 0x8
