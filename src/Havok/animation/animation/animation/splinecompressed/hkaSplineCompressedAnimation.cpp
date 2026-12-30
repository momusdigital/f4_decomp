// Functions of Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "fields/hkaSplineCompressedAnimation.h"
#include "types/hkaSplineCompressedAnimation.h"
#include "types/hkaAnimatedReferenceFrame.h"
#include "types/hkaAnimation.h"

// @f4 0x141ec3ce0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hkaSplineCompressedAnimation(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x141ec3d00  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:948
extern "C" __m128 two23_hkaSplineCompressedAnimation;

extern "C" __m128 hkMath_quadFloor_hkaSplineCompressedAnimation(__m128* self)
{
    __m128 xmm3 = two23_hkaSplineCompressedAnimation;
    __m128 xmm4 = *self;
    __m128 xmm2 = _mm_sub_ps(xmm4, xmm3);
    __m128i xmm0i = _mm_slli_epi32(_mm_castps_si128(xmm4), 1);
    xmm0i = _mm_srli_epi32(xmm0i, 1);
    xmm2 = _mm_add_ps(xmm2, xmm3);
    xmm2 = _mm_add_ps(xmm2, xmm3);
    xmm2 = _mm_sub_ps(xmm2, xmm3);
    __m128 xmm0 = _mm_castsi128_ps(xmm0i);
    xmm3 = _mm_cmplt_ps(xmm3, xmm0);
    xmm0 = xmm4;
    xmm4 = _mm_and_ps(xmm4, xmm3);
    xmm0 = _mm_cmplt_ps(xmm0, xmm2);
    __m128 xmm1 = _mm_cvtepi32_ps(_mm_castps_si128(xmm0));
    xmm0 = xmm3;
    xmm1 = _mm_add_ps(xmm1, xmm2);
    xmm0 = _mm_andnot_ps(xmm0, xmm1);
    xmm0 = _mm_or_ps(xmm0, xmm4);
    return xmm0;
}

// @f4 0x141ec3d50  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:111
namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_RotationQuantization {
struct Bool {
    char value;
    Bool(bool b) : value(b) {}
};

// Answers (as a one-byte boolean returned by value) whether the kind is at most 5.
Bool hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_RotationQuantization(uint32_t type)
{
    return Bool(type <= 5);
}
}   // namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_RotationQuantization

// @f4 0x141ec3d70  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:124
namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_ScalarQuantization {
struct Bool {
    char value;
    Bool(bool b) : value(b) {}
};

// Answers (as a one-byte boolean returned by value) whether the kind is 0 or 1.
Bool hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_ScalarQuantization(uint32_t type)
{
    return Bool(type <= 1);
}
}   // namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_validQuantization_ScalarQuantization

// @f4 0x141ec4010  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:130
namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy_RotationQuantization {
float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion32();
float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion48();
float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion16();
float hkaSignedQuaternion_getApproximateAccuracySignedQuaternion128();

class hkaSignedQuaternion
{
public:
    static float getApproximateAccuracySignedQuaternion24();
    static float getApproximateAccuracySignedQuaternion40();
};

class hkaSplineCompressedAnimation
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
        static float approximateQuantizationAccuracy(RotationQuantization type);
    };
};

// src: PC_PDB_2019 0x141ec4010
float hkaSplineCompressedAnimation::TrackCompressionParams::approximateQuantizationAccuracy(RotationQuantization type)
{
    switch (type)
    {
    case STRAIGHT16: return hkaSignedQuaternion_getApproximateAccuracySignedQuaternion16();
    case THREECOMP24: return hkaSignedQuaternion::getApproximateAccuracySignedQuaternion24();
    case POLAR32: return hkaSignedQuaternion_getApproximateAccuracySignedQuaternion32();
    case THREECOMP40: return hkaSignedQuaternion::getApproximateAccuracySignedQuaternion40();
    case THREECOMP48: return hkaSignedQuaternion_getApproximateAccuracySignedQuaternion48();
    case UNCOMPRESSED: return hkaSignedQuaternion_getApproximateAccuracySignedQuaternion128();
    }
    return 0.0f;
}
}   // namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy_RotationQuantization

// @f4 0x141ec4070  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:152
extern const float real_3c000000;  // the value for kind 0
extern const float real_38000000;  // the value for kind 1

// Returns the constant for kind 0 or 1, and 0 for every other kind.
float hkaSplineCompressedAnimation_TrackCompressionParams_approximateQuantizationAccuracy_ScalarQuantization(int kind)
{
    switch (kind) {
    case 0:
        return real_3c000000;
    case 1:
        return real_38000000;
    }
    return 0.0f;
}

// @f4 0x141ec40a0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:31
// One validation record; the callee inspects its scalar fields.
struct ValidationRecord {
    char bytes[0x1c];
};

struct ValidationArray {
    ValidationRecord* records;
    int count;
};

// The callee writes its result through the second argument and returns that pointer.
bool* hkaSplineCompressedAnimation_TrackCompressionParams_isOk(ValidationRecord* record, bool* result);

bool* hkaSplineCompressedAnimation_PerTrackCompressionParams_isOk(ValidationArray* array, bool* out)
{
    for (int i = 0; i < array->count; ++i) {
        bool valid;
        if (!*hkaSplineCompressedAnimation_TrackCompressionParams_isOk(&array->records[i], &valid)) {
            *out = false;
            return out;
        }
    }
    *out = true;
    return out;
}

// @f4 0x141ec4120  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:243
namespace ns_hkaSplineCompressedAnimation_sampleTracks {
class hkQsTransformf;

class hkaAnimation
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void sampleTracks(float time, int numTransformTracks, hkQsTransformf* transformTracksOut, int numFloatTracks, float* floatTracksOut) const;
    virtual void sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const;
    char pad08[0x10];
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    using hkaAnimation::sampleTracks;
    virtual void sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const;
};

// src: PC_PDB_2019 0x141ec4120
void hkaSplineCompressedAnimation::sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const
{
    sampleTracks(time, m_numberOfTransformTracks, transformTracksOut, m_numberOfFloatTracks, floatTracksOut);
}
}   // namespace ns_hkaSplineCompressedAnimation_sampleTracks

// @f4 0x141ec4150  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:258
namespace ns_hkaSplineCompressedAnimation_samplePartialTracks {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

typedef unsigned char hkUint8;
typedef unsigned int hkUint32;
typedef unsigned __int64 hkUlong;
typedef float hkReal;
typedef __m128 hkQuadFloat32;

// g_vectorfConstants[HK_QUADREAL_1]: (1, 1, 1, 1)
extern const hkQuadFloat32 g_vectorfConstants_3_m128_f32_0;
// 2^23 in each lane: floats at or above it have no fraction
extern const hkQuadFloat32 two23_hkaSplineCompressedAnimation;

// The per-thread stream of timer commands.
class hkMonitorStream {
public:
    struct TimerCommand {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;

        void setTime() { m_time0 = (hkUint32)__rdtsc(); }
    };

    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    bool memoryAvailable() const { return m_end < m_capacityMinus16; }
    void* getEnd() { return m_end; }
    void setEnd(void* end) { m_end = static_cast<char*>(end); }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    // the thread-local slot of the stream
    static unsigned long hkMonitorStream_m_instance;
};

namespace hkMath {
template <class T>
inline T max2(T x, T y)
{
    return x > y ? x : y;
}

template <class T>
inline T min2(T x, T y)
{
    return x < y ? x : y;
}

inline hkQuadFloat32 quadReciprocal(const hkQuadFloat32& r)
{
    const hkQuadFloat32 rb = _mm_rcp_ps(r);
    // one Newton-Raphson refinement
    const hkQuadFloat32 rbr = _mm_mul_ps(r, rb);
    const hkQuadFloat32 d = _mm_sub_ps(_mm_set1_ps(2.0f), rbr);
    return _mm_mul_ps(rb, d);
}

inline hkQuadFloat32 quadFloor(const hkQuadFloat32& v)
{
    const hkQuadFloat32 b = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
    const hkQuadFloat32 d = _mm_sub_ps(_mm_add_ps(_mm_add_ps(_mm_sub_ps(v, two23_hkaSplineCompressedAnimation), two23_hkaSplineCompressedAnimation), two23_hkaSplineCompressedAnimation), two23_hkaSplineCompressedAnimation);
    const hkQuadFloat32 largeMaskE = _mm_cmpgt_ps(b, two23_hkaSplineCompressedAnimation);
    const hkQuadFloat32 g = _mm_cmplt_ps(v, d);
    const hkQuadFloat32 h = _mm_cvtepi32_ps(_mm_castps_si128(g));
    const hkQuadFloat32 t = _mm_add_ps(d, h);
    return _mm_or_ps(_mm_and_ps(largeMaskE, v), _mm_andnot_ps(largeMaskE, t));
}
}


class hkSimdFloat32 {
public:
    hkSimdFloat32() {}
    hkSimdFloat32(const hkQuadFloat32& q) : m_real(q) {}

    static hkSimdFloat32 fromFloat(const hkReal& x)
    {
        hkSimdFloat32 r;
        r.setFromFloat(x);
        return r;
    }
    static hkSimdFloat32 fromInt32(const int& x)
    {
        hkSimdFloat32 r;
        r.setFromInt32(x);
        return r;
    }
    void setFromFloat(const hkReal& x)
    {
        hkQuadFloat32 s = _mm_load_ss(&x);
        m_real = _mm_shuffle_ps(s, s, 0);
    }
    void setFromInt32(const int& x)
    {
        hkQuadFloat32 s = _mm_cvtsi32_ss(_mm_setzero_ps(), x);
        m_real = _mm_shuffle_ps(s, s, 0);
    }
    // a / b with a refined reciprocal estimate
    hkSimdFloat32 operator/(const hkSimdFloat32& o) const { return _mm_mul_ps(m_real, hkMath::quadReciprocal(o.m_real)); }
    void setZero() { m_real = _mm_setzero_ps(); }
    void mul(const hkSimdFloat32& o) { m_real = _mm_mul_ps(m_real, o.m_real); }

