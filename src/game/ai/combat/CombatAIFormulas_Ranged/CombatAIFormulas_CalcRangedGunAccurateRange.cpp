// Source: disassembly of 0x1412403e0; layouts from the PC_PDB_2019 class facts (TESObjectWEAP and its bases,
// TESObjectWEAP::InstanceData / Data / RangedData, BGSAimModel, BGSProjectile, BGSExplosion and their Data structs,
// BGSObjectInstance); TESForm from the shared TESForm.h; settings from the shared Setting.h and the shared map;
// callee names from the PC_PDB_2019 symbols.
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BSIntrusiveRefCounted.h"
#include <float.h>
#include "TESForm.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSLocalizedStringDL.h"
#include "shared/BGSPreloadable.h"

class TESAmmo;
class BGSMaterialSwap;
class BGSSoundDescriptorForm;
class BGSImpactDataSet;
class BGSMaterialType;
class BGSKeyword;
class BGSEquipSlot;
class BGSTransform;
class BGSInstanceNamingRules;
class DestructibleObjectData;
class EnchantmentItem;
class SpellItem;
class TESLevItem;
class BGSZoomData;
class ActorValueInfo;
class TESObjectLIGH;
class TESImageSpaceModifier;
class TBO_InstanceData;
namespace BSResource { struct ID; }
namespace BGSMod { namespace Template { class Item; } }
template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<class T0, template<class> class T1> class BSTSmartPointer;

// src: PC_PDB_2019 BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount> (size 0x8)
template<> class BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> {
public:
    TBO_InstanceData* pPtr;   // 0x0
};


// src: PC_PDB_2019 TBO_InstanceData (size 0x10, vtable, BSIntrusiveRefCounted at 0x8)
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 BGSObjectInstance (size 0x10)
class BGSObjectInstance {
public:
    TESForm* pObject;   // 0x0
    BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> spInstanceData;   // 0x8
};

// src: PC_PDB_2019 BGSObjectInstanceT<TESObjectWEAP> (size 0x10)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

// src: PC_PDB_2019 TESObject / TESBoundObject and nested types
class TESObject : public TESForm {
};
struct NiNPShortPoint3 {
    short x;   // 0x0
    short y;   // 0x2
    short z;   // 0x4
};
namespace BGSMod { namespace Template {
class Items : public BaseFormComponent {
public:
    BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator> ItemA;   // 0x8
};
}}
class BGSPreviewTransform : public BaseFormComponent {
public:
    BGSTransform* pTransform;   // 0x8
};
class BGSSoundTagComponent : public BaseFormComponent {
};
class TESBoundObject : public TESObject {
public:
    struct BOUND_DATA {
        NiNPShortPoint3 BoundMin;   // 0x0
        NiNPShortPoint3 BoundMax;   // 0x6
    };
    BOUND_DATA BoundData;   // 0x20
    BGSMod::Template::Items ObjectTemplate;   // 0x30
    BGSPreviewTransform PreviewTransform;   // 0x50
    BGSSoundTagComponent SoundTagComponent;   // 0x60
};

