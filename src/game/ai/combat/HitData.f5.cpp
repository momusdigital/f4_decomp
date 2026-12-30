// Functions of game/ai/combat/HitData in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "Actor.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "OBJ_REFR.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "hkPlanarPrelude.h"
#include "shared/BGSEquipIndex.h"
#include "TESForm.h"
#include "shared/HandleManager.h"
#include "shared/TESObjectWEAP.h"
#include "shared/BGSObjectInstanceT.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"
#include "types/Projectile.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSAttackData.h"

// @f4 0x140fbe300  game/ai/combat/HitData.cpp:293
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_HitData_InitializeHitData_BGSObjectInstanceT {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class SpellItem;
class TESAmmo;
class TESObjectARMO;

// src: PDB 1.10.155
enum STAGGER_MAGNITUDE : int
{
    STAGGER_NONE = 0x0,
    STAGGER_SMALL = 0x1,
    STAGGER_MEDIUM = 0x2,
    STAGGER_LARGE = 0x3,
    STAGGER_EXTRA_LARGE = 0x4,
};

// src: PDB 1.10.155
namespace BGSBodyPartDefs
{
enum LIMB_ENUM : int
{
    LIMB_NONE = -1,
    LIMB_TORSO = 0x0,
    LIMB_HEAD_1 = 0x1,
};
}

// src: PDB 1.10.155
struct __declspec(align(16)) DamageImpactData
{
    unsigned int kLocation_x;
    unsigned int kLocation_y;
    unsigned int kLocation_z;
    unsigned int unk_000c;
    unsigned int kNormal_x;
    unsigned int kNormal_y;
    unsigned int kNormal_z;
    unsigned int unk_001c;
    unsigned int kVelocity_x;
    unsigned int kVelocity_y;
    unsigned int kVelocity_z;
    unsigned int unk_002c;
    unsigned int unk_0030;
    unsigned int unk_0034;
    unsigned int unk_0038;
    unsigned int unk_003c;
};



// src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0)
            delete pObject;
    }

    T* pPtr;   // 0x0
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject != nullptr)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld != nullptr)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arOther) { return operator=(arOther.m_pObject); }

    T* m_pObject;   // 0x0
};

// src: PDB 1.10.155
class BGSObjectInstance
{
public:
    BGSObjectInstance() {}
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);   // 0x1402f7b50
    BGSObjectInstance(const BGSObjectInstance& arCopy);                       // 0x1402f7bf0
    BGSObjectInstance& operator=(const BGSObjectInstance& arCopy);            // 0x1402f7c20

    TESForm* pObject;                                                                     // 0x0
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;   // 0x8
};

// src: PDB 1.10.155
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT() {}
    BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

// src: PDB 1.10.155
class VATSCommand : public BSIntrusiveRefCounted
{
public:
    virtual ~VATSCommand();

    unsigned int unk_000c, kNormal_x, kNormal_y, unk_0018;
    unsigned int unk_001c, kVelocity_x, kVelocity_y, unk_0028;
    unsigned int unk_002c, unk_0030, unk_0034, unk_0038;
    unsigned int unk_003c, unk_0040, unk_0044, unk_0048;
    unsigned int unk_004c, unk_0050, unk_0054, unk_0058;
    unsigned int unk_005c, unk_0060, unk_0064, unk_0068;
    unsigned int unk_006c, unk_0070, unk_0074, unk_0078;
    unsigned int unk_007c, unk_0080, unk_0084, unk_0088;
    unsigned int unk_008c, unk_0090, unk_0094, unk_0098;
    unsigned int unk_009c, unk_00a0, unk_00a4, unk_00a8;
    unsigned int unk_00ac, unk_00b0, unk_00b4, unk_00b8;
    unsigned int unk_00bc, unk_00c0, unk_00c4, unk_00c8;
    unsigned int unk_00cc, unk_00d0, unk_00d4, unk_00d8;
    unsigned int unk_00dc, unk_00e0, unk_00e4, unk_00e8;
    unsigned int unk_00ec, unk_00f0, unk_00f4, unk_00f8;
    unsigned int unk_00fc, unk_0100, unk_0104, unk_0108;
    unsigned int unk_010c, unk_0110, unk_0114, unk_0118;
    unsigned int uiLoadedAmmoCount;   // 0x11c
    unsigned char ucFireShots;        // 0x120
};

// src: PDB 1.10.155
class BGSAttackData : public NiRefObject
{
public:
    struct AttackData
    {
        float fDamageMult;         // 0x18
        float fAttackChance;       // 0x1c
        SpellItem* pAttackSpell;   // 0x20
        unsigned int uiFlags;      // 0x28, kPowerAttack = bit 2
    };

    BSFixedString Event;   // 0x10
    AttackData Data;       // 0x18
};

// src: PDB 1.10.155
class TESObjectWEAP : public TESForm
{
public:
    struct InstanceData : TBO_InstanceData
    {
        unsigned int kNormal_x, kNormal_y, unk_0018, unk_001c;
        unsigned int kVelocity_x, kVelocity_y, unk_0028, unk_002c;
        unsigned int unk_0030, unk_0034, unk_0038, unk_003c;
        unsigned int unk_0040, unk_0044, unk_0048, unk_004c;
        unsigned int unk_0050, unk_0054, unk_0058, unk_005c;
        unsigned int unk_0060, unk_0064, unk_0068, unk_006c;
        unsigned int unk_0070, unk_0074, unk_0078, unk_007c;
        unsigned int unk_0080, unk_0084, unk_0088, unk_008c;
        unsigned int unk_0090, unk_0094, unk_0098, unk_009c;
        unsigned int unk_00a0, unk_00a4, unk_00a8, unk_00ac;
        unsigned int unk_00b0, unk_00b4, unk_00b8, unk_00bc;
        unsigned int unk_00c0, unk_00c4, unk_00c8, unk_00cc;
        unsigned int unk_00d0, unk_00d4, unk_00d8, unk_00dc;
        unsigned int unk_00e0, unk_00e4, unk_00e8, unk_00ec;
        unsigned int unk_00f0, unk_00f4, unk_00f8, unk_00fc;
        unsigned int unk_0100, unk_0104, unk_0108, unk_010c;
        unsigned int uiFlags;           // 0x110
        unsigned int unk_0114, unk_0118, unk_011c, unk_0120;
        unsigned int unk_0124, unk_0128, unk_012c, unk_0130;
        unsigned char unk_0134;
        unsigned char unk_0135;
        unsigned char unk_0136;
        char eType;                     // 0x137
    };

    // The slots between the TESForm virtuals and the instance-data accessor.
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual TBO_InstanceData* CreateInstanceData(const TBO_InstanceData* apInstanceData);   // 0x2b0, src: reasoned
    virtual TBO_InstanceData* GetInstanceData() const;                                     // 0x2b8, src: reasoned

