#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"

struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpBody {
  hkTransformf m_transform;
  enum BodyFlag { VALID_BODY_TYPES = 3, BODY_TYPE_MASK = 15 };
  hkFlags<BodyFlag,unsigned> m_flags;
  unsigned m_collisionFilterInfo;
  const hkReferencedObject *m_shape;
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

extern bool hknpBody_s_isShapeReferenceCountingEnabled;
class hknpBodyManager {
public:
    struct PropertyBuffer;
    struct ScheduledBodyChange {
        unsigned m_bodyId;
        unsigned short m_flags, m_padding;
        unsigned m_changeIndex;
        void clear() throw();
    };
    class hknpWorld* m_world;
    class hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16> m_previousAabbs;
    hkArray<hkStringPtr> m_bodyNames;
    hkMap<unsigned short,PropertyBuffer*> m_propertyMap;
    unsigned m_numAllocatedBodies, m_numMarkedBodies, m_peakBodyIndex;
    hkArray<hknpBodyId> m_activeBodyIds;
    hkArray<unsigned char> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<unsigned> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId> m_bodiesToAddAsActive, m_bodiesToAddAsInactive;
    struct BodyIterator {
        const hknpBodyManager& manager;
        int index;
        explicit BodyIterator(const hknpBodyManager& owner) : manager(owner), index(0) { next(); }
        void next() {
            while (++index <= int(manager.m_peakBodyIndex))
                if (manager.m_bodies[index].m_flags.anyIsSet(hknpBody::VALID_BODY_TYPES)) return;
            index = -1;
        }
    };
    __forceinline ScheduledBodyChange& getScheduledChange(int id) {
        unsigned& index = m_scheduledBodyChangeIndices[id];
        if (index != 0x7fffffff) return m_scheduledBodyChanges[int(index)];
        index = m_scheduledBodyChanges.getSize();
        ScheduledBodyChange& change = m_scheduledBodyChanges.expandOne();
        change.clear();
        change.m_bodyId = id;
        return change;
    }
    void clearAllPropertiesFromAllBodies() throw();
    ~hknpBodyManager();
};
template<class K,class V,class Ops>
inline hkMapBase<K,V,Ops>::~hkMapBase() {}

// src: PC_PDB_2019 0x1416e3a50
hknpBodyManager::~hknpBodyManager() {
    for (BodyIterator it(*this); it.index != -1; it.next()) {
        const int id = it.index;
        hknpBody& body = m_bodies[id];
        body.m_flags.clear(hknpBody::BODY_TYPE_MASK);
        if (body.m_shape && hknpBody_s_isShapeReferenceCountingEnabled) body.m_shape->removeReference();
        getScheduledChange(id).m_flags |= 0x10;
        ++m_numMarkedBodies;
    }
    if (!m_bodyBufferIsUserOwned)
        hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), m_bodies.begin());
    clearAllPropertiesFromAllBodies();
}
