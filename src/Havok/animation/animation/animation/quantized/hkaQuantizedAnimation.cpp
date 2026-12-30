// Functions of Havok/animation/animation/animation/quantized/hkaQuantizedAnimation in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include "types/hkaQuantizedAnimation.h"
#include "types/hkaQuantizedQuaternion.h"
#include "types/hkaSignedQuaternion.h"
#include "types/hkaAnimation.h"
#include "types/hkaAnimatedReferenceFrame.h"
#include "types/hkaCompression.h"

// @f4 0x141fab890  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:155
namespace ns_hkaQuantizedAnimation_sampleFullPose {

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaSkeleton
{
public:
    char pad[0x38];
    hkArray<hkQsTransformf> m_referencePose;     // 0x38
    hkArray<float> m_referenceFloats;            // 0x48 (pointer field read at +0x48)
};


class hkaQuantizedAnimation : public hkaAnimation
{
public:
    static void sampleFullPose(const unsigned char* data, int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, const hkQsTransformf* refPose, const float* refFloats, float time, bool useSlerp, float frameSteppingTolerance);
    void sampleFullPose(hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const;

    hkArray<unsigned char> m_data;   // 0x38
    unsigned int m_endian;           // 0x48
    int pad4c;
    const hkaSkeleton* m_skeleton;   // 0x50
};

// src: PC_PDB_2019 0x141fab890
void hkaQuantizedAnimation::sampleFullPose(hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const
{
    sampleFullPose(m_data.m_data, *(const unsigned short*)(m_data.m_data + 2), *(const unsigned short*)(m_data.m_data + 4), bonesOut, floatsOut, boneWeightsOut, floatWeightsOut, m_skeleton->m_referencePose.m_data, m_skeleton->m_referenceFloats.m_data, time, useSlerp, frameSteppingTolerance);
}
}   // namespace ns_hkaQuantizedAnimation_sampleFullPose

// @f4 0x141fab920  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:163
namespace ns_hkaQuantizedAnimation_sampleFullPose_int {

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    const T* data() const { return m_data; }
    T* data() { return m_data; }
};

class hkaSkeleton {
public:
    char m_pad[0x38];
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
};

class hkaQuantizedAnimation {
public:
    char m_pad[0x38];
    hkArray<unsigned char> m_data;
    unsigned int m_endian;
    char m_pad2[4];
    const hkaSkeleton* m_skeleton;

    static void sampleFullPose(unsigned char const* data, int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, hkQsTransformf const* referencePose, float const* referenceFloats, float time, bool useSlerp, float frameSteppingTolerance);

    // src: PC_PDB_2019 0x141fab920
    void sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const;
};

void hkaQuantizedAnimation::sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const
{
    sampleFullPose(m_data.data(), numBones, numFloats, bonesOut, floatsOut, boneWeightsOut, floatWeightsOut, m_skeleton->m_referencePose.data(), m_skeleton->m_referenceFloats.data(), time, useSlerp, frameSteppingTolerance);
}
}   // namespace ns_hkaQuantizedAnimation_sampleFullPose_int

// @f4 0x141fab9a0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:169
namespace ns_hkaQuantizedAnimation_sampleFullPose_int_2 {
// src: PC_PDB_2019 0x141fab9a0 (Havok/Animation/Animation/Animation/Quantized/hkaQuantizedAnimation.cpp)
// hkaQuantizedAnimation::sampleFullPose (member): forwards to the static sampler with this animation's data and the
// skeleton's reference pose.

typedef unsigned char hkUint8;
typedef float hkReal;

class hkaAnnotationTrack;

// src: Havok SDK (hkArray)
template <class T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


// src: Havok SDK (hkaSkeleton, fields up to the reference floats)
class hkaSkeleton : public hkReferencedObject
{
public:
    const char* m_name;                          // +0x10
    hkArray<short> m_parentIndices;              // +0x18
    hkArray<void*> m_bones;                      // +0x28
    hkArray<hkQsTransformf> m_referencePose;     // +0x38
    hkArray<hkReal> m_referenceFloats;           // +0x48
};


// src: PC_PDB_2019 (hkaQuantizedAnimation)
class hkaQuantizedAnimation : public hkaAnimation
{
public:
    void sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut,
                        float* floatWeightsOut, hkQsTransformf* bonesScratch0, hkQsTransformf* bonesScratch1,
                        float* floatsScratch0, float* floatsScratch1, float time, bool useSlerp,
                        float frameSteppingTolerance) const;

