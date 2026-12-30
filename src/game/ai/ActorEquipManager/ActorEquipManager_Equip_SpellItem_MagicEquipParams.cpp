#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"
#include "Setting.h"
#include "Actor.h"
#include "AIProcess.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BSTArrayIteratorBase.h"
#include "types/TBO_InstanceData.h"
#include "types/EquippedItemData.h"

template <class T> class BGSInstanceDataPointer {
public:
  T *ptr;
  ~BGSInstanceDataPointer() {
    T *object = ptr;
    if (object && !object->DecRef())
      delete object;
  }
};
class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apData);
  TESForm *pObject;
  BGSInstanceDataPointer<TBO_InstanceData> spInstanceData;
};

class BGSEquipSlot : public TESForm {
public:
  BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator> ParentSlotA;
  unsigned int uiFlags;
  bool TestFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
};
class BGSEquipType : public BaseFormComponent {
public:
  static BGSEquipType *GetFormAsEquipType(TESForm *apForm);
  virtual BGSEquipSlot *GetEquipSlot(const TBO_InstanceData *apData) const;
};

class TESRace {
public:
  char formAndData[0x1d8];
  unsigned int uiDataFlags;
  bool IgnoresLimbDamage() const { return ((uiDataFlags >> 19) & 1) != 0; }
};
class MagicItem : public TESForm {};
class SpellItem : public MagicItem {};
namespace MagicSystem {
enum CastingSource {};
}

class EquippedItem {
public:
  BGSObjectInstance Item;
  const BGSEquipSlot *pEquipSlot;
  BGSEquipIndex EquipIndex;
  NiPointer<EquippedItemData> spData;
};

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
template <class T> class BSTArrayIterator : public BSTArrayIteratorBase {
public:
  T *current;
  BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const { return current != other.current; }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  T &operator[](unsigned int auiIndex) { return static_cast<T *>(this->data)[auiIndex]; }
  BSTArrayIterator<T> begin() {
    T *first = static_cast<T *>(this->data);
    if (!this->size)
      first = 0;
    return first;
  }
  BSTArrayIterator<T> end() { return !this->size ? 0 : static_cast<T *>(this->data) + this->size; }
  template <class Functor>
  __forceinline BSContainer::ForEachResult ForEach(const Functor &arFunctor) {
    for (auto it = begin(), last = end(); it != last; ++it) {
      BSContainer::ForEachResult result = arFunctor(*it);
      if (result != BSContainer::Continue)
        return result;
    }
    return BSContainer::Continue;
  }
  void DestructItems(unsigned int auiStart, unsigned int auiCount) {
    T *item = static_cast<T *>(this->data) + auiStart;
    for (unsigned int i = 0; i < auiCount; ++i, ++item)
      item->~T();
  }
  ~BSScrapArray() {
    if (this->data) {
      DestructItems(0, this->size);
      this->Deallocate();
      this->size = 0;
    }
  }
};

class PlayerCharacter : public Actor {
public:
  char playerData[0xc98 - sizeof(Actor)];
  BSTArray<EquippedItem, BSTArrayHeapAllocator> LastOneHandItemArray;
  void ClearLastOneHandItems();
  void AddLastOneHandItem(const EquippedItem &arItem);
};

extern bool TESObjectREFR_CanUnequipObject(const TESObjectREFR *apRef, const BGSObjectInstance &arObject,
                          const BGSEquipSlot *apSlot);
struct CanUnequipVisitor {
  bool &ballowEquip;
  Actor *&apEquipper;
  __forceinline BSContainer::ForEachResult operator()(const EquippedItem &arItem) const {
    ballowEquip = ballowEquip && TESObjectREFR_CanUnequipObject(apEquipper, arItem.Item, arItem.pEquipSlot);
    return ballowEquip ? BSContainer::Continue : BSContainer::Stop;
  }
};

struct MagicEquipParams {
  const BGSEquipSlot *pEquipSlot;
  bool bQueueEquip;
  bool bForceEquip;
};

