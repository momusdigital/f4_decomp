// Functions of game/interface/menus/ExamineMenu in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "types/ExtraDataList.h"
#include "types/INSTANCE_FILTER.h"
#include "types/BGSLocation.h"
#include "types/TESTopicInfo.h"
#include "types/BGSAnimationSequencer.h"
#include "types/TESPackage.h"
#include "types/BGSScene.h"
#include "types/DialogueResponse.h"
#include "types/BGSDialogueBranch.h"
#include "types/ActorCause.h"

// @f4 0x140b19080  game/interface/menus/ExamineMenu.cpp:4164
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ExamineMenu_ScrapCurrentItem {
#define BSTARRAY_SPECIAL_MEMBERS
class TESBoundObject;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &p) : ptr(p.ptr) {}
};
class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned bits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;
class BGSInventoryItem {
public:
  struct Stack {
    char refState[16];
    Stack *spNextStack;
    ExtraDataList *spExtra;
    int uiCount;
    unsigned short usFlags;
  };
  TESBoundObject *object;
  Stack *stackData;
};
class BGSInventoryInterface {
public:
  const BGSInventoryItem *RequestInventoryItem(const unsigned &) const;
};
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned capacity : 31, local : 1;
  void Deallocate();
};
template <unsigned N> class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
  union {
    void *heap;
    unsigned char buffer[N];
  };
  BSTSmallArrayHeapAllocator() {
    capacity = 0;
    local = 1;
  }
  void *GetData() { return local ? buffer : heap; }
};
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];
struct StackIndices : BSTSmallArrayHeapAllocator<16>, BSTArrayBase {
  ~StackIndices() {
    if (GetData()) {
      Deallocate();
      size = 0;
    }
  }
  void Add(unsigned stack) {
    struct StackFunctor {
      const void **vtable;
      BSTSmallArrayHeapAllocator<16> *allocator;
    };
    StackFunctor functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable, this};
    unsigned pos =
        AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(unsigned));
    if (pos != ~0u)
      new (static_cast<unsigned *>(GetData()) + pos) unsigned(stack);
  }
};
struct RemoveItemData {
  StackIndices stacks;
  TESBoundObject *object;
  int count, reason;
  TESObjectREFR *transferTo;
  const void *dropLoc;
  const void *rotate;
  RemoveItemData(TESBoundObject *item, int n, int why, unsigned stack, TESObjectREFR *container,
                 const NiPoint3 *pos, const NiPoint3 *angle)
      : object(item), count(n), reason(why), transferTo(container), dropLoc(pos), rotate(angle) {
    if (stack != ~0u)
      stacks.Add(stack);
  }
};
class TESObjectREFR : public TESForm {
public:
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &, NiPoint3 &, TESForm *&, TESForm *);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *);
  virtual void Update3DPosition(bool);
  virtual void UpdateSoundCallBack(bool);
  virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo *);
  virtual void AddDynamicIdleCRC(unsigned);
  virtual void GetPreviousDynamicIdleCRCS(unsigned *, unsigned) const;
  virtual bool GetFullLODRef() const;
  virtual void SetFullLODRef(bool);
  virtual BGSAnimationSequencer *GetSequencer() const;
  virtual bool QCanUpdateSync() const;
  virtual bool GetAllowPromoteToPersistent() const;
  virtual bool DoesFloat() const;
  virtual TESPackage *CheckForCurrentAliasPackage();
  virtual BGSScene *GetCurrentScene() const;
  virtual void SetCurrentScene(BGSScene *);
  virtual bool UpdateInDialogue(DialogueResponse *, bool);
  virtual BGSDialogueBranch *GetExclusiveBranch() const;
  virtual void SetExclusiveBranch(BGSDialogueBranch *);
  virtual void StopCurrentDialogue(bool);
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause(ActorCause *);
  virtual ActorCause *GetActorCause() const;
  virtual float GetActorWidthOrRefDiameter() const;
  virtual float GetActorHeightOrRefBound() const;
  virtual NiPoint3 GetStartingAngle();
  virtual NiPoint3 GetStartingLocation();
  virtual void SetStartingPosition(const NiPoint3 &);
  virtual void UpdateRefLight(float);
  virtual ObjectHandle RemoveItem(RemoveItemData &);
  void AddInventoryItem(TESBoundObject *,
                        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>, unsigned,
                        TESObjectREFR *, const INSTANCE_FILTER *, const TESObjectREFR *);
};
extern TESObjectREFR *pPlayer_2;
struct InventoryUserUIInterfaceEntry {
  unsigned hInvHandle;
  struct StackIndices {
    unsigned capacity : 31, local : 1;
    union {
      const unsigned short *heap;
      unsigned short inlineData[4];
    };
    unsigned size;
    const unsigned short *data() const { return local ? inlineData : heap; }
  } usStackIndexA;
};
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;
template <class T> class MenuArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *buffer() { return static_cast<T *>(data); }
  T *begin() { return size == 0 ? 0 : buffer(); }
  T *end() { return size == 0 ? 0 : buffer() + size; }
};
struct InventoryUserUIInterface {
  char inventoryState[0x60];
  MenuArray<InventoryUserUIInterfaceEntry> StackedEntriesA;
  bool bEntriesInvalid;
  InventoryUserUIInterfaceEntry &GetEntry(int index) {
    if (!bEntriesInvalid && index >= 0 && static_cast<unsigned>(index) < StackedEntriesA.size)
      return StackedEntriesA.buffer()[static_cast<unsigned>(index)];
    return InventoryUserUIInterface_INVALID_ENTRY;
  }
};
struct ScrapComponent {
  TESBoundObject *item;
  unsigned count;
};
class ExamineMenu;
class WorkbenchMenuBase {
public:
  struct Methods {
    void *interfaceMethods[29];
    void (*ShowCurrent3D)(ExamineMenu *);
    void *modelMethods[12];
    void (*CreateModdedInventoryItem)(ExamineMenu *);
    void *selectionMethods[3];
    void (*UpdateItemCard)(ExamineMenu *, bool);
    void (*UpdateItemList)(ExamineMenu *, bool);
    void *listMethods[7];
    void (*RefreshSelection)(ExamineMenu *);
  } *methods;
  char workbenchState[0x2e9];
  bool bQueueHide;
  char furtherWorkbenchState[0x7e];

protected:
  void UpdateOptimizedAutoBuildInv();
};
class ExamineMenu : public WorkbenchMenuBase {
public:
  InventoryUserUIInterface InvInterface;
  char selectedInventoryState[0x38];
  MenuArray<ScrapComponent> ScrappingArrayA;

protected:
  int GetSelectedIndex() const;

public:
  void ScrapCurrentItem(unsigned) throw();
};
namespace UIUtils {
void PlayMenuSound(const char *);
}
namespace Workshop {
void SendItemScrappedEvent();
}

