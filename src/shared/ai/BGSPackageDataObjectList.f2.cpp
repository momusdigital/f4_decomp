// Functions of shared/ai/BGSPackageDataObjectList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <atomic>
#include "shared/IAIWorldLocationHandle.h"
#include "shared/IPackageData.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "types/ObjectListItem.h"
#include "types/IAITarget.h"

// @f4 0x1406ae9e0  shared/ai/BGSPackageDataObjectList.cpp:83
namespace ns_ObjectListItem_operator_gt {
struct TargetStruct
{
    uint8_t unk00[0x24];
    uint32_t unk24;
    float unk28;
};

extern "C" bool ObjectListItem_operator_gt(TargetStruct* self, TargetStruct* arThat)
{
    if (self->unk24 == arThat->unk24)
    {
        return (arThat->unk28 < self->unk28);
    }

    return (self->unk24 > arThat->unk24);
}
}   // namespace ns_ObjectListItem_operator_gt

// @f4 0x1406aea10  shared/ai/BGSPackageDataObjectList.cpp:94
namespace ns_ObjectListItem_operator_ge {
struct TargetStruct
{
    uint8_t unk00[0x24];
    uint32_t unk24;
    float unk28;
};

extern "C" bool ObjectListItem_operator_ge(TargetStruct* self, TargetStruct* arThat)
{
    if (self->unk24 == arThat->unk24)
    {
        return (arThat->unk28 <= self->unk28);
    }

    return (self->unk24 >= arThat->unk24);
}
}   // namespace ns_ObjectListItem_operator_ge

// @f4 0x1406aee30  shared/ai/BGSPackageDataObjectList.cpp:373
namespace ns_BGSPackageDataObjectList_Compare {
// One entry of a package data object list.  src: PC_PDB_2019


// The AI target a package data item is bound to.  src: RTTI
class IAITarget : public IPackageData
{
};

// Package data carrying a name whose two low bits hold flags.  src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    unsigned __int64 NameAndFlags;  // 0x08
};

// The AI target package data as the interface cast lays it out.  src: PC_PDB_2019
struct NamedPackageDataView
{
    void* vfptr;                    // 0x00
    void* unk08;                    // 0x08
    unsigned __int64 NameAndFlags;  // 0x10
};

// A list of package data objects.  src: PC_PDB_2019
class BGSPackageDataObjectList : public BGSNamedPackageData<IAITarget>
{
public:
    void* pOwner;                                           // 0x10
    BSTArray<ObjectListItem, BSTArrayHeapAllocator> Array;   // 0x18
    float fRadius;                                          // 0x30

    virtual bool Compare(IPackageData const* apCompare) const;
};

// The list as the interface cast lays it out.  src: PC_PDB_2019
struct ObjectListView
{
    void* vfptr;                                            // 0x00
    void* unk08;                                            // 0x08
    unsigned __int64 NameAndFlags;                          // 0x10
    void* pOwner;                                           // 0x18
    BSTArray<ObjectListItem, BSTArrayHeapAllocator> Array;   // 0x20
    float fRadius;                                          // 0x38
};

template <class T, class A1, class A2>
bool CompareArrays(const BSTArray<T, A1>& left, const BSTArray<T, A2>& right);

// src: PC_PDB_2019 0x1406aee30
bool BGSPackageDataObjectList::Compare(IPackageData const* apCompare) const
{
    const BGSNamedPackageData<IAITarget>* pNamed =
        dynamic_cast<const BGSNamedPackageData<IAITarget>*>(apCompare);
    const NamedPackageDataView* pNamedData = (const NamedPackageDataView*)pNamed;

    bool differs = pNamed == 0
        || ((pNamedData->NameAndFlags ^ NameAndFlags) & ~(unsigned __int64)3) != 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (!differs)
    {
        const ObjectListView* pOther =
            (const ObjectListView*)dynamic_cast<const BGSPackageDataObjectList*>(apCompare);
        if (pOther == 0 || fRadius != pOther->fRadius
            || !CompareArrays<ObjectListItem, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(Array, pOther->Array))
            return true;
        return false;
    }
    return differs;
}
}   // namespace ns_BGSPackageDataObjectList_Compare

