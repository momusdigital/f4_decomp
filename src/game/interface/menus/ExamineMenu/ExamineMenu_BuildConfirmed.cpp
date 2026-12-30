#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "Actor.h"
#include "BSExtraData.h"
#include "types/BGSConstructibleObject.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/ExtraDataList.h"
#include "types/TESContainer.h"

class ActorEquipManager;
class BGSInventoryInterface;
class TBO_InstanceData;
class TESFurniture;
class TESObjectMISC;
namespace BGSMod { namespace Attachment { class Mod; } }

namespace Scaleform {
namespace GFx {
class Value;

class ObjectInterface;
bool Scaleform_GFx_Value_ObjectInterface_Invoke(ObjectInterface *self, void *data, Value *result, const char *name, const Value *args,
                   unsigned __int64 nargs, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface *self, void *data, const char *name, Value *value, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_GetElement(ObjectInterface *self, void *data, unsigned int idx, Value *value);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };

  union ValueUnion {
    double NValue;
    bool BValue;
    int32_t IValue;
    uint32_t UValue;
    const char *pString;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }

  bool IsManagedValue() const { return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0; }
  bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
  bool GetBool() const { return mValue.BValue; }
  int32_t GetInt() const { return mValue.IValue; }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool Invoke(const char *name, Value *result, const Value *args, unsigned __int64 nargs) {
    return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue.pData, result, name, args, nargs, IsDisplayObject());
  }
  bool GetMember(const char *name, Value *value) const {
    return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, mValue.pData, name, value, IsDisplayObject());
  }
  bool GetElement(uint32_t index, Value *value) const {
    return Scaleform_GFx_Value_ObjectInterface_GetElement(pObjectInterface, mValue.pData, index, value);
  }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

class TESBoundObject : public TESForm {};
class TESObjectMISC : public TESBoundObject {
public:
  BGSMod::Attachment::Mod *GetDefaultMod() const;
};
class TESFurniture : public TESBoundObject {};


class BGSInventoryItem {
public:
  class Stack {
  public:
    virtual ~Stack();
    uint32_t uiRefCount;
    Stack *spNextStack;
    ExtraDataList *spExtra;
    uint32_t uiCount;
    uint16_t usFlags;
  };

  class StackDataCompareFunctor {
  public:
    virtual bool CompareData(const Stack &arStack) = 0;
    virtual bool UseDefaultStackIfNoMatch() const;
  };

  class CheckStackIDFunctor : public StackDataCompareFunctor {
  public:
    CheckStackIDFunctor(uint32_t auiTargetIndex) : uiTargetIndex(auiTargetIndex) {}
    virtual bool CompareData(const Stack &arStack);

    uint32_t uiTargetIndex;
  };

  class StackDataWriteFunctor {
  public:
    virtual void WriteDataImpl(TESBoundObject &arBaseObj, Stack &arStack) = 0;

    bool bShouldSplitStacks;
    bool bTransferEquippedToSplitStack;
  };

  char GetQuickkeyIndex(unsigned int auiStackID) const;
  static BGSInventoryItem &GetScratchItem();

  TESBoundObject *pObject;
  Stack *spStackData;
};

class BGSInventoryInterface {
public:
  const BGSInventoryItem *RequestInventoryItem(const unsigned int &arHandleID) const;
  TESBoundObject *GetObjectA(const unsigned int &arHandleID) const;
};
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

// The inventory list as this function reads it (PDB layout: DataA 0x58, RWLock 0x78).
class BGSInventoryList {
public:
  static bool StandardObjectCompareCallbackFn(TESBoundObject *, TESBoundObject *);
  char eventSource[0x58];
  BGSInventoryItem *pItems;
  uint32_t uiCapacity;
  uint32_t uiPad;
  uint32_t uiSize;
  uint32_t uiPad2;
  float fCachedWeight;
  uint32_t hOwner;
  BSReadWriteLock RWLock;

