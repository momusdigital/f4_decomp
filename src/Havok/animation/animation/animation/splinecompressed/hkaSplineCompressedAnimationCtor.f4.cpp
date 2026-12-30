// Functions of Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkaAnimation.h"
#include "types/hkaInterleavedUncompressedAnimation.h"
#include "types/hkaAnimatedReferenceFrame.h"

// @f4 0x141ec7d70  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:68
namespace ns_hkaSplineCompressedAnimation_ctor_PerTrackCompressionParams {
// src: PC_PDB_2019 0x141ec7d70

class hkaAnimation
{
protected:
	hkaAnimation(const hkaAnimation& arOther);

public:
	virtual ~hkaAnimation();

private:
	unsigned char m_reserved[0x30];	// +0x08
};

class hkaInterleavedUncompressedAnimation : public hkaAnimation
{
private:
	unsigned char m_reserved[0x28];	// +0x38
};

// The resizable array the animation keeps its blocks in: the payload pointer, the element count and
// the capacity word whose top bit marks a buffer that must not be freed.
class hkArrayBase
{
public:
	hkArrayBase() : m_pData(0), m_iSize(0), m_iCapacityAndFlags((int)0x80000000u) {}

private:
	void* m_pData;				// +0x00
	int m_iSize;				// +0x08
	int m_iCapacityAndFlags;	// +0x0c
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
	struct PerTrackCompressionParams;
	struct AnimationCompressionParams;

	hkaSplineCompressedAnimation(const hkaInterleavedUncompressedAnimation& raw,
								 const PerTrackCompressionParams& trackParams,
								 const AnimationCompressionParams& animationParams);

private:
	void initialize(const hkaInterleavedUncompressedAnimation& raw,
					const PerTrackCompressionParams& trackParams,
					const AnimationCompressionParams& animationParams);

	int m_numFrames;				// +0x38
	int m_numBlocks;				// +0x3c
	int m_maxFramesPerBlock;		// +0x40
	int m_maskAndQuantizationSize;	// +0x44
	float m_blockDuration;			// +0x48
	float m_blockInverseDuration;	// +0x4c
	float m_frameDuration;			// +0x50
	int m_reserved54;				// +0x54
	hkArrayBase m_blockOffsets;		// +0x58
	hkArrayBase m_floatBlockOffsets;	// +0x68
	hkArrayBase m_transformOffsets;	// +0x78
	hkArrayBase m_floatOffsets;		// +0x88
	hkArrayBase m_data;				// +0x98
	int m_endian;					// +0xa8
};

hkaSplineCompressedAnimation::hkaSplineCompressedAnimation(const hkaInterleavedUncompressedAnimation& raw,
														   const PerTrackCompressionParams& trackParams,
														   const AnimationCompressionParams& animationParams)
	: hkaAnimation(raw)
{
	initialize(raw, trackParams, animationParams);
}
}   // namespace ns_hkaSplineCompressedAnimation_ctor_PerTrackCompressionParams

// @f4 0x141ec8550  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:76
namespace ns_hkaSplineCompressedAnimation_initialize_TrackCompressionParams {
class hkaSplineCompressedAnimation : public hkaAnimation {
public:
    struct TrackCompressionParams {
        float m_rotationTolerance, m_translationTolerance, m_scaleTolerance, m_floatingTolerance;
        unsigned short m_rotationDegree, m_translationDegree, m_scaleDegree, m_floatingDegree;
        enum RotationQuantization { POLAR32 };
        enum ScalarQuantization { BITS8 };
        hkEnum<RotationQuantization, unsigned char> m_rotationQuantizationType;
        hkEnum<ScalarQuantization, unsigned char> m_translationQuantizationType, m_scaleQuantizationType, m_floatQuantizationType;
    };
    struct PerTrackCompressionParams {
        hkArray<TrackCompressionParams> m_parameterPalette;
        hkArray<int> m_trackIndexToPaletteIndex;
        hkArray<int> m_floatTrackIndexToPaletteIndex;
    };
    struct AnimationCompressionParams;
private:
    void initialize(const hkaInterleavedUncompressedAnimation&, const TrackCompressionParams&, const AnimationCompressionParams&);
    void initialize(const hkaInterleavedUncompressedAnimation&, const PerTrackCompressionParams&, const AnimationCompressionParams&);
};

// src: PC_PDB_2019 0x141ec8550
void hkaSplineCompressedAnimation::initialize(const hkaInterleavedUncompressedAnimation& raw, const TrackCompressionParams& trackParams, const AnimationCompressionParams& animationParams) {
    PerTrackCompressionParams ptcp;
    ptcp.m_parameterPalette.pushBack(trackParams);
    ptcp.m_trackIndexToPaletteIndex.setSize(raw.m_numberOfTransformTracks);
    ptcp.m_floatTrackIndexToPaletteIndex.setSize(raw.m_numberOfFloatTracks);
    for (int i = 0; i < raw.m_numberOfTransformTracks; ++i)
        ptcp.m_trackIndexToPaletteIndex[i] = 0;
    for (int i = 0; i < raw.m_numberOfFloatTracks; ++i)
        ptcp.m_floatTrackIndexToPaletteIndex[i] = 0;
    initialize(raw, ptcp, animationParams);
}
}   // namespace ns_hkaSplineCompressedAnimation_initialize_TrackCompressionParams

