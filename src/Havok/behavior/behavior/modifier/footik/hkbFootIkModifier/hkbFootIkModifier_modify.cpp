#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkbContext.h"
#include "shared/hkbEventProperty.h"
class hkbGeneratorOutput;

// src: PC_PDB_2019 0x141ed9570


// ---- callees (kept by address, real names from the symbol map) ----
class hkaPose;
class hkaFootPlacementIkSolver;
class hkbFootIkModifier;
class hkaSkeleton;
class hkaRaycastInterface;

void hkVector4f_setRotatedDir_hkQuaternionf(hkVector4f* result, const hkQuaternionf& quaternion, const hkVector4f& direction);   // hkVector4f::setRotatedDir
void hkVector4f_setRotatedInverseDir_hkQuaternionf(hkVector4f* result, const hkQuaternionf& quaternion, const hkVector4f& direction);   // hkVector4f::setRotatedInverseDir
void hkVector4f_setTransformedPos_hkQsTransformf(hkVector4f* result, const hkQsTransformf& transform, const hkVector4f& position);   // hkVector4f::setTransformedPos
void hkaFootPlacementIkSolver_doFootPlacement(hkaFootPlacementIkSolver* solver, const void* input, void* output, hkaPose* pose);   // hkaFootPlacementIkSolver::doFootPlacement
const hkVector4f& hkbContext_getWorldUpWS(const hkbContext* context);   // hkbContext::getWorldUpWS
class hkbCharacter;
class hkbSpatialQueryInterface;
hkbSpatialQueryInterface* hkbCharacter_getSpatialQueryInterface(hkbCharacter* character);   // hkbCharacter::getSpatialQueryInterface
void hkbLodUtils_initPoseFromPartialPoseLocal(hkbGeneratorOutput* output, const hkaSkeleton* skeleton, const void* partitionInfo, hkQsTransformf* pose, int numBones);   // hkbLodUtils::initPoseFromPartialPoseLocal
const hkArray<hkQsTransformf>& hkaPose_getSyncedPoseLocalSpace(const hkaPose* pose);   // hkaPose::getSyncedPoseLocalSpace
hkQsTransformf& hkaPose_accessBoneLocalSpace(hkaPose* pose, int boneIndex);   // hkaPose::accessBoneLocalSpace
hkArray<hkQsTransformf>& hkaPose_accessUnsyncedPoseLocalSpace(hkaPose* pose);   // hkaPose::accessUnsyncedPoseLocalSpace
const hkQsTransformf& hkaPose_calculateBoneModelSpace(const hkaPose* pose, int boneIndex);   // hkaPose::calculateBoneModelSpace
void hkbFootIkModifier_setup(hkbFootIkModifier* modifier, const hkbContext* context, const hkaSkeleton* skeleton);   // hkbFootIkModifier::setup
void hkbFootIkModifier_adjustHipOrientation(hkbFootIkModifier* modifier, const hkbContext& context, hkbGeneratorOutput& output, hkaPose& pose, const hkVector4f& upVector, float gain);   // hkbFootIkModifier::adjustHipOrientation
void hkbFootIkModifier_alignWorldFromModelUpWithGroundNormal(hkbFootIkModifier* modifier, const hkbContext& context, const hkVector4f& upVector, hkbGeneratorOutput& output, float gain);   // hkbFootIkModifier::alignWorldFromModelUpWithGroundNormal

// ---- Havok behavior types (layouts: PDB 1.10.155) ----

class hkbEventPayload;


class hkaRaycastInterface
{
public:
    virtual ~hkaRaycastInterface();
    virtual hkBool castRay(const hkVector4f& fromWS, const hkVector4f& toWS, hkReal& hitFractionOut, hkVector4f& normalWSOut);
    virtual hkBool castRay(const hkVector4f& fromWS, const hkVector4f& toWS, hkUint32 collisionFilterInfo, hkReal& hitFractionOut, hkVector4f& normalWSOut);
};

class hkbSpatialQueryInterface : public hkaRaycastInterface
{
public:
    virtual void getNearbyRigidBodies(const hkVector4f& point, hkReal radius, hkUint32 collisionFilterInfo, hkArray<hkReferencedObject*, hkContainerHeapAllocator>& rigidBodies);
    virtual void lock();
    virtual void unlock();
};

