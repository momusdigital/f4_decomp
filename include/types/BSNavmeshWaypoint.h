// BSNavmeshWaypoint: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
struct BSNavmeshWaypoint
{
public:
    NiPoint3 Position;   // 0x0
    unsigned short usTriangleIndex;   // 0xc
    unsigned int uiFlags;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Write(BSPathingStreamWrite &) const;
    void Read(BSPathingStreamRead &);
};   // 0x14
