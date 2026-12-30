// Functions of Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimationCtor in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkaAnimatedReferenceFrame.h"

// @f4 0x141fa3bf0  Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimationCtor.cpp:337
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/PredictiveCompressed/hkaPredictiveCompressedAnimation.h and
// hkaPredictiveCompressedAnimation.inl, Animation/Animation/Animation/PredictiveCompressed/hkaPredictiveCompressedAnimationUtil.inl,
// Animation/Internal/Compression/Predictive/hkaPredictiveBlockCompression.h,
// Animation/Animation/Animation/hkaAnimation.h and the layouts recorded for this function.

extern const char str_Your_skeleton_does_not_have_reference_fl[]; // warning text (no PDB name)
extern const char str_Animation_PredictiveCompressed_hkaPredic[]; // source file string (no PDB name)
extern const char str_empty_60[]; // ratio separator string (no PDB name)
extern const char str_1[]; // ratio closing string (no PDB name)
extern const char str_empty_39[]; // animated count separator string (no PDB name)

extern hkError* hkSingleton_hkError_s_instance; // hkSingleton<hkError>::s_instance
int hkError_messageWarning(int id, const char* description, const char* file, int line); // hkError::messageWarning

class hkaSkeleton;
class hkaAnimationBinding;
class hkaInterleavedUncompressedAnimation;

namespace hkaPredictiveCompressedAnimationUtil
{
    class Range;
}

struct hkaBone
{
    hkStringPtr m_name;
    int m_lockTranslation;
    int m_unknown0008;
};

class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType
    {
        HK_UNKNOWN_ANIMATION = 0,
        HK_INTERLEAVED_ANIMATION = 1,
        HK_MIRRORED_ANIMATION = 2,
        HK_SPLINE_COMPRESSED_ANIMATION = 3,
        HK_QUANTIZED_COMPRESSED_ANIMATION = 4,
        HK_PREDICTIVE_COMPRESSED_ANIMATION = 5,
        HK_REFERENCE_POSE_ANIMATION = 6
    };
    struct DataChunk;
    struct TrackAnnotation;
    struct AnnotationTrack;

    virtual void sampleTracks(hkReal time, hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const;
    virtual void samplePartialTracks(hkReal time, unsigned int tracks, hkQsTransformf* transformTracksOut, unsigned int numTracks, hkReal* floatTracksOut) const;
    virtual void sampleIndividualTransformTracks(hkReal time, const short* tracks, unsigned int numTracks, hkQsTransformf* transformOut) const;
    virtual void sampleIndividualFloatTracks(hkReal time, const short* tracks, unsigned int numTracks, hkReal* out) const;
    virtual int getSizeInBytes() const;
    virtual int getNumOriginalFrames() const;
    virtual int getNumDataChunks(unsigned int frame, hkReal delta) const;
    virtual void getDataChunks(unsigned int frame, hkReal delta, DataChunk* dataChunks, int numDataChunks) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    virtual int getMaxDecompressionTempBytes() const;
    virtual void getExtractedMotionReferenceFrame(hkReal time, hkQsTransformf& motionOut) const;
    virtual void getExtractedMotionDeltaReferenceFrame(hkReal time, hkReal nextTime, int loops, hkQsTransformf& deltaMotionOut, hkReal cropStartAmount, hkReal cropEndAmount) const;
    virtual unsigned int getNumAnnotations(hkReal startTime, hkReal deltaTime) const;
    virtual unsigned int getAnnotations(hkReal startTime, hkReal deltaTime, TrackAnnotation* annotationsOut, unsigned int maxAnnotations) const;
    virtual bool requiresSkeleton() const;
    virtual const hkaSkeleton* getSkeleton() const;
    virtual void setSkeleton(const hkaSkeleton* skeleton);

    AnimationType m_type;
    hkReal m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<AnnotationTrack> m_annotationTracks;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition
    {
        hkStringPtr m_name;
        hkInt16 m_startBoneIndex;
        hkInt16 m_numBones;

        hkInt16 getEndBoneIndex() const
        {
            return m_startBoneIndex + m_numBones - 1;
        }
    };

    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkStringPtr m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
    hkArray<short> m_transformTrackToBoneIndices;
    hkArray<short> m_floatTrackToFloatSlotIndices;
    hkArray<short> m_partitionIndices;
    signed char m_blendHint;
};

class hkaInterleavedUncompressedAnimation : public hkaAnimation
{
public:
    hkArray<hkQsTransformf> m_transforms;
    hkArray<float> m_floats;
};

