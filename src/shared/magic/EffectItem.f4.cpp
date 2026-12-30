// Functions of shared/magic/EffectItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "Setting.h"
#include "TESForm.h"

// @f4 0x14006cea0  shared/magic/EffectItem.cpp:313
// src: PC_PDB_2019 0x14006cea0


class TESCondition
{
public:
    TESCondition();
    ~TESCondition();
    void Copy(const TESCondition* apCopy, TESForm* apForm);

    unsigned long long unk00;
};

struct EffectSettingFlags
{
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int noDuration : 1;
    unsigned int noMagnitude : 1;
    unsigned int noArea : 1;
    unsigned int b12 : 1;
    unsigned int b13 : 1;
    unsigned int b14 : 1;
    unsigned int b15 : 1;
    unsigned int b16 : 1;
    unsigned int b17 : 1;
    unsigned int b18 : 1;
    unsigned int b19 : 1;
    unsigned int b20 : 1;
    unsigned int b21 : 1;
    unsigned int b22 : 1;
    unsigned int b23 : 1;
    unsigned int b24 : 1;
    unsigned int b25 : 1;
    unsigned int b26 : 1;
    unsigned int b27 : 1;
    unsigned int b28 : 1;
    unsigned int b29 : 1;
    unsigned int b30 : 1;
    unsigned int b31 : 1;
};

class EffectSetting
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    EffectSettingFlags flags;
};

struct EffectItemData
{
    float fMagnitude;
    int iArea;
    int iDuration;
};

class EffectItem
{
public:
    void Copy(const EffectItem* apCopy);

    EffectItemData data;
    EffectSetting* pEffectSetting;
    float fRawCost;
    TESCondition Conditions;

private:
    void RecalculateRawCost();
};

void EffectItem::Copy(const EffectItem* apCopy)
{
    pEffectSetting = apCopy->pEffectSetting;
    RecalculateRawCost();

    bool noMagnitude = apCopy->pEffectSetting->flags.noMagnitude;
    float magnitude = noMagnitude ? 0.0f : apCopy->data.fMagnitude;
    bool thisNoMagnitude = pEffectSetting->flags.noMagnitude;
    if (!thisNoMagnitude && magnitude >= 0.0f)
    {
        data.fMagnitude = magnitude;
        RecalculateRawCost();
    }

    bool noArea = apCopy->pEffectSetting->flags.noArea;
    int area = noArea ? 0 : apCopy->data.iArea;
    bool thisNoArea = pEffectSetting->flags.noArea;
    if (!thisNoArea && area >= 0)
    {
        data.iArea = area;
        RecalculateRawCost();
    }

    bool noDuration = apCopy->pEffectSetting->flags.noDuration;
    int duration = noDuration ? 0 : apCopy->data.iDuration;
    bool thisNoDuration = pEffectSetting->flags.noDuration;
    if (!thisNoDuration && duration >= 0)
    {
        data.iDuration = duration;
        RecalculateRawCost();
    }

    if (&apCopy->Conditions)
        Conditions.Copy(&apCopy->Conditions, 0);
    else
    {
        TESCondition condition;
        Conditions.Copy(&condition, 0);
    }
    RecalculateRawCost();
}

// @f4 0x1429a39e0  shared/magic/EffectItem.cpp:59
namespace ns_init_sMagicDeliveryStrike {
// src: PC_PDB_2019 0x1429a39e0: sMagicDeliveryStrike. One definition, two functions: its dynamic initializer 0x1429a39e0 and its atexit
// destructor 0x142b52c00.
SettingT<GameSettingCollection> sMagicDeliveryStrike("sMagicDeliveryStrike", "Strike");
}   // namespace ns_init_sMagicDeliveryStrike

// @f4 0x1429a3a40  shared/magic/EffectItem.cpp:57
namespace ns_init_sMagicEffectItemAbsorb {
// src: PC_PDB_2019 0x1429a3a40: sMagicEffectItemAbsorb. One definition, two functions: its dynamic initializer 0x1429a3a40 and its atexit
// destructor 0x142b52c40.
SettingT<GameSettingCollection> sMagicEffectItemAbsorb("sMagicEffectItemAbsorb", "Absorb");
}   // namespace ns_init_sMagicEffectItemAbsorb

