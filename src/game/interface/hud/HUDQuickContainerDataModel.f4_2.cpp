// Functions of game/interface/hud/HUDQuickContainerDataModel in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <type_traits>
#include "BSScrapArray.h"
#include <new>
#include "shared/BSTValueEventSink.h"
#include "types/BSFixedStringCS.h"
#include "types/TESObject.h"
#include "types/ExtraDataList.h"
#include "types/TESContainer.h"
#include "enums/UserEvents.h"

// @f4 0x140a90060  game/interface/hud/HUDQuickContainerDataModel.cpp:397
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HUDQuickContainerDataModel_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

class MenuOpenCloseEvent;
class MenuModeChangeEvent;
struct OpenContainerMenuEventData;
struct HUDModeEvent;
struct TESContainerChangedEvent;
struct ClearQuickContainerEvent;
class ViewCasterUpdateEvent;
class IsPipboyActiveEvent;
class RolloverSuppressedEvent;
class QuickContainerStateEvent;
class BlockPipboyOpeningEvent;
struct InvInterfaceStateChangeEvent;
class InventoryUserUIInterfaceEntry;

template <typename Event> class BSTEventSource;
template <typename Event> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual int ProcessEvent(const Event &, BSTEventSource<Event> *) = 0;
};
template <typename Event> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<Event> *);
  ~BSTEventSource();
  char registry[0x58];
};
template <class Event> struct GlobalEventSource {
  char singletonData[0x10];
  BSTEventSource<Event> source;
};
struct UI {
  char singletonData[24];
  BSTEventSource<MenuOpenCloseEvent> menuOpenClose;
  BSTEventSource<MenuModeChangeEvent> menuMode;
};
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern GlobalEventSource<HUDModeEvent> *BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
extern GlobalEventSource<OpenContainerMenuEventData> *BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData;
extern GlobalEventSource<ClearQuickContainerEvent> *BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent;
extern GlobalEventSource<IsPipboyActiveEvent> *BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent;
extern GlobalEventSource<ViewCasterUpdateEvent> *BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent;
extern void TESObjectREFR_Events_UnregisterForContainerChanged(BSTEventSink<TESContainerChangedEvent> *);

