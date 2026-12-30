// Functions of Havok/common/internal/geometryprocessing/hkGeometryProcessing in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include "havok_base.h"
#include <new>
#include "BSTArray.h"
#include "shared/BuildEdge.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/ItemList.h"
#include "shared/StackAlloc.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/HeapAlloc.h"
#include "shared/hkArr.h"
#include "shared/Edge.h"
#include "types/hkGeometryProcessing.h"

// @f4 0x141803180  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:490
namespace ns_hkMath_quadAtan_hkGeometryProcessing {
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_floatTwo;
extern const __m128 a1_hkGeometryProcessing;
extern const __m128 a0_hkGeometryProcessing;
extern const __m128 b1_hkGeometryProcessing;
extern const __m128 b0_hkGeometryProcessing;
extern const __m128 d1_hkGeometryProcessing;
extern const __m128 d0_hkGeometryProcessing;
extern const __m128 e1_hkGeometryProcessing;
extern const __m128 e0_hkGeometryProcessing;

namespace hkMath
{
	// src: PC_PDB_2019 0x141803180
	__m128 __cdecl quadAtan(const __m128& inX)
	{
		__m128 x = inX;

		__m128 sign = _mm_and_ps(hkMath_hkSse_signMask, x);
		__m128 xabs = _mm_andnot_ps(hkMath_hkSse_signMask, x);

		const __m128 rb = _mm_rcp_ps(x);
		const __m128 rbr = _mm_mul_ps(x, rb);
		const __m128 d = _mm_sub_ps(hkMath_hkSse_floatTwo, rbr);
		__m128 inv_x = _mm_mul_ps(rb, d);
		inv_x = _mm_xor_ps(inv_x, hkMath_hkSse_signMask);

		__m128 select = _mm_cmpgt_ps(xabs, hkMath_hkSse_floatOne);

		sign = _mm_or_ps(sign, hkMath_hkSse_piOver2);
		__m128 bias = _mm_and_ps(sign, select);

		x = _mm_or_ps(_mm_andnot_ps(select, x), _mm_and_ps(select, inv_x));

		__m128 z = _mm_mul_ps(x, x);
		__m128 zm = _mm_mul_ps(z, x);
		bias = _mm_add_ps(bias, x);

		__m128 y = _mm_add_ps(_mm_mul_ps(z, a1_hkGeometryProcessing), a0_hkGeometryProcessing);
		__m128 z0 = _mm_add_ps(z, b1_hkGeometryProcessing);
		__m128 z1 = _mm_add_ps(z, d1_hkGeometryProcessing);
		__m128 z2 = _mm_add_ps(z, e1_hkGeometryProcessing);
		__m128 y0 = _mm_add_ps(_mm_mul_ps(z0, z), b0_hkGeometryProcessing);
		__m128 y1 = _mm_add_ps(_mm_mul_ps(z1, z), d0_hkGeometryProcessing);
		__m128 y2 = _mm_add_ps(_mm_mul_ps(z2, z), e0_hkGeometryProcessing);
		y = _mm_mul_ps(zm, y);
		y0 = _mm_mul_ps(y1, y0);
		y2 = _mm_mul_ps(y, y2);
		y0 = _mm_add_ps(_mm_mul_ps(y0, y2), bias);

		return y0;
	}
}
}   // namespace ns_hkMath_quadAtan_hkGeometryProcessing

// @f4 0x1418033f0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1721
namespace ns_hkMath_quadSinCos_hkGeometryProcessing {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x1418033f0
void quadSinCos(__m128 inX, __m128& s, __m128& c) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 sign_bit_sin = _mm_and_ps(inX, hkMath_hkSse_signMask);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm4 = emm2;

    __m128i poly_i = _mm_and_si128(emm2, two);

    __m128i swap_sign_sin = _mm_and_si128(emm2, four);
    swap_sign_sin = _mm_slli_epi32(swap_sign_sin, 29);

    emm4 = _mm_sub_epi32(emm4, two);
    emm4 = _mm_andnot_si128(emm4, four);
    emm4 = _mm_slli_epi32(emm4, 29);

    sign_bit_sin = _mm_xor_ps(_mm_castsi128_ps(swap_sign_sin), sign_bit_sin);
    __m128 sign_bit_cos = _mm_castsi128_ps(emm4);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(xmm1, x);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = hkMath_hkSse_floatHalf;
    tmp = _mm_mul_ps(tmp, z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    poly_i = _mm_cmpeq_epi32(poly_i, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(poly_i);
    __m128 ysin2 = _mm_and_ps(poly_mask, y2);
    __m128 ysin1 = _mm_andnot_ps(poly_mask, y1);
    y2 = _mm_sub_ps(y2, ysin2);
    y1 = _mm_sub_ps(y1, ysin1);

    __m128 yc = _mm_add_ps(y2, y1);
    __m128 ys = _mm_add_ps(ysin1, ysin2);

    yc = _mm_min_ps(yc, hkMath_hkSse_floatOne);
    ys = _mm_min_ps(ys, hkMath_hkSse_floatOne);

    s = _mm_xor_ps(sign_bit_sin, ys);
    c = _mm_xor_ps(sign_bit_cos, yc);
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadSinCos_hkGeometryProcessing

// @f4 0x141803570  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1831
namespace ns_hkMath_quadAsin_hkGeometryProcessing {
// src: PC_PDB_2019 0x141803570 (hkMath::quadAsin, a copy inlined into hkGeometryProcessing.cpp; named after its
// address like the other per-unit copies). Four-lane asin: |x| clamped to 1; near 0 it returns x itself, above 0.5
// it uses asin(x) = pi/2 - 2*asin(sqrt((1-x)/2)), otherwise the polynomial in x^2; the sign is put back at the end.

extern const __m128 hkMath_hkSse_signMask;   // sign mask (0x80000000)
extern const __m128 hkMath_hkSse_piOver2;   // pi / 2
extern const __m128 hkMath_hkSse_floatOne;   // 1.0f
extern const __m128 hkMath_hkSse_floatHalf;   // 0.5f
extern const __m128 linearLimit_hkGeometryProcessing;   // linearLimit
extern const __m128 coeff4_hkGeometryProcessing;   // coeff4
extern const __m128 coeff3_hkGeometryProcessing;   // coeff3
extern const __m128 coeff2_hkGeometryProcessing;   // coeff2
extern const __m128 coeff1_hkGeometryProcessing;   // coeff1
extern const __m128 coeff0_hkGeometryProcessing;   // coeff0

namespace hkMath
{
    __m128 LocalQuadAsin(__m128 xx);
}

__m128 hkMath::LocalQuadAsin(__m128 xx)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    const __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    x = _mm_min_ps(hkMath_hkSse_floatOne, x);

    const __m128 linearMask = _mm_cmplt_ps(x, linearLimit_hkGeometryProcessing);
    const __m128 z = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, x), hkMath_hkSse_floatHalf);
    const __m128 bigMask = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);

    const __m128 s = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(z), bigMask), _mm_andnot_ps(bigMask, x));
    const __m128 z2 = _mm_or_ps(_mm_andnot_ps(bigMask, _mm_mul_ps(x, x)), _mm_and_ps(bigMask, z));

    __m128 poly = _mm_mul_ps(coeff4_hkGeometryProcessing, z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff3_hkGeometryProcessing), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff2_hkGeometryProcessing), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff1_hkGeometryProcessing), z2);
    poly = _mm_mul_ps(_mm_add_ps(poly, coeff0_hkGeometryProcessing), z2);
    const __m128 res = _mm_add_ps(_mm_mul_ps(poly, s), s);

    const __m128 big = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(res, res));
    const __m128 sel = _mm_or_ps(_mm_and_ps(big, bigMask), _mm_andnot_ps(bigMask, res));
    const __m128 result = _mm_or_ps(_mm_andnot_ps(linearMask, sel), _mm_and_ps(linearMask, x));
    return _mm_xor_ps(result, sign);
}
}   // namespace ns_hkMath_quadAsin_hkGeometryProcessing

// @f4 0x141803670  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2043
namespace ns_hkMath_quadAcos_hkGeometryProcessing {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_hkGeometryProcessing;
extern "C" const __m128 coeff4_hkGeometryProcessing;
extern "C" const __m128 coeff3_hkGeometryProcessing;
extern "C" const __m128 coeff2_hkGeometryProcessing;
extern "C" const __m128 coeff1_hkGeometryProcessing;
extern "C" const __m128 coeff0_hkGeometryProcessing;

namespace hkMath {

// src: PC_PDB_2019 0x141803670
__m128 quadAcos(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_hkGeometryProcessing);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_hkGeometryProcessing);
    p = _mm_add_ps(p, coeff3_hkGeometryProcessing);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_hkGeometryProcessing);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_hkGeometryProcessing);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_hkGeometryProcessing);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = hkMath_hkSse_piOver2;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadAcos_hkGeometryProcessing

// @f4 0x141803990  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:195
namespace ns_hkGeometryProcessing_SurfaceSampler_addGeometry {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


struct hkResult
{
    int m_value;
};

extern "C" hkResult hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);


struct hkGeometry
{
    char pad00[0x10];
    hkVector4f* m_vertices;
    int m_vertexCount;
    int m_vertexCapacity;
    int* m_triangles;
    int m_triangleCount;
    int m_triangleCapacity;
};

namespace hkGeometryProcessing
{
    struct SurfaceSampler
    {
        struct Element
        {
            hkVector4f m_position;
            int m_index;
        };

        Element* m_elements;
        int m_elementCount;
        int m_elementCapacity;
        float m_domain;

        void addElement(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, int index);
        void addGeometry(const hkGeometry& geometry, int baseIndex);
    };
}

extern "C" void hkGeometryProcessing_SurfaceSampler_addElement(hkGeometryProcessing::SurfaceSampler* sampler, const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, int index);

// src: PC_PDB_2019 0x141803990
void hkGeometryProcessing::SurfaceSampler::addGeometry(const hkGeometry& geometry, int baseIndex)
{
    int required = m_elementCount + geometry.m_triangleCount;
    int capacity = m_elementCapacity & 0x3fffffff;
    if (capacity < required)
    {
        int doubled = capacity + capacity;
        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, this, required < doubled ? doubled : required, 8);
    }

    for (int i = 0; i < geometry.m_triangleCount; ++i)
    {
        int* triangle = geometry.m_triangles + i * 4;
        hkGeometryProcessing_SurfaceSampler_addElement(
            this,
            geometry.m_vertices[triangle[0]],
            geometry.m_vertices[triangle[1]],
            geometry.m_vertices[triangle[2]],
            i + baseIndex);
    }
}
}   // namespace ns_hkGeometryProcessing_SurfaceSampler_addGeometry

