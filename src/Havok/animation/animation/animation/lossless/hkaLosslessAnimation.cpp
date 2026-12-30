// Functions of Havok/animation/animation/animation/lossless/hkaLosslessAnimation in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include "fields/hkaLosslessCompressedAnimation.h"
#include "types/hkaAnimation.h"
#include "types/hkaLosslessCompressedAnimation.h"

// @f4 0x141fa2aa0  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:172
namespace ns_hkaLosslessCompressedAnimation_sampleTracks {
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
    int pad4;
    int pad8;
    int pad10;
    int pad14;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
};

class hkaLosslessCompressedAnimation : public hkaAnimation
{
public:
    using hkaAnimation::sampleTracks;
    virtual void sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const;
};

// src: PC_PDB_2019 0x141fa2aa0
void hkaLosslessCompressedAnimation::sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const
{
    sampleTracks(time, m_numberOfTransformTracks, transformTracksOut, m_numberOfFloatTracks, floatTracksOut);
}
}   // namespace ns_hkaLosslessCompressedAnimation_sampleTracks

// @f4 0x141fa2ad0  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:180
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaLosslessCompressedAnimation_samplePartialTracks {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141fa2ad0); hkl_getFrameAndDelta ported from Havok 2014.1 hkaAnimation.inl:22-49 (hkaAnimation::getFrameAndDelta, HK_FORCE_INLINE at :22, written as a free helper because the PDB layout class has no such member); hkQsTransformf::setInterpolate4 from the prelude (SDK hkQsTransformf.inl:126)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkaLosslessCompressedAnimation::samplePartialTracks (0x141fa2ad0, 1042 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?samplePartialTracks@hkaLosslessCompressedAnimation@@UEBAXMIPEAVhkQsTransformf@@IPEAM@Z
// signature:  public: virtual void __cdecl hkaLosslessCompressedAnimation::samplePartialTracks(float,unsigned int,class hkQsTransformf *,unsigned int,float *)const
// params:     float time, unsigned int maxNumTransformTracks, hkQsTransformf * transformTracksOut, unsigned int maxNumFloatTracks, float * floatTracksOut
// locals:     delta, nextTransform, prevTransform  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x141fa34e0 hkaLosslessCompressedAnimation::getFrameTransform
// vcalls:     through vtable slots +0x48 (slot 9)
//   vtable:   hkaAnimatedReferenceFrame: slot 4 (+0x20) holds _purecall, not a hkaAnimatedReferenceFrame member (folded code or pure virtual)
//   vtable:   hkaAnimation: slot 4 (+0x20) holds _purecall, not a hkaAnimation member (folded code or pure virtual)
//   vtable:   hkaLosslessCompressedAnimation: base hkaAnimation: slot 4 (+0x20) holds _purecall, not a hkaAnimation member (folded code or pure virtual)
// lines:      21 statement groups from the dev PDB line table (1.10.155 rva 0x1fa2ac0, relocations only)
//   +0x00..+0x1f hkalosslessanimation.cpp:180  11 ins
//   +0x20..+0x10f hkalosslessanimation.cpp:185  64 ins  calls qword ptr [rax + 0x48]
//   +0x110..+0x111 hkalosslessanimation.cpp:192  1 ins
//   +0x112..+0x11a hkalosslessanimation.cpp:185  1 ins
//   +0x11b..+0x12c hkalosslessanimation.cpp:187  2 ins
//   +0x12d..+0x133 hkalosslessanimation.cpp:192  2 ins
//   +0x134..+0x138 hkalosslessanimation.cpp:187  1 ins
//   +0x139..+0x141 hkalosslessanimation.cpp:192  2 ins
//   +0x142..+0x14f hkalosslessanimation.cpp:187  2 ins
//   +0x150..+0x161 hkalosslessanimation.cpp:194  5 ins  calls ?getFrameTransform@hkaLosslessCompressedAnimation@@AEBAXHHAE
//   +0x162..+0x17b hkalosslessanimation.cpp:195  7 ins  calls ?getFrameTransform@hkaLosslessCompressedAnimation@@AEBAXHHAE
//   +0x17c..+0x233 hkalosslessanimation.cpp:197  45 ins
//   +0x234..+0x23c hkalosslessanimation.cpp:192  2 ins
//   +0x23d..+0x29f hkalosslessanimation.cpp:201  20 ins
//   +0x2a0..+0x2a9 hkalosslessanimation.cpp:203  2 ins
//   +0x2aa..+0x2ad hkalosslessanimation.cpp:204  1 ins
//   +0x2ae..+0x3a9 hkalosslessanimation.cpp:207  59 ins
//   +0x3aa..+0x3b5 hkalosslessanimation.cpp:201  3 ins
//   +0x3b6..+0x3bf hkalosslessanimation.cpp:203  2 ins
//   +0x3c0..+0x3f3 hkalosslessanimation.cpp:207  14 ins
//   +0x3f4..+0x411 hkalosslessanimation.cpp:209  9 ins
//   statement order: 180 185 192 185 187 192 187 192 187 194 195 197 192 201 203 204 207 201 203 207 209
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkaLosslessAnimation.obj  (module hkaLosslessAnimation.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Animation/Animation/Animation/Lossless/hkaLosslessAnimation.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuAnimation/Animation/hkaAnimation.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS HK_ANIMATION_BUILD _UNICODE UNICODE
// class hdr:  Havok/animation/animation/animation/lossless/hkalosslessanimation.h:16
// types:      5 defined here, 0 forward-declared, 2 enums
// enums:      hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum, hkaAnimation::AnimationType (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkaAnimatedReferenceFrame;
class hkaAnimation;
class hkaAnnotationTrack;
class hkaLosslessCompressedAnimation;
// havok/source/animation/animation/animation/hkaanimation.h:22  (size 0x38)
class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType {};   // enumerators are not in the PDB facts
    virtual void sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const = 0;
    virtual void samplePartialTracks(float time, unsigned int maxNumTransformTracks, hkQsTransformf* transformTracksOut, unsigned int maxNumFloatTracks, float* floatTracksOut) const;
    virtual void sampleIndividualTransformTracks(float time, const short* tracks, unsigned int numTracks, hkQsTransformf* transformOut) const = 0;
    virtual void sampleIndividualFloatTracks(float time, const short* tracks, unsigned int numTracks, float* out) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    hkEnum<hkaAnimation::AnimationType,int> m_type;   // 0x10
    float m_duration;   // 0x14
    int m_numberOfTransformTracks;   // 0x18
    int m_numberOfFloatTracks;   // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;   // 0x20
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;   // 0x28
};
// Havok/animation/animation/animation/lossless/hkalosslessanimation.h:16  (size 0xe0)
class hkaLosslessCompressedAnimation : public hkaAnimation
{
public:
    // virtual list not emitted: base hkaAnimation: slot 4 (+0x20) holds _purecall, not a hkaAnimation member (folded code or pure virtual)
    virtual void samplePartialTracks(float time, unsigned int maxNumTransformTracks, hkQsTransformf * transformTracksOut, unsigned int maxNumFloatTracks, float * floatTracksOut) const;   // the target
private:
    void getFrameTransform(int frame, int track, hkQsTransformf & outTransform) const;   // callee 0x141fa34e0
public:
    hkArray<float,hkContainerHeapAllocator> m_dynamicTranslations;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_staticTranslations;   // 0x48
    hkArray<unsigned __int64,hkContainerHeapAllocator> m_translationTypeAndOffsets;   // 0x58
    hkArray<hkQuaternionf,hkContainerHeapAllocator> m_dynamicRotations;   // 0x68
    hkArray<hkQuaternionf,hkContainerHeapAllocator> m_staticRotations;   // 0x78
    hkArray<unsigned short,hkContainerHeapAllocator> m_rotationTypeAndOffsets;   // 0x88
    hkArray<float,hkContainerHeapAllocator> m_dynamicScales;   // 0x98
    hkArray<float,hkContainerHeapAllocator> m_staticScales;   // 0xa8
    hkArray<unsigned __int64,hkContainerHeapAllocator> m_scaleTypeAndOffsets;   // 0xb8
    hkArray<float,hkContainerHeapAllocator> m_floats;   // 0xc8
    int m_numFrames;   // 0xd8
};
// havok/source/animation/animation/motion/hkaanimatedreferenceframe.h:16  (size 0x18)
class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    enum hkaReferenceFrameTypeEnum {};   // enumerators are not in the PDB facts
    // virtual list not emitted: slot 4 (+0x20) holds _purecall, not a hkaAnimatedReferenceFrame member (folded code or pure virtual)
    hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum,signed char> m_frameType;   // 0x10
};
// havok/source/animation/animation/animation/hkaannotationtrack.h:20  (size 0x18)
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

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkaLosslessCompressedAnimation hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 224 ? 1 : -1];
typedef char hkl_off0_m_dynamicTranslations[offsetof(hkl_t0, m_dynamicTranslations) == 56 ? 1 : -1];
typedef char hkl_off0_m_staticTranslations[offsetof(hkl_t0, m_staticTranslations) == 72 ? 1 : -1];
typedef char hkl_off0_m_translationTypeAndOffsets[offsetof(hkl_t0, m_translationTypeAndOffsets) == 88 ? 1 : -1];
typedef char hkl_off0_m_dynamicRotations[offsetof(hkl_t0, m_dynamicRotations) == 104 ? 1 : -1];
typedef char hkl_off0_m_staticRotations[offsetof(hkl_t0, m_staticRotations) == 120 ? 1 : -1];
typedef char hkl_off0_m_rotationTypeAndOffsets[offsetof(hkl_t0, m_rotationTypeAndOffsets) == 136 ? 1 : -1];
typedef char hkl_off0_m_dynamicScales[offsetof(hkl_t0, m_dynamicScales) == 152 ? 1 : -1];
typedef char hkl_off0_m_staticScales[offsetof(hkl_t0, m_staticScales) == 168 ? 1 : -1];
typedef char hkl_off0_m_scaleTypeAndOffsets[offsetof(hkl_t0, m_scaleTypeAndOffsets) == 184 ? 1 : -1];
typedef char hkl_off0_m_floats[offsetof(hkl_t0, m_floats) == 200 ? 1 : -1];
typedef char hkl_off0_m_numFrames[offsetof(hkl_t0, m_numFrames) == 216 ? 1 : -1];
typedef hkaAnimation hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 56 ? 1 : -1];
typedef char hkl_off1_m_type[offsetof(hkl_t1, m_type) == 16 ? 1 : -1];
typedef char hkl_off1_m_duration[offsetof(hkl_t1, m_duration) == 20 ? 1 : -1];
typedef char hkl_off1_m_numberOfTransformTracks[offsetof(hkl_t1, m_numberOfTransformTracks) == 24 ? 1 : -1];
typedef char hkl_off1_m_numberOfFloatTracks[offsetof(hkl_t1, m_numberOfFloatTracks) == 28 ? 1 : -1];
typedef char hkl_off1_m_extractedMotion[offsetof(hkl_t1, m_extractedMotion) == 32 ? 1 : -1];
typedef char hkl_off1_m_annotationTracks[offsetof(hkl_t1, m_annotationTracks) == 40 ? 1 : -1];
typedef hkaAnimatedReferenceFrame hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 24 ? 1 : -1];
typedef char hkl_off2_m_frameType[offsetof(hkl_t2, m_frameType) == 16 ? 1 : -1];
typedef hkaAnnotationTrack hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 24 ? 1 : -1];
typedef char hkl_off3_m_trackName[offsetof(hkl_t3, m_trackName) == 0 ? 1 : -1];
typedef char hkl_off3_m_annotations[offsetof(hkl_t3, m_annotations) == 8 ? 1 : -1];
typedef hkaAnnotationTrack::Annotation hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 16 ? 1 : -1];
typedef char hkl_off4_m_time[offsetof(hkl_t4, m_time) == 0 ? 1 : -1];
typedef char hkl_off4_m_text[offsetof(hkl_t4, m_text) == 8 ? 1 : -1];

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

