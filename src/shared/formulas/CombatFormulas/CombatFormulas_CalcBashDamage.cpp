#include "f4_common.h"
#include "Setting.h"
#include "ActorValueOwner.h"
#include "TESObjectREFR.h"
#include "BSTSingletonImplicit.h"

class ActorValueInfo;


// src: PC_PDB_2019 (ActorValue: the actor value infos; the one at 0x58 scales bash damage, name assumed)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    char cData00[0x58];
    ActorValueInfo* pStrength;   // 0x58
};

// src: PC_PDB_2019 (TBO_InstanceData: an armor instance's rating at 0x54)
class TBO_InstanceData
{
public:
    char cData00[0x54];
    unsigned short usArmorRating;   // 0x54
};

// src: PC_PDB_2019 (TESObjectARMO: the base armor rating at 0x2a4)
class TESObjectARMO : public TESForm
{
public:
    char cData20[0x2a4 - sizeof(TESForm)];
    unsigned short usArmorRating;   // 0x2a4
};

// src: PC_PDB_2019 (TESObjectWEAP: its base instance data at 0x198, name assumed)
class TESObjectWEAP : public TESForm
{
public:
    char cData20[0x198 - sizeof(TESForm)];
    char kWeaponData[0x10];   // 0x198 (TESObjectWEAP::InstanceData)
};

// src: PC_PDB_2019 (BGSObjectInstance: the object and its instance data, 0x10 bytes)
class BGSObjectInstance
{
public:
    TESForm* pObject;                    // 0x00
    TBO_InstanceData* spInstanceData;    // 0x08 (a BSTSmartPointer<TBO_InstanceData>; only its pointer is read here)
};

float GetObjectBaseAndInstanceMagnitude(const void* apBase, const void* apInstance);

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;   // the player

extern SettingT<GameSettingCollection> fShieldBashMin;
extern SettingT<GameSettingCollection> fShieldBashMax;
extern SettingT<GameSettingCollection> fShieldBashPCMin;
extern SettingT<GameSettingCollection> fShieldBashPCMax;
extern SettingT<GameSettingCollection> fWeaponBashMin;
extern SettingT<GameSettingCollection> fWeaponBashMax;
extern SettingT<GameSettingCollection> fWeaponBashPCMin;
extern SettingT<GameSettingCollection> fWeaponBashPCMax;

enum
{
    FORM_TYPE_ARMO = 0x1d,
    FORM_TYPE_WEAP = 0x2b,
};

// src: PC_PDB_2019 (CombatFormulas)
class CombatFormulas
{
public:
    static float CalcBashDamage(ActorValueOwner* apActor, const BGSObjectInstance& arItem);
};

// The damage of a bash with a shield (its armor rating) or a weapon (its damage), scaled by the attacker's skill.
// src: PC_PDB_2019 0x14065fcf0
float CombatFormulas::CalcBashDamage(ActorValueOwner* apActor, const BGSObjectInstance& arItem)
{
    float fSkillFactor = 0.0f;
    float fBaseDamage = 0.0f;
    const TESObjectREFR* pRef = static_cast<TESObjectREFR*>(apActor);
    if (arItem.pObject)
    {
        if (arItem.pObject->cFormType == FORM_TYPE_ARMO)
        {
            if (pRef == TESObjectREFR_pPlayerRefr)
            {
                const float fMax = fShieldBashPCMax.uValue.f;
                const float fMin = fShieldBashPCMin.uValue.f;
                const ActorValueInfo& rSkill = *ActorValue::QInstance().pStrength;
                const float fBase = fShieldBashPCMin.uValue.f;
                fSkillFactor = apActor->GetActorValue(rSkill) * (fMax - fMin) * 0.01f + fBase;
            }
            else
            {
                const float fMax = fShieldBashMax.uValue.f;
                const float fMin = fShieldBashMin.uValue.f;
                const ActorValueInfo& rSkill = *ActorValue::QInstance().pStrength;
                const float fBase = fShieldBashMin.uValue.f;
                fSkillFactor = apActor->GetActorValue(rSkill) * (fMax - fMin) * 0.01f + fBase;
            }
            const unsigned short usArmorRating = arItem.spInstanceData ? arItem.spInstanceData->usArmorRating
                : static_cast<TESObjectARMO*>(arItem.pObject)->usArmorRating;
            fBaseDamage = usArmorRating;
        }
        else if (arItem.pObject->cFormType == FORM_TYPE_WEAP)
        {
            if (pRef == TESObjectREFR_pPlayerRefr)
            {
                const float fMax = fWeaponBashPCMax.uValue.f;
                const float fMin = fWeaponBashPCMin.uValue.f;
                const ActorValueInfo& rSkill = *ActorValue::QInstance().pStrength;
                const float fBase = fWeaponBashPCMin.uValue.f;
                fSkillFactor = apActor->GetActorValue(rSkill) * (fMax - fMin) * 0.01f + fBase;
            }
            else
            {
                const float fMax = fWeaponBashMax.uValue.f;
                const float fMin = fWeaponBashMin.uValue.f;
                const ActorValueInfo& rSkill = *ActorValue::QInstance().pStrength;
                const float fBase = fWeaponBashMin.uValue.f;
                fSkillFactor = apActor->GetActorValue(rSkill) * (fMax - fMin) * 0.01f + fBase;
            }
            if (arItem.pObject)
                fBaseDamage = GetObjectBaseAndInstanceMagnitude(static_cast<TESObjectWEAP*>(arItem.pObject)->kWeaponData, 0);
            else
                fBaseDamage = 1.0f;
        }
    }
    return fBaseDamage * fSkillFactor;
}
