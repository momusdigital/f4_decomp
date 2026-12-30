#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkQsTransformf_identityStorage hkQsTransformf_identityStorage_2
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "havok_base.h"
#include "types/hkLocalFrame.h"

extern const char str_TtHandIkModifier[];
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
// The SDK's hkMonitorStream (Common/Base/Monitor/hkMonitorStream.h) and its HK_TIMER_BEGIN / HK_TIMER_END
// expansion (hkMonitorStream.inl): the macro's mStream and h are locals of the caller, as in the SDK.
class hkMonitorStream {
public:
    struct Command {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : public Command {
        __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
        hkUint32 m_time0;
    };
    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }
    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
};
#define HK_TIMER_INTERN(STREAM, NAME) { if (STREAM.memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(STREAM.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); STREAM.setEnd((char*)(h + 1)); } }
#define HK_TIMER_BEGIN(NAME) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, NAME); }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, str_Et); }

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
};
class hkaPose {
    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf> m_localPose, m_modelPose;
    hkArray<unsigned> m_boneFlags;
    hkBool m_modelInSync, m_localInSync;
    hkArray<float> m_floatSlotValues;
public:
    __forceinline hkaPose(const hkaSkeleton* skeleton) : m_skeleton(skeleton), m_modelInSync(false), m_localInSync(false) {
        int bones = skeleton->m_bones.getSize();
        int aligned = (bones + 3) & ~3;
        m_modelPose.reserveExactly(aligned);
        m_localPose.reserveExactly(aligned);
        m_boneFlags.reserveExactly(aligned);
        m_modelPose.setSize(bones);
        m_localPose.setSize(bones);
        m_boneFlags.setSize(bones);
        int floats = m_skeleton->m_floatSlots.getSize();
        m_floatSlotValues.reserveExactly((floats + 3) & ~3);
        m_floatSlotValues.setSize(floats, 0.0f);
    }
    ~hkaPose();
};
class hkbGeneratorPartitionInfo;

// Layout: PC_PDB_2019 hkbGeneratorOutput. Accessors: the SDK's hkbGeneratorOutput.inl (Anarchy Behavior).
class hkbGeneratorOutput {
public:
    // SDK names. The game reads the hand IK controls at track 8; the 2013 SDK's enum has them at 14.
    enum StandardTracks {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2,
        TRACK_HAND_IK_CONTROLS_0 = 8
    };
    enum TrackTypes { TRACK_TYPE_REAL, TRACK_TYPE_QSTRANSFORM, TRACK_TYPE_BINARY };
    // The PDB types m_flags as hkFlags<TrackFlags, signed char> but does not name this bit; the name is ours. The test in
    // trackExists comes from the game's code; the 2013 SDK's trackExists has no flag test.
    enum TrackFlags { TRACK_FLAG_DISABLED = 16 };
    struct TrackHeader {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkFlags<TrackFlags, hkInt8> m_flags;
        hkEnum<TrackTypes, hkInt8> m_type;
    };
    struct TrackMasterHeader {
        hkInt32 m_numBytes;
        hkInt32 m_numTracks;
        hkInt8 m_unused[8];
    };
    struct Tracks {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };
    class ConstTrack {
    public:
        __forceinline ConstTrack(TrackHeader* header, hkReal* data) : m_header(header), m_data(data) {}
        __forceinline const hkReal* getDataReal() const { return m_data; }
        __forceinline const hkQsTransformf* getDataQsTransform() const { return reinterpret_cast<hkQsTransformf*>(m_data); }
        __forceinline int getNumData() const { return m_header->m_numData; }
        __forceinline hkReal getOnFraction() const { return m_header->m_onFraction; }
    protected:
        TrackHeader* m_header;
        hkReal* m_data;
    };
    __forceinline bool trackExists(int trackId) const {
        return m_tracks->m_masterHeader.m_numTracks > trackId &&
               m_tracks->m_trackHeaders[trackId].m_flags.get(TRACK_FLAG_DISABLED) == 0;
    }
    __forceinline bool isValid(int trackId) const {
        if (trackExists(trackId)) {
            return m_tracks->m_trackHeaders[trackId].m_onFraction > 0.0f;
        }
        return false;
    }
    __forceinline ConstTrack getTrack(int trackId) const {
        TrackHeader* header = &(m_tracks->m_trackHeaders[trackId]);
        hkReal* data = reinterpret_cast<hkReal*>(reinterpret_cast<char*>(m_tracks) +
                                                 m_tracks->m_trackHeaders[trackId].m_dataOffset);
        return ConstTrack(header, data);
    }
    __forceinline const hkQsTransformf* getTrackDataQsTransform(int trackId) const {
        const hkQsTransformf* p = reinterpret_cast<const hkQsTransformf*>(
            reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
        return p;
    }
    __forceinline const hkQsTransformf& getWorldFromModel() const {
        return *(getTrackDataQsTransform(TRACK_WORLD_FROM_MODEL));
    }
    __forceinline hkQsTransformf* accessTrackDataQsTransform(int trackId) {
        hkQsTransformf* p = reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) +
                                                              m_tracks->m_trackHeaders[trackId].m_dataOffset);
        return p;
    }
    __forceinline hkQsTransformf* accessPoseLocal() { return accessTrackDataQsTransform(TRACK_POSE); }
    __forceinline int getNumPoseLocal() const {
        if (trackExists(TRACK_POSE)) {
            return m_tracks->m_trackHeaders[TRACK_POSE].m_numData;
        }
        return 0;
    }
    __forceinline int getNumBoneWeights() const {
        if (trackExists(TRACK_POSE)) {
            return m_tracks->m_trackHeaders[TRACK_POSE].m_numData + 1;
        }
        return 0;
    }
    __forceinline const hkReal* getBoneWeights() const {
        const hkbGeneratorOutput::ConstTrack trackInfo = getTrack(TRACK_POSE);
        return reinterpret_cast<const hkReal*>(trackInfo.getDataQsTransform() + trackInfo.getNumData());
    }
    __forceinline const hkbGeneratorPartitionInfo& getPartitionInfo() const {
        // HK_NEXT_MULTIPLE_OF(4, getNumBoneWeights()), whose mask is an hkUlong.
        return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(
            (getBoneWeights() + ((getNumBoneWeights() + 3) & ~(4 + hkUlong(0) - 1))));
    }

    Tracks* m_tracks;
    bool m_deleteTracks;
};

