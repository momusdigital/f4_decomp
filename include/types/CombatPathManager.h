// CombatPathManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"

class CombatPath;

class CombatPathManager : public BSTSingletonSDM<CombatPathManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    int UpdatePath(const CombatPath *);
    void RemovePath(const CombatPath *);

    __declspec(align(8)) uint8_t PathMap[0x30];   // BSTHashMap<CombatPath const *,CombatPathManager::QueuedPathData,BSTDefaultScatterTable>, 0x8
    BSReadWriteLock Lock;   // 0x38
};   // 0x40
