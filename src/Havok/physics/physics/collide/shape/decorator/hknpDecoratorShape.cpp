// Functions of Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "BSTArray.h"
#include "shared/ConstructedObject.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/hknpQueryFilterData.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hknpShapeKeyMask.h"
#include "hknpCollisionTypes.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpDecoratorShape.h"

// @f4 0x1418976d0  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:17
namespace ns_hknpDecoratorShape_ctor_hknpShape {
struct hknpDecoratorShape;


struct hknpDecoratorShape
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    unsigned short m_flags; // +0x10
    unsigned char m_numShapeKeyBits; // +0x12
    unsigned char m_dispatchType; // +0x13
    int m_convexRadius; // +0x14
    void* m_userData; // +0x18
    hkRefCountedProperties* m_properties; // +0x20
    uint8_t pad28[0x8];
    hknpShape* m_coreShape; // +0x30
};

extern unsigned char hknpDecoratorShape_vftable[];

hknpDecoratorShape* hknpDecoratorShape_ctor_hknpShape(hknpDecoratorShape* apArg1, hknpShape* shape)
{
    int value = shape->m_dispatchType;
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m_dispatchType = value;
    apArg1->m_properties = 0;
    apArg1->m0 = hknpDecoratorShape_vftable;
    apArg1->m_numShapeKeyBits = 0;
    apArg1->m_userData = 0;
    apArg1->m_convexRadius = 0;
    apArg1->m_flags = 0;
    apArg1->m_coreShape = shape;
    return apArg1;
}
}   // namespace ns_hknpDecoratorShape_ctor_hknpShape

// @f4 0x141897710  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:23
// Base constructor of the object.
void hknpShape_ctor(ConstructedObject* object);

extern const char hknpDecoratorShape_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hknpDecoratorShape_ctor_hkFinishLoadedObjectFlag(ConstructedObject* object)
{
    hknpShape_ctor(object);
    object->vtable = &hknpDecoratorShape_vftable;
    return object;
}

// @f4 0x141897740  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:53
namespace ns_hknpDecoratorShape_calcAabb {
struct hknpDecoratorShape;
struct hknpShape;

struct hknpDecoratorShape
{
    uint8_t pad0[0x30];
    hknpShape* m_coreShape; // +0x30
};

struct hknpShape
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb();
};


void hknpDecoratorShape_calcAabb(hknpDecoratorShape* apArg1)
{
    apArg1->m_coreShape->calcAabb();
}
}   // namespace ns_hknpDecoratorShape_calcAabb

// @f4 0x141897760  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:170
namespace ns_hknpDecoratorShape_getMutationSignals {
struct hknpDecoratorShape;

struct hknpDecoratorShape
{
    uint8_t pad0[0x30];
    hknpShape* m_coreShape; // +0x30
};



void hknpDecoratorShape_getMutationSignals(hknpDecoratorShape* apArg1)
{
    apArg1->m_coreShape->getMutationSignals();
}
}   // namespace ns_hknpDecoratorShape_getMutationSignals

// @f4 0x141897780  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:58




void hknpDecoratorShape_getNumberOfSupportVertices(const hknpDecoratorShape* apArg1)
{
    apArg1->m_coreShape->getNumberOfSupportVertices();
}

// @f4 0x1418977a0  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:63
namespace ns_hknpDecoratorShape_getSupportVertices {
struct hknpDecoratorShape;
struct hknpShape;

struct hknpDecoratorShape
{
    uint8_t pad0[0x30];
    hknpShape* m_coreShape; // +0x30
};

struct hknpShape
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb();
    virtual void getMutationSignals();
    virtual void getNumberOfSupportVertices();
    virtual void getSupportVertices();
};


void hknpDecoratorShape_getSupportVertices(hknpDecoratorShape* apArg1)
{
    apArg1->m_coreShape->getSupportVertices();
}
}   // namespace ns_hknpDecoratorShape_getSupportVertices

// @f4 0x1418977c0  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:68
namespace ns_hknpDecoratorShape_getSupportingVertex {
struct hknpDecoratorShape;
struct hknpShape;

struct hknpDecoratorShape
{
    uint8_t pad0[0x30];
    hknpShape* m_coreShape; // +0x30
};

struct hknpShape
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb();
    virtual void getMutationSignals();
    virtual void getNumberOfSupportVertices();
    virtual void getSupportVertices();
    virtual void getSupportingVertex();
};


void hknpDecoratorShape_getSupportingVertex(hknpDecoratorShape* apArg1)
{
    apArg1->m_coreShape->getSupportingVertex();
}
}   // namespace ns_hknpDecoratorShape_getSupportingVertex

