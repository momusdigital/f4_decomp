#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include <intrin.h>
#include "shared/hkbGeneratorPartitionInfo.h"

// src: PC_PDB_2019 0x141f5b4c0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names and layouts)
// written after the Havok 2014.1.0 SDK headers for hkMonitorStream, hkTimeFunctionHelper,
// hkaPose, hkLifoAllocator and hkQsTransformf (the kit prelude)

extern "C" unsigned int hkMonitorStream_m_instance; // hkMonitorStream thread-local slot index
extern "C" char str_Et[];        // timer end command string

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h (class layout and timer command)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        unsigned int m_time0;

        __forceinline void setTime()
        {
            m_time0 = static_cast<unsigned int>(__rdtsc());
        }
    };

    static hkMonitorStream* getInstancePtr()
    {
        return reinterpret_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }
    __forceinline hkBool memoryAvailable() { return m_end < m_capacityMinus16; }
    static hkMonitorStream& getInstance()
    {
        return *getInstancePtr();
    }

    char* m_start;            // 0x00
    char* m_end;              // 0x08
    char* m_capacity;         // 0x10
    char* m_capacityMinus16;  // 0x18
    hkBool m_isBufferAllocatedOnTheHeap; // 0x20
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl (scope guard: timer end in the destructor)
class hkTimeFunctionHelper
{
public:
    __forceinline ~hkTimeFunctionHelper()
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = str_Et;
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
};

class hkaSkeleton;
class hkbGeneratorSyncInfo;


struct hkaBone
{
    uint8_t unknown000[0x20];
};

// src: PDB 1.10.155 (hkaSkeleton layout)
class hkaSkeleton
{
public:
    uint8_t unknown000[0x10];
    hkStringPtr m_name;                                       // 0x10
    hkArray<short, hkContainerHeapAllocator> m_parentIndices; // 0x18
    hkArray<hkaBone, hkContainerHeapAllocator> m_bones;       // 0x28
    uint8_t activate[0x20];
    hkArray<float, hkContainerHeapAllocator> m_floatSlots;    // 0x58
};

struct hkbCharacterSetup
{
    uint8_t unknown000[0x20];
    const hkaSkeleton* m_animationSkeleton; // 0x20
};

// src: PDB 1.10.155 (hkbCharacter member at 0x78; the rest of its layout is unproven here)
class hkbCharacter
{
public:
    uint8_t unknown000[0x78];
    hkbCharacterSetup* m_setup_m_pntr; // 0x78
};

// src: PDB 1.10.155 (hkaPose layout and method signatures); constructor and model-space
// accessors after the Havok 2014.1.0 SDK, Animation/Animation/Rig/hkaPose.inl
class hkaPose
{
public:
    enum PoseSpace
    {
        MODEL_SPACE,
        LOCAL_SPACE
    };

    enum PropagateOrNot
    {
        DONT_PROPAGATE = 0,
        PROPAGATE = 1
    };

    __forceinline hkaPose(const hkaSkeleton* skeleton, void* preallocatedMemory)
        : m_skeleton(skeleton),
          m_localPose(reinterpret_cast<hkQsTransformf*>(preallocatedMemory), skeleton->m_bones.getSize(), skeleton->m_bones.getSize()),
          m_modelPose(m_localPose.begin() + skeleton->m_bones.getSize(), skeleton->m_bones.getSize(), skeleton->m_bones.getSize()),
          m_boneFlags(reinterpret_cast<unsigned int*>(m_modelPose.begin() + skeleton->m_bones.getSize()), skeleton->m_bones.getSize(), skeleton->m_bones.getSize()),
          m_modelInSync(false),
          m_localInSync(false),
          m_floatSlotValues(reinterpret_cast<float*>(m_boneFlags.begin() + skeleton->m_bones.getSize()), skeleton->m_floatSlots.getSize(), HK_NEXT_MULTIPLE_OF(4, skeleton->m_floatSlots.getSize()))
    {
    }

    __forceinline static int getRequiredMemorySize(const hkaSkeleton* skeleton)
    {
        const int numBonesRoundedUp = HK_NEXT_MULTIPLE_OF(4, skeleton->m_bones.getSize());
        const int floatSizeRoundedUp = HK_NEXT_MULTIPLE_OF(4, skeleton->m_floatSlots.getSize());
        const int totalSize = numBonesRoundedUp * (2 * sizeof(hkQsTransformf) + sizeof(unsigned int))
            + floatSizeRoundedUp * sizeof(float);
        return HK_NEXT_MULTIPLE_OF(16, totalSize);
    }

    ~hkaPose();

    hkQsTransformf& accessBoneModelSpace(int boneIdx, PropagateOrNot propagateOrNot);

private:
    const hkQsTransformf& calculateBoneModelSpace(int boneIdx) const;

