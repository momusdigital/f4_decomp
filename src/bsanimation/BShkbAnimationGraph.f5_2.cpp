// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "NiAVObject.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x141627370  bsanimation/BShkbAnimationGraph.cpp:3842
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_BShkbAnimationGraph_ChangeMotionOnAttachmentsImpl {
#define HK_DISABLE_MATH_CONSTRUCTORS

template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
  struct Page {
    char buffer[sizeof(T) * PageSize];
    Page *pNext;
  };

  struct const_iterator {
    const T *pPos;
    const Page *pPage;

    const_iterator(const T *apPos, const Page *apPage)
        : pPos(apPos), pPage(apPage) {}
    const_iterator(const const_iterator &aRhs)
        : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

    const T &operator*() const { return *pPos; }
    bool operator!=(const const_iterator &aRhs) const {
      return pPos != aRhs.pPos;
    }
    const_iterator &operator++() {
      ++pPos;
      if (reinterpret_cast<const char *>(pPos) >=
          pPage->buffer + sizeof(pPage->buffer)) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = reinterpret_cast<const T *>(pPage);
      }
      return *this;
    }
  };

  BSTObjectArena()
      : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0),
        Size(0) {}
  ~BSTObjectArena();

  const_iterator end() const {
    const T *pPos = pCurrAddPos;
    if (pCurr &&
        reinterpret_cast<const char *>(pPos) >=
            pCurr->buffer + sizeof(pCurr->buffer) &&
        pCurr->pNext)
      pPos = reinterpret_cast<const T *>(pCurr->pNext);
    return const_iterator(pPos, 0);
  }
  const_iterator begin() const {
    return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : 0, pHead);
  }

private:
  Page *pHead;
  Page **ppTail;
  Page *pCurr;
  Page *pAvail;
  T *pCurrAddPos;
  T *pCurrHeadPos;
  unsigned Size;
};

struct hknpMotionPropertiesId { enum Preset { DYNAMIC = 1 }; };

class hknpShape;
class hknpBody {
public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    int m_broadPhaseId;
    unsigned short m_materialId;
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    unsigned short m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkHalf m_motionToBodyRotation[4];
    hkUlong m_userData;
};

class ScopedReadAccess {
    hknpThreadSafetyCheck& check;
public:
    ScopedReadAccess(hknpThreadSafetyCheck& c) : check(c) { check.acquireReadAccess(); }
    ~ScopedReadAccess() { check.releaseReadAccess(); }
};
class hknpWorld {
public:
    char referenceAndManagers[0x20];
    hknpBody* m_bodies;
    char bodyManagerState[0xe0 - 0x28];
    hknpMotion* m_motions;
    char worldState[0x690 - 0xe8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    const hknpBody& getBody(hknpBodyId id) const {
        ScopedReadAccess lock(m_threadSafetyCheck);
        return m_bodies[int(id.value())];
    }
    const hknpMotion& getMotion(hknpMotionId id) const {
        ScopedReadAccess lock(m_threadSafetyCheck);
        return m_motions[int(id.value())];
    }
    const hkVector4f& getBodyLinearVelocity(hknpBodyId) const;
    void setBodyLinearVelocity(hknpBodyId, const hkVector4f&);
};
class hknpBSWorld : public hknpWorld {};
class hknpRagdoll {
public:
    char systemData[0x18];
    hknpBSWorld* m_world;
    hkArray<hknpBodyId> m_bodyIds;
};
class hkbRagdollInterface;
class hkbnpRagdollInterface {
public:
    char interfaceState[0x18];
    hknpRagdoll* m_ragdoll;
};
class hkbCharacter {
public:
    char drivers[0x48];
    hkbRagdollInterface* m_ragdollInterface;
    char characterRuntime[0x88];
};
class bhkNPCollisionObject {
public:
    char baseData[24];
    unsigned short flags;
    static bhkNPCollisionObject* Getbhk(const hknpBody&);
    void SetMotionType(hknpMotionPropertiesId::Preset) const;
};
typedef BSTObjectArena<const hknpBody*, BSTObjectArenaScrapAlloc, 32> BodyArena;
// The iterator reads body IDs and flags directly from elements of the collected arena.
extern void bhkUtilFunctions_GatherBodies(NiAVObject*, BodyArena&);
namespace BSRagdollUtils {
    hkbnpRagdollInterface* GetNPRagdollInterface(hkbRagdollInterface*);
}
extern void hknpBSWorld_markForRead(const hknpBSWorld*);
extern void hknpBSWorld_markForWrite(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld*);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern float fminDynamicMotionLinVelSqrSC;
extern hkVector4f minDynamicMotionLinVelSC;

class bhkAutoWorldMark {
    enum MarkType { Read, Write, None };
    mutable const hknpBSWorld* pWorld;
    mutable MarkType eMark;
    void UnmarkWorld() {
        if (pWorld) {
            if (eMark == Read) hknpBSWorld_unmarkForRead(pWorld);
            else hknpBSWorld_unmarkForWrite(pWorld);
            pWorld = 0;
            eMark = None;
        }
    }
public:
    bhkAutoWorldMark() : pWorld(0), eMark(None) {}
    bhkAutoWorldMark(const hknpBSWorld* apWorld, MarkType aeMark = Write) : pWorld(apWorld), eMark(aeMark) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (pWorld) {
                if (eMark == Read) hknpBSWorld_markForRead(pWorld);
                else hknpBSWorld_markForWrite(pWorld);
            }
        } else {
            pWorld = 0;
            eMark = None;
        }
    }
    ~bhkAutoWorldMark() { UnmarkWorld(); }
    const bhkAutoWorldMark& operator=(const bhkAutoWorldMark& rhs) {
        if (pWorld != rhs.pWorld) {
            UnmarkWorld();
            pWorld = rhs.pWorld;
            eMark = rhs.eMark;
            rhs.pWorld = 0;
            rhs.eMark = None;
        }
        return *this;
    }
};
class BShkbAnimationGraph {
    char baseEvents[0x1c0];
    hkbCharacter CharacterInstance;
    char graphRuntime[0x388 - 0x2a0];
    NiAVObject* spSkeletonRoot;
    virtual void ChangeMotionOnAttachmentsImpl(hknpMotionPropertiesId::Preset aeType);
};

