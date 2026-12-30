// CommandedActorData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class ActiveEffect;

struct CommandedActorData
{
public:
    __declspec(align(4)) uint8_t hCommandedActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x0
    ActiveEffect *pActiveEffect;   // 0x8
};   // 0x10
