// Functions of game/ai/combat/HitData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <xmmintrin.h>
#include "Actor.h"
#include "ActorValue.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "ActorValueOwner.h"
#include "shared/TESObjectWEAP.h"
#include "shared/BGSEquipIndex.h"
#include "shared/HandleManager.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "shared/BGSObjectInstanceT.h"
#include "enums/DETECTION_PRIORITY.h"
#include "types/BGSEntryPoint.h"

// @f4 0x140fbf390  game/ai/combat/HitData.cpp:171
namespace ns_HitData_PredictVATSCommandHealthDamage {
class TESForm;
class TESObjectWEAP;
class SpellItem;
class TESAmmo;
class VATSCommand;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    // Method and field names are guesses.
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef()
    {
        long lCount = _InterlockedDecrement(&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    volatile long uiRefCount;   // +0x08
};

class BSIntrusiveRefCounted
{
public:
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }   // name is a guess

    volatile long uiRefCount;   // +0x00, name is a guess
};

class BGSAttackData : public NiRefObject
{
};

class bhkNPCollisionObject : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRef();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRef();
    }

    T* m_pObject;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr);
};

template <class T>
void BSTSmartPointerIntrusiveRefCount<T>::Release(T* apPtr)
{
    if (apPtr && apPtr->DecRef() == 0)
        delete apPtr;
}

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

// The command keeps its own hit data, so its release is written in the command's unit.
template <>
void BSTSmartPointerIntrusiveRefCount<VATSCommand>::Release(VATSCommand* apPtr);

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData)
        : BGSObjectInstance(reinterpret_cast<TESForm*>(apObject), apInstanceData) {}
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR;

class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0xFFFFFFFF) {}

    uint32_t uiIndex;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t i;
        float f;
    };

    void Clear(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>*& arpArray);
}

// Three 16-byte vectors; the constructor is out of line, so only the layout matters here.
struct __declspec(align(16)) NiPoint3A   // name is a guess
{
    float x;
    float y;
    float z;
    float w;
};

struct DamageImpactData
{
    DamageImpactData();

    NiPoint3A unknown00;   // meaning unknown
    NiPoint3A unknown10;   // meaning unknown
    NiPoint3A unknown20;   // meaning unknown
    NiPointer<bhkNPCollisionObject> spCollisionObject;   // +0x30, name is a guess
};

typedef int STAGGER_MAGNITUDE;

namespace BGSBodyPartDefs
{
    typedef int LIMB_ENUM;
}

namespace ActionPoints
{
    typedef int Action;
}

class HitData
{
public:
    HitData()
        : Weapon(0, 0), pDamageTypesA(0)
    {
        ClearData();
    }
    ~HitData()
    {
        if (pDamageTypesA)
            BGSTypedFormValuePair::Clear(pDamageTypesA);
    }

    void ClearData();
    void InitializeHitData(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspVATSCommand);
    static float PredictVATSCommandHealthDamage(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspVATSCommand);

    DamageImpactData ImpactData;                       // +0x00
    BSPointerHandle<Actor> hAggressor;                 // +0x40
    BSPointerHandle<Actor> hTarget;                    // +0x44
    BSPointerHandle<TESObjectREFR> hSourceRef;         // +0x48
    NiPointer<BGSAttackData> spAttackData;             // +0x50
    BGSObjectInstanceT<TESObjectWEAP> Weapon;          // +0x58
    SpellItem* pCriticalEffect;                        // +0x68
    SpellItem* pHitEffect;                             // +0x70
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;   // +0x78
    const TESAmmo* pAmmo;                              // +0x80
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pDamageTypesA;   // +0x88
    float fHealthDamage;                               // +0x90
    float fTotalDamage;                                // +0x94
    float fPhysicalDamage;                             // +0x98
    float fTargetedLimbDamage;                         // +0x9C
    float fPercentBlocked;                             // +0xA0
    float fResistedPhysicalDamage;                     // +0xA4
    float fResistedTypedDamage;                        // +0xA8
    STAGGER_MAGNITUDE eStagger;                        // +0xAC
    float fSneakAttackBonus;                           // +0xB0
    float fBonusHealthDamageMult;                      // +0xB4
    float fPushBack;                                   // +0xB8
    float fReflectedDamage;                            // +0xBC
    float fCriticalDamageMult;                         // +0xC0
    uint32_t uiFlags;                                  // +0xC4
    BGSEquipIndex EquipIndex;                          // +0xC8
    uint32_t uiMaterial;                               // +0xCC
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;            // +0xD0
};

class VATSCommand : public BSIntrusiveRefCounted
{
public:
    ActionPoints::Action eAction;   // +0x04
};

// src: PC_PDB_2019 0x140fbf390
float HitData::PredictVATSCommandHealthDamage(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspVATSCommand)
{
    if (!aspVATSCommand)
        return 0.0f;

    HitData hitData;
    // Flag meanings unknown: bit 0x1000 is set for every action but action 4; bit 0x2000 is always set.
    if (aspVATSCommand->eAction != 4)
        hitData.uiFlags |= 0x1000u;
    else
        hitData.uiFlags &= ~0x1000u;
    hitData.uiFlags |= 0x2000u;
    hitData.InitializeHitData(aspVATSCommand);
    return hitData.fHealthDamage;
}
}   // namespace ns_HitData_PredictVATSCommandHealthDamage