    unsigned __int64 kVelocity_x, unk_0028, unk_0030, unk_0038;
    unsigned __int64 unk_0040, unk_0048, unk_0050, unk_0058;
    unsigned __int64 unk_0060, unk_0068, unk_0070, unk_0078;
    unsigned __int64 unk_0080, unk_0088, unk_0090, unk_0098;
    unsigned __int64 unk_00a0, unk_00a8, unk_00b0, unk_00b8;
    unsigned __int64 unk_00c0, unk_00c8, unk_00d0, unk_00d8;
    unsigned __int64 unk_00e0, unk_00e8, unk_00f0, unk_00f8;
    unsigned __int64 unk_0100, unk_0108, unk_0110, unk_0118;
    unsigned __int64 unk_0120, unk_0128, unk_0130, unk_0138;
    unsigned __int64 unk_0140, unk_0148, unk_0150, unk_0158;
    unsigned __int64 unk_0160, unk_0168, unk_0170, unk_0178;
    unsigned __int64 unk_0180, unk_0188, unk_0190;
    InstanceData WeaponData;             // 0x198
    TESObjectWEAP* p1stPersonModel;      // 0x2a8
    TESObjectWEAP* pTemplate;            // 0x2b0
};

extern TESForm* pDefaultUnarmedWeapon;   // pDefaultUnarmedWeapon

const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* Actor_GetActorHandle(Actor* apActor, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* apHandle);   // Actor::GetActorHandle
const BGSObjectInstanceT<TESObjectARMO>* Actor_GetCurrentShield(const Actor* apActor, BGSObjectInstanceT<TESObjectARMO>* apShield);   // Actor::GetCurrentShield
const NiPointer<BGSAttackData>* Actor_GetCurrentAttackData(const Actor* apActor);   // Actor::GetCurrentAttackData
bool Actor_IsBashing(const Actor* apActor);   // Actor::IsBashing
TESAmmo* Actor_GetCurrentAmmo(Actor* apActor, BGSEquipIndex aEquipIndex);   // Actor::GetCurrentAmmo
float Actor_GetCurrentWeaponHealthPct(const Actor* apActor, BGSEquipIndex aEquipIndex);   // Actor::GetCurrentWeaponHealthPct
bool BGSEntryPoint_HandleEntryPoint(int aeEntryPoint, Actor* apActor, ...);   // BGSEntryPoint::HandleEntryPoint
float CombatFormulas_CalcWeaponDamage_TESAmmo(const TESForm* apAttacker, const TESObjectWEAP::InstanceData* apInstanceData, const TESAmmo* apAmmo, float afHealthPct, float afRangeMult);   // CombatFormulas::CalcWeaponDamage
float CombatFormulas_CalcBashDamage(ActorValueOwner* apOwner, const BGSObjectInstance& arWeapon);   // CombatFormulas::CalcBashDamage
float CombatFormulas_CalcWeaponRangeDamageMult(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, float afDistance);   // CombatFormulas::CalcWeaponRangeDamageMult

// src: PDB 1.10.155
class HitData
{
public:
    enum FLAG
    {
        kPredictDamage = 13,
        kSkipDamageCalc = 14,
        kBashing = 15,
        kBashAttack = 16,
        kPowerAttack = 17,
        kMeleeAttack = 18,
    };

    bool GetFlag(FLAG aeFlag) const { return ((uiFlags >> aeFlag) & 1) != 0; }
    void SetFlag(FLAG aeFlag, bool abSet)
    {
        if (abSet)
            uiFlags |= 1u << aeFlag;
        else
            uiFlags &= ~(1u << aeFlag);
    }

    // src: PC_PDB_2019 0x140fbe300
    void InitializeHitData(Actor* apAggressor, Actor* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, bool abMeleeAttack);

    DamageImpactData ImpactData;                                                // 0x0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor;          // 0x40
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;             // 0x44
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSourceRef; // 0x48
    NiPointer<BGSAttackData> spAttackData;                                     // 0x50
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                                  // 0x58
    SpellItem* pCriticalEffect;                                                // 0x68
    SpellItem* pHitEffect;                                                     // 0x70
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;   // 0x78
    const TESAmmo* pAmmo;                                                      // 0x80
    void* pDamageTypesA;                                                       // 0x88
    float fHealthDamage;                                                       // 0x90
    float fTotalDamage;                                                        // 0x94
    float fPhysicalDamage;                                                     // 0x98
    float fTargetedLimbDamage;                                                 // 0x9c
    float fPercentBlocked;                                                     // 0xa0
    float fResistedPhysicalDamage;                                             // 0xa4
    float fResistedTypedDamage;                                                // 0xa8
    STAGGER_MAGNITUDE eStagger;                                                // 0xac
    float fSneakAttackBonus;                                                   // 0xb0
    float fBonusHealthDamageMult;                                              // 0xb4
    float fPushBack;                                                           // 0xb8
    float fReflectedDamage;                                                    // 0xbc
    float fCriticalDamageMult;                                                 // 0xc0
    unsigned int uiFlags;                                                      // 0xc4
    BGSEquipIndex EquipIndex;                                                  // 0xc8
    unsigned int uiMaterial;                                                   // 0xcc
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;                                    // 0xd0
};

STAGGER_MAGNITUDE HitData_CalculateStagger(HitData* apThis, Actor* apAggressor, Actor* apTarget);   // HitData::CalculateStagger
void HitData_CollectDamage(HitData* apThis, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, float afRangeMult);   // HitData::CollectDamage
void HitData_ReduceDamage(HitData* apThis, bool abReducePhysical);   // HitData::ReduceDamage
void HitData_SetTargetedLimb(HitData* apThis, Projectile* apProjectile);   // HitData::SetTargetedLimb
void HitData_AdjustAttackDamage(HitData* apThis);   // HitData::AdjustAttackDamage
void HitData_DetermineOutcome(HitData* apThis);   // HitData::DetermineOutcome
float HitData_DetermineCriticalDamage(HitData* apThis);   // HitData::DetermineCriticalDamage
void HitData_MultLimbDamage(HitData* apThis);   // HitData::MultLimbDamage

// The infinity in every lane.
extern const __m128 DirectX_g_XMInfinity;

// The members of Actor this function calls that the shared header does not declare.
class ActorCombat : public Actor
{
public:
    BGSObjectInstanceT<TESObjectWEAP> Actor_GetUnarmedWeapon() const;   // Actor::GetUnarmedWeapon
};

// A point in one 16-byte aligned block (the layout of the engine's aligned point).
__declspec(align(16)) struct AlignedPoint
{
    float x;
    float y;
    float z;
    float w;
};

// The length of a vector's x, y and z; zero when it is infinite.
inline float Length3(__m128 akVector)
{
    __m128 kLengthSquared = _mm_mul_ps(akVector, akVector);
    __m128 kTemp = _mm_shuffle_ps(kLengthSquared, kLengthSquared, _MM_SHUFFLE(1, 2, 1, 2));
    kLengthSquared = _mm_add_ss(kLengthSquared, kTemp);
    kTemp = _mm_shuffle_ps(kTemp, kTemp, _MM_SHUFFLE(1, 1, 1, 1));
    kLengthSquared = _mm_add_ss(kLengthSquared, kTemp);
    kLengthSquared = _mm_shuffle_ps(kLengthSquared, kLengthSquared, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 kLength = _mm_sqrt_ps(kLengthSquared);
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(kLength, DirectX_g_XMInfinity), kLength));
}

