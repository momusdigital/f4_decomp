// Functions of Havok/physics/physics/collide/shape/convex/hknpConvexShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpShapeKeyPath.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "types/hknpCollisionQuery.h"
#include "types/hknpShapeKeyMask.h"

// @f4 0x14164caf0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1199
namespace ns_hkMath_quadSin_hknpConvexShape {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128i hkMath_hkSse_intOne;
extern __m128 hkMath_hkSse_cosCoeff0;
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __m128 hkMath_hkSse_floatHalf;
extern __m128 hkMath_hkSse_floatOne;
extern __m128 hkMath_hkSse_sinCoeff0;
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;

// src: Havok 2014.1.0 SDK (hkSseMathFuncs.inl, quadSin)
__m128 hkMath_quadSin_hknpConvexShape(const __m128* inX)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, *inX);
    __m128 signBit = _mm_and_ps(hkMath_hkSse_signMask, *inX);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i quadrant = _mm_cvttps_epi32(y);
    quadrant = _mm_add_epi32(quadrant, one);
    quadrant = _mm_andnot_si128(one, quadrant);
    y = _mm_cvtepi32_ps(quadrant);
    __m128i swap = _mm_and_si128(quadrant, four);
    swap = _mm_slli_epi32(swap, 29);
    signBit = _mm_xor_ps(signBit, _mm_castsi128_ps(swap));

    __m128 reduce1 = hkMath_hkSse_DP1;
    __m128 reduce2 = hkMath_hkSse_DP2;
    __m128 reduce3 = hkMath_hkSse_DP3;
    reduce1 = _mm_mul_ps(y, reduce1);
    reduce2 = _mm_mul_ps(y, reduce2);
    reduce3 = _mm_mul_ps(y, reduce3);
    x = _mm_add_ps(x, reduce1);
    x = _mm_add_ps(x, reduce2);
    x = _mm_add_ps(x, reduce3);

    y = hkMath_hkSse_cosCoeff0;
    __m128 z = _mm_mul_ps(x, x);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff1);
    y = _mm_mul_ps(y, z);
    y = _mm_add_ps(y, hkMath_hkSse_cosCoeff2);
    y = _mm_mul_ps(y, z);
    y = _mm_mul_ps(y, z);
    __m128 half = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y = _mm_sub_ps(y, half);
    y = _mm_add_ps(y, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    quadrant = _mm_and_si128(quadrant, two);
    quadrant = _mm_cmpeq_epi32(quadrant, _mm_setzero_si128());
    __m128 polyMask = _mm_castsi128_ps(quadrant);
    y2 = _mm_and_ps(polyMask, y2);
    y = _mm_andnot_ps(polyMask, y);
    y = _mm_or_ps(y, y2);

    y = _mm_min_ps(y, hkMath_hkSse_floatOne);
    y = _mm_xor_ps(y, signBit);
    return y;
}
}   // namespace ns_hkMath_quadSin_hknpConvexShape

// @f4 0x14164cc40  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1415
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128i hkMath_hkSse_intOne;
extern __declspec(align(16)) float hkMath_hkSse_cosCoeff0[4];
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __declspec(align(16)) float hkMath_hkSse_floatHalf[4];
extern __m128 hkMath_hkSse_floatOne;
extern __declspec(align(16)) float hkMath_hkSse_sinCoeff0[4];
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;

// Four-lane polynomial approximation with range reduction and quadrant select.
__m128 hkMath_quadCos_hknpConvexShape(__m128 value)
{
    __m128 magnitude = _mm_andnot_ps(hkMath_hkSse_signMask, value);
    __m128i two = _mm_add_epi32(hkMath_hkSse_intOne, hkMath_hkSse_intOne);
    __m128i count = _mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, magnitude));
    count = _mm_add_epi32(count, hkMath_hkSse_intOne);
    count = _mm_andnot_si128(hkMath_hkSse_intOne, count);
    __m128 countF = _mm_cvtepi32_ps(count);
    __m128i shifted = _mm_sub_epi32(count, two);
    __m128i quadrant = _mm_and_si128(shifted, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(shifted, four), 29);
    __m128 stepB = _mm_mul_ps(hkMath_hkSse_DP2, countF);
    __m128 stepC = _mm_mul_ps(hkMath_hkSse_DP3, countF);
    __m128 stepA = _mm_mul_ps(hkMath_hkSse_DP1, countF);
    __m128 reduced = _mm_add_ps(stepA, magnitude);
    reduced = _mm_add_ps(reduced, stepB);
    reduced = _mm_add_ps(reduced, stepC);
    __m128 select = _mm_castsi128_ps(_mm_cmpeq_epi32(quadrant, _mm_setzero_si128()));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 damping = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), square);
    __m128 evenPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_cosCoeff0), square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff1);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_cosCoeff2);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_mul_ps(evenPart, square);
    evenPart = _mm_sub_ps(evenPart, damping);
    evenPart = _mm_add_ps(evenPart, hkMath_hkSse_floatOne);
    __m128 oddPart = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_sinCoeff0), square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff1);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_add_ps(oddPart, hkMath_hkSse_sinCoeff2);
    oddPart = _mm_mul_ps(oddPart, square);
    oddPart = _mm_mul_ps(oddPart, reduced);
    oddPart = _mm_add_ps(oddPart, reduced);
    __m128 result = _mm_or_ps(_mm_and_ps(oddPart, select), _mm_andnot_ps(select, evenPart));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}