// src: PC_PDB_2019 0x141627370
void BShkbAnimationGraph::ChangeMotionOnAttachmentsImpl(hknpMotionPropertiesId::Preset aeType) {
    hkbnpRagdollInterface* iface = BSRagdollUtils::GetNPRagdollInterface(CharacterInstance.m_ragdollInterface);
    if (!iface)
        return;
    bhkAutoWorldMark lock;
    BodyArena bodyA;
    bhkUtilFunctions_GatherBodies(spSkeletonRoot, bodyA);
    hknpRagdoll* ragdoll = iface->m_ragdoll;
    if (!ragdoll)
        return;
    for (BodyArena::const_iterator it = bodyA.begin(), end = bodyA.end(); it != end; ++it) {
        const hknpBody* body = *it;
        if (ragdoll->m_bodyIds.indexOf(body->m_id) != -1)
            continue;
        bhkNPCollisionObject* collision = bhkNPCollisionObject::Getbhk(*body);
        lock = bhkAutoWorldMark(ragdoll->m_world);
        hknpWorld* world = ragdoll->m_world;
        const hknpBody& current = world->getBody(body->m_id);
        const hknpBodyId first = ragdoll->m_world->getMotion(current.m_motionId).m_firstAttachedBodyId;
        hknpBodyId id = first;
        bool hasRagdollBody;
        do {
            hasRagdollBody = ragdoll->m_bodyIds.indexOf(id) != -1;
            id = ragdoll->m_world->getBody(id).m_nextAttachedBodyId;
        } while (id != first && !hasRagdollBody);
        if (collision && !hasRagdollBody) {
            bool wasDynamic = !(body->m_flags & 5) && aeType == hknpMotionPropertiesId::DYNAMIC;
            collision->SetMotionType(aeType);
            if (!wasDynamic)
                collision->flags |= 0x40;
        }
        if (aeType == hknpMotionPropertiesId::DYNAMIC && !(body->m_flags & 5)) {
            hkVector4f linVel = ragdoll->m_world->getBodyLinearVelocity(body->m_id);
            if (linVel.lengthSquared<3>().getReal() < fminDynamicMotionLinVelSqrSC) {
                linVel.add(minDynamicMotionLinVelSC);
                ragdoll->m_world->setBodyLinearVelocity(body->m_id, linVel);
            }
        }
    }
}
}   // namespace ns_BShkbAnimationGraph_ChangeMotionOnAttachmentsImpl
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
