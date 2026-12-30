// Functions of Havok/behavior/behavior/attachment/hkbAttachmentManager in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkLocalFrame.h"
#include "types/hkbPhysicsInterface.h"
#include "types/hkbAttachmentSetup.h"

// @f4 0x1418c7260  Havok/behavior/behavior/attachment/hkbAttachmentManager.cpp:288
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

class hkbCharacter;
class hkbGeneratorOutput;

class hkbHandle : public hkReferencedObject {
  public:
    const hkLocalFrame *m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter *m_character;
    short m_animationBoneIndex;

    void getWorldFromHandleTransform(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle,
                                     const hkPointerMap<hkbCharacter *, hkbGeneratorOutput *> *characterOutputs) const;
    void getExtrapolatedWorldFromHandle(hkbPhysicsInterface *physicsInterface, hkTransformf &worldFromHandle,
                                        float timestep) const;
};


struct hkbAttachmentTargets {
    hkbHandle m_attacherHandle;
    hkbHandle m_attacheeHandle;
};

struct hkbAttachmentInstance {
    hkbAttachmentSetup *m_setup;
    hkbAttachmentTargets m_targets;
    hkReal m_timeAttached;
    hkRefPtr<hkReferencedObject> m_constraint;
};

class hkbGeneratorOutput {
  public:
    enum StandardTracks { TRACK_WORLD_FROM_MODEL, TRACK_EXTRACTED_MOTION, TRACK_POSE };
    enum TrackTypes { TRACK_TYPE_REAL, TRACK_TYPE_QSTRANSFORM, TRACK_TYPE_BINARY };
    // The PDB types m_flags as hkFlags<TrackFlags, signed char> but does not name this bit; the name is ours.
    // The test of this bit in trackExists comes from the game's code; the 2013 SDK's trackExists has no flag test.
    enum TrackFlags { TRACK_FLAG_DISABLED = 16 };
    struct TrackHeader {
        hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
        hkReal m_onFraction;
        hkFlags<TrackFlags, hkInt8> m_flags;
        hkEnum<TrackTypes, hkInt8> m_type;
    };
    struct TrackMasterHeader {
        hkInt32 m_numBytes, m_numTracks;
        hkInt8 m_unused[8];
    };
    struct Tracks {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };
    bool trackExists(int trackId) const {
        return m_tracks->m_masterHeader.m_numTracks > trackId &&
               m_tracks->m_trackHeaders[trackId].m_flags.get(TRACK_FLAG_DISABLED) == 0;
    }
    const hkQsTransformf *getTrackDataQsTransform(int trackId) const {
        const hkQsTransformf *p = reinterpret_cast<const hkQsTransformf *>(
            reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
        return p;
    }
    const hkQsTransformf &getWorldFromModel() const { return *getTrackDataQsTransform(TRACK_WORLD_FROM_MODEL); }
    hkQsTransformf *accessTrackDataQsTransform(int trackId) {
        hkQsTransformf *p = reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) +
                                                               m_tracks->m_trackHeaders[trackId].m_dataOffset);
        return p;
    }
    hkQsTransformf &accessWorldFromModel() { return *accessTrackDataQsTransform(TRACK_WORLD_FROM_MODEL); }

    Tracks *m_tracks;
    bool m_deleteTracks;
};

struct hkbSceneCharacters {
    hkPointerMap<hkbCharacter *, hkbGeneratorOutput *> m_characterOutputs;
    struct SceneCharacterInfo;
    hkArray<SceneCharacterInfo *> m_characterInfos;
    bool m_isPhysicsUpdated;
};

class hkbAttachmentManager {
    hkArray<hkbAttachmentInstance *> m_attachments;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    hkCriticalSection *m_criticalSection;

    void updateSetWorldFromModel(float timestep, hkbAttachmentInstance *attachment,
                                 hkbSceneCharacters &sceneCharacters, bool fixup);
};

