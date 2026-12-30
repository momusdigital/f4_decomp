// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSScrapArray.h"
#include <new>
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <string.h>
#include "shared/SetForEachConstShimFunctor.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "BSPointerHandle.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSConstructibleObject.h"
#include "types/TaskQueueInterface.h"

// @f4 0x1401f5900  shared/misc/Workshop.cpp:5675
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Workshop_RefillSharedWorkshopContainer {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};



// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0,
};

// src: PC_PDB_2019 (TESObjectREFR: the handle reference object at 0x20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void RemoveAllItems(TESObjectREFR* apOtherContainer, ITEM_REMOVE_REASON aeReason);
    void CopyInventoryList(TESObjectREFR* apDestination, bool abFirst, bool abSecond) const;
};

// A BSTArray on the scrap heap.
// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    ~BSScrapArray()
    {
        if (data)
        {
            const uint32_t uiSize = size;
            T* pItem = static_cast<T*>(data);
            for (uint32_t i = 0; i < uiSize; ++i, ++pItem)
                pItem->~T();
            Deallocate();
            size = 0;
        }
    }

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

namespace Workshop
{
    void CollectLinkedWorkshopContainers(BSScrapArray<NiPointer<TESObjectREFR> >& arContainers, bool abIncludeSelf);
    void RefillSharedWorkshopContainer();
}

extern BSPointerHandle<TESObjectREFR> Workshop_hSharedWorkshopContainer;   // the shared workshop container

// Refills the shared workshop container with the inventories of every linked workshop container.
// src: PC_PDB_2019 0x1401f5900
void Workshop::RefillSharedWorkshopContainer()
{
    NiPointer<TESObjectREFR> spsharedContainer;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hSharedWorkshopContainer, spsharedContainer);
    if (spsharedContainer)
    {
        spsharedContainer->RemoveAllItems(0, IRR_NONE);
        BSScrapArray<NiPointer<TESObjectREFR> > sharedcontA;
        CollectLinkedWorkshopContainers(sharedcontA, false);
        if (sharedcontA.size)
        {
            BSScrapArray<NiPointer<TESObjectREFR> >::iterator it = sharedcontA.begin();
            BSScrapArray<NiPointer<TESObjectREFR> >::iterator& rit = it;   // Q14: the loop runs through a reference to the iterator, which keeps it in its stack slot as in the game
            for (BSScrapArray<NiPointer<TESObjectREFR> >::iterator itEnd = sharedcontA.end(); rit != itEnd; ++rit)
            {
                if (*rit)
                    (*rit)->CopyInventoryList(spsharedContainer, false, true);
            }
        }
    }
}
}   // namespace ns_Workshop_RefillSharedWorkshopContainer
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1401f7440  shared/misc/Workshop.cpp:17033
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Workshop_ExtraData_RemoveConnection {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// TESForm::GetFormByNumericID (not in the shared TESForm)
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

// table of the std::function holder made for CalculateCapacityAndLoad's node lambda (a compiler-named lambda)
extern const void* const std_Func_impl_vftable_lambda_8ecb0e8b[];

template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace PowerUtils {
class PowerGrid;
struct GridAdjacencyMapNode;
}

template <class T>
class PtrIterator {
public:
    PtrIterator(T* p) : ptr(p) {}

    bool operator!=(const PtrIterator& other) const { return ptr != other.ptr; }
    PtrIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    T& operator*() const { return *ptr; }

    T* ptr;
};

template <>
class BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef PowerUtils::PowerGrid* T;

    T* begin()
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(data);
        return p;
    }
    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

template <>
class BSTArray<unsigned int, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef unsigned int T;

    T* begin()
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(data);
        return p;
    }
    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
};



struct PoweredBeforeLambda;
struct PoweredAfterLambda;

template <class K, class V, class E, class Alloc, unsigned int NodeBytes, unsigned int Flags>
class BSTBTreePolicy : public Alloc {
public:
    enum { kMaxEntries = 6 };

    struct Node {
        E entries[kMaxEntries];
        Node* children[kMaxEntries + 1];
        uint32_t entryCount;
    };

    BSTBTreePolicy() : entryCount(0), entryCapacity(kMaxEntries), root(0), freeNodes(0)
    {
        Node* node = static_cast<Node*>(this->Allocate(NodeBytes));
        node->entryCount = 0;
        node->children[0] = 0;
        root = node;
    }
    ~BSTBTreePolicy();

    bool SetAtImpl(const K& key, const V& value);

    // IterateNode for each set walk below
    static void IterateNode(Node* node, SetForEachConstShimFunctor<PoweredBeforeLambda>& shim);
    static void IterateNode(Node* node, SetForEachConstShimFunctor<PoweredAfterLambda>& shim);

