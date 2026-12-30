#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "ActorState.h"
#include "ActorValue.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "BSTEventSink.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/MovementMessageUpdateRequestImmediate.h"
#include "types/BGSAttackData.h"
#include "types/bhkCharacterMoveFinishEvent.h"
#include "types/bhkCharacterStateChangeEvent.h"

class ActorValueInfo;
class TESAmmo;
class TESObjectARMO;
class TESObjectWEAP;
class SpellItem;
class VATSCommand;
struct ActorCPMEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
struct PerkValueChangedEvent;
struct PerkEntryUpdatedEvent;
}
template<class T> struct BSTSmartPointerIntrusiveRefCount;

template<class T, template<class> class TTraits>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->m_uiRefCount)) == 0)
            delete pObject;
    }
    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    unsigned int m_uiRefCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

template<class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* object = nullptr, TBO_InstanceData* instanceData = nullptr) : BGSObjectInstance(object, instanceData) {}
    T* GetObject() const { return static_cast<T*>(pObject); }
    const typename T::InstanceData* GetInstanceData() const
    {
        return static_cast<const typename T::InstanceData*>(spInstanceData.get());
    }
};

class BGSEquipIndex
{
public:
    BGSEquipIndex(int value) : index(value) {}
    bool IsValid() const { return index != -1; }
    int index;
};

template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class TManager>
class BSPointerHandleManagerInterface
{
public:

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = 0x1fffff & arHandle.iBits;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

template<class TInterface> class BSPointerHandleSmartPointer;
template<class T>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& handle) : NiPointer<T>()
    {
        BSPointerHandle<T, BSUntypedPointerHandle<21,5> > handleCopy = handle;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handleCopy, *this);
    }
    T* get() const { return this->m_pObject; }
};


// The damage test uses the boolean result from MagicTarget slot 4.
class MagicTarget
{
public:
    struct AddTargetData;
    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& data);
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor();
    virtual bool IsInvulnerable() const;
    struct SpellDispelData;
    SpellDispelData* pPostUpdateDispelList;
    unsigned char ucFlags;
};

#include "AIProcess.h"
bool AIProcess_GetDoNoDamage(const AIProcess*);
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    float GetArmorRating() const;
    bool GetBit(unsigned int bit) const { return (m_uFlags >> bit) & 1; }
    bool GetBlocking() const;
    BGSObjectInstanceT<TESObjectARMO> GetCurrentShield() const;
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& weapon) const;
    unsigned int m_uFlags;
    unsigned char unknown2d4[0x2c];
    AIProcess* pCurrentProcess;
};

class TESObjectWEAP : public TESForm
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        unsigned char unknown010[0x118];
        ActorValueInfo* resistance;
    };
    static float CalculateAttackDamage(const InstanceData& instanceData, const TESAmmo* ammo);
    unsigned char unknown020[0x178];
    InstanceData instanceData;
    unsigned char unknown2c8[0x7];
    signed char weaponType;
    // The melee range includes the sentinel value -1 and weapon types 0 through 6.
    bool IsMelee() const { return static_cast<unsigned int>(weaponType + 1) <= 7u; }
};

class TESObjectARMO : public TESForm
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        unsigned char unknown010[0x44];
        unsigned short armorRating;
        uint8_t unknown056[0x2];
    };
    unsigned char unknown020[0x230];
    InstanceData instanceData;
};

class CombatFormulas
{
public:
    static float CalcResistedPercentage(const ActorValueInfo& info, float damage, float armorRating);
    static float CalcBlock(float damage, float value1, float value2, bool flag1, bool flag2, bool flag3);
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        kModifyArmorRating = 0x25,
        kModifyPercentBlocked = 0x27,
        kModifyReflectPercent = 0x50
    };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* actor, ...);
};

class CombatUtilities
{
public:
    static bool IsTargetWithinStrikeAngle(Actor* actor, TESObjectREFR* source, BGSAttackData* attackData, float angle, float* out, bool flag);
};

class VATS
{
public:
    float GetPlayerDamageTakenMult() const;
};

extern const float fCombatPlayerBleedoutHealthDamageMult_uValue_str;
extern const float fPlayerMaxBlockResistance_uValue_str;
extern Actor* TESObjectREFR_pPlayerRefr;
extern Actor* pPlayer_2;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;

struct DamageImpactData
{
    unsigned char unknown000[0x40];
};

enum STAGGER_MAGNITUDE { kStaggerNone = 0 };

