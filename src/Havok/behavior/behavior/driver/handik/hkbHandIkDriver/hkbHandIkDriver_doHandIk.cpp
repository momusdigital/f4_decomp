#include "f4_common.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include <intrin.h>
#include "stddef.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkLocalFrame.h"

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };
    TimerCommand *m_start, *m_end, *m_capacity, *m_capacityMinus16;
    inline void emitTimer(const char* name)
    {
        if (m_end < m_capacityMinus16)
        {
            TimerCommand* cmd = m_end;
            cmd->m_commandAndMonitor = name;
            cmd->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = cmd + 1;
        }
    }
};
struct hkTimeFunctionHelper
{
    hkMonitorStream* m_stream;
    __forceinline explicit hkTimeFunctionHelper(hkMonitorStream* s) : m_stream(s) {}
    __forceinline ~hkTimeFunctionHelper() { m_stream->emitTimer("Et"); }
};

class hkaSkeleton
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_name_m_stringAndFlag;
    uint64_t m_parentIndices_m_data;
    uint64_t unk20;
    uint64_t m_bones_m_data;
    int numBones;
    int m_bones_m_capacityAndFlags;
    uint64_t m_referencePose_m_data;
    uint64_t unk40;
    uint64_t m_referenceFloats_m_data;
    uint64_t unk50;
    uint64_t m_floatSlots_m_data;
    int numFloatSlots;
};

class hkaPose
{
public:
    const hkaSkeleton* skeleton;
    hkArrayBase<hkQsTransformf> local;
    hkArrayBase<hkQsTransformf> model;
    hkArrayBase<int> flags;
    hkBool localSynced, modelSynced;
    struct FloatSlotArray : hkArrayBase<float> { __forceinline FloatSlotArray(float* p, int n) : hkArrayBase<float>(p, n, (n+3)&~3) {} };
    FloatSlotArray floats;
    static int padded(int n) { return (n+3)&~3; }
    static int sizeFor(const hkaSkeleton& s)
    {
        return (4*(25*padded(s.numBones)+padded(s.numFloatSlots))+15)&~15;
    }
    hkaPose(const hkaSkeleton& s, hkQsTransformf* buffer)
        : skeleton(&s), local(buffer,s.numBones,s.numBones),
          model(local.begin()+s.numBones,s.numBones,s.numBones),
          flags(reinterpret_cast<int*>(model.begin()+s.numBones),s.numBones,s.numBones),
          localSynced(false), modelSynced(false),
          floats(reinterpret_cast<float*>(flags.begin()+s.numBones),s.numFloatSlots) {}
    ~hkaPose();
    const hkQsTransformf& getBoneModelSpace(int boneIdx) const
    {
        if (!(flags[boneIdx] & 2))
            return model[boneIdx];
        return calculateBoneModelSpace(boneIdx);
    }
private:
    const hkQsTransformf& calculateBoneModelSpace(int boneIdx) const;
};
const hkArrayBase<hkQsTransformf>& hkaPose_getSyncedPoseLocalSpace(const hkaPose&);
hkArrayBase<hkQsTransformf>& hkaPose_accessSyncedPoseLocalSpace(hkaPose&);
hkArrayBase<hkQsTransformf>& hkaPose_accessUnsyncedPoseLocalSpace(hkaPose&);

class PoseBuffer
{
public:
    char* data;
    int size;
    PoseBuffer(int bytes) : data(hkAllocateStack<char>(bytes)), size(bytes) {}
    ~PoseBuffer() { hkDeallocateStack(data,size); }
};

struct hkbHandIkControlData;

struct hkbGeneratorOutput::Tracks
{
    struct Header
    {
        short capacity, count, offset, elementBytes;
        float onFraction;
        unsigned char flags, type;
        short unused;
    };
    int numBytes, numTracks;
    int unk08;
    int unk0c;
    Header headers[1];

