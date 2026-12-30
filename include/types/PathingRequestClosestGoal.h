// PathingRequestClosestGoal: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/PathingRequest.h"

class BSPathingRequest;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class PathingRequestClosestGoal : public PathingRequest
{
public:
    virtual ~PathingRequestClosestGoal();
    virtual void CopyTo(BSPathingRequest *) const;
    virtual unsigned int GetType() const;
    virtual void Write(BSPathingStreamWrite &) const;
    virtual void Read(BSPathingStreamRead &);

    BSTArray<BSPathingLocation,BSTArrayHeapAllocator> Goals;   // 0x140
    unsigned int uiClosestGoal;   // 0x158

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0x160