// Fills the hit record for an attack of apAggressor on apTarget: handles, flags, weapon, damage, stagger and outcome.
// src: PC_PDB_2019 0x140fbe300
void HitData::InitializeHitData(Actor* apAggressor, Actor* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, bool abMeleeAttack)
{
    if (apAggressor != nullptr)
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hHandle;
        hAggressor = *Actor_GetActorHandle(apAggressor, &hHandle);
    }

    if (apTarget != nullptr)
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hHandle;
        hTarget = *Actor_GetActorHandle(apTarget, &hHandle);
    }

    SetFlag(kMeleeAttack, abMeleeAttack);

    // A bash needs no weapon; any other attack uses the given weapon, else the aggressor's unarmed weapon, else the
    // default unarmed weapon.

    const bool bBashing = apAggressor != nullptr ? Actor_IsBashing(apAggressor) : false;
    if (bBashing)
    {
        SetFlag(kBashing, true);
        if (apTarget != nullptr && (apTarget->nMeleeAttackState - 1) <= 1)
            SetFlag(kBashAttack, true);
    }
    else
    {
        Weapon = arWeapon.pObject != nullptr
            ? arWeapon
            : (apAggressor != nullptr
                ? static_cast<const ActorCombat*>(apAggressor)->Actor_GetUnarmedWeapon()
                : BGSObjectInstanceT<TESObjectWEAP>(pDefaultUnarmedWeapon, nullptr));
        EquipIndex = aEquipIndex;
    }

    if (spAttackData.m_pObject == nullptr && apAggressor != nullptr && !GetFlag(kSkipDamageCalc))
        spAttackData = *Actor_GetCurrentAttackData(apAggressor);

    // The critical bonus is kept apart and added after the attack's own multiplier.
    float fCriticalHealthDamage = 0.0f;
    float fCriticalPhysicalDamage = 0.0f;

    BGSObjectInstance targetInstance(apTarget, nullptr);

    if (Weapon.pObject != nullptr)
    {
        float fWeaponHealthPct = 1.0f;
        float fRangeMult = 1.0f;

        if (!GetFlag(kSkipDamageCalc))
        {
            if (apAggressor != nullptr)
            {
                pAmmo = abMeleeAttack ? nullptr : Actor_GetCurrentAmmo(apAggressor, aEquipIndex);
                fWeaponHealthPct = Actor_GetCurrentWeaponHealthPct(apAggressor, aEquipIndex);
            }
            else
            {
                pAmmo = nullptr;
            }

            if (!abMeleeAttack && apAggressor != nullptr && apTarget != nullptr)
            {
                AlignedPoint kDelta;
                _mm_store_ps(&kDelta.x, _mm_sub_ps(_mm_load_ps(&apTarget->data.Location.x), _mm_load_ps(&apAggressor->data.Location.x)));
                fRangeMult = CombatFormulas_CalcWeaponRangeDamageMult(apAggressor, Weapon, Length3(_mm_load_ps(&kDelta.x)));
            }
        }

        const TESObjectWEAP::InstanceData* pInstanceData = static_cast<const TESObjectWEAP::InstanceData*>(Weapon.spInstanceData.pPtr);
        if (pInstanceData == nullptr)
        {
            pInstanceData = Weapon.pObject != nullptr
                ? static_cast<const TESObjectWEAP::InstanceData*>(static_cast<TESObjectWEAP*>(Weapon.pObject)->GetInstanceData())
                : nullptr;
        }

        fHealthDamage = CombatFormulas_CalcWeaponDamage_TESAmmo(apAggressor, pInstanceData, pAmmo, fWeaponHealthPct, fRangeMult);

        bool bBashEntryPointApplied = false;
        if (abMeleeAttack && static_cast<TESObjectWEAP*>(Weapon.pObject)->WeaponData.eType == 9)
        {
            bBashEntryPointApplied = true;
            BGSEntryPoint_HandleEntryPoint(26, apAggressor, &targetInstance, &fHealthDamage);
        }

        const float fCriticalDamage = HitData_DetermineCriticalDamage(this);
        fPhysicalDamage = fHealthDamage;
        fCriticalHealthDamage += fCriticalDamage;
        fCriticalPhysicalDamage += fCriticalDamage;

        if (!bBashEntryPointApplied)
        {
            const float fBaseHealthDamage = fHealthDamage;
            const float fBasePhysicalDamage = fPhysicalDamage;
            HitData_CollectDamage(this, Weapon, fRangeMult);
            const float fCriticalMult = fCriticalDamageMult - 1.0f;
            fCriticalHealthDamage += (fHealthDamage - fBaseHealthDamage) * fCriticalMult;
            fCriticalPhysicalDamage += (fPhysicalDamage - fBasePhysicalDamage) * fCriticalMult;
        }

        if (!GetFlag(kSkipDamageCalc))
        {
            const VATSCommand* pCommand = spVATSCommand.pPtr;
            if (pCommand != nullptr && pCommand->uiLoadedAmmoCount != 0 && pAmmo != nullptr)
            {
                const TESObjectWEAP::InstanceData* pInstance = static_cast<const TESObjectWEAP::InstanceData*>(Weapon.spInstanceData.pPtr);
                const bool bChargingAttack = pInstance != nullptr
                    ? ((pInstance->uiFlags >> 3) & 1) != 0
                    : ((static_cast<TESObjectWEAP*>(Weapon.pObject)->WeaponData.uiFlags >> 3) & 1) != 0;
                if (bChargingAttack)
                {
                    unsigned int uiLoadedAmmoCount = pCommand->uiLoadedAmmoCount;
                    if (uiLoadedAmmoCount < 1)
                        uiLoadedAmmoCount = 1;
                    fHealthDamage = (float)uiLoadedAmmoCount * fHealthDamage;
                }
            }
        }
    }
    else if (bBashing)
    {
        // A bash with no weapon: the shield decides the damage when one is held.
        BGSObjectInstanceT<TESObjectARMO> shield;
        Actor_GetCurrentShield(apAggressor, &shield);

        const float fDamageMult = spAttackData.m_pObject != nullptr ? spAttackData.m_pObject->Data.fDamageMult : 1.0f;
        const BGSObjectInstance* pBashWeapon = shield.pObject != nullptr
            ? &shield
            : static_cast<const BGSObjectInstance*>(&arWeapon);

        ActorValueOwner* pOwner = nullptr;
        if (apAggressor != nullptr)
            pOwner = apAggressor;

        fHealthDamage = CombatFormulas_CalcBashDamage(pOwner, *pBashWeapon) * fDamageMult;
        BGSEntryPoint_HandleEntryPoint(26, apAggressor, &targetInstance, &fHealthDamage);
        fPhysicalDamage = fHealthDamage;
    }

    eStagger = HitData_CalculateStagger(this, apAggressor, apTarget);

    const BGSAttackData* pAttackData = spAttackData.m_pObject;
    if (pAttackData != nullptr)
    {
        pHitEffect = pAttackData->Data.pAttackSpell;
        SetFlag(kPowerAttack, ((pAttackData->Data.uiFlags >> 2) & 1) != 0);
        if (GetFlag(kPowerAttack))
            BGSEntryPoint_HandleEntryPoint(28, apAggressor, &Weapon, &targetInstance, &fHealthDamage);
    }

    HitData_AdjustAttackDamage(this);

    if (Weapon.pObject != nullptr)
    {
        // Q14: the damage fields are reached through a reference to this object here; with plain member access the
        // first product takes its operands in the other order.
        HitData& rHit = *this;
        const BGSAttackData* pData = rHit.spAttackData.m_pObject;
        if (pData != nullptr)
        {
            rHit.fHealthDamage *= pData->Data.fDamageMult;
            rHit.fPhysicalDamage *= pData->Data.fDamageMult;
        }
    }

    fHealthDamage += fCriticalHealthDamage;
    fPhysicalDamage += fCriticalPhysicalDamage;

    HitData_SetTargetedLimb(this, nullptr);
    HitData_ReduceDamage(this, false);
    HitData_MultLimbDamage(this);

    if (GetFlag(kPredictDamage))
    {
        const VATSCommand* pCommand = spVATSCommand.pPtr;
        if (pCommand != nullptr && pCommand->ucFireShots > 1)
        {
            const float fShots = (float)pCommand->ucFireShots;
            fHealthDamage = fShots * fHealthDamage;
            fPhysicalDamage = fShots * fPhysicalDamage;
            fTotalDamage = fShots * fTotalDamage;
            fTargetedLimbDamage = fShots * fTargetedLimbDamage;
            fResistedPhysicalDamage = fShots * fResistedPhysicalDamage;
            fResistedTypedDamage = fShots * fResistedTypedDamage;
        }
    }

    HitData_DetermineOutcome(this);
}
}   // namespace ns_HitData_InitializeHitData_BGSObjectInstanceT
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140fc0980  game/ai/combat/HitData.cpp:975
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_HitData_SetTargetedLimb {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class BGSBodyPart;
class BGSBodyPartData;
class NiAVObject;
class NiNode;
class AIProcess;
class VATSCommand;
class TBO_InstanceData;
class bhkNPCollisionObject;

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        kLimb_Invalid = -1,
        kLimb_Torso = 0
    };
}


