// CombatObjectSaveLoadManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class CombatObjectBase;

class CombatObjectSaveLoadManager
{
public:
    static CombatObjectSaveLoadManager &QInstance();
    void SetObject(unsigned __int64, CombatObjectBase *);
    CombatObjectBase *GetObjectA(unsigned __int64) const;
    bool HasObject(unsigned __int64) const;

    __declspec(align(8)) uint8_t Map[0x30];   // BSTHashMap<unsigned __int64,NiPointer<CombatObjectBase>,BSTDefaultScatterTable>, 0x0
};   // 0x30