// @f4 0x140fbf4e0  game/ai/combat/HitData.cpp:191
namespace ns_HitData_PredictBaseDamage {
class TESAmmo;
class EnchantmentItem;
class VATSCommand;
class TESForm {
public:
  virtual ~TESForm();
};
class TESEnchantableForm {
public:
  virtual ~TESEnchantableForm();
  EnchantmentItem *pEnchantment;
};
struct Enchantments : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  EnchantmentItem **begin() const {
    return empty() ? 0 : static_cast<EnchantmentItem **>(data);
  }
  EnchantmentItem **end() const {
    return empty() ? 0 : static_cast<EnchantmentItem **>(data) + size;
  }
};
class TBO_InstanceData {
public:
  struct Methods {
    void (*destroy)(TBO_InstanceData *, unsigned);
    void *other[6];
    Enchantments *(*enchantments)(TBO_InstanceData *);
  } *methods;
  long refs;
  void release() {
    if (!_InterlockedDecrement(&refs))
      methods->destroy(this, 1);
  }
};
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData : TBO_InstanceData {
    char attributes[0x100];
    unsigned uiFlags;
    char shootingData[0x1c];
    unsigned short usAmmoCapacity;
    bool automatic() const { return ((uiFlags >> 3) & 1) != 0; }
  };
  char weaponForm[0x190];
  InstanceData WeaponData;
  TBO_InstanceData *instance() {
    struct Methods {
      void *formMethods[87];
      TBO_InstanceData *(*get)(TESObjectWEAP *);
    };
    return (*reinterpret_cast<Methods **>(this))->get(this);
  }
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  typename T::InstanceData *spInstanceData;
};
class BGSExplosion {
public:
  char formAndModel[0x120];
  float damage, innerRadius, outerRadius;
};
class BGSProjectile {
public:
  char form[0xc0];
  unsigned flags;
  char projectileData[0x24];
  BGSExplosion *explosion;
  bool isExplosive() const { return hasFlag(1) && explosion; }
  BGSExplosion *getExplosion() const { return explosion; }
  bool hasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refs;
  void release() {
    long count = _InterlockedDecrement(&refs);
    if (!count)
      DeleteThis();
  }
};
struct NiReference {
  NiRefObject *ptr;
  NiReference(NiRefObject *value = 0) : ptr(value) {}
  ~NiReference() {
    if (ptr)
      ptr->release();
  }
};
struct DamageImpactData {
  __m128 kLocation, kNormal, kVelocity;
  NiRefObject *spColObj;
  DamageImpactData();
  ~DamageImpactData() {
    if (spColObj)
      spColObj->release();
  }
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    if (spInstanceData)
      spInstanceData->release();
  }
};
class HitData;
typedef BGSObjectInstanceT<TESObjectWEAP> WeaponInstance;
extern void HitData_ClearData(HitData *);
extern void HitData_InitializeHitData_BGSObjectInstanceT(HitData *, Actor *, Actor *, const WeaponInstance &,
                          unsigned, bool);
extern BGSProjectile *TESObjectWEAP_GetProjectile(const TESObjectWEAP *, const TESAmmo *,
                                    TESObjectWEAP::InstanceData *);
extern float CombatFormulas_CalcExplosionPower(float, float, float);
extern void HitData_InitializeExplosionData_BGSObjectInstanceT(HitData *, Actor *, Actor *, const WeaponInstance &,
                          BGSExplosion &, float, float);
extern void BGSTypedFormValuePair_Clear(void *&);
extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(VATSCommand *);
struct DamageVisitor {
  float &total;
};
extern int HitData_lambda_a2ad2d38_operator_call(DamageVisitor *, EnchantmentItem *);
extern unsigned BGSEquipIndex_DEFAULT;
extern __declspec(thread) bool HitData_bPredictingBaseDamage;
extern const float real_3f800000, real_3f000000;
extern float fCombatPredictDamageExplosionAltDistance_uValue_str, fCombatPredictDamageExplosionDistance_uValue_str;
class HitData {
public:
  DamageImpactData ImpactData;
  unsigned hAggressor, hTarget, hSourceRef;
  NiReference spAttackData;
  BGSObjectInstance Weapon;
  void *pCriticalEffect, *pHitEffect;
  VATSCommand *spVATSCommand;
  const TESAmmo *pAmmo;
  void *pDamageTypesA;
  float fHealthDamage;
  float otherDamage[12];
  unsigned uiFlags, EquipIndex, uiMaterial, eDamageLimb;
  HitData()
      : hAggressor(0), hTarget(0), hSourceRef(0), spAttackData(0), Weapon(0, 0),
        spVATSCommand(0), pDamageTypesA(0), EquipIndex(-1) {
    HitData_ClearData(this);
  }
  ~HitData() {
    if (pDamageTypesA)
      BGSTypedFormValuePair_Clear(pDamageTypesA);
    BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(spVATSCommand);
  }
  static float PredictBaseDamage(Actor *, Actor *, const WeaponInstance &,
                                 const TESAmmo *);
};
// src: PC_PDB_2019 0x140fbf4e0
float HitData::PredictBaseDamage(Actor *apAggressor, Actor *apTarget,
                                 const WeaponInstance &arWeapon,
                                 const TESAmmo *apAmmo) {
  bool previous = HitData_bPredictingBaseDamage;
  HitData_bPredictingBaseDamage = true;
  HitData hitData;
  hitData.uiFlags |= 0x4000;
  hitData.pAmmo = apAmmo;
  HitData_InitializeHitData_BGSObjectInstanceT(&hitData, apAggressor, apTarget, arWeapon, BGSEquipIndex_DEFAULT,
                false);
  float damage = hitData.fHealthDamage;
  TESObjectWEAP *weapon = arWeapon.pObject;
  float factor =
      weapon && (arWeapon.spInstanceData ? arWeapon.spInstanceData->automatic()
                                         : weapon->WeaponData.automatic())
          ? (arWeapon.spInstanceData ? arWeapon.spInstanceData->usAmmoCapacity
                                     : weapon->WeaponData.usAmmoCapacity) *
                real_3f000000
          : real_3f800000;
  float fsecondaryDamage = 0;
  BGSProjectile *projectile =
      weapon ? TESObjectWEAP_GetProjectile(weapon, apAmmo, arWeapon.spInstanceData) : 0;
  BGSExplosion *explosion =
      projectile && projectile->isExplosive() ? projectile->getExplosion() : 0;
  if (explosion) {
    HitData secondaryHitData;
    secondaryHitData.uiFlags |= 0x4000;
    float power =
        CombatFormulas_CalcExplosionPower(explosion->innerRadius, explosion->outerRadius,
                      projectile->hasFlag(2) ? fCombatPredictDamageExplosionAltDistance_uValue_str : fCombatPredictDamageExplosionDistance_uValue_str);
    HitData_InitializeExplosionData_BGSObjectInstanceT(&secondaryHitData, apAggressor, apTarget, arWeapon,
                  *explosion, explosion->damage, power);
    fsecondaryDamage = secondaryHitData.fHealthDamage;
  }
  DamageVisitor visitor = {fsecondaryDamage};
  TBO_InstanceData *data = arWeapon.spInstanceData;
  if (!data)
    data = arWeapon.pObject ? arWeapon.pObject->instance() : 0;
  TESEnchantableForm *enchantable = dynamic_cast<TESEnchantableForm *>(
      arWeapon.pObject);
  if (enchantable) {
    Enchantments *list = data ? data->methods->enchantments(data) : 0;
    if (list) {
      for (EnchantmentItem *item : *list)
        if (HitData_lambda_a2ad2d38_operator_call(&visitor, item) != 1)
          break;
    }
    HitData_lambda_a2ad2d38_operator_call(&visitor, enchantable->pEnchantment);
  }
  HitData_bPredictingBaseDamage = previous;
  return damage * factor + fsecondaryDamage;
}
}   // namespace ns_HitData_PredictBaseDamage