class hkaPredictiveCompressedAnimation : public hkaAnimation
{
public:
    struct TrackCompressionParams
    {
        hkReal m_staticTranslationTolerance;
        hkReal m_staticRotationTolerance;
        hkReal m_staticScaleTolerance;
        hkReal m_staticFloatTolerance;
        hkReal m_dynamicTranslationTolerance;
        hkReal m_dynamicRotationTolerance;
        hkReal m_dynamicScaleTolerance;
        hkReal m_dynamicFloatTolerance;
    };

    struct CompressionParams
    {
        hkReal getStaticTranslationTolerance(int track) const;
        hkReal getStaticRotationTolerance(int track) const;
        hkReal getStaticScaleTolerance(int track) const;
        hkReal getStaticFloatTolerance(int track) const;
        hkReal getDynamicTranslationTolerance(int track) const;
        hkReal getDynamicRotationTolerance(int track) const;
        hkReal getDynamicScaleTolerance(int track) const;
        hkReal getDynamicFloatTolerance(int track) const;

        hkArray<hkaPredictiveCompressedAnimation::TrackCompressionParams> m_parameterPalette;
        hkArray<hkUint32> m_trackIndexToPaletteIndex;
        hkArray<hkUint32> m_floatTrackIndexToPaletteIndex;

    private:
        hkUint32 getTransformTrackPaletteIndex(int track) const;
        hkUint32 getFloatTrackPaletteIndex(int track) const;
    };

    friend class hkaPredictiveCompressedAnimationUtil::Range;

private:
    enum StorageClass
    {
        STORAGE_STATIC = 0,
        STORAGE_REFERENCE = 1,
        STORAGE_DYNAMIC_RANGE = 2,
        STORAGE_DYNAMIC_FIXED = 3
    };

    enum IntArrayID
    {
        BLOCK_OFFSETS,
        FIRST_FLOAT_BLOCK_OFFSETS,
        IS_ANIMATED_BITMAP,
        IS_FIXED_RANGE_BITMAP,
        DYNAMIC_BONE_TRACK_INDEX,
        DYNAMIC_FLOAT_TRACK_INDEX,
        STATIC_BONE_TRACK_INDEX,
        STATIC_FLOAT_TRACK_INDEX,
        RENORM_QUATERNION_INDEX,
        NUM_INT_ARRAYS
    };

    enum FloatArrayID
    {
        STATIC_VALUES,
        DYNAMIC_SCALES,
        DYNAMIC_OFFSETS,
        NUM_FLOAT_ARRAYS
    };

    static int storageIsDynamic(StorageClass x);

    void build(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton, const CompressionParams& params);
    void computeMaxCompressedBytesPerFrame();
    void addArray(const hkArrayBase<hkUint16>& arr, IntArrayID id);
    void addArray(const hkArrayBase<hkReal>& arr, FloatArrayID id);

