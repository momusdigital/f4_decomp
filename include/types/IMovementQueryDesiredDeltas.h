// IMovementQueryDesiredDeltas: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

class NiPoint3;

class BSFixedString;
class IMovementQueryDesiredDeltas : public IMovementInterface
{
public:
    virtual ~IMovementQueryDesiredDeltas();
    virtual float GetDesiredMovementSpeed() const;
    virtual void GetDesiredMovementAngle(NiPoint3 &) const;
    virtual void GetDesiredAngle(NiPoint3 &) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassType();
};   // 0x8