class hkbCharacterData
{
public:
    char m_referencedObjectAndControllerSetup[0x40];
    hkVector4f m_modelUpMS;   // 0x40
};

class hkbCharacterSetup
{
public:
    char m_referencedObjectAndBindings[0x20];
    const hkaSkeleton* m_animationSkeleton;    // 0x20
    char m_otherBindings[0x18];
    hkRefPtr<const hkbCharacterData> m_data;   // 0x40
};

class hkbCharacter
{
public:
    hkbSpatialQueryInterface* getSpatialQueryInterface() const;

    char m_referencedObjectToDrivers[0x78];
    hkRefPtr<hkbCharacterSetup> m_setup;   // 0x78
};

struct TrackMasterHeader
{
    int m_numBytes;
    int m_numTracks;
    char m_unused[8];
};

struct TrackHeader
{
    short m_capacity;
    short m_numData;
    short m_dataOffset;
    short m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags;
    signed char m_type;
};

// src: PC_PDB_2019 hkbGeneratorOutput and projectanarchy_2013 Behavior/Generator/hkbGeneratorOutput.h (ConstTrack)
class hkbGeneratorPartitionInfo;
class hkbGeneratorOutput
{
public:
    struct Tracks;
    class ConstTrack
    {
    public:
        __forceinline ConstTrack(TrackHeader* header, float* data)
            : m_header(header),
              m_data(data)
        {
        }

        __forceinline const hkQsTransformf* getDataQsTransform() const
        {
            return reinterpret_cast<hkQsTransformf*>(m_data);
        }

        __forceinline int getNumData() const
        {
            return m_header->m_numData;
        }

        TrackHeader* m_header;
        float* m_data;
    };

    Tracks* m_tracks;
    bool m_deleteTracks;
    __forceinline ConstTrack getTrack(int trackId) const;
    __forceinline bool trackExists(int trackId) const;
    __forceinline bool isValid(int trackId) const;
    __forceinline int getNumPoseLocal() const;
    __forceinline int getNumBoneWeights() const;
    __forceinline const float* getBoneWeights() const;
    __forceinline const hkbGeneratorPartitionInfo& getPartitionInfo() const;
};

// hkbGeneratorOutput::Tracks (0x20)
struct hkbGeneratorOutput::Tracks
{
    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];
};

__forceinline hkbGeneratorOutput::ConstTrack hkbGeneratorOutput::getTrack(int trackId) const
{
    TrackHeader* header = &(m_tracks->m_trackHeaders[trackId]);
    float* data = reinterpret_cast<float*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
    return ConstTrack(header, data);
}

// src: projectanarchy_2013 Behavior/Generator/hkbGeneratorOutput.inl (trackExists, isValid, getNumPoseLocal,
// getNumBoneWeights, getBoneWeights, getPartitionInfo); the 0x10 track flag test is the game's trackExists.
__forceinline bool hkbGeneratorOutput::trackExists(int trackId) const
{
    return m_tracks->m_masterHeader.m_numTracks > trackId && !(m_tracks->m_trackHeaders[trackId].m_flags & 0x10);
}

__forceinline bool hkbGeneratorOutput::isValid(int trackId) const
{
    if (trackExists(trackId))
    {
        return (m_tracks->m_trackHeaders[trackId].m_onFraction > 0.0f);
    }
    return false;
}

__forceinline int hkbGeneratorOutput::getNumPoseLocal() const
{
    if (trackExists(2))
    {
        return m_tracks->m_trackHeaders[2].m_numData;
    }
    return 0;
}

__forceinline int hkbGeneratorOutput::getNumBoneWeights() const
{
    if (trackExists(2))
    {
        return m_tracks->m_trackHeaders[2].m_numData + 1;
    }
    return 0;
}

// src: projectanarchy_2013 Behavior/Generator/hkbGeneratorOutput.h, hkbGeneratorOutput.inl (ConstTrack, getTrack)
__forceinline const float* hkbGeneratorOutput::getBoneWeights() const
{
    const hkbGeneratorOutput::ConstTrack trackInfo = getTrack(2);
    return reinterpret_cast<const float*>(trackInfo.getDataQsTransform() + trackInfo.getNumData());
}


