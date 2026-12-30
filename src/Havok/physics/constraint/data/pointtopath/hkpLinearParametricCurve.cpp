// Functions of Havok/physics/constraint/data/pointtopath/hkpLinearParametricCurve in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <emmintrin.h>
#include "types/hkpParametricCurve.h"

// @f4 0x141f745a0  Havok/physics/constraint/data/pointtopath/hkpLinearParametricCurve.cpp:15
namespace ns_hkpLinearParametricCurve_ctor {
extern __m128 g_vectorfConstants_30_m128_f32_0;

struct hkCounts {
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    int size;
    int capacityAndFlags;
    hkCounts() throw() : size(0), capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
};
struct hkArrayEmpty {
    void* data;
    hkCounts counts;
    hkArrayEmpty() throw() : data(0) {}
};

struct Flag { uint8_t v; Flag() throw() : v(0) {} };

struct Header {
    uint16_t memSize;           // 0x08
    uint16_t refCount;          // 0x0a
    char pad0c[4];
    float smoothingFactor;      // 0x10
    Header() throw() : memSize(1), refCount(0xffff), smoothingFactor(0.01f) {}
};

// src: RTTI.
class hkpLinearParametricCurve : public Header {
public:
    hkpLinearParametricCurve() throw();
    virtual void v0();
private:
    Flag closedLoop;         // 0x14
    char pad15[0xb];
    __m128 dirNotParallelToTangentAlongWholePath;   // 0x20
    hkArrayEmpty points;      // 0x30
    hkArrayEmpty distance;    // 0x40
};

hkpLinearParametricCurve::hkpLinearParametricCurve() throw()
{
    dirNotParallelToTangentAlongWholePath = g_vectorfConstants_30_m128_f32_0;
}
}   // namespace ns_hkpLinearParametricCurve_ctor

// @f4 0x141f745f0  Havok/physics/constraint/data/pointtopath/hkpLinearParametricCurve.cpp:22
namespace ns_hkpLinearParametricCurve_getPoint {

class hkpLinearParametricCurve : public hkpParametricCurve
{
public:
    virtual void getPoint(float t, hkVector4f& pointOnCurve) const;

private:
    float m_smoothingFactor;
    hkBool m_closedLoop;
    hkVector4f m_dirNotParallelToTangentAlongWholePath;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
    hkArray<float, hkContainerHeapAllocator> m_distance;
};

// src: PC_PDB_2019 0x141f745f0
void hkpLinearParametricCurve::getPoint(float t, hkVector4f& pointOnCurve) const
{
    const int index = hkMath::max2(0, hkMath::hkFloatToInt(t));
    const int nextIndex = index + 1;
    const hkSimdFloat32 fraction = hkSimdFloat32::fromFloat(t) -
        hkSimdFloat32::fromInt32(index);

    if (nextIndex < m_points.getSize())
    {
        pointOnCurve.setInterpolate(m_points[index], m_points[nextIndex], fraction);
    }
    else
    {
        pointOnCurve = m_points[index];
    }
}
}   // namespace ns_hkpLinearParametricCurve_getPoint

// @f4 0x141f74a20  Havok/physics/constraint/data/pointtopath/hkpLinearParametricCurve.cpp:181
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkpLinearParametricCurve_getTangent {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hkpLinearParametricCurve : public hkReferencedObject {
public:
    virtual void getTangent(float t, hkVector4f& tangent) const;
    float m_smoothingFactor;
    hkVector4f m_dirNotParallelToTangent;
    hkArray<hkVector4f> m_points;
};

// src: PC_PDB_2019 0x141f74a20
void hkpLinearParametricCurve::getTangent(float t, hkVector4f& tangent) const
{
    hkSimdFloat32 position = hkSimdFloat32::fromFloat(t);
    hkSimdFloat32 smoothing = hkSimdFloat32::fromFloat(m_smoothingFactor);
    hkSimdFloat32 inverse;
    inverse.setReciprocal(smoothing);
    int start;
    position.storeSaturateInt32(&start);
    if (start < 0) start = 0;
    int end = start + 1;
    if (end >= m_points.getSize()) {
        end = m_points.getSize() - 1;
        start = end - 1;
    }
    tangent.setSub(m_points[end], m_points[start]);
    tangent.normalize<3>();
    hkSimdFloat32 distance = position - hkSimdFloat32::fromInt32(start);
    if (distance.isLess(smoothing) && start > 0) {
        --start;
        --end;
        hkVector4f previous;
        previous.setSub(m_points[end], m_points[start]);
        previous.normalize<3>();
        tangent.setInterpolate(tangent, previous, (smoothing - distance) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>() * inverse);
        tangent.normalize<3>();
    }
    distance = hkSimdFloat32::fromInt32(end) - position;
    if (distance.isLess(smoothing) && end < m_points.getSize() - 1) {
        hkVector4f next;
        next.setSub(m_points[end + 1], m_points[start + 1]);
        next.normalize<3>();
        tangent.setInterpolate(tangent, next, (smoothing - distance) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>() * inverse);
        tangent.normalize<3>();
    }
}
}   // namespace ns_hkpLinearParametricCurve_getTangent
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f74d50  Havok/physics/constraint/data/pointtopath/hkpLinearParametricCurve.cpp:241
namespace ns_hkpLinearParametricCurve_getStart {
// src: PC_PDB_2019 0x141f74d50
class hkpLinearParametricCurve {
public:
    virtual float getStart() const;
};

float hkpLinearParametricCurve::getStart() const
{
    return 0.0f;
}
}   // namespace ns_hkpLinearParametricCurve_getStart

