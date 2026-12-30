#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "shared/NiColorA.h"
#include "shared/BSShapeConstructor.h"

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}


template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    bool SetAllocSize(uint32_t auiNewSize) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        return BSTArrayBase::SetAllocSize(kFunctor, QAllocSize(), auiNewSize, sizeof(T));
    }

    uint32_t Add(const T& arItem) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        uint32_t uiIndex = BSTArrayBase::AddUninitialized(kFunctor, QAllocSize(), sizeof(T));
        T* pDest = static_cast<T*>(QBuffer()) + uiIndex;
        new (pDest) T(arItem);
        return uiIndex;
    }
};


class BSFlatQuadConstructor : public BSShapeConstructor {
public:
    virtual bool CreateTriangleData(
        BSScrapArray<NiPoint3>& arVertexArray,
        BSScrapArray<NiColorA>& arColorArray,
        BSScrapArray<unsigned short>& arIndicesArray);

    float fLength;
    float fWidth;
};

// src: PC_PDB_2019 0x141d081a0
bool BSFlatQuadConstructor::CreateTriangleData(
    BSScrapArray<NiPoint3>& arVertexArray,
    BSScrapArray<NiColorA>& arColorArray,
    BSScrapArray<unsigned short>& arIndicesArray) {
    (void)arColorArray;
    arVertexArray.SetAllocSize(4);
    arIndicesArray.SetAllocSize(6);

    arVertexArray.Add(NiPoint3(fWidth * 0.5f, fLength * 0.5f, 0.0f));
    arVertexArray.Add(NiPoint3(fWidth * 0.5f, fLength * -0.5f, 0.0f));
    arVertexArray.Add(NiPoint3(fWidth * -0.5f, fLength * -0.5f, 0.0f));
    arVertexArray.Add(NiPoint3(fWidth * -0.5f, fLength * 0.5f, 0.0f));

    arIndicesArray.Add(0);
    arIndicesArray.Add(2);
    arIndicesArray.Add(1);
    arIndicesArray.Add(0);
    arIndicesArray.Add(3);
    arIndicesArray.Add(2);

    return true;
}
