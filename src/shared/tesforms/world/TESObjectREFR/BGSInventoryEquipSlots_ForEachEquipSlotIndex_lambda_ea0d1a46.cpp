// Worn torch pass over the reference's equip slots: for every slot the reference
// fills, put the held item in the biped as the torch, and give it to the AI
// process when the process does not have it equipped yet.  The slot functor's
// body is inlined into the loop.
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSEquipType.h"

extern const unsigned BGSEquipIndex_DEFAULT;   // BGSEquipIndex::DEFAULT.uiIndex

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class BGSEquipIndex {
public:
  unsigned index;
  BGSEquipIndex() : index(BGSEquipIndex_DEFAULT) {}
  BGSEquipIndex(unsigned value) : index(value) {}
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
template <> class BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> {
public:
  TBO_InstanceData *pPtr;
  ~BSTSmartPointer() {
    TBO_InstanceData *old = pPtr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
};
// A form plus the instance data its current modification carries.
class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
  bool operator!=(const BGSObjectInstance &arOther) const {
    return pObject != arOther.pObject || spInstanceData.pPtr != arOther.spInstanceData.pPtr;
  }
};
class TESObjectLIGH;
// One entry of a race's equip slot table: the slot and the bone data it drives.
struct EquipSlotData {
  const BGSEquipSlot *pSlot;
  void *pSlotData;
};
// The race's equip slot table; BSTArrayBase::size counts its entries.
struct EquipSlots : BSTArrayHeapAllocator, BSTArrayBase {};
class TESRace {
public:
  char raceData[0x5d8];
  EquipSlots EquipSlotArray;
  // Position of a slot in this race's table, or ~0 when the race lacks that slot.
  BGSEquipIndex GetEquipIndex(const BGSEquipSlot *apSlot) const {
    const BGSEquipSlot *base = apSlot->GetBaseSlot(0);
    unsigned found = ~0u;
    for (unsigned i = 0; i < EquipSlotArray.size && found == ~0u; ++i) {
      if ((static_cast<const EquipSlotData *>(EquipSlotArray.data) + i)->pSlot == base)
        found = i;
    }
    return BGSEquipIndex(found);
  }
};
// The reference's virtual table as far as this pass needs it: slot 0x488 hands
// out the race whose skeleton the visual is built from.
class InitWornRef : public TESObjectREFR {
public:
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
  virtual void unresolved_vfunc_86();
  virtual void unresolved_vfunc_87();
  virtual void unresolved_vfunc_88();
  virtual void unresolved_vfunc_89();
  virtual void unresolved_vfunc_90();
  virtual void unresolved_vfunc_91();
  virtual void unresolved_vfunc_92();
  virtual void unresolved_vfunc_93();
  virtual void unresolved_vfunc_94();
  virtual void unresolved_vfunc_95();
  virtual void unresolved_vfunc_96();
  virtual void unresolved_vfunc_97();
  virtual void unresolved_vfunc_98();
  virtual void unresolved_vfunc_99();
  virtual void unresolved_vfunc_100();
  virtual void unresolved_vfunc_101();
  virtual void unresolved_vfunc_102();
  virtual void unresolved_vfunc_103();
  virtual void unresolved_vfunc_104();
  virtual void unresolved_vfunc_105();
  virtual void unresolved_vfunc_106();
  virtual void unresolved_vfunc_107();
  virtual void unresolved_vfunc_108();
  virtual void unresolved_vfunc_109();
  virtual void unresolved_vfunc_110();
  virtual void unresolved_vfunc_111();
  virtual void unresolved_vfunc_112();
  virtual void unresolved_vfunc_113();
  virtual void unresolved_vfunc_114();
  virtual void unresolved_vfunc_115();
  virtual void unresolved_vfunc_116();
  virtual void unresolved_vfunc_117();
  virtual void unresolved_vfunc_118();
  virtual void unresolved_vfunc_119();
  virtual void unresolved_vfunc_120();
  virtual void unresolved_vfunc_121();
  virtual void unresolved_vfunc_122();
  virtual void unresolved_vfunc_123();
  virtual void unresolved_vfunc_124();
  virtual void unresolved_vfunc_125();
  virtual void unresolved_vfunc_126();
  virtual void unresolved_vfunc_127();
  virtual void unresolved_vfunc_128();
  virtual void unresolved_vfunc_129();
  virtual void unresolved_vfunc_130();
  virtual void unresolved_vfunc_131();
  virtual void unresolved_vfunc_132();
  virtual void unresolved_vfunc_133();
  virtual void unresolved_vfunc_134();
  virtual void unresolved_vfunc_135();
  virtual void unresolved_vfunc_136();
  virtual void unresolved_vfunc_137();
  virtual void unresolved_vfunc_138();
  virtual void unresolved_vfunc_139();
  virtual void unresolved_vfunc_140();
  virtual void unresolved_vfunc_141();
  virtual void unresolved_vfunc_142();
  virtual void unresolved_vfunc_143();
  virtual void unresolved_vfunc_144();
  virtual TESRace *GetVisualsRace() const;
};
class BipedAnim {
public:
  void SetBipedTorch(TESObjectLIGH *apTorch, BGSEquipIndex aEquipIndex);
};
// The process's two item lookups, called through their addresses: the shared
// header declares the process's data only.
struct AIProcessCalls {
  BGSObjectInstance AIProcess_GetEquippedItem(const BGSEquipSlot *apSlot) const;
  void AIProcess_SetEquippedItem(Actor *apActor, const BGSObjectInstance &arItem, const BGSEquipSlot *apSlot);
};

// The reference seen as an actor when its form type is a character (0x41).
static inline Actor *AsActor(TESObjectREFR *apRef) {
  return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0;
}
// The state the worn-item pass carries while it walks the reference's slots.
struct InitWornFunctor {
  InitWornRef *rRef;
  const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &rspBipedAnim;
  char pad_0010[0x11];
  bool bOK;
};
// The torch slot of one held item, called once per slot the reference fills.
struct InitWornTorchSlot {
  const BGSObjectInstance &arObject;
  InitWornFunctor &arData;
  bool operator()(unsigned auiSlotIndex) const {
    const BGSEquipSlot *slot = BGSEquipType::GetEquipSlot(arObject, auiSlotIndex);
    BGSEquipIndex equipIndex;
    InitWornRef *ref = arData.rRef;
    if (slot) {
      TESRace *race = ref->GetVisualsRace();
      equipIndex = race ? race->GetEquipIndex(slot) : BGSEquipIndex();
    }
    arData.rspBipedAnim.pPtr->SetBipedTorch((TESObjectLIGH *)arObject.pObject, equipIndex);
    arData.bOK = true;
    Actor *actor = AsActor(arData.rRef);
    const BGSObjectInstance *pWornItem;
    // Q14: the item's address is taken before the process is asked for its own copy.
    if (actor && actor->pCurrentProcess
        && ((pWornItem = &arObject), *pWornItem != reinterpret_cast<AIProcessCalls *>(actor->pCurrentProcess)->AIProcess_GetEquippedItem(slot)))
      reinterpret_cast<AIProcessCalls *>(actor->pCurrentProcess)->AIProcess_SetEquippedItem(actor, arObject, slot);
    return true;
  }
};
// The three equip slots a form fills, one bit each.
class BGSInventoryEquipSlots {
public:
  unsigned uiSlots;
  BSContainer::ForEachResult ForEachEquipSlotIndex(const InitWornTorchSlot &arFunctor) const;
};
// src: PC_PDB_2019 0x14041f5b0
BSContainer::ForEachResult BGSInventoryEquipSlots::ForEachEquipSlotIndex(const InitWornTorchSlot &arFunctor) const {
  for (unsigned i = 0, mask = 1; i < 3; ++i, mask = _rotl(mask, 1)) {
    if (uiSlots & mask) {
      if (!arFunctor(i))
        return BSContainer::kStop;
    }
  }
  return BSContainer::kContinue;
}