class HitData
{
public:
    DamageImpactData ImpactData;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hAggressor;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hSourceRef;
    unsigned char unknown04c[0x4];
    NiPointer<BGSAttackData> spAttackData;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    SpellItem* pCriticalEffect;
    SpellItem* pHitEffect;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;
    const TESAmmo* pAmmo;
    unsigned char unknown088[0x8];
    float fHealthDamage;
    float fTotalDamage;
    float fPhysicalDamage;
    float fTargetedLimbDamage;
    float fPercentBlocked;
    float fResistedPhysicalDamage;
    float fResistedTypedDamage;
    STAGGER_MAGNITUDE eStagger;
    float fSneakAttackBonus;
    float fBonusHealthDamageMult;
    float fPushBack;
    float fReflectedDamage;
    float fCriticalDamageMult;
    unsigned int uiFlags;
    BGSEquipIndex EquipIndex;
    unsigned int uiMaterial;
    unsigned char unknown0d0[0x10];
    enum Flag
    {
        kFlagStrikeAngleBypass = 2,
        kFlagIgnoreDamage = 14,
        kFlagBlockArg = 17
    };
    bool IsFlagSet(Flag flag) const { return (uiFlags >> flag) & 1; }
private:
    void ReduceDamage(bool abIgnoreBlocking);
};

static_assert(sizeof(HitData) == 0xe0, "HitData size");
static_assert(offsetof(HitData, Weapon) == 0x58, "Weapon offset");
static_assert(offsetof(HitData, fHealthDamage) == 0x90, "Health damage offset");
static_assert(offsetof(HitData, uiFlags) == 0xc4, "Hit flags offset");
static_assert(offsetof(Actor, m_uFlags) == 0x2d0, "Actor flags offset");
static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "Process offset");
static_assert(offsetof(TESObjectWEAP, weaponType) == 0x2cf, "Weapon type offset");
static_assert(offsetof(TESObjectWEAP::InstanceData, resistance) == 0x128, "Resistance offset");
static_assert(offsetof(TESObjectARMO::InstanceData, armorRating) == 0x54, "Armor rating offset");

