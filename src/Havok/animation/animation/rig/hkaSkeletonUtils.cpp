// Functions of Havok/animation/animation/rig/hkaSkeletonUtils in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>
#include "shared/ByteBuffer.h"
#include "shared/ValueBuffer.h"
#include "shared/Vector4.h"
#include "types/hkaSkeletonUtils.h"

// @f4 0x1418852c0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hkaSkeletonUtils(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x1418852e0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hkaSkeletonUtils(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x141885310  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2300
extern "C" const volatile __m128i xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f;
extern "C" const volatile __m128i xmm_33333333333333333333333333333333;
extern "C" const volatile __m128i xmm_55555555555555555555555555555555;

int hkMath_countBitsSet_hkaSkeletonUtils(unsigned int value) {
    __m128i m55 = _mm_load_si128((const __m128i*)&xmm_55555555555555555555555555555555);
    __m128i m33 = _mm_load_si128((const __m128i*)&xmm_33333333333333333333333333333333);
    __m128i m0f = _mm_load_si128((const __m128i*)&xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f);
    __m128i x = _mm_cvtsi32_si128((int)value);
    __m128i y = x;
    x = _mm_and_si128(x, m55);
    y = _mm_srli_epi16(y, 1);
    y = _mm_and_si128(y, m55);
    y = _mm_add_epi8(y, x);
    x = y;
    y = _mm_and_si128(y, m33);
    x = _mm_srli_epi16(x, 2);
    x = _mm_and_si128(x, m33);
    x = _mm_add_epi8(x, y);
    __m128i z = x;
    z = _mm_srli_epi16(z, 4);
    z = _mm_add_epi8(z, x);
    z = _mm_and_si128(z, m0f);
    __m128i zero = _mm_setzero_si128();
    z = _mm_sad_epu8(z, zero);
    x = _mm_shuffle_epi32(z, 0x4e);
    x = _mm_add_epi32(x, z);
    return _mm_cvtsi128_si32(x);
}

// @f4 0x141885380  Havok/common/base/math/functions/hkmathfuncs.h:1021
bool hkMath_intInRange(int value, int low, int high)
{
    return (low <= value) & (value < high);
}

