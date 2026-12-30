// Functions of Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include "havok_base.h"
#include "fields/hkaSplineCompressedAnimation.h"
#include "types/hkaAnimation.h"

// @f4 0x141ec7b80  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:20
namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_ctor {
struct TrackCompressionParams;

struct TrackCompressionParams
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};


TrackCompressionParams* hkaSplineCompressedAnimation_TrackCompressionParams_ctor(TrackCompressionParams* apArg1)
{
    apArg1->mc = 0x3a83126f;
    apArg1->m8 = 0x3a83126f;
    apArg1->m4 = 0x3a83126f;
    apArg1->m0 = 0x3a83126f;
    apArg1->m14 = 0x30003;
    apArg1->m10 = 0x30003;
    apArg1->m18 = 0x1010101;
    return apArg1;
}
}   // namespace ns_hkaSplineCompressedAnimation_TrackCompressionParams_ctor

// @f4 0x141ec7bc0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:32
namespace ns_hkaSplineCompressedAnimation_AnimationCompressionParams_ctor {
// src: PC_PDB_2019 0x141ec7bc0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkBool
{
    hkBool() : m_bool(0) {}

    uint8_t m_bool;   // 00
    uint8_t pad01[0x1];
};

namespace hkaSplineCompressedAnimation {
class AnimationCompressionParams
{
public:
    AnimationCompressionParams();

    unsigned short m_maxFramesPerBlock;   // 00
    hkBool m_enableSampleSingleTracks;   // 02 hkBool
};
}


hkaSplineCompressedAnimation::AnimationCompressionParams::AnimationCompressionParams()
    : m_maxFramesPerBlock((unsigned short)0x100), m_enableSampleSingleTracks()
{
}
}   // namespace ns_hkaSplineCompressedAnimation_AnimationCompressionParams_ctor

// @f4 0x141ec7be0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:40
namespace ns_hkaSplineCompressedAnimation_ctor_hkaInterleavedUncompressedAnimation {
extern "C" void* hkaSplineCompressedAnimation_vftable;
extern "C" void hkaAnimation_ctor(void* self, const void* other);
extern "C" void hkaSplineCompressedAnimation_TrackCompressionParams_ctor(void* self);
extern "C" void hkaSplineCompressedAnimation_AnimationCompressionParams_ctor(void* self);
extern "C" void hkaSplineCompressedAnimation_initialize(void* self, const void* anim, const void* trackParams, const void* animParams);

struct hkArray {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;

    hkArray()
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }

    hkArray(int)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

struct TrackCompressionParams {
    uint8_t data[0x20];

    TrackCompressionParams()
    {
        hkaSplineCompressedAnimation_TrackCompressionParams_ctor(this);
    }
};

struct AnimationCompressionParams {
    uint8_t data[0x8];

    AnimationCompressionParams()
    {
        hkaSplineCompressedAnimation_AnimationCompressionParams_ctor(this);
    }
};

struct hkaAnimation {
    void* vftable;
    uint8_t pad8[0x50];

    hkaAnimation(const void* other)
    {
        hkaAnimation_ctor(this, other);
    }
};

struct hkaSplineCompressedAnimation : hkaAnimation {
    hkArray m_58;
    hkArray m_68;
    hkArray m_78;
    hkArray m_88;
    hkArray m_98;

    hkaSplineCompressedAnimation(const void* anim);
};

hkaSplineCompressedAnimation::hkaSplineCompressedAnimation(const void* raw)
    : hkaAnimation(raw)
    , m_58((vftable = &hkaSplineCompressedAnimation_vftable, 0))
    , m_68()
    , m_78()
    , m_88()
    , m_98()
{
    TrackCompressionParams tcp;
    AnimationCompressionParams acp;
    hkaSplineCompressedAnimation_initialize(this, raw, &tcp, &acp);
}
}   // namespace ns_hkaSplineCompressedAnimation_ctor_hkaInterleavedUncompressedAnimation

// @f4 0x141ec7ca0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:55
namespace ns_hkaSplineCompressedAnimation_ctor_TrackCompressionParams {
extern "C" unsigned char hkaSplineCompressedAnimation_vftable[];

struct hkArray {
    void* data;
    int32_t size;
    uint32_t capacityAndFlags;

