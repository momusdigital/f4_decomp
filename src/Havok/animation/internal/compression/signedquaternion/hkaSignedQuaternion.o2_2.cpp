// Functions of Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaSignedQuaternion
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkaSignedQuaternion.h"

// @f4 0x141fbec60  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:144
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkVector4Comparison_maskToLastIndex")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaSignedQuaternion
#define hkVector4Comparison_maskToLastIndex hkVector4Comparison_maskToLastIndex_2

extern const float real_42b230df; // Scale from the retained component range to signed seven-bit units.
extern const hkVector4f hkIntVector_setConvertF32toS32_two31; // Broadcast signed-integer overflow threshold.
extern const hkIntVector xmm_0000003f0000003f0000003f0000003f; // Broadcast quantization bias for seven-bit components.


// src: PC_PDB_2019 0x141fbec60
void hkaSignedQuaternion::packSignedQuaternion24(const hkQuaternionf* quaternion, unsigned char* out)
{
    const hkVector4f& components = quaternion->getImag();
    const int dropped = components.getIndexOfMaxAbsComponent<4>();
    const float scale = real_42b230df;
    hkVector4f scaled;
    scaled.setMul(hkSimdFloat32::fromFloat(scale), components);

    hkIntVector packed;
    const hkVector4fComparison overflow = scaled.greaterEqual(hkIntVector_setConvertF32toS32_two31);
    packed.m_quad = _mm_xor_si128(_mm_cvttps_epi32(scaled.getQuad()), _mm_castps_si128(overflow.m_mask));
    packed.setAddU32(packed, xmm_0000003f0000003f0000003f0000003f);
    packed.setConvertSaturateS32ToS16(packed, packed);
    packed.setConvertSaturateS16ToU8(packed, packed);

    __declspec(align(16)) hkUint32 intQuat[4];
    packed.store<4>(intQuat);
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(intQuat);

    int index = dropped == 0;
    out[0] = bytes[index++];
    index += index == dropped;
    out[1] = bytes[index++];
    index += index == dropped;
    const unsigned char third = bytes[index];
    out[2] = third;

    const hkSimdFloat32 droppedComponent = components.getComponent(dropped);
    out[0] |= static_cast<unsigned char>(dropped << 7);
    out[1] |= static_cast<unsigned char>((dropped & ~1) << 6);
    const bool negative = droppedComponent.isLessZero() != 0;
    out[2] = static_cast<unsigned char>(third | (negative << 7));
}
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkVector4Comparison_maskToLastIndex")

// @f4 0x141fbfa10  Havok/animation/internal/compression/signedquaternion/hkaSignedQuaternion.cpp:716
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaSignedQuaternion
#define HKMASKALIGN_SPECIAL_MEMBERS


// src: PC_PDB_2019 0x141fbfa10
void hkaSignedQuaternion::unpackSignedQuaternion40(const unsigned char* __restrict in, hkQuaternionf* __restrict out)
{
    hkVector4f constant;
    constant.setAll(hkSimdFloat32::fromFloat(2047.0f));

    hkIntVector inV;
    inV.loadNotAligned<2>(reinterpret_cast<const hkUint32*>(in));

    // Each stored component occupies 12 bits. The middle one starts mid-byte.
    hkIntVector permBytes;
    permBytes.m_quad.m128i_u32[0] = 0x00000100;
    permBytes.m_quad.m128i_u32[1] = 0x00000201;
    permBytes.m_quad.m128i_u32[2] = 0x00000403;
    permBytes.m_quad.m128i_u32[3] = 0x00000000;

    hkIntVector mask;
    mask.m_quad.m128i_u32[0] = 0x0fff;
    mask.m_quad.m128i_u32[1] = 0x0fff;
    mask.m_quad.m128i_u32[2] = 0x0fff;
    mask.m_quad.m128i_u32[3] = 0x0000;

    // Reciprocal of the product of 2047 and the square root of two.
    hkSimdFloat32 scale = hkSimdFloat32::fromFloat(0.0003454356628935784f);

    // Fill the unused lane with the bias so it becomes zero after subtraction.
    hkIntVector signmask2;
    signmask2.m_quad.m128i_u32[0] = 0;
    signmask2.m_quad.m128i_u32[1] = 0;
    signmask2.m_quad.m128i_u32[2] = 0;
    signmask2.m_quad.m128i_u32[3] = 0x07ff;

    hkIntVector permuted;
    permuted.setPermuteU8(inV, permBytes);

    hkIntVector shifted;
    shifted.setShiftRight32<4>(permuted);

    hkIntVector selected;
    selected.setSelect<hkVector4ComparisonMask::MASK_Y>(shifted, permuted);
    selected.setAnd(selected, mask);
    selected.setOr(selected, signmask2);

    hkVector4f v;
    selected.convertS32ToF32(v);
    v.sub(constant);
    v.mul(scale);

    hkSimdFloat32 dot = v.dot<4>(v);
    hkSimdFloat32 oneMinusDot = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - dot;
    hkSimdFloat32 w = oneMinusDot.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    // Bit 38 carries the sign of the reconstructed component.
    hkIntVector signmask;
    signmask.m_quad.m128i_u32[0] = 0x40;
    signmask.m_quad.m128i_u32[1] = 0x40;
    signmask.m_quad.m128i_u32[2] = 0x40;
    signmask.m_quad.m128i_u32[3] = 0x40;
    hkIntVector signBits;
    signBits.setAnd(inV, signmask);
    signBits.setBroadcast<1>(signBits);
    hkVector4fComparison signCmp = signBits.equalS32(signmask);
    w.setFlipSign(w, signCmp);

    // Bits 36 and 37 select the reconstructed component.
    hkIntVector shiftMask;
    shiftMask.m_quad.m128i_u32[0] = 0;
    shiftMask.m_quad.m128i_u32[1] = 0x30;
    shiftMask.m_quad.m128i_u32[2] = 0;
    shiftMask.m_quad.m128i_u32[3] = 0;
    hkIntVector shiftBits;
    shiftBits.setAnd(shiftMask, inV);
    shiftBits.setBroadcast<1>(shiftBits);

    hkVector4f& quaternion = out->m_vec;
    // Q14: The W case needs no permutation and writes the result directly.
    switch (shiftBits.getComponent<0>()) {
        case 0x00:
            v.setPermutation<hkVectorPermutation::WXYZ>(v);
            v.setComponent<0>(w);
            break;
        case 0x10:
            v.setPermutation<hkVectorPermutation::XWYZ>(v);
            v.setComponent<1>(w);
            break;
        case 0x20:
            v.setPermutation<hkVectorPermutation::XYWZ>(v);
            v.setComponent<2>(w);
            break;
        case 0x30:
            quaternion.setXYZ_W(v, w);
            return;
    }
    quaternion = v;
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
