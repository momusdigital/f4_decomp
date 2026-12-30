#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbEvent.h"

class hkaPose;

class hkaBone;

// src: PDB 1.10.155 (class, base, members, the size, 0x88)
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;

    hkStringPtr m_name;                                                        // 0x10
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;                  // 0x18
    hkArray<hkaBone, hkContainerHeapAllocator> m_bones;                        // 0x28
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;         // 0x38
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;                // 0x48
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;               // 0x58
    hkArray<LocalFrameOnBone, hkContainerHeapAllocator> m_localFrames;         // 0x68
    hkArray<Partition, hkContainerHeapAllocator> m_partitions;                 // 0x78
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Rig/hkaPose.h and hkaPose.inl (layouts, flag helpers and inline bodies)
class hkaPose
{
public:
    enum PoseSpace
    {
        MODEL_SPACE,
        LOCAL_SPACE
    };

    __forceinline hkaPose(const hkaSkeleton* skeleton, void* preallocatedMemory);
    __forceinline static int getRequiredMemorySize(const hkaSkeleton* skeleton);

    __forceinline const hkQsTransformf& getBoneLocalSpace(int boneIdx) const;
    __forceinline const hkQsTransformf& getBoneModelSpace(int boneIdx) const;

    ~hkaPose();

private:
    typedef hkUint32 hkaPoseFlag;

    enum
    {
        F_BONE_LOCAL_DIRTY = 0x1,
        F_BONE_MODEL_DIRTY = 0x2,
        F_BONE_INTERNAL_FLAG1 = 0x4,
        F_BONE_INTERNAL_FLAG2 = 0x8,
        F_BONE_INTERNAL_FLAG3 = 0x10
    };

    __forceinline int isFlagOn(int boneIdx, hkaPoseFlag enumToCheck) const
    {
        return m_boneFlags[boneIdx] & enumToCheck;
    }

    __forceinline void clearFlag(int boneIdx, hkaPoseFlag enumToCheck) const
    {
        m_boneFlags[boneIdx] &= static_cast<hkaPoseFlag>(~enumToCheck);
    }

    void init(PoseSpace space, const hkaSkeleton* skeleton, const hkArrayBase<hkQsTransformf>& pose);

    const hkQsTransformf& calculateBoneModelSpace(int boneIdx) const;

    const hkaSkeleton* m_skeleton;                                             // 0x00
    mutable hkArray<hkQsTransformf, hkContainerHeapAllocator> m_localPose;     // 0x08
    mutable hkArray<hkQsTransformf, hkContainerHeapAllocator> m_modelPose;     // 0x18
    mutable hkArray<hkaPoseFlag, hkContainerHeapAllocator> m_boneFlags;        // 0x28
    mutable hkBool m_modelInSync;                                              // 0x38
    mutable hkBool m_localInSync;                                              // 0x39
    uint8_t unknown03a[0x6];                                                   // 0x3a
    hkArray<float, hkContainerHeapAllocator> m_floatSlotValues;                // 0x40
};

// hkaPose_accessUnsyncedPoseLocalSpace: hkaPose::accessUnsyncedPoseLocalSpace (src: PDB 1.10.155 0x1418bd7b0)
hkArray<hkQsTransformf, hkContainerHeapAllocator>& hkaPose_accessUnsyncedPoseLocalSpace(hkaPose* pose);

// src: Havok 2014.1.0 SDK, Animation/Animation/Rig/hkaPose.inl
__forceinline hkaPose::hkaPose(const hkaSkeleton* skeleton, void* preallocatedMemory)
    : m_skeleton(skeleton),
      m_localPose(reinterpret_cast<hkQsTransformf*>(preallocatedMemory), skeleton->m_bones.getSize(), skeleton->m_bones.getSize()),
      m_modelPose(m_localPose.begin() + skeleton->m_bones.getSize(), skeleton->m_bones.getSize(), skeleton->m_bones.getSize()),
      m_boneFlags(reinterpret_cast<hkaPoseFlag*>(m_modelPose.begin() + skeleton->m_bones.getSize()), skeleton->m_bones.getSize(), skeleton->m_bones.getSize()),
      m_modelInSync(false),
      m_localInSync(false),
      m_floatSlotValues(reinterpret_cast<float*>(m_boneFlags.begin() + skeleton->m_bones.getSize()), skeleton->m_floatSlots.getSize(), HK_NEXT_MULTIPLE_OF(4, skeleton->m_floatSlots.getSize()))
{
}