class TESFullName : public BaseFormComponent {
public:
    BGSLocalizedString strFullName;   // 0x8
};
class TESModel : public BaseFormComponent {
public:
    BSFixedString cModel;   // 0x8
    BSResource::ID* pTexturesA;   // 0x10
    BSResource::ID* pMaterialsA;   // 0x18
    unsigned int* pAddonsA;   // 0x20
    unsigned char uiNumTextures;   // 0x28
    unsigned char uiNumTexturesSRGB;   // 0x29
    unsigned char uiNumAddons;   // 0x2a
    unsigned char NumMaterials;   // 0x2b
    unsigned char cFlags;   // 0x2c
};
class BGSModelMaterialSwap : public TESModel {
public:
    BGSMaterialSwap* pSwapForm;   // 0x30
    float fColorRemappingIndex;   // 0x38
};
class TESTexture : public BaseFormComponent {
public:
    BSFixedString TextureName;   // 0x8
};
class TESIcon : public TESTexture {
};
class TESEnchantableForm : public BaseFormComponent {
public:
    EnchantmentItem* pFormEnchanting;   // 0x8
    unsigned short eCastingType;   // 0x10
    unsigned short iAmountofEnchantment;   // 0x12
};
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    DestructibleObjectData* pData;   // 0x8
};
class BGSEquipType : public BaseFormComponent {
public:
    BGSEquipSlot* pEquipSlot;   // 0x8
};
class BGSMessageIcon : public BaseFormComponent {
public:
    TESIcon Icon;   // 0x8
};
class BGSPickupPutdownSounds : public BaseFormComponent {
public:
    BGSSoundDescriptorForm* pPickupSound;   // 0x8
    BGSSoundDescriptorForm* pPutdownSound;   // 0x10
};
class BGSBlockBashData : public BaseFormComponent {
public:
    BGSImpactDataSet* pBlockBashImpactDataSet;   // 0x8
    BGSMaterialType* pAltBlockMaterialType;   // 0x10
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    BGSKeyword** pKeywordsA;   // 0x10
    unsigned int uiNumKeywords;   // 0x18
};
class TESDescription : public BaseFormComponent {
public:
    unsigned int uiFileOffset;   // 0x8
    unsigned int uiChunkOffset;   // 0xc
    BGSLocalizedStringDL DescriptionText;   // 0x10
};
class BGSInstanceNamingRulesForm : public BaseFormComponent {
public:
    BGSInstanceNamingRules* pInstanceNamingRules;   // 0x8
};
class TESImageSpaceModifiableForm : public BaseFormComponent {
public:
    TESImageSpaceModifier* pFormImageSpaceModifying;   // 0x8
};

// src: PC_PDB_2019 BGSAimModel (Data at 0x20)
class BGSAimModel : public TESForm {
public:
    struct Data {
        float fAimModelMinConeDegrees;   // 0x0
        float fAimModelMaxConeDegrees;   // 0x4
        float fAimModelConeIncreasePerShot;   // 0x8
        float fAimModelConeDecreasePerSec;   // 0xc
        unsigned int uAimModelConeDecreaseDelayMs;   // 0x10
        float fAimModelConeSneakMultiplier;   // 0x14
        float fAimModelRecoilDiminishSpringForce;   // 0x18
        float fAimModelRecoilDiminishSightsMult;   // 0x1c
        float fAimModelRecoilMaxDegPerShot;   // 0x20
        float fAimModelRecoilMinDegPerShot;   // 0x24
        float fAimModelRecoilHipMult;   // 0x28
        unsigned int uAimModelRecoilShotsForRunaway;   // 0x2c
        float fAimModelRecoilArcDeg;   // 0x30
        float fAimModelRecoilArcRotateDeg;   // 0x34
        float fAimModelConeIronSightsMultiplier;   // 0x38
        float fAimModelBaseStability;   // 0x3c
    };
    Data AimModelData;   // 0x20
};

class BGSExplosion;

// src: PC_PDB_2019 BGSProjectileData (fields up to the one read here)
struct BGSProjectileData {
    unsigned int iFlags;   // 0x0
    float fGravity;   // 0x4
    float fSpeed;   // 0x8
    float fRange;   // 0xc
    TESObjectLIGH* pLight;   // 0x10
    TESObjectLIGH* pMuzzleFlashLight;   // 0x18
    float fExplosionProximity;   // 0x20
    float fExplosionTimer;   // 0x24
    BGSExplosion* pExplosionType;   // 0x28
};

// src: PC_PDB_2019 BGSProjectile (Data at 0xc0)
class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable, public BGSDestructibleObjectForm {
public:
    BGSProjectileData Data;   // 0xc0
    // src: reasoned name (the explosion the projectile spawns)
    BGSExplosion* GetExplosion() const { return Data.pExplosionType; }
};