    hkSimdFloat32 operator-(const hkSimdFloat32& o) const { return _mm_sub_ps(m_real, o.m_real); }

    void setFloor(const hkSimdFloat32& a) { m_real = hkMath::quadFloor(a.m_real); }
    void setMax(const hkSimdFloat32& a, const hkSimdFloat32& b) { m_real = _mm_max_ps(a.m_real, b.m_real); }

    hkVector4fComparison greaterZero() const
    {
        hkVector4fComparison c;
        c.m_mask = _mm_cmplt_ps(_mm_setzero_ps(), m_real);
        return c;
    }
    hkVector4fComparison greater(const hkSimdFloat32& o) const
    {
        hkVector4fComparison c;
        c.m_mask = _mm_cmpgt_ps(m_real, o.m_real);
        return c;
    }
    // Clamps a between minVal and maxVal; a NaN becomes maxVal.
    void setClamped(const hkSimdFloat32& a, const hkSimdFloat32& minVal, const hkSimdFloat32& maxVal)
    {
        const hkVector4fComparison maxValGtA = maxVal.greater(a);
        hkSimdFloat32 clamped;
        clamped.setSelect(maxValGtA, a, maxVal);
        setMax(minVal, clamped);
    }
    void zeroIfFalse(const hkVector4fComparison& c) { m_real = _mm_and_ps(m_real, c.m_mask); }
    void setSelect(const hkVector4fComparison& c, const hkSimdFloat32& t, const hkSimdFloat32& f)
    {
        m_real = _mm_or_ps(_mm_and_ps(c.m_mask, t.m_real), _mm_andnot_ps(c.m_mask, f.m_real));
    }

    void storeSaturateInt32(int* out) const { *out = _mm_cvtsi128_si32(_mm_cvttps_epi32(m_real)); }
    hkReal getReal() const { return _mm_cvtss_f32(m_real); }

    hkQuadFloat32 m_real;
};





struct hkaCompression {
    static const hkUint8* computePackedNurbsOffsets(const hkUint8* base, const hkUint32* p, hkUint32 i, hkUint32 d);
};

// The base of animations: sampled at a time to local-space track values.
class hkaAnimatedReferenceFrame;
class hkaAnimation {
public:
    virtual ~hkaAnimation();
    virtual void firstVirtualTableFunction();
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    virtual void sampleTracks(hkReal time, hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const;
    virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut) const;
    virtual void sampleIndividualTransformTracks(hkReal time, const short* tracks, hkUint32 numTracks, hkQsTransformf* transformOut) const;
    virtual void sampleIndividualFloatTracks(hkReal time, const short* tracks, hkUint32 numTracks, hkReal* out) const;
    virtual int getSizeInBytes() const;
    virtual int getNumOriginalFrames() const;

    // Converts a time to the frame before it and the fraction towards the next frame.
    __forceinline void getFrameAndDelta(hkReal time, hkUint32& frameOut, hkReal& deltaOut) const
    {
        const hkUint32 maxFrameIndex = getNumOriginalFrames() - 1;
        const hkSimdFloat32 timeS = hkSimdFloat32::fromFloat(time);
        const hkSimdFloat32 duration = hkSimdFloat32::fromFloat(m_duration);
        const hkSimdFloat32 fraction = timeS / duration;
        const hkSimdFloat32 maxFrame = hkSimdFloat32::fromInt32(maxFrameIndex);
        hkSimdFloat32 frameFloat = fraction;
        frameFloat.mul(maxFrame);
        // an animation without duration stays on frame 0
        frameFloat.zeroIfFalse(duration.greaterZero());
        hkSimdFloat32 frame;
        frame.setFloor(frameFloat);
        frame.storeSaturateInt32((int*)&frameOut);
        if (frameOut > maxFrameIndex - 1) {
            frameOut = maxFrameIndex - 1;
            deltaOut = 1.0f;
            return;
        }
        hkSimdFloat32 zero;
        zero.setZero();
        hkSimdFloat32 delta;
        delta.setClamped(frameFloat - frame, zero, hkSimdFloat32(g_vectorfConstants_3_m128_f32_0));
        deltaOut = delta.getReal();
    }

    int m_memSizeAndRefCount;
    int m_pad;
    int m_type;
    hkReal m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<void*> m_annotationTracks;
};

// An animation stored as blocks of quantized spline curves.
class hkaSplineCompressedAnimation : public hkaAnimation {
public:
    virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut) const;

private:
    template <int N>
    void sampleTranslation(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8* __restrict& dataInOut, hkVector4f& out) const;
    template <int N>
    void sampleRotation(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8* __restrict& dataInOut, hkQuaternionf& out) const;
    template <int N>
    void sampleScale(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8* __restrict& dataInOut, hkVector4f& out) const;
    template <int N>
    void sampleFloat(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8* __restrict& dataInOut, hkReal& out) const;

    // Finds the block holding a frame, the time inside it and that time in quantized steps.
    void getBlockAndTime(hkUint32 frame, hkReal delta, int& blockOut, hkReal& blockTimeOut, hkUint8& quantizedTimeOut) const
    {
        blockOut = frame / (m_maxFramesPerBlock - 1);
        blockOut = hkMath::max2(blockOut, 0);
        blockOut = hkMath::min2(blockOut, m_numBlocks - 1);
        const hkUint32 firstFrameOfBlock = blockOut * (m_maxFramesPerBlock - 1);
        const hkReal realFrame = hkReal(frame - firstFrameOfBlock) + delta;
        blockTimeOut = realFrame * m_frameDuration;
        quantizedTimeOut = hkUint8((blockTimeOut * m_blockInverseDuration) * (m_maxFramesPerBlock - 1));
    }

public:
    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    hkReal m_blockDuration;
    hkReal m_blockInverseDuration;
    hkReal m_frameDuration;
    hkArray<hkUint32> m_blockOffsets;
    hkArray<hkUint32> m_floatBlockOffsets;
    hkArray<hkUint32> m_transformOffsets;
    hkArray<hkUint32> m_floatOffsets;
    hkArray<hkUint8> m_data;
    int m_endian;
};

// src: PC_PDB_2019 0x141ec4150
// Samples the first transform and float tracks at a time: finds the block of the frame, then
// decodes each track's translation, rotation and scale as its mask byte describes.
void hkaSplineCompressedAnimation::samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut) const
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    if (stream.memoryAvailable()) {
        hkMonitorStream::TimerCommand* h = static_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
        h->m_commandAndMonitor = "TtSampleSpline";
        h->setTime();
        stream.setEnd(h + 1);
    }

    hkUint32 frame;
    hkReal delta;
    getFrameAndDelta(time, frame, delta);

    int block;
    hkReal blockTime;
    hkUint8 quantizedTime;
    getBlockAndTime(frame, delta, block, blockTime, quantizedTime);

    const hkUint8* blockData = hkaCompression::computePackedNurbsOffsets(m_data.begin(), m_blockOffsets.begin(), block, m_maskAndQuantizationSize);
    const hkUint8* transformData = blockData;
    const hkUint8* mask = hkaCompression::computePackedNurbsOffsets(m_data.begin(), m_blockOffsets.begin(), block, 0x80000000);

    if (blockData && mask) {
        for (hkUint32 i = 0; i < maxNumTransformTracks; ++i) {
            const hkUint32 quantization = *mask++;
            const int rotationType = (quantization >> 2) & 0xf;
            const int scaleType = quantization >> 6;
            const int translationType = quantization & 3;

            switch (translationType) {
            case 0:
                sampleTranslation<0>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_translation);
                mask++;
                break;
            case 1:
                sampleTranslation<1>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_translation);
                mask++;
                break;
            }

            switch (rotationType) {
            case 0:
                sampleRotation<0>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            case 1:
                sampleRotation<1>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            case 2:
                sampleRotation<2>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            case 3:
                sampleRotation<3>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            case 4:
                sampleRotation<4>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            case 5:
                sampleRotation<5>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_rotation);
                mask++;
                break;
            }

            switch (scaleType) {
            case 0:
                sampleScale<0>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_scale);
                mask++;
                break;
            case 1:
                sampleScale<1>(blockTime, quantizedTime, *mask, transformData, transformTracksOut[i].m_scale);
                mask++;
                break;
            }
        }

        const hkUlong blockOffset = m_blockOffsets[block];
        const hkUint8* __restrict& floatData = transformData;
        floatData = m_data.begin() + m_floatBlockOffsets[block] + blockOffset;
        const hkUint8* floatMask = m_data.begin() + 4 * m_numberOfTransformTracks + blockOffset;

        for (hkUint32 i = 0; i < maxNumFloatTracks; ++i) {
            const hkUint8 quantization = *floatMask++;
            const int floatType = (quantization >> 1) & 3;
            const hkUint8 floatBits = quantization & 0xf9;

            switch (floatType) {
            case 0:
                sampleFloat<0>(blockTime, quantizedTime, floatBits, floatData, floatTracksOut[i]);
                break;
            case 1:
                sampleFloat<1>(blockTime, quantizedTime, floatBits, floatData, floatTracksOut[i]);
                break;
            }
        }
    }

    if (stream.memoryAvailable()) {
        hkMonitorStream::TimerCommand* h = static_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
        h->m_commandAndMonitor = "Et";
        h->setTime();
        stream.setEnd(h + 1);
    }
}
}   // namespace ns_hkaSplineCompressedAnimation_samplePartialTracks