// src: Havok 2014.1.0 SDK, Animation/Animation/Rig/hkaPose.inl
__forceinline int hkaPose::getRequiredMemorySize(const hkaSkeleton* skeleton)
{
    const int numBonesRoundedUp = HK_NEXT_MULTIPLE_OF(4, skeleton->m_bones.getSize());
    const int floatSizeRoundedUp = HK_NEXT_MULTIPLE_OF(4, skeleton->m_floatSlots.getSize());
    const int totalSize = numBonesRoundedUp * (2 * static_cast<int>(sizeof(hkQsTransformf)) + static_cast<int>(sizeof(hkaPoseFlag)))
        + floatSizeRoundedUp * static_cast<int>(sizeof(float));
    return totalSize;
}

// src: Havok 2014.1.0 SDK, Animation/Animation/Rig/hkaPose.inl
__forceinline const hkQsTransformf& hkaPose::getBoneModelSpace(int boneIdx) const
{
    if (!isFlagOn(boneIdx, F_BONE_MODEL_DIRTY))
    {
        return m_modelPose[boneIdx];
    }
    else
    {
        return calculateBoneModelSpace(boneIdx);
    }
}

// src: Havok 2014.1.0 SDK, Animation/Animation/Rig/hkaPose.inl
__forceinline const hkQsTransformf& hkaPose::getBoneLocalSpace(int boneIdx) const
{
    if (!isFlagOn(boneIdx, F_BONE_LOCAL_DIRTY))
    {
        return m_localPose[boneIdx];
    }
    else
    {
        const hkQsTransformf& modelFromBone = m_modelPose[boneIdx];
        const short parentIdx = m_skeleton->m_parentIndices[boneIdx];

        if (parentIdx != -1)
        {
            const hkQsTransformf& modelFromParent = getBoneModelSpace(parentIdx);
            m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
        }
        else
        {
            m_localPose[boneIdx] = modelFromBone;
        }

        clearFlag(boneIdx, F_BONE_LOCAL_DIRTY);

        return m_localPose[boneIdx];
    }
}


// src: PDB 1.10.155 (class, nested types, members, the pose-track accessors, the size, 0x10)
class hkbGeneratorOutput
{
public:
    enum TrackFlags
    {
        TRACK_FLAG_ADDITIVE_POSE = 0x1,
        TRACK_FLAG_ADDITIVE_DEPRECATED_POSE = 0x2,
        TRACK_FLAG_PALETTE = 0x4,
        TRACK_FLAG_SPARSE = 0x8,
        TRACK_FLAG_DISABLED = 0x10
    };

    enum TrackTypes
    {
        TRACK_TYPE_REAL = 0,
        TRACK_TYPE_QSTRANSFORM = 1,
        TRACK_TYPE_BINARY = 2
    };

    struct TrackMasterHeader
    {
        int m_numBytes;                                                        // 0x00
        int m_numTracks;                                                       // 0x04
        signed char m_unused[8];                                               // 0x08
    };

    struct TrackHeader
    {
        short m_capacity;                                                      // 0x00
        short m_numData;                                                       // 0x02
        short m_dataOffset;                                                    // 0x04
        short m_elementSizeBytes;                                              // 0x06
        float m_onFraction;                                                    // 0x08
        hkFlags<TrackFlags, signed char> m_flags;                              // 0x0c
        hkEnum<TrackTypes, signed char> m_type;                                // 0x0d
        uint8_t unknown00e[2];                                                 // 0x0e
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;                                      // 0x00
        TrackHeader m_trackHeaders[1];                                         // 0x10
    };