    hkArray<hkUint8> m_compressedData;
    hkArray<hkUint16> m_intData;
    int m_intArrayOffsets[NUM_INT_ARRAYS];
    hkArray<hkReal> m_floatData;
    int m_floatArrayOffsets[NUM_FLOAT_ARRAYS];
    int m_numBones;
    int m_numFloatSlots;
    int m_numFrames;
    int m_firstFloatBlockScaleAndOffsetIndex;
    const hkaSkeleton* m_skeleton;
    int m_maxCompressedBytesPerFrame;
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/PredictiveCompressed/hkaPredictiveCompressedAnimation.inl
inline hkUint32 hkaPredictiveCompressedAnimation::CompressionParams::getTransformTrackPaletteIndex(int track) const
{
    if (m_trackIndexToPaletteIndex.getSize() > track)
    {
        return m_trackIndexToPaletteIndex[track];
    }
    else
    {
        return 0;
    }
}

inline hkUint32 hkaPredictiveCompressedAnimation::CompressionParams::getFloatTrackPaletteIndex(int track) const
{
    if (m_floatTrackIndexToPaletteIndex.getSize() > track)
    {
        return m_floatTrackIndexToPaletteIndex[track];
    }
    else
    {
        return 0;
    }
}

inline hkReal hkaPredictiveCompressedAnimation::CompressionParams::getStaticTranslationTolerance(int track) const
{
    return m_parameterPalette[getTransformTrackPaletteIndex(track)].m_staticTranslationTolerance;
}

inline hkReal hkaPredictiveCompressedAnimation::CompressionParams::getStaticRotationTolerance(int track) const
{
    return m_parameterPalette[getTransformTrackPaletteIndex(track)].m_staticRotationTolerance;
}

inline hkReal hkaPredictiveCompressedAnimation::CompressionParams::getStaticScaleTolerance(int track) const
{
    return m_parameterPalette[getTransformTrackPaletteIndex(track)].m_staticScaleTolerance;
}

inline hkReal hkaPredictiveCompressedAnimation::CompressionParams::getStaticFloatTolerance(int track) const
{
    return m_parameterPalette[getFloatTrackPaletteIndex(track)].m_staticFloatTolerance;
}

inline hkReal hkaPredictiveCompressedAnimation::CompressionParams::getDynamicTranslationTolerance(int track) const
{
    return m_parameterPalette[getTransformTrackPaletteIndex(track)].m_dynamicTranslationTolerance;
}

inline hkReal hkaPredictiveCompressedAnimation::CompressionParams::getDynamicRotationTolerance(int track) const
{
    return m_parameterPalette[getTransformTrackPaletteIndex(track)].m_dynamicRotationTolerance;
}

inline hkReal hkaPredictiveCompressedAnimation::CompressionParams::getDynamicScaleTolerance(int track) const
{
    return m_parameterPalette[getTransformTrackPaletteIndex(track)].m_dynamicScaleTolerance;
}

inline hkReal hkaPredictiveCompressedAnimation::CompressionParams::getDynamicFloatTolerance(int track) const
{
    return m_parameterPalette[getFloatTrackPaletteIndex(track)].m_dynamicFloatTolerance;
}

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/PredictiveCompressed/hkaPredictiveCompressedAnimation.inl
inline int hkaPredictiveCompressedAnimation::storageIsDynamic(StorageClass x)
{
    return x == STORAGE_DYNAMIC_RANGE || x == STORAGE_DYNAMIC_FIXED;
}

namespace hkaPredictiveBlockCompression
{
    // src: Havok 2014.1.0 SDK, Animation/Internal/Compression/Predictive/hkaPredictiveBlockCompression.h
    struct Block
    {
        enum { FRAMES = 16, CHANNELS = 16 };
        enum { MAX_CODEABLE = (1 << 13) - 1, MIN_CODEABLE = -(1 << 13) };
        enum { MAX_COMPRESSED_SIZE = CHANNELS + (16 * FRAMES * CHANNELS) / 8 };
        enum { FRAME_OVERLAP = 1 };

        hkInt16 data[CHANNELS][FRAMES];
    };
}

// hkaPredictiveBlockCompression::encodeBlock: the symbol registry binds another name to this address; the code there
// forwards to ScalarEncoder::encodeBlock with these arguments.
hkUint8* hkaPredictiveBlockCompression_encodeBlock(hkaPredictiveBlockCompression::Block* data, int nframes, int nchannels, hkUint8* out);

namespace hkaPredictiveBlockCompression
{
}

namespace hkaPredictiveCompressedAnimationUtil
{

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/PredictiveCompressed/hkaPredictiveCompressedAnimationUtil.inl
template <int Width, class StorageT = hkUint32>
class BitmapWriteIterator
{
public:
    inline BitmapWriteIterator(hkArray<StorageT>& data)
        : m_data(data), m_cache(0), m_bitsCached(0)
    {
    }

    inline void write(StorageT v)
    {
        v &= hkBitmask(Width);
        m_cache |= v << m_bitsCached;
        m_bitsCached += Width;
        if (m_bitsCached == sizeof(m_cache) * 8)
        {
            store();
        }
    }

    inline void flush()
    {
        if (m_bitsCached > 0)
        {
            store();
        }
    }

    inline void flush(StorageT fill)
    {
        while (m_bitsCached > 0)
        {
            write(fill);
        }
    }

private:
    inline void store()
    {
        m_data.pushBack(m_cache);
        m_cache = 0;
        m_bitsCached = 0;
    }

    hkArray<StorageT>& m_data;
    StorageT m_cache;
    int m_bitsCached;
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/PredictiveCompressed/hkaPredictiveCompressedAnimationUtil.inl
class Range
{
public:
    enum { MIN_QVAL = -(1 << 13) + 1, MAX_QVAL = (1 << 13) - 1 };

    Range()
    {
        m_min = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        m_max = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
        m_tolerance.setZero();
    }

    void calcParams(hkSimdReal& outScale, hkSimdReal& outOffset) const
    {
        outScale.setAdd(m_tolerance, m_tolerance);
        outOffset.setAdd(m_max, m_min);
        outOffset.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    }