// @f4 0x141ec4740  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:373
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaSplineCompressedAnimation_sampleIndividualTransformTracks {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141ec4740); hkl_getFrameAndDelta ported from Havok 2014.1 hkaAnimation.inl:22-49 (HK_FORCE_INLINE at :22, free helper), hkl_getBlockAndTime from hkaSplineCompressedAnimation.inl:193-209 (HK_FORCE_INLINE at :193, free helper); PDB-named virtual declarations (hkaAnimation slots 4-9) added to the layout class for the getNumOriginalFrames call: HELD
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkaAnnotationTrack;
class hkaCompression;
class hkaSplineCompressedAnimation;
class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    virtual void sampleIndividualTransformTracks(float time, short const * tracks, unsigned int numTracks, hkQsTransformf * transformTracksOut) const;   // the target
private:
    template<int V0> void sampleTranslation(float, unsigned char, unsigned char, unsigned char const * __restrict &, hkVector4f &) const;   // callee 0x141ec7620 (member template declaration)
    template<int V0> void sampleRotation(float, unsigned char, unsigned char, unsigned char const * __restrict &, hkQuaternionf &) const;   // callee 0x141ec7510 (member template declaration)
    template<int V0> void sampleScale(float, unsigned char, unsigned char, unsigned char const * __restrict &, hkVector4f &) const;   // callee 0x141ec7560 (member template declaration)
public:
    int m_numFrames;   // 0x38
    int m_numBlocks;   // 0x3c
    int m_maxFramesPerBlock;   // 0x40
    int m_maskAndQuantizationSize;   // 0x44
    float m_blockDuration;   // 0x48
    float m_blockInverseDuration;   // 0x4c
    float m_frameDuration;   // 0x50
    hkArray<unsigned int,hkContainerHeapAllocator> m_blockOffsets;   // 0x58
    hkArray<unsigned int,hkContainerHeapAllocator> m_floatBlockOffsets;   // 0x68
    hkArray<unsigned int,hkContainerHeapAllocator> m_transformOffsets;   // 0x78
    hkArray<unsigned int,hkContainerHeapAllocator> m_floatOffsets;   // 0x88
    hkArray<unsigned char,hkContainerHeapAllocator> m_data;   // 0x98
    int m_endian;   // 0xa8
};
class hkaAnnotationTrack
{
public:
    struct Annotation;
    struct Annotation
    {
        float m_time;   // 0x0
        hkStringPtr m_text;   // 0x8
    };
    hkStringPtr m_trackName;   // 0x0
    hkArray<hkaAnnotationTrack::Annotation,hkContainerHeapAllocator> m_annotations;   // 0x8
};
class hkaCompression
{
public:
    static unsigned char const * computePackedNurbsOffsets(unsigned char const * base, unsigned int const * m_blockOffsets, unsigned int block, unsigned int maskAndQuantizationSize);   // callee 0x141fbeb60
};


// ported from Havok 2014.1 hkaAnimation.inl:22-49 (hkaAnimation::getFrameAndDelta, HK_FORCE_INLINE at :22), as a free helper
static __forceinline void hkl_getFrameAndDelta(const hkaAnimation* anim, hkReal time, hkUint32& frameOut, hkReal& deltaOut)
{
    const hkUint32 maxFrameIndex = anim->getNumOriginalFrames() - 1;
    const hkSimdReal t = hkSimdReal::fromFloat(time);
    hkSimdReal frameFloat;
    hkSimdReal d; d.load<1>(&anim->m_duration);
    frameFloat.setFromInt32((hkInt32)maxFrameIndex);
    frameFloat.mul(t / d);
    frameFloat.zeroIfFalse(d.greaterZero());
    hkSimdReal floorFrame;
    floorFrame.setFloor(frameFloat);
    floorFrame.storeSaturateInt32((hkInt32*)&frameOut);
    if (frameOut > maxFrameIndex - 1)
    {
        frameOut = maxFrameIndex - 1;
        deltaOut = hkReal(1);
        return;
    }
    hkSimdReal clampedDelta;
    clampedDelta.setClampedZeroOne(frameFloat - floorFrame);
    deltaOut = clampedDelta.getReal();
}

// ported from Havok 2014.1 hkaSplineCompressedAnimation.inl:193-209 (getBlockAndTime, HK_FORCE_INLINE at :193), as a free helper
static __forceinline void hkl_getBlockAndTime(const hkaSplineCompressedAnimation* anim, hkUint32 frame, hkReal delta, int& blockOut, hkReal& blockTimeOut, hkUint8& quantizedTimeOut)
{
    blockOut = frame / (anim->m_maxFramesPerBlock - 1);
    blockOut = hkMath::max2(blockOut, 0);
    blockOut = hkMath::min2(blockOut, anim->m_numBlocks - 1);
    const hkUint32 firstFrameOfBlock = blockOut * (anim->m_maxFramesPerBlock - 1);
    const hkReal realFrame = hkReal(frame - firstFrameOfBlock) + delta;
    blockTimeOut = realFrame * anim->m_frameDuration;
    quantizedTimeOut = static_cast<hkUint8>((blockTimeOut * anim->m_blockInverseDuration) * (anim->m_maxFramesPerBlock - 1));
}

void hkaSplineCompressedAnimation::sampleIndividualTransformTracks(float time, const short* tracks, unsigned int numTracks, hkQsTransformf* transformTracksOut) const
{
    hkUint32 frame;
    hkReal delta;
    hkl_getFrameAndDelta(this, time, frame, delta);
    int block;
    hkReal blockTime;
    hkUint8 quantizedTime;
    hkl_getBlockAndTime(this, frame, delta, block, blockTime, quantizedTime);

    for (hkUint32 i = 0; i < numTracks; i++)
    {
        const short track = tracks[i];
        if (track < 0 || track >= m_numberOfTransformTracks)
        {
            transformTracksOut[i].setZero();
            continue;
        }
        const hkUint8* data = hkaCompression::computePackedNurbsOffsets(m_data.begin(), m_blockOffsets.begin(), block, m_transformOffsets[block * m_numberOfTransformTracks + track]);
        const hkUint8* masks = hkaCompression::computePackedNurbsOffsets(m_data.begin(), m_blockOffsets.begin(), block, track * 4);
        const hkUint8 packed = masks[0];
        int translationQ = (packed >> 0) & 0x03;
        int rotationQ = (packed >> 2) & 0x0F;
        int scaleQ = (packed >> 6) & 0x03;
        switch (translationQ)
        {
        case 0:
            sampleTranslation<0>(blockTime, quantizedTime, masks[1], data, transformTracksOut[i].m_translation);
            break;
        case 1:
            sampleTranslation<1>(blockTime, quantizedTime, masks[1], data, transformTracksOut[i].m_translation);
            break;
        }
        switch (rotationQ)
        {
        case 0:
            sampleRotation<0>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        case 1:
            sampleRotation<1>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        case 2:
            sampleRotation<2>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        case 3:
            sampleRotation<3>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        case 4:
            sampleRotation<4>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        case 5:
            sampleRotation<5>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        }
        switch (scaleQ)
        {
        case 0:
            sampleScale<0>(blockTime, quantizedTime, masks[3], data, transformTracksOut[i].m_scale);
            break;
        case 1:
            sampleScale<1>(blockTime, quantizedTime, masks[3], data, transformTracksOut[i].m_scale);
            break;
        }
    }
}
}   // namespace ns_hkaSplineCompressedAnimation_sampleIndividualTransformTracks
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ec4c20  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:457
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaSplineCompressedAnimation_sampleIndividualFloatTracks {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

extern const __m128 two23_hkaSplineCompressedAnimation;
class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject {
public:
  virtual void sampleTracks(float, hkQsTransformf *, float *) const = 0;
  virtual void samplePartialTracks(float, unsigned, hkQsTransformf *, unsigned,
                                   float *) const;
  virtual void sampleIndividualTransformTracks(float, const short *, unsigned,
                                               hkQsTransformf *) const = 0;
  virtual void sampleIndividualFloatTracks(float, const short *, unsigned,
                                           float *) const = 0;
  virtual int getSizeInBytes() const = 0;
  virtual int getNumOriginalFrames() const = 0;
  void getFrameAndDelta(float time, unsigned &frame, float &delta) const;
  int m_type;
  float m_duration;
  int m_numberOfTransformTracks, m_numberOfFloatTracks;
  const class hkaAnimatedReferenceFrame *m_extractedMotion;
  hkArray<hkaAnnotationTrack> m_annotationTracks;
};
__forceinline void hkaAnimation::getFrameAndDelta(float time, unsigned &frame,
                                                  float &delta) const {
  unsigned maxFrameIndex = getNumOriginalFrames() - 1;
  hkSimdFloat32 sampleTime, duration, frameFloat;
  sampleTime.setFromFloat(time);
  duration.load<1>(&m_duration);
  frameFloat.setFromInt32(static_cast<int>(maxFrameIndex));
  frameFloat.mul(sampleTime / duration);
  frameFloat.zeroIfFalse(duration.greaterZero());
  hkSimdFloat32 floorFrame;
  const __m128 &input = frameFloat.m_real;
  const __m128 &wholeLimit = two23_hkaSplineCompressedAnimation;
  __m128 magnitude = _mm_castsi128_ps(
      _mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(input), 1), 1));
  __m128 nearest = _mm_sub_ps(
      _mm_add_ps(_mm_add_ps(_mm_sub_ps(input, wholeLimit), wholeLimit),
                 wholeLimit),
      wholeLimit);
  __m128 correction =
      _mm_cvtepi32_ps(_mm_castps_si128(_mm_cmplt_ps(input, nearest)));
  __m128 integral = _mm_cmpgt_ps(magnitude, wholeLimit);
  floorFrame.m_real =
      _mm_or_ps(_mm_and_ps(input, integral),
                _mm_andnot_ps(integral, _mm_add_ps(nearest, correction)));
  int wholeFrame;
  floorFrame.storeSaturateInt32(&wholeFrame);
  frame = static_cast<unsigned>(wholeFrame);
  if (frame > maxFrameIndex - 1) {
    frame = maxFrameIndex - 1;
    delta = 1.0f;
  } else {
    hkSimdFloat32 value = frameFloat - floorFrame;
    value.setClampedZeroOne(value);
    delta = value.getReal();
  }
}

