#include "f4_common.h"
#include "BSScript_IVirtualMachine.h"
#include "PowerUtils_GridConnection.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSTObjectArenaScrapAlloc.h"

extern "C" const unsigned char std_Func_impl_vftable_lambda_9656ec23[];

// src: PC_PDB_2019 0x14021c060
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}



template <class T, class TAllocator, unsigned int PageCapacity>
class BSTObjectArena : protected TAllocator
{
public:
    struct Page
    {
        char cBuffer[PageCapacity * sizeof(T)];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(const Iterator& other) : pCurrPos(other.pCurrPos), pCurrPage(other.pCurrPage) {}
        Iterator(T* pos, Page* page) : pCurrPos(pos), pCurrPage(page) {}

        bool operator!=(const Iterator& other) const { return pCurrPos != other.pCurrPos; }

        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= reinterpret_cast<T*>(pCurrPage->cBuffer + sizeof(pCurrPage->cBuffer)))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = reinterpret_cast<T*>(pCurrPage);
            }
            return *this;
        }

        T& operator*() { return *pCurrPos; }
        const T& operator*() const { return *pCurrPos; }

        T* pCurrPos;
        Page* pCurrPage;
    };

    static const char* PageEnd(const Page* page) { return page->cBuffer + sizeof(page->cBuffer); }

    unsigned int Add(const T& value)
    {
        void* slot = Reserve();
        if (slot)
            *static_cast<T*>(slot) = value;
        return Size;
    }

    __forceinline int Find(const T& value) const
    {
        unsigned int index = 0;
        for (Iterator it = begin(), last = end(); it != last; ++index, ++it)
        {
            if (*it == value)
                return index;
        }
        return -1;
    }

    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos
            ? Iterator(end().pCurrPos, 0)
            : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pos = pCurrAddPos;
        if (pCurr && pos >= const_cast<char*>(PageEnd(pCurr)))
        {
            Page* next = pCurr->pNext;
            if (next)
                pos = reinterpret_cast<char*>(next);
        }
        return Iterator(reinterpret_cast<T*>(pos), pCurr);
    }

private:
    void* Reserve() throw();

public:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

namespace PowerUtils
{
    struct GridAdjacencyMapNode
    {
        unsigned int uiFormID;
        unsigned int unknown004;
        BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy>* pConnectionSet;
    };
}

class GridSetShimFunctor
{
public:
    GridSetShimFunctor(const void* func) : pFunc(func) {}
    const void* pFunc;
};

class GridSetInnerShim
{
public:
    GridSetInnerShim(const void* func) : pFunc(func) {}
    const void* pFunc;
};

class GridScatterTable
{
public:
    uintptr_t unknown000;
};

template <class T, class TPolicy>
class BSTSet
{
public:
    uintptr_t unknown000;
    GridScatterTable Table;
};

class GridFunction
{
public:
    GridFunction(BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& wires) throw()
        : pVtable(std_Func_impl_vftable_lambda_9656ec23), pWires(&wires), pTarget(this)
    {
    }

    ~GridFunction() throw()
    {
        GridFunction* target = pTarget;
        if (target)
        {
            const void* const* vtable = reinterpret_cast<const void* const*>(target->pVtable);
            typedef void (__fastcall *DeleteTarget)(void*, bool);
            DeleteTarget deleteTarget = reinterpret_cast<DeleteTarget>(vtable[4]);
            deleteTarget(target, target != this);
        }
    }

    const unsigned char* pVtable;
    BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>* pWires;
    void* reserved;
    GridFunction* pTarget;
};

class lambda_c29ad068b1cc55bbae20d4bf0f356e1f
{
public:
    BSContainer::ForEachResult operator()(PowerUtils::GridAdjacencyMapNode& node) const;
    BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& gridReferencesA;
    BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& wiresA;
};

extern "C" TESForm* TESForm_GetFormByNumericID(unsigned int);
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_0befc65d(GridScatterTable*, const GridSetShimFunctor&);

BSContainer::ForEachResult lambda_c29ad068b1cc55bbae20d4bf0f356e1f::operator()(
    PowerUtils::GridAdjacencyMapNode& arNode) const throw()
{
    unsigned int formID = arNode.uiFormID;
    TESObjectREFR* reference = static_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(formID));
    if (reference)
    {
        int foundIndex = gridReferencesA.Find(reference);
        if (foundIndex == -1)
            gridReferencesA.Add(reference);
    }

    {
        GridFunction func(wiresA);
        if (arNode.pConnectionSet)
        {
            GridSetInnerShim innerShim(&func);
            GridSetShimFunctor shim(&innerShim);
            BSTScatterTableBase_ForEachImpl_lambda_0befc65d(&arNode.pConnectionSet->Table, shim);
        }
    }
    return BSContainer::Continue;
}