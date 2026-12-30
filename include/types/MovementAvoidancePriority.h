// MovementAvoidancePriority: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSPathingStreamRead;

class BSPathingStreamWrite;
class MovementAvoidancePriority
{
public:
    void Read(BSPathingStreamRead &);

    unsigned int iPriority;   // 0x0
    unsigned int iTieBreaker;   // 0x4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Write(BSPathingStreamWrite &) const;
};   // 0x8
