// Functions of Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>
#include <new>
#include "types/hkaAnimatedReferenceFrame.h"
#include "types/hkaAnimation.h"

// @f4 0x141fa8040  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:567
namespace ns_hkaQuantizedAnimation_TrackCompressionParams_ctor {
struct TrackCompressionParams;

struct TrackCompressionParams
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
};


TrackCompressionParams* hkaQuantizedAnimation_TrackCompressionParams_ctor(TrackCompressionParams* apArg1)
{
    apArg1->mc = 0x38d1b717;
    apArg1->m8 = 0x38d1b717;
    apArg1->m4 = 0x38d1b717;
    apArg1->m0 = 0x38d1b717;
    return apArg1;
}
}   // namespace ns_hkaQuantizedAnimation_TrackCompressionParams_ctor

// @f4 0x141fa8650  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:73
namespace ns_hkaQuantizedAnimation_dtor {
extern "C" {
extern const unsigned char hkaQuantizedAnimation_vftable[];
extern void hkaAnimation_dtor(void* object);
}

// The container allocator's vtable: slot 4 frees a block.
struct AllocatorVtable {
    void (*slot0)(void*);
    void (*slot1)(void*);
    void (*slot2)(void*);
    void (*slot3)(void*);
    void (*freeBlock)(void* allocator, void* block, unsigned int byteCount);
};

struct AllocatorObject {
    AllocatorVtable* vtable;
};

extern "C" AllocatorObject hkContainerHeapAllocator_s_alloc;

union CapacityAndFlags {
    int volatile read;
    int write;
};

struct hkArray {
    void* data;
    unsigned int size;
    CapacityAndFlags capacityAndFlags;
};

class hkaSkeleton;
struct hkaQuantizedAnimation {
    const unsigned char* volatile vftable;
    unsigned char reserved[0x30];
    hkArray m_data;
    unsigned int m_endian;
    const hkaSkeleton* m_skeleton;
};

void hkaQuantizedAnimation_dtor(hkaQuantizedAnimation* object)
{
    object->vftable = hkaQuantizedAnimation_vftable;
    int capacityAndFlags = object->m_data.capacityAndFlags.read;
    object->m_data.size = 0;
    if (capacityAndFlags >= 0)
    {
        unsigned int byteCount = (unsigned int)(capacityAndFlags & 0x3FFFFFFF);
        hkContainerHeapAllocator_s_alloc.vtable->freeBlock(&hkContainerHeapAllocator_s_alloc, object->m_data.data, byteCount);
    }
    object->m_data.data = nullptr;
    object->m_data.capacityAndFlags.write = (int)0x80000000u;
    hkaAnimation_dtor(object);
}
}   // namespace ns_hkaQuantizedAnimation_dtor

// @f4 0x141fa86c0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:907
namespace ns_hkaQuantizedAnimation_getSizeInBytes {
class hkaSkeleton;



class hkaQuantizedAnimation : public hkaAnimation
{
public:
    virtual int getSizeInBytes() const;

    hkArray<unsigned char> m_data;
    unsigned int m_endian;
    const hkaSkeleton* m_skeleton;
};

// Size of the object plus its quantized data block.
// src: PC_PDB_2019 0x141fa86c0
int hkaQuantizedAnimation::getSizeInBytes() const
{
    return (int)(sizeof(hkaQuantizedAnimation) + (unsigned int)m_data.getSize());
}
}   // namespace ns_hkaQuantizedAnimation_getSizeInBytes

// @f4 0x141fa86d0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:781
namespace ns_hkaQuantizedAnimation_handleEndian {
// src: PC_PDB_2019 0x141fa86d0

class hkaQuantizedAnimation
{
public:
    struct QuantizedAnimationHeader
    {
        unsigned short m_numTransformTracks;      // 0x00
        unsigned short m_numFloatTracks;          // 0x02
        unsigned short m_numRotationTracks;       // 0x04
        unsigned short m_numTranslationTracks;    // 0x06
        unsigned int   m_version;                 // 0x08
        unsigned short m_staticRotationCount;     // 0x0c
        unsigned short m_staticTranslationCount;  // 0x0e
        unsigned short m_staticScaleCount;        // 0x10
        unsigned short m_staticFloatCount;        // 0x12
        unsigned short m_rotationOffset;          // 0x14
        unsigned short m_translationOffset;       // 0x16
        unsigned short m_scaleOffset;             // 0x18
        unsigned short m_floatOffset;             // 0x1a
        unsigned short m_sampleTimesOffset;       // 0x1c
        unsigned short m_staticRotationOffset;    // 0x1e
        unsigned short m_staticTranslationOffset; // 0x20
        unsigned short m_staticScaleOffset;       // 0x22
        unsigned short m_staticFloatOffset;       // 0x24
        unsigned short m_dynamicOffset;           // 0x26

        void swizzleEndian();
    };

private:
    static void swizzleEndian16(void* data, int count);
    static void swizzleEndian32(void* data, int count);

    char m_base[0x38];
    unsigned char* m_data;
    unsigned int m_size;
    unsigned int m_capacity;
    unsigned int m_endian;
    void* m_skeleton;

