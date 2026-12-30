// Functions of Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <intrin.h>
#include <cstdint>
#include <xmmintrin.h>
#include <atomic>
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "shared/HeapAlloc.h"
#include "shared/hkArr.h"
#include "types/_LIST_ENTRY.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/hkCriticalSection.h"

// @f4 0x141f23cc0  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.cpp:216
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    void computeMaxNumUsedBits(int& normalBitsOut, int& offsetBitsOut) const;

private:
    enum { NUM_BOUNDARY_PLANES = 6 };
    hkVector4f m_offsetAndScale;
    hkArray<hkcdPlanarGeometryPrimitives::Plane> m_planes;
};

// src: PC_PDB_2019 0x141f23cc0
void hkcdPlanarGeometryPlanesCollection::computeMaxNumUsedBits(int& normalBitsOut, int& offsetBitsOut) const
{
    hkIntVector maxUsedBits;
    maxUsedBits.setZero();
    hkIntVector highestBitIndices;
    highestBitIndices.set(63, 63, 63, 127);

    for (hkLong planeIndex = m_planes.getSize() - 1; planeIndex >= NUM_BOUNDARY_PLANES; --planeIndex)
    {
        const hkcdPlanarGeometryPrimitives::Plane& plane = m_planes.begin()[planeIndex];
        hkInt64Vector4 normal;
        plane.getExactNormal(normal);
        hkInt64Vector4 absoluteNormal;
        absoluteNormal.setAbs(normal);

        hkSimdInt<128> offset;
        plane.getExactOffset(offset);
        hkSimdInt<128> absoluteOffset;
        absoluteOffset.setAbs(offset);

        hkIntVector usedBits;
        absoluteNormal.countLeadingZeros<3>(usedBits);
        usedBits.setComponent<3>(absoluteOffset.countLeadingZeros());
        usedBits.setSubS32(highestBitIndices, usedBits);
        maxUsedBits.setMaxS32(maxUsedBits, usedBits);
    }

    normalBitsOut = maxUsedBits.horizontalMaxS32<3>();
    offsetBitsOut = maxUsedBits.getComponent<3>();
}

// @f4 0x141f24010  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.cpp:383
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdPlanarGeometryPlanesCollection_append {
// src: PC_PDB_2019 0x141f24010
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
class hkcdPlanarGeometryPlanesCollection;
namespace hkcdPlanarGeometryPrimitives { struct hkcdPlanarGeometryPrimitives_Plane; }
namespace hkcdPlanarGeometryPrimitives { struct PlaneIdDiscriminant; }
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    hkVector4f m_offsetAndScale;
    hkArray<hkcdPlanarGeometryPrimitives::hkcdPlanarGeometryPrimitives_Plane,hkContainerHeapAllocator> m_planes;
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
    hkCriticalSection* m_criticalAccess;
public:
    void append(const hkcdPlanarGeometryPlanesCollection& src, hkArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,hkContainerHeapAllocator>* appendedPlaneIdsOut);
};
namespace hkcdPlanarGeometryPrimitives {
struct hkcdPlanarGeometryPrimitives_Plane
{
    hkInt64Vector4 m_iEqn;
    hkVector4d m_dEqn;
};
}
// src: Havok 2013.2 hkcdPlanarGeometryPlanesCollection.cpp, hkcdPlanarGeometryPlanesCollection::append
enum { NUM_BOUNDS = 6 };   // src: Havok 2013.2 hkcdPlanarGeometryPlanesCollection.h (the six boundary planes come first)
void hkcdPlanarGeometryPlanesCollection::append(const hkcdPlanarGeometryPlanesCollection& src, hkArray<hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>,hkContainerHeapAllocator>* appendedPlaneIdsOut)
{
    typedef hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    typedef hkcdPlanarGeometryPrimitives::hkcdPlanarGeometryPrimitives_Plane Plane;
    const hkArray<Plane, hkContainerHeapAllocator>& srcPlanes = src.m_planes;
    const int numSrcPlanes = srcPlanes.getSize();

    // Do not append the boundary planes!
    const int numOldplanes = m_planes.getSize();
    const int numNewPlanes = numSrcPlanes - NUM_BOUNDS;
    Plane* newPlanes = m_planes.expandBy(numNewPlanes);

    PlaneId* idsOut = 0;   // HK_NULL in the SDK
    if (appendedPlaneIdsOut)
    {
        idsOut = appendedPlaneIdsOut->expandBy(numNewPlanes);
    }

    for (int k = 0; k < numNewPlanes; k++)
    {
        const Plane p = srcPlanes[k + NUM_BOUNDS];
        newPlanes[k] = p;

        if (idsOut)
        {
            idsOut[k] = PlaneId(numOldplanes + k);
        }
    }
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_append
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f24170  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.cpp:418
namespace ns_hkcdPlanarGeometryPlanesCollection_weldPlanes {
struct hkcdPlanarGeometryPlanesCollection;
struct Object2;
struct hkMemoryAllocator;
struct Object4;
struct Object5;

struct hkcdPlanarGeometryPlanesCollection
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0xf];
    Object2* m_cache;
    void weldPlanes(void* apArg2);
};

struct Object2
{
    void* m0;
    int m8;
    int mc;
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void* bufFree(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58;
};

struct Object5
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void* blockFree(void*, int);
};

struct StackObj30
{
    void* m0;
    int m8;
    unsigned int mc;
};