// @f4 0x1418977e0  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:73
namespace ns_hknpDecoratorShape_convertVertexIdsToVertices {
struct hknpDecoratorShape;
struct hknpShape;

struct hknpDecoratorShape
{
    uint8_t pad0[0x30];
    hknpShape* m_coreShape; // +0x30
};

struct hknpShape
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb();
    virtual void getMutationSignals();
    virtual void getNumberOfSupportVertices();
    virtual void getSupportVertices();
    virtual void getSupportingVertex();
    virtual void convertVertexIdsToVertices();
};


void hknpDecoratorShape_convertVertexIdsToVertices(hknpDecoratorShape* apArg1)
{
    apArg1->m_coreShape->convertVertexIdsToVertices();
}
}   // namespace ns_hknpDecoratorShape_convertVertexIdsToVertices

// @f4 0x141897800  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:78




void hknpDecoratorShape_getNumberOfFaces(const hknpDecoratorShape* apArg1)
{
    apArg1->m_coreShape->getNumberOfFaces();
}

// @f4 0x141897820  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:83
namespace ns_hknpDecoratorShape_getFaceInfo {
struct hknpDecoratorShape;
struct hknpShape;

struct hknpDecoratorShape
{
    uint8_t pad0[0x30];
    hknpShape* m_coreShape; // +0x30
};

struct hknpShape
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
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
};


void hknpDecoratorShape_getFaceInfo(hknpDecoratorShape* apArg1)
{
    apArg1->m_coreShape->getFaceInfo();
}
}   // namespace ns_hknpDecoratorShape_getFaceInfo

// @f4 0x141897840  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:88
namespace ns_hknpDecoratorShape_getFaceVertices {
struct hknpDecoratorShape;
struct hknpShape;

struct hknpDecoratorShape
{
    uint8_t pad0[0x30];
    hknpShape* m_coreShape; // +0x30
};

struct hknpShape
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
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
};


void hknpDecoratorShape_getFaceVertices(hknpDecoratorShape* apArg1)
{
    apArg1->m_coreShape->getFaceVertices();
}
}   // namespace ns_hknpDecoratorShape_getFaceVertices

// @f4 0x141897860  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:93
namespace ns_hknpDecoratorShape_getSupportingFace {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkVector4f;

namespace hkcdGsk
{
    struct Cache;
}

class hknpShape
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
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
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& direction2, const hkcdGsk::Cache* cache, bool enabled, unsigned int count, hkVector4f& result, int& index);
};

class hknpDecoratorShape
{
public:
    uint8_t unknown000[0x30];
    hknpShape* decorated;
};

int hknpDecoratorShape_getSupportingFace(const hknpDecoratorShape* object, const hkVector4f& direction, const hkVector4f& surfacePoint, const hkcdGsk::Cache* gskCache, bool useB, unsigned int prevFaceId, hkVector4f& planeOut, int& minAngleOut)
{
    hknpShape* shape = object->decorated;
    return shape->getSupportingFace(direction, surfacePoint, gskCache, useB, prevFaceId, planeOut, minAngleOut);
}
}   // namespace ns_hknpDecoratorShape_getSupportingFace

// @f4 0x141897880  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:98
namespace ns_hknpDecoratorShape_calcMinAngleBetweenFaces {
struct hknpDecoratorShape;
struct hknpShape;

struct hknpDecoratorShape
{
    uint8_t pad0[0x30];
    hknpShape* m_coreShape; // +0x30
};

struct hknpShape
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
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
};


void hknpDecoratorShape_calcMinAngleBetweenFaces(const hknpDecoratorShape* apArg1)
{
    apArg1->m_coreShape->calcMinAngleBetweenFaces();
}
}   // namespace ns_hknpDecoratorShape_calcMinAngleBetweenFaces

// @f4 0x1418978a0  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:103
namespace ns_hknpDecoratorShape_getSignedDistances {
struct hknpDecoratorShape;
struct hknpShape;

struct hknpDecoratorShape
{
    uint8_t pad0[0x30];
    hknpShape* m_coreShape; // +0x30
};

struct hknpShape
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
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
};


void hknpDecoratorShape_getSignedDistances(hknpDecoratorShape* apArg1)
{
    apArg1->m_coreShape->getSignedDistances();
}
}   // namespace ns_hknpDecoratorShape_getSignedDistances

// @f4 0x1418978c0  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:108
namespace ns_hknpDecoratorShape_getSignedDistanceContacts {
// addr: 0x1418978c0
// src: reasoned from the virtual table layout

// Collision shape base: the key-mask factory is slot 18 of its virtual table, at 0x90.
class hknpShape
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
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
    virtual void hknpDecoratorShape_getSignedDistanceContacts(int a_key, float a_x, float a_y, int a_flags);   // 0x90