    void init() {
        data = 0;
        size = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct hkaAnimation {
    void* vptr;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t m_extractedMotion_m_pntr;
    uint64_t m_annotationTracks_m_data;
    uint64_t f30;
    uint64_t f38;
    uint64_t f40;
    uint64_t f48;
    uint64_t f50;
};

struct hkaInterleavedUncompressedAnimation;

struct hkaSplineCompressedAnimation : public hkaAnimation {
    struct TrackCompressionParams;
    struct AnimationCompressionParams;

    hkArray a1;
    hkArray a2;
    hkArray a3;
    hkArray a4;
    hkArray a5;

    hkaSplineCompressedAnimation* ctor(const hkaInterleavedUncompressedAnimation& a, const TrackCompressionParams& b, const AnimationCompressionParams& c);
};

extern "C" void hkaAnimation_ctor(hkaAnimation* self, const hkaAnimation& other);
extern "C" void hkaSplineCompressedAnimation_initialize(hkaSplineCompressedAnimation* self, const hkaInterleavedUncompressedAnimation& a, const hkaSplineCompressedAnimation::TrackCompressionParams& b, const hkaSplineCompressedAnimation::AnimationCompressionParams& c);

struct hkaInterleavedUncompressedAnimation : public hkaAnimation {};

hkaSplineCompressedAnimation* hkaSplineCompressedAnimation::ctor(const hkaInterleavedUncompressedAnimation& raw, const TrackCompressionParams& trackParams, const AnimationCompressionParams& animationParams)
{
    hkaAnimation_ctor(this, raw);
    vptr = hkaSplineCompressedAnimation_vftable;
    a1.init();
    a2.init();
    a3.init();
    a4.init();
    a5.init();
    hkaSplineCompressedAnimation_initialize(this, raw, trackParams, animationParams);
    return this;
}
}   // namespace ns_hkaSplineCompressedAnimation_ctor_TrackCompressionParams

// @f4 0x141ec7e40  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:717
namespace ns_hkaSplineCompressedAnimation_write8 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserveMore(void*, Object*, int);

Object2* hkaSplineCompressedAnimation_write8(unsigned char i, Object* data)
{
    if (data->m8 == (data->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, data, 1);
    }
    Object2* sub = (Object2*)((uint8_t*)data->m0 + (__int64)data->m8);
    sub->m0 = i;
    ++data->m8;
    return sub;
}
}   // namespace ns_hkaSplineCompressedAnimation_write8

// @f4 0x141ec7e90  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:725
namespace ns_hkaSplineCompressedAnimation_write16 {
struct Object {
    uint16_t* data;
    uint32_t size;
};

void hkaSplineCompressedAnimation_writeZeros(int count);

void hkaSplineCompressedAnimation_write16(uint16_t i, Object* buffer)
{
    hkaSplineCompressedAnimation_writeZeros(2);
    int index = buffer->size - 2;
    *(uint16_t*)((char*)buffer->data + index) = i;
}
}   // namespace ns_hkaSplineCompressedAnimation_write16

// @f4 0x141ec7ed0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:738
namespace ns_hkaSplineCompressedAnimation_writeReal {
typedef float hkReal;
typedef unsigned char hkUint8;




class hkaSplineCompressedAnimation {
private:
    static void writeZeros(int n, hkArray<hkUint8, hkContainerHeapAllocator>& data);
    static void writeReal(hkReal f, hkArray<hkUint8, hkContainerHeapAllocator>& data);
};

// src: PC_PDB_2019 0x141ec7ed0
void hkaSplineCompressedAnimation::writeReal(hkReal f, hkArray<hkUint8, hkContainerHeapAllocator>& data) {
    writeZeros(sizeof(hkReal), data);
    *reinterpret_cast<hkReal*>(&data[static_cast<int>(data.getSize() - sizeof(hkReal))]) = f;
}
}   // namespace ns_hkaSplineCompressedAnimation_writeReal

// @f4 0x141ec7f10  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:752
namespace ns_hkaSplineCompressedAnimation_writeZeros {
// Havok 2014.1 hkaSplineCompressedAnimation.h

class hkaSplineCompressedAnimation
{
	private:
		static void writeZeros( int, hkArray< hkUint8 >& );
};

// src: PC_PDB_2019 0x141ec7f10
void hkaSplineCompressedAnimation::writeZeros( int n, hkArray< hkUint8 >& data )
{
	for ( int i = 0; i < n; i++ )
	{
		data.pushBack( 0 );
	}
}
}   // namespace ns_hkaSplineCompressedAnimation_writeZeros

// @f4 0x141ec7f70  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:763
namespace ns_hkaSplineCompressedAnimation_writeAlign {
// Havok 2014.1 hkaSplineCompressedAnimation.h

class hkaSplineCompressedAnimation
{
	public:
		static void writeAlign( int, hkArray< hkUint8 >& );
};

// src: PC_PDB_2019 0x141ec7f70
void hkaSplineCompressedAnimation::writeAlign( int align, hkArray< hkUint8 >& data )
{
	while ( data.getSize() & ( align - 1 ) )
	{
		data.pushBack( 0 );
	}
}
}   // namespace ns_hkaSplineCompressedAnimation_writeAlign

// @f4 0x141ec7fe0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:778
namespace ns_hkaSplineCompressedAnimation_writeAlignQuaternion {
// Havok 2014.1 hkaSplineCompressedAnimation.h

class hkaSplineCompressedAnimation
{
	public:
		struct TrackCompressionParams
		{
			enum RotationQuantization
			{
				POLAR32 = 0,
				THREECOMP40 = 1,
				THREECOMP48 = 2,
				THREECOMP24 = 3,
				STRAIGHT16 = 4,
				UNCOMPRESSED = 5
			};
		};

