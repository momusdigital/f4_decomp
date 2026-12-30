// IMovementPlayerControls: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

struct PlayerControlsMovementData;

class BSFixedString;
struct IMovementPlayerControls : public IMovementInterface
{
public:
    virtual ~IMovementPlayerControls();
    virtual void GetControllerOutput(const unsigned int, PlayerControlsMovementData &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassType();
};   // 0x8