    void handleEndian();
};

void hkaQuantizedAnimation::handleEndian()
{
    if ( m_endian )
    {
        reinterpret_cast<QuantizedAnimationHeader*>( m_data )->swizzleEndian();
        unsigned char* data = m_data;

        swizzleEndian16( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticRotationOffset,
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticRotationCount +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticTranslationCount +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleCount +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticFloatCount );

        swizzleEndian16( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticTranslationOffset,
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_translationOffset +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_floatOffset );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleOffset,
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticRotationCount +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleCount );

        swizzleEndian16( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleOffset +
            4 * reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticRotationCount +
            4 * reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleCount,
            3 * reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticTranslationCount );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleOffset +
            ( ( (intptr_t)( 6 * reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticTranslationCount +
                  4 * ( reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticRotationCount +
                        reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticScaleCount ) ) + 15 ) & ~15 ),
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticFloatCount );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticFloatOffset,
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_staticFloatOffset +
            ( ( (intptr_t)( 4 * ( reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset +
                      reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset ) ) + 15 ) & ~15 ),
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_floatOffset );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_dynamicOffset,
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset +
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset );

        swizzleEndian32( data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_dynamicOffset +
            ( ( (intptr_t)( 4 * ( reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset +
                      reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset ) ) + 15 ) & ~15 ),
            reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_floatOffset );

        for ( int i = 0; i < reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_numTranslationTracks; i++ )
        {
            swizzleEndian16( m_data + reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_numTransformTracks +
                reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_sampleTimesOffset * i,
                3 * reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_translationOffset +
                reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_floatOffset +
                reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_scaleOffset +
                reinterpret_cast<QuantizedAnimationHeader*>( m_data )->m_rotationOffset );
        }

        m_endian = 0;
    }
}
}   // namespace ns_hkaQuantizedAnimation_handleEndian

// @f4 0x141fa88f0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:866
namespace ns_hkaQuantizedAnimation_swizzleEndian16 {
struct hkaQuantizedAnimation
{
    static void swizzleEndian16(void* valInOut, int n);
};

// src: PC_PDB_2019 0x141fa88f0
template <class T> inline void swapValues(T& a, T& b) { T t = b; b = a; a = t; }
void hkaQuantizedAnimation::swizzleEndian16(void* valInOut, int n)
{
    uint8_t* p = (uint8_t*)valInOut;
    for (int i = 0; i < n; ++i)
        swapValues(p[i * 2 + 1], p[i * 2]);
}
}   // namespace ns_hkaQuantizedAnimation_swizzleEndian16

// @f4 0x141fa8930  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:877
namespace ns_hkaQuantizedAnimation_swizzleEndian32 {
class hkaQuantizedAnimation
{
    static void swizzleEndian32(void* data, int numWords);
};

// src: PC_PDB_2019 0x141fa8930
void hkaQuantizedAnimation::swizzleEndian32(void* valInOut, int n)
{
    unsigned char* bytes = static_cast<unsigned char*>(valInOut);
    ptrdiff_t remaining = n;
    if (remaining > 0)
    {
        do
        {
            hkMath::swap(bytes[0], bytes[3]);
            hkMath::swap(bytes[1], bytes[2]);
            bytes += sizeof(unsigned int);
        } while (--remaining != 0);
    }
}
}   // namespace ns_hkaQuantizedAnimation_swizzleEndian32

// @f4 0x141fa8970  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:764
#pragma push_macro("class_hk")
// addr: 0x141fa8970
// src: public Havok Physics names (callee symbol hkaQuantizedAnimation::swizzleEndian16)

#define class_hk class

class_hk hkaQuantizedAnimation
{
private:
    static void __cdecl swizzleEndian16(void* valInOut, int n);
    friend void hkaQuantizedAnimation_QuantizedAnimationHeader_swizzleEndian(void* self);
};

void hkaQuantizedAnimation_QuantizedAnimationHeader_swizzleEndian(void* self)
{
    hkaQuantizedAnimation::swizzleEndian16(self, 0x14);

    uint8_t* rbx = static_cast<uint8_t*>(self);
    uint8_t& x10 = rbx[0xa];
    uint8_t& x8 = rbx[8];
    uint8_t a = x10;
    uint8_t d = x8;
    x8 = a;
    x10 = d;

    uint8_t& x11 = rbx[0xb];
    uint8_t& x9 = rbx[9];
    a = x11;
    d = x9;
    x9 = a;
    x11 = d;
}
#pragma pop_macro("class_hk")

// @f4 0x141fa89b0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:78
namespace ns_hkaQuantizedAnimationBuilder_ctor {
struct hkaQuantizedAnimation;
struct hkaQuantizedAnimationBuilder;

struct hkaQuantizedAnimation
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x27];
    unsigned char m38; // +0x38
    uint8_t pad39[0xf];
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    unsigned char m50; // +0x50
};

struct hkaQuantizedAnimationBuilder
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};


hkaQuantizedAnimationBuilder* hkaQuantizedAnimationBuilder_ctor(hkaQuantizedAnimationBuilder* apArg1, hkaQuantizedAnimation& anim)
{
    apArg1->m0 = &anim.m38;
    apArg1->m8 = &anim.m48;
    apArg1->m10 = &anim.m50;
    apArg1->m18 = &anim.m10;
    return apArg1;
}
}   // namespace ns_hkaQuantizedAnimationBuilder_ctor