struct StackObj20
{
    void* m0;
    int m8;
    unsigned int mc;
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArray_hkcdPlanarGeometryPrimitives_Plane_hkContainerHeapAllocator_swap(void*, void*);
void* hkcdPlanarGeometryWeldUtil_weldPlanes(void*, void*, void*);
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void hkcdPlanarGeometryPlanesCollection::weldPlanes(void* planesRemapTableOut)
{
    StackObj20 remapTable;
    StackObj30 weldedPlanes;
    weldedPlanes.m0 = 0;
    weldedPlanes.m8 = 0;
    weldedPlanes.mc = 0x80000000;
    remapTable.m0 = 0;
    remapTable.m8 = 0;
    remapTable.mc = 0x80000000;
    hkcdPlanarGeometryWeldUtil_weldPlanes(&m20, &weldedPlanes, (planesRemapTableOut != 0 ? (void*)(planesRemapTableOut) : (void*)(&remapTable)));
    hkArray_hkcdPlanarGeometryPrimitives_Plane_hkContainerHeapAllocator_swap(&m20, &weldedPlanes);
    Object2* value8 = m_cache;
    if (value8 != 0)
    {
        int value4 = value8->mc;
        (&value8->m8)[0] = 0;
        if (value4 >= 0)
        {
            hkMemoryAllocator* allocator = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
            void* data = value8->m0;
            int bytes = (value4 & 0x3fffffff) * 0x10;
            allocator->bufFree(data, bytes);
        }
        (&value8->m0)[0] = 0;
        (&value8->mc)[0] = 0x80000000;
        Object4* result4 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result4->m58->blockFree(value8, 0x30);
        (&m_cache)[0] = 0;
    }
    int remapCount = remapTable.mc;
    (&remapTable.m8)[0] = 0;
    if (remapCount >= 0)
    {
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        void* data = remapTable.m0;
        int bytes = (remapCount & 0x3fffffff) * 4;
        allocator->bufFree(data, bytes);
    }
    (&remapTable.m0)[0] = 0;
    (&remapTable.mc)[0] = 0x80000000;
    int weldedCount = weldedPlanes.mc;
    (&weldedPlanes.m8)[0] = 0;
    if (weldedCount >= 0)
    {
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        void* data = weldedPlanes.m0;
        int bytes = (weldedCount & 0x3fffffff) * 0x40;
        allocator->bufFree(data, bytes);
    }
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_weldPlanes

// @f4 0x141f248c0  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.cpp:208
namespace ns_hkcdPlanarGeometryPlanesCollection_computeMappingBetweenPlaneSets {
struct hkcdPlanarGeometryPlanesCollection;
struct Object2;

struct hkcdPlanarGeometryPlanesCollection
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkcdPlanarGeometryWeldUtil_computeMappingBetweenPlaneSets(void*, void*, void*, int);

void hkcdPlanarGeometryPlanesCollection_computeMappingBetweenPlaneSets(Object2* planedIncluded, hkcdPlanarGeometryPlanesCollection* planesGlobal, void* remapTableOut)
{
    hkcdPlanarGeometryWeldUtil_computeMappingBetweenPlaneSets(&planedIncluded->m20, &planesGlobal->m20, remapTableOut, 0xfffffff);
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_computeMappingBetweenPlaneSets

// @f4 0x141f271f0  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.cpp:271
namespace hkcdPlanarGeometryImpl
{
	int __cdecl computeRotationMatrix(hkIntVectorParameter qIn, hkIntVector& row0Out, hkIntVector& row1Out, hkIntVector& row2Out);
}

// Builds the (unnormalized) rotation matrix of an integer quaternion; returns its squared length.
// src: PC_PDB_2019 0x141f271f0
int __cdecl hkcdPlanarGeometryImpl::computeRotationMatrix(hkIntVectorParameter qIn, hkIntVector& row0Out, hkIntVector& row1Out, hkIntVector& row2Out)
{
	const int x = qIn.getComponent<0>();
	const int y = qIn.getComponent<1>();
	const int z = qIn.getComponent<2>();
	const int w = qIn.getComponent<3>();

	const int xx = x * x;
	const int yy = y * y;
	const int zz = z * z;
	const int ww = w * w;
	const int xy = x * y;
	const int xz = x * z;
	const int wx = w * x;
	const int yz = y * z;
	const int wy = w * y;
	const int wz = w * z;

	row0Out.set(ww + xx - yy - zz, 2 * (xy - wz), 2 * (xz + wy), 0);
	row1Out.set(2 * (xy + wz), ww - xx + yy - zz, 2 * (yz - wx), 0);
	row2Out.set(2 * (xz - wy), 2 * (yz + wx), ww - xx - yy + zz, 0);

	return ww + xx + yy + zz;
}

// @f4 0x141f273f0  Havok/common/base/math/largeint/hkInt64Vector4.inl:70
namespace ns_hkInt64Vector4_countLeadingZeros_1 {
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

// 0x55 / 0x33 / 0x0f in every byte (hkMath's popcount masks)
extern __declspec(align(16)) const hkUint32 xmm_55555555555555555555555555555555[4];
extern __declspec(align(16)) const hkUint32 xmm_33333333333333333333333333333333[4];
extern __declspec(align(16)) const hkUint32 xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f[4];

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline int countBitsSet(hkUint32 x)
    {
        const __m128i m1 = *reinterpret_cast<const __m128i*>(xmm_55555555555555555555555555555555);
        const __m128i m2 = *reinterpret_cast<const __m128i*>(xmm_33333333333333333333333333333333);
        __m128i x0 = _mm_cvtsi32_si128(int(x));
        __m128i y = _mm_srli_epi16(x0, 1);
        x0 = _mm_and_si128(x0, m1);
        y = _mm_and_si128(y, m1);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 2);
        x0 = _mm_and_si128(x0, m2);
        y = _mm_and_si128(y, m2);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 4);
        x0 = _mm_add_epi8(y, x0);
        x0 = _mm_and_si128(x0, *reinterpret_cast<const __m128i*>(xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f));
        x0 = _mm_sad_epu8(x0, _mm_setzero_si128());
        __m128i v = _mm_add_epi32(_mm_shuffle_epi32(x0, 0x4e), x0);
        return _mm_cvtsi128_si32(v);
    }

    template<typename T>
    int countLeadingZeros(T x);

    template<>
    __forceinline int countLeadingZeros<hkUint32>(hkUint32 x)
    {
        x |= x >> 1;
        x |= x >> 2;
        x |= x >> 4;
        x |= x >> 8;
        x |= x >> 16;
        return 32 - countBitsSet(x);
    }

    template<>
    __forceinline int countLeadingZeros<hkUint64>(hkUint64 x)
    {
        const int lo = countLeadingZeros<hkUint32>(hkUint32(x));
        const int hi = countLeadingZeros<hkUint32>(hkUint32(x >> 32));
        return (hi < 32) ? hi : 32 + lo;
    }
}



class hkInt64Vector4
{
public:
    hkUint64 getComponent(int i) const { return reinterpret_cast<const hkUint64*>(&m_quad)[i]; }

    template<int N>
    void countLeadingZeros(hkIntVector& leadingZerosOut) const;

    hkQuadUlong m_quad;
};

// Leading zero counts of the first N 64-bit components, in the first N lanes of leadingZerosOut.
// src: PC_PDB_2019 0x141f273f0
template<>
void hkInt64Vector4::countLeadingZeros<1>(hkIntVector& leadingZerosOut) const
{
    leadingZerosOut.m_quad = _mm_cvtsi32_si128(hkMath::countLeadingZeros<hkUint64>(getComponent(0)));
}
}   // namespace ns_hkInt64Vector4_countLeadingZeros_1

// @f4 0x141f27530  Havok/common/base/math/largeint/hkInt64Vector4.inl:75
namespace ns_hkInt64Vector4_countLeadingZeros_2 {
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

// 0x55 / 0x33 / 0x0f in every byte (hkMath's popcount masks)
extern __declspec(align(16)) const hkUint32 xmm_55555555555555555555555555555555[4];
extern __declspec(align(16)) const hkUint32 xmm_33333333333333333333333333333333[4];
extern __declspec(align(16)) const hkUint32 xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f[4];

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline int countBitsSet(hkUint32 x)
    {
        const __m128i m1 = *reinterpret_cast<const __m128i*>(xmm_55555555555555555555555555555555);
        const __m128i m2 = *reinterpret_cast<const __m128i*>(xmm_33333333333333333333333333333333);
        __m128i x0 = _mm_cvtsi32_si128(int(x));
        __m128i y = _mm_srli_epi16(x0, 1);
        x0 = _mm_and_si128(x0, m1);
        y = _mm_and_si128(y, m1);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 2);
        x0 = _mm_and_si128(x0, m2);
        y = _mm_and_si128(y, m2);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 4);
        x0 = _mm_add_epi8(y, x0);
        x0 = _mm_and_si128(x0, *reinterpret_cast<const __m128i*>(xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f));
        x0 = _mm_sad_epu8(x0, _mm_setzero_si128());
        __m128i v = _mm_add_epi32(_mm_shuffle_epi32(x0, 0x4e), x0);
        return _mm_cvtsi128_si32(v);
    }

    template<typename T>
    int countLeadingZeros(T x);

    template<>
    __forceinline int countLeadingZeros<hkUint32>(hkUint32 x)
    {
        x |= x >> 1;
        x |= x >> 2;
        x |= x >> 4;
        x |= x >> 8;
        x |= x >> 16;
        return 32 - countBitsSet(x);
    }

    template<>
    __forceinline int countLeadingZeros<hkUint64>(hkUint64 x)
    {
        const int lo = countLeadingZeros<hkUint32>(hkUint32(x));
        const int hi = countLeadingZeros<hkUint32>(hkUint32(x >> 32));
        return (hi < 32) ? hi : 32 + lo;
    }
}



