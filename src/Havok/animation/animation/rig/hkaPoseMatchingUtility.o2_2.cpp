// Functions of Havok/animation/animation/rig/hkaPoseMatchingUtility in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaPoseMatchingUtility
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkaPoseMatchingUtility[64];

// @f4 0x1418a5700  Havok/animation/animation/rig/hkaPoseMatchingUtility.cpp:148
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_intVectorConstants")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkVector4Comparison_maskToLastIndex")
#define g_vectorfConstants g_vectorfConstants_2
#define g_intVectorConstants g_intVectorConstants_2
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaPoseMatchingUtility
#define hkVector4Comparison_maskToLastIndex hkVector4Comparison_maskToLastIndex_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf


class hkaAnimationBinding;
class hkaPoseMatchingUtility {
    struct CandidatePoseInfo {
        hkQuaternionf m_reference;
        struct __declspec(align(16)) BindingSample {
            const hkaAnimationBinding *m_binding;
            float m_time;
        } m_sample;
        CandidatePoseInfo() {}
        CandidatePoseInfo(const CandidatePoseInfo &other) : m_reference(other.m_reference) {
            hkString::memCpy16<sizeof(m_sample)>(&m_sample, &other.m_sample);
        }
    };
    hkArray<CandidatePoseInfo> m_candidatePoses;
    hkVector4f m_rotationAxis;
    short m_rootBoneIdx, m_otherBoneIdx, m_anotherBoneIdx;
    void computeOrientation(const hkQsTransformf*, hkQuaternionf&) const;
public:
    int addCandidatePose(const hkQsTransformf *, const hkaAnimationBinding *, float);
};

int hkaPoseMatchingUtility::addCandidatePose(const hkQsTransformf *poseModelSpace,
    const hkaAnimationBinding *binding, float time) {
    CandidatePoseInfo candidate;
    candidate.m_sample.m_binding = binding;
    candidate.m_sample.m_time = time;
    computeOrientation(poseModelSpace, candidate.m_reference);
    const hkVector4f &rotationAxis = m_rotationAxis;
    const int &axisIndex = (1u << rotationAxis.getIndexOfMaxAbsComponent<3>()) & 3u;
    hkVector4f direction = hkMatrix3f::getIdentity().getColumn(axisIndex);
    direction._setRotatedDir(candidate.m_reference, direction);
    hkVector4f z, x;
    z.setCross(direction, rotationAxis);
    z.normalize<3>();
    x.setCross(rotationAxis, z);
    hkRotationf rotation;
    rotation.setCols(x, rotationAxis, z);
    hkQuaternionf twist, inverse;
    twist.set(rotation);
    inverse.setInverse(twist);
    candidate.m_reference.setMul(inverse, candidate.m_reference);
    m_candidatePoses.pushBack(candidate);
    return m_candidatePoses.getSize() - 1;
}
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_intVectorConstants")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkVector4Comparison_maskToLastIndex")
