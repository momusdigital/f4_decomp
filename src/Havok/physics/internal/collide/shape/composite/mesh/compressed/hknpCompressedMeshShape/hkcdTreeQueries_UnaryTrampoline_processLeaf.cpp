// Q14: the game's Havok library was built with these switches, which leave the math classes without constructors and give
// hkSimdFloat32 its comparisons as members. Without them, in this order, 2903, 2045, 12, 1788 and 5443 bytes differ.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCompressedMeshShape
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "types/hkRefCountedProperties.h"

// src: PDB 1.10.155 (struct and members); the shared header has no getDirection()
struct hkcdRay
{
	const hkVector4f& getDirection() const { return m_direction; }
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;
};
#include "hkAabb16.h"

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[33];       // shape key masks, by the number of bits in use
extern const signed char hkcdRayCastTriangle_flagsToRayResultTable[64];     // ray cast results, by the query flags and the outcome of the edge tests
extern hkSimdFloat32 hkcdRayCastTriangle_g_tolerance;             // the tolerance added around every triangle

class hknpBody;
class hknpWorld;
class hknpCompressedMeshShapeData;
class hknpCollisionQueryDispatcherBase;
struct hknpBodyIdPair;
struct hknpCollisionResult;

// src: PDB 1.10.155
struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED = 0,
		RAY_CAST = 1,
		SHAPE_CAST = 2,
		POINT_QUERY = 3,
		GET_CLOSEST_POINTS = 4,
		QUERY_AABB = 5
	};
};

// src: PDB 1.10.155
struct hknpShapeType
{
	enum Enum
	{
		CONVEX = 0,
		CONVEX_POLYTOPE = 1,
		SPHERE = 2,
		CAPSULE = 3,
		TRIANGLE = 4,
		COMPRESSED_MESH = 5,
		EXTERN_MESH = 6,
		STATIC_COMPOUND = 7,
		DYNAMIC_COMPOUND = 8,
		HEIGHT_FIELD = 9,
		COMPRESSED_HEIGHT_FIELD = 10,
		SCALED_CONVEX = 11,
		MASKED = 12,
		MASKED_COMPOUND = 13,
		LOD = 14,
		DUMMY = 15,
		USER_0 = 16,
		USER_1 = 17,
		USER_2 = 18,
		USER_3 = 19,
		NUM_SHAPE_TYPES = 20,
		INVALID = 21
	};
};

// src: PDB 1.10.155
struct hknpCollisionDispatchType
{
	enum Enum
	{
		NONE = 0,
		CONVEX = 1,
		COMPOSITE = 2,
		DISTANCE_FIELD = 3,
		USER = 4,
		NUM_TYPES = 5
	};
};

// src: PDB 1.10.155 (class and members)
template <typename T>
class hkRelArray
{
public:
	hkUint16 getSize() const { return m_size; }
	T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
	const T* begin() const { return (reinterpret_cast<const char*>(this) + m_offset); }

	hkUint16 m_size;
	hkUint16 m_offset;
};

// src: PDB 1.10.155 (class and members)
class hkcdVertex : public hkVector4f
{
public:
	const hkcdVertex& operator=(const hkcdVertex& v) { assign(v); return *this; }
	void assign(const hkVector4f& v) { m_quad = v.m_quad; }
};



// src: PDB 1.10.155 (class)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >
{
};

// src: PDB 1.10.155 (struct and members)
struct hkcdRayQueryFlags
{
	enum Enum
	{
		NO_FLAGS = 0,
		DISABLE_BACK_FACING_TRIANGLE_HITS = 1,
		DISABLE_FRONT_FACING_TRIANGLE_HITS = 2,
		ENABLE_INSIDE_HITS = 4,
		ENABLE_EXTRA_TRIANGLE_BEVELPLANES = 8
	};

	static void isFlagSet(hkFlags<Enum, hkUint32> flags, Enum flag, hkVector4fComparison& out)
	{
		out.set(hkVector4ComparisonMask::Mask(((0 - (flags.get() & flag)) >> 4) & hkVector4ComparisonMask::MASK_XYZW));
	}
};

// src: PDB 1.10.155 (struct and members)
struct hkcdRayCastResult
{
	enum Enum
	{
		NO_HIT = 0,
		BACK_FACE_HIT = 1,
		FRONT_FACE_HIT = 2,
		INSIDE_HIT = 4
	};

	hkcdRayCastResult() {}
	hkcdRayCastResult(Enum e) { m_value = (hkUint32)e; }
	explicit hkcdRayCastResult(int i) { m_value = (hkUint32)i; }
	hkBool32 isHit() const { return m_value; }

	hkUint32 m_value;
};

// src: PDB 1.10.155
enum hkcdRayCastCapsuleHitType
{
	HK_CD_RAY_CAPSULE_NONE = 0,
	HK_CD_RAY_CAPSULE_CAP0 = 1,
	HK_CD_RAY_CAPSULE_CAP1 = 2,
	HK_CD_RAY_CAPSULE_BODY = 3
};

