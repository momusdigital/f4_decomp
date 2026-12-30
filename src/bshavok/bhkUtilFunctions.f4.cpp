// Functions of bshavok/bhkUtilFunctions in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "havok_base.h"
#include <intrin.h>
#include <emmintrin.h>
#include "NiRefObject.h"
#include <string.h>
#include <new>
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "NiAVObject.h"
#include "hknpCollisionTypes.h"
#include "shared/BSTArrayIterator.h"
#include "types/hknpShapeInstanceIdDiscriminant.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/hkpConstraintData.h"
#include "types/hkpConstraintAtom.h"
#include "types/hknpConstraint.h"
#include "types/bhkNPCollisionObject.h"
#include "types/bhkPhysicsSystem.h"
#include "types/hknpConstraintCinfo.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/NiExtraDataContainer.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpActivationMode.h"

// @f4 0x141d8bcd0  bshavok/bhkUtilFunctions.cpp:486
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_bhkUtilFunctions_RemovePhysicsSubSystemFromWorld {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class bhkWorld;
class hknpBSWorld;


template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        T* pMem = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_data = pMem;
        m_localMemory = pMem;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data) {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class bhkPhysicsSystem {
public:
    virtual ~bhkPhysicsSystem();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void CreateUniqueSystem();
    virtual void RemoveBodiesFromWorld(const hkArrayBase<hknpBodyId>& arBodyIds);
};

class NiAVObject;
class bhkNPCollisionObject {
public:
    void* pVftable;
    void* pPad08;
    NiAVObject* pPad10;
    void* pPad18;
    bhkPhysicsSystem* pSystem;
};

class hknpMotionManager;
class hknpBody;
class hkAabb16;
class hkStringPtr;
class hknpWorld {
public:
    void* pPad00;
    void* pPad08;
    hknpWorld* pPad10;
    hknpMotionManager* pPad18;
    hknpBody* pPad20;
    void* pPad28;
    void* pPad30;
    hkAabb16* pPad38;
    void* pPad40;
    hkStringPtr* pPad48;
    void* pPad50;
    void* pPad58;
    hknpBSWorld* pBSWorld;
};

struct bhkWorldBlock64 {
    hkUint64 q0, q1, q2, q3, q4, q5, q6, q7;
};

class bhkWorld {
public:
    bhkWorldBlock64 kBlk00, kBlk01, kBlk02, kBlk03, kBlk04, kBlk05, kBlk06, kBlk07;
    bhkWorldBlock64 kBlk08, kBlk09, kBlk10, kBlk11, kBlk12, kBlk13, kBlk14, kBlk15;
    bhkWorldBlock64 kBlk16, kBlk17, kBlk18, kBlk19, kBlk20, kBlk21, kBlk22, kBlk23;
    bhkWorldBlock64 kBlk24, kBlk25, kBlk26;
    hkUint64 uiPad6c0;
    hkUint64 uiPad6c8;
    hknpWorld* pNpWorld;
};

int bhkPhysicsSystem_GetNumBodies(bhkPhysicsSystem* apSystem);
bhkWorld* bhkNPCollisionObject_GetWorld(bhkNPCollisionObject* apCollisionObj);
void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);

struct FindCollisionClosure {
    bhkNPCollisionObject** ppResult;
};

struct CollectBodiesClosure {
    hkLocalArray<hknpBodyId>* pBodyIds;
    bhkPhysicsSystem* pSystem;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(NiAVObject& ar3d, FindCollisionClosure& arClosure);
void BSVisit_TraverseScenegraphNPCollision_lambda_f19d660e(NiAVObject& ar3d, CollectBodiesClosure& arClosure);

class bhkWorldLockGuard {
public:
    bhkWorldLockGuard(hknpWorld* apNpWorld, int aeMode)
        : eMode(aeMode)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (apNpWorld) {
                pBSWorld = apNpWorld->pBSWorld;
                if (pBSWorld) {
                    if (eMode == 0) {
                    } else {
                        hknpBSWorld_markForWrite(pBSWorld);
                    }
                }
            } else {
                pBSWorld = 0;
            }
        } else {
            eMode = 2;
            pBSWorld = 0;
        }
    }

    ~bhkWorldLockGuard()
    {
        if (pBSWorld) {
            if (eMode == 0) {
                hknpBSWorld_unmarkForRead(pBSWorld);
            } else {
                hknpBSWorld_unmarkForWrite(pBSWorld);
            }
        }
    }

private:
    hknpBSWorld* pBSWorld;
    int eMode;
};

namespace bhkUtilFunctions {
    bool RemovePhysicsSubSystemFromWorld(NiAVObject& ar3d);
}

// src: PC_PDB_2019 0x141d8bcd0
bool bhkUtilFunctions::RemovePhysicsSubSystemFromWorld(NiAVObject& ar3d)
{
    bhkNPCollisionObject* pFound = 0;
    FindCollisionClosure kFindClosure;
    kFindClosure.ppResult = &pFound;
    BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(ar3d, kFindClosure);

    bool bResult = false;
    bhkNPCollisionObject* pCollisionObj = pFound;
    if (pCollisionObj) {
        bhkPhysicsSystem* pSystem = pCollisionObj->pSystem;
        if (pSystem) {
            hkLocalArray<hknpBodyId> bodyIdA(bhkPhysicsSystem_GetNumBodies(pSystem));
            CollectBodiesClosure kCollectClosure;
            kCollectClosure.pBodyIds = &bodyIdA;
            kCollectClosure.pSystem = pSystem;
            BSVisit_TraverseScenegraphNPCollision_lambda_f19d660e(ar3d, kCollectClosure);

            if (bodyIdA.getSize() != 0) {
                bhkWorld* pWorld = bhkNPCollisionObject_GetWorld(pCollisionObj);
                hknpWorld* pNpWorld = pWorld ? pWorld->pNpWorld : 0;
                bhkWorldLockGuard kLock(pNpWorld, 1);
                pCollisionObj->pSystem->RemoveBodiesFromWorld(bodyIdA);
            }

            bResult = true;
        }
    }

    return bResult;
}
}   // namespace ns_bhkUtilFunctions_RemovePhysicsSubSystemFromWorld
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141d8bf10  bshavok/bhkUtilFunctions.cpp:514
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_bhkUtilFunctions_RemoveAllPhysicsSubSystemsFromWorld {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class bhkPhysicsSystem;
class bhkNPCollisionObject;
class bhkWorld;
class hknpBSWorld {
public:
  char worldState[0x6d0];
  bhkWorld *m_userData;
};
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *spWorldNP;
};
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);
class WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;

