#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbVariableBindingSet.h"
#include "types/hkLocalFrame.h"


static __forceinline void blendAddMulExtracted(hkQsTransformf& dst, const hkQsTransformf& other, hkSimdFloat32Parameter weight)
{
    dst.m_translation.addMul(weight, other.m_translation);
    dst.m_scale.addMul(weight, other.m_scale);
    const hkQuadFloat32 _a = _mm_load_ps(reinterpret_cast<const float*>(&dst.m_rotation.m_vec));
    const hkQuadFloat32 _x2 = _mm_mul_ps(_a, other.m_rotation.m_vec.m_quad);
    const hkQuadFloat32 _s0 = _mm_add_ps(_mm_shuffle_ps(_x2,_x2,(((1)<<6)|((0)<<4)|((3)<<2)|((2)))), _x2);
    const hkQuadFloat32 _s1 = _mm_shuffle_ps(_s0,_s0,(((2)<<6)|((3)<<4)|((0)<<2)|((1))));
    const hkVector4fComparison ltz = hkSimdFloat32::convert(_mm_add_ps(_s0,_s1)).lessZero();
    hkVector4f polarityRotation; polarityRotation.setFlipSign(other.m_rotation.m_vec, ltz);
    dst.m_rotation.m_vec.addMul(weight, polarityRotation);
}

class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbGenerator;

template <typename T>
class hkFixedArray
{
public:
    hkPadSpu<T*> m_data;
    hkPadSpu<int> m_size;

    inline T* begin() { return m_data; }
    inline const T* begin() const { return m_data; }
    inline T& operator[](int i) { return m_data[i]; }
    inline const T& operator[](int i) const { return m_data[i]; }
    inline int getSize() const { return m_size; }
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    __forceinline hkLocalBuffer(int n, const char* name = 0)
    {
        this->m_data = hkAllocateStack<T>(n, name);
        this->m_size = n;
    }

    __forceinline ~hkLocalBuffer()
    {
        hkDeallocateStack<T>(this->m_data, this->m_size);
    }
};

class hkMonitorStream
{
public:
    typedef hkUint32 TimerValue;

    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        TimerValue m_time0;
        TimerValue m_time1;
        inline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    static hkMonitorStream& __cdecl getInstance()
    {
        extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
        return *hkMonitorStream__m_instance.getData();
    }

    inline char* __cdecl getEnd() { return m_end.val(); }
    inline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
    inline hkBool __cdecl memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    inline void __cdecl setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

class hkTimeListFunctionHelper
{
public:
    inline hkTimeListFunctionHelper(hkMonitorStream* streamPtr)
        : m_streamPtr(streamPtr)
    {
    }