// @f4 0x141f74d60  Havok/physics/constraint/data/pointtopath/hkpLinearParametricCurve.cpp:248
struct CountHolder
{
    uint8_t unk00[0x38];
    int count;
};

float hkpLinearParametricCurve_getEnd(CountHolder* holder)
{
    return (float)(holder->count - 1);
}

// @f4 0x141f74d80  Havok/physics/constraint/data/pointtopath/hkpLinearParametricCurve.cpp:255
namespace ns_hkpLinearParametricCurve_getLengthFromStart {
typedef uint32_t hkUint32;







namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline int hkFloatToInt(const float& r) { return _mm_cvtt_ss2si(_mm_load_ss(&r)); }
}


class hkpLinearParametricCurve : public hkpParametricCurve
{
public:
    virtual float getLengthFromStart(float t) const;

    float m_smoothingFactor;
    hkBool m_closedLoop;
    hkVector4f m_dirNotParallelToTangentAlongWholePath;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
    hkArray<float, hkContainerHeapAllocator> m_distance;
};

// Distance along the curve at parameter t (integer part picks the segment, the fraction interpolates it).
// src: PC_PDB_2019 0x141f74d80
float hkpLinearParametricCurve::getLengthFromStart(float t) const
{
    int i = hkMath::hkFloatToInt(t);
    if (i < 0)
        i = 0;
    float segmentLength;
    if (i >= m_points.getSize() - 1)
    {
        i = m_points.getSize() - 1;
        segmentLength = m_distance[i] - m_distance[i - 1];
    }
    else
    {
        segmentLength = m_distance[i + 1] - m_distance[i];
    }
    return m_distance[i] + (t - float(i)) * segmentLength;
}
}   // namespace ns_hkpLinearParametricCurve_getLengthFromStart

// @f4 0x141f74e00  Havok/physics/constraint/data/pointtopath/hkpLinearParametricCurve.cpp:279
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpLinearParametricCurve_getBinormal {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern float real_3f7ae148;
extern const __declspec(align(16)) int hkMath_hkSse_floatThree[4];
extern const __declspec(align(16)) int hkMath_hkSse_floatHalf[4];


class hkpLinearParametricCurve : public hkpParametricCurve
{
public:
	void getBinormal(float t, hkVector4f& up) const;  // src: PC_PDB_2019 0x141f74e00

	float m_smoothingFactor;
	bool m_closedLoop;
	hkVector4f m_dirNotParallelToTangentAlongWholePath;
};

void hkpLinearParametricCurve::getBinormal(float t, hkVector4f& up) const
{
	hkVector4f tangent;
	getTangent(t, tangent);

	__m128 scaled = _mm_mul_ps(g_vectorfConstants_30_m128_f32_0, tangent.m_quad);
	__m128 projection = _mm_add_ps(_mm_shuffle_ps(scaled, scaled, 0x55), _mm_shuffle_ps(scaled, scaled, 0x00));
	projection = _mm_add_ps(projection, _mm_shuffle_ps(scaled, scaled, 0xaa));

	if (!(_mm_cvtss_f32(projection) >= real_3f7ae148))
	{

		__m128 dir = m_dirNotParallelToTangentAlongWholePath.m_quad;
		__m128 dirSwizzled = _mm_mul_ps(_mm_shuffle_ps(dir, dir, 0xC9), tangent.m_quad);
		__m128 tangentSwizzled = _mm_mul_ps(_mm_shuffle_ps(tangent.m_quad, tangent.m_quad, 0xC9), dir);
		__m128 cross = _mm_sub_ps(dirSwizzled, tangentSwizzled);
		up.m_quad = _mm_shuffle_ps(cross, cross, 0xC9);
	}
	else
	{

		__m128 withoutX = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(tangent.m_quad), 4), 4));
		__m128 tangentSquared = _mm_mul_ps(tangent.m_quad, tangent.m_quad);
		__m128 permuted0 = _mm_shuffle_ps(withoutX, withoutX, 0xF1);
		__m128 permuted1 = _mm_shuffle_ps(withoutX, withoutX, 0xCE);

		__m128 len0 = _mm_add_ps(_mm_shuffle_ps(tangentSquared, tangentSquared, 0x55),
		                         _mm_shuffle_ps(tangentSquared, tangentSquared, 0x00));
		__m128 permuted1Squared = _mm_mul_ps(permuted1, permuted1);
		__m128 len1 = _mm_add_ps(_mm_shuffle_ps(permuted1Squared, permuted1Squared, 0x4E), permuted1Squared);
		len1 = _mm_add_ps(_mm_shuffle_ps(len1, len1, 0xB1), len1);

		__m128 useSecond = _mm_cmplt_ps(len0, len1);
		__m128 signFlip = _mm_castsi128_ps(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1));
		__m128 first = _mm_xor_ps(permuted0, signFlip);
		__m128 second = _mm_xor_ps(signFlip, permuted1);
		up.m_quad = _mm_or_ps(_mm_andnot_ps(useSecond, first), _mm_and_ps(second, useSecond));
	}

	up.normalize<3, HK_ACC_MID, HK_SQRT_SET_ZERO>();
}
}   // namespace ns_hkpLinearParametricCurve_getBinormal
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f74f40  Havok/physics/constraint/data/pointtopath/hkpLinearParametricCurve.cpp:48
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x14];
    unsigned char m14; // +0x14
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkpLinearParametricCurve_isClosedLoop(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m14;
    return apArg2;
}