    unsigned __int64 m_state[5];     // 0x08..0x30
};

// A shape that wraps another shape and lets it decide what its key mask looks like.
class hknpDecoratorShape : public hknpShape
{
public:
    virtual void hknpDecoratorShape_getSignedDistanceContacts(int a_key, float a_x, float a_y, int a_flags);

    hknpShape* m_coreShape;          // 0x30
};

void hknpDecoratorShape::hknpDecoratorShape_getSignedDistanceContacts(int queryBody, float maxDistance, float vertexIdOffset, int contactPointsOut)
{
    m_coreShape->hknpDecoratorShape_getSignedDistanceContacts(queryBody, maxDistance, vertexIdOffset, contactPointsOut);
}
}   // namespace ns_hknpDecoratorShape_getSignedDistanceContacts

// @f4 0x1418978e0  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:115
namespace ns_hknpDecoratorShape_createShapeKeyMask {
// Havok shape types this accessor uses. The shared headers do not declare them.
// src: PC_PDB_2019 0x1418978e0




class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const void* transform, void* aabb) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertices, int numVertices) const;
    virtual void getSupportingVertex(const void* direction, void* vertex) const;
    virtual void convertVertexIdsToVertices(const unsigned char* ids, int numIds, void* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int face, void* plane, int& index) const;
    virtual int getFaceVertices(int face, int numVertices, void* plane, void* vertices) const;
    virtual int getSupportingFace(const void* direction, const void* point, int face, bool accept, int numVertices,
                                  void* vertices, int& index) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contacts) const;
    virtual int getSignedDistanceContacts(const void* body, float radius, int flags, void* writer) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;

private:
    void* m_shapeData[4]; // 0x10
};

class hknpDecoratorShape : public hknpShape
{
public:
    virtual hknpShapeKeyMask* createShapeKeyMask() const;

private:
    const hknpShape* m_coreShape; // 0x30
    int m_coreShapeSize;          // 0x38
};

hknpShapeKeyMask* hknpDecoratorShape::createShapeKeyMask() const
{
    return m_coreShape->createShapeKeyMask();
}
}   // namespace ns_hknpDecoratorShape_createShapeKeyMask

// @f4 0x141897900  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:123
namespace ns_hknpDecoratorShape_getShapeKeys {
// Havok shape types this accessor uses. The shared headers do not declare them.
// src: PC_PDB_2019 0x141897900




class hknpShape : public hkReferencedObject
{
public:
    struct GetShapeKeysConfig;

    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const void* transform, void* aabb) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertices, int numVertices) const;
    virtual void getSupportingVertex(const void* direction, void* vertex) const;
    virtual void convertVertexIdsToVertices(const unsigned char* ids, int numIds, void* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int face, void* plane, int& index) const;
    virtual int getFaceVertices(int face, int numVertices, void* plane, void* vertices) const;
    virtual int getSupportingFace(const void* direction, const void* point, int face, bool accept, int numVertices,
                                  void* vertices, int& index) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contacts) const;
    virtual int getSignedDistanceContacts(const void* body, float radius, int flags, void* writer) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int* shapeKeys, int numShapeKeys, int flags, const GetShapeKeysConfig& config) const;

private:
    void* m_shapeData[4]; // 0x10
};

class hknpDecoratorShape : public hknpShape
{
public:
    const hknpShape* m_coreShape; // 0x30
    int m_coreShapeSize;          // 0x38
};

extern "C" int hknpDecoratorShape_getShapeKeys(const hknpDecoratorShape* self, unsigned int* shapeKeysOut, int capacity, unsigned int previousKey,
                             const hknpShape::GetShapeKeysConfig& config)
{
    return self->m_coreShape->getShapeKeys(shapeKeysOut, capacity, previousKey, config);
}
}   // namespace ns_hknpDecoratorShape_getShapeKeys

// @f4 0x141897920  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:128
namespace ns_hknpDecoratorShape_getLeafShapes {
struct hknpDecoratorShape;
struct hknpShape;

struct hknpDecoratorShape
{
    uint8_t pad0[0x30];
    hknpShape* m_coreShape; // +0x30
};

struct hknpShape
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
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
    virtual void getLeafShapes();
};


void hknpDecoratorShape_getLeafShapes(hknpDecoratorShape* apArg1)
{
    apArg1->m_coreShape->getLeafShapes();
}
}   // namespace ns_hknpDecoratorShape_getLeafShapes