    inline ~hkTimeListFunctionHelper()
    {
        if (m_streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
            h->m_commandAndMonitor = "lt";
            h->setTime();
            m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    hkMonitorStream* m_streamPtr;
};

#define HK_TIMER_BEGIN_LIST(NAME, FIRSTSPLIT) hkMonitorStream& mStream = hkMonitorStream::getInstance(); hkTimeListFunctionHelper _hkTimeListFunctionHelper(&mStream); { if (mStream.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "Lt" NAME; h->m_nameOfFirstSplit = "St" FIRSTSPLIT; h->setTime(); mStream.setEnd(reinterpret_cast<char*>(h + 1)); } }

#define HK_TIMER_SPLIT_LIST(NAME) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "St" NAME; h->setTime(); mStream.setEnd(reinterpret_cast<char*>(h + 1)); } }

template <typename Storage>
struct hkBitFieldStorage
{
    Storage m_words;
    int m_numBits;
    inline hkBitFieldStorage(hkUint32* buffer, int numWords, int numBits)
        : m_words(buffer, numWords, numWords | hkArrayBase<hkUint32>::DONT_DEALLOCATE_FLAG)
        , m_numBits(numBits)
    {}
};
template <typename Storage>
class hkBitFieldBase
{
public:
    inline hkBitFieldBase(hkUint32* buffer, int numWords, int numBits) : m_storage(buffer, numWords, numBits) {}
    inline hkBool32 get(int bitIndex) const { return (m_storage.m_words[bitIndex >> 5] >> (bitIndex & 31)) & 1; }
    Storage m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >
{
public:
    typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > > Base;
    inline hkBitField(hkUint32* buffer, int numWords, int numBits) : Base(buffer, numWords, numBits) {}
};

class hkbGeneratorPartitionInfo
{
public:
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;

    inline bool hasPartitions() const
    {
        return m_numMaxPartitions > 0;
    }

    inline hkInt16 getNumBones() const
    {
        return m_numBones;
    }

    inline hkInt16 getMaxNumPartitions() const
    {
        return m_numMaxPartitions;
    }

    inline bool hasPartitionIndex(const hkInt16 partitionIndex) const
    {
        hkBitField bitField(const_cast<hkUint32*>(m_partitionMask), 1, 32);
        return (m_numMaxPartitions <= 0) || (bitField.get(partitionIndex) != 0);
    }
};

struct hkbGeneratorOutput::Tracks
{
    enum TrackFlags
    {
        TRACK_FLAG_ADDITIVE_POSE = 1,
        TRACK_FLAG_ADDITIVE_DEPRECATED_POSE = 2,
        TRACK_FLAG_PALETTE = 4,
        TRACK_FLAG_SPARSE = 8,
        TRACK_FLAG_DISABLED = 16
    };

    enum TrackTypes
    {
        TRACK_TYPE_REAL = 0,
        TRACK_TYPE_QSTRANSFORM = 1,
        TRACK_TYPE_BINARY = 2
    };

    struct TrackMasterHeader
    {
        int m_numBytes;
        int m_numTracks;
        hkInt8 m_unused[8];
    };

    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkFlags<TrackFlags, hkInt8> m_flags;
        hkEnum<TrackTypes, hkInt8> m_type;
    };

    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];
};

class hkbGeneratorOutputAccess : public hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    class ConstTrack
    {
    public:
        Tracks::TrackHeader* m_header;
        hkReal* m_data;

        inline ConstTrack(Tracks::TrackHeader* header, hkReal* data)
            : m_header(header), m_data(data) {}
        inline int getNumData() const { return m_header->m_numData; }
        inline const hkQsTransformf* getDataQsTransform() const { return reinterpret_cast<const hkQsTransformf*>(m_data); }
        inline const hkReal* getDataReal() const { return m_data; }
    };

    class Track : public ConstTrack
    {
    public:
        inline Track(Tracks::TrackHeader* header, hkReal* data)
            : ConstTrack(header, data) {}
        inline hkQsTransformf* accessDataQsTransform() { return reinterpret_cast<hkQsTransformf*>(m_data); }
        inline hkReal* accessDataReal() { return m_data; }
    };

    inline void setValid(int trackIndex)
    {
        m_tracks->m_trackHeaders[trackIndex].m_onFraction = 1.0f;
    }

    __forceinline bool trackExists(int trackIndex) const
    {
        return (m_tracks->m_masterHeader.m_numTracks > trackIndex) &&
               (m_tracks->m_trackHeaders[trackIndex].m_flags.noneIsSet(Tracks::TRACK_FLAG_DISABLED));
    }

    inline ConstTrack getTrack(int trackIndex) const
    {
        Tracks::TrackHeader* header = &m_tracks->m_trackHeaders[trackIndex];
        hkReal* data = reinterpret_cast<hkReal*>(hkAddByteOffset(m_tracks, m_tracks->m_trackHeaders[trackIndex].m_dataOffset));
        return ConstTrack(header, data);
    }

    inline Track accessTrack(int trackIndex)
    {
        Tracks::TrackHeader* header = &m_tracks->m_trackHeaders[trackIndex];
        hkReal* data = reinterpret_cast<hkReal*>(hkAddByteOffset(m_tracks, m_tracks->m_trackHeaders[trackIndex].m_dataOffset));
        return Track(header, data);
    }

    inline const hkQsTransformf* getTrackDataQsTransform(int trackIndex) const
    {
        return reinterpret_cast<const hkQsTransformf*>(hkAddByteOffsetConst(m_tracks, m_tracks->m_trackHeaders[trackIndex].m_dataOffset));
    }

