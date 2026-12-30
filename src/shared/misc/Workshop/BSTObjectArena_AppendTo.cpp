#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BSTObjectArenaScrapAlloc.h"


// src: PC_PDB_2019 (BSTArray<T, Allocator>; the members this function uses, as in the verified AppendTo 0x140beccf0)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Grows the buffer to hold auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    uint32_t Add(const T& arItem)
    {
        const uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(arItem);
        return uiIndex;
    }

private:
    // src: PC_PDB_2019 (BSTArray::AddUninitialized(), private, no arguments)
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }
};



// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, N>; layout, iterator, begin and end as the verified 0x141408290)
template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(const Iterator& aRhs) : pCurrPos(aRhs.pCurrPos), pCurrPage(aRhs.pCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->kItems + N)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->kItems;
            }
            return *this;
        }

    private:
        friend class BSTObjectArena;
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        T* pCurrPos;
        Page* pCurrPage;
    };

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->kItems + N) && pCurr->pNext)
            pPos = reinterpret_cast<char*>(pCurr->pNext->kItems);
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    // Adds copies of the items to the end of arDestArray.
    template <class A>
    bool AppendTo(BSTArray<T, A>& arDestArray) const
    {
        bool bResult = false;
        if (arDestArray.Reserve(arDestArray.size + Size))
        {
            bResult = true;
            for (Iterator it = begin(), itEnd = end(); it != itEnd; ++it)
                arDestArray.Add(*it);
        }
        return bResult;
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x14021f2b0
template bool BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32>::AppendTo<BSTArrayHeapAllocator>(
    BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator>& arDestArray) const;