    __forceinline int isFlagOn(int boneIdx, unsigned int enumToCheck) const
    {
        return m_boneFlags[boneIdx] & enumToCheck;
    }

public:
    __forceinline const hkQsTransformf& getBoneModelSpace(int boneIdx) const
    {
        if (!isFlagOn(boneIdx, 0x2))
        {
            return m_modelPose[boneIdx];
        }
        else
        {
            return calculateBoneModelSpace(boneIdx);
        }
    }

    const hkaSkeleton* m_skeleton;                                  // 0x00
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_localPose;  // 0x08
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_modelPose;  // 0x18
    hkArray<unsigned int, hkContainerHeapAllocator> m_boneFlags;    // 0x28
    hkBool m_modelInSync;                                           // 0x38
    hkBool m_localInSync;                                           // 0x39
    uint8_t unknown03a[0x6];
    hkArray<float, hkContainerHeapAllocator> m_floatSlotValues;     // 0x40
};

extern "C" hkArray<hkQsTransformf, hkContainerHeapAllocator>& hkaPose_accessUnsyncedPoseLocalSpace(hkaPose* pose); // hkaPose::accessUnsyncedPoseLocalSpace (PDB name)
extern "C" const hkArray<hkQsTransformf, hkContainerHeapAllocator>& hkaPose_getSyncedPoseLocalSpace(const hkaPose* pose); // hkaPose::getSyncedPoseLocalSpace (PDB name)

// src: PDB 1.10.155 (hkbGeneratorOutput layout; its Tracks fields at their offsets are unproven here)
class hkbGeneratorOutput
{
public:
    struct Tracks
    {
        uint8_t unknown000[0x4];
        int unknown004;              // 0x04
        uint8_t unknown008[0x2a];
        short unknown032;            // 0x32
        short unknown034;            // 0x34
        uint8_t unknown036[0x6];
        uint8_t unknown03c;          // 0x3c
        uint8_t unknown03d[0x3];
    };

    bool poseTrackValid() const
    {
        return m_tracks->unknown004 > 2 && (m_tracks->unknown03c & 0x10) == 0;
    }

    int getNumPoseLocal() const
    {
        if (poseTrackValid())
        {
            return m_tracks->unknown032;
        }
        return 0;
    }

    int getNumBoneWeights() const
    {
        if (poseTrackValid())
        {
            return m_tracks->unknown032 + 1;
        }
        return 0;
    }

    hkQsTransformf* accessPoseLocal()
    {
        return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->unknown034);
    }

    const hkQsTransformf* getPoseLocal() const
    {
        return reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(m_tracks) + m_tracks->unknown034);
    }

    const hkbGeneratorPartitionInfo& getPartitionInfo() const
    {
        const hkQsTransformf* poseLocal = getPoseLocal();
        return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(
            reinterpret_cast<const char*>(poseLocal)
            + HK_NEXT_MULTIPLE_OF(4, getNumBoneWeights()) * sizeof(float)
            + m_tracks->unknown032 * sizeof(hkQsTransformf));
    }

    Tracks* m_tracks;     // 0x00
    bool m_deleteTracks;  // 0x08
};

class hkbLodUtils
{
public:
    static void initPoseFromPartialPoseLocal(const hkbGeneratorOutput& output, const hkaSkeleton* skeleton, const hkbGeneratorPartitionInfo& partitionInfo, hkQsTransformf* poseOut, int numBones);
};

class hkbModifier
{
public:
    virtual ~hkbModifier();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual void isValid();
    virtual void precompute();
    virtual void cloneNode();
    virtual void createInternalState();
    virtual void getInternalState();
    virtual void getInternalStateUser();
    virtual void setInternalState();
    virtual void setInternalStateUser();
    virtual void getActiveEvents();
    virtual void getActiveVariablesSpecial();

    uint8_t unknown008_data[0x50];
};

class BSAlignBoneModifierUtils;

// src: PDB 1.10.155 (BSAlignBoneModifier layout and virtual slots 23 to 26)
class BSAlignBoneModifier : public hkbModifier
{
public:
    enum CONTEXT
    {
        unknown001 = 1
    };

    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);
    virtual void predictiveModify(const hkbContext& context, hkbGeneratorOutput& inOut, float deltaTime);
    virtual void modifySyncInfo(const hkbContext& context, const hkbGeneratorSyncInfo& syncInfo);
    virtual void modifyPartitionInfo(const hkbContext& context, hkbGeneratorPartitionInfo& partitionInfo);

    hkEnum<CONTEXT, signed char> m_context; // 0x58
    uint8_t unknown059;
    short m_boneIndex;                      // 0x5a
    uint8_t unknown05c[0x4];
    hkStringPtr m_targetName;               // 0x60
    hkBool m_rotation;                      // 0x68
    hkBool m_translation;                   // 0x69
    hkBool m_mirrored;                      // 0x6a
    uint8_t unknown06b;
    short m_weaponBoneIndex;                // 0x6c
    short m_weaponMirroredBoneIndex;        // 0x6e
    hkBool m_debugVisuals;                  // 0x70
    hkBool m_debugMode;                     // 0x71
    uint8_t unknown072[0xe];
    hkVector4f m_debugTargetLocation;       // 0x80
    hkQuaternionf m_debugTargetRotation;    // 0x90
    hkBool m_hasTarget;                     // 0xa0
    uint8_t unknown0a1[0xf];
    hkQsTransformf m_targetMS;              // 0xb0
};

