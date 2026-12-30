// CombatBlackboard: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "shared/CombatBehaviorStack.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class CombatBlackboardFlag;
class CombatBlackboard
{
public:
    void Merge(const CombatBlackboard &);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    __declspec(align(8)) uint8_t Map[0x30];   // BSTHashMap<CombatBlackboardMemberBase const *,unsigned int,BSTDefaultScatterTable>, 0x0
    CombatBehaviorStack Stack;   // 0x30
    BSReadWriteLock Lock;   // 0x40
    unsigned int uiFlags;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CheckFlag(const CombatBlackboardFlag *) const;
};   // 0x50