// src: PC_PDB_2019 BGSExplosionData (fields up to the one read here)
struct BGSExplosionData {
    TESObjectLIGH* pLight;   // 0x0
    BGSSoundDescriptorForm* pSound1;   // 0x8
    BGSSoundDescriptorForm* pSound2;   // 0x10
    BGSImpactDataSet* pImpactDataSet;   // 0x18
    TESBoundObject* pImpactPlacedObject;   // 0x20
    BGSProjectile* pSpawnProjectile;   // 0x28
    NiPoint3 ProjectileVector;   // 0x30
    float fProjectileSpread;   // 0x3c
    unsigned int uiProjectileCount;   // 0x40
    float fForce;   // 0x44
    float fDamage;   // 0x48
    float fInnerRadius;   // 0x4c
};

// src: PC_PDB_2019 BGSExplosion (Data at 0xd8)
class BGSExplosion : public TESBoundObject, public TESFullName, public TESModel, public TESEnchantableForm, public BGSPreloadable, public TESImageSpaceModifiableForm {
public:
    BGSExplosionData Data;   // 0xd8
};

enum STAGGER_MAGNITUDE : int;
enum SOUND_LEVEL : int;
enum WEAPONHITBEHAVIOR : int;

// src: PC_PDB_2019 TESObjectWEAP (WeaponData at 0x198) with InstanceData, Data and RangedData
class TESObjectWEAP : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap, public TESIcon, public TESEnchantableForm, public BGSDestructibleObjectForm, public BGSEquipType, public BGSPreloadable, public BGSMessageIcon, public BGSPickupPutdownSounds, public BGSBlockBashData, public BGSKeywordForm, public TESDescription, public BGSInstanceNamingRulesForm {
public:
    struct RangedData {
        BGSProjectile* pOverrideProjectile;   // 0x0
        float fFireSeconds;   // 0x8
        float fFiringRumbleLeftMotorStrength;   // 0xc
        float fFiringRumbleRightMotorStrength;   // 0x10
        float fFiringRumbleDuration;   // 0x14
        float fReloadSeconds;   // 0x18
        float fBoltChargeSeconds;   // 0x1c
        float fSightedTransitionSeconds;   // 0x20
        unsigned int fRumblePeriod;   // 0x24
        int eRumblePattern;   // 0x28 (WEAPON_RUMBLE_PATTERN)
        unsigned char cNumProjectiles;   // 0x2c
    };
    struct InstanceData : public TBO_InstanceData {
        BGSSoundDescriptorForm* pAttackSound;   // 0x10
        BGSSoundDescriptorForm* pAttackSound2D;   // 0x18
        BGSSoundDescriptorForm* pAttackLoop;   // 0x20
        BGSSoundDescriptorForm* pAttackFailSound;   // 0x28
        BGSSoundDescriptorForm* pIdleSound;   // 0x30
        BGSSoundDescriptorForm* pEquipSound;   // 0x38
        BGSSoundDescriptorForm* pUnEquipSound;   // 0x40
        BGSSoundDescriptorForm* pFastEquipSound;   // 0x48
        BGSBlockBashData* pBlockBashData;   // 0x50
        BGSImpactDataSet* pImpactDataSet;   // 0x58
        TESLevItem* pNPCAddAmmoList;   // 0x60
        TESAmmo* pAmmo;   // 0x68
        BGSEquipSlot* pEquipSlot;   // 0x70
        SpellItem* pEffect;   // 0x78
        BGSKeywordForm* pKeywords;   // 0x80
        BGSAimModel* pAimModel;   // 0x88
        BGSZoomData* pZoomData;   // 0x90
        RangedData* pRangedData;   // 0x98
        BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* pEnchantments;   // 0xa0
        BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>* pMaterialSwapA;   // 0xa8
        void* pDamageTypesA;   // 0xb0 BSTArray<BSTTuple<TESForm*,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>*
        void* pActorValuesA;   // 0xb8 same type
        float fAttackSeconds;   // 0xc0
        float fReloadSpeed;   // 0xc4
        float fSpeed;   // 0xc8
        float fReach;   // 0xcc
        float fMinRange;   // 0xd0
        float fMaxRange;   // 0xd4
        float fAttackDelaySec;   // 0xd8
        float fDamageToWeaponMult;   // 0xdc
        float fOutOfRangeDamageMult;   // 0xe0
        float fSecondaryDamage;   // 0xe4
        float fCriticalChargeBonus;   // 0xe8
        float fWeight;   // 0xec
        float fSoundLevelMult;   // 0xf0
        float fAttackActionPointCost;   // 0xf4
        float fFullPowerSeconds;   // 0xf8
        float fMinPowerPerShot;   // 0xfc
        float fColorRemappingIndex;   // 0x100
        float fCriticalDamageMult;   // 0x104
        STAGGER_MAGNITUDE eStaggerValue;   // 0x108
        unsigned int uiValue;   // 0x10c
        unsigned int uiFlags;   // 0x110
        SOUND_LEVEL eSoundLevel;   // 0x114
        WEAPONHITBEHAVIOR eHitBehavior;   // 0x118
        ActorValueInfo* pSkill;   // 0x120
        ActorValueInfo* pResistance;   // 0x128
        unsigned short usAmmoCapacity;   // 0x130
    };
    struct Data : public InstanceData {
    };

    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apData) const;   // src: PC_PDB_2019 0x14034c870
    float GetShotsPerSecond(const InstanceData* apInstanceData) const;   // src: PC_PDB_2019 0x14034d0b0

    Data WeaponData;   // 0x198
};