struct EmptySlotVisitor {};
struct CrippledSlotVisitor {
  bool *bcrippled;
  Actor **ppEquipper;
};

// Only this thread tracks the slot being replaced during the equipment change.
static __declspec(thread) const BGSEquipSlot *pSlotCurrentlyBeingReplaced;
extern PlayerCharacter *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer_2;
extern Setting sCantEquipAttackCondition;
extern Setting sCantUnequipGeneric;

// The slot walk receives two closures by reference. Only the second captures state.
extern void BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000(const BGSEquipSlot *apSlot, const EmptySlotVisitor &arFirst,
                          const CrippledSlotVisitor &arSecond);
extern void SendHUDMessage_ShowHUDMessage(const char *apcMessage, const char *apcSound, bool abThrottle,
                          bool abWarning);
extern void AIProcess_GetItemsInSlot(const AIProcess *apProcess, const BGSEquipSlot *apSlot,
                          BSScrapArray<EquippedItem> &arItems);
// The method returns its index through the output buffer in the second argument.
extern void TESObjectREFR_GetEquipIndex(const TESObjectREFR *apRef, BGSEquipIndex *apResult,
                          const BGSEquipSlot *apSlot);
extern bool Actor_IsAttacking(const Actor *apActor, BGSEquipIndex aEquipIndex);
extern void Actor_InterruptAttack(Actor *apActor);
extern void AIProcess_SetEquippedItem(AIProcess *apProcess, Actor *apActor, const BGSObjectInstance &arItem,
                          const BGSEquipSlot *apSlot);
extern const EquippedItem &PlayerCharacter_GetLastOneHandItem(const PlayerCharacter *apPlayer, unsigned int auiIndex);
// The second argument passes the full slot pointer after a null check.
extern MagicSystem::CastingSource Actor_GetMagicCastingSource_BGSEquipSlot(const Actor *apActor, const BGSEquipSlot *apSlot);
extern void Actor_SetSelectedSpell(Actor *apActor, MagicSystem::CastingSource aeSource, MagicItem *apSpell);
extern void UIUtils_PlayMenuSound_char(const char *apcSound);
extern void Actor_HandleItemEquip(Actor *apActor, bool abAllowCulling);
extern unsigned int BSTArray_EquippedItem_BSScrapArrayAllocator_Add(BSTArray<EquippedItem, BSScrapArrayAllocator> *apArray,
                                  const EquippedItem &arItem);
extern void Actor_ResetDamagePerSecond(Actor *apActor, Actor *apTarget);

static __forceinline void SelectEquippedSpell(Actor *apActor, MagicItem *apSpell,
                                              const BGSEquipSlot *const &apSlot) {
  if (apActor && apSpell && apSlot) {
    Actor_SetSelectedSpell(apActor, Actor_GetMagicCastingSource_BGSEquipSlot(apActor, apSlot), apSpell);
    if (apActor == TESObjectREFR_pPlayerRefr)
      UIUtils_PlayMenuSound_char("UIMagicSelect");
  }
}

static inline ENUM_FORM_ID FormType(const TESForm *apForm) {
  return static_cast<ENUM_FORM_ID>(apForm->cFormType);
}

namespace ActorEquipManagerEvent {
struct Event;
}
class ActorEquipManager : public BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>,
                          public BSTEventSource<ActorEquipManagerEvent::Event> {
public:
  bool UnequipSlot(Actor *apActor, const BGSEquipSlot *apSlot, bool abQueueEquip,
                   bool abForceEquip);

protected:
  template <class T, class P> bool Equip(Actor *apEquipper, T apEquipItem, P &arParams);
  void RestoreLastOneHandItem(Actor *apEquipper, const BGSObjectInstance &arItem,
                              const BGSEquipSlot *apSlot);
};

