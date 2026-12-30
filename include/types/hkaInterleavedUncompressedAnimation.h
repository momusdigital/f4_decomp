// hkaInterleavedUncompressedAnimation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkaAnimation.h"

class hkQsTransformf;

class hkaInterleavedUncompressedAnimation : public hkaAnimation
{
public:
    virtual ~hkaInterleavedUncompressedAnimation();
    virtual void sampleTracks(float, hkQsTransformf *, float *) const;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf *, unsigned int, float *) const;
    virtual void sampleIndividualTransformTracks(float, const short *, unsigned int, hkQsTransformf *) const;
    virtual void sampleIndividualFloatTracks(float, const short *, unsigned int, float *) const;
    void transformTrack(int, const hkQsTransformf &);
    virtual int getSizeInBytes() const;
    virtual int getNumOriginalFrames() const;
    virtual void getDataChunks(unsigned int, float, void *, int) const;
    static void samplePartialWithDataChunks(unsigned int, float, unsigned int, hkQsTransformf *, unsigned int, float *, void *, int);

    __declspec(align(8)) uint8_t m_transforms[0x10];   // hkArray<hkQsTransformf,hkContainerHeapAllocator>, 0x38
    __declspec(align(8)) uint8_t m_floats[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x48
};   // 0x58
