// Functions of game/interface/PipboyInventoryData in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <stdint.h>
#include <math.h>
#include <new>
#include <cmath>
#include "types/ExtraDataList.h"

// @f4 0x140c0ac70  game/interface/PipboyInventoryData.cpp:334
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PipboyInventoryUtils_FillDamageTypeInfo {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;
class Actor;
class TESAmmo;
class EnchantmentItem;
class ActorValueInfo;
class ExtraDataList;
// src: PDB 1.10.155 (struct template with its two members)
template <class TupleKey, class TupleValue> struct BSTTuple {
  TupleKey First;
  TupleValue Second;
};
// src: PDB 1.10.155 (struct template over the heap allocator and base, its begin and end accessors)
template <class TElement> struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
  TElement *begin() const { return !size ? 0 : static_cast<TElement *>(data); }
  TElement *end() const { return !size ? 0 : static_cast<TElement *>(data) + size; }
};
extern bool BSTArrayBase_InsertUninitialized(BSTArrayBase *, void *, void *, unsigned, unsigned,
                          unsigned);
// src: PDB 1.10.155 (class template, the scrap allocator base at +0x0 and the element-count base at +0x18)
template <class TElement> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  void AddDamage(unsigned key, const float &damage) {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if (key == static_cast<TElement *>(data)[i].First)
        index = i;
    if (index != ~0u)
      static_cast<TElement *>(data)[index].Second += damage;
  }
};
typedef BSScrapArray<BSTTuple<unsigned, float>> DamageValues;
// src: PDB 1.10.155 (class, its destructor and the form-type byte at +0x1a)
class TESForm {
public:
  virtual ~TESForm();
  uint8_t unknown008[0x12];
  unsigned char cFormType;
};
// src: PDB 1.10.155 (class, base)
class BGSExplosion : public TESForm {};
// src: PDB 1.10.155 (struct, member pExplosionType at +0x28; the rest is one offset-named gap)
struct BGSProjectileData {
  uint8_t unknown000[0x28];
  BGSExplosion *pExplosionType;
};
// src: PDB 1.10.155 (class, member Data at +0xc0, GetExplosion)
class BGSProjectile {
public:
  uint8_t unknown000[0xc0];
  BGSProjectileData Data;
  BGSExplosion *GetExplosion() const { return Data.pExplosionType; }
};
// src: PDB 1.10.155 (class, its virtual functions in slot order, the reference count at +0x8)
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  virtual class BGSKeywordForm *GetKeywordData() const;
  virtual void DeleteKeywordData();
  virtual void CreateKeywordData();
  virtual class BGSBlockBashData *GetBlockBashData() const;
  virtual void DeleteBlockBashData();
  virtual void CreateBlockBashData();
  virtual ItemArray<EnchantmentItem *> *GetEnchantmentArray() const;
  unsigned int uiRefCount;
};
// src: PDB 1.10.155 (class, nested RangedData and InstanceData with their members at +0x68, +0x98 and +0xb0 in
// the instance data, nested Data, member WeaponData at +0x198, GetBaseInstanceData in slot 87 (offset +0x2b8,
// the eighty-six slots before it are the offset-named gaps) and GetOverrideProjectile with its parameter)
class TESObjectWEAP : public TESForm {
public:
  struct RangedData {
    BGSProjectile *pOverrideProjectile;
    uint8_t unknown008[0x28];
  };
  struct InstanceData : public TBO_InstanceData {
    uint8_t unknown010[0x58];
    TESAmmo *pAmmo;
    uint8_t unknown070[0x28];
    RangedData *pRangedData;
    uint8_t unknown0a0[0x10];
    ItemArray<BSTTuple<TESForm *, unsigned>> *pDamageTypesA;
  };
  struct Data : public InstanceData {};
  virtual void gap008();
  virtual void gap010();
  virtual void gap018();
  virtual void gap020();
  virtual void gap028();
  virtual void gap030();
  virtual void gap038();
  virtual void gap040();
  virtual void gap048();
  virtual void gap050();
  virtual void gap058();
  virtual void gap060();
  virtual void gap068();
  virtual void gap070();
  virtual void gap078();
  virtual void gap080();
  virtual void gap088();
  virtual void gap090();
  virtual void gap098();
  virtual void gap0a0();
  virtual void gap0a8();
  virtual void gap0b0();
  virtual void gap0b8();
  virtual void gap0c0();
  virtual void gap0c8();
  virtual void gap0d0();
  virtual void gap0d8();
  virtual void gap0e0();
  virtual void gap0e8();
  virtual void gap0f0();
  virtual void gap0f8();
  virtual void gap100();
  virtual void gap108();
  virtual void gap110();
  virtual void gap118();
  virtual void gap120();
  virtual void gap128();
  virtual void gap130();
  virtual void gap138();
  virtual void gap140();
  virtual void gap148();
  virtual void gap150();
  virtual void gap158();
  virtual void gap160();
  virtual void gap168();
  virtual void gap170();
  virtual void gap178();
  virtual void gap180();
  virtual void gap188();
  virtual void gap190();
  virtual void gap198();
  virtual void gap1a0();
  virtual void gap1a8();
  virtual void gap1b0();
  virtual void gap1b8();
  virtual void gap1c0();
  virtual void gap1c8();
  virtual void gap1d0();
  virtual void gap1d8();
  virtual void gap1e0();
  virtual void gap1e8();
  virtual void gap1f0();
  virtual void gap1f8();
  virtual void gap200();
  virtual void gap208();
  virtual void gap210();
  virtual void gap218();
  virtual void gap220();
  virtual void gap228();
  virtual void gap230();
  virtual void gap238();
  virtual void gap240();
  virtual void gap248();
  virtual void gap250();
  virtual void gap258();
  virtual void gap260();
  virtual void gap268();
  virtual void gap270();
  virtual void gap278();
  virtual void gap280();
  virtual void gap288();
  virtual void gap290();
  virtual void gap298();
  virtual void gap2a0();
  virtual void gap2a8();
  virtual void gap2b0();
  virtual const InstanceData *GetBaseInstanceData() const;
  BGSProjectile *GetOverrideProjectile(const InstanceData *apData) const {
    if (apData && apData->pRangedData)
      return apData->pRangedData->pOverrideProjectile;
    if (WeaponData.pRangedData)
      return WeaponData.pRangedData->pOverrideProjectile;
    return 0;
  }
  uint8_t unknown020[0x178];
  Data WeaponData;
};
// src: PDB 1.10.155 (class, its virtual destructor and the enchantment member at +0x8)
class TESEnchantableForm {
public:
  virtual ~TESEnchantableForm();
  EnchantmentItem *pFormEnchanting;
};
// src: PDB 1.10.155 (class, the nested Stack class with the extra-data member at +0x18, and the object member at +0x0)
class BGSInventoryItem {
public:
  class Stack {
  public:
    uint8_t unknown000[0x18];
    ExtraDataList *spExtra;
  };
  TESForm *pObject;
};
// src: PDB 1.10.155 (class, its object and instance-data members, its constructor and its destructor)
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *previous = spInstanceData;
    if (previous && !_InterlockedDecrement(reinterpret_cast<long *>(&previous->uiRefCount)))
      delete previous;
  }
};
// src: PDB 1.10.155 (class, base)
class Actor : public TESForm {};
// src: PDB 1.10.155 (class, the damage-resistance member at +0xa8; the rest is one offset-named gap)
class ActorValue {
public:
  uint8_t unknown000[0xa8];
  ActorValueInfo *pDAMAGE_RESISTANCE;
};
// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};
// src: PDB 1.10.155 (class, base)
class PlayerCharacter : public Actor {};
extern NiPointer<PlayerCharacter> pPlayer; // the player
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance(); // BSTSingletonImplicit<ActorValue>::QInstance
extern TESObjectWEAP::InstanceData *ExtraDataList_GetInstanceData(const ExtraDataList *); // ExtraDataList::GetInstanceData
extern float ExtraDataList_GetHealthPerc(const ExtraDataList *); // ExtraDataList::GetHealthPerc
extern float CombatFormulas_GetWeaponDisplayDamage(const BGSObjectInstance &, const TESAmmo *, // CombatFormulas::GetWeaponDisplayDamage
                           float);
