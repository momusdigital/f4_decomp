// MovementParameters: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/IMovementParameters.h"

class BSPathingStreamRead;
class NiPoint3;

class MovementParameters : public IMovementParameters
{
public:
    virtual ~MovementParameters();
    virtual float GetMaxSpeed() const;
    virtual float GetAcceleration() const;
    virtual float GetDeceleration() const;
    virtual void GetRotationSpeedMult(NiPoint3 &) const;
    virtual float GetAngleAcceleration() const;
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();
    virtual void Read(BSPathingStreamRead &);

    NiPoint3 MaxRotationSpeedMult;   // 0x10
    float fMaxSpeed;   // 0x1c
    float fAcceleration;   // 0x20
    float fDeceleration;   // 0x24
    float fAngleAcceleration;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetParameters(const float, const float, const float, const NiPoint3 &, const float);
};   // 0x30
