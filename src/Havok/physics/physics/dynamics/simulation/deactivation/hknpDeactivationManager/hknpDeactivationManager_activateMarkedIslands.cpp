#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "havok_base.h"
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireWriteAccess();
  void releaseWriteAccess();
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
template <> struct hknpThreadSafetyCheck::Accessor<1> {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireWriteAccess(); }
  ~Accessor() { m_owner.releaseWriteAccess(); }
};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};
struct hknpCollisionFlags : hkFlags<void, int> {};
class hknpShape;
struct hknpBody {
  hkTransformf m_transform;
  hknpCollisionFlags m_flags;
  unsigned m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id, m_nextAttachedBodyId;
  hknpMotionId m_motionId;
  unsigned m_broadPhaseId;
  unsigned short m_materialId;
  unsigned char m_qualityId, m_timAngle;
  unsigned short m_maxTimDistance, m_maxContactDistance;
  unsigned m_indexIntoActiveListOrDeactivatedIslandId;
  hkHalf m_radiusOfComCenteredBoundingSphere;
  unsigned char m_spuFlags, m_shapeSizeDiv16;
  hkPackedUnitVector<4> m_motionToBodyRotation;
  hkUlong m_userData;
};
class hknpBodyManager {
public:
  class hknpWorld *m_world;
  class hknpMotionManager *m_motionManager;
  hkArray<hknpBody> m_bodies;
  hkBool m_bodyBufferIsUserOwned;
  hknpBodyId m_firstFreeBodyId;
  hkArray<hkAabb16> m_previousAabbs;
  char allocationAndActiveLists[144];
  friend class hknpDeactivationManager;

protected:
  void addActiveBodyGroup(hknpBodyId);
};
class hknpMotion {
public:
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  hknpBodyId m_firstAttachedBodyId;
  hkHandle<unsigned, 0x7fffffff, struct hknpSolverIdDiscriminant> m_solverId;
  hkHalf m_linearVelocityCage[3], m_integrationFactor;
  hkHandle<unsigned short, 65535, struct hknpMotionPropertiesIdBaseDiscriminant>
      m_motionPropertiesId;
  hkHalf m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity;
  hkVector4f m_previousStepLinearVelocity, m_previousStepAngularVelocity;
};
class hknpBroadPhase {
public:
  virtual ~hknpBroadPhase();
  virtual void addBodies(const hknpBodyId *, int, hknpBody *);
  virtual void removeBodies(const hknpBodyId *, int, hknpBody *);
  virtual void markBodiesDirty(hknpBodyId *, int);
};
class hknpSpaceSplitter : public hkBaseObject {
public:
  struct Link;
  hkArray<Link> m_linksSortedForMultithreadedSolving;
  hkPadSpu<unsigned> m_type;
};
class hknpDynamicSpaceSplitter : public hknpSpaceSplitter {
public:
  void islandActivatedImpl(int bodyCount, const hkAabb &aabb);
};
class hknpMotionManager {
public:
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  char allocationAndGrid[48];
};
class hknpWorld : public hkReferencedObject {
public:
  hknpBodyManager m_bodyManager;
  hknpMotionManager m_motionManager;
  char simulationState[368 - 288];
  hknpSpaceSplitter *m_spaceSplitter;
  hknpBroadPhase *m_broadPhase;
  char otherManagers[1680 - 384];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.m_bodies[id.value()];
    return body;
  }
  hknpBody &accessBody(hknpBodyId id) {
    hknpThreadSafetyCheck::Accessor<1> write(m_threadSafetyCheck);
    hknpBody *bodies = m_bodyManager.m_bodies.begin();
    return bodies[int(id.value())];
  }
  unsigned isBodyValid(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    unsigned valid = id.isValid() && id.value() < unsigned(m_bodyManager.m_bodies.getCapacity()) &&
                     m_bodyManager.m_bodies[id.value()].m_flags.anyIsSet(3);
    return valid;
  }
  const hknpMotion &getMotion(hknpMotionId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpMotion &motion = m_motionManager.m_motions[id.value()];
    return motion;
  }
};
struct hknpBodyIdPair {
  hknpBodyId m_bodyA, m_bodyB;
};
template <>
void hkArrayBase<hknpBodyIdPair>::_append(hkMemoryAllocator &, const hknpBodyIdPair *, int);
class hkBlockStreamBase {
public:
  struct Block;
  class Range {
  public:
    union {
      struct {
        Block *m_startBlock;
        unsigned short m_startByteLocation, m_startBlockNumElements;
        int m_numElements;
      };
      hkIntVector m_packed;
    };
    Range(const Range &other) { m_packed = other.m_packed; }
  };
};
class hknpCollisionCacheRange : public hkBlockStreamBase::Range {};
struct hknpDeactivationState {
  unsigned m_referencePosition, m_referenceOrientation;
  short m_accumVelocityDiff;
  unsigned char m_frameCounter, m_numDeactivationChecks;
  unsigned char m_velocityScaleSquared[2];
};
typedef hkHandle<unsigned short, 65535, struct hknpIslandIdDiscriminant> IslandId;
class hknpDeactivatedIsland;
class hknpActivationListener {
public:
  virtual ~hknpActivationListener();
  virtual void islandActivatedCallback(hknpDeactivatedIsland *, void *);
};
class hknpDeactivatedIsland {
public:
  struct ActivationInfo {
    hknpActivationListener *m_activationListener;
    void *m_userData;
  };
  hknpCollisionCacheRange m_inactiveCaches, m_inactiveChildCaches;
  hkArray<hknpBodyId> m_bodyIds;
  hkArray<ActivationInfo> m_activationListeners;
  hkArray<hknpBodyIdPair> m_bodyPairsWithoutCache;
  IslandId m_islandId, m_nextConnectedIslandId, m_headConnectedIslandId;
  unsigned short m_garbageIndex;
  hkBool m_useExclusiveCacheRanges, m_isMarkedForActivation;
  ~hknpDeactivatedIsland();
  static void operator delete(void *p, size_t size) {
    hkMemoryRouter::getInstance().heap().blockFree(p, int(size));
  }
};
class hknpDeactivationManager {
  hknpWorld *m_world;
  hkArray<hknpDeactivationState> m_deactivationStates;
  hkArray<hknpDeactivatedIsland *> m_deactivatedIslands;
  hkArray<IslandId> m_freeIslandIds;
  hkPointerMap<hkUlong, int> m_bodyLinks;
  hkArray<hknpBodyId> m_bodiesMarkedForDeactivation;
  hkArray<IslandId> m_islandsMarkedForActivation;
  hkArray<hknpDeactivatedIsland *> m_newlyDeactivatedIslands;
  hkArray<IslandId> m_inactiveIslands;
  int m_totalGarbage, m_garbageIterator, m_garbageIteratorEnd, m_largeIslandSize;
  hkArray<hknpBodyId> m_newActivatedBodyIds;
  hkArray<hknpBodyIdPair> m_activatedBodyPairsWithoutCache;
  hkArray<hknpCollisionCacheRange> m_newActivatedCacheRanges;

public:
  void activateMarkedIslands(bool clearNewlyReactivatedIslands);
};