    hkInt16 quantize(hkSimdRealParameter x) const
    {
        hkSimdReal blockScale, blockOffset;
        calcParams(blockScale, blockOffset);

        hkSimdReal reciprocal;
        reciprocal.setReciprocal<HK_ACC_FULL, HK_DIV_SET_HIGH>(blockScale);
        hkSimdReal centered;
        centered.setSub(x, blockOffset);
        reciprocal.mul(centered);

        hkSimdReal rounded;
        rounded.setFlipSign(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>(), reciprocal.lessZero());
        rounded.add(reciprocal);
        int quantizedValue;
        rounded.storeSaturateInt32(&quantizedValue);

        quantizedValue = hkMath::clamp(quantizedValue, (int)MIN_QVAL, (int)MAX_QVAL);
        return (hkInt16)quantizedValue;
    }

    void addToRange(hkSimdRealParameter x)
    {
        m_max.setMax(x, m_max);
        m_min.setMin(x, m_min);
    }

    void setTolerance(hkSimdRealParameter tolerance)
    {
        hkSimdReal diff;
        diff.setSub(m_max, m_min);
        hkSimdReal halfRange;
        halfRange.setMul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>(), diff);
        hkSimdReal smallestTolerance;
        smallestTolerance.setMul(halfRange, hkSimdFloat32::fromFloat(hkReal(1) / hkReal(MAX_QVAL - MIN_QVAL)));
        m_tolerance.setMax(tolerance, smallestTolerance);
    }

    hkaPredictiveCompressedAnimation::StorageClass getStorageClass(hkSimdRealParameter refValue)
    {
        hkSimdReal range;
        range.setSub(m_max, m_min);
        hkSimdReal twoTol;
        twoTol.setAdd(m_tolerance, m_tolerance);
        if (range.isLess(twoTol))
        {
            hkSimdReal maxDiff;
            maxDiff.setSub(m_max, refValue);
            hkSimdReal maxDistance;
            maxDistance.setAbs(maxDiff);
            hkSimdReal minDiff;
            minDiff.setSub(m_min, refValue);
            hkSimdReal minDistance;
            minDistance.setAbs(minDiff);
            hkSimdReal largerDistance;
            largerDistance.setMax(maxDistance, minDistance);
            if (largerDistance.isLess(m_tolerance))
            {
                return hkaPredictiveCompressedAnimation::STORAGE_REFERENCE;
            }
            else
            {
                return hkaPredictiveCompressedAnimation::STORAGE_STATIC;
            }
        }
        else
        {
            return hkaPredictiveCompressedAnimation::STORAGE_DYNAMIC_RANGE;
        }
    }

    hkSimdReal center()
    {
        hkSimdReal c;
        c.setAdd(m_max, m_min);
        c.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        return c;
    }

    hkSimdReal m_min;
    hkSimdReal m_max;
    hkSimdReal m_tolerance;
};

class Remapper
{
public:
    Remapper(const hkaSkeleton& skel, const hkaAnimationBinding& binding, const hkaPredictiveCompressedAnimation::CompressionParams& params)
        : m_skel(skel),
          m_binding(binding),
          m_anim(*static_cast<const hkaInterleavedUncompressedAnimation*>(binding.m_animation.val())),
          m_params(params),
          m_transformTrackFromBone(skel.m_bones.getSize(), -1),
          m_floatTrackFromSlot(skel.m_floatSlots.getSize(), -1)
    {
        if (m_binding.m_partitionIndices.getSize() > 0)
        {
            int track = 0;
            for (int i = 0; i < m_binding.m_partitionIndices.getSize(); i++)
            {
                hkaSkeleton::Partition partition = m_skel.m_partitions[m_binding.m_partitionIndices[i]];
                for (int bone = partition.m_startBoneIndex; bone <= partition.getEndBoneIndex(); bone++)
                {
                    m_transformTrackFromBone[bone] = track++;
                }
            }
        }
        else
        {
            for (int i = 0; i < m_binding.m_transformTrackToBoneIndices.getSize(); i++)
            {
                m_transformTrackFromBone[m_binding.m_transformTrackToBoneIndices[i]] = i;
            }
        }
        for (int i = 0; i < m_binding.m_floatTrackToFloatSlotIndices.getSize(); i++)
        {
            m_floatTrackFromSlot[m_binding.m_floatTrackToFloatSlotIndices[i]] = i;
        }
    }

    ~Remapper()
    {
    }

