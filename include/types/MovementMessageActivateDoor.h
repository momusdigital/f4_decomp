// MovementMessageActivateDoor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/IPathFollowerAction.h"
#include "types/MovementMessageDoor.h"

struct PathFollowerStateUpdateData;

class MovementMessageActivateDoor : public MovementMessageDoor, public IPathFollowerAction
{
public:
    virtual ~MovementMessageActivateDoor();
    virtual bool Init(const PathFollowerStateUpdateData &, float, float &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0x20