// src: projectanarchy_2013 Common/Base/Container/BitField/hkBitField.h, hkBitField.inl (adapted for read-only external words)
class hkBitField
{
public:
    __forceinline hkBitField(const hkUint32* ptr, int numBits)
        : m_words(ptr, (numBits + 31) >> 5, (numBits + 31) >> 5),
          m_numBits(numBits)
    {
    }

    inline ~hkBitField()
    {
    }

    __forceinline int get(int index) const
    {
        int arrayIndex = index >> 5;
        return ((m_words[arrayIndex] >> (index & 0x1f)) & 1);
    }

    hkArray<const hkUint32> m_words;
    int m_numBits;
};

// src: projectanarchy_2013 Behavior/Generator/hkbGeneratorPartitionInfo.h, hkbGeneratorPartitionInfo.inl
class hkbGeneratorPartitionInfo
{
public:
    enum
    {
        MAX_NUM_PARTITIONS = 32,
        MAX_NUM_BONES = 256,
    };

    hkUint32 m_boneMask[(MAX_NUM_BONES + 31) / 32];
    hkUint32 m_partitionMask[(MAX_NUM_PARTITIONS + 31) / 32];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;

    __forceinline bool hasPartitions() const
    {
        return m_numMaxPartitions > 0;
    }

    __forceinline bool hasBoneIndex(const hkInt16 boneIndex) const
    {
        const hkBitField boneMaskBitfield(m_boneMask, MAX_NUM_BONES);
        return (!hasPartitions()) || (boneMaskBitfield.get(boneIndex) & 0x1);
    }

    __forceinline bool hasRootBone() const
    {
        return hasBoneIndex(0);
    }
};

__forceinline const hkbGeneratorPartitionInfo& hkbGeneratorOutput::getPartitionInfo() const
{
    return *reinterpret_cast<const hkbGeneratorPartitionInfo*>((getBoneWeights() + HK_NEXT_MULTIPLE_OF(4, getNumBoneWeights())));
}

struct hkbFootIkGains
{
    float m_onOffGain;
    float m_groundAscendingGain;
    float m_groundDescendingGain;
    float m_footPlantedGain;
    float m_footRaisedGain;
    float m_footLockingGain;
    float m_worldFromModelFeedbackGain;
    float m_errorUpDownBias;
    float m_alignWorldFromModelGain;
    float m_hipOrientationGain;
    float m_maxKneeAngleDifference;
    float m_ankleOrientationGain;
};

class hkaSkeleton
{
public:
    char m_referencedObject[0x10];
    hkStringPtr m_name;   // 0x10
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;   // 0x18
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_bones;   // 0x28
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;   // 0x58
};

struct Setup
{
    const hkaSkeleton* m_skeleton;
    short m_hipIndex;
    short m_kneeIndex;
    short m_ankleIndex;
    hkVector4f m_kneeAxisLS;
    hkVector4f m_footEndLS;
    hkVector4f m_worldUpDirectionWS;
    hkVector4f m_modelUpDirectionMS;
    float m_originalGroundHeightMS;
    float m_footPlantedAnkleHeightMS;
    float m_footRaisedAnkleHeightMS;
    float m_maxAnkleHeightMS;
    float m_minAnkleHeightMS;
    float m_cosineMaxKneeAngle;
    float m_cosineMinKneeAngle;
    float m_raycastDistanceUp;
    float m_raycastDistanceDown;
    bool m_useFootLocking;
};

class hkaFootPlacementIkSolver : public hkReferencedObject
{
public:
    struct Input
    {
        Input();
        hkQsTransformf m_originalAnkleTransformMS;
        hkQsTransformf m_worldFromModel;
        bool m_footPlacementOn;
        hkaRaycastInterface* m_raycastInterface;
        float m_onOffGain;
        float m_groundAscendingGain;
        float m_groundDescendingGain;
        float m_footPlantedGain;
        float m_footRaisedGain;
        float m_footLockingGain;
        float m_maxKneeAngleDifference;
        unsigned int m_collisionFilterInfo;
        bool m_useCollisionFilterInfo;
        hkBool m_keepSourceFootEndAboveGround;
    };

    struct Output
    {
        hkVector4f m_groundNormal;
        float m_verticalError;
        hkVector4f m_targetProjectedPositionWS;
        bool m_hitSomething;
    };

