// Functions of Havok/behavior/behavior/driver/handik/hkbHandIkDriverInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14198b270  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:691
namespace ns_hkMath_quadFabs_hkbHandIkDriverInfo {
// Quad of four floats the engine's math helpers work on.
typedef __m128 hkQuad;

namespace hkMath
{
hkQuad quadFabs(const hkQuad& q);
}

// src: PC_PDB_2019 0x14198b270
hkQuad hkMath::quadFabs(const hkQuad& v)
{
    __m128i i = _mm_castps_si128(v);
    i = _mm_slli_epi32(i, 1);
    i = _mm_srli_epi32(i, 1);
    return _mm_castsi128_ps(i);
}
}   // namespace ns_hkMath_quadFabs_hkbHandIkDriverInfo

// @f4 0x14198b290  Havok/behavior/behavior/driver/handik/hkbHandIkDriverInfo.cpp:27
namespace ns_hkbHandIkDriverInfo_Hand_ctor {
// src: PC_PDB_2019 0x14198b290

extern "C" {
extern const __m128 xmm_00000000000000003f80000000000000;
extern const __m128 g_vectorfConstants_2_m128_f32_0;
extern const __m128 g_vectorfConstants_32_m128_f32_0;
}



class hkQuaternionf
{
public:
    __m128 m_quad;
    hkQuaternionf() {}
    hkQuaternionf(const __m128& a_quad) : m_quad(a_quad) {}
};

struct HandAxes
{
    hkVector4f m_elbowAxisLS;
    hkVector4f m_backHandNormalLS;
    __forceinline HandAxes(__m128 a_axis) : m_elbowAxisLS(a_axis), m_backHandNormalLS(a_axis) {}
};

class hkbHandIkDriverInfo
{
public:
    struct Hand : HandAxes
    {
        hkVector4f m_handOffsetLS;
        hkQuaternionf m_handOrienationOffsetLS;
        float m_maxElbowAngleDegrees;
        float m_minElbowAngleDegrees;
        short m_shoulderIndex;
        short m_shoulderSiblingIndex;
        short m_elbowIndex;
        short m_elbowSiblingIndex;
        short m_wristIndex;
        char m_enforceEndPosition;
        char m_enforceEndRotation;
        char m_pad[4];
        hkStringPtr m_localFrameName;

        Hand();
    };
};

hkbHandIkDriverInfo::Hand::Hand()
    : HandAxes(xmm_00000000000000003f80000000000000),
      m_handOffsetLS(g_vectorfConstants_2_m128_f32_0),
      m_handOrienationOffsetLS(g_vectorfConstants_32_m128_f32_0),
      m_maxElbowAngleDegrees(180.0f),
      m_minElbowAngleDegrees(0.0f),
      m_shoulderIndex(-1),
      m_shoulderSiblingIndex(-1),
      m_elbowIndex(-1),
      m_elbowSiblingIndex(-1),
      m_wristIndex(-1),
      m_enforceEndPosition(1),
      m_enforceEndRotation(0),
      m_localFrameName()
{
}
}   // namespace ns_hkbHandIkDriverInfo_Hand_ctor

// @f4 0x14198b300  Havok/behavior/behavior/driver/handik/hkbHandIkDriverInfo.cpp:31
// The SIMD constant contains 1.0f in all four lanes.
extern const hkQuadFloat32 g_vectorfConstants_3_m128_f32_0;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
};

class hkbHandIkDriverInfo : public hkReferencedObject
{
public:
    struct Hand
    {
        hkVector4f m_elbowAxisLS;
        hkVector4f m_backHandNormalLS;
        hkVector4f m_handOffsetLS;
        hkQuaternionf m_handOrienationOffsetLS;
        hkFloat32 m_maxElbowAngleDegrees;
        hkFloat32 m_minElbowAngleDegrees;
        hkInt16 m_shoulderIndex;
        hkInt16 m_shoulderSiblingIndex;
        hkInt16 m_elbowIndex;
        hkInt16 m_elbowSiblingIndex;
        hkInt16 m_wristIndex;
        hkBool m_enforceEndPosition;
        hkBool m_enforceEndRotation;
        hkStringPtr m_localFrameName;
    };

    bool isValid(const hkaSkeleton* skeleton, hkStringPtr& errorString) const;

    hkArray<Hand> m_hands;
    hkInt8 m_fadeInOutCurve;
};

// As in hkVector4f::isNormalized, check only the three directional components.
static __forceinline bool isNormalizedDirection(const hkVector4f& direction, hkFloat32 epsilon = 1e-4f)
{
    if (direction.isOk<3>()) {
        const hkSimdFloat32 lengthDifference =
            direction.lengthSquared<3>() - hkSimdFloat32::convert(g_vectorfConstants_3_m128_f32_0);
        hkSimdFloat32 lengthError;
        lengthError.setAbs(lengthDifference);
        return lengthError < hkSimdFloat32::fromFloat(epsilon);
    }
    return false;
}

// src: PC_PDB_2019 0x14198b300
bool hkbHandIkDriverInfo::isValid(const hkaSkeleton* skeleton, hkStringPtr& errorString) const
{
    for (int i = 0; i < m_hands.getSize(); ++i) {
        const Hand& hand = m_hands[i];
        hkInt16 shoulderIndex;
        hkInt16 elbowIndex;
        hkInt16 wristIndex;
        if ((shoulderIndex = hand.m_shoulderIndex) < 0 || (elbowIndex = hand.m_elbowIndex) < 0 ||
            (wristIndex = hand.m_wristIndex) < 0) {
            errorString = "You must specify all three bone indices.";
            return false;
        }
        if (shoulderIndex == elbowIndex || shoulderIndex == wristIndex || elbowIndex == wristIndex) {
            errorString = "You must specify unique bone indices for the three bones.";
            return false;
        }
        if (!isNormalizedDirection(hand.m_elbowAxisLS)) {
            errorString = "Elbow axis must be normalized.";
            return false;
        }
        if (!isNormalizedDirection(hand.m_backHandNormalLS)) {
            errorString = "Back hand normal must be normalized.";
            return false;
        }
        if (skeleton) {
            int elbowDepth = -1;
            int shoulderDepth = -1;
            hkInt16 boneIndex = wristIndex;
            for (int depth = 0; boneIndex != -1; ++depth) {
                if (boneIndex == elbowIndex) {
                    elbowDepth = depth;
                }
                if (boneIndex == shoulderIndex) {
                    shoulderDepth = depth;
                }
                boneIndex = skeleton->m_parentIndices[boneIndex];
            }
            if (elbowDepth <= 0 || shoulderDepth <= 0 || elbowDepth >= shoulderDepth) {
                errorString = "The bones are out of order.  The shoulder must be rootward of the elbow and the elbow "
                              "must be rootward of the wrist.";
                return false;
            }
        }
    }
    return true;
}