    static void sampleFullPose(const hkUint8* data, int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut,
                               float* boneWeightsOut, float* floatWeightsOut, const hkQsTransformf* referencePose,
                               const float* referenceFloats, hkQsTransformf* bonesScratch0, hkQsTransformf* bonesScratch1,
                               float* floatsScratch0, float* floatsScratch1, float time, bool useSlerp,
                               float frameSteppingTolerance);

    hkArray<hkUint8> m_data;            // +0x38
    unsigned int m_endian;              // +0x48
    const hkaSkeleton* m_skeleton;      // +0x50
};

void hkaQuantizedAnimation::sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut,
                                           float* boneWeightsOut, float* floatWeightsOut, hkQsTransformf* bonesScratch0,
                                           hkQsTransformf* bonesScratch1, float* floatsScratch0, float* floatsScratch1,
                                           float time, bool useSlerp, float frameSteppingTolerance) const
{
    sampleFullPose(m_data.m_data, numBones, numFloats, bonesOut, floatsOut, boneWeightsOut, floatWeightsOut,
                   m_skeleton->m_referencePose.m_data, m_skeleton->m_referenceFloats.m_data, bonesScratch0, bonesScratch1,
                   floatsScratch0, floatsScratch1, time, useSlerp, frameSteppingTolerance);
}
}   // namespace ns_hkaQuantizedAnimation_sampleFullPose_int_2

// @f4 0x141fac3f0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:24
// Empty stub: returns immediately without touching any state.
void hkaQuantizedAnimation_sampleIndividualTransformTracks() {
}

// @f4 0x141fac400  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:29
// Empty stub: returns immediately without touching any state.
void hkaQuantizedAnimation_sampleIndividualFloatTracks() {
}

// @f4 0x141fac410  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:34
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x38];
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x6];
    unsigned short m6; // +0x6
};


int hkaQuantizedAnimation_getNumOriginalFrames(Object* apArg1)
{
    return apArg1->m38->m6;
}

// @f4 0x141fac710  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:188
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaQuantizedAnimation_sampleFullPose_uchar_int_2 {
// src: rebuilt from the listing and PDB layouts; getFrameAndDelta from Havok 2014 hkaQuantizedAnimation.inl:33-65 (HK_FORCE_INLINE at :33)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkLocalFrame;
class hkaAnimatedReferenceFrame;
class hkaAnimation;
class hkaAnnotationTrack;
class hkaBone;
class hkaQuantizedAnimation;
class hkaSkeleton;
class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType {};   // enumerators are not in the PDB facts
    hkEnum<hkaAnimation::AnimationType,int> m_type;   // 0x10
    float m_duration;   // 0x14
    int m_numberOfTransformTracks;   // 0x18
    int m_numberOfFloatTracks;   // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;   // 0x20
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;   // 0x28
};
class hkaQuantizedAnimation : public hkaAnimation
{
public:
    static void sampleFullPose(unsigned char const * headerData, int numBones, int numFloats, hkQsTransformf * bonesOut, float * floatsOut, float * boneWeightsOut, float * floatWeightsOut, hkQsTransformf const * referencePose, float const * referenceFloats, hkQsTransformf * bonesScratch0, hkQsTransformf * bonesScratch1, float * floatsScratch0, float * floatsScratch1, float time, bool useSlerp, float frameSteppingTolerance);   // the target
    static void sampleFullPose(unsigned char const * headerData, unsigned char const * frameData0, unsigned char const * frameData1, int numBones, int numFloats, hkQsTransformf * bonesOut, float * floatsOut, float * boneWeightsOut, float * floatWeightsOut, hkQsTransformf const * referencePose, float const * referenceFloats, hkQsTransformf * bonesScratch0, hkQsTransformf * bonesScratch1, float * floatsScratch0, float * floatsScratch1, float delta, bool useSlerp, float frameSteppingTolerance);   // callee 0x141fac8b0
    hkArray<unsigned char,hkContainerHeapAllocator> m_data;   // 0x38
    unsigned int m_endian;   // 0x48
    const hkaSkeleton* m_skeleton;   // 0x50
};
class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    enum hkaReferenceFrameTypeEnum {};   // enumerators are not in the PDB facts
    hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum,signed char> m_frameType;   // 0x10
};
class hkaAnnotationTrack
{
public:
    struct Annotation;
    // havok/source/animation/animation/animation/hkaannotationtrack.h:32  (size 0x10)
    struct Annotation
    {
        float m_time;   // 0x0
        hkStringPtr m_text;   // 0x8
    };
    hkStringPtr m_trackName;   // 0x0
    hkArray<hkaAnnotationTrack::Annotation,hkContainerHeapAllocator> m_annotations;   // 0x8
};
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    // havok/source/animation/animation/rig/hkaskeleton.h:41  (size 0x10)
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;   // 0x0
        short m_boneIndex;   // 0x8
    };
    // havok/source/animation/animation/rig/hkaskeleton.h:57  (size 0x10)
    struct Partition
    {
        hkStringPtr m_name;   // 0x0
        short m_startBoneIndex;   // 0x8
        short m_numBones;   // 0xa
    };
    hkStringPtr m_name;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_parentIndices;   // 0x18
    hkArray<hkaBone,hkContainerHeapAllocator> m_bones;   // 0x28
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;   // 0x58
    hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;   // 0x68
    hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;   // 0x78
};
class hkaBone
{
public:
    hkStringPtr m_name;   // 0x0
    hkBool m_lockTranslation;   // 0x8
};


