// MovementParametersFixed: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/IMovementParameters.h"

class BSPathingStreamRead;

class MovementParametersFixed : public IMovementParameters
{
public:
    virtual ~MovementParametersFixed();
    virtual void Read(BSPathingStreamRead &);

    NiPoint3 MaxRotationSpeedMult;   // 0x10
    float fMaxSpeed;   // 0x1c
    float fAcceleration;   // 0x20
    float fDeceleration;   // 0x24
    float fAngleAcceleration;   // 0x28
    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x2c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0x30
