// Functions of bshavok/bhkCharacterPointCollector in the original source (src: PDB 1.10.155).
#define BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hknpBodyIdBaseDiscriminant.h"

// @f4 0x141e1b0e0  bshavok/bhkCharacterPointCollector.cpp:76
#pragma push_macro("BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
namespace ns_bhkCharacterPointCollector_addHit_bool {
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int etMemContextS;
extern float fCosAngleToleranceG;

class MemoryContextScope {
  unsigned previous;

public:
  explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContextScope() { etMemContextS = previous; }
};


typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<hkUint32> m_shapeKey;
    hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hknpCollisionResult() { clear(); }
  void clear() {
    m_queryType = 0;
    m_hitResult = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e+38f;
    m_queryBodyInfo.m_bodyId = hknpBodyId(0x7fffffff);
    m_queryBodyInfo.m_shapeKey = 0xffffffff;
    m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = hknpBodyId(0x7fffffff);
    m_hitBodyInfo.m_shapeKey = 0xffffffff;
    m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
  }
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<hkReal> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  hkUint32 m_queryType;
  hkPadSpu<hkUint32> m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject {
protected:
  int m_hints;
  hkSimdFloat32 m_earlyOutThreshold;

public:
  virtual void reset() = 0;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  virtual ~hknpAllHitsCollector();
  virtual void reset();
  hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

struct hknpShapeCollector;

template <class T> class hkRelArray {
public:
  T *begin() { return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset); }
  hkUint16 m_size;
  hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
  virtual void getType();
  virtual void calcSize();
  virtual void calcAabb();
  virtual void getMutationSignals();
  virtual void getNumberOfSupportVertices();
  virtual void getSupportVertices();
  virtual void getSupportingVertex();
  virtual void convertVertexIdsToVertices();
  virtual void getNumberOfFaces();
  virtual void getFaceInfo();
  virtual void getFaceVertices();
  virtual void getSupportingFace();
  virtual void calcMinAngleBetweenFaces();
  virtual void getSignedDistances();
  virtual void getSignedDistanceContacts();
  virtual void createShapeKeyMask();
  virtual void getShapeKeys();
  virtual int getLeafShapes(const hkUint32 *keys, int numKeys, hknpShapeCollector *collector) const;

  hkUint16 m_flags;
  hkReal m_convexRadius;
  hkUlong m_userData;
};

class hknpTriangleShape : public hknpShape {
public:
  hkVector4f *getVertices() { return m_vertices.begin(); }
  hkVector4f *getPlanes() { return m_planes.begin(); }

  __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c,
                                  const hkVector4f &d) {
    hkVector4f *vertices = getVertices();
    hkVector4f *planes = getPlanes();
    hkVector4f normal;
    hkVector4Util::setNormalOfTriangle(normal, a, b, c);
    const hkSimdFloat32 invLength = normal.lengthInverse<3>();
    hkVector4f plane;
    plane.setXYZ_W(normal, -normal.dot<3>(a));
    plane.mul(invLength);
    vertices[0] = a;
    vertices[1] = b;
    vertices[2] = c;
    vertices[3] = d;
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);
    vertices[3].setInt24W(3);
    planes[0] = plane;
    planes[1].setNeg<4>(plane);
    planes[2] = plane;
    planes[3] = plane;
  }

  char m_pad20[0x10];
  hkRelArray<hkVector4f> m_vertices;
  char m_pad34[0xc];
  hkRelArray<hkVector4f> m_planes;
};

class hknpInplaceTriangleShape {
public:
  hknpInplaceTriangleShape(hkReal radius);
  __declspec(align(16)) hkUint8 m_buffer[0xf0];
};

struct hknpShapeKeyPath {
  hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
  void reset() {
    m_key = 0xffffffff;
    m_size = 0;
  }
  hkUint32 m_key;
  int m_size;
};

struct hknpShapeCollector {
  enum { IS_IDENTITY = 1, ROTATION_IDENTITY = 4, SCALE_IDENTITY = 8, TRIANGLES = 0x10 };

  hknpShapeCollector(hknpTriangleShape *prototype) : m_numShapeTags(0) {
    m_triangleShapePrototype = prototype;
  }