namespace hkcdRayCastTriangle
{
	// src: PDB 1.10.155 (function, parameter and local names)
	// Q14: forced inline; without it 8007 bytes differ (the function is 8625 bytes)
	template <bool ENABLE_DYNAMIC_TOLERANCE, bool SORT_EDGES, bool ENABLE_BEVEL_PLANE_CHECK>
	__forceinline hkcdRayCastResult _rayTriangleImpl(const hkcdRay& ray, hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags, hkSimdFloat32& fractionInOut, hkVector4f& nonUnitNormalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vCA; vCA.setSub(vA, vC);

		hkVector4f vN; vN.setCross(vAB, vCA);
		hkVector4f vAP; vAP.setSub(ray.m_origin, vA);
		hkVector4f end0; end0.setAddMul(vAP, ray.getDirection(), fractionInOut);

		const hkSimdFloat32 d = vN.dot<3>(vAP);
		const hkSimdFloat32 e = vN.dot<3>(end0);

		if ((d * e).isGreaterEqualZero())
		{
			return hkcdRayCastResult::NO_HIT;
		}
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_MID, HK_DIV_IGNORE>(d, d - e);
		nonUnitNormalOut.setFlipSign(vN, d);

		hkVector4f vBC; vBC.setSub(vC, vB);

		hkVector4f c0; c0.setCross(vAB, ray.getDirection());
		hkVector4f c1; c1.setCross(vBC, ray.getDirection());
		hkVector4f c2; c2.setCross(vCA, ray.getDirection());

		fractionInOut = fraction * fractionInOut;

		int side;
		hkVector4f dots;
		hkVector4f eps4;
		hkVector4f edgeLengths;
		{
			hkVector4f edgeLenSqrd;
			if (ENABLE_DYNAMIC_TOLERANCE)
			{
				hkVector4Util::dot3_4vs4(vAB, vAB, vBC, vBC, vCA, vCA, ray.getDirection(), ray.getDirection(), edgeLenSqrd);
			}
			side = d.lessZero().getMask<hkVector4ComparisonMask::MASK_X>() + 1;

			hkVector4f r0, r1, r2;
			if (SORT_EDGES)
			{
				r0.setAdd(vA, vB);
				r1.setAdd(vB, vC);
				r2.setAdd(vC, vA);
				hkVector4f o2; o2.setAdd(ray.m_origin, ray.m_origin);
				r0.setSub(o2, r0);
				r1.setSub(o2, r1);
				r2.setSub(o2, r2);
			}
			else
			{
				r0.setSub(ray.m_origin, vA);
				r1.setSub(ray.m_origin, vB);
				r2.setSub(ray.m_origin, vC);
			}

			if (ENABLE_DYNAMIC_TOLERANCE)
			{
				edgeLengths.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(edgeLenSqrd);
				const hkSimdFloat32 apLength = vAP.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
				const hkSimdFloat32 rayLength = edgeLengths.getW();
				hkVector4f crossMag; crossMag.setMul(edgeLengths, rayLength);

				hkSimdFloat32 eps; eps.setAddMul(hkcdRayCastTriangle_g_tolerance, apLength, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
				if (SORT_EDGES)
				{
					eps.add(eps);
				}
				eps4.setMul(crossMag, eps);
			}

			hkVector4Util::dot3_3vs3(c0, r0, c1, r1, c2, r2, dots);
		}

		if (!ENABLE_DYNAMIC_TOLERANCE)
		{
			const hkVector4fComparison notOutside = dots.lessZero();
			const int mask = notOutside.getMask();
			const int maskIndex = ((flags.get() & 3) << 4) + mask;
			return hkcdRayCastResult(hkcdRayCastTriangle_flagsToRayResultTable[maskIndex]);
		}

		hkVector4f negEps; negEps.setNeg<4>(eps4);
		const hkVector4fComparison notInside = dots.greater(eps4);
		const hkVector4fComparison notOutside = dots.less(negEps);
		const int imask = notInside.getMask<hkVector4ComparisonMask::MASK_XYZ>();
		const int omask = notOutside.getMask<hkVector4ComparisonMask::MASK_XYZ>();
		const int hit = (side >> imask) | (side >> omask);
		const int invFlags = flags.get() ^ (hkcdRayQueryFlags::DISABLE_BACK_FACING_TRIANGLE_HITS | hkcdRayQueryFlags::DISABLE_FRONT_FACING_TRIANGLE_HITS);
		const int check = side & invFlags;
		const int isHit = hit & check;

		if (!ENABLE_BEVEL_PLANE_CHECK)
		{
			return hkcdRayCastResult(isHit);
		}

		if (!flags.anyIsSet(hkcdRayQueryFlags::ENABLE_EXTRA_TRIANGLE_BEVELPLANES))
		{
			return hkcdRayCastResult(isHit);
		}

		const hkSimdFloat32 maxEdgeLen = edgeLengths.horizontalMax<3>();
		const hkSimdFloat32 areaSqrd = vN.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
		if (maxEdgeLen * maxEdgeLen < areaSqrd * (hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_4>()))
		{
			return hkcdRayCastResult(isHit);
		}

		hkVector4f edgePlaneLenSqrd; hkVector4Util::dot3_3vs3(c0, c0, c1, c1, c2, c2, edgePlaneLenSqrd);
		hkVector4f edgePlaneLenInv; edgePlaneLenInv.setSqrtInverse<HK_ACC_MID, HK_SQRT_SET_ZERO>(edgePlaneLenSqrd);

		hkVector4f c0S; c0S.setMul(c0, edgePlaneLenInv.getComponent<0>());
		hkVector4f c1S; c1S.setMul(c1, edgePlaneLenInv.getComponent<1>());
		hkVector4f c2S; c2S.setMul(c2, edgePlaneLenInv.getComponent<2>());

		hkVector4f b0; b0.setAdd(c2S, c0S);
		hkVector4f b1; b1.setAdd(c0S, c1S);
		hkVector4f b2; b2.setAdd(c1S, c2S);
		hkVector4f bcrossLenSqrd; hkVector4Util::dot3_4vs4(b0, b0, b1, b1, b2, b2, ray.getDirection(), ray.getDirection(), bcrossLenSqrd);

		hkVector4f beps;
		hkVector4f bdots;
		{
			hkVector4f r0; r0.setSub(ray.m_origin, vA);
			hkVector4f r1; r1.setSub(ray.m_origin, vB);
			hkVector4f r2; r2.setSub(ray.m_origin, vC);

			hkVector4f bcrossMag; bcrossMag.setSqrt<HK_ACC_12_BIT, HK_SQRT_IGNORE>(bcrossLenSqrd);
			const hkSimdFloat32 apLength = vAP.length<3, HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			const hkSimdFloat32 rayLength = bcrossMag.getW();

			hkSimdFloat32 eps; eps.setAddMul(hkcdRayCastTriangle_g_tolerance, apLength, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_2>());
			beps.setMul(bcrossMag, eps);

			hkVector4Util::dot3_3vs3(b0, r0, b1, r1, b2, r2, bdots);
		}

		bdots.setFlipSign(bdots, d);
		const hkVector4fComparison notBInside = bdots.greater(beps);
		const int bimask = notBInside.getMask<hkVector4ComparisonMask::MASK_XYZ>();
		if (bimask)
		{
			return hkcdRayCastResult::NO_HIT;
		}
		return hkcdRayCastResult(isHit);
	}
}

// src: PDB 1.10.155 (function, parameter and local names)
// Q14: forced inline; without it 8409 bytes differ (the function is 9344 bytes)
static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd, hkVector4f* __restrict projectionOut = 0)
{
	hkVector4f delta; delta.setSub(lineStart, lineEnd);
	hkVector4f origin; origin.setSub(lineStart, point);
	hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
	fraction.setClampedZeroOne(fraction);

	hkVector4f projection; projection.setSubMul(origin, delta, fraction);
	hkSimdFloat32 projLengthSqrd = projection.lengthSquared<3>();
	if (projectionOut)
	{
		hkVector4f projectionOnLine; projectionOnLine.setAdd(point, projection);
		projectionOut->setXYZ_W(projectionOnLine, fraction);
	}
	return projLengthSqrd;
}