    const Header& header(int i) const { return headers[i]; }
    bool enabled(int i) const { return numTracks > i && !(header(i).flags & 0x10); }
    hkBool on(int i) const { return header(i).onFraction > 0.0f; }
    bool isTrackValid(int i) const
    {
        bool valid = false;
        if (numTracks > i && !(headers[i].flags & 0x10))
        {
            float onFrac = headers[i].onFraction;
            valid = onFrac > 0.0f;
        }
        return valid;
    }
    const Header* getTrackHeader(int i) const { return &headers[i]; }
    struct ConstTrack
    {
        ConstTrack(const Header* header, const char* data) : m_header(header), m_data(data) {}
        float getOnFraction() const { return m_header->onFraction; }
        const Header* m_header;
        const char* m_data;
    };
    ConstTrack getTrack(int i) const { return ConstTrack(&headers[i], reinterpret_cast<const char*>(this)+headers[i].offset); }
    template<typename T> T* data(int i)
    {
        return reinterpret_cast<T*>(reinterpret_cast<char*>(this)+header(i).offset);
    }
    int numPoses() const { return enabled(2) ? header(2).count : 0; }
    const hkQsTransformf& root() const { return *reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(this) + headers[0].offset); }
    __forceinline hkTransformf getWorldFromModelTransform() const { return hkTransformf(root().m_rotation, root().m_translation); }
    hkQsTransformf* poses() { return data<hkQsTransformf>(2); }
};

class hkbHandle
{
public:
    uint64_t unk00;
    uint64_t unk08;
    hkLocalFrame* frame;
    hkRefPtr<hkReferencedObject> body;
    hkbCharacter* character;
    short bone;
    bool valid() const { return body.val() || character; }
    __forceinline void clear() { frame = nullptr; body = nullptr; character = nullptr; bone = -1; }
};
struct hkbHandIkControlData
{
    hkVector4f targetPosition;
    hkQuaternionf targetRotation;
    hkVector4f targetNormal;
    hkbHandle* targetHandle;
    float transformFraction, normalFraction, fadeIn, fadeOut;
    float extrapolationTimeStep;
    float handleChangeSpeed;
    signed char handleChangeMode;
    hkBool fixup;
};

class hkbHandIkDriverInfo : public hkReferencedObject
{
public:
    struct Hand
    {
        hkVector4f elbowAxis;
        hkVector4f backHandNormal;
        hkVector4f handOffset;
        hkQuaternionf handOrientationOffset;
        float maxElbowAngleDegrees;
        float minElbowAngleDegrees;
        short shoulder, shoulderSibling, elbow, elbowSibling, wrist;
        hkBool enforceEndPosition;
        hkBool enforceEndRotation;
        int unk54;
        uint64_t unk58;
    };
    hkArray<Hand> hands;
    signed char fadeInOutCurve;
    bool isValid(const hkaSkeleton*, hkStringPtr&) const;
};

class hkbCharacterData
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t m_characterControllerSetup_m_rigidBodySetup_m_shapeSetup_m_fileName_m_stringAndFlag;
    uint64_t unk28;
    uint64_t m_characterControllerSetup_m_controllerCinfo_m_pntr;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t m_characterPropertyInfos_m_data;
    uint64_t unk78;
    uint64_t m_numBonesPerLod_m_data;
    uint64_t unk88;
    uint64_t m_characterPropertyValues_m_pntr;
    uint64_t m_footIkDriverInfo_m_pntr;
    const hkbHandIkDriverInfo* handIk;
};
class hkbCharacterSetup
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_retargetingSkeletonMappers_m_data;
    uint64_t unk18;
    const hkaSkeleton* skeleton;
    uint64_t m_ragdollToAnimationSkeletonMapper_m_pntr;
    uint64_t m_animationToRagdollSkeletonMapper_m_pntr;
    uint64_t m_animationBindingSet_m_pntr;
    const hkbCharacterData* data;
};
class hkbCharacter
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_nearbyCharacters_m_data;
    uint64_t unk18;
    uint64_t m_userData;
    uint64_t unk28;
    uint64_t m_generatorOutput;
    uint64_t m_name_m_stringAndFlag;
    uint64_t m_ragdollDriver_m_pntr;
    uint64_t m_ragdollInterface_m_pntr;
    uint64_t m_characterControllerDriver_m_pntr;
    uint64_t m_footIkDriver_m_pntr;
    uint64_t m_handIkDriver_m_pntr;
    uint64_t m_dockingDriver_m_pntr;
    uint64_t m_aiControlDriver_m_pntr;
    const hkbCharacterSetup* setup;
    __forceinline const hkaSkeleton* getSkeleton() const { return setup->skeleton; }
};
typedef hkPointerMap<hkbCharacter*,hkbGeneratorOutput*,hkContainerHeapAllocator> CharacterOutputs;

