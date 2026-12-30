// Functions of Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Manifold in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "types/hknpMaterialLibrary.h"

// @f4 0x141a8a490  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Manifold.cpp:60
namespace ns_hknpCharacterProxy_refreshManifold {
// Rebuilds the character proxy's contact manifold from a closest-points query
// against the proxy shape, then folds the hits into the manifold.

extern "C" const hkVector4f g_vectorfConstants_2_m128_f32_0;  // the constant vector passed as the cast path


// src: PDB 1.10.155
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
	enum Preset
	{
		INVALID = 0xffff,
		PRESET_DEFAULT = 0
	};

	hknpMaterialId() {}
	hknpMaterialId(Preset aePreset) : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
	enum Preset
	{
		INVALID = 0x7fffffff,
		PRESET_WORLD = 0
	};

	hknpBodyId() {}
	hknpBodyId(Preset aePreset) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

class hknpCollisionFilter;

// src: PDB 1.10.155
struct hknpQueryFilterData
{
	hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155
struct hknpCollisionQuery
{
	hknpCollisionQuery()
	{
		m_filter = 0;
		m_levelOfDetail = 0;
	}

	hkPadSpu<hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkUint8 m_levelOfDetail;
};

// src: PDB 1.10.155
struct hknpClosestPointsQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;    // 0x20
	hkPadSpu<float> m_maxDistance;         // 0x28
	hkPadSpu<const hknpBody*> m_body;      // 0x30
};

// src: PDB 1.10.155
struct hknpCollisionQueryType
{
	enum Enum
	{
		UNDEFINED = 0
	};
};

// src: PDB 1.10.155
struct hknpCollisionResult
{
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hkUint32> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	hknpCollisionResult() { clear(); }

	void clear()
	{
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_position.setZero();
		m_normal.setZero();
		m_hitResult = 0;
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::INVALID;
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::INVALID;
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
	}

	hkVector4 m_position;
	hkVector4 m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

// src: PDB 1.10.155
class hknpCollisionFilter
{
public:
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		const hknpBody* m_body;
		const hknpShape* m_rootShape;
		const hknpShape* m_parentShape;
		unsigned int m_shapeKey;
		const hknpShape* m_shape;
	};
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/Collector/hknpCollisionQueryCollector.h
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	// HK_DECLARE_CLASS_ALLOCATOR (HK_FORCE_INLINE in the SDK): frees sizeof(this class), size parameter unnamed
	__forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
	__forceinline void __cdecl operator delete(void* p, hk_size_t) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpCollisionQueryCollector)); } }
	__forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
	__forceinline void __cdecl operator delete(void*, void*) {}

	hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); }
	virtual ~hknpCollisionQueryCollector() {}
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& hit) = 0;
	virtual bool hasHit() const = 0;
	virtual int getNumHits() const = 0;
	virtual const hknpCollisionResult* getHits() const = 0;

	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/Collector/hknpAllHitsCollector.h (+ .inl: HK_FORCE_INLINE
// constructor and destructor, both call reset())
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
	// HK_DECLARE_CLASS_ALLOCATOR: one per class, frees sizeof(this class)
	__forceinline void __cdecl operator delete(void* p, hk_size_t) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpAllHitsCollector)); } }
	__forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
	__forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
	__forceinline void __cdecl operator delete(void*, void*) {}

	__forceinline hknpAllHitsCollector() { reset(); }
	__forceinline ~hknpAllHitsCollector() { reset(); }

	virtual void reset() { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); m_hits.clear(); }
	virtual void addHit(const hknpCollisionResult& hit);
	virtual bool hasHit() const;
	virtual int getNumHits() const;
	virtual const hknpCollisionResult* getHits() const;

	hkInplaceArray<hknpCollisionResult, 10, hkContainerHeapAllocator> m_hits;
};


// src: PDB 1.10.155
struct hknpBodyManager
{
	hkUint8 unknown000[0x10];                                       // 0x000
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;           // 0x010

	const hknpBody& getBody(hknpBodyId id) const { return m_bodies[(int)id.valueUnchecked()]; }
};

// src: PDB 1.10.155
class hknpThreadSafetyCheck
{
public:
	void acquireReadAccess();
	void releaseReadAccess();

	hkUint8 unknown000[0x30];   // 0x00 state and critical section
	hkBool m_enabled;            // 0x30
	hkUint8 unknown034[4];       // 0x34

	// src: PDB 1.10.155 (the scoped read accessor and its reference member)
	template <int ACCESS>
	struct Accessor;

	template <>
	struct Accessor<0>
	{
		Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
		~Accessor() { m_owner.releaseReadAccess(); }