// src: PDB 1.10.155 (function, parameter and local names)
// Q14: forced inline; without it 8610 bytes differ (the function is 9296 bytes)
__forceinline hkBool32 hkcdClosestPointLineLine(hkVector4fParameter A, hkVector4fParameter dA, hkVector4fParameter B, hkVector4fParameter dB, hkSimdFloat32& t, hkSimdFloat32& u)
{
	hkVector4f d12; d12.setSub(B, A);

	hkSimdFloat32 R = dA.dot<3>(dB);
	hkSimdFloat32 S1 = dA.dot<3>(d12);
	hkSimdFloat32 S2 = dB.dot<3>(d12);
	hkSimdFloat32 D1 = dA.dot<3>(dA);
	hkSimdFloat32 D2 = dB.dot<3>(dB);

	hkSimdFloat32 numer = (S1 * D2 - S2 * R);
	hkSimdFloat32 denom = D1 * D2 - R * R;
	hkSimdFloat32 epsFactor = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>() * hkSimdFloat32::getConstant<HK_QUADREAL_8>();
	hkSimdFloat32 epsilon = (D1 * D2 + R * R) * epsFactor;

	hkVector4fComparison mask = denom.greater(epsilon);
	t.setDiv(numer, denom);
	t.setSelect(mask, t, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
	u = (t * R - S2) / D2;
	return mask.anyIsSet();
}

// src: PDB 1.10.155 (function, parameter and local names)
// Q14: forced inline; without it 8018 bytes differ (the function is 8732 bytes)
__forceinline hkcdRayCastResult hkcdRayCastSphere(const hkcdRay& ray, hkVector4fParameter spherePosAndRadius, hkSimdFloat32* __restrict hitFractionInOut, hkVector4f* __restrict normalOut, hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	const hkVector4f dir = ray.getDirection();
	hkVector4f rayToSphere; rayToSphere.setSub(ray.m_origin, spherePosAndRadius);
	hkSimdFloat32 offset = -dir.dot<3>(rayToSphere);

	hkSimdFloat32 a = dir.lengthSquared<3>();
	hkSimdFloat32 r = spherePosAndRadius.getComponent<3>();
	hkSimdFloat32 r2; r2.setMul(r, r);

	// The closest point of the ray's line to the centre keeps the quadratic's terms close together.
	hkSimdFloat32 projFrac; projFrac.setDiv<HK_ACC_MID, HK_DIV_SET_MAX>(offset, a);
	hkVector4f projectedVector; projectedVector.setMul(dir, projFrac);
	hkVector4f cr; cr.setAdd(projectedVector, rayToSphere);
	hkSimdFloat32 c; c.setSub(cr.lengthSquared<3>(), r2);

	hkSimdFloat32 d; d.setMul(-a, c);
	if (d.isLessZero())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 dsqrt = d.sqrt();
	hkSimdFloat32 t0 = -dsqrt + offset;
	hkSimdFloat32 t1 = dsqrt + offset;

	hkVector4fComparison isInside = t0.lessZero();
	hkVector4fComparison isInsideHit; isInsideHit.setAnd(isInside, insideHits);
	hkSimdFloat32 t; t.setSelect(isInsideHit, t1, t0);

	hkSimdFloat32 hitFraction = *hitFractionInOut;
	if (t.isLessZero() | t.isGreaterEqual(a * hitFraction))
	{
		return hkcdRayCastResult::NO_HIT;
	}

	t.setDiv<HK_ACC_MID, HK_DIV_IGNORE>(t, a);
	hkVector4f hitPoint; hitPoint.setAddMul(ray.m_origin, ray.getDirection(), t);
	hkVector4f n; n.setSub(hitPoint, spherePosAndRadius);
	n.normalize<3>();

	*hitFractionInOut = t;
	*normalOut = n;

	int isInsideHitMask = isInsideHit.getMask();
	return hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | (isInsideHitMask & hkcdRayCastResult::INSIDE_HIT));
}

// src: PDB 1.10.155 (function, parameter and local names)
// Q14: forced inline; without it 6447 bytes differ (the function is 6882 bytes)
__forceinline hkcdRayCastResult hkcdRayCastCapsule(const hkcdRay& rayIn, hkVector4fParameter vertex0, hkVector4fParameter vertex1, hkSimdFloat32Parameter radius, hkSimdFloat32* __restrict fractionInOut, hkVector4f* __restrict normalOut, hkcdRayCastCapsuleHitType* __restrict hitTypeOut, hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags)
{
	hkVector4fComparison insideHits; hkcdRayQueryFlags::isFlagSet(flags, hkcdRayQueryFlags::ENABLE_INSIDE_HITS, insideHits);

	hkcdRay ray = rayIn;
	const hkVector4f& dA = ray.getDirection();
	if (dA.equalZero().allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkVector4f dB; dB.setSub(vertex1, vertex0);
	hkSimdFloat32 radiusSq = radius * radius;
	hkSimdFloat32 fraction = *fractionInOut;
	hkVector4fComparison isInverseRay; isInverseRay.set<hkVector4ComparisonMask::MASK_NONE>();
	hkSimdFloat32 invScale = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkVector4fComparison isInsideComparison;
	hkcdRayCastResult success = hkcdRayCastResult::FRONT_FACE_HIT;

	{
		hkSimdFloat32 sToCylDistSq = hkcdPointSegmentDistanceSquared(ray.m_origin, vertex0, vertex1);
		isInsideComparison = sToCylDistSq.less(radiusSq);
		if (isInsideComparison.allAreSet())
		{
			success = hkcdRayCastResult(hkcdRayCastResult::BACK_FACE_HIT | hkcdRayCastResult::INSIDE_HIT);
			if (!insideHits.allAreSet())
			{
				return hkcdRayCastResult::NO_HIT;
			}
			else
			{
				// The ray starts inside: cast a shortened, reversed ray that starts outside the capsule.
				hkVector4f endPoint; endPoint.setAddMul(ray.m_origin, ray.m_direction, *fractionInOut);
				hkSimdFloat32 sToCylDistSq2 = hkcdPointSegmentDistanceSquared(endPoint, vertex0, vertex1);
				isInverseRay.set<hkVector4ComparisonMask::MASK_XYZW>();
				hkSimdFloat32 inRaySize = ray.getDirection().length<3>();
				hkSimdFloat32 invRayMaxSize = dB.length<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_4>() * radius;
				hkSimdFloat32 invRaySize; invRaySize.setMin(invRayMaxSize, inRaySize * (*fractionInOut));
				invScale.setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(invRaySize, inRaySize);

				ray.m_direction.setMul(rayIn.m_direction, invScale);
				ray.m_direction.setNeg<3>(ray.m_direction);
				ray.m_origin.setSub(rayIn.m_origin, ray.m_direction);

				fraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
				if (sToCylDistSq2 < radiusSq)
				{
					return hkcdRayCastResult::NO_HIT;
				}
			}
		}
	}

	hkSimdFloat32 infInfDistSquared;
	hkSimdFloat32 t, u;
	{
		hkcdClosestPointLineLine(ray.m_origin, dA, vertex0, dB, t, u);
		hkVector4f p, q;
		p.setAddMul(ray.m_origin, dA, t);
		q.setAddMul(vertex0, dB, u);
		hkVector4f diff; diff.setSub(p, q);
		infInfDistSquared = diff.lengthSquared<3>();
		if (infInfDistSquared > (radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}
	}

	hkSimdFloat32 axisLength;
	hkVector4f axis;
	hkSimdFloat32 ipT;
	{
		axis = dB;
		{
			hkSimdFloat32 axisLengthSqrd = axis.lengthSquared<3>();
			hkVector4fComparison mask = axisLengthSqrd.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
			axisLength = axis.normalizeWithLength<3, HK_ACC_MID, HK_SQRT_IGNORE>();
			axisLength.zeroIfFalse(mask);
			axis.zeroIfFalse(mask);
		}

		// flatDir is the ray's direction in the plane across the axis; it is zero when the two are parallel.
		hkSimdFloat32 component = dA.dot<3>(axis);
		hkVector4f flatDir; flatDir.setAddMul(dA, axis, -component);
		hkSimdFloat32 flatDirLengthSquared3 = flatDir.lengthSquared<3>();
		hkVector4fComparison mask = flatDirLengthSquared3.equalZero();
		hkSimdFloat32 d = (radius * radius - infInfDistSquared) / flatDirLengthSquared3;
		ipT.setSelect(mask, hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(), t - d.sqrt());
	}

	if (ipT >= fraction)
	{
		return hkcdRayCastResult::NO_HIT;
	}

	hkSimdFloat32 ptHeight;
	hkSimdFloat32 pointAProj = vertex0.dot<3>(axis);
	hkVector4f intersectPt; intersectPt.setAddMul(ray.m_origin, ray.getDirection(), ipT);
	hkSimdFloat32 ptProj = intersectPt.dot<3>(axis);
	ptHeight = ptProj - pointAProj;

	if (ipT.isGreaterEqualZero())
	{
		if (ptHeight.isGreaterZero() && ptHeight.isLess(axisLength))
		{
			hkVector4f projPtOnAxis; projPtOnAxis.setInterpolate(vertex0, vertex1, ptHeight / axisLength);
			hkVector4f normal; normal.setSub(intersectPt, projPtOnAxis);
			normal.normalize<3>();
			*normalOut = normal;

			hkSimdFloat32 invIpT; invIpT.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), ipT);
			invIpT.setMul(invIpT, invScale);
			fractionInOut->setSelect(isInverseRay, invIpT, ipT);
			*hitTypeOut = HK_CD_RAY_CAPSULE_BODY;
			return success;
		}
	}

	{
		hkSimdFloat32 fromLocalProj = ray.m_origin.dot<3>(axis);
		hkSimdFloat32 projParam = fromLocalProj - pointAProj;
		hkVector4f fromPtProjAxis; fromPtProjAxis.setInterpolate(vertex0, vertex1, projParam / axisLength);
		hkVector4f axisToRayStart; axisToRayStart.setSub(ray.m_origin, fromPtProjAxis);
		if (ipT.isLessZero() && axisToRayStart.lengthSquared<3>().isGreater(radius * radius))
		{
			return hkcdRayCastResult::NO_HIT;
		}

		// Only the cap on the side of the intersection point can be hit.
		hkVector4f capEnd;
		hkVector4fComparison mask = ptHeight.lessEqualZero();
		capEnd.setSelect(mask, vertex0, vertex1);
		capEnd.setW(radius);
		if (hkcdRayCastSphere(ray, capEnd, &fraction, normalOut, hkcdRayQueryFlags::NO_FLAGS).isHit())
		{
			hkSimdFloat32 invFraction; invFraction.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), fraction);
			invFraction.setMul(invFraction, invScale);
			fractionInOut->setSelect(isInverseRay, invFraction, fraction);
			*hitTypeOut = mask.anyIsSet() ? HK_CD_RAY_CAPSULE_CAP0 : HK_CD_RAY_CAPSULE_CAP1;
			return success;
		}
		return hkcdRayCastResult::NO_HIT;
	}
}