    uint32_t entryCount;
    uint32_t entryCapacity;
    Node* root;
    Node* freeNodes;
};

template <class K>
class BSTScrapSet {
public:
    struct Entry {
        K key;
    };
    typedef BSTBTreePolicy<K, K, Entry, BSTObjectArenaScrapAlloc, 128, 0> Policy;

    void Insert(const K& key) { kTree.SetAtImpl(key, key); }

    template <class F>
    void ForEach(const F& functor) const
    {
        SetForEachConstShimFunctor<F> shim(functor);
        if (kTree.root)
            Iterate(kTree.root, shim);
    }

    static void Iterate(typename Policy::Node* node, SetForEachConstShimFunctor<PoweredBeforeLambda>& shim) { Policy::IterateNode(node, shim); }
    static void Iterate(typename Policy::Node* node, SetForEachConstShimFunctor<PoweredAfterLambda>& shim) { Policy::IterateNode(node, shim); }

    Policy kTree;
};

// a node walk: the closure holds the other set and the reference to leave out
struct PoweredBeforeLambda {
    const BSTScrapSet<TESObjectREFR*>& kOther;
    TESObjectREFR*& pSkip;
};

struct PoweredAfterLambda {
    const BSTScrapSet<TESObjectREFR*>& kOther;
    TESObjectREFR*& pSkip;
};

// std::function<ForEachResult (GridAdjacencyMapNode&)> holding a lambda that captures the grid (stored in place)
class GridNodeFunction {
public:
    struct Base {
        virtual void* Copy(void* where) const;
        virtual void* Move(void* where);
        virtual BSContainer::ForEachResult Call(PowerUtils::GridAdjacencyMapNode& node);
        virtual const void* TargetType() const;
        virtual void DeleteThis(bool deallocate);
    };

    explicit GridNodeFunction(PowerUtils::PowerGrid* grid) : pImpl(0)
    {
        kSpace.pTable = std_Func_impl_vftable_lambda_8ecb0e8b;
        kSpace.pGrid = grid;
        pImpl = reinterpret_cast<Base*>(&kSpace);
    }
    ~GridNodeFunction()
    {
        if (pImpl) {
            pImpl->DeleteThis(pImpl != reinterpret_cast<Base*>(&kSpace));
            pImpl = 0;
        }
    }

private:
    struct Space {
        const void* const* pTable;
        PowerUtils::PowerGrid* pGrid;
        void* unk10;
    } kSpace;
    Base* pImpl;
};

namespace PowerUtils {

struct GridForEachWrapperLambda {
    const GridNodeFunction& kFunction;
};

class PowerGrid {
public:
    bool ContainsNode(TESObjectREFR* apNode);
    void GatherAndCachePowered(BSTScrapSet<TESObjectREFR*>& arPowered);
    bool NeedsSplitOnRemoval(TESObjectREFR* apNode, TESObjectREFR* apNode1, BSScrapArray<TESObjectREFR*>* apNodesAdjToAPostSplit) const;
    PowerGrid* Split(TESObjectREFR* apNode, TESObjectREFR* apNode1, BSScrapArray<TESObjectREFR*>* apNodesAdjToAPostSplit);

    void ForEachNode(const GridNodeFunction& arFunction)
    {
        GridForEachWrapperLambda kWrapper = { arFunction };
        AdjacencyMapTable.BSTScatterTableBase_ForEachImpl_BSTSet(kWrapper);
    }

    void CalculateCapacityAndLoad()
    {
        fCapacity = 0;
        fLoad = 0;
        {
            GridNodeFunction kFunction(this);
            ForEachNode(kFunction);
        }
    }

private:
    void RemoveEdgeFromNode(TESObjectREFR* apNode, TESObjectREFR* apNode1, TESObjectREFR* apConnectionRefr);

public:
    void RemoveEdge(TESObjectREFR* apNode, TESObjectREFR* apNode1, TESObjectREFR* apConnectionRefr)
    {
        if (apNode != apNode1) {
            RemoveEdgeFromNode(apNode, apNode1, apConnectionRefr);
            RemoveEdgeFromNode(apNode1, apNode, apConnectionRefr);
        }
    }

    uint64_t unk00;
    struct AdjacencyTable {
        // ForEachImpl over the scatter table
        void BSTScatterTableBase_ForEachImpl_BSTSet(GridForEachWrapperLambda& functor);

        uint8_t unk00[0x28];
    } AdjacencyMapTable;
    uint8_t unk30[0x20];
    BSTArray<unsigned int, BSTArrayHeapAllocator> CurrentlyPoweredA;
    float fCapacity;
    float fLoad;
};

}

