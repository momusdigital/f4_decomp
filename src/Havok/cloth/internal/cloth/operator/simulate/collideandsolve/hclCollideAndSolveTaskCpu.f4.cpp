// Functions of Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclCollideAndSolveTaskCpu in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclCollideAndSolveTaskCpu
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142026b80  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:24
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("s_kEpsilon")
// src: PC_PDB_2019 0x142026b80
#define s_kEpsilon hclShape_s_kEpsilon
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hclCollideAndSolveTaskCpu
#define HK_DISABLE_MATH_CONSTRUCTORS

class hclShape : public hkReferencedObject
{
public:
	struct hclShapeBufferStorage
	{
		__declspec(align(16)) hkUint8 m_buffer[512];
	};

	int m_type;
	static const hkVector4f s_kEpsilon;
    hclShape(const hclShape& rhs_) : hkReferencedObject(rhs_), m_type(rhs_.m_type) {  }
    hclShape() {}
};


// Q14: game's Havok hkVector4f::getComponent(int): the vector is the first operand of the mask AND; kit prelude text differs
static inline const hkSimdFloat32 getComponent(const hkVector4f& v, const unsigned int i)
{
	__m128 selected = _mm_and_ps(v.m_quad, *(const __m128*)&HK_MASKTOCMP_F[(hkVector4ComparisonMask::MASK_X << i)*4]);
	selected = _mm_or_ps(selected, (_mm_shuffle_ps(selected, selected, _MM_SHUFFLE(1,0,3,2))));
	__m128 yxwz = _mm_shuffle_ps(selected, selected, _MM_SHUFFLE(2,3,0,1));
	selected = _mm_or_ps(yxwz, selected);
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

	__forceinline void getClosestPoint4(const hkVector4f* const positions, const hkVector4f& tolerance, const unsigned short* const particleIndices, hkVector4f* const closestPoints, hkVector4f* const normals, hkVector4f& distances) const
	{
		hkVector4f& outD = distances;

		const hkVector4f radCap = *(const hkVector4f*)&m_radius;
		hkVector4f rad; rad.setAll(radCap.getComponent<0>());
		const hkVector4f start = m_start;
		hkVector4f dir; dir.setSub(m_end, start);
		const hkVector4f pos0 = positions[0];
		const hkVector4f pos1 = *(1 + positions);
		const hkVector4f pos2 = positions[2];
		const hkVector4f pos3 = positions[3];
		hkVector4f d0; d0.setSub(pos0, start);
		hkVector4f d1; d1.setSub(pos1, start);
		hkVector4f d2; d2.setSub(pos2, start);
		hkVector4f d3; d3.setSub(pos3, start);
		hkVector4f t; hkVector4fUtil::dot3_4vs4(d0, dir, d1, dir, d2, dir, d3, dir, t);
		t.mul((radCap.getComponent<1>()));
		t.setMax(hkVector4f::getConstant<HK_QUADREAL_0>(), t);
		t.setMin(t, hkVector4f::getConstant<HK_QUADREAL_1>());
		hkVector4f p0; p0.setAddMul(start, dir, t.getComponent(0));
		hkVector4f p1; p1.setAddMul(start, dir, t.getComponent(1));
		hkVector4f p2; p2.setAddMul(start, dir, t.getComponent(2));
		hkVector4f p3; p3.setAddMul(start, dir, t.getComponent(3));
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
		closestPoints[0].setAddMul(p0, n0, rad);
		closestPoints[1].setAddMul(p1, n1, rad);
		closestPoints[2].setAddMul(p2, n2, rad);
		closestPoints[3].setAddMul(p3, n3, rad);
		outD.sub(rad);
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

class hclCollidable : public hkReferencedObject
{
public:
	hkStringPtr m_name;
	hkTransformf m_transform;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkBool m_pinchDetectionEnabled;
	hkInt8 m_pinchDetectionPriority;
	hkReal m_pinchDetectionRadius;
	const hclShape* m_shape;
    hclCollidable& operator=(const hclCollidable& rhs_) { hkReferencedObject::operator=(rhs_); m_name = rhs_.m_name; m_transform = rhs_.m_transform; m_linearVelocity = rhs_.m_linearVelocity; m_angularVelocity = rhs_.m_angularVelocity; m_pinchDetectionEnabled = rhs_.m_pinchDetectionEnabled; m_pinchDetectionPriority = rhs_.m_pinchDetectionPriority; m_pinchDetectionRadius = rhs_.m_pinchDetectionRadius; m_shape = rhs_.m_shape; return *this; }
    __forceinline hclCollidable(const hclCollidable& rhs_) : hkReferencedObject(rhs_), m_name(rhs_.m_name), m_transform(rhs_.m_transform), m_linearVelocity(rhs_.m_linearVelocity), m_angularVelocity(rhs_.m_angularVelocity), m_pinchDetectionEnabled(rhs_.m_pinchDetectionEnabled), m_pinchDetectionPriority(rhs_.m_pinchDetectionPriority), m_pinchDetectionRadius(rhs_.m_pinchDetectionRadius), m_shape(rhs_.m_shape) {  }
    hclCollidable() {}
};

class hclRegularContactHandler
{
public:
	inline void handle1Contact(hkUint16 particleIndex, hkReal distance, const hclCollidable* collidable, const hkVector4f& point, const hkVector4f& normal, const hkSimdFloat32& radius, const hkReal& friction, hkVector4f* __restrict positions, hkVector4f* __restrict prevPositions, const hkSimdFloat32& timestep)
	{
		hkVector4f& position = positions[particleIndex];
		const hkVector4f prevPosition = prevPositions[particleIndex];
		hkVector4f diff; diff.setSub(position, point);
		const hkSimdFloat32 depth = radius - diff.dot<3>(normal);
		hkVector4f arm; arm.setSub(point, collidable->m_transform.getTranslation());
		hkVector4f newPosition; newPosition.setAddMul(position, normal, depth);
		hkVector4f displacement; displacement.setSub(newPosition, prevPosition);
		// Q14: cross product expanded in a*b1 - a1*b order (where kit hkVector4f::setCross differs in operand order on call #4)
		hkVector4f velocity;
		{
			const __m128 a = collidable->m_angularVelocity.m_quad;
			const __m128 b = arm.m_quad;
			const __m128 a1 = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1));
			const __m128 b1 = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1));
			const __m128 c = _mm_sub_ps(_mm_mul_ps(a, b1), _mm_mul_ps(a1, b));
			velocity.m_quad = _mm_shuffle_ps(c, c, _MM_SHUFFLE(3, 0, 2, 1));
		}
		velocity.add(collidable->m_linearVelocity);
		displacement.subMul(velocity, timestep);
		hkVector4f tangent; tangent.setSubMul(displacement, normal, displacement.dot<3>(normal));
		hkVector4f newPrev; newPrev.setAddMul(prevPosition, tangent, hkSimdFloat32(friction));
		position = newPosition;
		prevPositions[particleIndex] = newPrev;
	}
};

