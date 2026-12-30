// Functions of Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclCollideAndSolveTaskCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hclRegularContactHandler.h"

// @f4 0x1420216e0  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetask.cxx:59
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_iterateCollidables {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth collide-and-solve task: for every collidable of a simulated cloth, gathers the particles that can touch it
// into stack arrays (particles with pinch detection apart when it is on), with their radii and frictions, and hands
// each set to the shape's collide-and-solve routine with the matching contact handler.

// Q14: stand-in for the library's stack-backed local array
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	// Q14: the capacity is tested as an unsigned count (keeps the second array's own zero test and size computation)
	// Q14: forced inline, as the Havok headers declare hkInplaceArray's constructor and destructor and every hkArray member (hkLocalArray itself is not in the shared header)
	__forceinline hkLocalArray(int capacity)
		: m_initialCapacity(capacity)
	{
		this->m_data = static_cast<unsigned int>(capacity) > 0 ? hkAllocateStack<T>(capacity) : 0;
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	// Q14: forced inline, as the Havok headers declare hkInplaceArray's constructor and destructor and every hkArray member (hkLocalArray itself is not in the shared header)
	__forceinline ~hkLocalArray()
	{
		if (!wasReallocated())
		{
			this->clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	inline bool wasReallocated() const { return m_localMemory != this->m_data; }

	T* m_localMemory;
	int m_initialCapacity;
};

class hclShape : public hkReferencedObject
{
public:
	int m_type;
};

class hclTaperedCapsuleShape : public hclShape
{
public:
	class BoundingVolume
	{
	public:
		BoundingVolume(const hclTaperedCapsuleShape& shape, const hkSimdFloat32& radius, const hkTransformf& transform);

		// Q14: stand-in inline member: the particle lies inside the volume's box
		inline bool canCollide(const hkVector4f& position) const { return m_aabb.containsPoint(position) != 0; }

		hkAabb m_aabb;
	};
};

class hclConvexHeightFieldShape : public hclShape
{
public:
	class BoundingVolume
	{
	public:
		BoundingVolume(const hclConvexHeightFieldShape& shape, const hkSimdFloat32& radius, const hkTransformf& transform);

		// Q14: stand-in inline member: the particle lies inside the bounding sphere
		inline bool canCollide(const hkVector4f& position) const { return (m_center.distanceToSquared(position) - m_radiusSquared).getReal() < 0.0f; }

		hkVector4f m_center;
		hkSimdFloat32 m_radiusSquared;
	};
};

class hclCollidable
{
public:
	uint64_t unk00;
	uint64_t unk08;
	const char* m_name;
	hkTransformf m_transform;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkBool m_pinchDetectionEnabled;
	hkInt8 m_pinchDetectionPriority;
	hkReal m_pinchDetectionRadius;
	const hclShape* m_shape;
};

class hclSimClothData
{
public:
	struct ParticleData
	{
		hkReal m_mass;
		hkReal m_invMass;
		hkReal m_radius;
		hkReal m_friction;
	};

	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t m_name_m_stringAndFlag;
	hkArray<ParticleData> m_particleDatas;
	uint64_t m_fixedParticles_m_data;
	uint64_t unk50;
	uint64_t m_triangleIndices_m_data;
	uint64_t unk60;
	uint64_t m_triangleFlips_m_data;
	uint64_t unk70;
	uint64_t unk78;
	uint64_t unk80;
	uint64_t m_collidableTransformMap_m_transformIndices_m_data;
	uint64_t unk90;
	uint64_t m_collidableTransformMap_m_offsets_m_data;
	uint64_t unkA0;
	hkArray<hclCollidable*> m_perInstanceCollidables;
	uint64_t m_staticConstraintSets_m_data;
	uint64_t unkC0;
	uint64_t m_antiPinchConstraintSets_m_data;
	uint64_t unkD0;
	uint64_t m_simClothPoses_m_data;
	uint64_t unkE0;
	uint64_t m_actions_m_data;
	uint64_t unkF0;
	hkArray<hkUint32> m_staticCollisionMasks;
	hkArray<hkBool> m_perParticlePinchDetectionEnabledFlags;
	uint64_t m_collidablePinchingDatas_m_data;
	uint64_t unk120;
	hkUint16 m_minPinchedParticleIndex;
	hkUint16 m_maxPinchedParticleIndex;
	hkUint32 m_maxCollisionPairs;
	hkReal m_maxParticleRadius;
};

struct ContactPoint
{
	hkVector4f m_contactPoint;
	hkVector4f m_contactNormal;
	hkVector4f m_collidableVelocity;
};

struct hclContactPointSet
{
	ContactPoint* m_contactData;
	uint64_t m_particleIndices;
	hkBool* m_isPinched;
	hkBool* m_wasContacted;
	hkInt8* m_priorities;
	uint64_t unk28;
};

class hclCollisionTriangles;
class hclCollisionConvexes;
class hclSimClothInstance : public hkReferencedObject
{
public:
	const hclSimClothData* m_simClothData;
	hkArray<hkVector4f> m_particlePositions;
	hkArray<hkVector4f> m_particlePositionsPrevious;
	hkArray<hkVector4f> m_particleNormals;
	hkAabb m_particlesAabb;
	hkAabb m_collisionParticlesAabb;
	hkAabb m_landscapeCollisionParticlesAabb;
	hkArray<hkUint64> m_constraintInstanceDatas;
	hkArray<hkUint64> m_antiPinchConstraintInstanceDatas;
	hkArray<hclCollidable*> m_instanceCollidables;
	hkArray<const hclCollidable*> m_worldCollidables;
	hclCollidable* m_landscapePlanes;
	hclCollisionTriangles* m_landscapeTriangles;
	hclCollisionConvexes* m_landscapeConvexes;
	float m_lastTimeStepUsed;
	float m_effectiveGlobalDampingInv;
	hkArray<const void*> m_actions;
	hkTransformf m_previousTransferWorldFromModel;
	hkVector4f* m_forceAccumulator;
	hkArray<const void*> m_allActions;
	hkArray<int> m_allActionIds;
	hclContactPointSet m_contactPointSet;
	int m_numRuntimeCollidables;
	int m_runtimeCollidablesCapacity;
	hclCollidable* m_runtimeCollidables;
};

class hclPinchedContactHandlerCPU
{
public:
	hkBool* m_isPinched;
	hkBool* m_wasContacted;
	hkInt8* m_priorities;
	ContactPoint* m_contactData;
	hkUint16 m_firstParticle;

	// Q14: stand-in constructor (fields read in the order the original reads them)
	inline hclPinchedContactHandlerCPU(hclSimClothInstance* simClothInstance, const hclSimClothData* simClothData)
		: m_isPinched(simClothInstance->m_contactPointSet.m_isPinched)
		, m_wasContacted(simClothInstance->m_contactPointSet.m_wasContacted)
		, m_priorities(simClothInstance->m_contactPointSet.m_priorities)
		, m_contactData(simClothInstance->m_contactPointSet.m_contactData)
		, m_firstParticle(simClothData->m_minPinchedParticleIndex)
	{
	}
};

void hclSinkParticle(const hclCollidable* pCollidable, hkUint16 particleIndex, float radius, float friction, hclSimClothInstance* simClothInstance, float timestepf, void* contactHandler);

// Q14: stand-in for the common part of the callees below: it reads the particle lists and hands every particle on
inline void solveListedParticles(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, void* contactHandler)
{
	for (int i = 0; i < particles.getSize(); i++)
	{
		hclSinkParticle(pCollidable, particles[i], radii[i], frictions[i], simClothInstance, timestepf, contactHandler);
	}
}

// Q14: simplified stand-in bodies of the same-unit callees, defined ahead of the caller as in the original unit (each real
// one collides and solves the listed particles and is matched at its own address); the caller sees that they only read the lists
// _collideAndSolveSingleCollidable<hclCapsuleShape, hclPinchedContactHandlerCPU>
void collideAndSolveSingleCollidable_hclCapsuleShape(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclPinchedContactHandlerCPU& contactHandler)
{
	solveListedParticles(pCollidable, particles, radii, frictions, simClothInstance, timestepf, &contactHandler);
}

// _collideAndSolveSingleCollidable<hclCapsuleShape, hclRegularContactHandler>
void collideAndSolveSingleCollidable_hclCapsuleShape_hclRegularContactHandler(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclRegularContactHandler& contactHandler)
{
	solveListedParticles(pCollidable, particles, radii, frictions, simClothInstance, timestepf, &contactHandler);
}

// _collideAndSolveSingleCollidable<hclTaperedCapsuleShape, hclPinchedContactHandlerCPU>
void collideAndSolveSingleCollidable_hclTaperedCapsuleShape_hclPinchedContactHandlerCPU(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclPinchedContactHandlerCPU& contactHandler)
{
	solveListedParticles(pCollidable, particles, radii, frictions, simClothInstance, timestepf, &contactHandler);
}

// _collideAndSolveSingleCollidable<hclTaperedCapsuleShape, hclRegularContactHandler>
void collideAndSolveSingleCollidable_hclTaperedCapsuleShape_hclRegularContactHandler(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclRegularContactHandler& contactHandler)
{
	solveListedParticles(pCollidable, particles, radii, frictions, simClothInstance, timestepf, &contactHandler);
}

// _collideAndSolveSingleCollidable<hclConvexHeightFieldShape, hclPinchedContactHandlerCPU>
void collideAndSolveSingleCollidable_hclConvexHeightFieldShape_hclPinchedContactHandlerCPU(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclPinchedContactHandlerCPU& contactHandler)
{
	solveListedParticles(pCollidable, particles, radii, frictions, simClothInstance, timestepf, &contactHandler);
}

// _collideAndSolveSingleCollidable<hclConvexHeightFieldShape, hclRegularContactHandler>
void collideAndSolveSingleCollidable_hclConvexHeightFieldShape_hclRegularContactHandler(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclRegularContactHandler& contactHandler)
{
	solveListedParticles(pCollidable, particles, radii, frictions, simClothInstance, timestepf, &contactHandler);
}

// _collideAndSolveSingleCollidable<hclConvexGeometryShape, hclPinchedContactHandlerCPU>
void collideAndSolveSingleCollidable_hclConvexGeometryShape_hclPinchedContactHandlerCPU(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclPinchedContactHandlerCPU& contactHandler)
{
	solveListedParticles(pCollidable, particles, radii, frictions, simClothInstance, timestepf, &contactHandler);
}

// _collideAndSolveSingleCollidable<hclConvexGeometryShape, hclRegularContactHandler>
void collideAndSolveSingleCollidable_hclConvexGeometryShape_hclRegularContactHandler(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclRegularContactHandler& contactHandler)
{
	solveListedParticles(pCollidable, particles, radii, frictions, simClothInstance, timestepf, &contactHandler);
}

// _collideAndSolveSingleCollidable<hclPlaneShape, hclPinchedContactHandlerCPU>
void collideAndSolveSingleCollidable_hclPlaneShape(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclPinchedContactHandlerCPU& contactHandler)
{
	solveListedParticles(pCollidable, particles, radii, frictions, simClothInstance, timestepf, &contactHandler);
}

// _collideAndSolveSingleCollidable<hclPlaneShape, hclRegularContactHandler>
void collideAndSolveSingleCollidable_hclPlaneShape_hclRegularContactHandler(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclRegularContactHandler& contactHandler)
{
	solveListedParticles(pCollidable, particles, radii, frictions, simClothInstance, timestepf, &contactHandler);
}

// _collideAndSolveSingleCollidable<hclSphereShape, hclPinchedContactHandlerCPU>
void collideAndSolveSingleCollidable_hclSphereShape(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclPinchedContactHandlerCPU& contactHandler)
{
	solveListedParticles(pCollidable, particles, radii, frictions, simClothInstance, timestepf, &contactHandler);
}

// _collideAndSolveSingleCollidable<hclSphereShape, hclRegularContactHandler>
void collideAndSolveSingleCollidable_hclSphereShape_hclRegularContactHandler(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclRegularContactHandler& contactHandler)
{
	solveListedParticles(pCollidable, particles, radii, frictions, simClothInstance, timestepf, &contactHandler);
}

// _collideAndSolveSingleCollidable<hclPointContactPlanesShape, hclPinchedContactHandlerCPU>
void collideAndSolveSingleCollidable_hclPointContactPlanesShape_hclPinchedContactHandlerCPU(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclPinchedContactHandlerCPU& contactHandler)
{
	solveListedParticles(pCollidable, particles, radii, frictions, simClothInstance, timestepf, &contactHandler);
}

// _collideAndSolveSingleCollidable<hclPointContactPlanesShape, hclRegularContactHandler>
void collideAndSolveSingleCollidable_hclPointContactPlanesShape_hclRegularContactHandler(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclRegularContactHandler& contactHandler)
{
	solveListedParticles(pCollidable, particles, radii, frictions, simClothInstance, timestepf, &contactHandler);
}

// _collideAndSolveSingleCollidable<hclConvexPlanesShape, hclPinchedContactHandlerCPU>
void collideAndSolveSingleCollidable_hclConvexPlanesShape_hclPinchedContactHandlerCPU(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclPinchedContactHandlerCPU& contactHandler)
{
	solveListedParticles(pCollidable, particles, radii, frictions, simClothInstance, timestepf, &contactHandler);
}

// _collideAndSolveSingleCollidable<hclConvexPlanesShape, hclRegularContactHandler>
void collideAndSolveSingleCollidable_hclConvexPlanesShape_hclRegularContactHandler(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclRegularContactHandler& contactHandler)
{
	solveListedParticles(pCollidable, particles, radii, frictions, simClothInstance, timestepf, &contactHandler);
}

// src: PC_PDB_2019 0x1420216e0
void _iterateCollidables(hclSimClothInstance* simClothInstance, bool doPinchEnabledCollidables, bool doNonPinchEnabledCollidables, bool doPinchDetection, float timestep)
{
	// Q14: one handler object serves every shape (the original passes the same stack slot at all eight calls)
	hclRegularContactHandler regularContactHandler;
	const int numStaticCollidables = simClothInstance->m_simClothData->m_perInstanceCollidables.getSize();
	for (int i = 0; i < simClothInstance->m_numRuntimeCollidables; i++)
	{
		const hclCollidable& collidable = simClothInstance->m_runtimeCollidables[i];
		const bool dynamic = i >= numStaticCollidables;
		if ((collidable.m_pinchDetectionEnabled && doPinchEnabledCollidables) || (!collidable.m_pinchDetectionEnabled && doNonPinchEnabledCollidables))
		{
			// Q14: each case is the body of the library's _collectParticles<TShape> with iterateParticles<TShape, THandler>
			// written in place (plain inline versions stay calls); sizes are tested through the arrays, pointers advance in the order written
			switch (collidable.m_shape->m_type)
			{
			case 2:
				{
					const bool collidablePinchDetectionEnabled = collidable.m_pinchDetectionEnabled;
					const hclSimClothData* simClothData = simClothInstance->m_simClothData;
					const int numParticles = simClothData->m_particleDatas.getSize();
					const hclCollidable* shapeCollidable = &simClothInstance->m_runtimeCollidables[i];

					hkUint32 mask = 0;
					if (!dynamic)
					{
						mask = 1 << hkMath::min2(i, 30);
					}

					hkLocalArray<hkUint16> collectedNonPinchEnabledParticles(numParticles);
					hkUint16* nonPinchIndices = collectedNonPinchEnabledParticles.begin();
					int numNonPinch = 0;

					if (collidablePinchDetectionEnabled && doPinchDetection)
					{
						hkLocalArray<hkUint16> collectedPinchEnabledParticles(numParticles);
						hkUint16* pinchIndices = collectedPinchEnabledParticles.begin();
						int numPinch = 0;
						if (!dynamic)
						{
							const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
							const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++masks, ++pinchFlags)
							{
								if (*masks & mask)
								{
									if (*pinchFlags)
										pinchIndices[numPinch++] = p;
									else
										nonPinchIndices[numNonPinch++] = p;
								}
							}
						}
						else
						{
							const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
							const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++pinchFlags, ++particleDatas)
							{
								if (particleDatas->m_invMass != 0.0f)
								{
									if (*pinchFlags)
										pinchIndices[numPinch++] = p;
									else
										nonPinchIndices[numNonPinch++] = p;
								}
							}
						}
						collectedPinchEnabledParticles.setSizeUnchecked(numPinch);
						collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);

						if (collectedPinchEnabledParticles.getSize())
						{
							const hkArray<hclSimClothData::ParticleData>& particleDatas = simClothData->m_particleDatas;
							hclPinchedContactHandlerCPU pinchedContactHandler(simClothInstance, simClothData);
							hkLocalArray<hkReal> radii(numPinch);
							hkLocalArray<hkReal> frictions(numPinch);
							radii.setSizeUnchecked(numPinch);
							frictions.setSizeUnchecked(numPinch);
							for (hkUint16 listIndex = 0; listIndex < numPinch; listIndex++)
							{
								const hclSimClothData::ParticleData& particleData = particleDatas[collectedPinchEnabledParticles[listIndex]];
								radii[listIndex] = particleData.m_radius;
								frictions[listIndex] = particleData.m_friction;
							}
							collideAndSolveSingleCollidable_hclCapsuleShape(shapeCollidable, collectedPinchEnabledParticles, radii, frictions, simClothInstance, timestep, pinchedContactHandler);
						}
					}
					else
					{
						if (!dynamic)
						{
							const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++masks)
							{
								if (*masks & mask)
									nonPinchIndices[numNonPinch++] = p;
							}
						}
						else
						{
							const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++particleDatas)
							{
								if (particleDatas->m_invMass != 0.0f)
									nonPinchIndices[numNonPinch++] = p;
							}
						}
						collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);
					}

					if (collectedNonPinchEnabledParticles.getSize())
					{
						const hkArray<hclSimClothData::ParticleData>& particleDatas = simClothData->m_particleDatas;
						hkLocalArray<hkReal> radii(numNonPinch);
						hkLocalArray<hkReal> frictions(numNonPinch);
						radii.setSizeUnchecked(numNonPinch);
						frictions.setSizeUnchecked(numNonPinch);
						for (hkUint16 listIndex = 0; listIndex < numNonPinch; listIndex++)
						{
							const hclSimClothData::ParticleData& particleData = particleDatas[collectedNonPinchEnabledParticles[listIndex]];
							radii[listIndex] = particleData.m_radius;
							frictions[listIndex] = particleData.m_friction;
						}
						collideAndSolveSingleCollidable_hclCapsuleShape_hclRegularContactHandler(shapeCollidable, collectedNonPinchEnabledParticles, radii, frictions, simClothInstance, timestep, regularContactHandler);
					}
				}
				break;
			case 3:
				{
					const bool collidablePinchDetectionEnabled = collidable.m_pinchDetectionEnabled;
					const hclSimClothData* simClothData = simClothInstance->m_simClothData;
					const int numParticles = simClothData->m_particleDatas.getSize();
					const hclCollidable* shapeCollidable = &simClothInstance->m_runtimeCollidables[i];
					// Q14: the shape is named before the volume is built (decides the order of the constructor's arguments)
					const hclTaperedCapsuleShape* shape = static_cast<const hclTaperedCapsuleShape*>(shapeCollidable->m_shape);
					const hclTaperedCapsuleShape::BoundingVolume bounds(*shape, hkSimdFloat32::fromFloat(simClothData->m_maxParticleRadius), shapeCollidable->m_transform);

					hkUint32 mask = 0;
					if (!dynamic)
					{
						mask = 1 << hkMath::min2(i, 30);
					}

					hkLocalArray<hkUint16> collectedNonPinchEnabledParticles(numParticles);
					hkUint16* nonPinchIndices = collectedNonPinchEnabledParticles.begin();
					int numNonPinch = 0;

					if (collidablePinchDetectionEnabled && doPinchDetection)
					{
						hkLocalArray<hkUint16> collectedPinchEnabledParticles(numParticles);
						hkUint16* pinchIndices = collectedPinchEnabledParticles.begin();
						int numPinch = 0;
						if (!dynamic)
						{
							const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
							const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
							const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++positions, ++masks, ++pinchFlags)
							{
								if ((*masks & mask) && bounds.canCollide(*positions))
								{
									if (*pinchFlags)
										pinchIndices[numPinch++] = p;
									else
										nonPinchIndices[numNonPinch++] = p;
								}
							}
						}
						else
						{
							const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
							const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
							const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++positions, ++pinchFlags, ++particleDatas)
							{
								if (bounds.canCollide(*positions) && particleDatas->m_invMass != 0.0f)
								{
									if (*pinchFlags)
										pinchIndices[numPinch++] = p;
									else
										nonPinchIndices[numNonPinch++] = p;
								}
							}
						}
						collectedPinchEnabledParticles.setSizeUnchecked(numPinch);
						collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);

						if (collectedPinchEnabledParticles.getSize())
						{
							const hkArray<hclSimClothData::ParticleData>& particleDatas = simClothData->m_particleDatas;
							hclPinchedContactHandlerCPU pinchedContactHandler(simClothInstance, simClothData);
							hkLocalArray<hkReal> radii(numPinch);
							hkLocalArray<hkReal> frictions(numPinch);
							radii.setSizeUnchecked(numPinch);
							frictions.setSizeUnchecked(numPinch);
							for (hkUint16 listIndex = 0; listIndex < numPinch; listIndex++)
							{
								const hclSimClothData::ParticleData& particleData = particleDatas[collectedPinchEnabledParticles[listIndex]];
								radii[listIndex] = particleData.m_radius;
								frictions[listIndex] = particleData.m_friction;
							}
							collideAndSolveSingleCollidable_hclTaperedCapsuleShape_hclPinchedContactHandlerCPU(shapeCollidable, collectedPinchEnabledParticles, radii, frictions, simClothInstance, timestep, pinchedContactHandler);
						}
					}
					else
					{
						if (!dynamic)
						{
							const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
							const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++positions, ++masks)
							{
								if ((*masks & mask) && bounds.canCollide(*positions))
									nonPinchIndices[numNonPinch++] = p;
							}
						}
						else
						{
							const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
							const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++particleDatas, ++positions)
							{
								if (bounds.canCollide(*positions) && particleDatas->m_invMass != 0.0f)
									nonPinchIndices[numNonPinch++] = p;
							}
						}
						collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);
					}

					if (collectedNonPinchEnabledParticles.getSize())
					{
						const hkArray<hclSimClothData::ParticleData>& particleDatas = simClothData->m_particleDatas;
						hkLocalArray<hkReal> radii(numNonPinch);
						hkLocalArray<hkReal> frictions(numNonPinch);
						radii.setSizeUnchecked(numNonPinch);
						frictions.setSizeUnchecked(numNonPinch);
						for (hkUint16 listIndex = 0; listIndex < numNonPinch; listIndex++)
						{
							const hclSimClothData::ParticleData& particleData = particleDatas[collectedNonPinchEnabledParticles[listIndex]];
							radii[listIndex] = particleData.m_radius;
							frictions[listIndex] = particleData.m_friction;
						}
						collideAndSolveSingleCollidable_hclTaperedCapsuleShape_hclRegularContactHandler(shapeCollidable, collectedNonPinchEnabledParticles, radii, frictions, simClothInstance, timestep, regularContactHandler);
					}
				}
				break;
			case 5:
				{
					const bool collidablePinchDetectionEnabled = collidable.m_pinchDetectionEnabled;
					const hclSimClothData* simClothData = simClothInstance->m_simClothData;
					const int numParticles = simClothData->m_particleDatas.getSize();
					const hclCollidable* shapeCollidable = &simClothInstance->m_runtimeCollidables[i];
					const hclConvexHeightFieldShape* shape = static_cast<const hclConvexHeightFieldShape*>(shapeCollidable->m_shape);
					const hclConvexHeightFieldShape::BoundingVolume bounds(*shape, hkSimdFloat32::fromFloat(simClothData->m_maxParticleRadius), shapeCollidable->m_transform);

					hkUint32 mask = 0;
					if (!dynamic)
					{
						mask = 1 << hkMath::min2(i, 30);
					}

					hkLocalArray<hkUint16> collectedNonPinchEnabledParticles(numParticles);
					hkUint16* nonPinchIndices = collectedNonPinchEnabledParticles.begin();
					int numNonPinch = 0;

					if (collidablePinchDetectionEnabled && doPinchDetection)
					{
						hkLocalArray<hkUint16> collectedPinchEnabledParticles(numParticles);
						hkUint16* pinchIndices = collectedPinchEnabledParticles.begin();
						int numPinch = 0;
						if (!dynamic)
						{
							const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
							const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
							const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++positions, ++masks, ++pinchFlags)
							{
								if ((*masks & mask) && bounds.canCollide(*positions))
								{
									if (*pinchFlags)
										pinchIndices[numPinch++] = p;
									else
										nonPinchIndices[numNonPinch++] = p;
								}
							}
						}
						else
						{
							const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
							const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
							const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++positions, ++pinchFlags, ++particleDatas)
							{
								if (bounds.canCollide(*positions) && particleDatas->m_invMass != 0.0f)
								{
									if (*pinchFlags)
										pinchIndices[numPinch++] = p;
									else
										nonPinchIndices[numNonPinch++] = p;
								}
							}
						}
						collectedPinchEnabledParticles.setSizeUnchecked(numPinch);
						collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);

						if (collectedPinchEnabledParticles.getSize())
						{
							const hkArray<hclSimClothData::ParticleData>& particleDatas = simClothData->m_particleDatas;
							hclPinchedContactHandlerCPU pinchedContactHandler(simClothInstance, simClothData);
							hkLocalArray<hkReal> radii(numPinch);
							hkLocalArray<hkReal> frictions(numPinch);
							radii.setSizeUnchecked(numPinch);
							frictions.setSizeUnchecked(numPinch);
							for (hkUint16 listIndex = 0; listIndex < numPinch; listIndex++)
							{
								const hclSimClothData::ParticleData& particleData = particleDatas[collectedPinchEnabledParticles[listIndex]];
								radii[listIndex] = particleData.m_radius;
								frictions[listIndex] = particleData.m_friction;
							}
							collideAndSolveSingleCollidable_hclConvexHeightFieldShape_hclPinchedContactHandlerCPU(shapeCollidable, collectedPinchEnabledParticles, radii, frictions, simClothInstance, timestep, pinchedContactHandler);
						}
					}
					else
					{
						if (!dynamic)
						{
							const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
							const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++positions, ++masks)
							{
								if ((*masks & mask) && bounds.canCollide(*positions))
									nonPinchIndices[numNonPinch++] = p;
							}
						}
						else
						{
							const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
							const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++particleDatas, ++positions)
							{
								if (bounds.canCollide(*positions) && particleDatas->m_invMass != 0.0f)
									nonPinchIndices[numNonPinch++] = p;
							}
						}
						collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);
					}

					if (collectedNonPinchEnabledParticles.getSize())
					{
						const hkArray<hclSimClothData::ParticleData>& particleDatas = simClothData->m_particleDatas;
						hkLocalArray<hkReal> radii(numNonPinch);
						hkLocalArray<hkReal> frictions(numNonPinch);
						radii.setSizeUnchecked(numNonPinch);
						frictions.setSizeUnchecked(numNonPinch);
						for (hkUint16 listIndex = 0; listIndex < numNonPinch; listIndex++)
						{
							const hclSimClothData::ParticleData& particleData = particleDatas[collectedNonPinchEnabledParticles[listIndex]];
							radii[listIndex] = particleData.m_radius;
							frictions[listIndex] = particleData.m_friction;
						}
						collideAndSolveSingleCollidable_hclConvexHeightFieldShape_hclRegularContactHandler(shapeCollidable, collectedNonPinchEnabledParticles, radii, frictions, simClothInstance, timestep, regularContactHandler);
					}
				}
				break;
			case 9:
				{
					const bool collidablePinchDetectionEnabled = collidable.m_pinchDetectionEnabled;
					const hclSimClothData* simClothData = simClothInstance->m_simClothData;
					const int numParticles = simClothData->m_particleDatas.getSize();
					const hclCollidable* shapeCollidable = &simClothInstance->m_runtimeCollidables[i];

					hkUint32 mask = 0;
					if (!dynamic)
					{
						mask = 1 << hkMath::min2(i, 30);
					}

					hkLocalArray<hkUint16> collectedNonPinchEnabledParticles(numParticles);
					hkUint16* nonPinchIndices = collectedNonPinchEnabledParticles.begin();
					int numNonPinch = 0;

					if (collidablePinchDetectionEnabled && doPinchDetection)
					{
						hkLocalArray<hkUint16> collectedPinchEnabledParticles(numParticles);
						hkUint16* pinchIndices = collectedPinchEnabledParticles.begin();
						int numPinch = 0;
						if (!dynamic)
						{
							const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
							const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++masks, ++pinchFlags)
							{
								if (*masks & mask)
								{
									if (*pinchFlags)
										pinchIndices[numPinch++] = p;
									else
										nonPinchIndices[numNonPinch++] = p;
								}
							}
						}
						else
						{
							const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
							const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++pinchFlags, ++particleDatas)
							{
								if (particleDatas->m_invMass != 0.0f)
								{
									if (*pinchFlags)
										pinchIndices[numPinch++] = p;
									else
										nonPinchIndices[numNonPinch++] = p;
								}
							}
						}
						collectedPinchEnabledParticles.setSizeUnchecked(numPinch);
						collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);

						if (collectedPinchEnabledParticles.getSize())
						{
							const hkArray<hclSimClothData::ParticleData>& particleDatas = simClothData->m_particleDatas;
							hclPinchedContactHandlerCPU pinchedContactHandler(simClothInstance, simClothData);
							hkLocalArray<hkReal> radii(numPinch);
							hkLocalArray<hkReal> frictions(numPinch);
							radii.setSizeUnchecked(numPinch);
							frictions.setSizeUnchecked(numPinch);
							for (hkUint16 listIndex = 0; listIndex < numPinch; listIndex++)
							{
								const hclSimClothData::ParticleData& particleData = particleDatas[collectedPinchEnabledParticles[listIndex]];
								radii[listIndex] = particleData.m_radius;
								frictions[listIndex] = particleData.m_friction;
							}
							collideAndSolveSingleCollidable_hclConvexGeometryShape_hclPinchedContactHandlerCPU(shapeCollidable, collectedPinchEnabledParticles, radii, frictions, simClothInstance, timestep, pinchedContactHandler);
						}
					}
					else
					{
						if (!dynamic)
						{
							const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++masks)
							{
								if (*masks & mask)
									nonPinchIndices[numNonPinch++] = p;
							}
						}
						else
						{
							const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++particleDatas)
							{
								if (particleDatas->m_invMass != 0.0f)
									nonPinchIndices[numNonPinch++] = p;
							}
						}
						collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);
					}

					if (collectedNonPinchEnabledParticles.getSize())
					{
						const hkArray<hclSimClothData::ParticleData>& particleDatas = simClothData->m_particleDatas;
						hkLocalArray<hkReal> radii(numNonPinch);
						hkLocalArray<hkReal> frictions(numNonPinch);
						radii.setSizeUnchecked(numNonPinch);
						frictions.setSizeUnchecked(numNonPinch);
						for (hkUint16 listIndex = 0; listIndex < numNonPinch; listIndex++)
						{
							const hclSimClothData::ParticleData& particleData = particleDatas[collectedNonPinchEnabledParticles[listIndex]];
							radii[listIndex] = particleData.m_radius;
							frictions[listIndex] = particleData.m_friction;
						}
						collideAndSolveSingleCollidable_hclConvexGeometryShape_hclRegularContactHandler(shapeCollidable, collectedNonPinchEnabledParticles, radii, frictions, simClothInstance, timestep, regularContactHandler);
					}
				}
				break;
			case 1:
				{
					const bool collidablePinchDetectionEnabled = collidable.m_pinchDetectionEnabled;
					const hclSimClothData* simClothData = simClothInstance->m_simClothData;
					const int numParticles = simClothData->m_particleDatas.getSize();
					const hclCollidable* shapeCollidable = &simClothInstance->m_runtimeCollidables[i];

					hkUint32 mask = 0;
					if (!dynamic)
					{
						mask = 1 << hkMath::min2(i, 30);
					}

					hkLocalArray<hkUint16> collectedNonPinchEnabledParticles(numParticles);
					hkUint16* nonPinchIndices = collectedNonPinchEnabledParticles.begin();
					int numNonPinch = 0;

					if (collidablePinchDetectionEnabled && doPinchDetection)
					{
						hkLocalArray<hkUint16> collectedPinchEnabledParticles(numParticles);
						hkUint16* pinchIndices = collectedPinchEnabledParticles.begin();
						int numPinch = 0;
						if (!dynamic)
						{
							const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
							const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++masks, ++pinchFlags)
							{
								if (*masks & mask)
								{
									if (*pinchFlags)
										pinchIndices[numPinch++] = p;
									else
										nonPinchIndices[numNonPinch++] = p;
								}
							}
						}
						else
						{
							const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
							const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++pinchFlags, ++particleDatas)
							{
								if (particleDatas->m_invMass != 0.0f)
								{
									if (*pinchFlags)
										pinchIndices[numPinch++] = p;
									else
										nonPinchIndices[numNonPinch++] = p;
								}
							}
						}
						collectedPinchEnabledParticles.setSizeUnchecked(numPinch);
						collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);

						if (collectedPinchEnabledParticles.getSize())
						{
							const hkArray<hclSimClothData::ParticleData>& particleDatas = simClothData->m_particleDatas;
							hclPinchedContactHandlerCPU pinchedContactHandler(simClothInstance, simClothData);
							hkLocalArray<hkReal> radii(numPinch);
							hkLocalArray<hkReal> frictions(numPinch);
							radii.setSizeUnchecked(numPinch);
							frictions.setSizeUnchecked(numPinch);
							for (hkUint16 listIndex = 0; listIndex < numPinch; listIndex++)
							{
								const hclSimClothData::ParticleData& particleData = particleDatas[collectedPinchEnabledParticles[listIndex]];
								radii[listIndex] = particleData.m_radius;
								frictions[listIndex] = particleData.m_friction;
							}
							collideAndSolveSingleCollidable_hclPlaneShape(shapeCollidable, collectedPinchEnabledParticles, radii, frictions, simClothInstance, timestep, pinchedContactHandler);
						}
					}
					else
					{
						if (!dynamic)
						{
							const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++masks)
							{
								if (*masks & mask)
									nonPinchIndices[numNonPinch++] = p;
							}
						}
						else
						{
							const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++particleDatas)
							{
								if (particleDatas->m_invMass != 0.0f)
									nonPinchIndices[numNonPinch++] = p;
							}
						}
						collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);
					}

					if (collectedNonPinchEnabledParticles.getSize())
					{
						const hkArray<hclSimClothData::ParticleData>& particleDatas = simClothData->m_particleDatas;
						hkLocalArray<hkReal> radii(numNonPinch);
						hkLocalArray<hkReal> frictions(numNonPinch);
						radii.setSizeUnchecked(numNonPinch);
						frictions.setSizeUnchecked(numNonPinch);
						for (hkUint16 listIndex = 0; listIndex < numNonPinch; listIndex++)
						{
							const hclSimClothData::ParticleData& particleData = particleDatas[collectedNonPinchEnabledParticles[listIndex]];
							radii[listIndex] = particleData.m_radius;
							frictions[listIndex] = particleData.m_friction;
						}
						collideAndSolveSingleCollidable_hclPlaneShape_hclRegularContactHandler(shapeCollidable, collectedNonPinchEnabledParticles, radii, frictions, simClothInstance, timestep, regularContactHandler);
					}
				}
				break;
			case 0:
				{
					const bool collidablePinchDetectionEnabled = collidable.m_pinchDetectionEnabled;
					const hclSimClothData* simClothData = simClothInstance->m_simClothData;
					const int numParticles = simClothData->m_particleDatas.getSize();
					const hclCollidable* shapeCollidable = &simClothInstance->m_runtimeCollidables[i];

					hkUint32 mask = 0;
					if (!dynamic)
					{
						mask = 1 << hkMath::min2(i, 30);
					}

					hkLocalArray<hkUint16> collectedNonPinchEnabledParticles(numParticles);
					hkUint16* nonPinchIndices = collectedNonPinchEnabledParticles.begin();
					int numNonPinch = 0;

					if (collidablePinchDetectionEnabled && doPinchDetection)
					{
						hkLocalArray<hkUint16> collectedPinchEnabledParticles(numParticles);
						hkUint16* pinchIndices = collectedPinchEnabledParticles.begin();
						int numPinch = 0;
						if (!dynamic)
						{
							const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
							const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++masks, ++pinchFlags)
							{
								if (*masks & mask)
								{
									if (*pinchFlags)
										pinchIndices[numPinch++] = p;
									else
										nonPinchIndices[numNonPinch++] = p;
								}
							}
						}
						else
						{
							const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
							const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++pinchFlags, ++particleDatas)
							{
								if (particleDatas->m_invMass != 0.0f)
								{
									if (*pinchFlags)
										pinchIndices[numPinch++] = p;
									else
										nonPinchIndices[numNonPinch++] = p;
								}
							}
						}
						collectedPinchEnabledParticles.setSizeUnchecked(numPinch);
						collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);

						if (collectedPinchEnabledParticles.getSize())
						{
							const hkArray<hclSimClothData::ParticleData>& particleDatas = simClothData->m_particleDatas;
							hclPinchedContactHandlerCPU pinchedContactHandler(simClothInstance, simClothData);
							hkLocalArray<hkReal> radii(numPinch);
							hkLocalArray<hkReal> frictions(numPinch);
							radii.setSizeUnchecked(numPinch);
							frictions.setSizeUnchecked(numPinch);
							for (hkUint16 listIndex = 0; listIndex < numPinch; listIndex++)
							{
								const hclSimClothData::ParticleData& particleData = particleDatas[collectedPinchEnabledParticles[listIndex]];
								radii[listIndex] = particleData.m_radius;
								frictions[listIndex] = particleData.m_friction;
							}
							collideAndSolveSingleCollidable_hclSphereShape(shapeCollidable, collectedPinchEnabledParticles, radii, frictions, simClothInstance, timestep, pinchedContactHandler);
						}
					}
					else
					{
						if (!dynamic)
						{
							const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++masks)
							{
								if (*masks & mask)
									nonPinchIndices[numNonPinch++] = p;
							}
						}
						else
						{
							const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++particleDatas)
							{
								if (particleDatas->m_invMass != 0.0f)
									nonPinchIndices[numNonPinch++] = p;
							}
						}
						collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);
					}

					if (collectedNonPinchEnabledParticles.getSize())
					{
						const hkArray<hclSimClothData::ParticleData>& particleDatas = simClothData->m_particleDatas;
						hkLocalArray<hkReal> radii(numNonPinch);
						hkLocalArray<hkReal> frictions(numNonPinch);
						radii.setSizeUnchecked(numNonPinch);
						frictions.setSizeUnchecked(numNonPinch);
						for (hkUint16 listIndex = 0; listIndex < numNonPinch; listIndex++)
						{
							const hclSimClothData::ParticleData& particleData = particleDatas[collectedNonPinchEnabledParticles[listIndex]];
							radii[listIndex] = particleData.m_radius;
							frictions[listIndex] = particleData.m_friction;
						}
						collideAndSolveSingleCollidable_hclSphereShape_hclRegularContactHandler(shapeCollidable, collectedNonPinchEnabledParticles, radii, frictions, simClothInstance, timestep, regularContactHandler);
					}
				}
				break;
			case 10:
				{
					const bool collidablePinchDetectionEnabled = collidable.m_pinchDetectionEnabled;
					const hclSimClothData* simClothData = simClothInstance->m_simClothData;
					const int numParticles = simClothData->m_particleDatas.getSize();
					const hclCollidable* shapeCollidable = &simClothInstance->m_runtimeCollidables[i];

					// the landscape shape owns the top bit of the collision masks and is never dynamic
					const hkUint32 mask = 1u << 31;

					hkLocalArray<hkUint16> collectedNonPinchEnabledParticles(numParticles);
					hkUint16* nonPinchIndices = collectedNonPinchEnabledParticles.begin();
					int numNonPinch = 0;

					if (collidablePinchDetectionEnabled && doPinchDetection)
					{
						hkLocalArray<hkUint16> collectedPinchEnabledParticles(numParticles);
						hkUint16* pinchIndices = collectedPinchEnabledParticles.begin();
						int numPinch = 0;
						const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
						const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
						for (hkUint16 p = 0; p < numParticles; ++p, ++masks, ++pinchFlags)
						{
							if (*masks & mask)
							{
								if (*pinchFlags)
									pinchIndices[numPinch++] = p;
								else
									nonPinchIndices[numNonPinch++] = p;
							}
						}
						collectedPinchEnabledParticles.setSizeUnchecked(numPinch);
						collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);

						if (collectedPinchEnabledParticles.getSize())
						{
							const hkArray<hclSimClothData::ParticleData>& particleDatas = simClothData->m_particleDatas;
							hclPinchedContactHandlerCPU pinchedContactHandler(simClothInstance, simClothData);
							hkLocalArray<hkReal> radii(numPinch);
							hkLocalArray<hkReal> frictions(numPinch);
							radii.setSizeUnchecked(numPinch);
							frictions.setSizeUnchecked(numPinch);
							for (hkUint16 listIndex = 0; listIndex < numPinch; listIndex++)
							{
								const hclSimClothData::ParticleData& particleData = particleDatas[collectedPinchEnabledParticles[listIndex]];
								radii[listIndex] = particleData.m_radius;
								frictions[listIndex] = particleData.m_friction;
							}
							collideAndSolveSingleCollidable_hclPointContactPlanesShape_hclPinchedContactHandlerCPU(shapeCollidable, collectedPinchEnabledParticles, radii, frictions, simClothInstance, timestep, pinchedContactHandler);
						}
					}
					else
					{
						const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
						for (hkUint16 p = 0; p < numParticles; ++p, ++masks)
						{
							if (*masks & mask)
								nonPinchIndices[numNonPinch++] = p;
						}
						collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);
					}

					if (collectedNonPinchEnabledParticles.getSize())
					{
						const hkArray<hclSimClothData::ParticleData>& particleDatas = simClothData->m_particleDatas;
						hkLocalArray<hkReal> radii(numNonPinch);
						hkLocalArray<hkReal> frictions(numNonPinch);
						radii.setSizeUnchecked(numNonPinch);
						frictions.setSizeUnchecked(numNonPinch);
						for (hkUint16 listIndex = 0; listIndex < numNonPinch; listIndex++)
						{
							const hclSimClothData::ParticleData& particleData = particleDatas[collectedNonPinchEnabledParticles[listIndex]];
							radii[listIndex] = particleData.m_radius;
							frictions[listIndex] = particleData.m_friction;
						}
						collideAndSolveSingleCollidable_hclPointContactPlanesShape_hclRegularContactHandler(shapeCollidable, collectedNonPinchEnabledParticles, radii, frictions, simClothInstance, timestep, regularContactHandler);
					}
				}
				break;
			case 11:
				{
					const bool collidablePinchDetectionEnabled = collidable.m_pinchDetectionEnabled;
					const hclSimClothData* simClothData = simClothInstance->m_simClothData;
					const int numParticles = simClothData->m_particleDatas.getSize();
					const hclCollidable* shapeCollidable = &simClothInstance->m_runtimeCollidables[i];

					hkUint32 mask = 0;
					if (!dynamic)
					{
						mask = 1 << hkMath::min2(i, 30);
					}

					hkLocalArray<hkUint16> collectedNonPinchEnabledParticles(numParticles);
					hkUint16* nonPinchIndices = collectedNonPinchEnabledParticles.begin();
					int numNonPinch = 0;

					if (collidablePinchDetectionEnabled && doPinchDetection)
					{
						hkLocalArray<hkUint16> collectedPinchEnabledParticles(numParticles);
						hkUint16* pinchIndices = collectedPinchEnabledParticles.begin();
						int numPinch = 0;
						if (!dynamic)
						{
							const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
							const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++masks, ++pinchFlags)
							{
								if (*masks & mask)
								{
									if (*pinchFlags)
										pinchIndices[numPinch++] = p;
									else
										nonPinchIndices[numNonPinch++] = p;
								}
							}
						}
						else
						{
							const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
							const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++pinchFlags, ++particleDatas)
							{
								if (particleDatas->m_invMass != 0.0f)
								{
									if (*pinchFlags)
										pinchIndices[numPinch++] = p;
									else
										nonPinchIndices[numNonPinch++] = p;
								}
							}
						}
						collectedPinchEnabledParticles.setSizeUnchecked(numPinch);
						collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);

						if (collectedPinchEnabledParticles.getSize())
						{
							const hkArray<hclSimClothData::ParticleData>& particleDatas = simClothData->m_particleDatas;
							hclPinchedContactHandlerCPU pinchedContactHandler(simClothInstance, simClothData);
							hkLocalArray<hkReal> radii(numPinch);
							hkLocalArray<hkReal> frictions(numPinch);
							radii.setSizeUnchecked(numPinch);
							frictions.setSizeUnchecked(numPinch);
							for (hkUint16 listIndex = 0; listIndex < numPinch; listIndex++)
							{
								const hclSimClothData::ParticleData& particleData = particleDatas[collectedPinchEnabledParticles[listIndex]];
								radii[listIndex] = particleData.m_radius;
								frictions[listIndex] = particleData.m_friction;
							}
							collideAndSolveSingleCollidable_hclConvexPlanesShape_hclPinchedContactHandlerCPU(shapeCollidable, collectedPinchEnabledParticles, radii, frictions, simClothInstance, timestep, pinchedContactHandler);
						}
					}
					else
					{
						if (!dynamic)
						{
							const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++masks)
							{
								if (*masks & mask)
									nonPinchIndices[numNonPinch++] = p;
							}
						}
						else
						{
							const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
							for (hkUint16 p = 0; p < numParticles; ++p, ++particleDatas)
							{
								if (particleDatas->m_invMass != 0.0f)
									nonPinchIndices[numNonPinch++] = p;
							}
						}
						collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);
					}

					if (collectedNonPinchEnabledParticles.getSize())
					{
						const hkArray<hclSimClothData::ParticleData>& particleDatas = simClothData->m_particleDatas;
						hkLocalArray<hkReal> radii(numNonPinch);
						hkLocalArray<hkReal> frictions(numNonPinch);
						radii.setSizeUnchecked(numNonPinch);
						frictions.setSizeUnchecked(numNonPinch);
						for (hkUint16 listIndex = 0; listIndex < numNonPinch; listIndex++)
						{
							const hclSimClothData::ParticleData& particleData = particleDatas[collectedNonPinchEnabledParticles[listIndex]];
							radii[listIndex] = particleData.m_radius;
							frictions[listIndex] = particleData.m_friction;
						}
						collideAndSolveSingleCollidable_hclConvexPlanesShape_hclRegularContactHandler(shapeCollidable, collectedNonPinchEnabledParticles, radii, frictions, simClothInstance, timestep, regularContactHandler);
					}
				}
				break;
			default:
				break;
			}
		}
	}
}
}   // namespace ns_iterateCollidables
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x142031890  Havok/cloth/internal/cloth/operator/simulate/collideandsolve/hclcollideandsolvetaskcollect.cxx:459
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_collectParticles_hclTaperedCapsuleShape {
#define HK_DISABLE_MATH_CONSTRUCTORS

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	inline hkLocalArray(int capacity)
		: m_initialCapacity(capacity)
	{
		this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	inline ~hkLocalArray()
	{
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	T* m_localMemory;
	int m_initialCapacity;
};

class hclShape
{
public:
	uint64_t unk00;
	uint64_t unk08;
};

class hclTaperedCapsuleShape : public hclShape
{
public:
	class BoundingVolume
	{
	public:
		BoundingVolume(const hclTaperedCapsuleShape& shape, const hkSimdFloat32& radius, const hkTransformf& transform);

		// Q14: stand-in inline member (the real test is inlined in the game): the particle lies inside the volume's box
		inline bool canCollide(const hkVector4f& position) const
		{
			return m_aabb.containsPoint(position) != 0;
		}

		hkAabb m_aabb;
	};
};

class hclCollidable
{
public:
	uint64_t unk00;
	uint64_t unk08;
	const char* m_name;
	hkTransformf m_transform;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkBool m_pinchDetectionEnabled;
	hkInt8 m_pinchDetectionPriority;
	hkReal m_pinchDetectionRadius;
	const hclShape* m_shape;
};

class hclSimClothData
{
public:
	struct ParticleData
	{
		hkReal m_mass;
		hkReal m_invMass;
		hkReal m_radius;
		hkReal m_friction;
	};

	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t m_name_m_stringAndFlag;
	hkArray<ParticleData> m_particleDatas;
	uint64_t m_fixedParticles_m_data;
	uint64_t unk50;
	uint64_t m_triangleIndices_m_data;
	uint64_t unk60;
	uint64_t m_triangleFlips_m_data;
	uint64_t unk70;
	uint64_t unk78;
	uint64_t unk80;
	uint64_t m_collidableTransformMap_m_transformIndices_m_data;
	uint64_t unk90;
	uint64_t m_collidableTransformMap_m_offsets_m_data;
	uint64_t unkA0;
	uint64_t m_perInstanceCollidables_m_data;
	uint64_t unkB0;
	uint64_t m_staticConstraintSets_m_data;
	uint64_t unkC0;
	uint64_t m_antiPinchConstraintSets_m_data;
	uint64_t unkD0;
	uint64_t m_simClothPoses_m_data;
	uint64_t unkE0;
	uint64_t m_actions_m_data;
	uint64_t unkF0;
	hkArray<hkUint32> m_staticCollisionMasks;
	hkArray<hkBool> m_perParticlePinchDetectionEnabledFlags;
	uint64_t m_collidablePinchingDatas_m_data;
	uint64_t unk120;
	hkUint16 m_minPinchedParticleIndex;
	hkUint16 m_maxPinchedParticleIndex;
	hkUint32 m_maxCollisionPairs;
	hkReal m_maxParticleRadius;
};

struct ContactPoint
{
	hkVector4f m_contactPoint;
	hkVector4f m_contactNormal;
	hkVector4f m_collidableVelocity;
};

struct hclContactPointSet
{
	ContactPoint* m_contactData;
	uint64_t m_particleIndices;
	hkBool* m_isPinched;
	hkBool* m_wasContacted;
	hkInt8* m_priorities;
	uint64_t unk28;
};

class hclCollisionTriangles;
class hclCollisionConvexes;
class hclSimClothInstance
{
public:
	uint64_t unk00;
	uint64_t unk08;
	const hclSimClothData* m_simClothData;
	hkArray<hkVector4f> m_particlePositions;
	hkArray<hkVector4f> m_particlePositionsPrevious;
	hkArray<hkVector4f> m_particleNormals;
	hkAabb m_particlesAabb;
	hkAabb m_collisionParticlesAabb;
	hkAabb m_landscapeCollisionParticlesAabb;
	hkArray<hkUint64> m_constraintInstanceDatas;
	hkArray<hkUint64> m_antiPinchConstraintInstanceDatas;
	hkArray<hclCollidable*> m_instanceCollidables;
	hkArray<const hclCollidable*> m_worldCollidables;
	hclCollidable* m_landscapePlanes;
	hclCollisionTriangles* m_landscapeTriangles;
	hclCollisionConvexes* m_landscapeConvexes;
	float m_lastTimeStepUsed;
	float m_effectiveGlobalDampingInv;
	hkArray<const void*> m_actions;
	hkTransformf m_previousTransferWorldFromModel;
	hkVector4f* m_forceAccumulator;
	hkArray<const void*> m_allActions;
	hkArray<int> m_allActionIds;
	hclContactPointSet m_contactPointSet;
	int m_runtimeCollidablesSize;
	int m_runtimeCollidablesCapacity;
	hclCollidable* m_runtimeCollidables;
};

class hclPinchedContactHandlerCPU
{
public:
	hkBool* m_isPinched;
	hkBool* m_wasContacted;
	hkInt8* m_priorities;
	ContactPoint* m_contactData;
	hkUint16 m_firstParticle;
};

void hclSinkParticle(hkUint16 particleIndex, hkReal radius, hkReal friction, hkReal timestep);
void hclSinkHandler(const hkBool* isPinched, const hkBool* wasContacted, const hkInt8* priorities, const ContactPoint* contactData, hkUint16 firstParticle);

// Q14: stand-in body (the game's own body is matched separately): it only reads the particle lists
void collideAndSolveSingleCollidable_hclTaperedCapsuleShape_hclPinchedContactHandlerCPU(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclPinchedContactHandlerCPU& contactHandler)
{
	hclSinkHandler(contactHandler.m_isPinched, contactHandler.m_wasContacted, contactHandler.m_priorities, contactHandler.m_contactData, contactHandler.m_firstParticle);
	for (int i = 0; i < particles.getSize(); i++)
	{
		hclSinkParticle(particles[i], radii[i], frictions[i], timestepf);
	}
}

// Q14: stand-in body (the game's own body is matched separately): it only reads the particle lists
void collideAndSolveSingleCollidable_hclTaperedCapsuleShape_hclRegularContactHandler(const hclCollidable* pCollidable, const hkArray<hkUint16>& particles, const hkArray<hkReal>& radii, const hkArray<hkReal>& frictions, hclSimClothInstance* simClothInstance, float timestepf, hclRegularContactHandler& contactHandler)
{
	for (int i = 0; i < particles.getSize(); i++)
	{
		hclSinkParticle(particles[i], radii[i], frictions[i], timestepf);
	}
}

// src: PC_PDB_2019 0x142031890
template <typename TShape>
void _collectParticles(int collidableIndex, bool dynamic, hclSimClothInstance* simClothInstance, float timestep, bool collidablePinchDetectionEnabled, bool doPinchDetection)
{
	const hclSimClothData* simClothData = simClothInstance->m_simClothData;
	const int numParticles = simClothData->m_particleDatas.getSize();
	const hclCollidable* collidable = &simClothInstance->m_runtimeCollidables[collidableIndex];

	typename TShape::BoundingVolume boundingVol(*static_cast<const TShape*>(collidable->m_shape), hkSimdFloat32::fromFloat(simClothData->m_maxParticleRadius), collidable->m_transform);

	hkUint32 mask = 0;
	if (!dynamic)
	{
		mask = 1 << hkMath::min2(collidableIndex, 30);
	}

	hkLocalArray<hkUint16> collectedNonPinchEnabledParticles(numParticles);
	hkUint16* nonPinchIndices = collectedNonPinchEnabledParticles.begin();
	int numNonPinch = 0;

	if (collidablePinchDetectionEnabled && doPinchDetection)
	{
		hkLocalArray<hkUint16> collectedPinchEnabledParticles(numParticles);
		hkUint16* pinchIndices = collectedPinchEnabledParticles.begin();
		int numPinch = 0;
		if (!dynamic)
		{
			const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
			const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
			const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
			for (hkUint16 p = 0; p < numParticles; ++p, ++positions, ++masks, ++pinchFlags)
			{
				if ((*masks & mask) && boundingVol.canCollide(*positions))
				{
					if (*pinchFlags)
						pinchIndices[numPinch++] = p;
					else
						nonPinchIndices[numNonPinch++] = p;
				}
			}
		}
		else
		{
			const hkBool* pinchFlags = simClothData->m_perParticlePinchDetectionEnabledFlags.begin();
			const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
			const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
			for (hkUint16 p = 0; p < numParticles; ++p, ++positions, ++pinchFlags, ++particleDatas)
			{
				if (boundingVol.canCollide(*positions) && particleDatas->m_invMass != 0.0f)
				{
					if (*pinchFlags)
						pinchIndices[numPinch++] = p;
					else
						nonPinchIndices[numNonPinch++] = p;
				}
			}
		}

		collectedPinchEnabledParticles.setSizeUnchecked(numPinch);
		collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);

		if ((unsigned int)numPinch > 0)
		{
			hclPinchedContactHandlerCPU pinchedContactHandler;
			pinchedContactHandler.m_isPinched = simClothInstance->m_contactPointSet.m_isPinched;
			pinchedContactHandler.m_wasContacted = simClothInstance->m_contactPointSet.m_wasContacted;
			pinchedContactHandler.m_priorities = simClothInstance->m_contactPointSet.m_priorities;
			pinchedContactHandler.m_contactData = simClothInstance->m_contactPointSet.m_contactData;
			pinchedContactHandler.m_firstParticle = simClothData->m_minPinchedParticleIndex;
			const int numParticlesToSolve = collectedPinchEnabledParticles.getSize();
			hkLocalArray<hkReal> radii(numParticlesToSolve);
			hkLocalArray<hkReal> frictions(numParticlesToSolve);
			radii.setSizeUnchecked(numParticlesToSolve);
			frictions.setSizeUnchecked(numParticlesToSolve);
			hkUint16 i = 0;
			if (numParticlesToSolve > 0)
			{
				const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
				for (; i < numParticlesToSolve; ++i)
				{
					const hclSimClothData::ParticleData& particleData = particleDatas[collectedPinchEnabledParticles[i]];
					radii[i] = particleData.m_radius;
					frictions[i] = particleData.m_friction;
				}
			}
			collideAndSolveSingleCollidable_hclTaperedCapsuleShape_hclPinchedContactHandlerCPU(collidable, collectedPinchEnabledParticles, radii, frictions, simClothInstance, timestep, pinchedContactHandler);
		}
	}
	else
	{
		if (!dynamic)
		{
			const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
			const hkUint32* masks = simClothData->m_staticCollisionMasks.begin();
			for (hkUint16 p = 0; p < numParticles; ++p, ++positions, ++masks)
			{
				if ((*masks & mask) && boundingVol.canCollide(*positions))
					nonPinchIndices[numNonPinch++] = p;
			}
		}
		else
		{
			const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
			const hkVector4f* positions = simClothInstance->m_particlePositions.begin();
			for (hkUint16 p = 0; p < numParticles; ++p, ++particleDatas, ++positions)
			{
				if (boundingVol.canCollide(*positions) && particleDatas->m_invMass != 0.0f)
					nonPinchIndices[numNonPinch++] = p;
			}
		}
		collectedNonPinchEnabledParticles.setSizeUnchecked(numNonPinch);
	}

	if ((unsigned int)numNonPinch > 0)
	{
		hclRegularContactHandler regularContactHandler;
		const int numParticlesToSolve = collectedNonPinchEnabledParticles.getSize();
		hkLocalArray<hkReal> radii(numParticlesToSolve);
		hkLocalArray<hkReal> frictions(numParticlesToSolve);
		radii.setSizeUnchecked(numParticlesToSolve);
		frictions.setSizeUnchecked(numParticlesToSolve);
		if (numParticlesToSolve > 0)
		{
			const hclSimClothData::ParticleData* particleDatas = simClothData->m_particleDatas.begin();
			for (hkUint16 i = 0; i < numParticlesToSolve; ++i)
			{
				const hclSimClothData::ParticleData& particleData = particleDatas[collectedNonPinchEnabledParticles[i]];
				radii[i] = particleData.m_radius;
				frictions[i] = particleData.m_friction;
			}
		}
		collideAndSolveSingleCollidable_hclTaperedCapsuleShape_hclRegularContactHandler(collidable, collectedNonPinchEnabledParticles, radii, frictions, simClothInstance, timestep, regularContactHandler);
	}
}

template void _collectParticles<hclTaperedCapsuleShape>(int collidableIndex, bool dynamic, hclSimClothInstance* simClothInstance, float timestep, bool collidablePinchDetectionEnabled, bool doPinchDetection);
}   // namespace ns_collectParticles_hclTaperedCapsuleShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
