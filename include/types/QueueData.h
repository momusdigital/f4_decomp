// QueueData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class QueuedReference;
class TESObjectREFR;

struct QueueData
{
public:
    TESObjectREFR *pRef;   // 0x0
    QueuedReference *pQueue;   // 0x8
    void *pArgs;   // BSModelDB::DBTraits::ArgsType *, 0x10
    unsigned int uiIndex;   // 0x18
};   // 0x20
