// TOPIC_INFO_SCENEDATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSScene;

struct TOPIC_INFO_SCENEDATA
{
public:
    BGSScene *pScene;   // 0x0
    unsigned int uiPhase;   // 0x8
};   // 0x10