// @f4 0x140fbf8f0  game/ai/combat/HitData.cpp:773
namespace ns_HitData_CalculateStagger {
enum STAGGER_MAGNITUDE { kNone, kSmall };
class TESForm {
public:
  char formData[0x2a0];
  int stagger;
};
class TESObjectARMO : public TESForm {};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
struct ArmorInstanceData : TBO_InstanceData {
  char armorProperties[0x50 - 0x10];
  int stagger;
};
struct WeaponInstanceData : TBO_InstanceData {
  char weaponProperties[0x108 - 0x10];
  int stagger;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  BGSObjectInstance(const BGSObjectInstance &);
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT() : BGSObjectInstance(0, 0) {}
};
class ActorBase {
public:
  virtual ~ActorBase();
  char state[0x50];
};
class Actor : public ActorBase, public ActorValueOwner {
public:
  char combatData[0x2d0 - 0x60];
  unsigned actorFlags;
  bool IsBashing() const;
  bool GetBlocking() const;
  BGSObjectInstanceT<TESObjectARMO> GetCurrentShield() const;
  BGSEquipIndex
  GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP> &) const;
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const;
  BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
  bool IgnoreBlock() const { return (actorFlags >> 31) & 1; }
};
struct TargetingState {
  char state[0x90];
  Actor *target;
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern TargetingState *BSTSingletonSDMBase_pinstanceS_VATS;
extern int iStaggerBlockOffset_uValue_str;
class CombatFormulas {
public:
  static STAGGER_MAGNITUDE CalcAttackStagger(ActorValueOwner *,
                                             ActorValueOwner *,
                                             const BGSObjectInstance &);
};
class HitData {
public:
  char impactAndSources[0x58];
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  char damage[0xc4 - 0x68];
  unsigned uiFlags;
  bool HasFlag(unsigned i) const { return (uiFlags >> i) & 1; }
  STAGGER_MAGNITUDE CalculateStagger(Actor *, Actor *);
};
// src: PC_PDB_2019 0x140fbf8f0
STAGGER_MAGNITUDE HitData::CalculateStagger(Actor *apAggressor,
                                            Actor *apTarget) {
  STAGGER_MAGNITUDE stagger = kNone;
  if (apAggressor && apTarget && !HasFlag(14)) {
    BGSObjectInstanceT<TESObjectARMO> attackShield(
        apAggressor->IsBashing() ? apAggressor->GetCurrentShield()
                                 : BGSObjectInstanceT<TESObjectARMO>());
    stagger = CombatFormulas::CalcAttackStagger(
        apAggressor, apTarget,
        attackShield.object
            ? attackShield
            : static_cast<const BGSObjectInstance &>(Weapon));
    if (stagger > kNone && apTarget->GetBlocking() &&
        !apTarget->IgnoreBlock()) {
      int resistance;
      auto shield = apTarget->GetCurrentShield();
      if (shield.object)
        resistance =
            shield.instanceData
                ? static_cast<ArmorInstanceData *>(shield.instanceData)->stagger
                : shield.object->stagger;
      else {
        auto current = apTarget->GetCurrentWeapon(
            apTarget->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>()));
        BGSObjectInstanceT<TESObjectWEAP> weapon(
            current.object ? current : apTarget->GetUnarmedWeapon());
        if (weapon.object)
          resistance =
              weapon.instanceData
                  ? static_cast<WeaponInstanceData *>(weapon.instanceData)
                        ->stagger
                  : weapon.object->stagger;
        else
          resistance = 0;
      }
      if (resistance + iStaggerBlockOffset_uValue_str >= stagger)
        stagger = kNone;
    }
    if (stagger == kNone && apAggressor == TESObjectREFR_pPlayerRefr &&
        apTarget->GetBlocking() && apTarget == BSTSingletonSDMBase_pinstanceS_VATS->target)
      stagger = kSmall;
  }
  return stagger;
}
}   // namespace ns_HitData_CalculateStagger