// @f4 0x14164cd70  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2110
namespace ns_hkMath_sin_hknpConvexShape {
extern __m128 hkMath_hkSse_signMask;
extern __m128 hkMath_hkSse_fourOverPi;
extern __m128 hkMath_hkSse_DP1;
extern __m128 hkMath_hkSse_DP2;
extern __m128 hkMath_hkSse_DP3;
extern __m128 hkMath_hkSse_floatOne;
extern __m128i hkMath_hkSse_intOne;
extern __m128 hkMath_hkSse_sinCoeff0;
extern __m128 hkMath_hkSse_sinCoeff1;
extern __m128 hkMath_hkSse_sinCoeff2;
extern __m128 hkMath_hkSse_cosCoeff0;
extern __m128 hkMath_hkSse_cosCoeff1;
extern __m128 hkMath_hkSse_cosCoeff2;
extern __m128 hkMath_hkSse_floatHalf;

// Four-lane polynomial approximation of a periodic function of a scalar input.
__m128 hkMath_sin_hknpConvexShape(float r)
{
    __m128 value = _mm_load_ss(&r);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, value);
    __m128 magnitude = _mm_andnot_ps(hkMath_hkSse_signMask, value);
    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);
    __m128i quadrant = _mm_cvttps_epi32(_mm_mul_ps(hkMath_hkSse_fourOverPi, magnitude));
    quadrant = _mm_andnot_si128(one, _mm_add_epi32(quadrant, one));
    __m128 steps = _mm_cvtepi32_ps(quadrant);
    __m128i flip = _mm_slli_epi32(_mm_and_si128(quadrant, four), 29);
    __m128i useSine = _mm_cmpeq_epi32(_mm_and_si128(quadrant, two), _mm_setzero_si128());
    __m128 reduced = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(hkMath_hkSse_DP1, steps), magnitude),
        _mm_mul_ps(hkMath_hkSse_DP2, steps)), _mm_mul_ps(hkMath_hkSse_DP3, steps));
    __m128 square = _mm_mul_ps(reduced, reduced);
    __m128 cosPoly = _mm_add_ps(_mm_mul_ps(square, hkMath_hkSse_cosCoeff0), hkMath_hkSse_cosCoeff1);
    cosPoly = _mm_add_ps(_mm_mul_ps(cosPoly, square), hkMath_hkSse_cosCoeff2);
    cosPoly = _mm_mul_ps(_mm_mul_ps(cosPoly, square), square);
    cosPoly = _mm_add_ps(_mm_sub_ps(cosPoly, _mm_mul_ps(square, hkMath_hkSse_floatHalf)), hkMath_hkSse_floatOne);
    __m128 sinPoly = _mm_add_ps(_mm_mul_ps(square, hkMath_hkSse_sinCoeff0), hkMath_hkSse_sinCoeff1);
    sinPoly = _mm_add_ps(_mm_mul_ps(sinPoly, square), hkMath_hkSse_sinCoeff2);
    sinPoly = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(sinPoly, square), reduced), reduced);
    __m128 mask = _mm_castsi128_ps(useSine);
    __m128 result = _mm_or_ps(_mm_and_ps(mask, sinPoly), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_xor_ps(_mm_castsi128_ps(flip), sign));
}
}   // namespace ns_hkMath_sin_hknpConvexShape

// @f4 0x14164cec0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2124
namespace ns_hkMath_cos_hknpConvexShape {
struct VectorConstant
{
    union
    {
        float f[4];
        __m128 v;
    };
    operator __m128() const { return v; }
};

extern const VectorConstant hkMath_hkSse_signMask;  // sign mask (-0.0f)
extern const VectorConstant hkMath_hkSse_fourOverPi;  // 4 / pi
extern const VectorConstant hkMath_hkSse_DP1;  // -pi/4 extended-precision part 1
extern const VectorConstant hkMath_hkSse_DP2;  // -pi/4 extended-precision part 2
extern const VectorConstant hkMath_hkSse_DP3;  // -pi/4 extended-precision part 3
extern const VectorConstant hkMath_hkSse_floatOne;  // 1.0f
extern const VectorConstant hkMath_hkSse_floatHalf;  // 0.5f
extern const VectorConstant hkMath_hkSse_cosCoeff0;  // cosine coefficient 0
extern const VectorConstant hkMath_hkSse_cosCoeff1;  // cosine coefficient 1
extern const VectorConstant hkMath_hkSse_cosCoeff2;  // cosine coefficient 2
extern const VectorConstant hkMath_hkSse_sinCoeff0;  // sine coefficient 0
extern const VectorConstant hkMath_hkSse_sinCoeff1;  // sine coefficient 1
extern const VectorConstant hkMath_hkSse_sinCoeff2;  // sine coefficient 2
extern const __m128i hkMath_hkSse_intOne; // integer 1

// Cosine of a scalar (Cephes-style polynomial), returned in the low lane.
__m128 hkMath_cos_hknpConvexShape(float r)
{
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, _mm_load_ss(&r));
    __m128 y = _mm_mul_ps(hkMath_hkSse_fourOverPi, x);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i j = _mm_add_epi32(_mm_cvttps_epi32(y), one);
    j = _mm_andnot_si128(one, j);
    y = _mm_cvtepi32_ps(j);
    j = _mm_sub_epi32(j, two);

    __m128i polyMask = _mm_and_si128(j, two);
    __m128i four = _mm_add_epi32(two, two);
    __m128i sign = _mm_slli_epi32(_mm_andnot_si128(j, four), 29);
    polyMask = _mm_cmpeq_epi32(polyMask, _mm_setzero_si128());

    x = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(hkMath_hkSse_DP1, y), x), _mm_mul_ps(hkMath_hkSse_DP2, y)),
                   _mm_mul_ps(hkMath_hkSse_DP3, y));

    __m128 z = _mm_mul_ps(x, x);
    __m128 halfZ = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    __m128 cosPoly = _mm_mul_ps(z, hkMath_hkSse_cosCoeff0);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_cosCoeff1);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_cosCoeff2);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_mul_ps(cosPoly, z);
    cosPoly = _mm_sub_ps(cosPoly, halfZ);
    cosPoly = _mm_add_ps(cosPoly, hkMath_hkSse_floatOne);

    __m128 sinPoly = _mm_mul_ps(z, hkMath_hkSse_sinCoeff0);
    sinPoly = _mm_add_ps(sinPoly, hkMath_hkSse_sinCoeff1);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_add_ps(sinPoly, hkMath_hkSse_sinCoeff2);
    sinPoly = _mm_mul_ps(sinPoly, z);
    sinPoly = _mm_mul_ps(sinPoly, x);
    sinPoly = _mm_add_ps(sinPoly, x);

    __m128 mask = _mm_castsi128_ps(polyMask);
    __m128 result = _mm_or_ps(_mm_and_ps(sinPoly, mask), _mm_andnot_ps(mask, cosPoly));
    result = _mm_min_ps(result, hkMath_hkSse_floatOne);
    return _mm_xor_ps(result, _mm_castsi128_ps(sign));
}
}   // namespace ns_hkMath_cos_hknpConvexShape

