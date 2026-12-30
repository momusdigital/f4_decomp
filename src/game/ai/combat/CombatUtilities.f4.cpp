// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSTSingletonImplicit.h"
#include "NiAVObject.h"
#include "hkcdRay.h"
#include "hknpCollisionTypes.h"
#include "TESFileContainer.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "BSHandleRefObject.h"
#include "IMovementInterface.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSPathingSolution.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "types/CombatFormulas.h"
#include "types/BGSEquipSlot.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmesh.h"
#include "types/EquippedItemData.h"

// @f4 0x1410aeac0  game/ai/combat/CombatUtilities.cpp:309
namespace ns_CombatUtilities_GetWeaponReach {
// src: PC_PDB_2019 0x1410aeac0

class TESForm {
public:
    __declspec(nothrow) virtual ~TESForm();
    volatile long refCount;
};

class TESObjectWEAP : public TESForm {
public:
    char unusedData[0xbc];
    float reach;
};

class TBO_InstanceData {
public:
    char unusedData[0x264];
    float reach;
};

class BGSObjectInstance {
public:
    TBO_InstanceData* instanceData;
    TESForm* form;

    BGSObjectInstance(const BGSObjectInstance& other);
    __declspec(nothrow) ~BGSObjectInstance()
    {
        TESForm* pForm = form;
        if (pForm && _InterlockedDecrement(&pForm->refCount) == 0) {
            delete pForm;
        }
    }
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

class TESObjectREFR {
public:
    float GetScale() const;
};

class Actor : public TESObjectREFR {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
};


class CombatUtilities {
public:
    static float GetWeaponReach(Actor* apAttacker, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

float CombatUtilities::GetWeaponReach(Actor* apAttacker, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    BGSObjectInstance weapon = arWeapon.instanceData ? arWeapon : apAttacker->GetUnarmedWeapon();

    float baseReach = weapon.form ? static_cast<TESObjectWEAP*>(weapon.form)->reach
                                  : weapon.instanceData->reach;
    return CombatFormulas::CalcWeaponReach(baseReach) * apAttacker->GetScale();
}
}   // namespace ns_CombatUtilities_GetWeaponReach

// @f4 0x1410af8c0  game/ai/combat/CombatUtilities.cpp:907
namespace ns_CombatUtilities_CalculateProjectileSpeed {
class TESForm {
public:
  char formHeader[0x1a];
  unsigned char formType;
};
class TESObjectWEAP : public TESForm {
public:
  char weapPad[0x260 - 0x1b];
  float fSpeed;
  char weapPad2[0x2cf - 0x264];
  unsigned char eWeaponType;
};

struct RefCounted {
  virtual ~RefCounted() throw();
  mutable long refs;
};
class TBO_InstanceData : public RefCounted {
public:
  char instPad[0xc8 - 0x10];
  float fSpeed;
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  BGSObjectInstance(const BGSObjectInstance &arOther) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = pInstanceData;
    if (data && !_InterlockedDecrement(&data->refs))
      delete data;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &arOther) throw() : BGSObjectInstance(arOther) {}
  BGSObjectInstanceT(TESForm *apObject, TBO_InstanceData *apInstanceData) throw() : BGSObjectInstance(apObject, apInstanceData) {}
};

class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
};
class Actor {
public:
  char actorPad[0x58];
  ActorValueOwner actorValueOwner;
};
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
  char avPad[0x290];
  ActorValueInfo *pProjectileSpeedValue;
};
class BGSProjectile {
public:
  char projPad[0xc0];
  unsigned int uiFlags;
  char projPad2[4];
  float fSpeed;
};
class CombatFormulas {
public:
  static float GetArrowWeaponSpeedMult(float afWeaponSpeed) throw();
};
extern const float real_3f800000;
extern const float real_7f7fffff;

class CombatUtilities {
public:
  static float CalculateProjectileSpeed(Actor *apActor, BGSProjectile *apProjectile, const BGSObjectInstance &arItem);
};

// src: PC_PDB_2019 0x1410af8c0
float CombatUtilities::CalculateProjectileSpeed(Actor *apActor, BGSProjectile *apProjectile, const BGSObjectInstance &arItem) {
  float fSpeed = apProjectile->fSpeed;
  BGSObjectInstanceT<TESObjectWEAP> weapon(arItem.pObject && arItem.pObject->formType == 0x2b ? BGSObjectInstanceT<TESObjectWEAP>(arItem) : BGSObjectInstanceT<TESObjectWEAP>(0, 0));
  if (weapon.pObject && static_cast<TESObjectWEAP *>(weapon.pObject)->eWeaponType == 7) {
    ActorValueInfo *pInfo = ActorValue::QInstance().pProjectileSpeedValue;
    float fSkill = apActor->actorValueOwner.GetActorValue(*pInfo);
    if (!(fSkill > 0.0f))
      fSkill = real_3f800000;
    float fWeaponSpeed = weapon.pInstanceData ? weapon.pInstanceData->fSpeed : static_cast<TESObjectWEAP *>(weapon.pObject)->fSpeed;
    fSpeed *= CombatFormulas::GetArrowWeaponSpeedMult(fWeaponSpeed * fSkill);
  }
  if ((apProjectile->uiFlags & 0x7f0000) == 0x40000 || (apProjectile->uiFlags & 0x7f0000) == 0x80000)
    fSpeed = real_7f7fffff;
  return fSpeed;
}
}   // namespace ns_CombatUtilities_CalculateProjectileSpeed

// @f4 0x1410b1af0  game/ai/combat/CombatUtilities.cpp:806
namespace ns_CombatUtilities_CalculateExactLOS {
class TESFile;

class CFilter
{
public:
    CFilter() : uiFilter(0) {}

