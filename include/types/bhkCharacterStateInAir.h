// bhkCharacterStateInAir: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/bhkCharacterState.h"

class bhkCharacterController;

class bhkCharacterStateInAir : public bhkCharacterState
{
public:
    virtual ~bhkCharacterStateInAir();
    virtual int getType() const;
    virtual void Update(bhkCharacterController &);

    float fMaxVelocityDelta;   // 0x10
};   // 0x18
