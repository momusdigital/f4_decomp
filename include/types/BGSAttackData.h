// BGSAttackData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "types/AttackData.h"

class BGSEquipSlot;
class BSFixedString;
class NiPoint3;

class BGSKeyword;
class SpellItem;
class TESForm;
class BGSAttackData : public NiRefObject
{
public:
    virtual ~BGSAttackData();
    BGSEquipSlot *QRequiredEquipSlot() const;
    bool QFlag(int) const;
    static bool GetAttackClipData(const char *, const BSFixedString &, float &, NiPoint3 &, NiPoint3 &);

    BSFixedString Event;   // 0x10
    AttackData Data;   // 0x18
    BGSEquipSlot *pWeaponEquipSlot;   // 0x50
    BGSEquipSlot *pRequiredEquipSlot;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Copy(BGSAttackData *, TESForm *);
    bool Compare(BGSAttackData *);
    const BSFixedString &QEvent() const;
    float QDamageMult() const;
    float QAttackChance() const;
    SpellItem *QAttackSpell() const;
    float QStrikeAngle() const;
    BGSKeyword *QAttackType() const;
    BGSEquipSlot *QWeaponEquipSlot() const;
};   // 0x60
