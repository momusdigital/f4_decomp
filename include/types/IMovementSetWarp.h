// IMovementSetWarp: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "IMovementInterface.h"

struct IMovementSetWarp : public IMovementInterface
{
public:
    virtual ~IMovementSetWarp();
    virtual void OnPathFailed();
    virtual void OnNewPath();
    virtual void OnPathComplete();
    virtual void OnCommandModeTravel();
    virtual void AllowPlayerDialogueWarping(bool);
    virtual void ResetStateToIdle();
};   // 0x8