// @f4 0x14164d000  Havok/common/base/math/vector/mx/hkmxvectorfutil.inl:1154
struct Matrix4 {
    __m128 rows[4];
};

__forceinline __m128 Transform(const __m128& v, const __m128& a0, const __m128& a1, const __m128& a2) {
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), a2));
}

// out = rows of b transformed by the 3x3 part of a.
void hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateDirectionH_hknpConvexShape(const Matrix4* a, const Matrix4* b, Matrix4* out) {
    __m128 a0 = a->rows[0];
    __m128 a1 = a->rows[1];
    __m128 a2 = a->rows[2];
    __m128 b0 = b->rows[0];
    __m128 b1 = b->rows[1];
    __m128 b2 = b->rows[2];
    __m128 b3 = b->rows[3];
    out->rows[0] = Transform(b0, a0, a1, a2);
    out->rows[1] = Transform(b1, a0, a1, a2);
    out->rows[2] = Transform(b2, a0, a1, a2);
    out->rows[3] = Transform(b3, a0, a1, a2);
}

// @f4 0x14164d0f0  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:49
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConvexShape_BuildConfig_ctor {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??0BuildConfig@hknpConvexShape@@QEAA@XZ
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Shape/Convex/hknpConvexShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkRefCountedProperties;
class hkcdVertex;
class hknpConvexShape;
class hknpShape;
template<> class hkRelArray<hkcdVertex>
{
public:
	unsigned short m_size;
	unsigned short m_offset;
};
class hkcdVertex : public hkVector4f
{
public:
};
class hknpShape : public hkReferencedObject
{
public:
	struct MassConfig;
	enum FlagsEnum {};
	struct MassConfig
	{
		enum Quality {};
		hknpShape::MassConfig::Quality m_quality;
		float m_inertiaFactor;
		float m_massOrNegativeDensity;
	};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpConvexShape : public hknpShape
{
public:
	struct BuildConfig;
	struct BuildConfig
	{
		BuildConfig();
		float m_simplificationTolerance;
		hkBool m_shrinkByRadius;
		float m_featurePreservationFactor;
		hkBool m_buildFaces;
		hkBool m_buildMassProperties;
		hknpShape::MassConfig m_massConfig;
		hkTransformf* m_extraTransform;
		unsigned int m_sizeOfBaseClass;
		unsigned int m_maxNumVertices;
		hkBool m_checkForDegenerateFaces;
		hkBool m_verbose;
	};
	hkRelArray<hkcdVertex> m_vertices;
	unsigned char pad_0034[0xc];
};
hknpConvexShape::BuildConfig::BuildConfig()
{
	m_massConfig.m_massOrNegativeDensity = -1.0f;
	m_massConfig.m_inertiaFactor = 1.5f;
	m_massConfig.m_quality = (hknpShape::MassConfig::Quality)2;
	m_simplificationTolerance = 0.01f;
	m_shrinkByRadius = true;
	m_featurePreservationFactor = 0.0f;
	m_buildFaces = true;
	m_buildMassProperties = true;
	hknpShape::MassConfig mc;
	mc.m_quality = (hknpShape::MassConfig::Quality)2;
	mc.m_inertiaFactor = 1.5f;
	mc.m_massOrNegativeDensity = -1.0f;
	m_massConfig = mc;
	m_extraTransform = 0;
	m_sizeOfBaseClass = 80;
	m_maxNumVertices = 252;
	m_checkForDegenerateFaces = false;
	m_verbose = false;
}
}   // namespace ns_hknpConvexShape_BuildConfig_ctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14164de00  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:392
namespace ns_hknpConvexShape_createFromHalfExtents {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f
{
public:
    __m128 quad;
};

class hknpConvexShape
{
public:
    struct BuildConfig;
};

hknpConvexShape* hknpConvexShape_createFromAabb(const hkVector4f* bounds, float radius, const hknpConvexShape::BuildConfig& config);

hknpConvexShape* hknpConvexShape_createFromHalfExtents(const hkVector4f& halfExtent, float radius, const hknpConvexShape::BuildConfig& config)
{
    hkVector4f aabb[2];
    aabb[1].quad = halfExtent.quad;
    __m128i mask = _mm_shuffle_epi32(_mm_insert_epi16(_mm_castps_si128(_mm_setzero_ps()), 0x8000, 1), 0);
    aabb[0].quad = _mm_xor_ps(_mm_castsi128_ps(mask), halfExtent.quad);
    return hknpConvexShape_createFromAabb(aabb, radius, config);
}
}   // namespace ns_hknpConvexShape_createFromHalfExtents

// @f4 0x14164e760  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:38
namespace ns_hknpConvexShape_ctor {

class hknpShape
{
public:
    hknpShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpShape();

    unsigned char m_padding08_10[0x08];
    unsigned short m_flags;
    unsigned char m_padding12_30[0x30 - 0x12];
};

class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x14164e760
hknpConvexShape::hknpConvexShape(hkFinishLoadedObjectFlag flag)
    : hknpShape(flag)
{
    if (flag.m_finishing)
        m_flags |= 1;
}
}   // namespace ns_hknpConvexShape_ctor

// @f4 0x14164e7a0  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:578
namespace ns_hknpConvexShape_getSupportingVertexRef {
extern const __declspec(align(16)) float g_intVectorConstants_4_0[20];
extern const __declspec(align(16)) __m128i xmm_00000003000000030000000300000003[2];
struct ConvexVertexArray {
    uint16_t count;
    uint16_t offset;
    const __m128* GetData() const {
        return reinterpret_cast<const __m128*>(reinterpret_cast<const uint8_t*>(this) + offset);
    }
};
struct hknpConvexShape {
    uint8_t unk00[0x30];
    ConvexVertexArray vertices;
    void hknpConvexShape_getSupportingVertexRef(const __m128& direction, __m128* vertexOut) const;
};
static inline __m128 DotFour(const __m128* block, __m128 direction) {
    __m128 p0 = _mm_mul_ps(direction, block[0]);
    __m128 p1 = _mm_mul_ps(block[1], direction);
    __m128 p2 = _mm_mul_ps(block[2], direction);
    __m128 p3 = _mm_mul_ps(block[3], direction);
    __m128 lo01 = _mm_shuffle_ps(p0, p1, 0x44);
    __m128 hi01 = _mm_shuffle_ps(p0, p1, 0xee);
    __m128 lo23 = _mm_shuffle_ps(p2, p3, 0x44);
    __m128 hi23 = _mm_shuffle_ps(p2, p3, 0xee);
    __m128 y = _mm_shuffle_ps(lo01, lo23, 0xdd);
    __m128 x = _mm_shuffle_ps(lo01, lo23, 0x88);
    __m128 z = _mm_shuffle_ps(hi01, hi23, 0x88);
    return _mm_add_ps(z, _mm_add_ps(y, x));
}
// src: PC_PDB_2019 0x14164e7a0
void hknpConvexShape::hknpConvexShape_getSupportingVertexRef(const __m128& direction, __m128* svOut) const {
    const uint16_t vc = vertices.count;
    const __m128* data = vertices.GetData();
    int remaining = (int)vc - 4;
    __m128 dir = direction;
    const __m128* block = data;
    __m128 best = DotFour(block, dir);
    block += 4;
    const __m128i step = xmm_00000003000000030000000300000003[1];
    __m128i indices = _mm_castps_si128(_mm_load_ps(g_intVectorConstants_4_0 + 4));
    __m128i bestIndices = indices;
    for (; remaining > 0; remaining -= 4) {
        indices = _mm_add_epi32(indices, step);
        __m128 dots = DotFour(block, dir);
        block += 4;
        __m128 mask = _mm_cmplt_ps(best, dots);
        best = _mm_or_ps(_mm_and_ps(mask, dots), _mm_andnot_ps(mask, best));
        __m128i imask = _mm_castps_si128(mask);
        bestIndices = _mm_or_si128(_mm_andnot_si128(imask, bestIndices), _mm_and_si128(imask, indices));
    }
    __m128i rotatedIndices = _mm_shuffle_epi32(bestIndices, 0x39);
    __m128 bestCopy = best;
    __m128 rotated = _mm_shuffle_ps(bestCopy, bestCopy, 0x39);
    __m128 cmp = _mm_cmple_ps(bestCopy, rotated);
    __m128 maxv = _mm_max_ps(rotated, bestCopy);
    __m128i im0 = _mm_castps_si128(cmp);
    __m128i index = _mm_or_si128(_mm_and_si128(rotatedIndices, im0), _mm_andnot_si128(im0, bestIndices));
    __m128 maxCopy = maxv;
    __m128 high = _mm_shuffle_ps(maxCopy, maxCopy, 0xaa);
    __m128i im1 = _mm_castps_si128(_mm_cmple_ps(maxCopy, high));
    index = _mm_or_si128(_mm_and_si128(_mm_shuffle_epi32(index, 0xaa), im1), _mm_andnot_si128(im1, index));
    *svOut = vertices.GetData()[_mm_cvtsi128_si32(index)];
}
}   // namespace ns_hknpConvexShape_getSupportingVertexRef

// @f4 0x14164eb10  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:73
namespace ns_hknpConvexShape_calcSize {
// Havok convex-shape types. The shared headers do not declare them.
// src: PC_PDB_2019 0x14164eb10


template <typename T>
class hkRelArray
{
public:
    unsigned short getSize() const { return m_size; }

    unsigned short m_size;  // 0x00
    unsigned short m_flags; // 0x02
    int m_pad;              // 0x04
    T* m_data;              // 0x08
};


class hknpConvexShape : public hknpShape
{
public:
    virtual int calcSize() const;

private:
    hkRelArray<hkcdVertex> m_vertices; // 0x30
};

int hknpConvexShape::calcSize() const
{
    int size = (m_vertices.getSize() >> 2) * 64;
    size = (size + 0xf) & 0xfffffff0;
    return (size + (int)sizeof(hknpConvexShape)) & 0xfffffff0;
}
}   // namespace ns_hknpConvexShape_calcSize

// @f4 0x14164eb30  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:566
namespace ns_hknpConvexShape_getNumberOfSupportVertices {
// src: PC_PDB_2019 0x14164eb30
class hknpConvexShape {
public:
    virtual int getNumberOfSupportVertices() const;
};

int hknpConvexShape::getNumberOfSupportVertices() const
{
    return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x30);
}
}   // namespace ns_hknpConvexShape_getNumberOfSupportVertices