// Havok 2014 hkaQuantizedAnimation.h:244 (QuantizedAnimationHeader), copied at file scope
struct QuantizedAnimationHeader
{
    unsigned short m_headerSize;
    unsigned short m_numBones;
    unsigned short m_numFloats;
    unsigned short m_numFrames;
    float m_duration;
    unsigned short m_numStaticTranslations;
    unsigned short m_numStaticRotations;
    unsigned short m_numStaticScales;
    unsigned short m_numStaticFloats;
    unsigned short m_numDynamicTranslations;
    unsigned short m_numDynamicRotations;
    unsigned short m_numDynamicScales;
    unsigned short m_numDynamicFloats;
    unsigned short m_frameSize;
    unsigned short m_staticElementsOffset;
    unsigned short m_dynamicElementsOffset;
    unsigned short m_staticValuesOffset;
    unsigned short m_dynamicRangeMinimumsOffset;
    unsigned short m_dynamicRangeSpansOffset;
};

// Havok 2014 hkaQuantizedAnimation.inl:36 (HK_FORCE_INLINE getFrameAndDelta)
__forceinline static void getFrameAndDelta(const unsigned char* data, float time, unsigned int& frameOut, float& deltaOut)
{
    const QuantizedAnimationHeader* header = reinterpret_cast<const QuantizedAnimationHeader*>(data);
    const unsigned int maxFrameIndex = header->m_numFrames - 1;
    const hkSimdFloat32 t = hkSimdFloat32::fromFloat(time);
    hkSimdFloat32 frameFloat; frameFloat.setReciprocal(hkSimdFloat32::fromFloat(header->m_duration));
    frameFloat.mul(t * hkSimdFloat32::fromInt32(maxFrameIndex));
    unsigned int frame; frameFloat.storeSaturateInt32((int*)&frame);
    bool lastFrame = frame > maxFrameIndex - 1;
    if (lastFrame)
    {
        deltaOut = 1.0f;
        frameOut = maxFrameIndex - 1;
    }
    else
    {
        frameOut = frame;
        const hkSimdFloat32 frameDelta = frameFloat - hkSimdFloat32::fromInt32(frame);
        hkSimdFloat32 clampedDelta; clampedDelta.setClampedZeroOne(frameDelta);
        deltaOut = clampedDelta.getReal();
    }
}