public:
  WorldLock(bhkWorld *wrapper, Mode access = Write) : mode(access) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = wrapper ? wrapper->spWorldNP : 0;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      mode = None;
      world = 0;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  explicit hkLocalArray(int count) : m_initialCapacity(count) {
    this->m_data = count ? hkAllocateStack<T>(count) : 0;
    m_localMemory = this->m_data;
    this->m_capacityAndFlags = count | this->DONT_DEALLOCATE_FLAG;
  }
  ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct SystemVTable {
  void *precedingMethods[41];
  void (*removeBodies)(bhkPhysicsSystem *, hkArray<unsigned> &);
};
class bhkPhysicsSystem {
public:
  SystemVTable *methods;
};
class bhkNPCollisionObject {
public:
  char collisionState[0x20];
  bhkPhysicsSystem *spSystem;
};


struct SystemArray : BSScrapArrayAllocator, BSTArrayBase {
  SystemArray() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> alloc(this);
    InitialReserve(alloc, 8, sizeof(bhkPhysicsSystem *));
  }
  ~SystemArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  typedef BSTArrayIterator<bhkPhysicsSystem *> Iterator;
  Iterator begin() {
    return Iterator(size == 0 ? 0 : static_cast<bhkPhysicsSystem **>(data));
  }
  Iterator end() {
    return Iterator(size == 0 ? 0
                              : static_cast<bhkPhysicsSystem **>(data) + size);
  }
};
struct GatherSystems {
  SystemArray &systems;
};
struct GatherBodies {
  bhkPhysicsSystem *&system;
  bhkNPCollisionObject *&first;
  hkLocalArray<unsigned> &bodies;
};
extern void BSVisit_TraverseScenegraphNPCollision_lambda_4187f77e(NiAVObject &, const GatherSystems &);
extern void BSVisit_TraverseScenegraphNPCollision_lambda_e0a6c0a9(NiAVObject &, const GatherBodies &);
extern unsigned bhkPhysicsSystem_GetNumBodies(const bhkPhysicsSystem *);
extern hknpBSWorld *bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject *);
namespace bhkUtilFunctions {
// src: PC_PDB_2019 0x141d8bf10
bool RemoveAllPhysicsSubSystemsFromWorld(NiAVObject &ar3d) {
  bool removed = false;
  SystemArray systemA;
  {
    GatherSystems gather = {systemA};
    BSVisit_TraverseScenegraphNPCollision_lambda_4187f77e(ar3d, gather);
  }
  for (bhkPhysicsSystem *psystem : systemA) {
    hkLocalArray<unsigned> bodyIdA(bhkPhysicsSystem_GetNumBodies(psystem));
    bhkNPCollisionObject *pfirstCO = 0;
    GatherBodies visit = {psystem, pfirstCO, bodyIdA};
    BSVisit_TraverseScenegraphNPCollision_lambda_e0a6c0a9(ar3d, visit);
    if (bodyIdA.getSize() && pfirstCO) {
      removed = true;
      hknpBSWorld *world = bhkNPCollisionObject_GetWorld(pfirstCO);
      WorldLock lock(world ? world->m_userData : 0);
      pfirstCO->spSystem->methods->removeBodies(pfirstCO->spSystem, bodyIdA);
    }
  }
  return removed;
}
} // namespace bhkUtilFunctions
}   // namespace ns_bhkUtilFunctions_RemoveAllPhysicsSubSystemsFromWorld
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141d8c620  bshavok/bhkUtilFunctions.cpp:1322
namespace ns_bhkUtilFunctions_UpdateBodyVelocities {
// A 3x3 rotation stored as three rows of four floats.  src: modding community (NiMatrix3)
class NiMatrix3 {
public:
    NiMatrix3& operator=(const NiMatrix3& other)
    {
        for (int i = 0; i < 3; ++i) {
            float w = other.entry[i][3];
            float z = other.entry[i][2];
            float y = other.entry[i][1];
            float x = other.entry[i][0];
            entry[i][0] = x;
            entry[i][1] = y;
            entry[i][2] = z;
            entry[i][3] = w;
        }
        return *this;
    }

    float entry[3][4];
};

// Rotation, translation and scale.  src: modding community (NiTransform)
class NiTransform {
public:
    NiTransform() : scale(1.0f) {}
    NiTransform& operator=(const NiTransform& other)
    {
        rotate = other.rotate;
        translate.x = other.translate.x;
        translate.y = other.translate.y;
        translate.z = other.translate.z;
        scale = other.scale;
        return *this;
    }

    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

void NiTransform_MakeIdentity(NiTransform* transform);

// The scene object; its world transform sits at 0x70.  src: modding community (NiAVObject::world)
class NiTimeController;
class NiNode {
public:
    void* unk00;
    void* unk08;
    void* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    NiTransform m_kWorld;
};

class NiAVObject {
public:
    void* unk00;
    void* unk08;
    void* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
};

class Unknown_Data;
void hknpBSWorld_unmarkForRead(Unknown_Data* data);
void hknpBSWorld_unmarkForWrite(Unknown_Data* data);

// Owns a data block until it is released; the state picks how it is released (2: nothing held).
class bhkAutoWorldMark {
public:
    bhkAutoWorldMark(bhkAutoWorldMark* other) : data(nullptr), state(2)
    {
        if (other && other->data) {
            data = other->data;
            state = other->state;
            other->data = nullptr;
            other->state = 2;
        }
    }
    ~bhkAutoWorldMark()
    {
        if (data) {
            if (state == 0) {
                hknpBSWorld_unmarkForRead(data);
            } else {
                hknpBSWorld_unmarkForWrite(data);
            }
        }
    }