// @f4 0x14164eb40  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:571
namespace ns_hknpConvexShape_getSupportVertices {

class hkRelArray
{
public:
    unsigned char m_flags;
    unsigned char m_capacityFlags;
    unsigned short m_relativeOffset;
    unsigned int m_size;

    hkcdVertex const* vertices() const
    {
        return (hkcdVertex const*)((char const*)this + m_relativeOffset);
    }
};

// src: PC_PDB_2019 0x14164eb40
class hkRefCountedProperties;
class hknpConvexShape
{
public:
    virtual hkcdVertex const* getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const;

    void* m_field0;
    void* m_field1;
    void* m_field2;
    hkRefCountedProperties* m_field3;
    void* m_field4;
    hkRelArray m_vertices;
};

hkcdVertex const* hknpConvexShape::getSupportVertices(hkcdVertex* vertexBuffer, int bufferSize) const
{
    return m_vertices.vertices();
}
}   // namespace ns_hknpConvexShape_getSupportVertices

// @f4 0x14164eb60  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:606
namespace ns_hknpConvexShape_getFaceVertices {


class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void V1(); virtual void getClassType(); virtual void deleteThisReferencedObject(); virtual void getType(); virtual void calcSize();
    virtual void calcAabb(); virtual void getMutationSignals(); virtual void getNumberOfSupportVertices(); virtual void getSupportVertices(); virtual void getSupportingVertex();
    virtual void convertVertexIdsToVertices(); virtual void getNumberOfFaces();
    virtual int getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const; // slot 13 (+0x68)
};

class hknpConvexShape : public hknpShape
{
public:
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, hkcdVertex* const verticesOut) const;
    char pad08[0x28];
    hkRelArray<hkcdVertex> m_vertices; // +0x30
};