void hkaQuantizedAnimation::sampleFullPose(const unsigned char* headerData, int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, const hkQsTransformf* referencePose, const float* referenceFloats, hkQsTransformf* bonesScratch0, hkQsTransformf* bonesScratch1, float* floatsScratch0, float* floatsScratch1, float time, bool useSlerp, float frameSteppingTolerance)
{
    unsigned int frame;
    float delta;
    getFrameAndDelta(headerData, time, frame, delta);
    const QuantizedAnimationHeader* header = reinterpret_cast<const QuantizedAnimationHeader*>(headerData);
    const int frame0Off = header->m_headerSize + frame * header->m_frameSize;
    const int frame1Off = header->m_headerSize + (frame + 1) * header->m_frameSize;
    sampleFullPose(headerData, headerData + frame0Off, headerData + frame1Off, numBones, numFloats, bonesOut, floatsOut, boneWeightsOut, floatWeightsOut, referencePose, referenceFloats, bonesScratch0, bonesScratch1, floatsScratch0, floatsScratch1, delta, useSlerp, frameSteppingTolerance);
}
}   // namespace ns_hkaQuantizedAnimation_sampleFullPose_uchar_int_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141facf70  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:612
// Fixed result: always reports four.
int hkaQuantizedAnimation_getNumDataChunks()
{
    return 4;
}

// @f4 0x141facf80  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:617
namespace ns_hkaQuantizedAnimation_getDataChunks {
class hkaAnimationReferenceFrame;
class hkaAnnotationTrack;
class hkaSkeleton;

// The animation and skeleton members follow the executable's class reflection.
class hkaAnimation : public hkReferencedObject
{
public:
    struct DataChunk
    {
        void set(const void* data, int size)
        {
            m_data = data;
            m_size = size;
        }

        const void* m_data;
        int m_size;
    };

    virtual void sampleTracks(float, hkQsTransformf*, float*) const = 0;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf*, unsigned int, float*) const;
    virtual void sampleIndividualTransformTracks(float, const short*, unsigned int, hkQsTransformf*) const = 0;
    virtual void sampleIndividualFloatTracks(float, const short*, unsigned int, float*) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    virtual int getNumDataChunks(unsigned int, float) const;
    virtual void getDataChunks(unsigned int, float, DataChunk*, int) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    virtual int getMaxDecompressionTempBytes() const;

protected:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<hkaAnimationReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack> m_annotationTracks;
};

class hkaQuantizedAnimation : public hkaAnimation
{
public:
    virtual void getDataChunks(unsigned int frame, float delta, DataChunk* chunks, int numChunks) const;

private:
    // The builder emits twenty 16-bit header words before the static payload.
    struct QuantizedAnimationHeader
    {
        unsigned short m_staticBytes;
        unsigned short m_numBones;
        unsigned short m_numFloats;
        unsigned short m_numFrames;
        unsigned short m_staticHeaderWords[10];
        unsigned short m_frameBytes;
        unsigned short m_frameHeaderWords[5];
    };

    static_assert(sizeof(QuantizedAnimationHeader) == 0x28, "Quantized data header size");
    static_assert(offsetof(QuantizedAnimationHeader, m_frameBytes) == 0x1c, "Quantized frame byte count");

    hkArray<unsigned char> m_data;
    unsigned int m_endian;
    const hkaSkeleton* m_skeleton;
};

static_assert(sizeof(hkaAnimation::DataChunk) == 0x10, "Animation data chunk size");
static_assert(sizeof(hkaAnimation) == 0x38, "Animation base size");
static_assert(sizeof(hkaQuantizedAnimation) == 0x58, "Quantized animation size");

// src: PC_PDB_2019 0x141facf80
void hkaQuantizedAnimation::getDataChunks(unsigned int frame, float, DataChunk* chunks, int) const
{
    const unsigned char* const data = m_data.begin();
    const QuantizedAnimationHeader& header = *reinterpret_cast<const QuantizedAnimationHeader*>(data);
    const unsigned char* const frames = data + header.m_staticBytes;
    const unsigned int frameBytes = header.m_frameBytes;

    chunks[0].set(this, sizeof(*this));
    chunks[1].set(data, header.m_staticBytes);
    chunks[2].set(frames + frame * frameBytes, frameBytes);
    chunks[3].set(frames + (frame + 1) * frameBytes, frameBytes);
}
}   // namespace ns_hkaQuantizedAnimation_getDataChunks

