// PathingRequestStopMoving: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PathingRequest.h"

class PathingRequestStopMoving : public PathingRequest
{
public:
    virtual ~PathingRequestStopMoving();
    static unsigned int GetClassType();
};   // 0x140
