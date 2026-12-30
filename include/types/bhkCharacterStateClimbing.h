// bhkCharacterStateClimbing: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/bhkCharacterState.h"

class bhkCharacterController;

class bhkCharacterStateClimbing : public bhkCharacterState
{
public:
    virtual ~bhkCharacterStateClimbing();
    virtual int getType() const;
    virtual void Update(bhkCharacterController &);
};   // 0x10
