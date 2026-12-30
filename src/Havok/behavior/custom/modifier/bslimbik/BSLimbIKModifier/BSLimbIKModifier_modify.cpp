#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_piOver2 hkMath_hkSse_piOver2
#include "hkPlanarPrelude.h"
#include "hkbGeneratorOutput.h"
#include "hkbContext.h"
#include "havok_base.h"
#include "shared/hkbGeneratorPartitionInfo.h"

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

class hkMonitorStream {
public:
    struct TimerCommand {
        const char* m_commandAndMonitor;
        unsigned m_time0, m_time1;
        __forceinline void setTime() { m_time0 = static_cast<unsigned>(__rdtsc()); }
    };
    static __forceinline hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }
    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

private:
    hkPadSpu<char*> m_start, m_end, m_capacity, m_capacityMinus16;
};
#define TIMER_INTERN(NAME) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); mStream.setEnd((char*)(h + 1)); } }

template <typename T> class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }
    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true) {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    __forceinline T* data() { return this->begin(); }
    __forceinline T* element(int index) { return data() + index; }
    __forceinline T& access(int index) { return *element(index); }
    __forceinline const T& get(int index) { return access(index); }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<hkFloat32> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;

    __forceinline const hkArray<hkaBone>& getBones() const { return m_bones; }
    __forceinline int getNumBones() const { return getBones().getSize(); }
    __forceinline int getNumFloatSlots() const { return getFloatSlots().getSize(); }
    __forceinline const hkArray<hkStringPtr>& getFloatSlots() const { return m_floatSlots; }
};

class hkaSkeletonUtils {
public:
    static hkBool __cdecl getBoneChain(const hkaSkeleton& skeleton, hkInt16 startBone, hkInt16 endBone,
                                       hkArray<hkInt16>& bonesOut);
};

class hkaPose {
public:
    typedef hkUint32 hkaPoseFlag;
    enum { F_BONE_LOCAL_DIRTY = 0x1, F_BONE_MODEL_DIRTY = 0x2 };

    __forceinline static int getRequiredMemorySize(const hkaSkeleton* skeleton)
    {
        const int numBonesRoundedUp = (skeleton->getNumBones() + 3) & ~3;
        const int floatSizeRoundedUp = (skeleton->getNumFloatSlots() + 3) & ~3;
        const int totalSize = numBonesRoundedUp * (2 * static_cast<int>(sizeof(hkQsTransformf)) + static_cast<int>(sizeof(hkaPoseFlag))) +
                              floatSizeRoundedUp * static_cast<int>(sizeof(hkFloat32));
        return totalSize;
    }

    __forceinline hkaPose(const hkaSkeleton* skeleton, void* preallocatedMemory)
        : m_skeleton(skeleton),
          m_localPose(reinterpret_cast<hkQsTransformf*>(preallocatedMemory), skeleton->getNumBones(),
                      skeleton->getNumBones()),
          m_modelPose(reinterpret_cast<hkQsTransformf*>(preallocatedMemory) + skeleton->getNumBones(), skeleton->getNumBones(),
                      skeleton->getNumBones()),
          m_boneFlags(reinterpret_cast<hkaPoseFlag*>(m_modelPose.begin() + skeleton->getNumBones()),
                      skeleton->getNumBones(), skeleton->getNumBones()),
          m_modelInSync(false),
          m_localInSync(false),
          m_floatSlotValues(reinterpret_cast<hkFloat32*>(m_boneFlags.begin() + skeleton->getNumBones()),
                            skeleton->getNumFloatSlots(),
                            (skeleton->getNumFloatSlots() + 3) & ~3)
    {
    }
    ~hkaPose();

    __forceinline hkaPoseFlag& flags(int bone) const { return m_boneFlags[bone]; }
    __forceinline int isFlagOn(int boneIdx, hkaPoseFlag enumToCheck) const
    {
        return flags(boneIdx) & enumToCheck;
    }
    __forceinline void clearFlag(int boneIdx, hkaPoseFlag enumToCheck) const
    {
        flags(boneIdx) &= static_cast<hkaPoseFlag>(~enumToCheck);
    }