void hkbGeneratorOutput_setPoseLocalDense(hkbGeneratorOutput*);
class hkbGeneratorOutputUtils
{
public:
    static bool isBoneWithinRange(const hkbGeneratorOutput&, const hkaSkeleton&, short, short);
};
class hkbLodUtils
{
public:
    static void initPoseFromPartialPoseLocal(const hkbGeneratorOutput&, const hkaSkeleton*, const hkbGeneratorPartitionInfo&, hkQsTransformf*, int);
};
class hkbBlendCurveUtils
{
public:
    static float evaluateBlendCurve(int, float);
};



class hkaTwoJointsIkSolver
{
public:
    struct Setup
    {
        Setup()
            : m_firstJointIdx(-1),
              m_secondJointIdx(-1),
              m_endBoneIdx(-1),
              m_firstJointTwistIdx(-1),
              m_secondJointTwistIdx(-1),
              m_hingeAxisLS(hkVector4f::getZero()),
              m_cosineMaxHingeAngle(-1.0f),
              m_cosineMinHingeAngle(1.0f),
              m_unk28(0.0f),
              m_firstJointIkGain(1.0f),
              m_secondJointIkGain(1.0f),
              m_endJointIkGain(1.0f),
              m_endTargetMS(hkVector4f::getZero()),
              m_endTargetRotationMS(hkQuaternionf::getIdentity()),
              m_endBoneOffsetLS(hkVector4f::getZero()),
              m_endBoneRotationOffsetLS(hkQuaternionf::getIdentity()),
              m_enforceEndPosition(true),
              m_enforceEndRotation(false)
        {
        }

        hkInt16 m_firstJointIdx;
        hkInt16 m_secondJointIdx;
        hkInt16 m_endBoneIdx;
        hkInt16 m_firstJointTwistIdx;
        hkInt16 m_secondJointTwistIdx;
        hkVector4f m_hingeAxisLS;
        hkReal m_cosineMaxHingeAngle;
        hkReal m_cosineMinHingeAngle;
        hkReal m_unk28;
        hkReal m_firstJointIkGain;
        hkReal m_secondJointIkGain;
        hkReal m_endJointIkGain;
        hkVector4f m_endTargetMS;
        hkQuaternionf m_endTargetRotationMS;
        hkVector4f m_endBoneOffsetLS;
        hkQuaternionf m_endBoneRotationOffsetLS;
        hkBool m_enforceEndPosition;
        hkBool m_enforceEndRotation;
    };

    static hkBool solve(const Setup& setup, hkaPose& poseInOut);
};

