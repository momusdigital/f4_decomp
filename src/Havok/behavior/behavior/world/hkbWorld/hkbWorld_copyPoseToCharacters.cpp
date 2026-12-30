// src: PC_PDB_2019 0x1418c3960
// hkbWorld::copyPoseToCharacters

#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbProjectData.h"
#include "shared/hkbSpatialQueryInterface.h"


template<class T0, class T1> class hkStringMap;
template<class T0, class T1> class hkCachedHashMap;
class hkCriticalSection;
class hkaBoneAttachment;
class hkaMirroredSkeleton;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbAnimationBindingSet;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbCharacterControllerDriver;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbDockingDriver;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGeneratorOutput;
class hkbGeneratorOutputUtils;
class hkbHandIkDriver;
class hkbLodUtils;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbSceneModifier;
class hkbSharedEventQueue;
class hkbSymbolIdMap;
class hkbSymbolLinker;
class hkbUnloadedAnimationListener;
class hkbWorld;
struct hkbWorldEnums;
class hkbWorldListener;


template<class T0, class T1> class hkCachedHashMap
{
public:
    struct Elem;
    typename hkCachedHashMap::Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    T0 m_ops;   // 0x10
};


template<class T0, class T1> class hkStringMap
{
public:
    hkCachedHashMap<hkStringMapOperations,T1> m_map;   // 0x0
};

class hkbSymbolLinker
{
public:
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_idToNameMap;   // 0x0
    hkStringMap<int,hkContainerHeapAllocator> m_nameToIdMap;   // 0x10
};

struct hkbWorldEnums
{
    enum AccumulateMotionState
    {
        ACCUMULATE_MOTION_DEFAULT = 0,
    };
    enum SimulationState {};
};

class hkbWorld : public hkReferencedObject
{
public:
    struct StepWorkingData;
    enum MultithreadingStage {};
protected:
    void copyPoseToCharacters(hkbContext * contexts, hkbGeneratorOutput * generatorOutputs, float deltaTime, int numCharacters);
public:
    hkArray<hkRefPtr<hkbSceneModifier>,hkContainerHeapAllocator> m_sceneModifiers;   // 0x10
    hkArray<hkbCharacter *,hkContainerHeapAllocator> m_characters;   // 0x20
    hkArray<hkbWorldListener *,hkContainerHeapAllocator> m_listeners;   // 0x30
    hkbSymbolLinker m_eventLinker;   // 0x40
    hkbSymbolLinker m_variableLinker;   // 0x68
    hkbSymbolLinker m_attributeLinker;   // 0x90
    hkbSymbolLinker m_characterPropertyLinker;   // 0xb8
    hkVector4f m_up;   // 0xe0
    hkbAttachmentManager* m_attachmentManager;   // 0xf0
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;   // 0xf8
    hkbWorld::StepWorkingData* m_workingData;   // 0x100
    hkCriticalSection* m_notifyListenersCriticalSection;   // 0x108
    hkbSharedEventQueue* m_sharedEventQueue;   // 0x110
    hkBool m_enableMultithreadedUpdate;   // 0x118
    hkEnum<hkbWorld::MultithreadingStage,signed char> m_multithreadingStage;   // 0x119
    hkBool m_isMultithreading;   // 0x11a
    int m_scriptDebuggerPort;   // 0x11c
    hkRefPtr<hkbUnloadedAnimationListener> m_unloadedAnimationListener;   // 0x120
    float m_baseTimestep;   // 0x128
    float m_previousTimestep;   // 0x12c
    hkEnum<hkbWorldEnums::SimulationState,unsigned char> m_simulationState;   // 0x130
    hkEnum<hkbWorldEnums::AccumulateMotionState,unsigned char> m_accumulateMotionState;   // 0x131
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter *,hkContainerHeapAllocator> m_nearbyCharacters;   // 0x10
    unsigned __int64 m_userData;   // 0x20
    short m_currentLod;   // 0x28
    short m_numTracksInLod;   // 0x2a
    hkbGeneratorOutput* m_generatorOutput;   // 0x30
    hkStringPtr m_name;   // 0x38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;   // 0x40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;   // 0x48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;   // 0x50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;   // 0x58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;   // 0x60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;   // 0x68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;   // 0x70
    hkRefPtr<hkbCharacterSetup> m_setup;   // 0x78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;   // 0x80
    hkRefPtr<hkbProjectData> m_projectData;   // 0x88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;   // 0x90
    hkbSpatialQueryInterface* m_spatialQueryInterface;   // 0x98
    hkbWorld* m_world;   // 0xa0
    hkArray<hkaBoneAttachment *,hkContainerHeapAllocator> m_boneAttachments;   // 0xa8
    hkbEventQueue* m_eventQueue;   // 0xb8
    void* m_characterLuaState;   // 0xc0
    hkbProjectAssetManager* m_assetManager;   // 0xc8
    int m_capabilities;   // 0xd0
    int m_effectiveCapabilities;   // 0xd4
};