    Tracks* m_tracks;                                                          // 0x00
    bool m_deleteTracks;                                                       // 0x08

    // __forceinline on the output accessors: not in the SDK, measured need: with plain inline the partition accessor stays out of line and the function falls to 1629 B against 1636 B, and the target's bytes contain the three bodies inlined
    __forceinline int getNumPoseLocal() const
    {
        if (m_tracks->m_masterHeader.m_numTracks > 2 && !m_tracks->m_trackHeaders[2].m_flags.anyIsSet(TRACK_FLAG_DISABLED))
            return m_tracks->m_trackHeaders[2].m_numData;
        return 0;
    }

    __forceinline const hkbGeneratorPartitionInfo& getPartitionInfo() const
    {
        const float* data = reinterpret_cast<const float*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[2].m_dataOffset);
        int numTracks = (m_tracks->m_masterHeader.m_numTracks > 2 && !m_tracks->m_trackHeaders[2].m_flags.anyIsSet(TRACK_FLAG_DISABLED)) ? m_tracks->m_trackHeaders[2].m_numData + 1 : 0;
        const float* partitionData = data + HK_NEXT_MULTIPLE_OF(4, numTracks);
        return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(
            partitionData + hkLong(m_tracks->m_trackHeaders[2].m_numData) * 12);
    }

    hkQsTransformf* accessPoseLocal();

    __forceinline hkQsTransformf* accessTrackDataQsTransform(int trackId)
    {
        return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
    }
};

// src: PDB 1.10.155 (class, base, member, the size, 0x68, the untouched range before it is a gap named by its offset)
class hkbCharacterSetup : public hkReferencedObject
{
public:
    uint8_t unknown010[0x10];
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;                           // 0x20
};

// src: PDB 1.10.155 (class, base, member, gaps named by their offset)
class hkbCharacter : public hkReferencedObject
{
public:
    uint8_t unknown010[0x68];
    hkbCharacterSetup* m_setup;                                                // 0x78
};

// src: PDB 1.10.155 (class, the static member)
class hkbLodUtils
{
public:
    static void initPoseFromPartialPoseLocal(const hkbGeneratorOutput& output, const hkaSkeleton* skeleton, const hkbGeneratorPartitionInfo& partitionInfo, hkQsTransformf* pose, int numBones);
};

class hkbBindableCollector;
struct hkbSyncVariableSetup;
class hkbBehaviorGraph;
class hkbGeneratorSyncInfo;


// src: PDB 1.10.155 (class, base, the first virtual functions, the size, 0x30, the untouched range after them is a gap named by its offset)
class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);                                    // 0x20
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph, bool arg3); // 0x28
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph);           // 0x30

    uint8_t unknown010[0x20];
};

// src: PDB 1.10.155 (class, base, the virtual functions, the size, 0x50, the untouched range after them is a gap named by its offset)
class hkbNode : public hkbBindable
{
public:
    struct ChildrenInfo;

