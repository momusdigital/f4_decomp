// Functions of shared/havok/TEShavokUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include "NiObject.h"
#include "NiRefObject.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/bhkPhysicsSystem.h"
#include "types/NiCollisionObject.h"
#include "types/bhkNPCollisionObjectBase.h"

// @f4 0x14063bfc0  shared/havok/TEShavokUtilities.cpp:459
namespace ns_TESHavokUtilities_SetTelekinesisObject {

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

class hknpBodyManager
{
public:
    template <class T>
    void setProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue);
};

class hknpWorld
{
public:
    unsigned char pad00[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char pad11[0x67f];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    struct WriteGuard
    {
        hknpThreadSafetyCheck* check;
        WriteGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireWriteAccess(); }
        ~WriteGuard() { check->releaseWriteAccess(); }
    };

    template <class T>
    void setBodyProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue)
    {
        WriteGuard g(&m_threadSafetyCheck);
        m_bodyManager.setProperty<T>(aBodyId, aKey, arValue);
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBSWorld* accessWorld();
};

class bhkNPCollisionObject
{
public:
    unsigned char pad00[0x20];
    bhkPhysicsSystem* spSystem;

    template <class T>
    bool HasProperty(unsigned short aKey) const;

    hknpBodyId GetBodyId() const;
};

namespace bhkTelekinesisListener
{
    void SubscribeForContacts(bhkNPCollisionObject* apBody);
}

namespace TESHavokUtilities
{
    // src: PC_PDB_2019 0x14063bfc0
    void SetTelekinesisObject(bhkNPCollisionObject* apBody, float afValue)
    {
        if (apBody && !apBody->HasProperty<float>(0xcb2f))
        {
            hknpBodyId bodyId = apBody->GetBodyId();
            if (bodyId.isValid())
                apBody->spSystem->accessWorld()->setBodyProperty<float>(bodyId, 0xcb2f, afValue);
            bhkTelekinesisListener::SubscribeForContacts(apBody);
        }
    }
}
}   // namespace ns_TESHavokUtilities_SetTelekinesisObject

// @f4 0x14063c150  shared/havok/TEShavokUtilities.cpp:545
namespace ns_TESHavokUtilities_PushTemporaryMass {

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

class hknpBodyManager
{
public:
    template <class T>
    void setProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue);
};

class hknpWorld
{
public:
    unsigned char pad00[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char pad11[0x67f];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    struct WriteGuard
    {
        hknpThreadSafetyCheck* check;
        WriteGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireWriteAccess(); }
        ~WriteGuard() { check->releaseWriteAccess(); }
    };

    template <class T>
    void setBodyProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue)
    {
        WriteGuard g(&m_threadSafetyCheck);
        m_bodyManager.setProperty<T>(aBodyId, aKey, arValue);
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBSWorld* accessWorld();
};

class bhkNPCollisionObject
{
public:
    unsigned char pad00[0x20];
    bhkPhysicsSystem* spSystem;

    template <class T>
    bool HasProperty(unsigned short aKey) const;

    hknpBodyId GetBodyId() const;
    float GetMass() const;
    bool SetMass(float afMass);
};

namespace TESHavokUtilities
{
    // src: PC_PDB_2019 0x14063c150
    void PushTemporaryMass(bhkNPCollisionObject* apBody, float afTemporaryMass)
    {
        if (apBody && !apBody->HasProperty<float>(0xcb30))
        {
            float fOldMass = apBody->GetMass();
            hknpBodyId bodyId = apBody->GetBodyId();
            if (bodyId.isValid())
                apBody->spSystem->accessWorld()->setBodyProperty<float>(bodyId, 0xcb30, fOldMass);
            apBody->SetMass(afTemporaryMass);
        }
    }
}
}   // namespace ns_TESHavokUtilities_PushTemporaryMass

// @f4 0x14063c280  shared/havok/TEShavokUtilities.cpp:502
namespace ns_TESHavokUtilities_SetNonSelfDamagingThrownObject {

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

class hknpBodyManager
{
public:
    template <class T>
    void setProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue);
};

class hknpWorld
{
public:
    unsigned char pad00[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char pad11[0x67f];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    struct WriteGuard
    {
        hknpThreadSafetyCheck* check;
        WriteGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireWriteAccess(); }
        ~WriteGuard() { check->releaseWriteAccess(); }
    };