namespace hkcdGsk
{
	// src: PDB 1.10.155 (struct and members)
	struct LinearCastInput
	{
		LinearCastInput(hkReal convexRadiusA, hkReal convexRadiusB, hkReal eps = 0.001f)
		{
			const hkReal radiusAB = convexRadiusA + convexRadiusB;
			const hkReal tol = radiusAB + eps;
			const hkReal tol2 = tol * tol;
			m_data.set(radiusAB, tol2, 0.0f);
		}

		hkVector4f m_from;
		hkVector4f m_direction;
		hkTransformf m_aTb;
		hkVector4f m_data;
	};

	// src: PDB 1.10.155 (struct and members)
	struct RayCastInput : public LinearCastInput
	{
		RayCastInput(hkReal convexRadiusA, hkReal eps = 0.001f) : LinearCastInput(convexRadiusA, 0.0f, eps)
		{
			m_aTb.setIdentity();
		}
	};

	// src: PDB 1.10.155 (struct and members)
	struct RayCastOutput
	{
		hkVector4f m_normalOut;
		hkSimdFloat32 m_fractionInOut;
	};

	bool rayCast(const hkcdVertex* vertices, int numVertices, const RayCastInput& input, RayCastOutput& output);
}

// src: PDB 1.10.155 (class and members)
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum
	{
		IS_CONVEX_SHAPE = 1,
		IS_CONVEX_POLYTOPE_SHAPE = 2,
		IS_COMPOSITE_SHAPE = 4,
		IS_HEIGHT_FIELD_SHAPE = 8,
		USE_SINGLE_POINT_MANIFOLD = 0x10,
		IS_INTERIOR_TRIANGLE = 0x20,
		SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES = 0x40,
		USE_NORMAL_TO_FIND_SUPPORT_PLANE = 0x80,
		USE_SMALL_FACE_INDICES = 0x100,
		NO_GET_SHAPE_KEYS_ON_SPU = 0x200,
		SHAPE_NOT_SUPPORTED_ON_SPU = 0x400,
		IS_TRIANGLE_OR_QUAD_SHAPE = 0x800,
		IS_QUAD_SHAPE = 0x1000
	};

	virtual ~hknpShape();
	virtual hknpShapeType::Enum getType() const;

	// Q14: the alignment of the shape stands on its first member, as in the shared header; without it 4 bytes differ
	__declspec(align(16)) hkFlags<FlagsEnum, hkUint16> m_flags;

protected:

public:
	hkUint8 m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	hkRefCountedProperties* m_properties;
};

// src: PDB 1.10.155 (class and members)
class hknpConvexShape : public hknpShape
{
public:
	virtual ~hknpConvexShape();
	virtual hknpShapeType::Enum getType() const;

protected:

public:
	hkRelArray<hkcdVertex> m_vertices;
};

// src: PDB 1.10.155 (class and members)
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	// src: PDB 1.10.155 (struct and members)
	struct Face
	{
		hkUint16 m_firstIndex;
		hkUint8 m_numIndices;
		hkUint8 m_minHalfAngle;
	};

	virtual ~hknpConvexPolytopeShape();
	virtual hknpShapeType::Enum getType() const;

protected:

public:
	hkRelArray<hkVector4f> m_planes;
	hkRelArray<Face> m_faces;
	hkRelArray<hkUint8> m_indices;
};

// src: PDB 1.10.155 (class and members)
class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
	// Q14: forced inline; without it 8867 bytes differ (the function is 9406 bytes)
	__forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
	{
		// Q14: no byte of processLeaf needs __restrict on these locals, but without it this helper is 310 bytes, not the 349 of the game's copy
		hkVector4f* __restrict verts = m_vertices.begin();
		hkVector4f* __restrict planes = m_planes.begin();
		hkVector4f normal;
		hkVector4UtilImpl<hkReal>::setNormalOfTriangle(normal, a, b, c);
		const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();
		normal.setXYZ_W(normal, -a.dot<3>(normal));
		normal.mul(invNormalLen);
		verts[0] = a;
		verts[1] = b;
		verts[2] = c;
		verts[3] = a;
		verts[0].setInt24W(0);
		verts[1].setInt24W(1);
		verts[2].setInt24W(2);
		verts[3].setInt24W(0);
		planes[0] = normal;
		planes[1].setNeg<4>(normal);
		planes[2] = normal;
		planes[3] = normal;
	}

};

// src: PDB 1.10.155 (class and members)
template <typename T>
class hknpSparseCompactMap
{
public:
	hkUint32 m_secondaryKeyMask;
	hkUint32 m_sencondaryKeyBits;
	hkArray<hkUint16, hkContainerHeapAllocator> m_primaryKeyToIndex;
	hkArray<T, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

// src: PDB 1.10.155 (class and members)
class hknpCompositeShape : public hknpShape
{
public:
	hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
	hkUint32 m_shapeTagCodecInfo;
};

// src: PDB 1.10.155 (class and members)
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	hknpCompressedMeshShapeData* m_data;
	hkBitField m_quadIsFlat;
	hkBitField m_triangleIsInterior;
	int m_numTriangles;
	int m_numConvexShapes;
};

// src: PDB 1.10.155 (struct and members)
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
	enum Preset { INVALID = 0xffff, PRESET_DEFAULT = 0 };
	hknpMaterialId(Preset preset) { m_value = (hkUint16)preset; }
	// Q14: forced inline; without it 5443 bytes differ (the function is 9617 bytes)
	__forceinline hknpMaterialId() {}
	hknpMaterialId(const hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>(handle) {}
};

