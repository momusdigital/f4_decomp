// Functions of bsmain/BSShapeConstructor in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <math.h>
#include <new>
#include "shared/NiColorA.h"
#include "shared/BSShapeConstructor.h"

// @f4 0x141d074c0  bsmain/BSShapeConstructor.cpp:672
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


// The game's BSTArray members SetAllocSize(unsigned) and Add(const T&) (names from the symbol map)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetAllocSize(uint32_t auiNewSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), auiNewSize, sizeof(T));
    }
    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (static_cast<T*>(Allocator::QBuffer()) + uiIndex) T(arItem);
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};


class BSCircleConstructor : public BSShapeConstructor {
public:
    virtual bool CreateWireData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray, BSScrapArray<unsigned char>& arBoolArray);

    float fRadius;
    unsigned int uiSlices;
};

// src: PC_PDB_2019 0x141d074c0
bool BSCircleConstructor::CreateWireData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray, BSScrapArray<unsigned char>& arBoolArray)
{
    float fStep = 6.2831855f / uiSlices;
    arVertexArray.SetAllocSize(uiSlices + 1);
    arBoolArray.SetAllocSize(uiSlices + 1);
    for (unsigned int i = 0; i < uiSlices; ++i) {
        float fAngle = i * fStep;
        arVertexArray.Add(NiPoint3(sinf(fAngle) * fRadius, cosf(fAngle) * fRadius, 0.0f));
        arBoolArray.Add(1);
    }
    arVertexArray.Add(NiPoint3(0.0f, fRadius, 0.0f));
    arBoolArray.Add(0);
    return true;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
