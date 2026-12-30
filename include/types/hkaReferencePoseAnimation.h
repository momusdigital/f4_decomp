// hkaReferencePoseAnimation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkaAnimation.h"

class hkQsTransformf;
class hkaSkeleton;

class hkaReferencePoseAnimation : public hkaAnimation
{
public:
    virtual ~hkaReferencePoseAnimation();
    virtual void sampleTracks(float, hkQsTransformf *, float *) const;
    virtual void sampleIndividualTransformTracks(float, const short *, unsigned int, hkQsTransformf *) const;
    virtual void sampleIndividualFloatTracks(float, const short *, unsigned int, float *) const;
    virtual int getSizeInBytes() const;
    virtual const hkaSkeleton *getSkeleton() const;
    static void samplePartialWithDataChunks(int, int, const hkQsTransformf *, const float *, void *, int, hkQsTransformf *, float *);

    __declspec(align(8)) uint8_t m_skeleton[0x8];   // hkRefPtr<hkaSkeleton const >, 0x38
};   // 0x40
