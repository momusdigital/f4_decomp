// SandBoxRefEvalFilter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSProcedureSandboxExecState;
class BSPathingLocation;
class IAIWorldLocation;
class PackageTarget;
class TESQuest;

class SandBoxRefEvalFilter
{
public:
    TESQuest *GetQuest();
    BGSProcedureSandboxExecState *GetSandBoxActorPackageData();
    float GetRadius();

    __declspec(align(8)) uint8_t rActor[0x8];   // Actor &, 0x0
    TESQuest *pQuest;   // 0x8
    BGSProcedureSandboxExecState *pPackData;   // 0x10
    const PackageTarget *pAllowedTargets;   // 0x18
    float fRadius;   // 0x20
    BSPathingLocation *pCenter;   // 0x28
    const IAIWorldLocation *pLoc;   // 0x30
};   // 0x38
