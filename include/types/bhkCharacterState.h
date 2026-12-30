// bhkCharacterState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpCharacterState.h"

class bhkCharacterController;
class hknpCharacterContext;
struct hknpCharacterInput;
struct hknpCharacterOutput;

class bhkCharacterState : public hknpCharacterState
{
public:
    virtual ~bhkCharacterState();
    virtual void Update(bhkCharacterController &);
    virtual void update(hknpCharacterContext &, const hknpCharacterInput &, hknpCharacterOutput &);
    virtual void change(hknpCharacterContext &, const hknpCharacterInput &, hknpCharacterOutput &);
};   // 0x10