    unsigned int uiFilter;
};

class hknpWorld : public hkReferencedObject
{
};

class hknpBSWorld : public hknpWorld
{
};




class hknpCollisionFilter;
struct hknpRayCastQuery
{
    hknpRayCastQuery()
    {
        materialId = hknpMaterialId(hknpMaterialId::InvalidValue);
        uiFilterInfo = 0;
        uiUnknown10 = 0;
        pUnknown00 = 0;
        ucUnknown18 = 0;
        uiUnknown50 = 0;
    }

    hknpCollisionFilter* pUnknown00;            // meaning unknown
    hknpMaterialId materialId;       // name is a guess from the invalid value
    hkUint32 uiFilterInfo;       // set from the CFilter argument
    hkUint64 uiUnknown10;        // meaning unknown
    hkUint8 ucUnknown18;         // meaning unknown
    hkcdRay m_ray;
    hkUint32 uiUnknown50;        // meaning unknown
};

struct hknpCollisionQueryType
{
    enum Enum { Unknown0 = 0 };  // meaning unknown
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        void reset()  // name is a guess
        {
            bodyId = hknpBodyId(hknpBodyId::InvalidValue);
            uiUnknown08 = 0xffffffff;
            materialId = hknpMaterialId(hknpMaterialId::InvalidValue);
            uiUnknown0C = 0;
            uiUnknown10 = 0;
        }

        hknpBodyId bodyId;       // field name inferred
        hknpMaterialId materialId;   // name is a guess
        hkUint32 uiUnknown08;    // meaning unknown
        hkUint32 uiUnknown0C;    // meaning unknown
        hkUint64 uiUnknown10;    // meaning unknown
    };

    hknpCollisionResult() { clear(); }

    void clear()
    {
        m_queryType = hknpCollisionQueryType::Unknown0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

struct hknpRayCastQueryResult : public hknpCollisionResult
{
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hkUint32 uiHints;  // name inferred
    hkSimdReal earlyOutHitFraction;  // name inferred
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpCollisionResult hit;  // name inferred
    bool hasHitFlag;  // name inferred
};

class SpecificItemCollector : public hknpClosestHitCollector
{
public:
    SpecificItemCollector(CFilter&);

    CFilter filter;  // name inferred
    hkUint32 uiUnknown94;  // meaning unknown
};

class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        COLLECTOR_CLOSEST = 1, COLLECTOR_UNKNOWN3 = 3  // meaning unknown
    };

    bhkPickData() : CustomCollideLayers(0), pnpCollector(0), eCollectorType(COLLECTOR_UNKNOWN3),
        IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {}

    void SetStartEnd(const NiPoint3&, const NiPoint3&);

    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};



class TESObjectREFR : public TESForm
{
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject*);
};

class Actor : public TESObjectREFR
{
public:
    CFilter GetCollisionFilter() const;
};

class TES
{
public:
    NiAVObject* Pick(bhkPickData&);
};

// The TES singleton pointer (a data global with no name in the shared map).
extern TES* tes_2;

class CombatUtilities
{
public:
    static bool CalculateExactLOS(Actor*, TESObjectREFR*, const NiPoint3&, const NiPoint3&, int);
};

// src: PC_PDB_2019 0x1410b1af0
bool CombatUtilities::CalculateExactLOS(Actor* apAttacker, TESObjectREFR* apTarget,
    const NiPoint3& arAttackerLOSLocation, const NiPoint3& arTargetLOSLocation, int aiCollisionLayer)
{
    bool clear = false;  // Q14: holds the outcome across the pick, kept for the bytes (the PDB lists no such local)
    if (aiCollisionLayer == -1)
        aiCollisionLayer = 41;
    Actor* targetActor = apTarget ? (apTarget->cFormType == 65 ? static_cast<Actor*>(apTarget) : 0) : 0;  // Q14: the target as an actor, kept for the bytes
    CFilter icolFilter = apAttacker ? apAttacker->GetCollisionFilter() :
        (targetActor ? targetActor->GetCollisionFilter() : CFilter());
    SpecificItemCollector collector(icolFilter);
    bhkPickData pickData;
    pickData.pnpCollector = &collector;
    pickData.eCollectorType = bhkPickData::COLLECTOR_CLOSEST;
    icolFilter.uiFilter = (icolFilter.uiFilter & ~127u) | (aiCollisionLayer & 127);
    pickData.npCastQuery.uiFilterInfo = icolFilter.uiFilter;
    pickData.SetStartEnd(arAttackerLOSLocation, arTargetLOSLocation);
    NiAVObject* hit = tes_2->Pick(pickData);
    if (!hit) {
        clear = true;
    } else {
        TESObjectREFR* reference = TESObjectREFR::FindReferenceFor3D(hit);
        if (apTarget && reference == apTarget)
            clear = true;
    }
    return clear;
}


}   // namespace ns_CombatUtilities_CalculateExactLOS

// @f4 0x1410b1da0  game/ai/combat/CombatUtilities.cpp:1328
namespace ns_CombatUtilities_IsActorUsingUnarmed {

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefManager::Release(pObject); }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};



class BGSEquipType : public BaseFormComponent
{
public:
    // slot 7 (the name of the static GetEquipSlot that takes a BGSObjectInstance)
    virtual BGSEquipSlot* GetEquipSlot(const TBO_InstanceData* apInstanceData) const;
};

class TESObjectWEAP : public TESForm
{
public:
    // The BGSEquipType component (+0xf0).
    BGSEquipType* QEquipType() { return reinterpret_cast<BGSEquipType*>(reinterpret_cast<char*>(this) + 0xf0); }
};

class AIProcess
{
public:
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot* apSlot) const;
};

class Actor
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
};

class CombatUtilities
{
public:
    static bool IsActorUsingUnarmed(Actor* apActor);
};