    int countBones() const
    {
        return m_skel.m_bones.getSize();
    }

    int countFloats() const
    {
        return m_skel.m_floatSlots.getSize();
    }

    int countChannels() const
    {
        return countBones() * 9 + countFloats();
    }

    bool isBoneChannel(int channel) const
    {
        return channel < countBones() * 9;
    }

    bool isAnimatedChannel(int channel) const
    {
        if (isBoneChannel(channel))
        {
            return m_transformTrackFromBone[channel / 9] != -1;
        }
        else
        {
            return m_floatTrackFromSlot[channel - countBones() * 9] != -1;
        }
    }

    bool isRotationChannel(int channel) const
    {
        if (isBoneChannel(channel))
        {
            int component = channel % 9;
            return component >= 3 && component < 6;
        }
        return false;
    }

    unsigned short getOutputBonePos(int channel) const
    {
        int bone = channel / 9;
        int component = channel % 9;
        return (unsigned short)(bone * 12 + component + component / 3);
    }

    float referenceValue(int channel) const
    {
        if (isBoneChannel(channel))
        {
            return getTransformChannel(m_skel.m_referencePose[channel / 9], channel % 9);
        }
        else
        {
            int slot = channel - countBones() * 9;
            if (m_skel.m_referenceFloats.getSize() <= slot)
            {
                return 0.0f;
            }
            else
            {
                return m_skel.m_referenceFloats[slot];
            }
        }
    }

    static float getTransformChannel(const hkQsTransformf& transform, int channel)
    {
        switch (channel)
        {
            case 0:
            case 1:
            case 2:
                return transform.m_translation(channel);
            case 3:
            case 4:
            case 5:
            {
                hkVector4f rotation;
                rotation.setFlipSign(transform.m_rotation.m_vec, transform.m_rotation.m_vec.getComponent<3>().lessZero());
                hkVector4f absRotation;
                absRotation.setAbs(transform.m_rotation.m_vec);
                hkSimdReal length = absRotation.horizontalAdd<4>();
                hkSimdReal invLength;
                invLength.setReciprocal<HK_ACC_FULL, HK_DIV_SET_MAX>(length);
                rotation.mul(invLength);
                return rotation(channel - 3);
            }
            case 6:
            case 7:
            case 8:
                return transform.m_scale(channel - 6);
        }
        return 0.0f;
    }

    float getStaticTolerance(int channel) const
    {
        if (isBoneChannel(channel))
        {
            int component = channel % 9;
            int track = m_transformTrackFromBone[channel / 9];
            if (component < 3)
            {
                return m_params.getStaticTranslationTolerance(track);
            }
            else if (component < 6)
            {
                return m_params.getStaticRotationTolerance(track);
            }
            else
            {
                return m_params.getStaticScaleTolerance(track);
            }
        }
        else
        {
            return m_params.getStaticFloatTolerance(m_floatTrackFromSlot[channel - countBones() * 9]);
        }
    }

    float getDynamicTolerance(int channel)
    {
        if (isBoneChannel(channel))
        {
            int component = channel % 9;
            int track = m_transformTrackFromBone[channel / 9];
            if (component < 3)
            {
                return m_params.getDynamicTranslationTolerance(track);
            }
            else if (component < 6)
            {
                return m_params.getDynamicRotationTolerance(track);
            }
            else
            {
                return m_params.getDynamicScaleTolerance(track);
            }
        }
        else
        {
            return m_params.getDynamicFloatTolerance(m_floatTrackFromSlot[channel - countBones() * 9]);
        }
    }

    float frameValue(int frame, int channel)
    {
        if (isBoneChannel(channel))
        {
            return getTransformChannel(m_anim.m_transforms[frame * m_anim.m_numberOfTransformTracks + m_transformTrackFromBone[channel / 9]], channel % 9);
        }
        else
        {
            return m_anim.m_floats[frame * m_anim.m_numberOfFloatTracks + m_floatTrackFromSlot[channel - countBones() * 9]];
        }
    }