namespace Workshop {

class ExtraData {
public:
    void RemoveConnection(TESObjectREFR& arRefr0, TESObjectREFR& arRefr1, TESObjectREFR* apConnectionRefr, bool abUpdatePowerOnRemoval);

private:
    void CleanUpEmptyPowerGrids();

    uint8_t unk00[0x18];
    PowerUtils::PowerGrid* pCurrentPowerGrid;
    BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> PowerGridA;
};

}

// src: PC_PDB_2019 0x1401f7440
void Workshop::ExtraData::RemoveConnection(TESObjectREFR& arRefr0, TESObjectREFR& arRefr1, TESObjectREFR* apConnectionRefr, bool abUpdatePowerOnRemoval)
{
    PowerUtils::PowerGrid* pGrid0 = 0;
    PowerUtils::PowerGrid* pGrid1 = 0;
    for (PtrIterator<PowerUtils::PowerGrid*> it(PowerGridA.begin()), itEnd(PowerGridA.end()); it != itEnd; ++it) {
        PowerUtils::PowerGrid* pGrid = *it;
        if (pGrid) {
            if (!pGrid0 && pGrid->ContainsNode(&arRefr0))
                pGrid0 = pGrid;
            if (!pGrid1 && pGrid->ContainsNode(&arRefr1))
                pGrid1 = pGrid;
        }
        if (pGrid0 && pGrid1)
            break;
    }

    BSTScrapSet<TESObjectREFR*> poweredSetBefore;
    if (pGrid0 && abUpdatePowerOnRemoval) {
        for (unsigned int* it = pGrid0->CurrentlyPoweredA.begin(), *itEnd = pGrid0->CurrentlyPoweredA.end(); it != itEnd; ++it) {
            TESObjectREFR* pRef = static_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(*it));
            if (pRef)
                poweredSetBefore.Insert(pRef);
        }
    }

    BSTScrapSet<TESObjectREFR*> poweredSetAfter;
    BSScrapArray<TESObjectREFR*> nodeAAdjA;
    if (pGrid0) {
        PowerUtils::PowerGrid* pNewGrid = 0;
        if (pGrid0->NeedsSplitOnRemoval(&arRefr0, &arRefr1, &nodeAAdjA)) {
            pGrid0->RemoveEdge(&arRefr1, &arRefr0, apConnectionRefr);
            pNewGrid = pGrid0->Split(&arRefr0, &arRefr1, &nodeAAdjA);
        }
        if (pNewGrid) {
            PowerGridA.Add(pNewGrid);
            if (abUpdatePowerOnRemoval) {
                pGrid0->GatherAndCachePowered(poweredSetAfter);
                pNewGrid->GatherAndCachePowered(poweredSetAfter);
            }
        } else {
            pGrid0->RemoveEdge(&arRefr0, &arRefr1, apConnectionRefr);
            pGrid0->CalculateCapacityAndLoad();
            if (abUpdatePowerOnRemoval)
                pGrid0->GatherAndCachePowered(poweredSetAfter);
            CleanUpEmptyPowerGrids();
        }
    }

    if (abUpdatePowerOnRemoval) {
        TESObjectREFR* pSkip = 0;
        {
            PoweredBeforeLambda kBefore = { poweredSetAfter, pSkip };
            poweredSetBefore.ForEach(kBefore);
        }
        {
            PoweredAfterLambda kAfter = { poweredSetBefore, pSkip };
            poweredSetAfter.ForEach(kAfter);
        }
    }
}
}   // namespace ns_Workshop_ExtraData_RemoveConnection
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14023cd40  shared/misc/Workshop.cpp:8540
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Workshop_RequestRepairCallback_operator_call {
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESBoundObject : public TESForm {};
struct UsedItem {
  TESBoundObject *object;
  unsigned count;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  BSTArrayIterator<T> begin() {
    T *p = static_cast<T *>(data);
    if (!size)
      p = 0;
    return BSTArrayIterator<T>(p);
  }
  BSTArrayIterator<T> end() {
    return BSTArrayIterator<T>(size ? static_cast<T *>(data) + size : 0);
  }
};
class IMessageBoxCallback : public NiRefObject {
public:
  virtual void operator()(char) = 0;
};
namespace Workshop {
class RequestRepairCallback : public IMessageBoxCallback {
public:
  virtual void operator()(char acButtonPressed);
  ObjectRefHandle hRepairRef;
  BGSConstructibleObject const *pRecipe;
};
} // namespace Workshop
struct PickRefUpdateEvent {
  ObjectRefHandle Handle;
  bool HasChanged, ActivateDistChange, ConnectionTypeChange;
};
extern ObjectRefHandle Workshop_hCurrentWorkshop, Workshop_hSharedWorkshopContainer;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern bool Workshop_bWorkshopShowItemsUsedMessage_uValue_str;
extern const char *Workshop_sWorkshopItemsUsed_uValue_str;
extern float Workshop_fWorkshopRepairComponentMult_uValue_str;
extern void TaskQueueInterface_QueueRepairWorkshopObject(TaskQueueInterface *self,
                          class TESObjectREFR &arRef) throw();
extern bool PlayerCharacter_IsGodMode() throw();
extern bool Workshop_FreeBuild() throw();
extern bool BGSConstructibleObject_RefHasRequiredItems(BGSConstructibleObject const *self,
                          class TESObjectREFR &arRef, void *apOutItemA,
                          bool aRepairing) throw();
extern void nsWorkbenchUtils_GiveSpareChangeToPlayer(void *apRequiredItems, void *aUseItems,
                          class TESObjectREFR &arRefToReceiveComponents,
                          bool aRepairing) throw();
extern int BSsprintf_char_uint64(char *apDest, unsigned __int64 auiSize,
                         char const *apFormat, ...) throw();
extern void SendHUDMessage_ShowHUDMessage(char const *apcMessageA, char const *apcSoundA,
                          bool abThrottle, bool abWarning) throw();
extern void Workshop_RemoveItemFromWorkshopContainers(class TESBoundObject *apObj,
                          unsigned int auiCount) throw();
extern void Workshop_RefillSharedWorkshopContainer() throw();
extern void *Workshop_QSource_PickRefUpdateEvent() throw();
extern void BSTEventSource_PickRefUpdateEvent_Notify(void *self,
                          struct PickRefUpdateEvent const &arEvent) throw();
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;

// src: PC_PDB_2019 0x14023cd40
void Workshop::RequestRepairCallback::operator()(char acButtonPressed) {
  if (acButtonPressed)
    return;
  NiPointer<TESObjectREFR> spworkshop;
  RefManager::GetSmartPointer(Workshop_hCurrentWorkshop, spworkshop);
  NiPointer<TESObjectREFR> spRepairRef;
  RefManager::GetSmartPointer(hRepairRef, spRepairRef);
  if (spRepairRef.ptr)
    TaskQueueInterface_QueueRepairWorkshopObject(TaskQueueInterface_pInstance, *spRepairRef.ptr);
  if (spworkshop.ptr && !PlayerCharacter_IsGodMode() && !Workshop_FreeBuild()) {
    BSScrapArray<UsedItem> useditemsA;
    ObjectRefHandle const sharedHandle(Workshop_hSharedWorkshopContainer);
    NiPointer<TESObjectREFR> spworkshopsharedcont;
    RefManager::GetSmartPointer(sharedHandle, spworkshopsharedcont);
    BGSConstructibleObject_RefHasRequiredItems(pRecipe, *spworkshopsharedcont.ptr, &useditemsA, true);
    nsWorkbenchUtils_GiveSpareChangeToPlayer(pRecipe->pRequiredItemA, &useditemsA, *spworkshop.ptr, true);
    for (UsedItem &item : useditemsA) {
      const char *prefix;
      if (Workshop_bWorkshopShowItemsUsedMessage_uValue_str && (prefix = Workshop_sWorkshopItemsUsed_uValue_str) && *prefix) {
        char message[260];
        BSsprintf_char_uint64(message, sizeof(message), "%s %s %u", prefix,
                      item.object->GetFormEditorID(), item.count);
        SendHUDMessage_ShowHUDMessage(message, 0, true, true);
      }
      float count = item.count * Workshop_fWorkshopRepairComponentMult_uValue_str;
      Workshop_RemoveItemFromWorkshopContainers(item.object,
                    static_cast<unsigned>(count >= 1.0f ? count : 1.0f));
    }
    Workshop_RefillSharedWorkshopContainer();
  }
  PickRefUpdateEvent tempEvent;
  tempEvent.ActivateDistChange = false;
  tempEvent.ConnectionTypeChange = false;
  tempEvent.HasChanged = true;
  tempEvent.Handle = hRepairRef;
  BSTEventSource_PickRefUpdateEvent_Notify(Workshop_QSource_PickRefUpdateEvent(), tempEvent);
}
}   // namespace ns_Workshop_RequestRepairCallback_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14024cf40  shared/misc/Workshop.cpp:2326
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PowerUtils_PowerGrid_Split {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    unsigned int GetFormID() const { return uiFormID; }

    char cPad00[0x14];
    unsigned int uiFormID;      // 14
};

