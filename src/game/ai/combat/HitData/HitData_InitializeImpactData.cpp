#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/BGSEquipIndex.h"
#include "types/BGSAttackData.h"
#include "types/BSAnimationGraphEvent.h"

// src: PC_PDB_2019 class NiPoint3A (gamebryo/corelibs/nimain/nipoint3.h:191, 16 bytes). The aligned point: the game
// subtracts a NiPoint3A temporary through an aligned subps memory operand, so the class is 16-byte aligned. The
// members are the kit's opt-in bodies (kept copies named at each line).
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }                                    // kept copy 0x14000a1b0
    NiPoint3A(const __m128& kV) { *this = kV; }                             // kept copy 0x14000a190
    const NiPoint3A& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }     // kept copy 0x1400dfcb0
    const NiPoint3A& operator=(const NiPoint3A& pt) { *this = pt; return *this; }   // kept copy 0x1401863e0
    const NiPoint3A& operator=(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; return *this; }   // kept copy 0x1401863d0
    operator __m128() const { return *reinterpret_cast<const __m128*>(this); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }        // kept copy 0x140010ea0

    unsigned char pad_000c[0x4];
};

class TESBoundObject;

// src: PC_PDB_2019 struct OBJ_REFR (shared/tesforms/world/tesobjectrefr.h:288, 0x30 bytes)
struct __declspec(align(16)) OBJ_REFR
{
    NiPoint3A Angle;   // 0x0
    NiPoint3A Location;   // 0x10
    TESBoundObject* pObjectReference;   // 0x20
};

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
class ExtraDataList;
struct LOADED_REF_DATA;
class TESObjectCELL;
namespace BGSInventoryListEvent {
    struct Event;
}
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 class TESObjectREFR (shared/tesforms/world/tesobjectrefr.h:367, 0x110 bytes)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
    unsigned char pad_010c[0x4];
};
#include "Setting.h"
#include "BSPointerHandle.h"
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>

class NiNode;
class SpellItem;
class VATSCommand;
class TESAmmo;
class TESObjectWEAP;
namespace BGSTypedFormValuePair { union SharedVal; }
template<class T0, class T1> struct BSTTuple;

// src: PC_PDB_2019 0x140d9cab0 (return type)
namespace BGSBodyPartDefs { enum LIMB_ENUM : int; }

// src: PC_PDB_2019 0x140d89690, 0x140d9c8e0, 0x140d9cab0
class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
    NiNode* GetClosestBone(NiPoint3&, const NiPoint3&);
    BGSBodyPartDefs::LIMB_ENUM GetDamageLocation(NiNode*);
};

// src: PC_PDB_2019 0x140eb6050 (primary base)
class PlayerCharacter : public Actor {};

// Primary base chain retained for NiRefObject's reference counting.
class NiCollisionObject : public NiObject {};
class bhkNPCollisionObjectBase : public NiCollisionObject {};
class bhkNPCollisionObject : public bhkNPCollisionObjectBase {};

// src: PC_PDB_2019 0x1402bd210 (assignment)
template<class T0>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arRhs)
    {
        T0* pNewObject = arRhs.m_pObject;  // Q14: the kept copy loads the incoming pointer first.
        T0* pOldObject = m_pObject;
        if (pOldObject != pNewObject)
        {
            if (pNewObject)
                pNewObject->IncRefCount();
            m_pObject = pNewObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    operator T0*() const { return m_pObject; }

protected:
    T0* m_pObject;
};

// src: PC_PDB_2019 0x140169b10 (base) and 0x140324160 (destructor)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 0x140305270 (policy and method name)
template<class T0>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T0* apPtr)
    {
        if (apPtr && !_InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)))
            delete apPtr;
    }
};

template<class T0, template<class> class T1>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { T1<T0>::Release(pPtr); }

    T0* pPtr;
};

// src: PC_PDB_2019 0x1402f7d70 (layout), 0x1402f7b50 (constructor)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};


// src: PC_PDB_2019 0x140560d00
class BGSEntryPoint
{
public:
    enum ENTRY_POINT : int;
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...);
};