struct SelectStack {
  InventoryUserUIInterfaceEntry &entry;
  unsigned &uistackToUse;
  unsigned entryIndex;
  SelectStack(InventoryUserUIInterfaceEntry &inv, unsigned &selected)
      : entry(inv), uistackToUse(selected) {}
  int operator()(BGSInventoryItem::Stack &stack, unsigned stackIndex) {
    int result = 1;
    if (entry.usStackIndexA.data()[entryIndex] == stackIndex) {
      if (!(stack.usFlags & 7)) {
        uistackToUse = stackIndex;
        result = 0;
      }
      ++entryIndex;
      if (result == 1 && entryIndex == entry.usStackIndexA.size)
        result = 0;
    }
    return result;
  }
};

inline void VisitInventoryStacks(SelectStack &visitStack) {
  const BGSInventoryItem *current = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(visitStack.entry.hInvHandle);
  if (current) {
    visitStack.entryIndex = 0;
    unsigned stackIndex = 0;
    int result = 1;
    BGSInventoryItem::Stack *stack = current->stackData;
    while (result == 1 && stack) {
      result = visitStack(*stack, stackIndex);
      stack = stack->spNextStack;
      ++stackIndex;
    }
  }
}

// src: PC_PDB_2019 0x140b19080
void ExamineMenu::ScrapCurrentItem(unsigned aItemIndex) throw() {
  for (ScrapComponent &scrap : ScrappingArrayA)
    pPlayer_2->AddInventoryItem(scrap.item,
                                    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>(),
                                    scrap.count, 0, 0, 0);
  InventoryUserUIInterfaceEntry &entry = InvInterface.GetEntry(aItemIndex);
  const BGSInventoryItem *item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(entry.hInvHandle);
  unsigned uistackToUse = entry.usStackIndexA.data()[0];
  SelectStack visitStack(entry, uistackToUse);
  VisitInventoryStacks(visitStack);
  RemoveItemData remdata(item->object, 1, 0, uistackToUse, 0, 0, 0);
  pPlayer_2->RemoveItem(remdata);
  UpdateOptimizedAutoBuildInv();
  methods->UpdateItemList(this, false);
  Workshop::SendItemScrappedEvent();
  if (!BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(InvInterface.GetEntry(GetSelectedIndex()).hInvHandle))
    bQueueHide = true;
  methods->CreateModdedInventoryItem(this);
  methods->ShowCurrent3D(this);
  methods->RefreshSelection(this);
  methods->UpdateItemCard(this, true);
  UIUtils::PlayMenuSound("UIWorkshopModeItemScrapGeneric");
}
}   // namespace ns_ExamineMenu_ScrapCurrentItem
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
