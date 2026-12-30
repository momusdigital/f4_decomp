// hkaSplineCompressedAnimation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkaAnimation.h"

class hkQsTransformf;
class hkVector4f;

class hkQuaternionf;
class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    virtual ~hkaSplineCompressedAnimation();
    virtual void sampleTracks(float, hkQsTransformf *, float *) const;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf *, unsigned int, float *) const;
    virtual void sampleIndividualTransformTracks(float, const short *, unsigned int, hkQsTransformf *) const;
    virtual void sampleIndividualFloatTracks(float, const short *, unsigned int, float *) const;
    virtual int getNumOriginalFrames() const;
    virtual void getDataChunks(unsigned int, float, void *, int) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    static void samplePartialWithDataChunks(unsigned int, float, unsigned int, hkQsTransformf *, unsigned int, float *, void *, int);
    static unsigned char read8(const unsigned char *&);
    static unsigned short read16(const unsigned char *&);
    static int readKnots(const unsigned char *&, int *, int *, unsigned char, float, float *);
    static int findSpan(int, int, unsigned char, const unsigned char *);
    static void evaluateSimple(float, int, const float *, const hkVector4f *, hkVector4f &);
    static void evaluateSimple1(float, int, const float *, const hkVector4f *, hkVector4f &);
    static void evaluateSimple2(float, int, const float *, const hkVector4f *, hkVector4f &);
    static void evaluateSimple3(float, int, const float *, const hkVector4f *, hkVector4f &);
    void getBlockAndTime(unsigned int, float, int &, float &, unsigned char &) const;
    static unsigned char packQuantizationTypes(int, int, int);
    static unsigned char packMaskAndQuantizationType(unsigned char, int);
    static unsigned char pack8(float, float, float);
    static unsigned short pack16(float, float, float);
    static unsigned char isStatic(const hkVector4f &, const hkVector4f &, const hkVector4f &, float, const hkVector4f &);
    static void reverseEndian(int, unsigned char *&);
    static void handleEndianScalarControlPoints(unsigned char, int, int, unsigned char *&);

    int m_numFrames;   // 0x38
    int m_numBlocks;   // 0x3c
    int m_maxFramesPerBlock;   // 0x40
    int m_maskAndQuantizationSize;   // 0x44
    float m_blockDuration;   // 0x48
    float m_blockInverseDuration;   // 0x4c
    float m_frameDuration;   // 0x50
    __declspec(align(8)) uint8_t m_blockOffsets[0x10];   // hkArray<unsigned int,hkContainerHeapAllocator>, 0x58
    __declspec(align(8)) uint8_t m_floatBlockOffsets[0x10];   // hkArray<unsigned int,hkContainerHeapAllocator>, 0x68
    __declspec(align(8)) uint8_t m_transformOffsets[0x10];   // hkArray<unsigned int,hkContainerHeapAllocator>, 0x78
    __declspec(align(8)) uint8_t m_floatOffsets[0x10];   // hkArray<unsigned int,hkContainerHeapAllocator>, 0x88
    __declspec(align(8)) uint8_t m_data[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x98
    int m_endian;   // 0xa8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void packQuaternion(int, const hkQuaternionf *, unsigned char *);
    static void handleEndianQuaternion(int, unsigned char *);
    void handleEndian();
    static void handleEndianScalar(unsigned char, int, unsigned char *&);
    static void handleEndianRotation(unsigned char, int, unsigned char *&);
    static int handleEndianKnots(unsigned char, unsigned char *&);
    static void handleEndianRotationControlPoints(unsigned char, int, int, unsigned char *&);
};   // 0xb0