// @f4 0x141facfe0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:634
namespace ns_hkaQuantizedAnimation_getMaxSizeOfCombinedDataChunks {
// src: PC_PDB_2019 0x141facfe0
// hkaQuantizedAnimation::getMaxSizeOfCombinedDataChunks

class hkaQuantizedAnimation
{
public:
    virtual void reservedSlot();
    virtual int getMaxSizeOfCombinedDataChunks() const;

private:
    unsigned char m_state[0x30];    // 0x08
    unsigned char* m_data;          // 0x38
};

int hkaQuantizedAnimation::getMaxSizeOfCombinedDataChunks() const
{
    const unsigned int chunkCount = *reinterpret_cast<const unsigned short*>(m_data);
    const unsigned int chunkSize = *reinterpret_cast<const unsigned short*>(m_data + 0x1C);
    return static_cast<int>(((chunkCount + 0x0F) & ~static_cast<unsigned __int64>(0x0F)) + 0x60 + ((chunkSize + 0x0F) & ~0x0F) * 2);
}
}   // namespace ns_hkaQuantizedAnimation_getMaxSizeOfCombinedDataChunks

// @f4 0x141fad010  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:644
namespace ns_hkaQuantizedAnimation_getMaxDecompressionTempBytes {
class hkaAnimationReferenceFrame;
class hkaAnnotationTrack;
class hkaBone;

// Object member names and extents come from the executable's class reflection.
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;

    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

class hkaAnimation : public hkReferencedObject
{
public:
    struct DataChunk;

    virtual void sampleTracks(float, hkQsTransformf*, float*) const = 0;
    virtual void samplePartialTracks(float, unsigned int, hkQsTransformf*, unsigned int, float*) const;
    virtual void sampleIndividualTransformTracks(float, const short*, unsigned int, hkQsTransformf*) const = 0;
    virtual void sampleIndividualFloatTracks(float, const short*, unsigned int, float*) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    virtual int getNumDataChunks(unsigned int, float) const;
    virtual void getDataChunks(unsigned int, float, DataChunk*, int) const;
    virtual int getMaxSizeOfCombinedDataChunks() const;
    virtual int getMaxDecompressionTempBytes() const;

protected:
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<hkaAnimationReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack> m_annotationTracks;
};

class hkaQuantizedAnimation : public hkaAnimation
{
public:
    virtual int getMaxDecompressionTempBytes() const;

private:
    hkArray<unsigned char> m_data;
    unsigned int m_endian;
    const hkaSkeleton* m_skeleton;
};

static_assert(sizeof(hkaAnimation) == 0x38, "Animation base size");
static_assert(sizeof(hkaQuantizedAnimation) == 0x58, "Quantized animation size");
static_assert(sizeof(hkaSkeleton) == 0x88, "Skeleton size");
static_assert(offsetof(hkaSkeleton, m_bones) == 0x28, "Skeleton bone array");
static_assert(offsetof(hkaSkeleton, m_floatSlots) == 0x58, "Skeleton float-slot array");

static inline unsigned int roundUpToVectorWidth(unsigned int count)
{
    const unsigned int mask = sizeof(hkVector4f) / sizeof(float) - 1;
    return (count + mask) & ~mask;
}

// src: PC_PDB_2019 0x141fad010
int hkaQuantizedAnimation::getMaxDecompressionTempBytes() const
{
    const hkaSkeleton& skeleton = *m_skeleton;
    const unsigned int alignedBones = roundUpToVectorWidth(skeleton.m_bones.getSize());
    const unsigned int alignedFloats = roundUpToVectorWidth(skeleton.m_floatSlots.getSize());

    // Scratch stores three pose arrays, one bone-weight array, and four float arrays.
    const unsigned int poseBufferBytes = alignedBones * sizeof(hkQsTransformf);
    const unsigned int boneWeightBytes = alignedBones * sizeof(float);
    const unsigned int floatBufferBytes = alignedFloats * sizeof(float);
    return static_cast<int>(3 * poseBufferBytes + boneWeightBytes + 4 * static_cast<hk_size_t>(floatBufferBytes));
}
}   // namespace ns_hkaQuantizedAnimation_getMaxDecompressionTempBytes

