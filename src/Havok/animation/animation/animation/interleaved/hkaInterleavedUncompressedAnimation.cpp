// Functions of Havok/animation/animation/animation/interleaved/hkaInterleavedUncompressedAnimation in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "fields/hkaInterleavedUncompressedAnimation.h"
#include "types/hkaAnimatedReferenceFrame.h"
#include "types/hkaAnimation.h"

// @f4 0x141fa0f70  Havok/animation/animation/animation/interleaved/hkaInterleavedUncompressedAnimation.cpp:16
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaInterleavedUncompressedAnimation_ctor_hkaAnimation {
// src: layouts from PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout, virtual names from the PDB type stream; function body rebuilt from the listing and PDB layouts (not ported from SDK source)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkaAnimation;
class hkaAnnotationTrack;
class hkaInterleavedUncompressedAnimation;
class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType {};   // enumerators are not in the PDB facts
    // virtual slots 4-9 from PC_PDB_2019 (tools\pdb_types.py --show hkaAnimation)
    virtual void sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const = 0;
    virtual void samplePartialTracks(float time, unsigned int maxNumTransformTracks, hkQsTransformf* transformTracksOut, unsigned int maxNumFloatTracks, float* floatTracksOut) const;
    virtual void sampleIndividualTransformTracks(float time, const short* tracks, unsigned int numTracks, hkQsTransformf* transformOut) const = 0;
    virtual void sampleIndividualFloatTracks(float time, const short* tracks, unsigned int numTracks, float* out) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
protected:
    hkaAnimation(hkaAnimation const & that) throw();   // callee 0x141a61680
public:
    hkEnum<hkaAnimation::AnimationType,int> m_type;   // 0x10
    float m_duration;   // 0x14
    int m_numberOfTransformTracks;   // 0x18
    int m_numberOfFloatTracks;   // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;   // 0x20
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;   // 0x28
};
class hkaInterleavedUncompressedAnimation : public hkaAnimation
{
public:
    // virtual list not emitted: base hkaAnimation: slot 4 (+0x20) holds _purecall, not a hkaAnimation member (folded code or pure virtual)
    hkaInterleavedUncompressedAnimation(hkaAnimation const & that) throw();   // the target
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_transforms;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_floats;   // 0x48
};
class hkaAnnotationTrack
{
public:
    struct Annotation;
    // havok/source/animation/animation/animation/hkaannotationtrack.h:32  (size 0x10)
    struct Annotation
    {
        float m_time;   // 0x0
        hkStringPtr m_text;   // 0x8
    };
    hkStringPtr m_trackName;   // 0x0
    hkArray<hkaAnnotationTrack::Annotation,hkContainerHeapAllocator> m_annotations;   // 0x8
};

// src: rebuilt from the listing and PDB layouts
hkaInterleavedUncompressedAnimation::hkaInterleavedUncompressedAnimation(const hkaAnimation& that) throw()
    : hkaAnimation(that)
{
    m_type = (hkaAnimation::AnimationType)1;
    const int numFrames = that.getNumOriginalFrames();
    m_transforms.setSize(numFrames * m_numberOfTransformTracks);
    m_floats.setSize(numFrames * m_numberOfFloatTracks);

    hkSimdFloat32 duration; duration.setFromFloat(m_duration);

    hkSimdFloat32 inv; inv.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(hkSimdFloat32::fromInt32(numFrames - 1));
    for (int i = 0; i < numFrames; i++)
    {
        hkSimdFloat32 fi; fi.setFromInt32(i);
        hkSimdFloat32 t = fi * duration * inv;
        hkReal* floatsOut = m_numberOfFloatTracks ? &m_floats[i * m_numberOfFloatTracks] : 0;
        that.sampleTracks(t.getReal(), &m_transforms[i * m_numberOfTransformTracks], floatsOut);
    }
    for (int i = 0; i < m_transforms.getSize(); i++)
    {
        m_transforms[i].m_rotation.normalize();
    }
}


}   // namespace ns_hkaInterleavedUncompressedAnimation_ctor_hkaAnimation
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fa1390  Havok/animation/animation/animation/interleaved/hkaInterleavedUncompressedAnimation.cpp:71
struct Self {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Run(float time, uint32_t first, void* argument, uint32_t second, void* other);
};

// Calls the object's sixth virtual function with the time, its two values (+0x18, +0x1C) and the two arguments.
void hkaInterleavedUncompressedAnimation_sampleTracks(Self* object, float time, void* argument, void* other)
{
    const uint32_t* values = reinterpret_cast<const uint32_t*>(reinterpret_cast<char*>(object) + 0x18);
    object->Run(time, values[0], argument, values[1], other);
}