class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknownVirtual250();
    virtual void unknownVirtual258();
    virtual void unknownVirtual260();
    virtual void unknownVirtual268();
    virtual void unknownVirtual270();
    virtual void unknownVirtual278();
    virtual void unknownVirtual280();
    virtual void unknownVirtual288();
    virtual void unknownVirtual290();
    virtual void unknownVirtual298();
    virtual void unknownVirtual2a0();
    virtual void unknownVirtual2a8();
    virtual void unknownVirtual2b0();
    virtual void unknownVirtual2b8();
    virtual void unknownVirtual2c0();
    virtual void unknownVirtual2c8();
    virtual void unknownVirtual2d0();
    virtual void unknownVirtual2d8();
    virtual void unknownVirtual2e0();
    virtual void unknownVirtual2e8();
    virtual void unknownVirtual2f0();
    virtual void unknownVirtual2f8();
    virtual void unknownVirtual300();
    virtual void unknownVirtual308();
    virtual void unknownVirtual310();
    virtual void unknownVirtual318();
    virtual void unknownVirtual320();
    virtual void unknownVirtual328();
    virtual void unknownVirtual330();
    virtual void unknownVirtual338();
    virtual void unknownVirtual340();
    virtual void unknownVirtual348();
    virtual void unknownVirtual350();
    virtual void unknownVirtual358();
    virtual void unknownVirtual360();
    virtual void unknownVirtual368();
    virtual void unknownVirtual370();
    virtual void unknownVirtual378();
    virtual void unknownVirtual380();
    virtual void unknownVirtual388();
    virtual void unknownVirtual390();
    virtual void unknownVirtual398();
    virtual void unknownVirtual3a0();
    virtual void unknownVirtual3a8();
    virtual void unknownVirtual3b0();
    virtual void unknownVirtual3b8();
    virtual void unknownVirtual3c0();
    virtual void unknownVirtual3c8();
    virtual void unknownVirtual3d0();
    virtual void unknownVirtual3d8();
    virtual void unknownVirtual3e0();
    virtual void unknownVirtual3e8();
    virtual void unknownVirtual3f0();
    virtual void unknownVirtual3f8();
    virtual void unknownVirtual400();
    virtual void unknownVirtual408();
    virtual void unknownVirtual410();
    virtual void unknownVirtual418();
    virtual void unknownVirtual420();
    virtual void unknownVirtual428();
    virtual void unknownVirtual430();
    virtual void unknownVirtual438();
    virtual void unknownVirtual440();
    virtual void unknownVirtual448();
    virtual void unknownVirtual450();
    virtual NiAVObject *Get3D() const;
    virtual NiAVObject *Get3D(bool abFirstPerson) const;

    uint64_t unk30;   // 0x30
    uint64_t unk38;   // 0x38
    uint64_t unk40;   // 0x40
    uint64_t unk48;   // 0x48
    uint64_t unk50;   // 0x50
    uint64_t unk58;   // 0x58
    uint64_t unk60;   // 0x60
    uint64_t pSinksA_pBuffer;   // 0x68
    uint64_t unk70;   // 0x70
    uint64_t unk78;   // 0x78
    uint64_t pPendingRegistersA_pBuffer;   // 0x80
    uint64_t unk88;   // 0x88
    uint64_t unk90;   // 0x90
    uint64_t pPendingUnregistersA_pBuffer;   // 0x98
    uint64_t unka0;   // 0xa0
    uint64_t unka8;   // 0xa8
    uint64_t unkb0;   // 0xb0
    uint64_t pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    uint64_t pLoadedData;   // 0xf0
    uint64_t pInventoryList;   // 0xf8
    uint64_t spExtraList_pPtr;   // 0x100
    uint64_t unk108;   // 0x108
    bool IsPlayer() const { return this == pPlayerRefr; }
private:
    static TESObjectREFR *pPlayerRefr;
};