// @f4 0x1418853a0  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:49
extern uint8_t hkQsTransformf_identityStorage_2[];
extern void hkaSkeletonUtils_transformLocalPoseToWorldPose(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkaSkeletonUtils_transformLocalPoseToModelPose(uint64_t numTransforms,uint64_t parentIndices,uint64_t poseLocal,uint64_t poseModelOut)
{
  hkaSkeletonUtils_transformLocalPoseToWorldPose((uint64_t)(numTransforms), (uint64_t)(parentIndices), (uint64_t)(hkQsTransformf_identityStorage_2), (uint64_t)(poseLocal), (uint64_t)(poseModelOut));
  return;
}

// @f4 0x1418853d0  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:33
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2



// src: PC_PDB_2019 0x1418853d0
void hkaSkeletonUtils::transformLocalBoneToModelBone(int boneIndex, const short *parentIndices,
        const hkQsTransformf *poseLocal, hkQsTransformf &boneModelOut) {
    boneModelOut = poseLocal[boneIndex];
    int parent = parentIndices[boneIndex];
    while (parent >= 0) {
        boneModelOut.setMul(poseLocal[parent], boneModelOut);
        parent = parentIndices[parent];
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885550  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:67
extern uint8_t hkQsTransformf_identityStorage_2[];
extern void hkaSkeletonUtils_transformWorldPoseToLocalPose(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkaSkeletonUtils_transformModelPoseToLocalPose(uint64_t numTransforms,uint64_t parentIndices,uint64_t poseModel,uint64_t poseLocalOut)
{
  hkaSkeletonUtils_transformWorldPoseToLocalPose((uint64_t)(numTransforms), (uint64_t)(parentIndices), (uint64_t)(hkQsTransformf_identityStorage_2), (uint64_t)(poseModel), (uint64_t)(poseLocalOut));
  return;
}

// @f4 0x141885580  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:72
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2



// src: PC_PDB_2019 0x141885580
void hkaSkeletonUtils::transformModelPoseToWorldPose(int numTransforms, const hkQsTransformf &worldFromModel,
        const hkQsTransformf *__restrict poseModel, hkQsTransformf *__restrict poseWorldOut) {
    for (int i = 0; i < numTransforms; ++i)
        poseWorldOut[i].setMul(worldFromModel, poseModel[i]);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885710  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:81
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2



// src: PC_PDB_2019 0x141885710
void hkaSkeletonUtils::transformWorldPoseToModelPose(int numTransforms, const hkQsTransformf &worldFromModel,
        const hkQsTransformf *__restrict poseWorld, hkQsTransformf *__restrict poseModelOut) {
    for (int i = 0; i < numTransforms; ++i)
        poseModelOut[i].setMulInverseMul(worldFromModel, poseWorld[i]);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885920  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:21
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2



// src: PC_PDB_2019 0x141885920
void hkaSkeletonUtils::transformLocalPoseToWorldPose(int numTransforms, const short *parentIndices,
        const hkQsTransformf &worldFromModel, const hkQsTransformf *__restrict poseLocal,
        hkQsTransformf *__restrict poseWorldOut) {
    for (int i = 0; i < numTransforms; ++i) {
        const int parent = parentIndices[i];
        const hkQsTransformf &worldFromParent = parent != -1 ? poseWorldOut[parent] : worldFromModel;
        poseWorldOut[i].setMul(worldFromParent, poseLocal[i]);
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885aa0  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:55
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2



// src: PC_PDB_2019 0x141885aa0
void hkaSkeletonUtils::transformWorldPoseToLocalPose(int numTransforms, const short *parentIndices,
        const hkQsTransformf &worldFromModel, const hkQsTransformf *__restrict poseWorld,
        hkQsTransformf *__restrict poseLocalOut) {
    for (int i = 0; i < numTransforms; ++i) {
        const int parent = parentIndices[i];
        const hkQsTransformf &worldFromParent = parent != -1 ? poseWorld[parent] : worldFromModel;
        poseLocalOut[i].setMulInverseMul(worldFromParent, poseWorld[i]);
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885e10  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:464
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2



// src: PC_PDB_2019 0x141885e10
void hkaSkeletonUtils::blendPoses(unsigned int numBones, const hkQsTransformf *__restrict poseA, const hkQsTransformf *poseB,
                                  float weight, hkQsTransformf *poseOut) {
    const hkSimdFloat32 w = hkSimdFloat32::fromFloat(weight);
    for (unsigned int i = 0; i < numBones; ++i) {
        poseOut[i].m_translation.setInterpolate(poseA[i].m_translation, poseB[i].m_translation, w);
        hkVector4f rotB;
        rotB.setFlipSign(poseB[i].m_rotation.m_vec, poseA[i].m_rotation.m_vec.dot<4>(poseB[i].m_rotation.m_vec));
        hkQuaternionf rot;
        rot.m_vec.setInterpolate(poseA[i].m_rotation.m_vec, rotB, w);
        poseOut[i].m_scale.setInterpolate(poseA[i].m_scale, poseB[i].m_scale, w);
        const hkSimdFloat32 quatNorm = rot.m_vec.lengthSquared<4>();
        hkQuaternionf normRotation = rot;
        normRotation.normalize();
        poseOut[i].m_rotation.m_vec.setSelect(quatNorm.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()), hkVector4f::getConstant<HK_QUADREAL_0001>(), normRotation.m_vec);
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141885f30  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:475
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2



// src: PC_PDB_2019 0x141885f30
void hkaSkeletonUtils::blendPosesNoAlias(unsigned int numBones, const hkQsTransformf *__restrict poseA,
                                         const hkQsTransformf *__restrict poseB, const float *__restrict weights,
                                         hkQsTransformf *__restrict poseOut) {
    for (unsigned int i = 0; i < numBones; ++i) {
        hkSimdFloat32 w;
        w.load<1>(&weights[i]);
        poseOut[i].m_translation.setInterpolate(poseA[i].m_translation, poseB[i].m_translation, w);
        hkVector4f rotB;
        rotB.setFlipSign(poseB[i].m_rotation.m_vec, poseA[i].m_rotation.m_vec.dot<4>(poseB[i].m_rotation.m_vec));
        hkQuaternionf rot;
        rot.m_vec.setInterpolate(poseA[i].m_rotation.m_vec, rotB, w);
        poseOut[i].m_scale.setInterpolate(poseA[i].m_scale, poseB[i].m_scale, w);
        const hkSimdFloat32 quatNorm = rot.m_vec.lengthSquared<4>();
        hkQuaternionf normRotation = rot;
        normRotation.normalize();
        poseOut[i].m_rotation.m_vec.setSelect(quatNorm.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()), hkVector4f::getConstant<HK_QUADREAL_0001>(), normRotation.m_vec);
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141886090  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:491
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2



// src: PC_PDB_2019 0x141886090
void hkaSkeletonUtils::blendPosesNoAlias(unsigned int numBones, const hkQsTransformf *__restrict poseA,
                                         const hkQsTransformf *__restrict poseB, float weight,
                                         hkQsTransformf *__restrict poseOut) {
    const hkSimdFloat32 w = hkSimdFloat32::fromFloat(weight);
    for (unsigned int i = 0; i < numBones; ++i) {
        poseOut[i].m_translation.setInterpolate(poseA[i].m_translation, poseB[i].m_translation, w);
        hkVector4f rotB;
        rotB.setFlipSign(poseB[i].m_rotation.m_vec, poseA[i].m_rotation.m_vec.dot<4>(poseB[i].m_rotation.m_vec));
        hkQuaternionf rot;
        rot.m_vec.setInterpolate(poseA[i].m_rotation.m_vec, rotB, w);
        poseOut[i].m_scale.setInterpolate(poseA[i].m_scale, poseB[i].m_scale, w);
        const hkSimdFloat32 quatNorm = rot.m_vec.lengthSquared<4>();
        hkQuaternionf normRotation = rot;
        normRotation.normalize();
        poseOut[i].m_rotation.m_vec.setSelect(quatNorm.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()), hkVector4f::getConstant<HK_QUADREAL_0001>(), normRotation.m_vec);
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1418861f0  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:505
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2



// src: PC_PDB_2019 0x1418861f0
void hkaSkeletonUtils::blendPartialPoses(unsigned int numBones, short *bones, const hkQsTransformf *__restrict poseA,
                                         const hkQsTransformf *__restrict poseB, float weight,
                                         hkQsTransformf *__restrict poseOut) {
    const hkSimdFloat32 w = hkSimdFloat32::fromFloat(weight);
    for (unsigned int i = 0; i < numBones; ++i) {
        const hkInt16 b = bones[i];
        poseOut[b].m_translation.setInterpolate(poseA[b].m_translation, poseB[b].m_translation, w);
        hkVector4f const bRot = poseB[b].m_rotation.m_vec;
        hkVector4f rotB;
        rotB.setFlipSign(bRot, poseA[b].m_rotation.m_vec.dot<4>(bRot));
        hkQuaternionf rot;
        rot.m_vec.setInterpolate(poseA[b].m_rotation.m_vec, rotB, w);
        poseOut[b].m_scale.setInterpolate(poseA[b].m_scale, poseB[b].m_scale, w);
        const hkSimdFloat32 quatNorm = rot.m_vec.lengthSquared<4>();
        hkQuaternionf normRotation = rot;
        normRotation.normalize();
        poseOut[b].m_rotation.m_vec.setSelect(quatNorm.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()), hkVector4f::getConstant<HK_QUADREAL_0001>(), normRotation.m_vec);
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1418863a0  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:122
namespace ns_hkaSkeletonUtils_enforceSkeletonConstraintsModelSpace {
// src: PC_PDB_2019 0x1418863a0
extern const hkQuadFloat32 g_vectorfConstants_18_m128_f32_0;

struct hkaBone {
    hkStringPtr m_name;
    hkBool m_lockTranslation;
    char m_pad[7];
};

class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;
    hkArray<hkaBone, hkContainerHeapAllocator> m_bones;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;
    hkArray<void*, hkContainerHeapAllocator> m_localFrames;
    hkArray<void*, hkContainerHeapAllocator> m_partitions;
};

__forceinline void rotDir(hkVector4f& dst, hkQuaternionfParameter quat, hkVector4fParameter direction)
{
    hkSimdFloat32 qreal = quat.m_vec.getComponent<3>();
    hkSimdFloat32 q2minus1 = qreal * qreal - hkSimdFloat32::convert(g_vectorfConstants_18_m128_f32_0);
    hkVector4f ret;
    ret.setMul(direction, q2minus1);
    hkSimdFloat32 imagDotDir = quat.getImag().dot<3>(direction);
    ret.addMul(quat.getImag(), imagDotDir);
    hkVector4f imagCrossDir;
    imagCrossDir.setCross(quat.getImag(), direction);
    ret.addMul(imagCrossDir, qreal);
    dst.setAdd(ret, ret);
}

namespace hkaSkeletonUtils {
void enforceSkeletonConstraintsModelSpace(hkaSkeleton const& skeleton, hkQsTransformf* poseModelInOut)
{
    int count = skeleton.m_bones.getSize();
    for (int i = 0; i < count; ++i) {
        short parent = skeleton.m_parentIndices[i];
        if (skeleton.m_bones[i].m_lockTranslation) {
            const hkVector4f& refTrans = skeleton.m_referencePose[i].m_translation;
            if (parent != -1) {
                hkQsTransformf& boneTransform = poseModelInOut[i];
                const hkQsTransformf& parentTransform = poseModelInOut[parent];
                rotDir(boneTransform.m_translation, parentTransform.m_rotation, refTrans);
                boneTransform.m_translation.setAdd(boneTransform.m_translation, parentTransform.m_translation);
            } else {
                poseModelInOut[i].m_translation = refTrans;
            }
        }
    }
}
}
}   // namespace ns_hkaSkeletonUtils_enforceSkeletonConstraintsModelSpace

// @f4 0x141886510  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:149
extern "C" {
extern const hkSimdFloat32 g_vectorfConstants_18_m128_f32_0;
}

struct hkaBone {
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};


// src: PC_PDB_2019 0x141886510
void hkaSkeletonUtils::enforcePoseConstraintsModelSpace(
    const hkaSkeleton& skeleton,
    const hkQsTransformf* constraintsLocal,
    hkQsTransformf* poseModelInOut)
{
    int numBones = skeleton.m_bones.getSize();
    for (int i = 0; i < numBones; ++i) {
        hkInt16 parent = skeleton.m_parentIndices[i];
        if (skeleton.m_bones[i].m_lockTranslation) {
            if (parent != -1) {
                const hkQsTransformf& parentTransform = poseModelInOut[parent];
                const hkQuaternionf& quat = parentTransform.m_rotation;
                const hkVector4f& direction = constraintsLocal[i].m_translation;

                hkSimdFloat32 qreal = quat.m_vec.getComponent<3>();
                hkSimdFloat32 q2minus1 = qreal * qreal - g_vectorfConstants_18_m128_f32_0;

                hkVector4f ret;
                ret.setMul(direction, q2minus1);

                hkSimdFloat32 imagDotDir = quat.getImag().dot<3>(direction);
                ret.addMul(quat.getImag(), imagDotDir);

                hkVector4f imagCrossDir;
                imagCrossDir.setCross(quat.getImag(), direction);
                ret.addMul(imagCrossDir, qreal);

                hkVector4f rotated;
                rotated.setAdd(ret, ret);
                poseModelInOut[i].m_translation.setAdd(parentTransform.m_translation, rotated);
            } else {
                poseModelInOut[i].m_translation = constraintsLocal[i].m_translation;
            }
        }
    }
}

// @f4 0x141886610  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:294
namespace ns_hkaSkeletonUtils_findBoneWithName {
struct Table {
    uint8_t unk00[0x28];
    uint64_t* entries;
    int32_t count;
};

int32_t hkString_strCasecmp(void* context, uint64_t key);

int32_t hkaSkeletonUtils_findBoneWithName(Table* skeleton, void* name, int (*compare)(void*, uint64_t))
{
    int32_t count = skeleton->count;
    int (*handler)(void*, uint64_t) = compare;
    if (handler == 0)
        handler = hkString_strCasecmp;

    uint16_t index = 0;
    if (count > 0)
    {
        do
        {
            uint64_t key = skeleton->entries[(int16_t)index * 2] & 0xfffffffffffffffe;
            if (handler(name, key) == 0)
                return index;
            ++index;
        } while ((int32_t)(int16_t)index < count);
    }
    return -1;
}
}   // namespace ns_hkaSkeletonUtils_findBoneWithName

// @f4 0x141886f40  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:352
namespace ns_hkaSkeletonUtils_getAncestors {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elemSize);
};


template <typename T, typename A>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    void pushBack(const T& t)
    {
        if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, (int)sizeof(T));
        m_data[m_size] = t;
        ++m_size;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkaSkeleton : public hkReferencedObject
{
public:
    void* m_name;
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;
};

class hkaSkeletonUtils
{
public:
    static void getAncestors(const hkaSkeleton& skeleton, short startBone, hkArray<short, hkContainerHeapAllocator>& bonesOut);
};

// src: PC_PDB_2019 0x141886f40
void hkaSkeletonUtils::getAncestors(const hkaSkeleton& skeleton, short startBone, hkArray<short, hkContainerHeapAllocator>& bonesOut)
{
    short parent = skeleton.m_parentIndices.m_data[startBone];
    while (parent != -1)
    {
        bonesOut.pushBack(parent);
        parent = skeleton.m_parentIndices.m_data[parent];
    }
}
}   // namespace ns_hkaSkeletonUtils_getAncestors

// @f4 0x141886fd0  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:364
namespace ns_hkaSkeletonUtils_markDescendants {
// hkaSkeleton layout from the PC development build's symbols (m_name at 16,
// m_parentIndices at 24, m_bones at 40; hkArray's size at offset 8).
struct hkaBone
{
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaSkeletonUtils
{
public:
    static void markDescendants(const hkaSkeleton* skeleton, int startBone, bool* out, bool includeStart);
};

// src: PC_PDB_2019 0x141886fd0
void hkaSkeletonUtils::markDescendants(const hkaSkeleton* skeleton, int startBone, bool* out, bool includeStart)
{
    for (int i = 0; i < startBone; ++i)
        out[i] = false;

    out[startBone] = true;

    for (int i = startBone + 1; i < skeleton->m_bones.getSize(); ++i)
    {
        const hkInt16& parent = skeleton->m_parentIndices[i];
        out[i] = parent >= 0 && out[parent];
    }

    out[startBone] = includeStart;
}
}   // namespace ns_hkaSkeletonUtils_markDescendants

// @f4 0x1418872c0  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:534
namespace ns_hkaSkeletonUtils_getModelSpaceScale {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern __m128 g_vectorfConstants_3_m128_f32_0;

struct hkaSkeleton
{
    uint8_t unknown000[0x18];
    int16_t* parentIndices;
};

struct hkQsTransformf
{
    uint8_t unknown000[0x20];
    __m128 scale;
};

struct hkVector4f
{
    __m128 value;
};

void hkaSkeletonUtils_getModelSpaceScale(hkaSkeleton const& skeleton, hkQsTransformf const* poseLocal, int boneId, hkVector4f& scaleOut)
{
    __m128 scale = g_vectorfConstants_3_m128_f32_0;
    if (boneId != -1)
    {
        int16_t const* parents = skeleton.parentIndices;
        int current = boneId;
        do
        {
            int parent = parents[current];
            scale = _mm_mul_ps(scale, poseLocal[current].scale);
            current = parent;
        } while (current != -1);
    }
    scaleOut.value = scale;
}
}   // namespace ns_hkaSkeletonUtils_getModelSpaceScale

// @f4 0x141887300  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:546
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2



// src: PC_PDB_2019 0x141887300
void hkaSkeletonUtils::normalizeRotations(hkQsTransformf* transformsInOut, int numTransforms)
{
    const hkUint32 numBlocks = numTransforms / 4;
    const hkUint32 rest = numTransforms % 4;
    for (hkUint32 i = 0; i < numBlocks; i++) {
        hkVector4f dots;
        hkVector4UtilImpl<hkFloat32>::dot4_4vs4(transformsInOut[0].m_rotation.m_vec, transformsInOut[0].m_rotation.m_vec, transformsInOut[1].m_rotation.m_vec, transformsInOut[1].m_rotation.m_vec,
                                                transformsInOut[2].m_rotation.m_vec, transformsInOut[2].m_rotation.m_vec, transformsInOut[3].m_rotation.m_vec, transformsInOut[3].m_rotation.m_vec, dots);
        hkVector4f invLength;
        invLength.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>(dots);
        transformsInOut[0].m_rotation.m_vec.mul(invLength.getComponent<0>());
        transformsInOut[1].m_rotation.m_vec.mul(invLength.getComponent<1>());
        transformsInOut[2].m_rotation.m_vec.mul(invLength.getComponent<2>());
        transformsInOut[3].m_rotation.m_vec.mul(invLength.getComponent<3>());
        transformsInOut += 4;
    }
    for (hkUint32 i = 0; i < rest; i++)
        transformsInOut[i].m_rotation.normalize();
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1418878e0  Havok/animation/animation/rig/hkaSkeletonUtils.cpp:646
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaSkeletonUtils_hasValidPartitions {
// src: rebuilt from the listing and PDB layouts; bit-field ops ported from Havok 2014.1 Common/Base/Container/BitField/hkBitField.inl (assignAll:75, assignRange:95, orWith:274, andWith:294, bitCount:378, anyIsSet:520; all HK_FORCE_INLINE) and the hkBitField.h:58 hkBitFieldStorage(int startBit,int numBits) ctor (HK_FORCE_INLINE), added to the PDB layout class as in the SDK
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkaSkeletonUtils::hasValidPartitions (0x1418878e0, 1080 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?hasValidPartitions@hkaSkeletonUtils@@SA?AVhkBool@@AEBVhkaSkeleton@@@Z
// signature:  public: static class hkBool __cdecl hkaSkeletonUtils::hasValidPartitions(class hkaSkeleton const &)
// params:     hkaSkeleton const & skeleton
// locals:     buffer, partitionsCoverage, currentPartitionCoverage  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1418885b0 hkBitFieldStorage<hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> >::operator=
// vcalls:     through vtable slots +0x20 (slot 4)
//   vtable:   hkaSkeleton: virtuals declared in vftable order (1 entries)
// lines:      28 statement groups from the dev PDB line table (1.10.155 rva 0x18878d0, relocations only)
//   +0x00..+0x11 hkaskeletonutils.cpp:646  5 ins
//   +0x12..+0x20 hkaskeletonutils.cpp:647  4 ins
//   +0x21..+0x26 hkaskeletonutils.cpp:649  2 ins
//   +0x27..+0x43 hkaskeletonutils.cpp:673  6 ins
//   +0x44..+0x66 hkaskeletonutils.cpp:653  6 ins
//   +0x67..+0x6a hkaskeletonutils.cpp:654  1 ins
//   +0x6b..+0x6e hkaskeletonutils.cpp:655  1 ins
//   +0x6f..+0x77 hkaskeletonutils.cpp:653  2 ins
//   +0x78..+0x7a hkaskeletonutils.cpp:655  1 ins
//   +0x7b..+0x85 hkaskeletonutils.cpp:656  2 ins
//   +0x86..+0x88 hkaskeletonutils.cpp:653  1 ins
//   +0x89..+0x8b hkaskeletonutils.cpp:654  1 ins
//   +0x8c..+0x8e hkaskeletonutils.cpp:655  1 ins
//   +0x8f..+0xa6 hkaskeletonutils.cpp:653  6 ins
//   +0xa7..+0xc2 hkaskeletonutils.cpp:654  7 ins
//   +0xc3..+0xdd hkaskeletonutils.cpp:655  7 ins
//   +0xde..+0xff hkaskeletonutils.cpp:656  6 ins
//   +0x100..+0x103 hkaskeletonutils.cpp:658  1 ins
//   +0x104..+0x1ad hkaskeletonutils.cpp:659  55 ins  calls ??4?$hkBitFieldStorage@V?$hkInplaceArray@I$07UhkContainerHea
//   +0x1ae..+0x1eb hkaskeletonutils.cpp:662  15 ins
//   +0x1ec..+0x220 hkaskeletonutils.cpp:663  18 ins
//   +0x221..+0x24a hkaskeletonutils.cpp:668  13 ins
//   +0x24b..+0x261 hkaskeletonutils.cpp:669  8 ins
//   +0x262..+0x274 hkaskeletonutils.cpp:656  4 ins
//   +0x275..+0x288 hkaskeletonutils.cpp:665  5 ins
//   +0x289..+0x405 hkaskeletonutils.cpp:672  86 ins  calls qword ptr [rax + 0x20], qword ptr [rax + 0x20], qword ptr [rax + 0x20]
//   +0x406..+0x412 hkaskeletonutils.cpp:673  5 ins
//   +0x413..+0x437 hkaskeletonutils.cpp:665  7 ins
//   statement order: 646 647 649 673 653 654 655 653 655 656 653 654 655 653 654 655 656 658 659 662 663 668 669 656 665 672 673 665
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkaSkeletonUtils.obj  (module hkaSkeletonUtils.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Animation/Animation/Rig/hkaSkeletonUtils.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuAnimation/Animation/hkaAnimation.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS HK_ANIMATION_BUILD _UNICODE UNICODE
// class hdr:  Havok/animation/animation/rig/hkaskeletonutils.h:23
// types:      6 defined here, 1 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0> struct hkBitFieldStorage;
class hkLocalFrame;
class hkaBone;
class hkaSkeleton;
class hkaSkeletonUtils;
// Havok/animation/animation/rig/hkaskeletonutils.h:23  (size 0x1)
class hkaSkeletonUtils
{
public:
    static hkBool hasValidPartitions(hkaSkeleton const & skeleton) throw();   // the target
};
// havok/source/animation/animation/rig/hkaskeleton.h:29  (size 0x88)
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    // havok/source/animation/animation/rig/hkaskeleton.h:41  (size 0x10)
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;   // 0x0
        short m_boneIndex;   // 0x8
    };
    // havok/source/animation/animation/rig/hkaskeleton.h:57  (size 0x10)
    struct Partition
    {
        hkStringPtr m_name;   // 0x0
        short m_startBoneIndex;   // 0x8
        short m_numBones;   // 0xa
    };
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkaSkeleton();   // slot 0 (+0x0)
    hkStringPtr m_name;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_parentIndices;   // 0x18
    hkArray<hkaBone,hkContainerHeapAllocator> m_bones;   // 0x28
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;   // 0x58
    hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;   // 0x68
    hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;   // 0x78
};
// havok/source/animation/animation/rig/hkabone.h:17  (size 0x10)
class hkaBone
{
public:
    hkStringPtr m_name;   // 0x0
    hkBool m_lockTranslation;   // 0x8
};
// Havok/common/base/container/bitfield/hkbitfield.h:43  (size 0x38)
template<> struct hkBitFieldStorage<hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> >
{
    hkBitFieldStorage<hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> > & operator=(hkBitFieldStorage<hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> > const & __that) throw();   // callee 0x1418885b0
    __forceinline hkBitFieldStorage(int startBit, int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits) { m_words.setSize((numBits + 31) >> 5); }
    hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> m_words;   // 0x0
    int m_numBits;   // 0x30
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkaSkeletonUtils hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkaSkeleton hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 136 ? 1 : -1];
typedef char hkl_off1_m_name[offsetof(hkl_t1, m_name) == 16 ? 1 : -1];
typedef char hkl_off1_m_parentIndices[offsetof(hkl_t1, m_parentIndices) == 24 ? 1 : -1];
typedef char hkl_off1_m_bones[offsetof(hkl_t1, m_bones) == 40 ? 1 : -1];
typedef char hkl_off1_m_referencePose[offsetof(hkl_t1, m_referencePose) == 56 ? 1 : -1];
typedef char hkl_off1_m_referenceFloats[offsetof(hkl_t1, m_referenceFloats) == 72 ? 1 : -1];
typedef char hkl_off1_m_floatSlots[offsetof(hkl_t1, m_floatSlots) == 88 ? 1 : -1];
typedef char hkl_off1_m_localFrames[offsetof(hkl_t1, m_localFrames) == 104 ? 1 : -1];
typedef char hkl_off1_m_partitions[offsetof(hkl_t1, m_partitions) == 120 ? 1 : -1];
typedef hkaBone hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 16 ? 1 : -1];
typedef char hkl_off2_m_name[offsetof(hkl_t2, m_name) == 0 ? 1 : -1];
typedef char hkl_off2_m_lockTranslation[offsetof(hkl_t2, m_lockTranslation) == 8 ? 1 : -1];
typedef hkaSkeleton::LocalFrameOnBone hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 16 ? 1 : -1];
typedef char hkl_off3_m_localFrame[offsetof(hkl_t3, m_localFrame) == 0 ? 1 : -1];
typedef char hkl_off3_m_boneIndex[offsetof(hkl_t3, m_boneIndex) == 8 ? 1 : -1];
typedef hkaSkeleton::Partition hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 16 ? 1 : -1];
typedef char hkl_off4_m_name[offsetof(hkl_t4, m_name) == 0 ? 1 : -1];
typedef char hkl_off4_m_startBoneIndex[offsetof(hkl_t4, m_startBoneIndex) == 8 ? 1 : -1];
typedef char hkl_off4_m_numBones[offsetof(hkl_t4, m_numBones) == 10 ? 1 : -1];
typedef hkBitFieldStorage<hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> > hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 56 ? 1 : -1];
typedef char hkl_off5_m_words[offsetof(hkl_t5, m_words) == 0 ? 1 : -1];
typedef char hkl_off5_m_numBits[offsetof(hkl_t5, m_numBits) == 48 ? 1 : -1];

// src: rebuilt from the listing and PDB layouts; bit-field operations ported from havokstuff 2014 SDK Common/Base/Container/BitField/hkBitField.inl
// (assignRange :111 HK_FORCE_INLINE, assignAll :97, anyIsSet :~560, andWith/orWith via inplaceBitwiseOp :~190, bitCount :~385; all HK_FORCE_INLINE)
typedef hkBitFieldStorage<hkInplaceArray<unsigned int,8,hkContainerHeapAllocator> > BF;

static __forceinline void bf_zero(BF& b)
{
    hkString::memSet4(b.m_words.begin(), 0, b.m_words.getSize());
}

static __forceinline void bf_assignAll(BF& b, int bitVal)
{
    hkString::memSet4(b.m_words.begin(), -bitVal, b.m_words.getSize());
}

static __forceinline void bf_assignRange(BF& b, int startBit, int numBits, int bitVal)
{
    const int endBit = startBit + numBits;
    const int sWord = (startBit >> 5);
    const int eWord = (endBit >> 5);
    const int sMask = (-1 << (startBit & 31));
    const int eMask = ~(-1 << (endBit & 31));
    const hkUint32 c = (hkUint32)-bitVal;

    hkUint32* __restrict words = b.m_words.begin();
    if ( sWord != eWord )
    {
        words[sWord] = (words[sWord] & (~sMask)) | (c & sMask);
        if ( eMask )
        {
            words[eWord] = (words[eWord] & (~eMask)) | (c & eMask);
        }
        hkString::memSet4(&words[sWord + 1], -bitVal, eWord - sWord - 1);
    }
    else
    {
        const int mask = sMask & eMask;
        if ( mask )
        {
            words[sWord] = (words[sWord] & (~mask)) | (c & mask);
        }
    }
}

static __forceinline void bf_andWith(BF& ret, const BF& a)
{
    hkUint32* __restrict wThis = &ret.m_words.begin()[0];
    const hkUint32* __restrict wOther = a.m_words.begin();
    int len = a.m_words.getSize();
    while ( len-- )
    {
        wThis[len] = wThis[len] & wOther[len];
    }
}

static __forceinline void bf_orWith(BF& ret, const BF& a)
{
    hkUint32* __restrict wThis = &ret.m_words.begin()[0];
    const hkUint32* __restrict wOther = a.m_words.begin();
    int len = a.m_words.getSize();
    while ( len-- )
    {
        wThis[len] = wThis[len] | wOther[len];
    }
}

static __forceinline bool bf_anyIsSet(const BF& b)
{
    const int bitEnd = b.m_numBits - 1;
    hkUint32 endMask = (~(-1 << (bitEnd & 31)) << 1) | 1;
    for (int k = b.m_words.getSize() - 1; k >= 0; k--, endMask = (hkUint32)-1)
    {
        if ( b.m_words[k] & endMask )
        {
            return true;
        }
    }
    return false;
}

static __forceinline int bf_bitCount(const BF& b)
{
    int count = 0;
    const hkUint32* __restrict words = b.m_words.begin();
    const int numWords = b.m_words.getSize();
    const int bitEnd = b.m_numBits - 1;
    hkUint32 endMask = (~(-1 << (bitEnd & 31)) << 1) | 1;

    for (int ei = numWords - 1; ei >= 0; ei--, endMask = (hkUint32)-1)
    {
        count += hkMath::countBitsSet(words[ei] & endMask);
    }
    return count;
}

hkBool hkaSkeletonUtils::hasValidPartitions(const hkaSkeleton& skeleton) throw()
{
    if ( skeleton.m_partitions.getSize() == 0 )
    {
        return true;
    }

    BF partitionsCoverage(0, 256);
    bf_zero(partitionsCoverage);
    BF currentPartitionCoverage(0, 256);
    bf_zero(currentPartitionCoverage);
    BF buffer(0, 256);
    bf_zero(buffer);

    hkBool result;
    for (int i = 0; i < skeleton.m_partitions.getSize(); i++)
    {
        const hkaSkeleton::Partition& p = skeleton.m_partitions[i];
        bf_assignRange(currentPartitionCoverage, p.m_startBoneIndex, p.m_numBones, 1);
        buffer = partitionsCoverage;
        bf_andWith(buffer, currentPartitionCoverage);
        if ( bf_anyIsSet(buffer) )
        {
            return false;
        }
        bf_orWith(partitionsCoverage, currentPartitionCoverage);
        bf_assignAll(currentPartitionCoverage, 0);
    }

    result = ( bf_bitCount(partitionsCoverage) == skeleton.m_bones.getSize() );
    return result;
}
}   // namespace ns_hkaSkeletonUtils_hasValidPartitions
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141887d40  Havok/common/base/container/bitfield/hkBitField.inl:209
namespace ns_hkBitFieldImpl_inplaceBitwiseOp_hkBitFieldInplaceStorage {
struct BitFieldWords {
    unsigned int* m_words;  // 00 (the word array)
    int m_numWords;         // 08
};

// src: PC_PDB_2019 0x141887d40 (hkBitFieldImpl::inplaceBitwiseOp<...>)
// ret = op(ret, a) word by word, from the last word down.
void hkBitFieldImpl_inplaceBitwiseOp_hkBitFieldInplaceStorage(BitFieldWords* ret, const BitFieldWords* a, unsigned int (*op)(unsigned int, unsigned int))
{
    int i = a->m_numWords;
    unsigned int* retWords = ret->m_words;
    const unsigned int* aWords = a->m_words;
    while (i--) {
        retWords[i] = op(retWords[i], aWords[i]);
    }
}
}   // namespace ns_hkBitFieldImpl_inplaceBitwiseOp_hkBitFieldInplaceStorage

// @f4 0x141887e30  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkBool {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_hkBool(int n)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(n);
}
}   // namespace ns_hkAllocateStack_hkBool

// @f4 0x141887e80  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkBool {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;


struct hkLifoAllocator {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(hkLifoAllocator* allocator, void* p, int numBytes);

// src: PC_PDB_2019 0x141887e80
void hkDeallocateStack_hkBool(hkBool* ptr, int n)
{
    int numBytes = (n + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && ptr + alignedBytes == lifo->m_cur && lifo->m_firstNonLifoEnd != ptr) {
        lifo->m_cur = ptr;
    } else {
        hkLifoAllocator_slowBlockFree(lifo, ptr, alignedBytes);
    }
}
}   // namespace ns_hkDeallocateStack_hkBool

// @f4 0x141888040  Havok/common/base/container/bitfield/hkBitField.h:211
namespace ns_hkBitFieldInplaceStorage_8_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    unsigned char m10; // +0x10
    uint8_t pad11[0x1f];
    int m30; // +0x30
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, Object*, int, int);

Object* hkBitFieldInplaceStorage_8_ctor(Object* apArg1, void* startBit, int apArg3)
{
    int tmp;
    apArg1->mc = 0x80000008;
    apArg1->m0 = &apArg1->m10;
    apArg1->m8 = (apArg3 + 0x1f) >> 5;
    (&apArg1->m30)[0] = apArg3;
    if (((int)(apArg1->mc & 0x3fffffff)) < ((apArg3 + 0x1f) >> 5))
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, apArg1, (((apArg3 + 0x1f) >> 5) < ((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : (apArg3 + 0x1f) >> 5), 4);
    }
    apArg1->m8 = (apArg3 + 0x1f) >> 5;
    return apArg1;
}
}   // namespace ns_hkBitFieldInplaceStorage_8_ctor

// @f4 0x1418880c0  Havok/common/base/container/bitfield/hkBitField.h:61
namespace ns_hkBitFieldStorage_ctor {
class hkMemoryAllocator;
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int n, int elemSize); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkInplaceUintArray8
{
    uint32_t* m_data;
    int m_size;
    uint32_t m_capacityAndFlags;
    uint32_t m_storage[8];

    hkInplaceUintArray8() : m_data(m_storage), m_size(0), m_capacityAndFlags(0x80000008) {}

    void reserve(int n)
    {
        int capacity = m_capacityAndFlags & 0x3fffffff;
        if (capacity < n)
        {
            int grown = capacity * 2;
            if (n < grown)
                n = grown;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n, 4);
        }
    }
    void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }
};

struct hkBitFieldStorage
{
    hkInplaceUintArray8 m_words;
    int m_numBits;

    hkBitFieldStorage(int startBit, int numBits);
};

// src: PC_PDB_2019 0x1418880c0
hkBitFieldStorage::hkBitFieldStorage(int startBit, int numBits)
{
    int numWords = (numBits + 31) >> 5;
    m_words.m_size = numWords;
    m_numBits = numBits;
    m_words.reserve(numWords);
    m_words.m_size = numWords;
}
}   // namespace ns_hkBitFieldStorage_ctor

// @f4 0x141888160  Havok/common/base/container/bitfield/hkBitField.h:552
namespace ns_hkInplaceBitField_256_ctor {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    unsigned char m10; // +0x10
    uint8_t pad11[0x1f];
    int m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserve(void*, void*, Object*, int, int);

Object* hkInplaceBitField_256_ctor(Object* apArg1)
{
    __int64 tmp;
    apArg1->m8 = 8;
    apArg1->mc = 0x80000008;
    (&apArg1->m0)[0] = (Object2*)&apArg1->m10;
    apArg1->m30 = 0x100;
    if (((int)((&apArg1->mc)[0] & 0x3fffffff)) < 8)
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, apArg1, (((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) > 8 ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : 8), 4);
    }
    apArg1->m8 = 8;
    Object2* value2 = (&apArg1->m0)[0];
    (&apArg1->m0->m0)[0] = 0;
    value2->m8 = 0;
    value2->m10 = 0;
    value2->m18 = 0;
    return apArg1;
}
}   // namespace ns_hkInplaceBitField_256_ctor

// @f4 0x1418881f0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkBool_ctor {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkLocalArray {
    uint8_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint8_t* m_localMemory;
    int32_t m_initialCapacity;

    hkLocalArray(int32_t capacity);
};