// @f4 0x140fbff70  game/ai/combat/HitData.cpp:673
namespace ns_HitData_CollectDamage {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class BSTSmartPointerIntrusiveRefCount;




template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class TBO_InstanceData;




class TESBoundObject : public TESForm
{
public:
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    // Returns the form's own instance data (slot 0x2b8; name is a guess).
    virtual TBO_InstanceData* GetBaseInstanceData() const;
};

class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        T* pCurr;
        iterator(T* apCurr) : pCurr(apCurr) {}
        T& operator*() const { return *pCurr; }
        T* operator->() const { return pCurr; }
        bool operator!=(const iterator& aRhs) const { return pCurr != aRhs.pCurr; }
        iterator& operator++() { ++pCurr; return *this; }
    };

    T* GetData() const { return (T*)data; }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t i;
        float f;
    };
}

typedef BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> DamageTypePair;   // name is a guess

struct TESObjectWEAP::InstanceData : public TBO_InstanceData
{
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    BSTArray<DamageTypePair>* pDamageTypesA;   // +0xb0
};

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

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class HitData;

// The lambda of HitData::CollectDamage; its body is compiled on its own (0x140fc2110).
struct lambda_86cde3556b99907f66e79f12c3ac3a61
{
    NiPointer<Actor>& sptarget;
    float& afDamageMult;
    HitData* pThis;
    NiPointer<Actor>& spaggressor;

    int operator()(TESForm* apDamageType, unsigned int auiValue) const;
};

class HitData
{
public:
    uint64_t uiUnknown00;   // meaning unknown (start of DamageImpactData ImpactData)
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    BSPointerHandle<Actor> hAggressor;   // +0x40
    BSPointerHandle<Actor> hTarget;      // +0x44

private:
    void CollectDamage(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, float afDamageMult);
};

// src: PC_PDB_2019 0x140fbff70
void HitData::CollectDamage(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, float afDamageMult)
{
    NiPointer<Actor> sptarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(BSPointerHandle<Actor>(hTarget), sptarget);
    NiPointer<Actor> spaggressor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(BSPointerHandle<Actor>(hAggressor), spaggressor);

    TBO_InstanceData* pInstanceData = arWeapon.spInstanceData.pPtr;
    if (!pInstanceData && arWeapon.pObject)
        pInstanceData = static_cast<TESObjectWEAP*>(arWeapon.pObject)->GetBaseInstanceData();
    if (pInstanceData)
    {
        TESObjectWEAP::InstanceData* pWeaponData = static_cast<TESObjectWEAP::InstanceData*>(pInstanceData);
        BSTArray<DamageTypePair>* pDamageTypes = pWeaponData->pDamageTypesA;
        lambda_86cde3556b99907f66e79f12c3ac3a61 kCollect = { sptarget, afDamageMult, this, spaggressor };
        if (pDamageTypes)
        {
            for (BSTArray<DamageTypePair>::iterator iter = pDamageTypes->begin(), last = pDamageTypes->end(); iter != last; ++iter)
            {
                if (!kCollect(iter->first, iter->second.i))
                    break;
            }
        }
    }
}
}   // namespace ns_HitData_CollectDamage