// @f4 0x1429a3aa0  shared/magic/EffectItem.cpp:51
namespace ns_init_sMagicEffectItemCreateLock {
// src: PC_PDB_2019 0x1429a3aa0: sMagicEffectItemCreateLock. One definition, two functions: its dynamic initializer 0x1429a3aa0 and its atexit
// destructor 0x142b52c80.
SettingT<GameSettingCollection> sMagicEffectItemCreateLock("sMagicEffectItemCreateLock", "Create");
}   // namespace ns_init_sMagicEffectItemCreateLock

// @f4 0x1429a3b00  shared/magic/EffectItem.cpp:56
// src: PC_PDB_2019 0x1429a3b00: sMagicEffectItemDamage. One definition, two functions: its dynamic initializer 0x1429a3b00 and its atexit
// destructor 0x142b52cc0.
SettingT<GameSettingCollection> sMagicEffectItemDamage("sMagicEffectItemDamage", "Damage");

// @f4 0x1429a3b60  shared/magic/EffectItem.cpp:55
namespace ns_init_sMagicEffectItemDrain {
// src: PC_PDB_2019 0x1429a3b60: sMagicEffectItemDrain. One definition, two functions: its dynamic initializer 0x1429a3b60 and its atexit
// destructor 0x142b52d00.
SettingT<GameSettingCollection> sMagicEffectItemDrain("sMagicEffectItemDrain", "Drain");
}   // namespace ns_init_sMagicEffectItemDrain

// @f4 0x1429a3bc0  shared/magic/EffectItem.cpp:49
namespace ns_init_sMagicEffectItemFeet {
// src: PC_PDB_2019 0x1429a3bc0: sMagicEffectItemFeet. One definition, two functions: its dynamic initializer 0x1429a3bc0 and its atexit
// destructor 0x142b52d40.
SettingT<GameSettingCollection> sMagicEffectItemFeet("sMagicEffectItemFeet", "ft");
}   // namespace ns_init_sMagicEffectItemFeet

// @f4 0x1429a3c20  shared/magic/EffectItem.cpp:41
namespace ns_init_sMagicEffectItemFor {
// src: PC_PDB_2019 0x1429a3c20: sMagicEffectItemFor. One definition, two functions: its dynamic initializer 0x1429a3c20 and its atexit
// destructor 0x142b52d80.
SettingT<GameSettingCollection> sMagicEffectItemFor("sMagicEffectItemFor", "for");
}   // namespace ns_init_sMagicEffectItemFor

// @f4 0x1429a3c80  shared/magic/EffectItem.cpp:53
// src: PC_PDB_2019 0x1429a3c80: sMagicEffectItemFortify. One definition, two functions: its dynamic initializer 0x1429a3c80 and its atexit
// destructor 0x142b52dc0.
SettingT<GameSettingCollection> sMagicEffectItemFortify("sMagicEffectItemFortify", "Fortify");

// @f4 0x1429a3ce0  shared/magic/EffectItem.cpp:43
namespace ns_init_sMagicEffectItemIn {
// src: PC_PDB_2019 0x1429a3ce0: sMagicEffectItemIn. One definition, two functions: its dynamic initializer 0x1429a3ce0 and its atexit
// destructor 0x142b52e00.
SettingT<GameSettingCollection> sMagicEffectItemIn("sMagicEffectItemIn", "in");
}   // namespace ns_init_sMagicEffectItemIn

// @f4 0x1429a3d40  shared/magic/EffectItem.cpp:50
namespace ns_init_sMagicEffectItemLock {
// src: PC_PDB_2019 0x1429a3d40: sMagicEffectItemLock. One definition, two functions: its dynamic initializer 0x1429a3d40 and its atexit
// destructor 0x142b52e40.
SettingT<GameSettingCollection> sMagicEffectItemLock("sMagicEffectItemLock", "Lock");
}   // namespace ns_init_sMagicEffectItemLock

