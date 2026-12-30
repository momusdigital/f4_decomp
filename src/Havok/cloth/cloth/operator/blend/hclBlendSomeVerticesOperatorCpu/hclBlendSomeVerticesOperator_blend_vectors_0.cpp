#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkPlanarPrelude.h"
#include "shared/hclOperator.h"


// src: PC_PDB_2019 layout
class hclBlendSomeVerticesOperator : public hclOperator
{
    // src: Vertex index and blend weight
    struct BlendEntry
    {
        hkUint16 m_vertexIndex;
        hkFloat32 m_blendWeight;
    };

    hkArray<BlendEntry, hkContainerHeapAllocator> m_blendEntries;
    unsigned int m_bufferIdx_A;
    unsigned int m_bufferIdx_B;
    unsigned int m_bufferIdx_C;
    hkBool m_blendNormals;
    hkBool m_blendTangents;
    hkBool m_blendBitangents;

protected:
    template <int IsDirection>
    void _blend_vectors(const unsigned char* inputBufA, const unsigned char* inputBufB,
                        unsigned char* outputBufC, unsigned char strideA, unsigned char strideB,
                        unsigned char strideC, const hkMatrix4f& cFromA, const hkMatrix4f& cFromB) const;
};

// src: PC_PDB_2019 0x141eb15b0
template <>
void hclBlendSomeVerticesOperator::_blend_vectors<0>(
    const unsigned char* inputBufA, const unsigned char* inputBufB, unsigned char* outputBufC,
    unsigned char strideA, unsigned char strideB, unsigned char strideC,
    const hkMatrix4f& cFromA, const hkMatrix4f& cFromB) const
{
    const unsigned int numEntries = static_cast<unsigned int>(m_blendEntries.getSize());
    for (unsigned int i = 0; i < numEntries; ++i)
    {
        const BlendEntry& entry = m_blendEntries[i];
        const int vertexIndex = entry.m_vertexIndex;
        const float* sourceA = reinterpret_cast<const float*>(inputBufA + strideA * vertexIndex);
        const float* sourceB = reinterpret_cast<const float*>(inputBufB + strideB * vertexIndex);
        float* destination = reinterpret_cast<float*>(outputBufC + strideC * vertexIndex);

        hkVector4f positionA;
        hkVector4f positionB;
        positionA.set(sourceA[0], sourceA[1], sourceA[2], 0.0f);
        positionB.set(sourceB[0], sourceB[1], sourceB[2], 0.0f);

        hkVector4f transformedA;
        hkVector4f transformedB;
        cFromA.transformPosition(positionA, transformedA);
        cFromB.transformPosition(positionB, transformedB);

        const float weightA = entry.m_blendWeight;
        destination[0] = weightA * transformedA(0) + (1.0f - weightA) * transformedB(0);
        destination[1] = weightA * transformedA(1) + (1.0f - weightA) * transformedB(1);
        destination[2] = weightA * transformedA(2) + (1.0f - weightA) * transformedB(2);
    }
}