  class Iterator {
  public:
    Iterator(BGSInventoryItem *apItem) : pItem(apItem) {}
    BGSInventoryItem &operator*() const { return *pItem; }
    Iterator &operator++() {
      ++pItem;
      return *this;
    }
    bool operator!=(BGSInventoryItem *aOther) const { return pItem != aOther; }
    BGSInventoryItem *pItem;
  };
  Iterator begin() { return Iterator(uiSize ? pItems : 0); }
  BGSInventoryItem *end() {
    if (!uiSize)
      return 0;
    else
      return pItems + uiSize;
  }
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { BSReadWriteLock_LockForRead(pLock); }
  ~BSAutoReadLock() {
    if (pLock)
      BSReadWriteLock_UnlockRead(pLock);
  }
  BSReadWriteLock *pLock;
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  volatile long uiRefCount;
};

class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
  ~BGSObjectInstance() {
    TBO_InstanceData *instanceData = spInstanceData;
    if (instanceData && _InterlockedDecrement(&instanceData->uiRefCount) == 0)
      delete instanceData;
  }
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
};

class ActorEquipManager {
public:
  bool UnequipObject(Actor *apActor, const BGSObjectInstance &arObject, unsigned int auiNumber,
                     const BGSEquipSlot *apSlot, unsigned int auiStackID, bool abQueueEquip, bool abForceEquip,
                     bool abPlaySounds, bool abApplyNow, const BGSEquipSlot *apSlotBeingReplaced);
  bool EquipObject(Actor *apActor, const BGSObjectInstance &arObject, unsigned int auiStackID,
                   unsigned int auiNumber, const BGSEquipSlot *apSlot, bool abQueueEquip, bool abForceEquip,
                   bool abPlaySounds, bool abApplyNow, bool abLocked);
};
extern ActorEquipManager *BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

extern bool TESObjectREFR_IsObjectStackEquipped(const TESObjectREFR *self, TESBoundObject *apObject, unsigned int auiStackID);
extern void TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESBoundObject(TESObjectREFR *self, TESBoundObject *apObject,
                          BGSInventoryItem::StackDataCompareFunctor &arCompareFunc,
                          BGSInventoryItem::StackDataWriteFunctor &arWriteFunc,
                          bool (*apfObjCompFn)(TESBoundObject *, TESBoundObject *), bool abAlwaysContinue);
extern TESContainer *TESObjectREFR_HasContainer(const TESObjectREFR *self);

class PlayerCharacter : public TESObjectREFR {
public:
  class ScopedInventoryChangeMessageContext {
  public:
    ScopedInventoryChangeMessageContext(bool, bool);
    ~ScopedInventoryChangeMessageContext();
    bool bShowAdd, bShowDrop;
  };
};
extern PlayerCharacter *pPlayer_2;

namespace TESObjectREFR_Events {
void SendOnPlayerModArmorWeapon(TESBoundObject *, BGSMod::Attachment::Mod *);
}
namespace ItemCrafted {
void NotifyOfItemCrafted(const TESFurniture *, const BGSConstructibleObject *);
}
extern BGSObjectInstanceExtra *BGSObjectInstanceExtra_MakeCopy(const BSExtraData &arCopy);

extern BGSSoundDescriptorForm *ExamineMenuCraftingLoopSound_DO_pForm;
extern float fWorkbenchExperienceMult_uValue_str, fWorkbenchExperienceBase_uValue_str, fWorkbenchExperienceMax_uValue_str;

struct TutorialEvent {
  BSFixedString eventName;
  TESForm *associatedForm;
};
struct TutorialEventSources {
  char otherSources[0x120];
  char tutorialSource;
};
extern TutorialEventSources *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern BSFixedString *BSFixedString_ctor_char(BSFixedString *, const char *);
extern BSFixedString *BSFixedString_ctor_2(BSFixedString *, const BSFixedString &);
extern void BSFixedString_dtor(BSFixedString *);
extern void BSTEventSource_TutorialEvent_Notify(void *, const TutorialEvent &);

