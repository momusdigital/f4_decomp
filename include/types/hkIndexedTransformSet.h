// hkIndexedTransformSet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkMatrix4f;

class hkIndexedTransformSet : public hkReferencedObject
{
public:
    virtual ~hkIndexedTransformSet();
    int getNumMatrices() const;
    void setMatrices(int, const hkMatrix4f *, int);
    void setInverseMatrices(int, const hkMatrix4f *, int);
    void getMatrices(int, hkMatrix4f *, int) const;
    void getInverseMatrices(int, hkMatrix4f *, int) const;
    bool hasInverseMatrices() const;
    void calculateMatrix(const hkMatrix4f &, int, hkMatrix4f &) const;
    void calculateMatrix(int, hkMatrix4f &) const;

    __declspec(align(8)) uint8_t m_matrices[0x10];   // hkArray<hkMatrix4f,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_inverseMatrices[0x10];   // hkArray<hkMatrix4f,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_matricesOrder[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_matricesNames[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_indexMappings[0x10];   // hkArray<hkMeshBoneIndexMapping,hkContainerHeapAllocator>, 0x50
    hkBool m_allMatricesAreAffine;   // 0x60
};   // 0x68
