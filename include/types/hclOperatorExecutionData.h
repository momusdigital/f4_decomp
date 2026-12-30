// hclOperatorExecutionData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"

class hclClothInstance;
class hclWorld;

class hclOperatorExecutionData
{
public:
    float m_timeStep;   // 0x0
    hclWorld *m_world;   // 0x8
    hclClothInstance *m_clothInstance;   // 0x10
    void *m_runtimeBuffer;   // 0x18
    hkBool m_onTheFlyNotifications;   // 0x20
    float m_stateTiming;   // 0x24
};   // 0x28