// The write functor of this unit's anonymous namespace; its vtable is set by hand (the checker cannot bind an
// anonymous-namespace class's vtable).
extern const void *ApplyChangesFunctor_vftable[];
struct ApplyChangesFunctor {
  const void *const *vtable;
  bool bShouldSplitStacks;
  bool bTransferEquippedToSplitStack;
  BGSObjectInstanceExtra *pExtra;
  TESBoundObject *pObj;
  const BGSMod::Attachment::Mod *pMod;
  int8_t cRank;
  bool bA;
  bool bB;
  int8_t cQuickkey;
  ApplyChangesFunctor(BGSObjectInstanceExtra *apExtra, TESBoundObject *apObj, const BGSMod::Attachment::Mod *apMod,
                      int8_t acRank, int8_t acQuickkey)
  {
    bShouldSplitStacks = true;
    bTransferEquippedToSplitStack = false;
    vtable = ApplyChangesFunctor_vftable;
    pExtra = apExtra;
    pObj = apObj;
    pMod = apMod;
    cRank = acRank;
    bA = false;
    bB = false;
    cQuickkey = acQuickkey;
  }
};

struct InventoryUserUIInterfaceEntry {
  unsigned int hInvHandle;
  struct StackIndices {
    unsigned capacity : 31, local : 1;
    union {
      const unsigned short *heap;
      unsigned short inlineData[4];
    };
    unsigned size;
    const unsigned short *data() const { return local ? inlineData : heap; }
  } usStackIndexA;
  bool GetIsFavorite() const;
  void SetQuickkeyIndex(char acNewVal);
};
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

struct InventoryUserUIInterface {
  char inventoryState[0x60];
  InventoryUserUIInterfaceEntry *pStackedEntries;
  uint32_t uiCapacity;
  uint32_t uiPad;
  uint32_t uiSize;
  uint32_t uiPad2;
  bool bEntriesInvalid;
  InventoryUserUIInterfaceEntry &GetEntry(int index) {
    if (!bEntriesInvalid && index >= 0 && static_cast<unsigned>(index) < uiSize)
      return pStackedEntries[static_cast<unsigned>(index)];
    return InventoryUserUIInterface_INVALID_ENTRY;
  }
};

struct ModChoiceData {
  BGSMod::Attachment::Mod *pMod;
  const BGSConstructibleObject *pRecipe;
  char requirements[0x20];
  uint8_t ucRank;
  uint8_t ucIndex;
};

class ExamineMenu;
struct LooseModVisitor;
static __forceinline bool VisitLooseMod(LooseModVisitor &visitor, BGSInventoryItem &item);

// BGSInventoryItem::ForEachStack<FindStackLambda>, kept out of line by the game.
struct FindStackLambda {
  BGSObjectInstanceExtra **ppExtra;
  ExamineMenu *pMenu;
  InventoryUserUIInterfaceEntry *pEntry;
  unsigned int *puiStackID;
};
extern int BGSInventoryItem_ForEachStack_lambda_10867f62(const BGSInventoryItem *self, const FindStackLambda &arFunctor);

// Closures of the mod visit on the current instance extra (lambda bodies live in BGSObjectInstanceExtra_ForEachModIndexData_lambda_e785bbf9).
struct ModVisitor {
  const BSExtraData **ppExtra;
};
struct ModVisitorStop {
  bool *pbStop;
  ModVisitor *pVisitor;
};
struct ModVisitorRef {
  ModVisitorStop *pFunctor;
};
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_e785bbf9(const BSExtraData *self, ModVisitorRef *apFunctor);

// Closure of the loose mod search over the shared container, and its wrapper for a container without a list.
struct LooseModVisitor {
  ExamineMenu *pMenu;
};
struct ContainerVisitor {
  BGSInventoryItem *pScratchItem;
  LooseModVisitor *pVisitor;
};
extern void TESContainer_ForEachContainerObject_lambda_e5f0aa51(TESContainer *self, ContainerVisitor *apFunctor);