// src: PC_PDB_2019 0x140fc00b0
void HitData::ReduceDamage(bool abIgnoreBlocking)
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > sptarget(hTarget);
    if (!sptarget.get())
        return;
    if (!sptarget.get()->pCurrentProcess)
        return;

    BGSObjectInstance targetInstance(sptarget.get(), 0);

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spaggressor(hAggressor);

    if (sptarget.get() == TESObjectREFR_pPlayerRefr && sptarget.get()->nLifeState == 8)
        fHealthDamage *= fCombatPlayerBleedoutHealthDamageMult_uValue_str;

    fTotalDamage = fHealthDamage;

    float physicalDamage = fPhysicalDamage;
    if (physicalDamage > 0.0f)
    {
        float armorRating = sptarget.get()->GetArmorRating();
        if (spaggressor.get() && Weapon.GetObject())
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModifyArmorRating, spaggressor.get(), &Weapon, &targetInstance, &armorRating);

        float resistedAmount = CombatFormulas::CalcResistedPercentage(*ActorValue::QInstance().pDAMAGE_RESISTANCE, fPhysicalDamage, armorRating) * fPhysicalDamage;
        fPhysicalDamage = resistedAmount;
        fResistedPhysicalDamage = physicalDamage - resistedAmount;
        fHealthDamage -= fResistedPhysicalDamage;
    }

    const float fOne = 1.0f;
    const float fMaxValue = 100.0f;
    const float fPercentScale = 0.01f;

    if (Weapon.GetObject())
    {
        ActorValueInfo* info;
        TESObjectWEAP* weaponForm = Weapon.GetObject();
        if (Weapon.GetInstanceData())
            info = Weapon.GetInstanceData()->resistance;
        else
            info = weaponForm->instanceData.resistance;

        if (info)
        {
            float value = sptarget.get()->GetActorValue(*info);
            float percent = value < fMaxValue ? value : fMaxValue;
            percent *= fPercentScale;
            if (percent > 0.0f && percent <= fOne)
                fHealthDamage *= fOne - percent;
        }
    }

    if (!abIgnoreBlocking && !IsFlagSet(kFlagIgnoreDamage))
    {
        BGSObjectInstanceT<TESObjectARMO> shieldInstance = sptarget.get()->GetCurrentShield();
        bool bBlocking = sptarget.get()->GetBit(31) ? false : sptarget.get()->GetBlocking();

        bool unarmedBlocking = !shieldInstance.GetObject() && !sptarget.get()->GetWeaponEquipIndex(nullptr).IsValid() && bBlocking;

        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spsourceRef(hSourceRef);

        bool withinStrikeAngle = false;
        if (spsourceRef.get())
            withinStrikeAngle = CombatUtilities::IsTargetWithinStrikeAngle(sptarget.get(), spsourceRef.get(), 0, fOne, 0, false);
        else if (spaggressor.get())
        {
            if (spaggressor.get() == TESObjectREFR_pPlayerRefr && Weapon.GetObject() && Weapon.GetObject()->weaponType == 7)
                withinStrikeAngle = CombatUtilities::IsTargetWithinStrikeAngle(spaggressor.get(), sptarget.get(), 0, fOne, 0, false);
            else
                withinStrikeAngle = CombatUtilities::IsTargetWithinStrikeAngle(sptarget.get(), spaggressor.get(), 0, fOne, 0, false);
        }

        if (bBlocking && (IsFlagSet(kFlagStrikeAngleBypass) || withinStrikeAngle) && eStagger == kStaggerNone)
        {
            uiFlags |= 1;

            bool canBlock = false;
            bool weaponBlock = !shieldInstance.GetObject() && sptarget.get()->GetWeaponEquipIndex(nullptr).IsValid() && static_cast<int>(sptarget.get()->nWeaponState) >= 3;
            if (weaponBlock)
                canBlock = true;

            if (unarmedBlocking && ((Weapon.GetObject() && !Weapon.GetObject()->IsMelee()) || spsourceRef.get()))
            {
                fPercentBlocked = 0.0f;
            }
            else
            {
                float blockMagnitude;
                if (shieldInstance.GetObject())
                {
                    blockMagnitude = (float)(shieldInstance.GetInstanceData() ? shieldInstance.GetInstanceData()->armorRating : shieldInstance.GetObject()->instanceData.armorRating);
                }
                else if (Weapon.GetObject())
                {
                    blockMagnitude = TESObjectWEAP::CalculateAttackDamage(Weapon.GetObject()->instanceData, pAmmo);
                }
                else
                {
                    blockMagnitude = 0.0f;
                }

                bool blockArg = IsFlagSet(kFlagBlockArg);
                ActorValueInfo* modifierInfo = ActorValue::QInstance().pSHIELD_PERKS;
                ActorValueInfo* skillInfo = ActorValue::QInstance().pBLOCK;
                fPercentBlocked = CombatFormulas::CalcBlock(blockMagnitude, sptarget.get()->GetActorValue(*skillInfo), sptarget.get()->GetActorValue(*modifierInfo), canBlock, unarmedBlocking, blockArg);
            }

            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModifyPercentBlocked, sptarget.get(), &fPercentBlocked);

            float clampedPercent = fPercentBlocked < fPlayerMaxBlockResistance_uValue_str * fPercentScale ? fPercentBlocked : fPlayerMaxBlockResistance_uValue_str * fPercentScale;
            fPercentBlocked = clampedPercent;

            if (clampedPercent > 0.0f)
            {
                float through = fOne - clampedPercent;
                fHealthDamage = through * fHealthDamage;
                fTargetedLimbDamage = through * fTargetedLimbDamage;
            }

            if (canBlock)
                uiFlags |= 2;
            else
                uiFlags &= ~2u;

            if (!unarmedBlocking)
            {
                float resisted = fResistedPhysicalDamage;
                float blockedResisted = (fOne - clampedPercent) * resisted;
                resisted -= blockedResisted;
                fResistedPhysicalDamage = resisted;
                if (resisted < 0.0f)
                    fResistedPhysicalDamage = 0.0f;
                if (clampedPercent >= fOne)
                    fResistedPhysicalDamage = 0.0f;
            }
        }
    }

    bool meleeHit = !Weapon.GetObject() || Weapon.GetObject()->IsMelee();
    if (fHealthDamage > 0.0f && meleeHit)
    {
        const ActorValueOwner& owner = *sptarget.get();
        ActorValueInfo* reflectInfo = ActorValue::QInstance().pREFLECT_DAMAGE;
        float value = owner.GetActorValue(*reflectInfo);
        float freflectPercent = value > fMaxValue ? fMaxValue : value;
        freflectPercent *= fPercentScale;
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModifyReflectPercent, spaggressor.get(), &Weapon, &targetInstance, &freflectPercent);
        if (freflectPercent > 0.0f)
            fReflectedDamage = freflectPercent * fHealthDamage;
    }

    if (sptarget.get() == pPlayer_2 && !IsFlagSet(kFlagIgnoreDamage))
    {
        float damageTakenMult = BSTSingletonSDMBase_pinstanceS_VATS->GetPlayerDamageTakenMult();
        if (damageTakenMult != fOne)
        {
            fHealthDamage *= damageTakenMult;
            fTotalDamage *= damageTakenMult;
            fTargetedLimbDamage *= damageTakenMult;
            fResistedPhysicalDamage *= damageTakenMult;
            fResistedTypedDamage *= damageTakenMult;
        }
    }

    if ((sptarget.get()->IsInvulnerable() && !IsFlagSet(kFlagIgnoreDamage)) ||
        (meleeHit && spaggressor.get() && spaggressor.get()->pCurrentProcess && AIProcess_GetDoNoDamage(spaggressor.get()->pCurrentProcess)))
    {
        fHealthDamage = 0.0f;
        fTotalDamage = 0.0f;
        fTargetedLimbDamage = 0.0f;
        fResistedPhysicalDamage = 0.0f;
        fResistedTypedDamage = 0.0f;
        eStagger = kStaggerNone;
        uiFlags &= 0xfffffe07;
    }
}