// src: PDB 1.10.155 (struct and members)
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
	enum Preset { INVALID = 0x7fffffff, PRESET_WORLD = 0 };
	hknpBodyId() {}
	hknpBodyId(Preset preset) { m_value = (hkUint32)preset; }
	hknpBodyId(const hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>& handle) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(handle) {}
};

// src: PDB 1.10.155 (struct)
struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};

// src: PDB 1.10.155 (struct)
struct hknpBodyQualityId : public hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdBaseDiscriminant> {};

// src: PDB 1.10.155 (struct)
struct hknpCollisionFlags : public hkFlags<void, int> {};

// src: PDB 1.10.155 (class and members)
class hknpBody
{
public:
	enum SpuFlagsEnum { FORCE_NARROW_PHASE_PPU = 1 };

	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	hkUint32 m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	hknpMotionId m_motionId;
	hkUint32 m_broadPhaseId;
	hknpMaterialId m_materialId;
	hknpBodyQualityId m_qualityId;
	hkUint8 m_timAngle;
	hkUint16 m_maxTimDistance;
	hkUint16 m_maxContactDistance;
	hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
	hkHalf m_radiusOfComCenteredBoundingSphere;
	hkFlags<SpuFlagsEnum, hkUint8> m_spuFlags;
	hkUint8 m_shapeSizeDiv16;
	hkPackedUnitVector<4> m_motionToBodyRotation;
	hkUint64 m_userData;
};

// src: PDB 1.10.155 (struct and members)
struct hknpQueryFilterData
{
	hknpQueryFilterData()
	{
		m_materialId = hknpMaterialId::invalid();
		m_collisionFilterInfo = 0;
		m_userData = 0;
	}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeKeyPath
{
	hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
	{
		const int size = m_size + sizeInBits;
		hkUint32 maskedOldKey = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
		hkUint32 shiftedSubkey = ((subkey + 1) << (8 * sizeof(hkUint32) - size)) - 1;
		return shiftedSubkey | maskedOldKey;
	}

	hkUint32 m_key;
	int m_size;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeKeyMask : public hkBaseObject
{
	virtual void setShapeKeyEnabled(hkUint32 key, bool enabled) = 0;
	virtual bool commitChanges() = 0;
	virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
	virtual int calcSize() const = 0;
};

// src: PDB 1.10.155 (struct and members)
struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<hkReal> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

// src: PDB 1.10.155 (class and members)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
	enum Type { TYPE_NULL = 0, TYPE_MATERIAL_PALETTE = 1, TYPE_UFM = 2, TYPE_USER = 3 };

	virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* shape, hknpQueryFilterData* filterData) const;
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData) const = 0;

	hkEnum<Type, hkUint8> m_type;
};

// src: PDB 1.10.155 (class and members)
class hknpCollisionFilter : public hkReferencedObject
{
public:
	enum Type { TYPE_UNKNOWN = 0, TYPE_CONSTRAINT = 1, TYPE_GROUP = 2, TYPE_PAIR = 3, TYPE_USER = 4 };

	// src: PDB 1.10.155 (struct and members)
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		const hknpBody* m_body;
		const hknpShape* m_rootShape;
		const hknpShape* m_parentShape;
		hkUint32 m_shapeKey;
		const hknpShape* m_shape;
	};

	virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hkUint8 layer) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& filterData, const hknpBody& body) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const = 0;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;

	hkEnum<Type, hkUint8> m_type;
};

// src: PDB 1.10.155 (class and members)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual ~hknpCollisionQueryCollector();
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& hit) = 0;
	virtual bool hasHit() const = 0;
	virtual int getNumHits() const = 0;
	virtual const hknpCollisionResult* getHits() const = 0;

	const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (struct and members)
struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	hkUint32 m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (struct and members)
struct hknpCollisionQuery
{
	hkPadSpu<hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkUint8 m_levelOfDetail;
};

// src: PDB 1.10.155 (struct and members)
struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;
	hkFlags<hkcdRayQueryFlags::Enum, hkUint32> m_flags;
};

// src: PDB 1.10.155 (struct and members)
struct hknpCollisionResult
{
	// src: PDB 1.10.155 (struct and members)
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hkUint32> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	// Q14: forced inline; without it 4826 bytes differ (the function is 9488 bytes)
	__forceinline hknpCollisionResult() { clear(); }
	// Q14: forced inline; without it 4826 bytes differ (the function is 9488 bytes)
	__forceinline void clear()
	{
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

namespace hkcdStaticTree
{
	// src: PDB 1.10.155 (struct and members)
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parentAabb, const Codec3Axis& codec, hkAabb& aabbOut);

		hkUint8 m_xyz[3];
	};

	// src: PDB 1.10.155 (struct and members)
	struct Codec3Axis4 : public Codec3Axis
	{
		hkBool32 isInternal() const { return m_data & 1; }
		int getData() const { return m_data >> 1; }
		int getDelta() const { return m_data & 0xfe; }

		hkUint8 m_data;
	};

	// src: PDB 1.10.155 (struct and members)
	struct Codec3Axis5 : public Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
	};

	// src: PDB 1.10.155 (class and members)
	template <typename NODE>
	class DynamicStorage
	{
	public:
		const NODE* getNode(int index, bool) const { return &m_nodes[index]; }

		hkArray<NODE, hkContainerHeapAllocator> m_nodes;
	};

	// src: PDB 1.10.155 (class)
	class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};

	// src: PDB 1.10.155 (class)
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	// src: PDB 1.10.155 (class and members)
	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		// src: PDB 1.10.155 (struct and members)
		struct Slot
		{
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// src: PDB 1.10.155 (struct and member)
		struct NodeContext : public Slot
		{
			const Codec3Axis4* operator->() const { return m_node; }

			const Codec3Axis4* m_node;
		};

		// Q14: forced inline; without it 11 bytes differ (the function is 11 bytes)
		template <typename QUERY>
		__forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const { q.processLeaf(leaf); }

		int findLeafByValue(int value) const
		{
			for (int i = 0; i < this->m_nodes.getSize(); ++i)
			{
				if (!this->m_nodes[i].isInternal())
				{
					if (value == this->m_nodes[i].getData())
					{
						return i;
					}
				}
			}
			return -1;
		}
		void getDomain(hkAabb& aabb) const { aabb = m_domain; }

		void getNodeAabb(int node, hkAabb& aabb) const
		{
			hkAabb currentAabb;
			int currentNode = 0;
			getDomain(currentAabb);
			while (currentNode != node)
			{
				hkAabb childAabb;
				const int childrenIndex[2] = { currentNode + 1, currentNode + this->getNode(currentNode, true)->getDelta() };
				Codec3Axis::unpack(currentAabb, *this->getNode(childrenIndex[node >= childrenIndex[1]], true), childAabb);
				currentNode = childrenIndex[node >= childrenIndex[1]];
				currentAabb = childAabb;
			}
			aabb = currentAabb;
		}

		hkAabb m_domain;
	};
}

// src: PDB 1.10.155 (struct and members)
struct hknpCompressedMeshShapeTreeDataRunData
{
	operator hkUint16() const { return m_data; }

	hkUint16 m_data;
};

// The steps of one vertex code unit, for the 11/11/10 and the 5/5/6 bit codes, loaded as whole vectors.
// Q14: aligned as the game's data is; without it 537 and 306 bytes differ
extern __declspec(align(16)) hkReal hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint[4];
extern __declspec(align(16)) hkReal hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort[4];

