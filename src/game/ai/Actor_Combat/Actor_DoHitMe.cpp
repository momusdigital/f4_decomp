#define NDEBUG   // release build: no DirectXMath alignment asserts
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <DirectXMath.h>
#include "NiMatrix3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include "stddef.h"
#include "shared/BGSEquipIndex.h"

class Actor;
class ActorValueInfo;
class BGSAction;
class BGSBodyPart;
class BGSBodyPartData;
class BGSExplosion;
class BGSKeyword;
class EffectItem;
class EnchantmentItem;
class Explosion;
class HitData;
class MagicItem;
class SpellItem;
class TESAmmo;
class BGSAttackData;
class TESObjectWEAP;
class bhkCharacterController;
class NiAVObject;
class TESRace;
class TBO_InstanceData;
// Q14: the shared NiPoint3A declares no alignment: a private subclass, aligned to 16 bytes, for the points used as SIMD values.
class __declspec(align(16)) AlignedPoint3A : public NiPoint3A {
public:
    AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
    AlignedPoint3A(const __m128& kV) { _mm_store_ps(&x, kV); }
};
inline float AlignedDot(const NiPoint3A& arLeft, const NiPoint3A& arRight) {
    return DirectX::XMVectorGetX(DirectX::XMVector3Dot(_mm_load_ps(&arLeft.x), _mm_load_ps(&arRight.x)));
}
inline NiPoint3 CrossProduct(const NiPoint3& arLeft, const NiPoint3& arRight) {
    return NiPoint3(arLeft.y * arRight.z - arLeft.z * arRight.y, arLeft.z * arRight.x - arLeft.x * arRight.z, arLeft.x * arRight.y - arLeft.y * arRight.x);
}
inline AlignedPoint3A operator-(const NiPoint3A& arLeft, const AlignedPoint3A& arRight) {
    return AlignedPoint3A(_mm_sub_ps(_mm_load_ps(&arLeft.x), _mm_load_ps(&arRight.x)));
}
enum ACTOR_VALUE_MODIFIER { PermanentModifier, TemporaryModifier, DamageModifier };

class AIProcess {
public:
    void ClearLastHitData();
    void SetLastHitData(const HitData& data);
    bool GetGreetingFlag() const;
    bool GetPreventCombat() const;
    float GetHitReactionTimer() const;
    void SetHitReactionTimer(float seconds);
    void KnockExplosion(Actor* actor, const NiPoint3& origin, float force);
};

class CombatController {
public:
    void DamagedByAttacker(Actor* aggressor, float damage);
};

template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

template <class T, class Storage> class BSPointerHandle : public Storage {
public:
    BSPointerHandle(const BSPointerHandle& arOther) { this->iBits = arOther.iBits; }
};

typedef BSUntypedPointerHandle<21, 5> ObjectHandleStorage;
typedef BSPointerHandle<Actor, ObjectHandleStorage> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, ObjectHandleStorage> ReferenceHandle;

template <class Handle> class BSPointerHandleManager {
public:
    class Entry {
    public:
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<ObjectHandleStorage>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager {};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    // @f4-second-body 0x14000ac90
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, ObjectHandleStorage>& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<ObjectHandleStorage>::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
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

// a smart pointer filled by the look-up of a handle
template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    BSPointerHandleSmartPointer() {}
    BSPointerHandleSmartPointer(BSPointerHandle<T, ObjectHandleStorage> ahHandle) {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer& operator=(T* apObject) { NiPointer<T>::operator=(apObject); return *this; }
};
typedef BSPointerHandleSmartPointer<Actor> ActorSmartPointer;
typedef BSPointerHandleSmartPointer<TESObjectREFR> ObjectRefSmartPointer;

class ActorCause {
public:
    bool IsValid();
    ActorHandle actor;
};


class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& value) const;
    virtual float GetBaseActorValue(const ActorValueInfo& value) const;
    virtual void SetBaseActorValue(const ActorValueInfo& value, float amount);
    virtual void ModBaseActorValue(const ActorValueInfo& value, float amount);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& value, float amount);
    virtual float GetModifier(int modifier, const ActorValueInfo& value) const;
    virtual void RestoreActorValue(const ActorValueInfo& value, float amount);
};
class TESActorBase : public TESForm {};
class ExtraDataList {
public:
    TESActorBase* GetLevCreaOriginalBase() const;
    TESRace* GetPowerArmorRace() const;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    bool SetGraphVariable(const BSFixedString& arName, float afValue);
};
// stand-ins for the three event sinks of a reference
class EventSink30 { public: virtual ~EventSink30(); };
class EventSink38 { public: virtual ~EventSink38(); };
class EventSink40 { public: virtual ~EventSink40(); };


// Q14: the keyword interface as the reference reaches it (slot 1 is the keyword test)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();   // slot 0
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstance) const;   // slot 1 (+0x8)
};

