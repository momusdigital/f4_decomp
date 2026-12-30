#include "hkPlanarPrelude.h"

struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpShape;
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  hknpShape* m_shape;
  unsigned short m_aabb[8];
  hknpBodyId m_id, m_nextAttachedBodyId;
  int m_motionId, m_broadPhaseId;
  unsigned short m_materialId;
  unsigned char m_qualityId, m_timAngle;
  unsigned short m_maxTimDistance, m_maxContactDistance;
  unsigned m_indexIntoActiveListOrDeactivatedIslandId;
  unsigned short m_radiusOfComCenteredBoundingSphere;
  unsigned char m_spuFlags, m_shapeSizeDiv16;
  hkHalf m_motionToBodyRotation[4];
  hkUlong m_userData;
};
class hknpWorld;
class hknpBodyManager {
public:
  hknpWorld* m_world;
  class hknpMotionManager *m_motionManager;
  hkArray<hknpBody> m_bodies;
  hkBool m_bodyBufferIsUserOwned;
  unsigned m_firstFreeBodyId;
  hkArrayBase<void *> m_previousAabbs, m_bodyNames, m_propertyMap;
  int m_numAllocatedBodies, m_numMarkedBodies, m_peakBodyIndex;
  hkArray<int> m_activeBodyIds;
  hkArray<unsigned char> m_bodyIdToCellIndexMap;
  void updateBodyToCellIndexTable(hknpBodyId first, unsigned char cell) {
    hknpBodyId id = first;
    do {
      hknpBody &body = m_bodies[id.value()];
      if (body.m_flags & 8) {
        m_bodyIdToCellIndexMap[id.value()] = (unsigned char)cell;
      }
      body.m_flags |= 0x1000;
      id = body.m_nextAttachedBodyId;
    } while (id.value() != first.value());
  }
  void checkConsistency() const;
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
typedef hkHandle<unsigned, 0x7fffffff, struct hknpSolverIdDiscriminant>
    hknpSolverId;
class hknpMotion {
public:
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  hknpBodyId m_firstAttachedBodyId;
  hknpSolverId m_solverId;
  hkHalf m_linearVelocityCage[3], m_integrationFactor;
  hknpMotionPropertiesId m_motionPropertiesId;
  hkHalf m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
class hknpSpaceSplitter : public hkBaseObject {
public:
  struct Link {
    unsigned char m_cellA, m_cellB;
  };
  hkArray<Link> m_linksSortedForMultithreadedSolving;
  hkPadSpu<unsigned> m_type;
  hkPadSpu<int> m_numGridCells, m_numLinks;
};
class hknpDynamicSpaceSplitter : public hknpSpaceSplitter {
public:
  void getCellIdxImpl(const hkVector4f &, int *) const;
};
class hknpGridSpaceSplitter : public hknpSpaceSplitter {
public:
  void getCellIdxImpl(const hkVector4f &, int *) const;
};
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
  void rebuildMotionHistogram(const hknpSpaceSplitter &);
};
template <> void hkArray<hknpMotionManager::CellData>::swap(hkArray<hknpMotionManager::CellData>&);

// src: PC_PDB_2019 0x14175f990
void hknpMotionManager::rebuildMotionHistogram(
    const hknpSpaceSplitter &spaceSplitter) {
  hkArray<CellData> newCellData;
  newCellData.setSize(m_activeMotionGrid.getSize());
  for (int i = 0; i < newCellData.getSize(); ++i)
    newCellData[i].m_solverIdToMotionId.pushBack(hknpMotionId(0));
  for (int i = 1; i < m_motions.getSize(); ++i) {
    hknpMotion &motion = m_motions[i];
    if (motion.m_solverId.valueUnchecked() == 0 || !motion.m_solverId.isValid())
      continue;
    int cellOut = 0;
    if (spaceSplitter.m_type == 0)
      cellOut = 0;
    else if (spaceSplitter.m_type == 1)
      static_cast<const hknpDynamicSpaceSplitter &>(spaceSplitter)
          .getCellIdxImpl(motion.m_centerOfMassAndMassFactor, &cellOut);
    else if (spaceSplitter.m_type == 2)
      static_cast<const hknpGridSpaceSplitter &>(spaceSplitter)
          .getCellIdxImpl(motion.m_centerOfMassAndMassFactor, &cellOut);
    const int cell = cellOut;
    hkArray<hknpMotionId> &ids = newCellData[cell].m_solverIdToMotionId;
    hknpSolverId solverId(ids.getSize());
    ids.pushBack(hknpMotionId(i));
    motion.m_solverId = solverId;
    if (motion.m_cellIndex != (unsigned char)cell) {
      m_bodyManager->updateBodyToCellIndexTable(
          motion.m_firstAttachedBodyId, static_cast<unsigned char>(cell));
      motion.m_cellIndex = (unsigned char)cell;
    }
  }
  m_activeMotionGrid.swap(newCellData);
  m_bodyManager->checkConsistency();
}