extern unsigned InventoryUserUIUtils_GetNumDamagePositions(); // InventoryUserUIUtils::GetNumDamagePositions
extern unsigned InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo(const ActorValueInfo &); // InventoryUserUIUtils::GetDamageTypePosition
extern bool BGSEntryPoint_HandleEntryPoint(int, Actor *, ...); // BGSEntryPoint::HandleEntryPoint
extern EnchantmentItem *ExtraDataList_GetEnchantment(const ExtraDataList *); // ExtraDataList::GetEnchantment
// src: PDB 1.10.155 (the damage-type lambda's captures in their order: the weapon instance, the multiplier, the damage and the damage values)
struct VisitDamage {
  BGSObjectInstance &weapon;
  float &multiplier;
  float &damage;
  DamageValues &values;
};
// src: PDB 1.10.155 (the enchantment lambda's single capture)
struct VisitEnchantment {
  DamageValues &values;
};
extern int PipboyInventoryData_lambda_fd9100b3_operator_call(const VisitDamage &, TESForm *, unsigned); // the damage-type lambda call operator
extern int PipboyInventoryData_lambda_ecc0a0cc_operator_call(const VisitEnchantment &, EnchantmentItem *); // EnchantmentVisitor::operator()

namespace PipboyInventoryUtils {
// src: PC_PDB_2019 0x140c0ac70
void FillDamageTypeInfo(const BGSInventoryItem &arItem,
                        const BGSInventoryItem::Stack *apStack,
                        DamageValues &aDamageValuesPerType) {
  TESObjectWEAP *weapon = static_cast<TESObjectWEAP *>(arItem.pObject); // the item's weapon form
  if (!weapon || weapon->cFormType != 0x2b)
    return;
  TESObjectWEAP::InstanceData *data = apStack ? ExtraDataList_GetInstanceData(apStack->spExtra) : 0; // the stack instance data
  if (!data)
    data = const_cast<TESObjectWEAP::InstanceData *>(weapon->GetBaseInstanceData());
  BGSObjectInstance weapInstance(weapon, data);
  TESAmmo *ammo = // Q14: the ammo to display damage for, kept for the bytes (the PDB lists no such local); 1113 B with it (exact), 1113 B without it with 533 bytes differing
      weapInstance.spInstanceData
          ? static_cast<TESObjectWEAP::InstanceData *>(weapInstance.spInstanceData)->pAmmo
          : static_cast<TESObjectWEAP *>(weapInstance.pObject)->WeaponData.pAmmo;
  float fdamage = CombatFormulas_GetWeaponDisplayDamage(
      weapInstance, ammo,
      apStack ? ExtraDataList_GetHealthPerc(apStack->spExtra) : 1.0f);
  if (InventoryUserUIUtils_GetNumDamagePositions()) {
    unsigned key = 1;
    do {
      unsigned index = ~0u;
      if (!aDamageValuesPerType.size)
        index = 0;
      else {
        int low = 0, high = aDamageValuesPerType.size - 1;
        while (low <= high && index == ~0u) {
          unsigned mid = low + ((high - low) >> 1);
          if (key <= static_cast<BSTTuple<unsigned, float> *>(aDamageValuesPerType.data)[mid].First) {
            if (static_cast<BSTTuple<unsigned, float> *>(aDamageValuesPerType.data)[mid].First > key)
              high = mid - 1;
            else
              index = mid;
          } else
            low = mid + 1;
        }
        if (index == ~0u)
          index = low;
      }
      if (index != ~0u) {
        bool added;
        {
          BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&aDamageValuesPerType);
          added = BSTArrayBase_InsertUninitialized(&aDamageValuesPerType, &functor,
                                aDamageValuesPerType.data,
                                aDamageValuesPerType.capacity, index,
                                sizeof(BSTTuple<unsigned, float>));
        }
        if (added) {
          BSTTuple<unsigned, float> *dest = static_cast<BSTTuple<unsigned, float> *>(aDamageValuesPerType.data) + index;
          if (dest) {
            dest->First = key;
            dest->Second = 0.0f;
          }
        }
      }
    } while (++key - 1 < InventoryUserUIUtils_GetNumDamagePositions());
  }
  if (fabsf(fdamage) > 0.0001f)
    aDamageValuesPerType.AddDamage(
        InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo(*BSTSingletonImplicit_ActorValue_QInstance().pDAMAGE_RESISTANCE), fdamage);
  if (data) {
    float generalDamageMult = 1.0f;
    BGSObjectInstance playerInstance(pPlayer, 0);
    BGSEntryPoint_HandleEntryPoint(0x23, pPlayer, &weapInstance, 0, &generalDamageMult);
    VisitDamage visit = {weapInstance, generalDamageMult, fdamage, // Q14: the damage-type visit captures, kept for the bytes (the PDB lists no such local); 1113 B with it (exact), 1112 B without it with 537 bytes differing
                         aDamageValuesPerType};
    auto types = data->pDamageTypesA; // the damage-type array
    if (types) {
      for (auto it = types->begin(), end = types->end(); it != end; ++it)
        if (!PipboyInventoryData_lambda_fd9100b3_operator_call(visit, it->First, it->Second))
          break;
    }
  }
  VisitEnchantment forEachEnchantment = {aDamageValuesPerType};
  const ExtraDataList *extra = apStack ? apStack->spExtra : 0; // the stack extra data
  TESObjectWEAP::InstanceData *enchantData = data; // the instance data for the enchantments
  TESEnchantableForm *form = dynamic_cast<TESEnchantableForm *>(weapInstance.pObject); // the weapon as an enchantable form
  if (form) {
    if (!enchantData && extra)
      enchantData = ExtraDataList_GetInstanceData(extra);
    if (enchantData) {
      auto enchants = enchantData->GetEnchantmentArray();
      if (enchants)
        for (auto it = enchants->begin(), end = enchants->end(); it != end;
             ++it)
          if (PipboyInventoryData_lambda_ecc0a0cc_operator_call(forEachEnchantment, *it) != 1)
            break;
    }
    EnchantmentItem *enchantment = form->pFormEnchanting; // the weapon enchantment
    if (!enchantment && extra)
      enchantment = ExtraDataList_GetEnchantment(extra);
    PipboyInventoryData_lambda_ecc0a0cc_operator_call(forEachEnchantment, enchantment);
  }
  const BGSProjectile *projectile = weapon->GetOverrideProjectile(data); // the override projectile
  TESForm *explosion = projectile ? projectile->GetExplosion() : 0; // the projectile explosion type
  if (explosion) {
    form = dynamic_cast<TESEnchantableForm *>(explosion);
    if (form)
      PipboyInventoryData_lambda_ecc0a0cc_operator_call(forEachEnchantment, form->pFormEnchanting);
  }
}
} // namespace PipboyInventoryUtils
}   // namespace ns_PipboyInventoryUtils_FillDamageTypeInfo
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140c0b0d0  game/interface/PipboyInventoryData.cpp:445
namespace ns_PipboyInventoryUtils_FillResistTypeInfo {
class TESForm;
class ActorValueInfo;
template <class K, class V> struct BSTTuple {
  K key;
  V value;
};
template <class T> struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *begin() const { return !size ? 0 : static_cast<T *>(data); }
  T *end() const { return !size ? 0 : static_cast<T *>(data) + size; }
};
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[];
extern bool BSTArrayBase_InsertUninitialized(BSTArrayBase *, void *, void *, unsigned, unsigned, unsigned) throw();
template <class T> class BSScrapArray {
public:
  void *heap;
  T *data;
  unsigned capacity;
  unsigned allocatorState;
  BSTArrayBase base;
  struct Functor {
    const void *vtable;
    BSScrapArray *allocator;
  };
  __forceinline void InsertSorted(const T &entry) {
    unsigned index = ~0u;
    if (!base.size)
      index = 0;
    else {
      int low = 0, high = base.size - 1;
      while (low <= high && index == ~0u) {
        unsigned mid = low + ((high - low) >> 1);
        if (entry.key <= data[mid].key) {
          if (data[mid].key > entry.key)
            high = mid - 1;
          else
            index = mid;
        } else
          low = mid + 1;
      }
      if (index == ~0u)
        index = low;
    }
    if (index != ~0u) {
      bool added;
      {
        Functor functor = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
        added = BSTArrayBase_InsertUninitialized(&base, &functor, data, capacity, index, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
      }
      if (added) {
        T *dest = data + index;
        if (dest) {
          dest->key = entry.key;
          dest->value = entry.value;
        }
      }
    }
  }
  void AddDamage(unsigned key, const float &damage) {
    unsigned index = ~0u;
    for (unsigned i = 0; i < base.size && index == ~0u; ++i)
      if (key == data[i].key)
        index = i;
    if (index != ~0u)
      data[index].value += damage;
  }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refs;
  char flags[0x24];
  ItemArray<BSTTuple<TESForm *, unsigned>> *pDamageTypesA;
  char attributes[0x1c];
  unsigned short usRating;
};
class TESForm {
public:
  struct Methods {
    void *slots[87];
    TBO_InstanceData *(*getData)(const TESForm *);
  } *methods;
  char formInfo[0x12];
  unsigned char formType;
};
class TESObjectARMO : public TESForm {
public:
  char armorInfo[0x284];
  unsigned short usRating;
};
class BGSInventoryItem {
public:
  class Stack {
  public:
    char link[0x18];
    ExtraDataList *spExtra;
  };
  TESObjectARMO *pObject;
  Stack *spStackData;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *p = spInstanceData;
    if (p && !_InterlockedDecrement(&p->refs))
      delete p;
  }
};
class ActorValue {
public:
  char beforeArmorPerks[0x38];
  ActorValueInfo *pARMOR_PERKS;
  char beforeDamageResistance[0x68];
  ActorValueInfo *pDAMAGE_RESISTANCE;
};
class Actor {
public:
  char referenceData[0x58];
  struct Owner {
    virtual ~Owner();
    virtual float get(ActorValueInfo *);
  } values;
};
extern Actor *pPlayer_2;
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
extern TBO_InstanceData *ExtraDataList_GetInstanceData(const ExtraDataList *);
extern unsigned InventoryUserUIUtils_GetNumDamagePositions();