class hkbGeneratorOutput
{
public:
    struct TrackHeader;
    struct TrackMasterHeader;
    struct Tracks;
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2,
    };
    enum TrackFlags {};   // enumerators are not in the PDB facts
    enum TrackTypes {};

    struct TrackHeader
    {
        short m_capacity;   // 0x0
        short m_numData;   // 0x2
        short m_dataOffset;   // 0x4
        short m_elementSizeBytes;   // 0x6
        float m_onFraction;   // 0x8
        hkFlags<hkbGeneratorOutput::TrackFlags,signed char> m_flags;   // 0xc
        hkEnum<hkbGeneratorOutput::TrackTypes,signed char> m_type;   // 0xd
    };
    struct TrackMasterHeader
    {
        int m_numBytes;   // 0x0
        int m_numTracks;   // 0x4
        char m_unused[8];   // 0x8
    };
    struct Tracks
    {
        hkbGeneratorOutput::TrackMasterHeader m_masterHeader;   // 0x0
        hkbGeneratorOutput::TrackHeader m_trackHeaders[1];   // 0x10
    };

    hkbGeneratorOutput::Tracks* m_tracks;   // 0x0
    bool m_deleteTracks;   // 0x8

    inline bool isValid(int id) const
    {
        // bit 0x10 marks a track without valid data
        return trackExists(id) && m_tracks->m_trackHeaders[id].m_flags.noneIsSet(0x10);
    }

    inline int getNumPoseLocal() const
    {
        return isValid(TRACK_POSE) ? m_tracks->m_trackHeaders[TRACK_POSE].m_numData : 0;
    }

    template <typename T>
    inline const T* getTrackData(int id) const
    {
        return hkAddByteOffsetConst(reinterpret_cast<const T*>(m_tracks), m_tracks->m_trackHeaders[id].m_dataOffset);
    }

    template <typename T>
    inline T* accessTrackData(int id)
    {
        return hkAddByteOffset(reinterpret_cast<T*>(m_tracks), m_tracks->m_trackHeaders[id].m_dataOffset);
    }

    // src: projectanarchy_2013 hkbGeneratorOutput.inl (HK_FORCE_INLINE, ported): ConstTrack ctor :9, getDataQsTransform :25, getNumData :44, trackExists :181, getTrack :203, getBoneWeights :277, getNumBoneWeights :308, getPartitionInfo :318
    class ConstTrack
    {
    public:
        __forceinline ConstTrack(TrackHeader* header, float* data) : m_header(header), m_data(data) {}
        __forceinline const hkQsTransformf* getDataQsTransform() const { return reinterpret_cast<hkQsTransformf*>(m_data); }
        __forceinline int getNumData() const { return m_header->m_numData; }
        __forceinline float getOnFraction() const { return m_header->m_onFraction; }
        TrackHeader* m_header;
        float* m_data;
    };
    class Track : public ConstTrack
    {
    public:
        __forceinline Track(TrackHeader* header, float* data) : ConstTrack(header, data) {}
        __forceinline void setOnFraction(float onFraction) { m_header->m_onFraction = onFraction; }
    };
    __forceinline Track accessTrack(int trackId)
    {
        TrackHeader* header = &(m_tracks->m_trackHeaders[trackId]);
        float* data = reinterpret_cast<float*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
        return Track(header, data);
    }
    __forceinline bool trackExists(int trackId) const { return m_tracks->m_masterHeader.m_numTracks > trackId; }
    __forceinline ConstTrack getTrack(int trackId) const
    {
        TrackHeader* header = &(m_tracks->m_trackHeaders[trackId]);
        float* data = reinterpret_cast<float*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
        return ConstTrack(header, data);
    }
    __forceinline const float* getBoneWeights() const
    {
        const ConstTrack trackInfo = getTrack(TRACK_POSE);
        return reinterpret_cast<const float*>(trackInfo.getDataQsTransform() + trackInfo.getNumData());
    }
    __forceinline const hkbGeneratorPartitionInfo& getPartitionInfo() const
    {
        return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(getBoneWeights() + HK_NEXT_MULTIPLE_OF(4, getNumBoneWeights()));
    }
    __forceinline int getNumBoneWeights() const
    {
        if (trackExists(TRACK_POSE))
        {
            return m_tracks->m_trackHeaders[TRACK_POSE].m_numData + 1;
        }
        return 0;
    }
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<hkaSkeletonMapper const >,hkContainerHeapAllocator> m_retargetingSkeletonMappers;   // 0x10
    hkRefPtr<hkaSkeleton const > m_animationSkeleton;   // 0x20
    hkRefPtr<hkaSkeletonMapper const > m_ragdollToAnimationSkeletonMapper;   // 0x28
    hkRefPtr<hkaSkeletonMapper const > m_animationToRagdollSkeletonMapper;   // 0x30
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;   // 0x38
    hkRefPtr<hkbCharacterData> m_data;   // 0x40
    hkRefPtr<hkaSkeleton const > m_unscaledAnimationSkeleton;   // 0x48
    hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;   // 0x50
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;   // 0x58
    hkCriticalSection* m_criticalSection;   // 0x60
};