// @f4 0x140fc1290  game/ai/combat/HitData.cpp:1273
namespace ns_HitData_AdjustAttackDamage {
class ActorValueInfo;
class TBO_InstanceData {
public:
  struct Methods {
    void (*destroy)(TBO_InstanceData *, unsigned);
  } *methods;
  long references;
  void Release() throw() {
    if (!_InterlockedDecrement(&references))
      methods->destroy(this, 1);
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char identity[0x12];
  unsigned char formType;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() throw() {
    if (spInstanceData)
      spInstanceData->Release();
  }
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long references;
  void Release() throw() {
    unsigned count = _InterlockedDecrement(&references);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
struct ActorValueOwner {
  struct Methods {
    void *first;
    float (*GetValue)(ActorValueOwner *, const ActorValueInfo &);
  } *methods;
  float Value(const ActorValueInfo &info) throw() {
    return methods->GetValue(this, info);
  }
};
struct ActorState {
  struct Methods {
    void *other[4];
    bool (*Check)(ActorState *);
  } *methods;
  bool Check() throw() { return methods->Check(this); }
};
struct CombatController {
  char state[0x88];
  float lastCombatTime;
};
struct CombatGroup {
  char state[0x98];
  unsigned targetCount;
  char data[0x110 - 0x9c];
  unsigned detectedCount;
};
struct TESRace {
  char raceData[0x1d8];
  unsigned flags;
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class Actor : public TESForm, public BSHandleRefObject {
public:
  struct Methods {
    void *refMethods[192];
    bool (*IsDead)(Actor *, bool);
    void *actorMethods[49];
    CombatGroup *(*GetCombatGroup)(Actor *);
  };
  char refData[0x58 - 0x30];
  ActorValueOwner avOwner;
  char refState[0x110 - 0x60];
  ActorState state;
  char actorState[0x328 - 0x118];
  CombatController *combatController;
  char processData[0x418 - 0x330];
  TESRace *pRace;
  bool IsDead(bool check) throw() {
    return (*reinterpret_cast<Methods **>(this))->IsDead(this, check);
  }
  CombatGroup *GetCombatGroup() throw() {
    return (*reinterpret_cast<Methods **>(this))->GetCombatGroup(this);
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->Release();
  }
  __forceinline NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->references);
      m_pObject = apObject;
      if (pOld)
        pOld->Release();
    }
    return *this;
  }
  __forceinline NiPointer &operator=(const NiPointer &arPointer) {
    return *this = arPointer.m_pObject;
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
};
template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.m_pObject->references) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};
typedef BSPointerHandle<Actor> ActorHandle;
class TESObjectWEAP {
public:
  char data[0x2cf];
  unsigned char type;
};
struct WeaponInstance {
  TESObjectWEAP *pObject;
  TBO_InstanceData *spInstanceData;
};
struct VATSCommand {
  char data[0x118];
  float damageMult;
  char target[6];
  unsigned char flags;
};
class ActorValue {
public:
  char values[0x48];
  ActorValueInfo *attackDamageMult;
};
class HitData {
  char ImpactData[0x40];
  ActorHandle hAggressor, hTarget;
  char sourceAndAttack[0x10];
  WeaponInstance Weapon;
  void *pCriticalEffect, *pHitEffect;
  VATSCommand *spVATSCommand;
  void *pAmmo, *pDamageTypesA;
  float fHealthDamage, fTotalDamage, fPhysicalDamage, fTargetedLimbDamage;
  float fPercentBlocked, fResistedPhysicalDamage, fResistedTypedDamage;
  unsigned eStagger;
  float fSneakAttackBonus, fBonusHealthDamageMult, fPushBack, fReflectedDamage,
      fCriticalDamageMult;
  unsigned uiFlags;
  bool TestFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
  void AdjustAttackDamage();
};

extern bool BGSEntryPoint_HandleEntryPoint(int, Actor *, ...) throw();
extern bool Actor_IsSneaking(const Actor *) throw();
extern bool Actor_IsInCombatWithActor(const Actor *, Actor *) throw();
extern int Actor_RequestDetectionLevel(Actor *, Actor *, int) throw();
extern float TESObjectWEAP_GetSneakAttackMultiplier(const TESObjectWEAP *) throw();
extern bool Actor_InKillMove(const Actor *) throw();
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance() throw();
extern unsigned CombatFormulas_GetNumCrippledAttackConditions(const Actor &) throw();
extern Actor *TESObjectREFR_pPlayerRefr;
extern float AITimer_fTimer, fCombatSneakAttackCombatTimeThreshold_uValue_str, fCombatKillMoveDamageMult_uValue_str, fCombatDamageMeleeCrippledMultipleMult_uValue_str,
    fCombatDamageMeleeCrippledSingleMult_uValue_str;

// src: PC_PDB_2019 0x140fc1290
void HitData::AdjustAttackDamage() {
  BSPointerHandleSmartPointer<Actor> sptarget(hTarget);
  BSPointerHandleSmartPointer<Actor> spaggressor(hAggressor);
  Actor *target = sptarget.m_pObject;
  if (target && target->state.Check() && !TestFlag(14))
    return;
  Actor *aggressor = spaggressor.m_pObject;
  BGSObjectInstance aggressorInstance(aggressor, 0);
  BGSObjectInstance targetInstance(target, 0);
  if (aggressor &&
      !(TestFlag(18) && Weapon.pObject && Weapon.pObject->type == 9)) {
    BGSEntryPoint_HandleEntryPoint(35, aggressor, &Weapon, &targetInstance, &fHealthDamage);
    BGSEntryPoint_HandleEntryPoint(35, aggressor, &Weapon, &targetInstance, &fPhysicalDamage);
  }
  if (target) {
    BGSEntryPoint_HandleEntryPoint(36, target, &aggressorInstance, &Weapon, &fHealthDamage);
    BGSEntryPoint_HandleEntryPoint(36, target, &aggressorInstance, &Weapon, &fPhysicalDamage);
    if (TestFlag(19)) {
      BGSEntryPoint_HandleEntryPoint(45, aggressor, &Weapon, &targetInstance, &fHealthDamage);
      BGSEntryPoint_HandleEntryPoint(45, aggressor, &Weapon, &targetInstance, &fPhysicalDamage);
    }
  }
  if (!TestFlag(12) && !TestFlag(14) && !TestFlag(20) && aggressor &&
      aggressor == TESObjectREFR_pPlayerRefr && target &&
      (target->formType == 0x41 ? target : 0) && !target->IsDead(false) &&
      Actor_IsSneaking(aggressor)) {
    CombatController *controller = target->combatController;
    CombatGroup *group = target->GetCombatGroup();
    bool hasTargets = group && group->targetCount > 0;
    bool inCombat =
        controller &&
        AITimer_fTimer - controller->lastCombatTime >= fCombatSneakAttackCombatTimeThreshold_uValue_str &&
        Actor_IsInCombatWithActor(target, aggressor);
    if (hasTargets || !inCombat ||
        (group && !(group->detectedCount > 0u) &&
         Actor_RequestDetectionLevel(target, aggressor, DETECTION_PRIORITY_VERY_LOW) <= 0)) {
      bool ranged = Weapon.pObject && Weapon.pObject->type >= 7 &&
                    Weapon.pObject->type <= 9;
      if ((hasTargets && inCombat && !ranged) ||
          (spVATSCommand && (spVATSCommand->flags & 0x20)) ||
          Actor_RequestDetectionLevel(target, aggressor, DETECTION_PRIORITY_NORMAL) <= 0) {
        fSneakAttackBonus =
            Weapon.pObject ? TESObjectWEAP_GetSneakAttackMultiplier(Weapon.pObject) : 1.0f;
        BGSEntryPoint_HandleEntryPoint(18, aggressor, &Weapon, &targetInstance,
                      &fSneakAttackBonus);
        fHealthDamage *= fSneakAttackBonus;
        fPhysicalDamage *= fSneakAttackBonus;
        if (fSneakAttackBonus > 1.0f)
          uiFlags |= 0x800;
      }
    }
  }
  float mult = 1.0f;
  if (target && Actor_InKillMove(target) && !TestFlag(14))
    mult = fCombatKillMoveDamageMult_uValue_str;
  if (aggressor) {
    ActorValueOwner &owner = aggressor->avOwner;
    mult *= owner.Value(*BSTSingletonImplicit_ActorValue_QInstance().attackDamageMult);
  }
  if (TestFlag(18) && aggressor && aggressor->pRace->HasFlag(19)) {
    unsigned count = CombatFormulas_GetNumCrippledAttackConditions(*aggressor);
    mult *= count > 1 ? fCombatDamageMeleeCrippledMultipleMult_uValue_str : count ? fCombatDamageMeleeCrippledSingleMult_uValue_str : 1.0f;
  }
  if (spVATSCommand)
    mult *= spVATSCommand->damageMult;
  mult *= fBonusHealthDamageMult;
  fHealthDamage *= mult;
  fPhysicalDamage *= mult;
}
}   // namespace ns_HitData_AdjustAttackDamage