class hkInt64Vector4
{
public:
    hkUint64 getComponent(int i) const { return reinterpret_cast<const hkUint64*>(&m_quad)[i]; }

    template<int N>
    void countLeadingZeros(hkIntVector& leadingZerosOut) const;

    hkQuadUlong m_quad;
};

// Leading zero counts of the first N 64-bit components, in the first N lanes of leadingZerosOut.
// src: PC_PDB_2019 0x141f27530
template<int N>
void hkInt64Vector4::countLeadingZeros(hkIntVector& leadingZerosOut) const
{
    countLeadingZeros<N - 1>(leadingZerosOut);
    leadingZerosOut.setComponent<N - 1>(hkMath::countLeadingZeros<hkUint64>(getComponent(N - 1)));
}

template<>
void hkInt64Vector4::countLeadingZeros<1>(hkIntVector& leadingZerosOut) const;

template void hkInt64Vector4::countLeadingZeros<2>(hkIntVector& leadingZerosOut) const;
}   // namespace ns_hkInt64Vector4_countLeadingZeros_2

// @f4 0x141f27690  Havok/common/base/math/largeint/hkInt64Vector4.inl:75
namespace ns_hkInt64Vector4_countLeadingZeros_3 {
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

// 0x55 / 0x33 / 0x0f in every byte (hkMath's popcount masks)
extern __declspec(align(16)) const hkUint32 xmm_55555555555555555555555555555555[4];
extern __declspec(align(16)) const hkUint32 xmm_33333333333333333333333333333333[4];
extern __declspec(align(16)) const hkUint32 xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f[4];

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline int countBitsSet(hkUint32 x)
    {
        const __m128i m1 = *reinterpret_cast<const __m128i*>(xmm_55555555555555555555555555555555);
        const __m128i m2 = *reinterpret_cast<const __m128i*>(xmm_33333333333333333333333333333333);
        __m128i x0 = _mm_cvtsi32_si128(int(x));
        __m128i y = _mm_srli_epi16(x0, 1);
        x0 = _mm_and_si128(x0, m1);
        y = _mm_and_si128(y, m1);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 2);
        x0 = _mm_and_si128(x0, m2);
        y = _mm_and_si128(y, m2);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 4);
        x0 = _mm_add_epi8(y, x0);
        x0 = _mm_and_si128(x0, *reinterpret_cast<const __m128i*>(xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f));
        x0 = _mm_sad_epu8(x0, _mm_setzero_si128());
        __m128i v = _mm_add_epi32(_mm_shuffle_epi32(x0, 0x4e), x0);
        return _mm_cvtsi128_si32(v);
    }

    template<typename T>
    int countLeadingZeros(T x);

    template<>
    __forceinline int countLeadingZeros<hkUint32>(hkUint32 x)
    {
        x |= x >> 1;
        x |= x >> 2;
        x |= x >> 4;
        x |= x >> 8;
        x |= x >> 16;
        return 32 - countBitsSet(x);
    }

    template<>
    __forceinline int countLeadingZeros<hkUint64>(hkUint64 x)
    {
        const int lo = countLeadingZeros<hkUint32>(hkUint32(x));
        const int hi = countLeadingZeros<hkUint32>(hkUint32(x >> 32));
        return (hi < 32) ? hi : 32 + lo;
    }
}