// src: PC_PDB_2019 0x1410b1da0
bool CombatUtilities::IsActorUsingUnarmed(Actor* apActor)
{
    BGSObjectInstanceT<TESObjectWEAP> kUnarmed = apActor->GetUnarmedWeapon();
    BGSEquipSlot* pSlot = static_cast<TESObjectWEAP*>(kUnarmed.pObject)->QEquipType()->GetEquipSlot(kUnarmed.spInstanceData.pObject);
    return pSlot && apActor->QCurrentProcess() && apActor->QCurrentProcess()->GetEquippedItem(pSlot).pObject == 0;
}
}   // namespace ns_CombatUtilities_IsActorUsingUnarmed

// @f4 0x1410b3290  game/ai/combat/CombatUtilities.cpp:2038
namespace ns_CombatUtilities_CheckNavmeshLocation_2 {
// src: PC_PDB_2019 0x1410b3290
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& arLocation);
    ~BSPathingLocation();

    char data[48];  // src: reasoned (size only)
};

// src: PC_PDB_2019 0x1410b3290
class CombatUtilities {
public:
    static bool CheckNavmeshLocation(BSPathingLocation& arLocation, float afRadius, unsigned char aucTraversalFlags);
    static bool CheckNavmeshLocation(const BSPathingLocation& arLocation, float afRadius, unsigned char aucTraversalFlags);
};

bool CombatUtilities::CheckNavmeshLocation(const BSPathingLocation& arLocation, float afRadius,
                                           unsigned char aucTraversalFlags)
{
    BSPathingLocation location(arLocation);
    return CheckNavmeshLocation(location, afRadius, aucTraversalFlags);
}
}   // namespace ns_CombatUtilities_CheckNavmeshLocation_2

// @f4 0x1410b4720  game/ai/combat/CombatUtilities.cpp:2234
namespace ns_CombatUtilities_CheckNavmeshLineOfSight {

class BSPathingLocation
{
public:
    BSPathingLocation();
    BSPathingLocation(const NiPoint3& aLocation, const BSNavmeshInfo* apNavMesh, unsigned short ausTriangle);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    bool HasNavMeshData() const;
    bool ResolveNavMeshInfo();

    char data[48];
};

struct BSFastNavmeshEdgeLocation
{
    BSNavmesh* pNavmesh;             // 0x00
    unsigned short usTriangle;  // 0x08
    char pad0a[0x0e];
    NiPoint3 Location;          // 0x18
};

namespace CombatNavmeshUtilities
{
struct CheckNavmeshLineOfSightFilter {};

template <class Filter>
bool CheckNavmeshLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSFastNavmeshEdgeLocation& arIntersection, const Filter& arFilter);
}

const BSNavmeshInfo* BSNavmesh_QNavmeshInfo(void* navmesh);

class CombatUtilities
{
public:
    static bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation);
};

// src: PC_PDB_2019 0x1410b4720
bool CombatUtilities::CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation)
{
    BSPathingLocation location;
    bool result = false;
    if (arStartLocation.ResolveNavMeshInfo() && arStartLocation.HasNavMeshData())
    {
        BSFastNavmeshEdgeLocation intersection;
        CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter filter;
        result = CombatNavmeshUtilities::CheckNavmeshLineOfSight(arStartLocation, arEndLocation, intersection, filter);
        location = BSPathingLocation(intersection.Location, BSNavmesh_QNavmeshInfo(intersection.pNavmesh), intersection.usTriangle);
    }
    else
    {
        location = arStartLocation;
    }
    return result;
}
}   // namespace ns_CombatUtilities_CheckNavmeshLineOfSight

// @f4 0x1410b7f70  game/ai/combat/CombatUtilities.cpp:3074
namespace ns_CombatUtilities_CalculateItemDPS {
class TESForm {
public:
  enum ENUM_FORM_ID { kFormMax = 0x7fffffff };
  char header[0x1a];
  unsigned char cFormType;
  ENUM_FORM_ID GetFormType() const {
    return static_cast<ENUM_FORM_ID>(cFormType);
  }
};
class TESAmmo : public TESForm {};
class Actor : public TESForm {};
class TESObjectREFR;

class BSIntrusiveRefCounted {
public:
  volatile long uiRefCount;
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pointer;
  ~BSTSmartPointer() {
    T *p = pointer;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      delete p;
  }
  operator T *() const { return pointer; }
};

class TESObjectWEAP : public TESForm {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char pad10[0x58];
    TESAmmo *pAmmo;
  };
  char pad1b[0xd0 - 0x1b];
  class MagicItem *pFormEnchanting;
  char padd8[0x198 - 0xd8];
  InstanceData weaponData;
  char pad208[0x2cf - 0x208];
  unsigned char eType;
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>
      spInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(T *apObject, TBO_InstanceData *apInstanceData)
      : BGSObjectInstance(apObject, apInstanceData) {}
  T *GetObject() const { return static_cast<T *>(pObject); }
};

extern float CombatFormulas_CalcWeaponDamagePerSecond(TESForm *apActorForm, TESForm *apTargetForm,
                           const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                           const TESAmmo *apAmmo);

struct MagicItemMethods {
  const void *m000[105];
  int (*GetCastingType)(const void *);
  const void *m106[14];
  float (*GetChargeTime)(const void *);
};
class MagicItem : public TESForm {
public:
  int GetCastingType() const {
    return (*reinterpret_cast<const MagicItemMethods *const *>(this))
        ->GetCastingType(this);
  }
  float GetChargeTime() const {
    return (*reinterpret_cast<const MagicItemMethods *const *>(this))
        ->GetChargeTime(this);
  }
};

class TESShout : public TESForm {
public:
  struct Variation {
    void *pWord;
    MagicItem *pSpell;
    float fRecoveryTime;
  };
  char pad1b[0x68 - 0x1b];
  Variation Variations[3];
};
extern int TESShout_GetHighestVariation(const TESShout *self);