class TESObjectREFR : public TESForm
{
};

// A BSScrapArray with the inline members this function uses.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    uint32_t Find(const T& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        const uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize; ++i)
        {
            if (uiIndex != (uint32_t)-1)
                break;
            if (static_cast<const T*>(data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    void push_back(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = &static_cast<T*>(data)[uiIndex];
            if (pItem)
                *pItem = arItem;
        }
    }
};

namespace PowerUtils
{
    // One wire of a grid node: the node at its other end.
    struct GridConnection
    {
        unsigned int uiNodeID;
        unsigned int uiWireID;

        bool operator==(const GridConnection& arRhs) const { return uiNodeID == arRhs.uiNodeID && uiWireID == arRhs.uiWireID; }
    };

    class PowerGrid;
    struct GridAdjacencyMapNode;
    struct CollectConnectedNodes;

    template <class F>
    struct SetForEachConstShimFunctor
    {
        explicit SetForEachConstShimFunctor(F& arFunctor) : pFunctor(&arFunctor) {}
        BSContainer::ForEachResult operator()(const GridConnection& arConnection) { return (*pFunctor)(arConnection); }
        F* pFunctor;
    };

    // BSTSet<GridConnection>
    class GridConnectionSet
    {
    public:
        struct entry_type
        {
            GridConnection kKey;
            entry_type* pNext;
        };

        void BSTScatterTableBase_ForEachImpl_lambda_a291ff69(SetForEachConstShimFunctor<CollectConnectedNodes>& arShim) const;   // ForEachImpl

        // Q14: inlined container/helper code of the original, written as an always-inlined helper.
        __forceinline void Remove(const GridConnection& kKey)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&kKey), 0);
            if (!pEntries)
                return;
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (!pEntry->pNext)
                return;
            entry_type* pPrev = 0;
            do
            {
                if (pEntry->kKey == kKey)
                    goto found;
                pPrev = pEntry;
                pEntry = pEntry->pNext;
            } while (pEntry != pSentinel);
            return;
        found:
            entry_type* pNext = pEntry->pNext;
            if (pNext == pSentinel)
            {
                if (pPrev)
                    pPrev->pNext = pSentinel;
                pEntry->pNext = 0;
            }
            else
            {
                pEntry->pNext = 0;
                memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                pNext->pNext = 0;
            }
            ++uiFree;
        }

        class const_iterator
        {
        public:
            const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
            {
                if (apData)
                {
                    pEntry = apData;
                    pEnd = apData + auiCapacity;
                    while (!Done())
                        ++pEntry;
                }
            }
            bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
            const_iterator& operator++()
            {
                do
                {
                    ++pEntry;
                } while (pEntry < pEnd && !pEntry->pNext);
                return *this;
            }
            bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
            // The end position.
            const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
            entry_type* pEntry;
            entry_type* pEnd;
        };

        template <class F>
        void ForEachImpl(F& arFunctor) const
        {
            const_iterator it = begin();
            const_iterator itEnd = end();
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
                eResult = arFunctor(it.pEntry->kKey);
        }
        template <class F>
        void ForEach(F& arFunctor) const
        {
            SetForEachConstShimFunctor<F> kShim(arFunctor);
            ForEachImpl(kShim);
        }
        const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
        const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

        unsigned int uiPad00;
        unsigned int uiCapacity;    // 04
        unsigned int uiFree;        // 08
        unsigned int uiGood;        // 0c
        entry_type* pSentinel;      // 10
        unsigned __int64 uiAllocatorPad;    // 18
        entry_type* pEntries;       // 20
    };

    // Finds the wire to a node.
    struct FindWire
    {
        BSContainer::ForEachResult operator()(const GridConnection& arConnection) const
        {
            if (arConnection.uiNodeID == rpNode->GetFormID())
                ruiWireID = arConnection.uiWireID;
            return ruiWireID ? BSContainer::kStop : BSContainer::kContinue;
        }

        unsigned int& ruiWireID;
        TESObjectREFR*& rpNode;
    };

    struct GridNode
    {
        char cPad00[0x08];
        GridConnectionSet kConnections;     // 08
    };

    // std::_Func_base<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode&>
    class __declspec(novtable) AdjacencyFunctionImplBase
    {
    public:
        virtual AdjacencyFunctionImplBase* _Copy(void* apWhere);
        virtual AdjacencyFunctionImplBase* _Move(void* apWhere);
        virtual BSContainer::ForEachResult _Do_call(GridAdjacencyMapNode& arNode);
        virtual const void* _Target_type() const;
        virtual void _Delete_this(bool abDeallocate);
    };
}