    template <class T>
    void setBodyProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue)
    {
        WriteGuard g(&m_threadSafetyCheck);
        m_bodyManager.setProperty<T>(aBodyId, aKey, arValue);
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBSWorld* accessWorld();
};

class bhkNPCollisionObject
{
public:
    unsigned char pad00[0x20];
    bhkPhysicsSystem* spSystem;

    template <class T>
    bool HasProperty(unsigned short aKey) const;

    hknpBodyId GetBodyId() const;
};

namespace TESHavokUtilities
{
    // src: PC_PDB_2019 0x14063c280
    void SetNonSelfDamagingThrownObject(bhkNPCollisionObject* apBody, unsigned int aiSourceFormID)
    {
        if (apBody && !apBody->HasProperty<unsigned int>(0xcb31))
        {
            hknpBodyId bodyId = apBody->GetBodyId();
            if (bodyId.isValid())
                apBody->spSystem->accessWorld()->setBodyProperty<unsigned int>(bodyId, 0xcb31, aiSourceFormID);
        }
    }
}
}   // namespace ns_TESHavokUtilities_SetNonSelfDamagingThrownObject

// @f4 0x14063c3e0  shared/havok/TEShavokUtilities.cpp:571
namespace ns_TESHavokUtilities_SetPlayerGrabThrownObject {

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
};

class hknpBodyManager
{
public:
    template <class T>
    void setProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue);
};

class hknpWorld
{
public:
    unsigned char pad00[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char pad11[0x67f];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    struct WriteGuard
    {
        hknpThreadSafetyCheck* check;
        WriteGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireWriteAccess(); }
        ~WriteGuard() { check->releaseWriteAccess(); }
    };

    template <class T>
    void setBodyProperty(hknpBodyId aBodyId, unsigned short aKey, const T& arValue)
    {
        WriteGuard g(&m_threadSafetyCheck);
        m_bodyManager.setProperty<T>(aBodyId, aKey, arValue);
    }
};

class hknpBSWorld : public hknpWorld
{
};

class bhkPhysicsSystem
{
public:
    hknpBSWorld* accessWorld();
};

class bhkNPCollisionObject
{
public:
    unsigned char pad00[0x20];
    bhkPhysicsSystem* spSystem;

    template <class T>
    bool HasProperty(unsigned short aKey) const;

    hknpBodyId GetBodyId() const;
};

namespace TESHavokUtilities
{
    // src: PC_PDB_2019 0x14063c3e0
    void SetPlayerGrabThrownObject(bhkNPCollisionObject* apBody)
    {
        if (apBody && !apBody->HasProperty<bool>(0xcb32))
        {
            bool bThrown = true;
            hknpBodyId bodyId = apBody->GetBodyId();
            if (bodyId.isValid())
                apBody->spSystem->accessWorld()->setBodyProperty<bool>(bodyId, 0xcb32, bThrown);
        }
    }
}
}   // namespace ns_TESHavokUtilities_SetPlayerGrabThrownObject

// @f4 0x14063e170  shared/havok/TEShavokUtilities.cpp:255
namespace ns_TEShavokUtilities_lambda_4e443c26_operator_call {
// src: PC_PDB_2019 0x14063e170 (lambda in Shared/Havok/TEShavokUtilities.cpp)

struct hknpBodyIdBaseDiscriminant;




class hknpMotion
{
public:
    hkVector4f m_centerOfMass;               // 00
    hkUint8 m_pad10[0x28 - 0x10];
    hknpBodyId m_firstAttachedBodyId;        // 28
    hkUint8 m_pad2c[0x40 - 0x2c];
    hkVector4f m_linearVelocity;             // 40
    hkUint8 m_pad50[0x80 - 0x50];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadScope
    {
        ReadScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireReadAccess(); }
        ~ReadScope() { m_pCheck->releaseReadAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    hkUint8 m_data[0x28];
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_motions[motionId.value()];
    }

    hkUint8 m_pad000[0x20];
    hkArray<hknpBody> m_bodies;                               // 020
    hkUint8 m_pad030[0xe0 - 0x30];
    hkArray<hknpMotion> m_motions;                            // 0E0
    hkUint8 m_pad0f0[0x690 - 0xf0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;        // 690
};

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);

    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

class bhkWorld
{
public:
    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Mark()
    {
        if (eMark == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->markForWrite();
    }

    void Unmark()
    {
        if (eMark == kRead)
            pWorld->unmarkForRead();
        else
            pWorld->unmarkForWrite();
    }

    bhkAutoWorldMark(bhkWorld* apWorld, MarkType aeMark) : eMark(aeMark)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Mark();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eMark = kNone;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (pWorld)
            Unmark();
    }