int hknpConvexShape::getFaceVertices(int faceId, hkVector4f& planeOut, hkcdVertex* const verticesOut) const
{
    int dummy;
    getFaceInfo(faceId, planeOut, dummy);
    const hkcdVertex* vertices = m_vertices.begin();
    verticesOut[0] = vertices[(faceId >> 24) & 0xff];
    verticesOut[1] = vertices[(faceId >> 16) & 0xff];
    verticesOut[2] = vertices[(faceId >> 8) & 0xff];
    verticesOut[3] = vertices[faceId & 0xff];
    return 4;
}
}   // namespace ns_hknpConvexShape_getFaceVertices

// @f4 0x14164f960  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:540
uint64_t hknpConvexShape_getShapeKeys(uint64_t self,uint32_t *shapeKeysOut,uint64_t capacity,int previousKey, uint32_t *config)
{
  if (previousKey == -1) {
    *shapeKeysOut = *config;
    return 1;
  }
  return 0;
}

// @f4 0x14164f980  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:555
namespace ns_hknpConvexShape_getLeafShapes {

struct hknpShapeCollector {
    uint8_t pad00[0x50];
    unsigned int m_flags;
    const hknpShape* m_shapeOut;
};

class hknpConvexShape : public hknpShape {
public:
    virtual int getLeafShapes(unsigned int const* keys, int numKeys, hknpShapeCollector* collector) const;
};

// src: PC_PDB_2019 0x14164f980
int hknpConvexShape::getLeafShapes(unsigned int const* keys, int numKeys, hknpShapeCollector* collector) const {
    (void)keys;
    (void)numKeys;
    collector->m_flags &= ~8u;
    collector->m_shapeOut = this;
    return 1;
}
}   // namespace ns_hknpConvexShape_getLeafShapes

// @f4 0x141650e10  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:92
namespace ns_hknpConvexShape_queryAabbImpl_hkArray {
struct hknpAabbQuery : hknpCollisionQuery { hkAabb m_aabb; };
struct hknpShapeQueryInfo { unsigned char pad[0x18]; unsigned int m_key; };

struct FilterInput {
    hkUint16 m_materialId;
    unsigned char pad02[2];
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
    hkUint64 m_body;
    hkUint64 m_rootShape;
    hkUint64 m_parentShape;
    hkUint32 m_shapeKeyPath;
    unsigned char pad2c[4];
    const void* m_shape;
};

struct hknpCollisionFilter {
    virtual void d0() {}
    virtual void d1() {}
    virtual void d2() {}
    virtual void d3() {}
    virtual void d4() {}
    virtual bool queryAabb(unsigned int type, bool aabbOnly,
        const FilterInput& queryInput, const FilterInput& targetInput) { return false; }
};
struct hknpConvexShape {
    virtual void s0() {}
    virtual void s1() {}
    virtual void s2() {}
    virtual void s3() {}
    virtual void s4() {}
    virtual void s5() {}
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const {}
    virtual void s7() {}
    virtual void s8() {}
};

struct hknpScaledConvexShapeBase : hknpConvexShape {
    virtual void hknpConvexShape_queryAabbImpl(hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hkArray<hkUint32, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;
};

extern hkTransformf g_vectorfConstants_29_m128_f32_0;
extern "C" void hknpQueryAabbNmpUtil_checkOverlapWithNmp(const hkAabb&, const hkAabb&, hkAabb*);

// src: PC_PDB_2019 0x1416e24e0
void hknpScaledConvexShapeBase::hknpConvexShape_queryAabbImpl(hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkArray<hkUint32, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const
{
    FilterInput shapeFilterInputB;
    FilterInput shapeFilterInputA;
    hkAabb targetAabb;
    calcAabb(g_vectorfConstants_29_m128_f32_0, targetAabb);

    if (!targetAabb.overlaps(query.m_aabb))
    {
        if (nmpInOut) hknpQueryAabbNmpUtil_checkOverlapWithNmp(query.m_aabb, targetAabb, nmpInOut);
        return;
    }

    hknpCollisionFilter* dispatcher = *(hknpCollisionFilter**)&query;
    if (!dispatcher) goto appendHit;

    shapeFilterInputA.m_materialId = *(const hkUint16*)((const char*)&query + 8);
    shapeFilterInputA.m_collisionFilterInfo = *(const hkUint32*)((const char*)&query + 0xc);
    shapeFilterInputA.m_userData = *(const hkUint64*)((const char*)&query + 0x10);
    shapeFilterInputA.m_body = *(const hkUint64*)&queryShapeInfo;
    shapeFilterInputA.m_rootShape = *(const hkUint64*)((const char*)&queryShapeInfo + 8);
    shapeFilterInputA.m_parentShape = *(const hkUint64*)((const char*)&queryShapeInfo + 0x10);
    shapeFilterInputA.m_shapeKeyPath = *(const hkUint32*)((const char*)&queryShapeInfo + 0x18);
    shapeFilterInputA.m_shape = 0;

    shapeFilterInputB.m_materialId = targetShapeFilterData.m_materialId;
    shapeFilterInputB.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    shapeFilterInputB.m_userData = targetShapeFilterData.m_userData;
    shapeFilterInputB.m_body = *(const hkUint64*)&targetShapeInfo;
    shapeFilterInputB.m_rootShape = *(const hkUint64*)((const char*)&targetShapeInfo + 8);
    shapeFilterInputB.m_parentShape = *(const hkUint64*)((const char*)&targetShapeInfo + 0x10);
    shapeFilterInputB.m_shapeKeyPath = *(const hkUint32*)((const char*)&targetShapeInfo + 0x18);
    shapeFilterInputB.m_shape = this;

    if (!dispatcher->queryAabb(5, true, shapeFilterInputA, shapeFilterInputB))
        return;

appendHit:
    hkUint32 key = targetShapeInfo.m_key;
    hits->pushBack(key);
}
}   // namespace ns_hknpConvexShape_queryAabbImpl_hkArray

// @f4 0x141650fd0  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:148
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConvexShape_queryAabbImpl_hknpCollisionQueryCollector {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Physics (hknp) types used by hknpConvexShape::queryAabbImpl. Only the members this function touches are named;
// the rest are per-offset placeholders.





struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;             // 00
    hkPadSpu<hkUint32> m_collisionFilterInfo; // 04
    hkPadSpu<hkUint64> m_userData;           // 08
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;                    // 00
    hkPadSpu<const hknpShape*> m_rootShape;              // 08
    hkPadSpu<const hknpShape*> m_parentShape;            // 10
    hknpShapeKeyPath m_shapeKeyPath;                     // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;        // 20
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;    // 28
    hkPadSpu<float> m_shapeConvexRadius;                 // 30
    hkPadSpu<hkUint32> m_shapeIsScaled;                  // 34
    hkPadSpu<hkUint32> m_shapeScaleMode;                 // 38
    hkVector4f m_shapeScale;                             // 40
    hkVector4f m_shapeScaleOffset;                       // 50
};

struct hknpCollisionQueryType
{
    enum Enum { QUERY_AABB = 5 };
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;            // 00
        hkPadSpu<const hknpBody*> m_body;            // 10
        hkPadSpu<const hknpShape*> m_rootShape;      // 18
        hkPadSpu<const hknpShape*> m_parentShape;    // 20
        hkPadSpu<hkUint32> m_shapeKey;               // 28
        hkPadSpu<const hknpShape*> m_shape;          // 30
    };
    virtual ~hknpCollisionFilter();
    virtual void unknown08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void filterBodyPairs();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;       // 00
    hknpQueryFilterData m_filterData;    // 08
    hkUint64 m_unknown18;                // 18
};

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;                       // 20
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;                         // 00
        hknpMaterialId m_shapeMaterialId;            // 04
        hkUint32 m_shapeKey;                         // 08
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo; // 0C
        hkPadSpu<hkUint64> m_shapeUserData;          // 10
    };
    hkVector4f m_position;               // 00
    hkVector4f m_normal;                 // 10
    hkPadSpu<float> m_fraction;          // 20
    BodyInfo m_queryBodyInfo;            // 28
    BodyInfo m_hitBodyInfo;              // 40
    hkUint64 m_queryType;                // 58
};


