// EffectSettingCollection: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"
#include "types/EffectSetting.h"

class ActorValueInfo;
class EffectSetting;

class EffectSettingCollection : public BSSimpleList<EffectSetting *>
{
public:
    static BSSimpleList<EffectSetting *> *GetEffectSettings(const BSSimpleList<EffectSetting *> &, bool);
    static BSSimpleList<EffectSetting *> *GetEffectSettings(EffectSetting *, bool, unsigned int, bool);
    void ClearData();
    static void AddEffect(EffectSetting *);
    static void RemoveEffect(EffectSetting *);
    static void ClearKnownEffects();
    static void Reset();
    static EffectSetting *CreateDefaultEffect(unsigned int, const char *, const char *, ActorValueInfo *, float, ActorValueInfo *, ActorValueInfo *, float, unsigned int, ActorValueInfo *, int, int, int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool IsEffectDisabled(const char *);
    static void DisableEffect(const char *);
    static void EnableEffect(const char *);
    static void CreateDefaultEffects();
};   // 0x10