    bhkAutoWorldMark& operator=(bhkAutoWorldMark&& arRhs)
    {
        if (pWorld != arRhs.pWorld)
        {
            if (pWorld)
            {
                Unmark();
                pWorld = 0;
                eMark = kNone;
            }
            pWorld = arRhs.pWorld;
            eMark = arRhs.eMark;
            arRhs.pWorld = 0;
            arRhs.eMark = kNone;
        }
        return *this;
    }

    hknpBSWorld* pWorld;
    MarkType eMark;
};

class CFilter
{
public:
    CFilter() {}
    unsigned int GetBipedPart() const { return (uiFilter >> 8) & 0x1f; }

    unsigned int uiFilter;
};

class bhkPhysicsSystem
{
public:
    bhkWorld* accessBhkWorld();
};

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
    hknpBodyId GetBodyId() const;

    hkUint8 pad00[0x20];
    bhkPhysicsSystem* spSystem;   // 20
};

struct ExplosionSource   // the captured object; only its type field at +0xd0 is read
{
    hkUint8 pad00[0xd0];
    int iType;   // D0
};

extern float pfExplosionMult[32];   // pfExplosionMult

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };
}

struct ApplyExplosionVelocityFunctor   // stand-in for the lambda's closure (captures by reference)
{
    BSVisit::BSVisitControl TEShavokUtilities_lambda_4e443c26_operator_call(bhkNPCollisionObject* apColObj) const;

    ExplosionSource*& pSource;
    float& fForce;
    const hkVector4f& kCenter;
    bhkAutoWorldMark& kWriteMark;
};

BSVisit::BSVisitControl ApplyExplosionVelocityFunctor::TEShavokUtilities_lambda_4e443c26_operator_call(bhkNPCollisionObject* apColObj) const
{
    if (apColObj)
    {
        int iPart = apColObj->GetCollisionFilterInfo().GetBipedPart();
        float fPartMult = pfExplosionMult[iPart];
        if (pSource && pSource->iType == 1 && iPart == 1)
            fPartMult = 1.5f;
        float fMult = fPartMult * fForce;
        bhkWorld* pWorld = apColObj->spSystem->accessBhkWorld();
        if (pWorld)
        {
            hknpBSWorld* pNPWorld = pWorld->pWorld;
            if (pNPWorld)
            {
                const hknpBody& body = pNPWorld->getBody(apColObj->GetBodyId());
                const hknpMotion& motion = pNPWorld->getMotion(body.m_motionId);
                if (motion.m_firstAttachedBodyId == body.m_id)
                {
                    hkVector4f vel = motion.m_centerOfMass;
                    vel.sub(kCenter);
                    vel.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                    vel.mul(hkSimdFloat32(fMult));
                    vel.add(motion.m_linearVelocity);
                    kWriteMark = bhkAutoWorldMark(pWorld, bhkAutoWorldMark::kWrite);
                    pNPWorld->setBodyLinearVelocity(apColObj->GetBodyId(), vel);
                }
            }
        }
    }
    return BSVisit::kContinue;
}
}   // namespace ns_TEShavokUtilities_lambda_4e443c26_operator_call

// @f4 0x14063e540  shared/havok/TEShavokUtilities.cpp:618
namespace ns_TEShavokUtilities_lambda_f5df66df_operator_call {
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long);
extern unsigned long hkMonitorStream_m_instance; // monitor stream TLS slot
extern const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0; // g_vectorfConstants[HK_QUADREAL_HIGH]

struct TimerRecord
{
    const char *name;
    unsigned ticks;
};
struct Monitor
{
    void *start;
    char *end;
    void *capacity;
    char *limit;
    void timer(const char *name)
    {
        char *cursor = end;
        char *cap = limit;
        TimerRecord *command = reinterpret_cast<TimerRecord *>(cursor);
        if (cursor < cap)
        {
            command->name = name;
            const unsigned ticks = static_cast<unsigned>(__rdtsc());
            command->ticks = ticks;
            end = reinterpret_cast<char *>(command + 1);
        }
    }
};

