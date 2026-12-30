// ActorLockData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESActorBase;
class TESKey;

class ActorLockData
{
public:
    TESActorBase *pActorBase;   // 0x0
    TESKey *pKey1;   // 0x8
    TESKey *pKey2;   // 0x10
    TESKey **pOtherKeysA;   // 0x18
    unsigned char cOtherKeyCount;   // 0x20
    bool bHasLockPick;   // 0x21
    bool bIsAlarmed;   // 0x22
    bool bIsGuard;   // 0x23
};   // 0x28