  __forceinline void reset(const hkTransformf &transform, int numShapes) {
    m_shapeOut = 0;
    m_parentShape = 0;
    m_shapeKeyPath.reset();
    m_transformOut = transform;
    m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
    m_numShapeTags = 0;
    m_flags = SCALE_IDENTITY;
    if (transform.getRotation().isApproximatelyEqualSimd(hkRotationf::getIdentity(),
                                                         hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
      m_flags |= ROTATION_IDENTITY;
      if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(),
                                                 hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        m_flags |= IS_IDENTITY;
      }
    }
    for (int i = 0; i < numShapes; ++i) {
      m_shapeTags[i] = 0xffff;
    }
  }

  __forceinline void prepareShape(int index) {
    if (m_flags & TRIANGLES) {
      hknpTriangleShape *triangle = m_triangleShapePrototype;
      const hkUint16 triangleFlags = m_trianglesFlags[index];
      triangle->_setVertices(m_vertices[index * 4], m_vertices[index * 4 + 1], m_vertices[index * 4 + 2],
                             m_vertices[index * 4 + 3]);
      triangle->m_flags = triangleFlags;
      triangle->m_convexRadius = m_convexRadius;
      triangle->m_userData = m_parentShape->m_userData;
      if (!(triangleFlags & 0x1000)) {
        hkVector4f *vertices = triangle->getVertices();
        vertices[3] = vertices[0];
      }
      m_shapeOut = triangle;
    }
    m_shapeTagOut = m_shapeTags[index];
  }

  __forceinline const hknpShape *getShape(int index) {
    if (!m_shapeOut) {
      prepareShape(index);
    }
    return m_shapeOut;
  }

  hkTransformf m_transformOut;
  hkVector4f m_scaleOut;
  hkUint32 m_flags;
  const hknpShape *m_shapeOut;
  hkUint16 m_shapeTagOut;
  hknpTriangleShape *m_triangleShapePrototype;
  const hknpShape *m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  char m_shapeTagPath[0x100];
  int m_numShapeTags;
  hkVector4f m_vertices[40];
  hkUint16 m_shapeTags[10];
  hkUint16 m_trianglesFlags[10];
  hkReal m_convexRadius;
};

struct hknpShapeCollectorWithInplaceTriangle : hknpShapeCollector {
  hknpShapeCollectorWithInplaceTriangle()
      : hknpShapeCollector(reinterpret_cast<hknpTriangleShape *>(&m_inplaceTriangle)),
        m_inplaceTriangle(0.01f) {}
  char m_pad[0xc50 - 0x440];
  hknpInplaceTriangleShape m_inplaceTriangle;
};


class hknpReadLock {
public:
  hknpReadLock(hknpThreadSafetyCheck *check) : m_check(check) { m_check->acquireReadAccess(); }
  ~hknpReadLock() { m_check->releaseReadAccess(); }
  hknpThreadSafetyCheck *m_check;
};

struct hknpBody {
  bool isValid() const { return (m_flags & 3) != 0; }
  hkTransformf m_transform;
  hkUint32 m_flags;
  hkUint32 m_collisionFilterInfo;
  const hknpShape *m_shape;
  char m_pad50[0x20];
  hknpMaterialId m_materialId;
  char m_pad72[0x1e];
};

struct hknpMaterial {
  char m_pad00[0x10];
  hkBool m_isExclusive;
  char m_pad11[0x3f];
};

struct hknpMaterialLibrary {
  char m_pad00[0x28];
  hknpMaterial *m_entries;
};

class hknpWorld;
class hknpMotionManager;
struct hknpBodyManager {
  hknpWorld *m_world;
  hknpMotionManager *m_motionManager;
  hkArray<hknpBody> m_bodies;
  hkBool32 isValid(hknpBodyId id) const {
    return id.isValid() && id.value() < static_cast<hkUint32>(m_bodies.getCapacity()) &&
           m_bodies[id.value()].isValid();
  }
  const hknpBody &getBody(hknpBodyId id) const { return m_bodies[id.value()]; }
};