    __forceinline const hkQsTransformf& getBoneModelSpace(int boneIdx) const
    {
        if (!isFlagOn(boneIdx, F_BONE_MODEL_DIRTY)) {
            return m_modelPose[boneIdx];
        } else {
            return calculateBoneModelSpace(boneIdx);
        }
    }

    __forceinline const hkQsTransformf& getBoneLocalSpace(int boneIdx) const
    {
        if (!isFlagOn(boneIdx, F_BONE_LOCAL_DIRTY)) {
            return m_localPose[boneIdx];
        } else {
            const hkQsTransformf& modelFromBone = m_modelPose[boneIdx];
            const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
            if (parentIdx != -1) {
                const hkQsTransformf& modelFromParent = getBoneModelSpace(parentIdx);
                m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
            } else {
                m_localPose[boneIdx] = modelFromBone;
            }
            clearFlag(boneIdx, F_BONE_LOCAL_DIRTY);
            return m_localPose[boneIdx];
        }
    }

    hkQsTransformf& accessBoneLocalSpace(int boneIdx);

private:
    const hkQsTransformf& calculateBoneModelSpace(int boneIdx) const;

    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkaPoseFlag> m_boneFlags;
    mutable hkBool m_modelInSync;
    mutable hkBool m_localInSync;
    hkArray<hkFloat32> m_floatSlotValues;
};

extern hkArray<hkQsTransformf>& hkaPose_accessUnsyncedPoseLocalSpace(hkaPose* pose);
extern const hkArray<hkQsTransformf>& hkaPose_getSyncedPoseLocalSpace(const hkaPose* pose);
// The second argument passes the source pose address at full pointer width.
extern void hkString_memCpy(void* dst, const void* src, int nbytes);

struct hkbGeneratorOutput::Tracks {
    enum StandardTracks { TRACK_WORLD_FROM_MODEL, TRACK_EXTRACTED_MOTION, TRACK_POSE };

    struct TrackHeader {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkFloat32 m_onFraction;
        hkInt8 m_flags;
        hkInt8 m_type;
    };
    int m_numBytes;
    int m_numTracks;
    char m_masterAlignment[8];
    TrackHeader m_trackHeaders[1];

    struct ConstTrack {
        const TrackHeader* m_header;
        const hkQsTransformf* m_data;
        ConstTrack(const TrackHeader& header, const hkQsTransformf* data) : m_header(&header), m_data(data) {}
        const hkQsTransformf* getDataQsTransform() const { return m_data; }
        int getNumData() const { return m_header->m_numData; }
    };

    __forceinline const TrackHeader* headers() const { return m_trackHeaders; }
    __forceinline const TrackHeader& header(int trackId) const { return headers()[trackId]; }
    __forceinline int offset(int id) const { return header(id).m_dataOffset; }
    bool trackExists(int trackId) const
    {
        return trackId < m_numTracks && !(header(trackId).m_flags & 16);
    }
    __forceinline const hkQsTransformf* getTrackDataQsTransform(int trackId) const
    {
        return reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(this) +
                                                       offset(trackId));
    }
    __forceinline hkQsTransformf* accessTrackDataQsTransform(int trackId)
    {
        return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(this) +
                                                 offset(trackId));
    }
    ConstTrack getTrack(int trackId) const
    {
        return ConstTrack(header(trackId), getTrackDataQsTransform(trackId));
    }
    __forceinline const hkQsTransformf& getWorldFromModel() const
    {
        return *getTrack(TRACK_WORLD_FROM_MODEL).getDataQsTransform();
    }
    __forceinline hkQsTransformf* accessPoseLocal() { return accessTrackDataQsTransform(TRACK_POSE); }
    const hkFloat32* getBoneWeights() const
    {
        ConstTrack trackInfo = getTrack(TRACK_POSE);
        return reinterpret_cast<const hkFloat32*>(trackInfo.getDataQsTransform() + trackInfo.getNumData());
    }
    int getNumBoneWeights() const
    {
        if (trackExists(TRACK_POSE)) {
            return getTrack(TRACK_POSE).getNumData() + 1;
        }
        return 0;
    }
    __forceinline const hkbGeneratorPartitionInfo& getPartitionInfo() const
    {
        return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(
            getBoneWeights() + (static_cast<hkLong>(getNumBoneWeights() + 3) & ~hkLong(3)));
    }
    __forceinline int getNumPoseLocal() const
    {
        if (trackExists(TRACK_POSE)) {
            return getTrack(TRACK_POSE).getNumData();
        }
        return 0;
    }
};

