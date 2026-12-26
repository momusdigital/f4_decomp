// src/f4staging/f4blk_141700000_4_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <string.h>
#include <new>

// @f4 0x141704710
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141704710 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141704710

namespace BSStringPool {
    class Entry;
}

class NiObjectNET : public NiObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

class NiAVObject : public NiObjectNET {
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void SetAllocSize(uint32_t auiNewCapacity) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        BSTArrayBase::SetAllocSize(functor, this->capacity, auiNewCapacity, sizeof(T));
    }

    uint32_t AddUninitialized() {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        BSTArrayBase& rBase = *this;
        return rBase.AddUninitialized(functor, this->capacity, sizeof(T));
    }

    T* QData() { return static_cast<T*>(this->data); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }
};

template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& arLhs, const T& arRhs) const { return arLhs < arRhs; }
};

template <class T, class Functor, class Allocator>
uint32_t ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, uint32_t auiLow, uint32_t auiHigh);

template <class T, class Functor, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, uint32_t auiLow, uint32_t auiHigh);

template <class T, class Functor, class Allocator>
inline void ArrayQuickSort(BSTArray<T, Allocator>& arArray, const Functor& arFunctor) {
    if (arArray.size > 1) {
        uint32_t uiHigh = arArray.size - 1;
        if (uiHigh != 0) {
            uint32_t uiPivot = ArrayPartitionRecursive(arArray, arFunctor, 0, uiHigh);
            if (uiPivot != 0) {
                ArrayQuickSortRecursive(arArray, arFunctor, 0, uiPivot - 1);
            }
            if (uiPivot < arArray.size - 1) {
                ArrayQuickSortRecursive(arArray, arFunctor, uiPivot + 1, uiHigh);
            }
        }
    }
}

struct BSBoneLODSetting {
    BSBoneLODSetting(float afDistanceSquared, uint16_t ausBoneIndex, bool abIK)
        : fDistanceSquared(afDistanceSquared), usBoneIndex(ausBoneIndex), bIK(abIK) {}

    bool operator<(const BSBoneLODSetting& arRhs) const { return fDistanceSquared < arRhs.fDistanceSquared; }

    float fDistanceSquared;
    uint16_t usBoneIndex;
    bool bIK;
};

struct hkaBone {
    hkStringPtr m_name;
    bool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class BSBoneLODTuple {
public:
    uint32_t uiDistance;
    BSFixedString BoneName;
};

class BSBoneLODExtraData : public NiExtraData {
public:
    BSTArray<BSBoneLODTuple> BoneLODA;
};

extern const BSFixedString DAT_14609bdd8;

namespace BShkbUtils {
    void SetupBoneLODArray(
        const hkaSkeleton& arHavokSkeleton,
        NiAVObject& arGamebryoSkeleton,
        uint16_t ausHighestIKBoneIndex,
        BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>& arLODIndexA);
}

void BShkbUtils::SetupBoneLODArray(
    const hkaSkeleton& arHavokSkeleton,
    NiAVObject& arGamebryoSkeleton,
    uint16_t ausHighestIKBoneIndex,
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>& arLODIndexA) {
    BSBoneLODExtraData* pExtraData = static_cast<BSBoneLODExtraData*>(arGamebryoSkeleton.GetExtraData(DAT_14609bdd8));
    if (pExtraData) {
        arLODIndexA.SetAllocSize(pExtraData->BoneLODA.size);
        for (uint32_t i = 0; i < pExtraData->BoneLODA.size; ++i) {
            uint16_t usBoneIndex = 0;
            float fDistance = static_cast<float>(pExtraData->BoneLODA[i].uiDistance);
            const char* pBoneName = pExtraData->BoneLODA[i].BoneName.QString();
            if (pBoneName) {
                for (uint16_t j = 0; j < arHavokSkeleton.m_bones.getSize(); ++j) {
                    if (usBoneIndex) {
                        break;
                    }
                    const char* pName = arHavokSkeleton.m_bones[j].m_name.cString();
                    if (pName && !_stricmp(pBoneName, pName)) {
                        usBoneIndex = j + 1;
                    }
                }
            }
            if (fDistance > 0.0f && usBoneIndex) {
                uint32_t uiIndex = arLODIndexA.AddUninitialized();
                if (uiIndex != static_cast<uint32_t>(-1)) {
                    new (&arLODIndexA[uiIndex]) BSBoneLODSetting(fDistance * fDistance, usBoneIndex, ausHighestIKBoneIndex <= usBoneIndex);
                }
            }
        }
    }
    ArrayQuickSort(arLODIndexA, ArrayQuickSortFunctor<BSBoneLODSetting>());
}
}   // namespace f4m_141704710
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