    Unknown_Data* data;
    int state;
};

void TraverseScenegraphUpdateBodyVelocities(NiAVObject* object, NiTransform* transform, bhkAutoWorldMark* holder);

// Hands the object, its node's world transform (identity without a node) and the held data on.
void bhkUtilFunctions_UpdateBodyVelocities(NiAVObject* ap3d, bhkAutoWorldMark* apWriteMark)
{
    bhkAutoWorldMark writeMark(apWriteMark);
    NiTransform transform;
    if (ap3d && ap3d->m_pkParent) {
        transform = ap3d->m_pkParent->m_kWorld;
    } else {
        NiTransform_MakeIdentity(&transform);
    }
    TraverseScenegraphUpdateBodyVelocities(ap3d, &transform, &writeMark);
}
}   // namespace ns_bhkUtilFunctions_UpdateBodyVelocities

// @f4 0x141d8c7c0  bshavok/bhkUtilFunctions.cpp:1633
#pragma push_macro("g_vectorfConstants")
namespace ns_bhkUtilFunctions_CanAddToCombinedShape {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpShapeCollector;

typedef hkUint32 hknpShapeKey;

struct hknpShapeKeyPath {
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    void reset() { m_key = 0xffffffff; m_size = 0; }
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeKeyIteratorState {
    hknpShapeKeyIteratorState() : m_path(), m_node(0), m_index(0) {}
    hknpShapeKeyPath m_path;
    const void* m_node;
    int m_index;
};

template <class T>
class hkRelArray {
public:
    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
public:
    virtual int getType() const;
    virtual int calcSize() const;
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
    virtual int getNextShapeKeys(hknpShapeKey* keysOut, int maxKeys, hknpShapeKey previousKey, hknpShapeKeyIteratorState* state) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, hknpShapeCollector* collector) const;

    hkUint16 m_flags;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape {
public:
    virtual int calcSize() const;
};

class hknpScaledConvexShapeBase : public hknpShape {
public:
    char m_padding[8];
    const hknpConvexShape* m_childShape;
};

struct hknpShapeInstance {
    bool isEmpty() const { return m_padding[4] != 0; }
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[30];
};

typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

class hknpCompoundShape : public hknpShape {
public:
    int getCapacity() const { return m_instances.getSize(); }
    bool isAllocated(hknpShapeInstanceId id) const { return !m_instances[id.value()].isEmpty(); }
    __forceinline void getAllInstanceIds(hkArray<hknpShapeInstanceId>& instanceIdsOut) const {
        const int capacity = getCapacity();
        instanceIdsOut.reserve(capacity);
        for (int i = 0; i < capacity; ++i) {
            if (isAllocated(hknpShapeInstanceId(i))) {
                instanceIdsOut.pushBackUnchecked(hknpShapeInstanceId(i));
            }
        }
    }
    const hknpShape* getInstanceShape(hknpShapeInstanceId id) const { return m_instances[id.value()].m_shape; }
    hkUint32 m_shapeTagCodecInfo;
    hkAabb m_aabb;
    hkVector4f m_boundingSphere;
    hkArray<hknpShapeInstance> m_instances;
};

class hknpTriangleShape : public hknpShape {
public:
    hkVector4f* getVertices() { return m_vertices.begin(); }
    hkVector4f* getPlanes() { return m_planes.begin(); }

    __forceinline void _setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d) {
        hkVector4f* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f normal;
        hkVector4Util::setNormalOfTriangle(normal, a, b, c);
        const hkSimdFloat32 invLength = normal.lengthInverse<3>();
        hkVector4f plane;
        plane.setXYZ_W(normal, -a.dot<3>(normal));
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

    char m_convexData[8];
    hkRelArray<hkVector4f> m_vertices;
    char m_polytopeData[0xc];
    hkRelArray<hkVector4f> m_planes;
};


class hknpInplaceTriangleShape {
public:
    hknpInplaceTriangleShape(hkReal radius);
    __declspec(align(16)) hkUint8 m_buffer[0xf0];
};

struct hknpShapeCollector {
    enum { IS_IDENTITY = 1, ROTATION_IDENTITY = 4, SCALE_IDENTITY = 8, TRIANGLES = 0x10 };

    hknpShapeCollector(hknpTriangleShape* prototype) : m_triangleShapePrototype(prototype), m_numShapeTags(0) {}

    __forceinline void reset(const hkTransformf& transform, int numShapes) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_shapeKeyPath.reset();
        m_transformOut = transform;
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_numShapeTags = 0;
        m_flags = SCALE_IDENTITY;
        if (transform.getRotation().isApproximatelyEqualSimd(hkRotationf::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            m_flags |= ROTATION_IDENTITY;
            if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
                m_flags |= IS_IDENTITY;
            }
        }
        for (int i = 0; i < numShapes; ++i) {
            m_shapeTags[i] = 0xffff;
        }
    }

    __forceinline void prepareShape(int index) {
        if (m_flags & TRIANGLES) {
            hknpTriangleShape* triangle = m_triangleShapePrototype;
            const hkUint16 triangleFlags = m_trianglesFlags[index];
            triangle->_setVertices(m_vertices[index * 4], m_vertices[index * 4 + 1], m_vertices[index * 4 + 2], m_vertices[index * 4 + 3]);
            triangle->m_flags = triangleFlags;
            triangle->m_convexRadius = m_convexRadius;
            triangle->m_userData = m_parentShape->m_userData;
            if (!(triangleFlags & 0x1000)) {
                hkVector4f* vertices = triangle->getVertices();
                vertices[3] = vertices[0];
            }
            m_shapeOut = triangle;
        }
        m_shapeTagOut = m_shapeTags[index];
    }