	private:
		static void writeAlignQuaternion( TrackCompressionParams::RotationQuantization type, hkArray< hkUint8 >& );
};

// byte alignment mask per rotation quantization type (local table of writeAlignQuaternion)
extern "C" const int s_writeAlignQuaternion_mask[];

// src: PC_PDB_2019 0x141ec7fe0
void hkaSplineCompressedAnimation::writeAlignQuaternion( TrackCompressionParams::RotationQuantization type, hkArray< hkUint8 >& data )
{
	while ( data.getSize() & s_writeAlignQuaternion_mask[type] )
	{
		data.pushBack( 0 );
	}
}
}   // namespace ns_hkaSplineCompressedAnimation_writeAlignQuaternion

// @f4 0x141ec8050  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:683
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaSplineCompressedAnimation_writeKnots {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaSplineCompressedAnimation {
    static void write16(hkUint16 v, hkArray<hkUint8, hkContainerHeapAllocator>& out);
    static void write8(hkUint8 v, hkArray<hkUint8, hkContainerHeapAllocator>& out);

public:
    char pad[0x14];
    float m_duration;
    char pad2[0x38 - 0x18];
    int m_numFrames;
    char pad3[0x98 - 0x3c];
    hkArray<hkUint8> m_data;

    void writeKnots(int a, int b, const hkArray<float>& knots);
};

void hkaSplineCompressedAnimation::writeKnots(int a, int p, const hkArray<float>& U) {
    int n = a + p + 1;
    write16((hkUint16)a, m_data);
    write8((hkUint8)p, m_data);
    hkSimdFloat32 dur;
    dur.load<1>(&m_duration);
    hkSimdFloat32 invDur;
    invDur.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(dur);
    hkSimdFloat32 numFrames;
    numFrames.setFromInt32(m_numFrames - 1);
    hkSimdFloat32 scale;
    scale.setMul(numFrames, invDur);
    for (int i = 0; i <= n; ++i) {
        hkSimdFloat32 k;
        k.load<1>(&U[i]);
        k.mul(scale);
        k.add(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        int idx = _mm_cvtsi128_si32(_mm_cvttps_epi32(k.m_real));
        m_data.pushBack((hkUint8)idx);
    }
}
}   // namespace ns_hkaSplineCompressedAnimation_writeKnots
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ec8160  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:526
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkaSplineCompressedAnimation_writeRotation {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkaAnnotationTrack;
class hkaSplineCompressedAnimation : public hkaAnimation {
public:
  int m_numFrames, m_numBlocks, m_maxFramesPerBlock, m_maskAndQuantizationSize;
  float m_blockDuration, m_blockInverseDuration, m_frameDuration;
  hkArray<unsigned> m_blockOffsets, m_floatBlockOffsets, m_transformOffsets,
      m_floatOffsets;
  hkArray<unsigned char> m_data;
  int m_endian;
  struct TrackCompressionParams {
    enum RotationQuantization {
      POLAR32,
      THREECOMP40,
      THREECOMP48,
      THREECOMP24,
      STRAIGHT16,
      UNCOMPRESSED
    };
  };

private:
  void writeRotation(unsigned char mask,
                     TrackCompressionParams::RotationQuantization type,
                     const hkVector4f &mean, int n,
                     const hkArray<hkVector4f> &P);
};
extern void hkaSplineCompressedAnimation_writeAlignQuaternion(int type, void *data);
extern void hkaSplineCompressedAnimation_writeZeros(int n, void *data);
extern void hkaSplineCompressedAnimation_packQuaternion(int type, const hkQuaternionf *in,
                          unsigned char *out);

// src: PC_PDB_2019 0x141ec8160
void hkaSplineCompressedAnimation::writeRotation(
    unsigned char mask, TrackCompressionParams::RotationQuantization type,
    const hkVector4f &mean, int n, const hkArray<hkVector4f> &P) {
  if (mask & 0xf0) {
    hkaSplineCompressedAnimation_writeAlignQuaternion(type, &m_data);
    int size;
    switch (type) {
    case TrackCompressionParams::POLAR32:
      size = 4;
      break;
    case TrackCompressionParams::THREECOMP40:
      size = 5;
      break;
    case TrackCompressionParams::THREECOMP48:
      size = 6;
      break;
    case TrackCompressionParams::THREECOMP24:
      size = 3;
      break;
    case TrackCompressionParams::STRAIGHT16:
      size = 2;
      break;
    case TrackCompressionParams::UNCOMPRESSED:
      size = 16;
      break;
    default:
      size = 0;
      break;
    }
    for (int i = 0; i <= n; ++i) {
      hkQuaternionf q;
      q.m_vec = P[i];
      q.normalize();
      hkaSplineCompressedAnimation_writeZeros(size, &m_data);
      hkaSplineCompressedAnimation_packQuaternion(type, &q,
                    m_data.begin() + (m_data.getSize() - size));
    }
  } else if (mask & 0xf) {
    hkaSplineCompressedAnimation_writeAlignQuaternion(type, &m_data);
    int size;
    switch (type) {
    case TrackCompressionParams::POLAR32:
      size = 4;
      break;
    case TrackCompressionParams::THREECOMP40:
      size = 5;
      break;
    case TrackCompressionParams::THREECOMP48:
      size = 6;
      break;
    case TrackCompressionParams::THREECOMP24:
      size = 3;
      break;
    case TrackCompressionParams::STRAIGHT16:
      size = 2;
      break;
    case TrackCompressionParams::UNCOMPRESSED:
      size = 16;
      break;
    default:
      size = 0;
      break;
    }
    hkQuaternionf q;
    q.m_vec = mean;
    q.normalize();
    hkaSplineCompressedAnimation_writeZeros(size, &m_data);
    hkaSplineCompressedAnimation_packQuaternion(type, &q,
                  m_data.begin() + (m_data.getSize() - size));
  }
}
}   // namespace ns_hkaSplineCompressedAnimation_writeRotation
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ec83b0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:575
namespace ns_hkaSplineCompressedAnimation_writePoints {

class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    struct TrackCompressionParams
    {
        // Enumerator names are guesses (not in symbols); 0 selects the 8-bit packing.
        enum ScalarQuantization
        {
            kQuantize8,
            kQuantize16
        };
    };

private:
    void writePoints(unsigned char mask, TrackCompressionParams::ScalarQuantization type, const hkVector4f& mean,
                     const hkVector4f& minp, const hkVector4f& maxp, int n, hkArray<hkVector4f, hkContainerHeapAllocator>& P);

    static void write8(unsigned char value, hkArray<unsigned char, hkContainerHeapAllocator>& data);
    static void write16(unsigned short value, hkArray<unsigned char, hkContainerHeapAllocator>& data);
    static void writeReal(float value, hkArray<unsigned char, hkContainerHeapAllocator>& data);
    static void writeAlign(int alignment, hkArray<unsigned char, hkContainerHeapAllocator>& data);
    static unsigned char pack8(float minValue, float maxValue, float value);
    static unsigned short pack16(float minValue, float maxValue, float value);

public:
    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
    hkArray<unsigned int, hkContainerHeapAllocator> m_blockOffsets;
    hkArray<unsigned int, hkContainerHeapAllocator> m_floatBlockOffsets;
    hkArray<unsigned int, hkContainerHeapAllocator> m_transformOffsets;
    hkArray<unsigned int, hkContainerHeapAllocator> m_floatOffsets;
    hkArray<unsigned char, hkContainerHeapAllocator> m_data;
    int m_endian;
};

// src: PC_PDB_2019 0x141ec83b0
void hkaSplineCompressedAnimation::writePoints(unsigned char mask, TrackCompressionParams::ScalarQuantization type,
                                               const hkVector4f& mean, const hkVector4f& minp, const hkVector4f& maxp,
                                               int n, hkArray<hkVector4f, hkContainerHeapAllocator>& P)
{
    writeAlign(4, m_data);

    // Ranged components store their bounds; static components store only their mean.
    for (int i = 0; i < 3; i++)
    {
        if (mask & (1 << (i + 4)))
        {
            writeReal(minp(i), m_data);
            writeReal(maxp(i), m_data);
        }
        else if (mask & (1 << i))
        {
            writeReal(mean(i), m_data);
        }
    }

    if (mask & 0xf0)
    {
        for (int point = 0; point <= n; point++)
        {
            for (int i = 0; i < 3; i++)
            {
                if (mask & (1 << (i + 4)))
                {
                    if (type == TrackCompressionParams::kQuantize8)
                    {
                        write8(pack8(minp(i), maxp(i), P[point](i)), m_data);
                    }
                    else
                    {
                        write16(pack16(minp(i), maxp(i), P[point](i)), m_data);
                    }
                }
            }
        }
    }
}
}   // namespace ns_hkaSplineCompressedAnimation_writePoints

// @f4 0x141ec9600  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:404
namespace ns_hkaSplineCompressedAnimation_deinterleaveTransform {
class hkaSplineCompressedAnimation
{
private:
    static void deinterleaveTransform(const hkQsTransformf* xform, int numTracks, int numFrames,
        int offset, int track, hkArray<hkVector4f, hkContainerHeapAllocator>& tOut,
        hkArray<hkVector4f, hkContainerHeapAllocator>& qOut,
        hkArray<hkVector4f, hkContainerHeapAllocator>& sOut);
};

// src: PC_PDB_2019 0x141ec9600
void hkaSplineCompressedAnimation::deinterleaveTransform(
    const hkQsTransformf* xform, int numTracks, int numFrames, int offset, int track,
    hkArray<hkVector4f, hkContainerHeapAllocator>& tOut,
    hkArray<hkVector4f, hkContainerHeapAllocator>& qOut,
    hkArray<hkVector4f, hkContainerHeapAllocator>& sOut)
{
    for (int frame = 0; frame < numFrames; ++frame)
    {
        int index = numTracks * offset + track + frame * numTracks;
        tOut[frame] = xform[index].m_translation;
        tOut[frame].zeroComponent<3>();
        qOut[frame] = xform[index].m_rotation.m_vec;
        sOut[frame] = xform[index].m_scale;
        sOut[frame].zeroComponent<3>();
    }
}
}   // namespace ns_hkaSplineCompressedAnimation_deinterleaveTransform

// @f4 0x141ec96d0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:431
// Copies one track's channel out of interleaved frame data into the x lane of each output vector,
// clearing the other lanes.
void hkaSplineCompressedAnimation_deinterleaveFloat(const float* data, int numTracks, int numFrames, int offset, int track,
                   hkArray<hkVector4f, hkContainerHeapAllocator>& out)
{
    for (int frame = 0; frame < numFrames; frame++)
    {
        hkSimdFloat32 value;
        value.load<1>(&data[(offset + frame) * numTracks + track]);
        out[frame].setZero();
        out[frame].setComponent<0>(value);
    }
}

// @f4 0x141ec9740  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:792
namespace ns_hkaSplineCompressedAnimation_packQuantizationTypes {
// The spline-compressed animation type; the shared headers do not carry it yet.
class hkaSplineCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
        enum ScalarQuantization
        {
            SCALAR_QUANTIZATION_8 = 0
        };

