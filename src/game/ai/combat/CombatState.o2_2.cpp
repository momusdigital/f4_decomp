// Functions of game/ai/combat/CombatState in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "shared/HandleManager.h"

// @f4 0x14108dda0  game/ai/combat/CombatState.cpp:814
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(reinterpret_cast<long *>(&value->m_uiRefCount));
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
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
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class CombatController {
public:
  char controllerState[0x68];
  ActorHandle hAttacker;
  char targetingState[0x178 - 0x6c];
  NiPointer<Actor> spCachedAttacker;
  bool IsActoraCombatTarget(Actor *) const
      throw();                      // Q14: nonthrowing during threat processing
  void AttackedBy(Actor *) throw(); // Q14: nonthrowing during threat processing
};
class CombatThreat : public NiRefObject {
public:
  char threatData[0x54 - sizeof(NiRefObject)];
  ObjectRefHandle hSource;
  void Release() { DecRefCount(); }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {}
  T *begin() const { return !size ? 0 : static_cast<T *>(data); }
  T *end() const { return !size ? 0 : static_cast<T *>(data) + size; }
  __forceinline ~BSScrapArray() throw() {
    T *p = static_cast<T *>(data);
    if (p) {
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i, ++p)
        p->~T();
      Deallocate();
      size = 0;
    }
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern const NiPoint3 NiPoint3_ZERO;
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
  Shape() : usID(0), ucType(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Flags(0) {}
};
class Capsule : public Shape {
public:
  NiPoint3 start, direction;
  float lengthSquared, radius;
  Capsule()
      : start(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z),
        direction(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z),
        lengthSquared(0), radius(0) {}
};
void CreateCapsule(Actor *, Capsule &,
                   float) throw(); // Q14: nonthrowing during threat processing
} // namespace CombatMathUtilities
class CombatThreatMap {
public:
  char singletonState[8];
  struct ThreatTable {
    char tableState[12];
    unsigned capacity, freeCount;
    unsigned Size() const { return capacity - freeCount; }
    bool Empty() const { return Size() == 0; }
  } ThreatMap;
  float FindThreats(Actor *, const CombatMathUtilities::Shape &, float, float,
                    BSScrapArray<NiPointer<CombatThreat>> &,
                    const CombatThreat *) const
      throw(); // Q14: nonthrowing during threat processing
};
extern CombatThreatMap *BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
extern float fCombatThreatMissedThreatRadius_uValue_str, fCombatThreatMissedThreatAnticipateTime_uValue_str;
class CombatState {
public:
  char state[0x18];
  CombatController *pCombatController;
  void UpdateMissedThreats();
};

// src: PC_PDB_2019 0x14108dda0
void CombatState::UpdateMissedThreats() {
  const CombatThreatMap::ThreatTable &map = BSTSingletonSDMBase_pinstanceS_CombatThreatMap->ThreatMap;
  if (map.Empty())
    return;
  ActorRef spattacker(ActorSource(pCombatController->spCachedAttacker.ptr,
                                  pCombatController->hAttacker));
  BSScrapArray<NiPointer<CombatThreat>> threatArray;
  CombatMathUtilities::Capsule attackerCapsule;
  CombatMathUtilities::CreateCapsule(spattacker.actor, attackerCapsule,
                                     fCombatThreatMissedThreatRadius_uValue_str);
  if (BSTSingletonSDMBase_pinstanceS_CombatThreatMap->FindThreats(spattacker.actor, attackerCapsule, 0,
                                 fCombatThreatMissedThreatAnticipateTime_uValue_str, threatArray, 0) > 0) {
    typedef BSTArrayIterator<NiPointer<CombatThreat>> Iter;
    for (Iter it(threatArray.begin()), last(threatArray.end()); it != last;
         ++it) {
      NiPointer<CombatThreat> &threat = *it;
      ObjectRefHandle handle = threat.ptr->hSource;
      NiPointer<TESObjectREFR> source;
      BSPointerHandleManagerInterface<TESObjectREFR,
                                      HandleManager>::GetSmartPointer(handle,
                                                                      source);
      if (source.ptr) {
        Actor *attacker = source.ptr->cFormType == 0x41
                              ? static_cast<Actor *>(source.ptr)
                              : 0;
        if (attacker && pCombatController->IsActoraCombatTarget(attacker))
          pCombatController->AttackedBy(attacker);
      }
    }
  }
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
