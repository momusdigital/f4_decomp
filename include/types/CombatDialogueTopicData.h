// CombatDialogueTopicData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "Setting.h"
#include "shared/CombatBlackboardKey.h"

struct CombatDialogueTopicData
{
public:
    const char *pName;   // 0x0
    CombatBlackboardKey<AITimer> *pTimerKey;   // 0x8
    SettingT<GameSettingCollection> *pTimeMinSetting;   // 0x10
    SettingT<GameSettingCollection> *pTimeMaxSetting;   // 0x18
    SettingT<GameSettingCollection> *pGlobalTimeSetting;   // 0x20
    SettingT<GameSettingCollection> *pDistanceMultSetting;   // 0x28
    int eTimer;   // 0x30
    int eFailureTimer;   // 0x34
};   // 0x38
