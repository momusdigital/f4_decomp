#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include "Actor.h"
#include "MagicTarget.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/ActiveEffect.h"



typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> ActiveEffectPtr;
typedef BSTArray<ActiveEffectPtr, BSTArrayHeapAllocator> ActiveEffectArray;

// Binary search of a sorted array: the index of an element that compares equal to arValue, or the index where it
// would be inserted.
// src: PC_PDB_2019 0x140c6f8b0
template <class T, class Functor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor)
{
    unsigned int uiCount = arArray.size;
    int iFound = -1;
    int iLow = 0;
    if (uiCount == 0)
    {
        iFound = 0;
    }
    else
    {
        int iHigh = uiCount - 1;
        while (iLow <= iHigh && iFound == -1)
        {
            unsigned int uiMid = iLow + ((iHigh - iLow) >> 1);
            int iResult = arFunctor(arValue, static_cast<const T*>(arArray.data)[uiMid]);
            if (iResult > 0)
                iLow = uiMid + 1;
            else if (iResult < 0)
                iHigh = uiMid - 1;
            else
                iFound = uiMid;
        }
        if (iFound == -1)
            iFound = iLow;
    }
    return iFound;
}

// The comparison the game passes here (a lambda in MagicTarget.cpp): ActiveEffect::Compare on the two effects, and
// equal when either is missing. The lambda's own name is compiler-made, so this one cannot carry it.
static auto CompareActiveEffects = [](const ActiveEffectPtr& arA, const ActiveEffectPtr& arB) -> int
{
    if (arA.pPtr && arB.pPtr)
        return arA.pPtr->Compare(arB.pPtr);
    return 0;
};

template unsigned int FindFirstGreaterEqualSorted<ActiveEffectPtr, decltype(CompareActiveEffects), BSTArrayHeapAllocator, ActiveEffectPtr>(
    const ActiveEffectArray& arArray, const ActiveEffectPtr& arValue, const decltype(CompareActiveEffects)& arFunctor);
