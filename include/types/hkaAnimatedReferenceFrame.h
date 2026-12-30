// hkaAnimatedReferenceFrame: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkQsTransformf;

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    // src: PC_PDB_2019
    enum hkaReferenceFrameTypeEnum
    {
        REFERENCE_FRAME_UNKNOWN,
        REFERENCE_FRAME_DEFAULT,
        REFERENCE_FRAME_PARAMETRIC,
    };

    virtual ~hkaAnimatedReferenceFrame();
    virtual void getReferenceFrame(float, hkQsTransformf &) const;
    virtual void getDeltaReferenceFrame(float, float, int, hkQsTransformf &, float, float) const;
    virtual float getDuration() const;

    uint8_t m_frameType[0x1];   // hkEnum<enum hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum,signed char>, 0x10
};   // 0x18
