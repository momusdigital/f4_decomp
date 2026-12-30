// Functions of Havok/animation/animation/rig/hkaPose in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1418bd9a0  Havok/animation/animation/rig/hkaPose.cpp:511
struct hkaBone {
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
};

class hkaPose {
public:
    void syncModelSpace() const;
    void enforceSkeletonConstraintsModelSpace();

private:
    enum BoneFlags {
        F_BONE_LOCAL_DIRTY = 1,
        F_BONE_TRANSLATION_CHANGED = 4,
        F_BONE_TEMPORARY_MASK = 0x1c
    };

    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
};

extern const hkQuadFloat32 g_vectorfConstants_18_m128_f32_0; // Broadcast 0.5 in the Havok SIMD constant table.

static inline void rotateDirection(hkVector4f& result, hkQuaternionfParameter rotation, hkVector4fParameter direction)
{
    const hkSimdFloat32 real = rotation.m_vec.getComponent<3>();
    hkSimdFloat32 half;
    half.m_real = g_vectorfConstants_18_m128_f32_0;
    const hkSimdFloat32 realScale = real * real - half;
    hkVector4f halfResult;
    halfResult.setMul(direction, realScale);
    halfResult.addMul(rotation.getImag(), rotation.getImag().dot<3>(direction));
    hkVector4f cross;
    cross.setCross(rotation.getImag(), direction);
    halfResult.addMul(cross, real);
    result.setAdd(halfResult, halfResult);
}

// src: PC_PDB_2019 0x1418bd9a0
void hkaPose::enforceSkeletonConstraintsModelSpace()
{
    const int numBones = m_skeleton->m_bones.getSize();
    syncModelSpace();

    for (int bone = 0; bone < numBones; ++bone) {
        const hkInt16 parent = m_skeleton->m_parentIndices[bone];
        if (m_skeleton->m_bones[bone].m_lockTranslation) {
            const hkVector4f& referenceTranslation = m_skeleton->m_referencePose[bone].m_translation;
            if (parent != -1) {
                const hkQsTransformf& parentTransform = m_modelPose[parent];
                hkVector4f& translation = m_modelPose[bone].m_translation;
                rotateDirection(translation, parentTransform.m_rotation, referenceTranslation);
                hkVector4f modelTranslation = parentTransform.m_translation;
                modelTranslation.add(m_modelPose[bone].m_translation);
                m_modelPose[bone].m_translation = modelTranslation;
            } else {
                m_modelPose[bone].m_translation = referenceTranslation;
            }
            m_boneFlags[bone] |= F_BONE_LOCAL_DIRTY;
            m_boneFlags[bone] |= F_BONE_TRANSLATION_CHANGED;
        } else if (parent != -1 && (m_boneFlags[parent] & F_BONE_TRANSLATION_CHANGED)) {
            m_boneFlags[bone] |= F_BONE_LOCAL_DIRTY;
        }
    }

    const int numFlags = m_boneFlags.getSize();
    for (int bone = 0; bone < numFlags; ++bone) {
        m_boneFlags[bone] &= ~F_BONE_TEMPORARY_MASK;
    }
}