    __forceinline const hknpShape* getShape(int index) {
        if (!m_shapeOut) {
            prepareShape(index);
        }
        return m_shapeOut;
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape* m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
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
        : hknpShapeCollector(reinterpret_cast<hknpTriangleShape*>(&m_inplaceTriangle)), m_inplaceTriangle(0.01f) {}
    char m_leafData[0xc50 - 0x440];
    hknpInplaceTriangleShape m_inplaceTriangle;
};

template <class T>
class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }
    __forceinline ~hkLocalArray() {
        if (!wasReallocated()) {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    T* m_localMemory;
    int m_initialCapacity;
};


namespace bhkUtilFunctions {
bool CanAddToCombinedShape(const hknpShape* apShape);
}

// src: PC_PDB_2019 0x141d8c7c0
bool bhkUtilFunctions::CanAddToCombinedShape(const hknpShape* apShape)
{
    bool bResult = true;
    if (apShape) {
        switch (apShape->getType()) {
        case 5: {
            hknpShapeKey shapeKey = 0xffffffff;
            for (int more = apShape->getNextShapeKeys(&shapeKey, 1, 0xffffffff, &hknpShapeKeyIteratorState());
                 more && shapeKey != 0xffffffff && bResult;
                 more = apShape->getNextShapeKeys(&shapeKey, 1, shapeKey, &hknpShapeKeyIteratorState())) {
                hknpShapeCollectorWithInplaceTriangle collector;
                collector.reset(hkTransformf::getIdentity(), 10);
                apShape->getLeafShapes(&shapeKey, 1, &collector);
                bResult = CanAddToCombinedShape(collector.getShape(0));
            }
            break;
        }
        case 7:
        case 8: {
            hkLocalArray<hknpShapeInstanceId> instanceIds(16);
            const hknpCompoundShape* compound = static_cast<const hknpCompoundShape*>(apShape);
            compound->getAllInstanceIds(instanceIds);
            for (int i = 0; i < instanceIds.getSize() && bResult; ++i) {
                bResult = CanAddToCombinedShape(compound->getInstanceShape(instanceIds[i]));
            }
            break;
        }
        case 11:
            bResult = CanAddToCombinedShape(static_cast<const hknpScaledConvexShapeBase*>(apShape)->m_childShape);
            break;
        case 0:
        case 2:
        case 3:
        case 4:
            bResult = apShape->calcSize() <= 0x800;
            break;
        case 1:
            bResult = static_cast<const hknpConvexShape*>(apShape)->hknpConvexShape::calcSize() <= 0x800;
            break;
        }
    }
    return bResult;
}
}   // namespace ns_bhkUtilFunctions_CanAddToCombinedShape
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141d8dca0  bshavok/bhkUtilFunctions.cpp:1164
namespace ns_bhkUtilFunctions_AttachCollisionObjects {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};


template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  struct iterator {
    T *cur;
    Page *page;
    iterator() {}
    iterator(const iterator &it) : cur(it.cur), page(it.page) {}
    iterator(T *c, Page *p) : cur(c), page(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    T &operator*() const { return *cur; }
    void operator++() {
      ++cur;
      if (cur >= page->entries + N) {
        page = page->next;
        if (page)
          cur = page->entries;
      }
    }
  };
  Page *head, **tailLink, *tail, *freePages;
  T *write, *read;
  unsigned count;
  BSTObjectArena()
      : head(0), tailLink(&head), tail(0), freePages(0), write(0), read(0),
        count(0) {}
  ~BSTObjectArena();
  T *EndCursor() {
    T *e = write;
    if (tail && e >= tail->entries + N) {
      Page *n = tail->next;
      if (n)
        e = n->entries;
    }
    return e;
  }
  iterator end() { return iterator(EndCursor(), 0); }
  iterator begin() {
    return read == write ? iterator(EndCursor(), 0)
                         : iterator(head ? read : 0, head);
  }
};
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant>
    hknpConstraintId;
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    m_owner.acquireReadAccess();
  }
  ~Accessor() { m_owner.releaseReadAccess(); }
};

class hknpConstraintManager {
public:
  class Iterator {
  public:
    hknpConstraint *buffer;
    unsigned endIndex;
    hknpConstraintId id;
    Iterator(const hknpConstraintManager &) throw();
    const hknpConstraint &getConstraint() const { return buffer[id.value()]; }
    void next() {
      while (++id.m_value < endIndex)
        if (buffer[id.value()].m_bodyIdA.value() != 0x7fffffff)
          return;
      id.m_value = 0x7fffffff;
    }
  };
};
class hknpBSWorld {
public:
  struct Body {
    char properties[0x68];
    unsigned motionId;
    char dynamics[0x24];
  };
  hknpConstraintManager::Iterator getConstraintIterator() {
    hknpThreadSafetyCheck::Accessor<0> guard(m_threadSafetyCheck);
    return hknpConstraintManager::Iterator(m_constraintManager);
  }
  const Body &getBody(hknpBodyId id) {
    hknpThreadSafetyCheck::Accessor<0> guard(m_threadSafetyCheck);
    return bodies[(int)id.value()];
  }
  char worldHeader[0x20];
  Body *bodies;
  char bodyAndMotionManagers[0xf8];
  hknpConstraintManager m_constraintManager;
  char worldSystems[0x690 - 0x121];
  hknpThreadSafetyCheck m_threadSafetyCheck;
};
typedef BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>
    CollisionArena;
struct CollectObjects {
  CollisionArena *arena;
  explicit CollectObjects(CollisionArena *a) : arena(a) {}
};
extern void BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(NiAVObject *, const CollectObjects &) throw();
extern hknpBSWorld *bhkNPCollisionObject_AccessWorld(const bhkNPCollisionObject *) throw();
extern bool bhkNPCollisionObject_IsAddedToWorld(const bhkNPCollisionObject *) throw();
extern void hknpWorld_disableConstraint(hknpBSWorld *, unsigned) throw();
extern void hknpBSWorld_attachBodies(hknpBSWorld *, hknpBodyId, const hknpBodyId *, int, int) throw();
extern float bhkNPCollisionObject_GetMass(const bhkNPCollisionObject *) throw();
extern void hknpWorld_rebuildMotionMassProperties(hknpBSWorld *, unsigned, int) throw();
extern void hknpBSWorld_setBodyMass(hknpBSWorld *, hknpBodyId, float) throw();
namespace bhkUtilFunctions {
namespace AttachCollisionObjectsMassMode {
enum Enum { RebuildMass, CombinedMass, KeepMass };
}
// src: PC_PDB_2019 0x141d8dca0
void AttachCollisionObjects(
    NiAVObject *apObject,
    AttachCollisionObjectsMassMode::Enum aeAttachCollisionObjectsMassMode) {
  CollisionArena collisionObjectsA;
  BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(apObject, CollectObjects(&collisionObjectsA));
  if (collisionObjectsA.count > 1) {
    hknpBSWorld *world = bhkNPCollisionObject_AccessWorld(*collisionObjectsA.begin());
    float totalMass = 0.0f;
    hkLocalArray<hknpBodyId> bodiesToAttach(collisionObjectsA.count);
    for (auto object = collisionObjectsA.begin(), end = collisionObjectsA.end();
         object != end; ++object)
      if (bhkNPCollisionObject_IsAddedToWorld(*object)) {
        bodiesToAttach.pushBack((*object)->GetBodyId());
        totalMass += bhkNPCollisionObject_GetMass(*object);
      }
    if (bodiesToAttach.getSize() > 1) {
      hknpConstraintManager::Iterator it = world->getConstraintIterator();
      for (; it.id.value() != 0x7fffffff; it.next()) {
        if (bodiesToAttach.indexOf(it.getConstraint().m_bodyIdA) != -1 &&
            bodiesToAttach.indexOf(it.getConstraint().m_bodyIdB) != -1)
          hknpWorld_disableConstraint(world, it.id.value());
      }
      hknpBSWorld_attachBodies(world, bodiesToAttach[0], bodiesToAttach.begin() + 1,
                    bodiesToAttach.getSize() - 1, 2);
      if (aeAttachCollisionObjectsMassMode != AttachCollisionObjectsMassMode::KeepMass) {
        const hknpBSWorld::Body &body = world->getBody(bodiesToAttach[0]);
        hknpWorld_rebuildMotionMassProperties(world, body.motionId, 0);
        if (aeAttachCollisionObjectsMassMode == AttachCollisionObjectsMassMode::CombinedMass)
          hknpBSWorld_setBodyMass(world, bodiesToAttach[0], totalMass);
      }
    }
  }
}
}
}   // namespace ns_bhkUtilFunctions_AttachCollisionObjects

