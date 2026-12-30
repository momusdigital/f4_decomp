// CombatMagicEffectDataManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"

struct CombatMagicEffectData;

class CombatMagicEffectDataManager : public BSTSingletonSDM<CombatMagicEffectDataManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    void AddEffectData(unsigned __int64, CombatMagicEffectData *);

    __declspec(align(8)) uint8_t EffectDataMap[0x30];   // BSTHashMap<unsigned __int64,CombatMagicEffectData *,BSTDefaultScatterTable>, 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetEffectData(unsigned __int64, CombatMagicEffectData *&) const;
};   // 0x38
