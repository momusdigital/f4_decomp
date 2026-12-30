// Functions of game/interface/InventoryUserUIInterface in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include <stddef.h>
#include "shared/BGSEquipIndex.h"
#include "TESObjectREFR.h"
#include "BSTEventSink.h"
#include "shared/BSTArrayConstIterator.h"

// @f4 0x140af0630  game/interface/InventoryUserUIInterface.cpp:1424
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_InventoryUserUIUtils_ItemChangeComparator_CompareItem {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = spInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
class TESObjectWEAP : public TESForm {
public:
  char weaponState[0x198 - sizeof(TESForm)];
  struct Data {
    char instanceData[0x137];
    unsigned char eType;
  } WeaponData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
class BGSInventoryItem {
public:
  TESForm *pObject;
  int GetInventoryValue(unsigned, bool) const;
  bool IsEquipped(unsigned) const;
};
class Actor {
public:
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const;
  float CalcArmorRating(const BGSInventoryItem &, unsigned) const;
};
extern Actor *pPlayer_2;
namespace nsInventoryUserUIInterface {
float GetInventoryDisplayDamageHelper(const BGSInventoryItem &, unsigned);
}
extern float InventoryUserUIUtils_ItemChangeComparator_fLeftHandDamage, InventoryUserUIUtils_ItemChangeComparator_fRightHandDamage, InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage;
extern int InventoryUserUIUtils_ItemChangeComparator_iLeftHandValue, InventoryUserUIUtils_ItemChangeComparator_iRightHandValue, InventoryUserUIUtils_ItemChangeComparator_iAmmoValue;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) const { return static_cast<T *>(this->data)[i]; }
  unsigned Find(const T &value) const {
    unsigned found = ~0u;
    unsigned i = 0;
    if (i < size) {
      T *p = static_cast<T *>(this->data);
      do {
        if (found != ~0u)
          break;
        if (*p == value)
          found = i;
        ++p;
      } while (++i < size);
    }
    return found;
  }
  void Add(const T &value) {
    unsigned i = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this),
                                  this->capacity, sizeof(T));
    if (i != ~0u)
      new (&(*this)[i]) T(value);
  }
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      size = 0;
    }
  }
};
template <class T, class U> struct BSTTuple {
  T first;
  U second;
};
namespace InventoryUserUIUtils {
class ItemChangeComparator {
public:
  BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator> ArmorRatingsA;
  int ArmorValuesA[32];
  void CompareItem(const BGSInventoryItem &, unsigned, float &, int &, bool,
                   bool) const throw();
};

// src: PC_PDB_2019 0x140af0630
void ItemChangeComparator::CompareItem(const BGSInventoryItem &arItem,
                                       unsigned auiStackID, float &arfStatDelta,
                                       int &ariValueDelta, bool abReturnDelta,
                                       bool abInContainer) const throw() {
  TESForm *object = arItem.pObject;
  switch (object->cFormType) {
  case 44: // Ammunition
    arfStatDelta = nsInventoryUserUIInterface::GetInventoryDisplayDamageHelper(
                       arItem, auiStackID) -
                   (abReturnDelta ? InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage : 0.0f);
    ariValueDelta = arItem.GetInventoryValue(auiStackID, false) -
                    (abReturnDelta ? InventoryUserUIUtils_ItemChangeComparator_iAmmoValue : 0);
    break;
  case 43: { // Weapon
    arfStatDelta = nsInventoryUserUIInterface::GetInventoryDisplayDamageHelper(
        arItem, auiStackID);
    ariValueDelta = arItem.GetInventoryValue(auiStackID, false);
    if (abReturnDelta) {
      arfStatDelta -= InventoryUserUIUtils_ItemChangeComparator_fLeftHandDamage + InventoryUserUIUtils_ItemChangeComparator_fRightHandDamage;
      ariValueDelta -= InventoryUserUIUtils_ItemChangeComparator_iLeftHandValue + InventoryUserUIUtils_ItemChangeComparator_iRightHandValue;
      TESObjectWEAP *weapon = static_cast<TESObjectWEAP *>(arItem.pObject);
      TESObjectWEAP *current;
      {
        BGSObjectInstanceT<TESObjectWEAP> equippedWeapon =
            pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        current = static_cast<TESObjectWEAP *>(equippedWeapon.pObject);
      }
      if (current) {
        if (current->WeaponData.eType == 7 && weapon->WeaponData.eType != 7)
          arfStatDelta -= InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage;
        else if (current->WeaponData.eType != 7 &&
                 weapon->WeaponData.eType == 7)
          arfStatDelta += InventoryUserUIUtils_ItemChangeComparator_fAmmoDamage;
      }
    }
    break;
  }
  case 29: { // Armor
    BGSObjectInstance armorInst(object, 0);
    unsigned slots = object->GetFilledSlots();
    bool equipped = !abInContainer && arItem.IsEquipped(auiStackID);
    float armorRating;
    if (equipped && abReturnDelta)
      armorRating = 0.0f;
    else {
      float rating = pPlayer_2->CalcArmorRating(arItem, ~0u);
      int base = static_cast<int>(rating);
      armorRating = static_cast<float>(base + (rating - base >= 0.5f));
    }
    arfStatDelta = armorRating;
    ariValueDelta = arItem.GetInventoryValue(auiStackID, false);
    if (abReturnDelta) {
      BSTArray<TESForm *, BSScrapArrayAllocator> formsA;
      for (unsigned i = 0; !equipped && i < 32; ++i) {
        if ((slots & (1u << i)) == 0)
          continue;
        const BSTTuple<float, TESForm *> *ratings =
            static_cast<const BSTTuple<float, TESForm *> *>(ArmorRatingsA.data);
        if (formsA.Find(ratings[i].second) == ~0u) {
          arfStatDelta -= ratings[i].first;
          formsA.Add(ratings[i].second);
          ariValueDelta -= ArmorValuesA[i];
        }
      }
    }
    break;
  }
  }
}
} // namespace InventoryUserUIUtils
}   // namespace ns_InventoryUserUIUtils_ItemChangeComparator_CompareItem
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140af3ca0  game/interface/InventoryUserUIInterface.h:305
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_InventoryUserUIInterface_lambda_446b67ed_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140af3ca0 (function and parameter names, capture and member names); src: PDB 1.10.155 (layouts below)

namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

class TESBoundObject;




template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() throw() {}
    BSTArray(const BSTArray& arOther) throw() : TAllocator(static_cast<const TAllocator&>(arOther)) {}
    ~BSTArray() throw()
    {
        if (TAllocator::QBuffer())
        {
            T* pItem = static_cast<T*>(TAllocator::QBuffer());
            const unsigned int remaining = size;
            for (unsigned int i = 0; i < remaining; ++i)
                pItem[i].~T();
            TAllocator::Deallocate();
            size = 0;
        }
    }

    unsigned int QSize() const throw() { return size; }

    BSTArrayConstIterator<T> begin() const throw()
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(TAllocator::data));
    }
    BSTArrayConstIterator<T> end() const throw()
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(TAllocator::data) + size);
    }

    const T& operator[](unsigned int aiIndex) const throw() { return static_cast<const T*>(TAllocator::QBuffer())[aiIndex]; }

    template <class TValue, class TAllocator2>
    bool CopyTo(BSTArray<TValue, TAllocator2>& arOther) const throw();

    bool Insert(unsigned int aiIndex, const T& arItem) throw()
    {
        bool bInserted = InsertUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), TAllocator::QBuffer(), TAllocator::QAllocSize(), aiIndex, sizeof(T));
        if (bInserted)
        {
            struct Inserted { T* value; } item = { static_cast<T*>(TAllocator::QBuffer()) + aiIndex };
            if (item.value)
                new (item.value) T(arItem);
        }
        return bInserted;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() throw() {}
};

template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocatorCore() throw() : uiAllocSize(0), uiUsingInternalBuffer(1) {}
    BSTSmallArrayHeapAllocatorCore(const BSTSmallArrayHeapAllocatorCore& arOther) throw() : uiAllocSize(0), uiUsingInternalBuffer(1) {}

    void Deallocate() throw();
    void* QBuffer() throw() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const throw() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <int iSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
};