void hkaLosslessCompressedAnimation::samplePartialTracks(float time, unsigned int maxNumTransformTracks, hkQsTransformf* transformTracksOut, unsigned int maxNumFloatTracks, float* floatTracksOut) const
{
    hkUint32 frame;
    float delta;
    hkl_getFrameAndDelta(this, time, frame, delta);

    const float oneMinusDelta = 1.0f - delta;
    const hkSimdReal simdDelta = hkSimdReal::fromFloat(delta);
    hkQsTransformf prevTransform;
    hkQsTransformf nextTransform;
    for (hkUint32 i = 0; i < maxNumTransformTracks; i++)
    {
        getFrameTransform(frame, i, prevTransform);
        getFrameTransform(frame + 1, i, nextTransform);
        transformTracksOut[i].setInterpolate4(prevTransform, nextTransform, simdDelta);
    }

    for (hkUint32 i = 0; i < maxNumFloatTracks; i++)
    {
        const hkReal* f = m_floats.begin() + m_numberOfFloatTracks * frame;
        floatTracksOut[i] = delta * f[m_numberOfFloatTracks + i] + oneMinusDelta * f[i];
    }
}
}   // namespace ns_hkaLosslessCompressedAnimation_samplePartialTracks
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fa2ef0  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:213
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

extern const __m128 two23_hkaLosslessAnimation;
class hkaAnnotationTrack;
__forceinline void hkaAnimation::getFrameAndDelta(float time, unsigned& frame, float& delta) const
{
    unsigned maxFrameIndex = getNumOriginalFrames() - 1;
    hkSimdFloat32 sampleTime, duration, frameFloat;
    sampleTime.setFromFloat(time);
    duration.load<1>(&m_duration);
    frameFloat.setFromInt32(static_cast<int>(maxFrameIndex));
    frameFloat.mul(sampleTime / duration);
    frameFloat.zeroIfFalse(duration.greaterZero());
    hkSimdFloat32 floorFrame;
    const __m128 &input = frameFloat.m_real;
    const __m128 &wholeLimit = two23_hkaLosslessAnimation;
    __m128 magnitude = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(input), 1), 1));
    __m128 nearest = _mm_sub_ps(_mm_add_ps(_mm_add_ps(_mm_sub_ps(input, wholeLimit), wholeLimit), wholeLimit), wholeLimit);
    __m128 correction = _mm_cvtepi32_ps(_mm_castps_si128(_mm_cmplt_ps(input, nearest)));
    __m128 integral = _mm_cmpgt_ps(magnitude, wholeLimit);
    floorFrame.m_real = _mm_or_ps(_mm_and_ps(input, integral), _mm_andnot_ps(integral, _mm_add_ps(nearest, correction)));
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


