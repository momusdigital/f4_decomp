#include "f4_common.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSimpleList.h"
#include "shared/BGSAimModel.h"
#include "shared/BGSPreloadable.h"
#include "types/BGSAttackDataMap.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSInstanceNamingRules.h"
#include "types/BGSInventoryItem.h"
#include "types/BGSKeyword.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSEquipType.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSInstanceNamingRulesForm.h"
#include "types/BGSAttackDataForm.h"

class BGSMaterialType;
class BGSPerk;
class BGSSoundDescriptorForm;
class BGSVoiceType;
class BGSZoomData;
class TESEnchantment;
class TESFaction;
class TESLevItem;
class TESObjectARMO;
class TESRace;

// src: PDB 1.10.155

enum COMBAT_WEAPON_TYPE
{
    COMBAT_WEAPON_NONE = 7
};

enum WEAPON_TYPE
{
    WEAPON_NONE = -1
};

enum BIPED_OBJECT
{
    BO_NONE = -1
};

template <>
class BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>
{
public:
    TBO_InstanceData* pPtr;
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: RTTI (form component names and bases); reasoned names for their data
class TESObject : public TESForm
{
};

namespace BGSMod
{
namespace Template
{
class Item;

class Items : public BaseFormComponent
{
    BSTArray<Item*, BSTArrayHeapAllocator> items;
};
}
}

class TESBoundObject : public TESObject
{
    NiPoint3 boundMin;
    NiPoint3 boundMax;
    BGSMod::Template::Items objectTemplate;
    BGSPreviewTransform* previewTransform;
    BGSSoundTagComponent* soundTagComponent;
};

class TESBoundAnimObject : public TESBoundObject
{
};

class TESFullName : public BaseFormComponent
{
    BSFixedString fullName;
};

class TESModel : public BaseFormComponent
{
    BSFixedString modelName;
    const void* textures;
    const void* materials;
    const void* addons;
    uint16_t numTextures;
    uint16_t numMaterials;
    uint16_t numAddons;
    uint8_t modelFlags;
};

class BGSModelMaterialSwap : public TESModel
{
    BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;
};

class TESIcon : public BaseFormComponent
{
    BSFixedString iconName;
};

class TESEnchantableForm : public BaseFormComponent
{
    TESEnchantment* enchantment;
    uint16_t enchantmentAmount;
    unsigned int castingType;
};




class BGSMessageIcon : public BaseFormComponent
{
    TESIcon messageIcon;
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
    BGSSoundDescriptorForm* pickupSound;
    BGSSoundDescriptorForm* putdownSound;
};



class TESDescription : public BaseFormComponent
{
    unsigned int fileOffset;
    unsigned int chunkOffset;
    BSFixedString description;
};


class TESAmmo : public TESBoundObject
{
};

class TESObjectWEAP : public TESBoundObject, public TESFullName, public BGSModelMaterialSwap,
                      public TESIcon, public TESEnchantableForm, public BGSDestructibleObjectForm,
                      public BGSEquipType, public BGSPreloadable, public BGSMessageIcon,
                      public BGSPickupPutdownSounds, public BGSBlockBashData, public BGSKeywordForm,
                      public TESDescription, public BGSInstanceNamingRulesForm
{
public:
    struct RangedData;

    // src: PDB 1.10.155 (InstanceData, pAmmo and eType)
    struct InstanceData : public TBO_InstanceData
    {
        BGSSoundDescriptorForm* attackSound;
        BGSSoundDescriptorForm* attackSound2D;
        BGSSoundDescriptorForm* attackLoopSound;
        BGSSoundDescriptorForm* attackFailSound;
        BGSSoundDescriptorForm* idleSound;
        BGSSoundDescriptorForm* equipSound;
        BGSSoundDescriptorForm* unequipSound;
        BGSSoundDescriptorForm* attackSoundSilenced;
        BGSSoundDescriptorForm* attackSound2DSilenced;
        BGSImpactDataSet* impactDataSet;
        TESLevItem* npcAddAmmoList;
        TESAmmo* pAmmo;
        BGSEquipSlot* equipSlot;
        SpellItem* criticalEffect;
        BGSKeywordForm* keywords;
        BGSAimModel* aimModel;
        BGSZoomData* zoomData;
        RangedData* rangedData;
        BGSModelMaterialSwap* firstPersonModel;
        BGSImpactDataSet* blockBashImpactData;
        BGSMaterialType* blockBashMaterial;
        BSTArray<void*, BSTArrayHeapAllocator>* damageTypes;
        BSTArray<void*, BSTArrayHeapAllocator>* actorValues;
        BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>* materialSwaps;
        float speed;
        float reach;
        float minRange;
        float maxRange;
        float attackDelay;
        float outOfRangeMultiplier;
        float secondaryDamage;
        float criticalChargeBonus;
        float criticalDamageMultiplier;
        float weight;
        float soundLevelMultiplier;
        float actionPointCost;
        float fullPowerSeconds;
        float minPowerPerShot;
        float fireSeconds;
        float boltChargeTime;
        float reloadSpeed;
        float attackSoundVolume;
        float sightedTransitionSeconds;
        float sneakAttackMultiplier;
        float rangeFalloff;
        float armorPenetration;
        uint32_t value;
        uint32_t flags;
        uint16_t attackDamage;
        uint16_t ammoCapacity;
        uint8_t hitBehavior;
        uint8_t soundLevel;
        uint8_t meleeAttackSpeed;
        signed char eType;
    };

    struct Data : public InstanceData
    {
    };

    COMBAT_WEAPON_TYPE GetCombatWeaponType(const InstanceData* apData) const; // src: PC_PDB_2019 0x14034ce10
    Data WeaponData; // src: PDB 1.10.155
};

class TESActorBaseData : public BaseFormComponent
{
    struct FactionRank;
    uint32_t actorFlags;
    uint16_t xpValueOffset;
    uint16_t level;
    uint16_t minLevel;
    uint16_t maxLevel;
    uint16_t disposition;
    uint16_t templateUseFlags;
    TESForm* deathItem;
    BGSVoiceType* voiceType;
    TESForm* baseTemplate;
    TESForm** templateForms;
    TESForm** copiedTemplates;
    TESForm* legendaryTemplate;
    BSTArray<FactionRank, BSTArrayHeapAllocator> factions;
    uint32_t factionFlags;
};

class TESContainer : public BaseFormComponent
{
public:
    bool HasObject(TESObject* apObject) const; // src: PC_PDB_2019 0x14014eff0

private:
    struct ContainerObject;
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

class TESSpellList : public BaseFormComponent
{
    struct SpellData;
    SpellData* spellData;
};

class TESAIForm : public BaseFormComponent
{
    struct AIDATA
    {
        uint8_t aggression;
        uint8_t confidence;
        uint8_t energy;
        uint8_t responsibility;
        uint8_t mood;
        uint8_t assistance;
        uint8_t aggroFlags;
        uint32_t aggroRadius;
        uint32_t noSlowApproachAggroRadius;
    };