// Constructs a Havok LIFO-backed local array with the requested initial capacity.
// src: PC_PDB_2019 0x1418881f0
hkLocalArray::hkLocalArray(int32_t capacity)
    : m_data(nullptr)
    , m_size(0)
    , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
    , m_initialCapacity(capacity)
{
    uint8_t* mem = nullptr;
    if (capacity != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint8_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = cur;
        } else {
            mem = static_cast<uint8_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkLocalArray_hkBool_ctor

// @f4 0x141888270  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkBool_hkContainerHeapAllocator_dtor {
// addr: 0x141888270
// src: reasoned buffer release with allocator free

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkArray_hkBool_hkContainerHeapAllocator_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkBool_hkContainerHeapAllocator_dtor

// @f4 0x1418882e0  Havok/common/base/container/bitfield/hkBitField.inl:69
namespace ns_hkBitFieldBase_hkBitFieldInplaceStorage_8_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkBitFieldBase_hkBitFieldInplaceStorage_8_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkBitFieldBase_hkBitFieldInplaceStorage_8_dtor

// @f4 0x141888340
namespace ns_hkBitFieldInplaceStorage_8_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141888340)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkBitFieldInplaceStorage_8_dtor

// @f4 0x1418883a0
namespace ns_hkBitFieldStorage_dtor {

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, int N, typename Allocator>
class hkInplaceArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T m_inlineStorage[N];
};

template <typename Storage>
class hkBitFieldStorage
{
public:
    Storage m_words;
    int m_numBits;

    ~hkBitFieldStorage();
};

// src: PC_PDB_2019 0x1418883a0
template <>
hkBitFieldStorage<hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator> >::~hkBitFieldStorage()
{
    m_words.m_size = 0;
    if (m_words.m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(m_words.m_data, static_cast<int>((m_words.m_capacityAndFlags & 0x3fffffff) * 4));
    }
    m_words.m_data = nullptr;
    m_words.m_capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace ns_hkBitFieldStorage_dtor

// @f4 0x141888400  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_unsigned_int_8_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141888400)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_unsigned_int_8_hkContainerHeapAllocator_dtor

// @f4 0x141888460
namespace ns_hkInplaceBitField_256_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141888460)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceBitField_256_dtor

// @f4 0x141888570
void hkBitFieldStorage_operator_assign_hkInplaceArray(void*);

void* hkBitFieldBase_hkBitFieldInplaceStorage_8_operator_assign(void* apArg1)
{
    hkBitFieldStorage_operator_assign_hkInplaceArray(apArg1);
    return apArg1;
}

// @f4 0x141888590
void hkBitFieldStorage_operator_assign_hkInplaceArray(void*);

void* hkBitFieldInplaceStorage_8_operator_assign(void* apArg1)
{
    hkBitFieldStorage_operator_assign_hkInplaceArray(apArg1);
    return apArg1;
}

// @f4 0x1418885b0
namespace ns_hkBitFieldStorage_operator_assign_hkInplaceArray {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);         // 0x18
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void reserveExactly(int n)
    {
        if (!(m_capacityAndFlags & DONT_DEALLOCATE_FLAG))
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        int numBytes = n * (int)sizeof(T);
        m_data = Allocator::get().bufAlloc(numBytes);
        m_capacityAndFlags = numBytes / (int)sizeof(T);
    }

    hkArray& operator=(const hkArray& a)
    {
        const int n = a.m_size;
        if (getCapacity() < n)
            reserveExactly(n);
        m_size = n;
        const T* src = a.m_data;
        T* dst = m_data;
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
        return *this;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, int N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

template <typename Storage>
struct hkBitFieldStorage
{
    hkBitFieldStorage& operator=(const hkBitFieldStorage& that);

    Storage m_words;
    int m_numBits;
};

// src: PC_PDB_2019 0x1418885b0
template <>
hkBitFieldStorage<hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator> >&
hkBitFieldStorage<hkInplaceArray<unsigned int, 8, hkContainerHeapAllocator> >::operator=(const hkBitFieldStorage& that)
{
    if ((m_words.m_capacityAndFlags & 0x3FFFFFFF) < that.m_words.m_size)
    {
        if (m_words.m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::get().bufFree(m_words.m_data, (m_words.m_capacityAndFlags & 0x3FFFFFFF) * 4);
        int numBytes = that.m_words.m_size * 4;
        m_words.m_data = (unsigned int*)hkContainerHeapAllocator::get().bufAlloc(numBytes);
        m_words.m_capacityAndFlags = numBytes / 4;
    }
    int n = that.m_words.m_size;
    m_words.m_size = n;
    unsigned int* dst = m_words.m_data;
    const unsigned int* src = that.m_words.m_data;
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
    m_numBits = that.m_numBits;
    return *this;
}
}   // namespace ns_hkBitFieldStorage_operator_assign_hkInplaceArray

// @f4 0x141888670  Havok/common/base/container/array/hkarray.inl:648
namespace ns_hkInplaceArray_unsigned_int_8_hkContainerHeapAllocator_operator_assign {
class Object;

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int32_t* sizeInBytes);
    virtual void bufFree(void* block, int32_t sizeInBytes);
};

struct LocalObject {
    uint32_t* data;
    int32_t size;
    int32_t capacity;
};

extern Object hkContainerHeapAllocator_s_alloc;

static inline hkMemoryAllocator* GlobalAllocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

LocalObject* hkInplaceArray_unsigned_int_8_hkContainerHeapAllocator_operator_assign(LocalObject* destination, const LocalObject* a)
{
    int32_t capacity = destination->capacity;
    int32_t decoded = capacity & 0x3fffffff;
    if (decoded < a->size)
    {
        if (capacity >= 0)
            GlobalAllocator()->bufFree(destination->data, decoded * 4);
        int32_t sizeInBytes = a->size * 4;
        destination->data = (uint32_t*)GlobalAllocator()->bufAlloc(&sizeInBytes);
        destination->capacity = sizeInBytes / 4;
    }
    int32_t count = a->size;
    uint32_t* dst = destination->data;
    destination->size = count;
    const uint32_t* src = a->data;
    for (int32_t index = 0; index < count; ++index)
        dst[index] = src[index];
    return destination;
}
}   // namespace ns_hkInplaceArray_unsigned_int_8_hkContainerHeapAllocator_operator_assign