struct LOADED_REF_DATA {
    unsigned char state[0x20];
    unsigned char ucFlags;
    bool GetFlag(unsigned char aucFlag) const { return (ucFlags & aucFlag) != 0; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject, public EventSink30, public EventSink38, public EventSink40,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner {
public:
    ReferenceHandle GetHandle();
    void QuickRelease(MagicItem*, TESObjectREFR*, TESBoundObject*);
    // Q14: new virtual slots of this class after TESForm (slot 73); numbered placeholders fill the slots not called here
    virtual void VirtualSlot74();   // slot 74 (+0x250)
    virtual void VirtualSlot75();   // slot 75 (+0x258)
    virtual void VirtualSlot76();   // slot 76 (+0x260)
    virtual void VirtualSlot77();   // slot 77 (+0x268)
    virtual bool HasDialogueSuppression() const;   // slot 78 (+0x270)
    virtual void VirtualSlot79();   // slot 79 (+0x278)
    virtual void VirtualSlot80();   // slot 80 (+0x280)
    virtual void VirtualSlot81();   // slot 81 (+0x288)
    virtual void VirtualSlot82();   // slot 82 (+0x290)
    virtual void VirtualSlot83();   // slot 83 (+0x298)
    virtual void VirtualSlot84();   // slot 84 (+0x2a0)
    virtual void VirtualSlot85();   // slot 85 (+0x2a8)
    virtual void VirtualSlot86();   // slot 86 (+0x2b0)
    virtual void VirtualSlot87();   // slot 87 (+0x2b8)
    virtual void VirtualSlot88();   // slot 88 (+0x2c0)
    virtual void VirtualSlot89();   // slot 89 (+0x2c8)
    virtual void VirtualSlot90();   // slot 90 (+0x2d0)
    virtual void VirtualSlot91();   // slot 91 (+0x2d8)
    virtual void VirtualSlot92();   // slot 92 (+0x2e0)
    virtual void VirtualSlot93();   // slot 93 (+0x2e8)
    virtual void VirtualSlot94();   // slot 94 (+0x2f0)
    virtual void VirtualSlot95();   // slot 95 (+0x2f8)
    virtual void VirtualSlot96();   // slot 96 (+0x300)
    virtual void VirtualSlot97();   // slot 97 (+0x308)
    virtual void VirtualSlot98();   // slot 98 (+0x310)
    virtual void VirtualSlot99();   // slot 99 (+0x318)
    virtual void VirtualSlot100();   // slot 100 (+0x320)
    virtual void VirtualSlot101();   // slot 101 (+0x328)
    virtual ActorCause* GetActorCause();   // slot 102 (+0x330)
    virtual void VirtualSlot103();   // slot 103 (+0x338)
    virtual void VirtualSlot104();   // slot 104 (+0x340)
    virtual void VirtualSlot105();   // slot 105 (+0x348)
    virtual void VirtualSlot106();   // slot 106 (+0x350)
    virtual void VirtualSlot107();   // slot 107 (+0x358)
    virtual void VirtualSlot108();   // slot 108 (+0x360)
    virtual void VirtualSlot109();   // slot 109 (+0x368)
    virtual void VirtualSlot110();   // slot 110 (+0x370)
    virtual void VirtualSlot111();   // slot 111 (+0x378)
    virtual void VirtualSlot112();   // slot 112 (+0x380)
    virtual void VirtualSlot113();   // slot 113 (+0x388)
    virtual void VirtualSlot114();   // slot 114 (+0x390)
    virtual void VirtualSlot115();   // slot 115 (+0x398)
    virtual void VirtualSlot116();   // slot 116 (+0x3a0)
    virtual void VirtualSlot117();   // slot 117 (+0x3a8)
    virtual void VirtualSlot118();   // slot 118 (+0x3b0)
    virtual void VirtualSlot119();   // slot 119 (+0x3b8)
    virtual void VirtualSlot120();   // slot 120 (+0x3c0)
    virtual void VirtualSlot121();   // slot 121 (+0x3c8)
    virtual void VirtualSlot122();   // slot 122 (+0x3d0)
    virtual void VirtualSlot123();   // slot 123 (+0x3d8)
    virtual void VirtualSlot124();   // slot 124 (+0x3e0)
    virtual void VirtualSlot125();   // slot 125 (+0x3e8)
    virtual void VirtualSlot126();   // slot 126 (+0x3f0)
    virtual void VirtualSlot127();   // slot 127 (+0x3f8)
    virtual void VirtualSlot128();   // slot 128 (+0x400)
    virtual void VirtualSlot129();   // slot 129 (+0x408)
    virtual void VirtualSlot130();   // slot 130 (+0x410)
    virtual void VirtualSlot131();   // slot 131 (+0x418)
    virtual void VirtualSlot132();   // slot 132 (+0x420)
    virtual void VirtualSlot133();   // slot 133 (+0x428)
    virtual void VirtualSlot134();   // slot 134 (+0x430)
    virtual void VirtualSlot135();   // slot 135 (+0x438)
    virtual void VirtualSlot136();   // slot 136 (+0x440)
    virtual void VirtualSlot137();   // slot 137 (+0x448)
    virtual void VirtualSlot138();   // slot 138 (+0x450)
    // Q14: the perspective overload of Get3D under its own name (MSVC groups overloaded virtuals)
    virtual NiAVObject* Get3DForPerspective(bool abFirstPerson);   // slot 139 (+0x458)
    virtual NiAVObject* Get3D();   // slot 140 (+0x460)
    virtual void VirtualSlot141();   // slot 141 (+0x468)
    virtual void VirtualSlot142();   // slot 142 (+0x470)
    virtual void VirtualSlot143();   // slot 143 (+0x478)
    virtual void VirtualSlot144();   // slot 144 (+0x480)
    virtual TESRace* GetVisualsRace();   // slot 145 (+0x488)
    virtual void VirtualSlot146();   // slot 146 (+0x490)
    virtual void VirtualSlot147();   // slot 147 (+0x498)
    virtual void VirtualSlot148();   // slot 148 (+0x4a0)
    virtual void VirtualSlot149();   // slot 149 (+0x4a8)
    virtual void VirtualSlot150();   // slot 150 (+0x4b0)
    virtual void VirtualSlot151();   // slot 151 (+0x4b8)
    virtual void VirtualSlot152();   // slot 152 (+0x4c0)
    virtual void VirtualSlot153();   // slot 153 (+0x4c8)
    virtual void VirtualSlot154();   // slot 154 (+0x4d0)
    virtual void VirtualSlot155();   // slot 155 (+0x4d8)
    virtual void VirtualSlot156();   // slot 156 (+0x4e0)
    virtual void VirtualSlot157();   // slot 157 (+0x4e8)
    virtual void VirtualSlot158();   // slot 158 (+0x4f0)
    virtual void VirtualSlot159();   // slot 159 (+0x4f8)
    virtual void VirtualSlot160();   // slot 160 (+0x500)
    virtual void VirtualSlot161();   // slot 161 (+0x508)
    virtual void VirtualSlot162();   // slot 162 (+0x510)
    virtual void VirtualSlot163();   // slot 163 (+0x518)
    virtual void VirtualSlot164();   // slot 164 (+0x520)
    virtual void VirtualSlot165();   // slot 165 (+0x528)
    virtual void VirtualSlot166();   // slot 166 (+0x530)
    virtual void VirtualSlot167();   // slot 167 (+0x538)
    virtual void VirtualSlot168();   // slot 168 (+0x540)
    virtual void VirtualSlot169();   // slot 169 (+0x548)
    virtual void VirtualSlot170();   // slot 170 (+0x550)
    virtual void VirtualSlot171();   // slot 171 (+0x558)
    virtual void VirtualSlot172();   // slot 172 (+0x560)
    virtual void VirtualSlot173();   // slot 173 (+0x568)
    virtual void VirtualSlot174();   // slot 174 (+0x570)
    virtual void VirtualSlot175();   // slot 175 (+0x578)
    virtual void VirtualSlot176();   // slot 176 (+0x580)
    virtual void VirtualSlot177();   // slot 177 (+0x588)
    virtual void VirtualSlot178();   // slot 178 (+0x590)
    virtual void VirtualSlot179();   // slot 179 (+0x598)
    virtual Explosion* AsExplosion();   // slot 180 (+0x5a0)
    virtual void VirtualSlot181();   // slot 181 (+0x5a8)
    virtual void* AsProjectile();   // slot 182 (+0x5b0)
    virtual void VirtualSlot183();   // slot 183 (+0x5b8)
    virtual void VirtualSlot184();   // slot 184 (+0x5c0)
    virtual void VirtualSlot185();   // slot 185 (+0x5c8)
    virtual void VirtualSlot186();   // slot 186 (+0x5d0)
    virtual void VirtualSlot187();   // slot 187 (+0x5d8)
    virtual void VirtualSlot188();   // slot 188 (+0x5e0)
    virtual void VirtualSlot189();   // slot 189 (+0x5e8)
    virtual void VirtualSlot190();   // slot 190 (+0x5f0)
    virtual void VirtualSlot191();   // slot 191 (+0x5f8)
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600)
    bool IsActor() const { return cFormType == 0x41; }
    Actor* AsActor() { return IsActor() ? reinterpret_cast<Actor*>(this) : 0; }
    bool GetLoadedFlag(unsigned char aucFlag) const { return pLoadedData ? pLoadedData->GetFlag(aucFlag) : false; }
    const NiPoint3& GetLocation() const { return position; }
    unsigned char referenceState[0x70];
    NiPoint3A position;
    TESForm* baseObject;
    unsigned char referenceData[8];
    LOADED_REF_DATA* pLoadedData;
    unsigned char referenceTailData[8];
    ExtraDataList* extraData;
    unsigned char referenceTail[8];
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
    unsigned char data[0x6c];
    MagicItem* criticalEffect;
    unsigned char weaponData[0x98];
    int damageType;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    BGSObjectInstance(const BGSObjectInstance&);
    BGSObjectInstance& operator=(const BGSObjectInstance&);
    // Q14: the instance data pointer read once before the release
    ~BGSObjectInstance() {
        TBO_InstanceData* pInstanceData = instanceData;
        if (pInstanceData && _InterlockedDecrement(&pInstanceData->refCount) == 0)
            delete pInstanceData;
    }
    TESForm* object;
    TBO_InstanceData* instanceData;
};
class BGSAttackData {
public:
    unsigned char attackState[0x40];
    float Data_fKnockdown;
};


template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
    BGSObjectInstanceT(const BGSObjectInstance& arInstance) : BGSObjectInstance(arInstance) {}
    // Q14: the typed form, read at each use
    T* GetObject() const { return static_cast<T*>(object); }
};