struct EffectItem;
class MagicItemTraversalFunctor {
public:
  virtual ~MagicItemTraversalFunctor() {}
  virtual int operator()(EffectItem *) = 0;
  union Result {
    float damage;
    void *object;
  } result;
  MagicItemTraversalFunctor() : result() {}
};
class HealthDamageFunctor : public MagicItemTraversalFunctor {
public:
  virtual int operator()(EffectItem *);
  TESObjectREFR *pCaster;
  TESObjectREFR *pTarget;
  HealthDamageFunctor(TESObjectREFR *caster = 0, TESObjectREFR *target = 0)
      : pCaster(caster), pTarget(target) {}
};
extern void MagicItem_Traverse(const MagicItem *self,
                          MagicItemTraversalFunctor &arFunctor);

class CombatUtilities {
public:
  static float CalculateItemDPS(Actor *apAttacker,
                                const BGSObjectInstance &arItem,
                                TESForm *apSecondaryItem, Actor *apTarget);
};

// src: PC_PDB_2019 0x1410b7f70
float CombatUtilities::CalculateItemDPS(Actor *apAttacker,
                                        const BGSObjectInstance &arItem,
                                        TESForm *apSecondaryItem,
                                        Actor *apTarget) {
  float fDPS = 0.0f;
  TESForm *pItem = arItem.pObject;
  if (!pItem)
    return CombatFormulas_CalcWeaponDamagePerSecond(apAttacker, apTarget,
                         BGSObjectInstanceT<TESObjectWEAP>(0, 0), 0);
  MagicItem *pMagicItem = 0;
  switch (pItem->GetFormType()) {
  case 0x18:
  case 0x19:
  case 0x1a:
    pMagicItem = static_cast<MagicItem *>(pItem);
    break;
  case 0x2b: {
    BGSObjectInstanceT<TESObjectWEAP> weapon(
        static_cast<TESObjectWEAP *>(pItem), arItem.spInstanceData);
    TESObjectWEAP *pWeapon = weapon.GetObject();
    if (!apSecondaryItem && (pWeapon->eType == 7 || pWeapon->eType == 9))
      apSecondaryItem =
          weapon.spInstanceData
              ? static_cast<TESObjectWEAP::InstanceData *>(
                    weapon.spInstanceData.pointer)
                    ->pAmmo
              : pWeapon->weaponData.pAmmo;
    if (pWeapon->eType == 8) {
      pMagicItem = pWeapon->pFormEnchanting;
    } else {
      TESAmmo *pAmmo =
          apSecondaryItem && apSecondaryItem->cFormType == 0x2c
              ? static_cast<TESAmmo *>(apSecondaryItem)
              : 0;
      fDPS = CombatFormulas_CalcWeaponDamagePerSecond(apAttacker, apTarget, weapon, pAmmo);
    }
    break;
  }
  case 0x7b: {
    TESShout *pShout = static_cast<TESShout *>(pItem);
    pMagicItem = pShout->Variations[TESShout_GetHighestVariation(pShout)].pSpell;
    break;
  }
  }
  if (pMagicItem) {
    HealthDamageFunctor functor(reinterpret_cast<TESObjectREFR *>(apAttacker));
    MagicItem_Traverse(pMagicItem, functor);
    if (functor.result.damage > 0.0f) {
      fDPS = functor.result.damage;
      if (pMagicItem->GetCastingType() == 1)
        fDPS /= pMagicItem->GetChargeTime() + 1.0f;
    }
  }
  return fDPS;
}
}   // namespace ns_CombatUtilities_CalculateItemDPS

// @f4 0x1410b8e40  game/ai/combat/CombatUtilities.cpp:694
#pragma push_macro("g_vectorfConstants")
namespace ns_CalculateLOSInternal {
#define g_vectorfConstants g_vectorfConstants_2

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
class hknpBodyId {
public:
  unsigned m_serialAndIndex;
  hknpBodyId() : m_serialAndIndex(0x7fffffffu) {}
};
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant>
    hknpMaterialId;
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0),
        m_userData(0) {}
};
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<unsigned __int64> m_shapeUserData;
    void reset() {
      m_bodyId = hknpBodyId();
      m_shapeKey = ~0u;
      m_shapeMaterialId = hknpMaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_hitResult = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
  }
};

struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery() : m_flags(0) {}
};
class bhkWorld;
class hknpBSWorld : public hkReferencedObject {};
extern const void *hknpClosestHitCollector_vftable[], *hkBaseObject_vftable[];
struct hknpCollisionQueryCollector {
  const void **vftable;
  int m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  hknpCollisionQueryCollector(const void **table)
      : vftable(table), m_hints(0),
        m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
};
struct hknpClosestHitCollector : hknpCollisionQueryCollector {
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
  hknpClosestHitCollector()
      : hknpCollisionQueryCollector(hknpClosestHitCollector_vftable), m_hasHit(false) {}
  ~hknpClosestHitCollector() { vftable = hkBaseObject_vftable; }
};
class bhkPickData {
public:
  hknpRayCastQuery npCastQuery;
  hknpRayCastQueryResult npResult;
  hkRefPtr<const hknpBSWorld> spCastWorld;
  unsigned __int64 CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
  bhkPickData()
      : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3),
        IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {}
  void SetStartEnd(const NiPoint3 &, const NiPoint3 &);
  float GetHitFraction() const;
};
class Actor {
public:
  unsigned GetCurrentCollisionGroup() const;
};
class TESObjectREFR {
public:
  static TESObjectREFR *FindReferenceFor3D(NiAVObject *);
};
class TES {
public:
  NiAVObject *Pick(bhkPickData &);
};
struct CollisionGroups {
  char filterState[0x1c];
  unsigned nextGroup;
  unsigned Acquire() {
    nextGroup = (nextGroup + 1) & 0xffff;
    if (!nextGroup)
      nextGroup = 10;
    return nextGroup;
  }
};
extern CollisionGroups *BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
extern TES *tes_2;
// src: PC_PDB_2019 0x1410b8e40
bool CalculateLOSInternal(Actor *apActor, const NiPoint3 &arStartLocation,
                          const NiPoint3 &arEndLocation,
                          unsigned __int64 auiLayerFlags,
                          NiPoint3 *apHitLocation, TESObjectREFR **apRefHit,
                          float *apDistanceFraction) {
  bhkPickData pickData;
  hknpClosestHitCollector collector;
  pickData.pnpCollector = &collector;
  pickData.eCollectorType = 1;
  unsigned group =
      apActor ? apActor->GetCurrentCollisionGroup() : BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->Acquire();
  pickData.npCastQuery.m_filterData.m_collisionFilterInfo = group << 16;
  pickData.SetStartEnd(arStartLocation, arEndLocation);
  pickData.CustomCollideLayers = auiLayerFlags;
  NiAVObject *hit = tes_2->Pick(pickData);
  if (hit) {
    if (apRefHit)
      *apRefHit = TESObjectREFR::FindReferenceFor3D(hit);
    if (apHitLocation) {
      NiPoint3 d = arEndLocation - arStartLocation;
      *apHitLocation = arStartLocation + (d * pickData.GetHitFraction());
    }
    if (apDistanceFraction)
      *apDistanceFraction = pickData.GetHitFraction();
  }
  return !hit;
}
}   // namespace ns_CalculateLOSInternal
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1410b9200  game/ai/combat/CombatUtilities.cpp:1607
namespace ns_CalculateAnticipatedPathLocation {
// src: PDB 1.10.155 (the function's name and parameter names; class, member, method and parameter names, layouts)


// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (members, the copy constructor and assignment it declares, operator+=)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& pt)
    {
        x += pt.x;
        y += pt.y;
        z += pt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (base, constructors, the conversion to __m128, operator-); a point held in one SSE register,
// 16-byte aligned, as its size and the game's aligned copies show
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }

    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
};


// src: PDB 1.10.155 (member, the constructor, the destructor, the conversion)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, GetPtr, operator->)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};



// src: PDB 1.10.155 (base, virtual slots 0-11, QClassType)
class IMovementQueryPathFollowing : public IMovementInterface
{
public:
    virtual bool QLastGoalReached() const = 0;
    virtual bool QLastPathInterrupted() const = 0;
    virtual float QCurrentPathParameter() const = 0;
    virtual bool IsPathing() const = 0;
    virtual bool IsMoving() const = 0;
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>&) const = 0;
    virtual bool GetCurrentGoalAndRadius(NiPoint3&, float&) const = 0;
    virtual bool GetDistanceToCurrentGoal(float&) const = 0;
    virtual bool HasCurrentGoalAngle() const;
    virtual bool CalculateAnticipatedLocation(float, NiPoint3&) const;

    // IMovementQueryPathFollowing::TypeString (src: PDB 1.10.155), the name the interface is registered under, which
    // the shared map does not name: read through its placeholder
    static const BSFixedString& QClassType();
};

extern const BSFixedString IMovementQueryPathFollowing_TypeString;

inline const BSFixedString& IMovementQueryPathFollowing::QClassType()
{
    return IMovementQueryPathFollowing_TypeString;
}


// src: PDB 1.10.155 (base, the overrides of slots 1-4, the GetInterface member template): an interface is looked up
// by the name its class registers it under
class MovementControllerAI : public IMovementControllerRegisterInterface
{
public:
    virtual bool RegisterInterface(const BSFixedString&, IMovementInterface&);
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
    virtual void UnregisterInterface(const BSFixedString&);

    template <class T>
    T* GetInterface()
    {
        return static_cast<T*>(GetInterface(T::QClassType()));
    }
};

// src: PDB 1.10.155 (base)
class MovementControllerNPC : public MovementControllerAI
{
};

// src: PDB 1.10.155 (members)
struct OBJ_REFR
{
    NiPoint3A Angle;     // 00
    NiPoint3A Location;  // 10
    uint8_t unknown020[0x10];
};


// src: PDB 1.10.155 (bases, member)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0x90];
    OBJ_REFR data;  // C0
};

// src: PDB 1.10.155 (GetMount, IsMobile, QMovementControllerNPC)
class Actor : public TESObjectREFR
{
public:
    bool GetMount(NiPointer<Actor>&) const;
    bool IsMobile() const;
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

// src: PC_PDB_2019 0x1410b91a0 (function name, parameter name); src: PDB 1.10.155 (local name)
// The actor that moves for this one: its mount while it rides, else itself.
static Actor* GetControllingActor(Actor* apActor)
{
    NiPointer<Actor> spmount;
    return (apActor && apActor->GetMount(spmount)) ? spmount : apActor;
}

// CalculateAnticipatedPathLocation (src: PDB 1.10.155; file-static in the original, which the shared map does not
// name). Where the actor is expected to be after afTime along the path it follows: asks the path-following interface
// of the moving actor (its mount while it rides); a rider's location is the mount's, moved by the rider's offset from
// the mount.
bool CalculateAnticipatedPathLocation(Actor* apActor, float afTime, NiPoint3& arLocation)
{
    bool bResult = false;
    Actor* pActor = GetControllingActor(apActor);
    if (pActor && pActor->IsMobile() && pActor->QMovementControllerNPC().GetPtr())
    {
        IMovementQueryPathFollowing* pPathFollowing =
            pActor->QMovementControllerNPC()->GetInterface<IMovementQueryPathFollowing>();
        if (pPathFollowing && pPathFollowing->CalculateAnticipatedLocation(afTime, arLocation))
        {
            bResult = true;
            if (apActor != pActor)
                arLocation += apActor->data.Location - pActor->data.Location;
        }
    }
    return bResult;
}
}   // namespace ns_CalculateAnticipatedPathLocation

