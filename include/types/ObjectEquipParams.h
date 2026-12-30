// ObjectEquipParams: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSEquipSlot;
class BGSLoadFormBuffer;

class BGSSaveFormBuffer;
struct ObjectEquipParams
{
public:
    void LoadGame(BGSLoadFormBuffer *);

    unsigned int uiStackID;   // 0x0
    unsigned int uiNumber;   // 0x4
    const BGSEquipSlot *pEquipSlot;   // 0x8
    const BGSEquipSlot *pSlotBeingReplaced;   // 0x10
    bool bQueueEquip;   // 0x18
    bool bForceEquip;   // 0x19
    bool bPlayEquipSounds;   // 0x1a
    bool bApplyNow;   // 0x1b
    bool bLocked;   // 0x1c
    bool bExtraWasDeleted;   // 0x1d

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *);
};   // 0x20
