// hkaDefaultAnimationControl: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"
#include "types/hkaAnimationControl.h"

class hkQsTransformf;
class hkaDefaultAnimationControlMapperData;
class hkaSkeletonMapper;

class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    virtual ~hkaDefaultAnimationControl();
    virtual void update(float);
    virtual void getFutureTime(float, float &, int &) const;
    float getPlaybackSpeed() const;
    void setPlaybackSpeed(float);
    void setCropStartAmountLocalTime(float);
    void setCropEndAmountLocalTime(float);
    float getCropStartAmountLocalTime();
    void setSkeletonMapper(const hkaSkeletonMapper *);
    virtual void sampleTracks(hkQsTransformf *, float *) const;
    virtual void samplePartialTracks(unsigned int, hkQsTransformf *, unsigned int, float *) const;
    virtual void getExtractedMotionDeltaReferenceFrame(float, hkQsTransformf &) const;

    float m_masterWeight;   // 0x58
    float m_playbackSpeed;   // 0x5c
    unsigned int m_overflowCount;   // 0x60
    unsigned int m_underflowCount;   // 0x64
    int m_maxCycles;   // 0x68
    hkVector4f m_easeInCurve;   // 0x70
    hkVector4f m_easeOutCurve;   // 0x80
    float m_easeInvDuration;   // 0x90
    float m_easeT;   // 0x94
    int m_easeStatus;   // 0x98
    float m_cropStartAmountLocalTime;   // 0x9c
    float m_cropEndAmountLocalTime;   // 0xa0
    __declspec(align(8)) uint8_t m_defaultListeners[0x10];   // hkArray<hkaDefaultAnimationControlListener *,hkContainerHeapAllocator>, 0xa8
    hkaDefaultAnimationControlMapperData *m_mapper;   // 0xb8
};   // 0xc0
