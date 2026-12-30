// ExtraPowerArmor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESRace;

class ExtraPowerArmor : public BSExtraData
{
public:
    virtual ~ExtraPowerArmor();
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);
    void FinishLoadGame(Actor &);

    __declspec(align(4)) uint8_t hArmorFurniture[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x18
    unsigned int uiArmorFurnitureCollisionGroup;   // 0x1c
    TESRace *pArmorRace;   // 0x20
    char cState;   // 0x28
    bool bAllowExit;   // 0x29
};   // 0x30