// @f4 0x141897940  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:133
namespace ns_hknpDecoratorShape_selectLevelOfDetail {
struct hknpDecoratorShape;
struct hknpShape;

struct hknpDecoratorShape
{
    uint8_t pad0[0x30];
    hknpShape* m_coreShape; // +0x30
};

struct hknpShape
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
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
    virtual void getLeafShapes();
    virtual void castRayImpl();
    virtual void queryPointImpl();
    virtual void vf24();
    virtual void vf25();
    virtual void selectLevelOfDetail();
};


void hknpDecoratorShape_selectLevelOfDetail(hknpDecoratorShape* apArg1)
{
    apArg1->m_coreShape->selectLevelOfDetail();
}
}   // namespace ns_hknpDecoratorShape_selectLevelOfDetail

// @f4 0x141897960  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:138
namespace ns_hknpDecoratorShape_castRayImpl {
// src: PC_PDB_2019 0x141897960

// The Havok collision shape classes are not part of the shared headers, so the part of them
// this override needs is declared here. The query types are only passed through, so the names
// are all the declaration needs.

class hknpCollisionQueryContext;
class hknpRayCastQuery;
class hknpQueryFilterData;
class hknpShapeQueryInfo;
class hknpCollisionQueryCollector;

// The collision shape base: the virtual table the decorator forwards through and the state
// every shape carries. The ray cast is slot 22 of that table, at 0xb0.
class hknpShape
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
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
    virtual void getLeafShapes();

    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
                             hknpCollisionQueryCollector* collector) const;   // 0xb0

    unsigned __int64 m_state[5];     // 0x08..0x30
};

// A shape that wraps another shape and lets it answer the shape queries.
class hknpDecoratorShape : public hknpShape
{
public:
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
                             hknpCollisionQueryCollector* collector) const;

    const hknpShape* m_coreShape;    // 0x30
    int m_coreShapeSize;             // 0x38
};

// The wrapped shape answers the query, so the decorator only hands the arguments on.
void hknpDecoratorShape::castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                                     const hknpQueryFilterData& targetShapeFilterData,
                                     const hknpShapeQueryInfo& targetShapeInfo,
                                     hknpCollisionQueryCollector* collector) const
{
    m_coreShape->castRayImpl(queryContext, query, targetShapeFilterData, targetShapeInfo, collector);
}
}   // namespace ns_hknpDecoratorShape_castRayImpl

// @f4 0x141897980  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:143
namespace ns_hknpDecoratorShape_queryPointImpl {
// src: PC_PDB_2019 0x141897980

// The Havok collision shape classes are not part of the shared headers, so the part of them
// this override needs is declared here. The query types are only passed through.

class hknpAabbQuery;


// The collision shape base: the virtual table the decorator forwards through and the state
// every shape carries. The box query is slot 23 of that table, at 0xb8.
class hknpShape
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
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
    virtual void getLeafShapes();
    virtual void castRayImpl();

    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                               const hknpShapeQueryInfo& targetShapeInfo,
                               hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;   // 0xb8

    unsigned __int64 m_state[5];     // 0x08..0x30
};

// A shape that wraps another shape and lets it answer the shape queries.
class hknpDecoratorShape : public hknpShape
{
public:
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                               const hknpShapeQueryInfo& targetShapeInfo,
                               hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;

    const hknpShape* m_coreShape;    // 0x30
    int m_coreShapeSize;             // 0x38
};

// The wrapped shape answers the query, so the decorator only hands the arguments on.
void hknpDecoratorShape::queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                                       const hknpShapeQueryInfo& targetShapeFilterData,
                                       const hknpQueryFilterData& targetShapeInfo,
                                       const hknpShapeQueryInfo& collector,
                                       hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const
{
    m_coreShape->queryAabbImpl(queryContext, query, targetShapeFilterData, targetShapeInfo, collector, hits,
                               nmpInOut);
}
}   // namespace ns_hknpDecoratorShape_queryPointImpl

// @f4 0x1418979a0  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:148
namespace ns_hknpDecoratorShape_queryAabbImpl_hkArray {
// src: PC_PDB_2019 0x1418979a0

// The Havok collision shape classes are not part of the shared headers, so the part of them
// this override needs is declared here. The query types are only passed through.

class hknpCollisionQueryContext;
class hknpAabbQuery;
class hknpShapeQueryInfo;
class hknpQueryFilterData;
class hkAabb;
class hkContainerHeapAllocator;

template <class T, class A>
class hkArray;

// The collision shape base: the virtual table the decorator forwards through and the state
// every shape carries. The box query override this decorator answers is slot 25, at 0xc8.
class hknpShape
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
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
    virtual void getLeafShapes();
    virtual void castRayImpl();
    virtual void queryPointImpl();
    virtual void Unk_c0();

    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                               const hknpShapeQueryInfo& targetShapeInfo,
                               hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;   // 0xc8