// @f4 0x141888720
void hkBitFieldStorage_operator_assign_hkInplaceArray(void*);

void* hkInplaceBitField_256_operator_assign(void* apArg1)
{
    hkBitFieldStorage_operator_assign_hkInplaceArray(apArg1);
    return apArg1;
}

// @f4 0x141888750  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkBool_clearAndDeallocate {
// src: PC_PDB_2019 0x141888750
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

struct FlagByte
{
	char m_pad[1];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<FlagByte>;
}   // namespace ns_hkArrayBase_hkBool_clearAndDeallocate

// @f4 0x1418887b0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkBool_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418887b0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkBool_reserve

// @f4 0x141888800  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkQsTransformf_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141888800
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkQsTransformf_reserve

// @f4 0x141888850  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_short_setSize_hkaSkeletonUtils {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct Elem {
    uint8_t unk00[2];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141888850
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_short_setSize_hkaSkeletonUtils

// @f4 0x1418888b0  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_hkBool_setSize_hkaSkeletonUtils {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = bufAlloc(numBytes);
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkBool
{
public:
    char m_bool;
};

// src: PC_PDB_2019 0x1418888b0
template <>
void hkArrayBase<hkBool>::_setSize(hkMemoryAllocator& alloc, int n, hkBool const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(hkBool)));
    }
    hkArrayUtil::destruct<hkBool>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<hkBool>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkBool_setSize_hkaSkeletonUtils