    AIDATA aiData;
    BSSimpleList<TESPackage*> packageList;
};

class BGSSkinForm : public BaseFormComponent
{
    TESObjectARMO* skin;
};


class BGSPerkRankArray : public BaseFormComponent
{
    struct PerkRank;
    PerkRank* perks;
    unsigned int numPerks;
};

class BGSPropertySheet : public BaseFormComponent
{
    struct Property;
    BSTArray<Property, BSTArrayHeapAllocator>* properties;
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData, public TESContainer,
                     public TESSpellList, public TESAIForm, public TESFullName, public ActorValueOwner,
                     public BGSDestructibleObjectForm, public BGSSkinForm, public BGSKeywordForm,
                     public BGSAttackDataForm, public BGSPerkRankArray, public BGSPropertySheet
{
};

class TESRace
{
public:
    bool QCanUseWeaponType(WEAPON_TYPE aeType) const; // src: PC_PDB_2019 0x140603f90
};

class TESRaceForm : public BaseFormComponent
{
public:
    TESRace* pFormRace; // src: PDB 1.10.155
};

class TESNPC : public TESActorBase, public TESRaceForm
{
};

// src: PDB 1.10.155
namespace BSContainer
{
enum ForEachResult
{
    Stop,
    Continue,
    SkipChildren
};
}

class InventoryScoringFunctor
{
public:
    virtual ~InventoryScoringFunctor();
    virtual BSContainer::ForEachResult EvaluateObject(const BGSInventoryItem& arItem, const BGSObjectInstance& arObject);
    virtual bool ItemQualifies(const BGSObjectInstance& arObject) const = 0;

protected:
    const TESForm* pUser;
    BGSObjectInstance BestCandidate;
    unsigned int uiBestCandidateCount;
    float fBestScore;
};

class GetBestWeaponFunctor : public InventoryScoringFunctor
{
public:
    virtual bool ItemQualifies(const BGSObjectInstance& arObject) const;

private:
    COMBAT_WEAPON_TYPE eCombatWeaponType;
    WEAPON_TYPE eWeaponType;
    BIPED_OBJECT eBipedObject;
};

bool TESObjectREFR_HasObjectId(const TESObjectREFR* apReference, unsigned int aiFormID, bool abSkipRefHandleCheck);
bool Actor_CanUseWeapon(const Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, bool abInInventory);

// src: reasoned name
inline const Actor* ActorFromForm(const TESForm* apForm)
{
    return apForm->cFormType == ACHR_ID ? static_cast<const Actor*>(apForm) : nullptr;
}

// src: reasoned name
inline const TESNPC* NPCFromReference(const TESObjectREFR* apReference)
{
    if (apReference && apReference->cFormType == ACHR_ID)
        return static_cast<const TESNPC*>(apReference->data.pObjectReference);

    return nullptr;
}

// src: PC_PDB_2019 0x14042bc00
bool GetBestWeaponFunctor::ItemQualifies(const BGSObjectInstance& arObject) const
{
    if (!arObject.pObject || arObject.pObject->cFormType != WEAP_ID)
        return false;

    const BGSObjectInstanceT<TESObjectWEAP>& weapon = static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(arObject);
    const TESObjectWEAP::InstanceData* instanceData = static_cast<const TESObjectWEAP::InstanceData*>(arObject.spInstanceData.pPtr);
    TESAmmo* ammo = instanceData ? instanceData->pAmmo : static_cast<const TESObjectWEAP*>(arObject.pObject)->WeaponData.pAmmo;
    const TESObjectREFR* reference = pUser ? pUser->IsReference() : nullptr;
    // Q14: Keep the reference fallback separate from the NPC race check.
    const TESNPC* npc = pUser && pUser->cFormType == NPC__ID ? static_cast<const TESNPC*>(pUser) :
        NPCFromReference(reference);

    if (npc)
    {
        if (!npc->pFormRace->QCanUseWeaponType(
                static_cast<WEAPON_TYPE>(static_cast<const TESObjectWEAP*>(arObject.pObject)->WeaponData.eType)))
            return false;
    }

    if (eCombatWeaponType != COMBAT_WEAPON_NONE &&
        static_cast<const TESObjectWEAP*>(arObject.pObject)->GetCombatWeaponType(
            static_cast<const TESObjectWEAP::InstanceData*>(arObject.spInstanceData.pPtr)) != eCombatWeaponType)
        return false;

    if (eWeaponType != WEAPON_NONE && static_cast<const TESObjectWEAP*>(arObject.pObject)->WeaponData.eType != eWeaponType)
        return false;

    if (ammo)
    {
        bool hasAmmo;
        if (reference)
        {
            hasAmmo = TESObjectREFR_HasObjectId(reference, ammo->GetFormID(), false);
        }
        else
        {
            if (!npc)
                return false;

            hasAmmo = npc->HasObject(ammo);
        }

        if (!hasAmmo)
            return false;
    }

    // Q14: Keep the actor qualification and the cast for the call as separate expressions.
    if (pUser && ActorFromForm(pUser) && Actor_CanUseWeapon(ActorFromForm(pUser), weapon, true))
        return true;

    return false;
}