        enum RotationQuantization
        {
            ROTATION_QUANTIZATION_32 = 0
        };
    };

private:
    static unsigned char packQuantizationTypes(TrackCompressionParams::ScalarQuantization translation,
                                               TrackCompressionParams::RotationQuantization rotation,
                                               TrackCompressionParams::ScalarQuantization scale);
};

// src: PC_PDB_2019 0x141ec9740
unsigned char hkaSplineCompressedAnimation::packQuantizationTypes(
    hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization translation,
    hkaSplineCompressedAnimation::TrackCompressionParams::RotationQuantization rotation,
    hkaSplineCompressedAnimation::TrackCompressionParams::ScalarQuantization scale)
{
    return static_cast<unsigned char>((((scale << 4) | rotation) << 2) | translation);
}
}   // namespace ns_hkaSplineCompressedAnimation_packQuantizationTypes

// @f4 0x141ec9760  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:804
namespace ns_hkaSplineCompressedAnimation_packMaskAndQuantizationType {
class hkaSplineCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
        enum ScalarQuantization
        {
            BITS8 = 0,
            BITS16 = 1
        };
    };

    static unsigned char packMaskAndQuantizationType(unsigned char mask, TrackCompressionParams::ScalarQuantization floatQuatization);
};

// Packs a track mask and its float quantization type into one byte:
// the quantization type is shifted up one bit and OR-ed with the mask.
// src: PC_PDB_2019 0x141ec9760
unsigned char hkaSplineCompressedAnimation::packMaskAndQuantizationType(unsigned char mask, TrackCompressionParams::ScalarQuantization floatQuatization)
{
    return (unsigned char)(mask | ((unsigned char)floatQuatization << 1));
}
}   // namespace ns_hkaSplineCompressedAnimation_packMaskAndQuantizationType