// @f4 0x141fa13c0  Havok/animation/animation/animation/interleaved/hkaInterleavedUncompressedAnimation.cpp:76
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaInterleavedUncompressedAnimation_samplePartialTracks {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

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

extern const __m128 two23_hkaInterleavedUncompressedAnimation;
inline __m128 sampleFloor(const __m128 &input) {
    const __m128 &wholeLimit = two23_hkaInterleavedUncompressedAnimation;
    __m128 magnitude = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(input), 1), 1));
    __m128 nearest = _mm_sub_ps(_mm_add_ps(_mm_add_ps(_mm_sub_ps(input, wholeLimit), wholeLimit), wholeLimit), wholeLimit);
    __m128 correction = _mm_cvtepi32_ps(_mm_castps_si128(_mm_cmplt_ps(input, nearest)));
    __m128 integral = _mm_cmpgt_ps(magnitude, wholeLimit);
    return _mm_or_ps(_mm_and_ps(integral, input), _mm_andnot_ps(integral, _mm_add_ps(nearest, correction)));
}
class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject {
public:
    virtual void sampleTracks(float, hkQsTransformf*, float*) const = 0;
    virtual void samplePartialTracks(float, unsigned, hkQsTransformf*, unsigned, float*) const;
    virtual void sampleIndividualTransformTracks(float, const short*, unsigned, hkQsTransformf*) const = 0;
    virtual void sampleIndividualFloatTracks(float, const short*, unsigned, float*) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    struct DataChunk { const unsigned char *m_data; unsigned m_size; };
    virtual int getNumDataChunks(unsigned frame, float delta) const;
    virtual void getDataChunks(unsigned frame, float delta, DataChunk *chunks, int count) const;
    void getFrameAndDelta(float time, unsigned& frame, float& delta) const;
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks, m_numberOfFloatTracks;
    const class hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack> m_annotationTracks;
};
__forceinline void hkaAnimation::getFrameAndDelta(float time, unsigned& frame, float& delta) const
{
    unsigned maxFrameIndex = getNumOriginalFrames() - 1;
    hkSimdFloat32 sampleTime, duration, frameFloat;
    sampleTime.setFromFloat(time);
    duration = hkSimdFloat32::fromFloat(m_duration);
    frameFloat.setFromInt32(static_cast<int>(maxFrameIndex));
    hkSimdFloat32 fraction; fraction.setDiv(sampleTime, duration);
    frameFloat.mul(fraction);
    frameFloat.zeroIfFalse(duration.greaterZero());
    hkSimdFloat32 floorFrame;
    floorFrame.m_real = sampleFloor(frameFloat.m_real);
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


class hkaInterleavedUncompressedAnimation : public hkaAnimation {
public:
    virtual void samplePartialTracks(float, unsigned, hkQsTransformf *, unsigned, float *) const;
    static void samplePartialWithDataChunks(unsigned, float, unsigned, hkQsTransformf *, unsigned, float *, const DataChunk *, int);
    hkArray<hkQsTransformf> m_transforms;
    hkArray<float> m_floats;
};

// src: PC_PDB_2019 0x141fa13c0
void hkaInterleavedUncompressedAnimation::samplePartialTracks(float time, unsigned maxNumTransformTracks,
        hkQsTransformf *transformTracksOut, unsigned maxNumFloatTracks, float *floatTracksOut) const {
    hkMonitorStream &stream = hkMonitorStream::getInstance();
    stream.timer("TtsamplePose");
    if (time >= m_duration) {
        for (unsigned i = 0; i < maxNumTransformTracks; ++i)
            transformTracksOut[i] = m_transforms[m_transforms.getSize() - m_numberOfTransformTracks + i];
        for (unsigned i = 0; i < maxNumFloatTracks; ++i)
            floatTracksOut[i] = m_floats[m_floats.getSize() - m_numberOfFloatTracks + i];
    } else {
        unsigned frame;
        float delta;
        getFrameAndDelta(time, frame, delta);
        DataChunk data[3];
        getDataChunks(frame, delta, data, 3);
        samplePartialWithDataChunks(frame, delta, maxNumTransformTracks, transformTracksOut, maxNumFloatTracks, floatTracksOut, data, 3);
    }
    stream.timer(str_Et);
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_samplePartialTracks
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141fa16f0  Havok/animation/animation/animation/interleaved/hkaInterleavedUncompressedAnimation.cpp:120
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaInterleavedUncompressedAnimation_sampleIndividualTransformTracks {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

extern const __m128 two23_hkaInterleavedUncompressedAnimation;
class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject {
public:
    virtual void sampleTracks(float, hkQsTransformf*, float*) const = 0;
    virtual void samplePartialTracks(float, unsigned, hkQsTransformf*, unsigned, float*) const;
    virtual void sampleIndividualTransformTracks(float, const short*, unsigned, hkQsTransformf*) const = 0;
    virtual void sampleIndividualFloatTracks(float, const short*, unsigned, float*) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    void getFrameAndDelta(float time, unsigned& frame, float& delta) const;
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks, m_numberOfFloatTracks;
    const class hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack> m_annotationTracks;
};
__forceinline void hkaAnimation::getFrameAndDelta(float time, unsigned& frame, float& delta) const
{
    hkSimdFloat32 sampleTime, duration, frameFloat;
    unsigned maxFrameIndex = getNumOriginalFrames() - 1;
    sampleTime.setFromFloat(time);
    duration.load<1>(&m_duration);
    frameFloat.setFromInt32(static_cast<int>(maxFrameIndex));
    frameFloat.mul(sampleTime / duration);
    frameFloat.zeroIfFalse(duration.greaterZero());
    hkSimdFloat32 floorFrame;
    const __m128 input = frameFloat.m_real;
    const __m128 wholeLimit = two23_hkaInterleavedUncompressedAnimation;
    __m128 magnitude = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(input), 1), 1));
    __m128 nearest = _mm_sub_ps(_mm_add_ps(_mm_add_ps(_mm_sub_ps(input, wholeLimit), wholeLimit), wholeLimit), wholeLimit);
    __m128 correction = _mm_cvtepi32_ps(_mm_castps_si128(_mm_cmplt_ps(input, nearest)));
    __m128 integral = _mm_cmpgt_ps(magnitude, wholeLimit);
    floorFrame.m_real = _mm_or_ps(_mm_and_ps(integral, input), _mm_andnot_ps(integral, _mm_add_ps(nearest, correction)));
    int wholeFrame;
    floorFrame.storeSaturateInt32(&wholeFrame);
    frame = static_cast<uint32_t>(wholeFrame);
    if (frame > maxFrameIndex - 1) {
        frame = maxFrameIndex - 1;
        delta = 1.0f;
    } else {
        hkSimdFloat32 value = frameFloat - floorFrame;
        value.setClampedZeroOne(value);
        delta = value.getReal();
    }
}

