// TESFaction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "BSSimpleList.h"
#include "SEX.h"
#include "TESForm.h"
#include "types/FACTION_CRIME_DATA.h"
#include "types/FACTION_DATA.h"
#include "types/FACTION_VENDOR_DATA.h"
#include "types/TESFullName.h"
#include "types/TESReactionForm.h"

class BGSLoadFormBuffer;
struct RANK_DATA;
class TESFile;
class TESNPC;

class TESFaction : public TESForm, public TESFullName, public TESReactionForm
{
public:
    virtual ~TESFaction();
    virtual void InitializeData();
    virtual bool Load(TESFile *);
    bool TryResetVendorContainer();
    const char *GetRankName(SEX, RANK_DATA *) const;
    const char *GetRankName(int, SEX) const;
    void SetRankInsignia(int, const char *);
    bool GetPCAnEnemy();
    void SetPCAnEnemy(bool, bool);
    bool GetIgnoringCrimeType(int) const;
    bool IsFactionInCrimeGroup(TESFaction *) const;
    int GetFactionReaction(TESFaction *);
    virtual void Revert(BGSLoadFormBuffer *);
    void SetCrimeGoldValue(TESNPC *, unsigned int);
    unsigned int GetCrimeGoldValue(const TESNPC *) const;
    void SetUpResistArrestTimeStamp();
    void RemoveResistArrestTimeStamp();
    static void CheckFactionReactions();
    void SetFlag(unsigned int, bool);
    void RemoveRankData(RANK_DATA *);
    void AddRankDataAtIndex(int, RANK_DATA *);

    void *pCrimeGoldMap;   // BSTHashMap<TESNPC const *,unsigned int,BSTDefaultScatterTable> *, 0x50
    FACTION_DATA data;   // 0x58
    FACTION_CRIME_DATA CrimeData;   // 0x60
    FACTION_VENDOR_DATA VendorData;   // 0xa8
    BSSimpleList<RANK_DATA *> m_rankDataList;   // 0xe0
    int iMajorCrime;   // 0xf0
    int iMinorCrime;   // 0xf4
    AITimeStamp fResistArrestTimeStamp;   // 0xf8
    float fPCEnemyFlagTimeStamp;   // 0xfc
};   // 0x100