    inline const hkQsTransformf& getWorldFromModel() const { return *getTrackDataQsTransform(TRACK_WORLD_FROM_MODEL); }
    inline const hkQsTransformf& getExtractedMotion() const { return *getTrackDataQsTransform(TRACK_EXTRACTED_MOTION); }
    inline const hkQsTransformf* getPoseLocal() const { return getTrack(TRACK_POSE).getDataQsTransform(); }

    inline const hkReal* getBoneWeights() const
    {
        ConstTrack t = getTrack(TRACK_POSE);
        return reinterpret_cast<const hkReal*>(t.getDataQsTransform() + t.getNumData());
    }

    inline const hkbGeneratorPartitionInfo& getPartitionInfo() const
    {
        return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(
            getBoneWeights() + HK_NEXT_MULTIPLE_OF(4, getNumBoneWeights()));
    }

    inline int getNumTracks() const
    {
        return m_tracks->m_masterHeader.m_numTracks;
    }

    inline int getNumPoseLocal() const
    {
        return getNumData(TRACK_POSE);
    }

    __forceinline int getNumBoneWeights() const
    {
        if (trackExists(TRACK_POSE))
        {
            return m_tracks->m_trackHeaders[TRACK_POSE].m_numData + 1;
        }
        return 0;
    }

    inline int getNumData(int trackIndex) const
    {
        if (trackExists(trackIndex))
        {
            return m_tracks->m_trackHeaders[trackIndex].m_numData;
        }
        return 0;
    }

    inline hkQsTransformf* accessTrackDataQsTransform(int trackIndex)
    {
        return reinterpret_cast<hkQsTransformf*>(hkAddByteOffset(m_tracks, m_tracks->m_trackHeaders[trackIndex].m_dataOffset));
    }

    inline hkQsTransformf& accessWorldFromModel() { return *accessTrackDataQsTransform(TRACK_WORLD_FROM_MODEL); }
    inline hkQsTransformf& accessExtractedMotion() { return *accessTrackDataQsTransform(TRACK_EXTRACTED_MOTION); }
    inline hkQsTransformf* accessPoseLocal() { return reinterpret_cast<hkQsTransformf*>(m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset + reinterpret_cast<char*>(m_tracks)); }

    inline hkReal* accessBoneWeights()
    {
        Track t = accessTrack(TRACK_POSE);
        return hkAddByteOffset(t.accessDataReal(), t.getNumData() * sizeof(hkQsTransformf));
    }

    inline void setPoseAdditive(hkInt8 additiveFlag)
    {
        if ((additiveFlag == Tracks::TRACK_FLAG_ADDITIVE_POSE) ^
            (additiveFlag == Tracks::TRACK_FLAG_ADDITIVE_DEPRECATED_POSE))
        {
            m_tracks->m_trackHeaders[TRACK_POSE].m_flags.orWith(additiveFlag);
        }
    }

    inline bool isPoseAdditive() const
    {
        return m_tracks->m_trackHeaders[TRACK_POSE].m_flags.anyIsSet(
            Tracks::TRACK_FLAG_ADDITIVE_POSE | Tracks::TRACK_FLAG_ADDITIVE_DEPRECATED_POSE);
    }

    __forceinline hkInt8 getPoseAdditive() const
    {
        const hkInt8 flags = m_tracks->m_trackHeaders[TRACK_POSE].m_flags.get();
        if (flags & (Tracks::TRACK_FLAG_ADDITIVE_POSE | Tracks::TRACK_FLAG_ADDITIVE_DEPRECATED_POSE))
        {
            return (flags & Tracks::TRACK_FLAG_ADDITIVE_POSE)
                ? static_cast<hkInt8>(Tracks::TRACK_FLAG_ADDITIVE_POSE)
                : static_cast<hkInt8>(Tracks::TRACK_FLAG_ADDITIVE_DEPRECATED_POSE);
        }
        return 0;
    }

    __forceinline void clearPoseData()
    {
        if (trackExists(TRACK_POSE))
        {
            hkVector4f zero = hkVector4f::getZero();
            hkString::memSet16(
                accessPoseLocal(),
                &zero,
                static_cast<int>((static_cast<hk_size_t>(getNumPoseLocal()) * sizeof(hkQsTransformf)) >> 4));
            hkString::memSet4(
                accessBoneWeights(),
                0,
                static_cast<int>((static_cast<hk_size_t>(getNumBoneWeights()) * sizeof(hkReal)) >> 2));
        }
    }
};

struct hkaBone
{
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;
        hkInt16 m_boneIndex;
    };