// @f4 0x141888940  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkQsTransformf_setSize_hkaSkeletonUtils {




template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141888940
template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & CAPACITY_MASK;
    if (cap < n) {
        int cap2 = 2 * cap;
        int req = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, req, static_cast<int>(sizeof(T)));
    }
    m_size = n;
}

template void hkArrayBase<hkQsTransformf>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkQsTransformf_setSize_hkaSkeletonUtils

// @f4 0x141888a00  Havok/common/base/container/bitfield/hkBitField.inl:76
struct BitField
{
    uint32_t* words;
    uint32_t wordCount;
};

void hkBitFieldBase_hkBitFieldInplaceStorage_8_assignAll(BitField* field, int bitVal)
{
    uint32_t* dest = field->words;
    uint32_t last = field->wordCount;
    --last;
    if ((int)last >= 0)
        for (uint32_t i = 0; i <= last; ++i)
            dest[i] = (uint32_t)-bitVal;
}

// @f4 0x141888a20  Havok/common/base/container/bitfield/hkBitField.inl:96
namespace ns_hkBitFieldBase_hkBitFieldInplaceStorage_8_assignRange {
typedef uint32_t hkUint32;


template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator = hkContainerHeapAllocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

namespace hkString
{
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void memSet4(void* dst, const int value, int numWords)
    {
        hkUint32* dst32 = reinterpret_cast<hkUint32*>(dst);
        for (int i = numWords - 1; i >= 0; --i)
            *(dst32++) = value;
    }
}

template<unsigned NUM_WORDS>
struct hkBitFieldInplaceStorage
{
    hkInplaceArray<hkUint32, NUM_WORDS> m_words;
    int m_numBits;
};

template<typename STORAGE>
class hkBitFieldBase
{
public:
    void assignRange(int startBit, int numBits, int bitVal);

