// Functions of game/ai/combat/BeamProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "TESObjectREFR.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x140fa4220  game/ai/combat/BeamProjectile.cpp:65
namespace ns_BeamProjectile_ctor {
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class Projectile : public TESObjectREFR {
    char projectileState[0x160];
public:
    Projectile();
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> struct BSTArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    void Initialize() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&count);
    }
};


struct BeamProjectileImpactEvent;
struct BSProceduralGeomEvent;
template<class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event> *> sinks, pendingRegisters, pendingUnregisters;
    unsigned char notifying;
public:
    BSTEventSource() {
        lock.owningThread = 0;
        lock.lockCount = 0;
        lock;
        sinks.Initialize();
        pendingRegisters.Initialize();
        pendingUnregisters.Initialize();
        notifying = 0;
    }
};
class ProjectileLaunchData {
    char launchState[160];
public:
    ProjectileLaunchData();
};
class bhkCollisionQueryResultHandle {
    unsigned __int64 value;
public:
    bhkCollisionQueryResultHandle() : value(~0ULL) {}
};
class BeamProjectile : public Projectile, public BSTEventSource<BeamProjectileImpactEvent>,
                       public BSTEventSink<BSProceduralGeomEvent> {
    ProjectileLaunchData LaunchData;
    bhkCollisionQueryResultHandle hCastResult;
    float fBaseModelLength;
    bool bTransformSet, bQueueUncull, bDealtDamage;
public:
    BeamProjectile();
    virtual ~BeamProjectile();
};

// src: PC_PDB_2019 0x140fa4220
BeamProjectile::BeamProjectile() {
    fBaseModelLength = 0.0f;
    bTransformSet = false;
    bQueueUncull = false;
    bDealtDamage = false;
    cFormType = 0x45;
}
}   // namespace ns_BeamProjectile_ctor

// @f4 0x140fa4350  game/ai/combat/BeamProjectile.cpp:71
namespace ns_BeamProjectile_ctor_ProjectileLaunchData {
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class ProjectileLaunchData;
class Projectile : public TESObjectREFR {
    char projectileState[0x160];
public:
    Projectile(const ProjectileLaunchData&);
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> struct BSTArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    void Initialize() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&count);
    }
};


struct BeamProjectileImpactEvent;
struct BSProceduralGeomEvent;
template<class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event> *> sinks, pendingRegisters, pendingUnregisters;
    unsigned char notifying;
public:
    BSTEventSource() {
        lock.owningThread = 0;
        lock.lockCount = 0;
        lock;
        sinks.Initialize();
        pendingRegisters.Initialize();
        pendingUnregisters.Initialize();
        notifying = 0;
    }
};
class ProjectileLaunchData {
    char launchState[160];
public:
    ProjectileLaunchData(const ProjectileLaunchData&);
};
class bhkCollisionQueryResultHandle {
    unsigned __int64 value;
public:
    bhkCollisionQueryResultHandle() : value(~0ULL) {}
};
class BeamProjectile : public Projectile, public BSTEventSource<BeamProjectileImpactEvent>,
                       public BSTEventSink<BSProceduralGeomEvent> {
    ProjectileLaunchData LaunchData;
    bhkCollisionQueryResultHandle hCastResult;
    float fBaseModelLength;
    bool bTransformSet, bQueueUncull, bDealtDamage;
public:
    BeamProjectile(const ProjectileLaunchData&);
    virtual ~BeamProjectile();
};

// src: PC_PDB_2019 0x140fa4350
BeamProjectile::BeamProjectile(const ProjectileLaunchData& arLaunchData)
    : Projectile(arLaunchData), LaunchData(arLaunchData) {
    fBaseModelLength = 0.0f;
    bTransformSet = false;
    bQueueUncull = false;
    bDealtDamage = false;
    cFormType = 0x45;
}
}   // namespace ns_BeamProjectile_ctor_ProjectileLaunchData

// @f4 0x140fa66a0  bshavok/bhkWorld.h:763
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
    void setEndPoints(const hkVector4f& start, const hkVector4f& end) {

        hkVector4f delta;
        delta.setSub(end, start);
        setOriginDirection(start,delta,hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    void setOriginDirection(const hkVector4f& start, const hkVector4f& direction, const hkSimdFloat32& fraction) {
        hkVector4f dir;
        dir.setXYZ_W(direction,fraction);
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        m_direction = dir;
        m_invDirection = inv;
        m_origin = start;
    }
};
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hkHandle<unsigned short,0xffff,struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData() : m_materialId(hkHandle<unsigned short,0xffff,struct MaterialTag>::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() { m_filter=0; m_levelOfDetail=0; }
};
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
        hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
        void reset() {
            m_bodyId = m_bodyId.invalid(); m_shapeKey = ~0u; m_shapeMaterialId = m_shapeMaterialId.invalid();
            m_shapeCollisionFilterInfo = 0; m_shapeUserData = 0;
        }
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0; m_hitResult = 0;
        m_position.setZero(); m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset(); m_hitBodyInfo.reset();
    }
};

struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
    hknpRayCastQuery() : m_flags(0) {}
};
class hknpBSWorld : public hkReferencedObject {};
class hknpCollisionQueryCollector;
class bhkCollisionQueryRequest {
public:
    hkVector4f from, to;
    char queryOptions[0x20];
    unsigned filter;
};
class bhkWorld {
public:
    char worldState[0x60];
    hknpBSWorld *world;
};
class bhkPickData {
public:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;
    bhkPickData(const bhkCollisionQueryRequest& arRequest, bhkWorld* apWorld);
};

// src: PC_PDB_2019 0x140fa66a0
bhkPickData::bhkPickData(const bhkCollisionQueryRequest& arRequest, bhkWorld* apWorld) : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3),
        IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {
        npCastQuery.m_filterData.m_collisionFilterInfo = arRequest.filter;
        npCastQuery.m_ray.setEndPoints(arRequest.from, arRequest.to);
        spCastWorld = apWorld ? apWorld->world : 0;
    }
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