// @f4 0x141803a50  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:208
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkGeometryProcessing_SurfaceSampler_addElement {
// src: rebuilt from the listing and PDB layouts (hkGeometryProcessing.cpp is not in the SDK)
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkGeometryProcessing;
struct hkGeometryProcessing
{
    struct SurfaceSampler;
    struct SurfaceSampler
    {
        struct Element;
        struct Element
        {
            float m_value;   // 0x0
            int m_index;   // 0x4
        };
        void addElement(hkVector4f const & a, hkVector4f const & b, hkVector4f const & c, int index);   // the target
        hkArray<hkGeometryProcessing::SurfaceSampler::Element,hkContainerHeapAllocator> m_elements;   // 0x0
        float m_domain;   // 0x10
    };
};

void hkGeometryProcessing::SurfaceSampler::addElement(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, int index)
{
    Element& e = m_elements.expandOne();
    e.m_index = index;
    e.m_value = m_domain;
    hkVector4f ab = b; hkVector4f ac = c;
    ac.sub(a); ab.sub(a);
    hkVector4f n; n.setCross(ab, ac);    m_domain += n.length<3>().getReal();
}
}   // namespace ns_hkGeometryProcessing_SurfaceSampler_addElement
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141803c10  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:247
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkGeometryProcessing_SurfaceSampler_getSample {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkGeometryProcessing {
struct Prng {
    unsigned m_x, m_y, m_z, m_w, m_c;

    __forceinline float nextFloat() {
        m_y ^= m_y << 5;
        m_y ^= m_y >> 7;
        m_y ^= m_y << 22;
        int sum = static_cast<int>(m_z + m_w + m_c);
        m_z = m_w;
        m_c = sum < 0;
        m_w = sum & 0x7fffffff;
        m_x += 0x542023ab;
        return static_cast<float>(m_x + m_y + m_w) * 2.3283064365386963e-10f;
    }
};

struct SurfaceSampler {
    struct Element {
        float m_value;
        int m_index;
    };
    hkArray<Element> m_elements;
    float m_domain;
    int getSample(Prng& prng, hkVector4f& baryCenter) const;
};

// The search receives the sampler as its first argument and the scaled value as its second.
// @f4-second-body 0x141803b90
int hkGeometryProcessing_SurfaceSampler_searchElement(const SurfaceSampler* sampler, float value) {
    int lo = 0;
    int hi = sampler->m_elements.getSize() - 1;
    int found = -1;
    if (hi >= 0) {
        do {
            int mid = (lo + hi) >> 1;
            if (lo < hi && sampler->m_elements[mid].m_value > value)
                hi = mid;
            else if (lo < hi && sampler->m_elements[mid].m_value < value)
                lo = mid + 1;
            else
                found = mid;
        } while (found < 0);
        while (value < sampler->m_elements[found].m_value && found)
            --found;
    }
    return found;
}

// src: PC_PDB_2019 0x141803c10
int SurfaceSampler::getSample(Prng& prng, hkVector4f& baryCenter) const {
    const Element& element = m_elements[hkGeometryProcessing_SurfaceSampler_searchElement(this, prng.nextFloat() * m_domain)];
    hkSimdFloat32 r = hkSimdFloat32::fromFloat(prng.nextFloat()).sqrt<HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    hkSimdFloat32 s = hkSimdFloat32::fromFloat(prng.nextFloat());
    hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    baryCenter.set(one - r, (one - s) * r, r * s, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    return element.m_index;
}
}
}   // namespace ns_hkGeometryProcessing_SurfaceSampler_getSample
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141803f40  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:332

// src: PC_PDB_2019 0x141803f40
hkSimdFloat32 hkGeometryProcessing::squaredDistanceFromPointToLine(hkVector4f const& p, hkVector4f const& p0, hkVector4f const& p1, hkSimdFloat32& toi)
{
	hkVector4f diff;
	diff.setSub(p0, p);
	hkVector4f dir;
	dir.setSub(p1, p0);
	hkSimdFloat32 ratio = diff.dot<3>(dir) / dir.lengthSquared<3>();
	hkSimdFloat32 zero;
	zero.setZero();
	toi = zero - ratio;
	toi.setClamped(toi, zero, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	hkVector4f closest;
	closest.setAddMul(diff, dir, toi);
	return closest.lengthSquared<3>();
}

// @f4 0x141804000  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:345
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo


// src: PC_PDB_2019 0x141804000
hkSimdFloat32 hkGeometryProcessing::squaredDistanceFromPointToLine(const hkVector4f& point,
                                                                  const hkVector4f& start,
                                                                  const hkVector4f& end,
                                                                  hkVector4f& displacementOut,
                                                                  float* fractionOut)
{
    hkVector4f startOffset;
    startOffset.setSub(start, point);
    hkVector4f direction;
    direction.setSub(end, start);
    const hkSimdFloat32 unclampedFraction = -startOffset.dot<3>(direction) / direction.lengthSquared<3>();
    hkSimdFloat32 fraction;
    fraction.setClampedZeroOne(unclampedFraction);

    hkVector4f closestOffset;
    closestOffset.setAddMul(startOffset, direction, fraction);
    displacementOut.setNeg<4>(closestOffset);
    if (fractionOut)
        fraction.store<1>(fractionOut);
    return closestOffset.lengthSquared<3>();
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141804100  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:360
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2


// src: PC_PDB_2019 0x141804100
hkSimdFloat32 hkGeometryProcessing::squaredDistanceFromPointToTriangle(
    const hkVector4f &p, const hkVector4f &p0, const hkVector4f &p1, const hkVector4f &p2,
    hkVector4f &normalOut, hkVector4f *baryOut) {
    const hkVector4f &one = hkVector4f::getConstant<HK_QUADREAL_1>();
    hkSimdFloat32 distance;
    hkVector4f point;
    point.setXYZ_W(p, one);
    hkVector4f edge01, edge02, plane;
    edge01.setSub(p1, p0);
    edge02.setSub(p2, p0);
    hkVector4f face;
    face.setCross(edge01, edge02);
    plane.setMul(face, face.lengthInverse<3>());
    hkVector4f facePoint = p0;
    facePoint.mul(plane);
    plane.setW(-facePoint.horizontalAdd<3>());
    distance = plane.dot<4>(point);
    hkVector4f projected, orientedNormal;
    projected.setSubMul(point, plane, distance);
    orientedNormal.setFlipSign(plane, distance);
    hkVector4f areaTolerance;
    areaTolerance.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
    hkVector4f offset0, offset1, offset2;
    offset0.setSub(p0, projected);
    offset1.setSub(p1, projected);
    offset2.setSub(p2, projected);
    hkVector4f cross0, cross1, cross2, areas;
    hkVector4UtilImpl<float>::cross_3vs1(offset0, offset1, offset2, plane, cross0, cross1, cross2);
    hkVector4UtilImpl<float>::dot3_3vs3(cross2, offset1, cross0, offset2, cross1, offset0, areas);
    if (baryOut) {
        baryOut->setMul(areas, areas.horizontalAdd<3>().reciprocal());
    }
    const hkVector4f &epsilon = hkVector4f::getConstant<HK_QUADREAL_EPS>();
    if (areas.greater(areaTolerance).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        normalOut = orientedNormal;
        return distance * distance;
    }
    hkVector4f edge12, edge20;
    edge01.setSub(p1, p0);
    edge12.setSub(p2, p1);
    edge20.setSub(p0, p2);
    hkVector4f from0, from1, from2;
    from0.setSub(point, p0);
    from1.setSub(point, p1);
    from2.setSub(point, p2);
    hkVector4f projections, lengths, fractions;
    hkVector4UtilImpl<float>::dot3_3vs3(from0, edge01, from1, edge12, from2, edge20, projections);
    hkVector4UtilImpl<float>::dot3_3vs3(edge01, edge01, edge12, edge12, edge20, edge20, lengths);
    lengths.setMax(lengths, epsilon);
    hkVector4f invLengths;
    invLengths.setReciprocal(lengths);
    fractions.setMul(invLengths, projections);
    fractions.setClampedZeroOne(fractions);
    hkVector4f squared;
    hkVector4f residual[3] = {from0, from1, from2};
    residual[0].subMul(edge01, fractions.getComponent<0>());
    residual[1].subMul(edge12, fractions.getComponent<1>());
    residual[2].subMul(edge20, fractions.getComponent<2>());

    hkVector4UtilImpl<float>::dot3_3vs3(residual[0], residual[0], residual[1], residual[1], residual[2], residual[2], squared);
    hkSimdFloat32 closest = squared.horizontalMin<3>();
    int edge = squared.findComponent<3>(closest);
    hkVector4f direction = residual[edge];
    if (baryOut) {
        hkVector4f complement, zero;
        complement.setSub(one, fractions);
        zero.setZero();
        hkMatrix3f weights;
        weights.setRows(complement, fractions, zero);
        hkVector4f edge1Weights, edge2Weights;
        edge1Weights.setPermutation<hkVectorPermutation::ZXYZ>(weights.getColumn<1>());
        edge2Weights.setPermutation<hkVectorPermutation::YZXZ>(weights.getColumn<2>());
        const hkVector4f result[3] = {weights.getColumn<0>(), edge1Weights, edge2Weights};
        *baryOut = result[edge];
    }
    normalOut = direction;
    return closest;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141804590  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:368
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// rebuilt from the listing and PDB layouts (hkGeometryProcessing::nearestDistanceBetweenLines)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

// src: PC_PDB_2019 0x141804590
hkSimdFloat32 hkGeometryProcessing_nearestDistanceBetweenLines(hkVector4f const & a0, hkVector4f const & a1, hkVector4f const & b0, hkVector4f const & b1, hkSimdFloat32 & u, hkSimdFloat32 & v)
{
	hkVector4f d2; d2.setSub(b1, b0);
	hkVector4f d1; d1.setSub(a1, a0);
	hkVector4f r = b0; r.sub(a0);
	const hkSimdFloat32 b = d2.dot<3>(d1);
	const hkSimdFloat32 d = r.dot<3>(d1);
	const hkSimdFloat32 e = r.dot<3>(d2);
	const hkSimdFloat32 a = d1.dot<3>(d1);
	const hkSimdFloat32 c = d2.dot<3>(d2);
	hkSimdFloat32 det = c * a + (-(b * b));
	hkSimdFloat32 absDet; absDet.setAbs(det);
	hkSimdFloat32 res;
	const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
	if (absDet.isGreater(eps))
	{
		hkSimdFloat32 num = d * (-b) + e * a;
		hkSimdFloat32 vv; vv.setDiv(-num, det);
		vv.setClampedZeroOne(vv);
		v = vv;
		hkVector4f pB; pB.setAddMul(b0, d2, vv);
		hkVector4f t; t.setSub(a0, pB);
		hkSimdFloat32 q; q.setDiv(t.dot<3>(d1), d1.dot<3>(d1));
		hkSimdFloat32 uu; uu.setZero(); uu.setMax(uu, uu); uu = -q;
		uu.setClampedZeroOne(uu);
		u = uu;
		hkVector4f pA; pA.setAddMul(a0, d1, uu);
		hkVector4f dd; dd.setSub(pA, pB);
		res = dd.lengthSquared<3>().sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	}
	else
	{
		u.setZero();
		v.setZero();
		res = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
	}
	return res;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141804840  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:411

// True when p lies on the inner side of all three edges of triangle abc (within epsilon).
bool hkGeometryProcessing::checkPointInsideTriangle(const hkVector4f& p, const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkSimdFloat32& epsilon)
{
	hkVector4f ac; ac.setSub(c, a);
	hkVector4f ab; ab.setSub(b, a);
	hkVector4f normal; normal.setCross(ab, ac);

	{
		hkVector4f pa; pa.setSub(a, p);
		hkVector4f pb; pb.setSub(b, p);
		hkVector4f n; n.setCross(pa, pb);
		if (n.dot<3>(normal) < epsilon) return false;
	}
	{
		hkVector4f pb; pb.setSub(b, p);
		hkVector4f pc; pc.setSub(c, p);
		hkVector4f n; n.setCross(pb, pc);
		if (n.dot<3>(normal) < epsilon) return false;
	}
	{
		hkVector4f pc; pc.setSub(c, p);
		hkVector4f pa; pa.setSub(a, p);
		hkVector4f n; n.setCross(pc, pa);
		return n.dot<3>(normal) >= epsilon;
	}
}

// @f4 0x141804960  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:422
namespace ns_hkGeometryProcessing_buildTransposedArray {
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
};

struct hkGeometryProcessing
{
    static void buildTransposedArray(const hkArray<hkVector4f, hkContainerHeapAllocator>& vertices,
                                     hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& output);
};

// src: PC_PDB_2019 0x141804960
void hkGeometryProcessing::buildTransposedArray(
    const hkArray<hkVector4f, hkContainerHeapAllocator>& vertices,
    hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& output)
{
    hkVector4f packet[4];
    for (int i = 0; i < 4; ++i)
        memcpy(&packet[i], &hkVector4f::getZero(), sizeof(packet[i]));  // Q14: copy the zero vector with aligned integer stores
    const int packetCount = (vertices.getSize() + 3) >> 2;
    int slot = 0;
    hkFourTransposedPointsf* out = output.expandBy(packetCount);

    const int vertexCount = vertices.getSize();
    for (int i = 0; i < vertexCount; ++i)
    {
        packet[slot++] = vertices[i];
        if (slot == 4)
        {
            slot = 0;  // Q14: reset the slot before advancing the output pointer
            hkFourTransposedPointsf* next = out + 1;  // Q14: keep the advanced output pointer in the packet loop
            const __m128 abXY = _mm_shuffle_ps(packet[0].m_quad, packet[1].m_quad, _MM_SHUFFLE(1, 0, 1, 0));
            const __m128 cdXY = _mm_shuffle_ps(packet[2].m_quad, packet[3].m_quad, _MM_SHUFFLE(1, 0, 1, 0));
            out->m_vertices[0].m_quad = _mm_shuffle_ps(abXY, cdXY, _MM_SHUFFLE(2, 0, 2, 0));
            out->m_vertices[1].m_quad = _mm_shuffle_ps(abXY, cdXY, _MM_SHUFFLE(3, 1, 3, 1));
            const __m128 abZW = _mm_shuffle_ps(packet[0].m_quad, packet[1].m_quad, _MM_SHUFFLE(3, 2, 3, 2));
            const __m128 cdZW = _mm_shuffle_ps(packet[2].m_quad, packet[3].m_quad, _MM_SHUFFLE(3, 2, 3, 2));
            out->m_vertices[2].m_quad = _mm_shuffle_ps(abZW, cdZW, _MM_SHUFFLE(2, 0, 2, 0));
            out = next;  // Q14: preserve the advanced pointer across groups
        }
    }

    if (slot != 0)
    {
        for (ptrdiff_t i = slot; i < 4;)  // Q14: keep the tail index at pointer width
            _mm_store_ps(packet[i++].m_quad.m128_f32, _mm_load_ps(packet[0].m_quad.m128_f32));  // Q14: use aligned float-vector loads and stores

        const __m128 abXY = _mm_shuffle_ps(packet[0].m_quad, packet[1].m_quad, _MM_SHUFFLE(1, 0, 1, 0));
        const __m128 cdXY = _mm_shuffle_ps(packet[2].m_quad, packet[3].m_quad, _MM_SHUFFLE(1, 0, 1, 0));
        out->m_vertices[0].m_quad = _mm_shuffle_ps(abXY, cdXY, _MM_SHUFFLE(2, 0, 2, 0));
        out->m_vertices[1].m_quad = _mm_shuffle_ps(abXY, cdXY, _MM_SHUFFLE(3, 1, 3, 1));
        const __m128 abZW = _mm_shuffle_ps(packet[0].m_quad, packet[1].m_quad, _MM_SHUFFLE(3, 2, 3, 2));
        const __m128 cdZW = _mm_shuffle_ps(packet[2].m_quad, packet[3].m_quad, _MM_SHUFFLE(3, 2, 3, 2));
        out->m_vertices[2].m_quad = _mm_shuffle_ps(abZW, cdZW, _MM_SHUFFLE(2, 0, 2, 0));
    }
}
}   // namespace ns_hkGeometryProcessing_buildTransposedArray

// @f4 0x141804cf0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:479
namespace ns_hkGeometryProcessing_generateRandomDistribution {
struct hkGeometry;
class hkVector4f;
struct hkContainerHeapAllocator;

template <class T, class A>
class hkArray;

class hkGeometryProcessing
{
public:
    template <class T, class F>
    struct IFunction;

    static bool generateUniformDistribution(const hkGeometry& geometry, int detail,
                                            hkArray<hkVector4f, hkContainerHeapAllocator>& points,
                                            int seed, int flags,
                                            const IFunction<hkVector4f, float>* function);
};

bool hkGeometryProcessing_generateRandomDistribution(const hkGeometry& geometry, int numPoints,
                   hkArray<hkVector4f, hkContainerHeapAllocator>& points, int seed)
{
    return hkGeometryProcessing::generateUniformDistribution(geometry, numPoints, points, seed, 0, nullptr);
}
}   // namespace ns_hkGeometryProcessing_generateRandomDistribution

// @f4 0x141805a80  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:557

extern const __m128 g_vectorfConstants_18_m128_f32_0;

// src: PC_PDB_2019 0x141805a80
void hkGeometryProcessing::normalizeAspectRatio(hkAabb& aabb)
{
    const hkSimdFloat32 half = hkSimdFloat32::convert(g_vectorfConstants_18_m128_f32_0);
    hkVector4f center;
    center.setAdd(aabb.m_min, aabb.m_max);
    center.mul(half);

    hkVector4f halfExtents;
    halfExtents.setSub(aabb.m_max, aabb.m_min);
    halfExtents.mul(half);
    halfExtents.setAbs(halfExtents);

    hkVector4f cubeExtent;
    cubeExtent.setAll(halfExtents.horizontalMax<3>());
    cubeExtent.zeroComponent<3>();
    aabb.m_min.setSub(center, cubeExtent);
    aabb.m_max.setAdd(center, cubeExtent);
}

// @f4 0x141805ae0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:570
namespace ns_hkGeometryProcessing_sampleAabb {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


struct hkVector4f
{
    __m128 value;
};

struct hkAabb
{
    hkVector4f min;
    hkVector4f max;
};

hkVector4f hkGeometryProcessing_sampleAabb(const hkAabb& box, const hkVector4f& unitLocation)
{
    hkVector4f result;
    result.value = _mm_add_ps(
        _mm_mul_ps(
            _mm_sub_ps(box.max.value, box.min.value),
            unitLocation.value),
        box.min.value);
    return result;
}
}   // namespace ns_hkGeometryProcessing_sampleAabb

// @f4 0x141805b00  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:578
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_DP1")
#pragma push_macro("hkSse_DP2")
#pragma push_macro("hkSse_DP3")
#pragma push_macro("hkSse_cosCoeff0")
#pragma push_macro("hkSse_cosCoeff1")
#pragma push_macro("hkSse_cosCoeff2")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#pragma push_macro("hkSse_fourOverPi")
#pragma push_macro("hkSse_intOne")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("hkSse_sinCoeff0")
#pragma push_macro("hkSse_sinCoeff1")
#pragma push_macro("hkSse_sinCoeff2")
// Bind the shared inline math to this unit's constant tables.
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_intOne hkMath_hkSse_intOne


// src: PC_PDB_2019 0x141805b00
void hkGeometryProcessing::octahedronToNormal(const hkVector4f& octahedron, hkVector4f& normal)
{
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    const hkSimdFloat32 minusOne = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
    const hkSimdFloat32 two = hkSimdFloat32::getConstant<HK_QUADREAL_2>();
    const hkSimdFloat32 three = hkSimdFloat32::getConstant<HK_QUADREAL_3>();
    const hkSimdFloat32 piOverTwo = hkSimdFloat32::getConstant<HK_QUADREAL_PI_HALF>();
    const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();

    const hkSimdFloat32 x = octahedron.getComponent<0>() * two - one;
    const hkSimdFloat32 y = octahedron.getComponent<1>() * two - one;
    const hkSimdFloat32 sum = y + x;
    const hkSimdFloat32 difference = y - x;
    hkSimdFloat32 radius, elevationSign, sector;

    // The inner diamond and the folded corners represent opposite hemispheres.
    if (y.isGreaterEqualZero()) {
        if (x.isGreaterEqualZero()) {
            const hkVector4fComparison upper = sum.lessEqual(one);
            radius.setSelect(upper, sum, two - sum);
            elevationSign.setSelect(upper, one, minusOne);
            sector.setSelect(upper, y, one - x);
            sector.div(radius);
        } else {
            const hkVector4fComparison upper = difference.lessEqual(one);
            radius.setSelect(upper, difference, two - difference);
            elevationSign.setSelect(upper, one, minusOne);
            sector.setSelect(upper, x, one - y);
            sector.div(radius);
            sector.setSelect(upper, one - sector, sector + one);
        }
    } else {
        if (x.isLessZero()) {
            const hkVector4fComparison upper = sum.greaterEqual(minusOne);
            radius.setSelect(upper, -sum, sum + two);
            elevationSign.setSelect(upper, one, minusOne);
            sector.setSelect(upper, y, x + one);
            sector.div(radius);
            sector.setSelect(upper, two - sector, sector + two);
        } else {
            const hkVector4fComparison upper = difference.greaterEqual(minusOne);
            radius.setSelect(upper, -difference, difference + two);
            elevationSign.setSelect(upper, one, minusOne);
            sector.setSelect(upper, x, y + one);
            sector.div(radius);
            sector.add(three);
        }
    }

    // At a pole the azimuth is undefined; use zero before evaluating sine and cosine.
    sector.mul(piOverTwo);
    sector.zeroIfTrue(radius.equalZero());
    const hkSimdFloat32 radiusSquared = radius * radius;
    const hkSimdFloat32 horizontal = radius * (two - radiusSquared).sqrt();
    hkSimdFloat32 sine, cosine;
    hkVector4Util::sinCos(sector, sine, cosine);
    normal.set(cosine * horizontal, sine * horizontal, (one - radiusSquared) * elevationSign, zero);
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_DP1")
#pragma pop_macro("hkSse_DP2")
#pragma pop_macro("hkSse_DP3")
#pragma pop_macro("hkSse_cosCoeff0")
#pragma pop_macro("hkSse_cosCoeff1")
#pragma pop_macro("hkSse_cosCoeff2")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
#pragma pop_macro("hkSse_fourOverPi")
#pragma pop_macro("hkSse_intOne")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("hkSse_sinCoeff0")
#pragma pop_macro("hkSse_sinCoeff1")
#pragma pop_macro("hkSse_sinCoeff2")

// @f4 0x141805f50  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:636

// src: PC_PDB_2019 0x141805f50
void hkGeometryProcessing::normalToOctahedron(const hkVector4f& normal, hkVector4f& uv)
{
    const hkSimdReal two = hkSimdReal::getConstant<HK_QUADREAL_2>();
    const hkSimdReal minusOne = hkSimdReal::getConstant<HK_QUADREAL_MINUS1>();
    const hkSimdReal angle = hkVector4Util::atan2(normal.getComponent<1>(), normal.getComponent<0>()) * two / hkSimdReal::getConstant<HK_QUADREAL_PI>();
    const hkSimdReal one = hkSimdReal::getConstant<HK_QUADREAL_1>();
    hkSimdReal zero;
    zero.setZero();

    hkSimdReal u;
    hkSimdReal v;
    if (normal.getComponent<2>().isLessZero())
    {
        const hkSimdReal sq = (one + normal.getComponent<2>()).sqrt();
        if (!angle.isLessZero())
        {
            u.setSelect(angle.lessEqual(one), one - angle * sq, (two - angle) * sq - one);
            v.setSelect(angle.lessEqual(one), two - sq - u, two - sq + u);
        }
        else
        {
            u.setSelect(minusOne.lessEqual(angle), one + angle * sq, (angle + two) * sq - one);
            v.setSelect(minusOne.lessEqual(angle), sq - two + u, sq - two - u);
        }
    }
    else
    {
        const hkSimdReal sq = (one - normal.getComponent<2>()).sqrt();
        if (!angle.isLessZero())
        {
            v.setSelect(angle.less(one), angle * sq, (two - angle) * sq);
            u.setSelect(angle.less(one), sq - v, v - sq);
        }
        else
        {
            v.setSelect(minusOne.less(angle), angle * sq, (angle + two) * -sq);
            u.setSelect(minusOne.less(angle), v + sq, -(v + sq));
        }
    }

    uv.set(u + one, v + one, zero, zero);
    uv.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
}

// @f4 0x1418062f0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:688
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkGeometryProcessing_computeTriangleQuality {
// hkGeometryProcessing::computeTriangleQuality  // src: PC_PDB_2019 0x1418062f0
// Written after the Havok 2014.1.0 SDK (Common/Internal/GeometryProcessing/hkGeometryProcessing.h and .inl).
// Quality of a triangle: its doubled area times a constant, divided by the sum of its squared edge lengths; zero for a
// degenerate triangle (a sum below the epsilon).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (the members this file defines
// and uses); a private stand-in until include/ has the class
struct hkGeometryProcessing
{
    static hkSimdReal computeTriangleQuality(hkVector4Parameter p0, hkVector4Parameter p1, hkVector4Parameter p2);

    // src: Havok 2014.1.0 SDK, hkGeometryProcessing.inl
    static void crossOffset(hkVector4Parameter o, hkVector4Parameter a, hkVector4Parameter b, hkVector4& ret)
    {
        hkVector4 oa;
        oa.setSub(a, o);
        hkVector4 ob;
        ob.setSub(b, o);
        ret.setCross(oa, ob);
    }

    static hkSimdReal triangleArea2(hkVector4Parameter a, hkVector4Parameter b, hkVector4Parameter c)
    {
        hkVector4 crossOff;
        crossOffset(a, b, c, crossOff);
        return crossOff.length<3>();
    }
};

hkSimdReal hkGeometryProcessing::computeTriangleQuality(hkVector4Parameter p0, hkVector4Parameter p1, hkVector4Parameter p2)
{
    const hkSimdReal area4 = triangleArea2(p0, p1, p2) * hkSimdReal::fromFloat(3.4641016f);
    const hkSimdReal sum = p0.distanceToSquared(p1) + p1.distanceToSquared(p2) + p2.distanceToSquared(p0);

    hkSimdReal q = area4 / sum;
    q.zeroIfFalse(sum.greater(hkSimdReal::getConstant<HK_QUADREAL_EPS_SQRD>()));
    return q;
}
}   // namespace ns_hkGeometryProcessing_computeTriangleQuality
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141806490  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:704
extern const __m128 g_vectorfConstants_19_m128_f32_0;

__m128* hkGeometryProcessing_computeMedian(__m128* result, const __m128* a, const __m128* b, const __m128* c)
{
    *result = _mm_mul_ps(_mm_add_ps(_mm_add_ps(*a, *b), *c), g_vectorfConstants_19_m128_f32_0);
    return result;
}

// @f4 0x1418064b0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:714
extern const __m128 g_vectorfConstants_20_m128_f32_0;

__m128* hkGeometryProcessing_computeMedian_2(__m128* result, const __m128* a, const __m128* b, const __m128* c, const __m128* d)
{
    __m128 sum = _mm_add_ps(*c, *d);
    __m128 total = _mm_add_ps(sum, _mm_add_ps(*a, *b));
    *result = _mm_mul_ps(total, g_vectorfConstants_20_m128_f32_0);
    return result;
}

// @f4 0x1418064e0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:724
struct VisitorContext
{
    uint8_t data[0xa0];
};

extern uint8_t g_vectorfConstants_29_m128_f32_0;

void hkgpMesh_ctor(VisitorContext* context);
void hkgpMesh_appendFromGeometry_hkTransformf(VisitorContext* context, void* target, uint8_t* filter,
                   int flags, uint8_t a, uint8_t b);
void hkGeometry_clear(void* target);
void hkgpMesh_appendToGeometry(VisitorContext* context, void* target, int mode);
void hkgpMesh_dtor(VisitorContext* context);

void hkGeometryProcessing_weldVertices(void* target)
{
    VisitorContext context;
    hkgpMesh_ctor(&context);
    hkgpMesh_appendFromGeometry_hkTransformf(&context, target, &g_vectorfConstants_29_m128_f32_0, -1, 0, 0);
    hkGeometry_clear(target);
    hkgpMesh_appendToGeometry(&context, target, 0);
    hkgpMesh_dtor(&context);
}

// @f4 0x141806550  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:733
namespace ns_hkGeometryProcessing_isGeometryClosed {
struct hkgpIndexedMesh
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_vertices_m_allocator;
    uint64_t m_vertices_m_used;
    uint64_t unk20;
    uint64_t m_triangles_m_allocator;
    uint64_t m_triangles_m_used;
    uint64_t unk38;
    uint64_t m_vMap_m_map_m_elem;
    uint64_t unk48;
    uint64_t m_eMap_m_buckets_m_data;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t m_invalidTriangles_m_data;
    uint64_t unk70;
    uint32_t m_nakedEdges;
    uint32_t unk7c;
    uint64_t m_sets_m_data;
    uint64_t unk88;
};

void hkgpIndexedMesh_ctor(hkgpIndexedMesh* parser, void* arg);
void hkgpIndexedMesh_appendFromGeometry(hkgpIndexedMesh* parser, void* arg);
void hkgpIndexedMesh_dtor(hkgpIndexedMesh* parser);

bool* hkGeometryProcessing_isGeometryClosed(bool* output, void* geometry)
{
    hkgpIndexedMesh mesh;
    hkgpIndexedMesh_ctor(&mesh, geometry);
    hkgpIndexedMesh_appendFromGeometry(&mesh, geometry);
    *output = (mesh.m_nakedEdges == 0);
    hkgpIndexedMesh_dtor(&mesh);
    return output;
}
}   // namespace ns_hkGeometryProcessing_isGeometryClosed

// @f4 0x1418065b0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:741
namespace ns_hkGeometryProcessing_computeSurfaceArea {
extern __declspec(align(16)) const int hkMath_hkSse_floatHalf[4];
extern __declspec(align(16)) const int hkMath_hkSse_floatThree[4];
extern const float real_3f000000;

struct Vertex {
    __m128 position;
};

struct TriangleIndices {
    int first;
    int second;
    int third;
    int unk0c;
};

struct Mesh {
    uint64_t unk00;
    uint64_t unk08;
    Vertex* vertices;
    uint64_t unk18;
    TriangleIndices* indices;
    int32_t count;
};

struct hkGeometryProcessing {
    static float computeSurfaceArea(const Mesh& geometry);
};

// src: PC_PDB_2019 0x1418065b0
float hkGeometryProcessing::computeSurfaceArea(const Mesh& geometry)
{
    int64_t count = geometry.count;
    const Vertex* vertices = geometry.vertices;
    __m128 zero = _mm_setzero_ps();
    __m128 sum = zero;

    if (count > 0) {
        const TriangleIndices* triangle = geometry.indices;
        __m128 factor = *(__m128*)hkMath_hkSse_floatHalf;
        __m128 bias = *(__m128*)hkMath_hkSse_floatThree;

        do {
            __m128 position2 = vertices[triangle->first].position;
            __m128 edge0 = _mm_sub_ps(vertices[triangle->second].position, position2);
            __m128 edge1 = _mm_sub_ps(vertices[triangle->third].position, position2);
            ++triangle;

            __m128 term0 = _mm_mul_ps(_mm_shuffle_ps(edge1, edge1, 0xc9), edge0);
            __m128 term1 = _mm_mul_ps(_mm_shuffle_ps(edge0, edge0, 0xc9), edge1);
            __m128 cross = _mm_sub_ps(term0, term1);

            cross = _mm_shuffle_ps(cross, cross, 0xc9);
            cross = _mm_mul_ps(cross, cross);
            __m128 x = _mm_shuffle_ps(cross, cross, 0);
            __m128 y = _mm_shuffle_ps(cross, cross, 0x55);
            __m128 z = _mm_shuffle_ps(cross, cross, 0xaa);
            __m128 magnitudeSquared = _mm_add_ps(_mm_add_ps(y, x), z);

            __m128 inverse = _mm_rsqrt_ps(magnitudeSquared);
            __m128 mask = _mm_cmple_ps(magnitudeSquared, zero);
            __m128 approx = _mm_mul_ps(_mm_mul_ps(inverse, magnitudeSquared), inverse);
            __m128 scaled = _mm_mul_ps(inverse, factor);
            __m128 correction = _mm_sub_ps(bias, approx);
            __m128 length = _mm_mul_ps(_mm_mul_ps(correction, scaled), magnitudeSquared);
            sum = _mm_add_ps(sum, _mm_andnot_ps(mask, length));
        } while (--count != 0);
    }

    sum = _mm_mul_ss(sum, _mm_load_ss(&real_3f000000));
    return _mm_cvtss_f32(sum);
}
}   // namespace ns_hkGeometryProcessing_computeSurfaceArea

// @f4 0x141806b50  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:854
namespace ns_hkGeometryProcessing_generateClusters_float {
struct FloatArray {
    float* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getSize() const { return m_size; }
    __forceinline const float& operator[](int i) const { return m_data[i]; }
};

struct __declspec(align(16)) Vector4 {
    __m128 m_quad;

    __forceinline void setComponent0(const float& x) {
        m_quad = _mm_move_ss(m_quad, _mm_load_ss(&x));
    }
    __forceinline Vector4& operator=(const Vector4& v) {
        m_quad = v.m_quad;
        return *this;
    }
};

struct VectorArray {
    Vector4* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline int getCapacityAndFlags() const { return m_capacityAndFlags; }
    __forceinline Vector4& operator[](int i) { return m_data[i]; }
    __forceinline Vector4* begin() { return m_data; }
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern const __m128 g_vectorfConstants_2_m128_f32_0;

extern "C" void hkArrayUtil_reserve(void* result, unsigned char* alloc, void** data, int n, int elemSize);
extern "C" void hkGeometryProcessing_generateClusters(void* data, const void* weights, int numClusters, void* clusterIds, int maxIterations);

// src: PC_PDB_2019 0x141806b50
struct hkGeometryProcessing {
    static void generateClusters(const hkArray<float>& data,
                                 const hkArray<hkSimdFloat32>* weights,
                                 int numClusters,
                                 hkArray<int>& clusterIds,
                                 int maxIterations);
};

void hkGeometryProcessing::generateClusters(const hkArray<float>& data,
                                            const hkArray<hkSimdFloat32>* weights,
                                            int numClusters,
                                            hkArray<int>& clusterIds,
                                            int maxIterations)
{
    const FloatArray* src = reinterpret_cast<const FloatArray*>(&data);

    VectorArray vdata;
    vdata.m_data = 0;
    vdata.m_size = 0;
    vdata.m_capacityAndFlags = 0x80000000;

    int size = src->m_size;
    hkResult reserveResult;
    if (vdata.getCapacity() < size) {
        int cap2 = 2 * vdata.getCapacity();
        int newSize = (size < cap2) ? cap2 : size;
        hkArrayUtil_reserve(&reserveResult, hkContainerHeapAllocator_s_alloc, (void**)&vdata, newSize, 16);
    }

    Vector4 zero;
    zero.m_quad = g_vectorfConstants_2_m128_f32_0;
    Vector4* out = vdata.begin();
    int remaining = src->m_size - 1;
    vdata.m_size = size;
    if (remaining >= 0) {
        do {
            *out++ = zero;
        } while (--remaining >= 0);
    }

    for (int i = 0; i < src->m_size; ++i)
        vdata[i].setComponent0(src->m_data[i]);

    hkGeometryProcessing_generateClusters(&vdata, weights, numClusters, &clusterIds, maxIterations);

    int capacityAndFlags = vdata.getCapacityAndFlags();
    vdata.m_size = 0;
    if (capacityAndFlags >= 0) {
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(vdata.begin(), vdata.getCapacity() * 16);
    }
}
}   // namespace ns_hkGeometryProcessing_generateClusters_float

// @f4 0x141809380  Havok/geometry/internal/algorithms/distance/hkcddistancepointline.inl:37
// src: PC_PDB_2019 0x141809380
hkSimdFloat32 hkcdPointSegmentDistanceSquared_hkGeometryProcessing(hkVector4fParameter point, hkVector4fParameter lineStart,
    hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
    hkVector4f projectionOnLine;
    projectionOnLine.setSub(lineStart, lineEnd);
    hkVector4f delta;
    delta.setSub(lineStart, point);

    hkSimdFloat32 fraction = delta.dot<3>(projectionOnLine) / projectionOnLine.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);

    hkVector4f projection;
    projection.setSubMul(delta, projectionOnLine, fraction);

    hkSimdFloat32 distSq = projection.lengthSquared<3>();
    if (projectionOut)
    {
        hkVector4f closest;
        closest.setAdd(point, projection);
        projectionOut->setXYZ_W(closest, fraction);
    }
    return distSq;
}

// @f4 0x1418094c0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:454
namespace ns_hkGeometryProcessingInternals_generateRandomDistribution {
struct Context;

struct Range
{
    __m128 start;
    __m128 end;
};

struct PointArray
{
    __m128* data;
    int32_t count;
    int32_t capacityFlags;
};

extern "C"
{
    extern __m128 g_vectorfConstants_3_m128_f32_0;
    extern uint8_t hkContainerHeapAllocator_s_alloc;
}

void hkgpMesh_getBoundingBox(Context* context, Range* range);
void hkPseudoRandomGenerator_getRandomVector01(void* generator, __m128* out);
void hkgpMesh_squaredDistanceToPoint(Context* context, __m128* out1, const __m128* point, __m128* out2, __m128* mask);
void hkArrayUtil_reserveMore(void* allocator, PointArray* array, uint32_t itemSize);

// src: PC_PDB_2019 0x1418094c0
bool generateRandomDistribution(Context* mesh, int32_t numPoints, PointArray* points, void* rndGenerator)
{
    Range boundingBox;
    __m128 out1;
    __m128 normal;
    __m128 inside;
    __m128 location;

    hkgpMesh_getBoundingBox(mesh, &boundingBox);

    __m128 start = _mm_load_ps(reinterpret_cast<const float*>(&boundingBox.start));
    __m128 delta = _mm_sub_ps(_mm_load_ps(reinterpret_cast<const float*>(&boundingBox.end)), start);

    int32_t failures = 0;
    const int32_t maxFailures = numPoints * 8;

    while (numPoints != 0)
    {
        location = _mm_setzero_ps();
        hkPseudoRandomGenerator_getRandomVector01(rndGenerator, &location);

        location = _mm_add_ps(_mm_mul_ps(location, delta), start);

        hkgpMesh_squaredDistanceToPoint(mesh, &out1, &location, &normal, &inside);

        if (_mm_movemask_ps(inside) != 0)
        {
            int32_t capacity = points->capacityFlags & 0x3fffffff;
            __m128 current = location;
            __m128 unpacked = _mm_unpackhi_ps(current, g_vectorfConstants_3_m128_f32_0);
            current = _mm_shuffle_ps(current, unpacked, 0xc4);
            location = current;

            if (points->count == capacity)
                hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, points, 16);

            _mm_store_ps((float*)((char*)points->data + (uint64_t)points->count * 16), location);
            ++points->count;
            failures = 0;
            --numPoints;
        }
        else
        {
            if (++failures > maxFailures)
                break;
        }
    }

    return numPoints == 0;
}
}   // namespace ns_hkGeometryProcessingInternals_generateRandomDistribution

// @f4 0x141809690  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:230
namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_DynamicStorage32 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint32_t Slot;

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)FastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}


struct AabbEarlyExitWrap {
    void* query;
    int32_t earlyExit;
    uint32_t unk0c;
    hkAabb aabb;
};

extern "C" void hkcdTreeQueries_unary_DynamicStorage32(const void* tree, DynamicStack& stack, AabbEarlyExitWrap& wrap);

// src: PC_PDB_2019 0x141809690
void aabbOverlapsWithEarlyExit(const void* tree, const hkAabb& aabb, void* query) {
    AabbEarlyExitWrap masterQuery;
    masterQuery.query = query;
    masterQuery.earlyExit = 1;
    masterQuery.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_DynamicStorage32(tree, stack, masterQuery);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_DynamicStorage32

// @f4 0x141809c90  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:420
namespace ns_hkcdTreeQueries_closest_hkGeometryProcessingInternals {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];

__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_hkGeometryProcessingInternals_NearestFeaturePolicy(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[8];
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem)));
        }
    }
};