class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void unknown08();
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
};



struct hknpQueryAabbNmpUtil
{
    static hkUint32 checkOverlapWithNmp(const hkAabb& queryAabb, const hkAabb& targetAabb, hkAabb* nmpInOut);
};

class hknpConvexShape : public hknpShape
{
public:
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                               const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector,
                               hkAabb* nmpInOut) const;
    void* m_vertices;
    void* m_unknown38;
};


static __forceinline void addAabbHit(const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                                      const hknpQueryFilterData& targetShapeFilterData,
                                      const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector)
{
    const hkUint32 targetShapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    const hknpBody* targetBody = targetShapeInfo.m_body;
    hknpCollisionResult hit;
    hit.m_position.setZero();
    hit.m_normal.setZero();
    hit.m_fraction = 3.40282e+38f;
    hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
    hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
    hit.m_queryBodyInfo.m_bodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->m_id : hknpBodyId(hknpBodyId::invalid());
    hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
    hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId(hknpBodyId::invalid());
    hit.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

    collector->addHit(hit);
}

// src: PC_PDB_2019 0x141650fd0
void hknpConvexShape::queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                                    const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                                    const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector,
                                    hkAabb* nmpInOut) const
{
    hkAabb targetAabb;
    calcAabb(hkTransformf::getIdentity(), targetAabb);

    if (!targetAabb.overlaps(query.m_aabb))
    {
        if (nmpInOut)
        {
            hknpQueryAabbNmpUtil::checkOverlapWithNmp(query.m_aabb, targetAabb, nmpInOut);
        }
        return;
    }

    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeFilterInputA;
        shapeFilterInputA.m_filterData.m_materialId = query.m_filterData.m_materialId;
        shapeFilterInputA.m_filterData.m_collisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        shapeFilterInputA.m_filterData.m_userData = query.m_filterData.m_userData;
        shapeFilterInputA.m_body = queryShapeInfo.m_body;
        shapeFilterInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeFilterInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeFilterInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeFilterInputA.m_shape = 0;

        hknpCollisionFilter::FilterInput shapeFilterInputB;
        shapeFilterInputB.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
        shapeFilterInputB.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        shapeFilterInputB.m_filterData.m_userData = targetShapeFilterData.m_userData;
        shapeFilterInputB.m_body = targetShapeInfo.m_body;
        shapeFilterInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeFilterInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeFilterInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeFilterInputB.m_shape = this;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, shapeFilterInputA, shapeFilterInputB))
        {
            return;
        }
    }

    addAabbHit(query, queryShapeInfo, targetShapeFilterData, targetShapeInfo, collector);
}
}   // namespace ns_hknpConvexShape_queryAabbImpl_hknpCollisionQueryCollector
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416511d0  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:524
namespace ns_hknpConvexShape_buildMassProperties {


class hknpShape
{
public:
	struct MassConfig;
	virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massPropertiesOut) const;

	uint8_t unk08[0xC];
	float m_convexRadius;  // 14
	uint8_t unk18[0x18];
};

class hknpConvexShape;

struct hknpConvexShapeUtil { static int getNumberOfUniqueVertices(const hknpConvexShape* shape); };
struct hknpShapeUtil
{
	static hkResult buildHullMassProperties(const hknpShape::MassConfig& massConfig, const hkVector4f* vertices, int numVertices, float radius, hkDiagonalizedMassProperties& out);
};

class hknpConvexShape : public hknpShape
{
public:
	virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massPropertiesOut) const;
	hkRelArray<hkVector4f> m_vertices;  // 30
};

// src: PC_PDB_2019 0x1416511d0
void hknpConvexShape::buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massPropertiesOut) const
{
	const int numVertices = hknpConvexShapeUtil::getNumberOfUniqueVertices(this);
	const hkResult result = hknpShapeUtil::buildHullMassProperties(massConfig, m_vertices.begin(), numVertices, m_convexRadius, massPropertiesOut);
	if (result.m_enum == 1)
		hknpShape::buildMassProperties(massConfig, massPropertiesOut);
}
}   // namespace ns_hknpConvexShape_buildMassProperties