// @f4 0x1410bc5b0  game/ai/combat/CombatUtilities.cpp:1917
namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckNavmeshLineOfSightFilter_CombatUtilities {
// The engine's reference-counted fixed string. The shared headers do not define it yet, so this
// stand-in carries the size the original's temporary occupies; its contents are opaque.
class BSFixedString;

void BSPathingLocation_dtor(BSFixedString* str);

class BSFixedString {
public:
    ~BSFixedString() { BSPathingLocation_dtor(this); }

    void* data;
    uint8_t unk_08[0x30];
};

// True when the name is well formed enough to look up.
bool BSPathingLocation_ResolveNavMeshInfo(const BSFixedString& name);
bool BSPathingLocation_HasNavMeshData(const BSFixedString& name);
// Resolves the name through the table; writes the lookup record and reports success.
bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckNavmeshLineOfSightFilter_BSFastNavmeshEdgeLocation(const BSFixedString& name, void* table, void* result, void* context);
// Text behind a stored string handle.
const char* BSNavmesh_QNavmeshInfo(void* data);
// Builds the display string for one lookup record.
BSFixedString BSPathingLocation_ctor_ushort(const void* source, const char* text, uint16_t index);
// Assigns one fixed string to another.
void BSPathingLocation_operator_assign(BSFixedString* dest, const BSFixedString& source);

// CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckNavmeshLineOfSightFilter_CombatUtilities
bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckNavmeshLineOfSightFilter_CombatUtilities(BSFixedString* arStartLocation, void* arEndLocation, BSFixedString* arIntersection, void* arFilter)
{
    if (BSPathingLocation_ResolveNavMeshInfo(*arStartLocation) && BSPathingLocation_HasNavMeshData(*arStartLocation)) {
        struct LookupResult {
            void* data;
            uint16_t count;
            uint8_t pad[0x0E];
            void* source;
            uint8_t tail[0x08];
        } intersectionEdgeLocation;

        bool found = CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckNavmeshLineOfSightFilter_BSFastNavmeshEdgeLocation(*arStartLocation, arEndLocation, &intersectionEdgeLocation, arFilter);
        const char* text = BSNavmesh_QNavmeshInfo(intersectionEdgeLocation.data);
        BSPathingLocation_operator_assign(arIntersection, BSPathingLocation_ctor_ushort(&intersectionEdgeLocation.source, text, intersectionEdgeLocation.count));
        return found;
    }
    BSPathingLocation_operator_assign(arIntersection, *arStartLocation);
    return false;
}
}   // namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckNavmeshLineOfSightFilter_CombatUtilities

// @f4 0x1410bc760  game/ai/combat/CombatUtilities.cpp:1917
namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckPathingLineOfSightFilter_CombatUtilities {
// The engine's reference-counted fixed string. The shared headers do not define it yet, so this
// stand-in carries the size the original's temporary occupies; its contents are opaque.
class BSFixedString;

void BSPathingLocation_dtor(BSFixedString* str);

class BSFixedString {
public:
    ~BSFixedString() { BSPathingLocation_dtor(this); }

    void* data;
    uint8_t unk_08[0x30];
};

// True when the name is well formed enough to look up.
bool BSPathingLocation_ResolveNavMeshInfo(const BSFixedString& name);
bool BSPathingLocation_HasNavMeshData(const BSFixedString& name);
// Resolves the name through the table; writes the lookup record and reports success.
bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckPathingLineOfSightFilter_BSFastNavmeshEdgeLocation(const BSFixedString& name, void* table, void* result, void* context);
// Text behind a stored string handle.
const char* BSNavmesh_QNavmeshInfo(void* data);
// Builds the display string for one lookup record.
BSFixedString BSPathingLocation_ctor_ushort(const void* source, const char* text, uint16_t index);
// Assigns one fixed string to another.
void BSPathingLocation_operator_assign(BSFixedString* dest, const BSFixedString& source);

// CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckPathingLineOfSightFilter_CombatUtilities
bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckPathingLineOfSightFilter_CombatUtilities(BSFixedString* arStartLocation, void* arEndLocation, BSFixedString* arIntersection, void* arFilter)
{
    if (BSPathingLocation_ResolveNavMeshInfo(*arStartLocation) && BSPathingLocation_HasNavMeshData(*arStartLocation)) {
        struct LookupResult {
            void* data;
            uint16_t count;
            uint8_t pad[0x0E];
            void* source;
            uint8_t tail[0x08];
        } intersectionEdgeLocation;

        bool found = CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckPathingLineOfSightFilter_BSFastNavmeshEdgeLocation(*arStartLocation, arEndLocation, &intersectionEdgeLocation, arFilter);
        const char* text = BSNavmesh_QNavmeshInfo(intersectionEdgeLocation.data);
        BSPathingLocation_operator_assign(arIntersection, BSPathingLocation_ctor_ushort(&intersectionEdgeLocation.source, text, intersectionEdgeLocation.count));
        return found;
    }
    BSPathingLocation_operator_assign(arIntersection, *arStartLocation);
    return false;
}

}   // namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CheckPathingLineOfSightFilter_CombatUtilities

