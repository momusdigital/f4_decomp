#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"


extern const __m128 linearLimit_hknpConvexPolytopeShape;
extern const __m128 coeff4_hknpConvexPolytopeShape;
extern const __m128 coeff3_hknpConvexPolytopeShape;
extern const __m128 coeff2_hknpConvexPolytopeShape;
extern const __m128 coeff1_hknpConvexPolytopeShape;
extern const __m128 coeff0_hknpConvexPolytopeShape;

// Evaluate the SSE arcsine using the original shared polynomial constants.
static __forceinline float supportArcSin(float value)
{
    const __m128 input = _mm_load_ss(&value);
    __m128 magnitude =
        _mm_andnot_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_signMask), input);
    magnitude = _mm_min_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_floatOne), magnitude);
    const __m128 sign =
        _mm_and_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_signMask), input);
    const __m128 linear = _mm_cmplt_ps(magnitude, linearLimit_hknpConvexPolytopeShape);
    const __m128 reducedSquare =
        _mm_mul_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_floatHalf),
                   _mm_sub_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_floatOne), magnitude));
    const __m128 reducedValue = _mm_sqrt_ps(reducedSquare);
    const __m128 square = _mm_mul_ps(magnitude, magnitude);
    const __m128 reduce =
        _mm_cmpgt_ps(magnitude, *reinterpret_cast<const __m128*>(hkMath::hkSse_floatHalf));
    const __m128 x = _mm_or_ps(_mm_andnot_ps(reduce, magnitude),
                               _mm_and_ps(reduce, reducedValue));
    const __m128 z = _mm_or_ps(_mm_andnot_ps(reduce, square),
                               _mm_and_ps(reduce, reducedSquare));

    __m128 approximation = _mm_mul_ps(coeff4_hknpConvexPolytopeShape, z);
    approximation = _mm_add_ps(coeff3_hknpConvexPolytopeShape, approximation);
    approximation = _mm_mul_ps(approximation, z);
    approximation = _mm_add_ps(coeff2_hknpConvexPolytopeShape, approximation);
    approximation = _mm_mul_ps(approximation, z);
    approximation = _mm_add_ps(coeff1_hknpConvexPolytopeShape, approximation);
    approximation = _mm_mul_ps(approximation, z);
    approximation = _mm_add_ps(coeff0_hknpConvexPolytopeShape, approximation);
    approximation = _mm_mul_ps(approximation, z);
    approximation = _mm_mul_ps(approximation, x);
    approximation = _mm_add_ps(approximation, x);
    __m128 restored = _mm_add_ps(approximation, approximation);
    restored = _mm_sub_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_piOver2), restored);
    approximation = _mm_or_ps(_mm_andnot_ps(reduce, approximation),
                              _mm_and_ps(reduce, restored));
    approximation = _mm_or_ps(_mm_andnot_ps(linear, approximation),
                              _mm_and_ps(linear, magnitude));
    return _mm_cvtss_f32(_mm_xor_ps(approximation, sign));
}