template <class T> struct BSTOptional {
  typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
  bool engaged;
  ~BSTOptional() {
    if (engaged) {
      reinterpret_cast<T *>(&storage)->~T();
      engaged = false;
    }
  }
};
template <>
class BSTValueEventSink<IsPipboyActiveEvent> : public BSTEventSink<IsPipboyActiveEvent> {
public:
  BSTOptional<bool> active;
  bool changed;
  BSSpinLock lock;
  virtual int ProcessEvent(const IsPipboyActiveEvent &, BSTEventSource<IsPipboyActiveEvent> *);
  virtual ~BSTValueEventSink() {
    if (BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent)
      BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent->source.UnregisterSink(this);
  }
};
struct ViewCasterData {
  char castData[0x30];
};
struct __declspec(align(8)) ViewCasterResult {
  BSTOptional<ViewCasterData> value;
};
template <>
class BSTValueEventSink<ViewCasterUpdateEvent> : public BSTEventSink<ViewCasterUpdateEvent> {
public:
  BSTOptional<ViewCasterResult> result;
  bool changed;
  BSSpinLock lock;
  virtual int ProcessEvent(const ViewCasterUpdateEvent &, BSTEventSource<ViewCasterUpdateEvent> *);
  virtual ~BSTValueEventSink() {
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent)
      BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent->source.UnregisterSink(this);
  }
};
template <class Event> class BSTValueEventSource {
public:
  virtual ~BSTValueEventSource();
  char valueState[16];
};
template <> class BSTValueEventSource<QuickContainerStateEvent> {
public:
  virtual ~BSTValueEventSource();
  bool QHasValue() const;
  char stateData[0xa0];
  BSFixedStringCS ButtonName;
  char eventData[0x20];
};
extern void BSFixedString_dtor(BSFixedString *);
extern void BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(void *, bool);
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  ~BSTArray();
};
template <> inline BSTArray<BSFixedString, BSTArrayHeapAllocator>::~BSTArray() {
  BSFixedString *strings = static_cast<BSFixedString *>(data);
  if (strings) {
    unsigned count = size;
    if (count) {
      size_t remaining = count;
      do {
        BSFixedString_dtor(strings++);
      } while (--remaining);
    }
    Deallocate();
    size = 0;
  }
}
template <> inline BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::~BSTArray() {
  BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(this, true);
}
class InventoryUserUIInterface {
public:
  BSTEventSource<InvInterfaceStateChangeEvent> eventSource;
  char inventoryState[8];
  BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> Entries;
  char inventoryOwner[8];
};
struct HUDModes {
  BSTArray<BSFixedString, BSTArrayHeapAllocator> Modes;
  unsigned modeFlags;
};
class BSInputEventUser {
public:
  virtual ~BSInputEventUser() {}
  bool inputEnabled;
};
class ControlMap;
extern ControlMap *BSTSingletonSDMBase_pinstanceS_ControlMap;
extern bool ControlMap_PopInputContext(ControlMap *, int);
class HUDQuickContainerDataModel : public BSInputEventUser,
                                   public BSTEventSink<MenuOpenCloseEvent>,
                                   public BSTEventSink<HUDModeEvent>,
                                   public BSTEventSink<OpenContainerMenuEventData>,
                                   public BSTEventSink<TESContainerChangedEvent>,
                                   public BSTEventSink<ClearQuickContainerEvent>,
                                   public BSTEventSink<MenuModeChangeEvent> {
public:
  virtual ~HUDQuickContainerDataModel();
  virtual int ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
  virtual int ProcessEvent(const HUDModeEvent &, BSTEventSource<HUDModeEvent> *);
  virtual int ProcessEvent(const OpenContainerMenuEventData &,
                           BSTEventSource<OpenContainerMenuEventData> *);
  virtual int ProcessEvent(const TESContainerChangedEvent &,
                           BSTEventSource<TESContainerChangedEvent> *);
  virtual int ProcessEvent(const ClearQuickContainerEvent &,
                           BSTEventSource<ClearQuickContainerEvent> *);
  virtual int ProcessEvent(const MenuModeChangeEvent &, BSTEventSource<MenuModeChangeEvent> *);
  BSTValueEventSource<QuickContainerStateEvent> QuickContainerState;
  BSTValueEventSource<RolloverSuppressedEvent> RolloverSuppressed;
  BSTValueEventSource<BlockPipboyOpeningEvent> BlockPipboyOpening;
  BSTValueEventSink<ViewCasterUpdateEvent> ViewCasterEvent;
  BSTValueEventSink<IsPipboyActiveEvent> IsPipboyActive;
  InventoryUserUIInterface InvInterface;
  HUDModes ValidHUDModes;
  BSTArray<BSFixedString, BSTArrayHeapAllocator> OverridingMenusA;
  BSTOptional<float> LastRepeatTime;
  int TopItemIndex, SelectedItemIndex, TotalItemCount, ExcludingMenusOpenCounter;
  bool RefreshContainerSize, ReceivedActivatePress, NextContainerActivated;
};
// src: PC_PDB_2019 0x140a90060
HUDQuickContainerDataModel::~HUDQuickContainerDataModel() {
  if (BSTSingletonSDMBase_pinstanceS_ControlMap && QuickContainerState.QHasValue()) {
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_QUICKCONTAINERMENU);
    if (QuickContainerState.ButtonName.QLength())
      ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_QUICKCONTAINERMENU_PERK);
  }
  BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->menuMode.UnregisterSink(this);
  if (BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent)
    BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent->source.UnregisterSink(this);
  TESObjectREFR_Events_UnregisterForContainerChanged(this);
  if (BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData)
    BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData->source.UnregisterSink(this);
  if (BSTSingletonSDMBase_pinstanceS_HUDModeEvent)
    BSTSingletonSDMBase_pinstanceS_HUDModeEvent->source.UnregisterSink(this);
  BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->menuOpenClose.UnregisterSink(this);
}
}   // namespace ns_HUDQuickContainerDataModel_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140a98890  shared/misc/BGSInventoryItem.h:265
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSInventoryItem_ForEachStack_lambda_1fa819fc {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


class TESBoundObject : public TESObject
{
};


struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

template <uint32_t T_LOCAL_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiCapacity = 0;
        bLocal = 1;
    }

    void* QBuffer()
    {
        return bLocal ? aLocal : pHeap;
    }

    uint32_t QAllocSize() const
    {
        return uiCapacity;
    }

    bool HasAllocated() const
    {
        return bLocal != 0 || pHeap != 0;
    }

    union
    {
        uint8_t aLocal[T_LOCAL_SIZE];
        void* pHeap;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(const BSTArray& arOther);
    ~BSTArray()
    {
        if (this->HasAllocated())
        {
            Allocator::Deallocate();
            this->size = 0;
        }
    }

    T* begin()
    {
        T* p = 0;
        if (this->size)
        {
            p = static_cast<T*>(this->QBuffer());
        }
        return p;
    }

    T* end()
    {
        if (!this->size)
        {
            return 0;
        }
        return static_cast<T*>(this->QBuffer()) + this->size;
    }

    uint32_t push_back(const T& arValue)
    {
        uint32_t uiIndex = this->AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this),
            this->QAllocSize(),
            sizeof(T));
        if (uiIndex != 0xFFFFFFFFu)
        {
            T* pSlot = static_cast<T*>(this->QBuffer()) + uiIndex;
            if (pSlot)
            {
                ::new (pSlot) T(arValue);
            }
        }
        return uiIndex;
    }
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t aStackHeader[0x10];
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        ExtraDataList* pExtra;
    };

    template <class Functor>
    BSContainer::ForEachResult ForEachStack(const Functor& arFunctor) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