class hkInt64Vector4
{
public:
    hkUint64 getComponent(int i) const { return reinterpret_cast<const hkUint64*>(&m_quad)[i]; }

    template<int N>
    void countLeadingZeros(hkIntVector& leadingZerosOut) const;

    hkQuadUlong m_quad;
};

// Leading zero counts of the first N 64-bit components, in the first N lanes of leadingZerosOut.
// src: PC_PDB_2019 0x141f27690
template<int N>
void hkInt64Vector4::countLeadingZeros(hkIntVector& leadingZerosOut) const
{
    countLeadingZeros<N - 1>(leadingZerosOut);
    leadingZerosOut.setComponent<N - 1>(hkMath::countLeadingZeros<hkUint64>(getComponent(N - 1)));
}

template<>
void hkInt64Vector4::countLeadingZeros<2>(hkIntVector& leadingZerosOut) const;

template void hkInt64Vector4::countLeadingZeros<3>(hkIntVector& leadingZerosOut) const;
}   // namespace ns_hkInt64Vector4_countLeadingZeros_3

// @f4 0x141f28090  Havok/common/base/math/vector/sse/hksseintvector.inl:1827
// int hkIntVector::horizontalMaxS32<3>() const
// src: PC_PDB_2019 0x141f28090
struct LocalHkIntVector
{
    __m128i m_quad;
    int hkIntVector_horizontalMaxS32_3() const;
};