    Setup m_setup;
};

class hkaPose
{
public:
    // src: hk2014_1_0_r1 Animation/Animation/Rig/hkaPose.inl hkaPose::hkaPose(const hkaSkeleton*)
    __forceinline hkaPose(const hkaSkeleton* skeleton)
        : m_skeleton(skeleton), m_modelInSync(false), m_localInSync(false)
    {
        const int numBones = m_skeleton->m_bones.getSize();
        const int numBonesRoundedUp = HK_NEXT_MULTIPLE_OF(4, numBones);

        m_modelPose.reserveExactly(numBonesRoundedUp);
        m_localPose.reserveExactly(numBonesRoundedUp);
        m_boneFlags.reserveExactly(numBonesRoundedUp);
        m_modelPose.setSize(numBones);
        m_localPose.setSize(numBones);
        m_boneFlags.setSize(numBones);

        const int numSlots = m_skeleton->m_floatSlots.getSize();
        const int numSlotsRoundedUp = HK_NEXT_MULTIPLE_OF(4, numSlots);
        m_floatSlotValues.reserveExactly(numSlotsRoundedUp);
        m_floatSlotValues.setSize(numSlots, hkReal(0));
    }

    ~hkaPose();

    // src: hk2014_1_0_r1 Animation/Animation/Rig/hkaPose.inl hkaPose::getBoneModelSpace (F_BONE_MODEL_DIRTY = 0x2)
    __forceinline const hkQsTransformf& getBoneModelSpace(int boneIdx) const
    {
        if (!(m_boneFlags[boneIdx] & 0x2))
        {
            return m_modelPose[boneIdx];
        }
        else
        {
            return hkaPose_calculateBoneModelSpace(this, boneIdx);
        }
    }

    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf> m_localPose;
    hkArray<hkQsTransformf> m_modelPose;
    hkArray<hkUint32> m_boneFlags;
    hkBool m_modelInSync;
    hkBool m_localInSync;
    hkArray<hkReal> m_floatSlotValues;
};

// src: PC_PDB_2019 hkbFootIkModifier base and first member offset
class hkbModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut) = 0;
    char m_modifierFields[0x58 - sizeof(void*)];
};

class hkbFootIkModifier : public hkbModifier
{
public:
    struct Leg
    {
        hkQsTransformf m_originalAnkleTransformMS;
        hkVector4f m_kneeAxisLS;
        hkVector4f m_footEndLS;
        hkbEventProperty m_ungroundedEvent;
        float m_footPlantedAnkleHeightMS;
        float m_footRaisedAnkleHeightMS;
        float m_maxAnkleHeightMS;
        float m_minAnkleHeightMS;
        float m_maxKneeAngleDegrees;
        float m_minKneeAngleDegrees;
        float m_verticalError;
        short m_hipIndex;
        short m_kneeIndex;
        short m_ankleIndex;
        hkBool m_hitSomething;
        hkBool m_isPlantedMS;
        hkBool m_isOriginalAnkleTransformMSSet;
    };

    struct InternalLegData
    {
        hkVector4f m_groundPosition;
        hkaFootPlacementIkSolver* m_footIkSolver;
    };

    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);

    hkbFootIkGains m_gains;   // 0x58
    hkArray<Leg> m_legs;   // 0x88
    float m_raycastDistanceUp;   // 0x98
    float m_raycastDistanceDown;   // 0x9c
    float m_originalGroundHeightMS;   // 0xa0
    float m_errorOut;   // 0xa4
    float m_verticalOffset;   // 0xa8
    unsigned int m_collisionFilterInfo;   // 0xac
    float m_forwardAlignFraction;   // 0xb0
    float m_sidewaysAlignFraction;   // 0xb4
    float m_sidewaysSampleWidth;   // 0xb8
    hkBool m_useTrackData;   // 0xbc
    hkBool m_lockFeetWhenPlanted;   // 0xbd
    hkBool m_useCharacterUpVector;   // 0xbe
    hkBool m_keepSourceFootEndAboveGround;   // 0xbf
    signed char m_alignMode;   // 0xc0
    char m_alignPad[7];
    hkArray<InternalLegData> m_internalLegData;   // 0xc8
    float m_prevIsFootIkEnabled;   // 0xd8
    hkBool m_isSetUp;   // 0xdc
    hkBool m_isGroundPositionValid;   // 0xdd
};

