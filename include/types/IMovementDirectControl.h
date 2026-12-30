// IMovementDirectControl: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

class NiPoint3;

class BSFixedString;
class IMovementDirectControl : public IMovementInterface
{
public:
    virtual ~IMovementDirectControl();
    virtual void SetDirectControl();
    virtual void SetMovementDirection(const NiPoint3 &);
    virtual void SetMovementSpeed(float);
    virtual void SetMovementRotationSpeed(const NiPoint3 &);
    virtual void RampToMovementDirection(const NiPoint3 &, float);
    virtual void RampToMovementSpeed(float, float);
    virtual void RampToRotationSpeed(const NiPoint3 &, float);
    virtual void ClearDirectControl();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassType();
};   // 0x8