namespace BGSBodyPartDefs {
    enum LIMB_ENUM { NoLimb = -1, Torso, Head, LimbCount = 26 };
    enum CAUSE_OF_DEATH {
        ExplosionDeath, BulletDeath, MeleeDeath, OtherDeath, EnergyDeath, FireDeath, DecapitationDeath
    };
}
namespace MagicSystem { enum CastingSource { LeftHand }; }
enum STAGGER_MAGNITUDE { NoStagger, SmallStagger, MediumStagger, LargeStagger, MaximumStagger };

class VATSCommand;
class HitData {
public:
    HitData();
    ~HitData();
    void InitializeHitData(Actor*, Actor*, float);
    struct DamageImpactData {
        NiPoint3A position;
        NiPoint3A direction;
        unsigned char impactDetails[0x20];
    } ImpactData;
    ActorHandle hAggressor;
    ActorHandle hTarget;
    ReferenceHandle hSourceRef;
    BGSAttackData* spAttackData;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    SpellItem* pCriticalEffect;
    SpellItem* pHitEffect;
    VATSCommand* spVATSCommand;
    const TESAmmo* pAmmo;
    void* pDamageTypesA;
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
    unsigned uiFlags;
    BGSEquipIndex EquipIndex;
    SpellItem* GetCriticalEffect() const { return GetFlag(3) ? pCriticalEffect : 0; }
    // Q14: one flag of the hit, by its bit number
    bool GetFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
    unsigned uiMaterial;
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;
    unsigned char hitState[0xc];
};

class Actor : public TESObjectREFR {
protected:
    void DoHitMe(const HitData& arData);
    void AttackedBy(Actor*, const BGSObjectInstanceT<TESObjectWEAP>&, EffectItem*);
    void DoWeaponKillForce(const HitData&, bool);
public:
    void SetHitDirection(TESObjectREFR* source);
    void SetBodyPartHitGraphVariable(const HitData* data);
    bool DoDamage(float damage, Actor* aggressor);
    bool GetKillQueued() const;
    bool GetEssential(bool) const;
    bool CanKillMe(Actor*) const;
    bool CanMove() const;
    bool IsKnockedOut() const;
    bool IsKnockedDown() const;
    bool IsOnFlyingMount() const;
    bool IsinDialogue();
    void SetRagdollInstant(bool);
    float GetSpeedMult() const;
    float DifficultyLevelAdjustHealthModifier(float);
    unsigned CalcRestrictions(float);
    BGSBodyPartData* GetBodyPartData() const;
    bhkCharacterController* GetCharController() const;
    void OnCrippleLimb(BGSBodyPart*);
    void CreateBlood(float, const HitData&);
    void CreateBloodOnWeapon(float, const HitData&, Actor*);
    void BlockHit();
    void Recoil(bool);
    void Stagger(STAGGER_MAGNITUDE, BGSAction*, const HitData*);
    bool PerformAction(BGSAction*, TESObjectREFR*);
    void DismemberLimbs(const HitData&, const BGSObjectInstance&, BGSBodyPartDefs::CAUSE_OF_DEATH, bool, bool, bool);
    void DoCombatSpellApply(MagicItem&, TESObjectREFR*);
    using ActorValueOwner::ModActorValue;
    // the values of an actor by their info
    float QActorValue(const ActorValueInfo& arInfo) const { return GetActorValue(arInfo); }
    float QPermanentActorValue(const ActorValueInfo& arInfo) const { return GetPermanentActorValue(arInfo); }
    void DamageActorValue(const ActorValueInfo& arInfo, float afAmount) { ModActorValue(DamageModifier, arInfo, -afAmount); }
    void ModActorValue(ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float, Actor*);
    const ActorValueInfo& GetActionCostActorValue() const;
    EnchantmentItem* GetCurrentWeaponEnchantment(BGSEquipIndex) const;
    MagicSystem::CastingSource GetMagicCastingSource(BGSEquipIndex) const;
    void HandleKillBlowRecharge(Actor*, TESBoundObject*, MagicItem*, MagicSystem::CastingSource);
    template <class T, int FormType> BGSObjectInstanceT<T> GetCurrentItem(BGSEquipIndex) const;

    unsigned char actorState[0x24];
    unsigned furnitureState;
    unsigned char actorComponents[0x1c8];
    AIProcess* pCurrentProcess;
    unsigned char processState[0x20];
    CombatController* pCombatController;
    unsigned char combatState[0x50];
    unsigned currentCombatTarget;
    unsigned char combatData[0x94];
    TESRace* pRace;
    unsigned char raceState[0x1c];
    unsigned uiFlags;
    unsigned uiMoreFlags;
    // Q14: one actor flag, by its bit number
    bool GetActorFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
    unsigned char actorTail[0x40];
    unsigned visibilityFlags;
    unsigned char actorTailFlags[8];
};

class BGSSynchronizedAnimationManager;
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
class BGSSynchronizedAnimationManager {
public:
    static BGSSynchronizedAnimationManager* QInstance() { return BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager; }
    bool IsReferenceInSynchronizedScene(ReferenceHandle) const;
};

class ActorValue {
public:
    ActorValueInfo* unknown;
    ActorValueInfo* actionPoints;
    unsigned char valuesBeforeHealth[0xc8];
    ActorValueInfo* health;
    unsigned char valuesAfterHealth[0x18];
    ActorValueInfo* limbInjuryInhibitor;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT {
        ModifyIncomingLimbDamage = 4, ModifyExplosionLimbDamage = 0x4c,
        ModifyKnockbackSpeed = 0x68, ModifyOutgoingLimbDamage = 0x73,
        RestoreActionPoints = 0x74, ModifyDecapitationChance = 0x8f
    };
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...);
};

namespace TESObjectREFR_Events { void SendHit(const HitData&); }