// The SDK's hkBitField over caller storage (2013 hkBitField.h/.inl), as hasBoneIndex builds it.
// Q14: the PDB's hkBitField derives from hkBitFieldBase<hkBitFieldStorage<...> >. The flat 2013 class is kept because the
// layered one changes the operand order of the m_hands[i] addresses.
class hkBitField {
public:
    __forceinline hkBitField(hkUint32* ptr, int numBits)
        : m_words(ptr, (numBits + 31) >> 5, (numBits + 31) >> 5), m_numBits(numBits) {}
    __forceinline int get(int index) const { int arrayIndex = index >> 5; return (m_words[arrayIndex] >> (index & 0x1f)) & 1; }
    inline ~hkBitField() {}
    hkArray<hkUint32> m_words;
    int m_numBits;
};
class hkbGeneratorPartitionInfo { public:
    enum { MAX_NUM_BONES = 256 };
    hkUint32 m_boneMask[8], m_partitionMask[1];
    hkInt16 m_numBones, m_numMaxPartitions;
    __forceinline bool hasPartitions() const { return m_numMaxPartitions > 0; }
    __forceinline bool hasRootBone() const { return hasBone(0); }
    __forceinline bool hasBone(const hkInt16 boneIndex) const {
        const hkBitField boneMaskBitfield(const_cast<hkUint32*>(m_boneMask), MAX_NUM_BONES);
        return (!hasPartitions()) || (boneMaskBitfield.get(boneIndex) & 0x1);
    }
};
struct hkbCharacterSetup { char m_pad[0x20]; hkRefPtr<const hkaSkeleton> m_animationSkeleton; };
class hkbCharacter { public: char m_pad[0x78]; hkRefPtr<hkbCharacterSetup> m_setup; __forceinline const hkbCharacterSetup* getSetup() const { return m_setup; } };
// hkbContext::getCharacterSetup() (hkbContext.inl), as a free function over the kit's data-only class.
static __forceinline const hkbCharacterSetup* getCharacterSetup(const hkbContext& context) { return context.m_character->getSetup(); }
class hkbHandle : public hkReferencedObject {
public:
    const hkLocalFrame* m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter* m_character;
    hkInt16 m_animationBoneIndex;
};

class hkbBlendCurveUtils {
public:
    enum BlendCurve { BLEND_CURVE_SMOOTH, BLEND_CURVE_LINEAR, BLEND_CURVE_LINEAR_TO_SMOOTH, BLEND_CURVE_SMOOTH_TO_LINEAR };
    static float evaluateBlendCurve(int blendCurve, float t);
};

class hkbHandIkModifier {
public:
    struct Hand {
        hkVector4f m_elbowAxisLS;
        hkVector4f m_backHandNormalLS;
        hkVector4f m_handOffsetLS;
        hkQuaternionf m_handOrientationOffsetLS;
        float m_maxElbowAngleDegrees;
        float m_minElbowAngleDegrees;
        hkInt16 m_shoulderIndex;
        hkInt16 m_shoulderSiblingIndex;
        hkInt16 m_elbowIndex;
        hkInt16 m_elbowSiblingIndex;
        hkInt16 m_wristIndex;
        hkBool m_enforceEndPosition;
        hkBool m_enforceEndRotation;
        const char *m_localFrameName;
    };