class hkbGeneratorOutputUtils
{
public:
    static void copyTrackData(hkbGeneratorOutput const & from, hkbGeneratorOutput & to, bool copyPoseTrack);
};

class hkbLodUtils
{
public:
    static void initPoseFromPartialPoseLocal(hkbGeneratorOutput const & outputIn, hkaSkeleton const * skeleton, hkbGeneratorPartitionInfo const & partitionInfo, hkQsTransformf * poseLocalOut, int numPoseLocalOut);
};

typedef char hkl_size_world[sizeof(hkbWorld) == 320 ? 1 : -1];
typedef char hkl_off_world_acc[offsetof(hkbWorld, m_accumulateMotionState) == 305 ? 1 : -1];
typedef char hkl_size_char[sizeof(hkbCharacter) == 216 ? 1 : -1];
typedef char hkl_off_char_out[offsetof(hkbCharacter, m_generatorOutput) == 48 ? 1 : -1];
typedef char hkl_off_char_setup[offsetof(hkbCharacter, m_setup) == 120 ? 1 : -1];
typedef char hkl_size_setup[sizeof(hkbCharacterSetup) == 104 ? 1 : -1];
typedef char hkl_off_setup_skel[offsetof(hkbCharacterSetup, m_animationSkeleton) == 32 ? 1 : -1];
typedef char hkl_size_ctx[sizeof(hkbContext) == 96 ? 1 : -1];
typedef char hkl_size_out[sizeof(hkbGeneratorOutput) == 16 ? 1 : -1];
typedef char hkl_size_pinfo[sizeof(hkbGeneratorPartitionInfo) == 40 ? 1 : -1];

void hkbWorld::copyPoseToCharacters(hkbContext* contexts, hkbGeneratorOutput* generatorOutputs, float deltaTime, int numCharacters)
{
    for (int i = 0; i < numCharacters; i++)
    {
        hkbCharacter* character = contexts[i].m_character;
        hkbGeneratorOutput::Track wfmTrack = generatorOutputs[i].accessTrack(hkbGeneratorOutput::TRACK_WORLD_FROM_MODEL);
        float wfmOnFraction = wfmTrack.getOnFraction();
        wfmTrack.setOnFraction(0.0f);

        if (generatorOutputs[i].isValid(hkbGeneratorOutput::TRACK_POSE))
        {
            hkbGeneratorOutput::Track poseTrack = generatorOutputs[i].accessTrack(hkbGeneratorOutput::TRACK_POSE);
            float poseOnFraction = poseTrack.getOnFraction();
            poseTrack.setOnFraction(0.0f);

            hkbGeneratorOutputUtils::copyTrackData(generatorOutputs[i], *character->m_generatorOutput, false);

            poseTrack.setOnFraction(poseOnFraction);
        }
        else
        {
            hkbGeneratorOutputUtils::copyTrackData(generatorOutputs[i], *character->m_generatorOutput, false);
        }

        wfmTrack.setOnFraction(wfmOnFraction);

        if ((m_accumulateMotionState == hkbWorldEnums::ACCUMULATE_MOTION_DEFAULT) && (deltaTime != 0.0f))
        {
            const hkQsTransformf* srcWfm = generatorOutputs[i].getTrackData<hkQsTransformf>(hkbGeneratorOutput::TRACK_WORLD_FROM_MODEL);
            hkQsTransformf* dstWfm = character->m_generatorOutput->accessTrackData<hkQsTransformf>(hkbGeneratorOutput::TRACK_WORLD_FROM_MODEL);
            *dstWfm = *srcWfm;
        }

        const hkaSkeleton* skeleton = character->m_setup->m_animationSkeleton;
        if ((skeleton != 0) && generatorOutputs[i].isValid(hkbGeneratorOutput::TRACK_POSE))
        {
            const int numPoseLocalOut = character->m_generatorOutput->getNumPoseLocal();
            hkQsTransformf* poseLocalOut = character->m_generatorOutput->accessTrackData<hkQsTransformf>(hkbGeneratorOutput::TRACK_POSE);
            const hkbGeneratorOutput& outputIn = generatorOutputs[i];
            hkbLodUtils::initPoseFromPartialPoseLocal(outputIn, skeleton, outputIn.getPartitionInfo(), poseLocalOut, numPoseLocalOut);
        }
    }
}