struct Simd {
    __m128 v;
};

struct Wrapper {
    void* collector;
    uint64_t pad08;
    __m128 point;
    Simd maxDist;
    uint32_t pad30;
};

// Allocates a LIFO-backed traversal stack and runs a closest-point tree query.
// src: PC_PDB_2019 0x141809c90
Simd hkcdTreeQueries_closest(const void* tree, const __m128& point, void* query, const __m128& initialDistanceSquared) {
    Wrapper masterQuery;
    masterQuery.collector = query;
    masterQuery.point = point;
    masterQuery.maxDist.v = initialDistanceSquared;
    masterQuery.pad30 = 0;
    {
        hkLocalArray stack(0x40);
        hkcdTreeQueries_unary_hkGeometryProcessingInternals_NearestFeaturePolicy(tree, &stack, &masterQuery);
    }
    return masterQuery.maxDist;
}
}   // namespace ns_hkcdTreeQueries_closest_hkGeometryProcessingInternals

// @f4 0x141809e00  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1477
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_collectLeavesData {
#define HK_DISABLE_MATH_CONSTRUCTORS
namespace hkcdDynamicTree {
template<class T> struct CodecRaw {hkAabb m_aabb;T m_parent,m_children[2];};
struct CodecRawUint:CodecRaw<hkUint32>{};
struct DynamicStorage32 {hkArray<CodecRawUint> m_nodes;};
template<class Storage> struct Tree:Storage {
 __forceinline hkUint32 getNext(hkUint32 node,hkUint32 root)const {
  if(!node)return 0;
  hkUint32 child=this->m_nodes.begin()[node].m_children[0];
  if(child)return child;
  hkUint32 parent=this->m_nodes.begin()[node].m_parent;
  hkUint32 previous=node;
  while(parent!=root && this->m_nodes.begin()[parent].m_children[1]==previous){
   previous=parent;parent=this->m_nodes.begin()[parent].m_parent;
  }
  hkUint32 sibling=parent?this->m_nodes.begin()[parent].m_children[1]:previous;
  if(parent==root && sibling==previous)return 0;
  return sibling;
 }
 __forceinline void collectLeaves(hkUint32 node,hkArray<hkUint32>& data)const {
  if(node){
   hkUint32 child=this->m_nodes.begin()[node].m_children[0];
   if(child){
    do {
     if(!this->m_nodes.begin()[child].m_children[0])data.pushBack(child);
     child=getNext(child,node);
    }while(child);
   }else data.pushBack(node);
  }
 }
 template<class T> void collectLeavesData(hkUint32 node,hkArray<T>& data)const;
};
// src: PC_PDB_2019 0x141809e00
template<> template<>
void Tree<DynamicStorage32>::collectLeavesData<int>(hkUint32 node,hkArray<int>& data)const {
 int first=data.getSize();
 collectLeaves(node,reinterpret_cast<hkArray<hkUint32>&>(data));
 for(int i=first;i<data.getSize();++i)data[i]=this->m_nodes.begin()[hkUint32(data[i])].m_children[1];
}// src: PC_PDB_2019 0x141809e00

}

}   // namespace ns_hkcdDynamicTree_Tree_collectLeavesData
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14180a0a0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkgpIndexedMesh_SetInfos {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct CellLike
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14180a0a0
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}

