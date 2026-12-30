// UniqueNPCData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLocation;
class TESNPC;

struct UniqueNPCData
{
public:
    TESNPC *pNPC;   // 0x0
    unsigned int iRefID;   // 0x8
    BGSLocation *pEditorLoc;   // 0x10
};   // 0x18