#define V(n) virtual void Unk_##n();
class WorkbenchMenuBase {
public:
  V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(0A) V(0B)
  V(0C) V(0D) V(0E) V(0F) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17)
  V(18) V(19) V(1A) V(1B) V(1C) V(1D) V(1E) V(1F) V(20) V(21) V(22) V(23)
  virtual void SetModChoiceToNull(bool);            // 0x120
  virtual const BSExtraData *GetCurrentModExtra();  // 0x128
  virtual const BSExtraData *GetModExtra();         // 0x130
  V(27) V(28) V(29) V(2A) V(2B) V(2C) V(2D) V(2E)
  virtual void UpdateItemCard(bool);                // 0x178
  V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39) V(3A) V(3B)
  V(3C) V(3D) V(3E)
  virtual void UpdateModChoiceList();               // 0x1f8

  char menuState[0x18];
  Value MenuObj;                                    // 0x20
  char gameMenuState[0xe0 - 0x40];
  TESObjectREFR *spSharedContainerRef;              // 0xe0
  char workbenchState[0x2d0 - 0xe8];
  ModChoiceData *ModChoiceArray;                    // 0x2d0
  uint32_t uiModChoiceCapacity;
  uint32_t uiModChoicePad;
  uint32_t uiModChoiceSize;                         // 0x2e0
  uint32_t uiModChoicePad2;
  uint32_t uiModChoiceIndex;                        // 0x2e8
  char selectionState[0xc];
  TESObjectREFR *spWorkbenchRef;                    // 0x2f8
  char craftingState[0x340 - 0x300];

  ModChoiceData &GetModChoice() { return ModChoiceArray[uiModChoiceIndex]; }

protected:
  void RemoveItemFromWorkshopContainers(TESBoundObject *, unsigned int);
  void BuildSharedContainer();
};

class ExamineMenu : public WorkbenchMenuBase {
public:
  char componentState[0x370 - 0x340];
  InventoryUserUIInterface InvInterface;            // 0x370
  char examineState[0x4e8 - 0x3f0];
  Value ModChoiceList;                              // 0x4e8
  char listState[0x558 - 0x508];
  bool bQueueItemHighlight;                         // 0x558
  char highlightState[0x598 - 0x559];
  const BGSMod::Attachment::Mod *pNullMod;          // 0x598

  friend bool VisitLooseMod(LooseModVisitor &visitor, BGSInventoryItem &item);

protected:
  int GetSelectedIndex() const;
  bool GetCurrentModSelected();
  void ConsumeSelectedItems(bool, const BGSSoundDescriptorForm *);

public:
  void RewardExperienceForBuildingConstructibleObject(const BGSConstructibleObject *, float, float, float);
  void UpdateRequiredPartsList();
  virtual void BuildConfirmed(bool aOwnerIsWorkbench);
};

enum ForEachResult { kStop = 0, kContinue = 1 };

// The first nonzero mod rank among an item's stacks.
struct ModRankVisitor {
  unsigned int *puiRank;
  ForEachResult operator()(BGSInventoryItem::Stack &stack) const {
    *puiRank = stack.spExtra->GetModRank();
    return *puiRank != 0 ? kStop : kContinue;
  }
};
template <class Functor> __forceinline void ForEachStack(BGSInventoryItem &item, Functor &functor) {
  ForEachResult result = kContinue;
  BGSInventoryItem::Stack *stack = item.spStackData;
  while (result == kContinue && stack) {
    result = functor(*stack);
    stack = stack->spNextStack;
  }
}
static inline bool IsLooseModForm(const TESForm *form) { return ((form->iFormFlags >> 7) & 1) != 0; }
static inline TESBoundObject *GetObjectReference(const TESObjectREFR *ref) { return ref->data.pObjectReference; }

