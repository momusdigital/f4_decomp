// IMovementParameters: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class NiPoint3;

class IMovementParameters : public BSIntrusiveRefCounted
{
public:
    virtual ~IMovementParameters();
    virtual float GetMaxSpeed() const;
    virtual float GetAcceleration() const;
    virtual float GetDeceleration() const;
    virtual float GetAngleAcceleration() const;
    virtual void GetRotationSpeedMult(NiPoint3 &) const;
    virtual unsigned int GetType() const;
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);
};   // 0x10