// @f4 0x140fc17e0  game/ai/combat/HitData.cpp:1364
namespace ns_HitData_DetermineOutcome {
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct ActorHandleEntry {
    unsigned int flags;
    BSHandleRefObject* reference;
};
extern "C" ActorHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface {
    static const unsigned indexMask = 0x1fffff;
    static const unsigned ageMask = 0x3e00000;
    static const unsigned activeMask = 0x4000000;

    static bool Valid(const ActorHandleEntry& entry, const NiPointer<T>& pointer,
                      const unsigned int index, unsigned int age)
    {
        return (entry.flags & activeMask) && (entry.flags & ageMask) == age &&
               (pointer->m_uiRefCount >> 11) == index;
    }

public:
    // src: PC_PDB_2019 0x140023870
    // Reading a const handle leaves stale handles intact.
    static bool GetSmartPointer(const ActorHandle& handle, NiPointer<T>& pointer)
    {
        if (handle.iBits) {
            const unsigned int index = handle.iBits & indexMask;
            const unsigned int age = handle.iBits & ageMask;
            ActorHandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            pointer = static_cast<T*>(entry.reference);
            if (!Valid(entry, pointer, index, age))
                pointer = 0;
        } else {
            pointer = 0;
        }
        return pointer != 0;
    }

    // A mutable handle is cleared if its slot has been recycled.
    // src: PC_PDB_2019 0x140023740
    static bool GetSmartPointer(ActorHandle& handle, NiPointer<T>& pointer)
    {
        if (handle.iBits) {
            const unsigned int index = handle.iBits & indexMask;
            const unsigned int age = handle.iBits & ageMask;
            ActorHandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            pointer = static_cast<T*>(entry.reference);
            if (!Valid(entry, pointer, index, age)) {
                handle.iBits = 0;
                pointer = 0;
            }
        } else {
            pointer = 0;
        }
        return pointer != 0;
    }
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;



// These fields are not yet exposed by the shared headers.
static inline ActorValue::AVType GetValueType(const ActorValueInfo* info)
{
    return *reinterpret_cast<const ActorValue::AVType*>(reinterpret_cast<const unsigned char*>(info) + 0x170);
}

namespace BGSBodyPartDefs {
enum LIMB_ENUM { kNone = -1, kTorso = 0 };
}

class BGSBodyPart {
public:
    enum Flag { kExplodable = 8, kChanceIsAbsolute = 64 };

    ActorValueInfo* Condition() const
    {
        return *reinterpret_cast<ActorValueInfo* const*>(reinterpret_cast<const unsigned char*>(this) + 0x100);
    }
    unsigned char Flags() const { return reinterpret_cast<const unsigned char*>(this)[0x114]; }
    unsigned char ExplosionChance() const { return reinterpret_cast<const unsigned char*>(this)[0x118]; }
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM limb) const;
};

class CombatFormulas {
public:
    static void CheckDismemberOrExplode(Actor* target, const BGSObjectInstanceT<TESObjectWEAP>& weapon,
        int chance, int, int, bool absolute, float scale, bool& dismember, bool& explode);
};

// The shared Actor and TESObjectREFR declarations lack these members.
// src: PC_PDB_2019 Actor::GetBodyPartData
extern "C" BGSBodyPartData* Actor_GetBodyPartData_(const Actor* target);
// src: PC_PDB_2019 Actor::DifficultyLevelAdjustHealthModifier
extern "C" float Actor_DifficultyLevelAdjustHealthModifier_(Actor* target, float damage);
// src: PC_PDB_2019 TESObjectREFR::pPlayerRefr
extern "C" TESObjectREFR* TESObjectREFR_pPlayerRefr_;

namespace {
// The shared virtual declarations lack signatures for these two slots.
bool IsInvulnerable(const MagicTarget* target)
{
    typedef bool (*Query)(const MagicTarget*);
    return (*reinterpret_cast<const Query* const*>(target))[4](target);
}

Actor* AsActor(TESForm* form)
{
    return form->cFormType == 0x41 ? static_cast<Actor*>(form) : 0;
}

bool IsDead(const Actor* actor)
{
    typedef bool (*Query)(const Actor*, bool);
    return (*reinterpret_cast<const Query* const*>(actor))[192](actor, false);
}
}

class BGSAttackData;
class SpellItem;
class TESAmmo;
class VATSCommand;

static inline const ActorValueInfo& BloodyMess() { return *ActorValue::QInstance().pBLOODY_MESS; }

// src: PC_PDB_2019 HitData
class HitData {
    enum Flag { kFatal = 0x20, kDismember = 0x40, kExplode = 0x80, kCripple = 0x100 };
    bool SkipOutcome() const { return (uiFlags >> 14) & 1; }

