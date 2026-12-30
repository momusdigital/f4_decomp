// Functions of Havok/behavior/behavior/utils/hkbLodUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "hkbGeneratorOutput.h"

// @f4 0x1418a6420  Havok/behavior/behavior/utils/hkbLodUtils.cpp:91
namespace ns_hkbLodUtils_initPoseFromPartialPoseLocal_hkbGeneratorOutput_hkbGeneratorPartitionInfo {
// src: PC_PDB_2019 0x1418a6420 (names, params, local tempBoneWeights; layouts via Geiger-1 hklayout, hkbLodUtils.cpp:91-101)
// src: Project Anarchy 2013 Source/Behavior/Behavior/Generator/hkbGeneratorOutput.inl (inline accessors, as in our verified 0x1418a6340)
// src: Havok 2014.1.0 SDK Common/Base/Container/LocalArray/hkLocalArray.h (hkLocalArray)


class hkaSkeleton;
class hkbGeneratorOutput;

// Havok/behavior/behavior/utils/hkblodutils.h:21  (size 0x1)
class hkbLodUtils
{
public:
    static void initPoseFromPartialPoseLocal(hkbGeneratorOutput const & outputIn, hkaSkeleton const * skeleton, hkbGeneratorPartitionInfo const & partitionInfo, hkQsTransformf * poseLocalOut, int numPoseLocalOut);
    static void initPoseFromPartialPoseLocal(hkQsTransformf const * poseLocalIn, int numPoseLocal, float const * boneWeightsIn, hkaSkeleton const * skeleton, hkbGeneratorPartitionInfo const & partitionInfo, hkQsTransformf * poseLocalOut, int numPoseLocalOut, float * boneWeightsOut, bool fillInMissingBones);
};

// havok/source/behavior/behavior/generator/hkbgeneratoroutput.h:18  (size 0x10)
class hkbGeneratorOutput
{
public:
    enum TrackFlags {};   // enumerators are not in the PDB facts
    enum TrackTypes {};   // enumerators are not in the PDB facts
    // havok/source/behavior/behavior/generator/hkbgeneratoroutput.h:163  (size 0x10)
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
    // havok/source/behavior/behavior/generator/hkbgeneratoroutput.h:192  (size 0x10)
    struct TrackMasterHeader
    {
        int m_numBytes;   // 0x0
        int m_numTracks;   // 0x4
        char m_unused[8];   // 0x8
    };
    // havok/source/behavior/behavior/generator/hkbgeneratoroutput.h:211  (size 0x20)
    struct Tracks
    {
        hkbGeneratorOutput::TrackMasterHeader m_masterHeader;   // 0x0
        hkbGeneratorOutput::TrackHeader m_trackHeaders[1];   // 0x10
    };
    enum { TRACK_POSE = 2 };   // Project Anarchy 2013 hkbGeneratorOutput.h StandardTracks
    class ConstTrack
    {
    public:
        __forceinline ConstTrack(TrackHeader* header, float* data) : m_header(header), m_data(data) {}
        __forceinline const hkQsTransformf* getDataQsTransform() const { return reinterpret_cast<hkQsTransformf*>(m_data); }
        __forceinline int getNumData() const { return m_header->m_numData; }
        TrackHeader* m_header;
        float* m_data;
    };
    __forceinline bool trackExists(int trackId) const { return m_tracks->m_masterHeader.m_numTracks > trackId; }
    __forceinline ConstTrack getTrack(int trackId) const
    {
        TrackHeader* header = &(m_tracks->m_trackHeaders[trackId]);
        float* data = reinterpret_cast<float*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
        return ConstTrack(header, data);
    }
    __forceinline int getNumPoseLocal() const
    {
        if (trackExists(TRACK_POSE)) { return m_tracks->m_trackHeaders[TRACK_POSE].m_numData; }
        return 0;
    }
    __forceinline const hkQsTransformf* getPoseLocal() const
    {
        return reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }
    __forceinline const float* getBoneWeights() const
    {
        const ConstTrack trackInfo = getTrack(TRACK_POSE);
        return reinterpret_cast<const float*>(trackInfo.getDataQsTransform() + trackInfo.getNumData());
    }
    hkbGeneratorOutput::Tracks* m_tracks;   // 0x0
    bool m_deleteTracks;   // 0x8
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    T* m_localMemory;
    int m_initialCapacity;
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef char hkl_size1[sizeof(hkbGeneratorOutput) == 16 ? 1 : -1];
typedef char hkl_size2[sizeof(hkbGeneratorOutput::Tracks) == 32 ? 1 : -1];
typedef char hkl_off2_m_trackHeaders[offsetof(hkbGeneratorOutput::Tracks, m_trackHeaders) == 16 ? 1 : -1];
typedef char hkl_off3_m_numTracks[offsetof(hkbGeneratorOutput::TrackMasterHeader, m_numTracks) == 4 ? 1 : -1];
typedef char hkl_size4[sizeof(hkbGeneratorOutput::TrackHeader) == 16 ? 1 : -1];
typedef char hkl_off4_m_numData[offsetof(hkbGeneratorOutput::TrackHeader, m_numData) == 2 ? 1 : -1];
typedef char hkl_off4_m_dataOffset[offsetof(hkbGeneratorOutput::TrackHeader, m_dataOffset) == 4 ? 1 : -1];
typedef char hkl_off4_m_flags[offsetof(hkbGeneratorOutput::TrackHeader, m_flags) == 12 ? 1 : -1];

void hkbLodUtils::initPoseFromPartialPoseLocal(hkbGeneratorOutput const & outputIn, hkaSkeleton const * skeleton, hkbGeneratorPartitionInfo const & partitionInfo, hkQsTransformf * poseLocalOut, int numPoseLocalOut)
{
    const int numBoneWeights = numPoseLocalOut + 1;
    hkLocalArray<float> tempBoneWeights(numBoneWeights);
    tempBoneWeights.setSize(numBoneWeights);

    // track flag 0x10 has no name in Project Anarchy 2013 (its TrackFlags stop at 1<<2), so the game's test is kept as a value
    if (numPoseLocalOut > 0 && outputIn.trackExists(hkbGeneratorOutput::TRACK_POSE) &&
        (outputIn.m_tracks->m_trackHeaders[hkbGeneratorOutput::TRACK_POSE].m_flags.get() & 0x10) == 0)
    {
        initPoseFromPartialPoseLocal(outputIn.getPoseLocal(), outputIn.getNumPoseLocal(), outputIn.getBoneWeights(), skeleton,
            partitionInfo, poseLocalOut, numPoseLocalOut, tempBoneWeights.begin(), true);
    }
}
}   // namespace ns_hkbLodUtils_initPoseFromPartialPoseLocal_hkbGeneratorOutput_hkbGeneratorPartitionInfo

// @f4 0x1418a6620  Havok/behavior/behavior/utils/hkbLodUtils.cpp:110
namespace ns_hkbLodUtils_initPoseFromPartialPoseLocal_hkQsTransformf_float {
class hkaSkeleton;

template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
    {
        m_initialCapacity = capacity;
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};


class hkbLodUtils
{
public:
    static void __cdecl initPoseFromPartialPoseLocal(const hkQsTransform* poseLocalIn, int numPoseLocal,
                                                     const hkReal* boneWeightsIn, const hkaSkeleton* skeleton,
                                                     const hkbGeneratorPartitionInfo& partitionInfo,
                                                     hkQsTransform* poseLocalOut, int numPoseLocalOut);
    static void __cdecl initPoseFromPartialPoseLocal(const hkbGeneratorOutput& outputIn, const hkaSkeleton* skeleton,
                                                     const hkbGeneratorPartitionInfo& partitionInfo,
                                                     hkQsTransform* poseLocalOut, int numPoseLocalOut);
    static void __cdecl initPoseFromPartialPoseLocal(const hkQsTransform* poseLocalIn, int numPoseLocal,
                                                     const hkReal* boneWeightsIn, const hkaSkeleton* skeleton,
                                                     const hkbGeneratorPartitionInfo& partitionInfo,
                                                     hkQsTransform* poseLocalOut, int numPoseLocalOut,
                                                     hkReal* boneWeightsOut, bool fillInMissingBones);
};

// src: PC_PDB_2019 0x1418a6620
void hkbLodUtils::initPoseFromPartialPoseLocal(const hkQsTransform* poseLocalIn, int numPoseLocal, const hkReal* boneWeightsIn,
                                               const hkaSkeleton* skeleton, const hkbGeneratorPartitionInfo& partitionInfo,
                                               hkQsTransform* poseLocalOut, int numPoseLocalOut)
{
    hkLocalArray<hkReal> tempBoneWeights(numPoseLocalOut + 1);
    tempBoneWeights.setSize(numPoseLocalOut + 1);

    initPoseFromPartialPoseLocal(poseLocalIn, numPoseLocal, boneWeightsIn, skeleton, partitionInfo, poseLocalOut,
                                 numPoseLocalOut, tempBoneWeights.begin(), true);
}
}   // namespace ns_hkbLodUtils_initPoseFromPartialPoseLocal_hkQsTransformf_float