// src: PDB 1.10.155 (struct and members)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	enum CompressionMode
	{
		CM_GLOBAL = 0,
		CM_LOCAL_4 = 1,
		CM_LOCAL_2 = 2,
		CM_AUTO = 3
	};

	// src: PDB 1.10.155 (struct and members)
	struct CodecParameters
	{
		CodecParameters() { m_origin.setZero(); m_scale.setZero(); }
		void load(const hkReal data[6])
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(data);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(data + 3);
			m_scale.zeroComponent<3>();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	// src: PDB 1.10.155 (struct and members)
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum { BITS_Z = 8 * sizeof(T) - BITS_X - BITS_Y };

		static void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			const hkReal* invBitScalesBuffer = sizeof(T) == sizeof(hkUint16) ? hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort : hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint;
			hkVector4f invBitScales = *(hkVector4f*)&invBitScalesBuffer[0];
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			config.m_scale.mul(invBitScales);
		}

		static void decode(const CodecParameters& config, const T& vertex, hkVector4f& output)
		{
			// Q14: the masks are loaded as whole vectors; without the alignment 4, 34 and 39 bytes differ
			static __declspec(align(16)) const hkUint32 maskX[4] = { (1 << BITS_X) - 1, 0, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskY[4] = { 0, (1 << BITS_Y) - 1, 0, 0 };
			static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, (1 << BITS_Z) - 1, 0 };

			hkVector4f rv;
			if (sizeof(T) == sizeof(hkUint32))
			{
				hkIntVector a; a.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<22>(a); z.setBroadcast<0>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight32<11>(a); y.setBroadcast<0>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(a, reinterpret_cast<const hkIntVector&>(maskX));
				hkIntVector iv;
				iv.setOr(x, z); iv.setOr(iv, y);
				iv.convertS32ToF32(rv);
			}
			else if (sizeof(T) == sizeof(hkUint64))
			{
				hkIntVector a; a.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector y; y.setShiftRight128<2>(a); y.setShiftRight32<5>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector z; z.setShiftRight32<10>(a); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector x; x.setAnd(a, reinterpret_cast<const hkIntVector&>(maskX));
				hkIntVector iv;
				iv.setOr(x, z); iv.setOr(iv, y);
				iv.convertS32ToF32(rv);
			}
			else if (sizeof(T) == sizeof(hkUint16))
			{
				hkIntVector iv;
				iv.set(int(vertex & ((1 << BITS_X) - 1)), int((vertex >> BITS_X) & ((1 << BITS_Y) - 1)), int((vertex >> (BITS_X + BITS_Y)) & ((1 << BITS_Z) - 1)), 0);
				iv.convertS32ToF32(rv);
			}
			output.setAddMul(config.m_origin, rv, config.m_scale);
		}
	};

	// src: PDB 1.10.155 (struct and members)
	template <typename RUN_DATA>
	struct PrimitiveDataRunBase
	{
		const RUN_DATA& getValue() const { return m_value; }
		int getIndex() const { return m_index; }
		int getCount() const { return m_count; }

		RUN_DATA m_value;
		hkUint8 m_index;
		hkUint8 m_count;
	};

	// src: PDB 1.10.155 (struct and members)
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		// src: PDB 1.10.155 (struct and members)
		struct SharedVertices
		{
			hkUint32 m_data;
		};

		// src: PDB 1.10.155 (struct and members)
		struct Primitives
		{
			hkUint32 getFirst() const { return m_data >> 8; }

			hkUint32 m_data;
		};

		// src: PDB 1.10.155 (struct and members)
		struct DataRuns
		{
			hkUint32 getFirst() const { return m_data >> 8; }
			hkUint32 getCount() const { return m_data & 0xff; }

			hkUint32 m_data;
		};

		hkReal m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	// src: PDB 1.10.155 (struct and members)
	struct Primitive
	{
		enum Type
		{
			INVALID = 0,
			TRIANGLE = 1,
			QUAD = 2,
			CUSTOM = 3,
			NUM_TYPES = 4
		};

		static Type getType(int a, int b, int c, int d)
		{
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}
		Type getType() const { return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]); }

		hkUint8 m_indices[4];
	};

	template <typename T, typename STORAGE>
	static int fetchIndex(int i)
	{
		const int count = sizeof(STORAGE) / sizeof(T);
		return (i & ~(count - 1)) + (count - 1) - (i & (count - 1));
	}

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

// src: PDB 1.10.155 (struct)
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};

// src: PDB 1.10.155 (struct)
template <typename PACKED, typename SHARED, int BITS_PACKED, int BITS_SHARED>
struct hkcdStaticMeshTreeCommonConfig
{
	typedef PACKED PackedVertex;
	typedef SHARED SharedVertex;
	typedef hkcdStaticMeshTreeBase::VertexCODEC<PACKED, BITS_PACKED, BITS_PACKED> PackedVertexCodec;
	typedef hkcdStaticMeshTreeBase::VertexCODEC<SHARED, BITS_SHARED, BITS_SHARED> SharedVertexCodec;
};