// @f4 0x141d8e160  bshavok/bhkUtilFunctions.cpp:1219
namespace ns_bhkUtilFunctions_DetachCollisionObjects {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};


template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  struct iterator {
    T *cur;
    Page *page;
    iterator() {}
    iterator(const iterator &it) : cur(it.cur), page(it.page) {}
    iterator(T *c, Page *p) : cur(c), page(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    T &operator*() const { return *cur; }
    void operator++() {
      ++cur;
      if (cur >= page->entries + N) {
        page = page->next;
        if (page)
          cur = page->entries;
      }
    }
  };
  Page *head, **tailLink, *tail, *freePages;
  T *write, *read;
  unsigned count;
  BSTObjectArena()
      : head(0), tailLink(&head), tail(0), freePages(0), write(0), read(0),
        count(0) {}
  ~BSTObjectArena();
  T *EndCursor() {
    T *e = write;
    if (tail && e >= tail->entries + N) {
      Page *n = tail->next;
      if (n)
        e = n->entries;
    }
    return e;
  }
  iterator end() { return iterator(EndCursor(), 0); }
  iterator begin() {
    return read == write ? iterator(EndCursor(), 0)
                         : iterator(head ? read : 0, head);
  }
};
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant>
    hknpConstraintId;
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    m_owner.acquireReadAccess();
  }
  ~Accessor() { m_owner.releaseReadAccess(); }
};

class hknpConstraintManager {
public:
  class Iterator {
  public:
    hknpConstraint *buffer;
    unsigned endIndex;
    hknpConstraintId id;
    Iterator(const hknpConstraintManager &) throw();
    const hknpConstraint &getConstraint() const { return buffer[id.value()]; }
    void next() {
      while (++id.m_value < endIndex)
        if (buffer[id.value()].m_bodyIdA.value() != 0x7fffffff)
          return;
      id.m_value = 0x7fffffff;
    }
  };
};
class hknpBSWorld {
public:
  char bodyAndMotionManagers[0x120];
  hknpConstraintManager m_constraintManager;
  char worldSystems[0x690 - 0x121];
  hknpThreadSafetyCheck m_threadSafetyCheck;
};
typedef BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>
    CollisionArena;
struct CollectObjects {
  CollisionArena *arena;
  explicit CollectObjects(CollisionArena *a) : arena(a) {}
};
extern void BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(NiAVObject *, const CollectObjects &) throw();
extern hknpBSWorld *bhkNPCollisionObject_AccessWorld(const bhkNPCollisionObject *) throw();
extern bool bhkNPCollisionObject_IsAddedToWorld(const bhkNPCollisionObject *) throw();
extern void hknpWorld_enableConstraint(hknpBSWorld *, unsigned, int) throw();
extern void hknpBSWorld_detachBodies(hknpBSWorld *, const hknpBodyId *, int, int) throw();
extern bhkNPCollisionObject *bhkNPCollisionObject_Getbhk_hknpBSWorld(const hknpBSWorld *,
                                           const hknpBodyId &) throw();
extern float bhkNPCollisionObject_GetMassFromSystemData(const bhkNPCollisionObject *) throw();
extern bool bhkNPCollisionObject_SetMass(bhkNPCollisionObject *, float) throw();
namespace bhkUtilFunctions {
namespace DetachCollisionObjectsMassMode {
enum Enum { RestoreMass };
}
// src: PC_PDB_2019 0x141d8e160
void DetachCollisionObjects(
    NiAVObject *apObject,
    DetachCollisionObjectsMassMode::Enum aeDetachCollisionObjectsMassMode) {
  CollisionArena collisionObjectsA;
  BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(apObject, CollectObjects(&collisionObjectsA));
  if (collisionObjectsA.count > 1) {
    hknpBSWorld *world = bhkNPCollisionObject_AccessWorld(*collisionObjectsA.begin());
    hkLocalArray<hknpBodyId> bodiesToDetach(collisionObjectsA.count);
    for (auto object = collisionObjectsA.begin(), end = collisionObjectsA.end();
         object != end; ++object)
      if (bhkNPCollisionObject_IsAddedToWorld(*object))
        bodiesToDetach.pushBack((*object)->GetBodyId());
    if (bodiesToDetach.getSize() > 1) {
      world->m_threadSafetyCheck.acquireReadAccess();
      hknpConstraintManager::Iterator it(world->m_constraintManager);
      world->m_threadSafetyCheck.releaseReadAccess();
      for (; it.id.value() != 0x7fffffff; it.next()) {
        if (bodiesToDetach.indexOf(it.getConstraint().m_bodyIdA) != -1 &&
            bodiesToDetach.indexOf(it.getConstraint().m_bodyIdB) != -1)
          hknpWorld_enableConstraint(world, it.id.value(), hknpActivationMode::ACTIVATE);
      }
      hknpBSWorld_detachBodies(world, bodiesToDetach.begin(), bodiesToDetach.getSize(), 0);
      if (aeDetachCollisionObjectsMassMode ==
          DetachCollisionObjectsMassMode::RestoreMass) {
        for (auto body = bodiesToDetach.begin(), end = bodiesToDetach.end();
             body != end; ++body) {
          bhkNPCollisionObject *object = bhkNPCollisionObject_Getbhk_hknpBSWorld(world, *body);
          if (object)
            bhkNPCollisionObject_SetMass(object, bhkNPCollisionObject_GetMassFromSystemData(object));
        }
      }
    }
  }
}
} // namespace bhkUtilFunctions
}   // namespace ns_bhkUtilFunctions_DetachCollisionObjects

