// Functions of game/ai/AIProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <limits.h>
#include <stddef.h>
#include "enums/BSContainer.h"

// @f4 0x140e290b0  game/ai/AIProcess.cpp:2700
// Elapsed time since the stored start hour (+0x48), wrapping past midnight (real_41c00000 hours), scaled by
// real_45610000 over the value of global 0x3a (TESForm_GetFormByNumericID; value at +0x30). The current hour comes from the
// calendar in BSTSingletonSDMBase_pinstanceS_Calendar (Calendar_GetHour). Real names unknown.

extern const float real_41c00000;   // hours per day
extern const float real_45610000;   // scale numerator

struct Global
{
    char unk00[0x30];
    float value;   // 30
};

Global* TESForm_GetFormByNumericID(uint32_t index);

struct Calendar;
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
float Calendar_GetHour(Calendar* calendar);

struct Timer
{
    float GetElapsed() const;

    char unk00[0x48];
    float startHour;   // 48
};

float Timer::GetElapsed() const
{
    Global* global = TESForm_GetFormByNumericID(0x3a);
    float now = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
    if (now < startHour)
        now += real_41c00000;
    return (real_45610000 / global->value) * (now - startHour);
}

// @f4 0x140e33a70  game/ai/AIProcess.cpp:3214
struct Heap;
extern Heap MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(Heap *, unsigned *);
void *MemoryManager_Allocate(Heap *, size_t, unsigned, bool);

static inline void *allocate(size_t size) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

class TESFileArray;
struct TESForm {
  void **methods;
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  unsigned short gameFlags;
  enum FormKind { ArmorForm = 29, WeaponForm = 43, AmmoForm = 44 };
  unsigned char formType;
  int type() const { return formType; }
};
struct TESObjectARMO : TESForm {
  char armorData[0x2a4 - sizeof(TESForm)];
  unsigned short rating;
};
struct TESObjectWEAP : TESForm {
  char weaponData[0x2cf - sizeof(TESForm)];
  enum Kind : signed char {
    None = -1,
    HandToHand,
    OneHandSword,
    OneHandDagger,
    OneHandAxe,
    OneHandMace,
    TwoHandSword,
    TwoHandAxe,
    Bow,
    Staff,
    Gun
  };
  Kind weaponType;
};

struct TESAmmo : TESForm {};
struct BGSInventoryItem {
  TESForm *object;
  void *stacks;
  unsigned SumStackCounts();
};
enum PackageObjectType {
  Armor = 2,
  AnyWeapon = 11,
  Clothing = 16,
  Wearable = 17,
  MeleeWeapons = 19,
  RangedWeapons = 20
};
struct ObjectHandle {
  unsigned value;
  ObjectHandle &operator=(const ObjectHandle &other) {
    value = other.value;
    return *this;
  }
};
struct FoundItem {
  ObjectHandle owner;
  TESForm *object;
  unsigned count, limit;
  void *extra;
  int type;
  unsigned short flags;
  FoundItem() {
    extra = 0;
    owner.value = 0;
    object = 0;
    flags = 0;
    type = -1;
    count = 0;
    limit = INT_MAX;
  }
  static void *operator new(size_t n) { return allocate(n); }
};
struct FoundItemList {
  FoundItem *item;
  FoundItemList *next;
  FoundItemList(FoundItem *value) : item(value), next(0) {}
  static void *operator new(size_t n) { return allocate(n); }
};
struct InventoryQuery {
  FoundItemList *results;
  PackageObjectType category;
  ObjectHandle owner;
};
unsigned BuildMultiTargetObjectListFunctor_operator_call(InventoryQuery &query, BGSInventoryItem &arItem) {
  TESForm *object = arItem.object;
  if (object) {
    int kind = arItem.object->type();
    TESObjectARMO *armor =
        kind == TESForm::ArmorForm ? static_cast<TESObjectARMO *>(object) : 0;
    TESObjectWEAP *weapon =
        kind == TESForm::WeaponForm ? static_cast<TESObjectWEAP *>(object) : 0;
    TESAmmo *ammo =
        kind == TESForm::AmmoForm ? static_cast<TESAmmo *>(object) : 0;
    bool matches = false;
    switch (query.category) {
    case AnyWeapon:
      matches = weapon != 0;
      break;
    case RangedWeapons:
      if (weapon) {
        switch (weapon->weaponType) {
        case TESObjectWEAP::Bow:
        case TESObjectWEAP::Staff:
        case TESObjectWEAP::Gun:
          matches = true;
          break;
        }
      }
      break;
    case MeleeWeapons:
      if (weapon && static_cast<unsigned>(weapon->weaponType + 1) <= 7u)
        matches = true;
      break;
    case Wearable:
      matches = ammo || armor || weapon;
      break;
    case Armor:
      matches = armor && static_cast<float>(armor->rating) > 0.f;
      break;
    case Clothing:
      matches = armor && static_cast<float>(armor->rating) == 0.f;
      break;
    }
    if (matches) {
      FoundItem *result = new FoundItem();
      result->object = arItem.object;
      result->count = arItem.SumStackCounts();
      result->owner = query.owner;
      result->type = 2;
      FoundItemList &head = *query.results;
      if (head.item) {
        FoundItemList *node = new FoundItemList(head.item);
        node->next = head.next;
        head.next = node;
      }
      head.item = result;
    }
  }
  return BSContainer::Continue;
}