static_assert(sizeof(TESObjectREFR) == 0x110, "reference layout");
static_assert(sizeof(Actor) == 0x490, "actor layout");
static_assert(sizeof(HitData) == 0xe0, "hit layout");
static_assert(offsetof(TESObjectREFR, position) == 0xd0, "reference position");
static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "actor process");
static_assert(offsetof(Actor, uiFlags) == 0x43c, "actor flags");
static_assert(offsetof(Actor, visibilityFlags) == 0x484, "actor visibility");
static_assert(offsetof(HitData, hAggressor) == 0x40, "hit aggressor");
static_assert(offsetof(HitData, Weapon) == 0x58, "hit weapon");
static_assert(offsetof(HitData, uiFlags) == 0xc4, "hit flags");
static_assert(offsetof(HitData, eDamageLimb) == 0xd0, "hit limb");

class MagicItem : public TESForm {};
class SpellItem : public MagicItem {};
class EnchantmentItem : public MagicItem {};
class TESBoundObject : public TESForm {};
class TESObjectWEAP : public TESBoundObject {
public:
    unsigned char itemData[0x1f0];
    MagicItem* criticalEffect;
    unsigned char combatData[0x98];
    int damageType;
    unsigned char attackData[0x1b];
    unsigned char attackType;
};
extern TESObjectWEAP* pDefaultUnarmedWeapon;
class TESRace {
public:
    unsigned char raceData[0x1a0];
    unsigned uiRaceFlags;
    bool GetRaceFlag(unsigned auiBit) const { return ((uiRaceFlags >> auiBit) & 1) != 0; }
    unsigned char attackData[0x454];
    TESObjectWEAP* unarmedWeapon;
    // Q14: the race's unarmed weapon, falling back to the default unarmed weapon
    TESObjectWEAP* GetUnarmedWeapon() const { return unarmedWeapon ? unarmedWeapon : pDefaultUnarmedWeapon; }
};
class ActorValueInfo {
public:
    unsigned char metadata[0x170];
    int type;
};
struct HitReactionData {
    BSFixedString startBone, endBone, lateral, vertical, twist;
};
class BGSBodyPart {
public:
    BSFixedString node;
    unsigned char nodeData[0x10];
    HitReactionData reaction;
    unsigned char limbData[0xc0];
    ActorValueInfo* condition;
    unsigned char damageData[0xc];
    enum FLAGS { Severable = 1, HitReaction = 2, HitReactionDefault = 4, Explodable = 8, HeadTracking = 0x20, Absolute = 0x40 };
    bool GetFlag(FLAGS aeFlag) const { return (ucFlags & aeFlag) != 0; }
    unsigned char ucFlags, ucReplacement, ucHealthPercent, reserved[2], ucGoreCount;
};
class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM) const;
    unsigned char limbData[0x128];
    HitReactionData reaction;
};
class BGSExplosion {
public:
    unsigned char explosionData[0x134];
    unsigned uiExplosionFlags;
    bool GetExplosionFlag(unsigned auiBit) const { return ((uiExplosionFlags >> auiBit) & 1) != 0; }
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool QEmpty() const { return size == 0; }
    class const_iterator {
    public:
        const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }
    private:
        const T* pItem;
    };
    const_iterator begin() const { return const_iterator(QEmpty() ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(QEmpty() ? 0 : static_cast<const T*>(data) + size); }
};
class Explosion : public TESObjectREFR {
public:
    struct ExplodedLimb { BGSBodyPartDefs::LIMB_ENUM limb; unsigned char impact[20]; };
    BGSExplosion* GetExplosionBase();
    const BSTArray<ExplodedLimb>* GetAffectedLimbArray(TESObjectREFR*);
};
class BGSListForm {
public:
    unsigned char form[0x20];
    BSTArray<TESForm*> forms;
};
class bhkCharacterController {
public:
    void SetVelocityModifier(const NiPoint3A&, float);
};
class NiQuaternion {
public:
    void FromRotation(const NiMatrix3&);
    void Slerp(float, const NiQuaternion&, const NiQuaternion&);
    void ToRotation(NiMatrix3&) const;
    float w, x, y, z;
};
class NiAVObject {
public:
    unsigned char object[0x28];
    NiAVObject* parent;
    unsigned char node[0x40];
    NiMatrix3 worldRotation;
    NiPoint3 worldPosition;
};
class hkSphere {
public:
    union {
        __m128 center;
        struct { float x, y, z, radius; };
    };
};
class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject*, const BSFixedString&, bool, bool);
};
namespace TESHavokUtilities {
    NiAVObject* GetClosestBipedAVObject(NiAVObject*, const hkSphere&, bool);
}
class CombatDialogueManager {
public:
    bool StartDialogue(Actor*, TESObjectREFR*, int, int, bool, float) const;
};
class CombatFormulas {
public:
    static float CalcBlockActionPointsDrain(const HitData&);
    static float GetKnockbackSpeed(ActorValueOwner*, int);
};
class TaskQueueInterface {
public:
    void QueueWeaponKillForce(const HitData&);
};
class TESImageSpaceModifier {
public:
    static TESImageSpaceModifier* GetGetHit();
};
class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier*, float, NiAVObject*);
};
class UI { public: unsigned char state[0x1e0]; unsigned blockingMenuCount; };
class VATS { public: unsigned char state[0x40]; unsigned mode; };
class BGSDefaultObjectManager : public TESForm {
public:
    TESForm* GetObject(unsigned byteOffset) { return objects[(byteOffset - sizeof(TESForm)) / sizeof(TESForm*)]; }
    TESForm* objects[200];
};
class ActionInput {
public:
    enum ACTIONPRIORITY { Normal = 2 };
    struct Data {
        Data(float afValue) : fValue(afValue) {}
        float fValue;
    };
    virtual ~ActionInput();
protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);
    uint64_t spRef_m_pObject;   // 0x8
    uint64_t spTargetRef_m_pObject;   // 0x10
    uint64_t pAction;   // 0x18
    uint64_t unk20;   // 0x20
};
// The action's results: the animation events it sent and their outcome.
class TESIdleForm;
class ActionOutput {
public:
    ActionOutput() : uiResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
    BSFixedString sAnimEvent;    // 0x28 in the action data
    BSFixedString sTargetEvent;  // 0x30
    unsigned int uiResult;       // 0x38
    TESIdleForm* pSequence;                 // 0x40
    TESIdleForm* pAnimObjIdle;                 // 0x48
    unsigned int uiSequenceIndex;          // 0x50
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData)
        : ActionInput(aePriority, apSource, apAction, apTarget, aData), uiFlags(0) {}
    virtual ~BGSActionData() {}
    unsigned int uiFlags;          // 0x58
};
class TESActionData : public BGSActionData {
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apSource, BGSAction* apAction, TESObjectREFR* apTarget, Data aData)
        : BGSActionData(aePriority, apSource, apAction, apTarget, aData) {}
    virtual bool DoIt();
};
namespace Rumble {
    enum RUMBLE_TYPE { Hit, Block };
    void AddDiscreteRumble(RUMBLE_TYPE, float, float);
}
namespace BSRandom {
    float Float(float, float);
    float Float0To1();
    unsigned UnsignedInt(unsigned);
    inline bool Chance(float afChance) { return Float0To1() <= afChance; }
    inline bool PercentChance(const unsigned& auiPercent) { return UnsignedInt(~0u) % 100 < auiPercent; }
}
namespace ActorUtils { bool IsConditionDismembered(Actor&, const ActorValueInfo&); }
namespace FatmanDeaths { void NotifyOfFatmanDeaths(Actor*); }
namespace InteractionUtils { const BGSKeyword* GetStayInFurnitureOnDeathKeyword(); }
extern BGSAction* AnimationSystemUtils_GetDefaultObjectForActionFlinchStart();
extern Actor* TESObjectREFR_pPlayerRefr;
extern Actor* pPlayer_2;
extern ReferenceHandle hPlayer_2;
extern BGSListForm* FatManExplosionsFormList_DO_pForm;
extern unsigned char bDisableAllGore_uValue_str, bPlayerAlwaysStaggered_uValue_str;
extern BGSAction* ActionLegsCritical_pForm;
extern BGSAction* StumbleStartAction_pForm;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
// Q14: the closure of the local lambda livedismember: the captured actor and its call operator
struct DismemberTest {
    Actor* pActor;
    bool Actor_Combat_lambda_41f4d82f_operator_call() const;
};
extern float fCritEffectOnDeathPercent_uValue_str, fCombatSpeakHitChance_uValue_str, fCombatSpeakHitThreshold_uValue_str, fGetHitPainMult_uValue_str, fHitReactionTimer_uValue_str, fKnockbackForceMax_uValue_str, fKnockbackTime_uValue_str;
extern float fRumbleStruckTime_uValue_str, fRumbleStruckStrength_uValue_str, fRumbleBlockTime_uValue_str, fRumbleBlockStrength_uValue_str, fRumbleHitTime_uValue_str, fRumbleHitStrength_uValue_str, BSTimer_fGlobalTimeMultiplier, appTimer_fDelta;
extern const float fBS2HkScaleSC_Actor_Combat;
extern const __m128 vBS2HkScaleSC_Actor_Combat;
extern unsigned iStaggerAttackChance_uValue_str;

