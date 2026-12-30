// IMovementQueryDeltas: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

class BSFixedString;
class NiPoint3;

class IMovementQueryDeltas : public IMovementInterface
{
public:
    virtual ~IMovementQueryDeltas();
    virtual float GetMovementSpeed() const;
    virtual const NiPoint3 &GetMovementDirection() const;
    virtual const NiPoint3 &GetRotationSpeed() const;
    virtual void GetPredictedLocation(NiPoint3 &) const;
    static const BSFixedString &QClassType();
};   // 0x8