    const hkaSkeleton& m_skel;
    const hkaAnimationBinding& m_binding;
    const hkaInterleavedUncompressedAnimation& m_anim;
    const hkaPredictiveCompressedAnimation::CompressionParams& m_params;
    hkArray<int> m_transformTrackFromBone;
    hkArray<int> m_floatTrackFromSlot;
};

}

// src: PC_PDB_2019 0x141fa3bf0 (function name)
void hkaPredictiveCompressedAnimation::build(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton, const CompressionParams& params)
{
    m_type = HK_PREDICTIVE_COMPRESSED_ANIMATION;

    hkaPredictiveCompressedAnimationUtil::Remapper map(skeleton, binding, params);

    hkArray<hkaPredictiveCompressedAnimationUtil::Range> ranges(map.countChannels(), hkaPredictiveCompressedAnimationUtil::Range());
    hkArray<hkEnum<StorageClass, int> > storage(map.countChannels(), STORAGE_REFERENCE);

    if (skeleton.m_referenceFloats.getSize() == 0 && map.m_anim.m_numberOfFloatTracks > 0)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << str_Your_skeleton_does_not_have_reference_fl;
        hkError_messageWarning(0xabbad892, assertBuf, str_Animation_PredictiveCompressed_hkaPredic, 0x15b);
    }

    for (int frame = 0; frame < map.m_anim.getNumOriginalFrames(); frame++)
    {
        for (int channel = 0; channel < map.countChannels(); channel++)
        {
            if (map.isAnimatedChannel(channel))
            {
                ranges[channel].addToRange(hkSimdFloat32::fromFloat(map.frameValue(frame, channel)));
            }
        }
    }

    for (int channel = 0; channel < map.countChannels(); channel++)
    {
        if (map.isAnimatedChannel(channel))
        {
            ranges[channel].setTolerance(hkSimdFloat32::fromFloat(map.getStaticTolerance(channel)));
            storage[channel] = ranges[channel].getStorageClass(hkSimdFloat32::fromFloat(map.referenceValue(channel)));
            ranges[channel].setTolerance(hkSimdFloat32::fromFloat(map.getDynamicTolerance(channel)));
        }
    }

    for (int bone = 0; bone < map.countBones(); bone++)
    {
        int channel = bone * 9;
        if (map.isAnimatedChannel(channel))
        {
            int numReference = 0;
            for (int i = 3; i < 6; i++)
            {
                if (storage[channel + i] == STORAGE_REFERENCE)
                {
                    numReference++;
                }
            }
            if (numReference > 0 && numReference < 3)
            {
                for (int i = 3; i < 6; i++)
                {
                    if (storage[channel + i] == STORAGE_REFERENCE)
                    {
                        storage[channel + i] = STORAGE_STATIC;
                    }
                }
            }
        }
    }

    hkArray<hkUint16> isAnimatedBitmap;
    hkaPredictiveCompressedAnimationUtil::BitmapWriteIterator<1, hkUint16> isAnimatedBitmapWriter(isAnimatedBitmap);
    for (int bone = 0; bone < map.countBones(); bone++)
    {
        isAnimatedBitmapWriter.write(map.isAnimatedChannel(bone * 9) ? 1 : 0);
    }
    isAnimatedBitmapWriter.flush();
    for (int slot = 0; slot < map.countFloats(); slot++)
    {
        isAnimatedBitmapWriter.write(map.isAnimatedChannel(map.countBones() * 9 + slot) ? 1 : 0);
    }
    isAnimatedBitmapWriter.flush();

    hkArray<hkUint16> isFixedRangeBitmap;
    hkaPredictiveCompressedAnimationUtil::BitmapWriteIterator<1, hkUint16> isFixedRangeBitmapWriter(isFixedRangeBitmap);
    hkArray<hkUint16> dynamicBoneTrackIdx;
    m_firstFloatBlockScaleAndOffsetIndex = 0;
    hkArray<hkUint16> dynamicFloatTrackIdx;
    hkArray<hkUint16> staticBoneTrackIdx;
    hkArray<hkUint16> staticFloatTrackIdx;
    hkArray<hkUint16> renormQuaternionIdx;
    hkArray<hkReal> scales;
    hkArray<hkReal> offsets;
    hkArray<hkReal> staticTracks;

