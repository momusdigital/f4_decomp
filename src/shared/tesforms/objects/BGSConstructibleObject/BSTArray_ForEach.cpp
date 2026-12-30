#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "shared/BSTArrayConstIterator.h"

// src: PDB 1.10.155 (function name over the lambda of RequiredItemArrayHasItem and the functor parameter)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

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

class TESBoundObject;
class lambda_aa5ef5230115dd9bb3aca6976dacdb7e;

// src: PC_PDB_2019 0x140036310
inline const void* BSScrapArrayAllocator::QBuffer() const { return data; }

// src: PDB 1.10.155 (struct template BSTTuple: the members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};


// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: begin, end and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor) const;

    // BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::ForEach over the lambda of
    // BGSConstructibleObject::RequiredItemArrayHasItem (src: PDB 1.10.155): the shared map name carries the raw lambda
    // type, so the instance is written under its placeholder name.
    BSContainer::ForEachResult ForEach(const lambda_aa5ef5230115dd9bb3aca6976dacdb7e& functor) const;
};

namespace BGSTypedFormValuePair
{
    // src: PDB 1.10.155 (union BGSTypedFormValuePair::SharedVal, named only: this function never reads its members)
    union SharedVal;

    // src: PC_PDB_2019 0x140154f60
    unsigned int GetFormValue(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs, const TESForm* apForm);
}

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (base, members; the size, 0x168)
class TESObjectMISC : public TESBoundObject
{
public:
    uint8_t unknown068[0xf0];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponentDataA; // 158
    unsigned char* pDisplayIndexA; // 160
};

// The lambda of BGSConstructibleObject::RequiredItemArrayHasItem, written out as the closure the compiler generates
// (its captures and its call operator), because the checker binds only placeholders.
// The function is BGSConstructibleObject::RequiredItemArrayHasItem.
// src: PDB 1.10.155 (class lambda_aa5ef5230115dd9bb3aca6976dacdb7e: the captures in order)
class lambda_aa5ef5230115dd9bb3aca6976dacdb7e
{
public:
    unsigned int& uihas;
    TESForm*& prequireditem;
    unsigned int& uiscaledcount;
    bool& bhasit;
    unsigned int*& apiOutNeedsMore;

    BSContainer::ForEachResult operator()(const BSTTuple<TESBoundObject*, unsigned int>& arPair) const
    {
        if (arPair.First && arPair.First->cFormType == 0x23) // 0x23 is the PDB's ENUM_FORM_ID enumerator MISC_ID (the kit's enum lists no enumerators)
        {
            TESObjectMISC* pMisc = static_cast<TESObjectMISC*>(arPair.First);
            uihas += BGSTypedFormValuePair::GetFormValue(pMisc->pComponentDataA, prequireditem) * arPair.Second;
            if (uihas >= uiscaledcount)
            {
                bhasit = true;
                if (apiOutNeedsMore)
                    *apiOutNeedsMore = 0;
            }
        }
        return bhasit ? BSContainer::Stop : BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (BSTArray<BSTTuple<TESBoundObject *,unsigned int>,BSScrapArrayAllocator>::ForEach over the lambda of RequiredItemArrayHasItem)
BSContainer::ForEachResult BSTArray<BSTTuple<TESBoundObject*, unsigned int>, BSScrapArrayAllocator>::ForEach(
    const lambda_aa5ef5230115dd9bb3aca6976dacdb7e& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BSTArrayConstIterator<BSTTuple<TESBoundObject*, unsigned int> > iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
    {
        eResult = functor(*iter);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}
