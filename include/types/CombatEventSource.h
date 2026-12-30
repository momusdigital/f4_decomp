// CombatEventSource: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"

class CombatDelegateBase;
class CombatPtr;

class CombatEventSource
{
public:
    void Register(unsigned int, const CombatDelegateBase &);
    void Unregister(unsigned int, const CombatPtr &);

    __declspec(align(8)) uint8_t Map[0x30];   // BSTHashMap<unsigned int,BSTSmallArray<CombatDelegateBase,2> *,BSTDefaultScatterTable>, 0x0
    BSSpinLock Lock;   // 0x30
    unsigned int uiRegisteredEvents;   // 0x38
    unsigned int uiModifiedCount;   // 0x3c
};   // 0x40