// The loose mod search: true stops the visit.
static __forceinline bool VisitLooseMod(LooseModVisitor &visitor, BGSInventoryItem &item) {
  TESBoundObject *object = item.pObject;
  unsigned int rank = 0;
  ModRankVisitor rankVisitor = {&rank};
  ForEachStack(item, rankVisitor);
  if (object->cFormType == 0x23 && IsLooseModForm(object) &&
      visitor.pMenu->GetModChoice().pMod == static_cast<TESObjectMISC *>(object)->GetDefaultMod() &&
      visitor.pMenu->GetModChoice().ucRank == rank) {
    visitor.pMenu->RemoveItemFromWorkshopContainers(object, 1);
    return true;
  }
  return false;
}

static __forceinline void ForEachInventoryItem(TESObjectREFR *ref, LooseModVisitor &visitor) {
  BGSInventoryList *list = ref->pInventoryList;
  if (list) {
    BSAutoReadLock lock(&list->RWLock);
    BGSInventoryList::Iterator it = list->begin();
    BGSInventoryItem *end = list->end();
    for (; it != end; ++it) {
      if (VisitLooseMod(visitor, *it))
        break;
    }
  } else {
    TESContainer *container = TESObjectREFR_HasContainer(ref);
    if (container) {
      ContainerVisitor wrapper;
      wrapper.pScratchItem = &BGSInventoryItem::GetScratchItem();
      wrapper.pVisitor = &visitor;
      TESContainer_ForEachContainerObject_lambda_e5f0aa51(container, &wrapper);
    }
  }
}

