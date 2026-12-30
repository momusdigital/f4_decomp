// Workshop::ExtraData::AddDeletedItem: finds the deleted item with the form id and adds the
// count to it, or allocates a new record with the count (at least one) and appends it.

#include "f4_common.h"
#include "BSExtraData.h"
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// src: PC_PDB_2019 0x1400030d0
void* operator new(uint64_t auiSize)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

// src: PC_PDB_2019 0x140003110
void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

namespace Workshop
{
// src: PDB 1.10.155 (members and the constructor)
struct DeletedItemInfo
{
    DeletedItemInfo(unsigned int auiFormID, unsigned int auiCount) : uiFormID(auiFormID), uiCount(auiCount) {}

    unsigned int uiFormID;
    unsigned int uiCount;
};
}

// src: PDB 1.10.155 (class template BSTArrayConstIterator: the member, operator!=, operator* and operator++)
template <class T>
class BSTArrayConstIterator
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
    template <class, class> friend class BSTArray;

public:
    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: the base, the protected pointer constructor, operator* and operator++)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
    template <class, class> friend class BSTArray;

protected:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}

public:
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++() { ++this->pCurrent; return *this; }
};

// src: PDB 1.10.155 (class template BSTArray: the bases, begin, end, operator[] and Add)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int aIndex) { return static_cast<T*>(this->QBuffer())[aIndex]; }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data) + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<T*>(data)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<T*>(data) + size); }

    unsigned int Add(T&& amValue)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
        new (static_cast<T*>(this->QBuffer()) + uiIndex) T(static_cast<T&&>(amValue));
        return uiIndex;
    }
};

namespace Workshop
{
// src: PDB 1.10.155 (bases and members)
class ExtraData : public BSExtraData
{
public:
    unsigned int FindDeletedItem(unsigned int auiFormID) const;
    void AddDeletedItem(const unsigned int aFormID, unsigned int aCount);

    void* pCurrentPowerGrid;                                           // 18
    BSTArray<void*, BSTArrayHeapAllocator> PowerGridA;                 // 20
    BSTArray<DeletedItemInfo*, BSTArrayHeapAllocator> DeletedItemA;    // 38
    int PowerRating;                                                   // 50
    bool OffGridItems;                                                 // 54
};

unsigned int ExtraData::FindDeletedItem(unsigned int auiFormID) const
{
    unsigned int index = 0;
    for (DeletedItemInfo* pItem : DeletedItemA)
    {
        if (pItem->uiFormID == auiFormID)
            return index;
        ++index;
    }
    return 0xFFFFFFFF;
}

// src: PC_PDB_2019 0x1401f7bf0
void ExtraData::AddDeletedItem(const unsigned int aFormID, unsigned int aCount)
{
    unsigned int index = FindDeletedItem(aFormID);
    if (index != 0xFFFFFFFF)
    {
        DeletedItemA[index]->uiCount += aCount < 1 ? 1 : aCount;
        return;
    }
    DeletedItemA.Add(new DeletedItemInfo(aFormID, aCount < 1 ? 1 : aCount));
}
}