// vftable of the _Func_impl holding the power update lambda
extern const void* const std_Func_impl_vftable_lambda_8ecb0e8b[];

namespace PowerUtils
{
    class __declspec(novtable) UpdatePowerFuncImpl : public AdjacencyFunctionImplBase
    {
    public:
        UpdatePowerFuncImpl(PowerGrid* apGrid) { *(const void**)this = std_Func_impl_vftable_lambda_8ecb0e8b; pGrid = apGrid; }

        PowerGrid* pGrid;
    };

    // std::function<BSContainer::ForEachResult(PowerUtils::GridAdjacencyMapNode&)> holding the lambda
    class AdjacencyFunction
    {
    public:
        AdjacencyFunction(PowerGrid* apGrid)
        {
            _Impl = ::new (&_Space) UpdatePowerFuncImpl(apGrid);
        }
        ~AdjacencyFunction()
        {
            if (_Impl)
                _Impl->_Delete_this(!_Local());
        }
        bool _Local() const { return _Impl == (const void*)&_Space; }

        union
        {
            void* _Pfnalign;
            char _Alias[24];
        } _Space;
        AdjacencyFunctionImplBase* _Impl;
    };

    struct AdjacencyVisitor
    {
        const AdjacencyFunction* pFunction;
    };

    struct NoOpPreviousValueFunctor
    {
        template <class T>
        void operator()(const T&) {}
    };

