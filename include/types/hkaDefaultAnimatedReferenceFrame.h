// hkaDefaultAnimatedReferenceFrame: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"
#include "types/hkaAnimatedReferenceFrame.h"

class hkQsTransformf;

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame
{
public:
    virtual ~hkaDefaultAnimatedReferenceFrame();
    virtual void getReferenceFrame(float, hkQsTransformf &) const;
    virtual void getDeltaReferenceFrame(float, float, int, hkQsTransformf &, float, float) const;
    virtual float getDuration() const;

    hkVector4f m_up;   // 0x20
    hkVector4f m_forward;   // 0x30
    float m_duration;   // 0x40
    __declspec(align(8)) uint8_t m_referenceFrameSamples[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x48
};   // 0x60