// @f4 0x141d8eae0  bshavok/bhkUtilFunctions.cpp:1028
namespace ns_bhkUtilFunctions_GatherAttachedAndConstrainedSystemBodies {
class hknpBSWorld;




template <class Key> class BSTScrapSet {
public:
  struct Entry {
    Key key;
  };
};

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

template <>
class BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, false>
    : public BSTObjectArenaScrapAlloc {
public:
  typedef BSTScrapSet<hknpBodyId>::Entry Entry;
  enum { Capacity = 8 };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned int size;
  };

  BSTBTreePolicy() : uiActiveEntry(0), uiAllocatedSize(Capacity), pRoot(0), pAvailNodes(0) {
    Node *root = static_cast<Node *>(Allocate(128));
    root->size = 0;
    root->children[0] = 0;
    pRoot = root;
  }
  ~BSTBTreePolicy();

  bool SetAtImpl(const hknpBodyId &arKey, const hknpBodyId &arValue);

  bool HasKey(const hknpBodyId &arKey) const {
    if (!pRoot)
      return false;
    Node *node = pRoot;
    do {
      const unsigned int size = node->size;
      unsigned int lo = 0, hi = size;
      while (lo < hi) {
        const unsigned int mid = (lo + hi) >> 1;
        if (arKey <= node->keys[mid].key)
          hi = mid;
        else
          lo = mid + 1;
      }
      if (hi < size && node->keys[hi].key == arKey)
        return true;
      node = node->children[hi];
    } while (node);
    return false;
  }

  unsigned int uiActiveEntry;
  unsigned int uiAllocatedSize;
  Node *pRoot;
  Node *pAvailNodes;
};

extern void GatherConnectedBodies(const hknpBSWorld &arWorld, hknpBodyId aBodyId,
                          hkArray<hknpBodyId, hkContainerHeapAllocator> &arAttachedAndConstrainedBodies);

namespace bhkUtilFunctions {
// src: PC_PDB_2019 0x141d8eae0
void GatherAttachedAndConstrainedSystemBodies(const hknpBSWorld &arWorld, hknpBodyId aBodyId,
                                              hkArray<hknpBodyId, hkContainerHeapAllocator> &arAttachedAndConstrainedBodies) {
  GatherConnectedBodies(arWorld, aBodyId, arAttachedAndConstrainedBodies);
  BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, false> processedBodies;
  processedBodies.SetAtImpl(aBodyId, aBodyId);
  bool bAdded;
  do {
    bAdded = false;
    for (int i = 0; i < arAttachedAndConstrainedBodies.getSize() && !bAdded; ++i) {
      if (!processedBodies.HasKey(arAttachedAndConstrainedBodies[i])) {
        GatherConnectedBodies(arWorld, arAttachedAndConstrainedBodies[i], arAttachedAndConstrainedBodies);
        processedBodies.SetAtImpl(arAttachedAndConstrainedBodies[i], arAttachedAndConstrainedBodies[i]);
        bAdded = true;
      }
    }
  } while (bAdded);
  const int index = arAttachedAndConstrainedBodies.indexOf(aBodyId);
  if (index != -1)
    arAttachedAndConstrainedBodies.removeAt(index);
}
}
}   // namespace ns_bhkUtilFunctions_GatherAttachedAndConstrainedSystemBodies

// @f4 0x141d90260  bshavok/bhkUtilFunctions.cpp:936
namespace ns_GatherConstrainedSystemBodiesHelper {
class hknpBSWorld;

// src: PDB 1.10.155 (struct BSContainer and its ForEachResult enumerators)
struct BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
};

// src: PDB 1.10.155 (struct hknpBodyId, its base hkHandle and the discriminant type)

// src: PDB 1.10.155 (class hkpConstraintData, from the member type of hknpConstraintCinfo)



// src: PDB 1.10.155 (class NiPointer over its object pointer)
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class bhkNPCollisionObject, spSystem, uiSystemBodyIdx, the size and Getbhk)
class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld, const hknpBodyId& aBodyId);

    unsigned int QSystemBodyIdx() const { return uiSystemBodyIdx; }

    unsigned char unknown000[0x20];
    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};


template <class TMapKey, class TMapValue, class TEntry, class TAllocator, unsigned int NodeSizeParam, unsigned int NodeOrderParam>
class BSTBTreePolicy;

// src: PDB 1.10.155 (struct BSTHashMapTraits, its dependent types and the size)
template <class TMapKey, class TMapValue, class TPolicy>
struct BSTHashMapTraits
{
    typedef TMapKey KeyType;
    typedef TMapValue ValueType;
    typedef TPolicy PolicyType;
};

// src: PDB 1.10.155 (class BSTBTreePolicy, its base, members at their offsets, the nested Node, the constructor, SetAtImpl, QSizeImpl and QContainsKeyImpl)
template <class TMapKey, class TMapValue, class TEntry, class TAllocator, unsigned int NodeSizeParam, unsigned int NodeOrderParam>
class BSTBTreePolicy : protected TAllocator
{
public:
    struct Node
    {
        TEntry Entries[8];
        Node* pNodes[9];
        unsigned int uiUsedEntries;
    };

    BSTBTreePolicy()
    {
        uiActiveEntry = 0;
        uiAllocatedSize = 8;
        pRoot = 0;
        pAvailNodes = 0;
        Node* pNewNode = static_cast<Node*>(Allocate(NodeSizeParam));
        pNewNode->uiUsedEntries = 0;
        pNewNode->pNodes[0] = 0;
        pRoot = pNewNode;
    }

    typedef TEntry EntryType;

    ~BSTBTreePolicy();
    bool SetAtImpl(const TMapKey& arKey, const TMapValue& arValue);
    unsigned int QSizeImpl() const { return uiActiveEntry; }