class BSAlignBoneModifierUtils
{
public:
    static void modifyInternal(BSAlignBoneModifier& mod, const hkbContext& context, hkbGeneratorOutput& inOut, hkaPose& pose);
};

// src: PDB 1.10.155 (the singleton interface's second virtual slot and its signature)
class BSIAlignBoneModifierSingleton
{
public:
    virtual ~BSIAlignBoneModifierSingleton();
    virtual void GetTargetInfoImpl(const hkbContext& context, BSAlignBoneModifier::CONTEXT contextEnum, const char* targetName, hkBool mirrored, const hkQsTransformf& parentMS, hkQsTransformf& boneMS, const hkQsTransformf& mirrorMS, hkBool& hasTarget, hkQsTransformf& targetMS);
};

extern "C" BSIAlignBoneModifierSingleton* BSIAlignBoneModifierSingleton_pInstanceS; // align-bone singleton instance

void BSAlignBoneModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtBSAlignBoneModifier";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    hkTimeFunctionHelper timerHelper;

    const hkaSkeleton* skeleton = context.m_character->m_setup_m_pntr->m_animationSkeleton;
    if (!skeleton)
    {
        return;
    }
    if (!inOut.poseTrackValid())
    {
        return;
    }

    const int poseMemorySize = hkaPose::getRequiredMemorySize(skeleton);
    char* poseMemory = hkAllocateStack<char>(poseMemorySize);
    {
        hkaPose pose(skeleton, poseMemory);

        hkbLodUtils::initPoseFromPartialPoseLocal(inOut, skeleton, inOut.getPartitionInfo(), hkaPose_accessUnsyncedPoseLocalSpace(&pose).begin(), skeleton->m_bones.getSize());

        if (m_debugMode)
        {
            m_hasTarget = true;
            m_targetMS.m_translation = m_debugTargetLocation;
            m_targetMS.m_rotation = m_debugTargetRotation;
        }
        else
        {
            m_hasTarget = false;
            switch (m_context)
            {
            case unknown001:
            {
                const int numBones = inOut.getNumPoseLocal();
                if (m_weaponBoneIndex != -1 && m_weaponBoneIndex < numBones)
                {
                    hkQsTransformf weapParentMS;
                    weapParentMS.setIdentity();
                    const int parentBoneIndex = skeleton->m_parentIndices[m_weaponBoneIndex];
                    if (parentBoneIndex != -1)
                    {
                        weapParentMS = pose.getBoneModelSpace(parentBoneIndex);
                    }

                    hkQsTransformf weapMirrorMS;
                    weapMirrorMS.setIdentity();
                    if (m_mirrored && m_weaponMirroredBoneIndex != -1 && m_weaponMirroredBoneIndex < numBones)
                    {
                        weapMirrorMS = pose.getBoneModelSpace(m_weaponMirroredBoneIndex);
                    }

                    const char* targetName = m_targetName.cString();
                    const CONTEXT contextEnum = m_context;

                    hkQsTransformf& boneMS = pose.accessBoneModelSpace(m_weaponBoneIndex, hkaPose::PROPAGATE);

                    const hkBool mirrored = m_mirrored;
                    if (BSIAlignBoneModifierSingleton_pInstanceS)
                    {
                        BSIAlignBoneModifierSingleton_pInstanceS->GetTargetInfoImpl(context, contextEnum, targetName, mirrored, weapParentMS, boneMS, weapMirrorMS, m_hasTarget, m_targetMS);
                    }

                    if (m_hasTarget && m_mirrored)
                    {
                        const hkArray<hkQsTransformf, hkContainerHeapAllocator>& syncedPose = hkaPose_getSyncedPoseLocalSpace(&pose);
                        hkString::memCpy(&inOut.accessPoseLocal()[m_weaponBoneIndex], &syncedPose[m_weaponBoneIndex], sizeof(hkQsTransformf));
                    }
                }
            }
            break;
            }
        }

        BSAlignBoneModifierUtils::modifyInternal(*this, context, inOut, pose);
    }
    hkDeallocateStack(poseMemory, poseMemorySize);
}
