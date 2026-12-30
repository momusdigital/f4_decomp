// hkaLosslessCompressedAnimation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkaAnimation.h"

class hkQsTransformf;
class hkQuaternionf;
class hkVector4f;

class hkaLosslessCompressedAnimation : public hkaAnimation
{
public:
    // src: PC_PDB_2019
    enum LosslessTrackType
    {
        TRACK_TYPE_CLEAR,
        TRACK_TYPE_STATIC,
        TRACK_TYPE_DYNAMIC,
    };

    virtual ~hkaLosslessCompressedAnimation();
    virtual void sampleTracks(float, hkQsTransformf *, float *) const;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf *, unsigned int, float *) const;
    virtual void sampleIndividualTransformTracks(float, const short *, unsigned int, hkQsTransformf *) const;
    virtual void sampleIndividualFloatTracks(float, const short *, unsigned int, float *) const;
    void getFrameTransform(int, int, hkQsTransformf &) const;
    int compare(const hkQuaternionf &, const hkQuaternionf &, const hkQuaternionf &, float);
    int compare(const hkVector4f &, const hkVector4f &, const hkVector4f &, int, float);

    __declspec(align(8)) uint8_t m_dynamicTranslations[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x38
    __declspec(align(8)) uint8_t m_staticTranslations[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x48
    __declspec(align(8)) uint8_t m_translationTypeAndOffsets[0x10];   // hkArray<unsigned __int64,hkContainerHeapAllocator>, 0x58
    __declspec(align(8)) uint8_t m_dynamicRotations[0x10];   // hkArray<hkQuaternionf,hkContainerHeapAllocator>, 0x68
    __declspec(align(8)) uint8_t m_staticRotations[0x10];   // hkArray<hkQuaternionf,hkContainerHeapAllocator>, 0x78
    __declspec(align(8)) uint8_t m_rotationTypeAndOffsets[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x88
    __declspec(align(8)) uint8_t m_dynamicScales[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x98
    __declspec(align(8)) uint8_t m_staticScales[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0xa8
    __declspec(align(8)) uint8_t m_scaleTypeAndOffsets[0x10];   // hkArray<unsigned __int64,hkContainerHeapAllocator>, 0xb8
    __declspec(align(8)) uint8_t m_floats[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0xc8
    int m_numFrames;   // 0xd8
};   // 0xe0