class hknpCollisionQueryDispatcherBase;
class hknpBSWorld
{
  public:
    char pad0[0x200];
    const hknpCollisionQueryDispatcherBase *m_collisionQueryDispatcher;
};

class bhkNPCollisionObject;
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    void *m_userData;
};
class hknpCollisionFilter;
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hknpClosestPointsQuery(const hknpShape *shape, float maxDistance)
        : m_shape(shape), m_maxDistance(maxDistance), m_body(0)
    {
    }
    const hknpShape *m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
};
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    unsigned m_key;
    unsigned m_size;
};
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_parentShape(0), m_shapeToWorld(0), m_shapeKeyMask(0),
          m_shapeConvexRadius(0.0f), m_shapeIsScaled(0), m_shapeScaleMode(0)
    {
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }
    hknpShapeQueryInfo(const hknpShapeQueryInfo &o, const hkTransformf *toWorld)
        : m_body(o.m_body), m_rootShape(o.m_rootShape), m_parentShape(o.m_parentShape),
          m_shapeKeyPath(o.m_shapeKeyPath), m_shapeToWorld(toWorld), m_shapeKeyMask(o.m_shapeKeyMask),
          m_shapeConvexRadius(o.m_shapeConvexRadius), m_shapeIsScaled(o.m_shapeIsScaled),
          m_shapeScaleMode(o.m_shapeScaleMode), m_shapeScale(o.m_shapeScale), m_shapeScaleOffset(o.m_shapeScaleOffset)
    {
    }
    hkPadSpu<const void *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape;
    hkPadSpu<const hknpShape *> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const void *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
};
struct hknpCollisionResult
{
    struct BodyInfo
    {
        unsigned m_bodyId;
        unsigned short m_shapeMaterialId;
        unsigned m_shapeKey;
        unsigned m_shapeCollisionFilterInfo;
        unsigned __int64 m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
};
class hknpCollisionQueryCollector
{
  public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult &hit);
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
  public:
    hknpClosestHitCollector()
    {
        m_hints = 0;
        m_hit.m_queryType = 0;
        m_hit.m_hitResult = 0;
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
        m_hit.m_position.setZero();
        m_hit.m_normal.setZero();
        m_hit.m_fraction = 3.40282e38f;
        m_hit.m_queryBodyInfo.m_bodyId = 0x7fffffff;
        m_hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hit.m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hit.m_queryBodyInfo.m_shapeUserData = 0;
        m_hit.m_hitBodyInfo.m_bodyId = 0x7fffffff;
        m_hit.m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hit.m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hit.m_hitBodyInfo.m_shapeUserData = 0;
        m_hasHit = false;
    }
    hknpCollisionResult m_hit;
    bool m_hasHit;
};
class hknpShapeTagCodec;
struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext();
    __forceinline ~hknpCollisionQueryContext()
    {
        if (m_flag == 0)
        {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }
    const hknpCollisionQueryDispatcherBase *m_dispatcher;
    hknpShapeTagCodec* m_pad8;
    hkReferencedObject *m_queryTriangle;
    hkReferencedObject *m_targetTriangle;
    int m_flag;
};


class CFilter
{
  public:
    CFilter() : m_filter(0) {}
    unsigned m_filter;
};
struct hknpBodyId
{
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    unsigned m_serialAndIndex;
};
class bhkNPCollisionObject
{
  public:
    CFilter GetCollisionFilterInfo() const;
    hknpBodyId GetBodyId() const;
    char pad[0x10];
    NiAVObject* m_sceneObject;
    char pad2[0x8];
    bhkPhysicsSystem *m_system;
};

extern const hknpBody *bhkNPCollisionObject_GetBody(const bhkNPCollisionObject *self);
extern const hknpBSWorld *bhkPhysicsSystem_getWorld(const bhkPhysicsSystem *self);
extern void hknpCollisionQueryDispatcherBase_getClosestPoints(const hknpCollisionQueryDispatcherBase *self, hknpCollisionQueryContext *queryContext,
                          const hknpClosestPointsQuery &query, const hknpShapeQueryInfo &queryShapeInfo,
                          const hknpShape *targetShape, const hknpQueryFilterData &targetShapeFilterData,
                          const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget,
                          bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);