class Actor : public TESObjectREFR
{
public:
    virtual void unknownVirtual468();
    virtual void unknownVirtual470();
    virtual void unknownVirtual478();
    virtual void unknownVirtual480();
    virtual void unknownVirtual488();
    virtual void unknownVirtual490();
    virtual void unknownVirtual498();
    virtual void unknownVirtual4a0();
    virtual void unknownVirtual4a8();
    virtual void unknownVirtual4b0();
    virtual void unknownVirtual4b8();
    virtual void unknownVirtual4c0();
    virtual void unknownVirtual4c8();
    virtual void unknownVirtual4d0();
    virtual void unknownVirtual4d8();
    virtual void unknownVirtual4e0();
    virtual void unknownVirtual4e8();
    virtual void unknownVirtual4f0();
    virtual void unknownVirtual4f8();
    virtual void unknownVirtual500();
    virtual void unknownVirtual508();
    virtual void unknownVirtual510();
    virtual void unknownVirtual518();
    virtual void unknownVirtual520();
    virtual void unknownVirtual528();
    virtual void unknownVirtual530();
    virtual void unknownVirtual538();
    virtual void unknownVirtual540();
    virtual void unknownVirtual548();
    virtual void unknownVirtual550();
    virtual void unknownVirtual558();
    virtual void unknownVirtual560();
    virtual void unknownVirtual568();
    virtual void unknownVirtual570();
    virtual void unknownVirtual578();
    virtual void unknownVirtual580();
    virtual void unknownVirtual588();
    virtual void unknownVirtual590();
    virtual void unknownVirtual598();
    virtual void unknownVirtual5a0();
    virtual void unknownVirtual5a8();
    virtual void unknownVirtual5b0();
    virtual void unknownVirtual5b8();
    virtual void unknownVirtual5c0();
    virtual void unknownVirtual5c8();
    virtual void unknownVirtual5d0();
    virtual void unknownVirtual5d8();
    virtual void unknownVirtual5e0();
    virtual void unknownVirtual5e8();
    virtual void unknownVirtual5f0();
    virtual void unknownVirtual5f8();
    virtual void unknownVirtual600();
    virtual void unknownVirtual608();
    virtual void unknownVirtual610();
    virtual void unknownVirtual618();
    virtual void unknownVirtual620();
    virtual void unknownVirtual628();
    virtual void unknownVirtual630();
    virtual void unknownVirtual638();
    virtual void unknownVirtual640();
    virtual void unknownVirtual648();
    virtual void unknownVirtual650();
    virtual void unknownVirtual658();
    virtual void unknownVirtual660();
    virtual void unknownVirtual668();
    virtual void unknownVirtual670();
    virtual void unknownVirtual678();
    virtual void unknownVirtual680();
    virtual void unknownVirtual688();
    virtual void unknownVirtual690();
    virtual void unknownVirtual698();
    virtual void unknownVirtual6a0();
    virtual void unknownVirtual6a8();
    virtual void unknownVirtual6b0();
    virtual void unknownVirtual6b8();
    virtual void unknownVirtual6c0();
    virtual void unknownVirtual6c8();
    virtual void unknownVirtual6d0();
    virtual void unknownVirtual6d8();
    virtual void unknownVirtual6e0();
    virtual void unknownVirtual6e8();
    virtual void unknownVirtual6f0();
    virtual void unknownVirtual6f8();
    virtual void unknownVirtual700();
    virtual void unknownVirtual708();
    virtual void unknownVirtual710();
    virtual void unknownVirtual718();
    virtual void unknownVirtual720();
    virtual void unknownVirtual728();
    virtual void unknownVirtual730();
    virtual void GetEyeVector(NiPoint3 &origin, NiPoint3 &direction, bool abThirdPerson) const;
    BGSBodyPartData *GetBodyPartData() const;
    float GetHeight() const;
    bool GetWeaponMovement(BGSEquipIndex equipIndex, NiPoint3 &movement);
    const NiPoint3 GetWeaponPosition(BGSEquipIndex equipIndex);
    BGSBodyPartDefs::LIMB_ENUM GetDamageLocation(NiNode *pNode);
    float DifficultyLevelAdjustHealthModifier(float fValue);
    uint64_t unk110;   // 0x110
    uint64_t pPostUpdateDispelList;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t pSinksA_pBuffer;   // 0x178
    uint64_t unk180;   // 0x180
    uint64_t unk188;   // 0x188
    uint64_t pPendingRegistersA_pBuffer;   // 0x190
    uint64_t unk198;   // 0x198
    uint64_t unk1a0;   // 0x1a0
    uint64_t unk1a8;   // 0x1a8
    uint64_t unk1b0;   // 0x1b0
    uint64_t unk1b8;   // 0x1b8
    uint64_t unk1c0;   // 0x1c0
    uint64_t unk1c8;   // 0x1c8
    uint64_t unk1d0;   // 0x1d0
    uint64_t unk1d8;   // 0x1d8
    uint64_t unk1e0;   // 0x1e0
    uint64_t unk1e8;   // 0x1e8
    uint64_t unk1f0;   // 0x1f0
    uint64_t unk1f8;   // 0x1f8
    uint64_t pPendingUnregistersA_pBuffer;   // 0x200
    uint64_t unk208;   // 0x208
    uint64_t unk210;   // 0x210
    uint64_t unk218;   // 0x218
    uint64_t unk220;   // 0x220
    uint64_t unk228;   // 0x228
    uint64_t unk230;   // 0x230
    uint64_t unk238;   // 0x238
    uint64_t unk240;   // 0x240
    uint64_t unk248;   // 0x248
    uint64_t unk250;   // 0x250
    uint64_t unk258;   // 0x258
    uint64_t unk260;   // 0x260
    uint64_t unk268;   // 0x268
    uint64_t unk270;   // 0x270
    uint64_t unk278;   // 0x278
    uint64_t unk280;   // 0x280
    uint64_t unk288;   // 0x288
    uint64_t unk290;   // 0x290
    uint64_t unk298;   // 0x298
    uint64_t unk2a0;   // 0x2a0
    uint64_t unk2a8;   // 0x2a8
    uint64_t unk2b0;   // 0x2b0
    uint64_t unk2b8;   // 0x2b8
    uint64_t unk2c0;   // 0x2c0
    uint64_t unk2c8;   // 0x2c8
    uint64_t unk2d0;   // 0x2d0
    uint64_t unk2d8;   // 0x2d8
    uint64_t unk2e0;   // 0x2e0
    uint64_t unk2e8;   // 0x2e8
    uint64_t pEditorLocForm;   // 0x2f0
    uint64_t pEditorLocation;   // 0x2f8
    AIProcess *pCurrentProcess;   // 0x300
    uint64_t pActorMover;   // 0x308
    uint64_t pSpeakingAnimArchType;   // 0x310
    uint64_t spMovementController_pPtr;   // 0x318
    uint64_t pInitialPackage;   // 0x320
    uint64_t pCombatController;   // 0x328
    uint64_t pVendorFaction;   // 0x330
    uint64_t AVStorage_BaseValuesA_pBuffer;   // 0x338
    uint64_t unk340;   // 0x340
    uint64_t unk348;   // 0x348
    uint64_t AVStorage_ModifiersA_pBuffer;   // 0x350
    uint64_t unk358;   // 0x358
    uint64_t unk360;   // 0x360
    uint64_t unk368;   // 0x368
    uint64_t pExclusiveBranch;   // 0x370
    uint64_t unk378;   // 0x378
    uint64_t unk380;   // 0x380
    uint64_t unk388;   // 0x388
    uint64_t unk390;   // 0x390
    uint64_t unk398;   // 0x398
    uint64_t unk3a0;   // 0x3a0
    uint64_t unk3a8;   // 0x3a8
    uint64_t unk3b0;   // 0x3b0
    uint64_t unk3b8;   // 0x3b8
    uint64_t unk3c0;   // 0x3c0
    uint64_t unk3c8;   // 0x3c8
    uint64_t unk3d0;   // 0x3d0
    uint64_t unk3d8;   // 0x3d8
    uint64_t unk3e0;   // 0x3e0
    uint64_t unk3e8;   // 0x3e8
    uint64_t unk3f0;   // 0x3f0
    uint64_t unk3f8;   // 0x3f8
    uint64_t unk400;   // 0x400
    uint64_t pCastPowerItems;   // 0x408
    uint64_t pSelectedPower;   // 0x410
    uint64_t pRace;   // 0x418
    uint64_t pPerks;   // 0x420
    uint64_t spBiped_pPtr;   // 0x428
    uint64_t unk430;   // 0x430
    uint64_t unk438;   // 0x438
    uint64_t unk440;   // 0x440
    uint64_t unk448;   // 0x448
    uint64_t unk450;   // 0x450
    uint64_t unk458;   // 0x458
    uint64_t unk460;   // 0x460
    uint64_t unk468;   // 0x468
    uint64_t unk470;   // 0x470
    uint64_t unk478;   // 0x478
    uint64_t unk480;   // 0x480
    uint64_t unk488;   // 0x488
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual NiNode *IsNode();
    virtual const NiNode *IsNode() const;
    uint64_t unk08;   // 0x8
    uint64_t m_kName_pData;   // 0x10
    uint64_t m_spControllers_m_pObject;   // 0x18
    uint64_t pExtra;   // 0x20
    NiNode *m_pkParent;   // 0x28
    NiTransform m_kLocal;   // 0x30
    NiTransform m_kWorld;   // 0x70
    struct NiBoundStandin
    {
        NiPoint3 m_center;
        float m_fRadius;
    };
    NiBoundStandin m_kWorldBound;   // 0xb0
    uint64_t unkc0;   // 0xc0
    uint64_t unkc8;   // 0xc8
    uint64_t unkd0;   // 0xd0
    uint64_t unkd8;   // 0xd8
    uint64_t unke0;   // 0xe0
    uint64_t unke8;   // 0xe8
    uint64_t unkf0;   // 0xf0
    uint64_t unkf8;   // 0xf8
    uint64_t m_spCollisionObject_m_pObject;   // 0x100
    uint64_t m_uFlags_Flags;   // 0x108
    uint64_t uiUserData;   // 0x110
    uint64_t unk118;   // 0x118
};