    virtual void activate(const hkbContext& context);                                                       // 0x38
    virtual void update(const hkbContext& context, float deltaTime);                                        // 0x40
    virtual void handleEvent(const hkbContext& context, const hkbEvent& event);                             // 0x48
    virtual void deactivate(const hkbContext& context);                                                     // 0x50
    virtual int getMaxNumChildren(int index);                                                               // 0x58
    virtual void getChildren(int index, ChildrenInfo& childrenInfo);                                        // 0x60
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& name) const;                           // 0x68
    virtual void precompute(const hkbContext& context);                                                     // 0x70
    virtual hkbNode* cloneNode(hkbBehaviorGraph& graph) const;                                              // 0x78
    virtual hkReferencedObject* createInternalState();                                                      // 0x80
    virtual void getInternalState(hkReferencedObject& state) const;                                         // 0x88
    virtual void getInternalStateUser(const hkbBehaviorGraph& graph, hkReferencedObject& state) const;      // 0x90
    virtual void setInternalState(const hkReferencedObject& state);                                         // 0x98
    virtual void setInternalStateUser(const hkbContext& context, const hkReferencedObject& state, hkPointerMap<short, const void*, hkContainerHeapAllocator>& map); // 0xa0
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>& events) const;          // 0xa8
    virtual void getActiveVariablesSpecial(hkPointerMap<int, bool, hkContainerHeapAllocator>& variables) const; // 0xb0
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);                              // 0xb8
    virtual void predictiveModify(const hkbContext& context, hkbGeneratorOutput& inOut, float deltaTime);   // 0xc0
    virtual void modifySyncInfo(const hkbContext& context, hkbGeneratorSyncInfo& syncInfo);                 // 0xc8
    virtual void modifyPartitionInfo(const hkbContext& context, hkbGeneratorPartitionInfo& partitionInfo);  // 0xd0

    uint8_t unknown030[0x20];
};

// src: PDB 1.10.155 (class, base, the size, 0x58, the untouched range after the base is a gap named by its offset)
class hkbModifier : public hkbNode
{
public:
    uint8_t unknown050[0x8];
};

// src: PDB 1.10.155 (class, base, the overriding virtual functions, members, the size, 0x60)
class BSLookAtCapturePoseModifier : public hkbModifier
{
public:
    virtual void activate(const hkbContext& context);
    virtual void handleEvent(const hkbContext& context, const hkbEvent& event);
    virtual hkbNode* cloneNode(hkbBehaviorGraph& graph) const;
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator>& events) const;
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);

    int m_capturePoseEventId;                                                  // 0x58
    hkBool m_capturePoseOnActivate;                                            // 0x5c
    hkBool m_capturePose;                                                      // 0x5d
};

// src: PC_PDB_2019 0x141f6c2d0
void BSLookAtCapturePoseModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    if (!m_capturePose)
        return;

    hkbCharacterSetup* setup = context.m_character ? context.m_character->m_setup : (hkbCharacterSetup*)0;
    const hkaSkeleton* skeleton = (setup
        ? setup->m_animationSkeleton : hkRefPtr<const hkaSkeleton>()).val();

    if (skeleton)
    {
        if (inOut.m_tracks->m_masterHeader.m_numTracks > 2 && !inOut.m_tracks->m_trackHeaders[2].m_flags.anyIsSet(hkbGeneratorOutput::TRACK_FLAG_DISABLED))
        {
            int requiredSize = HK_NEXT_MULTIPLE_OF(16, hkaPose::getRequiredMemorySize(skeleton));
            void* poseMemory = hkAllocateStack<char>(requiredSize);
            {
                int numBones = skeleton->m_bones.getSize();
                hkaPose pose(skeleton, poseMemory);

                hkQsTransformf* poseLocal = hkaPose_accessUnsyncedPoseLocalSpace(&pose).begin();
                const hkbGeneratorPartitionInfo& partitionInfo = inOut.getPartitionInfo();
                hkbLodUtils::initPoseFromPartialPoseLocal(inOut, skeleton, partitionInfo, poseLocal, numBones);

                hkbGeneratorOutput::Tracks* tracks = inOut.m_tracks;
                hkQsTransformf* localPose = inOut.accessTrackDataQsTransform(3);
                hkQsTransformf* modelPose = localPose + tracks->m_trackHeaders[3].m_capacity / 2;

                for (int i = 0; i < inOut.getNumPoseLocal(); ++i)
                {
                    localPose[i] = pose.getBoneLocalSpace(i);
                    modelPose[i] = pose.getBoneModelSpace(i);
                }

                tracks->m_trackHeaders[3].m_onFraction = 1.0f;
            }
            hkDeallocateStack<char>(static_cast<char*>(poseMemory), requiredSize);
        }
    }

    m_capturePose = false;
}