// src: PC_PDB_2019 TESObjectREFR (TESForm first base; only the members called here; Q5 debt: flag-only copy)
class TESObjectREFR : public TESForm {
public:
    float GetModelBoundXYSize() const;   // src: PC_PDB_2019 0x1404083b0
    float GetModelBoundHeight() const;   // src: PC_PDB_2019 0x1404083d0
};

// src: PC_PDB_2019 Actor (TESObjectREFR first base; only the members called here; Q5 debt: flag-only copy)
class Actor : public TESObjectREFR {
public:
    float GetHeight() const;   // src: PC_PDB_2019 0x140d866a0
    float GetWidth() const;   // src: PC_PDB_2019 0x140d86590 (virtual in the PDB, called directly here)
};

extern SettingT<GameSettingCollection> fCombatRangedGunAccuracyExplosionRadiusMult;
extern SettingT<GameSettingCollection> fCombatRangedGunAccuracyTargetDefaultSize;
extern SettingT<GameSettingCollection> fCombatRangedGunAccuracyMinFireConeSize;
extern SettingT<GameSettingCollection> fCombatRangedGunAccuracyMinAccuracy;
extern SettingT<GameSettingCollection> fCombatRangedGunAccuracyRoFCapacityThreshold;
extern SettingT<GameSettingCollection> fCombatRangedGunAccuracyRoFThreshold;
extern SettingT<GameSettingCollection> fCombatRangedGunAccuracyRoFMult;
extern SettingT<GameSettingCollection> fCombatRangedGunAccuracyMultipleProjectileMult;
extern SettingT<GameSettingCollection> fCombatRangedGunAccuracyMinRange;

extern float DEG_1_CombatAIFormulas_Ranged;
extern const unsigned char TESObjectWEAP_ucDefaultNumProjectiles;

