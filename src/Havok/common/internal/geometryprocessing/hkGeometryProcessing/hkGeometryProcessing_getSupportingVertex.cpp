#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
// Q14: statement order, temporaries and loop/condition forms in this function were chosen to reproduce the original code.
// src: Havok integer vector constants for this unit.
#define g_intVectorConstants g_intVectorConstants_2
#include "hkPlanarPrelude.h"
#undef g_intVectorConstants

// src: Havok naming for the three coordinate vectors in a transposed block.
class hkFourTransposedPointsf
{
public:
    hkVector4f m_verticesX;
    hkVector4f m_verticesY;
    hkVector4f m_verticesZ;

    __forceinline void dot(hkVector4fParameter x, hkVector4fParameter y,
                          hkVector4fParameter z, hkVector4f& dotsOut) const
    {
        hkVector4f dotsX, dotsY, dotsZ;
        dotsY.setMul(m_verticesY, y);
        dotsX.setMul(m_verticesX, x);
        dotsZ.setMul(m_verticesZ, z);
        dotsOut.setAdd(dotsY, dotsX);
        dotsOut.add(dotsZ);
    }
};

struct hkGeometryProcessing
{
    static void getSupportingVertex(const hkArrayBase<hkFourTransposedPointsf>& transposedVertices,
                                    const hkVector4f& direction, hkVector4f& vertexOut);
};

// src: PC_PDB_2019 0x141804b40
void hkGeometryProcessing::getSupportingVertex(
    const hkArrayBase<hkFourTransposedPointsf>& transposedVertices,
    const hkVector4f& direction, hkVector4f& vertexOut)
{
    const hkFourTransposedPointsf * blocks = transposedVertices.begin();
    const hkLong blockCount = transposedVertices.getSize();
    hkIntVector indices = hkIntVector::getConstant < HK_QUADINT_0123 >();
    hkIntVector bestIndices = indices;
    hkVector4f x, y, z;
    x.setBroadcast < 0 >(direction);
    y.setBroadcast < 1 >(direction);
    z.setBroadcast < 2 >(direction);
    hkVector4f bestDots;
    blocks[0].dot(x, y, z, bestDots);
    for (hkLong block = 1; (false !=(block >= blockCount)) == 0; block = block + 1)
    {
        hkVector4f dots;
        indices.setAddU32(indices, hkIntVector::getConstant < HK_QUADINT_4 >());
        blocks[block].dot(x, y, z, dots);
        hkVector4fComparison better;
        better =((bestDots.less(dots)));
        bestDots.setSelect(better, dots, bestDots);
        bestIndices.setSelect(better, indices, bestIndices);
    }
    const hkUint32 vertexIndex = bestIndices.getFirstComponentAtVectorMax(bestDots);
    const hkFourTransposedPointsf & block = *((vertexIndex >> 2) +blocks);
    const int lane = 3 & vertexIndex;
    hkVector4f v;
    const auto t361 = block.m_verticesX(lane);
    v(0) = t361;
    v(1) = block.m_verticesY(lane);
    auto t887 = block.m_verticesZ(lane);
    auto t147 = t887;
    v(2) = t147;
    v.setInt24W(vertexIndex);
    vertexOut = v;
}