// @f4 0x141ec9770  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:843
namespace ns_hkaSplineCompressedAnimation_pack8 {
class hkaSplineCompressedAnimation
{
    static hkUint8 pack8(float minp, float maxp, float val);
};

// src: PC_PDB_2019 0x141ec9770
hkUint8 hkaSplineCompressedAnimation::pack8(float minp, float maxp, float val)
{
    const hkSimdFloat32 low = hkSimdFloat32::fromFloat(minp);
    const hkSimdFloat32 high = hkSimdFloat32::fromFloat(maxp);
    const hkSimdFloat32 value = hkSimdFloat32::fromFloat(val);
    const hkSimdFloat32 normalized = (value - low) / (high - low);
    const hkSimdFloat32 scaled = normalized * hkSimdFloat32::getConstant<HK_QUADREAL_255>();
    int result;
    scaled.storeSaturateInt32(&result);
    return static_cast<hkUint8>(result);
}
}   // namespace ns_hkaSplineCompressedAnimation_pack8

// @f4 0x141ec97e0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:863
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaSplineCompressedAnimation_pack16 {
// hkaSplineCompressedAnimation::pack16  // src: PC_PDB_2019 0x141ec97e0
// Written after the Havok 2014.1.0 SDK (Animation/Animation/Animation/SplineCompressed/hkaSplineCompressedAnimation.h).
// Quantizes val within [minp, maxp] to 16 bits.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/SplineCompressed/hkaSplineCompressedAnimation.h (the member
// this file defines); a private stand-in until include/ has the class
class hkaSplineCompressedAnimation
{
	private:
		static hkUint16 pack16( hkReal minp, hkReal maxp, hkReal val );
};

// src: Havok 2014.1.0 SDK, hkaAnimation.lib (hkaSplineCompressedAnimationCtor.obj): the .cpp is not shipped; the body
// follows its debug build (statement order, calls and variable names)
hkUint16 hkaSplineCompressedAnimation::pack16( hkReal minp, hkReal maxp, hkReal val )
{
	hkSimdReal mi = hkSimdReal::fromFloat( minp );
	hkSimdReal ma = hkSimdReal::fromFloat( maxp );
	hkSimdReal v = hkSimdReal::fromFloat( val );

	hkSimdReal d = ( v - mi ) / ( ma - mi ) * hkSimdReal::fromFloat( 65535.0f );
	hkUint16 i; d.storeSaturateUint16( &i );

	return i;
}
}   // namespace ns_hkaSplineCompressedAnimation_pack16
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ec9860  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:818
void hkaSignedQuaternion_packSignedQuaternion32(void* a, void* b);
void hkaSignedQuaternion_packSignedQuaternion40(void* a, void* b);
void hkaSignedQuaternion_packSignedQuaternion48(void* a, void* b);
void hkaSignedQuaternion_packSignedQuaternion24(void* a, void* b);
void hkaSignedQuaternion_packSignedQuaternion16(void* a, void* b);
void hkaSignedQuaternion_packSignedQuaternion128(void* a, void* b);

void hkaSplineCompressedAnimation_packQuaternion(int kind, void* a, void* b)
{
    switch (kind)
    {
    case 0: hkaSignedQuaternion_packSignedQuaternion32(a, b); break;
    case 1: hkaSignedQuaternion_packSignedQuaternion40(a, b); break;
    case 2: hkaSignedQuaternion_packSignedQuaternion48(a, b); break;
    case 3: hkaSignedQuaternion_packSignedQuaternion24(a, b); break;
    case 4: hkaSignedQuaternion_packSignedQuaternion16(a, b); break;
    case 5: hkaSignedQuaternion_packSignedQuaternion128(a, b); break;
    }
}

// @f4 0x141ec98f0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:916
void hkaSignedQuaternion_handleEndianSignedQuaternion32(void* arg);
void hkaSignedQuaternion_handleEndianSignedQuaternion40(void* arg);
void hkaSignedQuaternion_handleEndianSignedQuaternion48(void* arg);
void hkaSignedQuaternion_handleEndianSignedQuaternion24(void* arg);
void hkaSignedQuaternion_handleEndianSignedQuaternion16(void* arg);
void hkaSignedQuaternion_handleEndianSignedQuaternion128(void* arg);

void hkaSplineCompressedAnimation_handleEndianQuaternion(int index, void* arg)
{
    switch (index)
    {
    case 0: hkaSignedQuaternion_handleEndianSignedQuaternion32(arg); break;
    case 1: hkaSignedQuaternion_handleEndianSignedQuaternion40(arg); break;
    case 2: hkaSignedQuaternion_handleEndianSignedQuaternion48(arg); break;
    case 3: hkaSignedQuaternion_handleEndianSignedQuaternion24(arg); break;
    case 4: hkaSignedQuaternion_handleEndianSignedQuaternion16(arg); break;
    case 5: hkaSignedQuaternion_handleEndianSignedQuaternion128(arg); break;
    }
}

// @f4 0x141ec9960  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:451
namespace ns_hkaSplineCompressedAnimation_isStatic {

__forceinline __m128 quadFabs(__m128 v)
{
    return _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
}

class hkaSplineCompressedAnimation
{
private:
    static unsigned char isStatic(const hkVector4f& mean, const hkVector4f& minp, const hkVector4f& maxp, float tol, const hkVector4f& I);
};

unsigned char hkaSplineCompressedAnimation::isStatic(const hkVector4f& mean, const hkVector4f& minp, const hkVector4f& maxp, float tol, const hkVector4f& I)
{
    __m128 t = _mm_set1_ps(tol);
    __m128 dI = quadFabs(_mm_sub_ps(mean.m_quad, I.m_quad));
    __m128 dMin = quadFabs(_mm_sub_ps(mean.m_quad, minp.m_quad));
    __m128 dMax = quadFabs(_mm_sub_ps(mean.m_quad, maxp.m_quad));
    int staticMask = _mm_movemask_ps(_mm_and_ps(_mm_cmple_ps(dMin, t), _mm_cmple_ps(dMax, t)));
    int nonIdentityMask = _mm_movemask_ps(_mm_cmplt_ps(t, dI));
    unsigned char mask = 0;
    for (int i = 0; i < 4; i++)
    {
        if (staticMask & (1 << i))
        {
            if (nonIdentityMask & (1 << i))
                mask |= (unsigned char)(1 << i);
        }
        else
        {
            mask |= (unsigned char)(1 << (i + 4));
        }
    }
    return mask;
}
}   // namespace ns_hkaSplineCompressedAnimation_isStatic