int LocalHkIntVector::hkIntVector_horizontalMaxS32_3() const
{
    const __m128i x = _mm_shuffle_epi32(m_quad, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128i y = _mm_shuffle_epi32(m_quad, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128i z = _mm_shuffle_epi32(m_quad, _MM_SHUFFLE(2, 2, 2, 2));
    const __m128i gt0 = _mm_cmpgt_epi32(x, y);
    const __m128i xy = _mm_or_si128(_mm_andnot_si128(gt0, y), _mm_and_si128(gt0, x));
    const __m128i gt1 = _mm_cmpgt_epi32(xy, z);
    const __m128i xyz = _mm_or_si128(_mm_and_si128(gt1, xy), _mm_andnot_si128(gt1, z));
    return _mm_cvtsi128_si32(xyz);
}

// @f4 0x141f280e0  Havok/common/base/math/vector/sse/hksseintvector.inl:1712
namespace ns_hkIntVector_horizontalMinS32_3 {
class hkIntVector {
public:
    template <int N> int horizontalMinS32() const;
    template <int I> void setBroadcast(const hkIntVector& v) { m_quad = _mm_shuffle_epi32(v.m_quad, _MM_SHUFFLE(I, I, I, I)); }
    void setMinS32(const hkIntVector& a, const hkIntVector& b) {
        const __m128i aLtB = _mm_cmpgt_epi32(b.m_quad, a.m_quad);
        m_quad = _mm_or_si128(_mm_and_si128(aLtB, a.m_quad), _mm_andnot_si128(aLtB, b.m_quad));
    }
    int getComponent0() const { return _mm_cvtsi128_si32(m_quad); }
    __m128i m_quad;
};

// src: PC_PDB_2019 0x141f280e0
template <>
int hkIntVector::horizontalMinS32<3>() const {
    hkIntVector x, y, z;
    y.setBroadcast<1>(*this);
    x.setBroadcast<0>(*this);
    z.setBroadcast<2>(*this);
    x.setMinS32(x, y);
    x.setMinS32(x, z);
    return x.getComponent0();
}
}   // namespace ns_hkIntVector_horizontalMinS32_3

// @f4 0x141f28130  Havok/common/base/math/largeint/sse/hksseint64vector4.inl:124
struct Mask32
{
    int32_t v[8];
};

Mask32* hkInt64Vector4_lessZero_hkVector4dComparison(const int32_t* source, Mask32* dest)
{
    __m128i a = _mm_load_si128((const __m128i*)source);
    __m128i b = _mm_load_si128((const __m128i*)(source + 4));
    a = _mm_srai_epi32(a, 31);
    b = _mm_srai_epi32(b, 31);
    a = _mm_shuffle_epi32(a, 0xf5);
    _mm_store_pd((double*)dest->v, _mm_castsi128_pd(a));
    b = _mm_shuffle_epi32(b, 0xf5);
    _mm_store_pd((double*)(dest->v + 4), _mm_castsi128_pd(b));
    return dest;
}

// @f4 0x141f28160  Havok/common/base/math/vector/sse/hksseintvector.inl:120
namespace ns_hkIntVector_setComponent_1 {
class hkIntVector {
public:
    template <int I> void setComponent(int value);
    __m128i m_quad;
};

// src: PC_PDB_2019 0x141f28160
template <>
void hkIntVector::setComponent<1>(int value) {
    m_quad = _mm_insert_epi16(_mm_insert_epi16(m_quad, value, 2), value >> 16, 3);
}
}   // namespace ns_hkIntVector_setComponent_1

// @f4 0x141f28180  Havok/common/base/math/largeint/sse/hksseint64vector4.inl:86
namespace ns_hkInt64Vector4_setComponent_3 {

class hkInt64Vector4
{
public:
    template <int Component>
    void setComponent(__int64 value);

    template <int Mode>
    void setShiftRight(const hkInt64Vector4& v, int shift);

private:
    hkQuadUlong m_quad;
};

// src: PC_PDB_2019 0x141f28180
template <>
void hkInt64Vector4::setComponent<3>(__int64 value)
{
    m_quad.zw = _mm_unpacklo_epi64(
        m_quad.zw,
        _mm_unpacklo_epi64(
            _mm_loadl_epi64(reinterpret_cast<const __m128i*>(&value)),
            _mm_setzero_si128()));
}
}   // namespace ns_hkInt64Vector4_setComponent_3

// @f4 0x141f281c0  Havok/common/base/math/vector/sse/hksseintvector.inl:1781
namespace ns_hkIntVector_setHorizontalMaxS32_3 {
struct hkIntVector
{
    __m128i m_quad;
    void setHorizontalMaxS32(const hkIntVector& v);
};
// src: PC_PDB_2019 0x141f281c0
void hkIntVector::setHorizontalMaxS32(const hkIntVector& v)
{
    __m128i q = v.m_quad;
    __m128i x = _mm_shuffle_epi32(q, 0);
    __m128i y = _mm_shuffle_epi32(q, 0x55);
    __m128i z = _mm_shuffle_epi32(q, 0xaa);
    __m128i m1 = _mm_cmpgt_epi32(x, y);
    __m128i t = _mm_or_si128(_mm_and_si128(m1, x), _mm_andnot_si128(m1, y));
    __m128i m2 = _mm_cmpgt_epi32(t, z);
    m_quad = _mm_or_si128(_mm_and_si128(m2, t), _mm_andnot_si128(m2, z));
}
}   // namespace ns_hkIntVector_setHorizontalMaxS32_3

// @f4 0x141f28230  Havok/common/base/math/largeint/sse/hksseint64vector4.inl:539
namespace ns_hkInt64Vector4_setPermutation_13107 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkQuadUlong
{
    __m128i lower;
    __m128i upper;
};

class hkInt64Vector4
{
public:
    hkQuadUlong m_quad;

    void setPermutation(const hkInt64Vector4& v);
};

void hkInt64Vector4::setPermutation(const hkInt64Vector4& v)
{
    __m128d upper = _mm_load_pd((const double*)&v.m_quad.upper);
    __m128d swapped = _mm_shuffle_pd(upper, upper, 3);
    __m128i value = _mm_castpd_si128(swapped);
    _mm_store_si128(&m_quad.upper, value);
    _mm_store_si128(&m_quad.lower, value);
}
}   // namespace ns_hkInt64Vector4_setPermutation_13107

// @f4 0x141f28250  Havok/common/base/math/largeint/sse/hksseint64vector4.inl:225
namespace ns_hkInt64Vector4_setShiftLeft_4 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkQuadUlong
{
    __m128i unknown000;
    __m128i unknown010;
};

struct hkInt64Vector4
{
    hkQuadUlong m_quad;

    void setShiftLeft(const hkInt64Vector4& v);
};

void hkInt64Vector4::setShiftLeft(const hkInt64Vector4& v)
{
    m_quad.unknown000 = _mm_slli_epi64(v.m_quad.unknown000, 4);
    m_quad.unknown010 = _mm_slli_epi64(v.m_quad.unknown010, 4);
}
}   // namespace ns_hkInt64Vector4_setShiftLeft_4

// @f4 0x141f28270  Havok/common/base/math/largeint/sse/hksseint64vector4.inl:285
namespace ns_hkInt64Vector4_setShiftRight_1 {

class hkInt64Vector4
{
public:
    template <int Component>
    void setComponent(__int64 value);

