// src: Havok 2013.2, Common/GeometryUtilities/Mesh/IndexedTransformSet/hkIndexedTransformSet.cpp:196 (PC_PDB_2019 0x141ab7960)
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkPlanarPrelude.h"
#include "types/hkMeshBoneIndexMapping.h"

class hkIndexedTransformSet;
// src: Havok 2013.2, Common/GeometryUtilities/Mesh/IndexedTransformSet/hkIndexedTransformSet.h:87 (size 0x68)
class hkIndexedTransformSet : public hkReferencedObject
{
public:
    __forceinline bool hasInverseMatrices() const { return m_inverseMatrices.getSize() > 0; }
    void calculateMatrix(hkMatrix4f const& parentToWorld, int index, hkMatrix4f& matrixOut) const;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_matrices;
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_inverseMatrices;
    hkArray<short, hkContainerHeapAllocator> m_matricesOrder;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_matricesNames;
    hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator> m_indexMappings;
    hkBool m_allMatricesAreAffine;
};

void hkIndexedTransformSet::calculateMatrix(const hkMatrix4f& parentToWorld, int index, hkMatrix4f& matrixOut) const
{
    const hkMatrix4f* localToBone = m_inverseMatrices.begin();
    const hkMatrix4f* boneToModel = m_matrices.begin();
    if (hasInverseMatrices())
    {
        hkMatrix4f tmp;
        tmp.setMul(parentToWorld, boneToModel[index]);
        matrixOut.setMul(tmp, localToBone[index]);
    }
    else
    {
        matrixOut.setMul(parentToWorld, boneToModel[index]);
    }
}