// @f4 0x141ec9a10  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:626
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaSplineCompressedAnimation_getMean {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaSplineCompressedAnimation
{
    static hkVector4f getMean(const hkArray<hkVector4f>& P);
};

// src: PC_PDB_2019 0x141ec9a10
hkVector4f hkaSplineCompressedAnimation::getMean(const hkArray<hkVector4f>& P)
{
    const int count = P.getSize();
    hkVector4f mean = P[0];
    for (int i = 1; i < count; ++i)
        mean.add(P[i]);
    mean.mul(hkSimdFloat32::fromInt32(count).reciprocal());
    return mean;
}
}   // namespace ns_hkaSplineCompressedAnimation_getMean
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ec9a80  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:646
namespace ns_hkaSplineCompressedAnimation_getMin {




class hkaSplineCompressedAnimation {
private:
    static hkVector4f getMax(const hkArray<hkVector4f, hkContainerHeapAllocator>& P);
};

// src: PC_PDB_2019 0x141ec9a80
hkVector4f hkaSplineCompressedAnimation::getMax(const hkArray<hkVector4f, hkContainerHeapAllocator>& P) {
    hkVector4f r = P[0];
    for (int i = 1; i < P.getSize(); i++) {
        r.setMin(r, P[i]);
    }
    return r;
}
}   // namespace ns_hkaSplineCompressedAnimation_getMin

// @f4 0x141ec9ac0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:663
namespace ns_hkaSplineCompressedAnimation_getMax {




class hkaSplineCompressedAnimation {
private:
    static hkVector4f getMax(const hkArray<hkVector4f, hkContainerHeapAllocator>& P);
};

// getMax in the 2019 symbols; that name is currently bound to 0x141ec9a80, so the placeholder is kept until it is rebound.
hkVector4f hkaSplineCompressedAnimation::getMax(const hkArray<hkVector4f, hkContainerHeapAllocator>& P) {
    hkVector4f r = P[0];
    for (int i = 1; i < P.getSize(); i++) {
        r.setMax(r, P[i]);
    }
    return r;
}
}   // namespace ns_hkaSplineCompressedAnimation_getMax

// @f4 0x141ec9b00  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:934
void hkaSplineCompressedAnimation_handleEndianScalar(uint8_t, uint32_t, uint8_t * *);
void hkaSplineCompressedAnimation_handleEndianRotation(uint8_t, uint32_t, uint8_t * *);

void hkaSplineCompressedAnimation_handleEndian(uint8_t *self)
{
    if (((fields::hkaSplineCompressedAnimation *)self)->m_endian != 0) {
        for (int i = 0; i < ((fields::hkaSplineCompressedAnimation *)self)->m_numBlocks; i++) {
            uint8_t *p = (*(uint32_t * *)&((fields::hkaSplineCompressedAnimation *)self)->m_blockOffsets_m_data)[i] + *(uint8_t * *)&((fields::hkaSplineCompressedAnimation *)self)->m_data_m_data;
            uint8_t *out = p + ((fields::hkaSplineCompressedAnimation *)self)->m_maskAndQuantizationSize;
            for (int j = 0; j < ((fields::hkaSplineCompressedAnimation *)self)->m_numberOfTransformTracks; j++) {
                uint8_t b = *p++;
                hkaSplineCompressedAnimation_handleEndianScalar(*p++, b & 3, &out);
                hkaSplineCompressedAnimation_handleEndianRotation(*p++, b >> 2 & 0xf, &out);
                hkaSplineCompressedAnimation_handleEndianScalar(*p++, b >> 6, &out);
            }
            for (int j = 0; j < ((fields::hkaSplineCompressedAnimation *)self)->m_numberOfFloatTracks; j++) {
                uint8_t b = *p++;
                hkaSplineCompressedAnimation_handleEndianScalar(b & 0xf9, b >> 1 & 3, &out);
            }
        }
        *(uint32_t *)&((fields::hkaSplineCompressedAnimation *)self)->m_endian = 0;
    }
}

// @f4 0x141ec9c40  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:882
namespace ns_hkaSplineCompressedAnimation_reverseEndian {
namespace hkAlgorithm { template <class T> inline void swap(T& a, T& b) { T t = a; a = b; b = t; } }
class hkaSplineCompressedAnimation {
    static void reverseEndian(int bytes, unsigned char*& dataInOut);
};

// src: PC_PDB_2019 0x141ec9c40
void hkaSplineCompressedAnimation::reverseEndian(int bytes, unsigned char*& dataInOut) {
    if (bytes == 1) {
    } else if (bytes == 2) {
        hkAlgorithm::swap(dataInOut[0], dataInOut[1]);
    } else if (bytes == 4) {
        hkAlgorithm::swap(dataInOut[0], dataInOut[3]);
        hkAlgorithm::swap(dataInOut[1], dataInOut[2]);
    } else if (bytes == 8) {
        hkAlgorithm::swap(dataInOut[0], dataInOut[7]);
        hkAlgorithm::swap(dataInOut[1], dataInOut[6]);
        hkAlgorithm::swap(dataInOut[2], dataInOut[5]);
        hkAlgorithm::swap(dataInOut[3], dataInOut[4]);
    }
    dataInOut += bytes;
}
}   // namespace ns_hkaSplineCompressedAnimation_reverseEndian