// src: PDB 1.10.155 (struct and members)
template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	typedef typename CONFIG::PackedVertex PackedVertex;
	typedef typename CONFIG::SharedVertex SharedVertex;

	// src: PDB 1.10.155 (struct and members)
	struct Decoder
	{
		// Q14: forced inline; without it 8427 bytes differ (the function is 8956 bytes)
		__forceinline void decodeVertex(int localIndex, hkVector4f& vertexOut) const
		{
			if (localIndex >= m_firstSharedIndex)
			{
				CONFIG::SharedVertexCodec::decode(m_sharedParms, m_sharedVertices[m_sharedVerticesIndex[localIndex]], vertexOut);
			}
			else
			{
				CONFIG::PackedVertexCodec::decode(m_packedParms, m_packedVertices[localIndex], vertexOut);
			}
		}

		// Q14: forced inline; without it 8260 bytes differ (the function is 8858 bytes)
		__forceinline int decodePrimitive(int localIndex, hkVector4f* __restrict verticesOut) const
		{
			const Primitive& primitive = *getPrimitive(localIndex);
			decodeVertex(primitive.m_indices[0], verticesOut[0]);
			decodeVertex(primitive.m_indices[1], verticesOut[1]);
			decodeVertex(primitive.m_indices[2], verticesOut[2]);
			decodeVertex(primitive.m_indices[3], verticesOut[3]);
			return primitive.m_indices[2] != primitive.m_indices[3] ? 2 : 1;
		}

		const Primitive* getPrimitive(int localIndex) const { return &m_primitives[localIndex]; }
		typename Primitive::Type getPrimitiveType(int localIndex) const { return getPrimitive(localIndex)->getType(); }
		hkUint32 getPrimitiveKey(int localIndex, int triangle) const
		{
			return (hkUint32(m_sectionIndex) << 8) | (localIndex << 1) | triangle;
		}

		int getCustomPrimitiveType(int localIndex) const { return m_sharedVerticesIndex[getPrimitive(localIndex)->m_indices[0]] & 0xf; }
		CompressionMode getCustomPrimitiveCompressionMode(int localIndex) const { return CompressionMode((m_sharedVerticesIndex[getPrimitive(localIndex)->m_indices[0]] >> 4) & 3); }
		int getCustomPrimitiveNumTags(int localIndex) const { return (m_sharedVerticesIndex[getPrimitive(localIndex)->m_indices[0]] >> 6) & 3; }
		int getCustomPrimitiveNumVertices(int localIndex) const { return m_sharedVerticesIndex[getPrimitive(localIndex)->m_indices[0]] >> 8; }

		template <typename T>
		const T& getCustomPrimitiveTag(int localIndex, int tagIndex) const
		{
			return reinterpret_cast<const T&>(m_sharedVerticesIndex[getPrimitive(localIndex)->m_indices[0] + 2 + tagIndex]);
		}

		// Q14: forced inline; without it 8030 bytes differ (the function is 8612 bytes)
		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkVector4f* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(parms, inputs[fetchIndex<T, SharedVertex>(i)], verticesOut[i]);
				CODEC::decode(parms, inputs[fetchIndex<T, SharedVertex>(i + 1)], verticesOut[i + 1]);
			}
			for (; i < numVertices; ++i)
			{
				CODEC::decode(parms, inputs[fetchIndex<T, SharedVertex>(i)], verticesOut[i]);
			}
		}

		// Q14: forced inline; without it 7641 bytes differ (the function is 8144 bytes)
		__forceinline int getCustomPrimitiveVertices(int localIndex, const hkAabb& aabb, hkVector4f* __restrict verticesOut, int maxVertices) const
		{
			const int numVertices = hkMath::min2(getCustomPrimitiveNumVertices(localIndex), maxVertices);
			const hkUint16 firstShared = m_sharedVerticesIndex[getPrimitive(localIndex)->m_indices[0] + 1];
			switch (getCustomPrimitiveCompressionMode(localIndex))
			{
			case CM_GLOBAL:
				decompressCustomPrimitiveVertices<VertexCODEC<hkUint64, 21, 21>, hkUint64>(m_sharedParms, numVertices, m_sharedVertices + firstShared, verticesOut);
				break;
			case CM_LOCAL_4:
				{
					CodecParameters codecParameters;
					VertexCODEC<hkUint32, 11, 11>::setupParameters(aabb, codecParameters);
					decompressCustomPrimitiveVertices<VertexCODEC<hkUint32, 11, 11>, hkUint32>(codecParameters, numVertices, reinterpret_cast<const hkUint32*>(m_sharedVertices + firstShared), verticesOut);
				}
				break;
			case CM_LOCAL_2:
				{
					CodecParameters codecParameters;
					VertexCODEC<hkUint16, 5, 5>::setupParameters(aabb, codecParameters);
					decompressCustomPrimitiveVertices<VertexCODEC<hkUint16, 5, 5>, hkUint16>(codecParameters, numVertices, reinterpret_cast<const hkUint16*>(m_sharedVertices + firstShared), verticesOut);
				}
				break;
			default:
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Compression method #" << getCustomPrimitiveCompressionMode(localIndex) << " not implemented";
					if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 0x1f3))
					{
						__debugbreak();
					}
				}
			}
			return numVertices;
		}

		// Q14: forced inline; without it 8962 bytes differ (the function is 9511 bytes)
		__forceinline hknpCompressedMeshShapeTreeDataRunData getPrimitiveData(int localIndex) const
		{
			const DATARUN* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRunData* data = 0;
			int searchBounds[2] = { 0, int(m_section->m_dataRuns.getCount()) - 1 };
			for (;;)
			{
				const int count = searchBounds[1] - searchBounds[0] + 1;
				if (count > 4)
				{
					const int midPoint = (searchBounds[0] + searchBounds[1]) >> 1;
					const int delta = localIndex - runs[midPoint].getIndex();
					if (delta >= 0)
					{
						if (delta < runs[midPoint].getCount())
						{
							data = &runs[midPoint].getValue();
							break;
						}
						searchBounds[0] = midPoint + 1;
					}
					else
					{
						searchBounds[1] = midPoint;
					}
				}
				else
				{
					runs += searchBounds[0];
					for (int i = 0; i < count; ++i, ++runs)
					{
						const int delta = localIndex - runs->getIndex();
						if (delta >= 0 && delta < runs->getCount())
						{
							data = &runs->getValue();
							break;
						}
					}
					break;
				}
			}
			return *data;
		}

		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const PackedVertex* m_packedVertices;
		const SharedVertex* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATARUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
	};

	// src: PDB 1.10.155 (struct and member)
	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<PackedVertex, hkContainerHeapAllocator> m_packedVertices;
	hkArray<SharedVertex, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DATARUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

// src: PDB 1.10.155 (struct)
struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

