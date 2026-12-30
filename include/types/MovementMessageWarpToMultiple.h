// MovementMessageWarpToMultiple: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/MovementMessage.h"

class BSPathingStreamWrite;
class MovementMessageWarpToLocation;

class MovementMessageWarpToMultiple : public MovementMessage
{
public:
    virtual ~MovementMessageWarpToMultiple();
    virtual void Write(BSPathingStreamWrite &) const;

    BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator> LocationsA;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0x28