// @f4 0x141ec9cf0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:990
int hkaSplineCompressedAnimation_handleEndianKnots(uint8_t flag, void* arg);
void hkaSplineCompressedAnimation_handleEndianScalarControlPoints(uint8_t flag, int value, int count, void* out);

void hkaSplineCompressedAnimation_handleEndianScalar(uint8_t flag, int count, uint64_t* out)
{
    if (!flag)
        return;

    int value = hkaSplineCompressedAnimation_handleEndianKnots(flag, out);
    hkaSplineCompressedAnimation_handleEndianScalarControlPoints(flag, value, count, out);

    *out = (*out + 3) & ~(uint64_t)3;
}

// @f4 0x141ec9d50  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:1009
int hkaSplineCompressedAnimation_handleEndianKnots(uint8_t flag, void* arg);
void hkaSplineCompressedAnimation_handleEndianRotationControlPoints(uint8_t flag, int value, int count, void* out);

void hkaSplineCompressedAnimation_handleEndianRotation(uint8_t flag, int count, uint64_t* out)
{
    if (!flag)
        return;

    int value = hkaSplineCompressedAnimation_handleEndianKnots(flag, out);
    hkaSplineCompressedAnimation_handleEndianRotationControlPoints(flag, value, count, out);

    *out = (*out + 3) & ~(uint64_t)3;
}

// @f4 0x141ec9db0  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:1028
namespace ns_hkaSplineCompressedAnimation_handleEndianKnots {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    unsigned short m0; // +0x0
    unsigned char m2; // +0x2
    unsigned char m3; // +0x3
};

void hkaSplineCompressedAnimation_reverseEndian(int, void*);

int hkaSplineCompressedAnimation_handleEndianKnots(unsigned char mask, Object* dataInOut)
{
    if ((mask & 0xf0) != 0)
    {
        hkaSplineCompressedAnimation_reverseEndian(2, dataInOut);
        int value = ((Object2*)((uint8_t*)dataInOut->m0 - 0x2))->m0;
        dataInOut->m0 = (Object2*)((uint8_t*)(&((Object2*)((uint8_t*)dataInOut->m0 - 0x2))->m3) + ((__int64)(((((Object2*)((uint8_t*)dataInOut->m0 - 0x2))->m2) + 2) + (((Object2*)((uint8_t*)dataInOut->m0 - 0x2))->m0))));
        return value;
    }
    return -1;
}
}   // namespace ns_hkaSplineCompressedAnimation_handleEndianKnots

// @f4 0x141ec9e00  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:1063
// src: PC_PDB_2019 0x141ec9e00
class hkaSplineCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
        // src: Reasoned names for the one-byte and two-byte quantization formats.
        enum ScalarQuantization
        {
            BITS8,
            BITS16
        };
    };

private:
    // src: PC_PDB_2019 0x141ec9c40
    static void reverseEndian(int size, unsigned char*& dataInOut);
    static void handleEndianScalarControlPoints(
        unsigned char mask, int n, TrackCompressionParams::ScalarQuantization type, unsigned char*& dataInOut);
};

// src: PC_PDB_2019 0x141ec9e00
void hkaSplineCompressedAnimation::handleEndianScalarControlPoints(
    unsigned char mask, int n, TrackCompressionParams::ScalarQuantization type, unsigned char*& dataInOut)
{
    if (mask == 0)
        return;

    dataInOut = reinterpret_cast<unsigned char*>((reinterpret_cast<uintptr_t>(dataInOut) + 3) & ~uintptr_t(3));

    int splineChannelCount = 0;
    for (int channel = 0; channel < 3; ++channel)
    {
        if (mask & (1 << (channel + 4)))
        {
            reverseEndian(4, dataInOut);
            reverseEndian(4, dataInOut);
            ++splineChannelCount;
        }
        else if (mask & (1 << channel))
        {
            reverseEndian(4, dataInOut);
        }
    }

    if (splineChannelCount != 0)
    {
        const int controlPointSize = type == TrackCompressionParams::BITS8 ? 1 : 2;
        for (int point = 0; point <= n; ++point)
        {
            for (int channel = 0; channel < splineChannelCount; ++channel)
                reverseEndian(controlPointSize, dataInOut);
        }
    }
}