static __forceinline hkVector4f closestPointOnTriangle(hkVector4fParameter point,
                                                      hkVector4fParameter a,
                                                      hkVector4fParameter b,
                                                      hkVector4fParameter c)
{
    hkVector4f lower, upper;
    lower.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(),
                   hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>());
    upper.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(),
                   hkVector4f::getConstant<HK_QUADREAL_MAX>());

    hkVector4f ab, bc, ca, ap, bp, cp;
    ab.setSub(b, a);
    bc.setSub(c, b);
    ca.setSub(a, c);
    ap.setSub(point, a);
    bp.setSub(point, b);
    cp.setSub(point, c);

    hkVector4f normal, crossAB, crossBC, crossCA, sideDots;
    normal.setCross(ab, bc);
    crossAB.setCross(ab, ap);
    crossBC.setCross(bc, bp);
    crossCA.setCross(ca, cp);
    hkVector4fUtil::dot3_3vs3(crossAB, normal, crossBC, normal, crossCA, normal, sideDots);

    hkVector4f trianglePoint;
    if (sideDots.greater(lower).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        hkSimdFloat32 projection;
        projection.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(normal.dot<3>(ap),
                                                         normal.lengthSquared<3>());
        trianglePoint.setSubMul(point, normal, projection);
    } else {
        hkVector4f edgeLengthsSquared, edgeDots, fractions;
        hkVector4fUtil::dot3_3vs3(ab, ab, bc, bc, ca, ca, edgeLengthsSquared);
        hkVector4fUtil::dot3_3vs3(ap, ab, bp, bc, cp, ca, edgeDots);
        fractions.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(edgeDots, edgeLengthsSquared);
        fractions.setClamped(fractions, lower, upper);

        hkVector4f deltaAB, deltaBC, deltaCA, closestDelta;
        deltaAB.setSubMul(ap, ab, fractions.getComponent<0>());
        deltaBC.setSubMul(bp, bc, fractions.getComponent<1>());
        const hkSimdFloat32 distanceAB = deltaAB.lengthSquared<3>();
        deltaCA.setSubMul(cp, ca, fractions.getComponent<2>());
        const hkSimdFloat32 distanceBC = deltaBC.lengthSquared<3>();
        closestDelta.setSelect(distanceAB.less(distanceBC), deltaAB, deltaBC);
        closestDelta.setSelect(closestDelta.lengthSquared<3>().less(deltaCA.lengthSquared<3>()),
                               closestDelta, deltaCA);
        trianglePoint.setSub(point, closestDelta);
    }
    return trianglePoint;
}

namespace hknpConvexPolytopeShapeUtils {

// src: PC_PDB_2019 0x141656f30
float findFaceSupportAngle(hknpConvexPolytopeShape::Face* faceInfo, int numFaceInfos,
                           int* indices, hkVector4f* vertices, int faceIndex,
                           const hkVector4f& faceNormal)
{
    hkSimdFloat32 minSupportDot = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    const hknpConvexPolytopeShape::Face& face = faceInfo[faceIndex];
    const int* faceIndices = indices + face.m_firstIndex;
    const int numFaceIndices = face.m_numIndices;

    for (int otherFaceIndex = 0; otherFaceIndex < numFaceInfos; ++otherFaceIndex) {
        if (otherFaceIndex == faceIndex) {
            continue;
        }
        const hknpConvexPolytopeShape::Face& otherFace = faceInfo[otherFaceIndex];
        const int* otherIndices = indices + otherFace.m_firstIndex;
        const int numOtherIndices = otherFace.m_numIndices;
        for (int current = 0, previous = numOtherIndices - 1; current < numOtherIndices;
             previous = current++) {
            bool currentOnFace = false;
            bool previousOnFace = false;
            for (ptrdiff_t i = 0; i < numFaceIndices; ++i) {
                currentOnFace = currentOnFace || otherIndices[current] == faceIndices[i];
                previousOnFace = previousOnFace || otherIndices[previous] == faceIndices[i];
            }

            // Take the unshared endpoint of each edge that meets the selected face.
            hkVector4f point;
            if (currentOnFace && !previousOnFace) {
                point = vertices[otherIndices[previous]];
            } else if (!currentOnFace && previousOnFace) {
                point = vertices[otherIndices[current]];
            } else {
                continue;
            }

            hkVector4f closestPoint;
            closestPoint.setZero();
            hkSimdFloat32 minDistanceSquared = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();

            // Find the nearest point on the face's triangle fan.
            for (int i = 1; i < numFaceIndices - 1; ++i) {
                const hkVector4f trianglePoint =
                    closestPointOnTriangle(point, vertices[faceIndices[0]], vertices[faceIndices[i]],
                                           vertices[faceIndices[i + 1]]);

                hkVector4f offset;
                offset.setSub(trianglePoint, point);
                const hkSimdFloat32 distanceSquared = offset.lengthSquared<3>();
                if (distanceSquared.isLess(minDistanceSquared)) {
                    minDistanceSquared = distanceSquared;
                    closestPoint = trianglePoint;
                }
            }

            hkVector4f supportDirection;
            supportDirection.setSub(closestPoint, point);
            supportDirection.normalize<3, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
            minSupportDot.setMin(minSupportDot, supportDirection.dot<3>(faceNormal));
        }
    }

    return supportArcSin(minSupportDot.getReal());
}

} // namespace hknpConvexPolytopeShapeUtils
