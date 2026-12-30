#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"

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

    // Removes elements and closes the gap (the order is kept).
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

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
            new (static_cast<T*>(Allocator::data) + uiIndex) T(arItem);
        return uiIndex;
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    BSTArrayIterator<T> RemoveFastAt(BSTArrayIterator<T> aIter)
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

inline void* operator new(size_t, void* apPlace) { return apPlace; }

// src: PC_PDB_2019 (TESQuest: its flags at 0xf4)
class TESQuest
{
public:
    void ShutDown();
    bool IsSafeToFreeInfos();
    void FreeAllChildData(bool abForce);
    void ClearAliases();

    char cData[0xf4];
    unsigned short usFlags;   // 0xf4
};

// src: PC_PDB_2019 (BGSStoryTeller; the array at 0x88 holds quests whose data is freed later, name assumed)
class BGSStoryTeller
{
public:
    friend class lambda_b6de64c6f5277cb7c9ce8fbacc372342;

protected:
    bool IsQuestWaitingOnStage(const TESQuest& arQuest) const;

public:
    char cData[0x88];
    BSTArray<TESQuest*> QuestsToFree;   // 0x88
};

// The lambda that shuts down the quests no longer waiting on a stage: their data is freed now if that is safe,
// otherwise the quest is queued on the story teller.
class lambda_b6de64c6f5277cb7c9ce8fbacc372342
{
public:
    BSContainer::ForEachResult operator()(TESQuest* const& arpQuest, bool& rbRemove) const
    {
        rbRemove = !pStoryTeller->IsQuestWaitingOnStage(*arpQuest);
        if (rbRemove)
        {
            arpQuest->usFlags &= 0xff7f;
            arpQuest->ShutDown();
            if (arpQuest->IsSafeToFreeInfos())
            {
                arpQuest->FreeAllChildData(false);
                arpQuest->ClearAliases();
            }
            else
                pStoryTeller->QuestsToFree.Add(arpQuest);
        }
        return BSContainer::Continue;
    }

    BGSStoryTeller* pStoryTeller;   // the captured this
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x1407fc050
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

template void BSTArray<TESQuest*>::ConditionalRemove<lambda_b6de64c6f5277cb7c9ce8fbacc372342>(
    const lambda_b6de64c6f5277cb7c9ce8fbacc372342& aFunctor, bool abRemoveFast);