    struct Partition
    {
        hkStringPtr m_name;
        hkInt16 m_startBoneIndex;
        hkInt16 m_numBones;

        inline Partition(hkInt16 startBoneIndex, hkInt16 numBones)
            : m_name(0)
            , m_startBoneIndex(startBoneIndex)
            , m_numBones(numBones)
        {
        }
    };

    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<hkReal> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbBoneWeightArray : public hkbBindable
{
public:
    hkArray<hkReal> m_boneWeights;
};

class hkbLayer : public hkbBindable
{
public:
    hkbGenerator* m_generator;
    hkReal m_weight;
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;
    hkReal m_fadeInDuration;
    hkReal m_fadeOutDuration;
    int m_onEventId;
    int m_offEventId;
    hkBool m_onByDefault;
    hkBool m_useMotion;
    hkBool m_forceFullFadeDurations;
};

class hkbLayerGenerator : public hkbGenerator
{
public:
    enum LayerFlagBits
    {
        FLAG_SYNC = 1
    };

    struct LayerInternalState
    {
        enum FadingState
        {
            FADING_STATE_NONE = 0,
            FADING_STATE_IN = 1,
            FADING_STATE_OUT = 2
        };

        hkReal m_weight;
        hkReal m_timeElapsed;
        hkReal m_onFraction;
        hkEnum<FadingState, hkInt8> m_fadingState;
        hkBool m_useMotion;
        hkBool m_syncNextFrame;
        hkBool m_isActive;
    };

    hkArray<hkbLayer*> m_layers;
    hkInt16 m_indexOfSyncMasterChild;
    hkFlags<LayerFlagBits, hkUint16> m_flags;
    int m_numActiveLayers;
    hkArray<LayerInternalState> m_layerInternalStates;
    hkBool m_initSync;

