// Functions of Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionDetector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "hknpCollisionTypes.h"

// @f4 0x1417871e0  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionDetector.cpp:44
namespace ns_hknpConvexConvexCollisionDetector_destructAndKillJacobian {
struct hknpContactJacobian
{
};
struct hknpCollisionCacheStream
{
};

struct hknpWorld
{
    char m_pad0[0x310];
    hknpContactSolverType::Enum m_contactSolverType;
    char m_pad314[0x37c];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct hknpSimulationThreadContext
{
    hknpWorld* m_world;
};

struct hknpCollisionCache
{
    char m_pad0[9];
    unsigned char m_sizeDiv16;
    char m_padA[0x1e];
    __int64 m_jacobianBase;
    unsigned short m_jacobianIndex;
};

struct hknpThreadSafetyCheckRef
{
    hknpThreadSafetyCheck* m_check;
};

void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck* check);
void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck* check);
void hknpContactJacobianUtil_disableContacts(hknpContactSolverType::Enum type, hknpContactJacobian* jacobian);
void hknpContactJacobianUtil_setManifoldCollisionCache(hknpContactSolverType::Enum type, hknpContactJacobian* jacobian, hknpManifoldCollisionCache* cache);

struct hknpCollisionDetector
{
    virtual void unknown0();
    virtual void collide();
};

struct hknpConvexConvexCollisionDetector : hknpCollisionDetector
{
    virtual void destructCollisionCache(
        hknpSimulationThreadContext const& tl,
        hknpModifierSharedData const& sharedData,
        hknpCollisionCache* cacheToDestruct,
        hknpCollisionCacheStream* childCdCacheStream,
        hknpCollisionCacheStream* childCdCacheStreamPpu,
        hknpCdBodyBase* cdBodyA,
        hknpCdBodyBase* cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason);