// @f4 0x141fad040  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:663
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaQuantizedAnimation_samplePartialWithDataChunks {
// src: rebuilt from the listing and PDB layouts; QuantizedAnimationHeader copied from Havok 2014 hkaQuantizedAnimation.h:244; hkAllocateStack/hkDeallocateStack are the prelude's (SDK hkMemoryRouter.h:310,323)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkLocalFrame;
class hkaAnimatedReferenceFrame;
class hkaAnimation;
class hkaAnnotationTrack;
class hkaBone;
class hkaQuantizedAnimation;
class hkaSkeleton;
class hkaAnimation : public hkReferencedObject
{
public:
    struct DataChunk;
    enum AnimationType {};   // enumerators are not in the PDB facts
    struct DataChunk
    {
        const unsigned char* m_data;   // 0x0
        unsigned int m_size;   // 0x8
    };
    hkEnum<hkaAnimation::AnimationType,int> m_type;   // 0x10
    float m_duration;   // 0x14
    int m_numberOfTransformTracks;   // 0x18
    int m_numberOfFloatTracks;   // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;   // 0x20
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;   // 0x28
};
class hkaQuantizedAnimation : public hkaAnimation
{
public:
    static void samplePartialWithDataChunks(unsigned int frameIndex, float frameDelta, unsigned int maxNumTransformTracks, unsigned int maxNumFloatTracks, hkQsTransformf const * referenceTransforms, float const * referenceFloats, hkaAnimation::DataChunk const * dataChunks, int numDataChunks, hkQsTransformf * transformTracksOut, float * floatTracksOut);   // the target
    static void sampleFullPose(unsigned char const * headerData, unsigned char const * frameData0, unsigned char const * frameData1, int numBones, int numFloats, hkQsTransformf * bonesOut, float * floatsOut, float * boneWeightsOut, float * floatWeightsOut, hkQsTransformf const * referencePose, float const * referenceFloats, hkQsTransformf * bonesScratch0, hkQsTransformf * bonesScratch1, float * floatsScratch0, float * floatsScratch1, float delta, bool useSlerp, float frameSteppingTolerance);   // callee 0x141fac8b0
    hkArray<unsigned char,hkContainerHeapAllocator> m_data;   // 0x38
    unsigned int m_endian;   // 0x48
    const hkaSkeleton* m_skeleton;   // 0x50
};
class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    enum hkaReferenceFrameTypeEnum {};   // enumerators are not in the PDB facts
    hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum,signed char> m_frameType;   // 0x10
};
class hkaAnnotationTrack
{
public:
    struct Annotation;
    struct Annotation
    {
        float m_time;   // 0x0
        hkStringPtr m_text;   // 0x8
    };
    hkStringPtr m_trackName;   // 0x0
    hkArray<hkaAnnotationTrack::Annotation,hkContainerHeapAllocator> m_annotations;   // 0x8
};
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;   // 0x0
        short m_boneIndex;   // 0x8
    };
    struct Partition
    {
        hkStringPtr m_name;   // 0x0
        short m_startBoneIndex;   // 0x8
        short m_numBones;   // 0xa
    };
    hkStringPtr m_name;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_parentIndices;   // 0x18
    hkArray<hkaBone,hkContainerHeapAllocator> m_bones;   // 0x28
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;   // 0x58
    hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;   // 0x68
    hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;   // 0x78
};
class hkaBone
{
public:
    hkStringPtr m_name;   // 0x0
    hkBool m_lockTranslation;   // 0x8
};


// Havok 2014 hkaQuantizedAnimation.h:244 (QuantizedAnimationHeader), copied at file scope
struct QuantizedAnimationHeader
{
    unsigned short m_headerSize;
    unsigned short m_numBones;
    unsigned short m_numFloats;
    unsigned short m_numFrames;
    float m_duration;
    unsigned short m_numStaticTranslations;
    unsigned short m_numStaticRotations;
    unsigned short m_numStaticScales;
    unsigned short m_numStaticFloats;
    unsigned short m_numDynamicTranslations;
    unsigned short m_numDynamicRotations;
    unsigned short m_numDynamicScales;
    unsigned short m_numDynamicFloats;
    unsigned short m_frameSize;
    unsigned short m_staticElementsOffset;
    unsigned short m_dynamicElementsOffset;
    unsigned short m_staticValuesOffset;
    unsigned short m_dynamicRangeMinimumsOffset;
    unsigned short m_dynamicRangeSpansOffset;
};