    inline hkReal getBoneWeight(int layerIndex, int boneIndex) const
    {
        return (m_layers[layerIndex]->m_boneWeights != 0 && m_layers[layerIndex]->m_boneWeights->m_boneWeights.getSize() > boneIndex)
            ? m_layers[layerIndex]->m_boneWeights->m_boneWeights[boneIndex]
            : 1.0f;
    }
};

class hkbGeneratorOutputUtils
{
public:
    static void __cdecl copyGeneratorOutput(const hkbGeneratorOutput& source, hkbGeneratorOutput& destination);
    static void __cdecl zeroTracks(hkbGeneratorOutput& output);
    static int __cdecl computeNumSparseTrackWeights(const hkbGeneratorOutput& output);
    static void __cdecl blendInTracks(const hkbGeneratorOutput& input, hkReal weight, hkbGeneratorOutput& output, hkReal* trackWeights, hkReal* sparseTrackWeights, hkUint32 flags);
    static bool __cdecl isOutputPoseDense(hkReal* boneWeights, int numBones);
    static void __cdecl normalizeTracks(hkReal* trackWeights, hkReal* sparseTrackWeights, hkbGeneratorOutput& output);
    static void __cdecl normalizeTracksOnFraction(hkReal totalWeight, hkbGeneratorOutput& output);
};

class hkbLodUtils
{
public:
    static void __cdecl fillWeights(int numBones, hkReal* boneWeights);
};

static __forceinline void __cdecl copyQuads(void* dst, const void* src, int numQuads)
{
    const char* srcBytes = reinterpret_cast<const char*>(src);
    const char* dstBytes = reinterpret_cast<const char*>(dst);
    const ptrdiff_t byteOffset = dstBytes - srcBytes;
    int i = 0;
    do
    {
        *reinterpret_cast<hkQuadFloat32*>(const_cast<char*>(srcBytes) + byteOffset + i * 16) = *reinterpret_cast<const hkQuadFloat32*>(srcBytes + i * 16);
        ++i;
    }
    while (--numQuads > 0);
}
void __cdecl addInPartitions(const hkQsTransformf* partitionPose, hkInt16 numBones, const hkReal* partitionSpaceBoneWeights, hkUint8 additiveFlag, int trackOutputOffset, hkQsTransformf* outputPose);
void __cdecl blendInPartitions(const hkQsTransformf* partitionPose, int numBones, const hkReal* partitionSpaceBoneWeights, int trackOutputOffset, hkQsTransformf* outputPose, hkReal* outputBoneWeights);

// identity transform storage of hkQsTransformf (translation 0, rotation identity, scale 1)
extern hkFloat32 hkQsTransformf_identityStorage_2[];

extern "C" int __cdecl hkError_messageWarning(int id, const char* description, const char* file, int line);

class hkbLayerGeneratorUtils
{
public:
    static void __cdecl generateInternal(
        const hkbLayerGenerator& gen,
        const hkaSkeleton& skeleton,
        const hkQsTransformf& initialWorldFromModel,
        const hkbGeneratorOutput** activeChildrenOutput,
        hkbGeneratorOutput& output);
};

// src: PC_PDB_2019 0x141fcda20
void __cdecl hkbLayerGeneratorUtils::generateInternal(
    const hkbLayerGenerator& gen,
    const hkaSkeleton& skeleton,
    const hkQsTransformf& initialWorldFromModel,
    const hkbGeneratorOutput** activeChildrenOutput,
    hkbGeneratorOutput& output)
{
    HK_TIMER_BEGIN_LIST("hkbLayerGeneratorUtils::generateInternal", "init");

    const int numActiveLayers = gen.m_numActiveLayers;
    hkLocalBuffer<int> activeLayerIndices(numActiveLayers);

    int activeLayerCount = 0;
    const int numLayers = gen.m_layers.getSize();
    for (int i = 0; i < numLayers; ++i)
    {
        if (gen.m_layerInternalStates[i].m_isActive)
        {
            activeLayerIndices[activeLayerCount++] = i;
        }
    }

    if (numActiveLayers == 1)
    {
        if (&output != activeChildrenOutput[0])
        {
            hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);
        }

        const hkbLayer* layer = gen.m_layers[activeLayerIndices[0]];
        if (!layer->m_useMotion)
        {
            static_cast<hkbGeneratorOutputAccess&>(output).accessWorldFromModel() = initialWorldFromModel;
            if (static_cast<hkbGeneratorOutputAccess&>(output).trackExists(hkbGeneratorOutputAccess::TRACK_EXTRACTED_MOTION))
            {
                static_cast<hkbGeneratorOutputAccess&>(output).accessExtractedMotion().setIdentity();
            }
        }

        const int numPoseLocal = static_cast<hkbGeneratorOutputAccess&>(output).getNumPoseLocal();
        if (numPoseLocal > 0)
        {
            hkReal* boneWeights = static_cast<hkbGeneratorOutputAccess&>(output).accessBoneWeights();

            int numLayerBoneWeights = 0;
            const hkReal* layerBoneWeights = 0;

            if (layer->m_boneWeights != 0)
            {
                numLayerBoneWeights = layer->m_boneWeights->m_boneWeights.getSize();
                layerBoneWeights = layer->m_boneWeights->m_boneWeights.begin();
            }

            bool isDense = true;
            for (int i = 0; i < numPoseLocal; ++i)
            {
                const hkReal w = (i < numLayerBoneWeights) ? layerBoneWeights[i] : 1.0f;
                boneWeights[i] *= w;
                isDense &= (boneWeights[i] != 0.0f) ? true : false;
            }

            boneWeights[numPoseLocal] = static_cast<hkReal>(isDense);
        }

    }
    else
    {
    HK_TIMER_SPLIT_LIST("ZeroTracks");

    hkbGeneratorOutputUtils::zeroTracks(output);

    static_cast<hkbGeneratorOutputAccess&>(output).setValid(hkbGeneratorOutputAccess::TRACK_WORLD_FROM_MODEL);
    static_cast<hkbGeneratorOutputAccess&>(output).accessWorldFromModel().setZero();

    if (static_cast<hkbGeneratorOutputAccess&>(output).trackExists(hkbGeneratorOutputAccess::TRACK_EXTRACTED_MOTION))
    {
        static_cast<hkbGeneratorOutputAccess&>(output).setValid(hkbGeneratorOutputAccess::TRACK_EXTRACTED_MOTION);
        static_cast<hkbGeneratorOutputAccess&>(output).accessExtractedMotion().setZero();
    }

    HK_TIMER_SPLIT_LIST("Compute motion");

    hkReal worldFromModelWeightRemaining = 1.0f;
    hkReal additiveWorldFromModelWeightRemaining = 1.0f;
    hkReal totalWorldFromModelWeight = 0.0f;

    for (int i = numActiveLayers - 1; (i >= 0) && (worldFromModelWeightRemaining > 0.0f); --i)
    {
        const hk_size_t layerIndex = activeLayerIndices[i];
        const hkReal layerWeight = gen.m_layerInternalStates[static_cast<int>(layerIndex)].m_weight;
        if (layerWeight > 0.0f)
        {
            const hkbGeneratorOutput* layerOutput = activeChildrenOutput[i];
            hkReal weight = static_cast<hkReal>(gen.m_layerInternalStates[static_cast<int>(layerIndex)].m_useMotion != false) * layerWeight;

            hkReal& weightRemaining = static_cast<const hkbGeneratorOutputAccess*>(layerOutput)->isPoseAdditive()
                ? additiveWorldFromModelWeightRemaining
                : worldFromModelWeightRemaining;
            if (weightRemaining - weight < 0.0f)
            {
                weight = weightRemaining;
            }

            static_cast<hkbGeneratorOutputAccess&>(output).accessWorldFromModel().blendAddMul(static_cast<const hkbGeneratorOutputAccess*>(layerOutput)->getWorldFromModel(), weight);
            if (static_cast<hkbGeneratorOutputAccess&>(output).trackExists(hkbGeneratorOutputAccess::TRACK_EXTRACTED_MOTION))
            {
                blendAddMulExtracted(static_cast<hkbGeneratorOutputAccess&>(output).accessExtractedMotion(), static_cast<const hkbGeneratorOutputAccess*>(layerOutput)->getExtractedMotion(), weight);
            }

            weightRemaining -= weight;
            totalWorldFromModelWeight += weight;
        }
    }

    HK_TIMER_SPLIT_LIST("normalize motion");

    if (totalWorldFromModelWeight < 1.192092896e-07f)
    {
        static_cast<hkbGeneratorOutputAccess&>(output).accessWorldFromModel() = initialWorldFromModel;
        if (static_cast<hkbGeneratorOutputAccess&>(output).trackExists(hkbGeneratorOutputAccess::TRACK_EXTRACTED_MOTION))
        {
            static_cast<hkbGeneratorOutputAccess&>(output).accessExtractedMotion() = *reinterpret_cast<const hkQsTransformf*>(hkQsTransformf_identityStorage_2);
        }
    }
    else
    {
        static_cast<hkbGeneratorOutputAccess&>(output).accessWorldFromModel().blendNormalize(totalWorldFromModelWeight);
        if (static_cast<hkbGeneratorOutputAccess&>(output).trackExists(hkbGeneratorOutputAccess::TRACK_EXTRACTED_MOTION))
        {
            hkQsTransformf& em = static_cast<hkbGeneratorOutputAccess&>(output).accessExtractedMotion();
            em.blendNormalize(totalWorldFromModelWeight);
        }
    }

    const hkInt16 numOutputBones = static_cast<hkInt16>(static_cast<hkbGeneratorOutputAccess&>(output).getNumPoseLocal());
    if (numOutputBones == 0)
    {
        return;
    }

    HK_TIMER_SPLIT_LIST("Initialize tracks for pose");

    hkReal totalWeight = 0.0f;
    const int numTracks = static_cast<hkbGeneratorOutputAccess&>(output).getNumTracks();
    hkLocalBuffer<hkReal> trackWeights(numTracks);
    hkString::memSet4(trackWeights.begin(), 0, numTracks);

    const int numSparseTrackWeights = hkbGeneratorOutputUtils::computeNumSparseTrackWeights(output);
    hkLocalBuffer<hkReal> sparseTrackWeights(numSparseTrackWeights);

    static_cast<hkbGeneratorOutputAccess&>(output).setValid(hkbGeneratorOutputAccess::TRACK_POSE);
    static_cast<hkbGeneratorOutputAccess&>(output).clearPoseData();

    hkQsTransformf* outputPose = static_cast<hkbGeneratorOutputAccess&>(output).accessPoseLocal();
    hkReal* outputBoneWeights = static_cast<hkbGeneratorOutputAccess&>(output).accessBoneWeights();
    const hkbGeneratorPartitionInfo& outputPartitionInfo = static_cast<hkbGeneratorOutputAccess&>(output).getPartitionInfo();

    const bool hasPartitions = outputPartitionInfo.hasPartitions();
    const int numPartitions = hasPartitions ? outputPartitionInfo.getMaxNumPartitions() : 1;

    hkInt16 numBonesInSkeleton = static_cast<hkInt16>(skeleton.m_bones.getSize());
    hkLocalBuffer<hkReal> boneWeightsRemaining(numBonesInSkeleton);
    for (int i = 0; i < numBonesInSkeleton; ++i)
    {
        boneWeightsRemaining[i] = 1.0f;
    }

    HK_TIMER_SPLIT_LIST("Set Additive PoseBuffer to Identity");

    hkInt16 numAdditiveBones = hasPartitions ? outputPartitionInfo.getNumBones() : numBonesInSkeleton;
    hkLocalBuffer<hkQsTransformf> additivePose(numAdditiveBones);
    hkLocalBuffer<hkReal> additiveBoneWeightsRemaining(numAdditiveBones);
    for (int i = 0; i < numAdditiveBones; ++i)
    {
        additivePose[i].setIdentity();
        additiveBoneWeightsRemaining[i] = 1.0f;
    }

    hkInt8 additiveFlag = 0;
    bool hasRegularLayer = false;

    HK_TIMER_SPLIT_LIST("Layer loop");

    for (int i = numActiveLayers - 1; i >= 0; --i)
    {
        const int layerIndex = activeLayerIndices[i];
        const hkReal layerWeight = gen.m_layerInternalStates[layerIndex].m_weight;
        if (layerWeight > 0.0f)
        {
            const hkbGeneratorOutput* layerOutput = activeChildrenOutput[i];
            const bool isAdditive = static_cast<const hkbGeneratorOutputAccess*>(layerOutput)->isPoseAdditive();
            const hkbGeneratorPartitionInfo& layerPartitionInfo = static_cast<const hkbGeneratorOutputAccess*>(layerOutput)->getPartitionInfo();
            hkLocalBuffer<hkReal> partitionSpaceBoneWeights(static_cast<hkbGeneratorOutputAccess&>(output).getNumBoneWeights());
            const hkReal* layerBoneWeights = static_cast<const hkbGeneratorOutputAccess*>(layerOutput)->getBoneWeights();

            hkInt16 layerBoneOffset = 0;
            hkInt16 outputBoneOffset = 0;
            for (hkInt16 partitionIdx = 0; (partitionIdx < numPartitions) && (outputBoneOffset < numOutputBones); ++partitionIdx)
            {
                if (!outputPartitionInfo.hasPartitionIndex(partitionIdx))
                {
                    continue;
                }

                const hkInt16 layerPartitionIdx = hasPartitions ? partitionIdx : 0;
                hkaSkeleton::Partition partition = hasPartitions
                    ? skeleton.m_partitions[partitionIdx]
                    : hkaSkeleton::Partition(0, numOutputBones);

                if (layerPartitionInfo.hasPartitionIndex(layerPartitionIdx))
                {
                    const hkInt16 numBonesInPartition = hkMath::min2(static_cast<hkInt16>(numOutputBones - outputBoneOffset), partition.m_numBones);
                    const int numBones = numBonesInPartition;
                    int layerTrackIdx = layerBoneOffset;
                    bool anyBoneHasWeight = false;
                    for (int boneIdx = partition.m_startBoneIndex; boneIdx < partition.m_startBoneIndex + numBones; ++boneIdx)
                    {
                        hkReal w = layerWeight * layerBoneWeights[layerTrackIdx] * gen.getBoneWeight(layerIndex, boneIdx);
                        hkReal& rem = isAdditive ? additiveBoneWeightsRemaining[boneIdx] : boneWeightsRemaining[boneIdx];
                        if (rem <= w) { w = rem; }
                        partitionSpaceBoneWeights[layerTrackIdx - layerBoneOffset + outputBoneOffset] = w;
                        rem -= w;
                        anyBoneHasWeight |= (partitionSpaceBoneWeights[layerTrackIdx - layerBoneOffset + outputBoneOffset] > 0.0f);
                        ++layerTrackIdx;
                    }

                    if (anyBoneHasWeight)
                    {
                        if (isAdditive)
                        {
                            if (additiveFlag != 0 && additiveFlag != static_cast<const hkbGeneratorOutputAccess*>(layerOutput)->getPoseAdditive())
                            {
                                char assertBuf[512];
                                hkErrStream ostr(assertBuf, 512);
                                ostr << "Trying to mix deprecated and current additive animations while layering, this is not supported. Older assets must be re-exported.";
                                hkError_messageWarning(0xabe00008, assertBuf, "Generator\\Blender\\Layer\\hkbLayerGeneratorUtils.cpp", 394);
                            }
                            additiveFlag = static_cast<const hkbGeneratorOutputAccess*>(layerOutput)->getPoseAdditive();
                            addInPartitions(
                                static_cast<const hkbGeneratorOutputAccess*>(layerOutput)->getPoseLocal() + layerBoneOffset,
                                numBonesInPartition,
                                &partitionSpaceBoneWeights[outputBoneOffset],
                                static_cast<hkUint8>(additiveFlag),
                                outputBoneOffset,
                                additivePose.begin());
                        }
                        else
                        {
                            hasRegularLayer = true;
                            blendInPartitions(
                                static_cast<const hkbGeneratorOutputAccess*>(layerOutput)->getPoseLocal() + layerBoneOffset,
                                numBonesInPartition,
                                &partitionSpaceBoneWeights[outputBoneOffset],
                                outputBoneOffset,
                                outputPose,
                                outputBoneWeights);
                        }
                    }

                    layerBoneOffset += partition.m_numBones;
                }

                outputBoneOffset += partition.m_numBones;
            }

            totalWeight += layerWeight;
            hkbGeneratorOutputUtils::blendInTracks(*layerOutput, layerWeight, output, trackWeights.begin(), sparseTrackWeights.begin(), 1);
        }
    }

    HK_TIMER_SPLIT_LIST("normalize pose");

    const bool isDense = hkbGeneratorOutputUtils::isOutputPoseDense(outputBoneWeights, numOutputBones);
    outputBoneWeights[numOutputBones] = static_cast<hkReal>(isDense);
    if (hasRegularLayer)
    {
        if (isDense)
        {
            hkQsTransformf::fastRenormalizeBatch(outputPose, outputBoneWeights, static_cast<hkUint32>(numOutputBones));
        }
        else
        {
            for (int i = 0; i < numOutputBones; ++i)
            {
                if (outputBoneWeights[i] > 0.0f)
                {
                    hkSimdFloat32 invW;
                    invW.setDiv<HK_ACC_MID, HK_DIV_IGNORE>(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), outputBoneWeights[i]);
                    outputPose[i].m_translation.mul(invW);
                    outputPose[i].m_scale.mul(invW);
                    outputPose[i].m_rotation.normalize();
                }
                else
                {
                    outputPose[i].m_rotation.setIdentity();
                }
            }
        }

        HK_TIMER_SPLIT_LIST("blend in additive pose");

        if (additiveFlag != 0)
        {
            hkLocalBuffer<hkReal> weights(numOutputBones);
            hkbLodUtils::fillWeights(numOutputBones, weights.begin());
            addInPartitions(additivePose.begin(), numOutputBones, weights.begin(), static_cast<hkUint8>(additiveFlag), 0, outputPose);
        }

        hkbGeneratorOutputUtils::normalizeTracks(trackWeights.begin(), sparseTrackWeights.begin(), output);
        hkbGeneratorOutputUtils::normalizeTracksOnFraction(totalWeight, output);
    }
    else if (additiveFlag != 0)
    {
        HK_TIMER_SPLIT_LIST("copy additive pose to output");

        copyQuads(outputPose, additivePose.begin(), static_cast<int>((static_cast<hk_size_t>(numOutputBones) * sizeof(hkQsTransformf)) >> 4));
        hkbLodUtils::fillWeights(numOutputBones, outputBoneWeights);
        static_cast<hkbGeneratorOutputAccess&>(output).setPoseAdditive(additiveFlag);
    }
    }
}