// @f4 0x141fa9a60  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:420
namespace ns_hkaQuantizedAnimationBuilder_getRange_Range {

class hkaQuantizedAnimationBuilder {
public:
    struct Range {
        hkSimdFloat32 m_minimum; // +0x00
        hkSimdFloat32 m_span;    // +0x10
    };

    static void getRange(hkSimdFloat32& minimumOut, hkSimdFloat32& spanOut,
                         const float* base, int stride, int n);

    static void getRange(Range& rangeOut, const float* base, int stride, int n);
};

// src: PC_PDB_2019 0x141fa9a60
void hkaQuantizedAnimationBuilder::getRange(Range& rangeOut, const float* base, int stride, int n) {
    getRange(rangeOut.m_minimum, rangeOut.m_span, base, stride, n);
}
}   // namespace ns_hkaQuantizedAnimationBuilder_getRange_Range

// @f4 0x141fa9a90  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:425
namespace ns_hkaQuantizedAnimationBuilder_getRange_hkSimdFloat32 {
// src: PC_PDB_2019 0x141fa9a90
extern __m128 g_vectorfConstants_33_m128_f32_0; // ( FLT_MAX x4)
extern __m128 g_vectorfConstants_38_m128_f32_0; // (-FLT_MAX x4)


class hkaQuantizedAnimationBuilder
{
public:
    static void getRange(hkSimdFloat32& minimumOut, hkSimdFloat32& spanOut, const float* base, int stride, int n);
};

void hkaQuantizedAnimationBuilder::getRange(hkSimdFloat32& minimumOut, hkSimdFloat32& spanOut, const float* base, int stride, int n)
{
    __m128 minimum = g_vectorfConstants_33_m128_f32_0;
    __m128 maximum = g_vectorfConstants_38_m128_f32_0;
    for (int i = 0; i < n; i++)
    {
        __m128 v = _mm_load_ss(base);
        v = _mm_shuffle_ps(v, v, 0);
        minimum = _mm_min_ps(v, minimum);
        maximum = _mm_max_ps(v, maximum);
        base += stride;
    }
    minimumOut.m_real = minimum;
    spanOut.m_real = _mm_sub_ps(maximum, minimum);
}
}   // namespace ns_hkaQuantizedAnimationBuilder_getRange_hkSimdFloat32

// @f4 0x141fa9af0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:451
namespace ns_hkaQuantizedAnimationBuilder_identifyScalarElements {
class hkaQuantizedAnimationBuilder
{
public:
	struct Range
	{
		hkSimdFloat32 m_minimum;
		hkSimdFloat32 m_span;
	};
	struct StaticScalar
	{
		hkSimdFloat32 m_value;
		hkUint16 m_element;
	};
	struct DynamicScalar
	{
		hkSimdFloat32 m_minimum;
		hkSimdFloat32 m_span;
		hkUint16 m_track;
		hkUint16 m_element;
	};

	static void identifyScalarElements(hkUint16 trackElement, hkUint16 boneElement, const Range* rangeBase,
		const float* referenceBase, float tol, hkArray<StaticScalar, hkContainerHeapAllocator>& staticElementsOut,
		hkArray<DynamicScalar, hkContainerHeapAllocator>& dynamicElementsOut);
};

// src: PC_PDB_2019 0x141fa9af0
void hkaQuantizedAnimationBuilder::identifyScalarElements(hkUint16 trackElement, hkUint16 boneElement,
	const Range* rangeBase, const float* referenceBase, float tol,
	hkArray<StaticScalar, hkContainerHeapAllocator>& staticElementsOut,
	hkArray<DynamicScalar, hkContainerHeapAllocator>& dynamicElementsOut)
{
	const Range& range = rangeBase[trackElement];
	hkSimdFloat32 reference;
	if (referenceBase)
		reference.load<1>(&referenceBase[boneElement]);
	else
		reference.setZero();
	hkSimdFloat32 tolerance;
	tolerance.setFromFloat(tol);

	if (range.m_span <= tolerance + tolerance)
	{
		if (!referenceBase || range.m_minimum < reference - tolerance ||
			range.m_minimum + range.m_span > reference + tolerance)
		{
			StaticScalar s;
			s.m_value.setAddMul(range.m_minimum, range.m_span, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
			s.m_element = boneElement;
			staticElementsOut.pushBack(s);
		}
	}
	else
	{
		DynamicScalar d;
		d.m_minimum = range.m_minimum;
		d.m_span = range.m_span;
		d.m_element = boneElement;
		d.m_track = trackElement;
		dynamicElementsOut.pushBack(d);
	}
}
}   // namespace ns_hkaQuantizedAnimationBuilder_identifyScalarElements

// @f4 0x141fa9ef0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:736
void hkaQuantizedAnimationBuilder_align_uint(uint32_t *numInOut,int size)
{
  *numInOut = size + -1 + *numInOut & ~(size - 1U);
  return;
}

// @f4 0x141fa9f10  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:742
// Havok 2014.1 hkaQuantizedAnimation.h
class hkaQuantizedAnimationBuilder
{
	public:
		void align( const int size );

