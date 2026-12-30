// Functions of game/interface/menus/BarterMenu in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "types/BGSInventoryItem.h"

// @f4 0x140affb60  bscore/BSTArray.h:614
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T* operator->() const { return pItem; }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);

private:
    // Adds one element's room at the end; returns its index (-1 when the array could not grow).
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        return BSTArrayBase::AddUninitialized(kAllocator, Allocator::capacity, sizeof(T));
    }

public:
    // Appends a copy of the item; returns its index (-1 when the array could not grow).
    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (Allocator::data + uiIndex) T(arItem);
        return uiIndex;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    __forceinline void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    __forceinline BSTArrayIterator<T> RemoveFastAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the element and returns an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
};


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return bLocal ? cLocal : pHeap; }

    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
    ~BSTSmallArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }
};

namespace InventoryInterface
{
    // src: PC_PDB_2019 (InventoryInterface::Handle: the id of an inventory entry)
    struct Handle
    {
        ~Handle() throw();

        unsigned int uiID;
    };
}

// src: PC_PDB_2019 (InventoryUserUIInterfaceEntry, 32 bytes: the entry's handle and its stack indices)
class InventoryUserUIInterfaceEntry
{
public:
    InventoryInterface::Handle invHandle;
    void RemoveStackID(unsigned int auiStackID);

    BSTSmallArray<unsigned int, 2> stackIndex;   // 0x08
};

class TESBoundObject;


// src: PC_PDB_2019 (BGSInventoryInterface)
class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& auiHandleID) const;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;   // the inventory interface singleton

// The lambda that takes a stack out of the entries showing an inventory item; entries left without stacks are removed.
class lambda_43a0c523f7231f874fb6efc64b264a3c
{
public:
    BSContainer::ForEachResult operator()(InventoryUserUIInterfaceEntry& arEntry, bool& rbRemove) const
    {
        if (BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arEntry.invHandle.uiID) == pItem)
        {
            arEntry.RemoveStackID(*puiStackID);
            rbRemove = arEntry.stackIndex.size == 0;
            *pbChanged = true;
        }
        return BSContainer::Continue;
    }

    const BGSInventoryItem* pItem;
    const unsigned int* puiStackID;
    bool* pbChanged;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140affb60
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<InventoryUserUIInterfaceEntry>::ConditionalRemove<lambda_43a0c523f7231f874fb6efc64b264a3c>(const lambda_43a0c523f7231f874fb6efc64b264a3c& aFunctor, bool abRemoveFast);
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
