// BGSAttackDataMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "NiRefObject.h"

class BGSAttackData;
class BSFixedString;
class TESFile;
class TESForm;
class TESRace;

class BGSAttackDataMap : public NiRefObject
{
public:
    // src: PC_PDB_2019
    enum ATTACK_TYPE
    {
        NONE,
        ATTACK,
        POWER_ATTACK,
        BASH,
        POWER_BASH,
        SYNC_ATTACK,
    };

    virtual ~BGSAttackDataMap();
    void Clear();
    void Load(TESForm *, TESFile *);
    void InitItem(TESForm *);
    void Copy(BGSAttackDataMap *, TESForm *);
    bool HasAttackData(const BSFixedString &) const;
    bool FindAttackData(const BSFixedString &, NiPointer<BGSAttackData> &) const;
    bool GetBestAttackData(NiPointer<BGSAttackData> &) const;

    __declspec(align(8)) uint8_t AttackDataMap[0x30];   // BSTHashMap<BSFixedString,NiPointer<BGSAttackData>,BSTDefaultScatterTable>, 0x10
    TESRace *pDefaultDataRace;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int QAttackDataCount() const;
    static int CheckAttackEvent(const char *);
};   // 0x48
