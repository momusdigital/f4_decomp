// Functions of game/interface/menus/ContainerMenuBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "shared/InvInterfaceStateChangeEvent.h"
#include "types/ScrapHeap.h"
#include "types/ExtraDataList.h"

// @f4 0x140b0e270  game/interface/InventoryUserUIInterface.h:311
namespace ns_ContainerMenuBase_lambda_626af7a8_operator_call {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The core of BSTSmallArrayHeapAllocator: the capacity and a "local storage" flag.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_SmallFunctor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

class Unknown_IndexArray;

// BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >::BSTArray(const BSTArray&).  src: f4decomp_symbols.json
void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(Unknown_IndexArray* apArray, const Unknown_IndexArray& arCopy);

// A BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >.  src: PC_PDB_2019 (layout)
class Unknown_IndexArray {
public:
    Unknown_IndexArray()
    {
        allocator.uiCapacity = 0;
        allocator.bLocal = 1;
        BSTArrayBase_ctor(&base);
    }
    Unknown_IndexArray(const Unknown_IndexArray& arCopy) { BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(this, arCopy); }
    ~Unknown_IndexArray()
    {
        if (Data()) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    uint16_t* Data()
    {
        uint16_t* pData;
        if (allocator.bLocal) {
            pData = local;
        } else {
            pData = static_cast<uint16_t*>(heap);
        }
        return pData;
    }

    void Add(const uint16_t& item)
    {
        Unknown_SmallFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.uiCapacity, sizeof(uint16_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            uint16_t* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint16_t local[4];
    };
    BSTArrayBase base;
};




// A BSTSmartPointer<ExtraDataList>.  src: PC_PDB_2019 (BGSInventoryItem::Stack::spExtra)
class Unknown_ExtraPtr {
public:
    ExtraDataList* operator->() const { return pObject; }
    ExtraDataList& operator*() const { return *pObject; }

    ExtraDataList* pObject;
};

// A stack of an inventory item.  src: PC_PDB_2019 BGSInventoryItem::Stack
class Unknown_Stack {
public:
    virtual ~Unknown_Stack();

    uint32_t uiRefCount;
    Unknown_Stack* spNextStack;
    Unknown_ExtraPtr spExtra;
    uint32_t uiCount;
    uint16_t usFlags;
};

// The stacks that show as one entry, and their indices.  src: PC_PDB_2019 0x140b0e270 (local newEntryInfo)
struct Unknown_EntryInfo {
    const Unknown_Stack* pStack;
    Unknown_IndexArray StackIndices;
};

// A position in the entry array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_EntryInfo* item) : item(item) {}
    Unknown_EntryInfo*& Get() { return item; }
    Unknown_EntryInfo& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_EntryInfo* item;
};

// A BSScrapArray<EntryInfo>.
class Unknown_EntryArray {
public:
    Unknown_Iterator begin()
    {
        Unknown_EntryInfo* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown_EntryInfo*>(allocator.data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_EntryInfo* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_EntryInfo*>(allocator.data) + base.size;
        }
        return Unknown_Iterator(last);
    }