class hkaSplineCompressedAnimation : public hkaAnimation {
public:
  int m_numFrames, m_numBlocks, m_maxFramesPerBlock, m_maskAndQuantizationSize;
  float m_blockDuration, m_blockInverseDuration, m_frameDuration;
  hkArray<unsigned> m_blockOffsets, m_floatBlockOffsets, m_transformOffsets,
      m_floatOffsets;
  hkArray<unsigned char> m_data;
  int m_endian;
  void sampleIndividualFloatTracks(float, const short *, unsigned,
                                   float *) const;
};
extern unsigned char const *hkaCompression_computePackedNurbsOffsets(unsigned char const *base,
                                          unsigned int const *m_blockOffsets,
                                          unsigned int block,
                                          unsigned int maskAndQuantizationSize);
extern void hkaSplineCompressedAnimation_sampleFloat_1(hkaSplineCompressedAnimation const *self, float time,
                          unsigned char quantizedTime, unsigned char mask,
                          unsigned char const *__restrict &dataInOut,
                          float &out);
extern void hkaSplineCompressedAnimation_sampleFloat_0(hkaSplineCompressedAnimation const *self, float time,
                          unsigned char quantizedTime, unsigned char mask,
                          unsigned char const *__restrict &dataInOut,
                          float &out);

// src: PC_PDB_2019 0x141ec4c20
void hkaSplineCompressedAnimation::sampleIndividualFloatTracks(
    float time, const short *tracks, unsigned numTracks,
    float *floatTracksOut) const {
  unsigned frame;
  float delta;
  getFrameAndDelta(time, frame, delta);
  int block = frame / (m_maxFramesPerBlock - 1);
  block = hkMath::max2(block, 0);
  block = hkMath::min2(block, m_numBlocks - 1);
  float blockTime = (float(frame - block * (m_maxFramesPerBlock - 1)) + delta) *
                    m_frameDuration;
  unsigned char quantizedTime = static_cast<unsigned char>(
      (blockTime * m_blockInverseDuration) * (m_maxFramesPerBlock - 1));
  for (unsigned i = 0; i < numTracks; ++i) {
    short track = tracks[i];
    if (track < 0 || track >= m_numberOfFloatTracks) {
      floatTracksOut[i] = 0;
      continue;
    }
    const unsigned char *data =
        hkaCompression_computePackedNurbsOffsets(m_data.begin(), m_blockOffsets.begin(), block,
                      m_floatOffsets[block * m_numberOfFloatTracks + track]);
    const unsigned char packed =
        *hkaCompression_computePackedNurbsOffsets(m_data.begin(), m_blockOffsets.begin(), block,
                       4 * m_numberOfTransformTracks + track);
    unsigned char mask = packed & 0xf9;
    int quantization = (packed >> 1) & 3;
    switch (quantization) {
    case 0:
      hkaSplineCompressedAnimation_sampleFloat_0(this, blockTime, quantizedTime, mask, data,
                    floatTracksOut[i]);
      break;
    case 1:
      hkaSplineCompressedAnimation_sampleFloat_1(this, blockTime, quantizedTime, mask, data,
                    floatTracksOut[i]);
      break;
    }
  }
}
}   // namespace ns_hkaSplineCompressedAnimation_sampleIndividualFloatTracks
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141ec4eb0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:166

int hkaSplineCompressedAnimation::getNumOriginalFrames() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x38);
}

// @f4 0x141ec4ec0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:179
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int hkaSplineCompressedAnimation_getNumDataChunks()
{
    return 3;
}

// @f4 0x141ec4ed0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:186
#pragma push_macro("HK_NEXT_MULTIPLE_OF")
namespace ns_hkaSplineCompressedAnimation_getDataChunks {
// Havok 2014.1 hkBaseDefs.h
#define HK_NEXT_MULTIPLE_OF(ALIGNMENT, VALUE)  ( ((VALUE) + ((ALIGNMENT)-1)) & (~((ALIGNMENT)+(VALUE)*0-1)) )

class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;

// Havok 2014.1 hkaAnimation.h
class hkaAnimation : public hkReferencedObject
{
public:
	enum AnimationType {};

	struct DataChunk
	{
		inline void setRaw(const hkUint8* data, hkUint32 size)
		{
			m_data = data;
			m_size = size;
		}

		template <class T>
		inline void setObject(const T* x)
		{
			setRaw((const hkUint8*)x, sizeof(T));
		}

		const hkUint8* m_data;
		hkUint32 m_size;
	};

	virtual void getDataChunks(hkUint32 frame, hkReal delta, DataChunk* dataChunks, int m_numDataChunks) const;

protected:
	hkEnum<hkaAnimation::AnimationType, hkInt32> m_type;

public:
	hkReal m_duration;
	int m_numberOfTransformTracks;
	int m_numberOfFloatTracks;

protected:
	hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;

public:
	hkArray<hkaAnnotationTrack> m_annotationTracks;
};

// Havok 2014.1 hkaSplineCompressedAnimation.h
class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
	virtual void getDataChunks(hkUint32 frame, hkReal delta, DataChunk* dataChunks, int m_numDataChunks) const;

private:
	__forceinline void getBlockAndTime(hkUint32 frame, hkReal delta, int& blockOut, hkReal& blockTimeOut, hkUint8& quantizedTimeOut) const;

	int m_numFrames;
	int m_numBlocks;
	int m_maxFramesPerBlock;
	int m_maskAndQuantizationSize;
	hkReal m_blockDuration;
	hkReal m_blockInverseDuration;
	hkReal m_frameDuration;
	hkArray<hkUint32> m_blockOffsets;
	hkArray<hkUint32> m_floatBlockOffsets;
	hkArray<hkUint32> m_transformOffsets;
	hkArray<hkUint32> m_floatOffsets;
	hkArray<hkUint8> m_data;
	int m_endian;
};

// Havok 2014.1 hkaSplineCompressedAnimation.inl
__forceinline void hkaSplineCompressedAnimation::getBlockAndTime(hkUint32 frame, hkReal delta, int& blockOut, hkReal& blockTimeOut, hkUint8& quantizedTimeOut) const
{
	blockOut = frame / (m_maxFramesPerBlock - 1);
	blockOut = hkMath::max2(blockOut, 0);
	blockOut = hkMath::min2(blockOut, m_numBlocks - 1);
	const hkUint32 firstFrameOfBlock = blockOut * (m_maxFramesPerBlock - 1);
	const hkReal realFrame = hkReal(frame - firstFrameOfBlock) + delta;
	blockTimeOut = realFrame * m_frameDuration;
	quantizedTimeOut = static_cast<hkUint8>((blockTimeOut * m_blockInverseDuration) * (m_maxFramesPerBlock - 1));
}

// src: PC_PDB_2019 0x141ec4ed0
void hkaSplineCompressedAnimation::getDataChunks(hkUint32 frame, hkReal delta, DataChunk* dataChunks, int numDataChunks) const
{
	dataChunks[0].setObject(this);

	int block;
	hkReal blockTime;
	hkUint8 quantizedTime;
	getBlockAndTime(frame, delta, block, blockTime, quantizedTime);

	const hkUint32 end = (block == m_numBlocks - 1) ? m_data.getSize() : m_blockOffsets[block + 1];
	hkUint32 size = end - m_blockOffsets[block];
	size = HK_NEXT_MULTIPLE_OF(16, size);
	dataChunks[1].setRaw(m_data.begin() + m_blockOffsets[block], size);

	dataChunks[2].setObject(&m_floatBlockOffsets[block]);
}
}   // namespace ns_hkaSplineCompressedAnimation_getDataChunks
#pragma pop_macro("HK_NEXT_MULTIPLE_OF")

// @f4 0x141ec4f60  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:216
namespace ns_hkaSplineCompressedAnimation_getMaxSizeOfCombinedDataChunks {
// src: PC_PDB_2019 0x141ec4f60
// Largest combined data chunk: walk the per-block offsets backwards from the end of
// the data block, keep the widest span, then round up to 16 and add the chunk header.

template <typename T, typename ALLOC = void>
struct hkArray
{
	T* m_data;              // 0x00
	int m_size;             // 0x08
	int m_capacityAndFlags; // 0x0c

	T& operator[](int i) { return m_data[i]; }
	const T& operator[](int i) const { return m_data[i]; }
};

class hkaSplineCompressedAnimation
{
public:
	virtual int getMaxSizeOfCombinedDataChunks() const;