struct lambda_f5df66dfe4da355a45664a0b453908c5
{
    bool &bSkip;
    const hknpShape *&pShape;
    float &fBest;
    void *&pBest;
    int operator()(bhkNPCollisionObject *apColObj) const;
};

static __forceinline void getClosestPointsWithShapeInfo(hknpCollisionQueryContext *ctx, const hknpClosestPointsQuery &query,
                                const hkTransformf &xform, const hknpShapeQueryInfo &tmpQ,
                                const hknpBody &body, const hknpShape &targetShape,
                                const hknpQueryFilterData &targetFilter, const hknpShapeQueryInfo &tmpT,
                                hknpClosestHitCollector *collector)
{
    Monitor *monitor = static_cast<Monitor *>(TlsGetValue(hkMonitorStream_m_instance));
    monitor->timer("TtGetClosestPoints");
    hknpShapeQueryInfo queryInfo(tmpQ, &xform);
    queryInfo.m_shapeConvexRadius = query.m_shape->m_convexRadius;
    hknpShapeQueryInfo targetInfo(tmpT, &body.m_transform);
    targetInfo.m_shapeConvexRadius = targetShape.m_convexRadius;
    hkTransformf queryToTarget;
    queryToTarget._setMulInverseMul(*targetInfo.m_shapeToWorld, *queryInfo.m_shapeToWorld);
    float maxDistance = query.m_maxDistance;
    hkSimdFloat32 maxDist;
    maxDist.setFromFloat(maxDistance);
    collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, maxDist);
    hknpCollisionQueryDispatcherBase_getClosestPoints(ctx->m_dispatcher, ctx, query, queryInfo, &targetShape, targetFilter, targetInfo, queryToTarget,
                  false, collector);
    monitor->timer("Et");
}

static __forceinline void getClosestPoints(hknpCollisionQueryContext *ctx, const hknpClosestPointsQuery &query,
                                const hkTransformf &xform, const hknpBody &body, const hknpShape *targetShape,
                                hknpClosestHitCollector *collector)
{
    Monitor *monitor = static_cast<Monitor *>(TlsGetValue(hkMonitorStream_m_instance));
    monitor->timer("TtGetClosestPoints");
    const hknpShape *queryShape = query.m_shape;
    hknpShapeQueryInfo tmpQ;
    tmpQ.m_shapeConvexRadius = queryShape->m_convexRadius;
    hknpQueryFilterData targetFilter;
    hknpShapeQueryInfo tmpT;
    getClosestPointsWithShapeInfo(ctx, query, xform, tmpQ, body, *targetShape, targetFilter, tmpT, collector);
    monitor->timer("Et");
}

static __forceinline void FindClosestPoint(const lambda_f5df66dfe4da355a45664a0b453908c5 *self, bhkNPCollisionObject *apColObj)
{
    if (apColObj->GetBodyId().m_serialAndIndex != 0x7fffffff)
    {
        const hknpBody *body = bhkNPCollisionObject_GetBody(apColObj);
        if (body)
        {
            const hknpShape *targetShape = body->m_shape;
            if (targetShape)
            {
                hknpClosestHitCollector collector;
                const hknpBSWorld *world = bhkPhysicsSystem_getWorld(apColObj->m_system);
                hknpClosestPointsQuery query(self->pShape, self->fBest);
                hknpCollisionQueryContext queryContext;
                queryContext.m_dispatcher = world->m_collisionQueryDispatcher;
                getClosestPoints(&queryContext, query, hkTransformf::getIdentity(), *body, targetShape, &collector);
                if (collector.m_hasHit && !(collector.m_hit.m_fraction >= self->fBest))
                {
                    self->fBest = collector.m_hit.m_fraction;
                    self->pBest = apColObj->m_sceneObject;
                }
            }
        }
    }
}

// src: PC_PDB_2019 0x14063e540
int lambda_f5df66dfe4da355a45664a0b453908c5::operator()(bhkNPCollisionObject *apColObj) const
{
    CFilter ifilter = apColObj->GetCollisionFilterInfo();
    unsigned type = ifilter.m_filter & 0x7f;
    if (type == 8 || type - 0x20 <= 1)
    {
        unsigned layer = (ifilter.m_filter >> 8) & 0x1f;
        bool ok;
        switch (layer)
        {
        case 1:
            ok = !bSkip;
            break;
        case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        case 10: case 11: case 12: case 13: case 14: case 15: case 16:
            ok = true;
            break;
        default:
            ok = false;
        }
        if (ok)
            FindClosestPoint(this, apColObj);
    }
    return 0;
}
}   // namespace ns_TEShavokUtilities_lambda_f5df66df_operator_call