		hkArray< hkUint8 >& m_data;
};

// src: PC_PDB_2019 0x141fa9f10
void hkaQuantizedAnimationBuilder::align( const int size )
{
	const int newSize = ( m_data.getSize() + size - 1 ) & ~( size - 1 );
	for ( int i = m_data.getSize(); i < newSize; i++ )
	{
		m_data.pushBack( 0 );
	}
}

// @f4 0x141fa9fa0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:572
namespace ns_hkaQuantizedAnimationBuilder_appendData_int {
class hkaSkeleton;

// src: PC_PDB_2019 0x141fa9fa0
class hkaAnimation
{
public:
    enum AnimationType : int;
};

// src: PC_PDB_2019 0x141fa9fa0
class hkaQuantizedAnimationBuilder
{
public:
    void align(int size);
    void appendData(const void* data, int size);

private:
    hkArray<unsigned char, hkContainerHeapAllocator>& m_data;
    unsigned int& m_endian;
    const hkaSkeleton*& m_skeleton;
    hkEnum<hkaAnimation::AnimationType, int>& m_type;
};

void hkString_memCpy(void* destination, const void* source, int size);

// src: PC_PDB_2019 0x141fa9fa0
void hkaQuantizedAnimationBuilder::appendData(const void* data, int size)
{
    align(size);
    m_data.setSize(m_data.getSize() + size);
    hkString_memCpy(m_data.end() - size, data, size);
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendData_int

// @f4 0x141faa030  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:753
void hkaQuantizedAnimationBuilder_appendData_int(void*, void*, int);

void hkaQuantizedAnimationBuilder_appendData_ushort(void* apArg1, void* apArg2)
{
    hkaQuantizedAnimationBuilder_appendData_int(apArg1, apArg2, 2);
}

// @f4 0x141faa050  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:584
void hkaQuantizedAnimationBuilder_align_hkaQuantizedAnimationCtor(void*, int);
void hkaQuantizedAnimationBuilder_appendData_int(void*, void*, int);

void hkaQuantizedAnimationBuilder_appendData_uint(void* apArg1, void* apArg2)
{
    hkaQuantizedAnimationBuilder_align_hkaQuantizedAnimationCtor(apArg1, 4);
    hkaQuantizedAnimationBuilder_appendData_int(apArg1, apArg2, 4);
}

// @f4 0x141faa090  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:758
void hkaQuantizedAnimationBuilder_appendData_int(void* target, float* value, int count);

void hkaQuantizedAnimationBuilder_appendData_float(void* target, const float* source)
{
    float value = *source;
    hkaQuantizedAnimationBuilder_appendData_int(target, &value, 4);
}

// @f4 0x141faa0c0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:591
namespace ns_hkaQuantizedAnimationBuilder_appendData_hkArray {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;




class hkaSkeleton;
namespace hkaAnimation { enum AnimationType {}; }

// Writes quantized animation data into caller-owned storage.  src: PC_PDB_2019
class hkaQuantizedAnimationBuilder {
public:
    void appendData(const hkArray<unsigned char, hkContainerHeapAllocator>& data);

    hkArray<unsigned char, hkContainerHeapAllocator>& m_data;
    unsigned int& m_endian;
    const hkaSkeleton*& m_skeleton;
    hkEnum<hkaAnimation::AnimationType, int>& m_type;
};

// src: PC_PDB_2019 0x141faa0c0
void hkaQuantizedAnimationBuilder::appendData(const hkArray<unsigned char, hkContainerHeapAllocator>& data)
{
    for (int i = 0; i < data.getSize(); i++)
        m_data.pushBack(data[i]);
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendData_hkArray

// @f4 0x141faa160  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:601
extern void hkaQuantizedAnimationBuilder_align_hkaQuantizedAnimationCtor(uint64_t, uint64_t);
extern void hkaQuantizedAnimationBuilder_appendData_ushort(uint64_t, uint64_t);

void hkaQuantizedAnimationBuilder_appendElements_StaticScalar(uint64_t self,int64_t *data)
{
  int index;

  hkaQuantizedAnimationBuilder_align_hkaQuantizedAnimationCtor((uint64_t)(self), (uint64_t)(2));
  index = 0;
  if (0 < (int)data[1]) {
    do {
      hkaQuantizedAnimationBuilder_appendData_ushort((uint64_t)(self), (uint64_t)(*data + 0x10 + (int64_t)index * 0x20));
      index = index + 1;
    } while (index < (int)data[1]);
  }
  return;
}

// @f4 0x141faa1d0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:613
extern void hkaQuantizedAnimationBuilder_align_hkaQuantizedAnimationCtor(uint64_t, uint64_t);
extern void hkaQuantizedAnimationBuilder_appendData_ushort(uint64_t, uint64_t);

void hkaQuantizedAnimationBuilder_appendElements_StaticRotation(uint64_t self,int64_t *data)
{
  int index;

  hkaQuantizedAnimationBuilder_align_hkaQuantizedAnimationCtor((uint64_t)(self), (uint64_t)(2));
  index = 0;
  if (0 < (int)data[1]) {
    do {
      hkaQuantizedAnimationBuilder_appendData_ushort((uint64_t)(self), (uint64_t)(*data + 0x10 + (int64_t)index * 0x20));
      index = index + 1;
    } while (index < (int)data[1]);
  }
  return;
}

// @f4 0x141faa240  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:625
extern void hkaQuantizedAnimationBuilder_align_hkaQuantizedAnimationCtor(uint64_t, uint64_t);
extern void hkaQuantizedAnimationBuilder_appendData_ushort(uint64_t, uint64_t);

void hkaQuantizedAnimationBuilder_appendElements_DynamicScalar(uint64_t self,int64_t *data)
{
  int index;

  hkaQuantizedAnimationBuilder_align_hkaQuantizedAnimationCtor((uint64_t)(self), (uint64_t)(2));
  index = 0;
  if (0 < (int)data[1]) {
    do {
      hkaQuantizedAnimationBuilder_appendData_ushort((uint64_t)(self), (uint64_t)(*data + 0x22 + (int64_t)index * 0x30));
      index = index + 1;
    } while (index < (int)data[1]);
  }
  return;
}

// @f4 0x141faa2b0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:637
extern void hkaQuantizedAnimationBuilder_align_hkaQuantizedAnimationCtor(uint64_t, uint64_t);
extern void hkaQuantizedAnimationBuilder_appendData_ushort(uint64_t, uint64_t);

void hkaQuantizedAnimationBuilder_appendElements_DynamicRotation(uint64_t self,int64_t *data)
{
  int index;

  hkaQuantizedAnimationBuilder_align_hkaQuantizedAnimationCtor((uint64_t)(self), (uint64_t)(2));
  index = 0;
  if (0 < (int)data[1]) {
    do {
      hkaQuantizedAnimationBuilder_appendData_ushort((uint64_t)(self), (uint64_t)(*data + 2 + (int64_t)index * 4));
      index = index + 1;
    } while (index < (int)data[1]);
  }
  return;
}

// @f4 0x141faa320  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:649
namespace ns_hkaQuantizedAnimationBuilder_appendValues_StaticScalar {
struct hkContainerHeapAllocator;

class hkaQuantizedAnimationBuilder
{
public:
    struct StaticScalar
    {
        __m128 value;
        unsigned char pad10[0x10];
    };

    void appendValues(const hkArray<StaticScalar, hkContainerHeapAllocator>& data);
    void align(int alignment);
    void appendData(const float& value);
};

// src: PC_PDB_2019 0x141faa320
void hkaQuantizedAnimationBuilder::appendValues(const hkArray<StaticScalar, hkContainerHeapAllocator>& data)
{
    align(4);
    int index = 0;
    if (*(const int*)((const uint8_t*)&data + 8) > 0)
    {
        size_t offset = 0;
        do
        {
            float value;
            const StaticScalar* scalars = *(StaticScalar* const*)((const uint8_t*)&data + 0);
            __m128 scalar = scalars[index].value;
            _mm_store_ss(&value, scalar);
            appendData(value);
            ++index;
            offset += 0x20;
        } while (index < *(const int*)((const uint8_t*)&data + 8));
    }
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendValues_StaticScalar

// @f4 0x141faa390  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:662
namespace ns_hkaQuantizedAnimationBuilder_appendValues_StaticRotation {
class hkaQuantizedAnimationBuilder;
struct StaticRotation {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct SourceList {
    StaticRotation* entries;
    int count;
};

void hkaQuantizedAnimationBuilder_quantizeQuaternion(void* out, StaticRotation* entry);
void hkaQuantizedAnimationBuilder_appendData_ushort(void* writer, void* field);

void hkaQuantizedAnimationBuilder_appendValues_StaticRotation(hkaQuantizedAnimationBuilder* writer, SourceList* list)
{
    for (int i = 0; i < list->count; ++i) {
        uint8_t buffer[8];
        hkaQuantizedAnimationBuilder_quantizeQuaternion(buffer, &list->entries[i]);
        hkaQuantizedAnimationBuilder_appendData_ushort(writer, buffer);
        hkaQuantizedAnimationBuilder_appendData_ushort(writer, buffer + 2);
        hkaQuantizedAnimationBuilder_appendData_ushort(writer, buffer + 4);
    }
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendValues_StaticRotation

// @f4 0x141faa410  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:677
namespace ns_hkaQuantizedAnimationBuilder_appendRangeMinimums {



class hkaQuantizedAnimationBuilder
{
public:
    struct DynamicScalar
    {
        hkSimdFloat32 m_minimum;
        hkSimdFloat32 m_span;
        hkSimdFloat32 m_extra;
    };
    void appendRangeMinimums(const hkArray<DynamicScalar, hkContainerHeapAllocator>& data);
    void align(int alignment);
    void appendData(const float& value);
};

void hkaQuantizedAnimationBuilder::appendRangeMinimums(const hkArray<DynamicScalar, hkContainerHeapAllocator>& data)
{
    align(4);
    for (int i = 0; i < data.getSize(); i++)
    {
        float minimum = data[i].m_minimum.getReal();
        appendData(minimum);
    }
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendRangeMinimums

// @f4 0x141faa480  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:689
namespace ns_hkaQuantizedAnimationBuilder_appendRangeSpans {
struct DynamicScalar
{
    char head[0x10];
    __m128 value;
    char tail[0x10];
};

struct hkArrayDynamicScalar
{
    DynamicScalar* data;
    int count;
};

struct hkaQuantizedAnimationBuilder
{
    void appendRangeSpans(const hkArrayDynamicScalar& data);
};

extern "C" float real_37800080;
extern "C" void hkaQuantizedAnimationBuilder_align_hkaQuantizedAnimationCtor(void* self, int align);
extern "C" void hkaQuantizedAnimationBuilder_appendData_float(void* self, const float* value);

// src: PC_PDB_2019 0x141faa480
void hkaQuantizedAnimationBuilder::appendRangeSpans(const hkArrayDynamicScalar& data)
{
    hkaQuantizedAnimationBuilder_align_hkaQuantizedAnimationCtor(this, 4);
    float value = real_37800080;
    __m128 first = _mm_load_ss(&value);
    __m128 scale = _mm_shuffle_ps(first, first, 0);
    for (int i = 0; i < data.count; ++i)
    {
        const DynamicScalar& item = data.data[i];
        value = _mm_cvtss_f32(_mm_mul_ps(item.value, scale));
        hkaQuantizedAnimationBuilder_appendData_float(this, &value);
    }
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendRangeSpans

// @f4 0x141faa520  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:703
namespace ns_hkaQuantizedAnimationBuilder_appendValues_DynamicScalar {
// Havok 2014.1: hkaQuantizedAnimation.h
class hkaQuantizedAnimationBuilder
{
	public:
		struct Range
		{
			hkSimdReal m_minimum;
			hkSimdReal m_span;
		};

		struct DynamicScalar
		{
			Range m_range;
			hkUint16 m_trackElement;
			hkUint16 m_boneElement;
		};

		void appendData( const hkUint16& val );
		void appendValues( const hkArray< DynamicScalar >& data, const hkReal* base );

		static hkUint16 __cdecl quantize16( hkReal value, const Range& range );

		hkArray< hkUint8 >& m_data;
};

// src: PC_PDB_2019 0x141faa520
void hkaQuantizedAnimationBuilder::appendValues( const hkArray< DynamicScalar >& data, const hkReal* base )
{
	for ( int i = 0; i < data.getSize(); i++ )
	{
		const DynamicScalar& element = data[i];
		const hkUint16 qval = quantize16( base[ element.m_trackElement ], element.m_range );
		appendData( qval );
	}
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendValues_DynamicScalar

// @f4 0x141faa5a0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:718
namespace ns_hkaQuantizedAnimationBuilder_appendValues_DynamicRotation {
struct SourceEntry;

struct DynamicRotation {
    uint16_t m_trackElement;
    uint16_t m_boneElement;
};

struct IndexList {
    DynamicRotation* indices;
    int count;
};

struct hkQuaternionf {
    uint64_t unk00;
    uint64_t unk08;
};

struct Writer;
void hkaQuantizedAnimationBuilder_quantizeQuaternion(void*,SourceEntry*);
void hkaQuantizedAnimationBuilder_appendData_ushort(void*,void*);

void hkaQuantizedAnimationBuilder_appendValues_DynamicRotation(Writer* writer, IndexList* list, const hkQuaternionf* base)
{
    for (int i = 0; i < list->count; ++i) {
        uint16_t index = list->indices[i].m_trackElement;
        uint8_t buffer[8];
        hkaQuantizedAnimationBuilder_quantizeQuaternion(buffer, (SourceEntry*)(&base[index]));
        hkaQuantizedAnimationBuilder_appendData_ushort(writer, buffer);
        hkaQuantizedAnimationBuilder_appendData_ushort(writer, buffer + 2);
        hkaQuantizedAnimationBuilder_appendData_ushort(writer, buffer + 4);
    }
}
}   // namespace ns_hkaQuantizedAnimationBuilder_appendValues_DynamicRotation

// @f4 0x141faa640  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:893
namespace ns_hkaQuantizedAnimationBuilder_quantize16 {

class hkaSkeleton;
class hkaAnimation { public: enum AnimationType : int; };
class hkaQuantizedAnimationBuilder
{
    hkArray<hkUint8>& m_data;
    hkUint32& m_endian;
    const hkaSkeleton*& m_skeleton;
    hkEnum<hkaAnimation::AnimationType, int>& m_type;
public:
    struct Range
    {
        hkSimdFloat32 m_minimum;
        hkSimdFloat32 m_span;
    };
    static hkUint16 quantize16(float value, const Range& range);
};

// src: PC_PDB_2019 0x141faa640
hkUint16 hkaQuantizedAnimationBuilder::quantize16(float value, const Range& range)
{
    hkSimdFloat32 scaled = (hkSimdFloat32::fromFloat(value) - range.m_minimum) / range.m_span;
    scaled.mul(hkSimdFloat32::fromInt32(65535));
    hkUint16 result;
    scaled.storeSaturateUint16(&result);
    return result;
}
}   // namespace ns_hkaQuantizedAnimationBuilder_quantize16

// @f4 0x141faa6a0  Havok/animation/animation/animation/quantized/hkaQuantizedAnimationCtor.cpp:902
void hkaSignedQuaternion_packSignedQuaternion48(void*, void*);

void hkaQuantizedAnimationBuilder_quantizeQuaternion(void* apArg1, void* apArg2)
{
    hkaSignedQuaternion_packSignedQuaternion48(apArg2, apArg1);
}

// @f4 0x141faa6b0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkaQuantizedAnimationBuilder_Range {
struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* value);
};

void* hkMemoryAllocator_bufAlloc_hkaQuantizedAnimationBuilder_Range(hkMemoryAllocator* object, uint32_t& reqNumInOut)
{
    int scaled = reqNumInOut << 5;
    void* result = object->bufAlloc(&scaled);
    reqNumInOut = scaled / 32;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkaQuantizedAnimationBuilder_Range

// @f4 0x141faa6f0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkaQuantizedAnimation_TrackCompressionParams {
class hkMemoryAllocator {
public:
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& reqNumBytesInOut);   // src: reasoned (slot 3)

    template <class T> T* _bufAlloc(int& numElemsInOut);
};

class hkaQuantizedAnimation {
public:
    struct TrackCompressionParams {
        char d[16];   // src: reasoned
    };
};

// src: PC_PDB_2019 0x14193b610
template <class T>
T* hkMemoryAllocator::_bufAlloc(int& reqNumInOut)
{
    int n = reqNumInOut * (int)sizeof(T);
    T* p = (T*)bufAlloc(n);
    reqNumInOut = n / (int)sizeof(T);
    return p;
}

template hkaQuantizedAnimation::TrackCompressionParams* hkMemoryAllocator::_bufAlloc<hkaQuantizedAnimation::TrackCompressionParams>(int&);
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkaQuantizedAnimation_TrackCompressionParams

// @f4 0x141faa740  Havok/common/base/container/array/hkArrayUtil.inl:15
namespace ns_hkArrayUtil_construct_hkaQuantizedAnimation_TrackCompressionParams {
struct TrackCompressionParams
{
    uint8_t unk00[0x10];
};

void hkaQuantizedAnimation_TrackCompressionParams_ctor(TrackCompressionParams* item);

void hkArrayUtil_construct_hkaQuantizedAnimation_TrackCompressionParams(TrackCompressionParams* t, int n)
{
    if (n <= 0)
        return;

    uint64_t remaining = (uint32_t)n;
    TrackCompressionParams* current = t;
    do
    {
        if (current != 0)
            hkaQuantizedAnimation_TrackCompressionParams_ctor(current);
        current = (TrackCompressionParams*)((uint8_t*)current + 0x10);
        --remaining;
    } while (remaining != 0);
}
}   // namespace ns_hkArrayUtil_construct_hkaQuantizedAnimation_TrackCompressionParams

// @f4 0x141faac50  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_DynamicRotation {
// src: PC_PDB_2019 0x140060630 (twin 0x141faac50)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_DynamicRotation

// @f4 0x141faacb0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_DynamicScalar {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141faacb0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_DynamicScalar

// @f4 0x141faad10  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkaQuantizedAnimationBuilder_Range_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141faad10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkaQuantizedAnimationBuilder_Range_hkContainerHeapAllocator_dtor

// @f4 0x141faad70  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_StaticRotation {
// src: PC_PDB_2019 0x140060630 (twin 0x141faad70)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_StaticRotation

// @f4 0x141faadd0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_StaticScalar {
// src: PC_PDB_2019 0x140060630 (twin 0x141faadd0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_StaticScalar

// @f4 0x141faae30  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkaQuantizedAnimation {
// src: PC_PDB_2019 0x140060630 (twin 0x141faae30)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkaQuantizedAnimation

// @f4 0x141faaf80  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_DynamicRotation {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141faaf80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_DynamicRotation

// @f4 0x141faafe0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_DynamicScalar {
// src: PC_PDB_2019 0x141faafe0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_DynamicScalar

// @f4 0x141fab030  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkaQuantizedAnimationBuilder_Range_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fab030)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkaQuantizedAnimationBuilder_Range_clearAndDeallocate

// @f4 0x141fab090  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_StaticRotation {
// src: PC_PDB_2019 0x141fab090
// hkArrayBase<hkaQuantizedAnimationBuilder::StaticRotation>::_clearAndDeallocate
// Frees the array's element storage through the allocator it is given and resets the array.

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

class hkaQuantizedAnimationBuilder
{
public:
	// One bone's static rotation: the lower and upper end of every component's range.
	struct StaticRotation
	{
		float m_min[4];   // 0x00
		float m_max[4];   // 0x10
	};
};

template <typename T>
class hkArrayBase
{
public:
	void _clearAndDeallocate(hkMemoryAllocator& alloc);

	T* m_data;                // 0x0
	int m_size;               // 0x8
	int m_capacityAndFlags;   // 0xc
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	int capacityAndFlags = m_capacityAndFlags;
	m_size = 0;
	if (capacityAndFlags >= 0)
	{
		alloc.bufFree(m_data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = (int)0x80000000;
}

template class hkArrayBase<hkaQuantizedAnimationBuilder::StaticRotation>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_StaticRotation

// @f4 0x141fab0f0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkaQuantizedAnimationBuilder_StaticScalar_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fab0f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkaQuantizedAnimationBuilder_StaticScalar_clearAndDeallocate

// @f4 0x141fab150  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkaQuantizedAnimation {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fab150)


struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkaQuantizedAnimation

// @f4 0x141fab1b0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkaQuantizedAnimationBuilder_DynamicRotation_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x1414e11e0 (the real name: void hkArrayBase<struct hknpMotionId>::_pushBack(class hkMemoryAllocator &,struct hknpMotionId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionId
{
    uint8_t unknown000[0x4];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x1414e11e0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpMotionId>::_pushBack(hkMemoryAllocator& alloc, const hknpMotionId& t);
}   // namespace ns_hkArrayBase_hkaQuantizedAnimationBuilder_DynamicRotation_pushBack

// @f4 0x141fab210  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkaQuantizedAnimationBuilder_DynamicScalar_pushBack {

namespace hkaQuantizedAnimationBuilder
{
    struct DynamicScalar
    {
        __m128 m_range[2];
        uint16_t m_trackElement;
        uint16_t m_boneElement;
    };
}

template <class T>
class hkArrayBase
{
public:
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);

// src: PC_PDB_2019 0x141fab210
void hkArrayBase<hkaQuantizedAnimationBuilder::DynamicScalar>::_pushBack(hkMemoryAllocator& alloc, const hkaQuantizedAnimationBuilder::DynamicScalar& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(alloc, this, 0x30);
    }

    hkaQuantizedAnimationBuilder::DynamicScalar* slot = m_data + m_size;
    if (slot != 0)
    {
        slot->m_range[0] = t.m_range[0];
        slot->m_range[1] = t.m_range[1];
        __m128 value = _mm_load_ps((const float*)((const uint8_t*)&t + 0x20));
        _mm_store_ps((float*)((uint8_t*)slot + 0x20), value);
    }

    ++m_size;
}
}   // namespace ns_hkArrayBase_hkaQuantizedAnimationBuilder_DynamicScalar_pushBack

// @f4 0x141fab280  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkaQuantizedAnimationBuilder_StaticRotation_pushBack {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow


struct hkArrayUtilBase {};

struct StaticRotation
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    StaticRotation* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayBase_hkaQuantizedAnimationBuilder_StaticRotation_pushBack(EntryArray* array, hkMemoryAllocator& alloc, const StaticRotation* t)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(alloc, array, 0x20);

    StaticRotation* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = t->unk00;
        slot->unk10 = t->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArrayBase_hkaQuantizedAnimationBuilder_StaticRotation_pushBack

// @f4 0x141fab2e0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkaQuantizedAnimationBuilder_StaticScalar_pushBack {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow


struct hkArrayUtilBase {};

struct StaticScalar
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    StaticScalar* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayBase_hkaQuantizedAnimationBuilder_StaticScalar_pushBack(EntryArray* array, hkMemoryAllocator& alloc, const StaticScalar* t)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(alloc, array, 0x20);

    StaticScalar* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = t->unk00;
        slot->unk10 = t->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArrayBase_hkaQuantizedAnimationBuilder_StaticScalar_pushBack

// @f4 0x141fab3d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_DynamicRotation {
// src: PC_PDB_2019 0x140060630 (twin 0x141fab3d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_DynamicRotation

// @f4 0x141fab430  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_DynamicScalar {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141fab430)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_DynamicScalar

// @f4 0x141fab490  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkaQuantizedAnimationBuilder_Range {
// src: PC_PDB_2019 0x140060630 (twin 0x141fab490)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkaQuantizedAnimationBuilder_Range

// @f4 0x141fab4f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_StaticRotation {
// src: PC_PDB_2019 0x140060630 (twin 0x141fab4f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_StaticRotation

// @f4 0x141fab550  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_StaticScalar {
// src: PC_PDB_2019 0x140060630 (twin 0x141fab550)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_StaticScalar

// @f4 0x141fab5b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkaQuantizedAnimation {
// src: PC_PDB_2019 0x140060630 (twin 0x141fab5b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkaQuantizedAnimation

// @f4 0x141fab6e0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_DynamicRotation {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e2750 (the real name: void hkArray<struct hknpMotionId,struct hkContainerTempAllocator>::pushBack(struct hknpMotionId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionId
{
    uint8_t unknown000[0x4];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void pushBack(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x1414e2750); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::pushBack(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpMotionId, hkContainerTempAllocator>::pushBack(const hknpMotionId& e);
}   // namespace ns_hkArray_pushBack_DynamicRotation

// @f4 0x141fab740  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_DynamicScalar {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkaQuantizedAnimationBuilder
{
public:
    __declspec(align(16)) struct DynamicScalar
    {
        uint8_t m_data[0x30];
    };
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141fab740
template <>
void hkArray<hkaQuantizedAnimationBuilder::DynamicScalar, hkContainerHeapAllocator>::pushBack(const hkaQuantizedAnimationBuilder::DynamicScalar& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkaQuantizedAnimationBuilder::DynamicScalar));
    }
    new (m_data + m_size) hkaQuantizedAnimationBuilder::DynamicScalar(e);
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_DynamicScalar

// @f4 0x141fab7b0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_StaticRotation {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct StaticRotation
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    StaticRotation* data;
    int32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_pushBack_StaticRotation(EntryArray* array, const StaticRotation* e)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    StaticRotation* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = e->unk00;
        slot->unk10 = e->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArray_pushBack_StaticRotation

// @f4 0x141fab810  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_StaticScalar {
// addr: 0x1418a60a0
// src: reasoned from Havok hkArray pushBack of a 32-byte element

struct StaticScalar
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    StaticScalar* data;
    int32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_pushBack_StaticScalar(EntryArray* array, const StaticScalar* e)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    StaticScalar* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = e->unk00;
        slot->unk10 = e->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArray_pushBack_StaticScalar