template <class T, int iCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<iCount * sizeof(T)> >
{
public:
    typedef BSTArray<T, BSTSmallArrayHeapAllocator<iCount * sizeof(T)> > BaseArray;

    BSTSmallArray() throw() {}
    BSTSmallArray(const BSTSmallArray& arOther) throw() : BaseArray(arOther) { arOther.CopyTo(*this); }
    const T& operator[](unsigned int aiIndex) const throw()
    {
        const unsigned char* p = reinterpret_cast<const unsigned char*>(this);
        const void* pData = (*reinterpret_cast<const unsigned int*>(p) & 0x80000000u) ? static_cast<const void*>(p + 8) : *reinterpret_cast<void* const*>(p + 8);
        return static_cast<const T*>(pData)[aiIndex];
    }
    unsigned int QSize() const throw() { return this->size; }
};

struct InvInterfaceStateChangeEvent
{
    enum EVENT_TYPE
    {
        ItemAdded = 0
    };

    InvInterfaceStateChangeEvent(EVENT_TYPE aeType, unsigned int auiItemIndex) throw() : eType(aeType), uiItemIndex(auiItemIndex) {}

    EVENT_TYPE eType;
    unsigned int uiItemIndex;
};

template <class TEvent>
class BSTEventSource
{
public:
    void Notify(const TEvent& arEvent) throw();

    BSSpinLock mLock;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

class HandleBits
{
public:
    HandleBits() throw() : iBits(0) {}
    HandleBits(const HandleBits& a) throw() : iBits(a.iBits) {}
    unsigned int iBits;
};
class CopyHandle : public HandleBits
{
public:
    CopyHandle() throw() {}
    CopyHandle(const CopyHandle& a) throw() : HandleBits(a) {}
};
namespace InventoryInterface
{
class Handle;
}

// InventoryInterface::Handle construction (src: PDB 1.10.155); no public name is known for this address.
void InventoryInterface_Handle_ctor_BGSInventoryInterface(InventoryInterface::Handle* apHandle, const InventoryInterface::Handle& arOther) throw();
void InventoryInterface_Handle_ctor_TESBoundObject(InventoryInterface::Handle* apHandle, const CopyHandle* ahItemOwner, TESBoundObject* apObject) throw();

namespace InventoryInterface
{
class Handle
{
public:
    Handle(CopyHandle ahItemOwner, TESBoundObject* apObject) throw() { InventoryInterface_Handle_ctor_TESBoundObject(this, &ahItemOwner, apObject); }
    Handle(const Handle& arOther) throw() { InventoryInterface_Handle_ctor_BGSInventoryInterface(this, arOther); }
    ~Handle() throw();

    unsigned int uiID;
};
}

class InventoryUserUIInterfaceEntry
{
public:
    InventoryUserUIInterfaceEntry(const InventoryUserUIInterfaceEntry& arOther) throw() : hInvHandle(arOther.hInvHandle), usStackIndexA(arOther.usStackIndexA) {}
    InventoryUserUIInterfaceEntry(CopyHandle ahItemOwner, TESBoundObject* apObject, unsigned int auiStackID) throw() : hInvHandle(ahItemOwner, apObject), usStackIndexA()
    {
        AddStackID(auiStackID);
    }

    void AddStackID(unsigned int auiStackID) throw();

    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

namespace InventoryUserUIUtils
{
struct ItemChangeComparator
{
    ItemChangeComparator();
    ItemChangeComparator(const ItemChangeComparator& arOther);

    uint8_t unknown000[0x98];
};

class ItemSorter : public ItemChangeComparator
{
public:
    static int Sort(unsigned int auiItemA, unsigned int auiItemB, unsigned int auiStackA, unsigned int auiStackB, bool abSortByCategory, ItemChangeComparator aComparator);

    int operator()(const InventoryUserUIInterfaceEntry& arA, const InventoryUserUIInterfaceEntry& arB) const;

