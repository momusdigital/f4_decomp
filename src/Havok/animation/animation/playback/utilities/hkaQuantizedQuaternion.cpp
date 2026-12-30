// Functions of Havok/animation/animation/playback/utilities/hkaQuantizedQuaternion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14201eb70  Havok/animation/animation/playback/utilities/hkaQuantizedQuaternion.cpp:414

extern const __m128 SMALLEST_MIN;   // src: PC_PDB_2019 SMALLEST_MIN, -sqrt(1/2)
extern const __m128 SMALLEST_RNG_INV;   // src: PC_PDB_2019 SMALLEST_RNG_INV, sqrt(2)/32766
extern const hkIntVector g_intVectorConstants_1_0;  // src: reasoned name, lanes equal to zero
extern const hkIntVector g_intVectorConstants_2_0;  // src: reasoned name, lanes equal to one
extern const hkIntVector g_intVectorConstants_3_0;  // src: reasoned name, lanes equal to two
extern const hkIntVector g_intVectorConstants_7_0;  // src: reasoned name, lanes equal to three

// src: PC_PDB_2019 0x14201eb70
class hkaQuantizedQuaternion
{
public:
    // Q14. Keep the masked values as raw lanes until both halves are combined.
    static __forceinline hkQuadFloat32 insertBits(hkVector4fComparisonParameter omitted,
        const hkQuadFloat32& component, const hkQuadFloat32& packed)
    {
        hkVector4fComparison keep;
        keep.setAndNot(hkVector4fComparison::convert(packed), omitted);
        hkVector4fComparison value;
        value.setAnd(omitted, hkVector4fComparison::convert(component));
        keep.setOr(value, keep);
        return keep.m_mask;
    }

    static void unpackQuaternions48(hkVector4f& dst0, hkVector4f& dst1, hkVector4f& dst2,
        hkVector4f& dst3, unsigned short const* const qq);
};

