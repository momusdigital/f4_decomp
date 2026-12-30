// EvaluateForAcquire_Results: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class AIProcess;
class Actor;
class TESBoundObject;
class TESFaction;

struct EvaluateForAcquire_Results
{
public:
    Actor *pActor;   // 0x0
    AIProcess *pProcess;   // 0x8
    int eFormType;   // 0x10
    TESBoundObject *pObjecttoAcquire;   // 0x18
    TESFaction *pFactionToAcquire;   // 0x20
    __declspec(align(8)) uint8_t resultsA[0x20];   // BSScrapArray<ObjectstoAcquire>, 0x28
};   // 0x48