    // BSTHashMap<unsigned int, GridNode*>
    class AdjacencyTable
    {
    public:
        struct value_type
        {
            unsigned int kKey;
            GridNode* kValue;
        };

        struct entry_type : public value_type
        {
            bool IsEmpty() const { return pNext == 0; }
            entry_type* GetNext() const { return pNext; }
            void SetNext(entry_type* apNext) { pNext = apNext; }
            void SetValue(GridNode* const& arValue) { new (&kValue) GridNode*(arValue); }
            void Construct(const unsigned int& arKey, GridNode* const& arValue, entry_type* apNext)
            {
                new (&kKey) unsigned int(arKey);
                SetNext(apNext);
                SetValue(arValue);
            }

            entry_type* pNext;
        };

        struct iterator
        {
            iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
            {
                if (apData)
                {
                    pEntry = apData;
                    pEnd = apData + auiCapacity;
                    while (!Done())
                        ++pEntry;
                }
            }
            iterator() {}
            iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
            iterator(const iterator& arRhs) : pEntry(arRhs.pEntry), pEnd(arRhs.pEnd) {}
            iterator& operator=(const iterator& arRhs)
            {
                pEntry = arRhs.pEntry;
                pEnd = arRhs.pEnd;
                return *this;
            }
            bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
            iterator& operator++()
            {
                do
                {
                    ++pEntry;
                } while (pEntry < pEnd && !pEntry->pNext);
                return *this;
            }
            bool operator!=(const iterator& rhs) const { return pEntry != rhs.pEntry; }
            entry_type* pEntry;
            entry_type* pEnd;
        };

        void BSTScatterTableBase_ForEachImpl_BSTSet(const AdjacencyVisitor& arVisitor);   // ForEachImpl
        entry_type* BSTScatterTableKernel_GetNewEntry_BSTSet(entry_type* apEntries);   // GetFreeEntry
        bool BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_NoOpPreviousValueFunctor(entry_type* apEntries, unsigned int auiHash, const unsigned int& arKey, GridNode* const& arValue,
                           NoOpPreviousValueFunctor& arFunctor);   // SetAt
        void BSTScatterTableBase_Rehash_BSTSet();   // Rehash
        iterator BSTScatterTableBase_RemoveAtImpl_BSTSet(const iterator& aIter);   // RemoveAtImpl
        iterator RemoveAt(const iterator& aIter) { return BSTScatterTableBase_RemoveAtImpl_BSTSet(aIter); }