    template <int Mode>
    void setShiftRight(const hkInt64Vector4& v, int shift);

private:
    hkQuadUlong m_quad;
};

// src: PC_PDB_2019 0x141f28270
template <>
void hkInt64Vector4::setShiftRight<1>(const hkInt64Vector4& v, int shift)
{
    m_quad.xy = _mm_srli_epi64(v.m_quad.xy, shift);
    m_quad.zw = _mm_srli_epi64(v.m_quad.zw, shift);
}
}   // namespace ns_hkInt64Vector4_setShiftRight_1

// @f4 0x141f282a0  Havok/common/base/math/largeint/sse/hksseint64vector4.inl:279

void hkInt64Vector4_setShiftRight_0(hkInt64Vector4* pThis, const hkInt64Vector4* pValue)
{
    pThis->setShiftRight<0>(*pValue);
}

// @f4 0x141f282c0  Havok/common/base/math/largeint/sse/hkssesimdint128.inl:305
void hkSimdInt_128_setShiftRight_25_1(__m128i* result, const __m128i* source)
{
    __m128i shifted = _mm_srli_si128(_mm_load_si128(source), 3);
    __m128i high = _mm_slli_epi64(shifted, 0x3f);
    __m128i low = _mm_srli_epi64(shifted, 1);
    high = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(high), _mm_castsi128_ps(_mm_setzero_si128()), 0x4e));
    _mm_store_si128(result, _mm_or_si128(high, low));
}

// @f4 0x141f282f0  Havok/common/base/math/largeint/sse/hkssesimdint128.inl:311
void hkSimdInt_128_setShiftRight_25(__m128i* result, const __m128i* source)
{
    __m128i shifted = _mm_srli_si128(_mm_load_si128(source), 3);
    __m128i high = _mm_slli_epi64(shifted, 0x3f);
    __m128i low = _mm_srli_epi64(shifted, 1);
    high = _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(high), _mm_castsi128_ps(_mm_setzero_si128()), 0x4e));
    _mm_store_si128(result, _mm_or_si128(high, low));
}

// @f4 0x141f28320  Havok/common/base/container/array/hkarray.h:327
namespace ns_hkArray_hkcdPlanarGeometryPrimitives_Plane_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag {
struct Obj
{
    void* hkArray_hkcdPlanarGeometryPrimitives_Plane_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag();
};

void* Obj::hkArray_hkcdPlanarGeometryPrimitives_Plane_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag()
{
    return this;
}
}   // namespace ns_hkArray_hkcdPlanarGeometryPrimitives_Plane_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f28330  Havok/common/base/container/array/hkarray.h:308
namespace ns_hkArray_hkcdPlanarGeometryPrimitives_Plane_hkContainerHeapAllocator_ctor_hkcdPlanarGeometryPlanesCollection {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArray_hkcdPlanarGeometryPrimitives_Plane_hkContainerHeapAllocator_ctor_hkcdPlanarGeometryPlanesCollection(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArray_hkcdPlanarGeometryPrimitives_Plane_hkContainerHeapAllocator_ctor_hkcdPlanarGeometryPlanesCollection

// @f4 0x141f28350  Havok/common/base/container/array/hkarray.h:291
namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_ctor_hkFinishLoadedObjectFlag {
struct Obj
{
    void* hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_ctor_hkFinishLoadedObjectFlag();
};

void* Obj::hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_ctor_hkFinishLoadedObjectFlag()
{
    return this;
}
}   // namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f28360  Havok/common/base/container/array/hkarray.inl:114
namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_ctor_hkcdPlanarGeometryPlanesCollection {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_ctor_hkcdPlanarGeometryPlanesCollection(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_ctor_hkcdPlanarGeometryPlanesCollection

// @f4 0x141f28380
namespace ns_hkcdPlanarGeometryPredicates_OrientationCacheBase_12_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141f28380)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};


template struct hkArray<Elem>;
}   // namespace ns_hkcdPlanarGeometryPredicates_OrientationCacheBase_12_dtor

// @f4 0x141f283e0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkcdPlanarGeometryPrimitives_Plane_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141f283e0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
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
}   // namespace ns_hkArray_hkcdPlanarGeometryPrimitives_Plane_hkContainerHeapAllocator_dtor

// @f4 0x141f28450  Havok/geometry/collide/datastructures/planar/predicates/hkcdPlanarGeometryPredicates.h:65
namespace ns_hkcdPlanarGeometryPredicates_OrientationCacheBase_12_operator_delete {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

void hkcdPlanarGeometryPredicates_OrientationCacheBase_12_operator_delete(void* p)
{
    if (p != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData* threadData = (ThreadData*)tls;
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)threadData->unk58;
        allocator->blockFree(p, 0x30);
    }
}
}   // namespace ns_hkcdPlanarGeometryPredicates_OrientationCacheBase_12_operator_delete

// @f4 0x141f28490  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.h:25
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkcdPlanarGeometryPlanesCollection_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f284f0
namespace ns_hkcdPlanarGeometryPredicates_OrientationCacheBase_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;


extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};


hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(16)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace ns_hkcdPlanarGeometryPredicates_OrientationCacheBase_scalar_deleting_dtor

// @f4 0x141f28570
namespace ns_hkcdPlanarGeometryPlanesCollection_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdPlanarGeometryPlanesCollection_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkcdPlanarGeometryPlanesCollection_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_scalar_deleting_dtor

// @f4 0x141f285d0  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_append {
struct Plane
{
    __m128 m_iEqn0;
    __m128 m_iEqn1;
    __m128 m_dEqn0;
    __m128 m_dEqn1;
};

