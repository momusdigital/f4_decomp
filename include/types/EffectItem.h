// EffectItem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/EffectItemData.h"
#include "shared/TESCondition.h"

class Actor;
class BGSLocalizedString;
class BGSSaveGameBuffer;
class EffectSetting;
class Script;
class TESFile;
class TESForm;

class BGSLoadGameBuffer;
class EffectItem
{
public:
    bool Load(TESFile *, const char *);
    void Copy(const EffectItem *);
    void InitItem(TESForm *);
    bool Compare(const EffectItem *) const;
    void SaveGame(BGSSaveGameBuffer *);
    EffectSetting *QEffectSetting() const;
    float GetMagnitude() const;
    int GetArea() const;
    int GetDuration() const;
    float GetFullDuration() const;
    bool IsHostile();
    bool IsUsageMonitorEffect();
    const BGSLocalizedString &GetEffectName() const;
    Script *GetScript();
    float GetCost(Actor *) const;
    void GetDescription(BSStringT<char,-1,DynamicMemoryManagementPol> &, const char *, const char *, float, float);
    void RecalculateRawCost();

    EffectItemData data;   // 0x0
    EffectSetting *pEffectSetting;   // 0x10
    float fRawCost;   // 0x18
    TESCondition Conditions;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadGame(BGSLoadGameBuffer *);
    bool SetMagnitude(float);
    bool SetArea(int);
    bool SetDuration(int);
    float QRawCost() const;
    void Initialize(EffectSetting *, float, int, int);
};   // 0x28