        // Q14: inlined container/helper code of the original, written as an always-inlined helper.
        __forceinline bool GetAt(const unsigned int& kKey, GridNode*& rValue) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, kKey, 0);
            const value_type* pPair = Find(uiHash, kKey);
            if (pPair)
            {
                rValue = pPair->kValue;
                return true;
            }
            return false;
        }

        // Q14: inlined container/helper code of the original, written as an always-inlined helper.
        __forceinline const value_type* Find(unsigned int auiHash, const unsigned int& kKey) const
        {
            entry_type* pFound = 0;
            if (pEntries)
            {
                entry_type* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                {
                    do
                    {
                        if (pEntry->kKey == kKey)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                        if (!pEntry)
                            break;
                    } while (pEntry != pSentinel);
                }
            }
            return pFound;
        }

        // Q14: inlined container/helper code of the original, written as an always-inlined helper.
        __forceinline bool GetValue(const unsigned int& kKey, GridNode*& rValue) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, kKey, 0);
            entry_type* pFound = 0;
            if (pEntries)
            {
                entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                {
                    do
                    {
                        if (pEntry->kKey == kKey)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                        if (!pEntry)
                            break;
                    } while (pEntry != pSentinel);
                }
            }
            bool bFound = pFound ? true : false;
            if (bFound)
                rValue = pFound->kValue;
            return bFound;
        }

        static unsigned int CalcHash(const unsigned int& arKey)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, arKey, 0);
            return uiHash;
        }

        // Q14: inlined container/helper code of the original, written as an always-inlined helper.
        __forceinline void Insert(const unsigned int& arKey, GridNode* const& arValue)
        {
            const unsigned int uiHash = CalcHash(arKey);
            NoOpPreviousValueFunctor kFunctor;
            while (!BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_NoOpPreviousValueFunctor(pEntries, uiHash, arKey, arValue, kFunctor))
                BSTScatterTableBase_Rehash_BSTSet();
        }

        iterator begin() const { return iterator(pEntries, uiCapacity); }
        iterator end() const { return iterator(pEntries ? pEntries + uiCapacity : 0); }

        unsigned int uiPad00;
        unsigned int uiCapacity;    // 04
        unsigned int uiFree;        // 08
        unsigned int uiGood;        // 0c
        entry_type* pSentinel;      // 10
        unsigned __int64 uiAllocatorPad;    // 18
        entry_type* pEntries;       // 20
    };

    // Recurses into each connected node until the target is found.
    struct CollectConnectedNodes
    {
        BSContainer::ForEachResult operator()(const GridConnection& arConnection) const;

        TESObjectREFR*& rpNode;
        TESObjectREFR*& rpExcludedFrom;
        TESObjectREFR*& rpTarget;
        bool& rbFound;
        const PowerGrid* pGrid;
        BSScrapArray<TESObjectREFR*>& rNodes;
        bool& rbStopAtTarget;
    };

    struct GridSaveLoadData;

    class PowerGrid
    {
    public:
        PowerGrid();

        void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

        PowerGrid* Split(TESObjectREFR* apNode0, TESObjectREFR* apNode1, BSScrapArray<TESObjectREFR*>* apNodesAdjToAPostSplit);

        void UpdatePower()
        {
            fCapacity = 0.0f;
            fLoad = 0.0f;
            AdjacencyFunction kFunction(this);
            AdjacencyVisitor kVisitor = { &kFunction };
            kNodes.BSTScatterTableBase_ForEachImpl_BSTSet(kVisitor);
        }

        // Q14: inlined container/helper code of the original, written as an always-inlined helper.
        __forceinline bool CollectNodesExcludingEdge(TESObjectREFR* apNode, BSScrapArray<TESObjectREFR*>& arNodes, TESObjectREFR* apExcludedFrom,
                                                     TESObjectREFR* apTarget, bool abStopAtTarget) const
        {
            bool bFound = false;
            if (apNode && arNodes.Find(apNode) == (uint32_t)-1)
            {
                arNodes.push_back(apNode);
                bFound = apNode == apTarget;
                if (!bFound || !abStopAtTarget)
                {
                    GridNode* pGridNode;
                    if (kNodes.GetValue(apNode->GetFormID(), pGridNode) && pGridNode)
                    {
                        CollectConnectedNodes kCollect = { apNode, apExcludedFrom, apTarget, bFound, this, arNodes, abStopAtTarget };
                        SetForEachConstShimFunctor<CollectConnectedNodes> kShim(kCollect);
                        pGridNode->kConnections.BSTScatterTableBase_ForEachImpl_lambda_a291ff69(kShim);
                    }
                }
            }
            return bFound && abStopAtTarget;
        }

        char cPad00[0x08];
        AdjacencyTable kNodes;                       // 08
        char cPad30[0x38];                           // 30
        float fCapacity;                             // 68
        float fLoad;                                 // 6c
    };
}

using namespace PowerUtils;

// @f4-second-body 0x14024a690
AdjacencyTable::iterator AdjacencyTable::BSTScatterTableBase_RemoveAtImpl_BSTSet(const iterator& aIter)
{
    entry_type* pEntry = aIter.pEntry;
    if (pEntry)
    {
        entry_type* pNext = pEntry->GetNext();
        if (pNext)
        {
            entry_type* pRemoved;
            if (pNext == pSentinel)
            {
                entry_type* pHome = &pEntries[CalcHash(pEntry->kKey) & (uiCapacity - 1)];
                if (pHome != pEntry)
                {
                    entry_type* pPrev = pHome;
                    while (pPrev->GetNext() != pEntry)
                        pPrev = pPrev->GetNext();
                    pPrev->SetNext(pSentinel);
                }
                pRemoved = pEntry;
                ++pEntry;
            }
            else
            {
                pEntry->kKey = pNext->kKey;
                pEntry->kValue = pNext->kValue;
                pEntry->pNext = pNext->pNext;
                pRemoved = pNext;
                if (pNext < pEntry)
                    ++pEntry;
            }
            pRemoved->SetNext(0);
            ++uiFree;
        }
        while (pEntry < aIter.pEnd && pEntry->IsEmpty())
            ++pEntry;
    }
    iterator kResult(aIter);
    kResult.pEntry = pEntry;
    return kResult;
}