struct hkArrayBasePlane
{
    Plane* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_append(void* alloc, const Plane* items, int count);
};

extern "C" void hkArrayUtil_reserve(int* result, void* alloc, void** data, int capacity, int alignment);

void hkArrayBasePlane::hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_append(void* alloc, const Plane* a, int count)
{
    int newSize = m_size + count;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (newSize > capacity)
    {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        if (capacity < newSize)
        {
            int newCapacity = newSize;
            int doubled = capacity * 2;
            if (newSize < doubled)
                newCapacity = doubled;
            int reserveResult;
            hkArrayUtil_reserve(&reserveResult, alloc, (void**)&m_data, newCapacity, 64);
        }
    }
    Plane* dest = m_data + m_size;
    __int64 n = count;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (__int64 i = 0; i < n; ++i)
    {
        Plane* current = dest + i;
        if (current)
            *current = a[i];
    }
    m_size = newSize;
}
}   // namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_append

// @f4 0x141f28690  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f28690)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[8];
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
}   // namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_clearAndDeallocate

// @f4 0x141f286f0  Havok/common/base/container/array/hkarray.inl:418
namespace ns_hkArrayBase_int_expandAt {



namespace hkMemUtil
{
    void memMove(void* dest, const void* src, int numBytes);
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    int* _expandAt(hkMemoryAllocator& alloc, int index, int numtoinsert);
};

// src: PC_PDB_2019 0x141f286f0
template <>
int* hkArrayBase<int>::_expandAt(hkMemoryAllocator& alloc, int index, int numtoinsert)
{
    int oldSize = m_size;
    int newSize = oldSize + numtoinsert;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    int numToMove = oldSize - index;
    if (newSize > capacity && (m_capacityAndFlags & 0x3fffffff) < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil::_reserve(alloc, this, reserveSize, sizeof(int));
    }
    hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index, numToMove * sizeof(int));
    m_size = newSize;
    return m_data + index;
}
}   // namespace ns_hkArrayBase_int_expandAt

// @f4 0x141f28790  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_expandBy {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdPlanarGeometryPrimitives { struct Plane { int64_t m_iEqn[4]; double m_dEqn[4]; }; }
typedef hkcdPlanarGeometryPrimitives::Plane GPlane;

// src: PC_PDB_2019 0x141f28790
template <>
GPlane* hkArrayBase<GPlane>::_expandBy(hkMemoryAllocator& alloc, int n) {
    const int oldSize = m_size;
    _reserve(alloc, oldSize + n);
    m_size += n;
    return m_data + oldSize;
}
}   // namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_expandBy

// @f4 0x141f28800  Havok/common/base/container/array/hkarray.inl:192
namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_optimizeCapacity {
class hkMemoryAllocator;

inline int hkNextPowerOf2(unsigned int in)
{
	in -= 1;
	in |= in >> 16;
	in |= in >> 8;
	in |= in >> 4;
	in |= in >> 2;
	in |= in >> 1;
	return in + 1;
}

struct hkArrayUtil
{
	static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* inplaceMem, int requestedCapacity);
};

namespace hkcdPlanarGeometryPrimitives { struct Plane { uint8_t raw[0x40]; }; }

template <class T> class hkArrayBase
{
public:
	int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }
	void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, unsigned int shrinkExact);
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f28800
template <>
void hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, unsigned int shrinkExact)
{
	const int totalCapacity = shrinkExact ? numFreeElemsLeft + m_size : hkNextPowerOf2(m_size + numFreeElemsLeft);
	if (totalCapacity < getCapacity())
		hkArrayUtil::_reduce(alloc, this, sizeof(hkcdPlanarGeometryPrimitives::Plane), 0, totalCapacity);
}
}   // namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_optimizeCapacity

// @f4 0x141f28870  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f28870
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_reserve

// @f4 0x141f288c0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f288c0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkcdPlanarGeometryPrimitives_Plane_setSize

// @f4 0x141f28960  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_Plane {
// src: PC_PDB_2019 0x140060630 (twin 0x141f28960)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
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
}   // namespace ns_hkArray_clearAndDeallocate_Plane

// @f4 0x141f289c0  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.inl:138
namespace ns_hkcdPlanarGeometryPlanesCollection_clearCaches {
struct hkcdPlanarGeometryPlanesCollection;
struct Object2;
struct hkMemoryAllocator;
struct Object4;
struct Object5;

struct hkcdPlanarGeometryPlanesCollection
{
    uint8_t pad0[0x30];
    Object2* m_cache; // +0x30
    void clearCaches();
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58; // +0x58
};

struct Object5
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void hkcdPlanarGeometryPlanesCollection::clearCaches()
{
    void* value3 = m_cache;
    if (m_cache != 0)
    {
        Object2* value = m_cache;
        int value2 = m_cache->mc;
        m_cache->m8 = 0;
        if (value2 >= 0)
        {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(value->m0, (value2 & 0x3fffffff) * 0x10);
        }
        value->m0 = 0;
        value->mc = 0x80000000;
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->blockFree(value, 0x30);
        m_cache = 0;
        value3 = value;
    }
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_clearCaches

// @f4 0x141f29070  Havok/common/base/container/array/hkarray.h:353
namespace ns_hkArray_int_hkContainerHeapAllocator_expandAt {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

namespace hkMemUtil
{
    void memMove(void* dest, const void* src, int numBytes);
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const
    {
        return m_capacityAndFlags & 0x3fffffff;
    }

    __forceinline hkResult reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(Element));
        }
        return HK_SUCCESS;
    }