// src: PC_PDB_2019 0x1417560a0
void hknpDeactivationManager::activateMarkedIslands(bool clearNewlyReactivatedIslands) {
  if (!m_islandsMarkedForActivation.getSize())
    return;
  int first = m_newActivatedBodyIds.getSize();
  for (int i = 0; i < m_islandsMarkedForActivation.getSize(); ++i) {
    IslandId id = m_islandsMarkedForActivation[i];
    hknpDeactivatedIsland *island = m_deactivatedIslands[id.value()];
    hkAabb islandAabb;
    islandAabb.setEmpty();
    int weight = 0;
    m_newActivatedBodyIds.reserve(m_newActivatedBodyIds.getSize() + island->m_bodyIds.getSize());
    for (int b = 0, count = island->m_bodyIds.getSize(); b < count; ++b) {
      hknpBodyId bodyId = island->m_bodyIds[b];
      const hknpBody &body = m_world->getBody(bodyId);
      if ((body.m_broadPhaseId + 1) && body.m_flags.anyIsSet(2)) {
        m_newActivatedBodyIds.pushBackUnchecked(bodyId);
        if (!body.m_flags.anyIsSet(8)) {
          m_world->m_bodyManager.addActiveBodyGroup(bodyId);
          hknpDeactivationState &state = m_deactivationStates[body.m_motionId.value()];
          if (state.m_numDeactivationChecks != 255)
            state.m_numDeactivationChecks = 0;
          const hknpMotion &motion = m_world->getMotion(body.m_motionId);
          islandAabb.includePoint(motion.m_centerOfMassAndMassFactor);
          weight += motion.m_spaceSplitterWeight;
        }
      } else if (m_world->isBodyValid(bodyId))
        m_world->accessBody(bodyId).m_indexIntoActiveListOrDeactivatedIslandId = 0x7fffffff;
    }
    if (m_world->m_spaceSplitter->m_type == 1)
      static_cast<hknpDynamicSpaceSplitter *>(m_world->m_spaceSplitter)
          ->islandActivatedImpl(weight, islandAabb);
    m_newActivatedCacheRanges.pushBack(island->m_inactiveCaches);
    m_activatedBodyPairsWithoutCache.append(island->m_bodyPairsWithoutCache);
    int garbage = island->m_inactiveCaches.m_numElements + 2;
    bool found = false;
    for (int j = 0, n = m_newlyDeactivatedIslands.getSize(); j < n; ++j) {
      if (island == m_newlyDeactivatedIslands[j]) {
        m_totalGarbage += garbage;
        m_newlyDeactivatedIslands[j] = 0;
        found = true;
      }
    }
    if (!found) {
      if (m_garbageIteratorEnd) {
        const int shifted = island->m_garbageIndex + m_garbageIteratorEnd;
        if (shifted < m_inactiveIslands.getSize() && m_inactiveIslands[shifted] == id) {
          m_inactiveIslands[shifted] = IslandId::invalid();
          m_totalGarbage += garbage;
        } else {
          m_inactiveIslands[island->m_garbageIndex] = IslandId::invalid();
        }
      } else {
        m_inactiveIslands[island->m_garbageIndex] = IslandId::invalid();
        m_totalGarbage += garbage;
      }
    }
    for (int j = island->m_activationListeners.getSize() - 1; j >= 0; --j) {
      const hknpDeactivatedIsland::ActivationInfo &listener = island->m_activationListeners[j];
      listener.m_activationListener->islandActivatedCallback(island, listener.m_userData);
    }
    delete m_deactivatedIslands[id.value()];
    m_deactivatedIslands[id.value()] = 0;
  }
  int count = m_newActivatedBodyIds.getSize() - first;
  if (count > 0)
    m_world->m_broadPhase->markBodiesDirty(m_newActivatedBodyIds.begin() + first, count);
  for (int i = 0; i < m_islandsMarkedForActivation.getSize(); ++i) {
    const IslandId released = m_islandsMarkedForActivation[i];
    m_freeIslandIds.pushBack(released);
  }
  if (clearNewlyReactivatedIslands)
    m_islandsMarkedForActivation.clear();
}