class hkbHandIkDriver : public hkReferencedObject
{
public:
    struct InternalHandData
    {
        hkbHandle currentHandle;
        hkbHandle handle;
        hkTransformf worldFromTarget;
        hkVector4f position;
        hkQuaternionf rotation;
        hkVector4f normal;
        float transformFraction, normalFraction, fadeIn, fadeOut, lastOnFraction;
        hkBool changingHandle;
        void reset()
        {
            worldFromTarget.setIdentity();
            position.setZero();
            rotation.setIdentity();
            normal.setZero();
            handle.clear();
            transformFraction = normalFraction = fadeIn = fadeOut = lastOnFraction = 0.0f;
            changingHandle = false;
        }
    };
    hkArray<InternalHandData> m_internalHandData;
    hkBool m_isSetUp;
    void doHandIk(const hkbContext&, hkbGeneratorOutput&, const CharacterOutputs&, float, bool);
private:
    void resetInternal(const hkbContext&, const hkbHandIkDriverInfo&);
    void computeTargetFromHandle(const hkbContext&, const hkbGeneratorOutput&, const CharacterOutputs&, const hkbHandIkDriverInfo&, const hkbHandIkControlData&, InternalHandData&, float);
    void doArmIKModelSpace(int, float, float, float, const hkVector4f&, const hkQuaternionf&, const hkbHandIkDriverInfo&, hkaPose&);
    void orientHand(int, float, const hkVector4f&, const hkQsTransformf&, const hkbHandIkDriverInfo&, hkaPose&);
};

static_assert(sizeof(hkbHandIkDriver) == 0x28, "Hand IK driver layout");
static_assert(sizeof(hkbHandIkDriver::InternalHandData) == 0xf0, "Runtime hand stride");
static_assert(sizeof(hkbHandIkDriverInfo::Hand) == 0x60, "Configured hand stride");
static_assert(sizeof(hkaPose) == 0x50, "Pose members");
static_assert(offsetof(hkaSkeleton, numFloatSlots) == 0x60, "Skeleton float slot count");
static_assert(offsetof(hkbHandIkControlData, fixup) == 0x51, "Control fix-up flag");
static_assert(offsetof(hkbHandIkDriverInfo::Hand, shoulder) == 0x48, "Hand bone indices");
static_assert(offsetof(hkbCharacterData, handIk) == 0xa0, "Hand IK driver info");
static_assert(offsetof(hkbCharacterSetup, data) == 0x40, "Character data");
static_assert(offsetof(hkbCharacter, setup) == 0x78, "Character setup");
static_assert(offsetof(hkbHandIkDriver::InternalHandData, handle) == 0x30, "Hand target handle");


static __forceinline void fadeValue(float target, float& current, float fadeIn, float fadeOut, float timestep)
{
    const float delta = target - current;
    if (delta > 0.0f)
    {
        if (fadeIn == 0.0f)
            current = target;
        else
            current = hkMath::min2(target, current + timestep / fadeIn);
    }
    else if (delta < 0.0f)
    {
        if (fadeOut == 0.0f)
            current = target;
        else
            current = hkMath::max2(target, current - timestep / fadeOut);
    }
}