class NiNode : public NiAVObject
{
public:
    uint64_t unk120;   // 0x120
    uint64_t m_kChildren_m_pBase;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
};

class bhkNPCollisionObject : public NiRefObject
{
public:
    uint64_t m_pkSceneObject;   // 0x10
    uint64_t unk18;   // 0x18
    uint64_t spSystem_m_pObject;   // 0x20
    uint64_t unk28;   // 0x28
};

template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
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

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

class BGSBodyPart
{
public:
    struct PART_DATA
    {
        uint64_t NodeName_pData;   // 0x0
        uint64_t TargetName_pData;   // 0x8
        uint64_t HitReactionVariablePrefix_pData;   // 0x10
        uint64_t RuntimeHitReactionData_ChainStart_pData;   // 0x18
        uint64_t RuntimeHitReactionData_ChainEnd_pData;   // 0x20
        uint64_t RuntimeHitReactionData_VariableX_pData;   // 0x28
        uint64_t RuntimeHitReactionData_VariableY_pData;   // 0x30
        uint64_t RuntimeHitReactionData_VariableZ_pData;   // 0x38
        uint64_t PartName_StringData_pData;   // 0x40
        uint64_t GoreObjectName_pData;   // 0x48
        uint64_t unk50;   // 0x50
        uint64_t ExplosionSpecialDebris_cModel_pData;   // 0x58
        uint64_t ExplosionSpecialDebris_pTexturesA;   // 0x60
        uint64_t ExplosionSpecialDebris_pMaterialsA;   // 0x68
        uint64_t ExplosionSpecialDebris_pAddonsA;   // 0x70
        uint64_t unk78;   // 0x78
        uint64_t unk80;   // 0x80
        uint64_t unk88;   // 0x88
        uint32_t unk90;   // 0x90
        unsigned char cFlags;   // 0x94
        unsigned char cType;   // 0x95
        unsigned char cHealthPercent;   // 0x96
        unsigned char cToHitChance;   // 0x97
        uint64_t unk98;   // 0x98
        uint64_t unka0;   // 0xa0
    };
    uint64_t unk00;   // 0x0
    uint64_t unk08;   // 0x8
    uint64_t unk10;   // 0x10
    uint64_t unk18;   // 0x18
    uint64_t unk20;   // 0x20
    uint64_t unk28;   // 0x28
    uint64_t unk30;   // 0x30
    uint64_t unk38;   // 0x38
    uint64_t unk40;   // 0x40
    uint64_t unk48;   // 0x48
    uint64_t unk50;   // 0x50
    uint64_t unk58;   // 0x58
    uint64_t unk60;   // 0x60
    uint64_t unk68;   // 0x68
    uint64_t unk70;   // 0x70
    uint64_t unk78;   // 0x78
    PART_DATA Data;   // 0x80
    uint64_t pDismemberBlood;   // 0x128
    uint64_t pBloodImpactMaterial;   // 0x130
    uint64_t pOnCrippleBloodImpactMaterial;   // 0x138
    uint64_t pMeatCapTextureSet;   // 0x140
    uint64_t pMeatCollarTextureSet;   // 0x148
    BGSBodyPartDefs::LIMB_ENUM GetPartType() const { return static_cast<BGSBodyPartDefs::LIMB_ENUM>(Data.cType); }
};

class BGSBodyPartData
{
public:
    BGSBodyPart *GetBodyPart(BGSBodyPartDefs::LIMB_ENUM eLimb) const;
};

class AIProcess
{
public:
    NiNode *GetDamageNode(BGSBodyPartDefs::LIMB_ENUM eLimb) const;
};

class ActionPoints
{
public:
    enum Action
    {
        kAction_0 = 0,
        kAction_1 = 1,
        kAction_2 = 2
    };
};

bool ActionPoints_IsMeleeAttackAction(ActionPoints::Action eAction); // ActionPoints::IsMeleeAttackAction (src: PC_PDB_2019 0x140699530)

class VATSCommand
{
public:
    uint32_t uiRefCount;   // 0x0
    ActionPoints::Action eAction;   // 0x4
    uint32_t hTarget_iBits;   // 0x8
    BGSBodyPartDefs::LIMB_ENUM eLimb;   // 0xc
};

template<class T, template<class> class U>
class BSTSmartPointer
{
public:
    T *pPtr;   // 0x0
    T *get() const { return pPtr; }
    T *operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};
template<class T> struct BSTSmartPointerIntrusiveRefCount;

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm *pObject, TBO_InstanceData *pInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData *pData = pInstanceData; // Q14: the smart pointer's release, policy form on a local copy
        if (pData)
            ReleaseInstanceData(pData);
    }
    static void ReleaseInstanceData(TBO_InstanceData *apData)
    {
        if (apData->DecRef() == 0)
            delete apData;
    }
    TESForm *pObject;   // 0x0
    TBO_InstanceData *pInstanceData;   // 0x8
};


class DamageImpactData
{
public:
    NiPoint3 kLocation;   // 0x0
    uint32_t unk0c;   // 0xc
    NiPoint3 kNormal;   // 0x10
    uint32_t unk1c;   // 0x1c
    NiPoint3 kVelocity;   // 0x20
    uint32_t unk2c;   // 0x2c
    NiPointer<bhkNPCollisionObject> spColObj;   // 0x30
    // Q14: the collision object set through a small inline member
    void SetCollisionObject(bhkNPCollisionObject *apCollisionObject) { spColObj = apCollisionObject; }
    uint64_t unk38;   // 0x38
};

