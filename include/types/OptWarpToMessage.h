// OptWarpToMessage: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"

class BSPathingStreamRead;

class BSPathingStreamWrite;
struct OptWarpToMessage
{
public:
    void Read(BSPathingStreamRead &);

    BSPathingLocation Location;   // 0x0
    NiPoint3 Angle;   // 0x30
    unsigned int uiMessageCount;   // 0x3c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Write(BSPathingStreamWrite &) const;
};   // 0x40