// @f4-second-body 0x1402438b0
AdjacencyTable::entry_type* AdjacencyTable::BSTScatterTableKernel_GetNewEntry_BSTSet(entry_type* apEntries)
{
    entry_type* pFree = 0;
    if (uiFree)
    {
        do
        {
            uiGood = (uiGood - 1) & (uiCapacity - 1);
            entry_type* pEntry = &apEntries[uiGood];
            if (!pEntry->pNext)
                pFree = pEntry;
        } while (!pFree);
        --uiFree;
    }
    return pFree;
}

// @f4-second-body 0x14022a800
bool AdjacencyTable::BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_NoOpPreviousValueFunctor(entry_type* apEntries, unsigned int auiHash, const unsigned int& arKey, GridNode* const& arValue,
                                   NoOpPreviousValueFunctor& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pEntry = &apEntries[auiHash & (uiCapacity - 1)];
    if (pEntry->IsEmpty())
    {
        pEntry->Construct(arKey, arValue, pSentinel);
        --uiFree;
        return true;
    }
    entry_type* pIter = pEntry;
    do
    {
        if (pIter->kKey == arKey)
        {
            arFunctor(pIter->kValue);
            pIter->SetValue(arValue);
            return true;
        }
        pIter = pIter->GetNext();
    } while (pIter != pSentinel);

    entry_type* pFree = BSTScatterTableKernel_GetNewEntry_BSTSet(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[CalcHash(pEntry->kKey) & (uiCapacity - 1)];
    if (pEntry == pHome)
    {
        pFree->Construct(arKey, arValue, pEntry->GetNext());
        pEntry->SetNext(pFree);
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->GetNext() != pEntry)
            pPrev = pPrev->GetNext();
        memcpy_s(pFree, sizeof(entry_type), pEntry, sizeof(entry_type));
        pPrev->SetNext(pFree);
        pEntry->Construct(arKey, arValue, pSentinel);
    }
    return true;
}

// src: PC_PDB_2019 0x14024cf40
PowerGrid* PowerGrid::Split(TESObjectREFR* apNode0, TESObjectREFR* apNode1, BSScrapArray<TESObjectREFR*>* apNodesAdjToAPostSplit)
{
    PowerGrid* pNewGrid = 0;
    BSScrapArray<TESObjectREFR*> checkedNodesFrom0;
    BSScrapArray<TESObjectREFR*>& rNodes = apNodesAdjToAPostSplit ? *apNodesAdjToAPostSplit : checkedNodesFrom0;

    bool bSplit;
    if (!apNodesAdjToAPostSplit)
        bSplit = !CollectNodesExcludingEdge(apNode0, rNodes, apNode0, apNode1, true);
    else
        bSplit = apNodesAdjToAPostSplit->Find(apNode1) == (uint32_t)-1;

    GridNode* pNode0 = 0;
    kNodes.GetAt(apNode0->GetFormID(), pNode0);

    if (bSplit)
    {
        unsigned int uiConnection = 0;
        FindWire kFind = { uiConnection, apNode1 };
        pNode0->kConnections.ForEach(kFind);

        pNewGrid = new PowerGrid;

        AdjacencyTable::iterator it;
        it = kNodes.begin();
        while (it != kNodes.end())
        {
            unsigned int uinodeID = 0;
            GridNode* padjacencySet = 0;
            if (it.pEntry)
            {
                uinodeID = it.pEntry->kKey;
                padjacencySet = it.pEntry->kValue;
            }
            TESForm* pForm = TESForm::GetFormByNumericID(uinodeID);
            if (pForm && rNodes.Find(static_cast<TESObjectREFR*>(pForm)) == (uint32_t)-1)
            {
                pNewGrid->kNodes.Insert(uinodeID, padjacencySet);
                if (pForm == apNode1)
                {
                    GridConnection kConnection = { uinodeID, uiConnection };
                    padjacencySet->kConnections.Remove(kConnection);
                }
                it = kNodes.RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }

        GridConnection kConnection = { apNode1->GetFormID(), uiConnection };
        pNode0->kConnections.Remove(kConnection);
    }

    UpdatePower();
    if (pNewGrid)
        pNewGrid->UpdatePower();
    return pNewGrid;
}
}   // namespace ns_PowerUtils_PowerGrid_Split
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
