// STARTSCENEACTIONDATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/TESCondition.h"

class BGSScene;
class TESQuest;

struct STARTSCENEACTIONDATA
{
public:
    void Copy(STARTSCENEACTIONDATA *);

    BGSScene *pScene;   // 0x0
    unsigned short usSceneStartPhase;   // 0x8
    TESQuest *pParentQuest;   // 0x10
    TESCondition SceneConditions;   // 0x18
};   // 0x20
