// src/f4staging/f4blk_141fa0000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fa0f70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141fa0f70 {
// src: layouts from PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout, virtual names from the PDB type stream; function body rebuilt from the listing and PDB layouts (not ported from SDK source)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkaAnimatedReferenceFrame;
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
class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    enum hkaReferenceFrameTypeEnum {};   // enumerators are not in the PDB facts
    // virtual list not emitted: slot 4 (+0x20) holds _purecall, not a hkaAnimatedReferenceFrame member (folded code or pure virtual)
    hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum,signed char> m_frameType;   // 0x10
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
hkaInterleavedUncompressedAnimation::hkaInterleavedUncompressedAnimation(const hkaAnimation& anim) throw()
    : hkaAnimation(anim)
{
    m_type = (hkaAnimation::AnimationType)1;
    const int numFrames = anim.getNumOriginalFrames();
    m_transforms.setSize(numFrames * m_numberOfTransformTracks);
    m_floats.setSize(numFrames * m_numberOfFloatTracks);

    hkSimdFloat32 duration; duration.setFromFloat(m_duration);

    hkSimdFloat32 inv; inv.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(hkSimdFloat32::fromInt32(numFrames - 1));
    for (int i = 0; i < numFrames; i++)
    {
        hkSimdFloat32 fi; fi.setFromInt32(i);
        hkSimdFloat32 t = fi * duration * inv;
        hkReal* floatsOut = m_numberOfFloatTracks ? &m_floats[i * m_numberOfFloatTracks] : 0;
        anim.sampleTracks(t.getReal(), &m_transforms[i * m_numberOfTransformTracks], floatsOut);
    }
    for (int i = 0; i < m_transforms.getSize(); i++)
    {
        m_transforms[i].m_rotation.normalize();
    }
}


}   // namespace f4m_141fa0f70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
