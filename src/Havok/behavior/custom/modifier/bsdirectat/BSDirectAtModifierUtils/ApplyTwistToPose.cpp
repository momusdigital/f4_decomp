#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkbGeneratorOutput.h"

class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
};

class hkaPose {
    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose, m_modelPose;
    mutable hkArray<unsigned> m_boneFlags;
    enum { LOCAL_DIRTY = 1, MODEL_DIRTY = 2 };
    const hkQsTransformf& calculateBoneModelSpace(int theBoneIdx) const;

    static __forceinline void toLocalSpace(hkQsTransformf& result, const hkQsTransformf& parentModel,
                                           const hkQsTransformf& model) {
        hkQsTransformf inverseParent;
        inverseParent.m_translation.setRotatedInverseDir(parentModel.m_rotation, parentModel.m_translation);
        inverseParent.m_translation.setNeg<4>(inverseParent.m_translation);
        inverseParent.m_rotation.setInverse(parentModel.m_rotation);
        const hkVector4f scale = parentModel.m_scale;
        inverseParent.m_scale.setReciprocal(scale);
        inverseParent.m_scale.zeroComponent<3>();
        result.setMul(inverseParent, model);
    }
public:
    hkQsTransformf& accessBoneLocalSpace(int boneIdx);

    __forceinline const hkQsTransformf& getBoneModelSpace(int boneIdx) const {
        if (!(m_boneFlags[boneIdx] & MODEL_DIRTY))
            return m_modelPose[boneIdx];
        return calculateBoneModelSpace(boneIdx);
    }

    __forceinline const hkQsTransformf& getBoneLocalSpace(int boneIdx) const {
        if (!(m_boneFlags[boneIdx] & LOCAL_DIRTY))
            return m_localPose[boneIdx];
        const hkQsTransformf& model = m_modelPose[boneIdx];
        short parent = m_skeleton->m_parentIndices[boneIdx];
        if (parent != -1) {
            const hkQsTransformf& parentModel = getBoneModelSpace(parent);
            toLocalSpace(m_localPose[boneIdx], parentModel, model);
        } else {
            m_localPose[boneIdx] = model;
        }
        m_boneFlags[boneIdx] &= ~LOCAL_DIRTY;
        return m_localPose[boneIdx];
    }
};

struct hkbGeneratorOutput::Tracks {
    struct TrackHeader {
        short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
        float m_onFraction;
        unsigned char m_flags, m_type;
    };
    int m_numBytes, m_numTracks;
    char m_masterAlignment[8];
    TrackHeader m_trackHeaders[1];
    enum { POSE = 2, TRACK_DISABLED = 16 };

    bool hasPose() const {
        return m_numTracks > POSE && !(m_trackHeaders[POSE].m_flags & TRACK_DISABLED);
    }
    int getNumPoseLocal() const { return hasPose() ? m_trackHeaders[POSE].m_numData : 0; }
    int getNumBoneWeights() const { return hasPose() ? m_trackHeaders[POSE].m_numData + 1 : 0; }
    hkQsTransformf* accessPoseLocal() {
        return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(this) + m_trackHeaders[POSE].m_dataOffset);
    }
    float* accessBoneWeights() {
        return reinterpret_cast<float*>(accessPoseLocal() + m_trackHeaders[POSE].m_numData);
    }
};

extern const hkVector4f CharacterFwd;
extern const hkArray<hkQsTransformf>& hkaPose_getSyncedPoseLocalSpace(const hkaPose* self);

// src: PC_PDB_2019 0x142008250
void ApplyTwistToPose(const hkaSkeleton& arSkeleton, const hkArray<short>& arBoneChainIndices,
                      int aStartBoneIndex, const hkVector4f& arUp, float aYaw, float aPitch,
                      hkbGeneratorOutput& arInOut, hkaPose& arPose) {
    const int count = arBoneChainIndices.getSize();
    if (count <= 0 || (aYaw == 0.0f && aPitch == 0.0f))
        return;

    hkQuaternionf parentRotation;
    parentRotation.setIdentity();
    int parent = arSkeleton.m_parentIndices[aStartBoneIndex];
    if (parent != -1) {
        const hkQsTransformf parentPose = arPose.getBoneModelSpace(parent);
        parentRotation = parentPose.getRotation();
    }

    const float fraction = 1.0f / count;
    const float yawStep = fraction * aYaw;
    const float pitchStep = fraction * aPitch;
    hkVector4f characterRightVec;
    characterRightVec.setCross(CharacterFwd, arUp);
    for (int i = 0; i < count; ++i) {
        hkQuaternionf localSpace, headingTwistRotation, pitchTwistRotation, twist, rotation;
        hkVector4f headingTwistAxis, pitchTwistAxis;
        localSpace.m_vec.setNeg<3>(parentRotation.m_vec);
        headingTwistAxis.setRotatedDir(localSpace, arUp);
        headingTwistAxis.normalize<3>();
        headingTwistRotation.setAxisAngle(headingTwistAxis, yawStep);
        pitchTwistAxis.setRotatedDir(localSpace, characterRightVec);
        pitchTwistAxis.normalize<3>();
        pitchTwistRotation.setAxisAngle(pitchTwistAxis, pitchStep);
        twist.setMul(headingTwistRotation, pitchTwistRotation);
        const hkQsTransformf localPose = arPose.getBoneLocalSpace(arBoneChainIndices[i]);
        const hkQuaternionf local = localPose.getRotation();
        rotation.setMul(twist, local);
        arPose.accessBoneLocalSpace(arBoneChainIndices[i]).m_rotation = rotation;
        parentRotation.mul(rotation);
    }

    const int numPose = arInOut.m_tracks->getNumPoseLocal();
    const hkArray<hkQsTransformf>& synced = hkaPose_getSyncedPoseLocalSpace(&arPose);
    hkString::memCpy(arInOut.m_tracks->accessPoseLocal(), synced.begin(), numPose * sizeof(hkQsTransformf));
    float* weights = arInOut.m_tracks->accessBoneWeights();
    for (int bone = 0; bone < arInOut.m_tracks->getNumBoneWeights(); ++bone)
        weights[bone] = 1.0f;
}