    __declspec(align(16)) unsigned char ImpactData[0x40];   // DamageImpactData
    ActorHandle hAggressor;
    ActorHandle hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSourceRef;
    NiPointer<BGSAttackData> spAttackData;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    SpellItem* pCriticalEffect;
    SpellItem* pHitEffect;
    VATSCommand* spVATSCommand;   // BSTSmartPointer storage
    const TESAmmo* pAmmo;
    void* pDamageTypesA;
    float fHealthDamage;
    float fTotalDamage;
    float fPhysicalDamage;
    float fTargetedLimbDamage;
    float fPercentBlocked;
    float fResistedPhysicalDamage;
    float fResistedTypedDamage;
    unsigned int eStagger;
    float fSneakAttackBonus;
    float fBonusHealthDamageMult;
    float fPushBack;
    float fReflectedDamage;
    float fCriticalDamageMult;
    unsigned int uiFlags;
    unsigned int EquipIndex;
    unsigned int uiMaterial;
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;

    void DetermineOutcome();
};

static_assert(sizeof(HitData) == 0xe0, "HitData size");
static_assert(sizeof(ActorHandleEntry) == 16, "Handle table stride");

// src: PC_PDB_2019 0x140fc17e0
void HitData::DetermineOutcome()
{
    // The target lookup leaves the recorded hit handle unchanged.
    const ActorHandle targetHandle = hTarget;
    NiPointer<Actor> sptarget;
    ActorHandleManager::GetSmartPointer(targetHandle, sptarget);
    if (!sptarget || !AsActor(sptarget) || SkipOutcome() || IsInvulnerable(sptarget))
        return;

    bool absolute = false;
    bool alwaysExplode = false;
    int chance = 0;

    if (eDamageLimb != BGSBodyPartDefs::kNone) {
        BGSBodyPartData* parts = Actor_GetBodyPartData_(sptarget);
        if (parts) {
            BGSBodyPart* part = parts->GetBodyPart(eDamageLimb);
            if (part) {
                const unsigned char flags = part->Flags();
                if (flags & BGSBodyPart::kExplodable) {
                    chance = part->ExplosionChance();
                    absolute = (flags & BGSBodyPart::kChanceIsAbsolute) != 0;
                    alwaysExplode = absolute && chance >= 100;
                }
                ActorValueInfo* condition = part->Condition();
                if (condition && GetValueType(condition) == static_cast<ActorValue::AVType>(5)) {
                    const float value = sptarget->GetActorValue(*condition);
                    if (value > 0.0f && !(value - fTargetedLimbDamage > 0.0f))
                        uiFlags |= kCripple;
                }
            }
        }
    }

    const ActorValueInfo& healthInfo = *ActorValue::QInstance().pHEALTH;
    const float health = sptarget->GetActorValue(healthInfo);
    NiPointer<Actor> spaggressor;
    ActorHandleManager::GetSmartPointer(hAggressor, spaggressor);

    const float damage =
        sptarget == TESObjectREFR_pPlayerRefr_ || (spaggressor && spaggressor == TESObjectREFR_pPlayerRefr_)
            ? Actor_DifficultyLevelAdjustHealthModifier_(sptarget, fHealthDamage)
            : fHealthDamage;

    // A positive remainder still requires an explicit death check.
    if (!(health - damage > 0.0f) || IsDead(sptarget)) {
        uiFlags |= kFatal;
        // Torso hits need Bloody Mess unless the explosion is guaranteed.
        if (eDamageLimb != BGSBodyPartDefs::kNone &&
            (alwaysExplode || eDamageLimb != BGSBodyPartDefs::kTorso ||
             (spaggressor && spaggressor->GetActorValue(BloodyMess()) > 0.0f))) {
            bool bdismember = false;
            bool bexplode = alwaysExplode;
            if (!alwaysExplode)
                CombatFormulas::CheckDismemberOrExplode(
                    sptarget, Weapon, chance, 0, 0, absolute, 1.0f, bdismember, bexplode);
            if (bdismember)
                uiFlags |= kDismember;
            if (bexplode)
                uiFlags |= kExplode;
        }
    }
}
}   // namespace ns_HitData_DetermineOutcome

