// Functions of Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x142007960  Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils.cpp:68
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};
class hkaPose {
    const hkaSkeleton *m_skeleton;
    hkArray<hkQsTransformf> m_localPose, m_modelPose;
    hkArray<unsigned> m_boneFlags;
    const hkQsTransformf &calculateBoneModelSpace(int) const;
public:
    const hkQsTransformf &getBoneModelSpace(int index) const {
        if (!(m_boneFlags[index] & 2)) return m_modelPose[index];
        return calculateBoneModelSpace(index);
    }
};
class BSDirectAtModifier {
public:
    char bindableState[0x38];
    hkStringPtr m_name;
    char nodeState[0x1c];
    short m_sourceBoneIndex;
    char boneConfiguration[0x36];
    float m_sourceBonePoseCaptureBlendGain;
    char runtimeState[0x34];
    hkBool m_buseSourceBonePoseCapture;
    float m_sourceBonePoseGain;
    hkQsTransformf m_sourceBonePoseCapture, m_sourceBonePose;
};
namespace BSCustomUtils {
float CalcTimeDeltaAdjustedGain(float aGain, float aTimeStep);
}
extern hkError *hkSingleton_hkError_s_instance;
extern const char str_The_BSDirectAtModifier_s_has_a_source_bo[], str_Modifier_BSDirectAt_BSDirectAtModifierUt[];

// src: PC_PDB_2019 0x142007960
void GetSourceBonePose(BSDirectAtModifier &arMod, const hkaSkeleton &arSkeleton,
                       const hkaPose &arPose, float aTimeStep) {
    int index = arMod.m_sourceBoneIndex;
    if (index == -1 || index >= arSkeleton.m_bones.getSize()) {
        if (index >= arSkeleton.m_bones.getSize()) {
            hkStringBuf errStr;
            errStr.printf(str_The_BSDirectAtModifier_s_has_a_source_bo, arMod.m_name.cString());
            hkSingleton_hkError_s_instance->message(hkError::MESSAGE_WARNING, 0, errStr.cString(), str_Modifier_BSDirectAt_BSDirectAtModifierUt, 77);
        }
        index = 0;
    }
    const hkQsTransformf source = arMod.m_buseSourceBonePoseCapture ?
        arMod.m_sourceBonePoseCapture : arPose.getBoneModelSpace(index);
    if (arMod.m_sourceBonePoseGain < 1.0f) {
        arMod.m_sourceBonePoseGain = hkMath::clamp(arMod.m_sourceBonePoseGain +
            BSCustomUtils::CalcTimeDeltaAdjustedGain(arMod.m_sourceBonePoseCaptureBlendGain, aTimeStep), 0.0f, 1.0f);
        if (hkMath::equal(arMod.m_sourceBonePoseGain, 1.0f, 0.01f))
            arMod.m_sourceBonePoseGain = 1.0f;
        arMod.m_sourceBonePose.setInterpolate4(arMod.m_sourceBonePose, source,
            hkSimdFloat32::fromFloat(arMod.m_sourceBonePoseGain));
    } else {
        arMod.m_sourceBonePose = source;
    }
}