    bool SortByCategory;
};

// @f4-second-body 0x140af0a60
int ItemSorter::operator()(const InventoryUserUIInterfaceEntry& arA, const InventoryUserUIInterfaceEntry& arB) const
{
    return Sort(arA.hInvHandle.uiID, arB.hInvHandle.uiID, arA.usStackIndexA[0], arB.usStackIndexA[0], SortByCategory, *this);
}
}

class InventoryUserUIInterface
{
public:
    BSTEventSource<InvInterfaceStateChangeEvent> stateChangeEventSource;
    CopyHandle hInventoryHandle;
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> aEntries;
};

class BGSInventoryItem
{
public:
    class Stack;

    TESBoundObject* pObject;
    void* spStackDataUnknown010;
};

// @f4-second-body 0x140a980e0
template <class T, class TCompare, class TAllocator, class TValue>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, TAllocator>& arArray, const TValue& arItem, const TCompare& arCompare, bool& arFound) throw()
{
    arFound = false;
    unsigned int uiIndex = (unsigned int)-1;
    int iLow = 0;
    if (arArray.QSize() == 0)
        return iLow;
    int iHigh = (int)arArray.QSize() - 1;
    while (iLow <= iHigh && uiIndex == (unsigned int)-1)
    {
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iResult = arCompare(arItem, arArray[iMid]);
        if (iResult > 0)
            iLow = iMid + 1;
        else if (iResult < 0)
            iHigh = iMid - 1;
        else
        {
            uiIndex = iMid;
            arFound = true;
        }
    }
    if (uiIndex == (unsigned int)-1)
        return iLow;
    return uiIndex;
}

template <class T, class TCompare, class TAllocator>
unsigned int SortedInsert(BSTArray<T, TAllocator>& arArray, const T& arValue, const TCompare& arFunctor) throw()
{
    bool bFound;
    unsigned int index = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFound);
    if (index != (unsigned int)-1)
        arArray.Insert(index, arValue);
    return index;
}

struct ValidationFunctor;

struct InventoryStackGrouper
{
    InventoryStackGrouper(BSScrapArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > >& arProcessedStacks, unsigned short& ausUIStackID, const ValidationFunctor& arValidationFunctor, const BGSInventoryItem& arItem) : processedStacks(arProcessedStacks), uistackID(ausUIStackID), arValidationFunc(arValidationFunctor), arItemCapture(arItem) {}

    BSScrapArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > >& processedStacks;
    unsigned short& uistackID;
    const ValidationFunctor& arValidationFunc;
    const BGSInventoryItem& arItemCapture;
};

struct AddEntriesFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;

    const ValidationFunctor& arValidationFunc;
    InventoryUserUIInterface* __this;
    const InventoryUserUIUtils::ItemSorter& arSortingFunc;
};

// BGSInventoryItem::ForEachStack (src: PDB 1.10.155), bound by address for the collected-stacks functor type.
BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_35531029(const BGSInventoryItem* apItem, const InventoryStackGrouper& arFunctor) throw();

// The call operator of this function's lambda (src: PDB 1.10.155); no public name is known for this address.
static_assert(sizeof(InventoryUserUIInterfaceEntry)==32,"entry stride");
static_assert(offsetof(AddEntriesFunctor,__this)==8,"interface");
static_assert(sizeof(AddEntriesFunctor)==24,"captures");
static_assert(offsetof(InventoryUserUIInterface,hInventoryHandle)==88,"handle");
static_assert(offsetof(InventoryUserUIInterface,aEntries)==96,"entries");
static_assert(offsetof(InventoryUserUIInterfaceEntry,usStackIndexA)==8,"indices");
static_assert(offsetof(BSTSmallArrayHeapAllocatorCore,Buffer)==8,"buffer");
static_assert(offsetof(BGSInventoryItem,pObject)==0,"object");
BSContainer::ForEachResult InventoryUserUIInterface_lambda_446b67ed_operator_call(const AddEntriesFunctor* apClosure, const BGSInventoryItem& arItem)
{
    BSScrapArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > > processedStacksA;
    unsigned short uistackID = 0;
    BGSInventoryItem_ForEachStack_lambda_35531029(&arItem, InventoryStackGrouper(processedStacksA, uistackID, apClosure->arValidationFunc, arItem));

    BSTArrayConstIterator<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > > it = processedStacksA.begin();
    BSTArrayConstIterator<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > > end = processedStacksA.end();
    for (; it != end; ++it)
    {
        const BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> >& processedStack = *it;
        InventoryUserUIInterfaceEntry newEntry(apClosure->__this->hInventoryHandle, arItem.pObject, processedStack.Second[0]);
        for (unsigned int i = 1; i < processedStack.Second.QSize(); ++i)
            newEntry.AddStackID(processedStack.Second[i]);

        unsigned int uiItemIndex = SortedInsert(apClosure->__this->aEntries, newEntry, apClosure->arSortingFunc);

        InvInterfaceStateChangeEvent newAddEvent(InvInterfaceStateChangeEvent::ItemAdded, uiItemIndex);
        apClosure->__this->stateChangeEventSource.Notify(newAddEvent);
    }

    return BSContainer::Continue;
}
}   // namespace ns_InventoryUserUIInterface_lambda_446b67ed_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140af40b0  game/interface/InventoryUserUIInterface.h:305
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_InventoryUserUIInterface_lambda_aca54ab5_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140af40b0 (function and parameter names, capture and member names); src: PDB 1.10.155 (layouts below)

namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

class TESBoundObject;




template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() throw() {}
    BSTArray(const BSTArray& arOther) throw() : TAllocator(static_cast<const TAllocator&>(arOther)) {}
    ~BSTArray() throw()
    {
        if (TAllocator::QBuffer())
        {
            T* pItem = static_cast<T*>(TAllocator::QBuffer());
            const unsigned int remaining = size;
            for (unsigned int i = 0; i < remaining; ++i)
                pItem[i].~T();
            TAllocator::Deallocate();
            size = 0;
        }
    }

    unsigned int QSize() const throw() { return size; }

    BSTArrayConstIterator<T> begin() const throw()
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(TAllocator::data));
    }
    BSTArrayConstIterator<T> end() const throw()
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(TAllocator::data) + size);
    }

    const T& operator[](unsigned int aiIndex) const throw() { return static_cast<const T*>(TAllocator::QBuffer())[aiIndex]; }

    template <class TValue, class TAllocator2>
    bool CopyTo(BSTArray<TValue, TAllocator2>& arOther) const throw();

    bool Insert(unsigned int aiIndex, const T& arItem) throw()
    {
        bool bInserted = InsertUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), TAllocator::QBuffer(), TAllocator::QAllocSize(), aiIndex, sizeof(T));
        if (bInserted)
        {
            struct Inserted { T* value; } item = { static_cast<T*>(TAllocator::QBuffer()) + aiIndex };
            if (item.value)
                new (item.value) T(arItem);
        }
        return bInserted;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() throw() {}
};

template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocatorCore() throw() : uiAllocSize(0), uiUsingInternalBuffer(1) {}
    BSTSmallArrayHeapAllocatorCore(const BSTSmallArrayHeapAllocatorCore& arOther) throw() : uiAllocSize(0), uiUsingInternalBuffer(1) {}

    void Deallocate() throw();
    void* QBuffer() throw() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const throw() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <int iSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
};

template <class T, int iCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<iCount * sizeof(T)> >
{
public:
    typedef BSTArray<T, BSTSmallArrayHeapAllocator<iCount * sizeof(T)> > BaseArray;

    BSTSmallArray() throw() {}
    BSTSmallArray(const BSTSmallArray& arOther) throw() : BaseArray(arOther) { arOther.CopyTo(*this); }
    const T& operator[](unsigned int aiIndex) const throw()
    {
        const unsigned char* p = reinterpret_cast<const unsigned char*>(this);
        const void* pData = (*reinterpret_cast<const unsigned int*>(p) & 0x80000000u) ? static_cast<const void*>(p + 8) : *reinterpret_cast<void* const*>(p + 8);
        return static_cast<const T*>(pData)[aiIndex];
    }
    unsigned int QSize() const throw() { return this->size; }
};

struct InvInterfaceStateChangeEvent
{
    enum EVENT_TYPE
    {
        ItemAdded = 0
    };

