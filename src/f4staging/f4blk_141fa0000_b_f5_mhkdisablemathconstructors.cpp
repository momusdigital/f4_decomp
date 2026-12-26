// src/f4staging/f4blk_141fa0000_b_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141faba60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141faba60 {
// src: rebuilt from the listing and PDB layouts (no SDK .cpp for this function); QuantizedAnimationHeader field offsets from Havok 2014 SDK hkaQuantizedAnimation.h:244-254
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkLocalFrame;
class hkaAnimatedReferenceFrame;
class hkaAnimation;
class hkaAnnotationTrack;
class hkaBone;
class hkaQuantizedAnimation;
class hkaSkeleton;
class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType {};   // enumerators are not in the PDB facts
    // virtual list not emitted: slot 4 (+0x20) holds _purecall, not a hkaAnimation member (folded code or pure virtual)
    hkEnum<hkaAnimation::AnimationType,int> m_type;   // 0x10
    float m_duration;   // 0x14
    int m_numberOfTransformTracks;   // 0x18
    int m_numberOfFloatTracks;   // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;   // 0x20
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;   // 0x28
};
class hkaQuantizedAnimation : public hkaAnimation
{
public:
    // virtual list not emitted: base hkaAnimation: slot 4 (+0x20) holds _purecall, not a hkaAnimation member (folded code or pure virtual)
    virtual void sampleTracks(float time, hkQsTransformf * transformTracksOut, float * floatTracksOut) const;   // the target
    void sampleFullPose(int numBones, int numFloats, hkQsTransformf * bonesOut, float * floatsOut, float * boneWeightsOut, float * floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const;   // callee 0x141fab920
    hkArray<unsigned char,hkContainerHeapAllocator> m_data;   // 0x38
    unsigned int m_endian;   // 0x48
    const hkaSkeleton* m_skeleton;   // 0x50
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
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    // havok/source/animation/animation/rig/hkaskeleton.h:41  (size 0x10)
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;   // 0x0
        short m_boneIndex;   // 0x8
    };
    // havok/source/animation/animation/rig/hkaskeleton.h:57  (size 0x10)
    struct Partition
    {
        hkStringPtr m_name;   // 0x0
        short m_startBoneIndex;   // 0x8
        short m_numBones;   // 0xa
    };
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkaSkeleton();   // slot 0 (+0x0)
    hkStringPtr m_name;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_parentIndices;   // 0x18
    hkArray<hkaBone,hkContainerHeapAllocator> m_bones;   // 0x28
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;   // 0x58
    hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;   // 0x68
    hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;   // 0x78
};
class hkaBone
{
public:
    hkStringPtr m_name;   // 0x0
    hkBool m_lockTranslation;   // 0x8
};

void hkaQuantizedAnimation::sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const
{
    const hkUint16* header = (const hkUint16*)m_data.begin();
    const int numBones = header[1];
    const int numFloats = header[2];
    const unsigned bonesAligned = (numBones + 3) & ~3;
    const unsigned floatsAligned = (numFloats + 3) & ~3;
    hkArray<hkQsTransformf>::Temp bonesOut((int)bonesAligned);
    hkArray<float>::Temp boneWeights((int)bonesAligned);
    hkArray<float>::Temp floatsOut((int)floatsAligned);
    hkArray<float>::Temp floatWeights((int)floatsAligned);
    sampleFullPose(numBones, numFloats, bonesOut.begin(), floatsOut.begin(), boneWeights.begin(), floatWeights.begin(), time, false, 1.0e-3f);
    for (unsigned i = 0; i < (unsigned)numBones; i++)
    {
        if (boneWeights[i] > 0.0f)
        {
            *transformTracksOut++ = bonesOut[i];
        }
    }
    for (unsigned i = 0; i < (unsigned)numFloats; i++)
    {
        if (floatWeights[i] > 0.0f)
        {
            *floatTracksOut++ = floatsOut[i];
        }
    }
}
}   // namespace f4m_141faba60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fabf00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141fabf00 {
// src: rebuilt from the listing and PDB layouts (no SDK .cpp for this function; params from PC_PDB_2019);
// QuantizedAnimationHeader field offsets from Havok 2014 SDK hkaQuantizedAnimation.h:244-254;
// shape follows our verified hkaQuantizedAnimation::sampleTracks (0x141faba60) from the same unit.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkaSkeleton;
class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType {};   // enumerators are not in the PDB facts
    hkEnum<hkaAnimation::AnimationType,int> m_type;   // 0x10
    float m_duration;   // 0x14
    int m_numberOfTransformTracks;   // 0x18
    int m_numberOfFloatTracks;   // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;   // 0x20
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;   // 0x28
};
class hkaQuantizedAnimation : public hkaAnimation
{
public:
    virtual void samplePartialTracks(float time, unsigned int maxNumTransformTracks, hkQsTransformf* transformTracksOut, unsigned int maxNumFloatTracks, float* floatTracksOut) const;   // the target
    void sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const;   // callee 0x141fab920
    hkArray<unsigned char,hkContainerHeapAllocator> m_data;   // 0x38
    unsigned int m_endian;   // 0x48
    const hkaSkeleton* m_skeleton;   // 0x50
};

void hkaQuantizedAnimation::samplePartialTracks(float time, unsigned int maxNumTransformTracks, hkQsTransformf* transformTracksOut, unsigned int maxNumFloatTracks, float* floatTracksOut) const
{
    const hkUint16* header = (const hkUint16*)m_data.begin();
    const unsigned numBones = header[1];
    const unsigned numFloats = header[2];
    const unsigned bonesAligned = (numBones + 3) & ~3;
    const unsigned floatsAligned = (numFloats + 3) & ~3;
    hkArray<hkQsTransformf>::Temp bonesOut((int)bonesAligned);
    hkArray<float>::Temp boneWeights((int)bonesAligned);
    hkArray<float>::Temp floatsOut((int)floatsAligned);
    hkArray<float>::Temp floatWeights((int)floatsAligned);
    sampleFullPose((int)numBones, (int)numFloats, bonesOut.begin(), floatsOut.begin(), boneWeights.begin(), floatWeights.begin(), time, false, 1.0e-3f);
    for (unsigned i = 0, numOut = 0; i < numBones && numOut < maxNumTransformTracks; i++)
    {
        if (boneWeights[i] > 0.0f)
        {
            *transformTracksOut++ = bonesOut[i];
            numOut++;
        }
    }
    for (unsigned i = 0, numOut = 0; i < numFloats && numOut < maxNumFloatTracks; i++)
    {
        if (floatWeights[i] > 0.0f)
        {
            *floatTracksOut++ = floatsOut[i];
            numOut++;
        }
    }
}
}   // namespace f4m_141fabf00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