    bool QContainsKeyImpl(const TMapKey& arKey) const
    {
        if (!pRoot)
            return false;

        const Node* pNode = pRoot;
        do
        {
            unsigned int uiUsedEntries = pNode->uiUsedEntries;
            unsigned int uiLo = 0;
            unsigned int uiHi = uiUsedEntries;
            while (uiLo < uiHi)
            {
                unsigned int uiMid = (uiLo + uiHi) / 2;
                if (arKey <= pNode->Entries[uiMid].Elem)
                    uiHi = uiMid;
                else
                    uiLo = uiMid + 1;
            }
            if (uiHi < uiUsedEntries && pNode->Entries[uiHi].Elem == arKey)
                return true;
            pNode = pNode->pNodes[uiHi];
        } while (pNode);
        return false;
    }

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

// src: PDB 1.10.155 (class BSTHashMapBase, its bases, QContainsKey, SetAt, QSize and ForEach)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::PolicyType
{
public:
    typedef typename TTraits::PolicyType PolicyType;
    typedef typename PolicyType::Node Node;

    BSTHashMapBase() {}

    bool QContainsKey(const typename TTraits::KeyType& arKey) const { return this->QContainsKeyImpl(arKey); }
    bool SetAt(const typename TTraits::KeyType& arKey, const typename TTraits::ValueType& arValue) { return this->SetAtImpl(arKey, arValue); }
    unsigned int QSize() const { return this->QSizeImpl(); }

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const;
};

// src: PDB 1.10.155 (class BSTBTree, its base BSTHashMapBase)
template <class TMapKey, class TMapValue, class TEntry, class TAllocator, unsigned int NodeSizeParam, unsigned int NodeOrderParam>
class BSTBTree : public BSTHashMapBase<BSTHashMapTraits<TMapKey, TMapValue, BSTBTreePolicy<TMapKey, TMapValue, TEntry, TAllocator, NodeSizeParam, NodeOrderParam> > >
{
public:
    BSTBTree() {}
};

// The lambda of GatherConstrainedSystemBodiesHelper, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
struct Lambda
{
    hkArray<hknpBodyId, hkContainerHeapAllocator>& arConstrainedBodiesA;
    bhkPhysicsSystem* pphysicsSystem;
    const hknpBodyId aBodyId;

    BSContainer::ForEachResult operator()(unsigned int auiSystemBodyIdx) const;
};

// src: PDB 1.10.155 (class BSTScrapSet, the nested Entry and SetForEachConstShimFunctor, Map, the constructor, GetIsElement, AddElement, AddElementUnique and ForEach)
template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T Elem;

        const T& QKey() const { return Elem; }
        const T& QValue() const { return Elem; }
    };

    template <class TFunctor>
    class SetForEachConstShimFunctor
    {
    public:
        SetForEachConstShimFunctor(const TFunctor& arFunctor) : rFunctor(arFunctor) {}

        BSContainer::ForEachResult operator()(const T& arKey, const T& arValue) const
        {
            return rFunctor(arKey);
        }

        const TFunctor& rFunctor;
    };

    BSTScrapSet() {}

    unsigned int QSize() const { return Map.QSize(); }
    bool GetIsElement(const T& arElem) const { return Map.QContainsKey(arElem); }
    bool AddElement(const T& arElem) { return Map.SetAt(arElem, arElem); }

    bool AddElementUnique(const T& arElem)
    {
        if (GetIsElement(arElem))
            return false;
        AddElement(arElem);
        return true;
    }

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const
    {
        Map.ForEach(SetForEachConstShimFunctor<TFunctor>(arFunctor));
    }

    BSTBTree<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Map;
};

BSContainer::ForEachResult BSTBTreePolicy_IterateNode_lambda_352b0f28(const BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node* apNode, const BSTScrapSet<unsigned int>::SetForEachConstShimFunctor<Lambda>& arFunctor); // BSTBTreePolicy<...>::IterateNode<...>

template <class TTraits>
template <class TFunctor>
void BSTHashMapBase<TTraits>::ForEach(const TFunctor& arFunctor) const
{
    typedef typename TTraits::PolicyType PolicyType;
    typedef typename PolicyType::Node Node;

    if (QSize() > 1)
    {
        const Node* pRootNode = this->pRoot;
        if (pRootNode)
        {
            unsigned int uiUsedEntries = pRootNode->uiUsedEntries;
            if (uiUsedEntries != 0)
            {
                const typename PolicyType::EntryType* pEntry = pRootNode->Entries;
                Node* const* pNodes = pRootNode->pNodes;
                do
                {
                    if (*pNodes && BSTBTreePolicy_IterateNode_lambda_352b0f28(*pNodes, arFunctor) != BSContainer::Continue)
                        return;
                    if (arFunctor(pEntry->QKey(), pEntry->QValue()) != BSContainer::Continue)
                        return;
                    ++pEntry;
                    ++pNodes;
                    --uiUsedEntries;
                } while (uiUsedEntries != 0);

                if (*pNodes)
                    BSTBTreePolicy_IterateNode_lambda_352b0f28(*pNodes, arFunctor);
            }
        }
    }
}

namespace
{
    // src: PC_PDB_2019 0x141d90260
    void GatherConstrainedSystemBodiesHelper(const hknpBSWorld& arWorld, hknpBodyId aBodyId, hkArray<hknpBodyId, hkContainerHeapAllocator>& arConstrainedBodiesA)
    {
        bhkNPCollisionObject* pNPCollisionObject = bhkNPCollisionObject::Getbhk(&arWorld, aBodyId);
        if (!pNPCollisionObject)
            return;
        bhkPhysicsSystem* pPhysicsSystem = pNPCollisionObject->spSystem.m_pObject;
        if (!pPhysicsSystem)
            return;

        BSTScrapSet<unsigned int> bodyIdxSet;
        unsigned int uiNumConstraints = pPhysicsSystem->GetNumConstraintCinfo();
        bodyIdxSet.AddElement(pNPCollisionObject->QSystemBodyIdx());

        bool bChanged;
        do
        {
            bChanged = false;
            for (unsigned int uiConstraint = 0; uiConstraint < uiNumConstraints; ++uiConstraint)
            {
                const hknpConstraintCinfo& arCinfo = pPhysicsSystem->GetConstraintCinfo(uiConstraint);
                if (bodyIdxSet.GetIsElement(arCinfo.m_bodyA.value()) && arCinfo.m_bodyB.value() != 0x7fffffff && !bodyIdxSet.GetIsElement(arCinfo.m_bodyB.value()))
                {
                    bodyIdxSet.AddElement(arCinfo.m_bodyB.value());
                    bChanged = true;
                }
                else if (bodyIdxSet.GetIsElement(arCinfo.m_bodyB.value()) && arCinfo.m_bodyA.value() != 0x7fffffff && !bodyIdxSet.GetIsElement(arCinfo.m_bodyA.value()))
                {
                    bodyIdxSet.AddElement(arCinfo.m_bodyA.value());
                    bChanged = true;
                }
            }
        } while (bChanged);

        if (bodyIdxSet.QSize() > 1)
        {
            Lambda lambda = { arConstrainedBodiesA, pPhysicsSystem, aBodyId };
            bodyIdxSet.ForEach(lambda);
        }
    }
}
}   // namespace ns_GatherConstrainedSystemBodiesHelper

