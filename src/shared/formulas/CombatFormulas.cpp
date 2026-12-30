// Functions of shared/formulas/CombatFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "IKeywordFormBase.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "shared/BGSAimModel.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSPreloadable.h"
#include "shared/BGSLocalizedStringDL.h"
#include "Actor.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSKeyword.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSZoomData.h"
#include "types/BGSEquipSlot.h"
#include "types/DestructibleObjectData.h"
#include "types/BGSTransform.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagComponent.h"
#include "types/TESObject.h"
#include "types/TESFullName.h"
#include "types/TESModel.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/TESTexture.h"
#include "types/TESIcon.h"
#include "types/TESEnchantableForm.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSEquipType.h"
#include "types/BGSMessageIcon.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/BGSMaterialType.h"
#include "types/BGSBlockBashData.h"
#include "types/BGSKeywordForm.h"
#include "types/TESDescription.h"
#include "types/BGSInstanceNamingRules.h"
#include "types/BGSInstanceNamingRulesForm.h"
#include "types/TBO_InstanceData.h"
#include "ActorValueOwner.h"
#include "types/AimModel.h"
#include "types/CombatFormulas.h"

// @f4 0x14065f340  shared/formulas/CombatFormulas.cpp:1339
namespace ns_CombatFormulas_CalcWeaponAttacksPerSecond {
class ActorValueInfo;
class BGSProjectile;
class EnchantmentItem;
class TESAmmo;
class TESLevItem;
class SpellItem;
namespace BSResource { struct ID; }
namespace BGSTypedFormValuePair { union SharedVal; }
template<class T, class U> struct BSTTuple;
enum STAGGER_MAGNITUDE : int;
enum SOUND_LEVEL : int;
enum WEAPONHITBEHAVIOR : int;

namespace BGSMod {
namespace Template {
class Item;
class Items : public BaseFormComponent {
    BSTArray<Item*, BSTArrayHeapAllocator> uiUnknown08; // meaning unknown
};
}
}


// Layout from the PC_PDB_2019 class data for 0x14003cdc0.
class TESBoundObject : public TESObject {
    struct BOUND_DATA {
        int16_t uiUnknown00; // meaning unknown
        int16_t uiUnknown02; // meaning unknown
        int16_t uiUnknown04; // meaning unknown
        int16_t uiUnknown06; // meaning unknown
        int16_t uiUnknown08; // meaning unknown
        int16_t uiUnknown0A; // meaning unknown
    };
    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};


extern const float TESObjectWEAP_fDefaultFireSeconds;
extern const float TESObjectWEAP_fDefaultReloadSeconds;
extern SettingT<GameSettingCollection> fCombatRangedGunShotTime;
extern SettingT<GameSettingCollection> fCombatAttacksPerSecondMin;
extern SettingT<GameSettingCollection> fDispMeleeRoFHitsPerFile;
extern SettingT<GameSettingCollection> fDispRoFShotsPerFile;

class TESObjectWEAP;


template<class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apPtr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template<class T, template<class> class RefManager>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    T* pPtr;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance& arOther);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template<class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(const BGSObjectInstanceT& arOther) : BGSObjectInstance(arOther) {}
};

// Bases and instance data from the PC_PDB_2019 class data for 0x14034ce10.
class TESObjectWEAP :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSEquipType,
    public BGSPreloadable,
    public BGSMessageIcon,
    public BGSPickupPutdownSounds,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    struct RangedData {
        BGSProjectile* uiUnknown00; // meaning unknown
        float uiUnknown08; // meaning unknown
        float uiUnknown0C; // meaning unknown
        float uiUnknown10; // meaning unknown
        float uiUnknown14; // meaning unknown
        float uiUnknown18; // meaning unknown
        float uiUnknown1C; // meaning unknown
    };

    struct InstanceData : public TBO_InstanceData {
        BGSSoundDescriptorForm* pAttackSound;
        BGSSoundDescriptorForm* pAttackSound2D;
        BGSSoundDescriptorForm* pAttackLoop;
        BGSSoundDescriptorForm* pAttackFailSound;
        BGSSoundDescriptorForm* pIdleSound;
        BGSSoundDescriptorForm* pEquipSound;
        BGSSoundDescriptorForm* pUnEquipSound;
        BGSSoundDescriptorForm* pFastEquipSound;
        BGSBlockBashData* pBlockBashData;
        BGSImpactDataSet* pImpactDataSet;
        TESLevItem* pNPCAddAmmoList;
        TESAmmo* pAmmo;
        BGSEquipSlot* pEquipSlot;
        SpellItem* pEffect;
        BGSKeywordForm* pKeywords;
        BGSAimModel* pAimModel;
        BGSZoomData* pZoomData;
        RangedData* pRangedData;
        BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>* pEnchantments;
        BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>* pMaterialSwapA;
        BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>* pDamageTypesA;
        BSTArray<BSTTuple<TESForm *,BGSTypedFormValuePair::SharedVal>,BSTArrayHeapAllocator>* pActorValuesA;
        float fAttackSeconds;
        float fReloadSpeed;
        float fSpeed;
        float fReach;
        float fMinRange;
        float fMaxRange;
        float fAttackDelaySec;
        float fDamageToWeaponMult;
        float fOutOfRangeDamageMult;
        float fSecondaryDamage;
        float fCriticalChargeBonus;
        float fWeight;
        float fSoundLevelMult;
        float fAttackActionPointCost;
        float fFullPowerSeconds;
        float fMinPowerPerShot;
        float fColorRemappingIndex;
        float fCriticalDamageMult;
        STAGGER_MAGNITUDE eStaggerValue;
        unsigned int uiValue;
        unsigned int uiFlags;
        SOUND_LEVEL eSoundLevel;
        WEAPONHITBEHAVIOR eHitBehavior;
        ActorValueInfo* pSkill;
        ActorValueInfo* pResistance;
        unsigned short usAmmoCapacity;
        unsigned short usAttackDamage;
        unsigned short usRank;
        unsigned char cAccuracyBonus;
        char eType;
    };

    struct Data : public InstanceData {};
    Data WeaponData;

    float GetBoltChargeTime(const InstanceData* apData) const;
    float GetFireTime(const InstanceData* apData) const;
};

BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon(TESForm* apActorForm);

class CombatFormulas {
public:
    static float CalcWeaponAttacksPerSecond(
        TESForm* apActorForm, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

// @f4-second-body 0x140359760
float TESObjectWEAP::GetBoltChargeTime(const InstanceData* apData) const
{
    float fBoltCharge;
    if (apData && apData->pRangedData)
        fBoltCharge = apData->pRangedData->uiUnknown1C;
    else if (WeaponData.pRangedData)
        fBoltCharge = WeaponData.pRangedData->uiUnknown1C;
    else
        fBoltCharge = 0.0f;
    return fBoltCharge / (apData ? apData->fSpeed : WeaponData.fSpeed);
}

// @f4-second-body 0x140663400
float TESObjectWEAP::GetFireTime(const InstanceData* apData) const
{
    float fFireSeconds = TESObjectWEAP_fDefaultFireSeconds;
    const RangedData* pRanged =
        apData && apData->pRangedData ? apData->pRangedData : WeaponData.pRangedData;
    if (pRanged)
        fFireSeconds = pRanged->uiUnknown08;
    return fFireSeconds / (apData ? apData->fSpeed : WeaponData.fSpeed);
}

// src: PC_PDB_2019 0x14065f340
float CombatFormulas::CalcWeaponAttacksPerSecond(
    TESForm* apActorForm, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    const BGSObjectInstanceT<TESObjectWEAP> weapon(
        arWeapon.pObject ? arWeapon : GetUnarmedWeapon(apActorForm));
    const TESObjectWEAP* pWeapon = static_cast<const TESObjectWEAP*>(weapon.pObject);
    const TESObjectWEAP::InstanceData* pData =
        static_cast<const TESObjectWEAP::InstanceData*>(weapon.spInstanceData.pPtr);
    float fResult;
    const char eType = pWeapon->WeaponData.eType;
    const bool bUsesBurstTiming = eType == 7 || eType == 9;
    if (bUsesBurstTiming) {
        float fTime = (pData ? pData->fAttackSeconds : pWeapon->WeaponData.fAttackSeconds)
            / (pData ? pData->fSpeed : pWeapon->WeaponData.fSpeed);
        uint32_t uiBurst;
        if (pData ? static_cast<bool>((pData->uiFlags >> 3) & 1)
                  : static_cast<bool>((pWeapon->WeaponData.uiFlags >> 3) & 1))
            uiBurst = 1;
        else
            uiBurst = pData ? pData->usAmmoCapacity : pWeapon->WeaponData.usAmmoCapacity;
        uint32_t uiShots = 1;
        if (uiBurst > 1)
            uiShots = uiBurst;
        if (pData ? static_cast<bool>((pData->uiFlags >> 15) & 1)
                  : static_cast<bool>((pWeapon->WeaponData.uiFlags >> 15) & 1)) {
            fTime *= static_cast<float>(uiShots) / fDispRoFShotsPerFile.uValue.f;
        } else if (pData ? static_cast<bool>((pData->uiFlags >> 22) & 1)
                  : static_cast<bool>((pWeapon->WeaponData.uiFlags >> 22) & 1)) {
            const float fAttack = pData ? pData->fAttackSeconds : pWeapon->WeaponData.fAttackSeconds;
            fTime = (pWeapon->GetBoltChargeTime(pData) + fAttack) * static_cast<float>(uiBurst);
        } else {
            const float fAttackDelay = pData ? pData->fAttackDelaySec : pWeapon->WeaponData.fAttackDelaySec;
            const float fSpeed = pData ? pData->fSpeed : pWeapon->WeaponData.fSpeed;
            const float fFireTime = pWeapon->GetFireTime(pData);
            const float fAttackTime = fAttackDelay / fSpeed;
            float fDelay = fAttackTime > fFireTime ? fAttackTime : fFireTime;
            fDelay += fCombatRangedGunShotTime.uValue.f;
            if (fDelay >= fTime)
                fDelay = fTime;
            if (uiBurst != 0)
                fTime += static_cast<float>(uiBurst - 1) * fDelay;
            else
                fTime = fDelay;
        }
        fResult = 0.0f;
        float fReload;
        if (uiBurst != 0) {
            float fReloadSeconds = TESObjectWEAP_fDefaultReloadSeconds;
            const TESObjectWEAP::RangedData* pRanged =
                pData && pData->pRangedData ? pData->pRangedData : pWeapon->WeaponData.pRangedData;
            if (pRanged)
                fReloadSeconds = pRanged->uiUnknown18;
            fReload = fReloadSeconds / (pData ? pData->fReloadSpeed : pWeapon->WeaponData.fReloadSpeed);
        } else {
            fReload = 0.0f;
        }
        fTime += fReload;
        if (fTime > 0.0f)
            fResult = static_cast<float>(uiShots) / fTime;
    } else {
        float fTime = (pData ? pData->fAttackSeconds : pWeapon->WeaponData.fAttackSeconds)
            / (pData ? pData->fSpeed : pWeapon->WeaponData.fSpeed);
        if (static_cast<uint32_t>(eType + 1) <= 7
            && (pData ? static_cast<bool>((pData->uiFlags >> 15) & 1)
                      : static_cast<bool>((pWeapon->WeaponData.uiFlags >> 15) & 1)))
            fTime /= fDispMeleeRoFHitsPerFile.uValue.f;
        fResult = 0.0f;
        if (fTime > 0.0f)
            fResult = 1.0f / fTime;
    }
    return fResult > fCombatAttacksPerSecondMin.uValue.f ? fResult : fCombatAttacksPerSecondMin.uValue.f;
}
}   // namespace ns_CombatFormulas_CalcWeaponAttacksPerSecond

// @f4 0x140660010  shared/formulas/CombatFormulas.cpp:1811

struct InstanceData
{
    virtual void unk00(uint32_t flags) = 0;
    long refCount;
    uint8_t unk0c[0xfc];
    int32_t unk108;
};

struct Object
{
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0x285];
    int32_t unk2a0;
};

struct BGSObjectInstance;

void BGSObjectInstance_ctor(BGSObjectInstance* dest, const BGSObjectInstance* src);
void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* dest, Object* form, InstanceData* data);

struct BGSObjectInstance
{
    BGSObjectInstance(const BGSObjectInstance& other) { BGSObjectInstance_ctor(this, &other); }
    BGSObjectInstance(Object* form, InstanceData* data) { BGSObjectInstance_ctor_TESForm(this, form, data); }
    ~BGSObjectInstance()
    {
        InstanceData* value = data;
        if (value)
        {
            long remaining = _InterlockedDecrement((long*)&value->refCount);
            if (remaining == 0)
                value->unk00(1);
        }
    }

    Object* form;
    InstanceData* data;
};

struct AttackData
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount;
    uint8_t unk0c[0x28];
    int32_t unk34;
};

struct Object2
{
    AttackData* ptr;
};

struct AttackDataRef
{
    AttackDataRef(const Object2& other)
    {
        AttackData* value = other.ptr;
        if (value)
            _InterlockedIncrement((long*)&value->refCount);
        ptr = value;
    }
    AttackDataRef() : ptr(0) {}
    AttackDataRef(const AttackDataRef& other)
    {
        AttackData* value = other.ptr;
        if (value)
            _InterlockedIncrement((long*)&value->refCount);
        ptr = value;
    }
    ~AttackDataRef()
    {
        AttackData* value = ptr;
        if (value)
        {
            long remaining = _InterlockedDecrement((long*)&value->refCount);
            if (remaining == 0)
                value->unk08();
        }
    }

    AttackData* ptr;
};


struct Base
{
    uint8_t unk00[0x58];
};


const Object2& Actor_GetCurrentAttackData(const Actor* actor);
int32_t CombatFormulas_CalcStagger(ActorValueOwner* victim, ActorValueOwner* attacker, int32_t damage);

int32_t CombatFormulas::CalcAttackStagger(ActorValueOwner* victim, ActorValueOwner* attacker,
                      const BGSObjectInstance& weapon)
{
    Object* form = weapon.form;
    int32_t attackDamage = 0;

    BGSObjectInstance instance =
        (form != 0 && form->formType == 0x2b)
        ? BGSObjectInstance(weapon)
        : BGSObjectInstance(0, 0);

    int32_t weaponDamage = instance.form
        ? (instance.data ? instance.data->unk108 : instance.form->unk2a0)
        : 0;

    AttackDataRef attack =
        (static_cast<Actor*>(victim) != 0)
        ? AttackDataRef(Actor_GetCurrentAttackData(static_cast<Actor*>(victim)))
        : AttackDataRef();

    if (attack.ptr)
        attackDamage = attack.ptr->unk34;

    return CombatFormulas_CalcStagger(victim, attacker, weaponDamage + attackDamage);
}


// @f4 0x1406617f0  shared/formulas/CombatFormulas.cpp:2571
namespace ns_CombatFormulas_CalcWeaponPower {
struct TBO_InstanceData {
    virtual ~TBO_InstanceData();

    int32_t refCount;
    uint8_t pad0C[0xEC];
    float chargeTime;
    uint8_t padFC[0x14];
    uint32_t flags;
};

struct TESObjectWEAP {
    uint8_t pad00[0x290];
    float chargeTime;
    uint8_t pad294[0x14];
    uint32_t flags;
    uint8_t pad2AC[0x23];
    uint8_t weaponType;
};

struct BGSObjectInstance {
    TESObjectWEAP* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance() {
        TBO_InstanceData* ptr = instanceData;
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->refCount)) == 0) {
            delete ptr;
        }
    }

    float GetChargeTime() const {
        return instanceData ? instanceData->chargeTime : object->chargeTime;
    }

    bool HasChargingAttack() const {
        return (instanceData ? static_cast<uint8_t>((instanceData->flags >> 11) & 1)
                             : static_cast<uint8_t>((object->flags >> 11) & 1)) != 0;
    }
};


struct EquippedWeaponData {
    uint8_t pad00[0x20];
    AimModel* chargeState;
};

struct EquippedItem {
    uint8_t pad00[0x18];
    uint32_t equipIndex;
    uint8_t pad1C[0x04];
    EquippedWeaponData* data;
};


struct CombatModeState {
    uint8_t pad00[0x40];
    int32_t mode;
};

extern CombatModeState* BSTSingletonSDMBase_pinstanceS_VATS;
extern Actor* TESObjectREFR_pPlayerRefr;
extern uint32_t BGSEquipIndex_DEFAULT;
extern void* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;

extern BGSObjectInstance BGSObjectInstance_ctor(const EquippedItem* equippedItem);
extern int32_t Actor_GetCurrentAmmoCount(void* manager, uint32_t actionId);
extern float PlayerControls_GetRightAttackLastHeldSeconds(void* controls);
extern float PlayerControls_GetRightAttackHeldSeconds(void* controls);
extern float CombatFormulas_CalcWeaponAnimationSpeed(void* manager, const BGSObjectInstance* instance, uint32_t equipIndex);
extern float CombatFormulas_CalcArrowPower(float heldTime, float maxTime);

// Computes the normalized weapon charge progress in [0.0, 1.0].  // src: reasoned name
float GetEquippedWeaponChargeProgress(const EquippedItem* arEquippedWeapon, const Actor* arFiringActor,
                                      bool abPreviousPower) {
    float chargeProgress = 1.0f;
    BGSObjectInstance weapon = BGSObjectInstance_ctor(arEquippedWeapon);

    if (weapon.object &&
        (weapon.object->weaponType == 7 || weapon.GetChargeTime() > 0.0f) &&
        BSTSingletonSDMBase_pinstanceS_VATS->mode != 1) {
        float chargeTime = weapon.GetChargeTime();
        if (arFiringActor == TESObjectREFR_pPlayerRefr && weapon.HasChargingAttack()) {
            chargeProgress = 0.0f;
            if (Actor_GetCurrentAmmoCount(pPlayer_2, BGSEquipIndex_DEFAULT)) {
                float heldTime = abPreviousPower ? PlayerControls_GetRightAttackLastHeldSeconds(BSTSingletonSDMBase_pinstanceS_PlayerControls)
                                             : PlayerControls_GetRightAttackHeldSeconds(BSTSingletonSDMBase_pinstanceS_PlayerControls);
                if (weapon.object->weaponType == 7) {
                    float maxTime =
                        CombatFormulas_CalcWeaponAnimationSpeed(pPlayer_2, &weapon, arEquippedWeapon->equipIndex);
                    chargeProgress = CombatFormulas_CalcArrowPower(heldTime, maxTime);
                } else if (chargeTime > 0.0f) {
                    chargeProgress = heldTime / chargeTime;
                }
            }
        } else {
            AimModel* chargeState = arEquippedWeapon->data->chargeState;
            if (chargeState && chargeTime > 0.0f) {
                chargeProgress = chargeState->fLastShotDeltaMs / (chargeTime * 1000.0f);
            }
        }
    }

    return (chargeProgress > 1.0f) ? 1.0f : (chargeProgress >= 0.0f ? chargeProgress : 0.0f);
}
}   // namespace ns_CombatFormulas_CalcWeaponPower

// @f4 0x140662120  shared/formulas/CombatFormulas.cpp:1288
namespace ns_GetUnarmedWeapon {
struct TBO_InstanceData
{
    virtual void* Delete(uint32_t flags);
    volatile long refCount;     // 0x08
};

struct Handle;
void BGSObjectInstance_ctor(Handle* self, const Handle* source) throw();
void BGSObjectInstance_ctor_TESForm(Handle* self, void* key, int flags) throw();

struct Handle
{
    Handle() throw() {}
    Handle(const Handle& other) throw() { BGSObjectInstance_ctor(this, &other); }
    Handle(void* key, int flags) throw() { BGSObjectInstance_ctor_TESForm(this, key, flags); }
    ~Handle() throw()
    {
        TBO_InstanceData* p = second;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Delete(1);
    }

    void* first;                    // 0x00
    TBO_InstanceData* second;    // 0x08
};

struct Source;
void Actor_GetUnarmedWeapon(Source* source, Handle* out) throw();
extern void* pDefaultUnarmedWeapon;

Handle GetUnarmedWeapon(Source* apActorForm)
{
    Handle unarmedWeapon;
    Actor_GetUnarmedWeapon(apActorForm, &unarmedWeapon);
    return unarmedWeapon.first ? Handle(unarmedWeapon) : Handle(pDefaultUnarmedWeapon, 0);
}
}   // namespace ns_GetUnarmedWeapon

// @f4 0x140662eb0  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_54d8df1c {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class TESForm {
public:
    uint8_t auiData00[0x1A];
    uint8_t ucFormType;  // +0x1A
};

class AimModel {
public:
    uint8_t auiData00[0x3C];
    float AimModelData_fAimModelBaseStability;  // +0x3C
};

class EquippedWeaponData {
public:
    uint8_t auiData00[0x20];
    AimModel* pData20;  // +0x20
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x18];
    EquippedWeaponData* pData;  // +0x20
};

struct Unknown_Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        AimModel* pData = arItem.pData->pData20;
        if (pData) {
            float& rfValue = ***pppfValue;
            rfValue = !(rfValue >= pData->AimModelData_fAimModelBaseStability) ? rfValue : pData->AimModelData_fAimModelBaseStability;
        }
        return BSContainer::kContinue;
    }

    float*** pppfValue;
};