    struct InternalHandData {
        hkVector4f m_currentTargetMS;
        hkQuaternionf m_currentTargetRotationMS;
        hkVector4f m_currentTargetHandNormalMS;
        hkbHandle m_localFrameHandle;
        float m_currentPositionOnFraction;
        float m_targetPositionOnFraction;
        float m_currentNormalOnFraction;
        float m_targetNormalOnFraction;
        float m_fadeInDuration;
        float m_fadeOutDuration;
        float m_previousTrackOnFraction;
    };

    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);
    char m_pad[0x50];
    hkArray<Hand> m_hands;
    hkEnum<hkbBlendCurveUtils::BlendCurve, hkInt8> m_fadeInOutCurve;
    char m_pad2[7];
    hkArray<InternalHandData> m_internalHandData;

private:
    void doArmIKModelSpace(int hand, float firstJointGain, float secondJointGain, float endJointGain,
                           const hkVector4f& targetInModelSpace, const hkQuaternionf& targetRotationInModelSpace,
                           hkaPose& poseInOut);
    void orientHand(int hand, float fractionToRotate, const hkVector4f& desiredUpMS, const hkQsTransformf& worldFromModel,
                    hkaPose& poseInOut);
};


struct hkbHandIkControlData {
    enum HandleChangeMode { HANDLE_CHANGE_MODE_ABRUPT, HANDLE_CHANGE_MODE_CONSTANT_VELOCITY };
    hkVector4f m_targetPosition;
    hkQuaternionf m_targetRotation;
    hkVector4f m_targetNormal;
    hkbHandle* m_targetHandle;
    hkReal m_transformOnFraction;
    hkReal m_normalOnFraction;
    hkReal m_fadeInDuration;
    hkReal m_fadeOutDuration;
    hkReal m_extrapolationTimeStep;
    hkReal m_handleChangeSpeed;
    hkEnum<HandleChangeMode, hkInt8> m_handleChangeMode;
    hkBool m_fixUp;
};
extern hkArray<hkQsTransformf>& hkaPose_accessUnsyncedPoseLocalSpace(hkaPose *self);
class hkbLodUtils {
public:
    static void initPoseFromPartialPoseLocal(const hkbGeneratorOutput& outputIn, const hkaSkeleton* skeleton,
                                             const hkbGeneratorPartitionInfo& partitionInfo, hkQsTransformf* poseLocalOut,
                                             int numPoseLocalOut);
};
extern const hkArray<hkQsTransformf>& hkaPose_getSyncedPoseLocalSpace(hkaPose const *self);
extern hkArray<hkQsTransformf>& hkaPose_accessSyncedPoseLocalSpace(hkaPose *self);