// src: PC_PDB_2019 0x1418c7260
void hkbAttachmentManager::updateSetWorldFromModel(float timestep, hkbAttachmentInstance *attachment,
                                                   hkbSceneCharacters &sceneCharacters, bool fixup) {
    // Q14: a reference to the member, so the setup pointer is reloaded after the handle calls as in the game.
    const hkbAttachmentSetup *const &setup = attachment->m_setup;
    float remaining = setup->m_blendInTime - attachment->m_timeAttached;
    bool fullyAttached = remaining <= 0;
    if (!attachment->m_targets.m_attacherHandle.m_character || !attachment->m_targets.m_attacheeHandle.m_character)
        return;
    if (!fixup) {
        if (setup->m_gain <= 0)
            return;
    } else if (!fullyAttached || setup->m_fixUpGain <= 0)
        return;
    hkbGeneratorOutput *attacherOutput =
        sceneCharacters.m_characterOutputs.getWithDefault(attachment->m_targets.m_attacherHandle.m_character, 0);
    hkbGeneratorOutput *attacheeOutput =
        sceneCharacters.m_characterOutputs.getWithDefault(attachment->m_targets.m_attacheeHandle.m_character, 0);
    if (!attacherOutput->trackExists(hkbGeneratorOutput::TRACK_POSE) ||
        !attacheeOutput->trackExists(hkbGeneratorOutput::TRACK_POSE))
        return;
    hkQsTransformf attacherWorldFromBone, attacheeWorldFromBone;
    {
        const hkbHandle &attacher = attachment->m_targets.m_attacherHandle;
        const hkbHandle &attachee = attachment->m_targets.m_attacheeHandle;
        hkTransformf _attacherWorldFromBone, _attacheeWorldFromBone;
        float extrapolation = setup->m_extrapolationTimeStep;
        if (!fixup && attacher.m_rigidBody && extrapolation > 0)
            attacher.getExtrapolatedWorldFromHandle(m_physicsInterface, _attacherWorldFromBone, extrapolation);
        else
            attacher.getWorldFromHandleTransform(m_physicsInterface, _attacherWorldFromBone,
                                                 &sceneCharacters.m_characterOutputs);
        attachee.getWorldFromHandleTransform(m_physicsInterface, _attacheeWorldFromBone,
                                             &sceneCharacters.m_characterOutputs);
        attacherWorldFromBone.setFromTransformNoScale(_attacherWorldFromBone);
        attacheeWorldFromBone.setFromTransformNoScale(_attacheeWorldFromBone);
    }
    float gain, moveAttacherFraction;
    if (fullyAttached) {
        moveAttacherFraction = 0;
        if (fixup)
            gain = setup->m_fixUpGain;
        else
            gain = setup->m_gain;
    } else {
        moveAttacherFraction = setup->m_moveAttacherFraction;
        gain = hkMath::min2(1.0f, timestep / remaining);
    }
    if (fixup && gain < 1) {
        hkQsTransformf attacheeModelFromBone;
        attacheeModelFromBone.setMulInverseMul(attacheeOutput->getWorldFromModel(), attacheeWorldFromBone);
        hkVector4f displacement;
        // Q14: getTranslation() rather than m_translation fixes the operand order of the product above.
        displacement.setSub(attacherWorldFromBone.getTranslation(), attacheeWorldFromBone.getTranslation());
        hkQuaternionf rot;
        rot.setMulInverse(attacherWorldFromBone.m_rotation, attacheeWorldFromBone.m_rotation);
        float maxAngular = 0.01745329252f * attachment->m_setup->m_maxAngularDistance;
        float angle = rot.hasValidAxis() ? rot.getAngleSr().getReal() : 0;
        if (angle > maxAngular) {
            hkVector4f axis;
            rot.getAxis(axis);
            rot.setAxisAngle(axis, angle - maxAngular);
        } else
            rot.setIdentity();
        float maxLinear = attachment->m_setup->m_maxLinearDistance;
        float distance = displacement.length<3>().getReal();
        if (distance > maxLinear) {
            displacement.normalize<3>();
            displacement.mul(hkSimdFloat32(distance - maxLinear));
        } else
            displacement.setZero();
        // Q14: the rotation is corrected before the translation; the two are independent and the order is chosen for the bytes.
        attacheeWorldFromBone.m_rotation.setMul(rot, attacheeWorldFromBone.m_rotation);
        attacheeWorldFromBone.m_translation.add(displacement);
        hkQsTransformf attacheeWorldFromModel;
        attacheeWorldFromModel.setMulMulInverse(attacheeWorldFromBone, attacheeModelFromBone);
        attacheeOutput->accessWorldFromModel() = attacheeWorldFromModel;
    }
    if (gain > 0) {
        hkQsTransformf target;
        hkSimdFloat32 move(moveAttacherFraction);
        target.setInterpolate4(attacherWorldFromBone, attacheeWorldFromBone, move);
        hkQsTransformf attacherModelFromBone, attacheeModelFromBone;
        attacherModelFromBone.setMulInverseMul(attacherOutput->getWorldFromModel(), attacherWorldFromBone);
        attacheeModelFromBone.setMulInverseMul(attacheeOutput->getWorldFromModel(), attacheeWorldFromBone);
        hkQsTransformf attacherTarget, attacheeTarget;
        attacherTarget.setMulMulInverse(target, attacherModelFromBone);
        attacheeTarget.setMulMulInverse(target, attacheeModelFromBone);
        hkSimdFloat32 interpolationGain(gain);
        const hkQsTransformf &toAttachee = attacheeOutput->getWorldFromModel();
        hkQsTransformf attacheeResult;
        attacheeResult.setInterpolate4(toAttachee, attacheeTarget, interpolationGain);
        attacheeOutput->accessWorldFromModel() = attacheeResult;
        const hkQsTransformf &toAttacher = attacherOutput->getWorldFromModel();
        hkQsTransformf attacherResult;
        attacherResult.setInterpolate4(toAttacher, attacherTarget, interpolationGain);
        attacherOutput->accessWorldFromModel() = attacherResult;
    }
}
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