    STORAGE m_storage;
};

// Sets bits [startBit, startBit + numBits) to bitVal (0 or 1).
// src: PC_PDB_2019 0x141888a20
template<typename STORAGE>
void hkBitFieldBase<STORAGE>::assignRange(int startBit, int numBits, int bitVal)
{
    const int endBit = startBit + numBits;
    const int startWord = startBit >> 5;
    const int endWord = endBit >> 5;
    const hkUint32 startMask = 0xffffffff << (startBit & 31);
    const hkUint32 endMask = ~(0xffffffff << (endBit & 31));
    const hkUint32 fillValue = hkUint32(-bitVal);
    hkUint32* words = m_storage.m_words.m_data;

    if (startWord != endWord)
    {
        words[startWord] = (words[startWord] & ~startMask) | (fillValue & startMask);
        if (endMask)
            words[endWord] = (words[endWord] & ~endMask) | (fillValue & endMask);
        hkString::memSet4(&words[startWord + 1], fillValue, endWord - startWord - 1);
    }
    else
    {
        const hkUint32 mask = startMask & endMask;
        if (mask)
            words[startWord] = (words[startWord] & ~mask) | (fillValue & mask);
    }
}

template void hkBitFieldBase<hkBitFieldInplaceStorage<8> >::assignRange(int startBit, int numBits, int bitVal);
}   // namespace ns_hkBitFieldBase_hkBitFieldInplaceStorage_8_assignRange

