#include "Actor.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "types/EffectItem.h"
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->BSHandleRefObject::DecRefCount();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->BSHandleRefObject::IncRefCount();
      ptr = value;
      if (old)
        old->BSHandleRefObject::DecRefCount();
    }
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.iBits) {
      unsigned index = handle.iBits & 0x1fffff;
      unsigned age = handle.iBits & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;


struct ActorHandleValue : ActorHandle {
  ActorHandleValue(unsigned bits = 0) { iBits = bits; }
  ActorHandleValue(const ActorHandleValue& value) { iBits = value.iBits; }
};
extern const ActorHandleValue BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandleValue handle;
  ActorSource(Actor *ptr, ActorHandleValue h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.iBits) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatController {
public:
  char state[0x58];
  class CombatBlackboard *pBlackboard;   // 58
  char state2[0x8];
  unsigned hAttacker, hTarget;     // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;   // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandleValue(hAttacker));
  }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandleValue(hTarget));
  }
};

class MagicItem {
public:
  struct Methods {
    void *magicItemMethods[107];
    int (*GetDelivery)(const MagicItem *) throw();
  } *methods;
  int GetDelivery() const throw() { return methods->GetDelivery(this); }
};
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  char itemState[0x30];
  class EffectItem* pEffectItem;
  MagicItem *GetMagicItem() const throw() { return methods->GetMagicItem(this); }
};


class EffectSetting {
public:
  char effectData[0xf4];
  int eDelivery;
};
extern float fMagicUnitsPerFoot_uValue_str;
struct TargetFilter;
extern bool CombatMagicCaster_lambda_f3c0c492_operator_call(const TargetFilter*, Actor*, Actor*) throw();
extern ActorHandleValue CombatMagicCaster_FindAreaEffectTarget_lambda_f3c0c492(const CombatController*, const CombatInventoryItemMagic*, const NiPoint3&, float, const TargetFilter&) throw();
struct TargetFilter {
  bool operator()(Actor* caster, Actor* target) const throw() { return CombatMagicCaster_lambda_f3c0c492_operator_call(this, caster, target); }
};
class CombatMagicCaster {
public:
  template<class Filter> static bool CheckTargetValid(const CombatController*, const CombatInventoryItemMagic*, const Filter&) throw();
};

// src: PC_PDB_2019 0x14105a940
template<> bool CombatMagicCaster::CheckTargetValid<TargetFilter>(
    const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem,
    const TargetFilter& arFunctor) throw() {
  ActorRef spattacker(apCombatController->Attacker());
  if (apMagicItem->pEffectItem->pEffectSetting->eDelivery == 0 && apMagicItem->pEffectItem->GetArea() > 0) {
    const float scale = fMagicUnitsPerFoot_uValue_str;
    float radius = apMagicItem->pEffectItem->GetArea() * scale;
    return CombatMagicCaster_FindAreaEffectTarget_lambda_f3c0c492(apCombatController, apMagicItem, spattacker.actor->data.Location, radius, arFunctor).iBits != BSUntypedPointerHandle_21_5_hNull.iBits;
  }
  ActorSource target = apMagicItem->GetMagicItem()->GetDelivery() == 0
                       ? apCombatController->Attacker() : apCombatController->Target();
  ActorRef sptarget(target);
  return sptarget.actor && arFunctor(spattacker.actor, sptarget.actor);
}