// src: hk2014_1_0_r1 Common/Base/Monitor/hkMonitorStream.h (getInstancePtr, getInstance, getEnd, getCapacityMinus16,
// memoryAvailable, setEnd, Command, TimerCommand::setTime) and hkMonitorStream.inl:188-223 (HK_TIMER_INTERN,
// HK_TIMER_BEGIN, HK_TIMER_END); subset, as in our verified 0x14151f5f0.
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;   // src: kit symbol map 0x145b02f18

class hkMonitorStream
{
public:
    static hkMonitorStream* getInstancePtr()
    {
        return hkMonitorStream__m_instance.getData();
    }

    static hkMonitorStream& getInstance()
    {
        return *getInstancePtr();
    }

    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable()
    {
        return getEnd() < getCapacityMinus16();
    }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    typedef hkUint32 TimerValue;

    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public hkMonitorStream::Command
    {
        TimerValue m_time0;
        TimerValue m_time1;
        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };
};

#define HK_TIMER_INTERN( STREAM, NAME, COMMAND, OBJECT ) { if ( (STREAM).memoryAvailable() ) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND "t" NAME; h->setTime(); (STREAM).setEnd( (char*)(h+1) ); } }
#define HK_TIMER_BEGIN( NAME, OBJECT ) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, NAME, "T", OBJECT ); }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN( mStream, "", "E", HK_NULL ); }

void hkbFootIkModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    hkbSpatialQueryInterface* spatialQuery = context.m_character->getSpatialQueryInterface();
    int numData = inOut.getNumPoseLocal();
    if (m_legs.getSize() == 0 || spatialQuery == 0 || numData == 0)
        return;

    HK_TIMER_BEGIN("FootIkModifier", HK_NULL);

    const hkbGeneratorPartitionInfo& partitionInfo = inOut.getPartitionInfo();

    for (int legIndex = 0; legIndex < m_legs.getSize(); ++legIndex)
    {
        const Leg& leg = m_legs.begin()[legIndex];
        const short ankleIndex = leg.m_ankleIndex;
        const short kneeIndex = leg.m_kneeIndex;
        const short hipIndex = leg.m_hipIndex;

        if (!partitionInfo.hasRootBone() || ankleIndex < 0 || kneeIndex < 0 || hipIndex < 0 ||
            !partitionInfo.hasBoneIndex(ankleIndex) || !partitionInfo.hasBoneIndex(kneeIndex) || !partitionInfo.hasBoneIndex(hipIndex))
        {
            return;
        }
    }

    bool footIkEnabled = false;
    hkbFootIkGains* gains;
    float onFraction;
    if (inOut.isValid(20) && m_useTrackData == true)
    {
        const hkbGeneratorOutput::ConstTrack track = inOut.getTrack(20);
        onFraction = track.m_header->m_onFraction;
        gains = (hkbFootIkGains*)track.m_data;
    }
    else
    {
        onFraction = m_useTrackData ? 0.0f : 1.0f;
        gains = &m_gains;
    }

    if (onFraction == 1.0f)
        footIkEnabled = true;
    else if (onFraction != 0.0f)
    {
        if ((onFraction - m_prevIsFootIkEnabled) > 0.0f)
            footIkEnabled = true;
    }
    m_prevIsFootIkEnabled = onFraction;

    const hkaSkeleton* skeleton = context.m_character->m_setup->m_animationSkeleton;
    if (!m_isSetUp)
        hkbFootIkModifier_setup(this, &context, skeleton);

    hkaPose pose(skeleton);

    hkbLodUtils_initPoseFromPartialPoseLocal(&inOut, skeleton, &partitionInfo, hkaPose_accessUnsyncedPoseLocalSpace(&pose).begin(), skeleton->m_bones.getSize());

    float maxVerticalError = m_legs.begin()[0].m_verticalError;
    float minVerticalError = maxVerticalError;

    hkVector4f upVector;
    if (m_useCharacterUpVector)
        hkVector4f_setRotatedDir_hkQuaternionf(&upVector,
                      *(hkQuaternionf*)((char*)inOut.m_tracks->m_trackHeaders + inOut.m_tracks->m_trackHeaders[0].m_dataOffset),
                      context.m_character->m_setup->m_data->m_modelUpMS);
    else
        upVector = hkbContext_getWorldUpWS(&context);

    {
    hkVector4f upVectorMS;
    hkVector4f_setRotatedInverseDir_hkQuaternionf(&upVectorMS,
                  *(hkQuaternionf*)((char*)inOut.m_tracks->m_trackHeaders + inOut.m_tracks->m_trackHeaders[0].m_dataOffset),
                  upVector);

    hkVector4f verticalOffset;
    verticalOffset.setAll(m_verticalOffset);
    hkaPose_accessBoneLocalSpace(&pose, 0).m_translation.addMul(upVectorMS, verticalOffset);
    }

    for (int i = 0; i < m_legs.getSize(); ++i)
    {
        const InternalLegData& legData = m_internalLegData[i];
        const float& offset = m_verticalOffset;
        legData.m_footIkSolver->m_setup.m_maxAnkleHeightMS += offset;
        legData.m_footIkSolver->m_setup.m_minAnkleHeightMS += offset;
        legData.m_footIkSolver->m_setup.m_originalGroundHeightMS += offset;
    }

    for (int i = 1; i < m_internalLegData.getSize(); ++i)
    {
        minVerticalError = hkMath::min2(m_legs[i].m_verticalError, minVerticalError);
        maxVerticalError = hkMath::max2(m_legs[i].m_verticalError, maxVerticalError);
    }

    float errorOut = (1.0f - gains->m_errorUpDownBias) * maxVerticalError + gains->m_errorUpDownBias * minVerticalError;
    m_errorOut = errorOut;

    if (gains->m_worldFromModelFeedbackGain > 0.0f)
    {
        hkQsTransformf& worldFromModel = *(hkQsTransformf*)((char*)inOut.m_tracks + inOut.m_tracks->m_trackHeaders[0].m_dataOffset);
        hkVector4f feedback;
        feedback.setAll(gains->m_worldFromModelFeedbackGain * errorOut);
        worldFromModel.m_translation.addMul(feedback, upVector);
    }

    if (m_legs.getSize() > 2 && m_isGroundPositionValid)
        hkbFootIkModifier_alignWorldFromModelUpWithGroundNormal(this, context, upVector, inOut, gains->m_alignWorldFromModelGain);

    if (m_useCharacterUpVector)
        hkVector4f_setRotatedDir_hkQuaternionf(&upVector,
                      *(hkQuaternionf*)((char*)inOut.m_tracks->m_trackHeaders + inOut.m_tracks->m_trackHeaders[0].m_dataOffset),
                      context.m_character->m_setup->m_data->m_modelUpMS);

    for (int i = 0; i < m_legs.getSize(); ++i)
    {
        if (!m_legs.begin()[i].m_isOriginalAnkleTransformMSSet)
        {
            m_legs.begin()[i].m_originalAnkleTransformMS = pose.getBoneModelSpace(m_legs.begin()[i].m_ankleIndex);
        }
    }

    hkbFootIkModifier_adjustHipOrientation(this, context, inOut, pose, upVector, gains->m_hipOrientationGain);

    hkaFootPlacementIkSolver::Input footPlacementInput;
    hkaFootPlacementIkSolver::Output footPlacementOutput;

    footPlacementInput.m_raycastInterface = spatialQuery;
    footPlacementInput.m_worldFromModel = *(hkQsTransformf*)((char*)&inOut.m_tracks->m_masterHeader + inOut.m_tracks->m_trackHeaders[0].m_dataOffset);
    footPlacementInput.m_groundAscendingGain = gains->m_groundAscendingGain;
    footPlacementInput.m_groundDescendingGain = gains->m_groundDescendingGain;
    footPlacementInput.m_footPlantedGain = gains->m_footPlantedGain;
    footPlacementInput.m_footRaisedGain = gains->m_footRaisedGain;
    footPlacementInput.m_footLockingGain = gains->m_footLockingGain;
    footPlacementInput.m_onOffGain = gains->m_onOffGain;
    footPlacementInput.m_footPlacementOn = footIkEnabled;
    footPlacementInput.m_useCollisionFilterInfo = true;
    footPlacementInput.m_collisionFilterInfo = m_collisionFilterInfo;
    footPlacementInput.m_keepSourceFootEndAboveGround = m_keepSourceFootEndAboveGround;

    for (int i = 0; i < m_legs.getSize(); ++i)
    {
        Leg& currentLeg = m_legs.begin()[i];
        InternalLegData& internalLeg = m_internalLegData[i];
        footPlacementInput.m_originalAnkleTransformMS = currentLeg.m_originalAnkleTransformMS;
        internalLeg.m_footIkSolver->m_setup.m_worldUpDirectionWS = upVector;
        spatialQuery->lock();
        hkaFootPlacementIkSolver_doFootPlacement(internalLeg.m_footIkSolver, &footPlacementInput, &footPlacementOutput, &pose);
        spatialQuery->unlock();
        const float verticalError = footPlacementOutput.m_verticalError;
        currentLeg.m_verticalError = verticalError;
        currentLeg.m_hitSomething = footPlacementOutput.m_hitSomething;
        if (footPlacementOutput.m_hitSomething)
            currentLeg.m_verticalError = verticalError + m_verticalOffset;
        const hkVector4f& ankleInModel = footPlacementInput.m_originalAnkleTransformMS.m_translation;
        const hkVector4f& modelUp = internalLeg.m_footIkSolver->m_setup.m_modelUpDirectionMS;
        currentLeg.m_isPlantedMS = modelUp.dot<3>(ankleInModel).getReal() < currentLeg.m_footPlantedAnkleHeightMS;
        currentLeg.m_isOriginalAnkleTransformMSSet = false;
        if (gains->m_alignWorldFromModelGain > 0.0f)
        {
            internalLeg.m_groundPosition = pose.getBoneModelSpace(currentLeg.m_ankleIndex).m_translation;
            hkVector4f_setTransformedPos_hkQsTransformf(&internalLeg.m_groundPosition,
                          *(hkQsTransformf*)((char*)inOut.m_tracks + inOut.m_tracks->m_trackHeaders[0].m_dataOffset),
                          internalLeg.m_groundPosition);
            hkVector4f& groundPosition = internalLeg.m_groundPosition;
            groundPosition.setSubMul(internalLeg.m_groundPosition, upVector, internalLeg.m_groundPosition.dot<3>(upVector));
            const hkQsTransformf& worldFromModel = *(const hkQsTransformf*)((const char*)inOut.m_tracks + inOut.m_tracks->m_trackHeaders[0].m_dataOffset);
            const float height = worldFromModel.m_translation.dot<3>(upVector).getReal() + currentLeg.m_verticalError;
            hkVector4f heightVector;
            heightVector.setAll(height);
            groundPosition.addMul(heightVector, upVector);
            m_isGroundPositionValid = true;
        }
    }

    for (int i = 0; i < m_legs.getSize(); ++i)
    {
        const InternalLegData& legData = m_internalLegData[i];
        legData.m_footIkSolver->m_setup.m_maxAnkleHeightMS -= m_verticalOffset;
        legData.m_footIkSolver->m_setup.m_minAnkleHeightMS -= m_verticalOffset;
        legData.m_footIkSolver->m_setup.m_originalGroundHeightMS -= m_verticalOffset;
    }

    const TrackHeader& poseTrack = inOut.m_tracks->m_trackHeaders[2];
    const hkQsTransformf* trackData = (const hkQsTransformf*)((const char*)inOut.m_tracks + poseTrack.m_dataOffset);
    const float* boneWeights = (const float*)(trackData + poseTrack.m_numData);
    short numPassed = 0;
    for (short boneIndex = 0; boneIndex < hkaPose_getSyncedPoseLocalSpace(&pose).getSize() && numPassed < numData; ++boneIndex)
    {
        if (!partitionInfo.hasBoneIndex(boneIndex))
            continue;
        if (boneWeights[boneIndex] > 0.0f)
        {
            const hkQsTransformf& transform = hkaPose_getSyncedPoseLocalSpace(&pose)[boneIndex];
            hkQsTransformf* destination = (hkQsTransformf*)((char*)inOut.m_tracks + inOut.m_tracks->m_trackHeaders[2].m_dataOffset);
            destination[boneIndex] = transform;
        }
        ++numPassed;
    }

    HK_TIMER_END();
}