// @f4 0x1410bd660  game/ai/movement/StaticAvoidNodeManager.h:136
namespace ns_StaticAvoidNodeManager_ForEachAvoidNode_lambda_5d91e673 {
// StaticAvoidNodeManager::ForEachAvoidNode<<lambda_5d91e673d4412315e1...> >
// src: PC_PDB_2019 0x1410bd660
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct Lambda { void* pCapture; };

template <class F> struct MapVisitor
{
    BSContainer::ForEachResult* peResult;
    F* pFunctor;
};

class AvoidNodeMap
{
public:
    unsigned int size() const { return uiSize - uiFree; }
    void BSTScatterTableBase_ForEachImpl_lambda_89419d57(MapVisitor<Lambda>& arVisitor); // BSTScatterTableBase<...StaticAvoidNodeArray*...>::ForEach
    unsigned int pad00;
    unsigned int uiSize;   // +0x04
    unsigned int uiFree;   // +0x08
    char pad0c[0x1c];
};

class StaticAvoidNodeManager
{
public:
    char pad00[0x20];
    AvoidNodeMap kAvoidNodes; // +0x20
    BSSpinLock kLock;                   // +0x48
    template <class F> BSContainer::ForEachResult ForEachAvoidNode(F& aFunctor);
};

template <class F> BSContainer::ForEachResult StaticAvoidNodeManager::ForEachAvoidNode(F& arFunctor)
{
    BSContainer::ForEachResult eresult = BSContainer::kContinue;
    if (kAvoidNodes.size())
    {
        BSAutoLock<BSSpinLock> kLocker(kLock);
        MapVisitor<F> kVisitor = { &eresult, &arFunctor };
        kAvoidNodes.BSTScatterTableBase_ForEachImpl_lambda_89419d57(kVisitor);
    }
    return eresult;
}

template BSContainer::ForEachResult StaticAvoidNodeManager::ForEachAvoidNode<Lambda>(Lambda&);
}   // namespace ns_StaticAvoidNodeManager_ForEachAvoidNode_lambda_5d91e673