template void hkArrayUtil::destruct<CellLike>(CellLike* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkgpIndexedMesh_SetInfos

// @f4 0x14180a120  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkgpIndexedMesh {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* GlobalAllocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayUtil_destruct_hkgpIndexedMesh(ItemList* t, uint32_t n)
{
    for (int index = (int)n - 1; index >= 0; --index) {
        ItemList& list = t[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator()->bufFree(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkgpIndexedMesh

// @f4 0x14180a1a0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkGeometryProcessingInternals {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14180a1a0
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}

template void hkArrayUtil::destruct<hkArray<BuildEdge, hkContainerHeapAllocator> >(
	hkArray<BuildEdge, hkContainerHeapAllocator>* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkGeometryProcessingInternals

// @f4 0x14180a270  Havok/common/base/memory/router/hkMemoryRouter.h:370
namespace ns_hkAllocateStack_unsigned_int64 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14180a270)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_unsigned_int64(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_unsigned_int64

// @f4 0x14180a2d0  Havok/common/base/memory/router/hkMemoryRouter.h:383
namespace ns_hkDeallocateStack_unsigned_int64 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x14180a2d0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocator {
    uint64_t f0[2];
    int m_slabSize;
    int f14;
    char* m_cur;
    char* m_end;
    void* m_firstNonLifoEnd;
};

extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* ptr, int size);

void hkDeallocateStack_unsigned_int64(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_unsigned_int64

// @f4 0x14180aa60  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1682
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkcdDynamicTree_Tree_processLeaf_hkGeometryProcessingInternals {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

inline hkSimdFloat32 hkcdPointSegmentDistanceSquared(const hkVector4f& point, const hkVector4f& lineStart, const hkVector4f& lineEnd, hkVector4f* projectionOut)
{
    hkVector4f delta, origin;
    delta.setSub(lineStart, lineEnd);
    origin.setSub(lineStart, point);
    hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);
    hkVector4f& projection = origin;
    projection.subMul(delta, fraction);
    hkSimdFloat32 distanceSq = projection.lengthSquared<3>();
    if (projectionOut) {
        hkVector4f onLine;
        onLine.setAdd(point, projection);
        projectionOut->setXYZ_W(onLine, fraction);
    }
    return distanceSq;
}

class hkGeometry : public hkReferencedObject {
public:
    struct Triangle { int m_a, m_b, m_c, m_material; };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};
namespace hkgpIndexedMeshDefinitions {
    struct Triangle { char m_topology[64]; hkUlong m_index; };
    struct Edge { const Triangle* m_triangle; int m_index; };
}
namespace hkcdDynamicTree {
    struct DynamicStorage32;
    struct CodecRawUint { hkAabb m_aabb; unsigned m_parent; unsigned m_children[2]; };
    template<class Storage> struct Tree {
        struct NodeContext { hkAabb m_aabb; const CodecRawUint* m_node; unsigned m_index; };
        template<class Query> void processLeaf(Query& q, const NodeContext& leaf) const;
    };
}
namespace hkGeometryProcessingInternals {
    struct TJunctionsQuery {
        bool m_found;
        hkSimdFloat32 m_distanceSq;
        hkGeometry& m_geometry;
        hkgpIndexedMeshDefinitions::Edge m_edge;
        int m_verticesIndex[3];
        hkVector4f m_verticesPosition[3];
        bool processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf);
    };
}
__forceinline bool hkGeometryProcessingInternals::TJunctionsQuery::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf)
{
    if (m_found) return false;
    const int vertex = leaf.m_node->m_children[1];
    if (vertex == m_verticesIndex[0] || vertex == m_verticesIndex[1] ||
        vertex == m_verticesIndex[2]) {
        return true;
    }
    const hkVector4f p = m_geometry.m_vertices[vertex];
    hkVector4f closest;
    const hkSimdFloat32 distanceSq = hkcdPointSegmentDistanceSquared(p, m_verticesPosition[0], m_verticesPosition[1], &closest);
    if (distanceSq.isGreater(m_distanceSq) ||
        !closest.distanceToSquared(m_verticesPosition[0]).isGreater(m_distanceSq) ||
        !closest.distanceToSquared(m_verticesPosition[1]).isGreater(m_distanceSq)) {
        return true;
    }
    hkGeometry::Triangle& added = m_geometry.m_triangles.expandOne();
    hkGeometry::Triangle& original = m_geometry.m_triangles[int(m_edge.m_triangle->m_index)];
    added = original;
    added.m_a = m_verticesIndex[1];
    added.m_b = m_verticesIndex[2];
    added.m_c = vertex;
    original.m_a = m_verticesIndex[2];
    original.m_b = m_verticesIndex[0];
    original.m_c = vertex;
    m_found = true;
    return false;
}
namespace hkcdTreeQueriesStacks {
    template<int Capacity, class Slot> struct Dynamic;
}
template<template<int,class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries {
    template<class Q> struct AabbOverlapsWithEarlyExitWrapper {
        Q& m_query;
        unsigned m_continue;
        hkAabb m_aabb;
        template<class Context> void processLeaf(const Context& leaf);
    };
    template<class Queries, int Mode> struct UnaryTrampoline {
        template<class Tree, class Stack, class Query> static void processLeaf(
            const Tree& tree, Stack& stack, Query& query, const typename Tree::NodeContext& context);
    };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> TreeQueries;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> DynamicTree;
typedef hkGeometryProcessingInternals::TJunctionsQuery JunctionQuery;
typedef TreeQueries::AabbOverlapsWithEarlyExitWrapper<JunctionQuery> QueryWrapper;
typedef hkcdTreeQueriesStacks::Dynamic<64,unsigned> TreeStack;

// src: PC_PDB_2019 0x14180aa60
template<> template<>
void DynamicTree::processLeaf<QueryWrapper>(QueryWrapper& q, const NodeContext& leaf) const
{
    q.m_continue = q.m_continue && q.m_query.processLeaf(leaf);
}
}   // namespace ns_hkcdDynamicTree_Tree_processLeaf_hkGeometryProcessingInternals
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14180acf0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hkGeometryProcessingInternals {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

inline hkSimdFloat32 hkcdPointSegmentDistanceSquared(const hkVector4f& point, const hkVector4f& lineStart, const hkVector4f& lineEnd, hkVector4f* projectionOut)
{
    hkVector4f delta, origin;
    delta.setSub(lineStart, lineEnd);
    origin.setSub(lineStart, point);
    hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);
    hkVector4f& projection = origin;
    projection.subMul(delta, fraction);
    hkSimdFloat32 distanceSq = projection.lengthSquared<3>();
    if (projectionOut) {
        hkVector4f onLine;
        onLine.setAdd(point, projection);
        projectionOut->setXYZ_W(onLine, fraction);
    }
    return distanceSq;
}

class hkGeometry : public hkReferencedObject {
public:
    struct Triangle { int m_a, m_b, m_c, m_material; };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};
namespace hkgpIndexedMeshDefinitions {
    struct Triangle { char m_topology[64]; hkUlong m_index; };
    struct Edge { const Triangle* m_triangle; int m_index; };
}
namespace hkcdDynamicTree {
    struct DynamicStorage32;
    struct CodecRawUint { hkAabb m_aabb; unsigned m_parent; unsigned m_children[2]; };
    template<class Storage> struct Tree {
        struct NodeContext { hkAabb m_aabb; const CodecRawUint* m_node; unsigned m_index; };
        template<class Query> void processLeaf(Query& q, const NodeContext& leaf) const;
    };
}
namespace hkGeometryProcessingInternals {
    struct TJunctionsQuery {
        bool m_found;
        hkSimdFloat32 m_distanceSq;
        hkGeometry& m_geometry;
        hkgpIndexedMeshDefinitions::Edge m_edge;
        int m_verticesIndex[3];
        hkVector4f m_verticesPosition[3];
        bool processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf);
    };
}
__forceinline bool hkGeometryProcessingInternals::TJunctionsQuery::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf)
{
    if (m_found) return false;
    const int vertex = leaf.m_node->m_children[1];
    if (vertex == m_verticesIndex[0] || vertex == m_verticesIndex[1] ||
        vertex == m_verticesIndex[2]) {
        return true;
    }
    const hkVector4f p = m_geometry.m_vertices[vertex];
    hkVector4f closest;
    const hkSimdFloat32 distanceSq = hkcdPointSegmentDistanceSquared(p, m_verticesPosition[0], m_verticesPosition[1], &closest);
    if (distanceSq.isGreater(m_distanceSq) ||
        !closest.distanceToSquared(m_verticesPosition[0]).isGreater(m_distanceSq) ||
        !closest.distanceToSquared(m_verticesPosition[1]).isGreater(m_distanceSq)) {
        return true;
    }
    hkGeometry::Triangle& added = m_geometry.m_triangles.expandOne();
    hkGeometry::Triangle& original = m_geometry.m_triangles[int(m_edge.m_triangle->m_index)];
    added = original;
    added.m_a = m_verticesIndex[1];
    added.m_b = m_verticesIndex[2];
    added.m_c = vertex;
    original.m_a = m_verticesIndex[2];
    original.m_b = m_verticesIndex[0];
    original.m_c = vertex;
    m_found = true;
    return false;
}
namespace hkcdTreeQueriesStacks {
    template<int Capacity, class Slot> struct Dynamic;
}
template<template<int,class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries {
    template<class Q> struct AabbOverlapsWithEarlyExitWrapper {
        Q& m_query;
        unsigned m_continue;
        hkAabb m_aabb;
        template<class Context> __forceinline void processLeaf(const Context& leaf) {
            m_continue = m_continue && m_query.processLeaf(leaf);
        }
    };
    template<class Queries, int Mode> struct UnaryTrampoline {
        template<class Tree, class Stack, class Query> static void processLeaf(
            const Tree& tree, Stack& stack, Query& query, const typename Tree::NodeContext& context) {
            query.processLeaf(context);
        }
    };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> TreeQueries;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> DynamicTree;
typedef hkGeometryProcessingInternals::TJunctionsQuery JunctionQuery;
typedef TreeQueries::AabbOverlapsWithEarlyExitWrapper<JunctionQuery> QueryWrapper;
typedef hkcdTreeQueriesStacks::Dynamic<64,unsigned> TreeStack;

// src: PC_PDB_2019 0x14180acf0
template void TreeQueries::UnaryTrampoline<TreeQueries,0>::processLeaf<DynamicTree,TreeStack,QueryWrapper>(const DynamicTree&, TreeStack&, QueryWrapper&, const DynamicTree::NodeContext&);
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hkGeometryProcessingInternals
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14180b2f0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_Tree_DynamicStorage32_AabbOverlapsWithEarlyExitWrapper {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint32_t Slot;

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)FastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_DynamicStorage32(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x14180b2f0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_DynamicStorage32(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_hkcdDynamicTree_Tree_DynamicStorage32_AabbOverlapsWithEarlyExitWrapper

// @f4 0x14180b7f0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_ClosestFromPointWrapper_hkGeometryProcessingInternals_NearestFeaturePolicy {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[8]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)FastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_hkGeometryProcessingInternals_NearestFeaturePolicy(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x14180b7f0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_hkGeometryProcessingInternals_NearestFeaturePolicy(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_ClosestFromPointWrapper_hkGeometryProcessingInternals_NearestFeaturePolicy

// @f4 0x14180b920  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_uint64_hkGeometryProcessingInternals_NearestFeaturePolicy {
// src: PC_PDB_2019 0x14180b920 (names/layouts); control flow written from the game's listing
#define HK_DISABLE_MATH_CONSTRUCTORS

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
template<class T0> class hkLocalArray : public hkArray<T0,hkContainerHeapAllocator>
{
public:
    T0* m_localMemory;
    int m_initialCapacity;
};
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic
    {
        hkLocalArray<T1> m_stack;
    };
};
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw
    {
        hkAabb m_aabb;
        T0 m_parent;
        T0 m_children[2];
    };
    struct CodecRawUlong : public CodecRaw<unsigned __int64> {};
    struct DynamicStoragePtr
    {
        hkArray<CodecRawUlong,hkContainerHeapAllocator> m_nodes;
        unsigned __int64 m_firstFree;
    };
    template<class T0> struct Tree : public T0
    {
        struct NodeContext
        {
            hkAabb m_aabb;
            const hkcdDynamicTree::CodecRawUlong* m_node;
            unsigned __int64 m_index;
        };
        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned __int64 m_root;
    };
}
namespace hkGeometryProcessingInternals
{
    struct NearestFeaturePolicy
    {
        const hkcdDynamicTree::CodecRawUlong* m_leaf;
        template<class NodeContext> inline void processLeaf(const hkVector4f& point, const NodeContext& leaf, hkSimdFloat32& distanceSquared)
        {
            hkVector4f center;
            leaf.m_aabb.getCenter(center);
            hkVector4f d;
            d.setSub(point, center);
            const hkSimdFloat32 distance = d.lengthSquared<3>();
            if (distance < distanceSquared)
            {
                distanceSquared = distance;
                m_leaf = leaf.m_node;
            }
        }
    };
}

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries
{
    template<class T0> struct BaseWrapper
    {
        T0& m_query;
    };
    template<class T0> struct ClosestFromPointWrapper : public BaseWrapper<T0>
    {
        hkVector4f m_point;
        hkSimdFloat32 m_distanceSquared;
        int m_selectResult;

        hkSimdFloat32 distanceSquared(const hkAabb& box) const
        {
            hkVector4f closest;
            closest.setMax(box.m_min, m_point);
            closest.setMin(box.m_max, closest);
            hkVector4f d;
            d.setSub(m_point, closest);
            return d.lengthSquared<3>();
        }
        template<class NodeContext> inline void processLeaf(const NodeContext& leaf)
        {
            this->m_query.processLeaf(m_point, leaf, m_distanceSquared);
        }
    };

    template<class Tree, class Stack, class Query> static void unary(Tree const & tree, Stack & stackInstance, Query & query)
    {
        typedef typename Tree::NodeContext NodeContext;
        if (tree.m_root)
        {
            const int base = stackInstance.m_stack.getSize();
            NodeContext current;
            current.m_index = tree.m_root;
            current.m_node = tree.m_nodes.begin() + current.m_index;
            current.m_aabb = current.m_node->m_aabb;
            if (query.distanceSquared(current.m_aabb) <= query.m_distanceSquared)
            {
                for (;;)
                {
                    if ((unsigned int)current.m_node->m_children[0] != 0)
                    {
                        NodeContext children[2];
                        children[0].m_index = current.m_node->m_children[0];
                        children[1].m_index = current.m_node->m_children[1];
                        children[0].m_node = tree.m_nodes.begin() + children[0].m_index;
                        children[1].m_node = tree.m_nodes.begin() + children[1].m_index;
                        children[0].m_aabb = children[0].m_node->m_aabb;
                        children[1].m_aabb = children[1].m_node->m_aabb;
                        const hkSimdFloat32 d0 = query.distanceSquared(children[0].m_aabb);
                        int h0 = (d0 <= query.m_distanceSquared) ? 1 : 0;
                        const hkSimdFloat32 d1 = query.distanceSquared(children[1].m_aabb);
                        int hit = 0;
                        if (d1 <= query.m_distanceSquared) hit = 2;
                        hit |= h0;
                        if (hit == 3)
                        {
                            query.m_selectResult = d1 < d0 ? 1 : 0;
                        }
                        switch (hit)
                        {
                        case 0:
                            if (stackInstance.m_stack.getSize() <= base)
                            {
                                return;
                            }
                            {
                                const unsigned __int64& top = stackInstance.m_stack.back();
                                stackInstance.m_stack.popBack();
                                current.m_index = top;
                                current.m_node = tree.m_nodes.begin() + current.m_index;
                                current.m_aabb = current.m_node->m_aabb;
                            }
                            continue;
                        case 1:
                            current = children[0];
                            continue;
                        case 2:
                            current = children[1];
                            continue;
                        case 3:
                            {
                                const hkLong first = query.m_selectResult;
                                stackInstance.m_stack.expandOne() = children[1 - (int)first].m_index;
                                current = children[first];
                            }
                            continue;
                        }
                    }
                    else
                    {
                        query.processLeaf(current);
                    }
                    if (stackInstance.m_stack.getSize() <= base)
                    {
                        break;
                    }
                    const unsigned __int64& top = stackInstance.m_stack.back();
                    stackInstance.m_stack.popBack();
                    current.m_index = top;
                    current.m_node = tree.m_nodes.begin() + current.m_index;
                    current.m_aabb = current.m_node->m_aabb;
                }
            }
        }
    }
};

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> >(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>&, hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>&, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>&);
}   // namespace ns_hkcdTreeQueries_unary_uint64_hkGeometryProcessingInternals_NearestFeaturePolicy
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14180bc30  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:61
namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int_ctor {
// src: PC_PDB_2019 0x14180bc30

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* alloc, int32_t size);

struct hkLocalArray {
    int32_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    int32_t* m_localMemory;
    int32_t m_initialCapacity;
};

hkLocalArray* hkcdTreeQueriesStacks_Dynamic_64_unsigned_int_ctor(hkLocalArray* self, int32_t reserve) {
    int32_t cap = (reserve > 0x40) ? reserve : 0x40;
    self->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    self->m_data = nullptr;
    self->m_size = 0;
    self->m_initialCapacity = cap;
    int32_t* mem = nullptr;
    if (cap != 0) {
        auto* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t bytes = (cap * 4 + 0x7f) & ~0x7f;
        uint8_t* cur = alloc->m_cur;
        uint8_t* nxt = cur + static_cast<int64_t>(bytes);
        if (bytes <= alloc->m_slabSize && nxt <= alloc->m_end) {
            alloc->m_cur = nxt;
            mem = reinterpret_cast<int32_t*>(cur);
        } else {
            mem = static_cast<int32_t*>(hkLifoAllocator_allocateFromNewSlab(alloc, bytes));
        }
    }
    self->m_data = mem;
    self->m_localMemory = mem;
    self->m_capacityAndFlags = cap | static_cast<int32_t>(0x80000000u);
    return self;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int_ctor

// @f4 0x14180bcc0  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:61
namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int64_ctor {
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

class hkLifoAllocator
{
protected:
    void* allocateFromNewSlab(int bytes);

public:
    uint8_t pad0[0x10];
    int m_slabSize;
    uint8_t pad14[4];
    void* m_cur;
    void* m_end;
};

class hkLifoAllocatorAccess : public hkLifoAllocator
{
public:
    void* callAllocate(int bytes)
    {
        return allocateFromNewSlab(bytes);
    }
};

namespace hkcdTreeQueriesStacks
{
template <int N, typename T>
class Dynamic
{
public:
    Dynamic(int reserve);

private:
    uint8_t m_stack[0x20];
};
}

// src: PC_PDB_2019 0x14180bcc0
hkcdTreeQueriesStacks::Dynamic<64, unsigned __int64>::Dynamic(int reserve)
{
    int capacity = 0x40;
    if (reserve > capacity)
        capacity = reserve;

    *(int*)(m_stack + 0xc) = 0x80000000;
    *(void**)m_stack = nullptr;
    *(int*)(m_stack + 8) = 0;
    *(int*)(m_stack + 0x18) = capacity;

    void* storage = nullptr;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (capacity * 8 + 0x7f) & 0xffffff80;
        void* oldTop = allocator->m_cur;
        void* newTop = (void*)((uint8_t*)oldTop + (intptr_t)bytes);
        if (bytes <= allocator->m_slabSize && newTop <= allocator->m_end)
        {
            allocator->m_cur = newTop;
            storage = oldTop;
        }
        else
        {
            storage = ((hkLifoAllocatorAccess*)allocator)->callAllocate(bytes);
        }
    }

    *(void**)m_stack = storage;
    *(void**)(m_stack + 0x10) = storage;
    *(int*)(m_stack + 0xc) = capacity | 0x80000000;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int64_ctor

// @f4 0x14180bff0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_unsigned_int64_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// TLS slot holding the calling thread's hkMemoryRouter.
extern unsigned long hkMemoryRouter_s_memoryRouter;


class hkLifoAllocator : public hkMemoryAllocator
{
public:
    void* fastBlockAlloc(int numBytes)
    {
        const int alignedSize = (numBytes + 127) & ~127;
        void* result = m_cur;
        void* next = static_cast<char*>(m_cur) + alignedSize;
        if (alignedSize <= m_slabSize && next <= m_end)
        {
            m_cur = next;
        }
        else
        {
            result = allocateFromNewSlab(alignedSize);
        }
        return result;
    }

protected:
    void* allocateFromNewSlab(int nbytes);

public:
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
};

// The router's lifo stack allocator is its first member.
inline hkLifoAllocator& GetThreadStack()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}


template <class T, class Allocator>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x14180bff0
template <>
hkLocalArray<unsigned __int64>::hkLocalArray(int capacity)
    : m_initialCapacity(capacity)
{
    unsigned __int64* memory = 0;
    if (capacity)
    {
        memory = static_cast<unsigned __int64*>(GetThreadStack().fastBlockAlloc(capacity * static_cast<int>(sizeof(unsigned __int64))));
    }
    m_data = memory;
    m_localMemory = memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace ns_hkLocalArray_unsigned_int64_ctor

// @f4 0x14180c080  Havok/common/base/container/tree/hksortedtree.h:60
namespace ns_hkSortedTree_ctor_hkGeometryProcessingInternals {
// src: PC_PDB_2019 0x14180c080

// The sorted tree and its node type are not in the shared headers; only the header fields this
// constructor initialises are declared here.
namespace hkGeometryProcessingInternals
{
struct ClusterQueueNode;
}

struct hkSortedTreeBase
{
    struct CompareValues;

    struct Prng
    {
        unsigned int state[5];  // 0x00
    };
};

template <typename T, typename C, typename I, int N>
struct hkSortedTree : hkSortedTreeBase
{
    struct Node;

    T* m_nodes;            // 0x00
    int m_numNodes;        // 0x08
    int m_size;            // 0x0c
    int m_root;            // 0x10
    int m_free;            // 0x14
    int m_unk18;           // 0x18
    hkSortedTreeBase::Prng m_prng;  // 0x1c

    hkSortedTree(int numNodes);
};

void hkSortedTree_clear_hkGeometryProcessingInternals(void* tree, int numNodes);

hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::
    hkSortedTree(int numNodes)
{
    m_size = 0x80000000;
    m_nodes = 0;
    m_numNodes = 0;
    m_prng.state[0] = 0x75bcd15;
    m_prng.state[1] = 0xdfb38d3;
    m_prng.state[2] = 0x149aa440;
    *reinterpret_cast<unsigned __int64*>(&m_prng.state[3]) = 0x1b3a0c83;
    hkSortedTree_clear_hkGeometryProcessingInternals(this, numNodes);
}
}   // namespace ns_hkSortedTree_ctor_hkGeometryProcessingInternals

// @f4 0x14180c0d0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:71
namespace ns_hkGeometryProcessingInternals_ClusterQueueNode_ctor {
namespace hkcdDynamicTree
{
    // One node of a dynamic AABB tree: its box, parent and two children (a leaf has no first child).
    // src: PC_PDB_2019 (hkcdDynamicTree::CodecRawUint, 0x30 bytes); the box is not read here
    struct CodecRawUint
    {
        unsigned char m_aabb[0x20];      // 0x00 hkAabb
        unsigned int m_parent;           // 0x20
        unsigned int m_children[2];      // 0x24
        unsigned int m_pad2c;            // 0x2c
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::DynamicStorage32, 0x18 bytes): the node array and its free list
    struct DynamicStorage32
    {
        typedef unsigned int Index;

        CodecRawUint* m_nodes;           // 0x00 hkArray data
        int m_size;                      // 0x08
        int m_capacityAndFlags;          // 0x0c
        unsigned int m_firstFree;        // 0x10
        unsigned int m_pad14;            // 0x14
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::Tree<STORAGE>)
    template <class STORAGE>
    struct Tree : public STORAGE
    {
        typedef typename STORAGE::Index Index;

        // The node after the leaf aLeaf in a depth-first walk of the branch below aRoot, or 0 at the walk's end.
        // src: reasoned name
        Index getNextAfterLeaf(Index aLeaf, Index aRoot) const
        {
            Index parent = this->m_nodes[aLeaf].m_parent;
            Index last = aLeaf;
            while (parent != aRoot && this->m_nodes[parent].m_children[1] == last)
            {
                last = parent;
                parent = this->m_nodes[parent].m_parent;
            }
            const Index next = parent ? this->m_nodes[parent].m_children[1] : last;
            if (parent == aRoot && next == last)
                return 0;
            return next;
        }

        unsigned int m_numLeaves;        // 0x18
        unsigned int m_path;             // 0x1c
        Index m_root;                    // 0x20
        unsigned int m_pad24;            // 0x24
    };
}

namespace hkGeometryProcessingInternals
{
    // A branch of the tree waiting to be clustered, with its leaf count.  src: PC_PDB_2019 (ClusterQueueNode, 8 bytes)
    struct ClusterQueueNode
    {
        ClusterQueueNode(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>& tree, unsigned int index);

        unsigned int m_index;   // 0x0
        int m_value;            // 0x4
    };

    // src: PC_PDB_2019 0x14180c0d0
    // Queues a branch with the number of leaves below it (the walk of Tree::countLeaves, kept copy 0x14180e9e0).
    ClusterQueueNode::ClusterQueueNode(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>& tree,
                                       unsigned int index)
    {
        m_index = index;
        int numLeaves = 0;
        if (index)
        {
            unsigned int node = tree.m_nodes[index].m_children[0];
            if (node)
            {
                do
                {
                    const unsigned int child = tree.m_nodes[node].m_children[0];
                    numLeaves += (child == 0);
                    node = child ? child : tree.getNextAfterLeaf(node, index);
                } while (node);
                m_value = numLeaves;
                return;
            }
            m_value = 1;
            return;
        }
        m_value = numLeaves;
    }
}
}   // namespace ns_hkGeometryProcessingInternals_ClusterQueueNode_ctor

// @f4 0x14180c200  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h:192
namespace ns_hkgpAbstractMesh_EdgeIterator_ctor_hkgpIndexedMeshDefinitions {
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h and hkgpAbstractMesh.inl (EdgeIterator, getEdgeIterator), Topology/hkgpTopology.h, IndexedMesh/hkgpIndexedMesh.h (hkgpIndexedMeshDefinitions)

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isNaked() const { return (!link().isValid()); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };

        __forceinline T* getFirst() const { return (m_used); }

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
        static __forceinline bool isOrdered(const VERTEX* a, const VERTEX* b)
        {
            const int c((*a).compare(*b));
            if (c < 0) return (true);
            if (c > 0) return (false);
            return (true);
        }
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    /// Edge iterator
    /// \note Only iterate over master edges
    struct EdgeIterator
    {
    private:
        friend class hkgpAbstractMesh;
        EdgeIterator() {}
        EdgeIterator(Edge first);
        Edge m_edge;

    private:
        void next();
    };

    __forceinline EdgeIterator getEdgeIterator() const { return (EdgeIterator(EDGE(m_triangles.getFirst(), 0))); }

    VertexList m_vertices;
    TriangleList m_triangles;
};

struct hkgpIndexedMeshDefinitions
{
    struct VertexBase
    {
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        __forceinline int compare(const Vertex& other) const { return m_index < other.m_index ? -1 : (m_index > other.m_index ? +1 : 0); }
        hkUlong m_index;
        hkInt32 m_lidx;
        hkInt32 m_numRefs;
    };

    struct BaseTriangle
    {
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkUlong m_index;
        hkInt32 m_set;
        hkInt32 m_material;
        hkInt32 m_flags;
        hkInt32 m_lidx;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle>() {}
        Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle>(t, e) {}
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle>(id) {}
    };
};

typedef hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle> IndexedMeshBase;

template <>
IndexedMeshBase::EdgeIterator::EdgeIterator(Edge first) : m_edge(first)
{
    if (m_edge.isValid() && !m_edge.isMaster()) next();
}
}   // namespace ns_hkgpAbstractMesh_EdgeIterator_ctor_hkgpIndexedMeshDefinitions

// @f4 0x14180c310  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:89
namespace ns_hkGeometryProcessingInternals_TJunctionsQuery_ctor {




struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a, m_b, m_c, m_material;
    };

    hkArray<hkVector4f> m_vertices;   // +0x10
    hkArray<Triangle> m_triangles;    // +0x20
};

struct hkgpIndexedMeshDefinitions
{
    struct Vertex
    {
        Vertex* m_prev;
        Vertex* m_next;
        int m_index;  // +0x10
    };

    struct Triangle
    {
        Triangle* m_prev;
        Triangle* m_next;
        Vertex* m_vertices[3];  // +0x10
    };

    struct Edge
    {
        // Successor and predecessor of a corner index (0..2), packed two bits per entry.
        static int NextIndex(int index) { return static_cast<int>((static_cast<int64_t>(9) >> (index * 2)) & 3); }
        static int PrevIndex(int index) { return static_cast<int>((static_cast<int64_t>(0x12) >> (index * 2)) & 3); }

        Vertex* start() const { return m_triangle->m_vertices[m_index]; }
        Vertex* end() const { return m_triangle->m_vertices[NextIndex(m_index)]; }
        Vertex* apex() const { return m_triangle->m_vertices[PrevIndex(m_index)]; }

        Triangle* m_triangle;
        int m_index;
    };
};

namespace hkGeometryProcessingInternals
{
    struct TJunctionsQuery
    {
        TJunctionsQuery(const hkSimdFloat32& distanceSq, hkGeometry& geometry, hkgpIndexedMeshDefinitions::Edge edge);

        bool m_found;                                // +0x00
        hkSimdFloat32 m_distanceSq;                  // +0x10
        hkGeometry& m_geometry;                      // +0x20
        hkgpIndexedMeshDefinitions::Edge m_edge;     // +0x28
        int m_verticesIndex[3];                      // +0x38
        hkVector4f m_verticesPosition[3];            // +0x50
    };

    // src: PC_PDB_2019 0x14180c310
    TJunctionsQuery::TJunctionsQuery(const hkSimdFloat32& distanceSq, hkGeometry& geometry, hkgpIndexedMeshDefinitions::Edge edge)
        : m_found(false), m_distanceSq(distanceSq), m_geometry(geometry), m_edge(edge)
    {
        const int startIndex = edge.start()->m_index;
        m_verticesIndex[0] = startIndex;
        const int endIndex = edge.end()->m_index;
        m_verticesIndex[1] = endIndex;
        const int apexIndex = edge.apex()->m_index;
        m_verticesIndex[2] = apexIndex;
        m_verticesPosition[0] = m_geometry.m_vertices[startIndex];
        m_verticesPosition[1] = m_geometry.m_vertices[endIndex];
        m_verticesPosition[2] = m_geometry.m_vertices[apexIndex];
    }
}
}   // namespace ns_hkGeometryProcessingInternals_TJunctionsQuery_ctor

// @f4 0x14180c570  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:101
namespace ns_hkGeometryProcessing_HashTable_dtor_hkgpIndexedMesh {
// The engine's memory manager: releases a block of the given size.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkGeometryProcessing_HashTable_dtor_hkgpIndexedMesh(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkGeometryProcessing_HashTable_dtor_hkgpIndexedMesh

// @f4 0x14180c630  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:101
namespace ns_hkGeometryProcessing_HashTable_dtor_hkGeometryProcessingInternals {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x14180c630)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 12);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkGeometryProcessing_HashTable_dtor_hkGeometryProcessingInternals