class Projectile : public TESObjectREFR
{
public:
    class ImpactData
    {
    public:
        NiPoint3 kLocation;   // 0x0
        uint32_t unk0c;   // 0xc
        uint64_t unk10;   // 0x10
        uint64_t unk18;   // 0x18
        uint64_t unk20;   // 0x20
        NiPointer<bhkNPCollisionObject> spColObj;   // 0x28
        uint64_t unk30;   // 0x30
        BGSBodyPartDefs::LIMB_ENUM eLimb;   // 0x38
        uint32_t unk3c;   // 0x3c
    };
    ImpactData *GetImpactData(TESObjectREFR *pTarget);
    static NiAVObject *PickSceneGraph(NiAVObject *pObject, const NiPoint3 &origin, const NiPoint3 &direction, float &fPickLength, bool abThirdPerson);
    uint64_t ImpactsA_pBuffer;   // 0x110
    uint64_t unk118;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t spCollisionObject_m_pObject;   // 0x170
    uint64_t spDroppedRefr_m_pObject;   // 0x178
    NiPoint3 MovementDirection;   // 0x180
    uint32_t Velocity_x;   // 0x18c
    uint64_t unk190;   // 0x190
    uint64_t spLight_m_pObject;   // 0x198
    uint64_t spActorCause_m_pObject;   // 0x1a0
    uint64_t unk1a8;   // 0x1a8
    uint64_t unk1b0;   // 0x1b0
    uint64_t unk1b8;   // 0x1b8
    uint64_t pExplosion;   // 0x1c0
    uint64_t pSpell;   // 0x1c8
    uint64_t unk1d0;   // 0x1d0
    uint64_t pAVEffect;   // 0x1d8
    uint64_t spProjectileDBFiles_m_pObject;   // 0x1e0
    uint64_t hMuzzleFlashDBHandle_pEntry;   // 0x1e8
    uint64_t spMuzzleFlashArt_m_pObject;   // 0x1f0
    uint64_t pParticles;   // 0x1f8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;   // 0x200
    uint32_t unk204;   // 0x204
    uint64_t spTargetLimbObj_m_pObject;   // 0x208
    uint64_t pClonePoolKey;   // 0x210
    uint64_t unk218;   // 0x218
    uint64_t unk220;   // 0x220
    uint64_t unk228;   // 0x228
    uint64_t unk230;   // 0x230
    uint64_t WeaponSource_pObject;   // 0x238
    uint64_t WeaponSource_spInstanceData_pPtr;   // 0x240
    uint64_t pAmmoSource;   // 0x248
    uint64_t unk250;   // 0x250
    uint64_t unk258;   // 0x258
    uint64_t uiFlags;   // 0x260
    uint64_t unk268;   // 0x268
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject *FindFirstCollisionObject(NiAVObject *pObject);
}

class hkSphere;

namespace TESHavokUtilities
{
    NiAVObject *GetClosestBipedAVObject(NiAVObject *pObject, const hkSphere &sphere, bool abUseRoot);
}

class hkSphere
{
public:
    hkVector4f m_pos;   // 0x0: centre in xyz, radius in w
};

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int uiMax);
}

template<class TTupleKey, class TTupleValue> struct BSTTuple;
class BGSTypedFormValuePair
{
public:
    union SharedVal
    {
        unsigned int uiValue;
    };
};

class CombatFormulas
{
public:
    static float CalcTargetedLimbDamage(Actor &target, const BGSBodyPart &part, float fDamage, BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> *pDamageTypes);
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        kEntryPoint_130 = 0x82
    };
    static bool HandleEntryPoint(ENTRY_POINT eEntryPoint, Actor *pAggressor, ...);
};

// src: PC_PDB_2019 BSWeightedRandom<BGSBodyPart*,26> (bscore/bsweightedrandom.h): fields and PickResult; the other methods are inlined in the game
template<class T, unsigned int N>
class BSWeightedRandom
{
public:
    BSWeightedRandom() : iTotalWeight(0), iNextElement(0) {}
    void AddResult(T aResult, unsigned int auiWeight) { if (iNextElement < N) { iTotalWeight += auiWeight; Weights[iNextElement] = auiWeight; Results[iNextElement] = aResult; ++iNextElement; } }
    T PickResult() const
    {
        unsigned int uiRandom = BSRandom::UnsignedInt(iTotalWeight);
        for (unsigned int i = 0; i < iNextElement; ++i)
        {
            if (uiRandom < Weights[i])
                return Results[i];
            uiRandom -= Weights[i];
        }
        return 0;
    }
private:
    T Results[N];   // 0x0
    unsigned int Weights[N];
    unsigned int iTotalWeight;
    unsigned int iNextElement;
};

extern float fBS2HkScaleSC_HitData;

typedef BSTArray<BSTTuple<TESForm *, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> DamageTypesArray;

