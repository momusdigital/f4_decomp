// BSNavmeshRaycast: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BSFastNavmeshEdgeLocation;
class NiPoint3;

class BSNavmeshRaycast
{
public:
    bool FindExitEdge(BSFastNavmeshEdgeLocation &, const NiPoint3 &, const NiPoint3 &);

    __declspec(align(8)) uint8_t rStartLocation[0x8];   // const BSFastNavmeshEdgeLocation &, 0x0
    __declspec(align(8)) uint8_t rGoalLocation[0x8];   // const NiPoint3 &, 0x8
};   // 0x10