// @f4 0x141d90840  bshavok/bhkUtilFunctions.cpp:1283
namespace ns_TraverseScenegraphUpdateBodyVelocities {
// src: PC_PDB_2019 0x141d90840

namespace DirectX
{
    struct XMVECTORI32
    {
        union
        {
            hkInt32 i[4];
            __m128 v;
        };
    };
    struct XMVECTORF32
    {
        union
        {
            float f[4];
            __m128 v;
        };
    };
    extern const XMVECTORI32 g_XMMask3;
    extern const XMVECTORF32 g_XMIdentityR3;

    __forceinline __m128 XMVectorAndInt(__m128 V1, __m128 V2) { return _mm_and_ps(V1, V2); }
    __forceinline __m128 XMVectorOrInt(__m128 V1, __m128 V2)
    {
        __m128i V = _mm_or_si128(_mm_castps_si128(V1), _mm_castps_si128(V2));
        return reinterpret_cast<__m128 *>(&V)[0];
    }
    __forceinline __m128 XMVectorMultiply(__m128 V1, __m128 V2) { return _mm_mul_ps(V1, V2); }
}

extern __m128 vBS2HkScaleSC_bhkUtilFunctions;   // vBS2HkScaleSC
extern float bhkWorld_fPhysicsUpdateTimeS;    // hard keyframe time step

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class __declspec(align(16)) NiMatrix3
{
public:
    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& arSrc)
    {
        _mm_store_ps(entry[0], _mm_load_ps(arSrc.entry[0]));
        _mm_store_ps(entry[1], _mm_load_ps(arSrc.entry[1]));
        _mm_store_ps(entry[2], _mm_load_ps(arSrc.entry[2]));
    }
    float entry[3][4];
};

class __declspec(align(16)) NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}
    NiTransform(const NiTransform& arSrc) : m_Rotate(arSrc.m_Rotate), m_fScale(1.0f)
    {
        _mm_store_ps(&m_Translate.x, _mm_load_ps(&arSrc.m_Translate.x));
    }

    NiTransform operator*(const NiTransform& arXform) const;

    NiMatrix3 m_Rotate;      // 00
    NiPoint3 m_Translate;    // 30
    float m_fScale;          // 3C
};

class NiNode;

class NiObject : public NiRefObject
{
public:
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual NiNode* IsNode();   // +0x20
};

class NiObjectNET : public NiObject
{
public:
    hkUint8 m_pad10[0x28 - 0x10];
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;                  // 28
    NiTransform m_kLocal;                // 30
    NiTransform m_kWorld;                // 70
    hkUint8 m_padB0[0x108 - 0xb0];
    hkUint64 m_uFlags;                   // 108
    bool GetBit45() const { return (m_uFlags >> 45) & 1; }
    hkUint8 m_pad110[0x120 - 0x110];
};

class NiNode : public NiAVObject
{
public:
    hkUint8 m_pad120[0x128 - 0x120];
    NiAVObject** m_pChildren;            // 128
    hkUint16 m_usCapacity;               // 130
    hkUint16 m_usSize;                   // 132
};

class hknpBSWorld
{
public:
    void markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void unmarkForWrite();   // unmarkForWrite
    void unmarkForRead();   // unmarkForRead
};

class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    bhkAutoWorldMark(hknpBSWorld* apWorld, MarkType aeMark) : pWorld(apWorld), eMark(aeMark)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Mark();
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

    hknpBSWorld* pWorld;
    MarkType eMark;
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    bool IsBodyKeyframed() const;
    bool IsBodyFirstAttachedToMotion() const;
    hknpBSWorld* AccessWorld();   // AccessWorld
    bool ApplyHardKeyframe(const hkTransformf& arTransform, float afTimeStep);
};

namespace
{
void TraverseScenegraphUpdateBodyVelocities(NiAVObject* apAVObject, const NiTransform& arParentWorldTransform, bhkAutoWorldMark& aWriteMark)
{
    if (apAVObject)
    {
        NiTransform xform = apAVObject->GetBit45() ? arParentWorldTransform : arParentWorldTransform * apAVObject->m_kLocal;

        bhkNPCollisionObject* pCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(apAVObject);
        if (pCollision && pCollision->IsBodyKeyframed() && pCollision->IsBodyFirstAttachedToMotion())
        {
            hkTransformf worldTransf;
            worldTransf.getColumn(0).m_quad = DirectX::XMVectorAndInt(_mm_load_ps(xform.m_Rotate.entry[0]), DirectX::g_XMMask3.v);
            worldTransf.getColumn(1).m_quad = DirectX::XMVectorAndInt(_mm_load_ps(xform.m_Rotate.entry[1]), DirectX::g_XMMask3.v);
            worldTransf.getColumn(2).m_quad = DirectX::XMVectorAndInt(_mm_load_ps(xform.m_Rotate.entry[2]), DirectX::g_XMMask3.v);
            worldTransf.getTranslation().m_quad = DirectX::XMVectorOrInt(DirectX::XMVectorMultiply(_mm_load_ps(&xform.m_Translate.x), vBS2HkScaleSC_bhkUtilFunctions), DirectX::g_XMIdentityR3.v);

            aWriteMark = bhkAutoWorldMark(pCollision->AccessWorld(), bhkAutoWorldMark::kWrite);
            pCollision->ApplyHardKeyframe(worldTransf, bhkWorld_fPhysicsUpdateTimeS);
        }

        NiNode* pNode = apAVObject->IsNode();
        if (pNode)
        {
            unsigned int uiCount = pNode->m_usSize;
            for (unsigned int i = 0; i < uiCount; ++i)
                TraverseScenegraphUpdateBodyVelocities(pNode->m_pChildren[i], xform, aWriteMark);
        }
    }
}
}
}   // namespace ns_TraverseScenegraphUpdateBodyVelocities

// @f4 0x141d91270  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions {
struct MaterialData {
    uint32_t a;
    uint32_t b;
};

struct ScatterEntry {
    MaterialData key;
    uint16_t value;
    ScatterEntry* next;
    ScatterEntry(const MaterialData& newKey, const uint16_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_MaterialData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, MaterialData key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const MaterialData* key, const uint16_t* value);
};

// src: PC_PDB_2019 0x141d91270
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const MaterialData* aKey, const uint16_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.a == aKey->a && cur->key.b == aKey->b) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_MaterialData(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_MaterialData_ushort_bhkUtilFunctions