class SpellItem;
class TESAmmo;
class HitData
{
private:
    enum Flag
    {
        kFlag_12 = 12,
        kFlag_13 = 13,
        kFlag_14 = 14,
        kFlag_15 = 15
    };
    bool IsFlagSet(Flag eFlag) const { return ((uiFlags >> eFlag) & 1) != 0; }
    void SetTargetedLimb(Projectile *apProjectile); // src: PC_PDB_2019 0x140fc0980
public:
    DamageImpactData ImpactData;   // 0x0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor;   // 0x40
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;   // 0x44
    uint32_t hSourceRef;   // 0x48
    uint32_t unk4c;   // 0x4c
    BGSAttackData* spAttackData;   // 0x50
    BGSObjectInstanceT<TESObjectWEAP> Weapon;   // 0x58
    SpellItem* pCriticalEffect;   // 0x68
    SpellItem* pHitEffect;   // 0x70
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;   // 0x78
    const TESAmmo* pAmmo;   // 0x80
    DamageTypesArray *pDamageTypesA;   // 0x88
    float fHealthDamage;   // 0x90
    float fTotalDamage;   // 0x94
    float fPhysicalDamage;   // 0x98
    float fTargetedLimbDamage;   // 0x9c
    float fPercentBlocked;   // 0xa0
    float fResistedPhysicalDamage;   // 0xa4
    float fResistedTypedDamage;   // 0xa8
    int eStagger;   // 0xac
    float fSneakAttackBonus;   // 0xb0
    float fBonusHealthDamageMult;   // 0xb4
    float fPushBack;   // 0xb8
    float fReflectedDamage;   // 0xbc
    float fCriticalDamageMult;   // 0xc0
    unsigned int uiFlags;   // 0xc4
    BGSEquipIndex EquipIndex;   // 0xc8
    unsigned int uiMaterial;   // 0xcc
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;   // 0xd0
    uint32_t unkd4;   // 0xd4
    uint64_t unkd8;   // 0xd8
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

// Q14: the form-type cast as a small helper with no null test of its own (keeps the conditional move and test)
inline Actor *AsActor(TESForm *apForm)
{
    return apForm->cFormType == 0x41 ? static_cast<Actor *>(apForm) : 0;
}

void HitData::SetTargetedLimb(Projectile *apProjectile) // src: PC_PDB_2019 0x140fc0980
{
    NiPointer<Actor> sptarget;
    ActorHandleManager::GetSmartPointer(ActorHandle(hTarget), sptarget);
    NiPointer<Actor> spaggressor;
    ActorHandleManager::GetSmartPointer(ActorHandle(hAggressor), spaggressor);
    if (sptarget && AsActor(sptarget) && !IsFlagSet(kFlag_14))
    {
        NiPoint3 khitDirection;
        BGSBodyPartData *pBodyPartData = sptarget->GetBodyPartData();
        BGSBodyPart *pPart = 0;
        Projectile::ImpactData *pImpactData = apProjectile ? apProjectile->GetImpactData(sptarget) : 0;
        bool bPick = !spVATSCommand && !apProjectile;
        bool bMelee = false;
        bool bPlayerAggressor = spaggressor && spaggressor->IsPlayer();
        if (spVATSCommand)
        {
            BGSBodyPartDefs::LIMB_ENUM eLimb = spVATSCommand->eLimb;
            if (eLimb != BGSBodyPartDefs::kLimb_Invalid && pBodyPartData)
            {
                if (IsFlagSet(kFlag_13) && ActionPoints_IsMeleeAttackAction(spVATSCommand->eAction))
                    eLimb = BGSBodyPartDefs::kLimb_Torso;
                pPart = pBodyPartData->GetBodyPart(eLimb);
                eDamageLimb = pPart ? pPart->GetPartType() : BGSBodyPartDefs::kLimb_Torso;
            }
            else if (ActionPoints_IsMeleeAttackAction(spVATSCommand->eAction) && !IsFlagSet(kFlag_12))
            {
                bPick = true;
            }
            else
            {
                eDamageLimb = BGSBodyPartDefs::kLimb_Torso;
            }
        }
        else if (apProjectile && pImpactData)
        {
            BGSBodyPartDefs::LIMB_ENUM eLimb = apProjectile->eTargetLimb;
            if (eLimb == BGSBodyPartDefs::kLimb_Invalid)
                eLimb = pImpactData->eLimb;
            eDamageLimb = eLimb;
            if (pBodyPartData)
                pPart = pBodyPartData->GetBodyPart(eLimb);
        }
        if (!bPick)
        {
            bMelee = spVATSCommand && ActionPoints_IsMeleeAttackAction(spVATSCommand->eAction);
            if (pImpactData)
            {
                ImpactData.kLocation = pImpactData->kLocation;
                ImpactData.SetCollisionObject(pImpactData->spColObj);
            }
            else if (AIProcess *pProcess = sptarget->pCurrentProcess)
            {
                NiNode *pNode = pProcess->GetDamageNode(eDamageLimb);
                if (pNode)
                {
                    ImpactData.kLocation = pNode->m_kWorld.m_Translate;
                    ImpactData.SetCollisionObject(bhkUtilFunctions::FindFirstCollisionObject(pNode));
                }
                else if (bMelee)
                {
                    NiPoint3 kLocation = sptarget->data.Location;
                    kLocation.z += sptarget->GetHeight() * 0.5f;
                    ImpactData.kLocation = kLocation;
                }
            }
            if (apProjectile)
            {
                khitDirection = apProjectile->MovementDirection;
                ImpactData.kVelocity = khitDirection;
            }
            else if (bMelee && spaggressor)
            {
                // Q14: NiPoint3A is 16-byte aligned in the engine, though the shared NiPoint3A.h omits align(16)
                __declspec(align(16)) NiPoint3A kDelta;
                kDelta = sptarget->data.Location - spaggressor->data.Location;
                khitDirection = kDelta;
            }
            khitDirection.Unitize();
            ImpactData.kNormal = khitDirection;
        }
        else if (!IsFlagSet(kFlag_13))
        {
            BSWeightedRandom<BGSBodyPart *, 26> bodyPartChooser;
            NiAVObject *pTarget3D = sptarget->Get3D(false);
            NiAVObject *pAggressor3D = spaggressor ? spaggressor->Get3D(false) : 0;
            if (pTarget3D && pAggressor3D)
            {
                NiPoint3 aggressorPos;
                aggressorPos.x = pAggressor3D->m_kWorldBound.m_center.x;
                aggressorPos.y = pAggressor3D->m_kWorldBound.m_center.y;
                aggressorPos.z = pAggressor3D->m_kWorldBound.m_center.z;
                bool bLocationSet = false;
                NiPoint3 targetPos;
                targetPos.x = pTarget3D->m_kWorldBound.m_center.x;
                targetPos.y = pTarget3D->m_kWorldBound.m_center.y;
                targetPos.z = pTarget3D->m_kWorldBound.m_center.z;
                NiAVObject *pPicked = 0;
                if (bPlayerAggressor)
                {
                    NiPoint3 origin;
                    NiPoint3 direction;
                    spaggressor->GetEyeVector(origin, direction, false);
                    float fpickLength = 512.0f;
                    pPicked = Projectile::PickSceneGraph(pTarget3D, origin, direction, fpickLength, false);
                    if (pPicked)
                    {
                        bLocationSet = true;
                        ImpactData.kLocation = origin + direction * fpickLength;
                    }
                }
                NiPoint3 tmp;
                if (!spaggressor->GetWeaponMovement(EquipIndex, tmp))
                    tmp = targetPos - aggressorPos;
                ImpactData.kNormal = tmp;
                if (!bLocationSet)
                {
                    NiPoint3 direction = aggressorPos - targetPos;
                    direction.Unitize();
                    ImpactData.kLocation = direction * 32.0f + targetPos;
                }
                if (!pPicked)
                {
                    NiPoint3 pos = spaggressor->GetWeaponPosition(EquipIndex);
                    hkVector4f hkPos; // Q14: the scaled position written component by component
                    hkPos(0) = pos.x * fBS2HkScaleSC_HitData;
                    hkPos(1) = pos.y * fBS2HkScaleSC_HitData;
                    hkPos(2) = pos.z * fBS2HkScaleSC_HitData;
                    hkPos(3) = 0.0f;
                    hkSphere hitSphere;
                    hitSphere.m_pos.setXYZ(hkPos);
                    hitSphere.m_pos(3) = 200.0f;
                    pPicked = TESHavokUtilities::GetClosestBipedAVObject(pTarget3D, hitSphere, false);
                }
                if (pPicked)
                {
                    NiNode *pNode = pPicked->IsNode();
                    BGSBodyPartDefs::LIMB_ENUM eHitLimb; // Q14: one call per branch for the node or its parent
                    if (pNode)
                        eHitLimb = sptarget->GetDamageLocation(pNode);
                    else
                        eHitLimb = sptarget->GetDamageLocation(pPicked->m_pkParent);
                    if (eHitLimb != BGSBodyPartDefs::kLimb_Invalid && pBodyPartData)
                    {
                        BGSBodyPart *pHitPart = pBodyPartData->GetBodyPart(eHitLimb);
                        // Q14: bMelee is always false in this branch; the original still tests it
                        if (pHitPart && !(spVATSCommand ? bMelee : false))
                            bodyPartChooser.AddResult(pHitPart, pHitPart->Data.cToHitChance);
                    }
                    pPart = bodyPartChooser.PickResult();
                    eDamageLimb = pPart ? pPart->GetPartType() : BGSBodyPartDefs::kLimb_Invalid;
                }
            }
        }
        if (pPart)
        {
            if (eDamageLimb == BGSBodyPartDefs::kLimb_Invalid)
                eDamageLimb = pPart->GetPartType();
            fTargetedLimbDamage = CombatFormulas::CalcTargetedLimbDamage(*sptarget, *pPart, fPhysicalDamage, pDamageTypesA);
            if (sptarget->IsPlayer() || bPlayerAggressor)
                fTargetedLimbDamage = sptarget->DifficultyLevelAdjustHealthModifier(fTargetedLimbDamage);
            if (IsFlagSet(kFlag_15))
            {
                BGSObjectInstance targetInstance(sptarget, 0);
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kEntryPoint_130, spaggressor, &Weapon, &targetInstance, &fTargetedLimbDamage);
            }
        }
    }
}
}   // namespace ns_HitData_SetTargetedLimb
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