    virtual void destructAndKillJacobian(
        hknpSimulationThreadContext const& tl,
        hknpModifierSharedData const& sharedData,
        hknpCollisionCache* cacheToDestruct,
        hknpCollisionCacheStream* childCdCacheStream,
        hknpCollisionCacheStream* childCdCacheStreamPpu,
        hknpCdBodyBase* cdBodyA,
        hknpCdBodyBase* cdBodyB,
        hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x1417871e0
void hknpConvexConvexCollisionDetector::destructAndKillJacobian(
    hknpSimulationThreadContext const& tl,
    hknpModifierSharedData const& sharedData,
    hknpCollisionCache* cacheToDestruct,
    hknpCollisionCacheStream* childCdCacheStream,
    hknpCollisionCacheStream* childCdCacheStreamPpu,
    hknpCdBodyBase* cdBodyA,
    hknpCdBodyBase* cdBodyB,
    hknpCollisionCacheDestructReason::Enum reason)
{
    if (cacheToDestruct->m_sizeDiv16 > 2)
    {
        hknpContactJacobian* jacobian = (hknpContactJacobian*)(cacheToDestruct->m_jacobianBase + cacheToDestruct->m_jacobianIndex);
        if (jacobian != nullptr)
        {
            hknpThreadSafetyCheckRef check = { &tl.m_world->m_threadSafetyCheck };
            hknpWorld* world = tl.m_world;
            hknpThreadSafetyCheck_acquireReadAccess(check.m_check);
            hknpContactSolverType::Enum type = world->m_contactSolverType;
            hknpThreadSafetyCheck_releaseReadAccess(check.m_check);
            hknpContactJacobianUtil_disableContacts(type, jacobian);

            check.m_check = &tl.m_world->m_threadSafetyCheck;
            world = tl.m_world;
            hknpThreadSafetyCheck_acquireReadAccess(check.m_check);
            type = world->m_contactSolverType;
            hknpThreadSafetyCheck_releaseReadAccess(check.m_check);
            hknpContactJacobianUtil_setManifoldCollisionCache(type, jacobian, nullptr);

            cacheToDestruct->m_jacobianBase = 0;
            cacheToDestruct->m_jacobianIndex = 0;
        }
    }
    destructCollisionCache(tl, sharedData, cacheToDestruct, childCdCacheStream, childCdCacheStreamPpu, cdBodyA, cdBodyB, reason);
}
}   // namespace ns_hknpConvexConvexCollisionDetector_destructAndKillJacobian

// @f4 0x1417872c0  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionDetector.cpp:26
void hknpConvexConvexCollisionDetector_destructCollisionCache(uint8_t *self,uint8_t *tl, uint8_t *sharedData,uint8_t *cacheToDestruct, uint8_t *childCdCacheStream,uint8_t *childCdCacheStreamPpu, uint8_t *cdBodyA,uint8_t *cdBodyB,uint32_t reason)
{
    struct { uint32_t v; } w_v1;
    uint32_t *v2;
    int64_t *v3;
    uint32_t *v4;
    int index;

    if (2 < (uint8_t)cacheToDestruct[9]) {
        w_v1.v = *(uint32_t *)(cacheToDestruct + 0x24);
        v2 = *(uint32_t **)(tl + 0x30);
        if ((*v2 & w_v1.v) != 0) {
            index = 0;
            v4 = v2;
            do {
                if ((v4[2] & w_v1.v) != 0) {
                    v3 = *(int64_t **)(v4 + 4);
                    (*(void (**)(int64_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint32_t))(*v3 + 0x20))(v3,tl,sharedData,cdBodyA,cdBodyB,cacheToDestruct,reason);
                }
                index = index + 1;
                v4 = v4 + 4;
            } while (index < (int)v2[1]);
        }
    }
    return;
}

// @f4 0x141787380  Havok/physics/physics/collide/narrowphase/detector/convexconvex/hknpConvexConvexCollisionCache.inl:171
namespace ns_hknpManifoldCollisionCache_fireManifoldDestroyed_hknpConvexConvexCollisionDetector {
class hknpManifoldCollisionCache;
namespace hknpCollisionCacheDestructReason {
enum Enum {};
}
class hknpManifoldCollisionCache {
public:
    void _fireManifoldDestroyed(hknpSimulationThreadContext const & tl, hknpModifierSharedData const & sharedData, hknpCdBodyBase const & cdBodyA, hknpCdBodyBase const & cdBodyB, hknpCollisionCacheDestructReason::Enum reason);
};

// src: PC_PDB_2019 0x141787380
void hknpManifoldCollisionCache::_fireManifoldDestroyed(hknpSimulationThreadContext const & tl, hknpModifierSharedData const & sharedData, hknpCdBodyBase const & cdBodyA, hknpCdBodyBase const & cdBodyB, hknpCollisionCacheDestructReason::Enum reason)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&tl;
    uint8_t * a2 = (uint8_t *)&sharedData;
    uint8_t * a3 = (uint8_t *)&cdBodyA;
    uint8_t * a4 = (uint8_t *)&cdBodyB;
    uint32_t a5 = (uint32_t)reason;
    struct { uint32_t v; } w_v1;
    uint32_t *v2;
    int64_t *v3;
    uint32_t *v4;
    int index;

    v2 = *(uint32_t **)(a1 + 0x30);
    w_v1.v = *(uint32_t *)(self + 0x24);
    if ((*v2 & w_v1.v) != 0) {
        index = 0;
        v4 = v2;
        do {
            if ((v4[2] & w_v1.v) != 0) {
                v3 = *(int64_t **)(v4 + 4);
                (*(void (**)(int64_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint32_t))(*v3 + 0x20))(v3,a1,a2,a3,a4,self,a5);
            }
            index = index + 1;
            v4 = v4 + 4;
        } while (index < (int)v2[1]);
    }
    return;
}
}   // namespace ns_hknpManifoldCollisionCache_fireManifoldDestroyed_hknpConvexConvexCollisionDetector
