// hkaAnimation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkQsTransformf;
class hkaSkeleton;

class hkaAnimation : public hkReferencedObject
{
public:
    // src: PC_PDB_2019
    enum AnimationType
    {
        HK_UNKNOWN_ANIMATION,
        HK_INTERLEAVED_ANIMATION,
        HK_MIRRORED_ANIMATION,
        HK_SPLINE_COMPRESSED_ANIMATION,
        HK_QUANTIZED_COMPRESSED_ANIMATION,
        HK_PREDICTIVE_COMPRESSED_ANIMATION,
        HK_REFERENCE_POSE_ANIMATION,
    };

    virtual ~hkaAnimation();
    virtual void sampleTracks(float, hkQsTransformf *, float *) const;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf *, unsigned int, float *) const;
    virtual void sampleIndividualTransformTracks(float, const short *, unsigned int, hkQsTransformf *) const;
    virtual void sampleIndividualFloatTracks(float, const short *, unsigned int, float *) const;
    virtual int getSizeInBytes() const;
    virtual int getNumOriginalFrames() const;
    virtual int getNumDataChunks(unsigned int, float) const;
    virtual void getDataChunks(unsigned int, float, void *, int) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    virtual int getMaxDecompressionTempBytes() const;
    virtual void getExtractedMotionReferenceFrame(float, hkQsTransformf &) const;
    virtual void getExtractedMotionDeltaReferenceFrame(float, float, int, hkQsTransformf &, float, float) const;
    virtual unsigned int getNumAnnotations(float, float) const;
    virtual unsigned int getAnnotations(float, float, void *, unsigned int) const;
    virtual bool requiresSkeleton() const;
    virtual const hkaSkeleton *getSkeleton() const;
    virtual void setSkeleton(const hkaSkeleton *);
    int getType() const;
    void getFrameAndDelta(float, unsigned int &, float &) const;

    __declspec(align(4)) uint8_t m_type[0x4];   // hkEnum<enum hkaAnimation::AnimationType,int>, 0x10
    float m_duration;   // 0x14
    int m_numberOfTransformTracks;   // 0x18
    int m_numberOfFloatTracks;   // 0x1c
    __declspec(align(8)) uint8_t m_extractedMotion[0x8];   // hkRefPtr<hkaAnimatedReferenceFrame const >, 0x20
    __declspec(align(8)) uint8_t m_annotationTracks[0x10];   // hkArray<hkaAnnotationTrack,hkContainerHeapAllocator>, 0x28
};   // 0x38