    for (int bone = 0; bone < map.countBones(); bone++)
    {
        if (map.isAnimatedChannel(bone * 9))
        {
            for (int component = 0; component < 9; component++)
            {
                int channel = bone * 9 + component;
                StorageClass channelStorage = storage[channel];
                if (channelStorage == STORAGE_DYNAMIC_RANGE)
                {
                    if (map.isRotationChannel(channel) && map.getDynamicTolerance(channel) == 0.0f)
                    {
                        storage[channel] = STORAGE_DYNAMIC_FIXED;
                        channelStorage = STORAGE_DYNAMIC_FIXED;
                        ranges[channel].m_min = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
                        ranges[channel].m_max = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
                        ranges[channel].setTolerance(hkSimdFloat32::getConstant<HK_QUADREAL_0>());
                        isFixedRangeBitmapWriter.write(1);
                    }
                    else
                    {
                        hkSimdReal scale, offset;
                        ranges[channel].calcParams(scale, offset);
                        scales.pushBack(scale.getReal());
                        offsets.pushBack(offset.getReal());
                        isFixedRangeBitmapWriter.write(0);
                    }
                    dynamicBoneTrackIdx.pushBack(map.getOutputBonePos(channel));
                    if (dynamicBoneTrackIdx.getSize() % 16 == 0)
                    {
                        m_firstFloatBlockScaleAndOffsetIndex = scales.getSize();
                    }
                }
                else if (channelStorage == STORAGE_STATIC)
                {
                    staticTracks.pushBack(ranges[channel].center().getReal());
                    staticBoneTrackIdx.pushBack(map.getOutputBonePos(channel));
                }

                if (channelStorage != STORAGE_REFERENCE && map.isRotationChannel(channel))
                {
                    if (renormQuaternionIdx.getSize() == 0 || renormQuaternionIdx.back() != bone)
                    {
                        renormQuaternionIdx.pushBack((unsigned short)bone);
                    }
                }
            }
        }
    }

    int numDynamicBones = dynamicBoneTrackIdx.getSize();

    for (int slot = 0; slot < map.countFloats(); slot++)
    {
        int channel = slot + map.countBones() * 9;
        if (map.isAnimatedChannel(channel))
        {
            if (storage[channel] == STORAGE_DYNAMIC_RANGE)
            {
                hkSimdReal scale, offset;
                ranges[channel].calcParams(scale, offset);
                scales.pushBack(scale.getReal());
                offsets.pushBack(offset.getReal());
                isFixedRangeBitmapWriter.write(0);
                dynamicFloatTrackIdx.pushBack((unsigned short)slot);
            }
            else if (storage[channel] == STORAGE_STATIC)
            {
                staticTracks.pushBack(ranges[channel].center().getReal());
                staticFloatTrackIdx.pushBack((unsigned short)slot);
            }
        }
    }
    isFixedRangeBitmapWriter.flush(1);

    hkArray<hkUint16> blockOffsets;
    hkArray<hkUint16> firstFloatBlockOffsets;
    for (int i = 0; i < NUM_INT_ARRAYS; i++)
    {
        m_intArrayOffsets[i] = -1;
    }
    for (int i = 0; i < NUM_FLOAT_ARRAYS; i++)
    {
        m_floatArrayOffsets[i] = -1;
    }

    int compressedDataBase = 0;
    for (int firstFrame = 0; firstFrame < map.m_anim.getNumOriginalFrames(); firstFrame += hkaPredictiveBlockCompression::Block::FRAMES - hkaPredictiveBlockCompression::Block::FRAME_OVERLAP)
    {
        int remainingFrames = map.m_anim.getNumOriginalFrames() - firstFrame;
        int numFramesInBlock = remainingFrames < 16 ? remainingFrames : 16;

        hkArray<hkArray<short, hkContainerTempAllocator>, hkContainerTempAllocator> blockValues;
        blockValues.setSize(numFramesInBlock);
        for (int frameInBlock = 0; frameInBlock < numFramesInBlock; frameInBlock++)
        {
            hkArray<short, hkContainerTempAllocator>& frameValues = blockValues[frameInBlock];
            for (int channel = 0; channel < map.countChannels(); channel++)
            {
                if (map.isAnimatedChannel(channel) && storageIsDynamic(storage[channel]))
                {
                    frameValues.pushBack(ranges[channel].quantize(hkSimdFloat32::fromFloat(map.frameValue(firstFrame + frameInBlock, channel))));
                }
            }
        }

        int numDynamicChannels = blockValues[0].getSize();
        for (int channelOffset = 0; channelOffset < numDynamicChannels; channelOffset += 16)
        {
            int remainingChannels = numDynamicChannels - channelOffset;
            int numChannelsInBlock = remainingChannels < 16 ? remainingChannels : 16;

            if (numDynamicBones >= channelOffset && numDynamicBones < channelOffset + numChannelsInBlock)
            {
                hkUint32 offset = m_compressedData.getSize() - compressedDataBase;
                firstFloatBlockOffsets.pushBack((unsigned short)offset);
                firstFloatBlockOffsets.pushBack((unsigned short)(offset >> 16));
            }

            hkaPredictiveBlockCompression::Block blk;
            if (numFramesInBlock < 16 || numChannelsInBlock < 16)
            {
                hkString::memClear16(&blk, sizeof(blk) / 16);
            }
            for (int channelInBlock = 0; channelInBlock < numChannelsInBlock; channelInBlock++)
            {
                for (int frameInBlock = 0; frameInBlock < numFramesInBlock; frameInBlock++)
                {
                    blk.data[channelInBlock][frameInBlock] = blockValues[frameInBlock][channelOffset + channelInBlock];
                }
            }

            hkUint8* out = m_compressedData.expandBy(hkaPredictiveBlockCompression::Block::MAX_COMPRESSED_SIZE);
            hkUint8* end = hkaPredictiveBlockCompression_encodeBlock(&blk, numFramesInBlock, numChannelsInBlock, out);
            m_compressedData.setSize((int)(end - m_compressedData.begin()));
        }

        compressedDataBase = m_compressedData.getSize();
        blockOffsets.pushBack((unsigned short)compressedDataBase);
        blockOffsets.pushBack((unsigned short)(hkUint32(compressedDataBase) >> 16));
    }