class hkaInterleavedUncompressedAnimation : public hkaAnimation {
public:
    virtual void sampleIndividualTransformTracks(float, const short*, unsigned, hkQsTransformf*) const;
    hkArray<hkQsTransformf> m_transforms;
};

// src: PC_PDB_2019 0x141fa16f0
void hkaInterleavedUncompressedAnimation::sampleIndividualTransformTracks(
    float time, const short* tracks, unsigned numTracks, hkQsTransformf* transformTracksOut) const
{
    unsigned frame;
    float delta;
    getFrameAndDelta(time, frame, delta);
    hkSimdFloat32 fraction; (&fraction.m_real)[0] = _mm_set1_ps(delta);
    for (uint32_t i = 0; i < numTracks; ++i) {
        short track = tracks[i];
        if (track >= 0 && track < m_numberOfTransformTracks) {
            const int stride = m_numberOfTransformTracks;
            const hkQsTransformf* baseA = m_transforms.begin() + frame * stride;
            const hkQsTransformf a = baseA[track];
            const hkQsTransformf* baseB = baseA + stride;
            const hkQsTransformf b = baseB[track];
            transformTracksOut[i].setInterpolate4(a, b, fraction);
        }
    }
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_sampleIndividualTransformTracks
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141fa1930  Havok/animation/animation/animation/interleaved/hkaInterleavedUncompressedAnimation.cpp:152
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaInterleavedUncompressedAnimation_sampleIndividualFloatTracks {
// src: PC_PDB_2019 0x141fa1930
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType {};
    virtual void sampleTracks(hkReal time, hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const = 0;
    virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut, hkReal* floatTracksOut2) const = 0;
    virtual void sampleIndividualTransformTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks, hkQsTransformf* transformOut) const = 0;
    virtual void sampleIndividualFloatTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks, hkReal* out) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    inline void getFrameAndDelta(hkReal time, hkUint32& frameOut, hkReal& deltaOut) const;
    hkEnum<hkaAnimation::AnimationType,int> m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;
};
class hkaInterleavedUncompressedAnimation : public hkaAnimation
{
public:
    virtual void sampleTracks(hkReal time, hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const;
    virtual void samplePartialTracks(hkReal time, hkUint32 maxNumTransformTracks, hkQsTransformf* transformTracksOut, hkUint32 maxNumFloatTracks, hkReal* floatTracksOut, hkReal* floatTracksOut2) const;
    virtual void sampleIndividualTransformTracks(hkReal time, const hkInt16* tracks, hkUint32 numTracks, hkQsTransformf* transformOut) const;
    virtual void sampleIndividualFloatTracks(float time, short const* tracks, unsigned int numTracks, float* floatTracksOut) const;
    virtual int getSizeInBytes() const;
    virtual int getNumOriginalFrames() const;
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_transforms;
    hkArray<float,hkContainerHeapAllocator> m_floats;
};

// src: Havok 2014 hkaAnimation.inl:22
inline void hkaAnimation::getFrameAndDelta(hkReal time, hkUint32& frameOut, hkReal& deltaOut) const
{
    const hkUint32 maxFrameIndex = getNumOriginalFrames() - 1;
    const hkSimdReal t = hkSimdReal::fromFloat(time);
    hkSimdReal frameFloat;
    hkSimdReal d; d.load<1>(&m_duration);
    hkSimdReal q = t / d;
    frameFloat.setFromInt32((hkInt32)maxFrameIndex);
    frameFloat.mul(q);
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

void hkaInterleavedUncompressedAnimation::sampleIndividualFloatTracks(float time, const short* tracks, unsigned int numTracks, float* floatTracksOut) const
{
    const hkaInterleavedUncompressedAnimation* self = this;
    hkUint32 frameIndex;
    hkReal deltaR = time;
    {
        const hkUint32 maxFrameIndex = self->getNumOriginalFrames() - 1;
        const hkSimdReal t = hkSimdReal::fromFloat(deltaR);
        hkSimdReal d; d.load<1>(&self->m_duration);
        hkSimdReal q = t / d;
        hkSimdReal frameFloat;
        frameFloat.setFromInt32((hkInt32)maxFrameIndex);
        frameFloat.mul(q);
        frameFloat.zeroIfFalse(d.greaterZero());
        hkSimdReal floorFrame;
        floorFrame.setFloor(frameFloat);
        floorFrame.storeSaturateInt32((hkInt32*)&frameIndex);
        if (frameIndex > maxFrameIndex - 1)
        {
            frameIndex = maxFrameIndex - 1;
            time = hkReal(1);
        }
        else
        {
            hkSimdReal clampedDelta;
            clampedDelta.setClampedZeroOne(frameFloat - floorFrame);
            time = clampedDelta.getReal();
        }
    }
    const hkSimdReal delta = hkSimdReal::fromFloat(time);
    for (hkUint32 i = 0; i < numTracks; i++)
    {
        hkInt16 track = tracks[i];
        if (track >= 0 && track < self->m_numberOfFloatTracks)
        {
            const float* f = self->m_floats.begin() + frameIndex * self->m_numberOfFloatTracks;
            hkSimdReal a; a.load<1>(&f[track]);
            hkSimdReal b; b.load<1>(&f[track + self->m_numberOfFloatTracks]);
            hkSimdReal r = b - a; r.mul(delta); r.add(a);
            r.store<1>(&floatTracksOut[i]);
        }
    }
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_sampleIndividualFloatTracks
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fa1ad0  Havok/animation/animation/animation/interleaved/hkaInterleavedUncompressedAnimation.cpp:285
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

class hkaAnnotationTrack;
class hkaInterleavedUncompressedAnimation : public hkaAnimation {
public:
    hkArray<hkQsTransformf> m_transforms;
    void transformTrack(int track, const hkQsTransformf& transform);
};

// src: PC_PDB_2019 0x141fa1ad0
void hkaInterleavedUncompressedAnimation::transformTrack(int track, const hkQsTransformf& transform)
{
    const int numFrames = m_transforms.getSize() / m_numberOfTransformTracks;
    for (int frame = 0; frame < numFrames; ++frame) {
        const int stride = m_numberOfTransformTracks;
        hkQsTransformf* samples = m_transforms.begin();
        const int writeIndex = frame * stride + track;
        const hkLong readIndex = static_cast<hkLong>(frame) * stride + track;
        const hkQsTransformf original = samples[readIndex];
        samples[writeIndex].setMul(transform, original);
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141fa1c70  Havok/animation/animation/animation/interleaved/hkaInterleavedUncompressedAnimation.cpp:51
int64_t hkaInterleavedUncompressedAnimation_getSizeInBytes(int64_t self)
{
  return ((uint64_t)*(uint32_t *)&((fields::hkaInterleavedUncompressedAnimation *)self)->m_floats_m_size + (uint64_t)*(uint32_t *)&((fields::hkaInterleavedUncompressedAnimation *)self)->m_transforms_m_size * 0xc) * 4 +
         0x58;
}

// @f4 0x141fa1c90  Havok/animation/animation/animation/interleaved/hkaInterleavedUncompressedAnimation.cpp:56
// src: PC_PDB_2019 0x141fa1c90
int hkaInterleavedUncompressedAnimation_getNumOriginalFrames(void* self) {
    int divisor = ((fields::hkaInterleavedUncompressedAnimation *)self)->m_numberOfTransformTracks;
    if (divisor) return ((fields::hkaInterleavedUncompressedAnimation *)self)->m_transforms_m_size / divisor;
    return ((fields::hkaInterleavedUncompressedAnimation *)self)->m_floats_m_size / ((fields::hkaInterleavedUncompressedAnimation *)self)->m_numberOfFloatTracks;
}

// @f4 0x141fa1cb0  Havok/animation/animation/animation/interleaved/hkaInterleavedUncompressedAnimation.cpp:184
int hkaInterleavedUncompressedAnimation_getNumDataChunks(int64_t self)
{
  int index;

  index = 1;
  if (0 < ((fields::hkaInterleavedUncompressedAnimation *)self)->m_numberOfTransformTracks) {
    index = 2;
  }
  if (0 < ((fields::hkaInterleavedUncompressedAnimation *)self)->m_numberOfFloatTracks) {
    index = index + 1;
  }
  return index;
}

// @f4 0x141fa1ce0  Havok/animation/animation/animation/interleaved/hkaInterleavedUncompressedAnimation.cpp:201
namespace ns_hkaInterleavedUncompressedAnimation_getDataChunks {
// src: PC_PDB_2019 0x141fa1ce0
// src: Havok Content Tools 2012.1.0 (type and field names)


template <typename T>
struct HkArray
{
    T* m_data;
    int m_size;
    int m_capacity;
};

class hkaAnimation
{
public:
    struct DataChunk
    {
        const unsigned char* m_data;
        unsigned int m_size;
    };

    virtual void hkAnimationVirtual() = 0;

    unsigned char m_reserved1[0x18 - 8];
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    unsigned char m_reserved2[0x38 - 0x20];
};

class hkaInterleavedUncompressedAnimation : public hkaAnimation
{
public:
    HkArray<hkQsTransformf> m_transforms;
    HkArray<float> m_floats;

    virtual void getDataChunks(unsigned int frame, float delta, hkaAnimation::DataChunk* dataChunks, int numDataChunks) const;
};

void hkaInterleavedUncompressedAnimation::getDataChunks(unsigned int frame, float delta, hkaAnimation::DataChunk* dataChunks, int numDataChunks) const
{
    dataChunks[0].m_data = reinterpret_cast<const unsigned char*>(this);
    dataChunks[0].m_size = sizeof(hkaInterleavedUncompressedAnimation);

    int chunk = 1;
    if (m_numberOfTransformTracks > 0)
    {
        const int transformCount = m_numberOfTransformTracks * 2;
        dataChunks[chunk].m_data = reinterpret_cast<const unsigned char*>(m_transforms.m_data + frame * m_numberOfTransformTracks);
        dataChunks[chunk].m_size = transformCount * sizeof(hkQsTransformf);
        ++chunk;
    }
    if (m_numberOfFloatTracks > 0)
    {
        const int floatCount = m_numberOfFloatTracks * 2;
        dataChunks[chunk].m_data = reinterpret_cast<const unsigned char*>(m_floats.m_data + frame * m_numberOfFloatTracks);
        dataChunks[chunk].m_size = floatCount * sizeof(float);
        ++chunk;
    }
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_getDataChunks

// @f4 0x141fa1d60  Havok/animation/animation/animation/interleaved/hkaInterleavedUncompressedAnimation.cpp:225
int hkaInterleavedUncompressedAnimation_getMaxSizeOfCombinedDataChunks(int64_t self)
{
  return (((fields::hkaInterleavedUncompressedAnimation *)self)->m_numberOfFloatTracks * 8 + 0x1fU & 0xfffffff0) + (((fields::hkaInterleavedUncompressedAnimation *)self)->m_numberOfTransformTracks + 1) * 0x60
  ;
}
