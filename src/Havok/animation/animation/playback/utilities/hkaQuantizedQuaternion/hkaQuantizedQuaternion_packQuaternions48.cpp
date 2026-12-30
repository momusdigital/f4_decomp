#define g_intVectorConstants g_intVectorConstants_2
#include "hkPlanarPrelude.h"
#undef g_intVectorConstants

extern const hkVector4f SMALLEST_MIN_REAL;
extern const hkVector4f SMALLEST_RNG_REAL;

// src: PC_PDB_2019 hkaQuantizedQuaternion
class hkaQuantizedQuaternion
{
  public:
    static void packQuaternions48(unsigned short *const dst, const hkQuaternionf &src0, const hkQuaternionf &src1,
                                  const hkQuaternionf &src2, const hkQuaternionf &src3);
};

// src: PC_PDB_2019 0x14201e650
void hkaQuantizedQuaternion::packQuaternions48(unsigned short *const dst, const hkQuaternionf &src0,
                                               const hkQuaternionf &src1, const hkQuaternionf &src2,
                                               const hkQuaternionf &src3)
{
    hkMatrix4f columns;
    columns.setCols(src0.m_vec, src1.m_vec, src2.m_vec, src3.m_vec);
    hkVector4f x, y, z, w;
    columns.getRows(x, y, z, w);
    hkVector4f normalized0, normalized1, normalized2, normalized3;
    normalized0.setSub(src0.m_vec, SMALLEST_MIN_REAL);
    normalized0.mul(SMALLEST_RNG_REAL);
    normalized1.setSub(src1.m_vec, SMALLEST_MIN_REAL);
    normalized1.mul(SMALLEST_RNG_REAL);
    normalized2.setSub(src2.m_vec, SMALLEST_MIN_REAL);
    normalized2.mul(SMALLEST_RNG_REAL);
    normalized3.setSub(src3.m_vec, SMALLEST_MIN_REAL);
    normalized3.mul(SMALLEST_RNG_REAL);
    hkIntVector q0i, q1i, q2i, q3i;
    q0i.setConvertF32toU32(normalized0);
    q1i.setConvertF32toU32(normalized1);
    q2i.setConvertF32toU32(normalized2);
    q3i.setConvertF32toU32(normalized3);

    x.setAbs(x);
    y.setAbs(y);
    z.setAbs(z);
    w.setAbs(w);
    hkVector4fComparison chooseX = y.less(x);
    x.setSelect(chooseX, x, y);
    hkIntVector indices;
    indices.setSelect(chooseX, hkIntVector::getConstant<HK_QUADINT_0>(), hkIntVector::getConstant<HK_QUADINT_1>());
    hkVector4fComparison choices[2];
    choices[0] = z.less(x);
    x.setSelect(choices[0], x, z);
    indices.setSelect(choices[0], indices, hkIntVector::getConstant<HK_QUADINT_2>());
    choices[1] = w.less(x);
    indices.setSelect(choices[1], indices, hkIntVector::getConstant<HK_QUADINT_3>());
    hkIntVector packedIndices;
    packedIndices.setConvertSaturateS32ToS16(indices, indices);
    __declspec(align(16)) hkUint16 maxj[4];
    packedIndices.store<2>(reinterpret_cast<hkUint32 *>(maxj));

    switch (maxj[0])
    {
    case 0:
        q0i.setPermutation<hkVectorPermutation::YZWX>(q0i);
        break;
    case 1:
        q0i.setPermutation<hkVectorPermutation::XZWY>(q0i);
        break;
    case 2:
        q0i.setPermutation<hkVectorPermutation::XYWZ>(q0i);
        break;
    }
    switch (maxj[1])
    {
    case 0:
        q1i.setPermutation<hkVectorPermutation::YZWX>(q1i);
        break;
    case 1:
        q1i.setPermutation<hkVectorPermutation::XZWY>(q1i);
        break;
    case 2:
        q1i.setPermutation<hkVectorPermutation::XYWZ>(q1i);
        break;
    }
    switch (maxj[2])
    {
    case 0:
        q2i.setPermutation<hkVectorPermutation::YZWX>(q2i);
        break;
    case 1:
        q2i.setPermutation<hkVectorPermutation::XZWY>(q2i);
        break;
    case 2:
        q2i.setPermutation<hkVectorPermutation::XYWZ>(q2i);
        break;
    }
    switch (maxj[3])
    {
    case 0:
        q3i.setPermutation<hkVectorPermutation::YZWX>(q3i);
        break;
    case 1:
        q3i.setPermutation<hkVectorPermutation::XZWY>(q3i);
        break;
    case 2:
        q3i.setPermutation<hkVectorPermutation::XYWZ>(q3i);
        break;
    }
    dst[0] = static_cast<hkUint16>((q0i.m_quad.m128i_u16[0] & 0x7fff) | (maxj[0] << 15));
    dst[1] = static_cast<hkUint16>((q0i.m_quad.m128i_u16[2] & 0x7fff) | ((maxj[0] << 14) & 0x8000));
    dst[2] = static_cast<hkUint16>((q0i.m_quad.m128i_u16[4] & 0x7fff) | ((src0.m_vec(maxj[0]) < 0.0f) << 15));
    dst[3] = static_cast<hkUint16>((q1i.m_quad.m128i_u16[0] & 0x7fff) | (maxj[1] << 15));
    dst[4] = static_cast<hkUint16>((q1i.m_quad.m128i_u16[2] & 0x7fff) | ((maxj[1] << 14) & 0x8000));
    dst[5] = static_cast<hkUint16>((q1i.m_quad.m128i_u16[4] & 0x7fff) | ((src1.m_vec(maxj[1]) < 0.0f) << 15));
    dst[6] = static_cast<hkUint16>((q2i.m_quad.m128i_u16[0] & 0x7fff) | (maxj[2] << 15));
    dst[7] = static_cast<hkUint16>((q2i.m_quad.m128i_u16[2] & 0x7fff) | ((maxj[2] << 14) & 0x8000));
    dst[8] = static_cast<hkUint16>((q2i.m_quad.m128i_u16[4] & 0x7fff) | ((src2.m_vec(maxj[2]) < 0.0f) << 15));
    dst[9] = static_cast<hkUint16>((q3i.m_quad.m128i_u16[0] & 0x7fff) | (maxj[3] << 15));
    dst[10] = static_cast<hkUint16>((q3i.m_quad.m128i_u16[2] & 0x7fff) | ((maxj[3] << 14) & 0x8000));
    dst[11] = static_cast<hkUint16>((q3i.m_quad.m128i_u16[4] & 0x7fff) | ((src3.m_vec(maxj[3]) < 0.0f) << 15));
}