// src: PC_PDB_2019 0x141fa2ef0
void hkaLosslessCompressedAnimation::sampleIndividualTransformTracks(
    float time, const short* tracks, unsigned numTracks, hkQsTransformf* transformTracksOut) const
{
    unsigned frame;
    float delta;
    getFrameAndDelta(time, frame, delta);
    hkSimdFloat32 fraction; fraction.setFromFloat(delta);
    for (unsigned i = 0; i < numTracks; ++i) {
        short track = tracks[i];
        if (track >= 0 && track < m_numberOfTransformTracks) {
            hkQsTransformf prevTransform, nextTransform;
            getFrameTransform(frame, i, prevTransform);
            getFrameTransform(frame + 1, i, nextTransform);
            transformTracksOut[i].setInterpolate4(prevTransform, nextTransform, fraction);
        }
    }
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141fa3170  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:241
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaLosslessCompressedAnimation_sampleIndividualFloatTracks {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

extern const __m128 two23_hkaLosslessAnimation;

class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject {
public:
  virtual void sampleTracks(float, hkQsTransformf *, float *) const = 0;
  virtual void samplePartialTracks(float, unsigned, hkQsTransformf *, unsigned, float *) const;
  virtual void sampleIndividualTransformTracks(float, const short *, unsigned,
                                               hkQsTransformf *) const = 0;
  virtual void sampleIndividualFloatTracks(float, const short *, unsigned, float *) const = 0;
  virtual int getSizeInBytes() const = 0;
  virtual int getNumOriginalFrames() const = 0;
  void getFrameAndDelta(float time, unsigned &frame, float &delta) const;
  int m_type;
  float m_duration;
  int m_numberOfTransformTracks, m_numberOfFloatTracks;
  const class hkaAnimatedReferenceFrame *m_extractedMotion;
  hkArray<hkaAnnotationTrack> m_annotationTracks;
};
__forceinline void hkaAnimation::getFrameAndDelta(float time, unsigned &frame, float &delta) const {
  unsigned maxFrameIndex = getNumOriginalFrames() - 1;
  hkSimdFloat32 sampleTime, duration, frameFloat;
  sampleTime.setFromFloat(time);
  duration.load<1>(&m_duration);
  frameFloat.setFromInt32(static_cast<int>(maxFrameIndex));
  frameFloat.mul(sampleTime / duration);
  frameFloat.zeroIfFalse(duration.greaterZero());
  hkSimdFloat32 floorFrame;
  const __m128 &input = frameFloat.m_real;
  const __m128 &wholeLimit = two23_hkaLosslessAnimation;
  __m128 magnitude =
      _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(input), 1), 1));
  __m128 nearest = _mm_sub_ps(
      _mm_add_ps(_mm_add_ps(_mm_sub_ps(input, wholeLimit), wholeLimit), wholeLimit), wholeLimit);
  __m128 correction = _mm_cvtepi32_ps(_mm_castps_si128(_mm_cmplt_ps(input, nearest)));
  __m128 integral = _mm_cmpgt_ps(magnitude, wholeLimit);
  floorFrame.m_real = _mm_or_ps(_mm_and_ps(input, integral),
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

class hkaLosslessCompressedAnimation : public hkaAnimation {
public:
  virtual void sampleIndividualFloatTracks(float, const short *, unsigned, float *) const;
  hkArray<float> m_dynamicTranslations, m_staticTranslations;
  hkArray<hkUint64> m_translationTypeAndOffsets;
  hkArray<hkQuaternionf> m_dynamicRotations, m_staticRotations;
  hkArray<hkUint16> m_rotationTypeAndOffsets;
  hkArray<float> m_dynamicScales, m_staticScales;
  hkArray<hkUint64> m_scaleTypeAndOffsets;
  hkArray<float> m_floats;
  int m_numFrames;
};
// src: PC_PDB_2019 0x141fa3170
void hkaLosslessCompressedAnimation::sampleIndividualFloatTracks(float time, const short *tracks,
                                                                 unsigned numTracks,
                                                                 float *floatTracksOut) const {
  unsigned frame;
  float delta;
  getFrameAndDelta(time, frame, delta);
  const float weight = 1.0f - delta;
  for (unsigned i = 0; i < numTracks; ++i) {
    short track = tracks[i];
    if (track >= 0 && track < m_numberOfFloatTracks) {
      const float *samples = m_floats.begin() + frame * m_numberOfFloatTracks;
      const float *next = samples + m_numberOfFloatTracks;
      floatTracksOut[i] = weight * samples[track] + delta * next[track];
    }
  }
}
}   // namespace ns_hkaLosslessCompressedAnimation_sampleIndividualFloatTracks
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141fa3480  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:269
// src: PC_PDB_2019 0x141fa3480 (declaration types; members are read and written at byte offsets)

