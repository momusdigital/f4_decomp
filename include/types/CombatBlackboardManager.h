// CombatBlackboardManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonImplicit.h"

class CombatBlackboardFlag;

class CombatBlackboardMemberBase;
class CombatBlackboardManager : public BSTSingletonImplicit<CombatBlackboardManager>
{
public:
    void AddFlag(const CombatBlackboardFlag *);

    __declspec(align(8)) uint8_t MemberMap[0x30];   // BSTHashMap<BSFixedString,CombatBlackboardMemberBase const *,BSTDefaultScatterTable>, 0x0
    __declspec(align(8)) uint8_t FlagMap[0x30];   // BSTHashMap<unsigned int,CombatBlackboardFlag const *,BSTDefaultScatterTable>, 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AddMember(const CombatBlackboardMemberBase *);
};   // 0x60
