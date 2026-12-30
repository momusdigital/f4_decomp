// src: PC_PDB_2019 0x141fb9f90
#define HK_DISABLE_MATH_CONSTRUCTORS
#define s_kEpsilon hclShape_s_kEpsilon
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclLandscapeUtil
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

class hclShape : public hkReferencedObject
{
public:
	struct hclShapeBufferStorage
	{
		__declspec(align(16)) hkUint8 m_buffer[512];
	};

	int m_type;
	static const hkVector4f s_kEpsilon;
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

// game's Havok hkVector4f::getComponent(int): the vector is the first operand of the mask AND; kit prelude text differs
static inline const hkSimdFloat32 getComponent(const hkVector4f& v, const int i)
{
	__m128 selected = _mm_and_ps(v.m_quad, *(const __m128*)&HK_MASKTOCMP_F[(hkVector4ComparisonMask::MASK_X << i)*4]);
	__m128 zwxy = _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(1,0,3,2));
	selected = _mm_or_ps(selected, zwxy);
	__m128 yxwz = _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(2,3,0,1));
	selected = _mm_or_ps(selected, yxwz);
	return hkSimdFloat32::convert(selected);
}

class hclCapsuleShape : public hclShape
{
public:
	hclCapsuleShape(const hkVector4f& start, const hkVector4f& end, hkReal radius);

	hclCapsuleShape* createTransformedShape(const hkTransformf& transform, hclShape::hclShapeBufferStorage& buffer) const
	{
		hkVector4f start; start._setTransformedPos(transform, m_start);
		hkVector4f end; end._setTransformedPos(transform, m_end);
		return new (&buffer) hclCapsuleShape(start, end, m_radius);
	}

	void getClosestPoint(const hkVector4f& position, const hkSimdFloat32& tolerance, unsigned short particleIndex, hkVector4f& closestPoint, hkVector4f& normal, hkSimdFloat32& distance) const
	{
		const hkSimdFloat32 radius = hkSimdFloat32(m_radius);
		hkVector4f dir; dir.setSub(m_end, m_start);
		const hkVector4f pos = position;
		hkVector4f diff; diff.setSub(pos, m_start);
		const hkReal t = hkMath::clamp(diff.dot<3>(dir).getReal() * m_capLenSqrdInv, 0.0f, 1.0f);
		hkVector4f point; point.setAddMul(m_start, dir, hkSimdFloat32(t));
		hkVector4f n; n.setSub(pos, point);
		const hkSimdFloat32 len = n.normalizeWithLength<3>();
		closestPoint.setAddMul(point, n, radius);
		normal = n;
		distance = len - radius;
	}

	inline void getClosestPoint4(const hkVector4f* const positions, const hkVector4f& tolerance, const unsigned short* const particleIndices, hkVector4f* const closestPoints, hkVector4f* const normals, hkVector4f& distances) const
	{
		hkVector4f& outD = distances;

		const hkVector4f radCap = *(const hkVector4f*)&m_radius;
		hkVector4f rad; rad.setAll(radCap.getComponent<0>());
		const hkSimdFloat32 capInv = radCap.getComponent<1>();
		const hkVector4f start = m_start;
		hkVector4f dir; dir.setSub(m_end, start);
		const hkVector4f pos0 = positions[0];
		const hkVector4f pos1 = positions[1];
		const hkVector4f pos2 = positions[2];
		const hkVector4f pos3 = positions[3];
		hkVector4f d0; d0.setSub(pos0, start);
		hkVector4f d1; d1.setSub(pos1, start);
		hkVector4f d2; d2.setSub(pos2, start);
		hkVector4f d3; d3.setSub(pos3, start);
		hkVector4f t; hkVector4fUtil::dot3_4vs4(d0, dir, d1, dir, d2, dir, d3, dir, t);
		t.mul(capInv);
		t.setMax(hkVector4f::getConstant<HK_QUADREAL_0>(), t);
		t.setMin(t, hkVector4f::getConstant<HK_QUADREAL_1>());
		hkVector4f p0; p0.setAddMul(start, dir, ::getComponent(t, 0));
		hkVector4f p1; p1.setAddMul(start, dir, ::getComponent(t, 1));
		hkVector4f p2; p2.setAddMul(start, dir, ::getComponent(t, 2));
		hkVector4f p3; p3.setAddMul(start, dir, ::getComponent(t, 3));
		hkVector4f n0; n0.setSub(pos0, p0);
		hkVector4f n1; n1.setSub(pos1, p1);
		hkVector4f n2; n2.setSub(pos2, p2);
		hkVector4f n3; n3.setSub(pos3, p3);
		hkVector4f lenSq; hkVector4fUtil::dot3_4vs4(n0, n0, n1, n1, n2, n2, n3, n3, lenSq);
		lenSq.add(s_kEpsilon);
		hkVector4f invLen; invLen.setSqrtInverse(lenSq);
		n0.mul(invLen.getComponent<0>());
		n1.mul(invLen.getComponent<1>());
		n2.mul(invLen.getComponent<2>());
		n3.mul(invLen.getComponent<3>());
		outD.setMul(invLen, lenSq);
		outD.sub(rad);
		closestPoints[0].setAddMul(p0, n0, rad);
		closestPoints[1].setAddMul(p1, n1, rad);
		closestPoints[2].setAddMul(p2, n2, rad);
		closestPoints[3].setAddMul(p3, n3, rad);
		normals[0] = n0;
		normals[1] = n1;
		normals[2] = n2;
		normals[3] = n3;
	}