// @f4 0x1410bd7e0  game/ai/AIProcess.h:1423
namespace ns_AIProcess_ForEachEquippedItem_lambda_287b762c {
// AIProcess_ForEachEquippedItem_lambda_287b762c: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_287b762c and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_287b762c(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_lambda_287b762c(Owner* owner, Visitor& arFunctor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_287b762c(container, arFunctor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_287b762c

// @f4 0x1410bd870  game/ai/AIProcess.h:1423
namespace ns_AIProcess_ForEachEquippedItem_lambda_3a5c52fb {
// AIProcess_ForEachEquippedItem_lambda_3a5c52fb: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3a5c52fb and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3a5c52fb(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_lambda_3a5c52fb(Owner* owner, Visitor& arFunctor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3a5c52fb(container, arFunctor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_3a5c52fb

// @f4 0x1410bd900  game/ai/AIProcess.h:1423
namespace ns_AIProcess_ForEachEquippedItem_lambda_584bb344 {
// AIProcess_ForEachEquippedItem_lambda_584bb344: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_584bb344 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_584bb344(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_lambda_584bb344(Owner* owner, Visitor& arFunctor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_584bb344(container, arFunctor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_584bb344

// @f4 0x1410bd990  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_7b4684cb {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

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
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (T& rElement : *this) {
            eResult = arFunctor(rElement);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

class TESForm {
public:
    uint8_t auiData00[0x1A];
    uint8_t ucFormType;  // +0x1A
};

class Unknown_Form : public TESForm {
public:
    uint8_t auiData1B[0x2CF - 0x1B];
    int8_t cData2CF;  // +0x2CF
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x18];
    EquippedItemData* pData;  // +0x20
};

struct Unknown_Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        bool*& rpbFound = *ppbFound;
        int iValue = static_cast<const Unknown_Form*>(arItem.pObject)->cData2CF;
        bool bFound = false;
        if (iValue >= -1 && iValue <= 6)
            bFound = true;
        *rpbFound = bFound;
        return *rpbFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool** ppbFound;
};

class AIProcess {
public:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* AIProcess_GetEquippedItemArray() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x1410bd990
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown_Lambda>(unsigned char aeFormType, const Unknown_Lambda& arFunctor) const
{
    BSAutoLock<BSSpinLock> kAutoLock(AIProcess_GetEquippedItemArrayLock());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = AIProcess_GetEquippedItemArray();
    if (pArray) {
        return pArray->ForEach([&](EquippedItem& arItem) -> BSContainer::ForEachResult {
            return arItem.pObject->ucFormType == aeFormType ? arFunctor(arItem) : BSContainer::kContinue;
        });
    }
    return BSContainer::kContinue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_7b4684cb

// @f4 0x1410bda90  game/ai/AIProcess.h:1423
namespace ns_AIProcess_ForEachEquippedItem_lambda_a25b16e5 {
// AIProcess_ForEachEquippedItem_lambda_a25b16e5: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a25b16e5 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a25b16e5(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_lambda_a25b16e5(Owner* owner, Visitor& arFunctor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a25b16e5(container, arFunctor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_a25b16e5

// @f4 0x1410bdbb0  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_a35ff238 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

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
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (T& rElement : *this) {
            eResult = arFunctor(rElement);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

class TESForm {
public:
    uint8_t auiData00[0x1A];
    uint8_t ucFormType;  // +0x1A
};

class Unknown_Form : public TESForm {
public:
    uint8_t auiData1B[0x2CF - 0x1B];
    int8_t cData2CF;  // +0x2CF
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x18];
    EquippedItemData* pData;  // +0x20
};

struct Unknown_Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        bool*& rpbFound = *ppbFound;
        uint8_t ucValue = static_cast<const Unknown_Form*>(arItem.pObject)->cData2CF;
        *rpbFound = ucValue >= 7 && ucValue <= 9;
        return *rpbFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool** ppbFound;
};

class AIProcess {
public:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* AIProcess_GetEquippedItemArray() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x1410bdbb0
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown_Lambda>(unsigned char aeFormType, const Unknown_Lambda& arFunctor) const
{
    BSAutoLock<BSSpinLock> kAutoLock(AIProcess_GetEquippedItemArrayLock());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = AIProcess_GetEquippedItemArray();
    if (pArray) {
        return pArray->ForEach([&](EquippedItem& arItem) -> BSContainer::ForEachResult {
            return arItem.pObject->ucFormType == aeFormType ? arFunctor(arItem) : BSContainer::kContinue;
        });
    }
    return BSContainer::kContinue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_a35ff238

// @f4 0x1410bdcb0  game/ai/AIProcess.h:1423
namespace ns_AIProcess_ForEachEquippedItem_lambda_dc037346 {
// AIProcess_ForEachEquippedItem_lambda_dc037346: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dc037346 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dc037346(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_lambda_dc037346(Owner* owner, Visitor& arFunctor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dc037346(container, arFunctor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_dc037346

// @f4 0x1410bddd0  game/ai/AIProcess.h:1416
namespace ns_AIProcess_ForEachEquippedItem_CheckMagicFunctor {
// AIProcess_ForEachEquippedItem_CheckMagicFunctor: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_CheckMagicFunctor and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_CheckMagicFunctor(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_CheckMagicFunctor(Owner* owner, Visitor& arFunctor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_CheckMagicFunctor(container, arFunctor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_CheckMagicFunctor

// @f4 0x142abb430  game/ai/combat/CombatUtilities.cpp:119
namespace ns_init_bDebugCombatLOS {
// src: PC_PDB_2019 0x142abb430: bDebugCombatLOS. One definition, two functions: its dynamic initializer 0x142abb430 and its atexit
// destructor 0x142beb0f0.
SettingT<INISettingCollection> bDebugCombatLOS("bDebugCombatLOS:Combat", false);
}   // namespace ns_init_bDebugCombatLOS

// @f4 0x142abb490  game/ai/combat/CombatUtilities.cpp:120
// src: PC_PDB_2019 0x142abb490: bDebugCombatProjectileLOS. One definition, two functions: its dynamic initializer 0x142abb490 and its atexit
// destructor 0x142beb130.
SettingT<INISettingCollection> bDebugCombatProjectileLOS("bDebugCombatProjectileLOS:Combat", false);

// @f4 0x142abb4f0  game/ai/combat/CombatUtilities.cpp:116
namespace ns_init_bDebugCombatTextColorDark {
// src: PC_PDB_2019 0x142abb4f0: bDebugCombatTextColorDark. One definition, two functions: its dynamic initializer 0x142abb4f0 and its atexit
// destructor 0x142beb170.
SettingT<INISettingCollection> bDebugCombatTextColorDark("bDebugCombatTextColorDark:Combat", false);
}   // namespace ns_init_bDebugCombatTextColorDark

// @f4 0x142abb570  game/ai/combat/CombatUtilities.cpp:121
// src: PC_PDB_2019 0x142abb570: fDebugCombatProjectileLOSTime. One definition, two functions: its dynamic initializer 0x142abb570 and its atexit
// destructor 0x142beb1b0.
SettingT<INISettingCollection> fDebugCombatProjectileLOSTime("fDebugCombatProjectileLOSTime:Combat", 5.0f);

// @f4 0x142abb700  game/ai/combat/CombatUtilities.cpp:122
namespace ns_init_fMountedAttackRangeMultiplier {
// src: PC_PDB_2019 0x142abb700: fMountedAttackRangeMultiplier. One definition, two functions: its dynamic initializer 0x142abb700 and its atexit
// destructor 0x142beb270.
SettingT<INISettingCollection> fMountedAttackRangeMultiplier("fMountedAttackRangeMultiplier:Combat", 1.1f);
}   // namespace ns_init_fMountedAttackRangeMultiplier

// @f4 0x142beb0f0
// src: PC_PDB_2019 0x142abb430: bDebugCombatLOS. One definition, two functions: its dynamic initializer 0x142abb430 and its atexit
// destructor 0x142beb0f0.
SettingT<INISettingCollection> bDebugCombatLOS("bDebugCombatLOS:Combat", false);

// @f4 0x142beb130
namespace ns_atexit_bDebugCombatProjectileLOS {
// src: PC_PDB_2019 0x142abb490: bDebugCombatProjectileLOS. One definition, two functions: its dynamic initializer 0x142abb490 and its atexit
// destructor 0x142beb130.
SettingT<INISettingCollection> bDebugCombatProjectileLOS("bDebugCombatProjectileLOS:Combat", false);
}   // namespace ns_atexit_bDebugCombatProjectileLOS

// @f4 0x142beb170
// src: PC_PDB_2019 0x142abb4f0: bDebugCombatTextColorDark. One definition, two functions: its dynamic initializer 0x142abb4f0 and its atexit
// destructor 0x142beb170.
SettingT<INISettingCollection> bDebugCombatTextColorDark("bDebugCombatTextColorDark:Combat", false);

// @f4 0x142beb1b0
namespace ns_atexit_fDebugCombatProjectileLOSTime {
// src: PC_PDB_2019 0x142abb570: fDebugCombatProjectileLOSTime. One definition, two functions: its dynamic initializer 0x142abb570 and its atexit
// destructor 0x142beb1b0.
SettingT<INISettingCollection> fDebugCombatProjectileLOSTime("fDebugCombatProjectileLOSTime:Combat", 5.0f);
}   // namespace ns_atexit_fDebugCombatProjectileLOSTime

// @f4 0x142beb1f0
// src: PC_PDB_2019 0x142abb5e0: fDebugCombatTextSize. One definition, two functions: its dynamic initializer 0x142abb5e0 and its atexit
// destructor 0x142beb1f0.
SettingT<INISettingCollection> fDebugCombatTextSize("fDebugCombatTextSize:Combat", 0.5f);

// @f4 0x142beb230
// src: PC_PDB_2019 0x142abb650: fLowPerfCombatantVoiceDistance. One definition, two functions: its dynamic initializer 0x142abb650 and its atexit
// destructor 0x142beb230.
SettingT<INISettingCollection> fLowPerfCombatantVoiceDistance("fLowPerfCombatantVoiceDistance", 1000.0f);

// @f4 0x142beb270
// src: PC_PDB_2019 0x142abb700: fMountedAttackRangeMultiplier. One definition, two functions: its dynamic initializer 0x142abb700 and its atexit
// destructor 0x142beb270.
SettingT<INISettingCollection> fMountedAttackRangeMultiplier("fMountedAttackRangeMultiplier:Combat", 1.1f);