// @f4 0x140fc2110  game/ai/combat/HitData.cpp:681
namespace ns_HitData_lambda_86cde355_operator_call {
class ActorValueInfo;
class BGSDamageType;
class SpellItem;
class TBO_InstanceData {
public:
  struct Methods {
    void (*destroy)(TBO_InstanceData *, unsigned);
  } *methods;
  long refs;
  void release() {
    if (!_InterlockedDecrement(&refs))
      methods->destroy(this, 1);
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x12];
  unsigned char formType;
};
class ActorValue {
public:
  char actorValues[0xa8];
  ActorValueInfo *damageResist;
};
class BGSDamageType : public TESForm {
public:
  ActorValueInfo *pResistance;
  SpellItem *pSpell;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    if (spInstanceData)
      spInstanceData->release();
  }
};
struct ActorValueOwner {
  struct Methods {
    void *other;
    float (*GetActorValue)(ActorValueOwner *, const ActorValueInfo &);
  } *methods;
};
class MagicCaster {
public:
  virtual void Reserved0();
  virtual void Update();
  virtual bool CastSpellImmediate(SpellItem *, bool, TESForm *, float, bool,
                                  float, class Actor *);
};
class Actor : public TESForm {
public:
  struct Methods {
    void *other[124];
    MagicCaster *(*GetMagicCaster)(Actor *, unsigned);
  };
  char actorData[0x38];
  ActorValueOwner avOwner;
  MagicCaster *GetMagicCaster(unsigned source) {
    return (*reinterpret_cast<Methods **>(this))->GetMagicCaster(this, source);
  }
};
class HitData {
public:
  char head[0x58];
  char Weapon[0x10];
  char pad[0x20];
  void *pDamageTypesA;
  float fHealthDamage;
  float fTotalDamage;
  float fPhysicalDamage;
  float fTargetedLimbDamage;
  float fPercentBlocked;
  float fResistedPhysicalDamage;
  float fResistedTypedDamage;
  char pad2[0x18];
  unsigned uiFlags;
  bool TestFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
};
extern bool Actor_IsImmune(Actor *self, const BGSDamageType &arDamageType);
extern float CombatFormulas_CalcResistedPercentage(const ActorValueInfo &arResistance, float afDamage,
                           float afResistancePoints);
extern void *operator_new(unsigned __int64 aSize);
extern void BGSTypedFormValuePair_SetFormValueFloat(void *&arpPairs, const TESForm *apForm, float afValue);
extern bool BGSEntryPoint_HandleEntryPoint(int arg0, Actor *arg1, ...);
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
extern void BSTArrayHeapAllocator_ctor(void *);
extern void BSTArrayBase_ctor(void *);
extern const float real_3f800000;

struct lambda_86cde3556b99907f66e79f12c3ac3a61 {
  Actor *&apTarget;
  const float &fMult;
  HitData *pHitData;
  Actor *&apAggressor;
  int operator()(TESForm *apForm, unsigned auiValue) const;
};

// src: PC_PDB_2019 0x140fc2110
int lambda_86cde3556b99907f66e79f12c3ac3a61::operator()(TESForm *apForm,
                                                         unsigned auiValue) const {
  if (apForm && auiValue && apForm->formType == 0xc) {
    BGSDamageType *damageType = static_cast<BGSDamageType *>(apForm);
    if (!apTarget || !Actor_IsImmune(apTarget, *damageType)) {
      float one = real_3f800000;
      float damage = static_cast<float>(auiValue) * fMult;
      float ftypedDamage = damage;
      ActorValueInfo *resist = damageType->pResistance;
      if (resist) {
        float percent =
            apTarget ? CombatFormulas_CalcResistedPercentage(*resist, ftypedDamage,
                                     apTarget->avOwner.methods->GetActorValue(
                                         &apTarget->avOwner, *resist))
                     : one;
        ftypedDamage *= percent;
        pHitData->fResistedTypedDamage += damage - ftypedDamage;
        if (damage > 0.0f) {
          if (!pHitData->pDamageTypesA) {
            void *block = operator_new(0x18);
            void *array;
            if (block) {
              BSTArrayHeapAllocator_ctor(block);
              BSTArrayBase_ctor(static_cast<char *>(block) + 0x10);
              array = block;
            } else {
              array = 0;
            }
            pHitData->pDamageTypesA = array;
          }
          BGSTypedFormValuePair_SetFormValueFloat(pHitData->pDamageTypesA, apForm, damage);
        }
      }
      BGSObjectInstance targetInstance(apTarget, 0);
      BGSObjectInstance aggressorInstance(apAggressor, 0);
      BGSObjectInstance damageTypeInstance(apForm, 0);
      if (apAggressor)
        BGSEntryPoint_HandleEntryPoint(0x5d, apAggressor, pHitData->Weapon, &damageTypeInstance,
                      &targetInstance, &ftypedDamage);
      BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::MOD_TYPED_INCOMING_DAMAGE, apTarget, &aggressorInstance, pHitData->Weapon,
                    &damageTypeInstance, &ftypedDamage);
      if (pHitData->TestFlag(19))
        BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::MOD_RICOCHET_DAMAGE, apTarget, &aggressorInstance, pHitData->Weapon,
                      &ftypedDamage);
      if (ftypedDamage > 0.0f) {
        pHitData->fHealthDamage += ftypedDamage;
        if (resist == BSTSingletonImplicit_ActorValue_QInstance().damageResist)
          pHitData->fPhysicalDamage += ftypedDamage;
        if (damageType->pSpell && !pHitData->TestFlag(13) &&
            !pHitData->TestFlag(14)) {
          MagicCaster *mc = apAggressor ? apAggressor->GetMagicCaster(3) : apTarget->GetMagicCaster(3);
          mc->CastSpellImmediate(
              damageType->pSpell, false, apTarget, one, false, 0.0f, 0);
        }
      }
    }
  }
  return 1;
}
}   // namespace ns_HitData_lambda_86cde355_operator_call