// The memory context of the thread for the length of a scope.
class AutoMemContext {
public:
    AutoMemContext(unsigned auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~AutoMemContext() { etMemContextS = uiPrevious; }
private:
    unsigned uiPrevious;
};

extern int S30_Actor_Combat;        // bit 0: rightWS is set
extern NiPoint3 rightWS;   // the right axis of the limb chain


// The engine's larger of two numbers (kept copy 0x140313290).
inline float NiMax(float f0, float f1) { return f0 > f1 ? f0 : f1; }

// src: PC_PDB_2019 0x140e01630
void Actor::DoHitMe(const HitData& arData)
{
    bool bkilled = false;
    if (!pCurrentProcess)
        return;

    {
        AutoMemContext context(0x71);
        if (pCurrentProcess)
            pCurrentProcess->ClearLastHitData();
    }
    const bool bsuppressReactions = GetActorFlag(14);
    {
        AutoMemContext context(0x71);
        if (pCurrentProcess)
            pCurrentProcess->SetLastHitData(arData);
    }

    ActorSmartPointer spaggressor(arData.hAggressor);
    TESObjectREFR_Events::SendHit(arData);

    const bool bsynchronized = BGSSynchronizedAnimationManager::QInstance()->IsReferenceInSynchronizedScene(GetHandle());
    const float fhealthDamage = arData.fHealthDamage;
    const float ftotalDamage = arData.fTotalDamage;
    const float fpercentBlocked = arData.fPercentBlocked;
    bool bplayHitDialogue = false;
    const bool bwasAlive = !IsDead(false);
    ObjectRefSmartPointer spsourceRef(arData.hSourceRef);
    Explosion* pexplosion = spsourceRef ? spsourceRef->AsExplosion() : 0;
    SetHitDirection(spaggressor);

    ActorSmartPointer spactorCause;
    if (spsourceRef && !spaggressor) {
        ActorCause* pcause = spsourceRef->GetActorCause();
        if (pcause && pcause->IsValid())
            spactorCause = ActorSmartPointer(pcause->actor);
    }

    if (fhealthDamage > 0.0f || arData.fTargetedLimbDamage != 0.0f) {
        const float fpreviousHealth = QActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().health);
        SetBodyPartHitGraphVariable(&arData);
        bkilled = DoDamage(fhealthDamage, spaggressor ? spaggressor : spactorCause) ||
                  (spaggressor && spaggressor->GetActorFlag(14)) || GetKillQueued();

        if (this == TESObjectREFR_pPlayerRefr && bkilled && bwasAlive && pexplosion && FatManExplosionsFormList_DO_pForm) {
            const BSTArray<TESForm*>& forms = FatManExplosionsFormList_DO_pForm->forms;
            for (BSTArray<TESForm*>::const_iterator iform = forms.begin(), last = forms.end(); iform != last; ++iform) {
                // the listed explosion is the one that hit
                const auto isSourceExplosion = [&]() -> bool {
                    const TESForm* pform = *iform;
                    return pform && pform->cFormType == 0x5a && pexplosion->baseObject && pform->iFormID == pexplosion->baseObject->iFormID;
                };
                if (isSourceExplosion()) {
                    FatmanDeaths::NotifyOfFatmanDeaths(this);
                    break;
                }
            }
        }

        const bool bcriticalKill = !GetEssential(false) && bkilled && bwasAlive &&
            (!arData.Weapon.GetObject() || arData.Weapon.GetObject()->attackType != 9 || arData.pAmmo);
        if (bcriticalKill) {
            // Q14: the spell is held in a local of its own type before it becomes the effect to apply
            SpellItem* pcriticalSpell = arData.GetCriticalEffect();
            MagicItem* pcritical = pcriticalSpell;
            if (!pcritical && arData.Weapon.GetObject() && BSRandom::Float(0.0f, 100.0f) <= fCritEffectOnDeathPercent_uValue_str)
                pcritical = arData.Weapon.instanceData ? arData.Weapon.instanceData->criticalEffect : arData.Weapon.GetObject()->criticalEffect;
            if (pcritical && !bDisableAllGore_uValue_str)
                (spaggressor ? spaggressor : this)->QuickRelease(pcritical, this, arData.Weapon.GetObject());

            if (spaggressor) {
                const BGSEquipIndex equipIndex = arData.EquipIndex;
                TESBoundObject* pitem;
                {
                    const BGSObjectInstanceT<TESObjectWEAP> weapon = spaggressor->GetCurrentItem<TESObjectWEAP, 43>(equipIndex);
                    pitem = weapon.GetObject();
                }
                if (EnchantmentItem* penchantment = GetCurrentWeaponEnchantment(equipIndex))
                    spaggressor->HandleKillBlowRecharge(this, pitem, penchantment, GetMagicCastingSource(equipIndex));
            }
        }

        BGSBodyPartData* pbodyPartData = GetBodyPartData();
        bool bcrippleStagger = false;
        BGSBodyPart* pbodyPart = 0;
        ActorValueInfo* plimbCondition = 0;
        float fdecapitate = 0.0f;
        SetRagdollInstant(pexplosion &&
            ((furnitureState & 0xc0000) != 0x80000 || !HasKeyword(InteractionUtils::GetStayInFurnitureOnDeathKeyword(), 0)));

        if (!extraData->GetPowerArmorRace()) {
            BGSObjectInstance aggressorInstance(spaggressor, 0);
            BGSObjectInstance unarmedInstance(
                spaggressor ? BGSObjectInstanceT<TESObjectWEAP>(spaggressor->GetVisualsRace()->GetUnarmedWeapon(), 0)
                            : BGSObjectInstanceT<TESObjectWEAP>(pDefaultUnarmedWeapon, 0));
            const BGSObjectInstance& weaponInstance = arData.Weapon.GetObject() ? static_cast<const BGSObjectInstance&>(arData.Weapon) : unarmedInstance;
            BGSObjectInstance thisInstance(this, 0);

            if (pexplosion) {
                const BSTArray<Explosion::ExplodedLimb>* plimbs = pexplosion->GetAffectedLimbArray(this);
                const float fadjustedDamage = (this == TESObjectREFR_pPlayerRefr || (spaggressor && spaggressor == TESObjectREFR_pPlayerRefr)) ?
                    DifficultyLevelAdjustHealthModifier(fhealthDamage) : fhealthDamage;
                if (pbodyPartData && plimbs && fadjustedDamage > 0.0f) {
                    bool bknockedDown = false;
                    for (const Explosion::ExplodedLimb& limb : *plimbs) {
                        pbodyPart = pbodyPartData->GetBodyPart(limb.limb);
                        if (!pbodyPart || !(plimbCondition = pbodyPart->condition) || plimbCondition->type != 5)
                            continue;
                        const float fpreviousCondition = GetActorValue(*plimbCondition);
                        const unsigned char uchealthPercent = pbodyPart->ucHealthPercent;
                        const float fmaxHealth = QPermanentActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().health);
                        const float flimbHealth = fmaxHealth * (uchealthPercent * 0.01f);
                        float fconditionPercent = fadjustedDamage / flimbHealth * 100.0f;
                        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ModifyIncomingLimbDamage, this, &aggressorInstance, &weaponInstance, &fconditionPercent);
                        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ModifyOutgoingLimbDamage, spaggressor, &thisInstance, &weaponInstance, &fconditionPercent);
                        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ModifyExplosionLimbDamage, spaggressor, &thisInstance, &fconditionPercent);
                        const bool bwasKnockedDown = IsKnockedDown();
                        ModActorValue(DamageModifier, *plimbCondition, -fconditionPercent, spaggressor);
                        // Q14: whether this hit took the limb from intact to crippled, kept as a named flag
                        const bool bcrippled = fpreviousCondition > 0.0f && GetActorValue(*plimbCondition) <= 0.0f;
                        if (!bkilled && bcrippled &&
                            QActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().limbInjuryInhibitor) == 0.0f) {
                            if (!bwasKnockedDown && IsKnockedDown())
                                bknockedDown = true;
                            else if (CanMove())
                                bcrippleStagger = true;
                            if (pbodyPart->GetFlag(BGSBodyPart::HeadTracking))
                                OnCrippleLimb(pbodyPart);
                        }
                    }
                    if (bknockedDown) {
                        TESActionData action(ActionInput::Normal, this, ActionLegsCritical_pForm, 0, 0.0f);
                        action.DoIt();
                    }
                }
            } else {
                const bool bheadKill = bwasAlive && bkilled && arData.eDamageLimb == BGSBodyPartDefs::Head;
                if (bheadKill)
                    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ModifyDecapitationChance, spaggressor, &weaponInstance, &thisInstance, &fdecapitate);
                if (arData.eDamageLimb != BGSBodyPartDefs::NoLimb && pbodyPartData) {
                    pbodyPart = pbodyPartData->GetBodyPart(arData.eDamageLimb);
                    if (pbodyPart && (plimbCondition = pbodyPart->condition) && plimbCondition->type == 5) {
                        const float fpreviousCondition = GetActorValue(*plimbCondition);
                        float fdamage = arData.fTargetedLimbDamage;
                        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ModifyIncomingLimbDamage, this, &aggressorInstance, &weaponInstance, &fdamage);
                        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ModifyOutgoingLimbDamage, spaggressor, &thisInstance, &weaponInstance, &fdamage);
                        const bool bwasKnockedDown = IsKnockedDown();
                        ModActorValue(DamageModifier, *plimbCondition, -fdamage, spaggressor);
                        // Q14: whether this hit took the limb from intact to crippled, kept as a named flag
                        const bool bcrippled = fpreviousCondition > 0.0f && GetActorValue(*plimbCondition) <= 0.0f;
                        if (!bkilled && bcrippled &&
                            QActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().limbInjuryInhibitor) == 0.0f) {
                            if (!bwasKnockedDown && IsKnockedDown()) {
                                TESActionData action(ActionInput::Normal, this, ActionLegsCritical_pForm, 0, 0.0f);
                                action.DoIt();
                            } else if (CanMove()) {
                                bcrippleStagger = true;
                            }
                            if (pbodyPart->GetFlag(BGSBodyPart::HeadTracking))
                                OnCrippleLimb(pbodyPart);
                        }
                    }
                }
            }
        }

        if (Get3D()) {
            BGSObjectInstance source(0, 0);
            if (spsourceRef) {
                if (spsourceRef->AsActor())
                    source = BGSObjectInstanceT<TESForm>(spsourceRef->extraData->GetLevCreaOriginalBase(), 0);
                if (!source.object)
                    source = BGSObjectInstanceT<TESForm>(spsourceRef->baseObject, 0);
            } else {
                source = arData.Weapon;
            }

            if (!bsuppressReactions) {
                const bool bkillBlow = bwasAlive && bkilled && !GetEssential(false) && CanKillMe(spaggressor) && GetSpeedMult() > 0.0f && spaggressor;
                if (bkillBlow) {
                    if (GetKillQueued())
                        TaskQueueInterface_pInstance->QueueWeaponKillForce(arData);
                    else
                        spaggressor->DoWeaponKillForce(arData, false);
                }
                if (!bkilled) {
                    const bool bcanTalk = !HasDialogueSuppression() && !IsinDialogue() && !pCurrentProcess->GetGreetingFlag();
                    if (bcanTalk &&
                        (fhealthDamage / fpreviousHealth > fCombatSpeakHitThreshold_uValue_str || BSRandom::Chance(fCombatSpeakHitChance_uValue_str)))
                        bplayHitDialogue = true;
                    if (!IsKnockedOut() && !IsKnockedDown()) {
                        if (arData.GetFlag(16)) {
                            Recoil(true);
                        } else if (static_cast<float>(arData.eStagger) > 0.0f || (spaggressor && spaggressor == TESObjectREFR_pPlayerRefr)) {
                            BGSAction* paction;
                            bool blarge = (this == TESObjectREFR_pPlayerRefr && bPlayerAlwaysStaggered_uValue_str) || arData.GetFlag(15) || arData.GetFlag(0) || (arData.Weapon.GetObject() && unsigned(static_cast<signed char>(arData.Weapon.GetObject()->attackType) + 1) > 7);
                            if (!blarge)
                                blarge = BSRandom::PercentChance(iStaggerAttackChance_uValue_str);
                            if (blarge && static_cast<float>(arData.eStagger) > 0.0f)
                                paction = reinterpret_cast<BGSAction*>(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().GetObject(0x218));
                            else
                                paction = StumbleStartAction_pForm;
                            Stagger(arData.eStagger, paction, &arData);
                        }
                    }
                }
            }

            // Q14: stand-in for the local lambda that tests the limb condition; it captures the actor
            const DismemberTest livedismember = { this };
            const BGSObjectInstanceT<TESObjectWEAP>& weapon = arData.Weapon;
            const TESObjectWEAP* pweapon = weapon.GetObject();
            if (pweapon && (weapon.instanceData ? weapon.instanceData->damageType : pweapon->damageType) == 3)
                source = BGSObjectInstanceT<TESForm>(0, 0);
            if (source.object && !GetEssential(true) && (IsDead(false) || (pbodyPart && pbodyPart->ucGoreCount > 0 && plimbCondition))) {
                using namespace BGSBodyPartDefs;
                bool bexplosion = false;
                if (spsourceRef && spsourceRef->AsExplosion())
                    bexplosion = true;
                CAUSE_OF_DEATH ecause = OtherDeath;
                switch (source.object->cFormType) {
                case 0x2b: ecause = fdecapitate != 0.0f ? DecapitationDeath : MeleeDeath; break;
                case 0x30: ecause = FireDeath; break;
                case 0x44: case 0x5a: ecause = ExplosionDeath; break;
                case 0x5b: ecause = EnergyDeath; break;
                case 0x33: case 0x42: case 0x45: case 0x46:
                    ecause = BulletDeath;
                    source = arData.Weapon;
                    break;
                }
                if (bexplosion)
                    ecause = ExplosionDeath;
                const bool bdismember = plimbCondition && bkilled && pbodyPart;
                if (bdismember && pbodyPart->GetFlag(BGSBodyPart::Severable) && fdecapitate != 0.0f) {
                    HitData hitData;
                    ModActorValue(DamageModifier, *plimbCondition, GetActorValue(*plimbCondition));
                    hitData.InitializeHitData(0, 0, 0.0f);
                    hitData.uiFlags |= 0x40;
                    hitData.eDamageLimb = BGSBodyPartDefs::Head;
                    DismemberLimbs(hitData, source, ecause, false, false, false);
                } else if (bdismember &&
                    ((!pbodyPart->GetFlag(BGSBodyPart::Severable) && !pbodyPart->GetFlag(BGSBodyPart::Explodable)) ||
                     (!pbodyPart->ucReplacement && pbodyPart->GetFlag(BGSBodyPart::Absolute)))) {
                    BGSBodyPart* ptorso = pbodyPartData ? pbodyPartData->GetBodyPart(BGSBodyPartDefs::Torso) : 0;
                    if (ptorso && ptorso->GetFlag(BGSBodyPart::Explodable) && ptorso->GetFlag(BGSBodyPart::Absolute)) {
                        HitData hitData;
                        ModActorValue(DamageModifier, *plimbCondition, GetActorValue(*plimbCondition));
                        hitData.uiFlags |= 0x80;
                        hitData.eDamageLimb = BGSBodyPartDefs::Torso;
                        DismemberLimbs(hitData, source, ecause, false, false, false);
                    }
                } else if (!plimbCondition) {
                    DismemberLimbs(arData, source, ecause, false, false, false);
                } else if (GetActorValue(*plimbCondition) <= 0.0f && (bkilled || livedismember.Actor_Combat_lambda_41f4d82f_operator_call())) {
                    DismemberLimbs(arData, source, ecause, false, false, false);
                }
            }
        }
        if (bcrippleStagger && plimbCondition && !ActorUtils::IsConditionDismembered(*this, *plimbCondition))
            Stagger(MaximumStagger,
                reinterpret_cast<BGSAction*>(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().GetObject(0x4d8)), &arData);
    }

    if (Get3D()) {
        if (fpercentBlocked > 0.0f) {
            BlockHit();
            BSTSingletonSDMBase_pinstanceS_CombatDialogueManager->StartDialogue(this, 0, 3, 0x21, false, -1.0f);
            if (!spsourceRef && spaggressor && !arData.GetFlag(15) && !IsDead(false))
                spaggressor->Recoil(false);
            if (QActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().actionPoints) > 0.0f) {
                const float fdrain = CombatFormulas::CalcBlockActionPointsDrain(arData);
                if (fdrain > 0.0f)
                    DamageActorValue(*BSTSingletonImplicit<ActorValue>::QInstance().actionPoints, fdrain);
            }
            if (this == pPlayer_2) {
                if (!BSTSingletonSDMBase_pinstanceS_VATS->mode)
                    ImageSpaceModifierInstanceForm::Trigger(TESImageSpaceModifier::GetGetHit(), fGetHitPainMult_uValue_str, 0);
                if (!(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->blockingMenuCount > 0))
                    Rumble::AddDiscreteRumble(Rumble::Block, fRumbleBlockStrength_uValue_str, fRumbleBlockTime_uValue_str);
            } else if (arData.hAggressor.iBits == hPlayer_2.iBits && !spsourceRef && !(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->blockingMenuCount > 0)) {
                Rumble::AddDiscreteRumble(Rumble::Block, fRumbleBlockStrength_uValue_str, fRumbleBlockTime_uValue_str);
            }
        } else {
            if (!bsuppressReactions) {
                const bool bpushedBack = !bsynchronized && GetSpeedMult() > 0.0f && !pRace->GetRaceFlag(10) &&
                    (!spsourceRef || !spsourceRef->AsProjectile());
                if (bpushedBack) {
                    // Q14: the base speed is a local of its own, copied into the value that is limited and modified below
                    const float fpushBack = arData.fPushBack > 0.0f ? arData.fPushBack :
                        CombatFormulas::GetKnockbackSpeed(this, static_cast<int>(ftotalDamage));
                    float fknockbackSpeed = fpushBack;
                    NiPoint3 delta = position - AlignedPoint3A(NiPoint3(spaggressor ? spaggressor->GetLocation() : arData.ImpactData.position));
                    if (fknockbackSpeed > fKnockbackForceMax_uValue_str)
                        fknockbackSpeed = fKnockbackForceMax_uValue_str;
                    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ModifyKnockbackSpeed, this, &fknockbackSpeed);
                    delta.Unitize();
                    const NiPoint3 velocity = fknockbackSpeed * delta;
                    if (bhkCharacterController* pcontroller = GetCharController())
                        pcontroller->SetVelocityModifier(AlignedPoint3A(velocity), fKnockbackTime_uValue_str);
                }

                AIProcess* pprocess = pCurrentProcess;
                const bool bplayHitReaction = this != TESObjectREFR_pPlayerRefr && (visibilityFlags & 7) == 7 && pprocess &&
                    pprocess->GetHitReactionTimer() < 0.0f && GetLoadedFlag(1);
                if (bplayHitReaction) {
                    NiAVObject* proot = Get3DForPerspective(false);
                    BGSBodyPartData* pbodyPartData = GetBodyPartData();
                    if (proot && pbodyPartData) {
                        BGSBodyPart* pbodyPart = pbodyPartData->GetBodyPart(arData.eDamageLimb);
                        NiAVObject* pcontact;
                        if (!pbodyPart) {
                            hkSphere hitSphere;
                            hitSphere.center = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&arData.ImpactData.position.x), vBS2HkScaleSC_Actor_Combat),
                                DirectX::g_XMMask3);
                            hitSphere.radius = fBS2HkScaleSC_Actor_Combat * 20.0f;
                            pcontact = TESHavokUtilities::GetClosestBipedAVObject(proot, hitSphere, false);
                        } else {
                            pcontact = BSUtilities::GetObjectByName(proot, pbodyPart->node, true, true);
                        }
                        for (unsigned uilimb = 0; uilimb < 26; ++uilimb) {
                            pbodyPart = pbodyPartData->GetBodyPart(static_cast<BGSBodyPartDefs::LIMB_ENUM>(uilimb));
                            if (!pbodyPart)
                                continue;
                            const HitReactionData& chain = pbodyPart->GetFlag(BGSBodyPart::HitReaction) ? pbodyPart->reaction : pbodyPartData->reaction;
                            if (!chain.startBone.QLength() || !chain.endBone.QLength())
                                continue;
                            NiAVObject* pstart = BSUtilities::GetObjectByName(proot, chain.startBone, true, true);
                            NiAVObject* pend = BSUtilities::GetObjectByName(proot, chain.endBone, true, true);
                            if (!pstart || !pend || pstart == pend)
                                continue;
                            bool bwithinChain = false;
                            for (NiAVObject* pnode = pcontact; pnode && pnode != proot && !bwithinChain; pnode = pnode->parent)
                                bwithinChain = (pnode == pstart);
                            if (!bwithinChain)
                                continue;

                            if (!(S30_Actor_Combat & 1)) {
                                S30_Actor_Combat |= 1;
                                rightWS = NiPoint3(1.0f, 0.0f, 0.0f);
                            }
                            const NiPoint3 chainOffset = pend->worldPosition - pstart->worldPosition;
                            NiPoint3 chainDir = chainOffset;
                            chainDir.Unitize();
                            NiQuaternion startChainRotWS, endChainRotWS, midChainRotWS;
                            startChainRotWS.FromRotation(pstart->worldRotation);
                            endChainRotWS.FromRotation(pend->worldRotation);
                            midChainRotWS.Slerp(0.5f, startChainRotWS, endChainRotWS);
                            NiMatrix3 midChainRot;
                            midChainRotWS.ToRotation(midChainRot);
                            PerformAction(AnimationSystemUtils_GetDefaultObjectForActionFlinchStart(), 0);

                            const NiPoint3 right = midChainRot * rightWS;
                            const NiPoint3 lateral = CrossProduct(chainDir, right);
                            const NiPoint3 vertical = CrossProduct(chainDir, lateral);
                            const NiPoint3 twist = CrossProduct(chainDir, arData.ImpactData.direction);
                            NiPoint3 chainStartToContactDir = arData.ImpactData.position - AlignedPoint3A(pstart->worldPosition);
                            chainStartToContactDir.Unitize();
                            float fweight = chainStartToContactDir.Dot(chainDir);
                            if (fweight > 1.0f)
                                fweight = 1.0f;
                            else if (fweight < 0.0f)
                                fweight = 0.0f;

                            const NiPoint3 closest = pstart->worldPosition + chainOffset * fweight;
                            const float flateral = AlignedDot(arData.ImpactData.direction, AlignedPoint3A(lateral));
                            SetGraphVariable(chain.lateral, flateral * -90.0f * fweight);
                            const float fvertical = AlignedDot(arData.ImpactData.direction, AlignedPoint3A(vertical));
                            SetGraphVariable(chain.vertical, fvertical * -90.0f * fweight);
                            NiPoint3 closestDir = arData.ImpactData.position - AlignedPoint3A(closest);
                            closestDir.Unitize();
                            const float ftwist = closestDir * twist;
                            SetGraphVariable(chain.twist, ftwist * -90.0f * fweight);
                            pprocess->SetHitReactionTimer(fHitReactionTimer_uValue_str);
                        }
                    }
                }
            }

            unsigned uirestrictions = CalcRestrictions(appTimer_fDelta);
            if (spaggressor && spaggressor == TESObjectREFR_pPlayerRefr)
                uirestrictions &= ~8u;
            const bool bbleeds = !arData.GetFlag(15) && !arData.GetFlag(16) && fhealthDamage > 0.0f && !(uirestrictions & 0xe);
            if (bbleeds) {
                CreateBlood(fhealthDamage, arData);
                if (spaggressor)
                    spaggressor->CreateBloodOnWeapon(fhealthDamage, arData, this);
            }

            const bool bplayerHit = (this == TESObjectREFR_pPlayerRefr && (!pexplosion || !pexplosion->GetExplosionBase()->GetExplosionFlag(8))) ||
                (arData.hAggressor.iBits == hPlayer_2.iBits && !spsourceRef);
            if (bplayerHit) {
                float fstrength = fRumbleStruckStrength_uValue_str;
                float fduration = fRumbleStruckTime_uValue_str;
                if (spaggressor && spaggressor != TESObjectREFR_pPlayerRefr && !BSTSingletonSDMBase_pinstanceS_VATS->mode) {
                    const float fhitStrength = fGetHitPainMult_uValue_str;
                    NiAVObject* paggressor3D = spaggressor->Get3D();
                    ImageSpaceModifierInstanceForm::Trigger(TESImageSpaceModifier::GetGetHit(), fhitStrength, paggressor3D);
                } else {
                    fstrength = fRumbleHitStrength_uValue_str;
                    fduration = fRumbleHitTime_uValue_str;
                    if (BSTSingletonSDMBase_pinstanceS_VATS->mode)
                        fduration *= BSTimer_fGlobalTimeMultiplier;
                }
                if (!(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->blockingMenuCount > 0))
                    Rumble::AddDiscreteRumble(Rumble::Hit, fstrength, fduration);
            }
        }

        if (arData.pHitEffect && spaggressor && fpercentBlocked < 1.0f)
            spaggressor->DoCombatSpellApply(*arData.pHitEffect, this);
        if (!bsuppressReactions && spaggressor && arData.spAttackData && arData.spAttackData->Data_fKnockdown > 0.0f && !IsOnFlyingMount())
            pCurrentProcess->KnockExplosion(this, spaggressor->GetLocation(), arData.spAttackData->Data_fKnockdown);
    }

    if (!spaggressor && spactorCause)
        spaggressor = spactorCause;
    CombatController* pcombatController = pCombatController;
    if (spaggressor && spaggressor->pCurrentProcess && spaggressor->pCurrentProcess->GetPreventCombat())
        spaggressor = 0;
    AttackedBy(spaggressor, arData.Weapon, 0);
    if (HasDialogueSuppression() || IsinDialogue())
        bplayHitDialogue = false;
    if (!pcombatController && pCombatController)
        pCombatController->DamagedByAttacker(spaggressor, fhealthDamage);
    if (bplayHitDialogue)
        BSTSingletonSDMBase_pinstanceS_CombatDialogueManager->StartDialogue(this, spaggressor, 3, 0x1c, true, -1.0f);
    if (ftotalDamage > 0.0f) {
        float frestorePercent = 0.0f;
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::RestoreActionPoints, this, &frestorePercent);
        if (frestorePercent > 0.0f) {
            // Q14: NiMax repeats the lower bound of the test above and is redundant here; 0x140c68da0 shows the same pair for an effect's duration
            const float famount = NiMax(0.0f, frestorePercent) * ftotalDamage;
            const ActorValueInfo& ractionPoints = GetActionCostActorValue();
            RestoreActorValue(ractionPoints, famount);
        }
    }
}