// src: PC_PDB_2019 0x141ee25e0
void hkbHandIkModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut) {
    HK_TIMER_BEGIN(str_TtHandIkModifier);
    const int numPoseLocal = inOut.getNumPoseLocal();
    if (numPoseLocal == 0) {
        HK_TIMER_END();
        return;
    }
    // Q14: the named locals setup, targetPosition and worldFromModel are kept (rather than writing the expressions in
    // place) because together they decide the operand order of the two products in setMulInverseMul's quaternion setMul.
    const hkbCharacterSetup* setup = getCharacterSetup(context);
    const hkaSkeleton* skeleton = setup->m_animationSkeleton;
    const hkbGeneratorPartitionInfo& partition = inOut.getPartitionInfo();
    hkaPose pose(skeleton);
    hkbLodUtils::initPoseFromPartialPoseLocal(inOut, skeleton, partition, hkaPose_accessUnsyncedPoseLocalSpace(&pose).begin(), skeleton->m_bones.getSize());

    for (int i = 0; i < m_hands.getSize(); ++i) {
        short elbow = m_hands[i].m_elbowIndex;
        short shoulder = m_hands[i].m_shoulderIndex;
        short wrist = m_hands[i].m_wristIndex;
        if (!partition.hasRootBone() || wrist < 0 || elbow < 0 || shoulder < 0 ||
            !partition.hasBone(wrist) || !partition.hasBone(elbow) || !partition.hasBone(shoulder)) continue;
        InternalHandData& state = m_internalHandData[i];
        const int track = hkbGeneratorOutput::TRACK_HAND_IK_CONTROLS_0 + i;
        if (inOut.isValid(track)) {
            const hkbGeneratorOutput::ConstTrack controlTrack = inOut.getTrack(track);
            const hkbHandIkControlData& control = *reinterpret_cast<const hkbHandIkControlData*>(controlTrack.getDataReal());
            // Q14: previous > current rather than current < previous, for the operand order of the compare.
            if (state.m_previousTrackOnFraction > controlTrack.getOnFraction()) {
                state.m_targetPositionOnFraction = 0.0f;
                state.m_targetNormalOnFraction = 0.0f;
            } else {
                state.m_targetPositionOnFraction = control.m_transformOnFraction;
                state.m_targetNormalOnFraction = control.m_normalOnFraction;
                state.m_fadeInDuration = control.m_fadeInDuration;
                state.m_fadeOutDuration = control.m_fadeOutDuration;
                const float w = control.m_targetPosition(3);
                // Q14: named, see setup.
                const hkVector4f& targetPosition = control.m_targetPosition;
                hkQsTransformf targetWS(targetPosition, control.m_targetRotation);
                if (w > 0.0f) {
                    targetWS.m_translation.mul(1.0f / w);
                    // Q14: named, see setup.
                    const hkQsTransformf& worldFromModel = inOut.getWorldFromModel();
                    hkQsTransformf targetMS;
                    targetMS.setMulInverseMul(worldFromModel, targetWS);
                    state.m_currentTargetMS = targetMS.getTranslation();
                    state.m_currentTargetRotationMS = targetMS.getRotation();
                }
                hkVector4f targetNormal = control.m_targetNormal;
                targetNormal.normalizeIfNotZero<3>();
                state.m_currentTargetHandNormalMS.setRotatedInverseDir(inOut.getWorldFromModel().getRotation(), targetNormal);
            }
            state.m_previousTrackOnFraction = controlTrack.getOnFraction();
        } else {
            state.m_targetPositionOnFraction = 0.0f;
            state.m_targetNormalOnFraction = 0.0f;
        }

        hkQuaternionf shoulderRelative = hkQuaternionf::getIdentity();
        hkQuaternionf elbowRelative = hkQuaternionf::getIdentity();
        if (m_hands[i].m_shoulderSiblingIndex >= 0) {
            const hkQsTransformf& siblingTransform = hkaPose_getSyncedPoseLocalSpace(&pose)[m_hands[i].m_shoulderSiblingIndex];
            shoulderRelative.setInverseMul(siblingTransform.getRotation(), hkaPose_getSyncedPoseLocalSpace(&pose)[shoulder].getRotation());
        }
        if (m_hands[i].m_elbowSiblingIndex >= 0) {
            const hkQsTransformf& siblingTransform = hkaPose_getSyncedPoseLocalSpace(&pose)[m_hands[i].m_elbowSiblingIndex];
            elbowRelative.setInverseMul(siblingTransform.getRotation(), hkaPose_getSyncedPoseLocalSpace(&pose)[elbow].getRotation());
        }
        if (state.m_currentPositionOnFraction > 0.0f) {
            float gain = hkbBlendCurveUtils::evaluateBlendCurve(m_fadeInOutCurve, state.m_currentPositionOnFraction);
            doArmIKModelSpace(i, gain, gain, gain, state.m_currentTargetMS, state.m_currentTargetRotationMS, pose);
        }
        if (state.m_currentNormalOnFraction > 0.0f) {
            float gain = hkbBlendCurveUtils::evaluateBlendCurve(m_fadeInOutCurve, state.m_currentNormalOnFraction);
            orientHand(i, gain, state.m_currentTargetHandNormalMS, inOut.getWorldFromModel(), pose);
        }
        if (m_hands[i].m_shoulderSiblingIndex >= 0) {
            hkQuaternionf rotation;
            rotation.setMulInverse(hkaPose_getSyncedPoseLocalSpace(&pose)[shoulder].getRotation(), shoulderRelative);
            hkaPose_accessSyncedPoseLocalSpace(&pose)[m_hands[i].m_shoulderSiblingIndex].m_rotation = rotation;
        }
        if (m_hands[i].m_elbowSiblingIndex >= 0) {
            hkQuaternionf rotation;
            rotation.setMulInverse(hkaPose_getSyncedPoseLocalSpace(&pose)[elbow].getRotation(), elbowRelative);
            hkaPose_accessSyncedPoseLocalSpace(&pose)[m_hands[i].m_elbowSiblingIndex].m_rotation = rotation;
        }
    }
    const float* boneWeights = inOut.getBoneWeights();
    short count = 0;
    for (short bone = 0; bone < hkaPose_getSyncedPoseLocalSpace(&pose).getSize() && count < numPoseLocal; ++bone) {
        if (partition.hasBone(bone)) {
            if (boneWeights[bone] > 0.0f)
                inOut.accessPoseLocal()[bone] = hkaPose_getSyncedPoseLocalSpace(&pose)[bone];
            ++count;
        }
    }
    HK_TIMER_END();
}