template <>
// src: PC_PDB_2019 0x140e1e530
bool ActorEquipManager::Equip(Actor *apEquipper, SpellItem *apEquipItem,
                              MagicEquipParams &arParams) {
  bool ballowEquip = true;
  BGSEquipType *equipType = BGSEquipType::GetFormAsEquipType(apEquipItem);
  const BGSEquipSlot *slot = equipType ? equipType->GetEquipSlot(0) : 0;
  AIProcess *process = apEquipper->pCurrentProcess;
  if (slot && !apEquipper->pRace->IgnoresLimbDamage()) {
    if (arParams.pEquipSlot)
      slot = arParams.pEquipSlot;
    else
      arParams.pEquipSlot = slot;
    bool bcrippled = false;
    CrippledSlotVisitor visitor = {&bcrippled, &apEquipper};
    BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000(slot, EmptySlotVisitor(), visitor);
    if (bcrippled) {
      ballowEquip = false;
      if (apEquipper == TESObjectREFR_pPlayerRefr)
        SendHUDMessage_ShowHUDMessage(sCantEquipAttackCondition.uValue.str, 0, true, true);
    }
  }
  if (ballowEquip && slot && process && !arParams.bForceEquip) {
    BSScrapArray<EquippedItem> itemsToUnequipA;
    AIProcess_GetItemsInSlot(process, slot, itemsToUnequipA);
    CanUnequipVisitor canUnequip = {ballowEquip, apEquipper};
    itemsToUnequipA.ForEach(canUnequip);
    if (!ballowEquip && apEquipper == TESObjectREFR_pPlayerRefr)
      SendHUDMessage_ShowHUDMessage(sCantUnequipGeneric.uValue.str, 0, true, true);
  }
  if (ballowEquip) {
    BGSEquipIndex equipIndex;
    TESObjectREFR_GetEquipIndex(apEquipper, &equipIndex, slot);
    if (!arParams.bQueueEquip && Actor_IsAttacking(apEquipper, equipIndex)) {
      switch (FormType(apEquipItem)) {
      case 25:
      case 26:
      case 43:
      case 44:
        Actor_InterruptAttack(apEquipper);
        break;
      }
    }
    BSScrapArray<EquippedItem> restoreItemArray;
    if (slot && process) {
      BSScrapArray<EquippedItem> prevItemArray;
      if (apEquipper == TESObjectREFR_pPlayerRefr && slot->TestFlag(2) && slot->ParentSlotA.size > 1)
        AIProcess_GetItemsInSlot(apEquipper->pCurrentProcess, slot, prevItemArray);
      pSlotCurrentlyBeingReplaced = slot;
      UnequipSlot(apEquipper, slot, arParams.bQueueEquip, arParams.bForceEquip);
      if (!arParams.bQueueEquip) {
        {
          BGSObjectInstance instance(apEquipItem, 0);
          AIProcess_SetEquippedItem(process, apEquipper, instance, slot);
        }
        if (apEquipper == TESObjectREFR_pPlayerRefr && slot->TestFlag(2)) {
          if (slot->ParentSlotA.size > 1) {
            pPlayer_2->ClearLastOneHandItems();
            for (EquippedItem &item : prevItemArray)
              pPlayer_2->AddLastOneHandItem(item);
          } else {
            for (unsigned int i = 0; i < pPlayer_2->LastOneHandItemArray.size; ++i) {
              const EquippedItem &item = PlayerCharacter_GetLastOneHandItem(pPlayer_2, i);
              if (item.pEquipSlot != slot)
                BSTArray_EquippedItem_BSScrapArrayAllocator_Add(&restoreItemArray, item);
            }
            pPlayer_2->ClearLastOneHandItems();
          }
        }
      }
    }
    SelectEquippedSpell(apEquipper, apEquipItem, arParams.pEquipSlot);
    pSlotCurrentlyBeingReplaced = 0;
    if (!arParams.bQueueEquip) {
      if (slot) {
        if (slot->TestFlag(2))
          Actor_HandleItemEquip(apEquipper, true);
        for (unsigned int i = 0; i < restoreItemArray.size; ++i)
          RestoreLastOneHandItem(apEquipper, restoreItemArray[i].Item,
                                 restoreItemArray[i].pEquipSlot);
      }
      Actor_ResetDamagePerSecond(apEquipper, 0);
    }
  }
  return ballowEquip;
}