extern float ExtraDataList_GetHealthPerc(const ExtraDataList *);
extern float GamePlayFormulas_CalculateItemHealthArmorBonus(float, const TESObjectARMO *, const TBO_InstanceData *);
extern bool BGSEntryPoint_HandleEntryPoint(int, Actor *, ...);
extern unsigned InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo(const ActorValueInfo &);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[];

typedef BSTTuple<unsigned, float> Resistance;
typedef BSScrapArray<Resistance> ResistArray;
struct VisitResistance {
  float &rating;
  float &scale;
  ResistArray &resistances;
};
extern int PipboyInventoryData_lambda_c82a2352_operator_call(const VisitResistance *, TESForm *, unsigned);
struct ScrapFunctor {
  const void *table;
  void *allocator;
  ~ScrapFunctor() { table = BSTArrayBase_IAllocatorFunctor_vftable; }
};

namespace PipboyInventoryUtils {
// src: PC_PDB_2019 0x140c0b0d0
void FillResistTypeInfo(const BGSInventoryItem &arItem, const BGSInventoryItem::Stack *apStack,
                        ResistArray &aResistValuesPerType, float aScale) {
  TESObjectARMO *armor = arItem.pObject;
  if (!armor || armor->formType != 0x1d)
    return;
  TBO_InstanceData *data = apStack ? ExtraDataList_GetInstanceData(apStack->spExtra) : 0;
  if (!data)
    data = armor->methods->getData(armor);
  BGSObjectInstance instance(armor, data);
  float farmorRating = -1;
  Actor *player = pPlayer_2;
  ActorValueInfo *perks = BSTSingletonImplicit_ActorValue_QInstance().pARMOR_PERKS;
  float multiplier = player->values.get(perks);
  if (multiplier == 0)
    multiplier = 1;
  if (!aResistValuesPerType.base.size && InventoryUserUIUtils_GetNumDamagePositions()) {
    unsigned key = 1;
    do {
      Resistance entry = {key, 0};
      aResistValuesPerType.InsertSorted(entry);
    } while (++key - 1 < InventoryUserUIUtils_GetNumDamagePositions());
  }
  ExtraDataList *extra = arItem.spStackData->spExtra;
  float health = ExtraDataList_GetHealthPerc(extra);
  float bonus = GamePlayFormulas_CalculateItemHealthArmorBonus(health > 1 ? health : 1, armor, ExtraDataList_GetInstanceData(extra));
  float raw = ((data ? data->usRating : armor->usRating) + bonus) * multiplier;
  float rounded = static_cast<float>(static_cast<int>(raw));
  farmorRating = rounded - raw >= 0 ? rounded : rounded + 1;
  BGSEntryPoint_HandleEntryPoint(0x55, pPlayer_2, &instance, &farmorRating);
  if ((farmorRating < 0 ? -farmorRating : farmorRating) > 0.0001f) {
    unsigned key = InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo(*BSTSingletonImplicit_ActorValue_QInstance().pDAMAGE_RESISTANCE);
    unsigned index = ~0u;
    for (unsigned i = 0; i < aResistValuesPerType.base.size && index == ~0u; ++i)
      if (key == aResistValuesPerType.data[i].key)
        index = i;
    if (index != ~0u)
      aResistValuesPerType.data[index].value += farmorRating * aScale;
  }
  if (data) {
    VisitResistance visit = {farmorRating, aScale, aResistValuesPerType};
    ItemArray<BSTTuple<TESForm *, unsigned>> *types = data->pDamageTypesA;
    if (types) {
      for (auto it = types->begin(), end = types->end(); it != end; ++it)
        if (!PipboyInventoryData_lambda_c82a2352_operator_call(&visit, it->key, it->value))
          break;
    }
  }
}
} // namespace PipboyInventoryUtils
}   // namespace ns_PipboyInventoryUtils_FillResistTypeInfo
