#pragma once
#include "f4_common.h"

class hkVector4f;
class hknpMotion;
class hknpMotionProperties;
struct hknpDeactivationState
{
    unsigned int m_referencePosition;
    unsigned int m_referenceOrientation;
    short m_accumVelocityDiff;
    unsigned char m_frameCounter;
    unsigned char m_numDeactivationChecks;
    unsigned char m_velocityScaleSquared[2];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void initDeactivationState(int, bool);
    int checkMotionForDeactivation(hknpMotion &, const hknpMotionProperties *, const hkVector4f &);
};