class hknpWorld : public hkReferencedObject {
public:
  hkBool32 isBodyValid(hknpBodyId id) {
    hknpReadLock lock(&m_threadSafetyCheck);
    return m_bodyManager.isValid(id);
  }
  const hknpBody &getBody(hknpBodyId id) {
    hknpReadLock lock(&m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.getBody(id);

    return body;
  }
  const hknpMaterialLibrary *getMaterialLibrary() {
    hknpReadLock lock(&m_threadSafetyCheck);
    const hknpMaterialLibrary *library = m_materialLibrary;

    return library;
  }

  hknpBodyManager m_bodyManager;
  char m_pad30[0x598];
  hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
  char m_pad5d0[0xc0];
  hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpBSWorld : public hknpWorld {};

class bhkWorld {
public:
  char m_pad00[0x60];
  hkRefPtr<hknpBSWorld> spWorldNP;
};

class bhkNPCollisionObject : public NiRefObject {
public:
  static bhkNPCollisionObject *Getbhk(const hknpBSWorld *apWorld, const hknpBodyId &aBodyId);
};

typedef BSTAlignedHeapArrayAllocator<16> CollisionHeap;
typedef CollisionHeap::BSTAlignedHeapArrayAllocator_Allocator CollisionAllocator;

template <class T>
static __forceinline void AddCollision(BSTArray<T, CollisionAllocator> &entries, const T &item) {
  CollisionHeap::AllocatorFunctor functor(&entries);
  const uint32_t index = entries.AddUninitialized(functor, entries.iAllocSize, sizeof(T));
  if (index != 0xffffffff) {
    ::new (reinterpret_cast<hkPlacementNewArg *>(&static_cast<T *>(entries.pBuffer)[index])) T(item);
  }
}

class bhkCharacterPointCollector : public hknpAllHitsCollector {
public:
  struct CollisionData {
    CollisionData() : eState(0) {}
    int eState;
    hknpCollisionResult Hit;
    NiPointer<bhkNPCollisionObject> spCollisionObject;
  };

  void addHit(const hknpCollisionResult &arEvent, bool abFilterEdgeHitsOnAdd);
  void filterOutEdgeHits();

  hknpBodyId CharBodyId;
  const bhkCharacterPointCollector *pStartCollector;
  const bhkWorld *pWorld;
  BSTArray<CollisionData, CollisionAllocator> CollisionA;
};

class hknpBackfaceCollisionModifier {
public:
  static hkSimdFloat32 GetDotProductAgainstShape(const hknpTriangleShape &arTri, const hkRotationf &arTriRot,
                                                 const hkVector4f &arContactNormWS);
};

// src: PC_PDB_2019 0x141e1b0e0
void bhkCharacterPointCollector::addHit(const hknpCollisionResult &arEvent, bool abFilterEdgeHitsOnAdd) {
  MemoryContextScope context(0x39);

  const hknpBodyId &hitBodyId = arEvent.m_hitBodyInfo.m_bodyId;
  BSTArray<CollisionData, CollisionAllocator> &collisions = CollisionA;
  uint32_t index = 0xffffffff;
  const uint32_t count = collisions.size;
  for (uint32_t i = 0; i < count; ++i) {
    if (index != 0xffffffff) {
      break;
    }
    if (static_cast<CollisionData *>(collisions.pBuffer)[i].Hit.m_hitBodyInfo.m_bodyId == hitBodyId) {
      index = i;
    }
  }

  if (index != 0xffffffff) {
    if (static_cast<CollisionData *>(collisions.pBuffer)[index].eState == 1) {
      static_cast<CollisionData *>(collisions.pBuffer)[index].eState = 2;
    }
  } else {
    CollisionData data;
    data.Hit.m_fraction = arEvent.m_fraction;
    data.Hit.m_normal = arEvent.m_normal;
    data.Hit.m_position = arEvent.m_position;
    data.Hit.m_hitBodyInfo.m_bodyId = hitBodyId;
    data.Hit.m_hitBodyInfo.m_shapeMaterialId = arEvent.m_hitBodyInfo.m_shapeMaterialId;
    data.Hit.m_hitBodyInfo.m_shapeKey = arEvent.m_hitBodyInfo.m_shapeKey;
    data.Hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = arEvent.m_hitBodyInfo.m_shapeCollisionFilterInfo;
    data.Hit.m_hitBodyInfo.m_shapeUserData = arEvent.m_hitBodyInfo.m_shapeUserData;
    data.Hit.m_hitResult = arEvent.m_hitResult;
    data.Hit.m_queryBodyInfo.m_bodyId = arEvent.m_queryBodyInfo.m_bodyId;
    data.Hit.m_queryBodyInfo.m_shapeMaterialId = arEvent.m_queryBodyInfo.m_shapeMaterialId;
    data.Hit.m_queryBodyInfo.m_shapeKey = arEvent.m_queryBodyInfo.m_shapeKey;
    data.Hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = arEvent.m_queryBodyInfo.m_shapeCollisionFilterInfo;
    data.Hit.m_queryBodyInfo.m_shapeUserData = arEvent.m_queryBodyInfo.m_shapeUserData;
    data.Hit.m_queryType = arEvent.m_queryType;
    data.Hit.m_queryBodyInfo.m_bodyId = CharBodyId;
    data.spCollisionObject = bhkNPCollisionObject::Getbhk(pWorld->spWorldNP, hitBodyId);
    if (data.spCollisionObject) {
      AddCollision(collisions, data);
    }
  }

  if (pWorld) {
    if (pWorld->spWorldNP->isBodyValid(hitBodyId)) {
      hknpBSWorld *world = pWorld->spWorldNP;
      const hknpBody &body = world->getBody(hitBodyId);
      const hknpMaterialLibrary *library = world->getMaterialLibrary();
      if (!library->m_entries[body.m_materialId.value()].m_isExclusive) {
        hknpCollisionResult hit;
        hit.m_hitResult = arEvent.m_hitResult;
        hit.m_hitBodyInfo.m_bodyId = arEvent.m_hitBodyInfo.m_bodyId;
        hit.m_hitBodyInfo.m_shapeMaterialId = arEvent.m_hitBodyInfo.m_shapeMaterialId;
        hit.m_hitBodyInfo.m_shapeKey = arEvent.m_hitBodyInfo.m_shapeKey;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = arEvent.m_hitBodyInfo.m_shapeCollisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = arEvent.m_hitBodyInfo.m_shapeUserData;
        hit.m_normal = arEvent.m_normal;
        hit.m_position = arEvent.m_position;
        hit.m_queryBodyInfo.m_bodyId = arEvent.m_queryBodyInfo.m_bodyId;
        hit.m_queryBodyInfo.m_shapeMaterialId = arEvent.m_queryBodyInfo.m_shapeMaterialId;
        hit.m_queryBodyInfo.m_shapeKey = arEvent.m_queryBodyInfo.m_shapeKey;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = arEvent.m_queryBodyInfo.m_shapeCollisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = arEvent.m_queryBodyInfo.m_shapeUserData;
        hit.m_queryType = arEvent.m_queryType;
        hit.m_fraction = arEvent.m_fraction;
        hit.m_queryBodyInfo.m_shapeUserData = 0;

        hknpShapeCollectorWithInplaceTriangle leafShapeCollector;
        leafShapeCollector.reset(body.m_transform, 10);

        hkUint32 key = hit.m_hitBodyInfo.m_shapeKey;
        body.m_shape->getLeafShapes(&key, 1, &leafShapeCollector);

        const bool isTriangle = ((leafShapeCollector.m_flags >> 4) & 1) != 0;
        bool add = true;
        if (isTriangle) {
          const hknpTriangleShape *triangle =
              static_cast<const hknpTriangleShape *>(leafShapeCollector.getShape(0));
          hit.m_queryBodyInfo.m_shapeUserData = 1;
          const float dot = hknpBackfaceCollisionModifier::GetDotProductAgainstShape(
                                *triangle, leafShapeCollector.m_transformOut.getRotation(), arEvent.m_normal)
                                .getReal();
          add = dot > fCosAngleToleranceG || !(dot < 0.0f);
        }
        if (add) {
          m_hits.expandOne() = hit;
        }
        if (isTriangle && abFilterEdgeHitsOnAdd) {
          filterOutEdgeHits();
        }
      }
    }
  }
}
}   // namespace ns_bhkCharacterPointCollector_addHit_bool
#pragma pop_macro("BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