// src: PC_PDB_2019 0x140b19c80
void ExamineMenu::BuildConfirmed(bool aOwnerIsWorkbench) {
  PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
  InventoryUserUIInterfaceEntry &entry = InvInterface.GetEntry(GetSelectedIndex());
  const BGSInventoryItem *inventoryItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(entry.hInvHandle);
  char quickkey = inventoryItem->GetQuickkeyIndex(entry.usStackIndexA.data()[0]);
  TESBoundObject *object = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetObjectA(entry.hInvHandle);
  bool equipped = TESObjectREFR_IsObjectStackEquipped(pPlayer_2, object, entry.usStackIndexA.data()[0]);
  if (equipped) {
    BGSObjectInstance instance(object, 0);
    BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipObject(reinterpret_cast<Actor *>(pPlayer_2), instance, 1, 0, 0xffffffff, false, false,
                                 true, false, 0);
  }
  BGSInventoryItem::CheckStackIDFunctor comparefunc(entry.usStackIndexA.data()[0]);
  if (uiModChoiceIndex < uiModChoiceSize)
    TESObjectREFR_Events::SendOnPlayerModArmorWeapon(object, ModChoiceArray[uiModChoiceIndex].pMod);

  const BSExtraData *pcurrent = GetCurrentModExtra();
  const BSExtraData *pextra = GetModExtra();
  if (pcurrent) {
    ModVisitor visitor;
    visitor.ppExtra = &pextra;
    bool stop = false;
    ModVisitorStop functor;
    functor.pbStop = &stop;
    functor.pVisitor = &visitor;
    ModVisitorRef ref;
    ref.pFunctor = &functor;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_e785bbf9(pcurrent, &ref);
  }

  Value ret;
  MenuObj.Invoke("GetCurrentModAttachable", &ret, 0, 0);
  bool nullModSelected = false;
  BGSObjectInstanceExtra *newExtra = 0;
  bool looseMod = false;
  Value entryList;
  Value selectedIndex;
  Value element;
  Value rank;
  Value looseModRank;
  if (ModChoiceList.GetMember("entryList", &entryList) && ModChoiceList.GetMember("selectedIndex", &selectedIndex) &&
      selectedIndex.GetInt() >= 0 && entryList.GetElement(selectedIndex.GetInt(), &element) &&
      element.GetMember("rank", &rank)) {
    looseMod = ret.GetBool() && element.GetMember("looseModRank", &looseModRank);
    nullModSelected = pNullMod && GetCurrentModSelected();
    if (!looseMod)
      RewardExperienceForBuildingConstructibleObject(ModChoiceArray[uiModChoiceIndex].pRecipe, fWorkbenchExperienceBase_uValue_str,
                                                     fWorkbenchExperienceMult_uValue_str, fWorkbenchExperienceMax_uValue_str);
    newExtra = GetModExtra() ? BGSObjectInstanceExtra_MakeCopy(*GetModExtra()) : 0;
    ApplyChangesFunctor writefunc(newExtra, object, nullModSelected ? pNullMod : ModChoiceArray[uiModChoiceIndex].pMod,
                                  static_cast<int8_t>(looseMod ? looseModRank.GetInt() : rank.GetInt()), quickkey);
    if (entry.GetIsFavorite())
      entry.SetQuickkeyIndex(-2);
    TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESBoundObject(pPlayer_2, object, comparefunc,
                  reinterpret_cast<BGSInventoryItem::StackDataWriteFunctor &>(writefunc),
                  &BGSInventoryList::StandardObjectCompareCallbackFn, false);
    if (aOwnerIsWorkbench) {
      newExtra = GetModExtra() ? BGSObjectInstanceExtra_MakeCopy(*GetModExtra()) : 0;
      ApplyChangesFunctor benchWritefunc(newExtra, object,
                                         nullModSelected ? pNullMod : ModChoiceArray[uiModChoiceIndex].pMod,
                                         static_cast<int8_t>(looseMod ? looseModRank.GetInt() : rank.GetInt()), -2);
      BGSInventoryItem::CheckStackIDFunctor benchComparefunc(0);
      TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESBoundObject(spWorkbenchRef, object, benchComparefunc,
                    reinterpret_cast<BGSInventoryItem::StackDataWriteFunctor &>(benchWritefunc),
                    &BGSInventoryList::StandardObjectCompareCallbackFn, false);
    }
  }

  if (ret.GetBool()) {
    LooseModVisitor visitor;
    visitor.pMenu = this;
    ForEachInventoryItem(spSharedContainerRef, visitor);
  } else {
    Value autoBuild;
    MenuObj.GetMember("autoBuild", &autoBuild);
    ConsumeSelectedItems(autoBuild.GetBool(), ExamineMenuCraftingLoopSound_DO_pForm);
  }

  if (equipped) {
    BGSObjectInstance instance(object, 0);
    BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipObject(reinterpret_cast<Actor *>(pPlayer_2), instance, entry.usStackIndexA.data()[0], 1, 0,
                               false, false, true, false, false);
  }
  bQueueItemHighlight = true;
  if (nullModSelected)
    SetModChoiceToNull(true);

  unsigned int stackID = 0;
  const BGSInventoryItem *item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(entry.hInvHandle);
  FindStackLambda findStackFunctor = {&newExtra, this, &entry, &stackID};
  BGSInventoryItem_ForEachStack_lambda_10867f62(item, findStackFunctor);
  UpdateItemCard(false);
  {
    BSFixedString name;
    TutorialEvent tutorialEvent;
    BSFixedString_ctor_2(&tutorialEvent.eventName, *BSFixedString_ctor_char(&name, "ModdingSuccess"));
    tutorialEvent.associatedForm = 0;
    BSTEventSource_TutorialEvent_Notify(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->tutorialSource, tutorialEvent);
    BSFixedString_dtor(&tutorialEvent.eventName);
    BSFixedString_dtor(&name);
  }
  TESFurniture *furniture = spWorkbenchRef && GetObjectReference(spWorkbenchRef)->cFormType == 0x2a
                                ? static_cast<TESFurniture *>(GetObjectReference(spWorkbenchRef))
                                : 0;
  if (furniture && !looseMod)
    ItemCrafted::NotifyOfItemCrafted(furniture, ModChoiceArray[uiModChoiceIndex].pRecipe);
  BuildSharedContainer();
  UpdateModChoiceList();
  UpdateRequiredPartsList();
}
