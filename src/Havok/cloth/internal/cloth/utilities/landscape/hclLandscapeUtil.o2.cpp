// Functions of Havok/cloth/internal/cloth/utilities/landscape/hclLandscapeUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// @f4 0x141fba850  Havok/cloth/internal/cloth/utilities/landscape/hcllandscapeutilcollidewithconvex.cxx:23
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collideParticlesAndConvex_hclConvexGeometryShape {
// src: PC_PDB_2019 0x141fba850
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape
{
public:
	struct hclShapeBufferStorage
	{
		__declspec(align(16)) hkUint8 m_buffer[512];
	};
};

class hclCollisionConvexes
{
public:
	struct Convex
	{
		const hclShape* m_convex;
		hkTransformf m_transform;
		hkAabb m_aabb;
	};
};

class hclConvexGeometryShape : public hclShape
{
public:
	hclConvexGeometryShape* createTransformedShape(const hkTransformf& transform, hclShape::hclShapeBufferStorage& buffer) const;
	void getClosestPoint(const hkVector4f& position, const hkSimdFloat32& tolerance, unsigned short particleIndex, hkVector4f& closestPoint, hkVector4f& normal, hkSimdFloat32& distance) const;
	void getClosestPoint4(const hkVector4f* const positions, const hkVector4f& tolerance, const unsigned short* const particleIndices, hkVector4f* const closestPoints, hkVector4f* const normals, hkVector4f& distances) const
	{
		hkSimdFloat32 d0, d1, d2, d3;
		getClosestPoint(positions[0], tolerance.getComponent<0>(), particleIndices[0], closestPoints[0], normals[0], d0);
		getClosestPoint(positions[1], tolerance.getComponent<1>(), particleIndices[1], closestPoints[1], normals[1], d1);
		getClosestPoint(positions[2], tolerance.getComponent<2>(), particleIndices[2], closestPoints[2], normals[2], d2);
		getClosestPoint(positions[3], tolerance.getComponent<3>(), particleIndices[3], closestPoints[3], normals[3], d3);
		distances.set(d0, d1, d2, d3);
	}
};

// game's Havok hkMath::fastExp: clamps at -87 (about ln FLT_MIN) and pre-combines the constants; kit prelude text differs
static inline hkFloat32 fastExp(hkFloat32 x)
{
	const hkFloat32 clamped = hkMath::max2(-87.0f, x);
	union { float f; int i; } u;
	u.i = (int)(12102203*clamped + (1065353216 - 545947));
	return u.f;
}

template <typename SHAPE>
void collideParticlesAndConvex(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions, int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex, const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes)
{
	hkSimdReal factor; factor.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(-hkSimdReal::getConstant<HK_QUADREAL_2>(), radius * radius + hkSimdReal(1e-4f));

	hclShape::hclShapeBufferStorage buffer;
	const SHAPE* shape = static_cast<const SHAPE*>(convex->m_convex)->createTransformedShape(convex->m_transform, buffer);

	hkMxSinglef<4> zero; zero.setZero();

	const int numSimdParticles = numActiveParticles - (numActiveParticles % 4);
	for (int i = 0; i < numSimdParticles; i += 4)
	{
		hkMxVectorf<4> normals;
		hkUint16 particleIndex[4];
		particleIndex[0] = particleAabbs[i + 0].m_key;
		particleIndex[1] = particleAabbs[i + 1].m_key;
		particleIndex[2] = particleAabbs[i + 2].m_key;
		particleIndex[3] = particleAabbs[i + 3].m_key;

		hkMxVectorf<4> curs; curs.gather<sizeof(hkVector4f)>(particlePositions, particleIndex);
		curs.setW(zero);

		hkVector4f dists;
		hkMxVectorf<4> poss = curs;
		normals.setZero();

		hkVector4f tolerance; tolerance.setAll(collisionTolerance);
		shape->getClosestPoint4(curs.m_vec.v, tolerance, particleIndex, poss.m_vec.v, normals.m_vec.v, dists);

		dists.mul(dists);
		dists.mul(factor);

		hkMxRealf<4> weights;
		weights.m_real.r[0] = hkSimdReal::fromFloat(fastExp(dists.getComponent<0>().getReal()));
		weights.m_real.r[1] = hkSimdReal::fromFloat(fastExp(dists.getComponent<1>().getReal()));
		weights.m_real.r[2] = hkSimdReal::fromFloat(fastExp(dists.getComponent<2>().getReal()));
		weights.m_real.r[3] = hkSimdReal::fromFloat(fastExp(dists.getComponent<3>().getReal()));

		hkMxVectorf<4> diffs; diffs.setSub(poss, curs);
		hkVector4f dots; hkVector4fUtil::dot3_4vs4(normals.m_vec.v[0], diffs.m_vec.v[0], normals.m_vec.v[1], diffs.m_vec.v[1], normals.m_vec.v[2], diffs.m_vec.v[2], normals.m_vec.v[3], diffs.m_vec.v[3], dots);
		normals.setW(hkMxRealf<4>(dots));
		normals.mul(weights);

		contactPlanes[particleIndex[0]].add(normals.m_vec.v[0]);
		contactPlanes[particleIndex[1]].add(normals.m_vec.v[1]);
		contactPlanes[particleIndex[2]].add(normals.m_vec.v[2]);
		contactPlanes[particleIndex[3]].add(normals.m_vec.v[3]);
	}

	for (int i = numSimdParticles; i < numActiveParticles; i++)
	{
		const hkUint16 index = particleAabbs[i].m_key;
		const hkVector4f& particlePos = particlePositions[index];
		hkVector4f cur; cur.setXYZ_0(particlePos);
		hkVector4f normal; normal.setZero();
		hkSimdReal dist;
		hkVector4f pos = cur;
		shape->getClosestPoint(cur, collisionTolerance, index, pos, normal, dist);

		dist = dist * dist * factor;
		hkVector4f diff; diff.setSub(pos, cur);
		hkVector4f contactPlane; contactPlane.setXYZ_W(normal, diff.dot<3>(normal));
		contactPlane.mul(hkSimdReal(fastExp(dist.getReal())));
		contactPlanes[index].add(contactPlane);
	}
}

template void collideParticlesAndConvex<hclConvexGeometryShape>(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions, int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex, const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes);
}   // namespace ns_collideParticlesAndConvex_hclConvexGeometryShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fbb5b0  Havok/cloth/internal/cloth/utilities/landscape/hcllandscapeutilcollidewithconvex.cxx:23
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collideParticlesAndConvex_hclConvexPlanesShape {
// src: PC_PDB_2019 0x141fbb5b0
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape
{
public:
	struct hclShapeBufferStorage
	{
		__declspec(align(16)) hkUint8 m_buffer[512];
	};
};

class hclCollisionConvexes
{
public:
	struct Convex
	{
		const hclShape* m_convex;
		hkTransformf m_transform;
		hkAabb m_aabb;
	};
};

class hclConvexPlanesShape : public hclShape
{
public:
	hclConvexPlanesShape* createTransformedShape(const hkTransformf& transform, hclShape::hclShapeBufferStorage& buffer) const;
	void getClosestPoint(const hkVector4f& position, const hkSimdFloat32& tolerance, unsigned short particleIndex, hkVector4f& closestPoint, hkVector4f& normal, hkSimdFloat32& distance) const;
	void getClosestPoint4(const hkVector4f* const positions, const hkVector4f& tolerance, const unsigned short* const particleIndices, hkVector4f* const closestPoints, hkVector4f* const normals, hkVector4f& distances) const
	{
		hkSimdFloat32 d0, d1, d2, d3;
		getClosestPoint(positions[0], tolerance.getComponent<0>(), particleIndices[0], closestPoints[0], normals[0], d0);
		getClosestPoint(positions[1], tolerance.getComponent<1>(), particleIndices[1], closestPoints[1], normals[1], d1);
		getClosestPoint(positions[2], tolerance.getComponent<2>(), particleIndices[2], closestPoints[2], normals[2], d2);
		getClosestPoint(positions[3], tolerance.getComponent<3>(), particleIndices[3], closestPoints[3], normals[3], d3);
		distances.set(d0, d1, d2, d3);
	}
};

// game's Havok hkMath::fastExp: clamps at -87 (about ln FLT_MIN) and pre-combines the constants; kit prelude text differs
static inline hkFloat32 fastExp(hkFloat32 x)
{
	const hkFloat32 clamped = hkMath::max2(-87.0f, x);
	union { float f; int i; } u;
	u.i = (int)(12102203*clamped + (1065353216 - 545947));
	return u.f;
}

template <typename SHAPE>
void collideParticlesAndConvex(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions, int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex, const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes)
{
	hkSimdReal factor; factor.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(-hkSimdReal::getConstant<HK_QUADREAL_2>(), radius * radius + hkSimdReal(1e-4f));

	hclShape::hclShapeBufferStorage buffer;
	const SHAPE* shape = static_cast<const SHAPE*>(convex->m_convex)->createTransformedShape(convex->m_transform, buffer);

	hkMxSinglef<4> zero; zero.setZero();

	const int numSimdParticles = numActiveParticles - (numActiveParticles % 4);
	for (int i = 0; i < numSimdParticles; i += 4)
	{
		hkMxVectorf<4> normals;
		hkUint16 particleIndex[4];
		particleIndex[0] = particleAabbs[i + 0].m_key;
		particleIndex[1] = particleAabbs[i + 1].m_key;
		particleIndex[2] = particleAabbs[i + 2].m_key;
		particleIndex[3] = particleAabbs[i + 3].m_key;

		hkMxVectorf<4> curs; curs.gather<sizeof(hkVector4f)>(particlePositions, particleIndex);
		curs.setW(zero);

		hkVector4f dists;
		hkMxVectorf<4> poss = curs;
		normals.setZero();

		hkVector4f tolerance; tolerance.setAll(collisionTolerance);
		shape->getClosestPoint4(curs.m_vec.v, tolerance, particleIndex, poss.m_vec.v, normals.m_vec.v, dists);

		dists.mul(dists);
		dists.mul(factor);

		hkMxRealf<4> weights;
		weights.m_real.r[0] = hkSimdReal::fromFloat(fastExp(dists.getComponent<0>().getReal()));
		weights.m_real.r[1] = hkSimdReal::fromFloat(fastExp(dists.getComponent<1>().getReal()));
		weights.m_real.r[2] = hkSimdReal::fromFloat(fastExp(dists.getComponent<2>().getReal()));
		weights.m_real.r[3] = hkSimdReal::fromFloat(fastExp(dists.getComponent<3>().getReal()));

		hkMxVectorf<4> diffs; diffs.setSub(poss, curs);
		hkVector4f dots; hkVector4fUtil::dot3_4vs4(normals.m_vec.v[0], diffs.m_vec.v[0], normals.m_vec.v[1], diffs.m_vec.v[1], normals.m_vec.v[2], diffs.m_vec.v[2], normals.m_vec.v[3], diffs.m_vec.v[3], dots);
		normals.setW(hkMxRealf<4>(dots));
		normals.mul(weights);

		contactPlanes[particleIndex[0]].add(normals.m_vec.v[0]);
		contactPlanes[particleIndex[1]].add(normals.m_vec.v[1]);
		contactPlanes[particleIndex[2]].add(normals.m_vec.v[2]);
		contactPlanes[particleIndex[3]].add(normals.m_vec.v[3]);
	}

	for (int i = numSimdParticles; i < numActiveParticles; i++)
	{
		const hkUint16 index = particleAabbs[i].m_key;
		const hkVector4f& particlePos = particlePositions[index];
		hkVector4f cur; cur.setXYZ_0(particlePos);
		hkVector4f normal; normal.setZero();
		hkSimdReal dist;
		hkVector4f pos = cur;
		shape->getClosestPoint(cur, collisionTolerance, index, pos, normal, dist);

		dist = dist * dist * factor;
		hkVector4f diff; diff.setSub(pos, cur);
		hkVector4f contactPlane; contactPlane.setXYZ_W(normal, diff.dot<3>(normal));
		contactPlane.mul(hkSimdReal(fastExp(dist.getReal())));
		contactPlanes[index].add(contactPlane);
	}
}

template void collideParticlesAndConvex<hclConvexPlanesShape>(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions, int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex, const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes);
}   // namespace ns_collideParticlesAndConvex_hclConvexPlanesShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