    unsigned __int64 m_state[5];     // 0x08..0x30
};

// A shape that wraps another shape and lets it answer the shape queries.
class hknpDecoratorShape : public hknpShape
{
public:
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                               const hknpShapeQueryInfo& targetShapeInfo,
                               hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;

    const hknpShape* m_coreShape;    // 0x30
    int m_coreShapeSize;             // 0x38
};

// The wrapped shape answers the query, so the decorator only hands the arguments on.
void hknpDecoratorShape::queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                                       const hknpShapeQueryInfo& queryShapeInfo,
                                       const hknpQueryFilterData& targetShapeFilterData,
                                       const hknpShapeQueryInfo& targetShapeInfo,
                                       hkArray<unsigned int, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const
{
    m_coreShape->queryAabbImpl(queryContext, query, queryShapeInfo, targetShapeFilterData, targetShapeInfo, hits,
                               nmpInOut);
}
}   // namespace ns_hknpDecoratorShape_queryAabbImpl_hkArray

// @f4 0x1418979c0  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:153
struct Target {
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24(int,int,int,int,int) = 0;
};
struct DecoratorShape {
    long long unk00, unk08, unk10, unk18, unk20, unk28;
    Target* target;
};
void hknpDecoratorShape_queryAabbImpl_hknpCollisionQueryCollector(DecoratorShape* shape,int a,int b,int c,int d,int e) { shape->target->vf24(a,b,c,d,e); }

// @f4 0x1418979e0  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:160
namespace ns_hknpDecoratorShape_buildMassProperties {
struct hknpDecoratorShape;
struct hknpShape;

struct hknpDecoratorShape
{
    uint8_t pad0[0x30];
    hknpShape* m_coreShape; // +0x30
};

struct hknpShape
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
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
    virtual void getLeafShapes();
    virtual void castRayImpl();
    virtual void queryPointImpl();
    virtual void vf24();
    virtual void vf25();
    virtual void selectLevelOfDetail();
    virtual void buildMassProperties();
};


void hknpDecoratorShape_buildMassProperties(hknpDecoratorShape* apArg1)
{
    apArg1->m_coreShape->buildMassProperties();
}
}   // namespace ns_hknpDecoratorShape_buildMassProperties

// @f4 0x141897a00  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.cpp:165
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28(void*);
};


void* hknpDecoratorShape_buildSurfaceGeometry(Object* apArg1, void* apArg2)
{
    apArg1->m30->vf28(apArg2);
    return apArg2;
}

// @f4 0x141897a20  Havok/physics/physics/collide/shape/decorator/hknpDecoratorShape.h:20
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpDecoratorShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141897a70
namespace ns_hknpDecoratorShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);


// Each thread's allocators; heap() serves the class allocators of Havok objects.
class hkMemoryRouter {
public:
    hkMemoryAllocator& heap() { return *m_heap; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    char m_stackAndTemp[0x58];
    hkMemoryAllocator* m_heap;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};


// The reference-counted base of Havok objects; the allocated size lives in the top half of the count word.
class hkReferencedObject : public hkBaseObject {
public:
    hkReferencedObject() : m_referenceCount(1), m_memSize(0xffff) {}
    virtual ~hkReferencedObject() {}

    uint16_t m_referenceCount;
    uint16_t m_memSize;
};

// The base of every physics shape; its destructor lives elsewhere.
class hknpShape : public hkReferencedObject {
public:
    hknpShape();
    virtual ~hknpShape();

    char m_shapeData[0x30 - 0x10];
};

// A shape that wraps another shape.  src: PC_PDB_2019 (64 bytes)
class hknpDecoratorShape : public hknpShape {
public:
    // The class allocator: blocks go back to the heap of the calling thread's router.
    static void operator delete(void* p)
    {
        hknpDecoratorShape* object = static_cast<hknpDecoratorShape*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSize == 0xffff ? sizeof(hknpDecoratorShape) : object->m_memSize);
    }

    const hknpShape* m_coreShape;
    int m_coreShapeSize;
};

// Constructing one here emits the class's vtable, and with it the scalar deleting destructor.
// src: PC_PDB_2019 0x141897a70
template <class T> void ConstructInPlace(void* where) { ::new (where) T; }
template void ConstructInPlace<hknpDecoratorShape>(void*);
}   // namespace ns_hknpDecoratorShape_scalar_deleting_dtor