    void Add(const Unknown_EntryInfo& item)
    {
        Unknown_ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_EntryInfo));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_EntryInfo*>(allocator.data) + index) Unknown_EntryInfo(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class Unknown_Item;

// Decides whether a stack is listed.
class IValidFunc {
public:
    virtual bool operator()(const Unknown_Item& arItem, uint16_t ausIndex) = 0;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1,
};

// The lambda that sorts the stacks of an item into entries.  src: PC_PDB_2019 0x140b0e270
struct Unknown {
    Unknown_EntryArray& entries;
    uint16_t& usIndex;
    IValidFunc& filter;
    const Unknown_Item& item;

    // operator(): adds the stack to the entry whose extra data matches, or makes a new entry when the filter lets it.
    Unknown_Result ContainerMenuBase_lambda_626af7a8_operator_call(const Unknown_Stack& arStack) const;
};

Unknown_Result Unknown::ContainerMenuBase_lambda_626af7a8_operator_call(const Unknown_Stack& arStack) const
{
    bool bFound = false;
    for (auto& entry : entries) {
        if (!arStack.spExtra->CompareListForUI(*entry.pStack->spExtra)) {
            entry.StackIndices.Add(usIndex);
            bFound = true;
        }
    }
    if (!bFound && filter(item, usIndex)) {
        Unknown_EntryInfo newEntryInfo;
        newEntryInfo.pStack = &arStack;
        newEntryInfo.StackIndices.Add(usIndex);
        entries.Add(newEntryInfo);
    }
    ++usIndex;
    return kContinue;
}
}   // namespace ns_ContainerMenuBase_lambda_626af7a8_operator_call

// @f4 0x140b0e7e0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_59b55d5b {
// src: PC_PDB_2019 0x140b0e7e0
// BSTArray<InventoryUserUIInterfaceEntry,BSTArrayHeapAllocator>::ConditionalRemove<lambda>(const lambda& aFunctor,
//     bool abRemoveFast) (Game/Interface/Menus/ContainerMenuBase.cpp): walks the menu's inventory entries and drops
// the ones whose object needs a partial update, announcing each removal by index. Its lambda's type name cannot be
// written in source, so it is a FUN_ member here.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

class TESBoundObject;

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

struct PartialUpdateRemoveFunctor;

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        ~iterator() {}

        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }

        T* pItem;
    };

    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    __forceinline iterator begin() { return iterator(this->size == 0 ? 0 : (T*)this->data); }
    __forceinline iterator end() { return iterator(this->size == 0 ? 0 : (T*)this->data + this->size); }
    __forceinline iterator at(unsigned int auiIndex) { return iterator(this->size == 0 ? 0 : (T*)this->data + auiIndex); }

    // Remove (not bound yet)
    void Remove(unsigned int auiIndex, unsigned int auiCount);

    __forceinline void RemoveFast(unsigned int auiIndex, unsigned int auiCount)
    {
        unsigned int uiRest = this->size - auiIndex - auiCount;
        unsigned int uiMoveCount = uiRest < auiCount ? uiRest : auiCount;
        T* items = (T*)this->data + auiIndex;
        for (unsigned int i = 0; i < auiCount; ++i)
            items[i].~T();
        MoveItems(this->data, auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        this->size -= auiCount;
    }

    // ConditionalRemove<lambda>
    void ConditionalRemove(const PartialUpdateRemoveFunctor& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (it != end() && result == BSContainer::kContinue) {
            bool bShouldDelete = false;
            result = aFunctor(*it, bShouldDelete);
            if (bShouldDelete) {
                if (abRemoveFast) {
                    unsigned int index = (unsigned int)(it.pItem - (T*)this->data);
                    RemoveFast(index, 1);
                    it = at(index);
                } else {
                    unsigned int index = (unsigned int)(it.pItem - (T*)this->data);
                    Remove(index, 1);
                    it = at(index);
                }
            } else {
                ++it;
            }
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

namespace InventoryInterface {

// src: PC_PDB_2019 (InventoryInterface::Handle; its destructor is InventoryInterface_Handle_dtor)
struct Handle
{
    ~Handle() { InventoryInterface_Handle_dtor(); }
    void InventoryInterface_Handle_dtor();

    uint32_t uiID;
};

}   // namespace InventoryInterface

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, reduced)
struct InventoryUserUIInterfaceEntry
{
    InventoryInterface::Handle hItem;           // 00
    BSTSmallArray<unsigned short, 4> StacksA;   // 08
};

// src: PC_PDB_2019 (BGSInventoryInterface)
class BGSInventoryInterface
{
public:
    TESBoundObject* GetObjectA(const uint32_t& arHandleID) const;
};
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;   // BGSInventoryInterface::pinstanceS

namespace InventoryUserUIUtils {
bool ShouldPerformPartialUpdate(const TESBoundObject* apObject, const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arObjects,
                                bool abFirst, bool abSecond);
}


template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

// The objects a partial update is checked against (captured by reference by the menu code).
struct PartialUpdateArgs
{
    const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& rObjects;
    const bool& rbFirst;
    const bool& rbSecond;
};

// The lambda of ContainerMenuBase.cpp handed to ConditionalRemove.
struct PartialUpdateRemoveFunctor
{
    BSContainer::ForEachResult operator()(InventoryUserUIInterfaceEntry& arEntry, bool& abShouldDelete) const
    {
        const PartialUpdateArgs& args = rArgs;
        if (InventoryUserUIUtils::ShouldPerformPartialUpdate(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetObjectA(arEntry.hItem.uiID), args.rObjects,
                                                             args.rbFirst, args.rbSecond)) {
            InvInterfaceStateChangeEvent event(1, ruiIndex);
            rSource.Notify(event);
            abShouldDelete = true;
        } else {
            ++ruiIndex;
        }
        return BSContainer::kContinue;
    }

    const PartialUpdateArgs& rArgs;
    uint32_t& ruiIndex;
    BSTEventSource<InvInterfaceStateChangeEvent>& rSource;
};

template void BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::ConditionalRemove(
    const PartialUpdateRemoveFunctor& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_59b55d5b
