// CombatObjectSharedSaveLoadManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "types/CombatObjectSaveLoadManager.h"

class CombatObjectSaveLoadManager;

class CombatObjectSharedSaveLoadManager : public BSTSingletonSDM<CombatObjectSharedSaveLoadManager,BSTSingletonSDMOpStaticBuffer>, public CombatObjectSaveLoadManager
{
public:
    static CombatObjectSaveLoadManager &QInstance();
};   // 0x38
