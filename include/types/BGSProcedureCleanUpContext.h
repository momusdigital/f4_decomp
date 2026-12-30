// BGSProcedureCleanUpContext: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class ActorPackage;
class BGSProcedureCleanUpContext
{
public:
    __declspec(align(8)) uint8_t rActor[0x8];   // Actor &, 0x0
    __declspec(align(8)) uint8_t rActorPackage[0x8];   // ActorPackage &, 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    ActorPackage &QActorPackage();
};   // 0x10