// @f4 0x141ec8790  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:103
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkaSplineCompressedAnimation_initialize_PerTrackCompressionParams {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS


struct hkaAnnotationTrack
{
    hkStringPtr m_trackName;
    hkArray<char> m_annotations;
};

extern "C" hkError* hkSingleton_hkError_s_instance;
extern "C" hkVector4f* __cdecl hkaSplineCompressedAnimation_getMax(hkVector4f*, const hkArray<hkVector4f>&);

class hkaCompression
{
public:
    static void __cdecl approximateNURBSCurve(
        int numSamples,
        const hkReal* sampleTimes,
        const hkVector4f* samplePoints,
        int degree,
        hkReal tolerance,
        int* numKnotsOut,
        hkReal* knotsOut,
        int* numControlPointsOut,
        hkVector4f* controlPointsOut);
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

    virtual void sampleTracks() = 0;
    virtual void samplePartialTracks() = 0;
    virtual void sampleIndividualTransformTracks() = 0;
    virtual void sampleIndividualFloatTracks() = 0;
    virtual int getApproxMemoryFootprint() const = 0;        // +0x40
    virtual int getNumOriginalFrames() const = 0;            // +0x48
    virtual void getNumDataChunks() = 0;
    virtual void getDataChunks() = 0;
    virtual int getMaxSizeOfCombinedDataChunks() const = 0;  // +0x60

    hkEnum<AnimationType, hkInt32> m_type;               // 0x10
    hkReal m_duration;                                   // 0x14
    int m_numberOfTransformTracks;                       // 0x18
    int m_numberOfFloatTracks;                           // 0x1c
    const hkaAnimatedReferenceFrame* m_extractedMotion;  // 0x20
    hkArray<hkaAnnotationTrack> m_annotationTracks;      // 0x28
};

class hkaInterleavedUncompressedAnimation : public hkaAnimation
{
public:
    hkArray<hkQsTransformf> m_transforms;  // 0x38
    hkArray<hkReal> m_floats;              // 0x48
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    struct TrackCompressionParams
    {
        enum RotationQuantization
        {
            POLAR32 = 0,
            THREECOMP40 = 1,
            THREECOMP48 = 2,
            THREECOMP24 = 3,
            STRAIGHT16 = 4,
            UNCOMPRESSED = 5
        };
        enum ScalarQuantization
        {
            BITS8 = 0,
            BITS16 = 1
        };

        hkReal m_rotationTolerance;
        hkReal m_translationTolerance;
        hkReal m_scaleTolerance;
        hkReal m_floatingTolerance;
        hkUint16 m_rotationDegree;
        hkUint16 m_translationDegree;
        hkUint16 m_scaleDegree;
        hkUint16 m_floatingDegree;
        hkEnum<RotationQuantization, hkUint8> m_rotationQuantizationType;
        hkEnum<ScalarQuantization, hkUint8> m_translationQuantizationType;
        hkEnum<ScalarQuantization, hkUint8> m_scaleQuantizationType;
        hkEnum<ScalarQuantization, hkUint8> m_floatQuantizationType;
    };

    struct PerTrackCompressionParams
    {
        hkArray<TrackCompressionParams> m_parameterPalette;
        hkArray<int> m_trackIndexToPaletteIndex;
        hkArray<int> m_floatTrackIndexToPaletteIndex;
    };

    struct AnimationCompressionParams
    {
        hkUint16 m_maxFramesPerBlock;
        hkBool m_enableSampleSingleTracks;
    };

    int m_numFrames;                           // 0x38
    int m_numBlocks;                           // 0x3c
    int m_maxFramesPerBlock;                   // 0x40
    int m_maskAndQuantizationSize;             // 0x44
    hkReal m_blockDuration;                    // 0x48
    hkReal m_blockInverseDuration;             // 0x4c
    hkReal m_frameDuration;                    // 0x50
    hkArray<hkUint32> m_blockOffsets;          // 0x58
    hkArray<hkUint32> m_floatBlockOffsets;     // 0x68
    hkArray<hkUint32> m_transformOffsets;      // 0x78
    hkArray<hkUint32> m_floatOffsets;          // 0x88
    hkArray<hkUint8> m_data;                   // 0x98
    int m_endian;                              // 0xa8

private:
    static void __cdecl writeZeros(int n, hkArray<hkUint8>& data);
    static void __cdecl writeAlign(int align, hkArray<hkUint8>& data);
    static void __cdecl Linspace(int n, hkArray<hkReal>& out, hkReal a, hkReal b);
    static void __cdecl deinterleaveTransform(const hkQsTransformf* transforms, int numTracks, int numFrames, int firstFrame, int track, hkArray<hkVector4f>& tOut, hkArray<hkVector4f>& rOut, hkArray<hkVector4f>& sOut);
    static void __cdecl deinterleaveFloat(const hkReal* floats, int numTracks, int numFrames, int firstFrame, int track, hkArray<hkVector4f>& fOut);
    static hkVector4f __cdecl getMean(const hkArray<hkVector4f>& P);
    static hkVector4f __cdecl getMax(const hkArray<hkVector4f>& P);

    static hkUint8 __cdecl isStatic(const hkVector4f& mean, const hkVector4f& maxp, const hkVector4f& minp, hkReal tol, const hkVector4f& I);
    // Same-TU pure bit-packing helper does not access memory
    __declspec(noalias) static hkUint8 __cdecl packQuantizationTypes(TrackCompressionParams::ScalarQuantization t, TrackCompressionParams::RotationQuantization r, TrackCompressionParams::ScalarQuantization s);
    static hkUint8 __cdecl packMaskAndQuantizationType(hkUint8 mask, TrackCompressionParams::ScalarQuantization f);

    void writeKnots(int n, int p, const hkArray<hkReal>& knots);
    void writeRotation(hkUint8 mask, TrackCompressionParams::RotationQuantization q, const hkVector4f& mean, int n, const hkArray<hkVector4f>& P);
    void writePoints(hkUint8 mask, TrackCompressionParams::ScalarQuantization q, const hkVector4f& mean, const hkVector4f& maxp, const hkVector4f& minp, int n, hkArray<hkVector4f>& P);

    void initialize(
        const hkaInterleavedUncompressedAnimation& raw,
        const PerTrackCompressionParams& trackParams,
        const AnimationCompressionParams& animationParams);
};

// src: PC_PDB_2019 0x141ec8790
void hkaSplineCompressedAnimation::initialize(
    const hkaInterleavedUncompressedAnimation& raw,
    const PerTrackCompressionParams& trackParams,
    const AnimationCompressionParams& animationParams)
{
    m_type = HK_SPLINE_COMPRESSED_ANIMATION;
    m_endian = 0;
    m_maxFramesPerBlock = animationParams.m_maxFramesPerBlock;
    hkBool enableSampleSingleTracks = animationParams.m_enableSampleSingleTracks;

    m_numFrames = raw.getNumOriginalFrames();
    int numBlocks = (m_numFrames + m_maxFramesPerBlock - 3) / (m_maxFramesPerBlock - 1);
    hkReal frameDur = m_duration / static_cast<hkReal>(m_numFrames - 1);
    m_blockDuration = static_cast<hkReal>(m_maxFramesPerBlock - 1) * frameDur;
    m_frameDuration = frameDur;
    m_blockInverseDuration = 1.0f / m_blockDuration;
    m_numBlocks = (numBlocks < 1) ? 1 : numBlocks;
    m_maskAndQuantizationSize = (m_numberOfTransformTracks * 4 + m_numberOfFloatTracks + 3) & ~3;

    int firstFrame = 0;
    for (int block = 0; block < m_numBlocks; ++block)
    {
        m_blockOffsets.pushBack(m_data.getSize());

        int numFrames = hkMath::min2(m_maxFramesPerBlock, m_numFrames - firstFrame);
        hkReal duration = (m_duration / static_cast<hkReal>(m_numFrames - 1)) * static_cast<hkReal>(numFrames - 1);

        int maskOffset = m_data.getSize();
        writeZeros(m_maskAndQuantizationSize, m_data);

        for (int trackType = 0; trackType < 2; ++trackType)
        {
            int numTracks = (trackType == 0) ? m_numberOfTransformTracks : m_numberOfFloatTracks;
            int numSubTracks = (trackType == 0) ? 3 : 1;

            if (trackType == 1)
            {
                m_floatBlockOffsets.pushBack(m_data.getSize() - m_blockOffsets[block]);
            }

            for (int track = 0; track < numTracks; ++track)
            {
                if (enableSampleSingleTracks)
                {
                    if (trackType == 0)
                    {
                        m_transformOffsets.pushBack(m_data.getSize() - m_blockOffsets[block]);
                    }
                    else
                    {
                        m_floatOffsets.pushBack(m_data.getSize() - m_blockOffsets[block]);
                    }
                }

                int paletteIdx = (trackType == 0)
                    ? trackParams.m_trackIndexToPaletteIndex[track]
                    : trackParams.m_floatTrackIndexToPaletteIndex[track];
                const TrackCompressionParams& params = trackParams.m_parameterPalette[paletteIdx];

                hkArray<hkVector4f> samplePoints[3];
                hkArray<hkReal> sampleTimes[3];
                for (int i = 0; i < numSubTracks; ++i)
                {
                    samplePoints[i].setSize(numFrames);
                    sampleTimes[i].setSize(numFrames);
                    Linspace(numFrames - 1, sampleTimes[i], 0.0f, duration);
                }

                hkReal tolerance[3];
                int degree[3];
                if (trackType == 0)
                {
                    tolerance[0] = params.m_translationTolerance;
                    tolerance[1] = params.m_rotationTolerance;
                    tolerance[2] = params.m_scaleTolerance;
                    degree[0] = params.m_translationDegree;
                    degree[1] = params.m_rotationDegree;
                    degree[2] = params.m_scaleDegree;
                    deinterleaveTransform(raw.m_transforms.begin(), m_numberOfTransformTracks, numFrames, firstFrame, track, samplePoints[0], samplePoints[1], samplePoints[2]);
                }
                else
                {
                    tolerance[0] = params.m_floatingTolerance;
                    degree[0] = params.m_floatingDegree;
                    deinterleaveFloat(raw.m_floats.begin(), m_numberOfFloatTracks, numFrames, firstFrame, track, samplePoints[0]);
                }

                for (int subTrack = 0; subTrack < numSubTracks; ++subTrack)
                {
                    hkVector4f mean = getMean(samplePoints[subTrack]);
                    hkVector4f minp = getMax(samplePoints[subTrack]);
                    hkVector4f maxp;
                    hkaSplineCompressedAnimation_getMax(&maxp, samplePoints[subTrack]);

                    if (subTrack == 1)
                    {
                        mean.normalize<4>();
                    }

                    hkVector4f I[3];
                    I[0].setZero();
                    I[1] = hkVector4f::getConstant<HK_QUADREAL_0001>();
                    I[2] = hkVector4f::getConstant<HK_QUADREAL_1>();
                    I[2].zeroComponent<3>();

                    hkUint8 mask = isStatic(mean, minp, maxp, tolerance[subTrack], I[subTrack]);

                    if (trackType == 1 && mask == 0)
                    {
                        mask = 1;
                    }

                    if (trackType == 0)
                    {
                        if (subTrack == 0)
                        {
                            hkUint8 q = packQuantizationTypes(params.m_translationQuantizationType, params.m_rotationQuantizationType, params.m_scaleQuantizationType);
                            m_data[maskOffset++] = q;
                        }
                        m_data[maskOffset++] = mask;
                    }
                    else
                    {
                        hkUint8 packed = packMaskAndQuantizationType(mask, params.m_floatQuantizationType);
                        m_data[maskOffset++] = packed;
                    }

                    hkArray<hkVector4f> controlPoints(numFrames * 3);
                    hkArray<hkReal> knots(numFrames + (numFrames + 1) * 2);

                    if (mask & 0xf0)
                    {
                        int numKnots;
                        int numControlPoints;
                        hkaCompression::approximateNURBSCurve(numFrames, sampleTimes[subTrack].begin(), samplePoints[subTrack].begin(), degree[subTrack], tolerance[subTrack], &numKnots, knots.begin(), &numControlPoints, controlPoints.begin());
                        knots.setSize(numKnots);
                        controlPoints.setSize(numControlPoints);

                        if (controlPoints.getSize() > numFrames)
                        {
                            degree[subTrack] = 1;
                            hkaCompression::approximateNURBSCurve(numFrames, sampleTimes[subTrack].begin(), samplePoints[subTrack].begin(), 1, tolerance[subTrack], &numKnots, knots.begin(), &numControlPoints, controlPoints.begin());
                            knots.setSize(numKnots);
                            controlPoints.setSize(numControlPoints);
                        }

                        writeKnots(controlPoints.getSize() - 1, knots.getSize() - controlPoints.getSize() - 1, knots);
                    }

                    int n = controlPoints.getSize();
                    if (subTrack == 1)
                    {
                        writeRotation(mask, params.m_rotationQuantizationType, mean, n - 1, controlPoints);
                    }
                    else
                    {
                        if (mask & 0xf0)
                        {
                            minp = getMax(controlPoints);
                            hkVector4f tmpMin;
                            maxp.m_quad = hkaSplineCompressedAnimation_getMax(&tmpMin, controlPoints)->m_quad;
                        }
                        TrackCompressionParams::ScalarQuantization sq;
                        if (trackType == 0)
                        {
                            sq = (subTrack == 0) ? params.m_translationQuantizationType : params.m_scaleQuantizationType;
                        }
                        else
                        {
                            sq = params.m_floatQuantizationType;
                        }
                        writePoints(mask, sq, mean, minp, maxp, n - 1, controlPoints);
                    }

                    writeAlign(4, m_data);
                }
            }
        }

        firstFrame += numFrames - 1;
        writeAlign(16, m_data);
    }

    hkSingleton_hkError_s_instance->sectionBegin(0x36118e94, "Compression");
    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, 512);
        ostr << "Number of blocks: " << m_numBlocks;
        hkError::messageReport(-1, reportBuf, "Animation\\SplineCompressed\\hkaSplineCompressedAnimationCtor.cpp", 0x17d);
    }
    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, 512);
        int maxBlock = getMaxSizeOfCombinedDataChunks();
        ostr << "Size of largest block (PlayStation(R)3 SPU): " << maxBlock << " bytes.";
        hkError::messageReport(-1, reportBuf, "Animation\\SplineCompressed\\hkaSplineCompressedAnimationCtor.cpp", 0x17e);
    }
    {
        int origSize = raw.getApproxMemoryFootprint();
        int compSize = getApproxMemoryFootprint();
        {
            char reportBuf[512];
            hkErrStream ostr(reportBuf, 512);
            ostr << "Original Size: " << origSize << " bytes. Compressed Size: " << compSize << " bytes.";
            hkError::messageReport(-1, reportBuf, "Animation\\SplineCompressed\\hkaSplineCompressedAnimationCtor.cpp", 0x184);
        }
        {
            char reportBuf[512];
            hkErrStream ostr(reportBuf, 512);
            ostr << "Compression Ratio: " << (static_cast<hkReal>(origSize) / static_cast<hkReal>(compSize)) << ":1.";
            hkError::messageReport(-1, reportBuf, "Animation\\SplineCompressed\\hkaSplineCompressedAnimationCtor.cpp", 0x185);
        }
    }
    hkSingleton_hkError_s_instance->sectionEnd();
}
}   // namespace ns_hkaSplineCompressedAnimation_initialize_PerTrackCompressionParams
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