// @f4 0x14063eed0  bshavok/bhkNPCollisionObject.h:305
namespace ns_bhkNPCollisionObject_HasProperty_unsigned_int {


// src: reasoned from the world body property lookup and buffer allocation
class hknpBodyManager
{
    std::aligned_storage<0x48, 8>::type m_otherBodyState;

public:
    struct PropertyBuffer
    {
        int m_elementSize;
        hkArray<hkUint32> m_occupiedWords;
        int m_numSlots;
        void* m_properties;
    };

    template <class T>
    __forceinline T* getProperty(hknpBodyId bodyId, unsigned short key) const
    {
        const PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        const hkUint32 index = bodyId.value();
        return buffer && static_cast<hkUint32>(buffer->m_numSlots) > index &&
                       ((buffer->m_occupiedWords[static_cast<int>(index) >> 5] >> (index & 31)) & 1)
                   ? &static_cast<T*>(buffer->m_properties)[index]
                   : 0;
    }

private:
    hkMap<unsigned short, PropertyBuffer*> m_propertyMap;
};

// src: reasoned layout from the inlined world property access
class hknpWorld : public hkReferencedObject
{
    // src: reasoned scope for the world's paired read-access calls
    class ReadAccess
    {
    public:
        explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        ~ReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

public:
    template <class T>
    __forceinline T* getBodyProperty(hknpBodyId bodyId, unsigned short key) const
    {
        const ReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.getProperty<T>(bodyId, key);
    }

private:
    hknpBodyManager m_bodyManager;

    std::aligned_storage<0x628, 8>::type m_otherWorldState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x141d83de0
class hknpBSWorld : public hknpWorld {};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
};



// src: reasoned from the inherited collision object layout
class bhkNPCollisionObjectBase
{
protected:
    virtual ~bhkNPCollisionObjectBase();

private:
    unsigned int refCount;
    NiAVObject* sceneObject;
    unsigned short flags;
};

// src: PC_PDB_2019 0x14063ef90
class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    hknpBodyId GetBodyId() const;

    template <class T>
    bool HasProperty(unsigned short key) const;

private:
    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x14063ef90
template <>
bool bhkNPCollisionObject::HasProperty<unsigned int>(unsigned short key) const
{
    const float* property = 0;
    const hknpBodyId bodyId = GetBodyId();
    if (bodyId.isValid()) {
        property = spSystem->getWorld()->getBodyProperty<float>(bodyId, key);
    }
    return property != 0;
}
}   // namespace ns_bhkNPCollisionObject_HasProperty_unsigned_int

// @f4 0x14063ef90  bshavok/bhkNPCollisionObject.h:305
namespace ns_bhkNPCollisionObject_HasProperty_float {


// src: reasoned from the world body property lookup and buffer allocation
class hknpBodyManager
{
    std::aligned_storage<0x48, 8>::type m_otherBodyState;

public:
    struct PropertyBuffer
    {
        int m_elementSize;
        hkArray<hkUint32> m_occupiedWords;
        int m_numSlots;
        void* m_properties;
    };

    template <class T>
    __forceinline T* getProperty(hknpBodyId bodyId, unsigned short key) const
    {
        const PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        const hkUint32 index = bodyId.value();
        return buffer && static_cast<hkUint32>(buffer->m_numSlots) > index &&
                       ((buffer->m_occupiedWords[static_cast<int>(index) >> 5] >> (index & 31)) & 1)
                   ? &static_cast<T*>(buffer->m_properties)[index]
                   : 0;
    }

private:
    hkMap<unsigned short, PropertyBuffer*> m_propertyMap;
};

// src: reasoned layout from the inlined world property access
class hknpWorld : public hkReferencedObject
{
    // src: reasoned scope for the world's paired read-access calls
    class ReadAccess
    {
    public:
        explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        ~ReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

public:
    template <class T>
    __forceinline T* getBodyProperty(hknpBodyId bodyId, unsigned short key) const
    {
        const ReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.getProperty<T>(bodyId, key);
    }

private:
    hknpBodyManager m_bodyManager;