// @f4 0x141888c90  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkBool_hkContainerHeapAllocator_clearAndDeallocate {
// addr: 0x141888c90
// src: reasoned from disassembly

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkArray_hkBool_hkContainerHeapAllocator_clearAndDeallocate(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkBool_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141888d90  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_short_hkContainerHeapAllocator_setSize_hkaSkeletonUtils {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void setSize(int size);
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

// src: PC_PDB_2019 0x141888d90
template <>
void hkArray<short, hkContainerHeapAllocator>::setSize(int size) {
    reserve(size);
    m_size = size;
}
}   // namespace ns_hkArray_short_hkContainerHeapAllocator_setSize_hkaSkeletonUtils

// @f4 0x141888df0  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_hkBool_hkContainerHeapAllocator_setSize_hkaSkeletonUtils {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141888df0
    void setSize(int size, const T& fill)
    {
        this->_setSize(Allocator::get(this), size, fill);
    }
};

template void hkArray<hkBool, hkContainerHeapAllocator>::setSize(int n, hkBool const& fill);
}   // namespace ns_hkArray_hkBool_hkContainerHeapAllocator_setSize_hkaSkeletonUtils

// @f4 0x141888e80  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_setSize_hkaSkeletonUtils {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[48];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141888e80
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_setSize_hkaSkeletonUtils
