// Functions of Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fca1a0  Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifierUtils.cpp:14
namespace ns_hkbCombineTransformsModifierUtils_modifyInternal {

class hkVector4f {
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) : m_quad(v.m_quad) {}
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    template <int N> void setNeg(const hkVector4f& v);
    __m128 m_quad;
};
template <>
inline void hkVector4f::setNeg<4>(const hkVector4f& v) {
    __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 0x1);
    mask = _mm_shuffle_epi32(mask, _MM_SHUFFLE(0, 0, 0, 0));
    m_quad = _mm_xor_ps(_mm_castsi128_ps(mask), v.m_quad);
}
template <>
inline void hkVector4f::setNeg<3>(const hkVector4f& v) {
    __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 0x1);
    mask = _mm_shuffle_epi32(mask, _MM_SHUFFLE(1, 0, 0, 0));
    m_quad = _mm_xor_ps(_mm_castsi128_ps(mask), v.m_quad);
}


class hkbCombineTransformsModifier {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    hkVector4f m_translationOut;      // 60
    hkQuaternionf m_rotationOut;      // 70
    hkVector4f m_leftTranslation;     // 80
    hkQuaternionf m_leftRotation;     // 90
    hkVector4f m_rightTranslation;    // a0
    hkQuaternionf m_rightRotation;    // b0
    hkBool m_invertLeftTransform;     // c0
    hkBool m_invertRightTransform;    // c1
    hkBool m_invertResult;            // c2
};

class hkbCombineTransformsModifierUtils {
public:
    static void modifyInternal(hkbCombineTransformsModifier& mod);
private:
    static void multiply(const hkVector4f& t1, const hkQuaternionf& r1, const hkVector4f& t2, const hkQuaternionf& r2, hkVector4f& tOut, hkQuaternionf& rOut);
};

// src: PC_PDB_2019 0x141fca1a0
void hkbCombineTransformsModifierUtils::modifyInternal(hkbCombineTransformsModifier& mod) {
    const int invertResult = mod.m_invertResult ? 1 : 0;
    hkVector4f ta;
    hkQuaternionf qa;
    if ((mod.m_invertLeftTransform ? 1 : 0) != invertResult) {
        ta.setNeg<4>(mod.m_leftTranslation);
        qa.setInverse(mod.m_leftRotation);
    } else {
        ta = mod.m_leftTranslation;
        qa = mod.m_leftRotation;
    }
    hkVector4f tb;
    hkQuaternionf qb;
    if ((mod.m_invertRightTransform ? 1 : 0) != invertResult) {
        tb.setNeg<4>(mod.m_rightTranslation);
        qb.setInverse(mod.m_rightRotation);
    } else {
        tb = mod.m_rightTranslation;
        qb = mod.m_rightRotation;
    }
    if (mod.m_invertResult)
        multiply(tb, qb, ta, qa, mod.m_translationOut, mod.m_rotationOut);
    else
        multiply(ta, qa, tb, qb, mod.m_translationOut, mod.m_rotationOut);
}
}   // namespace ns_hkbCombineTransformsModifierUtils_modifyInternal

// @f4 0x141fca2b0  Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifierUtils.cpp:65
namespace ns_hkbCombineTransformsModifierUtils_multiply {
// stand-in: hkbCombineTransformsModifierUtils
class hkbCombineTransformsModifierUtils {
public:
  static void multiply(const hkVector4f &ta, const hkQuaternionf &qa,
                       const hkVector4f &tb, const hkQuaternionf &qb,
                       hkVector4f &tOut, hkQuaternionf &qOut);
};

// src: PC_PDB_2019 0x141fca2b0
void hkbCombineTransformsModifierUtils::multiply(const hkVector4f &ta, const hkQuaternionf &qa,
                       const hkVector4f &tb, const hkQuaternionf &qb,
                       hkVector4f &tOut, hkQuaternionf &qOut)
{
  hkVector4f tmp;
  tmp.setRotatedDir(qa, tb);
  tOut.setAdd(ta, tmp);
  qOut.setMul(qa, qb);
}
}   // namespace ns_hkbCombineTransformsModifierUtils_multiply
