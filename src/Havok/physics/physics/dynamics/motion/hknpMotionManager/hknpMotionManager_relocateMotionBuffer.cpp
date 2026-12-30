#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"
#include "havok_base.h"

class hknpWorld;
class hknpBodyManager {
public:
  hknpWorld *m_world;
};
struct hknpMotionId
    : hkHandle<unsigned int, 0x7fffffff, struct hknpMotionIdDiscriminant> {
  explicit hknpMotionId(unsigned int value) { m_value = value; }
};
struct hknpMotionPropertiesId
    : hkHandle<unsigned short, 65535,
               struct hknpMotionPropertiesIdBaseDiscriminant> {
  typedef hkHandle<unsigned short, 65535,
                   struct hknpMotionPropertiesIdBaseDiscriminant>
      Base;
  explicit hknpMotionPropertiesId(int v) : Base(v) {}
};
class hknpMotion {
public:
  union {
    float m_centerOfMassAndMassFactor[4];
    unsigned m_nextFree;
  };
  hknpMotionId getNextFreeMotionId() const { return hknpMotionId(m_nextFree); }
  void setNextFreeMotionId(hknpMotionId id) { m_nextFree = id.m_value; }
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  unsigned m_firstAttachedBodyId, m_solverId;
  hkHalf m_linearVelocityCage[3], m_integrationFactor;
  hknpMotionPropertiesId m_motionPropertiesId;
  hkHalf m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
namespace hkTrait {
template <> struct IsPodType<hknpMotion> : public TypeIsPod {};
} // namespace hkTrait

class hknpMotionManager {
public:
  struct CellData {
    hkArray<hknpMotionId> m_solverIdToMotionId;
  };
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  hkBool m_motionBufferIsUserOwned;
  unsigned m_firstFreeMotionId, m_firstMarkedMotionId, m_numAllocatedMotions,
      m_numMarkedMotions, m_peakMotionIndex;
  hkArray<CellData> m_activeMotionGrid;
  hkBool m_isLocked;
  hkBool relocateMotionBuffer(hknpMotion *, unsigned);
  int deleteMarkedMotions();
  void rebuildFreeList();
  struct MotionIterator {
    const hknpMotionManager &m_motionManager;
    unsigned m_index;
    MotionIterator(const hknpMotionManager &);
    void next() {
      while (++m_index <= m_motionManager.m_peakMotionIndex) {
        if (m_motionManager.m_motions[m_index].m_spaceSplitterWeight)
          return;
      }
      m_index = 0x7fffffff;
    }
  };
};

extern void *hkMemoryRouter_alignedAlloc(hkMemoryAllocator &, int, int);
extern void hkMemoryRouter_alignedFree(hkMemoryAllocator &, void *);
extern void hkString_memCpy(void *, const void *, int);
extern void hkString_memMove(void *, const void *, int);
extern void hkSignal2_hknpWorld_hknpMotionManager_fire_2(void *, hknpWorld *, hknpMotionManager *);
class hknpWorld {
public:
  char worldData[0x4f8];
  char motionBufferChanged;
};

// src: PC_PDB_2019 0x14175ef40
hkBool hknpMotionManager::relocateMotionBuffer(hknpMotion *buffer,
                                               unsigned capacity) {
  deleteMarkedMotions();
  unsigned oldCapacity = m_motions.getCapacity();
  if (!capacity)
    return false;
  for (MotionIterator it(*this); it.m_index != 0x7fffffff; it.next())
    if (it.m_index >= capacity)
      return false;
  if (capacity < oldCapacity)
    rebuildFreeList();
  hknpMotion *old = m_motions.begin();
  hknpMotion *userBuffer = buffer;
  if (!buffer)
    buffer = static_cast<hknpMotion *>(
        hkMemoryRouter_alignedAlloc(hkMemoryRouter::getInstance().heap(),
                      capacity * sizeof(hknpMotion), 128));
  if (old) {
    unsigned n = oldCapacity < capacity ? oldCapacity : capacity;
    if (!m_motionBufferIsUserOwned) {
      hkString_memCpy(buffer, old, n * sizeof(hknpMotion));
      hkMemoryRouter_alignedFree(hkMemoryRouter::getInstance().heap(), old);
    } else if (buffer != old)
      hkString_memMove(buffer, old, n * sizeof(hknpMotion));
  }
  m_motions.setDataUserFree(buffer, capacity, capacity);
  m_motionBufferIsUserOwned = userBuffer != 0;
  const unsigned invalid = 0x7fffffff;
  if (capacity > oldCapacity) {
    for (unsigned i = oldCapacity; i < capacity; ++i) {
      hknpMotion &m = m_motions[i];
      m.m_nextFree = i + 1;
      m.m_spaceSplitterWeight = 0;
      m.m_solverId = invalid;
    }
    m_motions[capacity - 1].m_nextFree = invalid;
    if (oldCapacity) {
      if (m_firstFreeMotionId == invalid)
        m_firstFreeMotionId = oldCapacity;
      else {
        hknpMotion *last = &m_motions[m_firstFreeMotionId];
        while (last->m_nextFree != invalid)
          last = &m_motions[last->m_nextFree];
        last->m_nextFree = oldCapacity;
      }
    }
  } else if (capacity < oldCapacity) {
    if (m_firstFreeMotionId >= capacity)
      m_firstFreeMotionId = invalid;
    else {
      hknpMotionId id(m_firstFreeMotionId);
      while (id.m_value) {
        hknpMotion &motion = m_motions[id.m_value];
        if (motion.getNextFreeMotionId().m_value >= capacity)
          motion.setNextFreeMotionId(hknpMotionId(invalid));
        id = motion.getNextFreeMotionId();
      }
    }
    m_peakMotionIndex =
        m_peakMotionIndex < capacity - 1 ? m_peakMotionIndex : capacity - 1;
  }
  hknpWorld *world = m_bodyManager->m_world;
  if (world)
    hkSignal2_hknpWorld_hknpMotionManager_fire_2(&world->motionBufferChanged, world, this);
  return true;
}

hknpMotionManager::MotionIterator::MotionIterator(const hknpMotionManager &m)
    : m_motionManager(m), m_index(0) {
  next();
}