    std::aligned_storage<0x628, 8>::type m_otherWorldState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x141d83de0
class hknpBSWorld : public hknpWorld {};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
};



// src: reasoned from the inherited collision object layout
class bhkNPCollisionObjectBase
{
protected:
    virtual ~bhkNPCollisionObjectBase();

private:
    unsigned int refCount;
    NiAVObject* sceneObject;
    unsigned short flags;
};

// src: PC_PDB_2019 0x14063ef90
class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    hknpBodyId GetBodyId() const;

    template <class T>
    bool HasProperty(unsigned short key) const;

private:
    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x14063ef90
template <>
bool bhkNPCollisionObject::HasProperty<float>(unsigned short key) const
{
    const float* property = 0;
    const hknpBodyId bodyId = GetBodyId();
    if (bodyId.isValid()) {
        property = spSystem->getWorld()->getBodyProperty<float>(bodyId, key);
    }
    return property != 0;
}
}   // namespace ns_bhkNPCollisionObject_HasProperty_float

// @f4 0x14063f050  bshavok/bhkNPCollisionObject.h:305
namespace ns_bhkNPCollisionObject_HasProperty_bool {
class hknpBSWorld;

// src: PC_PDB_2019
class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
};





// src: PC_PDB_2019
class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    hknpBodyId GetBodyId() const;

    template <class T>
    bool HasProperty(unsigned short key) const;

private:
    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: reasoned from the body property bit test
struct hkBitField
{
    hkArray<uint32_t> m_words;
    int m_numBits;
};

// src: PC_PDB_2019
class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        int m_propertySize;
        hkBitField m_occupied;
        unsigned char* m_data;
    };

    template <class T>
    __forceinline T* getProperty(hknpBodyId bodyId, unsigned short key) const
    {
        const PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, nullptr);
        if (buffer && static_cast<unsigned int>(buffer->m_occupied.m_numBits) > bodyId.value())
        {
            const int index = static_cast<int>(bodyId.value());
            if ((buffer->m_occupied.m_words[index >> 5] >> (index & 31)) & 1U)
            {
                return reinterpret_cast<T*>(buffer->m_data) + bodyId.value();
            }
        }
        return nullptr;
    }

private:
    // src: reasoned from the body property map layout
    std::aligned_storage<0x48, 8>::type m_bodyState;
    hkMapBase<unsigned short, PropertyBuffer*> m_propertyMap;
};

// src: PC_PDB_2019
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // src: reasoned name
    class ReadAccess
    {
    public:
        explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

// src: PC_PDB_2019
class hknpWorld : public hkReferencedObject
{
public:
    template <class T>
    __forceinline T* getBodyProperty(hknpBodyId bodyId, unsigned short key) const
    {
        hknpThreadSafetyCheck::ReadAccess access(m_threadSafetyCheck);
        return m_bodyManager.getProperty<T>(bodyId, key);
    }

private:
    // src: reasoned from the property lookup and access check
    hknpBodyManager m_bodyManager;
    std::aligned_storage<0x628, 8>::type m_worldState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: RTTI
class hknpBSWorld : public hknpWorld
{};

// src: PC_PDB_2019 0x14063f050
template <>
bool bhkNPCollisionObject::HasProperty<bool>(unsigned short key) const
{
    const bool* property = nullptr;
    const hknpBodyId bodyId = GetBodyId();
    if (bodyId.isValid())
    {
        property = spSystem->getWorld()->getBodyProperty<bool>(bodyId, key);
    }
    return property != nullptr;
}
}   // namespace ns_bhkNPCollisionObject_HasProperty_bool

// @f4 0x14063f6e0  Havok/physics/physics/dynamics/world/hknpWorld.inl:441
namespace ns_hknpWorld_getBodyProperty_unsigned_int {
// src: PC_PDB_2019 0x14063f6e0  hknpWorld::getBodyProperty<unsigned int> (Havok 2014.1, hknpWorld.inl / hknpBodyManager.inl)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
};

typedef hkUint16 hknpPropertyKey;

class hkBitField
{
public:
    __forceinline int getSize() const { return m_numBits; }
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_size;
    int m_capacityAndFlags;
    int m_numBits;
};


struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        int m_bufferSize;
        int m_propertySize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    template <typename T>
    __forceinline T* getProperty(hknpBodyId bodyId, hknpPropertyKey key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && (hkUint32)buffer->m_occupancy.getSize() > bodyId.value() && buffer->m_occupancy.get(bodyId.value()))
        {
            return &((T*)buffer->m_properties)[bodyId.value()];
        }
        return 0;
    }

    hkUint8 m_pad0[0x48];
    hkMapBase<hkUint16, PropertyBuffer*> m_propertyMap;
};