namespace InventoryUserUIUtils
{
    bool IsValidItem(const BGSInventoryItem& arItem, uint32_t auiStackIndex);
}


struct QuickContainerGroupedStack
{
    const BGSInventoryItem::Stack* pStack;
    BSTArray<uint16_t, BSTSmallArrayHeapAllocator<8> > aStackIDs;
};

struct QuickContainerStackGrouper
{
    BSTArray<QuickContainerGroupedStack, BSScrapArrayAllocator>& rGroupedStacks;
    uint16_t& rStackIndex;
    void* pUnusedCapture;
    const BGSInventoryItem& rItem;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        bool bFound = false;
        for (QuickContainerGroupedStack& rEntry : rGroupedStacks)
        {
            const ExtraDataList* pOther = rEntry.pStack->pExtra;
            if (!arStack.pExtra->CompareListForUI(*pOther))
            {
                rEntry.aStackIDs.push_back(rStackIndex);
                bFound = true;
            }
        }

        if (!bFound)
        {
            const BGSInventoryItem* pItem = &rItem;
            if (InventoryUserUIUtils::IsValidItem(*pItem, rStackIndex) ||
                TESContainer::IsGold(pItem->pObject))
            {
                QuickContainerGroupedStack kEntry;
                kEntry.pStack = &arStack;
                kEntry.aStackIDs.push_back(rStackIndex);
                rGroupedStacks.push_back(kEntry);
            }
        }

        ++rStackIndex;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140a98890
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<QuickContainerStackGrouper>(
    const QuickContainerStackGrouper& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const Stack* pStack = spStackData.pObject;
    while (eResult == BSContainer::kContinue)
    {
        if (!pStack)
        {
            break;
        }
        eResult = arFunctor(*pStack);
        pStack = pStack->spNextStack.pObject;
    }
    return eResult;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_1fa819fc
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