// @f4 0x14180c700  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:11
void hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Triangle(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_Triangle(void*);

void hkgpAbstractMeshDefinitions_List_dtor_hkgpIndexedMeshDefinitions_Triangle(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_Triangle(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Triangle(apArg1);
}

// @f4 0x14180c720  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:11
namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpIndexedMeshDefinitions_VertexBase {
void hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Vertex(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_VertexBase(void*);

void hkgpAbstractMeshDefinitions_List_dtor_hkgpIndexedMeshDefinitions_VertexBase(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_VertexBase(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Vertex(apArg1);
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpIndexedMeshDefinitions_VertexBase

// @f4 0x14180c740  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:101
namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Triangle {
// src: PC_PDB_2019 0x14180c740
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0xe08];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class PoolD
{
public:
	PoolBlock* m_pFreeList;

	~PoolD();
};

// src: PC_PDB_2019 0x14180c740
PoolD::~PoolD()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Triangle

// @f4 0x14180c7b0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:101
namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Vertex {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
namespace hkgpIndexedMeshDefinitions { struct Vertex; }
namespace hkGeometryProcessing {
template <class T, int N, class Allocator>
class PoolAllocator {
public:
    struct Block {
        uint8_t m_storage[0x608];
        Block* m_prev;        // 608
        Block* m_next;        // 610
        uint64_t m_numUsed;   // 618
    };
    ~PoolAllocator();
    void releaseBlock(Block* b) {
        if (b->m_prev)
            b->m_prev->m_next = b->m_next;
        else
            m_firstBlock = b->m_next;
        if (b->m_next)
            b->m_next->m_prev = b->m_prev;
        Allocator::get().blockFree(b, sizeof(Block));
    }
    Block* m_firstBlock;
};
}
typedef hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Vertex, 32, hkContainerHeapAllocator> VertexPool;

// src: PC_PDB_2019 0x14180c7b0
template <>
VertexPool::~PoolAllocator() {
    while (m_firstBlock)
        releaseBlock(m_firstBlock);
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Vertex

// @f4 0x14180c820  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpIndexedMesh_EdgeMatch_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x14180c820)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkgpIndexedMesh_EdgeMatch_hkContainerHeapAllocator_dtor

// @f4 0x14180c880  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkGeometryProcessing {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180c880)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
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
}   // namespace ns_hkArray_dtor_hkGeometryProcessing

// @f4 0x14180c8e0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_ClusterQueueNode {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180c8e0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[5];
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
}   // namespace ns_hkArray_dtor_ClusterQueueNode

// @f4 0x14180c940  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpIndexedMesh_SetInfos_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141572400 (twin 0x14180c940)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;


    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hkgpIndexedMesh_SetInfos_hkContainerHeapAllocator_dtor

// @f4 0x14180ca00  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkgpIndexedMesh {
// The engine's memory manager: releases a block of the given size.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_dtor_hkgpIndexedMesh(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hkgpIndexedMesh

// @f4 0x14180cac0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkGeometryProcessing_2 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x14180cac0)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 12);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hkGeometryProcessing_2

// @f4 0x14180cca0  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_uint64_hkgpIndexedMeshDefinitions(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x14180ccd0
namespace ns_hkSortedTree_dtor_hkGeometryProcessingInternals {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180ccd0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[5];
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
}   // namespace ns_hkSortedTree_dtor_hkGeometryProcessingInternals

// @f4 0x14180cd30  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:118
namespace ns_hkgpAbstractMesh_dtor_hkgpIndexedMeshDefinitions {
extern void* hkgpAbstractMesh_vftable_hkgpIndexedMeshDefinitions;
extern void* hkBaseObject_vftable;

struct MeshPartA
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct MeshPartB
{
    uint64_t unk00;
};

struct MeshObject
{
    void** vtable;
    uint64_t unk08;
    MeshPartA partA;
    MeshPartB partB;
};

void hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_Triangle(MeshPartB* part);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Triangle(MeshPartB* part);
void hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_VertexBase(MeshPartA* part);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Vertex(MeshPartA* part);

void hkgpAbstractMesh_dtor_hkgpIndexedMeshDefinitions(MeshObject* self)
{
    self->vtable = &hkgpAbstractMesh_vftable_hkgpIndexedMeshDefinitions;
    hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_Triangle(&self->partB);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Triangle(&self->partB);
    hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_VertexBase(&self->partA);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Vertex(&self->partA);
    self->vtable = &hkBaseObject_vftable;
}
}   // namespace ns_hkgpAbstractMesh_dtor_hkgpIndexedMeshDefinitions

// @f4 0x14180cd90
namespace ns_hkgpIndexedMesh_SetInfos_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkgpIndexedMesh_SetInfos_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkgpIndexedMesh_SetInfos_dtor

// @f4 0x14180cdf0
namespace ns_hkgpIndexedMesh_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct Item {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct Arr {
    Item* data;
    uint32_t size;
    uint32_t capacity;
};

struct Vec {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint8_t hkgpAbstractMesh_vftable_hkgpIndexedMeshDefinitions[];
extern uint8_t hkBaseObject_vftable[];

static inline hkMemoryAllocator* alloc()
{
    return (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
}

struct hkgpIndexedMesh {
    void** vptr;            // 0x00
    uint8_t pad08[8];       // 0x08
    uint8_t m10[0x18];      // 0x10
    uint8_t m28[0x18];      // 0x28
    Arr m_vMap;      // 0x40
    Arr m_eMap;      // 0x50
    uint8_t pad60[8];       // 0x60
    Vec m_invalidTriangles;      // 0x68
    uint8_t pad78[8];       // 0x78
    Arr m_sets;      // 0x80
};

void hkMapBase_clearAndDeallocate_uint64(void* map, void* allocator);
void hkMapBase_dtor_uint64(void* map);
void hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_Triangle(void* list);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Triangle(void* pool);
void hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_VertexBase(void* list);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Vertex(void* pool);

// src: PC_PDB_2019 0x14180cdf0
void hkgpIndexedMesh_dtor(hkgpIndexedMesh* mesh)
{
    Arr* a80 = &mesh->m_sets;
    Arr* a50 = &mesh->m_eMap;
    Item* items = a80->data;
    for (int i = (int)a80->size - 1; i >= 0; --i) {
        Item& it = items[i];
        uint32_t cap = it.capacity;
        it.size = 0;
        if ((int)cap >= 0)
            alloc()->Free(it.data, (cap & 0x3fffffff) * 4);
        it.data = 0;
        it.capacity = 0x80000000;
    }
    uint32_t cap = a80->capacity;
    a80->size = 0;
    if ((int)cap >= 0)
        alloc()->Free(a80->data, (cap & 0x3fffffff) * 16);
    a80->data = 0;
    a80->capacity = 0x80000000;

    cap = mesh->m_invalidTriangles.capacity;
    mesh->m_invalidTriangles.size = 0;
    if ((int)cap >= 0)
        alloc()->Free(mesh->m_invalidTriangles.data, (cap & 0x3fffffff) * 8);
    mesh->m_invalidTriangles.data = 0;
    mesh->m_invalidTriangles.capacity = 0x80000000;

    items = a50->data;
    for (int i = (int)a50->size - 1; i >= 0; --i) {
        Item& it = items[i];
        cap = it.capacity;
        it.size = 0;
        if ((int)cap >= 0)
            alloc()->Free(it.data, (cap & 0x3fffffff) * 16);
        it.data = 0;
        it.capacity = 0x80000000;
    }
    cap = a50->capacity;
    a50->size = 0;
    if ((int)cap >= 0)
        alloc()->Free(a50->data, (cap & 0x3fffffff) * 16);
    a50->data = 0;
    a50->capacity = 0x80000000;

    hkMapBase_clearAndDeallocate_uint64(&mesh->m_vMap, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(&mesh->m_vMap);
    mesh->vptr = (void**)hkgpAbstractMesh_vftable_hkgpIndexedMeshDefinitions;
    hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_Triangle(&mesh->m28);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Triangle(&mesh->m28);
    hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_VertexBase(&mesh->m10);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Vertex(&mesh->m10);
    mesh->vptr = (void**)hkBaseObject_vftable;
}
}   // namespace ns_hkgpIndexedMesh_dtor

// @f4 0x14180cff0  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_hkgpIndexedMesh_EdgeMatch_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_hkgpIndexedMesh_EdgeMatch_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_hkgpIndexedMesh_EdgeMatch_operator_delete

// @f4 0x14180d030  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_operator_delete_hkGeometryProcessingInternals {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_operator_delete_hkGeometryProcessingInternals(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_operator_delete_hkGeometryProcessingInternals

// @f4 0x14180d070  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h:147
namespace ns_hkgpAbstractMesh_operator_delete_hkgpIndexedMeshDefinitions {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkgpAbstractMesh_operator_delete_hkgpIndexedMeshDefinitions(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkgpAbstractMesh_operator_delete_hkgpIndexedMeshDefinitions

// @f4 0x14180d0c0  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.h:115
namespace ns_hkgpIndexedMesh_SetInfos_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkgpIndexedMesh_SetInfos_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkgpIndexedMesh_SetInfos_operator_delete

// @f4 0x14180d1c0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h:197
namespace ns_hkgpAbstractMesh_EdgeIterator_operator_inc_int {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void hkgpAbstractMesh_EdgeIterator_next_hkgpIndexedMeshDefinitions(Object*, Object2*);

void* hkgpAbstractMesh_EdgeIterator_operator_inc_int(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m0;
    apArg2->m8 = apArg1->m8;
    hkgpAbstractMesh_EdgeIterator_next_hkgpIndexedMeshDefinitions(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkgpAbstractMesh_EdgeIterator_operator_inc_int

// @f4 0x14180d1f0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h:196
namespace ns_hkgpAbstractMesh_EdgeIterator_operator_inc_hkgpIndexedMeshDefinitions {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkgpAbstractMesh_EdgeIterator_next_hkgpIndexedMeshDefinitions(Object*);

Object* hkgpAbstractMesh_EdgeIterator_operator_inc_hkgpIndexedMeshDefinitions(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        hkgpAbstractMesh_EdgeIterator_next_hkgpIndexedMeshDefinitions(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkgpAbstractMesh_EdgeIterator_operator_inc_hkgpIndexedMeshDefinitions

// @f4 0x14180d240
namespace ns_hkGeometryProcessing_ConstFunction_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *hkGeometryProcessing_IFunction_hkVector4f_float_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *hkGeometryProcessing_ConstFunction_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &hkGeometryProcessing_IFunction_hkVector4f_float_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_hkGeometryProcessing_ConstFunction_scalar_deleting_dtor

// @f4 0x14180d270
namespace ns_hkGeometryProcessing_IFunction_hkVector4f_float_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkGeometryProcessing_IFunction_hkVector4f_float_vftable[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* hkGeometryProcessing_IFunction_hkVector4f_float_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkGeometryProcessing_IFunction_hkVector4f_float_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkGeometryProcessing_IFunction_hkVector4f_float_scalar_deleting_dtor

// @f4 0x14180d2a0
namespace ns_hkArray_scalar_deleting_dtor_hkgpIndexedMesh {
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
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkArray_scalar_deleting_dtor_hkgpIndexedMesh

// @f4 0x14180d320
namespace ns_hkArray_scalar_deleting_dtor_hkGeometryProcessingInternals {
struct Object;
struct hkMemoryAllocator;
struct Object3;
struct Object4;

struct Object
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

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hkArray_scalar_deleting_dtor_hkGeometryProcessingInternals(Object* apArg1, int apArg2)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m0, ((value & 0x3fffffff) + (value & 0x3fffffff) * 2) * 4);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->blockFree(apArg1, 0x10);
    }
    return apArg1;
}
}   // namespace ns_hkArray_scalar_deleting_dtor_hkGeometryProcessingInternals

// @f4 0x14180d3a0
namespace ns_hkgpAbstractMesh_scalar_deleting_dtor_hkgpIndexedMeshDefinitions {
struct Object;
struct Object2;
struct hkMemoryAllocator;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkgpAbstractMesh_vftable_hkgpIndexedMeshDefinitions[];
void hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Triangle(void*);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Vertex(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_Triangle(void*, int);
void hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_VertexBase(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkgpAbstractMesh_scalar_deleting_dtor_hkgpIndexedMeshDefinitions(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkgpAbstractMesh_vftable_hkgpIndexedMeshDefinitions;
    hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_Triangle(&apArg1->m28, apArg2);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Triangle(&apArg1->m28);
    hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_VertexBase(&apArg1->m10);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpIndexedMeshDefinitions_Vertex(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        int value5 = 0x40;
        if (apArg1->ma != 0xffff)
        {
            value5 = apArg1->ma;
        }
        Object2* result5 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result5->m58->blockFree(apArg1, value5);
    }
    return apArg1;
}
}   // namespace ns_hkgpAbstractMesh_scalar_deleting_dtor_hkgpIndexedMeshDefinitions

// @f4 0x14180d440
namespace ns_hkgpIndexedMesh_SetInfos_scalar_deleting_dtor {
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
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkgpIndexedMesh_SetInfos_scalar_deleting_dtor

// @f4 0x14180d4c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpIndexedMesh_EdgeMatch_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14180d4c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArrayBase_hkgpIndexedMesh_EdgeMatch_clearAndDeallocate

// @f4 0x14180d520  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkGeometryProcessingInternals {
// src: PC_PDB_2019 0x14180d520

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
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkGeometryProcessingInternals

// @f4 0x14180d570  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_ClusterQueueNode {
// src: PC_PDB_2019 0x14180d570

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
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 20u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_ClusterQueueNode

// @f4 0x14180d5c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpIndexedMesh_SetInfos_clearAndDeallocate {
// src: PC_PDB_2019 0x141571400 (twin 0x14180d5c0)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct Elem {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~Elem() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase {
    Elem* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_hkgpIndexedMesh_SetInfos_clearAndDeallocate(hkMemoryAllocator& alloc) {
        Elem* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call(hkArrayBase* a, hkMemoryAllocator& alloc) {
    a->hkArrayBase_hkgpIndexedMesh_SetInfos_clearAndDeallocate(alloc);
}
}   // namespace ns_hkArrayBase_hkgpIndexedMesh_SetInfos_clearAndDeallocate

// @f4 0x14180d690  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkgpIndexedMesh {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct Item {
    uint64_t unk00;
    uint64_t unk08;
};


struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* GlobalAllocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_hkgpIndexedMesh(ListArray* array, hkMemoryAllocator* alloc)
{
    ItemList* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator()->Free(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        alloc->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkgpIndexedMesh

// @f4 0x14180d760  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkArray_hkGeometryProcessingInternals_HashedEdgeValue {
// src: PC_PDB_2019 0x14180d760
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct HashedEdgeValue
{
	char m_pad[12];
};


template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14180d760
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkArray<HashedEdgeValue, hkContainerHeapAllocator> >;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkArray_hkGeometryProcessingInternals_HashedEdgeValue

// @f4 0x14180d830  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_expandBy_hkGeometryProcessingInternals {


namespace hkSortedTreeBase
{
    // Orders tree keys by value.
    struct CompareValues
    {
        bool operator()(const int& a, const int& b) const { return a < b; }
    };
}

namespace hkGeometryProcessingInternals
{
    // Queue entry for one cluster: the cluster's index and the number of clusters merged into it.
    struct ClusterQueueNode
    {
        int m_index;   // +0
        int m_count;   // +4
    };
}

// Binary tree over a fixed node capacity, stored in an array of nodes.
template <typename KEY, typename COMPARE, typename VALUE_TYPE, int SIZE>
class hkSortedTree
{
public:
    struct Node
    {
        KEY m_value;            // +0
        int m_children[2];      // +8
        int m_parent;           // +16
    };
};


// Growable array: storage pointer, element count and capacity (low 30 bits) plus flags.
template <typename T>
class hkArrayBase
{
public:
    // Adds room for n elements at the end and returns them, zeroed.
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T*  m_data;             // +0
    int m_size;             // +8
    int m_capacityAndFlags; // +12
};

typedef hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,
                     hkSortedTreeBase::CompareValues, int, 16>::Node QueueNode;

// src: PC_PDB_2019 0x14180d830
template <typename T>
T* hkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    const int oldSize = m_size;
    int newSize = oldSize + n;

    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        capacity *= 2;
        if (newSize < capacity)
            newSize = capacity;
        hkArrayUtil::_reserve(alloc, this, newSize, (int)sizeof(T));
    }

    T* p = m_data + m_size;
    for (long long i = 0; i < n; ++i)
    {
        if (p)
        {
            p->m_value.m_index = 0;
            p->m_value.m_count = 0;
        }
        ++p;
    }

    m_size += n;
    return m_data + oldSize;
}

template class hkArrayBase<QueueNode>;
}   // namespace ns_hkArrayBase_expandBy_hkGeometryProcessingInternals

// @f4 0x14180d8c0  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkGeometry_Triangle_expandBy {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x14180d8c0
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometry {
struct Triangle
{
    uint64_t unk00;
    uint64_t unk08;
};
}

template hkGeometry::Triangle* hkArrayBase<hkGeometry::Triangle>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkGeometry_Triangle_expandBy

// @f4 0x14180d930  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkGeometryProcessing_SurfaceSampler_Element_expandOne {

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int reqElemSizeInBytes);
};

namespace hkGeometryProcessing {
struct SurfaceSampler {
    struct Element {
        uint64_t m_data;
    };
};
} // namespace hkGeometryProcessing

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const {
        return m_capacityAndFlags & CAPACITY_MASK;
    }

    T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x14180d930
template <>
hkGeometryProcessing::SurfaceSampler::Element&
hkArrayBase<hkGeometryProcessing::SurfaceSampler::Element>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::_reserveMore(alloc, this, static_cast<int>(sizeof(hkGeometryProcessing::SurfaceSampler::Element)));
    }
    return m_data[m_size++];
}
}   // namespace ns_hkArrayBase_hkGeometryProcessing_SurfaceSampler_Element_expandOne

// @f4 0x14180d980  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkGeometryProcessingInternals_HashedEdgeValue_expandOne {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x14180d980
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessingInternals
{
    // An edge hash entry; all fields start invalid (-1).
    struct HashedEdgeValue
    {
        HashedEdgeValue() : m_a(-1), m_b(-1), m_value(-1) {}

        int m_a;
        int m_b;
        int m_value;
    };
}

template hkGeometryProcessingInternals::HashedEdgeValue& hkArrayBase<hkGeometryProcessingInternals::HashedEdgeValue>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkGeometryProcessingInternals_HashedEdgeValue_expandOne

// @f4 0x14180d9f0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_expandOne_hkGeometryProcessingInternals {
typedef unsigned short hkUint16;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x14180d9f0
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessingInternals
{
    // A cluster-merge candidate (8 bytes, zeroed on construction).
    struct ClusterQueueNode
    {
        ClusterQueueNode() : m_cost(0), m_index(0) {}

        int m_cost;
        int m_index;
    };
}

struct hkSortedTreeBase
{
    struct CompareValues;
};

template<typename T, typename COMP, typename INDEX, int GROWTH>
struct hkSortedTree
{
    struct Node
    {
        T     m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };
};

typedef hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node ClusterTreeNode;
template ClusterTreeNode& hkArrayBase<ClusterTreeNode>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_expandOne_hkGeometryProcessingInternals

// @f4 0x14180da50  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkGeometryProcessing_SurfaceSampler_Element_reserve {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkGeometryProcessing_SurfaceSampler_Element_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkGeometryProcessing_SurfaceSampler_Element_reserve

// @f4 0x14180daa0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_ClusterQueueNode {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*, void*, HashTable*, int, int);

LocalHashSlot* hkArrayBase_reserve_hkGeometryProcessingInternals(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot*>(slot), alloc, reinterpret_cast<HashTable*>(table), n, 0x14);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_ClusterQueueNode

// @f4 0x14180daf0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_HashedEdgeValue {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14180daf0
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
}   // namespace ns_hkArrayBase_reserve_HashedEdgeValue

// @f4 0x14180db40  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_hkVector4f_reserveExactly {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkVector4f_reserveExactly(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 0x10);
    else
        slot->value = 0;
    return slot;
}
}   // namespace ns_hkArrayBase_hkVector4f_reserveExactly

// @f4 0x14180db90  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_hkGeometryProcessingInternals {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x14180db90
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

namespace hkGeometryProcessingInternals
{
    struct HashedEdgeValue
    {
        int m_a;
        int m_b;
        int m_value;
    };
}

template void hkArrayBase<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_setSize_hkGeometryProcessingInternals

// @f4 0x14180dc90  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_hkVector4f_setSize_hkGeometryProcessing {



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x14180dc90
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};



template void hkArrayBase<hkVector4f>::_setSize(hkMemoryAllocator& alloc, int n, hkVector4f const& fill);
}   // namespace ns_hkArrayBase_hkVector4f_setSize_hkGeometryProcessing

// @f4 0x14180dfd0  Havok/geometry/collide/algorithms/triangle/hkcdTriangleUtil.inl:48
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdTriangleUtil
{
// src: PC_PDB_2019 0x14180dfd0
void calcUnitPlaneEquation(hkVector4f const& vA, hkVector4f const& vB, hkVector4f const& vC, hkVector4f& planeOut)
{
    hkVector4f ba;
    ba.setSub(vB, vA);
    hkVector4f ca;
    ca.setSub(vC, vA);
    hkVector4f cross;
    cross.setCross(ba, ca);
    hkSimdFloat32 lenSq = cross.lengthSquared<3>();
    hkVector4f normal;
    normal.setMul(lenSq.sqrtInverse(), cross);
    hkSimdFloat32 negD = -normal.dot<3>(vA);
    planeOut.setXYZ_W(normal, negD);
}
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14180e090  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:107
namespace ns_hkGeometryProcessing_HashTable_clear_hkGeometryProcessingInternals {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

struct ListArray {
    ItemList* data;
    uint32_t size;
    uint32_t unk0c;
    uint32_t unk10;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkGeometryProcessing_HashTable_clear_hkGeometryProcessingInternals(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->bufFree(entry.data, (capacity & 0x3fffffff) * 12);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t* sizeSlot = &array->size;
    *sizeSlot = 0;
    array->unk10 = 0;
}
}   // namespace ns_hkGeometryProcessing_HashTable_clear_hkGeometryProcessingInternals

// @f4 0x14180e130  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:185
namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpIndexedMeshDefinitions_Triangle {
// src: PC_PDB_2019 0x14180e130
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0xe08];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class PoolD
{
public:
	PoolBlock* m_pFreeList;

	~PoolD();
};

// src: PC_PDB_2019 0x14180e130
PoolD::~PoolD()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpIndexedMeshDefinitions_Triangle

// @f4 0x14180e1a0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:185
namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpIndexedMeshDefinitions_Vertex {
// src: PC_PDB_2019 0x14180e1a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0x608];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class Pool
{
public:
	PoolBlock* m_pFreeList;

	void clear();
};

// src: PC_PDB_2019 0x14180e1a0
void Pool::clear()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpIndexedMeshDefinitions_Vertex

// @f4 0x14180e250  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkgpIndexedMesh_SetInfos_clear {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct CellLike
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14180e250
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<CellLike>;
}   // namespace ns_hkArrayBase_hkgpIndexedMesh_SetInfos_clear

// @f4 0x14180e2f0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_clear_hkgpIndexedMesh {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;



template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14180e2f0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkArray<Edge, hkContainerHeapAllocator> >;
}   // namespace ns_hkArrayBase_clear_hkgpIndexedMesh

// @f4 0x14180e390  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_clear_hkGeometryProcessingInternals {


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct HashedEdgeValue
{
	char m_pad[12];
};


template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14180e390
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkArray<HashedEdgeValue, hkContainerHeapAllocator> >;
}   // namespace ns_hkArrayBase_clear_hkGeometryProcessingInternals

// @f4 0x14180e430  Havok/common/base/container/tree/hksortedtree.inl:27
namespace ns_hkSortedTree_clear_hkGeometryProcessingInternals {
namespace hkGeometryProcessingInternals
{
struct ClusterQueueNode
{
    ClusterQueueNode() : clusterIndex(0), cost(0.0f) {}
    int clusterIndex;
    float cost;
};
}

struct hkSortedTreeBase
{
    struct CompareValues {};
    struct Prng
    {
        void reset()
        {
            x = 123456789;
            y = 234567891;
            z = 345678912;
            w = 456789123;
            carry = 0;
        }
        unsigned int x, y, z, w, carry;
    };
};

template <class Value, class Compare, class Index, int BlockSize>
struct hkSortedTree : hkSortedTreeBase
{
    struct Node
    {
        Value value;
        Index parent;
        Index children[2];
    };
    void clear(int numNodes);
    void preAllocateNodes(int numNodes);
    hkArray<Node, hkContainerHeapAllocator> m_nodes;
    int m_size;
    Index m_root;
    Index m_free;
    Prng m_prng;
};

// src: PC_PDB_2019 0x14180e430
template <>
void hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,
    hkSortedTreeBase::CompareValues, int, 16>::clear(int numNodes)
{
    m_root = 0;
    m_free = 0;
    m_size = 0;
    m_prng.reset();
    m_nodes.clearAndDeallocate();
    m_nodes.expandOne();
    preAllocateNodes(numNodes);
}
}   // namespace ns_hkSortedTree_clear_hkGeometryProcessingInternals

// @f4 0x14180e4f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing {
// src: PC_PDB_2019 0x140060630 (twin 0x14180e4f0)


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
}   // namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing

// @f4 0x14180e550  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing_2 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180e550)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing_2

// @f4 0x14180e5b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_ClusterQueueNode {
// src: PC_PDB_2019 0x1400653a0 (twin 0x14180e5b0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[5];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_ClusterQueueNode

// @f4 0x14180e610  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_SetInfos {
// src: PC_PDB_2019 0x141572400 (twin 0x14180e610)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;


    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_SetInfos

// @f4 0x14180e6d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing_3 {
// The engine's memory manager: releases a block of the given size.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_clearAndDeallocate_hkgpIndexedMesh(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing_3

// @f4 0x14180e790  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing_4 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x14180e790)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 12);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkGeometryProcessing_4

// @f4 0x14180e850  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1455
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_collectLeaves {
struct CodecRawUint {
    char pad[0x20];
    hkUint32 m_parent;
    hkUint32 m_left;
    hkUint32 m_right;
    hkUint32 m_pad2c;
};

struct Tree {
    CodecRawUint* m_nodes;

    hkUint32 nextNode(hkUint32 root, hkUint32 cur) const {
        if (!cur) return 0;
        if (m_nodes[cur].m_left != 0) {
            return m_nodes[cur].m_left;
        }
        hkUint32 p = m_nodes[cur].m_parent;
        hkUint32 c = cur;
        while (p != root && m_nodes[p].m_right == c) {
            c = p;
            p = m_nodes[p].m_parent;
        }
        hkUint32 next = p ? m_nodes[p].m_right : c;
        if (p == root && next == c) {
            return 0;
        }
        return next;
    }

    void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_collectLeaves(hkUint32 root, hkArray<hkUint32>& out) const;
};

void Tree::hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_collectLeaves(hkUint32 node, hkArray<hkUint32>& indices) const {
    if (!node) {
        return;
    }
    if (m_nodes[node].m_left != 0) {
        hkUint32 cur = m_nodes[node].m_left;
        while (cur) {
            if (m_nodes[cur].m_left == 0) {
                indices.pushBack(cur);
            }
            cur = nextNode(node, cur);
        }
    } else {
        indices.pushBack(node);
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_collectLeaves

// @f4 0x14180e9e0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1414
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_countLeaves {
namespace hkcdDynamicTree {
struct Node {
    float m_aabb[8];            // bounds
    unsigned int m_parent;
    unsigned int m_children0;
    unsigned int m_children1;
    unsigned int m_data;
};
struct DynamicStorage32 {
    Node* m_nodes;
    unsigned int m_pad[4];
};
template <typename S> struct Tree : S {
    unsigned int m_numLeaves;
    unsigned int m_path;
    unsigned int m_root;
    int countLeaves(unsigned int node) const;
};


// Next node in a depth-first walk below root; 0 when the walk is finished.
static inline unsigned int nextLeafStep(const Node* nodes, unsigned int root, unsigned int cur)
{
    unsigned int p = nodes[cur].m_parent;
    unsigned int prev = cur;
    while (p != root && nodes[p].m_children1 == prev) {
        prev = p;
        p = nodes[p].m_parent;
    }
    unsigned int sib = p ? nodes[p].m_children1 : prev;
    if (p == root && sib == prev) return 0;
    return sib;
}

// src: PC_PDB_2019 0x14180e9e0
template <>
int Tree<DynamicStorage32>::countLeaves(unsigned int node) const
{
    int count = 0;
    if (node != 0) {
        const Node* nodes = m_nodes;
        unsigned int cur = nodes[node].m_children0;
        if (cur != 0) {
            do {
                unsigned int child = nodes[cur].m_children0;
                count += (child == 0);
                cur = child ? child : nextLeafStep(nodes, node, cur);
            } while (cur != 0);
        } else {
            return 1;
        }
    }
    return count;
}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_countLeaves

// @f4 0x14180eaf0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:231
struct Record
{
    unsigned __int64 unk00;
    float value;
};
float hkGeometryProcessing_ConstFunction_evaluate(const Record* record)
{
    return record->value;
}

// @f4 0x14180eb00  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:58
namespace ns_hkcdTreeQueries_unaryStackless_evaluate_DynamicStorage32 {
// Real name (PC_PDB_2019): hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unaryStackless<0,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy> >::evaluate
// Original source file: Havok/Common/Internal/GeometryProcessing/hkGeometryProcessing.cpp
// src: PC_PDB_2019 0x14180eb00

namespace hkcdTreeQueriesStacks
{
    struct Dynamic {};
}

namespace hkcdDynamicTree
{
    struct DynamicStoragePtr {};

    template <class TStorage>
    struct Tree
    {
    public:
        struct NodeContext {};
    };
}

namespace hkGeometryProcessingInternals
{
    struct NearestFeaturePolicy {};
}

template <class TStacks, int a, int b>
class hkcdTreeQueries
{
public:
    template <class TPolicy> struct BaseWrapper {};
    template <class TPolicy> struct ClosestFromPointWrapper : public BaseWrapper<TPolicy> {};

    template <int N, class TTree, class TWrapper>
    class unaryStackless
    {
    public:
        static void evaluate(TTree const&, typename TTree::NodeContext const&, TWrapper&);
    };
};

template <class TStacks, int a, int b>
template <int N, class TTree, class TWrapper>
void hkcdTreeQueries<TStacks, a, b>::unaryStackless<N, TTree, TWrapper>::evaluate(TTree const&, typename TTree::NodeContext const&, TWrapper&)
{
}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unaryStackless<0,
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>
>::evaluate(
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> const&,
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext const&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<hkGeometryProcessingInternals::NearestFeaturePolicy>&);
}   // namespace ns_hkcdTreeQueries_unaryStackless_evaluate_DynamicStorage32

// @f4 0x14180eb10  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:58
void hkcdTreeQueries_unaryStackless_evaluate()
{
}

// @f4 0x14180eb20  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_expandBy_hkGeometryProcessingInternals {
// src: PC_PDB_2019 0x14180eb20
// Grows the node array of a sorted tree by n nodes: it makes room for them,
// gives every new node an empty sort key and returns the first new node.
//
// Havok stand-in declarations (Havok/Common/Base/Container/Array/hkArray.h and
// Havok/Common/Internal/GeometryProcessing/hkGeometryProcessing.cpp).



class hkMemoryAllocator
{
public:
	virtual void* blockAlloc( int numBytes );
	virtual void  blockFree( void* p, int numBytes );
	virtual void* bufAlloc( int numBytes );
	virtual void  bufFree( void* p, int numBytes );
	virtual void* blockRealloc( void* p, int oldNumBytes, int& newNumBytes );
	virtual int   getAllocatedSize( const void* p );
};

// The array utilities work on the raw storage of any hkArray.
struct hkArrayUtil
{
	static hkResult _reserve( hkMemoryAllocator& alloc, void* array, int numElements, int sizeElem );
};

// The allocator the container heap allocator hands out.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& getInstance() { return hkContainerHeapAllocator_s_alloc; }
};

namespace hkGeometryProcessingInternals
{
#pragma pack(push, 4)
	// Sort key of a queued cluster: the sort value and the cluster index.
	struct ClusterQueueNode
	{
		union
		{
			struct Key
			{
				float m_value;      // 0x00
				int   m_index;      // 0x04
			} m_key;
			unsigned long long m_bits;   // the key as one value
		};
	};
#pragma pack(pop)
}

struct hkSortedTreeBase
{
	// Orders two queue nodes: the larger value comes first.
	struct CompareValues
	{
	};
};

template <typename VALUE, typename COMPARE, typename KEY, int N>
struct hkSortedTree
{
	struct Node
	{
		VALUE m_value;         // 0x00
		int   m_children[2];   // 0x08
		int   m_parent;        // 0x10

		Node() : m_value() {}
	};
};


template <typename T, typename ALLOCATOR>
struct hkArray : public hkArrayBase<T>
{
	T* expandBy( int n );
};

typedef hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode,
                     hkSortedTreeBase::CompareValues, int, 16>::Node ClusterQueueTreeNode;

template <typename T, typename ALLOCATOR>
T* hkArray<T, ALLOCATOR>::expandBy( int n )
{
	const int size = this->m_size;
	if ( ( this->m_capacityAndFlags & CAPACITY_MASK ) < size + n )
	{
		// At least double, so that repeated growth stays linear.
		const int newCapacity = ( this->m_capacityAndFlags & CAPACITY_MASK ) * 2;
		const int newSize = size + n < newCapacity ? newCapacity : size + n;
		hkArrayUtil::_reserve( ALLOCATOR::getInstance(), this, newSize, (int)sizeof(T) );
	}

	T* p = &this->m_data[this->m_size];
	for ( long long i = 0; i < n; ++i )
	{
		if ( p )
		{
			p->m_value.m_bits = 0;
		}
		++p;
	}
	this->m_size += n;
	return &this->m_data[size];
}

template struct hkArray<ClusterQueueTreeNode, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_expandBy_hkGeometryProcessingInternals

// @f4 0x14180ebc0  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_expandBy {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
    T* expandBy(int n);
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkGeometry { public: struct Triangle { int m_a, m_b, m_c, m_material; }; };

// src: PC_PDB_2019 0x14180ebc0
template <>
hkGeometry::Triangle* hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::expandBy(int n) {
    int oldsize = this->m_size;
    reserve(oldsize + n);
    this->m_size += n;
    return this->m_data + oldsize;
}
}   // namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_expandBy

// @f4 0x14180ec30  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkGeometryProcessing {
struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* lockBase, QwordArray* array, uint32_t itemSize);

uint64_t* hkArray_expandOne_hkGeometryProcessing(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_hkGeometryProcessing

// @f4 0x14180ec80  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_HashedEdgeValue {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessingInternals
{
    // An edge hash entry; all fields start invalid (-1).
    struct HashedEdgeValue
    {
        HashedEdgeValue() : m_a(-1), m_b(-1), m_value(-1) {}

        int m_a;
        int m_b;
        int m_value;
    };
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14180ec80
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkGeometryProcessingInternals::HashedEdgeValue& hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_expandOne_HashedEdgeValue

// @f4 0x14180ecf0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_ClusterQueueNode {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessingInternals
{
    // A cluster-merge candidate (8 bytes, zeroed on construction).
    struct ClusterQueueNode
    {
        ClusterQueueNode() : m_cost(0), m_index(0) {}

        int m_cost;
        int m_index;
    };
}

struct hkSortedTreeBase
{
    struct CompareValues;
};

template<typename T, typename COMP, typename INDEX, int GROWTH>
struct hkSortedTree
{
    struct Node
    {
        T     m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };
};

typedef hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::Node ClusterTreeNode;
struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14180ecf0
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template ClusterTreeNode& hkArray<ClusterTreeNode, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_expandOne_ClusterQueueNode

// @f4 0x14180ee20  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:46
namespace ns_hkGeometryProcessing_HashTable_find_hkGeometryProcessingInternals {

template <class T, class A>
class hkArray
{
public:
    int indexOf(const T& t) const
    {
        for (int i = 0; i < m_size; ++i)
        {
            if (t == m_data[i])
                return i;
        }
        return -1;
    }

    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessingInternals {
struct HashedEdgeValue
{
    bool operator==(const HashedEdgeValue& o) const { return m_a == o.m_a && m_b == o.m_b; }
    int m_a;
    int m_b;
    int m_c;
};
}

namespace hkGeometryProcessing {
template <class T, class A>
class HashTable
{
public:
    T* find(int hash, const T& value);

    hkArray<hkArray<T, A>, A> m_buckets;
    int m_numItems;
};

// src: PC_PDB_2019 0x14180ee20
template <class T, class A>
T* HashTable<T, A>::find(int hash, const T& value)
{
    hkArray<T, A>& bucket = m_buckets[(unsigned)hash % (unsigned)m_buckets.m_size];
    int index = bucket.indexOf(value);
    if (index == -1)
        return 0;
    return &bucket[index];
}

template class HashTable<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>;
}
}   // namespace ns_hkGeometryProcessing_HashTable_find_hkGeometryProcessingInternals

// @f4 0x14180ef10  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h:263
namespace ns_hkgpAbstractMesh_getEdgeIterator_hkgpIndexedMeshDefinitions {
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h and hkgpAbstractMesh.inl (EdgeIterator, getEdgeIterator), Topology/hkgpTopology.h, IndexedMesh/hkgpIndexedMesh.h (hkgpIndexedMeshDefinitions)

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isNaked() const { return (!link().isValid()); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };

        __forceinline T* getFirst() const { return (m_used); }

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
        static __forceinline bool isOrdered(const VERTEX* a, const VERTEX* b)
        {
            const int c((*a).compare(*b));
            if (c < 0) return (true);
            if (c > 0) return (false);
            return (true);
        }
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    /// Edge iterator
    /// \note Only iterate over master edges
    struct EdgeIterator
    {
    private:
        friend class hkgpAbstractMesh;
        EdgeIterator() {}
        EdgeIterator(Edge first) : m_edge(first) { if (m_edge.isValid() && !m_edge.isMaster()) next(); }
        Edge m_edge;

    private:
        void next();
    };

    EdgeIterator getEdgeIterator() const;

    VertexList m_vertices;
    TriangleList m_triangles;
};

struct hkgpIndexedMeshDefinitions
{
    struct VertexBase
    {
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        __forceinline int compare(const Vertex& other) const { return m_index < other.m_index ? -1 : (m_index > other.m_index ? +1 : 0); }
        hkUlong m_index;
        hkInt32 m_lidx;
        hkInt32 m_numRefs;
    };

    struct BaseTriangle
    {
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkUlong m_index;
        hkInt32 m_set;
        hkInt32 m_material;
        hkInt32 m_flags;
        hkInt32 m_lidx;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle>() {}
        Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle>(t, e) {}
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle>(id) {}
    };
};

typedef hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle> IndexedMeshBase;

template <>
IndexedMeshBase::EdgeIterator IndexedMeshBase::getEdgeIterator() const
{
    return (EdgeIterator(Edge(m_triangles.getFirst(), 0)));
}
}   // namespace ns_hkgpAbstractMesh_getEdgeIterator_hkgpIndexedMeshDefinitions

// @f4 0x14180f7b0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:146
namespace ns_hkGeometryProcessing_HashTable_insert_hkGeometryProcessingInternals {
// src: PC_PDB_2019 0x14180f7b0
// Havok/Common/Internal/GeometryProcessing/hkGeometryProcessing.cpp

class hkMemoryAllocator {};
extern "C" { extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; }

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int size);
};


namespace hkGeometryProcessingInternals {
struct HashedEdgeValue { int m_a; int m_b; int m_c; };
}

namespace hkGeometryProcessing {

template <typename T, typename A>
struct hkArray { void* m_data; int m_size; int m_capacityAndFlags; };

template <typename T, typename A>
class HashTable {
public:
    hkArray<T, A> m_buckets;
    int m_numItems;
    T* insert(T const& value);
};

template <typename T, typename A>
T* HashTable<T, A>::insert(T const& value)
{
    unsigned int hash = ((unsigned int)value.m_b * 0x1b96a1u) ^ ((unsigned int)value.m_a * 0x6753du);
    ++this->m_numItems;
    hash &= 0x7fffffffu;
    int idx = (int)(hash % (unsigned int)this->m_buckets.m_size);
    hkArray<T, A>* bucket = &((hkArray<T, A>*)this->m_buckets.m_data)[idx];

    if (bucket->m_size == (bucket->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, bucket, sizeof(T));

    T* data = (T*)bucket->m_data;
    T* p = &data[bucket->m_size];
    if (p) { p->m_a = -1; p->m_b = -1; p->m_c = -1; }
    T* result = &((T*)bucket->m_data)[bucket->m_size];
    ++bucket->m_size;
    result->m_a = value.m_a;
    result->m_b = value.m_b;
    result->m_c = value.m_c;
    return &((T*)bucket->m_data)[bucket->m_size - 1];
}

template hkGeometryProcessingInternals::HashedEdgeValue*
HashTable<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>::insert(
    hkGeometryProcessingInternals::HashedEdgeValue const&);

}
}   // namespace ns_hkGeometryProcessing_HashTable_insert_hkGeometryProcessingInternals

// @f4 0x14180f880  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:57
namespace ns_hkGeometryProcessing_HashTable_insert_hkGeometryProcessingInternals_HashedEdgeValue_int {
struct QwordArray;

struct HashedEdgeValue {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Bucket {
    HashedEdgeValue* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

struct Map {
    Bucket* buckets;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t count;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, QwordArray*, uint32_t);

HashedEdgeValue* hkGeometryProcessing_HashTable_insert_hkGeometryProcessingInternals(Map* map, uint32_t hash, const HashedEdgeValue* value)
{
    ++map->count;
    uint32_t index = hash % map->bucketCount;
    Bucket* bucket = &map->buckets[(int32_t)index];

    if (bucket->size == (int32_t)(bucket->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, reinterpret_cast<QwordArray*>(bucket), 0xc);

    HashedEdgeValue* slot = &bucket->items[bucket->size];
    if (slot != 0)
    {
        slot->unk00 = 0xffffffff;
        slot->unk04 = 0xffffffff;
        slot->unk08 = 0xffffffff;
    }

    int32_t newIndex = bucket->size;
    HashedEdgeValue* dest = &bucket->items[newIndex];
    bucket->size = newIndex + 1;

    dest->unk00 = value->unk00;
    dest->unk04 = value->unk04;
    dest->unk08 = value->unk08;

    return &bucket->items[bucket->size - 1];
}
}   // namespace ns_hkGeometryProcessing_HashTable_insert_hkGeometryProcessingInternals_HashedEdgeValue_int

// @f4 0x14180f930  Havok/common/base/container/tree/hksortedtree.inl:60
namespace ns_hkSortedTree_insert_hkGeometryProcessingInternals {
namespace hkGeometryProcessingInternals
{
    // Entry of the cluster merging queue: the cluster it stands for and the cost it was queued with.
    struct ClusterQueueNode
    {
        unsigned int m_index;   // +0, the cluster
        int          m_value;   // +4, the sort key
    };
}

template <typename T>
class hkContainerHeapAllocator
{
};


class hkSortedTreeBase
{
public:
    // Pseudo random number source used to pick a replacement leaf.
    struct Prng
    {
        unsigned int m_seed;
        unsigned int m_state;
        unsigned int m_counter;
        unsigned int m_unknown0;
        unsigned int m_unknown1;
    };

    // Three way comparison of two keys: negative, zero or positive.
    struct CompareValues
    {
        static int compare(const int& a, const int& b)
        {
            if (a < b) return -1;
            if (b < a) return 1;
            return 0;
        }
    };
};

// Binary search tree over node indices, stored inside one array of fixed size nodes.
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
class hkSortedTree : public hkSortedTreeBase
{
public:
    struct Node
    {
        VALUE m_value;        // +0
        INDEX m_children[2];  // +8
        INDEX m_parent;       // +16
    };

    hkArray<Node, hkContainerHeapAllocator<Node> > m_nodes;   // +0
    int m_size;                                              // +16
    INDEX m_root;                                            // +20
    INDEX m_free;                                            // +24
    hkSortedTreeBase::Prng m_prng;                            // +28

    int insert(const VALUE& value);
    void preAllocateNodes(int numNodes);
};

// src: PC_PDB_2019 0x14180f930
template <>
int hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>::insert(
    const hkGeometryProcessingInternals::ClusterQueueNode& value)
{
    typedef hkGeometryProcessingInternals::ClusterQueueNode VALUE;
    typedef hkSortedTreeBase::CompareValues COMPARE;
    typedef int INDEX;
    enum { NODE_SIZE = 16 };

    // The free list is a stack of unused node indices, linked through m_parent.
    if (m_free == 0)
    {
        preAllocateNodes(NODE_SIZE);
    }

    // Pop the first free node and give it the new key.
    const INDEX nodeIndex = m_free;
    m_free = m_nodes[m_free].m_parent;
    m_nodes[nodeIndex].m_value = value;

    Node& node = m_nodes[nodeIndex];
    INDEX current = m_root;
    if (current != 0)
    {
        // Walk down from the root to the leaf slot the key belongs in.
        for (;;)
        {
            int compareResult = COMPARE::compare(node.m_value.m_value, m_nodes[current].m_value.m_value);
            INDEX child = (compareResult >= 0);
            Node& currentNode = m_nodes[current];
            INDEX next = currentNode.m_children[child];
            if (next == 0)
            {
                // Empty slot: hang the node there.
                currentNode.m_children[child] = nodeIndex;
                node.m_parent = current;
                break;
            }
            current = next;
        }
    }
    else
    {
        // Empty tree: the node becomes the root.
        m_root = nodeIndex;
        node.m_parent = 0;
    }

    node.m_children[0] = 0;
    node.m_children[1] = 0;
    ++m_size;
    return nodeIndex;
}
}   // namespace ns_hkSortedTree_insert_hkGeometryProcessingInternals

// @f4 0x14180fa20  Havok/common/base/container/tree/hksortedtree.inl:253
namespace ns_hkSortedTree_insertNode_hkGeometryProcessingInternals {
namespace hkGeometryProcessingInternals
{
    // Entry of the cluster merging queue: the cost it was queued with and the cluster it stands for.
    struct ClusterQueueNode
    {
        float m_cost;    // +0
        int   m_index;   // +4, the sort key
    };
}

template <typename T>
class hkContainerHeapAllocator
{
};


class hkSortedTreeBase
{
public:
    // Pseudo random number source used to pick a replacement leaf.
    struct Prng
    {
        unsigned int m_seed;
        unsigned int m_state;
        unsigned int m_counter;
        unsigned int m_unknown0;
        unsigned int m_unknown1;
    };

    // Three way comparison of two keys: negative, zero or positive.
    struct CompareValues
    {
        static int compare(const int& a, const int& b)
        {
            if (a < b) return -1;
            if (b < a) return 1;
            return 0;
        }
    };
};

// Binary search tree over node indices, stored inside one array of fixed size nodes.
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
class hkSortedTree : public hkSortedTreeBase
{
public:
    struct Node
    {
        VALUE m_value;        // +0
        INDEX m_children[2];  // +8
        INDEX m_parent;       // +16
    };

    hkArray<Node, hkContainerHeapAllocator<Node> > m_nodes;   // +0
    int m_size;                                              // +16
    INDEX m_root;                                            // +20
    INDEX m_free;                                            // +24
    hkSortedTreeBase::Prng m_prng;                            // +28

    void insertNode(INDEX nodeIndex);
};

// src: PC_PDB_2019 0x14180fa20
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
void hkSortedTree<VALUE, COMPARE, INDEX, NODE_SIZE>::insertNode(INDEX nodeIndex)
{
    Node& node = m_nodes[nodeIndex];
    INDEX current = m_root;
    // Walk down from the root to the leaf slot the key belongs in.
    while (current != 0)
    {
        int compareResult = COMPARE::compare(node.m_value.m_index, m_nodes[current].m_value.m_index);
        INDEX child = (compareResult >= 0);
        Node& currentNode = m_nodes[current];
        INDEX next = currentNode.m_children[child];
        if (next == 0)
        {
            // Empty slot: hang the node there and give it no children of its own.
            currentNode.m_children[child] = nodeIndex;
            node.m_parent = current;
            node.m_children[0] = 0;
            node.m_children[1] = 0;
            return;
        }
        current = next;
    }

    // Empty tree: the node becomes the root and starts unlinked.
    m_root = nodeIndex;
    Node& root = m_nodes[nodeIndex];
    root.m_parent = 0;
    root.m_children[0] = 0;
    root.m_children[1] = 0;
}

template class hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>;
}   // namespace ns_hkSortedTree_insertNode_hkGeometryProcessingInternals

// @f4 0x14180fac0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:307
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_internalRemove_hkGeometryProcessing {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: rebuilt from the listing and PDB layouts
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUlong;
}
namespace hkcdDynamicTree {
    struct DynamicStoragePtr;
}
namespace hkcdDynamicTree {
    template<> struct CodecRaw<unsigned __int64>
    {
        hkAabb m_aabb;   // 0x0
        unsigned __int64 m_parent;   // 0x20
        unsigned __int64 m_children[2];   // 0x28
    };
}
namespace hkcdDynamicTree {
    struct CodecRawUlong : public hkcdDynamicTree::CodecRaw<unsigned __int64>
    {
    };
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned __int64 m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>
    {
    };
}
namespace hkcdDynamicTree {
    struct DynamicStoragePtr : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong>
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct Tree<hkcdDynamicTree::DynamicStoragePtr> : public hkcdDynamicTree::DynamicStoragePtr
    {
    protected:
        unsigned __int64 internalRemove(unsigned __int64 leafIndex);   // the target
    public:
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned __int64 m_root;   // 0x20
    };
}


namespace hkcdDynamicTree {
typedef Tree<DynamicStoragePtr> PtrTree;
typedef CodecRawUlong Node;

static inline Node* getNode(PtrTree* t, unsigned __int64 i) { return t->m_nodes.begin() + i; }
static inline unsigned __int64 getIndex(PtrTree* t, const Node* n) { return n - t->m_nodes.begin(); }
static inline void releaseNode(PtrTree* t, unsigned __int64 i) {
    *reinterpret_cast<unsigned __int64*>(&t->m_nodes[(int)i]) = t->m_firstFree;
    t->m_firstFree = i;
}
static inline int internalIndex(PtrTree* t, unsigned __int64 parent, unsigned __int64 child) {
    return getNode(t, parent)->m_children[1] == child;
}
static inline void replaceChild(PtrTree* t, unsigned __int64 parent, unsigned __int64 oldChild, unsigned __int64 newChild) {
    getNode(t, parent)->m_children[internalIndex(t, parent, oldChild)] = newChild;
}
static inline hkBool32 updateContain(PtrTree* t, unsigned __int64 index, const hkAabb& aabb) {
    Node* n = getNode(t, index);
    hkAabb u;
    u.m_min = getNode(t, n->m_children[0])->m_aabb.m_min;
    u.m_max = getNode(t, n->m_children[0])->m_aabb.m_max;
    const Node* c1 = getNode(t, n->m_children[1]);
    u.m_min.setMin(u.m_min, c1->m_aabb.m_min);
    u.m_max.setMax(u.m_max, c1->m_aabb.m_max);
    n->m_aabb = u;
    return u.contains(aabb);
}

// src: rebuilt from the listing and PDB layouts (hkcddynamictree.inl internalRemove)
unsigned __int64 Tree<DynamicStoragePtr>::internalRemove(unsigned __int64 leafIndex) {
    PtrTree* t = this;
    hkAabb aabb;
    aabb = getNode(t, leafIndex)->m_aabb;
    Node* leaf = getNode(t, leafIndex);
    if (leafIndex != m_root) {
        Node* parent = getNode(t, leaf->m_parent);
        Node* sibling = getNode(t, parent->m_children[1 - internalIndex(t, leaf->m_parent, leafIndex)]);
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            replaceChild(t, parent->m_parent, leaf->m_parent, getIndex(t, sibling));
            releaseNode(t, leaf->m_parent);
            parent = getNode(t, sibling->m_parent);
            do {
                unsigned __int64 newParent = parent->m_parent;
                unsigned __int64 index = getIndex(t, parent);
                if (updateContain(t, index, aabb))
                    return index;
                parent = newParent ? getNode(t, newParent) : 0;
            } while (parent);
        } else {
            releaseNode(t, m_root);
            m_root = getIndex(t, sibling);
            sibling->m_parent = 0;
        }
    } else {
        m_root = 0;
    }
    return m_root;
}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_internalRemove_hkGeometryProcessing
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14180fc60  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1118
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_internalRemove_hkAabb {
// src: rebuilt from the listing and PDB layouts
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw;
}
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct CodecRawUlong;
}
namespace hkcdDynamicTree {
    struct DynamicStoragePtr;
}
namespace hkcdDynamicTree {
    template<> struct CodecRaw<unsigned __int64>
    {
        hkAabb m_aabb;   // 0x0
        unsigned __int64 m_parent;   // 0x20
        unsigned __int64 m_children[2];   // 0x28
    };
}
namespace hkcdDynamicTree {
    struct CodecRawUlong : public hkcdDynamicTree::CodecRaw<unsigned __int64>
    {
    };
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::CodecRawUlong,hkContainerHeapAllocator> m_nodes;   // 0x0
        unsigned __int64 m_firstFree;   // 0x10
    };
}
namespace hkcdDynamicTree {
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::CodecRawUlong>
    {
    };
}
namespace hkcdDynamicTree {
    struct DynamicStoragePtr : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::CodecRawUlong>
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct Tree<hkcdDynamicTree::DynamicStoragePtr> : public hkcdDynamicTree::DynamicStoragePtr
    {
    protected:
        unsigned __int64 internalRemove(unsigned __int64 leafIndex, hkAabb const & aabb);   // the target
    public:
        unsigned int m_numLeaves;   // 0x18
        unsigned int m_path;   // 0x1c
        unsigned __int64 m_root;   // 0x20
    };
}


namespace hkcdDynamicTree {
typedef Tree<DynamicStoragePtr> PtrTree;
typedef CodecRawUlong Node;

static inline Node* getNode(PtrTree* t, unsigned __int64 i) { return t->m_nodes.begin() + i; }
static inline unsigned __int64 getIndex(PtrTree* t, const Node* n) { return n - t->m_nodes.begin(); }
static inline void releaseNode(PtrTree* t, unsigned __int64 i) {
    *reinterpret_cast<unsigned __int64*>(&t->m_nodes[(int)i]) = t->m_firstFree;
    t->m_firstFree = i;
}
static inline int internalIndex(PtrTree* t, unsigned __int64 parent, unsigned __int64 child) {
    return getNode(t, parent)->m_children[1] == child;
}
static inline void replaceChild(PtrTree* t, unsigned __int64 parent, unsigned __int64 oldChild, unsigned __int64 newChild) {
    getNode(t, parent)->m_children[internalIndex(t, parent, oldChild)] = newChild;
}
static inline hkBool32 updateContain(PtrTree* t, unsigned __int64 index, const hkAabb& aabb) {
    Node* n = getNode(t, index);
    hkAabb u;
    u.m_min = getNode(t, n->m_children[0])->m_aabb.m_min;
    u.m_max = getNode(t, n->m_children[0])->m_aabb.m_max;
    const Node* c1 = getNode(t, n->m_children[1]);
    u.m_min.setMin(u.m_min, c1->m_aabb.m_min);
    u.m_max.setMax(u.m_max, c1->m_aabb.m_max);
    n->m_aabb = u;
    return u.contains(aabb);
}

// src: rebuilt from the listing and PDB layouts (hkcddynamictree.inl internalRemove)
unsigned __int64 Tree<DynamicStoragePtr>::internalRemove(unsigned __int64 leafIndex, const hkAabb& aabb) {
    PtrTree* t = this;
    if (leafIndex != m_root) {
        Node* leaf = getNode(t, leafIndex);
        Node* parent = getNode(t, leaf->m_parent);
        Node* sibling = getNode(t, parent->m_children[1 - internalIndex(t, leaf->m_parent, leafIndex)]);
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            replaceChild(t, parent->m_parent, leaf->m_parent, getIndex(t, sibling));
            releaseNode(t, leaf->m_parent);
            parent = getNode(t, sibling->m_parent);
            do {
                unsigned __int64 newParent = parent->m_parent;
                unsigned __int64 index = getIndex(t, parent);
                if (updateContain(t, index, aabb))
                    return index;
                parent = newParent ? getNode(t, newParent) : 0;
            } while (parent);
        } else {
            releaseNode(t, m_root);
            m_root = getIndex(t, sibling);
            sibling->m_parent = 0;
        }
    } else {
        m_root = 0;
    }
    return m_root;
}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_internalRemove_hkAabb
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14180ff80  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:100
namespace ns_hkgpAbstractMesh_EdgeIterator_next_hkgpIndexedMeshDefinitions {
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h and hkgpAbstractMesh.inl (EdgeIterator, getEdgeIterator), Topology/hkgpTopology.h, IndexedMesh/hkgpIndexedMesh.h (hkgpIndexedMeshDefinitions)

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isNaked() const { return (!link().isValid()); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };

        __forceinline T* getFirst() const { return (m_used); }

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
        static __forceinline bool isOrdered(const VERTEX* a, const VERTEX* b)
        {
            const int c((*a).compare(*b));
            if (c < 0) return (true);
            if (c > 0) return (false);
            return (true);
        }
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    /// Edge iterator
    /// \note Only iterate over master edges
    struct EdgeIterator
    {
    private:
        friend class hkgpAbstractMesh;
        EdgeIterator() {}
        EdgeIterator(Edge first) : m_edge(first) { if (m_edge.isValid() && !m_edge.isMaster()) next(); }
        Edge m_edge;

    private:
        void next();
    };

    __forceinline EdgeIterator getEdgeIterator() const { return (EdgeIterator(EDGE(m_triangles.getFirst(), 0))); }

    VertexList m_vertices;
    TriangleList m_triangles;
};

struct hkgpIndexedMeshDefinitions
{
    struct VertexBase
    {
    };
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        __forceinline int compare(const Vertex& other) const { return m_index < other.m_index ? -1 : (m_index > other.m_index ? +1 : 0); }
        hkUlong m_index;
        hkInt32 m_lidx;
        hkInt32 m_numRefs;
    };

    struct BaseTriangle
    {
    };
    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkUlong m_index;
        hkInt32 m_set;
        hkInt32 m_material;
        hkInt32 m_flags;
        hkInt32 m_lidx;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle>() {}
        Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle>(t, e) {}
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle>(id) {}
    };
};

typedef hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle> IndexedMeshBase;

template <>
void IndexedMeshBase::EdgeIterator::next()
{
    for (; m_edge.isValid();)
    {
        do
        {
            m_edge = m_edge.next();
        } while (m_edge.index() && !m_edge.isMaster());
        if (m_edge.index() == 0 || !m_edge.isMaster())
        {
            m_edge = Edge(m_edge.triangle()->next(), 0);
            if (m_edge.isValid() && m_edge.isMaster()) break;
        }
        else break;
    }
}
}   // namespace ns_hkgpAbstractMesh_EdgeIterator_next_hkgpIndexedMeshDefinitions

// @f4 0x1418100f0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:318
namespace ns_hkGeometryProcessing_Prng_nextBaryCenter3D {
// hkGeometryProcessing::Prng::nextBaryCenter3D(hkVector4f&)
// src: PC_PDB_2019 0x1418100f0 (function name)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (Prng: nextUint32, nextReal, nextBaryCenter3D)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (every line used here reads the same)

struct hkGeometryProcessing
{
    /// KISS Based PRNG (http://www.cs.ucl.ac.uk/staff/d.jones/GoodPracticeRNG.pdf)
    struct Prng
    {
        /// Return the next unsigned int, range: [0,4294967295]
        __forceinline hkUint32 nextUint32()
        {
            m_y ^= (m_y << 5);
            m_y ^= (m_y >> 7);
            m_y ^= (m_y << 22);
            const hkInt32 t = (hkInt32)(m_z + m_w + m_c);
            m_z = m_w;
            m_c = t < 0 ? 1 : 0;
            m_w = (hkUint32)(t & 2147483647);
            m_x += 1411392427;

            return m_x + m_y + m_w;
        }

        /// Return the next hkReal, range: [0,1]
        __forceinline hkReal nextReal()
        {
            return nextUint32() / 4294967296.0f;
        }

        /// Return the next 3d bary-center.
        void nextBaryCenter3D(hkVector4f& bc);

        hkUint32 m_x, m_y, m_z, m_w, m_c;
    };
};

void hkGeometryProcessing::Prng::nextBaryCenter3D(hkVector4f& bc)
{
    const hkSimdReal x = hkSimdReal::fromFloat(nextReal()).sqrt<HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    const hkSimdReal y = hkSimdReal::fromFloat(nextReal());
    bc.set(hkSimdReal::getConstant<HK_QUADREAL_1>() - x, x * (hkSimdReal::getConstant<HK_QUADREAL_1>() - y), x * y, hkSimdReal::getConstant<HK_QUADREAL_0>());
}
}   // namespace ns_hkGeometryProcessing_Prng_nextBaryCenter3D

// @f4 0x141810420  Havok/common/base/container/tree/hksortedtree.inl:40
namespace ns_hkSortedTree_preAllocateNodes_hkGeometryProcessingInternals {
extern "C" {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(void* result, unsigned char* alloc, void** data, int n, int elemSize);
}


#pragma pack(push, 4)
struct Node {
    unsigned __int64 m_value;
    int m_children[2];
    int m_parent;
};
#pragma pack(pop)

struct hkArray {
    Node* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline int getSize() const { return m_size; }

    __forceinline void reserve(int n) {
        int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkResult result;
            hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, (void**)this, newSize, sizeof(Node));
        }
    }

    __forceinline void expandBy(int n) {
        int oldSize = m_size;
        reserve(m_size + n);
        Node* p = m_data + m_size;
        __int64 count64 = n;
        if (n > 0) {
            do {
                if (p)
                    p->m_value = 0;
                ++p;
            } while (--count64 != 0);
        }
        m_size += n;
    }

    __forceinline Node& operator[](int idx) { return m_data[idx]; }
};

struct SortedTree {
    hkArray m_nodes;
    int m_size;
    int m_root;
    int m_free;
};

// src: PC_PDB_2019 0x141810420
void hkSortedTree_preAllocateNodes_hkGeometryProcessingInternals(SortedTree* self, int count) {
    if (count) {
        int first = self->m_nodes.getSize();
        int last = first + count - 1;
        self->m_nodes.expandBy(count);
        for (int i = first; i < last; ++i) {
            self->m_nodes[i].m_parent = i + 1;
            self->m_nodes[i].m_children[0] = i;
        }
        self->m_nodes[last].m_parent = self->m_free;
        self->m_nodes[last].m_children[0] = last;
        self->m_free = first;
    }
}
}   // namespace ns_hkSortedTree_preAllocateNodes_hkGeometryProcessingInternals

// @f4 0x1418105a0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:99
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkGeometryProcessingInternals_TJunctionsQuery_processLeaf {
// src: PC_PDB_2019 0x1418105a0
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}

		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* __restrict nodeA, const CODEC* __restrict nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);

			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);

			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);

			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct Codec32
	{
		typedef hkUint16 Handle;
		static const hkUint16 INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
		__forceinline hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(hkUint16 p) { m_aabb.m_min.setInt24W((int)p); }
		__forceinline hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setChild(int i, hkUint16 c) { reinterpret_cast<hkUint16*>(&m_aabb.m_max)[6 + i] = c; }
		__forceinline hkUint16 getData() const { return getChild(1); }
		__forceinline void setData(hkUint16 d) { setChild(0, 0); setChild(1, d); }
		__forceinline void getAabb(hkAabb& out) const
		{
			out.m_min = m_aabb.m_min;
			out.m_max.setXYZ_0(m_aabb.m_max);
		}
		__forceinline void setAabb(const hkAabb& in)
		{
			m_aabb.m_min.setXYZ(in.m_min);
			m_aabb.m_max.setXYZ(in.m_max);
		}
		__forceinline void include(const hkAabb& aabb)
		{
			hkAabb box;
			box.m_max.setXYZ_0(m_aabb.m_max);
			box.m_min.setMin(aabb.m_min, m_aabb.m_min);
			box.m_max.setMax(aabb.m_max, box.m_max);
			setAabb(box);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkAabb u;
			u.setUnion(a, b);
			setAabb(u);
		}

		hkAabb m_aabb;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;

		__forceinline void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		__forceinline DynamicStorage() { releaseAll(); }
		__forceinline ~DynamicStorage() {}

		hkResult reserveNodes(int numNodes);

		__forceinline void releaseNode(Handle idx)
		{
			*&m_nodes[(int)idx] = m_firstFree;
			m_firstFree = idx;
		}

		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *&m_nodes[(int)node];
		}

		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}
			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	struct DynamicStorage16 : DefaultDynamicStorage<Codec32> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }
		__forceinline Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }

		__forceinline int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}

		__forceinline void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}

		__forceinline hkUlong getRoot() const { return m_root; }

		__forceinline int getLevel(Handle node) const
		{
			int level = 0;
			for (Handle p = getNode(node)->getParent(); p != 0; p = getNode(p)->getParent())
			{
				++level;
			}
			return level;
		}

		__forceinline Handle nextLeftNode(Handle node, Handle root = 0) const
		{
			const Codec* n = getNode(node);
			if (n->isInternal())
			{
				return n->getChild(0);
			}
			else
			{
				Handle p = n->getParent();
				Handle c = node;
				while (p != root && getNode(p)->getChild(1) == c)
				{
					c = p;
					p = getNode(p)->getParent();
				}
				const Handle next = (p != 0) ? getNode(p)->getChild(1) : c;
				return (p == root && next == c) ? 0 : next;
			}
		}

		__forceinline int getHeight(Handle node) const
		{
			int maxHeight = 0;
			if (node != 0)
			{
				const int baseLevel = getLevel(node);
				for (Handle n = node; n != 0; n = nextLeftNode(n, node))
				{
					if (!getNode(n)->isInternal())
					{
						const int h = getLevel(n) - baseLevel;
						if (maxHeight < h)
						{
							maxHeight = h;
						}
					}
				}
			}
			return maxHeight;
		}

		__forceinline int countLeaves(Handle node) const
		{
			int count = 0;
			if (node != 0)
			{
				if (getNode(node)->isInternal())
				{
					for (Handle n = getNode(node)->getChild(0); n != 0; n = nextLeftNode(n, node))
					{
						count += !getNode(n)->isInternal();
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		__forceinline hkSimdFloat32 surfaceArea(Handle node) const
		{
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			hkVector4f extents;
			aabb.getExtents(extents);
			hkVector4f yzx;
			yzx.setPermutation<hkVectorPermutation::YZXW>(extents);
			return extents.dot<3>(yzx);
		}

		__forceinline void updateAabbFromChildren(Handle node)
		{
			Codec* n = getNode(node);
			hkAabb a, b;
			getNode(n->getChild(0))->getAabb(a);
			getNode(n->getChild(1))->getAabb(b);
			n->merge(a, b);
		}

		__forceinline hkBool32 updateAabbFromChildrenAndCheckContainement(Handle node, const hkAabb& childAabb)
		{
			updateAabbFromChildren(node);
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			return aabb.contains(childAabb);
		}

		__forceinline Handle internalRemove(Handle leaf, const hkAabb& leafAabb)
		{
			if (leaf == m_root)
			{
				m_root = 0;
				return 0;
			}
			const Handle parentIdx = getNode(leaf)->getParent();
			Codec* parent = getNode(parentIdx);
			const Handle siblingIdx = parent->getChild(1 - internalIndex(parentIdx, leaf));
			Codec* sibling = getNode(siblingIdx);
			if (parent->getParent() != 0)
			{
				const Handle grandParent = parent->getParent();
				sibling->setParent(grandParent);
				replaceChild(grandParent, parentIdx, siblingIdx);
				this->releaseNode(parentIdx);
				for (Handle p = grandParent; p != 0; p = getNode(p)->getParent())
				{
					if (updateAabbFromChildrenAndCheckContainement(p, leafAabb))
					{
						break;
					}
				}
				return grandParent;
			}
			else
			{
				this->releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling->setParent(0);
				return 0;
			}
		}

		hkUlong rotateLeft(hkUlong node);
		hkUlong rotateRight(hkUlong node);

	protected:
		void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb);
		void internalInsert(Handle leafIndex, Handle insertionPoint);

	public:
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		void update(Handle leaf, const hkAabb& aabb);
		void balance(int maxDelta, Handle node);
		hkSimdFloat32 computeCost() const;
		void attachBranch(const Tree<STORAGE>& branch, Handle leaf);

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

class hkcdAabbTreeQueries
{
public:
	class AabbCollector
	{
	public:
		virtual ~AabbCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedAabbHitsQuery
{
	hkArray<hkUint32, hkContainerTempAllocator>& m_hits;
	hkResult& m_resultOut;
	__forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& resultOut) : m_hits(hits), m_resultOut(resultOut) {}
	__forceinline void processLeaf(const typename TREE::NodeContext& context)
	{
		if (m_resultOut == HK_SUCCESS)
		{
			if (m_hits.reserve(m_hits.getSize() + 1) != HK_SUCCESS)
			{
				m_resultOut = HK_FAILURE;
			}
			else
			{
				m_hits.pushBackUnchecked(context.m_node->getData());
			}
		}
	}
};

template <typename TREE>
struct WrappedAabbQuery
{
	hkcdAabbTreeQueries::AabbCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context)
	{
		return m_collector->processLeaf(context.m_node->getData(), context.m_aabb);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& c0, const Codec3Axis& c1, hkAabb& aabb0, hkAabb& aabb1)
		{
			static __declspec(align(16)) const hkFloat32 s_inv226[4] = { 1.0f / 226.0f, 1.0f / 226.0f, 1.0f / 226.0f, 1.0f / 226.0f };
			static __declspec(align(16)) const hkUint32 s_mask[4] = { 15, 15, 15, 0 };

			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(*reinterpret_cast<const hkVector4f*>(s_inv226));

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(s_mask);

			hkIntVector raw0; raw0.load<1>((const hkUint32*)c0.m_xyz);
			hkIntVector unpacked0; unpacked0.setSplit8To32(raw0);
			hkIntVector raw1; raw1.load<1>((const hkUint32*)c1.m_xyz);
			hkIntVector unpacked1; unpacked1.setSplit8To32(raw1);

			hkIntVector hi0; hi0.setShiftRight32(unpacked0, 4);
			hkIntVector lo0; lo0.setAnd(unpacked0, mask);
			hkIntVector hi1; hi1.setShiftRight32(unpacked1, 4);
			hkIntVector lo1; lo1.setAnd(unpacked1, mask);

			hkVector4f fMin0, fMax0, fMin1, fMax1;
			hi0.convertS32ToF32(fMin0);
			lo0.convertS32ToF32(fMax0);
			hi1.convertS32ToF32(fMin1);
			lo1.convertS32ToF32(fMax1);

			fMin0.mul(fMin0); fMin0.mul(scale); fMin0.add(parent.m_min); aabb0.m_min = fMin0;
			fMax0.mul(fMax0); fMax0.mul(scale); aabb0.m_max.setSub(parent.m_max, fMax0);
			fMin1.mul(fMin1); fMin1.mul(scale); fMin1.add(parent.m_min); aabb1.m_min = fMin1;
			fMax1.mul(fMax1); fMax1.mul(scale); aabb1.m_max.setSub(parent.m_max, fMax1);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		hkUint8 m_pad[0xa0];
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquaredInOut);
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	static __forceinline hkUint32 zeroOrOne(hkUint32 x) { return x ? 1 : 0; }

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			const hkVector4fComparison b = context.m_aabb.m_max.greaterEqual(m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			const hkVector4fComparison a = x.m_max.greaterEqual(y.m_min);
			const hkVector4fComparison b = y.m_max.greaterEqual(x.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && aabbOverlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				m_selectResult = (d1 < d0);
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct ClosestFromAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkVector4f m_center;
		hkVector4f m_extents;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		__forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(aabb.m_min, m_extents);
			enlarged.m_max.setAdd(aabb.m_max, m_extents);
			hkVector4f cp;
			cp.setMax(enlarged.m_min, m_center);
			cp.setMin(enlarged.m_max, cp);
			return m_center.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return AabbAabbDistanceSquared(context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
			const hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				m_selectResult = (d1 < d0);
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context.m_node->getData(), m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBottom = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					const hkUint32 mask = query.processChildren(children);
					if (mask)
					{
						switch (mask)
						{
						case 1:
							context = children[0];
							continue;
						case 2:
							context = children[1];
							continue;
						case 3:
							{
								const int first = query.select();
								tree.setSlotFromContext(children[1 - first], stackInstance.push());
								context = children[first];
								continue;
							}
						default:
							break;
						}
					}
				}
				else
				{
					tree.processLeaf(context, query);
				}
				if (stackInstance.m_stack.getSize() <= stackBottom)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

struct hkGeometry : hkReferencedObject
{
	struct Triangle
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};
	hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
	hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

namespace hkgpIndexedMeshDefinitions
{
	struct Triangle
	{
		hkUint8 m_pad0[0x40];
		hkUlong m_index;
		int m_set;
		int m_material;
		int m_flags;
		int m_lidx;
	};
	struct Edge
	{
		Triangle* m_triangle;
		hkUint32 m_index;
	};
}

namespace hkgpMeshBase
{
	struct Vertex
	{
		hkUint8 m_pad0[0x10];
		hkVector4f m_source;
		hkVector4f m_position;
		hkVector4f m_normal;
		hkVector4f m_data;
		int m_refs;
		int m_tag;
	};
	struct Triangle
	{
		hkUint8 m_pad0[0x10];
		Vertex* m_vertices[3];
		hkUlong m_links[3];
		hkVector4f m_plane;
		int m_partId;
		int m_planeId;
		int m_material;
		hkUlong m_tag;
		hkUlong m_leafIdx;
	};
}


namespace hkGeometryProcessingInternals
{
	struct TJunctionsQuery
	{
		bool m_found;
		hkSimdFloat32 m_distanceSq;
		hkGeometry& m_geometry;
		hkgpIndexedMeshDefinitions::Edge m_edge;
		int m_verticesIndex[3];
		hkVector4f m_verticesPosition[3];

		bool processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& context);
	};

	struct NearestFeaturePolicy
	{
		const hkcdDynamicTree::CodecRawUlong* m_leaf;
		__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
		{
			hkVector4f center;
			context.m_aabb.getCenter(center);
			const hkSimdFloat32 dSq = point.distanceToSquared3(center);
			if (dSq < maxDistanceSquaredInOut)
			{
				maxDistanceSquaredInOut = dSq;
				m_leaf = context.m_node;
			}
			return 1;
		}
	};
}

struct NearestFeaturePolicy
{
	hkVector4f m_normal;
	hkVector4f m_coordinates;
	hkgpMeshBase::Triangle* m_nearestTriangle;

	__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkgpMeshBase::Triangle* tri = reinterpret_cast<hkgpMeshBase::Triangle*>(context.m_node->getData());
		hkVector4f v0 = tri->m_vertices[0]->m_position;
		hkVector4f v1 = tri->m_vertices[1]->m_position;
		hkVector4f v2 = tri->m_vertices[2]->m_position;
		hkVector4f normal;
		hkVector4f coords;
		const hkSimdFloat32 distSq = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v0, v1, v2, normal, &coords);
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_normal = normal;
			m_coordinates = coords;
			m_nearestTriangle = tri;
		}
		return 1;
	}
};

namespace hkgpMesh
{
	class IConvexOverlap
	{
	public:
		class IConvexShape
		{
		public:
			virtual ~IConvexShape() {}
			virtual int getMaxIndex() const { return 0; }
			virtual void getSupportingVertex(const hkVector4f& dir, hkVector4f& vertexOut) const = 0;
			virtual hkAabb getBoundingBox() const = 0;
		};
		virtual ~IConvexOverlap() {}
		virtual hkFloat32 distance(const IConvexShape* a, const IConvexShape* b, bool allowPenetration) const = 0;
		virtual bool checkOverlap(const IConvexShape* a, const IConvexShape* b, hkFloat32 minDist) const = 0;
	};

	struct TriangleShape : IConvexOverlap::IConvexShape
	{
		__forceinline TriangleShape(hkgpMeshBase::Triangle* tri) : m_triangle(tri) {}
		virtual ~TriangleShape() {}
		virtual void getSupportingVertex(const hkVector4f& dir, hkVector4f& vertexOut) const { (void)dir; (void)vertexOut; }
		virtual hkAabb getBoundingBox() const { hkAabb a; return a; }
		hkgpMeshBase::Triangle* m_triangle;
	};
}

struct CollideShapeTriangle
{
	hkSimdFloat32 m_minDist;
	const hkgpMesh::IConvexOverlap* m_ioverlap;
	hkgpMesh::IConvexOverlap::IConvexShape* m_shape;
	hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator>* m_triangles;
	bool m_overlapping;
	bool m_allowPenetration;

	__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context)
	{
		hkgpMeshBase::Triangle* tri = reinterpret_cast<hkgpMeshBase::Triangle*>(context.m_node->getData());
		const hkVector4f& plane = tri->m_plane;
		hkVector4f negPlane; negPlane.setNeg<4>(plane);
		const hkFloat32 thresh = hkMath::max2(1e-5f, 0.0f - m_minDist.getReal());
		hkVector4f sup;
		m_shape->getSupportingVertex(plane, sup);
		if (plane.dot4xyz1(sup).getReal() < thresh)
		{
			return 1;
		}
		m_shape->getSupportingVertex(negPlane, sup);
		if (plane.dot4xyz1(sup).getReal() > (0.0f - thresh))
		{
			return 1;
		}
		hkgpMesh::TriangleShape triShape(tri);
		const hkFloat32 dist = m_ioverlap->distance(m_shape, &triShape, m_allowPenetration);
		if (hkSimdFloat32::fromFloat(dist) > m_minDist)
		{
			return 1;
		}
		m_overlapping = true;
		if (m_triangles != 0)
		{
			m_triangles->pushBack(tri);
			return 1;
		}
		return 0;
	}
};


struct ProjRes
{
	hkVector4f proj;
	hkSimdFloat32 d2;
};

static __forceinline ProjRes projectPointOnEdge(const hkVector4f& p, const hkVector4f& a, const hkVector4f& b)
{
	ProjRes r;
	hkVector4f ab; ab.setSub(a, b);
	r.proj.setSub(a, p);
	hkSimdFloat32 t; t.setClampedZeroOne(ab.dot<3>(r.proj) / ab.lengthSquared<3>());
	r.proj.subMul(ab, t);
	r.d2 = r.proj.lengthSquared<3>();
	r.proj.add(p);
	r.proj.setW(t);
	return r;
}

bool hkGeometryProcessingInternals::TJunctionsQuery::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& context)
{
	if (!m_found)
	{
		const int vIdx = (int)context.m_node->getData();
		if (vIdx != m_verticesIndex[0] && vIdx != m_verticesIndex[1] && vIdx != m_verticesIndex[2])
		{
			const hkVector4f p = m_geometry.m_vertices[vIdx];
			const ProjRes r = projectPointOnEdge(p, m_verticesPosition[0], m_verticesPosition[1]);
			if (r.d2 <= m_distanceSq
				&& r.proj.distanceToSquared3(m_verticesPosition[0]) > m_distanceSq
				&& r.proj.distanceToSquared3(m_verticesPosition[1]) > m_distanceSq)
			{
				hkGeometry::Triangle& newTri = m_geometry.m_triangles.expandOne();
				hkGeometry::Triangle& oldTri = m_geometry.m_triangles[(int)m_edge.m_triangle->m_index];
				newTri = oldTri;
				newTri.m_a = m_verticesIndex[1];
				newTri.m_b = m_verticesIndex[2];
				newTri.m_c = vIdx;
				oldTri.m_a = m_verticesIndex[2];
				oldTri.m_b = m_verticesIndex[0];
				oldTri.m_c = vIdx;
				m_found = true;
			}
		}
	}
	return !m_found;
}
}   // namespace ns_hkGeometryProcessingInternals_TJunctionsQuery_processLeaf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418107c0  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:64
namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int_push {
struct IntArray
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray* array, uint32_t allocatorTag);