// @f4 0x141ec9f00  Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor.cpp:1119
namespace ns_hkaSplineCompressedAnimation_handleEndianRotationControlPoints {
enum RotationQuantization {
    RQ_POLAR_BITS8,
    RQ_POLAR_BITS16,
    RQ_SINGLE_FLOAT,
    RQ_DOUBLE_FLOAT,
    RQ_QUATERNION8,
    RQ_QUATERNION16
};

static inline void KeepCase(int) {}

void hkaSplineCompressedAnimation_handleEndianQuaternion(RotationQuantization quantization, uint8_t* data);

void hkaSplineCompressedAnimation_handleEndianRotationControlPoints(uint8_t mask, int n, RotationQuantization type, uint8_t*& dataInOut)
{
    if (mask == 0)
        return;

    switch (type) {
    case RQ_QUATERNION8:
    case RQ_SINGLE_FLOAT:
        (&dataInOut)[0] = reinterpret_cast<uint8_t*>((reinterpret_cast<uintptr_t>(dataInOut) + 1) & ~static_cast<uintptr_t>(1));
        break;
    case RQ_POLAR_BITS8:
    case RQ_QUATERNION16:
        (&dataInOut)[0] = reinterpret_cast<uint8_t*>((reinterpret_cast<uintptr_t>(dataInOut) + 3) & ~static_cast<uintptr_t>(3));
        break;
    case RQ_POLAR_BITS16:
        KeepCase(1);
        break;
    case RQ_DOUBLE_FLOAT:
        KeepCase(3);
        break;
    default:
        KeepCase(-1);
        break;
    }

    if ((mask & 0xf0) != 0) {
        if (n >= 0) {
            for (int index = 0; index <= n; ++index) {
                hkaSplineCompressedAnimation_handleEndianQuaternion(type, dataInOut);
                int advance;
                switch (type) {
                case RQ_POLAR_BITS8: advance = 4; break;
                case RQ_POLAR_BITS16: advance = 5; break;
                case RQ_SINGLE_FLOAT: advance = 6; break;
                case RQ_DOUBLE_FLOAT: advance = 3; break;
                case RQ_QUATERNION8: advance = 2; break;
                case RQ_QUATERNION16: advance = 16; break;
                default: advance = 0; break;
                }
                dataInOut += advance;
            }
        }
    } else {
        hkaSplineCompressedAnimation_handleEndianQuaternion(type, dataInOut);
        int advance;
        switch (type) {
        case RQ_POLAR_BITS8: advance = 4; break;
        case RQ_POLAR_BITS16: advance = 5; break;
        case RQ_SINGLE_FLOAT: advance = 6; break;
        case RQ_DOUBLE_FLOAT: advance = 3; break;
        case RQ_QUATERNION8: advance = 2; break;
        case RQ_QUATERNION16: advance = 16; break;
        default: advance = 0; break;
        }
        dataInOut += advance;
    }
}
}   // namespace ns_hkaSplineCompressedAnimation_handleEndianRotationControlPoints

// @f4 0x141eca260  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_float_hkContainerHeapAllocator_ctor_hkaSplineCompressedAnimationCtor {
class LocalObject;

// The heap every buffer's block comes from.
class Allocator;

extern LocalObject hkContainerHeapAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(hkMemoryAllocator& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.bufAlloc(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray* hkArray_float_hkContainerHeapAllocator_ctor(ItemArray* array, int n)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray::kNotOwned);
    int size = n;
    uint32_t* block = n != 0
        ? ItemArray::Allocate(*reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc)), n)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = n != 0 ? n : static_cast<int>(ItemArray::kNotOwned);
    return array;
}
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_ctor_hkaSplineCompressedAnimationCtor

// @f4 0x141eca370  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkaSplineCompressedAnimation {
// src: PC_PDB_2019 0x141eca370
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Elem
{
	char m_pad[28];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141eca370
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_dtor_hkaSplineCompressedAnimation

// @f4 0x141eca3e0
namespace ns_hkaSplineCompressedAnimation_PerTrackCompressionParams_dtor {
class LocalObject;

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

struct Block {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct PerTrackCompressionParams {
    Block blocks[3];
};

extern LocalObject hkContainerHeapAllocator_s_alloc;

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

static inline void ClearBlock(Block* block, uint32_t itemSize)
{
    uint32_t capacity = block->capacity;
    block->size = 0;
    if ((int)capacity >= 0)
        Allocator()->bufFree(block->data, (capacity & 0x3fffffff) * itemSize);
    block->data = 0;
    block->capacity = 0x80000000;
}

void hkaSplineCompressedAnimation_PerTrackCompressionParams_dtor(PerTrackCompressionParams* array)
{
    ClearBlock(&array->blocks[2], 4);
    ClearBlock(&array->blocks[1], 4);
    ClearBlock(&array->blocks[0], 28);
}
}   // namespace ns_hkaSplineCompressedAnimation_PerTrackCompressionParams_dtor

// @f4 0x141eca4c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkaSplineCompressedAnimation {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.


namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkaSplineCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
    public:
        int unk00;
        int unk04;
        int unk08;
        int unk0C;
        int unk10;
        int unk14;
        int unk18;
    };
};

// src: PC_PDB_2019 0x141eca4c0
template <>
void hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkaSplineCompressedAnimation::TrackCompressionParams>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkaSplineCompressedAnimation

// @f4 0x141eca520  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkaSplineCompressedAnimation_TrackCompressionParams_pushBack {
struct TrackCompressionParams
{
    uint32_t m_rotationTolerance;
    uint32_t m_translationTolerance;
    uint32_t m_scaleTolerance;
    uint32_t m_floatingTolerance;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct EntryArray
{
    TrackCompressionParams* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, EntryArray* array, int itemSize);

void hkArrayBase_hkaSplineCompressedAnimation_TrackCompressionParams_pushBack(EntryArray* array, void* alloc, const TrackCompressionParams* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x1c);

    TrackCompressionParams* slot = &array->data[array->size];
    if (slot != 0)
        *slot = *t;

    ++array->size;
}
}   // namespace ns_hkArrayBase_hkaSplineCompressedAnimation_TrackCompressionParams_pushBack

// @f4 0x141eca610  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkaSplineCompressedAnimation {
// src: PC_PDB_2019 0x141eca610
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Elem
{
	char m_pad[28];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141eca610
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hkaSplineCompressedAnimation

// @f4 0x141eca680  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkaSplineCompressedAnimation {
struct EntryArray;
class LocalObject;

struct TrackCompressionParams
{
    uint32_t m_rotationTolerance;
    uint32_t m_translationTolerance;
    uint32_t m_scaleTolerance;
    uint32_t m_floatingTolerance;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct LocalEntryArray
{
    TrackCompressionParams* data;
    int32_t size;
    uint32_t capacityBits;
};

extern LocalObject hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,EntryArray*,int);

void hkArray_pushBack_hkaSplineCompressedAnimation(LocalEntryArray* array, const TrackCompressionParams* e)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (EntryArray*)array, 0x1c);

    TrackCompressionParams* slot = array->data + array->size;
    if (slot != 0)
        *slot = *e;

    array->size++;
}
}   // namespace ns_hkArray_pushBack_hkaSplineCompressedAnimation