// @f4 0x1429a3da0  shared/magic/EffectItem.cpp:42
namespace ns_init_sMagicEffectItemOn {
// src: PC_PDB_2019 0x1429a3da0: sMagicEffectItemOn. One definition, two functions: its dynamic initializer 0x1429a3da0 and its atexit
// destructor 0x142b52e80.
SettingT<GameSettingCollection> sMagicEffectItemOn("sMagicEffectItemOn", "on");
}   // namespace ns_init_sMagicEffectItemOn

// @f4 0x1429a3e00  shared/magic/EffectItem.cpp:45
// src: PC_PDB_2019 0x1429a3e00: sMagicEffectItemPercent. One definition, two functions: its dynamic initializer 0x1429a3e00 and its atexit
// destructor 0x142b52ec0.
SettingT<GameSettingCollection> sMagicEffectItemPercent("sMagicEffectItemPercent", "%");

// @f4 0x1429a3e60  shared/magic/EffectItem.cpp:48
namespace ns_init_sMagicEffectItemPointsPlural {
// src: PC_PDB_2019 0x1429a3e60: sMagicEffectItemPointsPlural. One definition, two functions: its dynamic initializer 0x1429a3e60 and its atexit
// destructor 0x142b52f00.
SettingT<GameSettingCollection> sMagicEffectItemPointsPlural("sMagicEffectItemPointsPlural", "pts");
}   // namespace ns_init_sMagicEffectItemPointsPlural

// @f4 0x1429a3ec0  shared/magic/EffectItem.cpp:46
namespace ns_init_sMagicEffectItemPointsSingular {
// src: PC_PDB_2019 0x1429a3ec0: sMagicEffectItemPointsSingular. One definition, two functions: its dynamic initializer 0x1429a3ec0 and its atexit
// destructor 0x142b52f40.
SettingT<GameSettingCollection> sMagicEffectItemPointsSingular("sMagicEffectItemPointsSingular", "pt");
}   // namespace ns_init_sMagicEffectItemPointsSingular

// @f4 0x1429a3f20  shared/magic/EffectItem.cpp:54
namespace ns_init_sMagicEffectItemRestore {
// src: PC_PDB_2019 0x1429a3f20: sMagicEffectItemRestore. One definition, two functions: its dynamic initializer 0x1429a3f20 and its atexit
// destructor 0x142b52f80.
SettingT<GameSettingCollection> sMagicEffectItemRestore("sMagicEffectItemRestore", "Restore");
}   // namespace ns_init_sMagicEffectItemRestore

// @f4 0x1429a3f80  shared/magic/EffectItem.cpp:47
// src: PC_PDB_2019 0x1429a3f80: sMagicEffectItemSecondsPlural. One definition, two functions: its dynamic initializer 0x1429a3f80 and its atexit
// destructor 0x142b52fc0.
SettingT<GameSettingCollection> sMagicEffectItemSecondsPlural("sMagicEffectItemSecondsPlural", "secs");

// @f4 0x1429a3fe0  shared/magic/EffectItem.cpp:44
namespace ns_init_sMagicEffectItemSecondsSingular {
// src: PC_PDB_2019 0x1429a3fe0: sMagicEffectItemSecondsSingular. One definition, two functions: its dynamic initializer 0x1429a3fe0 and its atexit
// destructor 0x142b53000.
SettingT<GameSettingCollection> sMagicEffectItemSecondsSingular("sMagicEffectItemSecondsSingular", "sec");
}   // namespace ns_init_sMagicEffectItemSecondsSingular

// @f4 0x1429a4040  shared/magic/EffectItem.cpp:52
namespace ns_init_sMagicEffectItemUpToLevel {
// src: PC_PDB_2019 0x1429a4040: sMagicEffectItemUpToLevel. One definition, two functions: its dynamic initializer 0x1429a4040 and its atexit
// destructor 0x142b53040.
SettingT<GameSettingCollection> sMagicEffectItemUpToLevel("sMagicEffectItemUpToLevel", "up to level");
}   // namespace ns_init_sMagicEffectItemUpToLevel