    InvInterfaceStateChangeEvent(EVENT_TYPE aeType, unsigned int auiItemIndex) throw() : eType(aeType), uiItemIndex(auiItemIndex) {}

    EVENT_TYPE eType;
    unsigned int uiItemIndex;
};

template <class TEvent>
class BSTEventSource
{
public:
    void Notify(const TEvent& arEvent) throw();

    BSSpinLock mLock;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

class HandleBits
{
public:
    HandleBits() throw() : iBits(0) {}
    HandleBits(const HandleBits& a) throw() : iBits(a.iBits) {}
    unsigned int iBits;
};
class CopyHandle : public HandleBits
{
public:
    CopyHandle() throw() {}
    CopyHandle(const CopyHandle& a) throw() : HandleBits(a) {}
};
namespace InventoryInterface
{
class Handle;
}

// InventoryInterface::Handle construction (src: PDB 1.10.155); no public name is known for this address.
void InventoryInterface_Handle_ctor_BGSInventoryInterface(InventoryInterface::Handle* apHandle, const InventoryInterface::Handle& arOther) throw();
void InventoryInterface_Handle_ctor_TESBoundObject(InventoryInterface::Handle* apHandle, const CopyHandle* ahItemOwner, TESBoundObject* apObject) throw();

namespace InventoryInterface
{
class Handle
{
public:
    Handle(CopyHandle ahItemOwner, TESBoundObject* apObject) throw() { InventoryInterface_Handle_ctor_TESBoundObject(this, &ahItemOwner, apObject); }
    Handle(const Handle& arOther) throw() { InventoryInterface_Handle_ctor_BGSInventoryInterface(this, arOther); }
    ~Handle() throw();

    unsigned int uiID;
};
}

class InventoryUserUIInterfaceEntry
{
public:
    InventoryUserUIInterfaceEntry(const InventoryUserUIInterfaceEntry& arOther) throw() : hInvHandle(arOther.hInvHandle), usStackIndexA(arOther.usStackIndexA) {}
    InventoryUserUIInterfaceEntry(CopyHandle ahItemOwner, TESBoundObject* apObject, unsigned int auiStackID) throw() : hInvHandle(ahItemOwner, apObject), usStackIndexA()
    {
        AddStackID(auiStackID);
    }

    void AddStackID(unsigned int auiStackID) throw();

    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

namespace InventoryUserUIUtils
{
struct ItemChangeComparator
{
    ItemChangeComparator();
    ItemChangeComparator(const ItemChangeComparator& arOther);

    uint8_t unknown000[0x98];
};

class ItemSorter : public ItemChangeComparator
{
public:
    static int Sort(unsigned int auiItemA, unsigned int auiItemB, unsigned int auiStackA, unsigned int auiStackB, bool abSortByCategory, ItemChangeComparator aComparator);

    int operator()(const InventoryUserUIInterfaceEntry& arA, const InventoryUserUIInterfaceEntry& arB) const;

    bool SortByCategory;
};

// @f4-second-body 0x140af0a60
int ItemSorter::operator()(const InventoryUserUIInterfaceEntry& arA, const InventoryUserUIInterfaceEntry& arB) const
{
    return Sort(arA.hInvHandle.uiID, arB.hInvHandle.uiID, arA.usStackIndexA[0], arB.usStackIndexA[0], SortByCategory, *this);
}
}

class InventoryUserUIInterface
{
public:
    BSTEventSource<InvInterfaceStateChangeEvent> stateChangeEventSource;
    CopyHandle hInventoryHandle;
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> aEntries;
};

class BGSInventoryItem
{
public:
    class Stack;

