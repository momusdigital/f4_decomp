// PathingRequestRotate: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PathingRequest.h"

class PathingRequestRotate : public PathingRequest
{
public:
    virtual ~PathingRequestRotate();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0x140