// @f4 0x1406af4c0  shared/ai/BGSPackageDataObjectList.cpp:583
extern "C" float fAIDistanceRadiusMinLocation_uValue_str;

struct BGSPackageDataObjectList_SortedInsert_Struct {
    uint8_t unk00[0x38];
    float val;
};

struct BGSPackageDataObjectList_SortedInsert_Out {
    uint8_t unk00[0x2c];
    float val;
};

extern "C" void SortedInsert_ObjectListItem_BSTArrayHeapAllocator(BGSPackageDataObjectList_SortedInsert_Struct* self, BGSPackageDataObjectList_SortedInsert_Out* out);

extern "C" void BGSPackageDataObjectList_SortedInsert(BGSPackageDataObjectList_SortedInsert_Struct* self, BGSPackageDataObjectList_SortedInsert_Out* out)
{
    float v = self->val;
    if (v == 0.0f) {
        v = fAIDistanceRadiusMinLocation_uValue_str;
    }
    out->val = v;
    SortedInsert_ObjectListItem_BSTArrayHeapAllocator((BGSPackageDataObjectList_SortedInsert_Struct*)((uint8_t*)self + 0x20), out);
}

// @f4 0x1406b0140  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_ObjectListItem_ArrayQuickSortFunctor_bool {
class TESBoundObject;

// A handle's packed index/age bits.  src: PC_PDB_2019 (name)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};



// One entry of a package's object list, kept sorted by acquire type, then by distance.  src: PC_PDB_2019 (layout)
class ObjectListItem : public IAITarget {
public:
    // Orders by acquire type, then by sort distance.
    bool operator>(const ObjectListItem& arRHS) const {
        return uiAcquireType == arRHS.uiAcquireType ? fSortDist > arRHS.fSortDist : uiAcquireType > arRHS.uiAcquireType;
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 10
    TESBoundObject* pObject;                                                // 18
    int iAmount;                                                            // 20
    unsigned int uiAcquireType;                                             // 24
    float fSortDist;                                                        // 28
    float fRadius;                                                          // 2C
};

// The engine's dynamic array: the allocator holds the buffer, BSTArrayBase the element count.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T* QData() const { return static_cast<const T*>(this->data); }
};

// Three-way comparison used by the array sort and sorted-search helpers: 1 when a > b, -1 when b > a, else 0.
// src: PC_PDB_2019 (name)
template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& a, const T& b) const {
        if (a > b) return 1;
        if (b > a) return -1;
        return 0;
    }
};

template <class T, class Functor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor, bool& arbFoundExact);

// Binary search of a sorted array: the index of an element equal to arValue (arbFoundExact set), otherwise the index
// of the first element greater than arValue (the array's size when there is none).
// src: PC_PDB_2019 0x1406b0140
template <>
unsigned int FindFirstGreaterEqualSorted<ObjectListItem, ArrayQuickSortFunctor<ObjectListItem>, BSTArrayHeapAllocator, ObjectListItem>(
    const BSTArray<ObjectListItem, BSTArrayHeapAllocator>& arArray, const ObjectListItem& arValue,
    const ArrayQuickSortFunctor<ObjectListItem>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    unsigned int uiResult = (unsigned int)-1;
    if (arArray.GetSize() == 0) {
        uiResult = 0;
    } else {
        int iLow = 0;
        int iHigh = arArray.GetSize() - 1;
        while (iLow <= iHigh && uiResult == (unsigned int)-1) {
            unsigned int uiMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray.QData()[uiMid]);
            if (iCmp < 0) {
                iHigh = uiMid - 1;
            } else if (iCmp == 0) {
                uiResult = uiMid;
                arbFoundExact = true;
            } else {
                iLow = uiMid + 1;
            }
        }
        if (uiResult == (unsigned int)-1) {
            uiResult = iLow;
        }
    }
    return uiResult;
}
}   // namespace ns_FindFirstGreaterEqualSorted_ObjectListItem_ArrayQuickSortFunctor_bool