    __forceinline Element* _expandAt(hkMemoryAllocator& alloc, int index, int numtoinsert)
    {
        const int newsize = numtoinsert + m_size;
        const int numtomove = m_size - index;
        if (newsize > getCapacity())
        {
            reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index, numtomove * sizeof(Element));
        m_size = newsize;
        return m_data + index;
    }
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    int* expandAt(int i, int n);
};

// src: PC_PDB_2019 0x141f29070
template <>
int* hkArray<int, hkContainerHeapAllocator>::expandAt(int i, int n)
{
    return _expandAt(hkContainerHeapAllocator_s_alloc, i, n);
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_expandAt

// @f4 0x141f29120  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_expandBy_Plane {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    T* expandBy(int n);
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

namespace hkcdPlanarGeometryPrimitives { struct Plane { int64_t m_iEqn[4]; double m_dEqn[4]; }; }
typedef hkcdPlanarGeometryPrimitives::Plane GPlane;

// src: PC_PDB_2019 0x141f29120
template <>
GPlane* hkArray<GPlane, hkContainerHeapAllocator>::expandBy(int n) {
    const int oldSize = this->m_size;
    this->_reserve(hkContainerHeapAllocator::get(), oldSize + n);
    this->m_size += n;
    return this->m_data + oldSize;
}
}   // namespace ns_hkArray_expandBy_Plane

// @f4 0x141f291a0  Havok/common/base/container/array/hkarray.h:344
namespace ns_hkArray_optimizeCapacity_hkcdPlanarGeometryPrimitives {
extern void* hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* owner, uint32_t itemSize, uint32_t unused, uint32_t newCapacity);

struct HashTable
{
    void* entries;
    uint32_t count;
    uint32_t capacityBits;
};

void hkArray_optimizeCapacity_hkcdPlanarGeometryPrimitives(HashTable* table, uint32_t numFreeElemsLeft, uint32_t shrinkExact)
{
    uint32_t newCapacity;
    if (shrinkExact != 0)
    {
        newCapacity = numFreeElemsLeft + table->count;
    }
    else
    {
        uint32_t v = numFreeElemsLeft - 1 + table->count;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        newCapacity = v + 1;
    }

    if ((int32_t)newCapacity < (int32_t)(table->capacityBits & 0x3fffffff))
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, table, 0x40, 0, newCapacity);
    }
}
}   // namespace ns_hkArray_optimizeCapacity_hkcdPlanarGeometryPrimitives

// @f4 0x141f29210  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_Plane {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141f29210
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_reserve_Plane

// @f4 0x141f29270  Havok/common/base/math/largeint/sse/hksseint64vector4.inl:38
// addr: 0x141f29270
// src: Fallout standard vector store implementation

struct DataBlock {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
};

void hkInt64Vector4_set(DataBlock* dst, uint64_t rdx, uint64_t r8, uint64_t r9, uint64_t stack50)
{
    __m128i x0;
    x0.m128i_u64[0] = rdx;
    x0.m128i_u64[1] = r8;

    __m128i x1;
    x1.m128i_u64[0] = r9;
    x1.m128i_u64[1] = stack50;

    _mm_store_si128((__m128i*)&dst->v0, x0);
    _mm_store_si128((__m128i*)&dst->v2, x1);
}

// @f4 0x141f29e70  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_Plane {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f29e70
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_setSize_Plane

// @f4 0x141f2a2a0  Havok/common/base/math/largeint/sse/hksseint64vector4.inl:758
namespace ns_hkInt64Vector4_setUnsignedDiv {

class hkInt64Vector4
{
public:
    void setUnsignedDiv(const hkInt64Vector4& a, const hkInt64Vector4& b);

private:
    hkQuadUlong m_quad;
};

// src: PC_PDB_2019 0x141f2a2a0
void hkInt64Vector4::setUnsignedDiv(const hkInt64Vector4& a, const hkInt64Vector4& b)
{
    __declspec(align(16)) const unsigned __int64 quotients[4] = {
        a.m_quad.xy.m128i_u64[0] / b.m_quad.xy.m128i_u64[0],
        a.m_quad.xy.m128i_u64[1] / b.m_quad.xy.m128i_u64[1],
        a.m_quad.zw.m128i_u64[0] / b.m_quad.zw.m128i_u64[0],
        a.m_quad.zw.m128i_u64[1] / b.m_quad.zw.m128i_u64[1]
    };
    m_quad.xy = _mm_load_si128(reinterpret_cast<const __m128i*>(quotients));
    m_quad.zw = _mm_load_si128(reinterpret_cast<const __m128i*>(quotients + 2));
}
}   // namespace ns_hkInt64Vector4_setUnsignedDiv

// @f4 0x141f2a7b0  Havok/common/base/container/array/hkarray.inl:590
void hkArray_hkcdPlanarGeometryPrimitives_Plane_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *self;
  *self = *a;
  *a = value2;
  value1 = *(uint32_t *)(self + 1);
  *(uint32_t *)(self + 1) = *(uint32_t *)(a + 1);
  *(uint32_t *)(a + 1) = value1;
  value1 = *(uint32_t *)((int64_t)self + 0xc);
  *(uint32_t *)((int64_t)self + 0xc) = *(uint32_t *)((int64_t)a + 0xc);
  *(uint32_t *)((int64_t)a + 0xc) = value1;
  return;
}