		hknpThreadSafetyCheck& m_owner;
	};
};

// src: PDB 1.10.155
struct hknpModifierManager
{
	hkUint8 unknown000[0x5e8];                            // 0x000
	hknpCollisionFilter* m_collisionFilter;         // 0x5e8
};

// src: PDB 1.10.155
class hknpWorld : public hkReferencedObject
{
public:
	void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform,
		hknpCollisionQueryCollector* collector) const;

	const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
	{
		hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
		return m_bodyManager.getBody(bodyId);
	}

	hknpBodyManager m_bodyManager;                           // 0x010
	hkUint8 unknown030[0x120];                               // 0x030
	hknpModifierManager* m_modifierManager;                  // 0x150
	hkUint8 unknown158[0x470];                               // 0x158
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;            // 0x5c8
	hkUint8 unknown5d0[0xc0];                                // 0x5d0
	mutable hknpThreadSafetyCheck m_threadSafetyCheck;       // 0x690
};

// src: PDB 1.10.155
class hknpCharacterProxy : public hkReferencedObject
{
public:
	// src: PDB 1.10.155
	struct TriggerShape
	{
		hknpBodyId m_bodyId;      // 0x00
		hkUint32 m_shapeKey;      // 0x04
		hkBool m_isOverlapping;   // 0x08
	};

	void refreshManifold(hknpAllHitsCollector& startCollector);

	hkUint8 unknown010[0x10];                              // 0x010  contact manifold
	const hknpShape* m_shape;                              // 0x020
	hkUint64 m_userData;                                   // 0x028
	hknpBodyId m_bodyId;                                   // 0x030
	hkUint32 m_collisionFilterInfo;                        // 0x034
	hknpWorld* m_world;                                    // 0x038
	hkTransformf m_transform;                              // 0x040
	hkUint8 unknown080[0x60];                              // 0x080
	hkReal m_keepDistance;                                 // 0x0e0
	hkReal m_keepContactTolerance;                         // 0x0e4
};

// src: PDB 1.10.155
class hknpCharacterProxyInternals : public hknpCharacterProxy
{
public:
	// src: PDB 1.10.155
	struct TriggerHit
	{
		hknpCharacterProxy::TriggerShape m_trigger;   // 0x00
		hkReal m_fraction;                            // 0x0c
	};

	// src: PDB 1.10.155
	class QueryCollector : public hknpCollisionQueryCollector
	{
	public:
		QueryCollector(hknpAllHitsCollector* collector, const hknpMaterialLibrary* materialLibrary,
			bool collectTriggerHits);

		virtual void reset();
		virtual void addHit(const hknpCollisionResult& hit);
		virtual bool hasHit() const;
		virtual int getNumHits() const;
		virtual const hknpCollisionResult* getHits() const;

		hkInplaceArray<TriggerHit, 4, hkContainerHeapAllocator> m_triggerHits;  // 0x20
		hknpAllHitsCollector* m_collector;                                      // 0x70
		const hknpMaterialLibrary* m_materialLibrary;                           // 0x78
		hkBool m_collectTriggerHits;                                            // 0x80
	};

	void validateManifold();
	void updateManifold(const hknpAllHitsCollector& startCollector, const hknpAllHitsCollector& castCollector,
		const hkVector4f& castPath);
};

// src: PC_PDB_2019 0x141a8a490
void hknpCharacterProxy::refreshManifold(hknpAllHitsCollector& startCollector)
{
	static_cast<hknpCharacterProxyInternals*>(this)->validateManifold();

	const hknpMaterialLibrary* materialLibrary;   // read under the lock, used for the wrapper below
	{
		hknpWorld* world = m_world;
		hknpThreadSafetyCheck::Accessor<0> access(world->m_threadSafetyCheck);
		materialLibrary = world->m_materialLibrary;
	}

	hknpCharacterProxyInternals::QueryCollector startCollectorWrapper(&startCollector, materialLibrary, false);
	startCollector.reset();

	hknpClosestPointsQuery query;
	query.m_maxDistance = m_keepContactTolerance + m_keepDistance;
	query.m_shape = m_shape;
	query.m_body = 0;

	hknpCollisionFilter* collisionFilter;   // read under the lock, stored into the query below
	{
		hknpWorld* world = m_world;
		hknpThreadSafetyCheck::Accessor<0> access(world->m_threadSafetyCheck);
		collisionFilter = world->m_modifierManager->m_collisionFilter;
	}
	query.m_filter = collisionFilter;
	query.m_filterData.m_collisionFilterInfo = m_collisionFilterInfo;

	query.m_body = m_bodyId.isValid() ? &m_world->getBodyUnchecked(m_bodyId) : 0;

	m_world->getClosestPoints(query, m_transform, &startCollectorWrapper);

	hknpAllHitsCollector castCollector;

	static_cast<hknpCharacterProxyInternals*>(this)->updateManifold(startCollector, castCollector, g_vectorfConstants_2_m128_f32_0);
}
}   // namespace ns_hknpCharacterProxy_refreshManifold