	char m_pad0[0x30];                                  // 0x008
	int m_numFrames;                                    // 0x038
	int m_numBlocks;                                    // 0x03c
	int m_maxFramesPerBlock;                            // 0x040
	int m_maskAndQuantizationSize;                      // 0x044
	float m_blockDuration;                              // 0x048
	float m_blockInverseDuration;                       // 0x04c
	float m_frameDuration;                              // 0x050
	char m_pad1[4];                                     // 0x054
	hkArray<unsigned int> m_blockOffsets;               // 0x058
	hkArray<unsigned int> m_floatBlockOffsets;          // 0x068
	hkArray<unsigned int> m_transformOffsets;           // 0x078
	hkArray<unsigned int> m_floatOffsets;               // 0x088
	hkArray<unsigned char> m_data;                      // 0x098
	int m_endian;                                       // 0x0a8
};

int hkaSplineCompressedAnimation::getMaxSizeOfCombinedDataChunks() const
{
	int iMaxSize = 0;
	int iEndOffset = m_data.m_size;
	for (int i = m_blockOffsets.m_size - 1; i >= 0; --i)
	{
		iEndOffset -= (int)m_blockOffsets[i];
		iMaxSize = iMaxSize > iEndOffset ? iMaxSize : iEndOffset;
		iEndOffset = (int)m_blockOffsets[i];
	}
	return (int)(((unsigned __int64)(iMaxSize + 0xf) & ~(unsigned __int64)0xf) + 0xc0);
}
}   // namespace ns_hkaSplineCompressedAnimation_getMaxSizeOfCombinedDataChunks

// @f4 0x141ec4fb0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:1110
namespace ns_hkaSplineCompressedAnimation_samplePartialWithDataChunks {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
class hkMonitorStream {
  struct TimerCommand {
    const char *m_command;
    unsigned m_time0, m_time1;
  };
  char *m_start, *m_end, *m_capacity, *m_capacityMinus16;

public:
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
  void timer(const char *label) {
    if (m_end < m_capacityMinus16) {
      TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
      command->m_command = label;
      command->m_time0 = static_cast<unsigned>(__rdtsc());
      m_end = reinterpret_cast<char *>(command + 1);
    }
  }
};

class hkaAnimation : public hkReferencedObject {
public:
  struct DataChunk {
    const unsigned char *m_data;
    unsigned m_size;
  };
  int m_type;
  float m_duration;
  int m_numberOfTransformTracks, m_numberOfFloatTracks;
  const class hkaAnimatedReferenceFrame *m_extractedMotion;
  hkArray<class hkaAnnotationTrack> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation {
public:
  int m_numFrames, m_numBlocks, m_maxFramesPerBlock, m_maskAndQuantizationSize;
  float m_blockDuration, m_blockInverseDuration, m_frameDuration;
  static void samplePartialWithDataChunks(unsigned, float, unsigned,
                                          hkQsTransformf *, unsigned, float *,
                                          const DataChunk *, int);

private:
  template <int Quantization>
  void sampleTranslation(float, unsigned char, unsigned char,
                         const unsigned char *__restrict &, hkVector4f &) const;
  template <int Quantization>
  void sampleRotation(float, unsigned char, unsigned char,
                      const unsigned char *__restrict &, hkQuaternionf &) const;
  template <int Quantization>
  void sampleScale(float, unsigned char, unsigned char,
                   const unsigned char *__restrict &, hkVector4f &) const;
  template <int Quantization>
  void sampleFloat(float, unsigned char, unsigned char,
                   const unsigned char *__restrict &, float &) const;
  __forceinline void sampleTransforms(float time, unsigned char quantizedTime,
                                      unsigned maxNumTransformTracks,
                                      hkQsTransformf *transformTracksOut,
                                      const unsigned char *masks) const {
    const unsigned char *__restrict data = masks + m_maskAndQuantizationSize;
    for (unsigned track = 0; track < maxNumTransformTracks;
         ++track, masks += 4) {
      unsigned char packed = masks[0];
      int rotation = (packed >> 2) & 15;
      int scale = packed >> 6;
      int translation = packed & 3;
      switch (translation) {
      case 0:
        sampleTranslation<0>(time, quantizedTime, masks[1], data,
                             transformTracksOut[track].m_translation);
        break;
      case 1:
        sampleTranslation<1>(time, quantizedTime, masks[1], data,
                             transformTracksOut[track].m_translation);
        break;
      }
      switch (rotation) {
      case 0:
        sampleRotation<0>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      case 1:
        sampleRotation<1>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      case 2:
        sampleRotation<2>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      case 3:
        sampleRotation<3>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      case 4:
        sampleRotation<4>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      case 5:
        sampleRotation<5>(time, quantizedTime, masks[2], data,
                          transformTracksOut[track].m_rotation);
        break;
      }
      switch (scale) {
      case 0:
        sampleScale<0>(time, quantizedTime, masks[3], data,
                       transformTracksOut[track].m_scale);
        break;
      case 1:
        sampleScale<1>(time, quantizedTime, masks[3], data,
                       transformTracksOut[track].m_scale);
        break;
      }
    }
  }
  __forceinline void
  sampleFloats(float time, unsigned char quantizedTime,
               unsigned maxNumFloatTracks, float *floatTracksOut,
               const unsigned char *masks,
               const unsigned char *__restrict floatData) const {
    for (unsigned track = 0; track < maxNumFloatTracks; ++track) {
      unsigned char flags = *masks++;
      unsigned quantization = (flags >> 1) & 3;
      unsigned char mask = flags & 0xf9;
      switch (quantization) {
      case 0:
        sampleFloat<0>(time, quantizedTime, mask, floatData,
                       floatTracksOut[track]);
        break;
      case 1:
        sampleFloat<1>(time, quantizedTime, mask, floatData,
                       floatTracksOut[track]);
        break;
      }
    }
  }
};

// src: PC_PDB_2019 0x141ec4fb0
void hkaSplineCompressedAnimation::samplePartialWithDataChunks(
    unsigned frameIndex, float frameDelta, unsigned maxNumTransformTracks,
    hkQsTransformf *transformTracksOut, unsigned maxNumFloatTracks,
    float *floatTracksOut, const DataChunk *dataChunks, int numDataChunks) {
  hkMonitorStream &stream = hkMonitorStream::getInstance();
  stream.timer("TtSampleSplineChunk");
  const hkaSplineCompressedAnimation *anim =
      reinterpret_cast<const hkaSplineCompressedAnimation *>(
          dataChunks[0].m_data);
  const unsigned char *masks = dataChunks[1].m_data;
  int block = static_cast<int>(frameIndex / (anim->m_maxFramesPerBlock - 1));
  block = hkMath::max2(block, 0);
  block = hkMath::min2(block, anim->m_numBlocks - 1);
  float time = (static_cast<float>(frameIndex -
                                   block * (anim->m_maxFramesPerBlock - 1)) +
                frameDelta) *
               anim->m_frameDuration;
  unsigned char quantizedTime = static_cast<unsigned char>(
      time * anim->m_blockInverseDuration * (anim->m_maxFramesPerBlock - 1));
  anim->sampleTransforms(time, quantizedTime, maxNumTransformTracks,
                         transformTracksOut, masks);
  const unsigned char *__restrict floatData =
      dataChunks[1].m_data +
      *reinterpret_cast<const unsigned *>(dataChunks[2].m_data);
  masks = dataChunks[1].m_data + anim->m_numberOfTransformTracks * 4;
  anim->sampleFloats(time, quantizedTime, maxNumFloatTracks, floatTracksOut,
                     masks, floatData);
  stream.timer(str_Et);
}
}   // namespace ns_hkaSplineCompressedAnimation_samplePartialWithDataChunks

// @f4 0x141ec5450  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:172
int64_t hkaSplineCompressedAnimation_getSizeInBytes(int64_t self)
{
  return (uint64_t)*(uint32_t *)&((fields::hkaSplineCompressedAnimation *)self)->m_data_m_size +
         (uint64_t)
         (uint32_t)(((fields::hkaSplineCompressedAnimation *)self)->m_floatOffsets_m_size + ((fields::hkaSplineCompressedAnimation *)self)->m_transformOffsets_m_size + ((fields::hkaSplineCompressedAnimation *)self)->m_blockOffsets_m_size) * 4
         + 0xb0;
}

// @f4 0x141ec55f0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:616
namespace ns_hkaSplineCompressedAnimation_readKnots {
class hkaSplineCompressedAnimation
{
private:
	static inline hkUint8 read8(const hkUint8* __restrict & dataInOut)
	{
		hkUint8 v = *dataInOut;
		dataInOut += 1;
		return v;
	}

	static inline hkUint16 read16(const hkUint8* __restrict & dataInOut)
	{
		hkUint16 v = *reinterpret_cast<const hkUint16*>(dataInOut);
		dataInOut += 2;
		return v;
	}

	// Binary search for the knot span containing u in the quantized knot vector U[0..n+p+1].
	static inline int findSpan(int n, int p, hkUint8 u, const hkUint8* U)
	{
		if (u >= U[n + 1]) return n;
		if (u <= U[0]) return p;

		int low = p;
		int high = n + 1;
		int mid = (low + high) / 2;
		while (u < U[mid] || u >= U[mid + 1])
		{
			if (u < U[mid]) high = mid;
			else low = mid;
			mid = (low + high) / 2;
		}
		return mid;
	}

	static int readKnots(const hkUint8* __restrict & dataInOut, int* __restrict _n, int* __restrict _p, hkUint8 quantizedTime, hkReal frameDuration, hkReal* __restrict U);
};

// src: PC_PDB_2019 0x141ec55f0
int hkaSplineCompressedAnimation::readKnots(const hkUint8* __restrict & dataInOut, int* __restrict _n, int* __restrict _p, hkUint8 quantizedTime, hkReal frameDuration, hkReal* __restrict U)
{
	int n = read16(dataInOut);
	int p = read8(dataInOut);
	int m = n + p + 1;

	int span = findSpan(n, p, quantizedTime, dataInOut);

	hkSimdFloat32 d;
	d.setFromFloat(frameDuration);

	int i = 0;
	for (; i < 2 * p - 3; i += 4)
	{
		hkIntVector v;
		v.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(&dataInOut[span - p + 1 + i]));
		v.setSplit8To32(v);
		hkVector4f vf;
		v.convertS32ToF32(vf);
		vf.mul(d);
		vf.store<4>(&U[i]);
	}
	for (; i < 2 * p; ++i)
	{
		hkSimdFloat32 f;
		f.setFromUint8(dataInOut[span - p + 1 + i]);
		f.mul(d);
		f.store<1>(&U[i]);
	}