// src: PC_PDB_2019 0x14187a670
void hkbHandIkDriver::doHandIk(const hkbContext& context, hkbGeneratorOutput& inOut,
    const CharacterOutputs& characterOutputs, float timestep, bool fixup)
{
    const hkbHandIkDriverInfo* info = context.m_character->setup->data->handIk;
    if (info && inOut.m_tracks->enabled(8))
    {
    hkMonitorStream& monitorStream = *hkMonitorStream__m_instance.getData();
    monitorStream.emitTimer("TtHandIkDriver");
    hkTimeFunctionHelper timer(&monitorStream);
    {
    const int numPoses = inOut.m_tracks->numPoses();
    const int numHands = info->hands.getSize();
    hkStringPtr errorString;
    if (!numPoses || !numHands || !info->isValid(context.m_character->getSkeleton(),errorString))
        return;
    if (!m_isSetUp)
        resetInternal(context,*info);
    const hkaSkeleton& skeleton = *context.m_character->setup->skeleton;
    PoseBuffer buffer(hkaPose::sizeFor(skeleton));
    hkaPose pose(skeleton,reinterpret_cast<hkQsTransformf*>(buffer.data));
    bool initialized = false;
    for (int i=0; i<info->hands.getSize(); ++i)
    {
        const hkbHandIkDriverInfo::Hand& hand = info->hands[i];
        short elbow = hand.elbow, wrist = hand.wrist, shoulder = hand.shoulder;
        if (!hkbGeneratorOutputUtils::isBoneWithinRange(inOut,skeleton,wrist,0) || !hkbGeneratorOutputUtils::isBoneWithinRange(inOut,skeleton,elbow,0) ||
            !hkbGeneratorOutputUtils::isBoneWithinRange(inOut,skeleton,shoulder,0))
            continue;
        InternalHandData& state = m_internalHandData[i];
        hkQuaternionf targetRotationMS = hkQuaternionf::getIdentity();
        hkVector4f targetHandNormalMS = hkVector4f::getZero();
        float transformFraction = 0, normalFraction = 0;
        hkVector4f targetPositionMS = hkVector4f::getZero();
        const int track = 8+i;
        if (inOut.m_tracks->isTrackValid(track))
        {
            const hkbGeneratorOutput::Tracks::ConstTrack handIkTrack = inOut.m_tracks->getTrack(track);
            const hkbHandIkControlData& control = *reinterpret_cast<const hkbHandIkControlData*>(handIkTrack.m_data);
            if (fixup)
            {
                if (control.fixup)
                {
                    if (control.targetHandle && (control.targetHandle->body.val() || control.targetHandle->character) && state.transformFraction == 1)
                    {
                        computeTargetFromHandle(context,inOut,characterOutputs,*info,control,state,timestep);
                        hkTransformf worldFromModel = inOut.m_tracks->getWorldFromModelTransform();
                        hkTransformf modelFromTarget;
                        modelFromTarget.setMulInverseMul(worldFromModel,state.worldFromTarget);
                        targetPositionMS = modelFromTarget.getTranslation();
                        targetRotationMS.set(modelFromTarget.getRotation());
                        transformFraction = state.transformFraction;
                    }
                    if (state.normalFraction == 1)
                    {
                        hkVector4f targetNormal = control.targetNormal;
                        targetNormal.normalizeIfNotZero<3>();
                        targetHandNormalMS.setRotatedInverseDir(inOut.m_tracks->root().m_rotation,targetNormal);
                        normalFraction = state.normalFraction;
                    }
                }
            }
            else
            {
                if (state.lastOnFraction <= handIkTrack.getOnFraction())
                {
                    normalFraction = control.normalFraction;
                    state.fadeIn = control.fadeIn;
                    state.fadeOut = control.fadeOut;
                    if (!control.targetHandle)
                    {
                        hkQsTransformf worldFromTarget;
                        worldFromTarget.m_translation = control.targetPosition;
                        worldFromTarget.m_rotation = control.targetRotation;
                        worldFromTarget.m_scale.setAll(1.0f);
                        if (control.targetPosition(3) > 0)
                        {
                            hkQsTransformf modelFromTarget;
                            modelFromTarget.setMulInverseMul(inOut.m_tracks->root(),worldFromTarget);
                            state.position = modelFromTarget.m_translation;
                            state.rotation = modelFromTarget.m_rotation;
                            transformFraction = control.transformFraction;
                        }
                    }
                    else if (control.targetHandle->body.val() || control.targetHandle->character)
                    {
                        computeTargetFromHandle(context,inOut,characterOutputs,*info,control,state,timestep);
                        hkTransformf modelFromTarget;
                        hkTransformf worldFromModel = inOut.m_tracks->getWorldFromModelTransform();
                        modelFromTarget.setMulInverseMul(worldFromModel,state.worldFromTarget);
                        state.position = modelFromTarget.getTranslation();
                        state.rotation.set(modelFromTarget.getRotation());
                        transformFraction = control.transformFraction;
                    }
                    hkVector4f targetNormal = control.targetNormal;
                    targetNormal.normalizeIfNotZero<3>();
                    state.normal.setRotatedInverseDir(inOut.m_tracks->root().m_rotation,targetNormal);
                }
                state.lastOnFraction = handIkTrack.getOnFraction();
                targetPositionMS = state.position;
                targetRotationMS = state.rotation;
                targetHandNormalMS = state.normal;
            }
        }
        else
        {
            targetPositionMS = state.position;
            targetRotationMS = state.rotation;
            targetHandNormalMS = state.normal;
        }
        if (!fixup)
        {
            const float fadeOut = state.fadeOut;
            const float fadeIn = state.fadeIn;
            fadeValue(transformFraction, state.transformFraction, fadeIn, fadeOut, timestep);
            fadeValue(normalFraction, state.normalFraction, fadeIn, fadeOut, timestep);
            transformFraction = state.transformFraction;
            normalFraction = state.normalFraction;
        }
        if (transformFraction > 0 || normalFraction > 0)
        {
            if (!initialized)
            {
                const int numBones = skeleton.numBones;
                hkQsTransformf* poseLocal = hkaPose_accessUnsyncedPoseLocalSpace(pose).begin();
                hkbGeneratorOutput::Tracks* tracks = inOut.m_tracks;
                hkQsTransformf* posesBegin = tracks->poses();
                const int numWeights = tracks->enabled(2) ? tracks->header(2).count + 1 : 0;
                const float* weights = reinterpret_cast<const float*>(posesBegin+tracks->header(2).count);
                hkbLodUtils::initPoseFromPartialPoseLocal(inOut,&skeleton,
                    *reinterpret_cast<const hkbGeneratorPartitionInfo*>(weights+hkaPose::padded(numWeights)),
                    poseLocal,numBones);
                initialized = true;
            }
            hkQuaternionf shoulderFromShoulderSiblingRotation = hkQuaternionf::getIdentity();
            hkQuaternionf elbowFromElbowSiblingRotation = hkQuaternionf::getIdentity();
            if (hand.shoulderSibling >= 0)
            {
                const hkQsTransformf& shoulderSiblingMS = hkaPose_getSyncedPoseLocalSpace(pose)[hand.shoulderSibling];
                const hkQsTransformf& shoulderMS = hkaPose_getSyncedPoseLocalSpace(pose)[shoulder];
                shoulderFromShoulderSiblingRotation.setInverseMul(shoulderSiblingMS.m_rotation, shoulderMS.m_rotation);
            }
            if (hand.elbowSibling >= 0)
            {
                const hkQsTransformf& elbowSiblingMS = hkaPose_getSyncedPoseLocalSpace(pose)[hand.elbowSibling];
                const hkQsTransformf& elbowMS = hkaPose_getSyncedPoseLocalSpace(pose)[elbow];
                elbowFromElbowSiblingRotation.setInverseMul(elbowSiblingMS.m_rotation, elbowMS.m_rotation);
            }
            if (transformFraction > 0)
            {
                float weight = hkbBlendCurveUtils::evaluateBlendCurve(info->fadeInOutCurve,transformFraction);
                doArmIKModelSpace(i,weight,weight,weight,targetPositionMS,targetRotationMS,*info,pose);
            }
            if (normalFraction > 0)
            {
                float weight = hkbBlendCurveUtils::evaluateBlendCurve(info->fadeInOutCurve,normalFraction);
                orientHand(i,weight,targetHandNormalMS,inOut.m_tracks->root(),*info,pose);
            }
            if (hand.shoulderSibling >= 0)
            {
                hkQuaternionf clavicleFromShoulderSiblingRotation;
                clavicleFromShoulderSiblingRotation.setMulInverse(hkaPose_getSyncedPoseLocalSpace(pose)[shoulder].m_rotation,shoulderFromShoulderSiblingRotation);
                hkaPose_accessSyncedPoseLocalSpace(pose)[hand.shoulderSibling].m_rotation = clavicleFromShoulderSiblingRotation;
            }
            if (hand.elbowSibling >= 0)
            {
                hkQuaternionf shoulderFromElbowSiblingRotation;
                shoulderFromElbowSiblingRotation.setMulInverse(hkaPose_getSyncedPoseLocalSpace(pose)[elbow].m_rotation,elbowFromElbowSiblingRotation);
                hkaPose_accessSyncedPoseLocalSpace(pose)[hand.elbowSibling].m_rotation = shoulderFromElbowSiblingRotation;
            }
            hkString::memCpy(inOut.m_tracks->poses(),hkaPose_getSyncedPoseLocalSpace(pose).begin(),numPoses*sizeof(hkQsTransformf));
            hkbGeneratorOutput_setPoseLocalDense(&inOut);
        }
        else if (!fixup)
        {
            state.worldFromTarget.setIdentity();
            state.position.setZero();
            state.rotation.setIdentity();
            state.normal.setZero();
            state.handle.clear();
            state.transformFraction = 0.0f;
            state.normalFraction = 0.0f;
            state.fadeIn = 0.0f;
            state.fadeOut = 0.0f;
            state.lastOnFraction = 0.0f;
            state.changingHandle = false;
        }
    }
    }
    }
}

