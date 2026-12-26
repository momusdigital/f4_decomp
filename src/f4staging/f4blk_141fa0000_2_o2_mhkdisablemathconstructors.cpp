// src/f4staging/f4blk_141fa0000_2_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fa2ad0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141fa2ad0 {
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
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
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
}   // namespace f4m_141fa2ad0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