	*_p = p;
	*_n = n;
	dataInOut += m + 1;
	return span;
}
}   // namespace ns_hkaSplineCompressedAnimation_readKnots

// @f4 0x141ec5780  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:872
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// hkaSplineCompressedAnimation::evaluateSimple  // src: PC_PDB_2019 0x141ec5780
// Written after the Havok 2014.1.0 SDK (Animation/Animation/Animation/SplineCompressed/hkaSplineCompressedAnimation.h).
// Evaluates a B-spline of degree p (at most 3) at uR from its knots U and the p+1 control points P: the basis functions
// are built degree by degree from the knot differences left and right of uR, then blended with the control points.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION


void hkaSplineCompressedAnimation::evaluateSimple(hkReal uR, int p, const hkReal* __restrict U, const hkVector4f* __restrict P, hkVector4f& out)
{
    const hkSimdReal u = hkSimdReal::fromFloat(uR);
    const int i = p - 1;

    hkSimdReal N[4];
    hkSimdReal left[4];
    hkSimdReal right[4];

    N[0] = hkSimdReal::getConstant<HK_QUADREAL_1>();
    for (int j = 1; j <= p; j++)
    {
        hkSimdReal U0; U0.load<1>(&U[i + 1 - j]);
        hkSimdReal U1; U1.load<1>(&U[i + j]);

        left[j] = u - U0;
        right[j] = U1 - u;

        hkSimdReal saved; saved.setZero();
        for (int r = 0; r < j; r++)
        {
            hkSimdReal temp; temp.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(N[r], right[r + 1] + left[j - r]);
            N[r] = saved + right[r + 1] * temp;
            saved = left[j - r] * temp;
        }
        N[j] = saved;
    }

    hkVector4f tempOut;
    tempOut.setZero();
    for (int k = 0; k <= p; k++)
    {
        tempOut.addMul(N[k], P[k]);
    }
    out = tempOut;
}
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ec5930  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:920
#pragma push_macro("hkSse_floatTwo")
#define hkSse_floatTwo hkMath_hkSse_floatTwo
// src: PC_PDB_2019 0x141ec5930
void hkaSplineCompressedAnimation::evaluateSimple1(float uR,int,float const* U,hkVector4f const* P,hkVector4f& out){hkVector4f knots;knots.load<2,HK_IO_NATIVE_ALIGNED>(U);hkSimdFloat32 u=hkSimdFloat32::fromFloat(uR);hkSimdFloat32 left=u-knots.getComponent<0>();hkSimdFloat32 right=knots.getComponent<1>()-u;hkSimdFloat32 width=right+left;hkSimdFloat32 alpha;alpha.setDiv(left,width);out.setInterpolate(P[0],P[1],alpha);}
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141ec59a0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:942
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// hkaSplineCompressedAnimation::evaluateSimple2  // src: PC_PDB_2019 0x141ec59a0
// Written after the Havok 2014.1.0 SDK (Animation/Animation/Animation/SplineCompressed/hkaSplineCompressedAnimation.h).
// Evaluates a degree-2 B-spline at uR from its four knots U and three control points P: the basis functions are built
// degree by degree from the knot differences left and right, then the control points are blended with them.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION   // kit 2026-12-06.6 opt-in


void hkaSplineCompressedAnimation::evaluateSimple2(hkReal uR, int p, const hkReal* __restrict U, const hkVector4f* __restrict P, hkVector4f& out)
{
    // p is the degree, always 2 here (the SDK asserts it in debug builds)
    const hkSimdReal u = hkSimdReal::fromFloat(uR);

    hkSimdReal left[3];
    hkSimdReal right[3];
    hkSimdReal N0, N1, N2;

    hkVector4f U0123; U0123.load<4>(&U[0]);

    // degree 1
    {
        const hkSimdReal U0 = U0123.getComponent<1>();
        const hkSimdReal U1 = U0123.getComponent<2>();
        left[1] = u - U0;
        right[1] = U1 - u;

        hkSimdReal temp; temp.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(right[1] + left[1]);
        N0 = right[1] * temp;
        N1 = left[1] * temp;
    }

    // degree 2
    {
        const hkSimdReal U0 = U0123.getComponent<0>();
        const hkSimdReal U1 = U0123.getComponent<3>();
        left[2] = u - U0;
        right[2] = U1 - u;

        hkSimdReal saved;
        {
            hkSimdReal temp; temp.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(N0, right[1] + left[2]);
            N0 = right[1] * temp;
            saved = left[2] * temp;
        }
        {
            hkSimdReal temp; temp.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(N1, right[2] + left[1]);
            N1 = saved + right[2] * temp;
            N2 = left[1] * temp;
        }
    }

    hkVector4f tmpOut;
    tmpOut.setMul(N0, P[0]);
    tmpOut.addMul(N1, P[1]);
    tmpOut.addMul(N2, P[2]);
    out = tmpOut;
}
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ec5ad0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:1010
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS


// src: PC_PDB_2019 0x141ec5ad0
void hkaSplineCompressedAnimation::evaluateSimple3(float uR, int p, const float* __restrict U,
                                                   const hkVector4f* __restrict P, hkVector4f& out) {
    hkSimdFloat32 u;
    u.setFromFloat(uR);
    hkVector4f first, last;
    first.load<4, HK_IO_SIMD_ALIGNED>(U);
    last.load<2, HK_IO_SIMD_ALIGNED>(U + 4);

    hkSimdFloat32 left[3], right[3];
    left[0] = u - first.getComponent<2>();
    right[0] = first.getComponent<3>() - u;
    hkSimdFloat32 temp, saved;
    hkSimdFloat32 basis[3];
    temp.setReciprocal(right[0] + left[0]);
    basis[0].setMul(right[0], temp);
    basis[1].setMul(left[0], temp);

    left[1] = u - first.getComponent<1>();
    right[1] = last.getComponent<0>() - u;
    temp.setDiv(basis[0], left[1] + right[0]);
    basis[0].setMul(right[0], temp);
    saved.setMul(left[1], temp);
    temp.setDiv(basis[1], left[0] + right[1]);
    basis[1].setAddMul(saved, right[1], temp);
    basis[2].setMul(left[0], temp);

    // Expand the quadratic basis into the four cubic weights.
    hkSimdFloat32 n0, n1, n2, n3;
    left[2] = u - first.getComponent<0>();
    right[2] = last.getComponent<1>() - u;
    temp.setDiv(basis[0], left[2] + right[0]);
    n0.setMul(right[0], temp);
    saved.setMul(left[2], temp);
    temp.setDiv(basis[1], left[1] + right[1]);
    n1.setAddMul(saved, right[1], temp);
    saved.setMul(left[1], temp);
    temp.setDiv(basis[2], left[0] + right[2]);
    n2.setAddMul(saved, right[2], temp);
    n3.setMul(left[0], temp);

    out.setMul(P[0], n0);
    out.addMul(P[1], n1);
    out.addMul(P[2], n2);
    out.addMul(P[3], n3);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ec6620  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:671
namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_1 {
class hkaSignedQuaternion {
public:
    static void unpackSignedQuaternion40(const hkUint8* __restrict in, hkQuaternionf* __restrict out);
};

class hkaSplineCompressedAnimation {
private:
    static int readKnots(const hkUint8* __restrict& dataInOut, int* __restrict nOut, int* __restrict pOut, hkUint8 mask, float u, float* __restrict U);
    template <int N>
    void readPackedQuaternions(const hkUint8* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
    static void evaluateSimple1(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple2(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple3(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);

public:
    void readNURBSQuaternion(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const;
};

void hkaSplineCompressedAnimation::readNURBSQuaternion(const hkUint8* __restrict& dataInOut, hkUint8 quantizedTime, float frameDuration, float u, hkUint8 mask, hkQuaternionf& out) const {
    if (mask & 0xf0) {
        int n;
        int p;
        __declspec(align(16)) float U[6];
        hkQuaternionf P[4];
        int span = readKnots(dataInOut, &n, &p, quantizedTime, frameDuration, U);
        int deg = p;
        readPackedQuaternions<1>(dataInOut, n, deg, span, P);
        switch (deg) {
        case 1:
            evaluateSimple1(u, 1, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u, 2, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u, 3, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    } else if (mask & 0x0f) {
        hkaSignedQuaternion::unpackSignedQuaternion40(dataInOut, &out);
        dataInOut += 5;
    } else {
        out.setIdentity();
    }
}
}   // namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_1

// @f4 0x141ec6790  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:671
namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_2 {
class hkaSignedQuaternion {
public:
    static void unpackSignedQuaternion48(const hkUint8* in, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation {
private:
    static int readKnots(const hkUint8* __restrict& dataInOut, int* __restrict nOut, int* __restrict pOut, hkUint8 mask, float u, float* __restrict U);
    template <int N>
    void readPackedQuaternions(const hkUint8* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
    static void evaluateSimple1(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple2(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple3(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);

public:
    void sampleRotation(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const;
};

void hkaSplineCompressedAnimation::sampleRotation(const hkUint8* __restrict& dataInOut, hkUint8 quantizedTime, float frameDuration, float u, hkUint8 mask, hkQuaternionf& out) const {
    if (mask & 0xf0) {
        int n;
        int p;
        __declspec(align(16)) float U[6];
        hkQuaternionf P[4];
        int span = readKnots(dataInOut, &n, &p, quantizedTime, frameDuration, U);
        int deg = p;
        readPackedQuaternions<2>(dataInOut, n, deg, span, P);
        switch (deg) {
        case 1:
            evaluateSimple1(u, 1, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u, 2, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u, 3, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    } else if (mask & 0x0f) {
        dataInOut = reinterpret_cast<const hkUint8*>((reinterpret_cast<hkUlong>(dataInOut) + 1) & ~(hkUlong)1);
        hkaSignedQuaternion::unpackSignedQuaternion48(dataInOut, &out);
        dataInOut += 6;
    } else {
        out.setIdentity();
    }
}
}   // namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_2

// @f4 0x141ec6900  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:671
namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_3 {
class hkaSignedQuaternion {
public:
    static void unpackSignedQuaternion24(const hkUint8* in, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation {
private:
    static int readKnots(const hkUint8* __restrict& dataInOut, int* __restrict nOut, int* __restrict pOut, hkUint8 mask, float u, float* __restrict U);
    template <int N>
    void readPackedQuaternions(const hkUint8* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
    static void evaluateSimple1(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple2(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple3(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);

public:
    void readNURBSQuaternion(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const;
};

void hkaSplineCompressedAnimation::readNURBSQuaternion(const hkUint8* __restrict& dataInOut, hkUint8 quantizedTime, float frameDuration, float u, hkUint8 mask, hkQuaternionf& out) const {
    if (mask & 0xf0) {
        int n;
        int p;
        __declspec(align(16)) float U[6];
        hkQuaternionf P[4];
        int span = readKnots(dataInOut, &n, &p, quantizedTime, frameDuration, U);
        int deg = p;
        readPackedQuaternions<3>(dataInOut, n, deg, span, P);
        switch (deg) {
        case 1:
            evaluateSimple1(u, 1, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u, 2, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u, 3, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    } else if (mask & 0x0f) {
        hkaSignedQuaternion::unpackSignedQuaternion24(dataInOut, &out);
        dataInOut += 3;
    } else {
        out.setIdentity();
    }
}
}   // namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_3

// @f4 0x141ec6a70  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:671
namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_4 {
class hkaSignedQuaternion {
public:
    static void unpackSignedQuaternion16(const hkUint8* in, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation {
private:
    static int readKnots(const hkUint8* __restrict& dataInOut, int* __restrict nOut, int* __restrict pOut, hkUint8 mask, float u, float* __restrict U);
    template <int N>
    void readPackedQuaternions(const hkUint8* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
    static void evaluateSimple1(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple2(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void evaluateSimple3(float u, int p, const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);

public:
    void readNURBSQuaternion(const hkUint8* __restrict& dataInOut, hkUint8 mask, float u, float u2, hkUint8 flags, hkQuaternionf& out) const;
};

void hkaSplineCompressedAnimation::readNURBSQuaternion(const hkUint8* __restrict& dataInOut, hkUint8 quantizedTime, float frameDuration, float u, hkUint8 mask, hkQuaternionf& out) const {
    if (mask & 0xf0) {
        int n;
        int p;
        __declspec(align(16)) float U[6];
        hkQuaternionf P[4];
        int span = readKnots(dataInOut, &n, &p, quantizedTime, frameDuration, U);
        int deg = p;
        readPackedQuaternions<4>(dataInOut, n, deg, span, P);
        switch (deg) {
        case 1:
            evaluateSimple1(u, 1, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u, 2, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u, 3, U, reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    } else if (mask & 0x0f) {
        dataInOut = reinterpret_cast<const hkUint8*>((reinterpret_cast<hkUlong>(dataInOut) + 1) & ~(hkUlong)1);
        hkaSignedQuaternion::unpackSignedQuaternion16(dataInOut, &out);
        dataInOut += 2;
    } else {
        out.setIdentity();
    }
}
}   // namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_4

// @f4 0x141ec6be0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:671
namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_5 {
// src: PC_PDB_2019 0x141ec6be0

extern "C" const __m128 g_vectorfConstants_32_m128_f32_0;   // identity quaternion {0,0,0,1}

class hkaSignedQuaternion
{
public:
    static void __cdecl unpackSignedQuaternion128(const unsigned char* data, hkQuaternionf* out);
};

class hkaSplineCompressedAnimation
{
private:
    template <int N>
    void __cdecl readNURBSQuaternion(const unsigned char* __restrict& dataInOut,
        unsigned char quantizedTime, float frameDuration, float u,
        unsigned char mask, hkQuaternionf& out) const;

    static int __cdecl readKnots(const unsigned char* __restrict& dataInOut,
        int* __restrict n, int* __restrict numKnots, unsigned char quantizedTime,
        float frameDuration, float* __restrict U);

    template <int N>
    void __cdecl readPackedQuaternions(const unsigned char* __restrict& dataInOut,
        int n, int numKnots, int packed, hkQuaternionf* __restrict P) const;

    static void __cdecl evaluateSimple1(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void __cdecl evaluateSimple2(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
    static void __cdecl evaluateSimple3(float u, int numKnots,
        const float* __restrict U, const hkVector4f* __restrict P, hkVector4f& out);
};

template <>
void hkaSplineCompressedAnimation::readNURBSQuaternion<5>(const unsigned char* __restrict& dataInOut,
    unsigned char quantizedTime, float frameDuration, float u,
    unsigned char mask, hkQuaternionf& out) const
{
    if ((mask & 0xf0) != 0)
    {
        hkVector4f U[2];
        int n;
        int numKnots;
        hkQuaternionf P[3 + 1];

        int packed = readKnots(dataInOut, &n, &numKnots, quantizedTime, frameDuration, reinterpret_cast<float*>(U));
        int k = numKnots;
        readPackedQuaternions<5>(dataInOut, n, numKnots, packed, P);

        switch (k)
        {
        case 1:
            evaluateSimple1(u, k, reinterpret_cast<const float*>(U), reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 2:
            evaluateSimple2(u, k, reinterpret_cast<const float*>(U), reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        case 3:
            evaluateSimple3(u, k, reinterpret_cast<const float*>(U), reinterpret_cast<const hkVector4f*>(P), out.m_vec);
            break;
        }
    }
    else if ((mask & 0x0f) != 0)
    {
        dataInOut = reinterpret_cast<const unsigned char*>((reinterpret_cast<unsigned long long>(dataInOut) + 3) & ~3ULL);
        hkaSignedQuaternion::unpackSignedQuaternion128(dataInOut, &out);
        dataInOut += 16;
    }
    else
    {
        out.m_vec.m_quad = g_vectorfConstants_32_m128_f32_0;
    }
}
}   // namespace ns_hkaSplineCompressedAnimation_readNURBSQuaternion_5

// @f4 0x141ec6ec0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:850
struct SourceElement
{
    uint64_t unk00;
    uint64_t unk08;
};

struct BufferState
{
    uint8_t* data;
};

void hkaSignedQuaternion_unpackSignedQuaternion40(uint8_t* destination, SourceElement* source);

void hkaSplineCompressedAnimation_readPackedQuaternions_1(void* unused, BufferState* state, int32_t index, int32_t count, int32_t offset, SourceElement* source)
{
    if (count >= 0)
    {
        SourceElement* current = source;
        int64_t byteOffset = (offset - count) * 5;
        uint64_t remaining = (uint32_t)count + 1;
        do
        {
            hkaSignedQuaternion_unpackSignedQuaternion40(state->data + byteOffset, current);
            byteOffset += 5;
            ++current;
        } while (--remaining != 0);
    }
    ++index;
    state->data += index * 5;
}

// @f4 0x141ec6f50  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:850
namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_2 {

class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion48(const unsigned char* in, hkQuaternionf* out);
};


class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    template <int N>
    void readPackedQuaternions(const unsigned char*& dataInOut, int n, int p, int span, hkQuaternionf* P) const;
};

// src: PC_PDB_2019 0x141ec6f50
template <>
void hkaSplineCompressedAnimation::readPackedQuaternions<2>(const unsigned char*& dataInOut, int n, int p, int span, hkQuaternionf* P) const
{
    dataInOut = (const unsigned char*)(((uintptr_t)dataInOut + 1) & ~(uintptr_t)1);
    if (p >= 0)
    {
        for (int i = 0; i <= p; i++)
            hkaSignedQuaternion::unpackSignedQuaternion48(dataInOut + (span - p + i) * 6, &P[i]);
    }
    dataInOut += (n + 1) * 6;
}
}   // namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_2

// @f4 0x141ec6ff0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:850
namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_3 {

class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion24(const unsigned char* in, hkQuaternionf* out);
};


class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    template <int N>
    void readPackedQuaternions(const unsigned char*& dataInOut, int n, int p, int span, hkQuaternionf* P) const;
};

// src: PC_PDB_2019 0x141ec6ff0
template <>
void hkaSplineCompressedAnimation::readPackedQuaternions<3>(const unsigned char*& dataInOut, int n, int p, int span, hkQuaternionf* P) const
{
    if (p >= 0)
    {
        for (int i = 0; i <= p; i++)
            hkaSignedQuaternion::unpackSignedQuaternion24(dataInOut + (span - p + i) * 3, &P[i]);
    }
    dataInOut += (n + 1) * 3;
}
}   // namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_3

// @f4 0x141ec7080  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:850
namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_4 {
typedef unsigned char hkUint8;



// src: PC_PDB_2019 (hkaSignedQuaternion)
class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion16(const hkUint8* data, hkQuaternionf* out);
};

// src: PC_PDB_2019 (hkaSplineCompressedAnimation, reduced)
class hkaSplineCompressedAnimation
{
public:
    template <int N>
    void readPackedQuaternions(const hkUint8*& dataInOut, int n, int p, int span, hkQuaternionf* P) const;
};

// src: PC_PDB_2019 0x141ec7080
template <int N>
void hkaSplineCompressedAnimation::readPackedQuaternions(const hkUint8*& dataInOut, int n, int p, int span, hkQuaternionf* P) const
{
    const int size = 2;

    // 16-bit quaternions are 2-byte aligned
    dataInOut = (const hkUint8*)(((size_t)dataInOut + 1) & ~(size_t)1);

    for (int i = 0; i <= p; i++)
        hkaSignedQuaternion::unpackSignedQuaternion16(dataInOut + (span - p + i) * size, &P[i]);

    dataInOut += size * (n + 1);
}

template void hkaSplineCompressedAnimation::readPackedQuaternions<4>(const hkUint8*&, int, int, int, hkQuaternionf*) const;
}   // namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_4

// @f4 0x141ec7120  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:850
namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_5 {

class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion128(const unsigned char* data, hkQuaternionf* out);
};


class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int TYPE> void readPackedQuaternions(const unsigned char* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
};

template <>
void hkaSplineCompressedAnimation::readPackedQuaternions<5>(const unsigned char* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const
{
    const int size = 16;
    dataInOut = (const unsigned char*)(((unsigned __int64)dataInOut + 3) & ~(unsigned __int64)3);
    for (int i = 0; i <= p; i++)
        hkaSignedQuaternion::unpackSignedQuaternion128(dataInOut + (span - p + i) * size, &P[i]);
    dataInOut += size * (n + 1);
}
}   // namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_5

// @f4 0x141ec7260  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:584
namespace ns_hkaSplineCompressedAnimation_sampleFloat_1 {
typedef float hkReal;
typedef unsigned char hkUint8;

// src: Havok SDK (hkVector4f: one SSE quad)
class hkVector4f
{
public:
    void setZero() { m_quad = _mm_setzero_ps(); }
    hkReal getComponent0() const { return _mm_cvtss_f32(m_quad); }

    __m128 m_quad;
};

// src: PC_PDB_2019 (hkaSplineCompressedAnimation, reduced to what sampleFloat needs)
class hkaSplineCompressedAnimation
{
public:
    template <int N>
    void sampleFloat(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8*& dataInOut, hkReal& out) const;

private:
    template <int N>
    void readNURBSCurve(const hkUint8* __restrict& dataInOut, hkUint8 quantizedTime, hkReal frameDuration, hkReal u,
                        hkUint8 mask, const hkVector4f& I, hkVector4f& valOut) const;

    char m_animationData[0x50];
    hkReal m_frameDuration;   // 50
};

// src: PC_PDB_2019 0x141ec7260
template <int N>
void hkaSplineCompressedAnimation::sampleFloat(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8*& dataInOut, hkReal& out) const
{
    if (mask == 0)
    {
        out = 0.0f;
    }
    else
    {
        hkVector4f I;
        I.setZero();
        hkVector4f vout;
        vout.setZero();
        readNURBSCurve<N>(dataInOut, quantizedTime, m_frameDuration, time, mask, I, vout);
        out = vout.getComponent0();
    }

    // float tracks are 4-byte aligned
    dataInOut = (const hkUint8*)(((size_t)dataInOut + 3) & ~(size_t)3);
}

template void hkaSplineCompressedAnimation::sampleFloat<1>(hkReal, hkUint8, hkUint8, const hkUint8*&, hkReal&) const;
}   // namespace ns_hkaSplineCompressedAnimation_sampleFloat_1

// @f4 0x141ec7380  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:517
namespace ns_hkaSplineCompressedAnimation_sampleRotation_1 {
class hkQuaternionf;
class hkaAnnotationTrack;




class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec7380
template <>
void hkaSplineCompressedAnimation::sampleRotation<1>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<1>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace ns_hkaSplineCompressedAnimation_sampleRotation_1

// @f4 0x141ec73d0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:517
namespace ns_hkaSplineCompressedAnimation_sampleRotation_2 {
class hkQuaternionf;
class hkaAnnotationTrack;




class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec73d0
template <>
void hkaSplineCompressedAnimation::sampleRotation<2>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<2>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace ns_hkaSplineCompressedAnimation_sampleRotation_2

// @f4 0x141ec7420  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:517
namespace ns_hkaSplineCompressedAnimation_sampleRotation_3 {
class hkQuaternionf;
class hkaAnnotationTrack;




class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec7420
template <>
void hkaSplineCompressedAnimation::sampleRotation<3>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<3>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace ns_hkaSplineCompressedAnimation_sampleRotation_3

// @f4 0x141ec7470  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:517
namespace ns_hkaSplineCompressedAnimation_sampleRotation_4 {
class hkQuaternionf;
class hkaAnnotationTrack;




class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec7470
template <>
void hkaSplineCompressedAnimation::sampleRotation<4>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<4>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace ns_hkaSplineCompressedAnimation_sampleRotation_4

// @f4 0x141ec74c0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:517
namespace ns_hkaSplineCompressedAnimation_sampleRotation_5 {
class hkQuaternionf;
class hkaAnnotationTrack;




class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec74c0
template <>
void hkaSplineCompressedAnimation::sampleRotation<5>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<5>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace ns_hkaSplineCompressedAnimation_sampleRotation_5

// @f4 0x141ec7560  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:560
namespace ns_hkaSplineCompressedAnimation_sampleScale_1 {
// src: PC_PDB_2019 0x141ec7560
// Samples a compressed scale track using readNURBSCurve<1> or defaults to (1,1,1,1), then aligns dataInOut to 4 bytes.


extern const hkVector4f g_vectorfConstants_3_m128_f32_0;

class hkaSplineCompressedAnimation
{
public:
    uint8_t pad00[0x50];
    float m_frameDuration;

private:
    template <int N>
    void readNURBSCurve(
        const unsigned char* __restrict& dataInOut,
        unsigned char quantizedTime,
        float frameDuration,
        float time,
        unsigned char mask,
        const hkVector4f& defaultVal,
        hkVector4f& out) const;

    template <int N>
    void sampleScale(
        float time,
        unsigned char quantizedTime,
        unsigned char mask,
        const unsigned char* __restrict& dataInOut,
        hkVector4f& out) const;
};

template <>
void hkaSplineCompressedAnimation::sampleScale<1>(
    float time,
    unsigned char quantizedTime,
    unsigned char mask,
    const unsigned char* __restrict& dataInOut,
    hkVector4f& out) const
{
    if (mask == 0)
    {
        out.m_quad = g_vectorfConstants_3_m128_f32_0.m_quad;
    }
    else
    {
        readNURBSCurve<1>(dataInOut, quantizedTime, m_frameDuration, time, mask, g_vectorfConstants_3_m128_f32_0, out);
    }
    dataInOut = reinterpret_cast<const unsigned char*>((reinterpret_cast<uintptr_t>(dataInOut) + 3) & ~static_cast<uintptr_t>(3));
}
}   // namespace ns_hkaSplineCompressedAnimation_sampleScale_1

// @f4 0x141ec7620  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation.cpp:532
// src: PC_PDB_2019 0x141ec7620 (declaration types; members are read and written at byte offsets)

void hkaSplineCompressedAnimation_readNURBSCurve_1(uint8_t*, uint8_t*, uint8_t, float, float, uint8_t, uint8_t*, uint8_t*);

void hkaSplineCompressedAnimation_sampleTranslation_1(uint8_t* self, float time, uint8_t quantizedTime, uint8_t mask, uint8_t* dataInOut, uint8_t* out)
{
    __m128 l18;
    float t0;
    if ((mask == (uint8_t)0x0)) {
        *(__m128*)((uint8_t*)(uint8_t*)out) = _mm_setzero_ps();
    } else {
        t0 = ((fields::hkaSplineCompressedAnimation *)self)->m_frameDuration;
        l18 = _mm_setzero_ps();
        hkaSplineCompressedAnimation_readNURBSCurve_1(self, dataInOut, quantizedTime, t0, time, mask, (uint8_t*)(uint8_t*)&l18, out);
    }
    *(uint64_t*)((uint8_t*)(uint8_t*)dataInOut) = ((*(uint64_t*)((uint8_t*)(uint8_t*)dataInOut) + (uint64_t)3) & 0xfffffffffffffffcull);
}

// @f4 0x141ec78e0  Havok/animation/animation/animation/hkaAnimation.inl:23
class hkaAnnotationTrack;


// src: PC_PDB_2019 0x141ec78e0
void hkaAnimation::getFrameAndDelta(float time, unsigned int& frameOut, float& deltaOut) const
{
    const int lastFrame = getNumOriginalFrames() - 1;

    const hkSimdFloat32 sampleTime = hkSimdFloat32::fromFloat(time);
    const hkSimdFloat32 duration = hkSimdFloat32::fromFloat(m_duration);
    hkSimdFloat32 frame;
    frame.setFromInt32(lastFrame);
    frame.mul(sampleTime / duration);
    frame.zeroIfFalse(duration.greaterZero());

    hkSimdFloat32 wholeFrame = frame;
    wholeFrame.setFloor(wholeFrame);
    wholeFrame.storeSaturateInt32(reinterpret_cast<int*>(&frameOut));

    const unsigned int lastInterval = lastFrame - 1;
    if (frameOut > lastInterval) {
        frameOut = lastInterval;
        deltaOut = 1.0f;
    } else {
        hkSimdFloat32 delta;
        delta.setClampedZeroOne(frame - wholeFrame);
        deltaOut = delta.getReal();
    }
}
