// IMovementSetPlayerControls: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

class BSFixedString;
struct IMovementSetPlayerControls : public IMovementInterface
{
public:
    virtual ~IMovementSetPlayerControls();
    virtual void SetDampenAccelerationMultiplier(float);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassType();
};   // 0x8