int32_t* hkcdTreeQueriesStacks_Dynamic_64_unsigned_int_push(IntArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int_push

// @f4 0x141810810  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:64
namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int64_push {
struct IntArray;

struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,IntArray*,uint32_t);

uint64_t* hkcdTreeQueriesStacks_Dynamic_64_unsigned_int64_push(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (IntArray*)array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_int64_push

// @f4 0x141810b00  Havok/common/base/container/tree/hksortedtree.inl:98
namespace ns_hkSortedTree_remove_hkGeometryProcessingInternals {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
    int m18; // +0x18
    void hkSortedTree_remove_hkGeometryProcessingInternals(int32_t apArg2);
};

void hkSortedTree_removeNode_hkGeometryProcessingInternals(void*, int);

void Object::hkSortedTree_remove_hkGeometryProcessingInternals(int nodeIndex)
{
    hkSortedTree_removeNode_hkGeometryProcessingInternals(this, nodeIndex);
    int value2;
    (((int*)this->m0))[(__int64)nodeIndex * 5 + 4] = this->m18;
    value2 = this->m18;
    this->m18 = nodeIndex;
    --this->m10;
}
}   // namespace ns_hkSortedTree_remove_hkGeometryProcessingInternals

// @f4 0x141810b40  Havok/common/base/container/tree/hksortedtree.inl:287
namespace ns_hkSortedTree_removeNode_hkGeometryProcessingInternals {
typedef unsigned int hkUint32;
typedef int          hkInt32;

namespace hkGeometryProcessingInternals
{
    // Entry of the cluster merging queue: the cost it was queued with and the cluster it stands for.
    struct ClusterQueueNode
    {
        float m_cost;    // +0
        int   m_index;   // +4, the sort key
    };
}

template <typename T>
class hkContainerHeapAllocator
{
};


class hkSortedTreeBase
{
public:
    // Three way comparison of two keys: negative, zero or positive.
    struct CompareValues
    {
        static int compare(const int& a, const int& b) { return a < b ? -1 : (b < a ? 1 : 0); }
    };

    // Keep it simple random number source: the bit it hands out picks a side of the tree.
    struct Prng
    {
        Prng() { reset(); }
        void reset() { m_x = 123456789; m_y = 234567891; m_z = 345678912; m_w = 456789123; m_c = 0; }

        hkUint32 nextUint32()
        {
            m_y ^= (m_y<<5);
            m_y ^= (m_y>>7);
            m_y ^= (m_y<<22);
            const hkInt32 t = (hkInt32) (m_z + m_w + m_c);
            m_z = m_w;
            m_c = t < 0 ? 1 : 0;
            m_w = (hkUint32) (t & 2147483647);
            m_x += 1411392427;

            return m_x + m_y + m_w;
        }

        hkInt32 nextInt32() { return hkInt32(nextUint32() >> 1); }

        hkUint32 m_x, m_y, m_z, m_w, m_c;
    };
};

// Binary search tree over node indices, stored inside one array of fixed size nodes.
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
class hkSortedTree : public hkSortedTreeBase
{
public:
    struct Node
    {
        VALUE m_value;        // +0
        INDEX m_children[2];  // +8
        INDEX m_parent;       // +16
    };

    hkArray<Node, hkContainerHeapAllocator<Node> > m_nodes;   // +0
    int m_size;                                              // +16
    INDEX m_root;                                            // +20
    INDEX m_free;                                            // +24
    hkSortedTreeBase::Prng m_prng;                            // +28

    void removeNode(INDEX nodeIndex);
};

// src: PC_PDB_2019 0x141810b40
template <typename VALUE, typename COMPARE, typename INDEX, int NODE_SIZE>
void hkSortedTree<VALUE, COMPARE, INDEX, NODE_SIZE>::removeNode(INDEX nodeIndex)
{
    Node& node = m_nodes[nodeIndex];
    INDEX parentIndex = node.m_parent;
    // Slot that holds this node: one of its parent's children, or the root when it has no parent.
    INDEX& parentRef = parentIndex ? (m_nodes[parentIndex].m_children[0] == nodeIndex ? m_nodes[parentIndex].m_children[0] : m_nodes[parentIndex].m_children[1]) : m_root;

    if (node.m_children[0])
    {
        if (node.m_children[1])
        {
            // Two children: promote the subtree on a random side and hang the other one on its
            // deepest slot, so that repeated removals stay balanced.
            const int side = m_prng.nextInt32() & 1;
            const int opp = 1 - side;

            INDEX sideIndex = node.m_children[side];
            while (m_nodes[sideIndex].m_children[opp]) sideIndex = m_nodes[sideIndex].m_children[opp];

            m_nodes[sideIndex].m_children[opp]      =   node.m_children[opp];
            m_nodes[node.m_children[opp]].m_parent  =   sideIndex;

            parentRef                   =   node.m_children[side];
            m_nodes[parentRef].m_parent =   parentIndex;
        }
        else
        {
            parentRef                   =   node.m_children[0];
            m_nodes[parentRef].m_parent =   parentIndex;
        }
    }
    else
    {
        if (node.m_children[1])
        {
            parentRef                   =   node.m_children[1];
            m_nodes[parentRef].m_parent =   parentIndex;
        }
        else
        {
            parentRef   =   0;
        }
    }

    node.m_parent       =   0;
    node.m_children[0]  =   nodeIndex;
}

template class hkSortedTree<hkGeometryProcessingInternals::ClusterQueueNode, hkSortedTreeBase::CompareValues, int, 16>;
}   // namespace ns_hkSortedTree_removeNode_hkGeometryProcessingInternals

// @f4 0x141810cf0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_hkGeometryProcessing {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArray_reserve_hkGeometryProcessing(HashTable* table, HashSlot* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve(slot, &hkContainerHeapAllocator_s_alloc, table, size, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_hkGeometryProcessing

// @f4 0x141810d50  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_reserveExactly {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkContainerHeapAllocator {};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkVector4f { public: __m128 m_quad; };
// src: PC_PDB_2019 0x141810d50
template <>
hkResult hkArray<hkVector4f, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if ((m_capacityAndFlags & 0x3fffffff) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, sizeof(hkVector4f));
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_reserveExactly

// @f4 0x141810da0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:18
namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_Triangle {
class hkMemoryAllocator
{
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void Free(void* block, int numBytes) throw();   // 0x10
};

class hkMemoryAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual void Slot0();
};

extern hkMemoryAllocatorImpl hkContainerHeapAllocator_s_alloc;


namespace hkGeometryProcessing {

template <typename T, int N, typename Allocator>
struct PoolAllocator
{
    struct Pool
    {
        char data[0xe08];
        Pool* m_prev;       // 0xe08
        Pool* m_next;       // 0xe10
        char pad[8];
    };

    Pool* m_firstPool;
};

}

namespace hkgpIndexedMeshDefinitions {
struct Triangle { char data[0x10]; };
struct Vertex { char data[0x10]; };
struct VertexBase { char data[0x10]; };
}

namespace hkgpAbstractMeshDefinitions {

template <typename T, typename Base, typename Allocator>
struct List
{
    struct Item : Base { };

    void reset();

    Allocator m_allocator;      // 0x00
    T* m_used;                  // 0x08
    int m_numUsed;              // 0x10
    unsigned int m_uid;         // 0x14
};

}

using namespace hkGeometryProcessing;
using namespace hkgpIndexedMeshDefinitions;
using namespace hkgpAbstractMeshDefinitions;

typedef PoolAllocator<Vertex, 32, hkContainerHeapAllocator> VertexPool;
typedef PoolAllocator<Triangle, 32, hkContainerHeapAllocator> TrianglePool;

// src: PC_PDB_2019 0x141810da0
template <>
void List<Triangle, List<Vertex, VertexBase, VertexPool>::Item, TrianglePool>::reset()
{
    while (m_allocator.m_firstPool)
    {
        TrianglePool::Pool* pool = m_allocator.m_firstPool;
        if (pool->m_prev)
            pool->m_prev->m_next = pool->m_next;
        else
            m_allocator.m_firstPool = pool->m_next;
        if (pool->m_next)
            pool->m_next->m_prev = pool->m_prev;
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(pool, sizeof(TrianglePool::Pool));
    }
    m_used = 0;
    m_numUsed = 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_Triangle

// @f4 0x141810e30  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:18
namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_VertexBase {
// Clears a doubly linked list of pool-allocated items and resets its counters.
// src: PC_PDB_2019 0x141810e30

struct hkgpVertexItem {
    char vertex[0x608];
    hkgpVertexItem* pPrev;   // +0x608
    hkgpVertexItem* pNext;   // +0x610
};

struct hkPoolAllocatorVtbl {
    void (*slot0)();
    void (*slot1)();
    void (*deallocate)(void* self, void* p, unsigned int size);
};

struct hkPoolAllocator {
    hkPoolAllocatorVtbl* vtbl;
};

struct hkgpVertexList {
    hkgpVertexItem* pHead;   // +0x00
    uint64_t count;          // +0x08
    uint32_t extra;          // +0x10
};

extern "C" hkPoolAllocator hkContainerHeapAllocator_s_alloc;

void hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_VertexBase(hkgpVertexList* list)
{
    while (list->pHead != 0)
    {
        hkgpVertexItem* p = list->pHead;
        if (p->pPrev != 0)
            p->pPrev->pNext = p->pNext;
        else
            list->pHead = p->pNext;
        if (p->pNext != 0)
            p->pNext->pPrev = p->pPrev;
        hkContainerHeapAllocator_s_alloc.vtbl->deallocate(&hkContainerHeapAllocator_s_alloc, p, 0x620);
    }
    list->count = 0;
    list->extra = 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_VertexBase

// @f4 0x141810ec0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:127
namespace ns_hkgpAbstractMesh_reset_hkgpIndexedMeshDefinitions {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

void hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_Triangle(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_VertexBase(void*);

void hkgpAbstractMesh_reset_hkgpIndexedMeshDefinitions(Object* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_VertexBase(&apArg1->m10);
    hkgpAbstractMeshDefinitions_List_reset_hkgpIndexedMeshDefinitions_Triangle(&apArg1->m28);
}
}   // namespace ns_hkgpAbstractMesh_reset_hkgpIndexedMeshDefinitions

// @f4 0x141810f10  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:24
struct Elem12 {
    char pad[12];
};

struct BucketTable {
    hkArray<hkArray<Elem12>> m_buckets;
    int m_count;

    void hkGeometryProcessing_HashTable_setBucketsCount_hkGeometryProcessingInternals(int numBuckets);
};

void BucketTable::hkGeometryProcessing_HashTable_setBucketsCount_hkGeometryProcessingInternals(int numBuckets) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}

// @f4 0x1418110d0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hkGeometryProcessingInternals {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1418110d0
    void setSize(int size)
    {
        this->_setSize(Allocator::get(this), size);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

namespace hkGeometryProcessingInternals
{
    struct HashedEdgeValue
    {
        int m_a;
        int m_b;
        int m_value;
    };
}

template void hkArray<hkArray<hkGeometryProcessingInternals::HashedEdgeValue, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int n);
}   // namespace ns_hkArray_setSize_hkGeometryProcessingInternals

// @f4 0x1418111d0  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_setSize_hkGeometryProcessing {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};



template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size, const Element& fill);
};

// src: PC_PDB_2019 0x1418111d0
template <>
void hkArray<hkVector4f, hkContainerHeapAllocator>::setSize(int size, const hkVector4f& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkVector4f));
    }
    int count = size - m_size;
    hkVector4f* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        dest[i].m_quad = fill.m_quad;
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_setSize_hkGeometryProcessing

// @f4 0x142bfcac0
namespace ns_atexit_hkGeometryProcessing_generateUniformDistribution_unityFunction {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkGeometryProcessing_IFunction_hkVector4f_float_vftable;
extern void* unityFunction;

void atexit_hkGeometryProcessing_generateUniformDistribution_unityFunction()
{
    unityFunction = &hkGeometryProcessing_IFunction_hkVector4f_float_vftable;
}
}   // namespace ns_atexit_hkGeometryProcessing_generateUniformDistribution_unityFunction