static __forceinline const hkQsTransformf& getWorldFromModel(const hkbGeneratorOutput& output)
{
    return output.m_tracks->getWorldFromModel();
}

static __forceinline int getNumPoseLocal(const hkbGeneratorOutput& output)
{
    return output.m_tracks->getNumPoseLocal();
}

static __forceinline const hkbGeneratorPartitionInfo& getPartitionInfo(const hkbGeneratorOutput& output)
{
    return output.m_tracks->getPartitionInfo();
}

static __forceinline hkQsTransformf* accessPoseLocal(hkbGeneratorOutput& output)
{
    return output.m_tracks->accessPoseLocal();
}

class hkbCharacterSetup {
public:
    char m_setupData[0x20];
    const hkaSkeleton* m_animationSkeleton;
};

class hkbCharacter {
public:
    char m_characterState[0x78];
    hkbCharacterSetup* m_setup;

    const hkbCharacterSetup* getSetup() const { return m_setup; }
};

extern const hkVector4f& hkbContext_getWorldUpWS(const hkbContext* self);
extern void hkbGeneratorOutput_setPoseLocalDense(hkbGeneratorOutput* self);

class hkbLodUtils {
public:
    static void __cdecl initPoseFromPartialPoseLocal(const hkbGeneratorOutput& outputIn, const hkaSkeleton* skeleton,
                                                     const hkbGeneratorPartitionInfo& partitionInfo,
                                                     hkQsTransformf* poseLocalOut, int numPoseLocalOut);
};

namespace BSCustomUtils {
float __cdecl CalcTimeDeltaAdjustedGain(float aGain, float aTimeStep);
}

// The game's ray cast service for behavior modifiers.
class BSLimbIKModifierCastInfo {
public:
    virtual ~BSLimbIKModifierCastInfo();
};

class BSILimbIKModifierSingleton {
public:
    virtual ~BSILimbIKModifierSingleton();
    virtual hkFloat32 getWorldScale();
    virtual hkBool beginCast(BSLimbIKModifierCastInfo*& ci, const hkbContext& context, const hkVector4f& minWS,
                             const hkVector4f& maxWS);
    virtual hkBool castRay(BSLimbIKModifierCastInfo* ci, const hkVector4f& fromWS, const hkVector4f& toWS,
                           hkFloat32& hitFraction, hkVector4f& normalOut);
};
extern BSILimbIKModifierSingleton* BSILimbIKModifierSingleton_pInstanceS;

static __forceinline hkFloat32 getCastWorldScale()
{
    hkFloat32 worldScale = 1.0f;
    if (BSILimbIKModifierSingleton_pInstanceS) {
        worldScale = BSILimbIKModifierSingleton_pInstanceS->getWorldScale();
    }
    return worldScale;
}

static __forceinline bool beginCast(BSLimbIKModifierCastInfo*& ci, const hkbContext& context, const hkVector4f& minWS,
                                      const hkVector4f& maxWS)
{
    return BSILimbIKModifierSingleton_pInstanceS && BSILimbIKModifierSingleton_pInstanceS->beginCast(ci, context, minWS, maxWS);
}

static __forceinline bool castRay(BSLimbIKModifierCastInfo* ci, const hkVector4f& fromWS, const hkVector4f& toWS,
                                    hkFloat32& hitFraction, hkVector4f& normalOut)
{
    return BSILimbIKModifierSingleton_pInstanceS && BSILimbIKModifierSingleton_pInstanceS->castRay(ci, fromWS, toWS, hitFraction, normalOut);
}

