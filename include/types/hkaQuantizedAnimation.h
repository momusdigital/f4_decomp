// hkaQuantizedAnimation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkaAnimation.h"

class hkQsTransformf;
class hkQuaternionf;
class hkaSkeleton;

class hkaQuantizedAnimation : public hkaAnimation
{
public:
    virtual ~hkaQuantizedAnimation();
    virtual int getSizeInBytes() const;
    static void sampleFullPose(const unsigned char *, const unsigned char *, const unsigned char *, int, int, hkQsTransformf *, float *, float *, float *, const hkQsTransformf *, const float *, hkQsTransformf *, hkQsTransformf *, float *, float *, float, bool, float);
    static void sampleFullPose(const unsigned char *, int, int, hkQsTransformf *, float *, float *, float *, const hkQsTransformf *, const float *, hkQsTransformf *, hkQsTransformf *, float *, float *, float, bool, float);
    static void sampleFullPose(const unsigned char *, int, int, hkQsTransformf *, float *, float *, float *, const hkQsTransformf *, const float *, float, bool, float);
    void sampleFullPose(int, int, hkQsTransformf *, float *, float *, float *, hkQsTransformf *, hkQsTransformf *, float *, float *, float, bool, float) const;
    void sampleFullPose(int, int, hkQsTransformf *, float *, float *, float *, float, bool, float) const;
    void sampleFullPose(hkQsTransformf *, float *, float *, float *, float, bool, float) const;
    virtual void sampleTracks(float, hkQsTransformf *, float *) const;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf *, unsigned int, float *) const;
    virtual void getDataChunks(unsigned int, float, void *, int) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    virtual int getMaxDecompressionTempBytes() const;
    static void samplePartialWithDataChunks(unsigned int, float, unsigned int, unsigned int, const hkQsTransformf *, const float *, void *, int, hkQsTransformf *, float *);
    virtual void setSkeleton(const hkaSkeleton *);
    void handleEndian();
    static void swizzleEndian16(void *, int);
    static void swizzleEndian32(void *, int);
    static void sampleStaticScalars(float *, int, const unsigned short *, const float *, int);
    static void sampleDynamicScalars(float *, int, const unsigned short *, const float *, const float *, const unsigned short *, int);
    static void sampleRotations(hkQuaternionf *, int, const unsigned short *, const unsigned short *, int);

    __declspec(align(8)) uint8_t m_data[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x38
    unsigned int m_endian;   // 0x48
    const hkaSkeleton *m_skeleton;   // 0x50
};   // 0x58