// @f4 0x141f74f50  Havok/physics/constraint/data/pointtopath/hkpLinearParametricCurve.cpp:298
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
// src: rebuilt from the listing and PDB layouts
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkpLinearParametricCurve;
// Havok/physics/constraint/data/pointtopath/hkplinearparametriccurve.h:17  (size 0x50)
class hkpLinearParametricCurve : public hkpParametricCurve
{
public:
    void addPoint(hkVector4f const & p);   // the target
    float m_smoothingFactor;   // 0x10
    hkBool m_closedLoop;   // 0x14
    hkVector4f m_dirNotParallelToTangentAlongWholePath;   // 0x20
    hkArray<hkVector4f,hkContainerHeapAllocator> m_points;   // 0x30
    hkArray<float,hkContainerHeapAllocator> m_distance;   // 0x40
};


void hkpLinearParametricCurve::addPoint(const hkVector4f& p)
{
    m_points.pushBack(p);
    if (m_points.getSize() == 1)
    {
        m_distance.pushBack(0.0f);
    }
    else
    {
        hkVector4f diff = p; diff.sub(m_points[m_points.getSize() - 2]);
        hkReal len = diff.length<3>().getReal();
        m_distance.pushBack(len + m_distance[m_distance.getSize() - 1]);
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f750d0  Havok/physics/constraint/data/pointtopath/hkpLinearParametricCurve.cpp:336
namespace ns_hkpLinearParametricCurve_getPointsToDraw {

struct hkArrayBaseVector4f
{
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkArrayVector4f
{
    hkArrayBaseVector4f m_storage;
};

struct hkArrayBaseFloat
{
    float* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkArrayFloat
{
    hkArrayBaseFloat m_storage;
};


extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];

class hkpParametricCurve
{
public:
    virtual ~hkpParametricCurve();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getPoint();
    virtual void getNearestPoint();
    virtual void getTangent();
    virtual void getStart();
    virtual void getEnd();
    virtual void getLengthFromStart();
    virtual void getBinormal();
    virtual void isClosedLoop();
    virtual void getPointsToDraw(hkArrayVector4f& pathPoints) const;
};

class hkpLinearParametricCurve : public hkpParametricCurve
{
public:
    float m_smoothingFactor;
    int m_closedLoop;
    uint8_t pad14[12];
    hkVector4f m_dirNotParallelToTangentAlongWholePath;
    hkArrayVector4f m_points;
    hkArrayFloat m_distance;

    virtual void getPointsToDraw(hkArrayVector4f& pathPoints) const;
};

// src: PC_PDB_2019 0x141f750d0
void hkpLinearParametricCurve::getPointsToDraw(hkArrayVector4f& pathPoints) const
{
    int oldCapacityAndFlags = pathPoints.m_storage.m_capacityAndFlags;
    int oldCapacity = oldCapacityAndFlags & 0x3fffffff;
    if (oldCapacity < m_points.m_storage.m_size)
    {
        if (oldCapacityAndFlags >= 0)
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(pathPoints.m_storage.m_data, oldCapacity * 16);
        int allocSize = m_points.m_storage.m_size * 16;
        pathPoints.m_storage.m_data = (hkVector4f*)reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufAlloc(allocSize);
        pathPoints.m_storage.m_capacityAndFlags = allocSize / 16;
    }
    int count = m_points.m_storage.m_size;
    hkVector4f* dst = pathPoints.m_storage.m_data;
    pathPoints.m_storage.m_size = count;
    hkVector4f* src = m_points.m_storage.m_data;
    for (int i = 0; i < count; ++i)
        *(__m128*)&dst[i] = *(__m128*)&src[i];
}
}   // namespace ns_hkpLinearParametricCurve_getPointsToDraw

// @f4 0x141f753d0  Havok/physics/constraint/data/pointtopath/hkpLinearParametricCurve.h:21
namespace ns_hkpLinearParametricCurve_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkpLinearParametricCurve_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkpLinearParametricCurve_operator_new
