#include "BSReadWriteLock.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "NiPoint3.h"
#include "OBJ_REFR.h"
#include "types/LOADED_REF_DATA.h"

class TESBoundObject : public TESForm {};
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
  unsigned bits;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR *) throw();
class ExtraDataList {
public:
  ObjectRefHandle GetOriginalReferenceHandle() const throw();
};
class BGSInventoryItem {
public:
  struct Stack {
    char refState[16];
    Stack *spNextStack;
    ExtraDataList *spExtra;
  };
  TESBoundObject *pObject;
  Stack *spStackData;
  static BGSInventoryItem &GetScratchItem() throw();
};
class BGSInventoryList {
public:
  char eventSource[0x58];
  struct Items : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    BGSInventoryItem *begin() { return empty() ? 0 : static_cast<BGSInventoryItem *>(data); }
    BGSInventoryItem *end() { return empty() ? 0 : static_cast<BGSInventoryItem *>(data) + size; }
  } DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
};
enum VisitResult { Stop, Continue };
struct FindInventoryRef {
  TESObjectREFR *pRef;
  bool found;
  unsigned stackIndex;
  void operator()(BGSInventoryItem::Stack &, VisitResult &);
};
struct ContainerVisitor {
  BGSInventoryItem &scratch;
  FindInventoryRef &findRef;
};
extern BaseFormComponent *TESForm_GetFormComponent_2(TESForm *, unsigned) throw();
extern void TESContainer_ForEachContainerObject_lambda_63fc9b83(BaseFormComponent *, const ContainerVisitor &) throw();
class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate() throw();
};
struct StackIndexAllocator : BSTSmallArrayHeapAllocatorCore {
  unsigned capacity : 31, local : 1;
  union {
    unsigned *heap;
    unsigned buffer[4];
  };
};
struct StackIndices : StackIndexAllocator, BSTArrayBase {
  ~StackIndices() {
    if (local || heap) {
      Deallocate();
      size = 0;
    }
  }
};
enum ITEM_REMOVE_REASON { RemoveNone, DropInWorld = 3, MoveToContainer = 4 };
class TESObjectCELL;
class TESObjectREFR : public TESForm {
public:
  struct RemoveItemData {
    StackIndices StackDataA;
    TESBoundObject *pObject;
    int iNumber;
    ITEM_REMOVE_REASON eReason;
    TESObjectREFR *pOtherContainer;
    const NiPoint3 *pDropLoc, *pRotate;
    RemoveItemData(TESBoundObject *, int, ITEM_REMOVE_REASON, unsigned, TESObjectREFR *,
                   const NiPoint3 *, const NiPoint3 *) throw();
  };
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
  virtual ObjectRefHandle RemoveItem(RemoveItemData &) throw();
  void *handleVtable;
  unsigned handleRefCount;
  char eventAndActorValueBases[0xb8 - 0x2c];
  TESObjectCELL *pParentCell;
  OBJ_REFR data;
  LOADED_REF_DATA *pLoadedData;
  BGSInventoryList *pInventoryList;
  bool RemoveInventoryRef(TESObjectREFR *, TESObjectREFR *, bool) throw();
  static ObjectRefHandle GetHandle(TESObjectREFR *ref) {
    ObjectRefHandle result;
    if (ref && !(ref->handleRefCount & 0x3ff))
      result.bits = BSUntypedPointerHandle_21_5_hNull;
    else
      return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ref);
    return result;
  }
};
inline void FindInventoryRef::operator()(BGSInventoryItem::Stack &stack, VisitResult &result) {
  ExtraDataList *extra = stack.spExtra;
  result = Continue;
  unsigned handle = TESObjectREFR::GetHandle(pRef).bits;
  if (extra->GetOriginalReferenceHandle().bits == handle) {
    found = true;
    result = Stop;
    return;
  }
  ++stackIndex;
}

// src: PC_PDB_2019 0x1403fc750
bool TESObjectREFR::RemoveInventoryRef(TESObjectREFR *apRemoveRef, TESObjectREFR *apAddToCont,
                                       bool abDropInWorld) throw() {
  if (apRemoveRef) {
    FindInventoryRef findRef = {apRemoveRef, false, 0};
    if (BGSInventoryList *inventory = pInventoryList) {
      BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(inventory->RWLock);
      BGSInventoryItem *it = inventory->DataA.begin(), *end = inventory->DataA.end();
      for (; it != end; ++it) {
        if (it->pObject != findRef.pRef->data.pObjectReference)
          continue;
        BGSInventoryItem::Stack *stack = it->spStackData;
        VisitResult result = Continue;
        for (; result == Continue && stack; stack = stack->spNextStack)
          findRef(*stack, result);
        break;
      }
    } else if (data.pObjectReference) {
      BaseFormComponent *container = TESForm_GetFormComponent_2(data.pObjectReference, 0x544e4343);
      if (container) {
        ContainerVisitor visitor = {BGSInventoryItem::GetScratchItem(), findRef};
        TESContainer_ForEachContainerObject_lambda_63fc9b83(container, visitor);
      }
    } else {
      return false;
    }
    if (!findRef.found)
      return false;

    RemoveItemData data(apRemoveRef->data.pObjectReference, 1,
                        apAddToCont     ? MoveToContainer
                        : abDropInWorld ? DropInWorld
                                        : RemoveNone,
                        findRef.stackIndex, apAddToCont, 0, 0);
    RemoveItem(data);
    return true;
  }
  return false;
}
