// BGSEncounterZone: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "types/ENCOUNTER_ZONE_DATA.h"
#include "types/ENCOUNTER_ZONE_GAME_DATA.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

class TESObjectCELL;
class BGSEncounterZone : public TESForm
{
public:
    virtual ~BGSEncounterZone();
    virtual void InitializeData();
    virtual void InitItemImpl();
    void SetDetachTime(unsigned int);
    void SetAttachTime(unsigned int);
    unsigned short GetCalcedZoneLevel();
    void DetermineLevel();
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void Revert(BGSLoadFormBuffer *);
    static void CreateNoZone();

    ENCOUNTER_ZONE_DATA Data;   // 0x20
    ENCOUNTER_ZONE_GAME_DATA GameData;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    char QOwnerFactionRank() const;
    unsigned char QMinLevel() const;
    unsigned char QMaxLevel() const;
    bool QNeverReset() const;
    unsigned int QDetachTime() const;
    bool ShouldCellRecalc(TESObjectCELL *);
    unsigned short QZoneLevel();
    void SetZoneLevel(unsigned short);
    bool ShouldReset();
    static BGSEncounterZone *GetNoZone();
};   // 0x48