// @f4 0x142b52c00
namespace ns_atexit_sMagicDeliveryStrike {
// src: PC_PDB_2019 0x1429a39e0: sMagicDeliveryStrike. One definition, two functions: its dynamic initializer 0x1429a39e0 and its atexit
// destructor 0x142b52c00.
SettingT<GameSettingCollection> sMagicDeliveryStrike("sMagicDeliveryStrike", "Strike");
}   // namespace ns_atexit_sMagicDeliveryStrike

// @f4 0x142b52c40
// src: PC_PDB_2019 0x1429a3a40: sMagicEffectItemAbsorb. One definition, two functions: its dynamic initializer 0x1429a3a40 and its atexit
// destructor 0x142b52c40.
SettingT<GameSettingCollection> sMagicEffectItemAbsorb("sMagicEffectItemAbsorb", "Absorb");

// @f4 0x142b52c80
namespace ns_atexit_sMagicEffectItemCreateLock {
// src: PC_PDB_2019 0x1429a3aa0: sMagicEffectItemCreateLock. One definition, two functions: its dynamic initializer 0x1429a3aa0 and its atexit
// destructor 0x142b52c80.
SettingT<GameSettingCollection> sMagicEffectItemCreateLock("sMagicEffectItemCreateLock", "Create");
}   // namespace ns_atexit_sMagicEffectItemCreateLock

// @f4 0x142b52cc0
namespace ns_atexit_sMagicEffectItemDamage {
// src: PC_PDB_2019 0x1429a3b00: sMagicEffectItemDamage. One definition, two functions: its dynamic initializer 0x1429a3b00 and its atexit
// destructor 0x142b52cc0.
SettingT<GameSettingCollection> sMagicEffectItemDamage("sMagicEffectItemDamage", "Damage");
}   // namespace ns_atexit_sMagicEffectItemDamage

// @f4 0x142b52d00
namespace ns_atexit_sMagicEffectItemDrain {
// src: PC_PDB_2019 0x1429a3b60: sMagicEffectItemDrain. One definition, two functions: its dynamic initializer 0x1429a3b60 and its atexit
// destructor 0x142b52d00.
SettingT<GameSettingCollection> sMagicEffectItemDrain("sMagicEffectItemDrain", "Drain");
}   // namespace ns_atexit_sMagicEffectItemDrain

// @f4 0x142b52d40
// src: PC_PDB_2019 0x1429a3bc0: sMagicEffectItemFeet. One definition, two functions: its dynamic initializer 0x1429a3bc0 and its atexit
// destructor 0x142b52d40.
SettingT<GameSettingCollection> sMagicEffectItemFeet("sMagicEffectItemFeet", "ft");

// @f4 0x142b52d80
namespace ns_atexit_sMagicEffectItemFor {
// src: PC_PDB_2019 0x1429a3c20: sMagicEffectItemFor. One definition, two functions: its dynamic initializer 0x1429a3c20 and its atexit
// destructor 0x142b52d80.
SettingT<GameSettingCollection> sMagicEffectItemFor("sMagicEffectItemFor", "for");
}   // namespace ns_atexit_sMagicEffectItemFor

// @f4 0x142b52dc0
namespace ns_atexit_sMagicEffectItemFortify {
// src: PC_PDB_2019 0x1429a3c80: sMagicEffectItemFortify. One definition, two functions: its dynamic initializer 0x1429a3c80 and its atexit
// destructor 0x142b52dc0.
SettingT<GameSettingCollection> sMagicEffectItemFortify("sMagicEffectItemFortify", "Fortify");
}   // namespace ns_atexit_sMagicEffectItemFortify

// @f4 0x142b52e00
namespace ns_atexit_sMagicEffectItemIn {
// src: PC_PDB_2019 0x1429a3ce0: sMagicEffectItemIn. One definition, two functions: its dynamic initializer 0x1429a3ce0 and its atexit
// destructor 0x142b52e00.
SettingT<GameSettingCollection> sMagicEffectItemIn("sMagicEffectItemIn", "in");
}   // namespace ns_atexit_sMagicEffectItemIn