// @f4 0x141a8b550  Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Manifold.cpp:407
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpCharacterProxyInternals_compareContacts {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpMotion {
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkUint16 m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned m_solverId;
    hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
    hkUint16 m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex, m_spaceSplitterWeight;
    hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
        m_previousStepAngularVelocity;

    void getPointVelocity(const hkVector4f& point, hkVector4f& velocity) const {
        hkVector4f offset, angular;
        offset.setSub(point, m_centerOfMassAndMassFactor);
        angular._setRotatedDir(m_orientation, m_angularVelocity);
        velocity.setCross(angular, offset);
        velocity.add(m_linearVelocity);
    }
};
class hknpThreadSafetyCheck {
  public:
    template <int Mode> struct Accessor;
    void acquireReadAccess();
    void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
    hknpThreadSafetyCheck& m_owner;
    Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    ~Accessor() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
    hknpWorld* m_world;
    void* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_state[168];
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[int(id.value())]; }
};
struct hknpMotionManager {
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    const hknpMotion& getMotion(hknpMotionId id) const { return m_motions[int(id.value())]; }
};
struct hknpWorld {
    char m_referenceObject[16];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_worldState[1440];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    const hknpBody& getBody(hknpBodyId id) const {
        hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
        const hknpBody& body = m_bodyManager.getBody(id);
        return body;
    }
    const hknpMotion& getMotion(hknpMotionId id) const {
        hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
        const hknpMotion& motion = m_motionManager.getMotion(id);
        return motion;
    }
};

class hknpCharacterProxy : public hkReferencedObject {
  public:
    struct Contact {
        hkVector4f m_position, m_normal;
        float m_distance, m_fraction;
        hknpBodyId m_bodyB;
        unsigned m_shapeKeyB, m_shapeKeyA, m_collisionFilterInfoB;
    };
    hkArray<Contact> m_manifold;
    const hknpShape* m_shape;
    hkUlong m_userData;
    hknpBodyId m_bodyId;
    unsigned m_collisionFilterInfo;
    hknpWorld* m_world;
    hkTransformf m_transform;
    hkAabb m_aabb;
    hkVector4f m_velocity, m_lastDisplacement;
    float m_dynamicFriction, m_staticFriction;
    hkVector4f m_up;
    float m_keepDistance, m_keepContactTolerance, m_contactAngleSensitivity;
};
class hknpCharacterProxyInternals : public hknpCharacterProxy {
  public:
    float compareContacts(const Contact&, const Contact&) const;
};

// src: PC_PDB_2019 0x141a8b550
float hknpCharacterProxyInternals::compareContacts(const Contact& contactA, const Contact& contactB) const {
    float bodyPenalty = 100000.0f;
    hkSimdFloat32 angle =
        (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - contactA.m_normal.dot<3>(contactB.m_normal)) *
        hkSimdFloat32::fromFloat(m_contactAngleSensitivity * m_contactAngleSensitivity);
    hkSimdFloat32 distance = hkSimdFloat32::fromFloat(contactA.m_distance - contactB.m_distance);
    distance.mul(distance);
    const hknpBody& bodyA = m_world->getBody(contactA.m_bodyB);
    const hknpBody& bodyB = m_world->getBody(contactB.m_bodyB);
    const hknpMotion& motionA = m_world->getMotion(bodyA.m_motionId);
    const hknpMotion& motionB = m_world->getMotion(bodyB.m_motionId);
    hkVector4f velA, velB, delta;
    motionA.getPointVelocity(contactA.m_position, velA);
    motionB.getPointVelocity(contactB.m_position, velB);
    if (bodyA.m_id == bodyB.m_id)
        bodyPenalty = 0.0f;
    delta.setSub(velA, velB);
    return 0.1f * delta.lengthSquared<3>().getReal() + 10.0f * angle.getReal() + distance.getReal() +
           bodyPenalty;
}
}   // namespace ns_hknpCharacterProxyInternals_compareContacts
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141a8b9f0  Havok/common/base/container/localarray/hklocalarray.h:35
// class key unknown (no RTTI)
struct hknpCharacterProxyContact {
    unsigned char data[0x40];
};

template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x141a8b9f0
template <>
hkLocalArray<hknpCharacterProxyContact>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpCharacterProxyContact>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