// src: PDB 1.10.155 (struct and members)
struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape
{
	enum CustomPrimitiveType
	{
		CUSTOM_PRIMITIVE_SPHERE = 0,
		CUSTOM_PRIMITIVE_CAPSULE = 1,
		CUSTOM_PRIMITIVE_CONVEX = 2,
		NUM_CUSTOM_PRIMITIVE_TYPES = 3
	};

	// src: PDB 1.10.155 (union and members)
	union F32I32
	{
		hkReal m_f32;
		int m_i32;
	};

	static hkReal decode16(const hkInt16& valueI16)
	{
		F32I32 value;
		value.m_i32 = int(valueI16) << 16;
		return value.m_f32;
	}

	// src: PDB 1.10.155 (struct and members)
	struct KeyMask : public hknpShapeKeyMask
	{
		const hknpCompressedMeshShape* m_shape;
		hkArray<hkUint32, hkContainerHeapAllocator> m_filter;
	};

	// src: PDB 1.10.155 (struct and members)
	struct BaseUnaryQuery : public hknpCompressedMeshShapeTree::BaseUnaryQuery
	{
		bool filterPrimitiveKey(const hknpShapeKeyMask* mask, hkUint32 key) const
		{
			return !mask || mask->isShapeKeyEnabled(key << m_bitsShift);
		}

		int m_bitsShift;
		const KeyMask* m_mask;
	};

	// src: PDB 1.10.155 (struct and members)
	struct RayCastQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpRayCastQuery* m_query;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hknpCollisionQueryCollector* m_collector;
		hkFlags<hkcdRayQueryFlags::Enum, hkUint32> m_queryFlags;

		hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }
	};

	// src: PDB 1.10.155 (struct)
	template <int MODE>
	struct RayCastQuery : public RayCastQueryBase
	{
		// Q14: forced inline; without it 28 bytes differ (the function is 28 bytes)
		__forceinline hkUint32 processLeaf(int primitiveIndex, const hkAabb& leafAabb, const hkcdRay&)
		{
			const hkcdStaticMeshTreeBase::Primitive::Type pType = m_decoder.getPrimitiveType(primitiveIndex);
			if (pType == hkcdStaticMeshTreeBase::Primitive::INVALID)
			{
				return 1;
			}

			hkVector4f quadVertices[4];
			hkVector4f normal; normal.setZero();

			int numTriangles = 1;
			for (int i = 0; i < numTriangles; ++i)
			{
				const hknpShape* targetShape = 0;
				hkcdRayCastResult hitResult = hkcdRayCastResult::NO_HIT;
				hkSimdFloat32 fraction = getFraction();

				if (pType != hkcdStaticMeshTreeBase::Primitive::CUSTOM)
				{
					if (i == 0)
					{
						numTriangles = pType;
						m_decoder.decodePrimitive(primitiveIndex, quadVertices);
					}

					hitResult = hkcdRayCastTriangle::_rayTriangleImpl<true, true, true>(m_query->m_ray, quadVertices[0], quadVertices[i + 1], quadVertices[i + 2], m_queryFlags, fraction, normal);
					if (!hitResult.isHit())
					{
						continue;
					}
					targetShape = m_queryContext->m_targetTriangle;
				}

				const hkUint32 primitiveKey = m_decoder.getPrimitiveKey(primitiveIndex, i);
				if (!filterPrimitiveKey(m_targetShapeInfo->m_shapeKeyMask, primitiveKey))
				{
					continue;
				}

				const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(primitiveKey, m_decoder.m_mesh->m_bitsPerKey);
				hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;

				if (m_queryContext->m_shapeTagCodec)
				{
					const hkUint16 shapeTag = m_decoder.getPrimitiveData(primitiveIndex);
					if (pType != hkcdStaticMeshTreeBase::Primitive::CUSTOM)
					{
						hknpTriangleShape* targetTriangle = m_queryContext->m_targetTriangle;
						targetTriangle->_setVertices(quadVertices[0], quadVertices[i + 1], quadVertices[i + 2]);
						targetTriangle->m_convexRadius = m_targetShape->m_convexRadius;
					}

					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_targetShape, shapeKey, targetShape, &targetChildShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput shapeFilterInputA;
						shapeFilterInputA.m_filterData = m_query->m_filterData;
						shapeFilterInputA.m_body = 0;
						shapeFilterInputA.m_rootShape = 0;
						shapeFilterInputA.m_parentShape = 0;
						shapeFilterInputA.m_shapeKey = 0xffffffff;
						shapeFilterInputA.m_shape = 0;

						hknpCollisionFilter::FilterInput shapeFilterInputB;
						shapeFilterInputB.m_filterData = targetChildShapeFilterData;
						shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
						shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
						shapeFilterInputB.m_parentShape = m_targetShape;
						shapeFilterInputB.m_shapeKey = shapeKey;
						shapeFilterInputB.m_shape = targetShape;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA, shapeFilterInputB))
						{
							continue;
						}
					}
				}

				if (pType == hkcdStaticMeshTreeBase::Primitive::CUSTOM)
				{
					hkcdVertex vertices[112];
					hkReal convexRadius;
					const int numTags = m_decoder.getCustomPrimitiveNumTags(primitiveIndex);
					if (numTags > 0)
					{
						convexRadius = decode16(m_decoder.template getCustomPrimitiveTag<hkInt16>(primitiveIndex, 0));
					}
					else
					{
						convexRadius = m_targetShape->m_convexRadius;
					}

					const int numVertices = m_decoder.getCustomPrimitiveVertices(primitiveIndex, leafAabb, vertices, 112);

					const CustomPrimitiveType customType = CustomPrimitiveType(m_decoder.getCustomPrimitiveType(primitiveIndex));
					switch (customType)
					{
					case CUSTOM_PRIMITIVE_SPHERE:
						{
							hkVector4f sphere = vertices[0]; sphere.setW(hkSimdFloat32::fromFloat(convexRadius));
							hitResult = hkcdRayCastSphere(m_query->m_ray, sphere, &fraction, &normal, m_queryFlags);
							if (!hitResult.isHit())
							{
								return 1;
							}
						}
						break;
					case CUSTOM_PRIMITIVE_CAPSULE:
						{
							hkcdRayCastCapsuleHitType hitType;
							const hkSimdFloat32 radius = hkSimdFloat32::fromFloat(convexRadius);
							hitResult = hkcdRayCastCapsule(m_query->m_ray, vertices[0], vertices[1], radius, &fraction, &normal, &hitType, m_queryFlags);
							if (!hitResult.isHit())
							{
								return 1;
							}
						}
						break;
					case CUSTOM_PRIMITIVE_CONVEX:
						{
							for (int j = 0; j < numVertices; ++j)
							{
								vertices[j].setInt24W(j);
							}
							for (int j = numVertices; j & 3; ++j)
							{
								vertices[j] = vertices[j - 1];
							}

							hkcdGsk::RayCastInput input(convexRadius);
							input.m_from = m_query->m_ray.m_origin;
							input.m_direction.setMul(m_query->m_ray.getDirection(), fraction);
							hkcdGsk::RayCastOutput output;
							output.m_fractionInOut = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
							const bool isHit = hkcdGsk::rayCast(vertices, numVertices, input, output);
							if (isHit)
							{
								hitResult = hkcdRayCastResult::FRONT_FACE_HIT;
								normal = output.m_normalOut;
								fraction.mul(output.m_fractionInOut);
							}
							else
							{
								return 1;
							}
						}
						break;
					default:
						return 1;
					}
				}

				if (fraction.isLessEqual(getFraction()))
				{
					normal.normalize<3, HK_ACC_MID, HK_SQRT_IGNORE>();
					hkVector4f position; position.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.getDirection(), fraction);

					hknpCollisionResult result;
					result.m_queryType = hknpCollisionQueryType::RAY_CAST;
					result.m_normal._setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
					result.m_position._setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
					result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
					result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
					result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;
					result.m_hitBodyInfo.m_bodyId = m_targetShapeInfo->m_body ? m_targetShapeInfo->m_body->m_id : hknpBodyId(hknpBodyId::INVALID);
					result.m_hitBodyInfo.m_shapeKey = shapeKey;
					result.m_hitBodyInfo.m_shapeMaterialId = targetChildShapeFilterData.m_materialId;
					result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
					result.m_hitBodyInfo.m_shapeUserData = targetChildShapeFilterData.m_userData;
					result.m_hitResult = hitResult.m_value;
					fraction.store<1>(&result.m_fraction.ref());
					m_collector->addHit(result);
				}
			}
			// Mode 1 only asks whether anything is hit: it stops the walk at the first hit.
			if (MODE == 1)
			{
				return m_collector->getNumHits() == 0;
			}
			return 1;
		}

		// Q14: forced inline; without it 15 bytes differ (the function is 15 bytes)
		__forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, const hkcdRay& ray)
		{
			return processLeaf(leaf->getData(), leaf.m_aabb, ray);
		}
	};
};

// src: PDB 1.10.155 (class and members)
template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	T* m_localMemory;
	int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks
{
	// src: PDB 1.10.155 (struct and member)
	template <int SIZE, typename SLOT>
	struct Dynamic
	{
		hkLocalArray<SLOT> m_stack;
	};
}

// src: PDB 1.10.155 (struct)
template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
	// src: PDB 1.10.155 (struct and member)
	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
	};

	// src: PDB 1.10.155 (struct and members)
	template <typename QUERY>
	struct RayCastWrapperExternal : public BaseWrapper<QUERY>
	{
		// Q14: forced inline; without it 11 bytes differ (the function is 11 bytes)
		template <typename CONTEXT>
		__forceinline void processLeaf(const CONTEXT& leaf) const
		{
			this->m_query.processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		int m_selectResult;
	};

	// src: PDB 1.10.155 (struct)
	template <typename QUERIES, int UNARY_FLAGS>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_TYPE, typename QUERY>
		static void processLeaf(const TREE& tree, STACK_TYPE&, QUERY& query, const typename TREE::NodeContext& context)
		{
			tree.processLeaf(query, context);
		}
	};
};

// src: PC_PDB_2019 0x1415af350
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::UnaryTrampoline<
	hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>, 0>::processLeaf<
	hkcdStaticMeshTreeBase::Section,
	hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot>,
	hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0> > >(
	const hkcdStaticMeshTreeBase::Section& tree,
	hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot>&,
	hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0> >& query,
	const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& context);
