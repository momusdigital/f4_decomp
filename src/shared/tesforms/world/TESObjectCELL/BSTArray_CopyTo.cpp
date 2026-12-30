#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include <new>
#include "NiPointer.h"

// src: PC_PDB_2019 class layout TESObjectREFR (first two bases; the shared TESObjectREFR.h brings an empty global BSTArray)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};


// src: PC_PDB_2019 bscore/bstarray.h:255 (BSTArray<T, Allocator> : Allocator, BSTArrayBase)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiSize);   // src: map (parameter name src: reasoned)
    template <class Allocator2>
    bool CopyTo(BSTArray<T, Allocator2>& arDestArray) const;

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }   // src: reasoned (indexed buffer)
    const T* begin() const { return !size ? 0 : static_cast<const T*>(Allocator::QBuffer()); }          // src: reasoned (iterator start)
    const T* end() const { return !size ? 0 : static_cast<const T*>(Allocator::QBuffer()) + size; }     // src: reasoned (iterator end)
    bool Reserve(uint32_t auiSize)   // src: reasoned (grow the buffer to hold auiSize items)
    {
        uint32_t uiCapacity = Allocator::QAllocSize();   // src: reasoned
        if (uiCapacity < auiSize)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, auiSize, sizeof(T));
        return true;
    }
    __forceinline uint32_t Add(const T& aItem)   // src: reasoned (parameter name); Q14: inline as the game has it (a plain inline Add stays a call here)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));   // src: reasoned
        if (uiIndex != (uint32_t)-1)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }
};

// src: PC_PDB_2019 0x1403ce2f0
template <>
template <>
bool BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>::CopyTo<BSTArrayHeapAllocator>(BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;   // src: reasoned
        const NiPointer<TESObjectREFR>* pIter = begin();   // src: reasoned
        const NiPointer<TESObjectREFR>* pEnd = end();   // src: reasoned
        for (; pIter != pEnd; ++pIter)
            arDestArray[uiIndex++] = *pIter;
        arDestArray.SetSize(size);
        return true;
    }
    if (!arDestArray.Reserve(size))
        return false;
    uint32_t uiDestSize = arDestArray.size;   // src: reasoned
    uint32_t uiIndex = 0;   // src: reasoned
    const NiPointer<TESObjectREFR>* pIter = begin();   // src: reasoned
    const NiPointer<TESObjectREFR>* pEnd = end();   // src: reasoned
    for (; pIter != pEnd; ++pIter) {
        if (uiIndex < uiDestSize)
            arDestArray[uiIndex++] = *pIter;
        else
            arDestArray.Add(*pIter);
    }
    return true;
}
