// Functions of shared/tesforms/character/BGSRefCollectionAlias in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <new>
#include "TESObjectREFR.h"

// @f4 0x1402ac170  shared/tesforms/character/BGSRefCollectionAlias.cpp:115
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSRefCollectionAlias_lambda_1a7bc838_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x1402ac170 (function name and parameters)
// src: PDB 1.10.155 (class, struct, enumeration, member, method, template and parameter names, the captured
// variables' names, the layouts of the stand-in types; untouched ranges are gaps named by their offset)


// src: PDB 1.10.155 (class template, base, the constructors; the copy constructor copies the base handle's bits): a private stand-in for the flag-only kit header, which declares no constructors,
// so that the handle is a by-value parameter passed by invisible reference, as the PDB's signature shows
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const Handle&);
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
    BSPointerHandle(unsigned int);
    BSPointerHandle();
};


// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: operator[], AddUninitialized, Add,
// Remove and Clear)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& aValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(aValue);
        return uiIndex;
    }

    void Remove(unsigned int aiIndex, unsigned int aiHowMany)
    {
        if (aiHowMany == size)
        {
            Clear(false);
        }
        else
        {
            MoveItems(this->QBuffer(), aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(T));
            size -= aiHowMany;
        }
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (base; the size, 0x20)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// The lambda of BGSRefCollectionAlias::UpdateFromExternalAlias, written out as the closure the compiler generates
// (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda itself; its captures and parameter)
class lambda_1a7bc838b5939b7a77752ed2eebda932
{
public:
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;

    BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >& addrefA;    // 00
    BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >& removerefA; // 08
};

// src: PDB 1.10.155 0x1402ac170
BSContainer::ForEachResult lambda_1a7bc838b5939b7a77752ed2eebda932::operator()(
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const
{
    unsigned int uiFoundIndex = 0xffffffff;
    for (unsigned int uiIndex = 0; uiIndex < addrefA.size && uiFoundIndex == 0xffffffff; ++uiIndex)  // Q14: the exit test on the found index, kept for the bytes; a break in the loop, or the index tested after it, makes the target DIFFER (measured)
    {
        if (addrefA[uiIndex].iBits == ahRef.iBits)
            uiFoundIndex = uiIndex;
    }

    if (uiFoundIndex != 0xffffffff)
    {
        addrefA.Remove(uiFoundIndex, 1);
    }
    else
    {
        removerefA.Add(ahRef);
    }

    return BSContainer::Continue;
}
}   // namespace ns_BGSRefCollectionAlias_lambda_1a7bc838_operator_call
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