// @f4-second-body 0x14187b800
void hkbHandIkDriver::doArmIKModelSpace(int handIndex, float firstJointIkGain, float secondJointIkGain, float endJointIkGain,
    const hkVector4f& targetPositionMS, const hkQuaternionf& targetRotationMS, const hkbHandIkDriverInfo& info, hkaPose& pose)
{
    const hkbHandIkDriverInfo::Hand& hand = info.hands[handIndex];
    hkaTwoJointsIkSolver::Setup setup;
    setup.m_firstJointIdx = hand.shoulder;
    setup.m_secondJointIdx = hand.elbow;
    setup.m_endBoneIdx = hand.wrist;
    setup.m_hingeAxisLS = hand.elbowAxis;
    setup.m_firstJointIkGain = firstJointIkGain;
    setup.m_secondJointIkGain = secondJointIkGain;
    setup.m_endJointIkGain = endJointIkGain;
    setup.m_endTargetMS = targetPositionMS;
    setup.m_endTargetRotationMS = targetRotationMS;
    setup.m_cosineMaxHingeAngle = hkMath::cos(hand.maxElbowAngleDegrees * 0.01745329238474369f);
    setup.m_cosineMinHingeAngle = hkMath::cos(hand.minElbowAngleDegrees * 0.01745329238474369f);
    setup.m_endBoneOffsetLS = hand.handOffset;
    setup.m_endBoneRotationOffsetLS = hand.handOrientationOffset;
    setup.m_enforceEndPosition = hand.enforceEndPosition;
    setup.m_enforceEndRotation = hand.enforceEndRotation;
    setup.m_endBoneRotationOffsetLS.normalize();
    setup.m_endTargetRotationMS.normalize();

    const InternalHandData& handData = m_internalHandData[handIndex];
    if (handData.currentHandle.valid() &&
        handData.currentHandle.character &&
        handData.currentHandle.bone >= 0)
    {
        hkQsTransformf endBoneMS = pose.getBoneModelSpace(setup.m_endBoneIdx);
        hkTransformf frameFromRoot;
        handData.currentHandle.frame->getTransformToRoot(frameFromRoot);
        hkQsTransformf frameFromRootQs;
        frameFromRootQs.setFromTransformNoScale(frameFromRoot);
        hkQsTransformf handleBoneMS = pose.getBoneModelSpace(handData.currentHandle.bone);
        hkQsTransformf frameMS;
        frameMS.setMul(handleBoneMS, frameFromRootQs);
        hkQsTransformf endBoneFromFrame;
        endBoneFromFrame.setMulInverseMul(endBoneMS, frameMS);

        hkQsTransformf offsetLS(hkQsTransformf::IDENTITY);
        offsetLS.m_translation = setup.m_endBoneOffsetLS;
        offsetLS.m_rotation = setup.m_endBoneRotationOffsetLS;
        hkQsTransformf combined;
        combined.setMul(endBoneFromFrame, offsetLS);
        setup.m_endBoneOffsetLS = combined.m_translation;
        setup.m_endBoneRotationOffsetLS = combined.m_rotation;
    }

    hkaTwoJointsIkSolver::solve(setup, pose);
}