extern const float real_3a83126f;
void hkaQuantizedAnimation::samplePartialWithDataChunks(unsigned int frameIndex, float frameDelta, unsigned int maxNumTransformTracks, unsigned int maxNumFloatTracks, const hkQsTransformf* referenceTransforms, const float* referenceFloats, const hkaAnimation::DataChunk* dataChunks, int numDataChunks, hkQsTransformf* transformTracksOut, float* floatTracksOut)
{
    const unsigned char* headerData = dataChunks[1].m_data;
    const unsigned char* frame0Data = dataChunks[2].m_data;
    const unsigned char* frame1Data = dataChunks[3].m_data;
    const QuantizedAnimationHeader* header = reinterpret_cast<const QuantizedAnimationHeader*>(headerData);
    const unsigned int numBones = header->m_numBones;
    const unsigned int numFloats = header->m_numFloats;
    const int nb = (numBones + 3) & ~3;
    const int nf = (numFloats + 3) & ~3;

    hkQsTransformf* bones = hkAllocateStack<hkQsTransformf>(nb);
    hkQsTransformf* bonesScratch0 = hkAllocateStack<hkQsTransformf>(nb);
    hkQsTransformf* bonesScratch1 = hkAllocateStack<hkQsTransformf>(nb);
    float* boneWeights = hkAllocateStack<float>(nb);
    float* floats = hkAllocateStack<float>(nf);
    float* floatsScratch0 = hkAllocateStack<float>(nf);
    float* floatsScratch1 = hkAllocateStack<float>(nf);
    float* floatWeights = hkAllocateStack<float>(nf);

    sampleFullPose(headerData, frame0Data, frame1Data, numBones, numFloats, bones, floats, boneWeights, floatWeights, referenceTransforms, referenceFloats, bonesScratch0, bonesScratch1, floatsScratch0, floatsScratch1, frameDelta, true, real_3a83126f);

    unsigned int i = 0;
    unsigned int j = 0;
    for (; i < numBones && j < maxNumTransformTracks; i++)
    {
        if (!(0.0f >= boneWeights[i]))
        {
            *transformTracksOut++ = bones[i];
            j++;
        }
    }
    i = 0; j = 0;
    for (; i < numFloats && j < maxNumFloatTracks; i++)
    {
        if (!(0.0f >= floatWeights[i]))
        {
            *floatTracksOut++ = floats[i];
            j++;
        }
    }

    hkDeallocateStack<float>(floatWeights, nf);
    hkDeallocateStack<float>(floatsScratch1, nf);
    hkDeallocateStack<float>(floatsScratch0, nf);
    hkDeallocateStack<float>(floats, nf);
    hkDeallocateStack<float>(boneWeights, nb);
    hkDeallocateStack<hkQsTransformf>(bonesScratch1, nb);
    hkDeallocateStack<hkQsTransformf>(bonesScratch0, nb);
    hkDeallocateStack<hkQsTransformf>(bones, nb);
}
}   // namespace ns_hkaQuantizedAnimation_samplePartialWithDataChunks
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fad810  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:716
// Constant affirmative answer for the interior-cell world location query.
bool hkaQuantizedAnimation_requiresSkeleton()
{
    return true;
}

// @f4 0x141fad820  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:721
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 value;
};
unsigned __int64 hkaQuantizedAnimation_getSkeleton(const Record* record)
{
    return record->value;
}

// @f4 0x141fad830  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:726
class hkaSkeleton;
// src: PC_PDB_2019 0x141fad830
void hkaQuantizedAnimation::setSkeleton(const hkaSkeleton* skeleton) { m_skeleton = skeleton; }

// @f4 0x141fad840  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:40
void hkaQuantizedAnimation_sampleStaticScalars(uint32_t* dest, int limit, const uint16_t* indices, const uint32_t* values, int count)
{
    if (count <= 0)
        return;

    uint16_t index = indices[0];
    int valueIndex = 0;
    int i = 0;
    int last = count - 1;

    while (i < last)
    {
        if ((int)index >= limit)
            break;
        dest[index] = values[valueIndex];
        ++valueIndex;
        ++i;
        index = indices[i];
    }

    if ((int)index < limit)
        dest[index] = values[valueIndex];
}

// @f4 0x141fad8c0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:69


// src: PC_PDB_2019 0x141fad8c0
void hkaQuantizedAnimation::sampleDynamicScalars(float* poseOut, int numPoseOut,
    const unsigned short* elements, const float* minimums, const float* spans,
    const unsigned short* values, int n)
{
    hkaCompression::sampleDynamicScalarsInternal(
        poseOut, numPoseOut, elements, minimums, spans, values, n);
}