class CombatAIFormulas {
public:
    static float CalcRangedGunAccurateRange(Actor& arActor, TESObjectREFR* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

static __forceinline unsigned char GetNumProjectilesA(const TESObjectWEAP::InstanceData* pData, const TESObjectWEAP* pWeapon)
{
    unsigned char cNumProjectiles = TESObjectWEAP_ucDefaultNumProjectiles;
    if (pData && pData->pRangedData) cNumProjectiles = pData->pRangedData->cNumProjectiles;
    else if (pWeapon->WeaponData.pRangedData) cNumProjectiles = pWeapon->WeaponData.pRangedData->cNumProjectiles;
    return cNumProjectiles;
}

// src: PC_PDB_2019 0x1412403e0
float CombatAIFormulas::CalcRangedGunAccurateRange(Actor& arActor, TESObjectREFR* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    float fRange = FLT_MAX;
    const TESObjectWEAP::InstanceData* pInstance = static_cast<const TESObjectWEAP::InstanceData*>(arWeapon.spInstanceData.pPtr);
    const BGSAimModel* pAimModel = pInstance ? pInstance->pAimModel : static_cast<const TESObjectWEAP*>(arWeapon.pObject)->WeaponData.pAimModel;
    if (pAimModel) {
        const TESAmmo* pAmmo = pInstance ? pInstance->pAmmo : static_cast<const TESObjectWEAP*>(arWeapon.pObject)->WeaponData.pAmmo;
        const BGSProjectile* pProjectile = static_cast<const TESObjectWEAP*>(arWeapon.pObject)->GetProjectile(pAmmo, pInstance);
        const BGSExplosion* pExplosion = pProjectile ? pProjectile->GetExplosion() : 0;
        const float fExplosionSize = pExplosion ? fCombatRangedGunAccuracyExplosionRadiusMult.uValue.f * pExplosion->Data.fInnerRadius : 0.0f;   // src: reasoned (local names)

        float fTargetSize;   // src: reasoned
        if (apTarget) {
            Actor* pActor = apTarget->cFormType == 0x41 ? static_cast<Actor*>(apTarget) : 0;   // src: reasoned (0x41: the actor form type)
            if (pActor) {
                const float fHeight = pActor->GetHeight();
                fTargetSize = pActor->GetWidth();
                if (fTargetSize >= fHeight) {
                    fTargetSize = fHeight;
                }
                fTargetSize *= 0.5f;
            } else {
                const float fXYSize = apTarget->GetModelBoundXYSize();
                fTargetSize = apTarget->GetModelBoundHeight() * 0.5f;
                if (fTargetSize >= fXYSize) {
                    fTargetSize = fXYSize;
                }
            }
        } else {
            fTargetSize = fCombatRangedGunAccuracyTargetDefaultSize.uValue.f;
        }

        fTargetSize += fExplosionSize;
        const float fCone = pAimModel->AimModelData.fAimModelConeIronSightsMultiplier * pAimModel->AimModelData.fAimModelMinConeDegrees;   // src: reasoned
        fRange = fTargetSize / ((fCone > fCombatRangedGunAccuracyMinFireConeSize.uValue.f ? fCone : fCombatRangedGunAccuracyMinFireConeSize.uValue.f) * DEG_1_CombatAIFormulas_Ranged * fCombatRangedGunAccuracyMinAccuracy.uValue.f);

        pInstance = static_cast<const TESObjectWEAP::InstanceData*>(arWeapon.spInstanceData.pPtr);
        const bool bAutomatic = pInstance ? ((pInstance->uiFlags >> 15) & 1) != 0 : ((static_cast<const TESObjectWEAP*>(arWeapon.pObject)->WeaponData.uiFlags >> 15) & 1) != 0;   // src: reasoned (flag bit 15 of InstanceData::uiFlags)
        if (bAutomatic
            && (float)(pInstance ? pInstance->usAmmoCapacity : static_cast<const TESObjectWEAP*>(arWeapon.pObject)->WeaponData.usAmmoCapacity) > fCombatRangedGunAccuracyRoFCapacityThreshold.uValue.f) {
            const float fRoFThreshold = fCombatRangedGunAccuracyRoFThreshold.uValue.f;   // src: reasoned
            if (static_cast<const TESObjectWEAP*>(arWeapon.pObject)->GetShotsPerSecond(pInstance) > fRoFThreshold) {
                fRange *= fCombatRangedGunAccuracyRoFMult.uValue.f;
                goto done;
            }
        }
        if (GetNumProjectilesA(static_cast<const TESObjectWEAP::InstanceData*>(arWeapon.spInstanceData.pPtr), static_cast<const TESObjectWEAP*>(arWeapon.pObject)) > 1) {
            fRange *= fCombatRangedGunAccuracyMultipleProjectileMult.uValue.f;
        }
    }
done:
    return fRange > fCombatRangedGunAccuracyMinRange.uValue.f ? fRange : fCombatRangedGunAccuracyMinRange.uValue.f;
}