int32_t hkaLosslessCompressedAnimation_getSizeInBytes(uint8_t* self)
{
    return (int32_t)(((uint64_t)*(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_rotationTypeAndOffsets_m_size + (((uint64_t)((((*(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_floats_m_size + *(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_staticScales_m_size) + *(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_dynamicScales_m_size) + *(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_staticTranslations_m_size) + *(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_dynamicTranslations_m_size) + (((uint64_t)(*(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_scaleTypeAndOffsets_m_size + *(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_translationTypeAndOffsets_m_size) + (((uint64_t)(*(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_staticRotations_m_size + *(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_dynamicRotations_m_size) + (uint64_t)0xe) * (uint64_t)2)) * (uint64_t)2)) * (uint64_t)2)) + ((uint64_t)*(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_rotationTypeAndOffsets_m_size + (((uint64_t)((((*(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_floats_m_size + *(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_staticScales_m_size) + *(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_dynamicScales_m_size) + *(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_staticTranslations_m_size) + *(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_dynamicTranslations_m_size) + (((uint64_t)(*(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_scaleTypeAndOffsets_m_size + *(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_translationTypeAndOffsets_m_size) + (((uint64_t)(*(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_staticRotations_m_size + *(uint32_t *)&((fields::hkaLosslessCompressedAnimation *)self)->m_dynamicRotations_m_size) + (uint64_t)0xe) * (uint64_t)2)) * (uint64_t)2)) * (uint64_t)2)));
}

// @f4 0x141fa34d0  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:279
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    int value;
};
int hkaLosslessCompressedAnimation_getNumOriginalFrames(const Record* record)
{
    return record->value;
}

// @f4 0x141fa34e0  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:284
namespace ns_hkaLosslessCompressedAnimation_getFrameTransform {
extern const __m128 g_vectorfConstants_32_m128_f32_0;
extern const __m128 g_vectorfConstants_3_m128_f32_0;

extern "C" {
int hkaLosslessCompressedAnimation_getType_unsigned_short(const void* self, const unsigned short* offsets, int track, unsigned char component);
int hkaLosslessCompressedAnimation_getType_unsigned_int64(const void* self, const unsigned __int64* offsets, int track, unsigned char component);
}

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
};



class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;

    __forceinline void setIdentity()
    {
        m_translation.setZero();
        m_rotation.setIdentity();
        m_scale.m_quad = g_vectorfConstants_3_m128_f32_0;
    }
};


class hkaLosslessCompressedAnimation : public hkaAnimation
{
private:
    hkArray<float> m_dynamicTranslations;
    hkArray<float> m_staticTranslations;
    hkArray<unsigned __int64> m_translationTypeAndOffsets;
    hkArray<hkQuaternionf> m_dynamicRotations;
    hkArray<hkQuaternionf> m_staticRotations;
    hkArray<unsigned short> m_rotationTypeAndOffsets;
    hkArray<float> m_dynamicScales;
    hkArray<float> m_staticScales;
    hkArray<unsigned __int64> m_scaleTypeAndOffsets;
    hkArray<float> m_floats;
    int m_numFrames;

    template <typename T>
    unsigned short getOffset(const T* offsets, int track, unsigned char component) const;

    void getFrameTransform(int frame, int track, hkQsTransformf& outTransform) const;
};

// src: PC_PDB_2019 0x141fa34e0
void hkaLosslessCompressedAnimation::getFrameTransform(int frame, int track, hkQsTransformf& outTransform) const
{
    int numDynamicTranslations = m_dynamicTranslations.m_size / m_numFrames;
    int numDynamicRotations = m_dynamicRotations.m_size / m_numFrames;
    int numDynamicScales = m_dynamicScales.m_size / m_numFrames;

    outTransform.setIdentity();

    for (unsigned char i = 0; i < 3; ++i)
    {
        const unsigned __int64* offsets = m_translationTypeAndOffsets.m_data;
        int type = hkaLosslessCompressedAnimation_getType_unsigned_int64(this, offsets, track, i);
        if (type == 1)
        {
            int offset = getOffset(offsets, track, i);
            outTransform.m_translation(i) = m_staticTranslations.m_data[offset];
        }
        else if (type == 2)
        {
            size_t offset = getOffset(offsets, track, i);
            offset += (size_t)frame * numDynamicTranslations;
            outTransform.m_translation(i) = m_dynamicTranslations.m_data[offset];
        }
    }

    const unsigned short* rotOffsets = m_rotationTypeAndOffsets.m_data;
    int rotType = hkaLosslessCompressedAnimation_getType_unsigned_short(this, rotOffsets, track, 0);
    if (rotType == 1)
    {
        int offset = getOffset(rotOffsets, track, 0);
        outTransform.m_rotation = m_staticRotations.m_data[offset];
    }
    else if (rotType == 2)
    {
        size_t offset = getOffset(rotOffsets, track, 0);
        offset += (size_t)frame * numDynamicRotations;
        outTransform.m_rotation = m_dynamicRotations.m_data[offset];
    }

    for (unsigned char i = 0; i < 3; ++i)
    {
        const unsigned __int64* offsets = m_scaleTypeAndOffsets.m_data;
        int type = hkaLosslessCompressedAnimation_getType_unsigned_int64(this, offsets, track, i);
        if (type == 1)
        {
            int offset = getOffset(offsets, track, i);
            outTransform.m_scale(i) = m_staticScales.m_data[offset];
        }
        else if (type == 2)
        {
            size_t offset = getOffset(offsets, track, i);
            offset += (size_t)frame * numDynamicScales;
            outTransform.m_scale(i) = m_dynamicScales.m_data[offset];
        }
    }
}
}   // namespace ns_hkaLosslessCompressedAnimation_getFrameTransform

// @f4 0x141fa36f0  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:335
namespace ns_hkaLosslessCompressedAnimation_compare_hkVector4f {

namespace hkMath
{
    // Inline helper: |x - y| > tolerance, evaluated on SIMD scalars (force-inlined like the HK_FORCE_INLINE math it stands for).
    __forceinline bool notEqual(float x, float y, float tolerance)
    {
        __m128 d = _mm_sub_ss(_mm_load_ss(&x), _mm_load_ss(&y));
        d = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(d), 1), 1));
        return _mm_ucomigt_ss(d, _mm_load_ss(&tolerance)) ? true : false;
    }
}

class hkaAnimation
{
public:
    virtual ~hkaAnimation();
};

class hkaLosslessCompressedAnimation : public hkaAnimation
{
public:
    enum LosslessTrackType
    {
        LOSSLESS_STATIC = 0,
        LOSSLESS_REFERENCE = 1,
        LOSSLESS_DYNAMIC = 2
    };

private:
    LosslessTrackType compare(const hkVector4f& firstFrame, const hkVector4f& currentFrame, const hkVector4f& referenceFrame, int comp, float tolerance);
};

// Classifies one component: equal to the reference within tolerance (static), equal to the first frame (reference)
// or varying (dynamic).
// src: PC_PDB_2019 0x141fa36f0
hkaLosslessCompressedAnimation::LosslessTrackType hkaLosslessCompressedAnimation::compare(const hkVector4f& firstFrame, const hkVector4f& currentFrame, const hkVector4f& referenceFrame, int comp, float tolerance)
{
    if (!hkMath::notEqual(currentFrame(comp), referenceFrame(comp), tolerance))
        return LOSSLESS_STATIC;
    if (!hkMath::notEqual(currentFrame(comp), firstFrame(comp), tolerance))
        return LOSSLESS_REFERENCE;
    return LOSSLESS_DYNAMIC;
}
}   // namespace ns_hkaLosslessCompressedAnimation_compare_hkVector4f

// @f4 0x141fa3790  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:349
namespace ns_hkaLosslessCompressedAnimation_compare_hkQuaternionf {
// src: PDB 1.10.155 (names and layouts of this function and its classes)


class hkaLosslessCompressedAnimation
{
public:
    enum LosslessTrackType
    {
    };

    LosslessTrackType compare(const hkQuaternionf& firstFrame, const hkQuaternionf& currentFrame, const hkQuaternionf& referenceFrame, float tolerance);
};

hkaLosslessCompressedAnimation::LosslessTrackType hkaLosslessCompressedAnimation_compare(hkaLosslessCompressedAnimation* this_ptr, const hkQuaternionf& firstFrame, const hkQuaternionf& currentFrame, const hkQuaternionf& referenceFrame, float tolerance)
{
    __m128 tolerance_vec = _mm_set1_ps(tolerance);
    __m128 current = _mm_load_ps((const float*)&currentFrame);
    __m128 diff = _mm_sub_ps(current, _mm_load_ps((const float*)&referenceFrame));
    diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
    if (_mm_movemask_ps(_mm_cmple_ps(diff, tolerance_vec)) == 0xf)
        return (hkaLosslessCompressedAnimation::LosslessTrackType)0;

    __m128 first_diff = _mm_sub_ps(current, _mm_load_ps((const float*)&firstFrame));
    first_diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(first_diff), 1), 1));
    int mask = _mm_movemask_ps(_mm_cmple_ps(first_diff, tolerance_vec));
    return (hkaLosslessCompressedAnimation::LosslessTrackType)(1 + (mask != 0xf));
}
}   // namespace ns_hkaLosslessCompressedAnimation_compare_hkQuaternionf

// @f4 0x141fa37e0  Havok/common/base/container/array/hkArrayUtil.inl:24
namespace ns_hkArrayUtil_constructWithCopy_hkQuaternionf {
// src: PC_PDB_2019 0x141fa37e0
// hkArrayUtil::constructWithCopy<hkQuaternionf>
// Copies one element value into each of the n slots.

namespace hkTrait
{

template <int N>
struct TraitBool
{
};

}   // namespace hkTrait


struct hkArrayUtil
{
	template <class T>
	static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>);
};

template <class T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>)
{
	for (int i = 0; i < n; ++i)
	{
		t[i] = tcopy;
	}
}

template void hkArrayUtil::constructWithCopy<hkQuaternionf>(hkQuaternionf* t, int n, hkQuaternionf const& tcopy, hkTrait::TraitBool<1>);
}   // namespace ns_hkArrayUtil_constructWithCopy_hkQuaternionf

// @f4 0x141fa3810  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:394
namespace ns_hkaLosslessCompressedAnimation_getOffset_unsigned_short {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkaLosslessCompressedAnimation
{
public:
    unsigned short getOffset(const unsigned short* typeAndOffset, int track, unsigned char component) const;
};

unsigned short hkaLosslessCompressedAnimation::getOffset(const unsigned short* typeAndOffset, int track, unsigned char component) const
{
    uint64_t value = typeAndOffset[track];
    return static_cast<unsigned short>((value >> (component <<= 4)) >> 2);
}
}   // namespace ns_hkaLosslessCompressedAnimation_getOffset_unsigned_short

// @f4 0x141fa3830  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:394
namespace ns_hkaLosslessCompressedAnimation_getOffset_unsigned_int64 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkaLosslessCompressedAnimation
{
public:
    uint16_t getOffset(const uint64_t* typeAndOffset, int track, uint8_t component) const;
};

uint16_t hkaLosslessCompressedAnimation::getOffset(const uint64_t* typeAndOffset, int track, uint8_t component) const
{
    uint64_t value = typeAndOffset[track];
    uint8_t shift = component * 16;
    return static_cast<uint16_t>((value >> shift >> 2) & 0x3fff);
}
}   // namespace ns_hkaLosslessCompressedAnimation_getOffset_unsigned_int64

// @f4 0x141fa3850  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:388
namespace ns_hkaLosslessCompressedAnimation_getType_unsigned_short {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkaLosslessCompressedAnimation
{
public:
    enum LosslessTrackType
    {
    };

    LosslessTrackType hkaLosslessCompressedAnimation_getType_unsigned_short(const uint16_t* typeAndOffset, int track, uint8_t component) const;
};

hkaLosslessCompressedAnimation::LosslessTrackType hkaLosslessCompressedAnimation::hkaLosslessCompressedAnimation_getType_unsigned_short(const uint16_t* typeAndOffset, int track, uint8_t component) const
{
    uint64_t value = typeAndOffset[track];
    uint8_t shift = component * 16;
    return static_cast<LosslessTrackType>((value >> shift) & 3);
}
}   // namespace ns_hkaLosslessCompressedAnimation_getType_unsigned_short

// @f4 0x141fa3870  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:388
namespace ns_hkaLosslessCompressedAnimation_getType_unsigned_int64 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkaLosslessCompressedAnimation
{
public:
    enum LosslessTrackType
    {
    };

    LosslessTrackType hkaLosslessCompressedAnimation_getType_unsigned_int64(const uint64_t* typeAndOffset, int track, unsigned char component) const;
};

hkaLosslessCompressedAnimation::LosslessTrackType hkaLosslessCompressedAnimation::hkaLosslessCompressedAnimation_getType_unsigned_int64(const uint64_t* typeAndOffset, int track, unsigned char component) const
{
    return (LosslessTrackType)((typeAndOffset[track] >> (uint8_t)(component << 4)) & 3);
}
}   // namespace ns_hkaLosslessCompressedAnimation_getType_unsigned_int64

// @f4 0x141fa3890  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:378
namespace ns_hkaLosslessCompressedAnimation_setOffset_unsigned_short {
class hkaLosslessCompressedAnimation
{
    template<class Offset>
    void setOffset(Offset* offsets, int trackIndex, unsigned char component, unsigned short offset);
};

// src: PC_PDB_2019 0x141fa3890
template<>
void hkaLosslessCompressedAnimation::setOffset<unsigned short>(unsigned short* offsets, int trackIndex,
                                                              unsigned char component, unsigned short offset)
{
    const unsigned int bitsPerComponent = 16;
    const unsigned int typeBits = 2;
    unsigned short& packed = offsets[trackIndex];
    const hkUlong shift = static_cast<hkUlong>(component) * bitsPerComponent;
    const unsigned short offsetMask = static_cast<unsigned short>(0xFFFCull << shift);
    const unsigned short shiftedOffset = static_cast<unsigned short>(static_cast<unsigned int>(offset) << (shift + typeBits));
    packed = static_cast<unsigned short>(shiftedOffset | (packed & ~offsetMask));
}
}   // namespace ns_hkaLosslessCompressedAnimation_setOffset_unsigned_short

// @f4 0x141fa38d0  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:378
namespace ns_hkaLosslessCompressedAnimation_setOffset_unsigned_int64 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkaLosslessCompressedAnimation
{
public:
    void setOffset(uint64_t* typeAndOffset, int track, uint8_t component, uint16_t offset);
};

void hkaLosslessCompressedAnimation::setOffset(uint64_t* typeAndOffset, int track, uint8_t component, uint16_t offset)
{
    uint64_t* entry = typeAndOffset + track;
    uint64_t value = (uint64_t)offset << ((uint64_t)component * 16 + 2);
    uint64_t mask = ~(0xfffcULL << ((uint64_t)component * 16));
    *entry = value | (*entry & mask);
}
}   // namespace ns_hkaLosslessCompressedAnimation_setOffset_unsigned_int64

// @f4 0x141fa3910  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:368
namespace ns_hkaLosslessCompressedAnimation_setType_unsigned_short {
class hkaLosslessCompressedAnimation {
public:
    enum LosslessTrackType : int;

private:
    template <class T>
    void setType(T* typeAndOffset, int track, unsigned char component, LosslessTrackType type);
};

// src: PC_PDB_2019 0x141fa3910
template <>
void hkaLosslessCompressedAnimation::setType<unsigned short>(unsigned short* typeAndOffset, int track, unsigned char component, hkaLosslessCompressedAnimation::LosslessTrackType type)
{
    unsigned short* slot = &typeAndOffset[track];
    uint64_t shift = static_cast<uint64_t>(component) << 4;
    unsigned short bits = static_cast<unsigned short>(static_cast<unsigned short>(type) << shift);
    unsigned short mask = static_cast<unsigned short>(~(3ull << shift));
    *slot = static_cast<unsigned short>((*slot & mask) | bits);
}
}   // namespace ns_hkaLosslessCompressedAnimation_setType_unsigned_short

// @f4 0x141fa3940  Havok/animation/animation/animation/lossless/hkaLosslessAnimation.cpp:368
namespace ns_hkaLosslessCompressedAnimation_setType_unsigned_int64 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkaLosslessCompressedAnimation
{
public:
    enum LosslessTrackType
    {
    };

    void setType(uint64_t* values, int index, uint8_t shift, LosslessTrackType type);
};

void hkaLosslessCompressedAnimation::setType(uint64_t* typeAndOffset, int track, uint8_t component, LosslessTrackType type)
{
    uint64_t scaledShift = (uint64_t)component * 16;
    uint64_t bits = (uint64_t)type << scaledShift;
    uint64_t mask = ~(3ULL << scaledShift);
    uint64_t* target = &typeAndOffset[track];
    *target = (*target & mask) | bits;
}
}   // namespace ns_hkaLosslessCompressedAnimation_setType_unsigned_int64

// @f4 0x141fa3970  Havok/common/base/container/array/hkarray.inl:20
struct Table
{
    void* data;
};

void* hkArrayBase_hkQuaternionf_operator_index(Table* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}

// @f4 0x141fa3980  Havok/common/base/container/array/hkarray.inl:274
struct Object;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_hkQuaternionf_pushBack(Object* apArg1, void* apArg2, __m128 aArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0x10);
    }
    void* value2 = (uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 16);
    _mm_store_ps((float*)value2, aArg3);
    apArg1->m8 = apArg1->m8 + 1;
}

// @f4 0x141fa39e0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkQuaternionf_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};




template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141fa39e0
template <>
void hkArray<hkQuaternionf, hkContainerHeapAllocator>::pushBack(const hkQuaternionf& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkQuaternionf));
    _mm_store_ps(reinterpret_cast<float*>(m_data + m_size), e.m_vec.m_quad);
    ++m_size;
}
}   // namespace ns_hkArray_hkQuaternionf_hkContainerHeapAllocator_pushBack
