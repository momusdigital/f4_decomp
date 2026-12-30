#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// src: PC_PDB_2019 0x141711830 (function name, parameter)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; template parameter names are ours)

// src: PDB 1.10.155 (class ScrapHeap, only as declared here)



// src: PDB 1.10.155 (class template BSTObjectArena: base, the nested Page and Iterator, members at their offsets, the size 0x40)
template <class T, class TAllocator, unsigned int PageItems>
class BSTObjectArena : protected TAllocator
{
public:
    struct Page
    {
        char cBuffer[256];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}
        bool operator!=(const Iterator& arOther) const { return pCurrPos != arOther.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= reinterpret_cast<T*>(pCurrPage->cBuffer + 256))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = reinterpret_cast<T*>(pCurrPage->cBuffer);
            }
            return *this;
        }

        T* pCurrPos;
        Page* pCurrPage;
    };

    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        T* pPos = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr && pPos >= reinterpret_cast<T*>(pCurr->cBuffer + 256) && pCurr->pNext)
            pPos = reinterpret_cast<T*>(pCurr->pNext);
        return Iterator(pPos, 0);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the arena constructor declared, InitialReserve, AddUninitialized, operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    template <class TArenaElement, class TArenaAllocator, unsigned int ArenaPageItems>
    BSTArray(const BSTObjectArena<TArenaElement, TArenaAllocator, ArenaPageItems>& aCopy);

    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), aiReserveSize, sizeof(T));
    }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PC_PDB_2019 0x141711830
template <class T, class TAllocator>
template <class TArenaElement, class TArenaAllocator, unsigned int ArenaPageItems>
BSTArray<T, TAllocator>::BSTArray(const BSTObjectArena<TArenaElement, TArenaAllocator, ArenaPageItems>& aCopy)
{
    InitialReserve(aCopy.Size);
    for (typename BSTObjectArena<TArenaElement, TArenaAllocator, ArenaPageItems>::Iterator iter = aCopy.begin(), iterEnd = aCopy.end(); iter != iterEnd; ++iter)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
        {
            BSFixedString* pItem = &(*this)[uiIndex];
            if (pItem)
                new (pItem) BSFixedString(*iter);
        }
    }
}

template BSTArray<BSFixedString, BSTArrayHeapAllocator>::BSTArray(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&);