// @f4 0x141651250  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:80
namespace ns_hknpConvexShape_buildSurfaceGeometry {
struct BuildConfig {
    unsigned int flags;
};

struct Geometry {
    unsigned int version;
};

struct SurfaceShape {
    unsigned int unused;
};

extern int hknpShapeUtil_createConvexHullGeometry(const BuildConfig* config, const SurfaceShape* shape,
                         unsigned int version, unsigned int extra, int sentinel);

// src: PC_PDB_2019 0x141651250
BuildConfig* hknpConvexShape_buildSurfaceGeometry(SurfaceShape* self, const BuildConfig* config,
                           const Geometry* geometryOut, unsigned int extra)
{
    hknpShapeUtil_createConvexHullGeometry(config, self, geometryOut->version, extra, 0xffff);
    return (BuildConfig*)config;
}
}   // namespace ns_hknpConvexShape_buildSurfaceGeometry

// @f4 0x141651280  Havok/geometry/internal/algorithms/distance/hkcddistancepointline.inl:37
// src: PC_PDB_2019 0x141651280
hkSimdFloat32 hkcdPointSegmentDistanceSquared_hknpConvexShape(hkVector4fParameter point, hkVector4fParameter lineStart,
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

// @f4 0x141651370  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:632
namespace ns_prevFaceIdStillGood {
// Only the two virtual entries this function calls are named.
// src: reasoned (Havok hknpShape face queries; slots 0x68 and 0x70)
class hknpConvexShape
{
public:
	virtual void unknown00();
	virtual void unknown08();
	virtual void getClassType();
	virtual void deleteThisReferencedObject();
	virtual void getType();
	virtual void calcSize();
	virtual void calcAabb();
	virtual void getMutationSignals();
	virtual void getNumberOfSupportVertices();
	virtual void getSupportVertices();
	virtual void getSupportingVertex();
	virtual void convertVertexIdsToVertices();
	virtual void getNumberOfFaces();
	virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
	virtual void getFaceVertices(int faceId, hkVector4f& planeOut, hkVector4f* vertexBuffer) const;
};

namespace
{
	// True when the stored face id still describes the face the direction and the
	// support point were found for. The point is projected into the plane basis of
	// the face and has to land inside one of its two triangles.
	// src: PC_PDB_2019 0x141651370
	bool prevFaceIdStillGood(const hknpConvexShape* shape, const hkVector4f& direction, const hkVector4f& gskPoint_local, int origFaceIdB)
	{
		if (origFaceIdB == -1)
			return false;

		hkVector4f negDirection;
		negDirection.setNeg4(direction);

		int dummy;
		hkVector4f prevPlane;
		hkVector4f plane2;
		hkVector4f verticesB_inB[4];
		hkVector4f verticesB_inA_0[4];
		// The basis is built in place over the face-relative vertices.
		hkMatrix3f& M = reinterpret_cast<hkMatrix3f&>(verticesB_inA_0);

		shape->getFaceInfo(origFaceIdB, prevPlane, dummy);

		if (prevPlane.dot3(negDirection) > 0.99f)
		{
			shape->getFaceVertices(origFaceIdB, plane2, verticesB_inB);

			hkVector4f point = gskPoint_local;

			for (int i = 0; i < 4; ++i)
				verticesB_inA_0[i].setSub(verticesB_inB[i], verticesB_inB[0]);

			hkVector4f pointOffset;
			pointOffset.setSub(point, verticesB_inB[0]);

			hkVector4f normal;
			normal.setCross(verticesB_inA_0[1], verticesB_inA_0[3]);
			M.setCols(verticesB_inA_0[1], verticesB_inA_0[3], normal);
			M.invert(1e-6f);

			hkVector4f bary;
			bary.setMul3(M, pointOffset);

			if (bary.getComponent<0>() >= -0.001f && bary.getComponent<1>() >= -0.001f &&
				!(bary.getComponent<0>().getReal() + bary.getComponent<1>().getReal() > 1.001f))
				return true;

			for (int i = 0; i < 4; ++i)
				verticesB_inA_0[i].setSub(verticesB_inB[i], verticesB_inB[2]);

			pointOffset.setSub(point, verticesB_inB[2]);

			normal.setCross(verticesB_inA_0[1], verticesB_inA_0[3]);
			M.setCols(verticesB_inA_0[1], verticesB_inA_0[3], normal);
			M.invert(1e-6f);

			bary.setMul3(M, pointOffset);

			if (bary.getComponent<0>() >= -0.001f && bary.getComponent<1>() >= -0.001f &&
				!(bary.getComponent<0>().getReal() + bary.getComponent<1>().getReal() > 1.001f))
				return true;
		}
		return false;
	}
}
}   // namespace ns_prevFaceIdStillGood

// @f4 0x1416515b0  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:720
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_getSupportingFaceId {
#define HK_DISABLE_MATH_CONSTRUCTORS


namespace {
// src: PC_PDB_2019 0x1416515b0
hkUint32 getSupportingFaceId(const hkUint8* vertexIds, hkVector4fParameter normal, const hkcdVertex* vertices, int numVertices, int dim)
{
    hkUint8 vertexId0 = vertexIds[0];
    hkUint8 vertexId1 = vertexIds[1];
    hkUint8 vertexId2 = vertexIds[2];
    hkReal epsilonValue = 0.01f;
    hkSimdFloat32 epsilon;
    epsilon.setFromFloat(epsilonValue);
    hkUint32 result = 0;
    switch (dim)
    {
    case 1:
    {
        vertexId1 = 0xff;
        hkSimdFloat32 bestSignedDotSq = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        hkSimdFloat32 bestLengthSq = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        for (hkUint8 i = 0; i < numVertices; ++i)
        {
            hkVector4f diff;
            diff.setSub(vertices[i], vertices[vertexId0]);
            diff.addMul(normal, epsilon);
            hkSimdFloat32 normalDot = normal.dot<3>(diff);
            hkSimdFloat32 normalDotSq = normalDot * normalDot;
            hkSimdFloat32 lengthSq = diff.lengthSquared<3>();
            hkSimdFloat32 signedDotSq;
            signedDotSq.setFlipSign(normalDotSq, normalDot);
            if (signedDotSq * bestLengthSq < lengthSq * bestSignedDotSq)
            {
                bestSignedDotSq = signedDotSq;
                bestLengthSq = lengthSq;
                vertexId1 = i;
            }
        }
    }
    case 2:
    {
        hkVector4f firstVertex = vertices[vertexId0];
        hkVector4f edge;
        edge.setSub(vertices[vertexId1], firstVertex);
        edge.normalize<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
        hkVector4f firstPlane;
        firstPlane.setSubMul(normal, edge, normal.dot<3>(edge));
        firstPlane.setW(-firstVertex.dot<3>(firstPlane) + epsilon);
        hkVector4f secondPlane;
        secondPlane.setCross(firstPlane, edge);
        secondPlane.setW(-firstVertex.dot<3>(secondPlane));
        hkSimdFloat32 bestFirstSq = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
        hkSimdFloat32 bestSecondSq = -hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        vertexId2 = 0xff;
        for (hkUint8 i = 0; i < numVertices; ++i)
        {
            hkVector4f vertex = vertices[i];
            hkSimdFloat32 firstDist = firstPlane.dot4xyz1(vertex);
            hkSimdFloat32 secondDist = secondPlane.dot4xyz1(vertex);
            hkSimdFloat32 secondDistSq = secondDist * secondDist;
            hkSimdFloat32 firstDistSq = firstDist * firstDist;
            if (secondDistSq * bestFirstSq > firstDistSq * bestSecondSq)
            {
                bestSecondSq = secondDistSq;
                bestFirstSq = firstDistSq;
                vertexId2 = i;
            }
        }
    }
    case 3:
    {
        int insertPos = 0;
        hkVector4f edge01;
        edge01.setSub(vertices[vertexId1], vertices[vertexId0]);
        hkVector4f edge12;
        edge12.setSub(vertices[vertexId2], vertices[vertexId1]);
        hkVector4f edge20;
        edge20.setSub(vertices[vertexId0], vertices[vertexId2]);
        hkVector4f faceNormal;
        faceNormal.setCross(edge12, edge01);
        faceNormal.normalizeIfNotZero<3>();
        const hkSimdFloat32 normalDot = normal.dot<3>(faceNormal);
        if (normalDot.isGreaterEqualZero())
        {
            hkUint8 tempId = vertexId2;
            vertexId2 = vertexId1;
            vertexId1 = tempId;
            edge01.setSub(vertices[vertexId1], vertices[vertexId0]);
            edge12.setSub(vertices[vertexId2], vertices[vertexId1]);
            edge20.setSub(vertices[vertexId0], vertices[vertexId2]);
            faceNormal.setNeg<3>(faceNormal);
        }
        edge01.normalizeIfNotZero<3>();
        edge12.normalizeIfNotZero<3>();
        edge20.normalizeIfNotZero<3>();
        hkUint8 bestId = 0xff;
        hkSimdFloat32 bestMetric = -hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        for (hkUint8 i = 0; i < numVertices; ++i)
        {
            hkVector4f diff;
            diff.setSub(vertices[i], vertices[vertexId0]);
            diff.addMul(normal, epsilon);
            hkVector4f cross;
            cross.setCross(edge01, diff);
            cross.normalizeIfNotZero<3>();
            hkSimdFloat32 metric = cross.dot<3>(faceNormal);
            if (metric > bestMetric)
            {
                bestMetric = metric;
                bestId = i;
                insertPos = 1;
            }
            diff.setSub(vertices[i], vertices[vertexId1]);
            diff.addMul(normal, epsilon);
            cross.setCross(edge12, diff);
            cross.normalizeIfNotZero<3>();
            metric = cross.dot<3>(faceNormal);
            if (metric > bestMetric)
            {
                bestMetric = metric;
                bestId = i;
                insertPos = 2;
            }
            diff.setSub(vertices[i], vertices[vertexId2]);
            diff.addMul(normal, epsilon);
            cross.setCross(edge20, diff);
            cross.normalizeIfNotZero<3>();
            metric = cross.dot<3>(faceNormal);
            if (metric > bestMetric)
            {
                bestMetric = metric;
                bestId = i;
                insertPos = 3;
            }
        }
        hkUint8 vertexIndicesOut[4] = { vertexId0, vertexId1, vertexId2, vertexId2 };
        if (bestMetric.getReal() > 0.9f)
        {
            for (int k = 3; k > insertPos; --k)
            {
                vertexIndicesOut[k] = vertexIndicesOut[k - 1];
            }
            vertexIndicesOut[insertPos] = bestId;
        }
        int minPos = -1;
        int minId = 1000;
        for (int k = 0; k < 4; ++k)
        {
            if (vertexIndicesOut[k] < minId)
            {
                minId = vertexIndicesOut[k];
                minPos = k;
            }
        }
        hkUint8 tmp[4];
        tmp[3] = vertexIndicesOut[minPos & 3];
        tmp[2] = vertexIndicesOut[(minPos + 1) & 3];
        tmp[1] = vertexIndicesOut[(minPos + 2) & 3];
        tmp[0] = vertexIndicesOut[(minPos + 3) & 3];
        vertexIndicesOut[0] = tmp[0];
        vertexIndicesOut[1] = tmp[1];
        vertexIndicesOut[2] = tmp[2];
        vertexIndicesOut[3] = tmp[3];
        for (int i = 0; i < 4; ++i)
        {
            if (vertexIndicesOut[i] == 0xff)
            {
                for (int k = 1; k < 4; ++k)
                {
                    hkUint8 candidate = vertexIndicesOut[(k + i) & 3];
                    if (candidate != 0xff)
                    {
                        vertexIndicesOut[i] = candidate;
                        break;
                    }
                }
            }
        }
        result = ((hkUint32)vertexIndicesOut[0] << 24) | ((hkUint32)vertexIndicesOut[1] << 16) | ((hkUint32)vertexIndicesOut[2] << 8) | (hkUint32)vertexIndicesOut[3];
        break;
    }
    }
    return result;
}
}
}   // namespace ns_getSupportingFaceId
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141652040  Havok/common/base/math/vector/hkVector4f.inl:1071
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

// src: PC_PDB_2019 0x141652040
hkBool32 normalizeIfNotZero(hkVector4f& v)
{
    return v.normalizeIfNotZero<3>();
}
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141652180  Havok/physics/physics/collide/shape/hknpShape.h:560
namespace ns_hknpShapeMassProperties_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpShapeMassProperties_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpShapeMassProperties_operator_new