    TESBoundObject* pObject;
    void* spStackDataUnknown010;
};

// @f4-second-body 0x140a980e0
template <class T, class TCompare, class TAllocator, class TValue>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, TAllocator>& arArray, const TValue& arItem, const TCompare& arCompare, bool& arFound) throw()
{
    arFound = false;
    unsigned int uiIndex = (unsigned int)-1;
    int iLow = 0;
    if (arArray.QSize() == 0)
        return iLow;
    int iHigh = (int)arArray.QSize() - 1;
    while (iLow <= iHigh && uiIndex == (unsigned int)-1)
    {
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iResult = arCompare(arItem, arArray[iMid]);
        if (iResult > 0)
            iLow = iMid + 1;
        else if (iResult < 0)
            iHigh = iMid - 1;
        else
        {
            uiIndex = iMid;
            arFound = true;
        }
    }
    if (uiIndex == (unsigned int)-1)
        return iLow;
    return uiIndex;
}

template <class T, class TCompare, class TAllocator>
unsigned int SortedInsert(BSTArray<T, TAllocator>& arArray, const T& arValue, const TCompare& arFunctor) throw()
{
    bool bFound;
    unsigned int index = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFound);
    if (index != (unsigned int)-1)
        arArray.Insert(index, arValue);
    return index;
}

struct ValidationFunctor;

struct StackCollectingFunctor
{
    StackCollectingFunctor(BSScrapArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > >& arProcessedStacks, unsigned short& ausUIStackID, const ValidationFunctor& arValidationFunctor, const BGSInventoryItem& arItem) : processedStacks(arProcessedStacks), uistackID(ausUIStackID), arValidationFunc(arValidationFunctor), arItemCapture(arItem) {}

    BSScrapArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > >& processedStacks;
    unsigned short& uistackID;
    const ValidationFunctor& arValidationFunc;
    const BGSInventoryItem& arItemCapture;
};

struct AddEntriesFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;

    const ValidationFunctor& arValidationFunc;
    InventoryUserUIInterface* __this;
    const InventoryUserUIUtils::ItemSorter& arSortingFunc;
};

// BGSInventoryItem::ForEachStack (src: PDB 1.10.155), bound by address for the collected-stacks functor type.
BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_af80ec7b(const BGSInventoryItem* apItem, const StackCollectingFunctor& arFunctor) throw();

// The call operator of this function's lambda (src: PDB 1.10.155); no public name is known for this address.
static_assert(sizeof(InventoryUserUIInterfaceEntry)==32,"entry stride");
static_assert(offsetof(AddEntriesFunctor,__this)==8,"interface");
static_assert(sizeof(AddEntriesFunctor)==24,"captures");
static_assert(offsetof(InventoryUserUIInterface,hInventoryHandle)==88,"handle");
static_assert(offsetof(InventoryUserUIInterface,aEntries)==96,"entries");
static_assert(offsetof(InventoryUserUIInterfaceEntry,usStackIndexA)==8,"indices");
static_assert(offsetof(BSTSmallArrayHeapAllocatorCore,Buffer)==8,"buffer");
static_assert(offsetof(BGSInventoryItem,pObject)==0,"object");
BSContainer::ForEachResult InventoryUserUIInterface_lambda_aca54ab5_operator_call(const AddEntriesFunctor* apClosure, const BGSInventoryItem& arItem)
{
    BSScrapArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > > processedStacksA;
    unsigned short uistackID = 0;
    BGSInventoryItem_ForEachStack_lambda_af80ec7b(&arItem, StackCollectingFunctor(processedStacksA, uistackID, apClosure->arValidationFunc, arItem));

    BSTArrayConstIterator<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > > it = processedStacksA.begin();
    BSTArrayConstIterator<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > > end = processedStacksA.end();
    for (; it != end; ++it)
    {
        const BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> >& processedStack = *it;
        InventoryUserUIInterfaceEntry newEntry(apClosure->__this->hInventoryHandle, arItem.pObject, processedStack.Second[0]);
        for (unsigned int i = 1; i < processedStack.Second.QSize(); ++i)
            newEntry.AddStackID(processedStack.Second[i]);

        unsigned int uiItemIndex = SortedInsert(apClosure->__this->aEntries, newEntry, apClosure->arSortingFunc);

        InvInterfaceStateChangeEvent newAddEvent(InvInterfaceStateChangeEvent::ItemAdded, uiItemIndex);
        apClosure->__this->stateChangeEventSource.Notify(newAddEvent);
    }

    return BSContainer::Continue;
}
}   // namespace ns_InventoryUserUIInterface_lambda_aca54ab5_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