    addArray(blockOffsets, BLOCK_OFFSETS);
    addArray(firstFloatBlockOffsets, FIRST_FLOAT_BLOCK_OFFSETS);
    addArray(isAnimatedBitmap, IS_ANIMATED_BITMAP);
    addArray(isFixedRangeBitmap, IS_FIXED_RANGE_BITMAP);
    addArray(dynamicBoneTrackIdx, DYNAMIC_BONE_TRACK_INDEX);
    addArray(dynamicFloatTrackIdx, DYNAMIC_FLOAT_TRACK_INDEX);
    addArray(staticBoneTrackIdx, STATIC_BONE_TRACK_INDEX);
    addArray(staticFloatTrackIdx, STATIC_FLOAT_TRACK_INDEX);
    addArray(renormQuaternionIdx, RENORM_QUATERNION_INDEX);
    addArray(staticTracks, STATIC_VALUES);
    addArray(scales, DYNAMIC_SCALES);
    addArray(offsets, DYNAMIC_OFFSETS);

    m_intData.expandBy(8);
    m_floatData.expandBy(4);
    m_intData.optimizeCapacity(0, true);
    m_floatData.optimizeCapacity(0, true);

    hkSingleton_hkError_s_instance->sectionBegin(0x3214badc, "Compression");

    int cls[4] = { 0 };
    int numAnimatedChannels = 0;
    for (int channel = 0; channel < map.countChannels(); channel++)
    {
        if (map.isAnimatedChannel(channel))
        {
            cls[storage[channel]]++;
            numAnimatedChannels++;
        }
    }

    int uncompressedSize = map.m_anim.getSizeInBytes();
    int compressedSize = getSizeInBytes();
    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << "Compression: " << uncompressedSize << " -> " << compressedSize << str_empty_60 << (float)uncompressedSize / (float)compressedSize << str_1;
        hkError::messageReport(-1, reportBuf, str_Animation_PredictiveCompressed_hkaPredic, 0x2b2);
    }

    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << map.countBones() << " bones, " << map.countFloats() << " floats, " << numAnimatedChannels << str_empty_39 << map.countChannels() << " animated channels";
        hkError::messageReport(-1, reportBuf, str_Animation_PredictiveCompressed_hkaPredic, 0x2b4);
    }

    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << map.m_anim.getNumOriginalFrames() << " frames";
        hkError::messageReport(-1, reportBuf, str_Animation_PredictiveCompressed_hkaPredic, 0x2b5);
    }

    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << cls[STORAGE_STATIC] << " static, " << cls[STORAGE_REFERENCE] << " reference, " << cls[STORAGE_DYNAMIC_RANGE] << " ranged, " << cls[STORAGE_DYNAMIC_FIXED] << " fixed channels";
        hkError::messageReport(-1, reportBuf, str_Animation_PredictiveCompressed_hkaPredic, 0x2b6);
    }

    hkSingleton_hkError_s_instance->sectionEnd();

    m_compressedData.optimizeCapacity(0, true);

    m_numFrames = map.m_anim.getNumOriginalFrames();
    m_numFloatSlots = map.countFloats();
    m_numBones = map.countBones();
    m_duration = map.m_anim.m_duration;
    m_skeleton = &map.m_skel;
    m_numberOfTransformTracks = map.m_anim.m_numberOfTransformTracks;
    m_numberOfFloatTracks = map.m_anim.m_numberOfFloatTracks;

    computeMaxCompressedBytesPerFrame();
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