class hclSimClothData : public hkReferencedObject
{
public:
	struct ParticleData
	{
		hkReal m_mass;
		hkReal m_invMass;
		hkReal m_radius;
		hkReal m_friction;
	};
	hkUint8 m_pad[0x28];
	hkArray<ParticleData> m_particleDatas;
};

class hclSimClothInstance : public hkReferencedObject
{
public:
	const hclSimClothData* m_simClothData;
	hkArray<hkVector4f> m_particlePositions;
	hkArray<hkVector4f> m_particlePrevPositions;
};


template <typename T>
class hkLocalArray : public hkArrayBase<T>
{
};

// src: PC_PDB_2019 0x142026b80
template<class SHAPE, class HANDLER>
static void _collideAndSolveSingleCollidable(const hclCollidable* pCollidable, const hkLocalArray<hkUint16>& particles, const hkLocalArray<hkReal>& radii, const hkLocalArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, hkReal timestepf, HANDLER& contactHandler)
{
	hclShape::hclShapeBufferStorage buffer;
	const hkSimdFloat32 timestep = hkSimdFloat32(timestepf);
	const hclCapsuleShape* shape = static_cast<const SHAPE*>(pCollidable->m_shape)->createTransformedShape(pCollidable->m_transform, buffer);

	hkVector4f* positions = simClothInstance->m_particlePositions.begin();
	hkVector4f* prevPositions = simClothInstance->m_particlePrevPositions.begin();
	const hkUint16* particleIndices = particles.begin();

	const int numQuads = (hkUint16)(particles.getSize() / 4);
  	{
  	    hkUint16 i = 0;
      	if (numQuads > i)
      	{
      	    do
      	    {
      	        hkVector4f particleRadii; particleRadii.load<4>(&radii[i * 4]);
          		{
          		  hkUint16 index[4];
            		index[0] = particleIndices[0];
            		index[1] = particleIndices[1];
            		index[2] = particleIndices[2];
            		index[3] = particleIndices[3];
            		particleIndices += 4;
            		hkVector4f pos[4];
            		pos[0] = positions[index[0]];
            		pos[1] = positions[index[1]];
            		pos[2] = positions[index[2]];
            		pos[3] = positions[index[3]];
            		hkVector4f closest[4];

            		hkVector4f dists;
            		hkVector4f tolerance; tolerance.setZero();
            		hkVector4f signedDistances;

            		hkVector4f normals[4];
            		shape->getClosestPoint4(pos, tolerance, index, closest, normals, dists);
            		signedDistances.setSub(dists, particleRadii); hkVector4f particleFrictions;
            		particleFrictions.load<4>(&frictions[i * 4]);
            		const int mask = signedDistances.lessZero().getMask();
            		if (mask & 1) contactHandler.handle1Contact(index[0], signedDistances(0), pCollidable, closest[0], normals[0], hkSimdFloat32(particleRadii(0)), particleFrictions(0), positions, prevPositions, timestep);
            		if (mask & 2) contactHandler.handle1Contact(index[1], signedDistances(1), pCollidable, closest[1], normals[1], hkSimdFloat32(particleRadii(1)), particleFrictions(1), positions, prevPositions, timestep);
            		if (mask & 4) contactHandler.handle1Contact(index[2], signedDistances(2), pCollidable, closest[2], normals[2], hkSimdFloat32(particleRadii(2)), particleFrictions(2), positions, prevPositions, timestep);
            		if (mask & 8) contactHandler.handle1Contact(index[3], signedDistances(3), pCollidable, closest[3], normals[3], hkSimdFloat32(particleRadii(3)), particleFrictions(3), positions, prevPositions, timestep);
          		}
      	        ++i;
      	    } while (i < numQuads);
      	}
  	}

	hkUint16 rest = (hkUint16)particles.getSize();
	// Q14: inlined remainder helper keeping the reference alias for the loop bound
	{
	    hkUint16& restRef = rest;
	    restRef &= 3;
	}
	hkUint16 j = 0;
    	while (j < (rest))
    	{
    	        {
    	          const hkUint16 index = *particleIndices++;
          		const hkVector4f& pos = simClothInstance->m_particlePositions[index];
          		const hclSimClothData::ParticleData& particleData = simClothInstance->m_simClothData->m_particleDatas[index];
          		hkVector4f radius; radius.setAll(particleData.m_radius);
          		hkVector4f closest;
          		hkVector4f normal;
          		hkSimdFloat32 dist;
          		shape->getClosestPoint(pos, timestep, index, closest, normal, dist);
          		const hkReal signedDistance = (dist - radius.getComponent<0>()).getReal();
          		if (!(signedDistance >= 0.0f))
          		{
          			contactHandler.handle1Contact(index, signedDistance, pCollidable, closest, normal, radius.getComponent<0>(), particleData.m_friction, simClothInstance->m_particlePositions.begin(), simClothInstance->m_particlePrevPositions.begin(), timestep);
          		}
          		++j;
    	        }
    	    }
}

template void _collideAndSolveSingleCollidable<hclCapsuleShape, hclRegularContactHandler>(const hclCollidable*, const hkLocalArray<hkUint16>&, const hkLocalArray<hkReal>&, const hkLocalArray<hkReal>&, hclSimClothInstance*, hkReal, hclRegularContactHandler&);
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("s_kEpsilon")
