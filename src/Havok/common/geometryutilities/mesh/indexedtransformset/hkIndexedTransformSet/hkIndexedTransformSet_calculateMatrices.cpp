// src: Havok 2013.2 Source/Common/GeometryUtilities/Mesh/IndexedTransformSet/hkIndexedTransformSet.cpp:131 (PC_PDB_2019 0x141ab7140)
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkPlanarPrelude.h"
#include "types/hkMeshBoneIndexMapping.h"

class hkIndexedTransformSet;
// src: Havok 2013.2 hkIndexedTransformSet.h:87 (size 0x68)
class hkIndexedTransformSet : public hkReferencedObject
{
public:
    __forceinline int getNumMatrices() const { return m_matrices.getSize(); }
    __forceinline bool hasInverseMatrices() const { return m_inverseMatrices.getSize() > 0; }
    void calculateMatrices(hkMatrix4f const & parentToWorld, hkArray<hkMatrix4f,hkContainerHeapAllocator> & matricesOut) const;
    hkArray<hkMatrix4f,hkContainerHeapAllocator> m_matrices;
    hkArray<hkMatrix4f,hkContainerHeapAllocator> m_inverseMatrices;
    hkArray<short,hkContainerHeapAllocator> m_matricesOrder;
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_matricesNames;
    hkArray<hkMeshBoneIndexMapping,hkContainerHeapAllocator> m_indexMappings;
    hkBool m_allMatricesAreAffine;
};

void hkIndexedTransformSet::calculateMatrices(const hkMatrix4f& parentToWorld, hkArray<hkMatrix4f,hkContainerHeapAllocator>& matricesOut) const
{
    const int numMatrices = getNumMatrices();
    matricesOut.setSize(numMatrices);
    hkMatrix4f* dstMatrices = matricesOut.begin();

    const hkMatrix4f* boneToModel = m_matrices.begin();

    const hkBool32 parentToWorldIsIdentity = parentToWorld.isApproximatelyIdentity(hkSimdFloat32::fromFloat(1e-5f));

    if (parentToWorldIsIdentity)
    {
        if (hasInverseMatrices())
        {
            const hkMatrix4f* localToBone = m_inverseMatrices.begin();
            for (int i = 0; i < numMatrices; i++)
            {
                dstMatrices[i].setMul(boneToModel[i], localToBone[i]);
            }
        }
        else
        {
            hkString::memCpy16(dstMatrices, boneToModel, sizeof(hkMatrix4f) / 16 * numMatrices);
        }
    }
    else
    {
        if (hasInverseMatrices())
        {
            const hkMatrix4f* localToBone = m_inverseMatrices.begin();
            hkMatrix4f boneToWorld;

            for (int i = 0; i < numMatrices; i++)
            {
                boneToWorld.setMul(parentToWorld, boneToModel[i]);
                dstMatrices[i].setMul(boneToWorld, localToBone[i]);
            }
        }
        else
        {
            for (int i = 0; i < numMatrices; i++)
            {
                dstMatrices[i].setMul(parentToWorld, boneToModel[i]);
            }
        }
    }
}
