// Functions of Havok/cloth/cloth/operator/blend/hclBlendSomeVerticesOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "shared/hclOperator.h"

// @f4 0x141eb1780  Havok/cloth/cloth/operator/blend/hclBlendSomeVerticesOperator.inl:71

class hclBlendSomeVerticesOperator : public hclOperator
{
public:
    struct BlendEntry
    {
        hkUint16 m_vertexIndex;
        hkReal m_blendWeight;
    };

protected:
    template <int TYPE>
    void _blend_vectors_simd(const hkUint8* inputBufA, const hkUint8* inputBufB, hkUint8* outputBufC,
        hkUint8 strideA, hkUint8 strideB, hkUint8 strideC, const hkMatrix4f& cFromA, const hkMatrix4f& cFromB) const;

public:
    hkArray<BlendEntry, hkContainerHeapAllocator> m_blendEntries;
    unsigned int m_bufferIdx_A;
    unsigned int m_bufferIdx_B;
    unsigned int m_bufferIdx_C;
    hkBool m_blendNormals;
    hkBool m_blendTangents;
    hkBool m_blendBitangents;
};

// src: PC_PDB_2019 0x141eb1780
template <>
void hclBlendSomeVerticesOperator::_blend_vectors_simd<1>(const hkUint8* inputBufA, const hkUint8* inputBufB, hkUint8* outputBufC,
    hkUint8 strideA, hkUint8 strideB, hkUint8 strideC, const hkMatrix4f& cFromA, const hkMatrix4f& cFromB) const
{
    const hkUint32 numEntries = m_blendEntries.getSize();
    for (hkUint32 i = 0; i < numEntries; ++i)
    {
        const hkUint16 vertexIndex = m_blendEntries[i].m_vertexIndex;

        hkVector4f& vC = *reinterpret_cast<hkVector4f*>(outputBufC + vertexIndex * strideC);
        const hkVector4f vA = *reinterpret_cast<const hkVector4f*>(inputBufA + vertexIndex * strideA);
        const hkVector4f vB = *reinterpret_cast<const hkVector4f*>(inputBufB + vertexIndex * strideB);

        hkVector4f cA;
        cFromA.transformDirection(vA, cA);
        hkVector4f cB;
        cFromB.transformDirection(vB, cB);

        const hkReal weightA = m_blendEntries[i].m_blendWeight;
        vC.setMul(cA, hkSimdFloat32(weightA));
        vC.addMul(cB, hkSimdFloat32(1.0f - weightA));
    }
}