// src: PC_PDB_2019 0x14063c070, 0x14063c0b0, 0x14063c0e0, 0x14063c220, 0x14063c360, 0x14063c390
namespace TESHavokUtilities
{
    void ClearTelekinesisObject(bhkNPCollisionObject*);
    const bool IsTelekinesisObject(bhkNPCollisionObject*);
    const float GetTelekinesisValue(bhkNPCollisionObject*);
    void PopTemporaryMass(bhkNPCollisionObject*);
    const bool IsNonSelfDamagingThrownObject(bhkNPCollisionObject*);
    const unsigned int GetNonSelfDamagingThrownObjectSource(bhkNPCollisionObject*);
}


enum STAGGER_MAGNITUDE : int;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;  // the null handle (BSUntypedPointerHandle<21,5>::hNull)
extern ActorHandle hPlayer_2;
extern SettingT<GameSettingCollection> fMagicTelekinesisDamageBase;
extern NiPointer<PlayerCharacter> pPlayer;

// src: PC_PDB_2019 0x140fbf0e0 (DamageImpactData and HitData layouts)
struct __declspec(align(16)) DamageImpactData
{
    NiPoint3A kLocation;
    NiPoint3A kNormal;
    NiPoint3A kVelocity;
    NiPointer<bhkNPCollisionObject> spColObj;
};

class HitData
{
public:
    void InitializeImpactData(TESObjectREFR*, Actor*, float, DamageImpactData*);

    DamageImpactData ImpactData;
    ActorHandle hAggressor;
    ActorHandle hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSourceRef;
    NiPointer<BGSAttackData> spAttackData;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    SpellItem* pCriticalEffect;
    SpellItem* pHitEffect;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;
    const TESAmmo* pAmmo;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pDamageTypesA;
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
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;

private:
    void ReduceDamage(bool);
    void DetermineOutcome();
};

// src: PC_PDB_2019 0x140fbf0e0
void HitData::InitializeImpactData(TESObjectREFR*, Actor* apTarget, float afDamage, DamageImpactData* apImpactData)
{
    hAggressor = BSUntypedPointerHandle_21_5_hNull;
    if (apTarget)
        hTarget = apTarget->GetActorHandle();
    fHealthDamage = afDamage;

    if (TESHavokUtilities::IsTelekinesisObject(apImpactData->spColObj))
    {
        hAggressor = hPlayer_2;
        fHealthDamage += fMagicTelekinesisDamageBase.Float();
        fHealthDamage *= TESHavokUtilities::GetTelekinesisValue(apImpactData->spColObj);

        BGSObjectInstance targetInstance(apTarget, 0);
        BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x19), pPlayer,
                                       &targetInstance, &fHealthDamage);
        TESHavokUtilities::PopTemporaryMass(apImpactData->spColObj);
        TESHavokUtilities::ClearTelekinesisObject(apImpactData->spColObj);
    }

    if (TESHavokUtilities::IsNonSelfDamagingThrownObject(apImpactData->spColObj) && apTarget &&
        apTarget->GetFormID() == TESHavokUtilities::GetNonSelfDamagingThrownObjectSource(apImpactData->spColObj))
        fHealthDamage = 0.0f;

    fTotalDamage = fHealthDamage;
    ImpactData.spColObj = apImpactData->spColObj;
    ImpactData.kNormal = static_cast<const NiPoint3&>(apImpactData->kNormal);  // Q14: the base assignment copies only the three coordinates.
    ImpactData.kVelocity = static_cast<const NiPoint3&>(apImpactData->kVelocity);  // Q14: the base assignment copies only the three coordinates.

    if (apTarget)
    {
        const NiPoint3& kTargetPos = apTarget->data.Location;
        // Q14: kTarget is not in the PDB local list (probably a local of an inlined helper); default construction then
        // assignment gives it its own stack slot as in the game (constructing it from kTargetPos shares the slot of
        // targetInstance and shrinks the frame by 0x10).
        NiPoint3A kTarget;
        kTarget = kTargetPos;
        const NiPoint3A kDelta(_mm_mul_ps(apImpactData->kLocation - kTarget, _mm_set1_ps(0.25f)));
        ImpactData.kLocation = NiPoint3(kTargetPos.x + kDelta.x, kTargetPos.y + kDelta.y, apImpactData->kLocation.z);

        NiPoint3 loc = apImpactData->kLocation;
        NiNode* pClosestBone = apTarget->GetClosestBone(loc, apImpactData->kNormal);
        if (pClosestBone)
        {
            ImpactData.kLocation = loc;
            eDamageLimb = apTarget->GetDamageLocation(pClosestBone);
        }
    }

    ReduceDamage(true);
    DetermineOutcome();
}