	hkVector4f m_start;
	hkVector4f m_end;
	hkVector4f m_dir;
	hkReal m_radius;
	hkReal m_capLenSqrdInv;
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

		hkMxVectorf<4> poss; poss.gather<sizeof(hkVector4f)>(particlePositions, particleIndex);
		poss.setW(zero);

		hkVector4f dists;
		hkMxVectorf<4> curs = poss;
		normals.setZero();

		hkVector4f tolerance; tolerance.setAll(collisionTolerance);
		// getClosestPoint4 body expanded inline (SDK HK_FORCE_INLINE helper)
		{
			hkVector4f& outD = dists;
			const hkVector4f radCap = *(const hkVector4f*)&shape->m_radius;
			hkVector4f rad; rad.setAll(radCap.getComponent<0>());
			const hkSimdFloat32 capInv = radCap.getComponent<1>();
			const hkVector4f start = shape->m_start;
			const hkVector4f end = shape->m_end;
			hkVector4f dir; dir.setSub(end, start);
			const hkVector4f pos0 = poss.m_vec.v[0];
			const hkVector4f pos1 = poss.m_vec.v[1];
			const hkVector4f pos2 = poss.m_vec.v[2];
			const hkVector4f pos3 = poss.m_vec.v[3];
			hkVector4f d0; d0.setSub(pos0, start);
			hkVector4f d1; d1.setSub(pos1, start);
			hkVector4f d2; d2.setSub(pos2, start);
			hkVector4f d3; d3.setSub(pos3, start);
			hkVector4f t; hkVector4fUtil::dot3_4vs4(d0, dir, d1, dir, d2, dir, d3, dir, t);
			t.mul(capInv);
			t.setMax(hkVector4f::getConstant<HK_QUADREAL_0>(), t);
			t.setMin(t, hkVector4f::getConstant<HK_QUADREAL_1>());
			hkVector4f p0; p0.setAddMul(start, dir, ::getComponent(t, 0));
			hkVector4f p1; p1.setAddMul(start, dir, ::getComponent(t, 1));
			hkVector4f p2; p2.setAddMul(start, dir, ::getComponent(t, 2));
			hkVector4f p3; p3.setAddMul(start, dir, ::getComponent(t, 3));
			hkVector4f n0; n0.setSub(pos0, p0);
			hkVector4f n1; n1.setSub(pos1, p1);
			hkVector4f n2; n2.setSub(pos2, p2);
			hkVector4f n3; n3.setSub(pos3, p3);
			hkVector4f lenSq; hkVector4fUtil::dot3_4vs4(n0, n0, n1, n1, n2, n2, n3, n3, lenSq);
			lenSq.add(hclShape::s_kEpsilon);
			hkVector4f invLen; invLen.setSqrtInverse(lenSq);
			n0.mul(invLen.getComponent<0>());
			n1.mul(invLen.getComponent<1>());
			n2.mul(invLen.getComponent<2>());
			n3.mul(invLen.getComponent<3>());
			outD.setMul(invLen, lenSq);
			outD.sub(rad);
			curs.m_vec.v[0].setAddMul(p0, n0, rad);
			curs.m_vec.v[1].setAddMul(p1, n1, rad);
			curs.m_vec.v[2].setAddMul(p2, n2, rad);
			curs.m_vec.v[3].setAddMul(p3, n3, rad);
			normals.m_vec.v[0] = n0;
			normals.m_vec.v[1] = n1;
			normals.m_vec.v[2] = n2;
			normals.m_vec.v[3] = n3;
		}

		dists.setMul(dists, dists);
		dists.setMul(dists, factor);

		hkMxRealf<4> weights;
		weights.setReal<0>(hkSimdReal(fastExp(dists.getComponent<0>().m_real.m128_f32[0])));
		weights.setReal<1>(hkSimdReal(fastExp(dists.getComponent<1>().m_real.m128_f32[0])));
		weights.setReal<2>(hkSimdReal(fastExp(dists.getComponent<2>().m_real.m128_f32[0])));
		weights.setReal<3>(hkSimdReal(fastExp(dists.getComponent<3>().m_real.m128_f32[0])));

		hkMxVectorf<4> diffs; diffs.setSub(curs, poss);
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
		hkVector4f pos; pos.setXYZ_0(particlePos);
		hkVector4f normal; normal.setZero();
		hkSimdReal dist;
		hkVector4f cur = pos;
		shape->getClosestPoint(pos, collisionTolerance, index, cur, normal, dist);

		dist = dist * dist * factor;
		const hkReal w = fastExp(dist.getReal());
		hkVector4f diff; diff.setSub(cur, pos);
		hkVector4f contactPlane; contactPlane.setXYZ_W(normal, diff.dot<3>(normal));
		contactPlane.mul(hkSimdReal(w));
		contactPlanes[index].add(contactPlane);
	}
}

template void collideParticlesAndConvex<hclCapsuleShape>(const hkVector4f* __restrict particlePositions, const hkVector4f* __restrict prevParticlePositions, int numActiveParticles, hkAabb16* __restrict particleAabbs, const hclCollisionConvexes::Convex* convex, const hkSimdFloat32& radius, const hkSimdFloat32& collisionTolerance, hkVector4f* __restrict contactPlanes);
