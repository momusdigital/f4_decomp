// Functions of Havok/animation/animation/motion/parameterized/hkaParameterizeAnimationUtil in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaParameterizeAnimationUtil
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" { extern const __declspec(align(16)) hkInt32 hkVector4fComparison_maskToComparison_hkaParameterizeAnimationUtil[16*4]; }

// @f4 0x142013770  Havok/animation/animation/motion/parameterized/hkaParameterizeAnimationUtil.cpp:120
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkVector4Comparison_maskToLastIndex")
// p266_k: 0x142013770. Self-contained: no pack-local headers.
// Two data bindings are needed for the shipped bytes:
//  1. The rotation-axis comparison masks its lanes with the XYZ mask held in this unit's
//     16-byte-aligned mask table (base hkVector4fComparison_maskToComparison_hkaParameterizeAnimationUtil, element 7 = hkVector4fComparison_maskToComparison_28_hkaParameterizeAnimationUtil). The
//     prelude's extern lacks the alignment, which downgrades the load to movups and adds
//     3 bytes; redeclaring the table as aligned restores the folded `andps` memory operand.
//  2. hkVector4Comparison_maskToLastIndex has no address under its C++ name in the game
//     image; the shipped lookup targets hkVector4Comparison_maskToLastIndex_2.
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkaParameterizeAnimationUtil
#define hkVector4Comparison_maskToLastIndex hkVector4Comparison_maskToLastIndex_2

// src: PC_PDB_2019 0x142013770
class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    virtual void sampleReferenceFrame(float time, hkQsTransformf& transform) const { }
    virtual void sampleReferenceFrameForward(float time, hkQsTransformf& transform) const { }
    virtual float getDuration() const { return 0.0f; }
};

class hkaParameterizeAnimationUtil
{
public:
    static void computeMovementDisplacement(const hkaAnimatedReferenceFrame* referenceFrame,
                                            const hkVector4f& rotationAxis,
                                            hkVector4f& outDirection);
};

void hkaParameterizeAnimationUtil::computeMovementDisplacement(const hkaAnimatedReferenceFrame* referenceFrame,
                                                              const hkVector4f& rotationAxis,
                                                              hkVector4f& outDirection)
{
    hkQsTransformf transforms[2];
    const float duration = referenceFrame->getDuration();
    referenceFrame->sampleReferenceFrame(0.0f, transforms[0]);
    referenceFrame->sampleReferenceFrame(duration, transforms[1]);
    outDirection.setSub(transforms[1].m_translation, transforms[0].m_translation);
    outDirection.zeroComponent(rotationAxis.getIndexOfMaxAbsComponent<3>());
}
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkVector4Comparison_maskToLastIndex")
