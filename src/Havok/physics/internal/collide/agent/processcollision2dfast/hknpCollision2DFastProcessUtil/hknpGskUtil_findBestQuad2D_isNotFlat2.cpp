#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define g_intVectorConstants g_intVectorConstants_2
#include "hkPlanarPrelude.h"
#include "havok_base.h"

extern const hkUint8 hkMath_g_popcount_table8[16];
extern __declspec(align(16)) const hkUint32 xmm_00000001000000010000000100000001[4];

class hknpGskUtil {
public:
    static int findBestQuad2D_isNotFlat2(const float* __restrict contacts_u,
        const float* __restrict contacts_v, int numContacts, const hkVector4fComparison* activePoints,
        const float* distances, const hkSimdFloat32& collisionAccuracy,
        int* const __restrict quadOut, int* totalNumberOfValidPoints);
};

static __forceinline hkUint32 vertexIsValid(const hkVector4fComparison* activePoints, int i)
{
    return (reinterpret_cast<const hkUint32*>(activePoints)[i] & 0x80000000u);
}

// src: PC_PDB_2019 0x1419146d0
int hknpGskUtil::findBestQuad2D_isNotFlat2(const float* __restrict contacts_u,
    const float* __restrict contacts_v, int numContacts, const hkVector4fComparison* activePoints,
    const float* distances, const hkSimdFloat32& collisionAccuracy,
    int* const __restrict quadOut, int* totalNumberOfValidPoints)
{
    hk4xVector2f point0;
    point0.m_x.setZero();
    point0.m_y.setZero();
    hkIntVector maxGradientDirIndices;
    maxGradientDirIndices.setZero();
    hkIntVector one;
    one.load<4>(xmm_00000001000000010000000100000001);
    maxGradientDirIndices.setSubU32(maxGradientDirIndices, one);
    hkVector4f maxGradient;
    maxGradient.setAll(-hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
    hkIntVector curIndices;
    curIndices = hkIntVector::getConstant(HK_QUADINT_0123);
    int i = 0;
    int numHits = 0;
    const hkVector4fComparison* active = activePoints;
    do {
        hkIntVector step;
        step.load<4, HK_IO_SIMD_ALIGNED>(g_intVectorConstants[HK_QUADINT_4]);
        hk4xVector2f contacts4;
        contacts4.m_x.load<4>(contacts_u + i);
        contacts4.m_y.load<4>(contacts_v + i);
        const hkVector4fComparison activePoints4 = *active++;
        numHits += hkMath_g_popcount_table8[activePoints4.getMask()];
        hkVector4f distance4, negDistance;
        distance4.load<4>(distances + i);
        negDistance.setNeg<4>(distance4);
        hkVector4fComparison currentPointBetter;
        currentPointBetter.setAnd(negDistance.greater(maxGradient), activePoints4);
        maxGradientDirIndices.setSelect(currentPointBetter, curIndices, maxGradientDirIndices);
        maxGradient.setSelect(currentPointBetter, negDistance, maxGradient);
        point0.setSelect(currentPointBetter, contacts4, point0);
        curIndices.setAddU32(curIndices, step);
        i += 4;
    } while (i < numContacts);
    *totalNumberOfValidPoints = numHits;
    hkVector4UtilImpl<float>::setXAtVectorMax(maxGradient, maxGradientDirIndices, point0.m_x, point0.m_y);
    maxGradientDirIndices.store<1>(quadOut);
    maxGradientDirIndices.setBroadcast<0>(maxGradientDirIndices);
    point0.selectVector<0>(point0);

    hk4xVector2f point1;
    point1.m_x.setZero();
    point1.m_y.setZero();
    hkIntVector otherSideIndices;
    otherSideIndices.setZero();
    hkVector4f otherSideDots;
    otherSideDots.setAll(-hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
    curIndices.load<4>(g_intVectorConstants[HK_QUADINT_0123]);
    i = 0;
    do {
        hkIntVector step;
        step.load<4, HK_IO_SIMD_ALIGNED>(g_intVectorConstants[HK_QUADINT_4]);
        hk4xVector2f contacts4, diff;
        contacts4.m_x.load<4>(contacts_u + i);
        contacts4.m_y.load<4>(contacts_v + i);
        diff.setSub(contacts4, point0);
        hkVector4f distance;
        hk4xVector2f::dot(diff, diff, distance);
        hkVector4fComparison currentPointBetter;
        const hkVector4fComparison activePoints4 = activePoints[i >> 2];
        currentPointBetter.setAnd(distance.greater(otherSideDots), activePoints4);
        otherSideIndices.setSelect(currentPointBetter, curIndices, otherSideIndices);
        otherSideDots.setSelect(currentPointBetter, distance, otherSideDots);
        point1.setSelect(currentPointBetter, contacts4, point1);
        curIndices.setAddU32(curIndices, step);
        i += 4;
    } while (i < numContacts);
    if (quadOut[0] < 0)
        return 0;

    hkVector4UtilImpl<float>::setXAtVectorMax(otherSideDots, otherSideIndices, point1.m_x, point1.m_y);
    otherSideIndices.store<1>((quadOut + 1));
    point1.selectVector<0>(point1);
    hk4xVector2f p0MinusP1;
    p0MinusP1.setSub(point0, point1);
    hkVector4f closestDistance;
    hkVector4f collisionAccuracy4;
    collisionAccuracy4.setAll(collisionAccuracy * hkSimdFloat32::getConstant<HK_QUADREAL_2>());
    closestDistance.setAll(distances[quadOut[0]]);
    hkIntVector maxGradientDirIndices_neighbor1 = maxGradientDirIndices;
    hkIntVector maxGradientDirIndices_neighbor2 = maxGradientDirIndices;
    hkVector4f maxGradientDirDots_neighbor1, maxGradientDirDots_neighbor2;
    maxGradientDirDots_neighbor1.setZero();
    maxGradientDirDots_neighbor2.setZero();
    curIndices = hkIntVector::getConstant(HK_QUADINT_0123);
    i = 0;
    do {
        hkIntVector step;
        step.load<4, HK_IO_SIMD_ALIGNED>(g_intVectorConstants[HK_QUADINT_4]);
        hk4xVector2f contacts4, diff;
        contacts4.m_x.load<4>(contacts_u + i);
        contacts4.m_y.load<4>(contacts_v + i);
        diff.setSub(contacts4, point0);
        hkVector4f distance4, dotsOrthoDir;
        distance4.load<4>(distances + i);
        distance4.sub(closestDistance);
        distance4.add(collisionAccuracy4);
        distance4.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(distance4);
        hk4xVector2f::dotPerpendicular(p0MinusP1, diff, dotsOrthoDir);
        dotsOrthoDir.mul(distance4);
        const hkVector4fComparison& activePoints4 = activePoints[i >> 2];
        hkVector4fComparison cmpGradientDirMax_neighbor1, cmpGradientDirMax_neighbor2;
        cmpGradientDirMax_neighbor1.setAnd(dotsOrthoDir.greater(maxGradientDirDots_neighbor1), activePoints4);
        maxGradientDirIndices_neighbor1.setSelect(cmpGradientDirMax_neighbor1, curIndices, maxGradientDirIndices_neighbor1);
        maxGradientDirDots_neighbor1.setSelect(cmpGradientDirMax_neighbor1, dotsOrthoDir, maxGradientDirDots_neighbor1);
        cmpGradientDirMax_neighbor2.setAnd(dotsOrthoDir.less(maxGradientDirDots_neighbor2), activePoints4);
        maxGradientDirIndices_neighbor2.setSelect(cmpGradientDirMax_neighbor2, curIndices, maxGradientDirIndices_neighbor2);
        maxGradientDirDots_neighbor2.setSelect(cmpGradientDirMax_neighbor2, dotsOrthoDir, maxGradientDirDots_neighbor2);
        curIndices.setAddU32(curIndices, step);
        i += 4;
    } while (i < numContacts);
    maxGradientDirIndices_neighbor1.broadcastComponentAtVectorMax(maxGradientDirDots_neighbor1);
    maxGradientDirDots_neighbor2.setNeg<4>(maxGradientDirDots_neighbor2);
    maxGradientDirIndices_neighbor2.broadcastComponentAtVectorMax(maxGradientDirDots_neighbor2);
    maxGradientDirIndices_neighbor1.store<1>((quadOut + 2));
    maxGradientDirIndices_neighbor2.store<1>((quadOut + 3));

    if (quadOut[1] == quadOut[0])
        return 1;
    int pntCount = 4;
    if (quadOut[2] == quadOut[3] || quadOut[0] == quadOut[3] || quadOut[1] == quadOut[3])
        --pntCount;
    if (quadOut[0] == quadOut[2] || quadOut[1] == quadOut[2]) {
        quadOut[2] = quadOut[3];
        --pntCount;
    }
    if (pntCount < 4) {
        for (i = 0; i < numContacts; ++i) {
            if (!vertexIsValid(activePoints, i) || i == quadOut[0] || i == quadOut[1] || i == quadOut[2])
                continue;
            const float u = contacts_u[i], v = contacts_v[i];
            if ((u == contacts_u[quadOut[0]] && v == contacts_v[quadOut[0]]) ||
                (u == contacts_u[quadOut[1]] && v == contacts_v[quadOut[1]]) ||
                (u == contacts_u[quadOut[2]] && v == contacts_v[quadOut[2]]))
                continue;
            quadOut[pntCount++] = i;
            if (pntCount == 4)
                break;
        }
    }
    return pntCount;
}