class BSLimbIKModifier {
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);

    char m_modifierState[0x50];
    hkFloat32 m_limitAngleDegrees;
    hkFloat32 m_currentAngle;
    hkInt16 m_startBoneIndex;
    hkInt16 m_endBoneIndex;
    hkFloat32 m_gain;
    hkFloat32 m_boneRadius;
    hkFloat32 m_castOffset;
    hkFloat32 m_timeStep;
    char* m_pSkeletonMemory;
};

// src: PC_PDB_2019 0x141f6ad80
void BSLimbIKModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    const int numPoseLocal = getNumPoseLocal(inOut);
    const hkaSkeleton* skeleton = context.m_character->getSetup()->m_animationSkeleton;

    TIMER_INTERN("TtBSLimbIKModifier")

    if (skeleton && (numPoseLocal > 0) && (m_startBoneIndex >= 0) && (m_endBoneIndex >= 0) &&
        ((m_startBoneIndex < numPoseLocal) || (m_endBoneIndex < numPoseLocal)) && BSILimbIKModifierSingleton_pInstanceS) {
        const int poseBytes = (hkaPose::getRequiredMemorySize(skeleton) + 15) & ~15;
        char* poseMemory = hkAllocateStack<char>(poseBytes);
        {
            hkaPose pose(skeleton, poseMemory);
            hkbLodUtils::initPoseFromPartialPoseLocal(inOut, skeleton, getPartitionInfo(inOut),
                                                      hkaPose_accessUnsyncedPoseLocalSpace(&pose).begin(), skeleton->getNumBones());

            const hkFloat32 worldScale = getCastWorldScale();
            const hkFloat32 castOffset = worldScale * m_castOffset;
            const hkFloat32 castLength = worldScale * m_boneRadius + castOffset;

            const int numBones = m_endBoneIndex - m_startBoneIndex + 1;
            hkLocalArray<hkVector4f> boneWSA(numBones);
            boneWSA.setSize(numBones);
            hkLocalArray<hkVector4f> fromWSA(numBones);
            fromWSA.setSize(numBones);
            hkLocalArray<hkVector4f> toWSA(numBones);
            toWSA.setSize(numBones);

            hkVector4f minWS;
            minWS.set(3.40282e+38f, 3.40282e+38f, 3.40282e+38f);
            hkVector4f maxWS;
            maxWS.set(-3.40282e+38f, -3.40282e+38f, -3.40282e+38f);

            {
                hkInt16 i = 0;
                for (hkInt16 bone = m_startBoneIndex; bone <= m_endBoneIndex; bone++, i++) {
                    boneWSA.access(i).setXYZ(pose.getBoneModelSpace(bone).m_translation);
                    hkVector4f& position = boneWSA.access(i);
                    position.setTransformedPos(getWorldFromModel(inOut), position);

                    fromWSA.access(i).setXYZ(boneWSA.get(i));
                    fromWSA.access(i)(2) += castOffset;

                    toWSA.access(i).setXYZ(fromWSA.get(i));
                    toWSA.access(i).subMul(hkbContext_getWorldUpWS(&context), hkSimdFloat32(castLength));

                    maxWS.setMax(maxWS, fromWSA.get(i));
                    minWS.setMin(minWS, toWSA.get(i));
                }
            }

            hkFloat32 bestDistance = -3.40282e+38f;
            hkInt16 hitBone = -1;
            BSLimbIKModifierCastInfo* ci = 0;
            if (beginCast(ci, context, minWS, maxWS)) {
                hkVector4f sourceEndPoint;
                hkVector4f sourceIntersectPos;
                {
                    hkInt16 i = 0;
                    for (hkInt16 bone = m_startBoneIndex; bone <= m_endBoneIndex; bone++, i++) {
                        hkFloat32 hitFraction = 3.40282e+38f;
                        hkVector4f normalOut;
                        if (castRay(ci, fromWSA[i], toWSA[i], hitFraction, normalOut)) {
                            const hkFloat32 hitHeight = fromWSA.get(i)(2) - hitFraction * castLength;
                            const hkFloat32 distance = hitHeight - toWSA.get(i)(2);
                            if (distance > bestDistance) {
                                sourceEndPoint = toWSA.access(i);
                                hitBone = bone;
                                sourceIntersectPos.set(boneWSA.get(i)(0), boneWSA.get(i)(1), hitHeight);
                                bestDistance = distance;
                            }
                        }
                    }
                }

                hkFloat32 angle = 0.0f;
                if (hitBone != -1) {
                    const hkQsTransformf& startBoneMS = pose.getBoneModelSpace(m_startBoneIndex);

                    hkVector4f endPointMS;
                    endPointMS.setTransformedInversePos(getWorldFromModel(inOut), sourceEndPoint);
                    hkVector4f intersectPosMS;
                    intersectPosMS.setTransformedInversePos(getWorldFromModel(inOut), sourceIntersectPos);

                    hkVector4f toEndPoint;
                    toEndPoint.setSub(endPointMS, startBoneMS.m_translation);
                    toEndPoint.normalize<3>();
                    hkVector4f toIntersectPos;
                    toIntersectPos.setSub(intersectPosMS, startBoneMS.m_translation);
                    toIntersectPos.normalize<3>();

                    angle = hkMath::acos(toIntersectPos.dot<3>(toEndPoint).getReal());
                    const hkFloat32 limitAngle = m_limitAngleDegrees * 0.017453292f;
                    if (angle > limitAngle) {
                        angle = limitAngle;
                    }
                }

                if ((angle != 0.0f) || (m_currentAngle != 0.0f)) {
                    m_currentAngle =
                        m_currentAngle + (angle - m_currentAngle) * BSCustomUtils::CalcTimeDeltaAdjustedGain(m_gain, m_timeStep);
                    if ((angle == 0.0f) && (hkMath::fabs(m_currentAngle) < 0.01f)) {
                        m_currentAngle = 0.0f;
                    }

                    hkArray<hkInt16> boneChainIndex;
                    if (hkaSkeletonUtils::getBoneChain(*skeleton, m_startBoneIndex, m_startBoneIndex, boneChainIndex)) {
                        const int numChainBones = boneChainIndex.getSize();

                        hkQuaternionf parentRotation;
                        parentRotation.setIdentity();
                        const int parentIdx = skeleton->m_parentIndices[m_startBoneIndex];
                        if (parentIdx != -1) {
                            parentRotation = pose.getBoneModelSpace(parentIdx).m_rotation;
                        }

                        const hkFloat32 anglePerBone = m_currentAngle / static_cast<hkFloat32>(numChainBones);
                        for (int b = 0; b < numChainBones; b++) {
                            hkQuaternionf localSpace;
                            localSpace.setInverse(parentRotation);

                            hkVector4f twistAxis;
                            twistAxis.set(-1.0f, 0.0f, 0.0f);
                            twistAxis.setRotatedDir(localSpace, twistAxis);
                            twistAxis.normalize<3>();

                            hkQuaternionf twistRotation;
                            twistRotation.setAxisAngle(twistAxis, anglePerBone);

                            hkQsTransformf boneLocal = pose.getBoneLocalSpace(boneChainIndex[b]);
                            hkQuaternionf rotation;
                            rotation.setMul(twistRotation, boneLocal.m_rotation);
                            pose.accessBoneLocalSpace(boneChainIndex[b]).m_rotation = rotation;

                            parentRotation.setMul(parentRotation, rotation);
                        }

                        hkString_memCpy(accessPoseLocal(inOut), hkaPose_getSyncedPoseLocalSpace(&pose).begin(),
                                      numPoseLocal * static_cast<int>(sizeof(hkQsTransformf)));
                        hkbGeneratorOutput_setPoseLocalDense(&inOut);
                    }
                }
            }
            if (ci) {
                delete ci;
            }
        }
        hkDeallocateStack<char>(poseMemory, poseBytes);
    }

    TIMER_INTERN(str_Et)
}