class hknpWorld
{
public:
    template <typename T>
    T* getBodyProperty(hknpBodyId bodyId, hknpPropertyKey key) const;

    hkUint8 m_pad0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_pad1[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

template <typename T>
T* hknpWorld::getBodyProperty(hknpBodyId bodyId, hknpPropertyKey key) const
{
    hknpReadScope scope(m_threadSafetyCheck);
    return m_bodyManager.getProperty<T>(bodyId, key);
}

template hkUint32* hknpWorld::getBodyProperty<hkUint32>(hknpBodyId, hknpPropertyKey) const;
}   // namespace ns_hknpWorld_getBodyProperty_unsigned_int

// @f4 0x14063f780  Havok/physics/physics/dynamics/world/hknpWorld.inl:441
namespace ns_hknpWorld_getBodyProperty_float {
// src: PC_PDB_2019 0x14063f780  hknpWorld::getBodyProperty<float> (Havok 2014.1, hknpWorld.inl / hknpBodyManager.inl)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
};

typedef hkUint16 hknpPropertyKey;

class hkBitField
{
public:
    __forceinline int getSize() const { return m_numBits; }
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_size;
    int m_capacityAndFlags;
    int m_numBits;
};


struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        int m_bufferSize;
        int m_propertySize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    template <typename T>
    __forceinline T* getProperty(hknpBodyId bodyId, hknpPropertyKey key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && (hkUint32)buffer->m_occupancy.getSize() > bodyId.value() && buffer->m_occupancy.get(bodyId.value()))
        {
            return &((T*)buffer->m_properties)[bodyId.value()];
        }
        return 0;
    }

    hkUint8 m_pad0[0x48];
    hkMapBase<hkUint16, PropertyBuffer*> m_propertyMap;
};

class hknpWorld
{
public:
    template <typename T>
    T* getBodyProperty(hknpBodyId bodyId, hknpPropertyKey key) const;

    hkUint8 m_pad0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_pad1[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

template <typename T>
T* hknpWorld::getBodyProperty(hknpBodyId bodyId, hknpPropertyKey key) const
{
    hknpReadScope scope(m_threadSafetyCheck);
    return m_bodyManager.getProperty<T>(bodyId, key);
}

template hkReal* hknpWorld::getBodyProperty<hkReal>(hknpBodyId, hknpPropertyKey) const;
}   // namespace ns_hknpWorld_getBodyProperty_float

// @f4 0x14063f820  Havok/physics/physics/dynamics/world/hknpWorld.inl:441
namespace ns_hknpWorld_getBodyProperty_bool {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};


class hkBitField
{
public:
    int get(int index) const { return (m_storage[index >> 5] >> (index & 0x1f)) & 1; }

    unsigned int* m_storage;
    int m_storageSize;
    int m_storageCapacity;
    int m_numBits;
};



class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        hknpWorld* m_world;
        hkBitField m_occupancy;
        uint8_t* m_properties;
    };

    template <class T>
    T* getBodyProperty(hknpBodyId bodyId, unsigned short key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && static_cast<unsigned int>(buffer->m_occupancy.m_numBits) > bodyId.value() &&
            buffer->m_occupancy.get(bodyId.value()))
        {
            return reinterpret_cast<T*>(buffer->m_properties + bodyId.value() * sizeof(T));
        }
        return 0;
    }

    uint8_t m_world[0x48];
    hkMapBase<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short> > m_propertyMap;
};

class hknpWorld
{
public:
    template <class T>
    T* getBodyProperty(hknpBodyId bodyId, unsigned short key) const;

    const void* const* vtable;
    uint32_t m_memSizeAndRefCount;
    hknpBodyManager m_bodyManager;
    uint8_t unk68[0x628];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x14063f820
template <>
bool* hknpWorld::getBodyProperty<bool>(hknpBodyId bodyId, unsigned short key) const
{
    hknpReadAccessScope scope(m_threadSafetyCheck);
    return m_bodyManager.getBodyProperty<bool>(bodyId, key);
}
}   // namespace ns_hknpWorld_getBodyProperty_bool