// @f4 0x142b52e40
// src: PC_PDB_2019 0x1429a3d40: sMagicEffectItemLock. One definition, two functions: its dynamic initializer 0x1429a3d40 and its atexit
// destructor 0x142b52e40.
SettingT<GameSettingCollection> sMagicEffectItemLock("sMagicEffectItemLock", "Lock");

// @f4 0x142b52e80
namespace ns_atexit_sMagicEffectItemOn {
// src: PC_PDB_2019 0x1429a3da0: sMagicEffectItemOn. One definition, two functions: its dynamic initializer 0x1429a3da0 and its atexit
// destructor 0x142b52e80.
SettingT<GameSettingCollection> sMagicEffectItemOn("sMagicEffectItemOn", "on");
}   // namespace ns_atexit_sMagicEffectItemOn

// @f4 0x142b52ec0
namespace ns_atexit_sMagicEffectItemPercent {
// src: PC_PDB_2019 0x1429a3e00: sMagicEffectItemPercent. One definition, two functions: its dynamic initializer 0x1429a3e00 and its atexit
// destructor 0x142b52ec0.
SettingT<GameSettingCollection> sMagicEffectItemPercent("sMagicEffectItemPercent", "%");
}   // namespace ns_atexit_sMagicEffectItemPercent

// @f4 0x142b52f00
namespace ns_atexit_sMagicEffectItemPointsPlural {
// src: PC_PDB_2019 0x1429a3e60: sMagicEffectItemPointsPlural. One definition, two functions: its dynamic initializer 0x1429a3e60 and its atexit
// destructor 0x142b52f00.
SettingT<GameSettingCollection> sMagicEffectItemPointsPlural("sMagicEffectItemPointsPlural", "pts");
}   // namespace ns_atexit_sMagicEffectItemPointsPlural

// @f4 0x142b52f40
// src: PC_PDB_2019 0x1429a3ec0: sMagicEffectItemPointsSingular. One definition, two functions: its dynamic initializer 0x1429a3ec0 and its atexit
// destructor 0x142b52f40.
SettingT<GameSettingCollection> sMagicEffectItemPointsSingular("sMagicEffectItemPointsSingular", "pt");

// @f4 0x142b52f80
namespace ns_atexit_sMagicEffectItemRestore {
// src: PC_PDB_2019 0x1429a3f20: sMagicEffectItemRestore. One definition, two functions: its dynamic initializer 0x1429a3f20 and its atexit
// destructor 0x142b52f80.
SettingT<GameSettingCollection> sMagicEffectItemRestore("sMagicEffectItemRestore", "Restore");
}   // namespace ns_atexit_sMagicEffectItemRestore

// @f4 0x142b52fc0
namespace ns_atexit_sMagicEffectItemSecondsPlural {
// src: PC_PDB_2019 0x1429a3f80: sMagicEffectItemSecondsPlural. One definition, two functions: its dynamic initializer 0x1429a3f80 and its atexit
// destructor 0x142b52fc0.
SettingT<GameSettingCollection> sMagicEffectItemSecondsPlural("sMagicEffectItemSecondsPlural", "secs");
}   // namespace ns_atexit_sMagicEffectItemSecondsPlural

// @f4 0x142b53000
namespace ns_atexit_sMagicEffectItemSecondsSingular {
// src: PC_PDB_2019 0x1429a3fe0: sMagicEffectItemSecondsSingular. One definition, two functions: its dynamic initializer 0x1429a3fe0 and its atexit
// destructor 0x142b53000.
SettingT<GameSettingCollection> sMagicEffectItemSecondsSingular("sMagicEffectItemSecondsSingular", "sec");
}   // namespace ns_atexit_sMagicEffectItemSecondsSingular

// @f4 0x142b53040
// src: PC_PDB_2019 0x1429a4040: sMagicEffectItemUpToLevel. One definition, two functions: its dynamic initializer 0x1429a4040 and its atexit
// destructor 0x142b53040.
SettingT<GameSettingCollection> sMagicEffectItemUpToLevel("sMagicEffectItemUpToLevel", "up to level");