// @f4 0x141fad8d0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:77



// src: PC_PDB_2019 0x141fad8d0
void hkaQuantizedAnimation::sampleRotations(hkQuaternionf* poseOut, int numPoseOut, unsigned short const* elements, unsigned short const* values, int n)
{
    if (n <= 0)
    {
        return;
    }
    int i = 0;
    int k = 0;
    // static version: blocks of four whose last track is still wanted
    {
        hkVector4f b, c, d;
        const int n4 = (n & ~3) - 4;
        if (n4 > 0)
        {
            unsigned short e3 = elements[i + 3];
            for (; i < n4; i += 4, k += 12, e3 = elements[i + 3])
            {
                if (e3 >= numPoseOut)
                {
                    break;
                }
                const unsigned short e0 = elements[i + 0];
                const unsigned short e1 = elements[i + 1];
                const unsigned short e2 = elements[i + 2];
                hkVector4f a;
                hkaQuantizedQuaternion::unpackQuaternions48(a, b, c, d, values + k);
                // Q14: each quaternion is read with load<4> into the pose; a plain copy (poseOut[e].m_vec = a) compiles to
                // the same instructions with xmm0 for all four, where the original alternates xmm0 and xmm1.
                poseOut[e0].m_vec.load<4>((const float*)&a);
                poseOut[e1].m_vec.load<4>((const float*)&b);
                poseOut[e2].m_vec.load<4>((const float*)&c);
                poseOut[e3].m_vec.load<4>((const float*)&d);
            }
        }
    }
    // dynamic version: the remaining tracks one at a time
    while (i < n)
    {
        for (int j = 0; j < 12; j += 3)
        {
            if (i >= n)
            {
                break;
            }
            const unsigned short indexNeeded = elements[i];
            if (indexNeeded >= numPoseOut)
            {
                return;
            }
            hkaSignedQuaternion::unpackSignedQuaternion48((unsigned char const*)(values + k + j), poseOut + indexNeeded);
            i++;
        }
        k += 12;
    }
}

// @f4 0x141fadaf0  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_hkQsTransformf_hkContainerTempAllocator_ctor {

// hkContainerTempAllocator singleton // src: PDB 1.10.155
struct hkContainerTempAllocator {
    void* vtable;
};

extern "C" hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

// hkArray layout: m_data (ptr), m_size (int), m_capacityAndFlags (int) // src: PDB 1.10.155
template <class T, class Alloc>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArray<hkQsTransformf, hkContainerTempAllocator> constructor // src: PDB 1.10.155
hkArray<hkQsTransformf, hkContainerTempAllocator>* hkArray_hkQsTransformf_hkContainerTempAllocator_ctor(
    hkArray<hkQsTransformf, hkContainerTempAllocator>* pThis, int n)
{
    hkQsTransformf* pData = nullptr;
    int capacity = 0x80000000;
    int originalN = n;

    pThis->m_data = nullptr;
    pThis->m_size = 0;
    pThis->m_capacityAndFlags = 0x80000000;

    if (n != 0)
    {
        int byteSize = n * 48;
        void** pVtbl = (void**)hkContainerTempAllocator_s_alloc.vtable;
        pData = (hkQsTransformf*)((void*(*) (hkContainerTempAllocator*, int*))(pVtbl[3]))(&hkContainerTempAllocator_s_alloc, &byteSize);
        n = byteSize / 48;
    }

    pThis->m_size = originalN;
    if (n != 0)
        capacity = n;

    pThis->m_data = pData;
    pThis->m_capacityAndFlags = capacity;
    return pThis;
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerTempAllocator_ctor

// @f4 0x141fadb80  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkQsTransformf_hkContainerTempAllocator_dtor {
extern "C" extern const void* hkContainerTempAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hkQsTransformf_hkContainerTempAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerTempAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerTempAllocator_dtor

// @f4 0x141fadbe0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkQsTransformf_hkContainerTempAllocator_clearAndDeallocate {
extern "C" extern const void* hkContainerTempAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_hkQsTransformf_hkContainerTempAllocator_clearAndDeallocate(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerTempAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerTempAllocator_clearAndDeallocate
