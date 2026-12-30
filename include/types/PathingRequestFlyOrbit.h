// PathingRequestFlyOrbit: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PathingRequestFly.h"

class PathingRequestFlyOrbit : public PathingRequestFly
{
public:
    // src: PC_PDB_2019
    enum DIRECTION
    {
        DIR_BEST_FIT,
        DIR_CW,
        DIR_CCW,
    };

    virtual ~PathingRequestFlyOrbit();

    float fRadius;   // 0x160
    int eDirection;   // 0x164

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0x168