class AIProcess {
public:
    BSSpinLock* GetEquippedItemArrayLock() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* GetEquippedItemArray() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x140662eb0
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown_Lambda>(unsigned char aeFormType, const Unknown_Lambda& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    BSAutoLock<BSSpinLock> kAutoLock(GetEquippedItemArrayLock());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = GetEquippedItemArray();
    if (pArray) {
        for (EquippedItem& rItem : *pArray) {
            if (rItem.pObject->ucFormType == aeFormType) {
                eResult = arFunctor(rItem);
                if (eResult != BSContainer::kContinue)
                    break;
            }
        }
    }
    return eResult;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_54d8df1c

// @f4 0x142a15160  shared/formulas/CombatFormulas.cpp:276
namespace ns_init_bAutoAimBasedOnDistance {
// src: PC_PDB_2019 0x142a15160: bAutoAimBasedOnDistance. One definition, two functions: its dynamic initializer 0x142a15160 and its atexit
// destructor 0x142b92530.
SettingT<GameSettingCollection> bAutoAimBasedOnDistance("bAutoAimBasedOnDistance", false);
}   // namespace ns_init_bAutoAimBasedOnDistance

// @f4 0x142a15230  shared/formulas/CombatFormulas.cpp:647
namespace ns_init_fAICombatNoAreaEffectAllyDistance {
// src: PC_PDB_2019 0x142a15230: fAICombatNoAreaEffectAllyDistance. One definition, two functions: its dynamic initializer 0x142a15230 and its atexit
// destructor 0x142b925b0.
SettingT<GameSettingCollection> fAICombatNoAreaEffectAllyDistance("fAICombatNoAreaEffectAllyDistance", 350.0f);
}   // namespace ns_init_fAICombatNoAreaEffectAllyDistance

// @f4 0x142a15380  shared/formulas/CombatFormulas.cpp:649
namespace ns_init_fAICombatTargetUnreachablePriorityMult {
// src: PC_PDB_2019 0x142a15380: fAICombatTargetUnreachablePriorityMult. One definition, two functions: its dynamic initializer 0x142a15380 and its atexit
// destructor 0x142b92670.
SettingT<GameSettingCollection> fAICombatTargetUnreachablePriorityMult("fAICombatTargetUnreachablePriorityMult", 0.25f);
}   // namespace ns_init_fAICombatTargetUnreachablePriorityMult

// @f4 0x142a153f0  shared/formulas/CombatFormulas.cpp:617
namespace ns_init_fAICombatUnreachableTargetPriorityMult {
// src: PC_PDB_2019 0x142a153f0: fAICombatUnreachableTargetPriorityMult. One definition, two functions: its dynamic initializer 0x142a153f0 and its atexit
// destructor 0x142b926b0.
SettingT<GameSettingCollection> fAICombatUnreachableTargetPriorityMult("fAICombatUnreachableTargetPriorityMult", 0.9f);
}   // namespace ns_init_fAICombatUnreachableTargetPriorityMult

// @f4 0x142a15460  shared/formulas/CombatFormulas.cpp:88
namespace ns_init_fAIDodgeDecisionBase {
// src: PC_PDB_2019 0x142a15460: fAIDodgeDecisionBase. One definition, two functions: its dynamic initializer 0x142a15460 and its atexit
// destructor 0x142b926f0.
SettingT<GameSettingCollection> fAIDodgeDecisionBase("fAIDodgeDecisionBase", 10.0f);
}   // namespace ns_init_fAIDodgeDecisionBase

// @f4 0x142a154d0  shared/formulas/CombatFormulas.cpp:87
namespace ns_init_fAIDodgeFavorLeftRightMult {
// src: PC_PDB_2019 0x142a154d0: fAIDodgeFavorLeftRightMult. One definition, two functions: its dynamic initializer 0x142a154d0 and its atexit
// destructor 0x142b92730.
SettingT<GameSettingCollection> fAIDodgeFavorLeftRightMult("fAIDodgeFavorLeftRightMult", 2.0f);
}   // namespace ns_init_fAIDodgeFavorLeftRightMult

// @f4 0x142a15700  shared/formulas/CombatFormulas.cpp:94
namespace ns_init_fAIFaceTargetAnimationAngle {
// src: PC_PDB_2019 0x142a15700: fAIFaceTargetAnimationAngle. One definition, two functions: its dynamic initializer 0x142a15700 and its atexit
// destructor 0x142b92870.
SettingT<GameSettingCollection> fAIFaceTargetAnimationAngle("fAIFaceTargetAnimationAngle", 35.0f);
}   // namespace ns_init_fAIFaceTargetAnimationAngle

// @f4 0x142a15770  shared/formulas/CombatFormulas.cpp:82
namespace ns_init_fAIFleeConfBase {
// src: PC_PDB_2019 0x142a15770: fAIFleeConfBase. One definition, two functions: its dynamic initializer 0x142a15770 and its atexit
// destructor 0x142b928b0.
SettingT<GameSettingCollection> fAIFleeConfBase("fAIFleeConfBase", 40.0f);
}   // namespace ns_init_fAIFleeConfBase

// @f4 0x142a157e0  shared/formulas/CombatFormulas.cpp:83
namespace ns_init_fAIFleeConfMult {
// src: PC_PDB_2019 0x142a157e0: fAIFleeConfMult. One definition, two functions: its dynamic initializer 0x142a157e0 and its atexit
// destructor 0x142b928f0.
SettingT<GameSettingCollection> fAIFleeConfMult("fAIFleeConfMult", -0.5f);
}   // namespace ns_init_fAIFleeConfMult

// @f4 0x142a15850  shared/formulas/CombatFormulas.cpp:81
namespace ns_init_fAIFleeHealthMult {
// src: PC_PDB_2019 0x142a15850: fAIFleeHealthMult. One definition, two functions: its dynamic initializer 0x142a15850 and its atexit
// destructor 0x142b92930.
SettingT<GameSettingCollection> fAIFleeHealthMult("fAIFleeHealthMult", 20.0f);
}   // namespace ns_init_fAIFleeHealthMult

// @f4 0x142a158c0  shared/formulas/CombatFormulas.cpp:85
namespace ns_init_fAIFleeSuccessTimeout {
// src: PC_PDB_2019 0x142a158c0: fAIFleeSuccessTimeout. One definition, two functions: its dynamic initializer 0x142a158c0 and its atexit
// destructor 0x142b92970.
SettingT<GameSettingCollection> fAIFleeSuccessTimeout("fAIFleeSuccessTimeout", 120.0f);
}   // namespace ns_init_fAIFleeSuccessTimeout

// @f4 0x142a15930  shared/formulas/CombatFormulas.cpp:79
namespace ns_init_fAIMagicSpellMult {
// src: PC_PDB_2019 0x142a15930: fAIMagicSpellMult. One definition, two functions: its dynamic initializer 0x142a15930 and its atexit
// destructor 0x142b929b0.
SettingT<GameSettingCollection> fAIMagicSpellMult("fAIMagicSpellMult", 3.0f);
}   // namespace ns_init_fAIMagicSpellMult

// @f4 0x142a159a0  shared/formulas/CombatFormulas.cpp:655
namespace ns_init_fAIMagicTimer {
// src: PC_PDB_2019 0x142a159a0: fAIMagicTimer. One definition, two functions: its dynamic initializer 0x142a159a0 and its atexit
// destructor 0x142b929f0.
SettingT<GameSettingCollection> fAIMagicTimer("fAIMagicTimer", 3.0f);
}   // namespace ns_init_fAIMagicTimer

// @f4 0x142a15af0  shared/formulas/CombatFormulas.cpp:75
namespace ns_init_fAIMeleeWeaponMult {
// src: PC_PDB_2019 0x142a15af0: fAIMeleeWeaponMult. One definition, two functions: its dynamic initializer 0x142a15af0 and its atexit
// destructor 0x142b92ab0.
SettingT<GameSettingCollection> fAIMeleeWeaponMult("fAIMeleeWeaponMult", 2.0f);
}   // namespace ns_init_fAIMeleeWeaponMult

// @f4 0x142a15b60  shared/formulas/CombatFormulas.cpp:268
namespace ns_init_fAIPowerAttackCreatureChance {
// src: PC_PDB_2019 0x142a15b60: fAIPowerAttackCreatureChance. One definition, two functions: its dynamic initializer 0x142a15b60 and its atexit
// destructor 0x142b92af0.
SettingT<GameSettingCollection> fAIPowerAttackCreatureChance("fAIPowerAttackCreatureChance", 75.0f);
}   // namespace ns_init_fAIPowerAttackCreatureChance

// @f4 0x142a15bd0  shared/formulas/CombatFormulas.cpp:271
// src: PC_PDB_2019 0x142a15bd0: fAIPowerAttackKnockdownBonus. One definition, two functions: its dynamic initializer 0x142a15bd0 and its atexit
// destructor 0x142b92b30.
SettingT<GameSettingCollection> fAIPowerAttackKnockdownBonus("fAIPowerAttackKnockdownBonus", 15.0f);

// @f4 0x142a15c40  shared/formulas/CombatFormulas.cpp:269
namespace ns_init_fAIPowerAttackNPCChance {
// src: PC_PDB_2019 0x142a15c40: fAIPowerAttackNPCChance. One definition, two functions: its dynamic initializer 0x142a15c40 and its atexit
// destructor 0x142b92b70.
SettingT<GameSettingCollection> fAIPowerAttackNPCChance("fAIPowerAttackNPCChance", 20.0f);
}   // namespace ns_init_fAIPowerAttackNPCChance

// @f4 0x142a15cb0  shared/formulas/CombatFormulas.cpp:270
namespace ns_init_fAIPowerAttackRecoilBonus {
// src: PC_PDB_2019 0x142a15cb0: fAIPowerAttackRecoilBonus. One definition, two functions: its dynamic initializer 0x142a15cb0 and its atexit
// destructor 0x142b92bb0.
SettingT<GameSettingCollection> fAIPowerAttackRecoilBonus("fAIPowerAttackRecoilBonus", 10.0f);
}   // namespace ns_init_fAIPowerAttackRecoilBonus

// @f4 0x142a15d90  shared/formulas/CombatFormulas.cpp:78
namespace ns_init_fAIRangedWeaponMult {
// src: PC_PDB_2019 0x142a15d90: fAIRangedWeaponMult. One definition, two functions: its dynamic initializer 0x142a15d90 and its atexit
// destructor 0x142b92c30.
SettingT<GameSettingCollection> fAIRangedWeaponMult("fAIRangedWeaponMult", 5.0f);
}   // namespace ns_init_fAIRangedWeaponMult

// @f4 0x142a15e70  shared/formulas/CombatFormulas.cpp:2254
namespace ns_init_fActionPointsAttackWeaponBase {
// src: PC_PDB_2019 0x142a15e70: fActionPointsAttackWeaponBase. One definition, two functions: its dynamic initializer 0x142a15e70 and its atexit
// destructor 0x142b92cb0.
SettingT<GameSettingCollection> fActionPointsAttackWeaponBase("fActionPointsAttackWeaponBase", 7.0f);
}   // namespace ns_init_fActionPointsAttackWeaponBase

// @f4 0x142a15ee0  shared/formulas/CombatFormulas.cpp:2255
namespace ns_init_fActionPointsAttackWeaponMult {
// src: PC_PDB_2019 0x142a15ee0: fActionPointsAttackWeaponMult. One definition, two functions: its dynamic initializer 0x142a15ee0 and its atexit
// destructor 0x142b92cf0.
SettingT<GameSettingCollection> fActionPointsAttackWeaponMult("fActionPointsAttackWeaponMult", 0.1f);
}   // namespace ns_init_fActionPointsAttackWeaponMult

// @f4 0x142a161f0  shared/formulas/CombatFormulas.cpp:2341
namespace ns_init_fAimCrippleWobbleIronSightMult {
// src: PC_PDB_2019 0x142a161f0: fAimCrippleWobbleIronSightMult. One definition, two functions: its dynamic initializer 0x142a161f0 and its atexit
// destructor 0x142b92eb0.
SettingT<GameSettingCollection> fAimCrippleWobbleIronSightMult("fAimCrippleWobbleIronSightMult", 1.0f);
}   // namespace ns_init_fAimCrippleWobbleIronSightMult

// @f4 0x142a16260  shared/formulas/CombatFormulas.cpp:2339
namespace ns_init_fAimCrippleWobbleMultipleLimbs {
// src: PC_PDB_2019 0x142a16260: fAimCrippleWobbleMultipleLimbs. One definition, two functions: its dynamic initializer 0x142a16260 and its atexit
// destructor 0x142b92ef0.
SettingT<GameSettingCollection> fAimCrippleWobbleMultipleLimbs("fAimCrippleWobbleMultipleLimbs", 1.0f);
}   // namespace ns_init_fAimCrippleWobbleMultipleLimbs

// @f4 0x142a16340  shared/formulas/CombatFormulas.cpp:2338
namespace ns_init_fAimCrippleWobbleSingleLimb {
// src: PC_PDB_2019 0x142a16340: fAimCrippleWobbleSingleLimb. One definition, two functions: its dynamic initializer 0x142a16340 and its atexit
// destructor 0x142b92f70.
SettingT<GameSettingCollection> fAimCrippleWobbleSingleLimb("fAimCrippleWobbleSingleLimb", 0.5f);
}   // namespace ns_init_fAimCrippleWobbleSingleLimb

// @f4 0x142a16500  shared/formulas/CombatFormulas.cpp:899
namespace ns_init_fAimModelMaxConeMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16500: fAimModelMaxConeMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16500 and its atexit
// destructor 0x142b93070.
SettingT<GameSettingCollection> fAimModelMaxConeMultipleCrippledLimbMult("fAimModelMaxConeMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_init_fAimModelMaxConeMultipleCrippledLimbMult

// @f4 0x142a165e0  shared/formulas/CombatFormulas.cpp:897
namespace ns_init_fAimModelMinConeMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a165e0: fAimModelMinConeMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a165e0 and its atexit
// destructor 0x142b930f0.
SettingT<GameSettingCollection> fAimModelMinConeMultipleCrippledLimbMult("fAimModelMinConeMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_init_fAimModelMinConeMultipleCrippledLimbMult

// @f4 0x142a16650  shared/formulas/CombatFormulas.cpp:896
namespace ns_init_fAimModelMinConeSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16650: fAimModelMinConeSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16650 and its atexit
// destructor 0x142b93130.
SettingT<GameSettingCollection> fAimModelMinConeSingleCrippledLimbMult("fAimModelMinConeSingleCrippledLimbMult", 2.0f);
}   // namespace ns_init_fAimModelMinConeSingleCrippledLimbMult

// @f4 0x142a166c0  shared/formulas/CombatFormulas.cpp:894
namespace ns_init_fAimModelPlayerMovementIronSightsConeMult {
// src: PC_PDB_2019 0x142a166c0: fAimModelPlayerMovementIronSightsConeMult. One definition, two functions: its dynamic initializer 0x142a166c0 and its atexit
// destructor 0x142b93170.
SettingT<GameSettingCollection> fAimModelPlayerMovementIronSightsConeMult("fAimModelPlayerMovementIronSightsConeMult", 0.0f);
}   // namespace ns_init_fAimModelPlayerMovementIronSightsConeMult

// @f4 0x142a16730  shared/formulas/CombatFormulas.cpp:903
namespace ns_init_fAimModelRecoilArcDegMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16730: fAimModelRecoilArcDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16730 and its atexit
// destructor 0x142b931b0.
SettingT<GameSettingCollection> fAimModelRecoilArcDegMultipleCrippledLimbMult("fAimModelRecoilArcDegMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_init_fAimModelRecoilArcDegMultipleCrippledLimbMult

// @f4 0x142a167a0  shared/formulas/CombatFormulas.cpp:902
namespace ns_init_fAimModelRecoilArcDegSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a167a0: fAimModelRecoilArcDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a167a0 and its atexit
// destructor 0x142b931f0.
SettingT<GameSettingCollection> fAimModelRecoilArcDegSingleCrippledLimbMult("fAimModelRecoilArcDegSingleCrippledLimbMult", 2.0f);
}   // namespace ns_init_fAimModelRecoilArcDegSingleCrippledLimbMult

// @f4 0x142a16810  shared/formulas/CombatFormulas.cpp:907
namespace ns_init_fAimModelRecoilMaxDegMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16810: fAimModelRecoilMaxDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16810 and its atexit
// destructor 0x142b93230.
SettingT<GameSettingCollection> fAimModelRecoilMaxDegMultipleCrippledLimbMult("fAimModelRecoilMaxDegMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_init_fAimModelRecoilMaxDegMultipleCrippledLimbMult

// @f4 0x142a16880  shared/formulas/CombatFormulas.cpp:906
// src: PC_PDB_2019 0x142a16880: fAimModelRecoilMaxDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16880 and its atexit
// destructor 0x142b93270.
SettingT<GameSettingCollection> fAimModelRecoilMaxDegSingleCrippledLimbMult("fAimModelRecoilMaxDegSingleCrippledLimbMult", 2.0f);

// @f4 0x142a168f0  shared/formulas/CombatFormulas.cpp:905
namespace ns_init_fAimModelRecoilMinDegMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a168f0: fAimModelRecoilMinDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a168f0 and its atexit
// destructor 0x142b932b0.
SettingT<GameSettingCollection> fAimModelRecoilMinDegMultipleCrippledLimbMult("fAimModelRecoilMinDegMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_init_fAimModelRecoilMinDegMultipleCrippledLimbMult

// @f4 0x142a16960  shared/formulas/CombatFormulas.cpp:904
namespace ns_init_fAimModelRecoilMinDegSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16960: fAimModelRecoilMinDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16960 and its atexit
// destructor 0x142b932f0.
SettingT<GameSettingCollection> fAimModelRecoilMinDegSingleCrippledLimbMult("fAimModelRecoilMinDegSingleCrippledLimbMult", 2.0f);
}   // namespace ns_init_fAimModelRecoilMinDegSingleCrippledLimbMult

// @f4 0x142a169d0  shared/formulas/CombatFormulas.cpp:2330
namespace ns_init_fAimStabilityCrippledArmPenalty {
// src: PC_PDB_2019 0x142a169d0: fAimStabilityCrippledArmPenalty. One definition, two functions: its dynamic initializer 0x142a169d0 and its atexit
// destructor 0x142b93330.
SettingT<GameSettingCollection> fAimStabilityCrippledArmPenalty("fAimStabilityCrippledArmPenalty", -0.2f);
}   // namespace ns_init_fAimStabilityCrippledArmPenalty

// @f4 0x142a16a40  shared/formulas/CombatFormulas.cpp:2333
// src: PC_PDB_2019 0x142a16a40: fAimStabilityCrouchedScopeMult. One definition, two functions: its dynamic initializer 0x142a16a40 and its atexit
// destructor 0x142b93370.
SettingT<GameSettingCollection> fAimStabilityCrouchedScopeMult("fAimStabilityCrouchedScopeMult", 1.0f);

// @f4 0x142a16ab0  shared/formulas/CombatFormulas.cpp:2336
// src: PC_PDB_2019 0x142a16ab0: fAimStabilityHoldBreathSpeed. One definition, two functions: its dynamic initializer 0x142a16ab0 and its atexit
// destructor 0x142b933b0.
SettingT<GameSettingCollection> fAimStabilityHoldBreathSpeed("fAimStabilityHoldBreathSpeed", 1.33f);

// @f4 0x142a17da0  shared/formulas/CombatFormulas.cpp:1761
// src: PC_PDB_2019 0x142a17da0: fBlockWeaponBase. One definition, two functions: its dynamic initializer 0x142a17da0 and its atexit
// destructor 0x142b93e70.
SettingT<GameSettingCollection> fBlockWeaponBase("fBlockWeaponBase", 0.05f);

// @f4 0x142a180b0  shared/formulas/CombatFormulas.cpp:694
// src: PC_PDB_2019 0x142a180b0: fBloodSplatterFadeStart. One definition, two functions: its dynamic initializer 0x142a180b0 and its atexit
// destructor 0x142b94030.
SettingT<GameSettingCollection> fBloodSplatterFadeStart("fBloodSplatterFadeStart", 0.8f);

// @f4 0x142a18120  shared/formulas/CombatFormulas.cpp:704
// src: PC_PDB_2019 0x142a18120: fBloodSplatterFlareMult. One definition, two functions: its dynamic initializer 0x142a18120 and its atexit
// destructor 0x142b94070.
SettingT<GameSettingCollection> fBloodSplatterFlareMult("fBloodSplatterFlareMult", 1.0f);

// @f4 0x142a18190  shared/formulas/CombatFormulas.cpp:702
// src: PC_PDB_2019 0x142a18190: fBloodSplatterFlareOffsetScale. One definition, two functions: its dynamic initializer 0x142a18190 and its atexit
// destructor 0x142b940b0.
SettingT<GameSettingCollection> fBloodSplatterFlareOffsetScale("fBloodSplatterFlareOffsetScale", 0.43f);

// @f4 0x142a18200  shared/formulas/CombatFormulas.cpp:703
// src: PC_PDB_2019 0x142a18200: fBloodSplatterFlareSize. One definition, two functions: its dynamic initializer 0x142a18200 and its atexit
// destructor 0x142b940f0.
SettingT<GameSettingCollection> fBloodSplatterFlareSize("fBloodSplatterFlareSize", 0.065f);

// @f4 0x142a18270  shared/formulas/CombatFormulas.cpp:700
// src: PC_PDB_2019 0x142a18270: fBloodSplatterMaxOpacity2. One definition, two functions: its dynamic initializer 0x142a18270 and its atexit
// destructor 0x142b94130.
SettingT<GameSettingCollection> fBloodSplatterMaxOpacity2("fBloodSplatterMaxOpacity2", 1.0f);

// @f4 0x142a182e0  shared/formulas/CombatFormulas.cpp:698
// src: PC_PDB_2019 0x142a182e0: fBloodSplatterMaxOpacity. One definition, two functions: its dynamic initializer 0x142a182e0 and its atexit
// destructor 0x142b94170.
SettingT<GameSettingCollection> fBloodSplatterMaxOpacity("fBloodSplatterMaxOpacity", 1.0f);

// @f4 0x142a18350  shared/formulas/CombatFormulas.cpp:696
// src: PC_PDB_2019 0x142a18350: fBloodSplatterMaxSize. One definition, two functions: its dynamic initializer 0x142a18350 and its atexit
// destructor 0x142b941b0.
SettingT<GameSettingCollection> fBloodSplatterMaxSize("fBloodSplatterMaxSize", 0.125f);

// @f4 0x142a183c0  shared/formulas/CombatFormulas.cpp:699
// src: PC_PDB_2019 0x142a183c0: fBloodSplatterMinOpacity2. One definition, two functions: its dynamic initializer 0x142a183c0 and its atexit
// destructor 0x142b941f0.
SettingT<GameSettingCollection> fBloodSplatterMinOpacity2("fBloodSplatterMinOpacity2", 0.1f);

// @f4 0x142a18430  shared/formulas/CombatFormulas.cpp:697
// src: PC_PDB_2019 0x142a18430: fBloodSplatterMinOpacity. One definition, two functions: its dynamic initializer 0x142a18430 and its atexit
// destructor 0x142b94230.
SettingT<GameSettingCollection> fBloodSplatterMinOpacity("fBloodSplatterMinOpacity", 0.1f);

// @f4 0x142a184a0  shared/formulas/CombatFormulas.cpp:695
// src: PC_PDB_2019 0x142a184a0: fBloodSplatterMinSize. One definition, two functions: its dynamic initializer 0x142a184a0 and its atexit
// destructor 0x142b94270.
SettingT<GameSettingCollection> fBloodSplatterMinSize("fBloodSplatterMinSize", 0.025f);

// @f4 0x142a18510  shared/formulas/CombatFormulas.cpp:701
// src: PC_PDB_2019 0x142a18510: fBloodSplatterOpacityChance. One definition, two functions: its dynamic initializer 0x142a18510 and its atexit
// destructor 0x142b942b0.
SettingT<GameSettingCollection> fBloodSplatterOpacityChance("fBloodSplatterOpacityChance", 0.8f);

// @f4 0x142a18580  shared/formulas/CombatFormulas.cpp:814
// src: PC_PDB_2019 0x142a18580: fBowDrawTime. One definition, two functions: its dynamic initializer 0x142a18580 and its atexit
// destructor 0x142b942f0.
SettingT<GameSettingCollection> fBowDrawTime("fBowDrawTime", 1.6667f);

// @f4 0x142a18740  shared/formulas/CombatFormulas.cpp:485
// src: PC_PDB_2019 0x142a18740: fCombatAccuracyGroupMultMax. One definition, two functions: its dynamic initializer 0x142a18740 and its atexit
// destructor 0x142b943f0.
SettingT<GameSettingCollection> fCombatAccuracyGroupMultMax("fCombatAccuracyGroupMultMax", 1.0f);

// @f4 0x142a18820  shared/formulas/CombatFormulas.cpp:487
// src: PC_PDB_2019 0x142a18820: fCombatAccuracyTargetLostMult. One definition, two functions: its dynamic initializer 0x142a18820 and its atexit
// destructor 0x142b94470.
SettingT<GameSettingCollection> fCombatAccuracyTargetLostMult("fCombatAccuracyTargetLostMult", 0.0f);

// @f4 0x142a18890  shared/formulas/CombatFormulas.cpp:98
// src: PC_PDB_2019 0x142a18890: fCombatActiveCombatantAttackRangeDistance. One definition, two functions: its dynamic initializer 0x142a18890 and its atexit
// destructor 0x142b944b0.
SettingT<GameSettingCollection> fCombatActiveCombatantAttackRangeDistance("fCombatActiveCombatantAttackRangeDistance", 512.0f);

// @f4 0x142a18900  shared/formulas/CombatFormulas.cpp:97
// src: PC_PDB_2019 0x142a18900: fCombatActiveCombatantLastSeenTime. One definition, two functions: its dynamic initializer 0x142a18900 and its atexit
// destructor 0x142b944f0.
SettingT<GameSettingCollection> fCombatActiveCombatantLastSeenTime("fCombatActiveCombatantLastSeenTime", 5.0f);

// @f4 0x142a18970  shared/formulas/CombatFormulas.cpp:504
// src: PC_PDB_2019 0x142a18970: fCombatAdvanceNormalAttackChance. One definition, two functions: its dynamic initializer 0x142a18970 and its atexit
// destructor 0x142b94530.
SettingT<GameSettingCollection> fCombatAdvanceNormalAttackChance("fCombatAdvanceNormalAttackChance", 0.0f);

// @f4 0x142a189e0  shared/formulas/CombatFormulas.cpp:884
namespace ns_init_fCombatAttacksPerSecondMin {
// src: PC_PDB_2019 0x142a189e0: fCombatAttacksPerSecondMin. One definition, two functions: its dynamic initializer 0x142a189e0 and its atexit
// destructor 0x142b94570.
SettingT<GameSettingCollection> fCombatAttacksPerSecondMin("fCombatAttacksPerSecondMin", 0.001f);
}   // namespace ns_init_fCombatAttacksPerSecondMin

// @f4 0x142a18a50  shared/formulas/CombatFormulas.cpp:111
// src: PC_PDB_2019 0x142a18a50: fCombatAvoidThreatsChance. One definition, two functions: its dynamic initializer 0x142a18a50 and its atexit
// destructor 0x142b945b0.
SettingT<GameSettingCollection> fCombatAvoidThreatsChance("fCombatAvoidThreatsChance", 0.5f);

// @f4 0x142a18ac0  shared/formulas/CombatFormulas.cpp:357
// src: PC_PDB_2019 0x142a18ac0: fCombatBashReach. One definition, two functions: its dynamic initializer 0x142a18ac0 and its atexit
// destructor 0x142b945f0.
SettingT<GameSettingCollection> fCombatBashReach("fCombatBashReach", 128.0f);

// @f4 0x142a18ba0  shared/formulas/CombatFormulas.cpp:883
// src: PC_PDB_2019 0x142a18ba0: fCombatBoundWeaponDPSBonus. One definition, two functions: its dynamic initializer 0x142a18ba0 and its atexit
// destructor 0x142b94670.
SettingT<GameSettingCollection> fCombatBoundWeaponDPSBonus("fCombatBoundWeaponDPSBonus", 100000.0f);

// @f4 0x142a18c10  shared/formulas/CombatFormulas.cpp:643
// src: PC_PDB_2019 0x142a18c10: fCombatBuffMaxTimer. One definition, two functions: its dynamic initializer 0x142a18c10 and its atexit
// destructor 0x142b946b0.
SettingT<GameSettingCollection> fCombatBuffMaxTimer("fCombatBuffMaxTimer", 6.0f);

// @f4 0x142a18c80  shared/formulas/CombatFormulas.cpp:642
// src: PC_PDB_2019 0x142a18c80: fCombatBuffStandoffTimer. One definition, two functions: its dynamic initializer 0x142a18c80 and its atexit
// destructor 0x142b946f0.
SettingT<GameSettingCollection> fCombatBuffStandoffTimer("fCombatBuffStandoffTimer", 3.0f);

// @f4 0x142a18f20  shared/formulas/CombatFormulas.cpp:159
// src: PC_PDB_2019 0x142a18f20: fCombatCurrentWeaponAbsoluteMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a18f20 and its atexit
// destructor 0x142b94870.
SettingT<GameSettingCollection> fCombatCurrentWeaponAbsoluteMaxRangeMult("fCombatCurrentWeaponAbsoluteMaxRangeMult", 1.5f);

// @f4 0x142a190e0  shared/formulas/CombatFormulas.cpp:730
// src: PC_PDB_2019 0x142a190e0: fCombatDamageMeleeCrippledSingleMult. One definition, two functions: its dynamic initializer 0x142a190e0 and its atexit
// destructor 0x142b94970.
SettingT<GameSettingCollection> fCombatDamageMeleeCrippledSingleMult("fCombatDamageMeleeCrippledSingleMult", 0.67f);

// @f4 0x142a19150  shared/formulas/CombatFormulas.cpp:842
// src: PC_PDB_2019 0x142a19150: fCombatDamageScale. One definition, two functions: its dynamic initializer 0x142a19150 and its atexit
// destructor 0x142b949b0.
SettingT<GameSettingCollection> fCombatDamageScale("fCombatDamageScale", 0.5f);

// @f4 0x142a191c0  shared/formulas/CombatFormulas.cpp:494
// src: PC_PDB_2019 0x142a191c0: fCombatDeadActorHitConeMult. One definition, two functions: its dynamic initializer 0x142a191c0 and its atexit
// destructor 0x142b949f0.
SettingT<GameSettingCollection> fCombatDeadActorHitConeMult("fCombatDeadActorHitConeMult", 2.0f);

// @f4 0x142a19230  shared/formulas/CombatFormulas.cpp:217
// src: PC_PDB_2019 0x142a19230: fCombatDetectionDialogueGlobalElapsedTime. One definition, two functions: its dynamic initializer 0x142a19230 and its atexit
// destructor 0x142b94a30.
SettingT<GameSettingCollection> fCombatDetectionDialogueGlobalElapsedTime("fCombatDetectionDialogueGlobalElapsedTime", 1.0f);

// @f4 0x142a192a0  shared/formulas/CombatFormulas.cpp:216
// src: PC_PDB_2019 0x142a192a0: fCombatDetectionDialogueIdleMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a192a0 and its atexit
// destructor 0x142b94a70.
SettingT<GameSettingCollection> fCombatDetectionDialogueIdleMaxElapsedTime("fCombatDetectionDialogueIdleMaxElapsedTime", 10.0f);

// @f4 0x142a19310  shared/formulas/CombatFormulas.cpp:215
// src: PC_PDB_2019 0x142a19310: fCombatDetectionDialogueIdleMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19310 and its atexit
// destructor 0x142b94ab0.
SettingT<GameSettingCollection> fCombatDetectionDialogueIdleMinElapsedTime("fCombatDetectionDialogueIdleMinElapsedTime", 3.0f);

// @f4 0x142a194d0  shared/formulas/CombatFormulas.cpp:230
// src: PC_PDB_2019 0x142a194d0: fCombatDialogueAllyKilledDistanceMult. One definition, two functions: its dynamic initializer 0x142a194d0 and its atexit
// destructor 0x142b94bb0.
SettingT<GameSettingCollection> fCombatDialogueAllyKilledDistanceMult("fCombatDialogueAllyKilledDistanceMult", 0.75f);

// @f4 0x142a19620  shared/formulas/CombatFormulas.cpp:220
// src: PC_PDB_2019 0x142a19620: fCombatDialogueAttackDistanceMult. One definition, two functions: its dynamic initializer 0x142a19620 and its atexit
// destructor 0x142b94c70.
SettingT<GameSettingCollection> fCombatDialogueAttackDistanceMult("fCombatDialogueAttackDistanceMult", 0.33f);

// @f4 0x142a197e0  shared/formulas/CombatFormulas.cpp:206
// src: PC_PDB_2019 0x142a197e0: fCombatDialogueAvoidThreatMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a197e0 and its atexit
// destructor 0x142b94d70.
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatMaxElapsedTime("fCombatDialogueAvoidThreatMaxElapsedTime", 5.0f);

// @f4 0x142a19850  shared/formulas/CombatFormulas.cpp:205
// src: PC_PDB_2019 0x142a19850: fCombatDialogueAvoidThreatMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19850 and its atexit
// destructor 0x142b94db0.
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatMinElapsedTime("fCombatDialogueAvoidThreatMinElapsedTime", 3.0f);

// @f4 0x142a198c0  shared/formulas/CombatFormulas.cpp:222
// src: PC_PDB_2019 0x142a198c0: fCombatDialogueBashDistanceMult. One definition, two functions: its dynamic initializer 0x142a198c0 and its atexit
// destructor 0x142b94df0.
SettingT<GameSettingCollection> fCombatDialogueBashDistanceMult("fCombatDialogueBashDistanceMult", 0.33f);

// @f4 0x142a199a0  shared/formulas/CombatFormulas.cpp:203
// src: PC_PDB_2019 0x142a199a0: fCombatDialogueBleedOutMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a199a0 and its atexit
// destructor 0x142b94e70.
SettingT<GameSettingCollection> fCombatDialogueBleedOutMinElapsedTime("fCombatDialogueBleedOutMinElapsedTime", 1.0f);

// @f4 0x142a19a80  shared/formulas/CombatFormulas.cpp:228
// src: PC_PDB_2019 0x142a19a80: fCombatDialogueBlockDistanceMult. One definition, two functions: its dynamic initializer 0x142a19a80 and its atexit
// destructor 0x142b94ef0.
SettingT<GameSettingCollection> fCombatDialogueBlockDistanceMult("fCombatDialogueBlockDistanceMult", 0.33f);

// @f4 0x142a19b60  shared/formulas/CombatFormulas.cpp:224
// src: PC_PDB_2019 0x142a19b60: fCombatDialogueFleeDistanceMult. One definition, two functions: its dynamic initializer 0x142a19b60 and its atexit
// destructor 0x142b94f70.
SettingT<GameSettingCollection> fCombatDialogueFleeDistanceMult("fCombatDialogueFleeDistanceMult", 1.0f);

// @f4 0x142a19bd0  shared/formulas/CombatFormulas.cpp:208
// src: PC_PDB_2019 0x142a19bd0: fCombatDialogueFleeMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19bd0 and its atexit
// destructor 0x142b94fb0.
SettingT<GameSettingCollection> fCombatDialogueFleeMaxElapsedTime("fCombatDialogueFleeMaxElapsedTime", 5.0f);

// @f4 0x142a19c40  shared/formulas/CombatFormulas.cpp:207
// src: PC_PDB_2019 0x142a19c40: fCombatDialogueFleeMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19c40 and its atexit
// destructor 0x142b94ff0.
SettingT<GameSettingCollection> fCombatDialogueFleeMinElapsedTime("fCombatDialogueFleeMinElapsedTime", 3.0f);

// @f4 0x142a19cb0  shared/formulas/CombatFormulas.cpp:223
// src: PC_PDB_2019 0x142a19cb0: fCombatDialogueHitDistanceMult. One definition, two functions: its dynamic initializer 0x142a19cb0 and its atexit
// destructor 0x142b95030.
SettingT<GameSettingCollection> fCombatDialogueHitDistanceMult("fCombatDialogueHitDistanceMult", 0.5f);

// @f4 0x142a19d20  shared/formulas/CombatFormulas.cpp:221
// src: PC_PDB_2019 0x142a19d20: fCombatDialoguePowerAttackDistanceMult. One definition, two functions: its dynamic initializer 0x142a19d20 and its atexit
// destructor 0x142b95070.
SettingT<GameSettingCollection> fCombatDialoguePowerAttackDistanceMult("fCombatDialoguePowerAttackDistanceMult", 0.5f);

// @f4 0x142a19e00  shared/formulas/CombatFormulas.cpp:212
// src: PC_PDB_2019 0x142a19e00: fCombatDialogueStandardMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19e00 and its atexit
// destructor 0x142b950f0.
SettingT<GameSettingCollection> fCombatDialogueStandardMaxElapsedTime("fCombatDialogueStandardMaxElapsedTime", 5.0f);

// @f4 0x142a19e70  shared/formulas/CombatFormulas.cpp:211
// src: PC_PDB_2019 0x142a19e70: fCombatDialogueStandardMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19e70 and its atexit
// destructor 0x142b95130.
SettingT<GameSettingCollection> fCombatDialogueStandardMinElapsedTime("fCombatDialogueStandardMinElapsedTime", 3.0f);

// @f4 0x142a19ee0  shared/formulas/CombatFormulas.cpp:229
// src: PC_PDB_2019 0x142a19ee0: fCombatDialogueTauntDistanceMult. One definition, two functions: its dynamic initializer 0x142a19ee0 and its atexit
// destructor 0x142b95170.
SettingT<GameSettingCollection> fCombatDialogueTauntDistanceMult("fCombatDialogueTauntDistanceMult", 0.75f);

// @f4 0x142a19f50  shared/formulas/CombatFormulas.cpp:200
// src: PC_PDB_2019 0x142a19f50: fCombatDialogueTauntMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19f50 and its atexit
// destructor 0x142b951b0.
SettingT<GameSettingCollection> fCombatDialogueTauntMaxElapsedTime("fCombatDialogueTauntMaxElapsedTime", 10.0f);

// @f4 0x142a19fc0  shared/formulas/CombatFormulas.cpp:202
// src: PC_PDB_2019 0x142a19fc0: fCombatDialogueTauntMaxRetryTime. One definition, two functions: its dynamic initializer 0x142a19fc0 and its atexit
// destructor 0x142b951f0.
SettingT<GameSettingCollection> fCombatDialogueTauntMaxRetryTime("fCombatDialogueTauntMaxRetryTime", 1.0f);

// @f4 0x142a1a030  shared/formulas/CombatFormulas.cpp:199
// src: PC_PDB_2019 0x142a1a030: fCombatDialogueTauntMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a1a030 and its atexit
// destructor 0x142b95230.
SettingT<GameSettingCollection> fCombatDialogueTauntMinElapsedTime("fCombatDialogueTauntMinElapsedTime", 3.0f);

// @f4 0x142a1a0a0  shared/formulas/CombatFormulas.cpp:201
// src: PC_PDB_2019 0x142a1a0a0: fCombatDialogueTauntMinRetryTime. One definition, two functions: its dynamic initializer 0x142a1a0a0 and its atexit
// destructor 0x142b95270.
SettingT<GameSettingCollection> fCombatDialogueTauntMinRetryTime("fCombatDialogueTauntMinRetryTime", 0.25f);

// @f4 0x142a1b5a0  shared/formulas/CombatFormulas.cpp:242
// src: PC_PDB_2019 0x142a1b5a0: fCombatMusicGroupThreatRatioMin. One definition, two functions: its dynamic initializer 0x142a1b5a0 and its atexit
// destructor 0x142b95e70.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMin("fCombatMusicGroupThreatRatioMin", 0.5f);

// @f4 0x142a1b610  shared/formulas/CombatFormulas.cpp:241
// src: PC_PDB_2019 0x142a1b610: fCombatMusicGroupThreatRatioTimer. One definition, two functions: its dynamic initializer 0x142a1b610 and its atexit
// destructor 0x142b95eb0.
SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioTimer("fCombatMusicGroupThreatRatioTimer", 1.0f);

// @f4 0x142a1b680  shared/formulas/CombatFormulas.cpp:238
// src: PC_PDB_2019 0x142a1b680: fCombatMusicNearCombatInnerRadius. One definition, two functions: its dynamic initializer 0x142a1b680 and its atexit
// destructor 0x142b95ef0.
SettingT<GameSettingCollection> fCombatMusicNearCombatInnerRadius("fCombatMusicNearCombatInnerRadius", 2500.0f);

// @f4 0x142a1b6f0  shared/formulas/CombatFormulas.cpp:239
// src: PC_PDB_2019 0x142a1b6f0: fCombatMusicNearCombatOuterRadius. One definition, two functions: its dynamic initializer 0x142a1b6f0 and its atexit
// destructor 0x142b95f30.
SettingT<GameSettingCollection> fCombatMusicNearCombatOuterRadius("fCombatMusicNearCombatOuterRadius", 3500.0f);

// @f4 0x142a1b760  shared/formulas/CombatFormulas.cpp:245
// src: PC_PDB_2019 0x142a1b760: fCombatMusicPlayerCombatStrengthCap. One definition, two functions: its dynamic initializer 0x142a1b760 and its atexit
// destructor 0x142b95f70.
SettingT<GameSettingCollection> fCombatMusicPlayerCombatStrengthCap("fCombatMusicPlayerCombatStrengthCap", 35000.0f);

// @f4 0x142a1b7d0  shared/formulas/CombatFormulas.cpp:244
// src: PC_PDB_2019 0x142a1b7d0: fCombatMusicPlayerNearStrengthMult. One definition, two functions: its dynamic initializer 0x142a1b7d0 and its atexit
// destructor 0x142b95fb0.
SettingT<GameSettingCollection> fCombatMusicPlayerNearStrengthMult("fCombatMusicPlayerNearStrengthMult", 1.0f);

// @f4 0x142a1b8b0  shared/formulas/CombatFormulas.cpp:237
// src: PC_PDB_2019 0x142a1b8b0: fCombatMusicStopTime. One definition, two functions: its dynamic initializer 0x142a1b8b0 and its atexit
// destructor 0x142b96030.
SettingT<GameSettingCollection> fCombatMusicStopTime("fCombatMusicStopTime", 5.0f);

// @f4 0x142a1b920  shared/formulas/CombatFormulas.cpp:236
// src: PC_PDB_2019 0x142a1b920: fCombatMusicUpdateTime. One definition, two functions: its dynamic initializer 0x142a1b920 and its atexit
// destructor 0x142b96070.
SettingT<GameSettingCollection> fCombatMusicUpdateTime("fCombatMusicUpdateTime", 1.0f);

// @f4 0x142a1b990  shared/formulas/CombatFormulas.cpp:166
// src: PC_PDB_2019 0x142a1b990: fCombatPathingLookAheadDelta. One definition, two functions: its dynamic initializer 0x142a1b990 and its atexit
// destructor 0x142b960b0.
SettingT<GameSettingCollection> fCombatPathingLookAheadDelta("fCombatPathingLookAheadDelta", 0.5f);

// @f4 0x142a1ba00  shared/formulas/CombatFormulas.cpp:888
// src: PC_PDB_2019 0x142a1ba00: fCombatPlayerBleedoutHealthDamageMult. One definition, two functions: its dynamic initializer 0x142a1ba00 and its atexit
// destructor 0x142b960f0.
SettingT<GameSettingCollection> fCombatPlayerBleedoutHealthDamageMult("fCombatPlayerBleedoutHealthDamageMult", 1.0f);

// @f4 0x142a1bb50  shared/formulas/CombatFormulas.cpp:954
// src: PC_PDB_2019 0x142a1bb50: fCombatPredictDamageExplosionAltDistance. One definition, two functions: its dynamic initializer 0x142a1bb50 and its atexit
// destructor 0x142b961b0.
SettingT<GameSettingCollection> fCombatPredictDamageExplosionAltDistance("fCombatPredictDamageExplosionAltDistance", 192.0f);

// @f4 0x142a1bbc0  shared/formulas/CombatFormulas.cpp:953
// src: PC_PDB_2019 0x142a1bbc0: fCombatPredictDamageExplosionDistance. One definition, two functions: its dynamic initializer 0x142a1bbc0 and its atexit
// destructor 0x142b961f0.
SettingT<GameSettingCollection> fCombatPredictDamageExplosionDistance("fCombatPredictDamageExplosionDistance", 64.0f);

// @f4 0x142a1bc30  shared/formulas/CombatFormulas.cpp:160
// src: PC_PDB_2019 0x142a1bc30: fCombatProjectileMaxRangeOptimalMult. One definition, two functions: its dynamic initializer 0x142a1bc30 and its atexit
// destructor 0x142b96230.
SettingT<GameSettingCollection> fCombatProjectileMaxRangeOptimalMult("fCombatProjectileMaxRangeOptimalMult", 0.85f);

// @f4 0x142a1bca0  shared/formulas/CombatFormulas.cpp:191
// src: PC_PDB_2019 0x142a1bca0: fCombatRadiusMinMult. One definition, two functions: its dynamic initializer 0x142a1bca0 and its atexit
// destructor 0x142b96270.
SettingT<GameSettingCollection> fCombatRadiusMinMult("fCombatRadiusMinMult", 0.9f);

// @f4 0x142a1bd10  shared/formulas/CombatFormulas.cpp:644
// src: PC_PDB_2019 0x142a1bd10: fCombatRangedStandoffTimer. One definition, two functions: its dynamic initializer 0x142a1bd10 and its atexit
// destructor 0x142b962b0.
SettingT<GameSettingCollection> fCombatRangedStandoffTimer("fCombatRangedStandoffTimer", 6.0f);

// @f4 0x142a1bd80  shared/formulas/CombatFormulas.cpp:841
// src: PC_PDB_2019 0x142a1bd80: fCombatRelativeDamageMod. One definition, two functions: its dynamic initializer 0x142a1bd80 and its atexit
// destructor 0x142b962f0.
SettingT<GameSettingCollection> fCombatRelativeDamageMod("fCombatRelativeDamageMod", 100.0f);

// @f4 0x142a1bdf0  shared/formulas/CombatFormulas.cpp:725
// src: PC_PDB_2019 0x142a1bdf0: fCombatSneakAttackBonusMult. One definition, two functions: its dynamic initializer 0x142a1bdf0 and its atexit
// destructor 0x142b96330.
SettingT<GameSettingCollection> fCombatSneakAttackBonusMult("fCombatSneakAttackBonusMult", 3.0f);

// @f4 0x142a1bed0  shared/formulas/CombatFormulas.cpp:498
// src: PC_PDB_2019 0x142a1bed0: fCombatSpeakAttackChance. One definition, two functions: its dynamic initializer 0x142a1bed0 and its atexit
// destructor 0x142b963b0.
SettingT<GameSettingCollection> fCombatSpeakAttackChance("fCombatSpeakAttackChance", 0.1f);

// @f4 0x142a1bf40  shared/formulas/CombatFormulas.cpp:501
// src: PC_PDB_2019 0x142a1bf40: fCombatSpeakHitChance. One definition, two functions: its dynamic initializer 0x142a1bf40 and its atexit
// destructor 0x142b963f0.
SettingT<GameSettingCollection> fCombatSpeakHitChance("fCombatSpeakHitChance", 0.35f);

// @f4 0x142a1bfb0  shared/formulas/CombatFormulas.cpp:502
// src: PC_PDB_2019 0x142a1bfb0: fCombatSpeakHitThreshold. One definition, two functions: its dynamic initializer 0x142a1bfb0 and its atexit
// destructor 0x142b96430.
SettingT<GameSettingCollection> fCombatSpeakHitThreshold("fCombatSpeakHitThreshold", 0.1f);

// @f4 0x142a1c100  shared/formulas/CombatFormulas.cpp:104
// src: PC_PDB_2019 0x142a1c100: fCombatSplashDamageMaxSpeed. One definition, two functions: its dynamic initializer 0x142a1c100 and its atexit
// destructor 0x142b964f0.
SettingT<GameSettingCollection> fCombatSplashDamageMaxSpeed("fCombatSplashDamageMaxSpeed", 3000.0f);

// @f4 0x142a1c330  shared/formulas/CombatFormulas.cpp:178
// src: PC_PDB_2019 0x142a1c330: fCombatTeammateFollowRadiusBase. One definition, two functions: its dynamic initializer 0x142a1c330 and its atexit
// destructor 0x142b96630.
SettingT<GameSettingCollection> fCombatTeammateFollowRadiusBase("fCombatTeammateFollowRadiusBase", 512.0f);

// @f4 0x142a1c790  shared/formulas/CombatFormulas.cpp:133
// src: PC_PDB_2019 0x142a1c790: fCoverWaitReloadClipPercent. One definition, two functions: its dynamic initializer 0x142a1c790 and its atexit
// destructor 0x142b968b0.
SettingT<GameSettingCollection> fCoverWaitReloadClipPercent("fCoverWaitReloadClipPercent", 0.33f);

// @f4 0x142a1c800  shared/formulas/CombatFormulas.cpp:169
// src: PC_PDB_2019 0x142a1c800: fCoveredAdvanceMinAdvanceDistanceMax. One definition, two functions: its dynamic initializer 0x142a1c800 and its atexit
// destructor 0x142b968f0.
SettingT<GameSettingCollection> fCoveredAdvanceMinAdvanceDistanceMax("fCoveredAdvanceMinAdvanceDistanceMax", 512.0f);

// @f4 0x142a1c870  shared/formulas/CombatFormulas.cpp:168
// src: PC_PDB_2019 0x142a1c870: fCoveredAdvanceMinAdvanceDistanceMin. One definition, two functions: its dynamic initializer 0x142a1c870 and its atexit
// destructor 0x142b96930.
SettingT<GameSettingCollection> fCoveredAdvanceMinAdvanceDistanceMin("fCoveredAdvanceMinAdvanceDistanceMin", 256.0f);

// @f4 0x142a1c8e0  shared/formulas/CombatFormulas.cpp:633
// src: PC_PDB_2019 0x142a1c8e0: fCreatureDefaultTurningSpeed. One definition, two functions: its dynamic initializer 0x142a1c8e0 and its atexit
// destructor 0x142b96970.
SettingT<GameSettingCollection> fCreatureDefaultTurningSpeed("fCreatureDefaultTurningSpeed", 45.0f);

// @f4 0x142a1c950  shared/formulas/CombatFormulas.cpp:773
// src: PC_PDB_2019 0x142a1c950: fCritEffectOnDeathPercent. One definition, two functions: its dynamic initializer 0x142a1c950 and its atexit
// destructor 0x142b969b0.
SettingT<GameSettingCollection> fCritEffectOnDeathPercent("fCritEffectOnDeathPercent", 10.0f);

// @f4 0x142a1c9c0  shared/formulas/CombatFormulas.cpp:766
// src: PC_PDB_2019 0x142a1c9c0: fDamageArmConditionBase. One definition, two functions: its dynamic initializer 0x142a1c9c0 and its atexit
// destructor 0x142b969f0.
SettingT<GameSettingCollection> fDamageArmConditionBase("fDamageArmConditionBase", 0.2f);

// @f4 0x142a1ca30  shared/formulas/CombatFormulas.cpp:765
// src: PC_PDB_2019 0x142a1ca30: fDamageArmConditionMult. One definition, two functions: its dynamic initializer 0x142a1ca30 and its atexit
// destructor 0x142b96a30.
SettingT<GameSettingCollection> fDamageArmConditionMult("fDamageArmConditionMult", 0.8f);

// @f4 0x142a1caa0  shared/formulas/CombatFormulas.cpp:755
// src: PC_PDB_2019 0x142a1caa0: fDamageGunWeapCondBase. One definition, two functions: its dynamic initializer 0x142a1caa0 and its atexit
// destructor 0x142b96a70.
SettingT<GameSettingCollection> fDamageGunWeapCondBase("fDamageGunWeapCondBase", 0.0f);

// @f4 0x142a1cb10  shared/formulas/CombatFormulas.cpp:756
// src: PC_PDB_2019 0x142a1cb10: fDamageGunWeapCondMult. One definition, two functions: its dynamic initializer 0x142a1cb10 and its atexit
// destructor 0x142b96ab0.
SettingT<GameSettingCollection> fDamageGunWeapCondMult("fDamageGunWeapCondMult", 1.0f);

// @f4 0x142a1cb80  shared/formulas/CombatFormulas.cpp:757
// src: PC_PDB_2019 0x142a1cb80: fDamageMeleeWeapCondBase. One definition, two functions: its dynamic initializer 0x142a1cb80 and its atexit
// destructor 0x142b96af0.
SettingT<GameSettingCollection> fDamageMeleeWeapCondBase("fDamageMeleeWeapCondBase", 0.0f);

// @f4 0x142a1cbf0  shared/formulas/CombatFormulas.cpp:758
// src: PC_PDB_2019 0x142a1cbf0: fDamageMeleeWeapCondMult. One definition, two functions: its dynamic initializer 0x142a1cbf0 and its atexit
// destructor 0x142b96b30.
SettingT<GameSettingCollection> fDamageMeleeWeapCondMult("fDamageMeleeWeapCondMult", 1.0f);

// @f4 0x142a1cd40  shared/formulas/CombatFormulas.cpp:752
// src: PC_PDB_2019 0x142a1cd40: fDamageSkillMax. One definition, two functions: its dynamic initializer 0x142a1cd40 and its atexit
// destructor 0x142b96bf0.
SettingT<GameSettingCollection> fDamageSkillMax("fDamageSkillMax", 3.0f);

// @f4 0x142a1cdb0  shared/formulas/CombatFormulas.cpp:751
// src: PC_PDB_2019 0x142a1cdb0: fDamageSkillMin. One definition, two functions: its dynamic initializer 0x142a1cdb0 and its atexit
// destructor 0x142b96c30.
SettingT<GameSettingCollection> fDamageSkillMin("fDamageSkillMin", 1.0f);

// @f4 0x142a1ce90  shared/formulas/CombatFormulas.cpp:759
// src: PC_PDB_2019 0x142a1ce90: fDamageStrengthBase. One definition, two functions: its dynamic initializer 0x142a1ce90 and its atexit
// destructor 0x142b96cb0.
SettingT<GameSettingCollection> fDamageStrengthBase("fDamageStrengthBase", 1.0f);

// @f4 0x142a1cf00  shared/formulas/CombatFormulas.cpp:760
// src: PC_PDB_2019 0x142a1cf00: fDamageStrengthMult. One definition, two functions: its dynamic initializer 0x142a1cf00 and its atexit
// destructor 0x142b96cf0.
SettingT<GameSettingCollection> fDamageStrengthMult("fDamageStrengthMult", 1.0f);

// @f4 0x142a1cf70  shared/formulas/CombatFormulas.cpp:761
// src: PC_PDB_2019 0x142a1cf70: fDamageToArmorPercentage. One definition, two functions: its dynamic initializer 0x142a1cf70 and its atexit
// destructor 0x142b96d30.
SettingT<GameSettingCollection> fDamageToArmorPercentage("fDamageToArmorPercentage", 0.5f);

// @f4 0x142a1d050  shared/formulas/CombatFormulas.cpp:750
// src: PC_PDB_2019 0x142a1d050: fDamageWeaponMult. One definition, two functions: its dynamic initializer 0x142a1d050 and its atexit
// destructor 0x142b96db0.
SettingT<GameSettingCollection> fDamageWeaponMult("fDamageWeaponMult", 1.0f);

// @f4 0x142a1d130  shared/formulas/CombatFormulas.cpp:110
// src: PC_PDB_2019 0x142a1d130: fDangerousObjectExplosionRadius. One definition, two functions: its dynamic initializer 0x142a1d130 and its atexit
// destructor 0x142b96e30.
SettingT<GameSettingCollection> fDangerousObjectExplosionRadius("fDangerousObjectExplosionRadius", 100.0f);

// @f4 0x142a1d1a0  shared/formulas/CombatFormulas.cpp:107
// src: PC_PDB_2019 0x142a1d1a0: fDangerousProjectileExplosionDamage. One definition, two functions: its dynamic initializer 0x142a1d1a0 and its atexit
// destructor 0x142b96e70.
SettingT<GameSettingCollection> fDangerousProjectileExplosionDamage("fDangerousProjectileExplosionDamage", 5.0f);

// @f4 0x142a1d210  shared/formulas/CombatFormulas.cpp:108
// src: PC_PDB_2019 0x142a1d210: fDangerousProjectileExplosionRadius. One definition, two functions: its dynamic initializer 0x142a1d210 and its atexit
// destructor 0x142b96eb0.
SettingT<GameSettingCollection> fDangerousProjectileExplosionRadius("fDangerousProjectileExplosionRadius", 30.0f);

// @f4 0x142a1d590  shared/formulas/CombatFormulas.cpp:834
// src: PC_PDB_2019 0x142a1d590: fDeathForceRangedDamageMin. One definition, two functions: its dynamic initializer 0x142a1d590 and its atexit
// destructor 0x142b970b0.
SettingT<GameSettingCollection> fDeathForceRangedDamageMin("fDeathForceRangedDamageMin", 0.1f);

// @f4 0x142a1d8a0  shared/formulas/CombatFormulas.cpp:971
namespace ns_init_fDispMeleeRoFHitsPerFile {
// src: PC_PDB_2019 0x142a1d8a0: fDispMeleeRoFHitsPerFile. One definition, two functions: its dynamic initializer 0x142a1d8a0 and its atexit
// destructor 0x142b97270.
SettingT<GameSettingCollection> fDispMeleeRoFHitsPerFile("fDispMeleeRoFHitsPerFile", 5.0f);
}   // namespace ns_init_fDispMeleeRoFHitsPerFile

// @f4 0x142a1d980  shared/formulas/CombatFormulas.cpp:2703
// src: PC_PDB_2019 0x142a1d980: fDispRangeMinRangeMult. One definition, two functions: its dynamic initializer 0x142a1d980 and its atexit
// destructor 0x142b972f0.
SettingT<GameSettingCollection> fDispRangeMinRangeMult("fDispRangeMinRangeMult", 0.0468f);

// @f4 0x142a1d9f0  shared/formulas/CombatFormulas.cpp:974
// src: PC_PDB_2019 0x142a1d9f0: fDispRoFMaxShotsPerSecond. One definition, two functions: its dynamic initializer 0x142a1d9f0 and its atexit
// destructor 0x142b97330.
SettingT<GameSettingCollection> fDispRoFMaxShotsPerSecond("fDispRoFMaxShotsPerSecond", 10.0f);

// @f4 0x142a1da60  shared/formulas/CombatFormulas.cpp:973
// src: PC_PDB_2019 0x142a1da60: fDispRoFMult. One definition, two functions: its dynamic initializer 0x142a1da60 and its atexit
// destructor 0x142b97370.
SettingT<GameSettingCollection> fDispRoFMult("fDispRoFMult", 10.0f);

// @f4 0x142a1dad0  shared/formulas/CombatFormulas.cpp:972
namespace ns_init_fDispRoFShotsPerFile {
// src: PC_PDB_2019 0x142a1dad0: fDispRoFShotsPerFile. One definition, two functions: its dynamic initializer 0x142a1dad0 and its atexit
// destructor 0x142b973b0.
SettingT<GameSettingCollection> fDispRoFShotsPerFile("fDispRoFShotsPerFile", 20.0f);
}   // namespace ns_init_fDispRoFShotsPerFile

// @f4 0x142a1db40  shared/formulas/CombatFormulas.cpp:135
// src: PC_PDB_2019 0x142a1db40: fEmbeddedWeaponSwitchChance. One definition, two functions: its dynamic initializer 0x142a1db40 and its atexit
// destructor 0x142b973f0.
SettingT<GameSettingCollection> fEmbeddedWeaponSwitchChance("fEmbeddedWeaponSwitchChance", 0.5f);

// @f4 0x142a1dbb0  shared/formulas/CombatFormulas.cpp:136
// src: PC_PDB_2019 0x142a1dbb0: fEmbeddedWeaponSwitchTime. One definition, two functions: its dynamic initializer 0x142a1dbb0 and its atexit
// destructor 0x142b97430.
SettingT<GameSettingCollection> fEmbeddedWeaponSwitchTime("fEmbeddedWeaponSwitchTime", 5.0f);

// @f4 0x142a1dc20  shared/formulas/CombatFormulas.cpp:592
// src: PC_PDB_2019 0x142a1dc20: fEnemyHealthBarTimer. One definition, two functions: its dynamic initializer 0x142a1dc20 and its atexit
// destructor 0x142b97470.
SettingT<GameSettingCollection> fEnemyHealthBarTimer("fEnemyHealthBarTimer", 5.5f);

// @f4 0x142a1dc90  shared/formulas/CombatFormulas.cpp:1547
// src: PC_PDB_2019 0x142a1dc90: fEnergyArmorBase. One definition, two functions: its dynamic initializer 0x142a1dc90 and its atexit
// destructor 0x142b974b0.
SettingT<GameSettingCollection> fEnergyArmorBase("fEnergyArmorBase", 0.0f);

// @f4 0x142a1dd70  shared/formulas/CombatFormulas.cpp:1546
// src: PC_PDB_2019 0x142a1dd70: fEnergyArmorFactor. One definition, two functions: its dynamic initializer 0x142a1dd70 and its atexit
// destructor 0x142b97530.
SettingT<GameSettingCollection> fEnergyArmorFactor("fEnergyArmorFactor", 1.0f);

// @f4 0x142a1ebe0  shared/formulas/CombatFormulas.cpp:130
// src: PC_PDB_2019 0x142a1ebe0: fGrenadeHighArcSpeedMult. One definition, two functions: its dynamic initializer 0x142a1ebe0 and its atexit
// destructor 0x142b97d70.
SettingT<GameSettingCollection> fGrenadeHighArcSpeedMult("fGrenadeHighArcSpeedPercentage", 0.67f);

// @f4 0x142a1ecc0  shared/formulas/CombatFormulas.cpp:546
// src: PC_PDB_2019 0x142a1ecc0: fGrenadeInitialLinearDamping. One definition, two functions: its dynamic initializer 0x142a1ecc0 and its atexit
// destructor 0x142b97df0.
SettingT<GameSettingCollection> fGrenadeInitialLinearDamping("fGrenadeInitialLinearDamping", 0.0f);

// @f4 0x142a1ed30  shared/formulas/CombatFormulas.cpp:548
// src: PC_PDB_2019 0x142a1ed30: fGrenadeLinearDamping. One definition, two functions: its dynamic initializer 0x142a1ed30 and its atexit
// destructor 0x142b97e30.
SettingT<GameSettingCollection> fGrenadeLinearDamping("fGrenadeLinearDamping", 2.0f);

// @f4 0x142a1ee80  shared/formulas/CombatFormulas.cpp:532
// src: PC_PDB_2019 0x142a1ee80: fGunDecalCameraDistance. One definition, two functions: its dynamic initializer 0x142a1ee80 and its atexit
// destructor 0x142b97ef0.
SettingT<GameSettingCollection> fGunDecalCameraDistance("fGunDecalCameraDistance", 2048.0f);

// @f4 0x142a1eef0  shared/formulas/CombatFormulas.cpp:916
// src: PC_PDB_2019 0x142a1eef0: fGunDownCollisionRadiusDown. One definition, two functions: its dynamic initializer 0x142a1eef0 and its atexit
// destructor 0x142b97f30.
SettingT<GameSettingCollection> fGunDownCollisionRadiusDown("fGunDownCollisionRadiusDown", 10.0f);

// @f4 0x142a1efd0  shared/formulas/CombatFormulas.cpp:917
// src: PC_PDB_2019 0x142a1efd0: fGunDownCollisionVerticalOffset. One definition, two functions: its dynamic initializer 0x142a1efd0 and its atexit
// destructor 0x142b97fb0.
SettingT<GameSettingCollection> fGunDownCollisionVerticalOffset("fGunDownCollisionVerticalOffset", 4.0f);

// @f4 0x142a1f040  shared/formulas/CombatFormulas.cpp:912
// src: PC_PDB_2019 0x142a1f040: fGunDownCombatUpdateTimeDown. One definition, two functions: its dynamic initializer 0x142a1f040 and its atexit
// destructor 0x142b97ff0.
SettingT<GameSettingCollection> fGunDownCombatUpdateTimeDown("fGunDownCombatUpdateTimeDown", 0.25f);

// @f4 0x142a1f0b0  shared/formulas/CombatFormulas.cpp:911
// src: PC_PDB_2019 0x142a1f0b0: fGunDownCombatUpdateTimeUp. One definition, two functions: its dynamic initializer 0x142a1f0b0 and its atexit
// destructor 0x142b98030.
SettingT<GameSettingCollection> fGunDownCombatUpdateTimeUp("fGunDownCombatUpdateTimeUp", 0.05f);

// @f4 0x142a20230  shared/formulas/CombatFormulas.cpp:800
// src: PC_PDB_2019 0x142a20230: fKnockbackTime. One definition, two functions: its dynamic initializer 0x142a20230 and its atexit
// destructor 0x142b98a30.
SettingT<GameSettingCollection> fKnockbackTime("fKnockbackTime", 1.0f);

// @f4 0x142a20dd0  shared/formulas/CombatFormulas.cpp:587
// src: PC_PDB_2019 0x142a20dd0: fMinesDelayMin. One definition, two functions: its dynamic initializer 0x142a20dd0 and its atexit
// destructor 0x142b990b0.
SettingT<GameSettingCollection> fMinesDelayMin("fMinesDelayMin", 0.1f);

// @f4 0x142a212a0  shared/formulas/CombatFormulas.cpp:959
// src: PC_PDB_2019 0x142a212a0: fPerkGrenadeTrajectorySplineSegmentLength. One definition, two functions: its dynamic initializer 0x142a212a0 and its atexit
// destructor 0x142b99370.
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineSegmentLength("fPerkGrenadeTrajectorySplineSegmentLength", 1.0f);

// @f4 0x142a21310  shared/formulas/CombatFormulas.cpp:960
// src: PC_PDB_2019 0x142a21310: fPerkGrenadeTrajectorySplineSegmentLengthMult. One definition, two functions: its dynamic initializer 0x142a21310 and its atexit
// destructor 0x142b993b0.
SettingT<GameSettingCollection> fPerkGrenadeTrajectorySplineSegmentLengthMult("fPerkGrenadeTrajectorySplineSegmentLengthMult", 1.1f);

// @f4 0x142a21690  shared/formulas/CombatFormulas.cpp:629
// src: PC_PDB_2019 0x142a21690: fPerkLightArmorMasterRatingMult. One definition, two functions: its dynamic initializer 0x142a21690 and its atexit
// destructor 0x142b995b0.
SettingT<GameSettingCollection> fPerkLightArmorMasterRatingMult("fPerkLightArmorMasterRatingMult", 1.5f);

// @f4 0x142a21700  shared/formulas/CombatFormulas.cpp:1523
// src: PC_PDB_2019 0x142a21700: fPhysicalArmorBase. One definition, two functions: its dynamic initializer 0x142a21700 and its atexit
// destructor 0x142b995f0.
SettingT<GameSettingCollection> fPhysicalArmorBase("fPhysicalArmorBase", 0.0f);

// @f4 0x142a221f0  shared/formulas/CombatFormulas.cpp:126
// src: PC_PDB_2019 0x142a221f0: fPickupWeaponRangedMeleeDPSRatioThreshold. One definition, two functions: its dynamic initializer 0x142a221f0 and its atexit
// destructor 0x142b99c30.
SettingT<GameSettingCollection> fPickupWeaponRangedMeleeDPSRatioThreshold("fPickupWeaponRangedMeleeDPSRatioThreshold", 0.5f);

// @f4 0x142a22260  shared/formulas/CombatFormulas.cpp:125
// src: PC_PDB_2019 0x142a22260: fPickupWeaponTargetUnreachableDistanceMult. One definition, two functions: its dynamic initializer 0x142a22260 and its atexit
// destructor 0x142b99c70.
SettingT<GameSettingCollection> fPickupWeaponTargetUnreachableDistanceMult("fPickupWeaponTargetUnreachableDistanceMult", 4.0f);

// @f4 0x142a223b0  shared/formulas/CombatFormulas.cpp:924
// src: PC_PDB_2019 0x142a223b0: fPlayerCoverGunBlockedDistance. One definition, two functions: its dynamic initializer 0x142a223b0 and its atexit
// destructor 0x142b99d30.
SettingT<GameSettingCollection> fPlayerCoverGunBlockedDistance("fPlayerCoverGunBlockedDistance", 96.0f);

// @f4 0x142a22420  shared/formulas/CombatFormulas.cpp:925
// src: PC_PDB_2019 0x142a22420: fPlayerCoverGunDownDelayTime. One definition, two functions: its dynamic initializer 0x142a22420 and its atexit
// destructor 0x142b99d70.
SettingT<GameSettingCollection> fPlayerCoverGunDownDelayTime("fPlayerCoverGunDownDelayTime", 0.25f);

// @f4 0x142a22490  shared/formulas/CombatFormulas.cpp:926
// src: PC_PDB_2019 0x142a22490: fPlayerCoverGunUpDelayTime. One definition, two functions: its dynamic initializer 0x142a22490 and its atexit
// destructor 0x142b99db0.
SettingT<GameSettingCollection> fPlayerCoverGunUpDelayTime("fPlayerCoverGunUpDelayTime", 0.1f);

// @f4 0x142a22500  shared/formulas/CombatFormulas.cpp:934
// src: PC_PDB_2019 0x142a22500: fPlayerCoverMoveHeightCheck. One definition, two functions: its dynamic initializer 0x142a22500 and its atexit
// destructor 0x142b99df0.
SettingT<GameSettingCollection> fPlayerCoverMoveHeightCheck("fPlayerCoverMoveHeightCheck", 32.0f);

// @f4 0x142a22570  shared/formulas/CombatFormulas.cpp:930
// src: PC_PDB_2019 0x142a22570: fPlayerCoverPeekBufferDistance. One definition, two functions: its dynamic initializer 0x142a22570 and its atexit
// destructor 0x142b99e30.
SettingT<GameSettingCollection> fPlayerCoverPeekBufferDistance("fPlayerCoverPeekBufferDistance", 4.0f);

// @f4 0x142a226c0  shared/formulas/CombatFormulas.cpp:933
// src: PC_PDB_2019 0x142a226c0: fPlayerCoverPeekMaxMovementDistance. One definition, two functions: its dynamic initializer 0x142a226c0 and its atexit
// destructor 0x142b99ef0.
SettingT<GameSettingCollection> fPlayerCoverPeekMaxMovementDistance("fPlayerCoverPeekMaxMovementDistance", 16.0f);

// @f4 0x142a22810  shared/formulas/CombatFormulas.cpp:945
// src: PC_PDB_2019 0x142a22810: fPlayerDialogueGunDownAimConeAngle. One definition, two functions: its dynamic initializer 0x142a22810 and its atexit
// destructor 0x142b99fb0.
SettingT<GameSettingCollection> fPlayerDialogueGunDownAimConeAngle("fPlayerDialogueGunDownAimConeAngle", 90.0f);

// @f4 0x142a22880  shared/formulas/CombatFormulas.cpp:946
// src: PC_PDB_2019 0x142a22880: fPlayerDialogueGunDownDistance. One definition, two functions: its dynamic initializer 0x142a22880 and its atexit
// destructor 0x142b99ff0.
SettingT<GameSettingCollection> fPlayerDialogueGunDownDistance("fPlayerDialogueGunDownDistance", 192.0f);

// @f4 0x142a228f0  shared/formulas/CombatFormulas.cpp:96
// src: PC_PDB_2019 0x142a228f0: fPlayerTargetCombatDistance. One definition, two functions: its dynamic initializer 0x142a228f0 and its atexit
// destructor 0x142b9a030.
SettingT<GameSettingCollection> fPlayerTargetCombatDistance("fPlayerTargetCombatDistance", 3000.0f);

// @f4 0x142a22960  shared/formulas/CombatFormulas.cpp:1571
// src: PC_PDB_2019 0x142a22960: fPoisonArmorBase. One definition, two functions: its dynamic initializer 0x142a22960 and its atexit
// destructor 0x142b9a070.
SettingT<GameSettingCollection> fPoisonArmorBase("fPoisonArmorBase", 0.0f);

// @f4 0x142a22a40  shared/formulas/CombatFormulas.cpp:1570
// src: PC_PDB_2019 0x142a22a40: fPoisonArmorFactor. One definition, two functions: its dynamic initializer 0x142a22a40 and its atexit
// destructor 0x142b9a0f0.
SettingT<GameSettingCollection> fPoisonArmorFactor("fPoisonArmorFactor", 1.0f);

// @f4 0x142a22ab0  shared/formulas/CombatFormulas.cpp:1569
// src: PC_PDB_2019 0x142a22ab0: fPoisonDamageBase. One definition, two functions: its dynamic initializer 0x142a22ab0 and its atexit
// destructor 0x142b9a130.
SettingT<GameSettingCollection> fPoisonDamageBase("fPoisonDamageBase", 0.0f);

// @f4 0x142a22b20  shared/formulas/CombatFormulas.cpp:1568
// src: PC_PDB_2019 0x142a22b20: fPoisonDamageFactor. One definition, two functions: its dynamic initializer 0x142a22b20 and its atexit
// destructor 0x142b9a170.
SettingT<GameSettingCollection> fPoisonDamageFactor("fPoisonDamageFactor", 1.0f);

// @f4 0x142a22d50  shared/formulas/CombatFormulas.cpp:355
// src: PC_PDB_2019 0x142a22d50: fPowerAttackDefaultBonus. One definition, two functions: its dynamic initializer 0x142a22d50 and its atexit
// destructor 0x142b9a2b0.
SettingT<GameSettingCollection> fPowerAttackDefaultBonus("fPowerAttackDefaultBonus", 3.0f);

// @f4 0x142a22dc0  shared/formulas/CombatFormulas.cpp:566
// src: PC_PDB_2019 0x142a22dc0: fProjectileCollisionImpulseScale. One definition, two functions: its dynamic initializer 0x142a22dc0 and its atexit
// destructor 0x142b9a2f0.
SettingT<GameSettingCollection> fProjectileCollisionImpulseScale("fProjectileCollisionImpulseScale", 1.0f);

// @f4 0x142a22e30  shared/formulas/CombatFormulas.cpp:144
// src: PC_PDB_2019 0x142a22e30: fProjectileDeflectionTime. One definition, two functions: its dynamic initializer 0x142a22e30 and its atexit
// destructor 0x142b9a330.
SettingT<GameSettingCollection> fProjectileDeflectionTime("fProjectileDeflectionTime", 1.0f);

// @f4 0x142a22ea0  shared/formulas/CombatFormulas.cpp:582
// src: PC_PDB_2019 0x142a22ea0: fProjectileInventoryGrenadeFreakoutTime. One definition, two functions: its dynamic initializer 0x142a22ea0 and its atexit
// destructor 0x142b9a370.
SettingT<GameSettingCollection> fProjectileInventoryGrenadeFreakoutTime("fProjectileInventoryGrenadeFreakoutTime", 0.5f);

// @f4 0x142a23060  shared/formulas/CombatFormulas.cpp:567
// src: PC_PDB_2019 0x142a23060: fProjectileKnockMultClutter. One definition, two functions: its dynamic initializer 0x142a23060 and its atexit
// destructor 0x142b9a470.
SettingT<GameSettingCollection> fProjectileKnockMultClutter("fProjectileKnockMultClutter", 0.15f);

// @f4 0x142a23300  shared/formulas/CombatFormulas.cpp:1564
// src: PC_PDB_2019 0x142a23300: fRadsArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a23300 and its atexit
// destructor 0x142b9a5f0.
SettingT<GameSettingCollection> fRadsArmorDmgReductionExp("fRadsArmorDmgReductionExp", 0.5f);

// @f4 0x142a23370  shared/formulas/CombatFormulas.cpp:1562
// src: PC_PDB_2019 0x142a23370: fRadsArmorFactor. One definition, two functions: its dynamic initializer 0x142a23370 and its atexit
// destructor 0x142b9a630.
SettingT<GameSettingCollection> fRadsArmorFactor("fRadsArmorFactor", 1.0f);

// @f4 0x142a233e0  shared/formulas/CombatFormulas.cpp:1561
// src: PC_PDB_2019 0x142a233e0: fRadsDamageBase. One definition, two functions: its dynamic initializer 0x142a233e0 and its atexit
// destructor 0x142b9a670.
SettingT<GameSettingCollection> fRadsDamageBase("fRadsDamageBase", 0.0f);

// @f4 0x142a23450  shared/formulas/CombatFormulas.cpp:1560
// src: PC_PDB_2019 0x142a23450: fRadsDamageFactor. One definition, two functions: its dynamic initializer 0x142a23450 and its atexit
// destructor 0x142b9a6b0.
SettingT<GameSettingCollection> fRadsDamageFactor("fRadsDamageFactor", 1.0f);

// @f4 0x142a234c0  shared/formulas/CombatFormulas.cpp:1565
// src: PC_PDB_2019 0x142a234c0: fRadsMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a234c0 and its atexit
// destructor 0x142b9a6f0.
SettingT<GameSettingCollection> fRadsMaxDamageReduction("fRadsMaxDamageReduction", 0.85f);

// @f4 0x142a23530  shared/formulas/CombatFormulas.cpp:1566
// src: PC_PDB_2019 0x142a23530: fRadsMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a23530 and its atexit
// destructor 0x142b9a730.
SettingT<GameSettingCollection> fRadsMinDamageReduction("fRadsMinDamageReduction", 0.01f);

// @f4 0x142a235a0  shared/formulas/CombatFormulas.cpp:539
// src: PC_PDB_2019 0x142a235a0: fRicochetMaxChanceMult. One definition, two functions: its dynamic initializer 0x142a235a0 and its atexit
// destructor 0x142b9a770.
SettingT<GameSettingCollection> fRicochetMaxChanceMult("fRicochetMaxChanceMult", 0.25f);

// @f4 0x142a23610  shared/formulas/CombatFormulas.cpp:585
// src: PC_PDB_2019 0x142a23610: fRockitDamageBonusWeightMin. One definition, two functions: its dynamic initializer 0x142a23610 and its atexit
// destructor 0x142b9a7b0.
SettingT<GameSettingCollection> fRockitDamageBonusWeightMin("fRockitDamageBonusWeightMin", 0.0f);

// @f4 0x142a23680  shared/formulas/CombatFormulas.cpp:584
// src: PC_PDB_2019 0x142a23680: fRockitDamageBonusWeightMult. One definition, two functions: its dynamic initializer 0x142a23680 and its atexit
// destructor 0x142b9a7f0.
SettingT<GameSettingCollection> fRockitDamageBonusWeightMult("fRockitDamageBonusWeightMult", 0.0f);

// @f4 0x142a236f0  shared/formulas/CombatFormulas.cpp:771
// src: PC_PDB_2019 0x142a236f0: fScopeSteadyAPDrainPerSec. One definition, two functions: its dynamic initializer 0x142a236f0 and its atexit
// destructor 0x142b9a830.
SettingT<GameSettingCollection> fScopeSteadyAPDrainPerSec("fScopeSteadyAPDrainPerSec", 10.0f);

// @f4 0x142a23760  shared/formulas/CombatFormulas.cpp:1760
// src: PC_PDB_2019 0x142a23760: fShieldBaseFactor. One definition, two functions: its dynamic initializer 0x142a23760 and its atexit
// destructor 0x142b9a870.
SettingT<GameSettingCollection> fShieldBaseFactor("fShieldBaseFactor", 0.08f);

// @f4 0x142a237d0  shared/formulas/CombatFormulas.cpp:516
// src: PC_PDB_2019 0x142a237d0: fShieldBashMax. One definition, two functions: its dynamic initializer 0x142a237d0 and its atexit
// destructor 0x142b9a8b0.
SettingT<GameSettingCollection> fShieldBashMax("fShieldBashMax", 0.5f);

// @f4 0x142a23840  shared/formulas/CombatFormulas.cpp:515
// src: PC_PDB_2019 0x142a23840: fShieldBashMin. One definition, two functions: its dynamic initializer 0x142a23840 and its atexit
// destructor 0x142b9a8f0.
SettingT<GameSettingCollection> fShieldBashMin("fShieldBashMin", 0.1f);

// @f4 0x142a238b0  shared/formulas/CombatFormulas.cpp:518
// src: PC_PDB_2019 0x142a238b0: fShieldBashPCMax. One definition, two functions: its dynamic initializer 0x142a238b0 and its atexit
// destructor 0x142b9a930.
SettingT<GameSettingCollection> fShieldBashPCMax("fShieldBashPCMax", 0.5f);

// @f4 0x142a23920  shared/formulas/CombatFormulas.cpp:517
// src: PC_PDB_2019 0x142a23920: fShieldBashPCMin. One definition, two functions: its dynamic initializer 0x142a23920 and its atexit
// destructor 0x142b9a970.
SettingT<GameSettingCollection> fShieldBashPCMin("fShieldBashPCMin", 0.1f);

// @f4 0x142a23990  shared/formulas/CombatFormulas.cpp:1718
// src: PC_PDB_2019 0x142a23990: fShieldBashSkillUseBase. One definition, two functions: its dynamic initializer 0x142a23990 and its atexit
// destructor 0x142b9a9b0.
SettingT<GameSettingCollection> fShieldBashSkillUseBase("fShieldBashSkillUseBase", 5.0f);

// @f4 0x142a23a00  shared/formulas/CombatFormulas.cpp:1719
// src: PC_PDB_2019 0x142a23a00: fShieldBashSkillUseMult. One definition, two functions: its dynamic initializer 0x142a23a00 and its atexit
// destructor 0x142b9a9f0.
SettingT<GameSettingCollection> fShieldBashSkillUseMult("fShieldBashSkillUseMult", 0.0f);

// @f4 0x142a23a70  shared/formulas/CombatFormulas.cpp:1759
// src: PC_PDB_2019 0x142a23a70: fShieldScalingFactor. One definition, two functions: its dynamic initializer 0x142a23a70 and its atexit
// destructor 0x142b9aa30.
SettingT<GameSettingCollection> fShieldScalingFactor("fShieldScalingFactor", 0.25f);

// @f4 0x142a23ae0  shared/formulas/CombatFormulas.cpp:1555
// src: PC_PDB_2019 0x142a23ae0: fShockArmorBase. One definition, two functions: its dynamic initializer 0x142a23ae0 and its atexit
// destructor 0x142b9aa70.
SettingT<GameSettingCollection> fShockArmorBase("fShockArmorBase", 0.0f);

// @f4 0x142a23b50  shared/formulas/CombatFormulas.cpp:1556
// src: PC_PDB_2019 0x142a23b50: fShockArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a23b50 and its atexit
// destructor 0x142b9aab0.
SettingT<GameSettingCollection> fShockArmorDmgReductionExp("fShockArmorDmgReductionExp", 0.5f);

// @f4 0x142a23bc0  shared/formulas/CombatFormulas.cpp:1554
// src: PC_PDB_2019 0x142a23bc0: fShockArmorFactor. One definition, two functions: its dynamic initializer 0x142a23bc0 and its atexit
// destructor 0x142b9aaf0.
SettingT<GameSettingCollection> fShockArmorFactor("fShockArmorFactor", 1.0f);

// @f4 0x142a240d0  shared/formulas/CombatFormulas.cpp:348
// src: PC_PDB_2019 0x142a240d0: fVATSAutomaticMeleeDamageMult. One definition, two functions: its dynamic initializer 0x142a240d0 and its atexit
// destructor 0x142b9adb0.
SettingT<GameSettingCollection> fVATSAutomaticMeleeDamageMult("fVATSAutomaticMeleeDamageMult", 2.0f);

// @f4 0x142a24220  shared/formulas/CombatFormulas.cpp:325
// src: PC_PDB_2019 0x142a24220: fVATSCamTransRBRampDown. One definition, two functions: its dynamic initializer 0x142a24220 and its atexit
// destructor 0x142b9ae70.
SettingT<GameSettingCollection> fVATSCamTransRBRampDown("fVATSCamTransRBRampDown", 0.0f);

// @f4 0x142a24290  shared/formulas/CombatFormulas.cpp:323
// src: PC_PDB_2019 0x142a24290: fVATSCamTransRBRampup. One definition, two functions: its dynamic initializer 0x142a24290 and its atexit
// destructor 0x142b9aeb0.
SettingT<GameSettingCollection> fVATSCamTransRBRampup("fVATSCamTransRBRampup", 2.0f);

// @f4 0x142a24300  shared/formulas/CombatFormulas.cpp:324
// src: PC_PDB_2019 0x142a24300: fVATSCamTransRBStart. One definition, two functions: its dynamic initializer 0x142a24300 and its atexit
// destructor 0x142b9aef0.
SettingT<GameSettingCollection> fVATSCamTransRBStart("fVATSCamTransRBStart", 0.0f);

// @f4 0x142a243e0  shared/formulas/CombatFormulas.cpp:320
// src: PC_PDB_2019 0x142a243e0: fVATSCameraAutoMeleeHitTimeSec. One definition, two functions: its dynamic initializer 0x142a243e0 and its atexit
// destructor 0x142b9af70.
SettingT<GameSettingCollection> fVATSCameraAutoMeleeHitTimeSec("fVATSCameraAutoMeleeHitTimeSec", 1.0f);

// @f4 0x142a244c0  shared/formulas/CombatFormulas.cpp:329
// src: PC_PDB_2019 0x142a244c0: fVATSCameraDollyMin. One definition, two functions: its dynamic initializer 0x142a244c0 and its atexit
// destructor 0x142b9aff0.
SettingT<GameSettingCollection> fVATSCameraDollyMin("fVATSCameraDollyMin", 256.0f);

// @f4 0x142a24530  shared/formulas/CombatFormulas.cpp:328
// src: PC_PDB_2019 0x142a24530: fVATSCameraDollyTime. One definition, two functions: its dynamic initializer 0x142a24530 and its atexit
// destructor 0x142b9b030.
SettingT<GameSettingCollection> fVATSCameraDollyTime("fVATSCameraDollyTime", 1.0f);

// @f4 0x142a245a0  shared/formulas/CombatFormulas.cpp:319
// src: PC_PDB_2019 0x142a245a0: fVATSCameraHitSec. One definition, two functions: its dynamic initializer 0x142a245a0 and its atexit
// destructor 0x142b9b070.
SettingT<GameSettingCollection> fVATSCameraHitSec("fVATSCameraHitSec", 2.0f);

// @f4 0x142a246f0  shared/formulas/CombatFormulas.cpp:317
// src: PC_PDB_2019 0x142a246f0: fVATSCameraIntroShootHitSec. One definition, two functions: its dynamic initializer 0x142a246f0 and its atexit
// destructor 0x142b9b130.
SettingT<GameSettingCollection> fVATSCameraIntroShootHitSec("fVATSCameraIntroShootHitSec", 1.5f);

// @f4 0x142a24760  shared/formulas/CombatFormulas.cpp:318
// src: PC_PDB_2019 0x142a24760: fVATSCameraIntroShootMissSec. One definition, two functions: its dynamic initializer 0x142a24760 and its atexit
// destructor 0x142b9b170.
SettingT<GameSettingCollection> fVATSCameraIntroShootMissSec("fVATSCameraIntroShootMissSec", 1.0f);

// @f4 0x142a247d0  shared/formulas/CombatFormulas.cpp:311
// src: PC_PDB_2019 0x142a247d0: fVATSCameraMinTime. One definition, two functions: its dynamic initializer 0x142a247d0 and its atexit
// destructor 0x142b9b1b0.
SettingT<GameSettingCollection> fVATSCameraMinTime("fVATSCameraMinTime", 0.1f);

// @f4 0x142a24b50  shared/formulas/CombatFormulas.cpp:2165
// src: PC_PDB_2019 0x142a24b50: fVATSChanceConeDistanceMult. One definition, two functions: its dynamic initializer 0x142a24b50 and its atexit
// destructor 0x142b9b3b0.
SettingT<GameSettingCollection> fVATSChanceConeDistanceMult("fVATSChanceConeDistanceMult", 400.0f);

// @f4 0x142a24c30  shared/formulas/CombatFormulas.cpp:2154
// src: PC_PDB_2019 0x142a24c30: fVATSChanceDistanceMultiplier. One definition, two functions: its dynamic initializer 0x142a24c30 and its atexit
// destructor 0x142b9b430.
SettingT<GameSettingCollection> fVATSChanceDistanceMultiplier("fVATSChanceDistanceMultiplier", 1.0f);

// @f4 0x142a24ca0  shared/formulas/CombatFormulas.cpp:2159
// src: PC_PDB_2019 0x142a24ca0: fVATSChanceDistanceOffset. One definition, two functions: its dynamic initializer 0x142a24ca0 and its atexit
// destructor 0x142b9b470.
SettingT<GameSettingCollection> fVATSChanceDistanceOffset("fVATSChanceDistanceOffset", 0.001f);

// @f4 0x142a24d10  shared/formulas/CombatFormulas.cpp:2161
// src: PC_PDB_2019 0x142a24d10: fVATSChanceDistanceTermMin. One definition, two functions: its dynamic initializer 0x142a24d10 and its atexit
// destructor 0x142b9b4b0.
SettingT<GameSettingCollection> fVATSChanceDistanceTermMin("fVATSChanceDistanceTermMin", 0.01f);

// @f4 0x142a24d80  shared/formulas/CombatFormulas.cpp:2173
// src: PC_PDB_2019 0x142a24d80: fVATSChanceNonActorBodyTerm. One definition, two functions: its dynamic initializer 0x142a24d80 and its atexit
// destructor 0x142b9b4f0.
SettingT<GameSettingCollection> fVATSChanceNonActorBodyTerm("fVATSChanceNonActorBodyTerm", 100.0f);

// @f4 0x142a24e60  shared/formulas/CombatFormulas.cpp:2155
// src: PC_PDB_2019 0x142a24e60: fVATSChancePartVisibilityMax. One definition, two functions: its dynamic initializer 0x142a24e60 and its atexit
// destructor 0x142b9b570.
SettingT<GameSettingCollection> fVATSChancePartVisibilityMax("fVATSChancePartVisibilityMax", 0.8f);

// @f4 0x142a25090  shared/formulas/CombatFormulas.cpp:2157
// src: PC_PDB_2019 0x142a25090: fVATSChanceWeaponPerceptionOffset. One definition, two functions: its dynamic initializer 0x142a25090 and its atexit
// destructor 0x142b9b6b0.
SettingT<GameSettingCollection> fVATSChanceWeaponPerceptionOffset("fVATSChanceWeaponPerceptionOffset", 0.0f);

// @f4 0x142a25100  shared/formulas/CombatFormulas.cpp:313
// src: PC_PDB_2019 0x142a25100: fVATSCommandIntroTime. One definition, two functions: its dynamic initializer 0x142a25100 and its atexit
// destructor 0x142b9b6f0.
SettingT<GameSettingCollection> fVATSCommandIntroTime("fVATSCommandIntroTime", 0.1f);

// @f4 0x142a25aa0  shared/formulas/CombatFormulas.cpp:333
// src: PC_PDB_2019 0x142a25aa0: fVATSPlayerMenuDamageMult. One definition, two functions: its dynamic initializer 0x142a25aa0 and its atexit
// destructor 0x142b9bc70.
SettingT<GameSettingCollection> fVATSPlayerMenuDamageMult("fVATSPlayerMenuDamageMult", 1.0f);

// @f4 0x142a25b10  shared/formulas/CombatFormulas.cpp:859
// src: PC_PDB_2019 0x142a25b10: fVATSRangeSpreadMax. One definition, two functions: its dynamic initializer 0x142a25b10 and its atexit
// destructor 0x142b9bcb0.
SettingT<GameSettingCollection> fVATSRangeSpreadMax("fVATSRangeSpreadMax", 2.0f);

// @f4 0x142a25b80  shared/formulas/CombatFormulas.cpp:872
// src: PC_PDB_2019 0x142a25b80: fVATSRangeSpreadUncertainty. One definition, two functions: its dynamic initializer 0x142a25b80 and its atexit
// destructor 0x142b9bcf0.
SettingT<GameSettingCollection> fVATSRangeSpreadUncertainty("fVATSRangeSpreadUncertainty", 0.2f);

// @f4 0x142a25bf0  shared/formulas/CombatFormulas.cpp:308
// src: PC_PDB_2019 0x142a25bf0: fVATSSafetyMaxAttackTime. One definition, two functions: its dynamic initializer 0x142a25bf0 and its atexit
// destructor 0x142b9bd30.
SettingT<GameSettingCollection> fVATSSafetyMaxAttackTime("fVATSSafetyMaxAttackTime", 8.0f);

// @f4 0x142a25e90  shared/formulas/CombatFormulas.cpp:865
// src: PC_PDB_2019 0x142a25e90: fVATSSkillFactor. One definition, two functions: its dynamic initializer 0x142a25e90 and its atexit
// destructor 0x142b9beb0.
SettingT<GameSettingCollection> fVATSSkillFactor("fVATSSkillFactor", 1.0f);

// @f4 0x142a25f70  shared/formulas/CombatFormulas.cpp:868
// src: PC_PDB_2019 0x142a25f70: fVATSStealthMult. One definition, two functions: its dynamic initializer 0x142a25f70 and its atexit
// destructor 0x142b9bf30.
SettingT<GameSettingCollection> fVATSStealthMult("fVATSStealthMult", 0.5f);

// @f4 0x142a25fe0  shared/formulas/CombatFormulas.cpp:336
// src: PC_PDB_2019 0x142a25fe0: fVATSStrangerDistance. One definition, two functions: its dynamic initializer 0x142a25fe0 and its atexit
// destructor 0x142b9bf70.
SettingT<GameSettingCollection> fVATSStrangerDistance("fVATSStrangerDistance", 256.0f);

// @f4 0x142a26050  shared/formulas/CombatFormulas.cpp:337
// src: PC_PDB_2019 0x142a26050: fVATSStrangerMaxDistance. One definition, two functions: its dynamic initializer 0x142a26050 and its atexit
// destructor 0x142b9bfb0.
SettingT<GameSettingCollection> fVATSStrangerMaxDistance("fVATSStrangerMaxDistance", 1000.0f);

// @f4 0x142a260c0  shared/formulas/CombatFormulas.cpp:339
// src: PC_PDB_2019 0x142a260c0: fVATSStrangerMaxHPPerc. One definition, two functions: its dynamic initializer 0x142a260c0 and its atexit
// destructor 0x142b9bff0.
SettingT<GameSettingCollection> fVATSStrangerMaxHPPerc("fVATSStrangerMaxHPPerc", 0.0f);

// @f4 0x142a26130  shared/formulas/CombatFormulas.cpp:345
// src: PC_PDB_2019 0x142a26130: fVATSTargetMaxNavmeshZOffsetAbove. One definition, two functions: its dynamic initializer 0x142a26130 and its atexit
// destructor 0x142b9c030.
SettingT<GameSettingCollection> fVATSTargetMaxNavmeshZOffsetAbove("fVATSTargetMaxNavmeshZOffsetAbove", 200.0f);

// @f4 0x142a261a0  shared/formulas/CombatFormulas.cpp:346
// src: PC_PDB_2019 0x142a261a0: fVATSTargetMaxNavmeshZOffsetBelow. One definition, two functions: its dynamic initializer 0x142a261a0 and its atexit
// destructor 0x142b9c070.
SettingT<GameSettingCollection> fVATSTargetMaxNavmeshZOffsetBelow("fVATSTargetMaxNavmeshZOffsetBelow", 30.0f);

// @f4 0x142a26210  shared/formulas/CombatFormulas.cpp:857
// src: PC_PDB_2019 0x142a26210: fVATSThrownWeaponRangeMult. One definition, two functions: its dynamic initializer 0x142a26210 and its atexit
// destructor 0x142b9c0b0.
SettingT<GameSettingCollection> fVATSThrownWeaponRangeMult("fVATSThrownWeaponRangeMult", 2.0f);

// @f4 0x142a26280  shared/formulas/CombatFormulas.cpp:1383
// src: PC_PDB_2019 0x142a26280: fWeaponAccuracyConeOfFireNormalizationMax. One definition, two functions: its dynamic initializer 0x142a26280 and its atexit
// destructor 0x142b9c0f0.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireNormalizationMax("fWeaponAccuracyConeOfFireNormalizationMax", 20.0f);

// @f4 0x142a262f0  shared/formulas/CombatFormulas.cpp:1382
// src: PC_PDB_2019 0x142a262f0: fWeaponAccuracyConeOfFireNormalizationMin. One definition, two functions: its dynamic initializer 0x142a262f0 and its atexit
// destructor 0x142b9c130.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireNormalizationMin("fWeaponAccuracyConeOfFireNormalizationMin", 0.0f);

// @f4 0x142a26360  shared/formulas/CombatFormulas.cpp:1389
// src: PC_PDB_2019 0x142a26360: fWeaponAccuracyConeOfFireWeight. One definition, two functions: its dynamic initializer 0x142a26360 and its atexit
// destructor 0x142b9c170.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireWeight("fWeaponAccuracyConeOfFireWeight", 0.6f);

// @f4 0x142a26440  shared/formulas/CombatFormulas.cpp:1386
// src: PC_PDB_2019 0x142a26440: fWeaponAccuracyFOVNormalizationMin. One definition, two functions: its dynamic initializer 0x142a26440 and its atexit
// destructor 0x142b9c1f0.
SettingT<GameSettingCollection> fWeaponAccuracyFOVNormalizationMin("fWeaponAccuracyFOVNormalizationMin", 0.0f);

// @f4 0x142a26520  shared/formulas/CombatFormulas.cpp:1385
// src: PC_PDB_2019 0x142a26520: fWeaponAccuracyRecoilNormalizationMax. One definition, two functions: its dynamic initializer 0x142a26520 and its atexit
// destructor 0x142b9c270.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilNormalizationMax("fWeaponAccuracyRecoilNormalizationMax", 30.0f);

// @f4 0x142a26590  shared/formulas/CombatFormulas.cpp:1384
// src: PC_PDB_2019 0x142a26590: fWeaponAccuracyRecoilNormalizationMin. One definition, two functions: its dynamic initializer 0x142a26590 and its atexit
// destructor 0x142b9c2b0.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilNormalizationMin("fWeaponAccuracyRecoilNormalizationMin", 0.0f);

// @f4 0x142a26600  shared/formulas/CombatFormulas.cpp:1390
// src: PC_PDB_2019 0x142a26600: fWeaponAccuracyRecoilWeight. One definition, two functions: its dynamic initializer 0x142a26600 and its atexit
// destructor 0x142b9c2f0.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilWeight("fWeaponAccuracyRecoilWeight", 0.2f);

// @f4 0x142a266e0  shared/formulas/CombatFormulas.cpp:519
// src: PC_PDB_2019 0x142a266e0: fWeaponBashMin. One definition, two functions: its dynamic initializer 0x142a266e0 and its atexit
// destructor 0x142b9c370.
SettingT<GameSettingCollection> fWeaponBashMin("fWeaponBashMin", 0.1f);

// @f4 0x142a267c0  shared/formulas/CombatFormulas.cpp:521
// src: PC_PDB_2019 0x142a267c0: fWeaponBashPCMin. One definition, two functions: its dynamic initializer 0x142a267c0 and its atexit
// destructor 0x142b9c3f0.
SettingT<GameSettingCollection> fWeaponBashPCMin("fWeaponBashPCMin", 0.1f);

// @f4 0x142a26830  shared/formulas/CombatFormulas.cpp:1720
// src: PC_PDB_2019 0x142a26830: fWeaponBashSkillUseBase. One definition, two functions: its dynamic initializer 0x142a26830 and its atexit
// destructor 0x142b9c430.
SettingT<GameSettingCollection> fWeaponBashSkillUseBase("fWeaponBashSkillUseBase", 1.0f);

// @f4 0x142a268a0  shared/formulas/CombatFormulas.cpp:1721
// src: PC_PDB_2019 0x142a268a0: fWeaponBashSkillUseMult. One definition, two functions: its dynamic initializer 0x142a268a0 and its atexit
// destructor 0x142b9c470.
SettingT<GameSettingCollection> fWeaponBashSkillUseMult("fWeaponBashSkillUseMult", 0.0f);

// @f4 0x142a26910  shared/formulas/CombatFormulas.cpp:1756
// src: PC_PDB_2019 0x142a26910: fWeaponBlockSkillUseBase. One definition, two functions: its dynamic initializer 0x142a26910 and its atexit
// destructor 0x142b9c4b0.
SettingT<GameSettingCollection> fWeaponBlockSkillUseBase("fWeaponBlockSkillUseBase", 0.0f);

// @f4 0x142a26980  shared/formulas/CombatFormulas.cpp:1757
// src: PC_PDB_2019 0x142a26980: fWeaponBlockSkillUseMult. One definition, two functions: its dynamic initializer 0x142a26980 and its atexit
// destructor 0x142b9c4f0.
SettingT<GameSettingCollection> fWeaponBlockSkillUseMult("fWeaponBlockSkillUseMult", 1.0f);

// @f4 0x142a269f0  shared/formulas/CombatFormulas.cpp:599
// src: PC_PDB_2019 0x142a269f0: fWeaponClutterKnockBipedScale. One definition, two functions: its dynamic initializer 0x142a269f0 and its atexit
// destructor 0x142b9c530.
SettingT<GameSettingCollection> fWeaponClutterKnockBipedScale("fWeaponClutterKnockBipedScale", 5.0f);

// @f4 0x142a26a60  shared/formulas/CombatFormulas.cpp:597
// src: PC_PDB_2019 0x142a26a60: fWeaponClutterKnockMaxWeaponMass. One definition, two functions: its dynamic initializer 0x142a26a60 and its atexit
// destructor 0x142b9c570.
SettingT<GameSettingCollection> fWeaponClutterKnockMaxWeaponMass("fWeaponClutterKnockMaxWeaponMass", 5.0f);

// @f4 0x142a26ad0  shared/formulas/CombatFormulas.cpp:598
// src: PC_PDB_2019 0x142a26ad0: fWeaponClutterKnockMinClutterMass. One definition, two functions: its dynamic initializer 0x142a26ad0 and its atexit
// destructor 0x142b9c5b0.
SettingT<GameSettingCollection> fWeaponClutterKnockMinClutterMass("fWeaponClutterKnockMinClutterMass", 15.0f);

// @f4 0x142a26d00  shared/formulas/CombatFormulas.cpp:362
// src: PC_PDB_2019 0x142a26d00: fWeaponConditionJam3. One definition, two functions: its dynamic initializer 0x142a26d00 and its atexit
// destructor 0x142b9c6f0.
SettingT<GameSettingCollection> fWeaponConditionJam3("fWeaponConditionJam3", 0.1f);

// @f4 0x142a26d70  shared/formulas/CombatFormulas.cpp:363
// src: PC_PDB_2019 0x142a26d70: fWeaponConditionJam4. One definition, two functions: its dynamic initializer 0x142a26d70 and its atexit
// destructor 0x142b9c730.
SettingT<GameSettingCollection> fWeaponConditionJam4("fWeaponConditionJam4", 0.05f);

// @f4 0x142a26de0  shared/formulas/CombatFormulas.cpp:364
// src: PC_PDB_2019 0x142a26de0: fWeaponConditionJam5. One definition, two functions: its dynamic initializer 0x142a26de0 and its atexit
// destructor 0x142b9c770.
SettingT<GameSettingCollection> fWeaponConditionJam5("fWeaponConditionJam5", 0.0f);

// @f4 0x142a26e50  shared/formulas/CombatFormulas.cpp:365
// src: PC_PDB_2019 0x142a26e50: fWeaponConditionJam6. One definition, two functions: its dynamic initializer 0x142a26e50 and its atexit
// destructor 0x142b9c7b0.
SettingT<GameSettingCollection> fWeaponConditionJam6("fWeaponConditionJam6", 0.0f);

// @f4 0x142a26f30  shared/formulas/CombatFormulas.cpp:367
// src: PC_PDB_2019 0x142a26f30: fWeaponConditionJam8. One definition, two functions: its dynamic initializer 0x142a26f30 and its atexit
// destructor 0x142b9c830.
SettingT<GameSettingCollection> fWeaponConditionJam8("fWeaponConditionJam8", 0.0f);

// @f4 0x142a27080  shared/formulas/CombatFormulas.cpp:384
// src: PC_PDB_2019 0x142a27080: fWeaponConditionRateOfFire1. One definition, two functions: its dynamic initializer 0x142a27080 and its atexit
// destructor 0x142b9c8f0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire1("fWeaponConditionRateOfFire1", 0.5f);

// @f4 0x142a27160  shared/formulas/CombatFormulas.cpp:386
// src: PC_PDB_2019 0x142a27160: fWeaponConditionRateOfFire3. One definition, two functions: its dynamic initializer 0x142a27160 and its atexit
// destructor 0x142b9c970.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire3("fWeaponConditionRateOfFire3", 0.6f);

// @f4 0x142a271d0  shared/formulas/CombatFormulas.cpp:387
// src: PC_PDB_2019 0x142a271d0: fWeaponConditionRateOfFire4. One definition, two functions: its dynamic initializer 0x142a271d0 and its atexit
// destructor 0x142b9c9b0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire4("fWeaponConditionRateOfFire4", 0.65f);

// @f4 0x142a27240  shared/formulas/CombatFormulas.cpp:388
// src: PC_PDB_2019 0x142a27240: fWeaponConditionRateOfFire5. One definition, two functions: its dynamic initializer 0x142a27240 and its atexit
// destructor 0x142b9c9f0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire5("fWeaponConditionRateOfFire5", 0.7f);

// @f4 0x142a272b0  shared/formulas/CombatFormulas.cpp:389
// src: PC_PDB_2019 0x142a272b0: fWeaponConditionRateOfFire6. One definition, two functions: its dynamic initializer 0x142a272b0 and its atexit
// destructor 0x142b9ca30.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire6("fWeaponConditionRateOfFire6", 0.75f);

// @f4 0x142a27320  shared/formulas/CombatFormulas.cpp:390
// src: PC_PDB_2019 0x142a27320: fWeaponConditionRateOfFire7. One definition, two functions: its dynamic initializer 0x142a27320 and its atexit
// destructor 0x142b9ca70.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire7("fWeaponConditionRateOfFire7", 0.8f);

// @f4 0x142a27390  shared/formulas/CombatFormulas.cpp:391
// src: PC_PDB_2019 0x142a27390: fWeaponConditionRateOfFire8. One definition, two functions: its dynamic initializer 0x142a27390 and its atexit
// destructor 0x142b9cab0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire8("fWeaponConditionRateOfFire8", 0.85f);

// @f4 0x142a27400  shared/formulas/CombatFormulas.cpp:392
// src: PC_PDB_2019 0x142a27400: fWeaponConditionRateOfFire9. One definition, two functions: its dynamic initializer 0x142a27400 and its atexit
// destructor 0x142b9caf0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire9("fWeaponConditionRateOfFire9", 0.9f);

// @f4 0x142a27470  shared/formulas/CombatFormulas.cpp:417
// src: PC_PDB_2019 0x142a27470: fWeaponConditionReloadJam10. One definition, two functions: its dynamic initializer 0x142a27470 and its atexit
// destructor 0x142b9cb30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam10("fWeaponConditionReloadJam10", 0.0f);

// @f4 0x142a274e0  shared/formulas/CombatFormulas.cpp:408
// src: PC_PDB_2019 0x142a274e0: fWeaponConditionReloadJam1. One definition, two functions: its dynamic initializer 0x142a274e0 and its atexit
// destructor 0x142b9cb70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam1("fWeaponConditionReloadJam1", 1.0f);

// @f4 0x142a27550  shared/formulas/CombatFormulas.cpp:409
// src: PC_PDB_2019 0x142a27550: fWeaponConditionReloadJam2. One definition, two functions: its dynamic initializer 0x142a27550 and its atexit
// destructor 0x142b9cbb0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam2("fWeaponConditionReloadJam2", 0.75f);

// @f4 0x142a275c0  shared/formulas/CombatFormulas.cpp:410
// src: PC_PDB_2019 0x142a275c0: fWeaponConditionReloadJam3. One definition, two functions: its dynamic initializer 0x142a275c0 and its atexit
// destructor 0x142b9cbf0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam3("fWeaponConditionReloadJam3", 0.5f);

// @f4 0x142a276a0  shared/formulas/CombatFormulas.cpp:412
// src: PC_PDB_2019 0x142a276a0: fWeaponConditionReloadJam5. One definition, two functions: its dynamic initializer 0x142a276a0 and its atexit
// destructor 0x142b9cc70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam5("fWeaponConditionReloadJam5", 0.1f);

// @f4 0x142a27710  shared/formulas/CombatFormulas.cpp:413
// src: PC_PDB_2019 0x142a27710: fWeaponConditionReloadJam6. One definition, two functions: its dynamic initializer 0x142a27710 and its atexit
// destructor 0x142b9ccb0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam6("fWeaponConditionReloadJam6", 0.0f);

// @f4 0x142a27780  shared/formulas/CombatFormulas.cpp:414
// src: PC_PDB_2019 0x142a27780: fWeaponConditionReloadJam7. One definition, two functions: its dynamic initializer 0x142a27780 and its atexit
// destructor 0x142b9ccf0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam7("fWeaponConditionReloadJam7", 0.0f);

// @f4 0x142a277f0  shared/formulas/CombatFormulas.cpp:415
// src: PC_PDB_2019 0x142a277f0: fWeaponConditionReloadJam8. One definition, two functions: its dynamic initializer 0x142a277f0 and its atexit
// destructor 0x142b9cd30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam8("fWeaponConditionReloadJam8", 0.0f);

// @f4 0x142a27860  shared/formulas/CombatFormulas.cpp:416
// src: PC_PDB_2019 0x142a27860: fWeaponConditionReloadJam9. One definition, two functions: its dynamic initializer 0x142a27860 and its atexit
// destructor 0x142b9cd70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam9("fWeaponConditionReloadJam9", 0.0f);

// @f4 0x142a278d0  shared/formulas/CombatFormulas.cpp:442
// src: PC_PDB_2019 0x142a278d0: fWeaponConditionSpread10. One definition, two functions: its dynamic initializer 0x142a278d0 and its atexit
// destructor 0x142b9cdb0.
SettingT<GameSettingCollection> fWeaponConditionSpread10("fWeaponConditionSpread10", 0.0f);

// @f4 0x142a27b00  shared/formulas/CombatFormulas.cpp:437
// src: PC_PDB_2019 0x142a27b00: fWeaponConditionSpread5. One definition, two functions: its dynamic initializer 0x142a27b00 and its atexit
// destructor 0x142b9cef0.
SettingT<GameSettingCollection> fWeaponConditionSpread5("fWeaponConditionSpread5", 0.5f);

// @f4 0x142a27be0  shared/formulas/CombatFormulas.cpp:439
// src: PC_PDB_2019 0x142a27be0: fWeaponConditionSpread7. One definition, two functions: its dynamic initializer 0x142a27be0 and its atexit
// destructor 0x142b9cf70.
SettingT<GameSettingCollection> fWeaponConditionSpread7("fWeaponConditionSpread7", 0.3f);

// @f4 0x142a27c50  shared/formulas/CombatFormulas.cpp:440
// src: PC_PDB_2019 0x142a27c50: fWeaponConditionSpread8. One definition, two functions: its dynamic initializer 0x142a27c50 and its atexit
// destructor 0x142b9cfb0.
SettingT<GameSettingCollection> fWeaponConditionSpread8("fWeaponConditionSpread8", 0.2f);

// @f4 0x142a27d30  shared/formulas/CombatFormulas.cpp:886
// src: PC_PDB_2019 0x142a27d30: fWeaponTwoHandedAnimationSpeedMult. One definition, two functions: its dynamic initializer 0x142a27d30 and its atexit
// destructor 0x142b9d030.
SettingT<GameSettingCollection> fWeaponTwoHandedAnimationSpeedMult("fWeaponTwoHandedAnimationSpeedMult", 1.5f);

// @f4 0x142a27da0  shared/formulas/CombatFormulas.cpp:646
// src: PC_PDB_2019 0x142a27da0: iAICombatMaxAllySummonCount. One definition, two functions: its dynamic initializer 0x142a27da0 and its atexit
// destructor 0x142b9d070.
SettingT<GameSettingCollection> iAICombatMaxAllySummonCount("iAICombatMaxAllySummonCount", 3);

// @f4 0x142a27e00  shared/formulas/CombatFormulas.cpp:657
// src: PC_PDB_2019 0x142a27e00: iAICombatMinDetection. One definition, two functions: its dynamic initializer 0x142a27e00 and its atexit
// destructor 0x142b9d0b0.
SettingT<GameSettingCollection> iAICombatMinDetection("iAICombatMinDetection", -50);

// @f4 0x142a27e60  shared/formulas/CombatFormulas.cpp:652
// src: PC_PDB_2019 0x142a27e60: iAICombatRestoreHealthPercentage. One definition, two functions: its dynamic initializer 0x142a27e60 and its atexit
// destructor 0x142b9d0f0.
SettingT<GameSettingCollection> iAICombatRestoreHealthPercentage("iAICombatRestoreHealthPercentage", 30);

// @f4 0x142a27ec0  shared/formulas/CombatFormulas.cpp:653
// src: PC_PDB_2019 0x142a27ec0: iAICombatRestoreMagickaPercentage. One definition, two functions: its dynamic initializer 0x142a27ec0 and its atexit
// destructor 0x142b9d130.
SettingT<GameSettingCollection> iAICombatRestoreMagickaPercentage("iAICombatRestoreMagickaPercentage", 30);

// @f4 0x142a27f20  shared/formulas/CombatFormulas.cpp:84
// src: PC_PDB_2019 0x142a27f20: iAIFleeMaxHitCount. One definition, two functions: its dynamic initializer 0x142a27f20 and its atexit
// destructor 0x142b9d170.
SettingT<GameSettingCollection> iAIFleeMaxHitCount("iAIFleeMaxHitCount", 3);

// @f4 0x142a27f80  shared/formulas/CombatFormulas.cpp:612
// src: PC_PDB_2019 0x142a27f80: iAINPCRacePowerChance. One definition, two functions: its dynamic initializer 0x142a27f80 and its atexit
// destructor 0x142b9d1b0.
SettingT<GameSettingCollection> iAINPCRacePowerChance("iAINPCRacePowerChance", 5);

// @f4 0x142a27fe0  shared/formulas/CombatFormulas.cpp:561
// src: PC_PDB_2019 0x142a27fe0: iAimingNumIterations. One definition, two functions: its dynamic initializer 0x142a27fe0 and its atexit
// destructor 0x142b9d1f0.
SettingT<GameSettingCollection> iAimingNumIterations("iAimingNumIterations", 10);

// @f4 0x142a28040  shared/formulas/CombatFormulas.cpp:474
// src: PC_PDB_2019 0x142a28040: iArmorDamageBootsChance. One definition, two functions: its dynamic initializer 0x142a28040 and its atexit
// destructor 0x142b9d230.
SettingT<GameSettingCollection> iArmorDamageBootsChance("iArmorDamageBootsChance", 10);

// @f4 0x142a280a0  shared/formulas/CombatFormulas.cpp:470
// src: PC_PDB_2019 0x142a280a0: iArmorDamageCuirassChance. One definition, two functions: its dynamic initializer 0x142a280a0 and its atexit
// destructor 0x142b9d270.
SettingT<GameSettingCollection> iArmorDamageCuirassChance("iArmorDamageCuirassChance", 25);

// @f4 0x142a28100  shared/formulas/CombatFormulas.cpp:473
// src: PC_PDB_2019 0x142a28100: iArmorDamageGauntletsChance. One definition, two functions: its dynamic initializer 0x142a28100 and its atexit
// destructor 0x142b9d2b0.
SettingT<GameSettingCollection> iArmorDamageGauntletsChance("iArmorDamageGauntletsChance", 10);

// @f4 0x142a28160  shared/formulas/CombatFormulas.cpp:471
// src: PC_PDB_2019 0x142a28160: iArmorDamageGreavesChance. One definition, two functions: its dynamic initializer 0x142a28160 and its atexit
// destructor 0x142b9d2f0.
SettingT<GameSettingCollection> iArmorDamageGreavesChance("iArmorDamageGreavesChance", 15);

// @f4 0x142a281c0  shared/formulas/CombatFormulas.cpp:472
// src: PC_PDB_2019 0x142a281c0: iArmorDamageHelmChance. One definition, two functions: its dynamic initializer 0x142a281c0 and its atexit
// destructor 0x142b9d330.
SettingT<GameSettingCollection> iArmorDamageHelmChance("iArmorDamageHelmChance", 10);

// @f4 0x142a28220  shared/formulas/CombatFormulas.cpp:475
// src: PC_PDB_2019 0x142a28220: iArmorDamageShieldChance. One definition, two functions: its dynamic initializer 0x142a28220 and its atexit
// destructor 0x142b9d370.
SettingT<GameSettingCollection> iArmorDamageShieldChance("iArmorDamageShieldChance", 30);

// @f4 0x142a28280  shared/formulas/CombatFormulas.cpp:562
// src: PC_PDB_2019 0x142a28280: iArrowInventoryChance. One definition, two functions: its dynamic initializer 0x142a28280 and its atexit
// destructor 0x142b9d3b0.
SettingT<GameSettingCollection> iArrowInventoryChance("iArrowInventoryChance", 50);

// @f4 0x142a282e0  shared/formulas/CombatFormulas.cpp:804
// src: PC_PDB_2019 0x142a282e0: iArrowMaxCount. One definition, two functions: its dynamic initializer 0x142a282e0 and its atexit
// destructor 0x142b9d3f0.
SettingT<GameSettingCollection> iArrowMaxCount("iArrowMaxCount", 32);

// @f4 0x142a28340  shared/formulas/CombatFormulas.cpp:106
// src: PC_PDB_2019 0x142a28340: iAvoidHurtingNonTargetsResponsibility. One definition, two functions: its dynamic initializer 0x142a28340 and its atexit
// destructor 0x142b9d430.
SettingT<GameSettingCollection> iAvoidHurtingNonTargetsResponsibility("iAvoidHurtingNonTargetsResponsibility", 50);

// @f4 0x142a283a0  shared/formulas/CombatFormulas.cpp:148
// src: PC_PDB_2019 0x142a283a0: iBallisticProjectilePathPickSegments. One definition, two functions: its dynamic initializer 0x142a283a0 and its atexit
// destructor 0x142b9d470.
SettingT<GameSettingCollection> iBallisticProjectilePathPickSegments("iBallisticProjectilePathPickSegments", 4);

// @f4 0x142a28400  shared/formulas/CombatFormulas.cpp:149
// src: PC_PDB_2019 0x142a28400: iBallisticProjectilePathPickSegmentsPlayer. One definition, two functions: its dynamic initializer 0x142a28400 and its atexit
// destructor 0x142b9d4b0.
SettingT<GameSettingCollection> iBallisticProjectilePathPickSegmentsPlayer("iBallisticProjectilePathPickSegmentsPlayer", 32);

// @f4 0x142a28460  shared/formulas/CombatFormulas.cpp:705
// src: PC_PDB_2019 0x142a28460: iBloodSplatterMaxCount. One definition, two functions: its dynamic initializer 0x142a28460 and its atexit
// destructor 0x142b9d4f0.
SettingT<GameSettingCollection> iBloodSplatterMaxCount("iBloodSplatterMaxCount", 10);

// @f4 0x142a284c0  shared/formulas/CombatFormulas.cpp:635
// src: PC_PDB_2019 0x142a284c0: iCombatCastDrainMinimumValue. One definition, two functions: its dynamic initializer 0x142a284c0 and its atexit
// destructor 0x142b9d530.
SettingT<GameSettingCollection> iCombatCastDrainMinimumValue("iCombatCastDrainMinimumValue", 1);

// @f4 0x142a28520  shared/formulas/CombatFormulas.cpp:854
// src: PC_PDB_2019 0x142a28520: iCombatDismemberPartChance. One definition, two functions: its dynamic initializer 0x142a28520 and its atexit
// destructor 0x142b9d570.
SettingT<GameSettingCollection> iCombatDismemberPartChance("iCombatDismemberPartChance", 25);

// @f4 0x142a28580  shared/formulas/CombatFormulas.cpp:855
// src: PC_PDB_2019 0x142a28580: iCombatExplodePartChance. One definition, two functions: its dynamic initializer 0x142a28580 and its atexit
// destructor 0x142b9d5b0.
SettingT<GameSettingCollection> iCombatExplodePartChance("iCombatExplodePartChance", 5);

// @f4 0x142a285e0  shared/formulas/CombatFormulas.cpp:616
// src: PC_PDB_2019 0x142a285e0: iCombatHighPriorityModifier. One definition, two functions: its dynamic initializer 0x142a285e0 and its atexit
// destructor 0x142b9d5f0.
SettingT<GameSettingCollection> iCombatHighPriorityModifier("iCombatHighPriorityModifier", 100);

// @f4 0x142a28640  shared/formulas/CombatFormulas.cpp:100
// src: PC_PDB_2019 0x142a28640: iCombatTargetPlayerSoftCap. One definition, two functions: its dynamic initializer 0x142a28640 and its atexit
// destructor 0x142b9d630.
SettingT<GameSettingCollection> iCombatTargetPlayerSoftCap("iCombatTargetPlayerSoftCap", 15);

// @f4 0x142a286a0  shared/formulas/CombatFormulas.cpp:537
// src: PC_PDB_2019 0x142a286a0: iDebrisMaxCount. One definition, two functions: its dynamic initializer 0x142a286a0 and its atexit
// destructor 0x142b9d670.
SettingT<GameSettingCollection> iDebrisMaxCount("iDebrisMaxCount", 25);

// @f4 0x142a28700  shared/formulas/CombatFormulas.cpp:689
// src: PC_PDB_2019 0x142a28700: iDismemberBloodDecalCount. One definition, two functions: its dynamic initializer 0x142a28700 and its atexit
// destructor 0x142b9d6b0.
SettingT<GameSettingCollection> iDismemberBloodDecalCount("iDismemberBloodDecalCount", 10);

// @f4 0x142a28760  shared/formulas/CombatFormulas.cpp:292
// src: PC_PDB_2019 0x142a28760: iIronSightsDOFMode. One definition, two functions: its dynamic initializer 0x142a28760 and its atexit
// destructor 0x142b9d6f0.
SettingT<GameSettingCollection> iIronSightsDOFMode("iIronSightsDOFMode", 1);

// @f4 0x142a287c0  shared/formulas/CombatFormulas.cpp:2309
// src: PC_PDB_2019 0x142a287c0: iKillCamLevelOffset. One definition, two functions: its dynamic initializer 0x142a287c0 and its atexit
// destructor 0x142b9d730.
SettingT<GameSettingCollection> iKillCamLevelOffset("iKillCamLevelOffset", 4);

// @f4 0x142a28820  shared/formulas/CombatFormulas.cpp:151
// src: PC_PDB_2019 0x142a28820: iLargeProjectilePickCount. One definition, two functions: its dynamic initializer 0x142a28820 and its atexit
// destructor 0x142b9d770.
SettingT<GameSettingCollection> iLargeProjectilePickCount("iLargeProjectilePickCount", 4);

// @f4 0x142a28880  shared/formulas/CombatFormulas.cpp:684
// src: PC_PDB_2019 0x142a28880: iMessCrippledLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a28880 and its atexit
// destructor 0x142b9d7b0.
SettingT<GameSettingCollection> iMessCrippledLimbExplodeBonus("iMessCrippledLimbExplodeBonus", 50);

// @f4 0x142a288e0  shared/formulas/CombatFormulas.cpp:682
// src: PC_PDB_2019 0x142a288e0: iMessIntactLimbDismemberChance. One definition, two functions: its dynamic initializer 0x142a288e0 and its atexit
// destructor 0x142b9d7f0.
SettingT<GameSettingCollection> iMessIntactLimbDismemberChance("iMessIntactLimbDismemberChance", 75);

// @f4 0x142a28940  shared/formulas/CombatFormulas.cpp:683
// src: PC_PDB_2019 0x142a28940: iMessIntactLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a28940 and its atexit
// destructor 0x142b9d830.
SettingT<GameSettingCollection> iMessIntactLimbExplodeBonus("iMessIntactLimbExplodeBonus", 50);

// @f4 0x142a289a0  shared/formulas/CombatFormulas.cpp:685
// src: PC_PDB_2019 0x142a289a0: iMessTargetedLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a289a0 and its atexit
// destructor 0x142b9d870.
SettingT<GameSettingCollection> iMessTargetedLimbExplodeBonus("iMessTargetedLimbExplodeBonus", 50);

// @f4 0x142a28a00  shared/formulas/CombatFormulas.cpp:686
// src: PC_PDB_2019 0x142a28a00: iMessTorsoExplodeChance. One definition, two functions: its dynamic initializer 0x142a28a00 and its atexit
// destructor 0x142b9d8b0.
SettingT<GameSettingCollection> iMessTorsoExplodeChance("iMessTorsoExplodeChance", 50);

// @f4 0x142a28a60  shared/formulas/CombatFormulas.cpp:574
// src: PC_PDB_2019 0x142a28a60: iMineDisarmExperience. One definition, two functions: its dynamic initializer 0x142a28a60 and its atexit
// destructor 0x142b9d8f0.
SettingT<GameSettingCollection> iMineDisarmExperience("iMineDisarmExperience", 0);

// @f4 0x142a28ac0  shared/formulas/CombatFormulas.cpp:949
// src: PC_PDB_2019 0x142a28ac0: iPartialCrippleAV. One definition, two functions: its dynamic initializer 0x142a28ac0 and its atexit
// destructor 0x142b9d930.
SettingT<GameSettingCollection> iPartialCrippleAV("iPartialCrippleAV", 30);

// @f4 0x142a28b20  shared/formulas/CombatFormulas.cpp:620
// src: PC_PDB_2019 0x142a28b20: iPerkAttackDisarmChance. One definition, two functions: its dynamic initializer 0x142a28b20 and its atexit
// destructor 0x142b9d970.
SettingT<GameSettingCollection> iPerkAttackDisarmChance("iPerkAttackDisarmChance", 5);

// @f4 0x142a28b80  shared/formulas/CombatFormulas.cpp:621
// src: PC_PDB_2019 0x142a28b80: iPerkBlockDisarmChance. One definition, two functions: its dynamic initializer 0x142a28b80 and its atexit
// destructor 0x142b9d9b0.
SettingT<GameSettingCollection> iPerkBlockDisarmChance("iPerkBlockDisarmChance", 5);

// @f4 0x142a28be0  shared/formulas/CombatFormulas.cpp:622
// src: PC_PDB_2019 0x142a28be0: iPerkBlockStaggerChance. One definition, two functions: its dynamic initializer 0x142a28be0 and its atexit
// destructor 0x142b9d9f0.
SettingT<GameSettingCollection> iPerkBlockStaggerChance("iPerkBlockStaggerChance", 5);

// @f4 0x142a28c40  shared/formulas/CombatFormulas.cpp:957
// src: PC_PDB_2019 0x142a28c40: iPerkGrenadeTrajectorySplineColor. One definition, two functions: its dynamic initializer 0x142a28c40 and its atexit
// destructor 0x142b9da30.
SettingT<GameSettingCollection> iPerkGrenadeTrajectorySplineColor("iPerkGrenadeTrajectorySplineColor", 7076989);

// @f4 0x142a28ca0  shared/formulas/CombatFormulas.cpp:958
// src: PC_PDB_2019 0x142a28ca0: iPerkGrenadeTrajectorySplineSliceCount. One definition, two functions: its dynamic initializer 0x142a28ca0 and its atexit
// destructor 0x142b9da70.
SettingT<GameSettingCollection> iPerkGrenadeTrajectorySplineSliceCount("iPerkGrenadeTrajectorySplineSliceCount", 12);

// @f4 0x142a28d00  shared/formulas/CombatFormulas.cpp:967
// src: PC_PDB_2019 0x142a28d00: iPerkGrenadeTrajectoryStartSegmentCount. One definition, two functions: its dynamic initializer 0x142a28d00 and its atexit
// destructor 0x142b9dab0.
SettingT<GameSettingCollection> iPerkGrenadeTrajectoryStartSegmentCount("iPerkGrenadeTrajectoryStartSegmentCount", 10);

// @f4 0x142a28d60  shared/formulas/CombatFormulas.cpp:627
// src: PC_PDB_2019 0x142a28d60: iPerkHandToHandBlockRecoilChance. One definition, two functions: its dynamic initializer 0x142a28d60 and its atexit
// destructor 0x142b9daf0.
SettingT<GameSettingCollection> iPerkHandToHandBlockRecoilChance("iPerkHandToHandBlockRecoilChance", 25);

// @f4 0x142a28dc0  shared/formulas/CombatFormulas.cpp:630
// src: PC_PDB_2019 0x142a28dc0: iPerkLightArmorMasterMinSum. One definition, two functions: its dynamic initializer 0x142a28dc0 and its atexit
// destructor 0x142b9db30.
SettingT<GameSettingCollection> iPerkLightArmorMasterMinSum("iPerkLightArmorMasterMinSum", 5);

// @f4 0x142a28e20  shared/formulas/CombatFormulas.cpp:624
// src: PC_PDB_2019 0x142a28e20: iPerkMarksmanKnockdownChance. One definition, two functions: its dynamic initializer 0x142a28e20 and its atexit
// destructor 0x142b9db70.
SettingT<GameSettingCollection> iPerkMarksmanKnockdownChance("iPerkMarksmanKnockdownChance", 5);

// @f4 0x142a28e80  shared/formulas/CombatFormulas.cpp:625
// src: PC_PDB_2019 0x142a28e80: iPerkMarksmanParalyzeChance. One definition, two functions: its dynamic initializer 0x142a28e80 and its atexit
// destructor 0x142b9dbb0.
SettingT<GameSettingCollection> iPerkMarksmanParalyzeChance("iPerkMarksmanParalyzeChance", 5);

// @f4 0x142a28ee0  shared/formulas/CombatFormulas.cpp:931
// src: PC_PDB_2019 0x142a28ee0: iPlayerCoverPeekIntervalCount. One definition, two functions: its dynamic initializer 0x142a28ee0 and its atexit
// destructor 0x142b9dbf0.
SettingT<GameSettingCollection> iPlayerCoverPeekIntervalCount("iPlayerCoverPeekIntervalCount", 8);

// @f4 0x142a28f40  shared/formulas/CombatFormulas.cpp:932
// src: PC_PDB_2019 0x142a28f40: iPlayerCoverPeekOverIntervalCount. One definition, two functions: its dynamic initializer 0x142a28f40 and its atexit
// destructor 0x142b9dc30.
SettingT<GameSettingCollection> iPlayerCoverPeekOverIntervalCount("iPlayerCoverPeekOverIntervalCount", 2);

// @f4 0x142a28fa0  shared/formulas/CombatFormulas.cpp:563
// src: PC_PDB_2019 0x142a28fa0: iProjectileMaxRefCount. One definition, two functions: its dynamic initializer 0x142a28fa0 and its atexit
// destructor 0x142b9dc70.
SettingT<GameSettingCollection> iProjectileMaxRefCount("iProjectileMaxRefCount", 15);

// @f4 0x142a29000  shared/formulas/CombatFormulas.cpp:583
// src: PC_PDB_2019 0x142a29000: iProjectileMineShooterCanTrigger. One definition, two functions: its dynamic initializer 0x142a29000 and its atexit
// destructor 0x142b9dcb0.
SettingT<GameSettingCollection> iProjectileMineShooterCanTrigger("iProjectileMineShooterCanTrigger", 0);

// @f4 0x142a29060  shared/formulas/CombatFormulas.cpp:557
// src: PC_PDB_2019 0x142a29060: iStaggerAttackChance. One definition, two functions: its dynamic initializer 0x142a29060 and its atexit
// destructor 0x142b9dcf0.
SettingT<GameSettingCollection> iStaggerAttackChance("iStaggerAttackChance", 100);

// @f4 0x142a290c0  shared/formulas/CombatFormulas.cpp:558
// src: PC_PDB_2019 0x142a290c0: iStaggerBlockOffset. One definition, two functions: its dynamic initializer 0x142a290c0 and its atexit
// destructor 0x142b9dd30.
SettingT<GameSettingCollection> iStaggerBlockOffset("iStaggerBlockOffset", 1);

// @f4 0x142a29120  shared/formulas/CombatFormulas.cpp:304
// src: PC_PDB_2019 0x142a29120: iVATSCameraHitDist. One definition, two functions: its dynamic initializer 0x142a29120 and its atexit
// destructor 0x142b9dd70.
SettingT<GameSettingCollection> iVATSCameraHitDist("iVATSCameraHitDist", 100);

// @f4 0x142a29180  shared/formulas/CombatFormulas.cpp:338
// src: PC_PDB_2019 0x142a29180: iVATSStrangerMaxHP. One definition, two functions: its dynamic initializer 0x142a29180 and its atexit
// destructor 0x142b9ddb0.
SettingT<GameSettingCollection> iVATSStrangerMaxHP("iVATSStrangerMaxHP", 50);

// @f4 0x142a291e0  shared/formulas/CombatFormulas.cpp:736
// src: PC_PDB_2019 0x142a291e0: iWeaponCriticalHitDropChance. One definition, two functions: its dynamic initializer 0x142a291e0 and its atexit
// destructor 0x142b9ddf0.
SettingT<GameSettingCollection> iWeaponCriticalHitDropChance("iWeaponCriticalHitDropChance", 100);

// @f4 0x142a29240  shared/formulas/CombatFormulas.cpp:660
// src: PC_PDB_2019 0x142a29240: sActivateCreatureCalmed. One definition, two functions: its dynamic initializer 0x142a29240 and its atexit
// destructor 0x142b9de30.
SettingT<GameSettingCollection> sActivateCreatureCalmed("sActivateCreatureCalmed", "The creature is calmed and cannot respond.");

// @f4 0x142a292a0  shared/formulas/CombatFormulas.cpp:659
// src: PC_PDB_2019 0x142a292a0: sActivateNPCCalmed. One definition, two functions: its dynamic initializer 0x142a292a0 and its atexit
// destructor 0x142b9de70.
SettingT<GameSettingCollection> sActivateNPCCalmed("sActivateNPCCalmed", "is calmed and cannot respond.");

// @f4 0x142a29300  shared/formulas/CombatFormulas.cpp:601
// src: PC_PDB_2019 0x142a29300: sBloodParticleDefault. One definition, two functions: its dynamic initializer 0x142a29300 and its atexit
// destructor 0x142b9deb0.
SettingT<GameSettingCollection> sBloodParticleDefault("sBloodParticleDefault", "Effects\\BloodSpray.nif");

// @f4 0x142a29360  shared/formulas/CombatFormulas.cpp:605
// src: PC_PDB_2019 0x142a29360: sBloodParticleMeleeDefault. One definition, two functions: its dynamic initializer 0x142a29360 and its atexit
// destructor 0x142b9def0.
SettingT<GameSettingCollection> sBloodParticleMeleeDefault("sBloodParticleMeleeDefault", "Effects\\ImpactMeleeBloodSpray01.nif");

// @f4 0x142a293c0  shared/formulas/CombatFormulas.cpp:713
// src: PC_PDB_2019 0x142a293c0: sBloodSplatterAlpha01OPTFilename. One definition, two functions: its dynamic initializer 0x142a293c0 and its atexit
// destructor 0x142b9df30.
SettingT<GameSettingCollection> sBloodSplatterAlpha01OPTFilename("sBloodSplatterAlpha01OPTFilename", "Textures\\Gore\\ScreenBloodAlpha01OPT.dds");

// @f4 0x142a29420  shared/formulas/CombatFormulas.cpp:714
// src: PC_PDB_2019 0x142a29420: sBloodSplatterColor01OPTFilename. One definition, two functions: its dynamic initializer 0x142a29420 and its atexit
// destructor 0x142b9df70.
SettingT<GameSettingCollection> sBloodSplatterColor01OPTFilename("sBloodSplatterColor01OPTFilename", "Textures\\Gore\\ScreenBloodColor01OPT.dds");

// @f4 0x142a29480  shared/formulas/CombatFormulas.cpp:715
// src: PC_PDB_2019 0x142a29480: sBloodSplatterFlare01Filename. One definition, two functions: its dynamic initializer 0x142a29480 and its atexit
// destructor 0x142b9dfb0.
SettingT<GameSettingCollection> sBloodSplatterFlare01Filename("sBloodSplatterFlare01Filename", "Textures\\Effects\\FXBloodFlare.dds");

// @f4 0x142a294e0  shared/formulas/CombatFormulas.cpp:604
// src: PC_PDB_2019 0x142a294e0: sBloodTextureDefault. One definition, two functions: its dynamic initializer 0x142a294e0 and its atexit
// destructor 0x142b9dff0.
SettingT<GameSettingCollection> sBloodTextureDefault("sBloodTextureDefault", "Effects\\blooddecal.dds");

// @f4 0x142a29540  shared/formulas/CombatFormulas.cpp:602
// src: PC_PDB_2019 0x142a29540: sDismemberParticleDefault. One definition, two functions: its dynamic initializer 0x142a29540 and its atexit
// destructor 0x142b9e030.
SettingT<GameSettingCollection> sDismemberParticleDefault("sDismemberParticleDefault", "Gore\\BloodSprayLimb01.nif");

// @f4 0x142a295a0  shared/formulas/CombatFormulas.cpp:603
// src: PC_PDB_2019 0x142a295a0: sDismemberRobotParticleDefault. One definition, two functions: its dynamic initializer 0x142a295a0 and its atexit
// destructor 0x142b9e070.
SettingT<GameSettingCollection> sDismemberRobotParticleDefault("sDismemberRobotParticleDefault", "Gore\\RobotLimbSpray01.nif");

// @f4 0x142a29600  shared/formulas/CombatFormulas.cpp:607
// src: PC_PDB_2019 0x142a29600: sImpactParticleConcreteDefault. One definition, two functions: its dynamic initializer 0x142a29600 and its atexit
// destructor 0x142b9e0b0.
SettingT<GameSettingCollection> sImpactParticleConcreteDefault("sImpactParticleConcreteDefault", "Effects\\ImpactBallisticConcrete01.nif");

// @f4 0x142a29660  shared/formulas/CombatFormulas.cpp:606
// src: PC_PDB_2019 0x142a29660: sImpactParticleMetalDefault. One definition, two functions: its dynamic initializer 0x142a29660 and its atexit
// destructor 0x142b9e0f0.
SettingT<GameSettingCollection> sImpactParticleMetalDefault("sImpactParticleMetalDefault", "Effects\\ImpactBallisticMetal01.nif");

// @f4 0x142a296c0  shared/formulas/CombatFormulas.cpp:608
// src: PC_PDB_2019 0x142a296c0: sImpactParticleWoodDefault. One definition, two functions: its dynamic initializer 0x142a296c0 and its atexit
// destructor 0x142b9e130.
SettingT<GameSettingCollection> sImpactParticleWoodDefault("sImpactParticleWoodDefault", "Effects\\ImpactBallisticWood01.nif");

// @f4 0x142a29720  shared/formulas/CombatFormulas.cpp:614
// src: PC_PDB_2019 0x142a29720: sNormalWeaponsResisted. One definition, two functions: its dynamic initializer 0x142a29720 and its atexit
// destructor 0x142b9e170.
SettingT<GameSettingCollection> sNormalWeaponsResisted("sNormalWeaponsResisted", "Your attack has no effect.");

// @f4 0x142b92530
namespace ns_atexit_bAutoAimBasedOnDistance {
// src: PC_PDB_2019 0x142a15160: bAutoAimBasedOnDistance. One definition, two functions: its dynamic initializer 0x142a15160 and its atexit
// destructor 0x142b92530.
SettingT<GameSettingCollection> bAutoAimBasedOnDistance("bAutoAimBasedOnDistance", false);
}   // namespace ns_atexit_bAutoAimBasedOnDistance

// @f4 0x142b92570
// src: PC_PDB_2019 0x142a151c0: fAICombatFleeScoreThreshold. One definition, two functions: its dynamic initializer 0x142a151c0 and its atexit
// destructor 0x142b92570.
SettingT<GameSettingCollection> fAICombatFleeScoreThreshold("fAICombatFleeScoreThreshold", 10.0f);

// @f4 0x142b925b0
namespace ns_atexit_fAICombatNoAreaEffectAllyDistance {
// src: PC_PDB_2019 0x142a15230: fAICombatNoAreaEffectAllyDistance. One definition, two functions: its dynamic initializer 0x142a15230 and its atexit
// destructor 0x142b925b0.
SettingT<GameSettingCollection> fAICombatNoAreaEffectAllyDistance("fAICombatNoAreaEffectAllyDistance", 350.0f);
}   // namespace ns_atexit_fAICombatNoAreaEffectAllyDistance

// @f4 0x142b925f0
// src: PC_PDB_2019 0x142a152a0: fAICombatNoTargetLOSPriorityMult. One definition, two functions: its dynamic initializer 0x142a152a0 and its atexit
// destructor 0x142b925f0.
SettingT<GameSettingCollection> fAICombatNoTargetLOSPriorityMult("fAICombatNoTargetLOSPriorityMult", 1.0f);

// @f4 0x142b92630
// src: PC_PDB_2019 0x142a15310: fAICombatSlopeDifference. One definition, two functions: its dynamic initializer 0x142a15310 and its atexit
// destructor 0x142b92630.
SettingT<GameSettingCollection> fAICombatSlopeDifference("fAICombatSlopeDifference", 48.0f);

// @f4 0x142b92670
namespace ns_atexit_fAICombatTargetUnreachablePriorityMult {
// src: PC_PDB_2019 0x142a15380: fAICombatTargetUnreachablePriorityMult. One definition, two functions: its dynamic initializer 0x142a15380 and its atexit
// destructor 0x142b92670.
SettingT<GameSettingCollection> fAICombatTargetUnreachablePriorityMult("fAICombatTargetUnreachablePriorityMult", 0.25f);
}   // namespace ns_atexit_fAICombatTargetUnreachablePriorityMult

// @f4 0x142b926b0
namespace ns_atexit_fAICombatUnreachableTargetPriorityMult {
// src: PC_PDB_2019 0x142a153f0: fAICombatUnreachableTargetPriorityMult. One definition, two functions: its dynamic initializer 0x142a153f0 and its atexit
// destructor 0x142b926b0.
SettingT<GameSettingCollection> fAICombatUnreachableTargetPriorityMult("fAICombatUnreachableTargetPriorityMult", 0.9f);
}   // namespace ns_atexit_fAICombatUnreachableTargetPriorityMult

// @f4 0x142b926f0
namespace ns_atexit_fAIDodgeDecisionBase {
// src: PC_PDB_2019 0x142a15460: fAIDodgeDecisionBase. One definition, two functions: its dynamic initializer 0x142a15460 and its atexit
// destructor 0x142b926f0.
SettingT<GameSettingCollection> fAIDodgeDecisionBase("fAIDodgeDecisionBase", 10.0f);
}   // namespace ns_atexit_fAIDodgeDecisionBase

// @f4 0x142b92730
namespace ns_atexit_fAIDodgeFavorLeftRightMult {
// src: PC_PDB_2019 0x142a154d0: fAIDodgeFavorLeftRightMult. One definition, two functions: its dynamic initializer 0x142a154d0 and its atexit
// destructor 0x142b92730.
SettingT<GameSettingCollection> fAIDodgeFavorLeftRightMult("fAIDodgeFavorLeftRightMult", 2.0f);
}   // namespace ns_atexit_fAIDodgeFavorLeftRightMult

// @f4 0x142b92770
// src: PC_PDB_2019 0x142a15540: fAIDodgeVerticalRangedAttackMult. One definition, two functions: its dynamic initializer 0x142a15540 and its atexit
// destructor 0x142b92770.
SettingT<GameSettingCollection> fAIDodgeVerticalRangedAttackMult("fAIDodgeVerticalRangedAttackMult", 0.1f);

// @f4 0x142b927b0
// src: PC_PDB_2019 0x142a155b0: fAIDodgeWalkChance. One definition, two functions: its dynamic initializer 0x142a155b0 and its atexit
// destructor 0x142b927b0.
SettingT<GameSettingCollection> fAIDodgeWalkChance("fAIDodgeWalkChance", 75.0f);

// @f4 0x142b927f0
// src: PC_PDB_2019 0x142a15620: fAIExplosiveWeaponDamageMult. One definition, two functions: its dynamic initializer 0x142a15620 and its atexit
// destructor 0x142b927f0.
SettingT<GameSettingCollection> fAIExplosiveWeaponDamageMult("fAIExplosiveWeaponDamageMult", 1.0f);

// @f4 0x142b92830
// src: PC_PDB_2019 0x142a15690: fAIExplosiveWeaponRangeMult. One definition, two functions: its dynamic initializer 0x142a15690 and its atexit
// destructor 0x142b92830.
SettingT<GameSettingCollection> fAIExplosiveWeaponRangeMult("fAIExplosiveWeaponRangeMult", 1.0f);

// @f4 0x142b92870
// src: PC_PDB_2019 0x142a15700: fAIFaceTargetAnimationAngle. One definition, two functions: its dynamic initializer 0x142a15700 and its atexit
// destructor 0x142b92870.
SettingT<GameSettingCollection> fAIFaceTargetAnimationAngle("fAIFaceTargetAnimationAngle", 35.0f);

// @f4 0x142b928b0
namespace ns_atexit_fAIFleeConfBase {
// src: PC_PDB_2019 0x142a15770: fAIFleeConfBase. One definition, two functions: its dynamic initializer 0x142a15770 and its atexit
// destructor 0x142b928b0.
SettingT<GameSettingCollection> fAIFleeConfBase("fAIFleeConfBase", 40.0f);
}   // namespace ns_atexit_fAIFleeConfBase

// @f4 0x142b928f0
namespace ns_atexit_fAIFleeConfMult {
// src: PC_PDB_2019 0x142a157e0: fAIFleeConfMult. One definition, two functions: its dynamic initializer 0x142a157e0 and its atexit
// destructor 0x142b928f0.
SettingT<GameSettingCollection> fAIFleeConfMult("fAIFleeConfMult", -0.5f);
}   // namespace ns_atexit_fAIFleeConfMult

// @f4 0x142b92930
namespace ns_atexit_fAIFleeHealthMult {
// src: PC_PDB_2019 0x142a15850: fAIFleeHealthMult. One definition, two functions: its dynamic initializer 0x142a15850 and its atexit
// destructor 0x142b92930.
SettingT<GameSettingCollection> fAIFleeHealthMult("fAIFleeHealthMult", 20.0f);
}   // namespace ns_atexit_fAIFleeHealthMult

// @f4 0x142b92970
namespace ns_atexit_fAIFleeSuccessTimeout {
// src: PC_PDB_2019 0x142a158c0: fAIFleeSuccessTimeout. One definition, two functions: its dynamic initializer 0x142a158c0 and its atexit
// destructor 0x142b92970.
SettingT<GameSettingCollection> fAIFleeSuccessTimeout("fAIFleeSuccessTimeout", 120.0f);
}   // namespace ns_atexit_fAIFleeSuccessTimeout

// @f4 0x142b929b0
namespace ns_atexit_fAIMagicSpellMult {
// src: PC_PDB_2019 0x142a15930: fAIMagicSpellMult. One definition, two functions: its dynamic initializer 0x142a15930 and its atexit
// destructor 0x142b929b0.
SettingT<GameSettingCollection> fAIMagicSpellMult("fAIMagicSpellMult", 3.0f);
}   // namespace ns_atexit_fAIMagicSpellMult

// @f4 0x142b929f0
namespace ns_atexit_fAIMagicTimer {
// src: PC_PDB_2019 0x142a159a0: fAIMagicTimer. One definition, two functions: its dynamic initializer 0x142a159a0 and its atexit
// destructor 0x142b929f0.
SettingT<GameSettingCollection> fAIMagicTimer("fAIMagicTimer", 3.0f);
}   // namespace ns_atexit_fAIMagicTimer

// @f4 0x142b92a30
// src: PC_PDB_2019 0x142a15a10: fAIMeleeArmorMult. One definition, two functions: its dynamic initializer 0x142a15a10 and its atexit
// destructor 0x142b92a30.
SettingT<GameSettingCollection> fAIMeleeArmorMult("fAIMeleeArmorMult", 1.0f);

// @f4 0x142b92a70
// src: PC_PDB_2019 0x142a15a80: fAIMeleeHandMult. One definition, two functions: its dynamic initializer 0x142a15a80 and its atexit
// destructor 0x142b92a70.
SettingT<GameSettingCollection> fAIMeleeHandMult("fAIMeleeHandMult", 1.3f);

// @f4 0x142b92ab0
namespace ns_atexit_fAIMeleeWeaponMult {
// src: PC_PDB_2019 0x142a15af0: fAIMeleeWeaponMult. One definition, two functions: its dynamic initializer 0x142a15af0 and its atexit
// destructor 0x142b92ab0.
SettingT<GameSettingCollection> fAIMeleeWeaponMult("fAIMeleeWeaponMult", 2.0f);
}   // namespace ns_atexit_fAIMeleeWeaponMult

// @f4 0x142b92af0
namespace ns_atexit_fAIPowerAttackCreatureChance {
// src: PC_PDB_2019 0x142a15b60: fAIPowerAttackCreatureChance. One definition, two functions: its dynamic initializer 0x142a15b60 and its atexit
// destructor 0x142b92af0.
SettingT<GameSettingCollection> fAIPowerAttackCreatureChance("fAIPowerAttackCreatureChance", 75.0f);
}   // namespace ns_atexit_fAIPowerAttackCreatureChance

// @f4 0x142b92b30
namespace ns_atexit_fAIPowerAttackKnockdownBonus {
// src: PC_PDB_2019 0x142a15bd0: fAIPowerAttackKnockdownBonus. One definition, two functions: its dynamic initializer 0x142a15bd0 and its atexit
// destructor 0x142b92b30.
SettingT<GameSettingCollection> fAIPowerAttackKnockdownBonus("fAIPowerAttackKnockdownBonus", 15.0f);
}   // namespace ns_atexit_fAIPowerAttackKnockdownBonus

// @f4 0x142b92b70
namespace ns_atexit_fAIPowerAttackNPCChance {
// src: PC_PDB_2019 0x142a15c40: fAIPowerAttackNPCChance. One definition, two functions: its dynamic initializer 0x142a15c40 and its atexit
// destructor 0x142b92b70.
SettingT<GameSettingCollection> fAIPowerAttackNPCChance("fAIPowerAttackNPCChance", 20.0f);
}   // namespace ns_atexit_fAIPowerAttackNPCChance

// @f4 0x142b92bb0
namespace ns_atexit_fAIPowerAttackRecoilBonus {
// src: PC_PDB_2019 0x142a15cb0: fAIPowerAttackRecoilBonus. One definition, two functions: its dynamic initializer 0x142a15cb0 and its atexit
// destructor 0x142b92bb0.
SettingT<GameSettingCollection> fAIPowerAttackRecoilBonus("fAIPowerAttackRecoilBonus", 10.0f);
}   // namespace ns_atexit_fAIPowerAttackRecoilBonus

// @f4 0x142b92bf0
// src: PC_PDB_2019 0x142a15d20: fAIRangMagicSpellMult. One definition, two functions: its dynamic initializer 0x142a15d20 and its atexit
// destructor 0x142b92bf0.
SettingT<GameSettingCollection> fAIRangMagicSpellMult("fAIRangMagicSpellMult", 5.0f);

// @f4 0x142b92c30
namespace ns_atexit_fAIRangedWeaponMult {
// src: PC_PDB_2019 0x142a15d90: fAIRangedWeaponMult. One definition, two functions: its dynamic initializer 0x142a15d90 and its atexit
// destructor 0x142b92c30.
SettingT<GameSettingCollection> fAIRangedWeaponMult("fAIRangedWeaponMult", 5.0f);
}   // namespace ns_atexit_fAIRangedWeaponMult

// @f4 0x142b92c70
// src: PC_PDB_2019 0x142a15e00: fAIUpdateMovementRestrictionsDistance. One definition, two functions: its dynamic initializer 0x142a15e00 and its atexit
// destructor 0x142b92c70.
SettingT<GameSettingCollection> fAIUpdateMovementRestrictionsDistance("fAIUpdateMovementRestrictionsDistance", 48.0f);

// @f4 0x142b92cb0
namespace ns_atexit_fActionPointsAttackWeaponBase {
// src: PC_PDB_2019 0x142a15e70: fActionPointsAttackWeaponBase. One definition, two functions: its dynamic initializer 0x142a15e70 and its atexit
// destructor 0x142b92cb0.
SettingT<GameSettingCollection> fActionPointsAttackWeaponBase("fActionPointsAttackWeaponBase", 7.0f);
}   // namespace ns_atexit_fActionPointsAttackWeaponBase

// @f4 0x142b92cf0
namespace ns_atexit_fActionPointsAttackWeaponMult {
// src: PC_PDB_2019 0x142a15ee0: fActionPointsAttackWeaponMult. One definition, two functions: its dynamic initializer 0x142a15ee0 and its atexit
// destructor 0x142b92cf0.
SettingT<GameSettingCollection> fActionPointsAttackWeaponMult("fActionPointsAttackWeaponMult", 0.1f);
}   // namespace ns_atexit_fActionPointsAttackWeaponMult

// @f4 0x142b92d30
// src: PC_PDB_2019 0x142a15f50: fActionPointsBashBase. One definition, two functions: its dynamic initializer 0x142a15f50 and its atexit
// destructor 0x142b92d30.
SettingT<GameSettingCollection> fActionPointsBashBase("fActionPointsBashBase", 5.0f);

// @f4 0x142b92d70
// src: PC_PDB_2019 0x142a15fc0: fActionPointsBlockBase. One definition, two functions: its dynamic initializer 0x142a15fc0 and its atexit
// destructor 0x142b92d70.
SettingT<GameSettingCollection> fActionPointsBlockBase("fActionPointsBlockBase", 10.0f);

// @f4 0x142b92db0
// src: PC_PDB_2019 0x142a16030: fActionPointsBlockDmgMult. One definition, two functions: its dynamic initializer 0x142a16030 and its atexit
// destructor 0x142b92db0.
SettingT<GameSettingCollection> fActionPointsBlockDmgMult("fActionPointsBlockDmgMult", 0.25f);

// @f4 0x142b92df0
// src: PC_PDB_2019 0x142a160a0: fActionPointsBlockStaggerMult. One definition, two functions: its dynamic initializer 0x142a160a0 and its atexit
// destructor 0x142b92df0.
SettingT<GameSettingCollection> fActionPointsBlockStaggerMult("fActionPointsBlockStaggerMult", 5.0f);

// @f4 0x142b92e30
// src: PC_PDB_2019 0x142a16110: fActionPointsPowerBashBase. One definition, two functions: its dynamic initializer 0x142a16110 and its atexit
// destructor 0x142b92e30.
SettingT<GameSettingCollection> fActionPointsPowerBashBase("fActionPointsPowerBashBase", 10.0f);

// @f4 0x142b92e70
// src: PC_PDB_2019 0x142a16180: fAimCrippleWobbleHipMult. One definition, two functions: its dynamic initializer 0x142a16180 and its atexit
// destructor 0x142b92e70.
SettingT<GameSettingCollection> fAimCrippleWobbleHipMult("fAimCrippleWobbleHipMult", 1.0f);

// @f4 0x142b92eb0
namespace ns_atexit_fAimCrippleWobbleIronSightMult {
// src: PC_PDB_2019 0x142a161f0: fAimCrippleWobbleIronSightMult. One definition, two functions: its dynamic initializer 0x142a161f0 and its atexit
// destructor 0x142b92eb0.
SettingT<GameSettingCollection> fAimCrippleWobbleIronSightMult("fAimCrippleWobbleIronSightMult", 1.0f);
}   // namespace ns_atexit_fAimCrippleWobbleIronSightMult

// @f4 0x142b92ef0
namespace ns_atexit_fAimCrippleWobbleMultipleLimbs {
// src: PC_PDB_2019 0x142a16260: fAimCrippleWobbleMultipleLimbs. One definition, two functions: its dynamic initializer 0x142a16260 and its atexit
// destructor 0x142b92ef0.
SettingT<GameSettingCollection> fAimCrippleWobbleMultipleLimbs("fAimCrippleWobbleMultipleLimbs", 1.0f);
}   // namespace ns_atexit_fAimCrippleWobbleMultipleLimbs

// @f4 0x142b92f30
// src: PC_PDB_2019 0x142a162d0: fAimCrippleWobbleScopeMult. One definition, two functions: its dynamic initializer 0x142a162d0 and its atexit
// destructor 0x142b92f30.
SettingT<GameSettingCollection> fAimCrippleWobbleScopeMult("fAimCrippleWobbleScopeMult", 1.0f);

// @f4 0x142b92f70
namespace ns_atexit_fAimCrippleWobbleSingleLimb {
// src: PC_PDB_2019 0x142a16340: fAimCrippleWobbleSingleLimb. One definition, two functions: its dynamic initializer 0x142a16340 and its atexit
// destructor 0x142b92f70.
SettingT<GameSettingCollection> fAimCrippleWobbleSingleLimb("fAimCrippleWobbleSingleLimb", 0.5f);
}   // namespace ns_atexit_fAimCrippleWobbleSingleLimb

// @f4 0x142b92fb0
// src: PC_PDB_2019 0x142a163b0: fAimModelConeIronSightsSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a163b0 and its atexit
// destructor 0x142b92fb0.
SettingT<GameSettingCollection> fAimModelConeIronSightsSingleCrippledLimbMult("fAimModelConeIronSightsSingleCrippledLimbMult", 2.0f);

// @f4 0x142b92ff0
// src: PC_PDB_2019 0x142a16420: fAimModelConeIronsightsMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16420 and its atexit
// destructor 0x142b92ff0.
SettingT<GameSettingCollection> fAimModelConeIronsightsMultipleCrippledLimbMult("fAimModelConeIronsightsMultipleCrippledLimbMult", 3.0f);

// @f4 0x142b93030
// src: PC_PDB_2019 0x142a16490: fAimModelConePerceptionCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16490 and its atexit
// destructor 0x142b93030.
SettingT<GameSettingCollection> fAimModelConePerceptionCrippledLimbMult("fAimModelConePerceptionCrippledLimbMult", 1.5f);

// @f4 0x142b93070
// src: PC_PDB_2019 0x142a16500: fAimModelMaxConeMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16500 and its atexit
// destructor 0x142b93070.
SettingT<GameSettingCollection> fAimModelMaxConeMultipleCrippledLimbMult("fAimModelMaxConeMultipleCrippledLimbMult", 3.0f);

// @f4 0x142b930b0
// src: PC_PDB_2019 0x142a16570: fAimModelMaxConeSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16570 and its atexit
// destructor 0x142b930b0.
SettingT<GameSettingCollection> fAimModelMaxConeSingleCrippledLimbMult("fAimModelMaxConeSingleCrippledLimbMult", 2.0f);

// @f4 0x142b930f0
namespace ns_atexit_fAimModelMinConeMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a165e0: fAimModelMinConeMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a165e0 and its atexit
// destructor 0x142b930f0.
SettingT<GameSettingCollection> fAimModelMinConeMultipleCrippledLimbMult("fAimModelMinConeMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_atexit_fAimModelMinConeMultipleCrippledLimbMult

// @f4 0x142b93130
namespace ns_atexit_fAimModelMinConeSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16650: fAimModelMinConeSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16650 and its atexit
// destructor 0x142b93130.
SettingT<GameSettingCollection> fAimModelMinConeSingleCrippledLimbMult("fAimModelMinConeSingleCrippledLimbMult", 2.0f);
}   // namespace ns_atexit_fAimModelMinConeSingleCrippledLimbMult

// @f4 0x142b93170
namespace ns_atexit_fAimModelPlayerMovementIronSightsConeMult {
// src: PC_PDB_2019 0x142a166c0: fAimModelPlayerMovementIronSightsConeMult. One definition, two functions: its dynamic initializer 0x142a166c0 and its atexit
// destructor 0x142b93170.
SettingT<GameSettingCollection> fAimModelPlayerMovementIronSightsConeMult("fAimModelPlayerMovementIronSightsConeMult", 0.0f);
}   // namespace ns_atexit_fAimModelPlayerMovementIronSightsConeMult

// @f4 0x142b931b0
namespace ns_atexit_fAimModelRecoilArcDegMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16730: fAimModelRecoilArcDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16730 and its atexit
// destructor 0x142b931b0.
SettingT<GameSettingCollection> fAimModelRecoilArcDegMultipleCrippledLimbMult("fAimModelRecoilArcDegMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_atexit_fAimModelRecoilArcDegMultipleCrippledLimbMult

// @f4 0x142b931f0
namespace ns_atexit_fAimModelRecoilArcDegSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a167a0: fAimModelRecoilArcDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a167a0 and its atexit
// destructor 0x142b931f0.
SettingT<GameSettingCollection> fAimModelRecoilArcDegSingleCrippledLimbMult("fAimModelRecoilArcDegSingleCrippledLimbMult", 2.0f);
}   // namespace ns_atexit_fAimModelRecoilArcDegSingleCrippledLimbMult

// @f4 0x142b93230
namespace ns_atexit_fAimModelRecoilMaxDegMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16810: fAimModelRecoilMaxDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16810 and its atexit
// destructor 0x142b93230.
SettingT<GameSettingCollection> fAimModelRecoilMaxDegMultipleCrippledLimbMult("fAimModelRecoilMaxDegMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_atexit_fAimModelRecoilMaxDegMultipleCrippledLimbMult

// @f4 0x142b93270
namespace ns_atexit_fAimModelRecoilMaxDegSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16880: fAimModelRecoilMaxDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16880 and its atexit
// destructor 0x142b93270.
SettingT<GameSettingCollection> fAimModelRecoilMaxDegSingleCrippledLimbMult("fAimModelRecoilMaxDegSingleCrippledLimbMult", 2.0f);
}   // namespace ns_atexit_fAimModelRecoilMaxDegSingleCrippledLimbMult

// @f4 0x142b932b0
namespace ns_atexit_fAimModelRecoilMinDegMultipleCrippledLimbMult {
// src: PC_PDB_2019 0x142a168f0: fAimModelRecoilMinDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a168f0 and its atexit
// destructor 0x142b932b0.
SettingT<GameSettingCollection> fAimModelRecoilMinDegMultipleCrippledLimbMult("fAimModelRecoilMinDegMultipleCrippledLimbMult", 3.0f);
}   // namespace ns_atexit_fAimModelRecoilMinDegMultipleCrippledLimbMult

// @f4 0x142b932f0
namespace ns_atexit_fAimModelRecoilMinDegSingleCrippledLimbMult {
// src: PC_PDB_2019 0x142a16960: fAimModelRecoilMinDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16960 and its atexit
// destructor 0x142b932f0.
SettingT<GameSettingCollection> fAimModelRecoilMinDegSingleCrippledLimbMult("fAimModelRecoilMinDegSingleCrippledLimbMult", 2.0f);
}   // namespace ns_atexit_fAimModelRecoilMinDegSingleCrippledLimbMult

// @f4 0x142b93330
namespace ns_atexit_fAimStabilityCrippledArmPenalty {
// src: PC_PDB_2019 0x142a169d0: fAimStabilityCrippledArmPenalty. One definition, two functions: its dynamic initializer 0x142a169d0 and its atexit
// destructor 0x142b93330.
SettingT<GameSettingCollection> fAimStabilityCrippledArmPenalty("fAimStabilityCrippledArmPenalty", -0.2f);
}   // namespace ns_atexit_fAimStabilityCrippledArmPenalty
