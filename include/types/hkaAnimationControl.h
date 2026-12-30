// hkaAnimationControl: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkQsTransformf;
class hkaAnimationBinding;
class hkaSkeletonMapper;

class hkaAnimationControlListener;
class hkaAnimationControl : public hkReferencedObject
{
public:
    virtual ~hkaAnimationControl();
    virtual void update(float);
    virtual void getFutureTime(float, float &, int &) const;
    virtual void sampleTracks(hkQsTransformf *, float *) const;
    virtual void samplePartialTracks(unsigned int, hkQsTransformf *, unsigned int, float *) const;
    virtual void getExtractedMotionDeltaReferenceFrame(float, hkQsTransformf &) const;
    virtual int getNumberOfTransformTracks() const;
    virtual int getNumberOfFloatTracks() const;
    virtual int getNumTransformTrackToBoneIndices() const;
    virtual const short *getTransformTrackToBoneIndices() const;
    virtual int getNumFloatTrackToFloatSlotIndices() const;
    virtual const short *getFloatTrackToFloatSlotIndices() const;
    virtual int getNumPartitionIndices() const;
    virtual const short *getPartitionIndices() const;
    virtual const hkaSkeletonMapper *getSkeletonMapper() const;
    float getLocalTime() const;
    void setLocalTime(float);
    const hkaAnimationBinding *getAnimationBinding() const;
    void setAnimationBinding(const hkaAnimationBinding *);
    bool hasExtractedMotion() const;
    void getExtractedMotionDeltaReferenceFrameInternal(float, hkQsTransformf &, float, float) const;
    void initWeights();

    float m_localTime;   // 0x10
    float m_weight;   // 0x14
    __declspec(align(8)) uint8_t m_transformTrackWeights[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t m_floatTrackWeights[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x28
    __declspec(align(8)) uint8_t m_binding[0x8];   // hkRefPtr<hkaAnimationBinding const >, 0x38
    __declspec(align(8)) uint8_t m_listeners[0x10];   // hkArray<hkaAnimationControlListener *,hkContainerHeapAllocator>, 0x40
    float m_motionTrackWeight;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void addAnimationControlListener(hkaAnimationControlListener *);
};   // 0x58