void hkaQuantizedQuaternion::unpackQuaternions48(hkVector4f& dst0, hkVector4f& dst1,
    hkVector4f& dst2, hkVector4f& dst3, unsigned short const* const qq)
{
    // Each load spans two packed rotations. Interleave matching 16-bit components.
    hkIntVector zero;
    zero.setZero();
    hkIntVector stream0;
    stream0.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(qq));
    hkIntVector stream1;
    stream1.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(qq + 6));
    hkIntVector high1;
    high1.setMergeTail16(stream1, zero);
    hkIntVector high0;
    high0.setMergeTail16(stream0, zero);
    hkIntVector low0;
    low0.setMergeHead16(stream0, zero);
    hkIntVector group0;
    group0.setSelect<hkVector4ComparisonMask::MASK_XY>(high0, low0);
    hkIntVector rotated0;
    rotated0.setPermutation<hkVectorPermutation::WXYZ>(group0);
    hkVector4f one; one = g_vectorfConstants[HK_QUADREAL_1];
    hkIntVector low1;
    low1.setMergeHead16(stream1, zero);
    hkIntVector group1;
    group1.setSelect<hkVector4ComparisonMask::MASK_XY>(high1, low1);
    hkIntVector pairLow;
    pairLow.setMergeHead32(low0, low1);
    hkIntVector pairHigh;
    pairHigh.setMergeTail32(low0, low1);
    hkIntVector rotated1;
    rotated1.setPermutation<hkVectorPermutation::WXYZ>(group1);
    hkIntVector rotationLow;
    rotationLow.setMergeHead32(rotated0, rotated1);
    hkIntVector rotationHigh;
    rotationHigh.setMergeTail32(rotated0, rotated1);
    hkIntVector packedFirst;
    packedFirst.setMergeHead32(pairLow, rotationLow);
    hkIntVector packedThird;
    packedThird.setMergeHead32(pairHigh, rotationHigh);
    hkVector4f step; step = SMALLEST_RNG_INV;
    hkIntVector packedSecond;
    packedSecond.setMergeTail32(pairLow, rotationLow);

    // The lower 15 bits of each word encode a component in [-1/sqrt(2), 1/sqrt(2)].
    hkIntVector slotLowBit;
    slotLowBit.setShiftRight16<15>(packedFirst);
    hkIntVector firstBits;
    firstBits.setShiftLeft16<1>(packedFirst);
    firstBits.setShiftRight16<1>(firstBits);
    hkVector4f first;
    firstBits.convertS32ToF32(first);
    hkVector4f bias; bias = SMALLEST_MIN;
    first.mul(step); first.add(bias);
    hkIntVector secondBits;
    secondBits.setShiftLeft16<1>(packedSecond);
    secondBits.setShiftRight16<1>(secondBits);
    hkVector4f second;
    secondBits.convertS32ToF32(second);
    second.mul(step); second.add(bias);

    // The top bits store a two-bit index and the sign of the missing component.
    hkIntVector slot;
    slot.setShiftRight16<15>(packedSecond);
    slot.setShiftLeft16<1>(slot);
    slot.setOr(slot, slotLowBit);
    hkIntVector thirdBits;
    thirdBits.setShiftLeft16<1>(packedThird);
    thirdBits.setShiftRight16<1>(thirdBits);
    hkIntVector signBit;
    signBit.setShiftRight16<15>(packedThird);
    signBit.setShiftLeft16<15>(signBit);
    hkVector4fComparison signIsClear = signBit.compareEqualS32(g_intVectorConstants_1_0);
    hkVector4fComparison signIsSet;
    signIsSet.setNot(signIsClear);
    hkVector4f third;
    thirdBits.convertS32ToF32(third);
    third.mul(step); third.add(bias);

    // Reconstruct the missing component using the unit length constraint.
    hkVector4f secondSq;
    secondSq.setMul(second, second);
    hkVector4f firstSq;
    firstSq.setMul(first, first);
    hkVector4f thirdSq;
    thirdSq.setMul(third, third);
    hkVector4f squareSum;
    squareSum.setAdd(secondSq, firstSq);
    squareSum.setAdd(squareSum, thirdSq);
    hkVector4f remaining;
    remaining.setSub(one, squareSum);

    // Q14. Refine the reciprocal square root before applying the stored sign.
    hkVector4f& magnitude = remaining;
    const __m128 estimate = _mm_rsqrt_ps(magnitude.m_quad);
    const __m128 halfEstimate = _mm_mul_ps(*(const __m128*)hkMath::hkSse_floatHalf, estimate);
    const __m128 normalizedSquare = _mm_mul_ps(_mm_mul_ps(estimate, magnitude.m_quad), estimate);
    hkVector4f inverseLength;
    inverseLength.m_quad = _mm_mul_ps(halfEstimate,
        _mm_sub_ps(*(const __m128*)hkMath::hkSse_floatThree, normalizedSquare));
    magnitude.setMul(magnitude, inverseLength);
    remaining.setFlipSign(remaining, signIsSet);

    // Insert the signed component at its original index in each lane.
    // Q14. Keep the partially restored Z vector available by reference for the W test.
    const hkVector4fComparison omittedX = slot.equalS32(g_intVectorConstants_1_0);
    const hkVector4fComparison omittedZ = slot.equalS32(g_intVectorConstants_3_0);
    hkVector4f selectX;
    selectX.m_quad = insertBits(omittedX, remaining.m_quad, first.m_quad);
    const hkVector4fComparison omittedY = slot.equalS32(g_intVectorConstants_2_0);
    hkVector4f partialZ;
    partialZ.m_quad = _mm_or_ps(_mm_andnot_ps(omittedZ.m_mask, second.getQuad()),
        _mm_and_ps(omittedZ.m_mask, remaining.m_quad));
    const hkVector4fComparison omittedW = slot.equalS32(g_intVectorConstants_7_0);
    hkVector4f partialY;
    partialY.m_quad = insertBits(omittedY, remaining.m_quad, second.m_quad);
    hkVector4f selectY;
    selectY.setSelect(omittedX, first, partialY);
    hkVector4f selectZ;
    selectZ.m_quad = insertBits(omittedW, third.m_quad, partialZ.getQuad());

    // Q14. Pair X and Y before restoring W. Repeat the W comparison inline
    // when keeping the original third component in the other lanes.
    hkVector4f xy01;
    xy01.m_quad = _mm_shuffle_ps(selectX.m_quad, selectY.m_quad, 0x44);
    hkVector4f xy23;
    xy23.m_quad = _mm_shuffle_ps(selectX.m_quad, selectY.m_quad, 0xEE);

    hkVector4fComparison insertedW;
    insertedW.setAnd(omittedW, hkVector4fComparison::convert(remaining.m_quad));
    const hkQuadFloat32 storedW = _mm_andnot_ps(
        slot.equalS32(g_intVectorConstants_7_0).m_mask, third.getQuad());
    hkVector4f selectW;
    selectW.m_quad = _mm_or_ps(insertedW.m_mask, storedW);

    hkVector4f zw01;
    zw01.m_quad = _mm_shuffle_ps(selectZ.m_quad, selectW.m_quad, 0x44);
    hkVector4f zw23;
    zw23.m_quad = _mm_shuffle_ps(selectZ.m_quad, selectW.m_quad, 0xEE);

    dst0.m_quad = _mm_shuffle_ps(xy01.m_quad, zw01.m_quad, 0x88);
    dst1.m_quad = _mm_shuffle_ps(xy01.m_quad, zw01.m_quad, 0xDD);
    dst2.m_quad = _mm_shuffle_ps(xy23.m_quad, zw23.m_quad, 0x88);
    dst3.m_quad = _mm_shuffle_ps(xy23.m_quad, zw23.m_quad, 0xDD);
}
