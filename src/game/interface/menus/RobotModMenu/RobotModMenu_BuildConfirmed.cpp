#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "Scaleform_GFx_Value.h"
#include "types/TESContainer.h"
#include "types/BGSConstructibleObject.h"
#include "types/BGSMessage.h"
#include "types/BGSSoundDescriptorForm.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    // The event copy stores its pointer on both sides of the reference increment.
    T *object = other.m_pObject;
    if (object)
      object->IncRefCount();
    m_pObject = object;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *value) {
    if (m_pObject != value) {
      T *old = m_pObject;
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const Handle &aHandle, RefPointer &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}

using Scaleform::GFx::Value;
extern bool Scaleform_GFx_Value_ObjectInterface_GetMember(Value::ObjectInterface *, void *, const char *, Value *, bool);
extern bool Scaleform_GFx_Value_ObjectInterface_GetElement(Value::ObjectInterface *, void *, unsigned, Value *);
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value::ObjectInterface *, Value *, void *);

class MenuValue : public Value {
public:
  MenuValue() {
    pObjectInterface = 0;
    Type = VT_Undefined;
  }
  ~MenuValue() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }

  bool IsManagedValue() const { return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0; }
  bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
  int32_t GetInt() const { return mValue.IValue; }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool GetMember(const char *name, Value *value) const {
    return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, mValue.pData, name, value, IsDisplayObject());
  }
  bool GetElement(uint32_t index, Value *value) const {
    return Scaleform_GFx_Value_ObjectInterface_GetElement(pObjectInterface, mValue.pData, index, value);
  }
};
struct ReadGuard {
  BSReadWriteLock *lock;
  ReadGuard(BSReadWriteLock &l) : lock(&l) { lock->LockForRead(); }
  ~ReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
class TESBoundObject : public TESForm {
public:
  bool isLooseMod() const { return (iFormFlags >> 7) & 1; }
};
class TESObjectMISC : public TESBoundObject {};
class TESFurniture : public TESBoundObject {};
class Stack {
public:
  char header[16];
  Stack *spNextStack;
  ExtraDataList *spExtra;
};
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  Stack *spStackData;
};
struct InventoryArray : BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> {
  bool empty() const { return size == 0; }
  BGSInventoryItem *begin() { return empty() ? 0 : static_cast<BGSInventoryItem *>(data); }
  BGSInventoryItem *end() { return empty() ? 0 : static_cast<BGSInventoryItem *>(data) + size; }
};
class BGSInventoryList {
public:
  char inventoryEvents[0x58];
  InventoryArray DataA;
  float fCachedWeight;
  Handle hOwner;
  BSReadWriteLock RWLock;
};
namespace BuildABot {
Handle QBuildRobot();
}
struct RobotSelection : RefPointer {
  RobotSelection(const Handle &handle) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this); }
};
class TutorialEvent {
public:
  BSFixedString id;
  BGSMessage* context;
  TutorialEvent(const BSFixedString &name) : id(name), context(0) {}
};
struct TutorialEvents {
  char eventSources[0x120];
  BSTEventSource<TutorialEvent> tutorial;
};
extern TutorialEvents *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern float fRobotExpBase_uValue_str, fRobotExpMult_uValue_str, fRobotExpMax_uValue_str;
namespace BGSMod {
namespace Attachment {
class Mod;
}
} // namespace BGSMod
class WorkbenchMenuBase {
public:
  struct ModChoiceData {
    BGSMod::Attachment::Mod *pMod;
    const BGSConstructibleObject *pRecipe;
    BSTArray<void *, BSTArrayHeapAllocator> *pRequiredItems;
    char RequiredPerksA[24];
    unsigned char cRank;
    unsigned char Index;
    char state[6];
  };
  virtual ~WorkbenchMenuBase();
  char menuData[0xd8];
  RefPointer spSharedContainerRef;
  char inventoryPreview[0x1e8];
  BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;
  unsigned uiModChoiceIndex;
  char preview[12];
  RefPointer spWorkbenchRef;
  char craftingState[0x40];
  ModChoiceData &selected() {
    return static_cast<ModChoiceData *>(ModChoiceArray.data)[uiModChoiceIndex];
  }

protected:
  void RemoveItemFromWorkshopContainers(TESBoundObject *, unsigned);
  void BuildSharedContainer();
};
class ExamineMenu : public WorkbenchMenuBase {
public:
  char controlData[0x148];
  MenuValue ItemList;
  MenuValue ItemNameTextField;
  MenuValue ItemInfoList;
  MenuValue ModChoiceList;
  char examineState[0x308];
  void UpdateRequiredPartsList();
  void RewardExperienceForBuildingConstructibleObject(const BGSConstructibleObject *, float, float,
                                                      float);

protected:
  void ConsumeSelectedItems(bool, const BGSSoundDescriptorForm *);
};
struct ScanLooseMods;
class RobotModMenu : public ExamineMenu {
  friend struct ScanLooseMods;
  // Only the two menu callbacks used here are known in the primary dispatch table.
  struct Methods {
    void *base[47];
    void (*Refresh)(RobotModMenu *, bool);
    void *more[15];
    void (*RefreshList)(RobotModMenu *);
  };
  Methods *methods() { return *reinterpret_cast<Methods **>(this); }
  char robotState[0x5a];
  bool bBaseBotBuilt;

protected:
  void ShowBaseBotConfirm(bool);
  void CacheResistInfo();
  virtual void BuildConfirmed(bool);
};
extern unsigned ExtraDataList_GetModRank(const ExtraDataList *);
extern BGSMod::Attachment::Mod *TESObjectMISC_GetDefaultMod(const TESObjectMISC *);
extern TESContainer *TESObjectREFR_HasContainer(const TESObjectREFR *);
extern BGSInventoryItem &BGSInventoryItem_GetScratchItem();
struct ContainerScan;
// The fallback passes the scratch item and the visitor together as a closure.
extern void TESContainer_ForEachContainerObject_lambda_95d881d9(TESContainer *, ContainerScan *);
extern void UIUtils_PlayMenuSound_char(const char *);
extern void TESObjectREFR_Events_SendOnPlayerModRobot(const RefPointer &, BGSMod::Attachment::Mod *);
extern void BuildABot_BuildMod(bool);
extern void BSTEventSource_TutorialEvent_Notify(BSTEventSource<TutorialEvent> *, const TutorialEvent &);
extern void ItemCrafted_NotifyOfItemCrafted(const TESFurniture *, const BGSConstructibleObject *);
extern unsigned Scaleform_GFx_Value_ObjectInterface_GetArraySize(Value::ObjectInterface *, void *);
struct InventoryIterator {
  BGSInventoryItem *item;
  InventoryIterator(BGSInventoryItem *item) : item(item) {}
  InventoryIterator &operator++() {
    ++item;
    return *this;
  }
  BGSInventoryItem *operator->() const { return item; }
  bool operator!=(const InventoryIterator &rhs) const { return item != rhs.item; }
};
struct ScanLooseMods {
  RobotModMenu *menu;
  bool &found;
  bool operator()(TESBoundObject *obj, const unsigned &rank) const {
    if (obj->cFormType == 35 && obj->isLooseMod() &&
        menu->selected().pMod == TESObjectMISC_GetDefaultMod(static_cast<TESObjectMISC *>(obj)) &&
        menu->selected().cRank == rank) {
      menu->RemoveItemFromWorkshopContainers(obj, 1);
      found = true;
    }
    return !found;
  }
};
struct ModRankVisitor {
  unsigned &rank;
  bool operator()(Stack &stack) const {
    rank = ExtraDataList_GetModRank(stack.spExtra);
    return !rank;
  }
};
template <class F> __forceinline void ForEachStack(Stack *stack, F &visit) {
  for (bool keepGoing = true; keepGoing && stack;) {
    keepGoing = visit(*stack);
    stack = stack->spNextStack;
  }
}
struct ContainerScan {
  BGSInventoryItem &item;
  ScanLooseMods &visit;
};
// src: PC_PDB_2019 0x140bab5b0
void RobotModMenu::BuildConfirmed(bool __formal) {
  if (!bBaseBotBuilt) {
    ShowBaseBotConfirm(true);
    return;
  }
  {
    bool foundLooseMod = false;
    bool hasParts = selected().pRequiredItems && selected().pRequiredItems->size;
    RobotSelection sprobot(BuildABot::QBuildRobot());
    ScanLooseMods scan = {this, foundLooseMod};
    if (BGSInventoryList *inv = spSharedContainerRef.m_pObject->pInventoryList) {
      ReadGuard guard(inv->RWLock);
      InventoryIterator it = inv->DataA.begin();
      InventoryIterator end = inv->DataA.end();
      for (; it != end; ++it) {
        TESBoundObject *obj = it->pObject;
        unsigned rank = 0;
        ModRankVisitor rankVisitor = {rank};
        ForEachStack(it->spStackData, rankVisitor);
        if (!scan(obj, rank))
          break;
      }

    } else if (TESContainer *container = TESObjectREFR_HasContainer(spSharedContainerRef.m_pObject)) {
      ContainerScan visit = {BGSInventoryItem_GetScratchItem(), scan};
      TESContainer_ForEachContainerObject_lambda_95d881d9(container, &visit);
    }
    if (!foundLooseMod) {
      MenuValue selectedIndex;
      ItemList.GetMember("selectedIndex", &selectedIndex);
      UIUtils_PlayMenuSound_char((selectedIndex.Type & Value::VTC_TypeMask) == Value::VT_Int && selectedIndex.GetInt() == 2
                        ? "DLC01UIWorkshopRobotBuilderBuildTorso"
                        : "DLC01UIWorkshopRobotBuilderBuildPart");
      ConsumeSelectedItems(true, 0);
      if (hasParts)
        RewardExperienceForBuildingConstructibleObject(selected().pRecipe, fRobotExpBase_uValue_str,
                                                       fRobotExpMult_uValue_str, fRobotExpMax_uValue_str);
      RefPointer eventRobot(sprobot);
      TESObjectREFR_Events_SendOnPlayerModRobot(eventRobot, selected().pMod);
    }
    BuildABot_BuildMod(true);
    if (sprobot.m_pObject)
      sprobot.m_pObject->AddChange(static_cast<int>(0x80000000u));
    methods()->Refresh(this, false);
    BSTEventSource_TutorialEvent_Notify(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->tutorial, TutorialEvent(BSFixedString("ModdingSuccess")));
    TESFurniture *bench;
    if (spWorkbenchRef.m_pObject &&
        spWorkbenchRef.m_pObject->data.pObjectReference->cFormType == 42)
      bench = static_cast<TESFurniture *>(spWorkbenchRef.m_pObject->data.pObjectReference);
    else
      bench = 0;
    MenuValue &choices = ModChoiceList;
    if (bench && !foundLooseMod && hasParts)
      ItemCrafted_NotifyOfItemCrafted(bench, selected().pRecipe);
    BuildSharedContainer();
    methods()->RefreshList(this);
    MenuValue entryList;
    choices.GetMember("entryList", &entryList);
    unsigned equipped = 0xffffffffu;
    if ((entryList.Type & Value::VTC_TypeMask) == Value::VT_Array) {
      for (unsigned i = 0; equipped == 0xffffffffu &&
                           i < Scaleform_GFx_Value_ObjectInterface_GetArraySize(entryList.pObjectInterface, entryList.mValue.pData);
           ++i) {
        MenuValue element, equipState;
        entryList.GetElement(i, &element);
        element.GetMember("equipState", &equipState);
        if ((equipState.Type & Value::VTC_TypeMask) == Value::VT_Int && equipState.GetInt() > 0)
          equipped = i;
      }
    }
    uiModChoiceIndex = equipped;
    UpdateRequiredPartsList();
    CacheResistInfo();
  }
}
