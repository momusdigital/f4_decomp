// Functions of Havok/physics/physics/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include <xmmintrin.h>
#include <cstdint>
#include <emmintrin.h>
#include "havok_base.h"
#include "shared/ConstructedObject.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpSparseCompactMap.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeQueryInfo.h"
#include "hknpSolverInfo.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpShapeInstanceIdDiscriminant.h"

// @f4 0x14165c610  Havok/physics/physics/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape.cpp:37
// Base constructor of the object.
void hknpCompoundShape_ctor(ConstructedObject* object);

extern const char hknpDynamicCompoundShape_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hknpDynamicCompoundShape_ctor_hkFinishLoadedObjectFlag(ConstructedObject* object)
{
    hknpCompoundShape_ctor(object);
    object->vtable = &hknpDynamicCompoundShape_vftable;
    return object;
}

// @f4 0x14165c640  Havok/physics/physics/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape.cpp:42
namespace ns_hknpDynamicCompoundShape_dtor {
struct hknpDynamicCompoundShape;

class hknpDynamicCompoundShapeData;
struct hknpDynamicCompoundShape
{
    void* m0; // +0x0
    uint8_t pad8[0xb8];
    hknpDynamicCompoundShapeData* m_boundingVolumeData; // +0xc0
};

extern unsigned char hknpDynamicCompoundShape_vftable[];
void hknpCompoundShape_dtor(void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hknpDynamicCompoundShape_dtor(hknpDynamicCompoundShape* apArg1)
{
    apArg1->m0 = hknpDynamicCompoundShape_vftable;
    if (apArg1->m_boundingVolumeData != 0)
    {
        HkRemoveReference(apArg1->m_boundingVolumeData);
        apArg1->m_boundingVolumeData = 0;
    }
    hknpCompoundShape_dtor(apArg1);
}
}   // namespace ns_hknpDynamicCompoundShape_dtor

// @f4 0x14165c6c0  Havok/physics/physics/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape.cpp:51
extern unsigned char hknpDynamicCompoundShapeClass[];

void* hknpDynamicCompoundShape_getClassType()
{
    return hknpDynamicCompoundShapeClass;
}

// @f4 0x14165c6d0  Havok/physics/physics/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape.cpp:57
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpDynamicCompoundShape_addInstances {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS


class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum : int;

protected:
    __declspec(align(16)) hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};


class hknpCompositeShape : public hknpShape
{
protected:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    unsigned char m_padding[30];  // Holds the free-list link and is cleared on allocation.

    hknpShapeInstance& operator=(const hknpShapeInstance&);
};

template<class T>
struct hkFreeListArrayElement
{
    T uiUnknown00;  // meaning unknown
};

template<class T, class Index, int Growth, class Operations>
struct hkFreeListArray
{
    hkArray<hkFreeListArrayElement<T> > uiUnknown00;  // meaning unknown
    int uiUnknown10;  // meaning unknown

    void grow(int);
    // @f4-second-body 0x14165d010
    unsigned int isFull() const { return uiUnknown10 == -1; }

    Index allocate();
};

// @f4-second-body 0x14165cf30
template<>
inline hknpShapeInstanceId hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance>::allocate()
{
    if (uiUnknown10 < 0)
        grow(8);
    int index = uiUnknown10;
    hknpShapeInstance& slot = uiUnknown00[hknpShapeInstanceId(index).value()].uiUnknown00;
    memcpy(&uiUnknown10, slot.m_padding, sizeof(uiUnknown10));
    memcpy(&slot.m_transform, &hkTransformf::getIdentity(), sizeof(slot.m_transform));
    _mm_storeu_ps(slot.m_scale.m_quad.m128_f32, hkVector4f::getConstant<HK_QUADREAL_1>().m_quad);
    slot.m_shape.unsetAndDontDecrementRefCount();
    slot.m_shapeTag = 0xFFFF;
    slot.m_destructionTag = 0xFFFF;
    slot.m_transform.getColumn(0).setInt24W(0x40);
    hkString::memSet(slot.m_padding, 0, sizeof(slot.m_padding));
    return hknpShapeInstanceId(index);
}

template<class T>
struct hkSignal1
{
    hkUlong uiUnknown00;  // meaning unknown
    void fire(T);
};

class hknpShapeSignals
{
public:
    hkSignal1<unsigned char> uiUnknown00;  // meaning unknown
};

class hknpCompoundShape : public hknpCompositeShape
{
protected:
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};

class hknpDynamicCompoundShape : public hknpCompoundShape
{
public:
    virtual void UnknownVirtual20(), UnknownVirtual28();
    virtual void UnknownVirtual30(), UnknownVirtual38(), UnknownVirtual40(), UnknownVirtual48();
    virtual void UnknownVirtual50(), UnknownVirtual58(), UnknownVirtual60(), UnknownVirtual68();
    virtual void UnknownVirtual70(), UnknownVirtual78(), UnknownVirtual80(), UnknownVirtual88();
    virtual void UnknownVirtual90(), UnknownVirtual98(), UnknownVirtualA0(), UnknownVirtualA8();
    virtual void UnknownVirtualB0(), UnknownVirtualB8(), UnknownVirtualC0(), UnknownVirtualC8();
    virtual void UnknownVirtualD0(), UnknownVirtualD8(), UnknownVirtualE0(), UnknownVirtualE8();
    virtual bool updateAabb();

    void addInstances(const hknpShapeInstance* instances, int numInstances, hknpShapeInstanceId* instanceIdsOut);

protected:
    void addInstancesToBoundingVolume(const hknpShapeInstanceId* instanceIds, int numInstances);
};

// src: PC_PDB_2019 0x14165c6d0
void hknpDynamicCompoundShape::addInstances(const hknpShapeInstance* instances,
    int numInstances, hknpShapeInstanceId* instanceIdsOut)
{
    hknpShapeInstanceId* instanceIds = instanceIdsOut ? instanceIdsOut
        : hkAllocateStack<hknpShapeInstanceId>(numInstances);

    if (numInstances > 0)
    {
        const hknpShapeInstance* source = instances;
        hknpShapeInstanceId* output = instanceIds;
        for (int i = 0; numInstances > i; ++i)
        {
            if (m_instances.isFull())
                *output = hknpShapeInstanceId::invalid();
            else
            {
                hknpShapeInstanceId id(m_instances.allocate());
                hknpShapeInstance& destination = m_instances.uiUnknown00[id.value()].uiUnknown00;
                *output = id;
                destination = *source;
            }
            ++source;
            ++output;
        }
    }

    addInstancesToBoundingVolume(instanceIds, numInstances);
    if (!instanceIdsOut)
        hkDeallocateStack(instanceIds, numInstances);

    unsigned char mutationFlags = 2;
    if (updateAabb())
        mutationFlags = 3;
    m_mutationSignals.uiUnknown00.fire(mutationFlags);
}
}   // namespace ns_hknpDynamicCompoundShape_addInstances
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14165c8e0  Havok/physics/physics/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape.cpp:117
namespace ns_hknpDynamicCompoundShape_removeInstances {

extern const hkTransformf g_vectorfConstants_29_m128_f32_0;
extern const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern "C" void* hkString_memSet(void*, int, unsigned int);

struct ShapeInstanceVector {
    explicit ShapeInstanceVector(const hkVector4f& vector) {
        memcpy(m_values, &vector, sizeof(m_values));
    }

    hkUint32 m_values[4];
};

struct ShapeInstanceTransform {
    explicit ShapeInstanceTransform(const hkTransformf& transform) {
        memcpy(m_columns, &transform, sizeof(m_columns));
    }

    hkUint32 m_columns[4][4];
};

struct hknpShapeInstance {
    hknpShapeInstance()
        : m_transform(g_vectorfConstants_29_m128_f32_0), m_scale(g_vectorfConstants_3_m128_f32_0), m_shape(), m_shapeTag(0xffff), m_reservedTag(0xffff) {
        hkVector4f firstColumn = g_vectorfConstants_29_m128_f32_0.getColumn(0);
        firstColumn.setInt24W(0x40);
        m_transform.m_columns[0][3] = reinterpret_cast<const hkUint32*>(&firstColumn)[3];
        hkString_memSet(m_shapeKeyData, 0, sizeof(m_shapeKeyData));
        m_shapeKeyData[4] = 0xff;
    }

    ShapeInstanceTransform m_transform;
    ShapeInstanceVector m_scale;
    hkRefPtr<const hknpShape> m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_reservedTag;
    hkUint8 m_shapeKeyData[30];
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<short, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

template <typename T> struct __declspec(align(16)) hkFreeListArrayElement {
    T& value() { return *reinterpret_cast<T*>(m_storage); }

    union {
        unsigned char m_storage[sizeof(T)];
        struct {
            char m_stateBeforeNext[0x5c];
            int m_next;
        } m_empty;
    };
};

template <typename T, typename Id, int Growth, typename Policy> struct hkFreeListArray {
    void release(Id id) {
        hkFreeListArrayElement<T>& element = m_elements[id.value()];
        element.value().m_shape = nullptr;
        const int next = m_firstFree;
        ::new (&element.value()) T;
        element.m_empty.m_next = next;
        m_firstFree = id.value();
    }

    hkArray<hkFreeListArrayElement<T>> m_elements;
    int m_firstFree;
};

template <typename T> class hkSignal1 {
public:
    void fire(T);

private:
    void* m_slots;
};

class hknpDynamicCompoundShape : public hkReferencedObject {
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb() const;
    virtual void getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual void getSupportVertices() const;
    virtual void getSupportingVertex() const;
    virtual void convertVertexIdsToVertices() const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo() const;
    virtual void getFaceVertices() const;
    virtual void getSupportingFace() const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances() const;
    virtual void getSignedDistanceContacts() const;
    virtual void createShapeKeyMask() const;
    virtual void getShapeKeys() const;
    virtual void getLeafShapes() const;
    virtual void castRayImpl() const;
    virtual void queryPointImpl() const;
    virtual void queryAabbCollectorImpl() const;
    virtual void queryAabbKeysImpl() const;
    virtual void selectLevelOfDetail() const;
    virtual void buildMassProperties() const;
    virtual void buildSurfaceGeometry() const;
    virtual void checkConsistency() const;
    virtual bool updateAabb();

    void removeInstances(const hknpShapeInstanceId* instanceIds, int numInstances);

protected:
    void removeInstancesFromBoundingVolume(const hknpShapeInstanceId* instanceIds, int numInstances);

private:
    hkUint8 m_stateBeforeInstances[0x50];
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkUint8 m_stateBeforeShapeChanged[0x30];
    hkSignal1<hkUint8> m_shapeChanged;
};

static_assert(sizeof(hkFreeListArrayElement<hknpShapeInstance>) == 0x80, "Instance slot layout");

// src: PC_PDB_2019 0x14165c8e0
void hknpDynamicCompoundShape::removeInstances(const hknpShapeInstanceId* instanceIds, int numInstances) {
    removeInstancesFromBoundingVolume(instanceIds, numInstances);
    for (int index = 0; index < numInstances; ++index)
        m_instances.release(instanceIds[index]);

    enum MutationFlags { AABB_CHANGED = 1, INSTANCES_REMOVED = 4 };
    hkUint8 mutationFlags = INSTANCES_REMOVED;
    if (updateAabb())
        mutationFlags |= AABB_CHANGED;
    m_shapeChanged.fire(mutationFlags);
}
}   // namespace ns_hknpDynamicCompoundShape_removeInstances

// @f4 0x14165ca40  Havok/physics/physics/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape.cpp:140
namespace ns_hknpDynamicCompoundShape_updateInstances {
namespace hknpShapeType {
enum Enum : int;
}

class hknpShapeSignals;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
class hknpCollisionQueryCollector;
struct hkGeometry;
namespace hkcdGsk {
struct Cache;
}

template <typename T> class hkBlockStream {
public:
    class Writer;
};

class hknpShape : public hkReferencedObject {
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(const hkUint8*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex*) const;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const hkcdGsk::Cache*, bool,
        unsigned int, hkVector4f&, int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(const hknpCdBody&, float, int, hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, const GetShapeKeysConfig&) const;
    virtual int getLeafShapes(const unsigned int*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(hknpCollisionQueryContext*, const hknpRayCastQuery&, const hknpQueryFilterData&,
        const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(hknpCollisionQueryContext*, const hknpPointQuery&, const hknpQueryFilterData&,
        const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
        const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*, hkAabb*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
        const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<unsigned int>*, hkAabb*) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo&, const hknpCdBody&, int) const;
    virtual void buildMassProperties(const MassConfig&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, hkGeometry*) const;
    virtual void checkConsistency() const;
};

struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_reservedTag;
    char m_shapeKeyData[30];
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<short, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

template <typename T> struct __declspec(align(16)) hkFreeListArrayElement {
    T& value() { return *reinterpret_cast<T*>(m_storage); }

    unsigned char m_storage[sizeof(T)];
};

template <typename T, typename Id, int Growth, typename Policy>
struct hkFreeListArray {
    T& operator[](Id id) { return m_elements[id.value()].value(); }

    hkArray<hkFreeListArrayElement<T>> m_elements;
    int m_firstFree;
};

template <typename T> class hkSignal1 {
public:
    void fire(T);

private:
    void* m_slots;
};

class hknpCompoundShape : public hknpShape {
public:
    virtual bool updateAabb();

protected:
    hkUint8 m_stateBeforeInstances[0x50];
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkUint8 m_stateBeforeShapeChanged[0x30];
    hkSignal1<hkUint8> m_shapeChanged;
};

class hknpDynamicCompoundShape : public hknpCompoundShape {
public:
    void updateInstances(const hknpShapeInstanceId* ids, int numInstances, const hknpShapeInstance* instances);

protected:
    void updateInstancesInBoundingVolume(const hknpShapeInstanceId*, int);
};

// src: PC_PDB_2019 0x14165ca40
void hknpDynamicCompoundShape::updateInstances(const hknpShapeInstanceId* instanceIds, int numInstances,
    const hknpShapeInstance* instances)
{
    for (int index = 0; index < numInstances; ++index)
        m_instances[instanceIds[index]] = instances[index];

    updateInstancesInBoundingVolume(instanceIds, numInstances);

    enum MutationFlags { AABB_CHANGED = 1, INSTANCES_UPDATED = 4 };
    hkUint8 flags = INSTANCES_UPDATED;
    if (updateAabb())
        flags |= AABB_CHANGED;
    m_shapeChanged.fire(flags);
}
}   // namespace ns_hknpDynamicCompoundShape_updateInstances

// @f4 0x14165cbd0  Havok/physics/physics/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape.cpp:166
namespace ns_hknpDynamicCompoundShape_setInstanceTransforms {



// src: PC_PDB_2019 (class name)

typedef hkHandle<short, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

// A signal with one argument.  src: PC_PDB_2019 (class name)
template <class P0>
class hkSignal1 {
public:
    // src: PC_PDB_2019 0x14165bf20
    void fire(P0 p0);

    uint64_t m_slots;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class hknpShape {
public:
    // src: PC_PDB_2019
    enum ScaleMode {
        SCALE_SURFACE = 0,
        SCALE_VERTICES = 1
    };

    // src: reasoned name
    enum MutationFlags {
        MUTATION_AABB_CHANGED = 1 << 0,
        MUTATION_DISCARD_CACHED_DISTANCES = 1 << 1
    };
};

// One instance of a compound shape.  src: PC_PDB_2019 (class name)
struct hknpShapeInstance {
    // src: reasoned name
    enum Flags {
        SCALE_SURFACE = 1 << 5
    };

    // src: PC_PDB_2019 0x141659af0
    void setTransform(const hkTransformf& transform);

    // src: PC_PDB_2019 0x141659bc0
    void setScale(const hkVector4f& scale, hknpShape::ScaleMode mode);

    // src: PC_PDB_2019 0x140068fe0
    hknpShape::ScaleMode getScaleMode() const
    {
        return (m_flags & SCALE_SURFACE) ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES;
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t m_flags;  // src: reasoned name
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t m_shape_m_pntr;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

// src: PC_PDB_2019 (class name)
class hknpDynamicCompoundShape {
public:
    virtual void Unk00();
    virtual void Unk01();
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
    virtual void Unk24();
    virtual void Unk25();
    virtual void selectLevelOfDetail();
    virtual void buildMassProperties();
    virtual void buildSurfaceGeometry();
    virtual void checkConsistency();
    // src: PC_PDB_2019 0x1415223a0
    virtual bool updateAabb();

    // src: PC_PDB_2019 0x14165cbd0
    void setInstanceTransforms(const hknpShapeInstanceId* ids, int numIds, const hkTransformf* transforms, const hkVector4f* scales);

protected:
    // src: PC_PDB_2019 0x141524000
    void updateInstancesInBoundingVolume(const hknpShapeInstanceId* ids, int numIds);

public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t m_userData;
    uint64_t m_properties;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_edgeWeldingMap_m_primaryKeyToIndex_m_data;
    uint64_t unk40;
    uint64_t m_edgeWeldingMap_m_valueAndSecondaryKeys_m_data;
    uint64_t unk50;
    uint64_t unk58;
    hknpShapeInstance* m_instances;  // src: reasoned name
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    hkSignal1<uint8_t> m_mutationSignal;  // src: reasoned name
};

// src: PC_PDB_2019 0x14165cbd0
void hknpDynamicCompoundShape::setInstanceTransforms(const hknpShapeInstanceId* instanceIds, int numInstances, const hkTransformf* transforms, const hkVector4f* scales)
{
    for (int i = 0; i < numInstances; i++) {
        hknpShapeInstance& instance = m_instances[instanceIds[i].m_value];
        if (transforms) {
            instance.setTransform(transforms[i]);
        }
        if (scales) {
            instance.setScale(scales[i], instance.getScaleMode());
        }
    }

    updateInstancesInBoundingVolume(instanceIds, numInstances);

    uint8_t mutationFlags = hknpShape::MUTATION_DISCARD_CACHED_DISTANCES;
    if (updateAabb()) {
        mutationFlags |= hknpShape::MUTATION_AABB_CHANGED;
    }
    m_mutationSignal.fire(mutationFlags);
}
}   // namespace ns_hknpDynamicCompoundShape_setInstanceTransforms

// @f4 0x14165ccd0  Havok/physics/physics/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape.cpp:199
namespace ns_hknpDynamicCompoundShape_calcSize {
class hknpDynamicCompoundShape { public: virtual int calcSize() const; };
// src: PC_PDB_2019 0x14165ccd0
int hknpDynamicCompoundShape::calcSize() const { return 208; }
}   // namespace ns_hknpDynamicCompoundShape_calcSize

// @f4 0x14165cce0  Havok/physics/physics/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape.h:28
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpDynamicCompoundShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14165cd30  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hknpShape_operator_assign_hknpDynamicCompoundShape {
// src: PC_PDB_2019 0x14165cd30 (twin 0x14165cd30)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hknpShape_operator_assign_hknpDynamicCompoundShape(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hknpShape_operator_assign_hknpDynamicCompoundShape(b);
}
}   // namespace ns_hkRefPtr_hknpShape_operator_assign_hknpDynamicCompoundShape

// @f4 0x14165cdd0
namespace ns_hknpShapeInstance_operator_assign {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;









struct hknpShapeInstance
{
    hknpShapeInstance& operator=(const hknpShapeInstance& __that);

    hkTransformf              m_transform;
    hkVector4f                m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short            m_shapeTag;
    unsigned short            m_destructionTag;
    unsigned char             m_padding[30];
};

// The member-wise copy assignment (implicit in Havok's source).
// src: PC_PDB_2019 0x14165cdd0
hknpShapeInstance& hknpShapeInstance::operator=(const hknpShapeInstance& __that)
{
    m_transform = __that.m_transform;
    m_scale = __that.m_scale;
    m_shape = __that.m_shape;
    m_shapeTag = __that.m_shapeTag;
    m_destructionTag = __that.m_destructionTag;
    for (int i = 0; i < 30; ++i)
    {
        m_padding[i] = __that.m_padding[i];
    }
    return *this;
}
}   // namespace ns_hknpShapeInstance_operator_assign

// @f4 0x14165ced0
namespace ns_hknpDynamicCompoundShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpDynamicCompoundShape_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpDynamicCompoundShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpDynamicCompoundShape_scalar_deleting_dtor

// @f4 0x14165cff0  Havok/physics/physics/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape.h:98
// Virtual slot 1 of CombatBlackboardMember<CombatBlackboardMemberBase, NiPointer<CombatCoverLocation>>:
// a constant accessor returning 8.
int hknpDynamicCompoundShape_getType()
{
    return 8;
}

// @f4 0x14165d000  Havok/common/base/types/hkhandle.h:78
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_invalid(Object* apArg1)
{
    apArg1->m0 = 0x7fff;
    return apArg1;
}

// @f4 0x14165d010  Havok/common/base/container/freelistarray/hkfreelistarray.inl:192
namespace ns_hkFreeListArray_isFull {
struct hknpShapeInstanceIdDiscriminant;

// A handle into a free-list array: an index with a discriminant that tells handles of different
// arrays apart.
template <class T, T Value, class D>
struct hkHandle;

struct hknpShapeInstance;

// A free list of shape instances; the index of the first free entry is -1 when none is left.
template <class T, class Handle, int N, class T2>
class hkFreeListArray
{
public:
    unsigned int isFull() const;

private:
    uint8_t Storage[0x10];          // the element storage; not touched here
    int     m_firstFree;            // 0x10
};

template <class T, class Handle, int N, class T2>
unsigned int hkFreeListArray<T, Handle, N, T2>::isFull() const
{
    return m_firstFree == -1;
}

template class hkFreeListArray<hknpShapeInstance,
                               hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>,
                               8,
                               hknpShapeInstance>;

// src: PC_PDB_2019 0x14165d010
}   // namespace ns_hkFreeListArray_isFull

// @f4 0x14165d020  Havok/common/base/container/freelistarray/hkfreelistarray.inl:138
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkFreeListArray_release_hknpShapeInstance {
#define HK_FORCE_INLINE __forceinline

// src: PC_PDB_2019 0x14165d020
// hkFreeListArray<hknpShapeInstance, ...>::release: destroys the instance in the slot, resets it to a default
// instance, marks it empty and links it into the free list.


// src: Havok (hkTransformf)
struct hkTransformf
{
    hkVector4f m_rotation[3];     // 00
    hkVector4f m_translation;     // 30
};

extern __m128 g_vectorfConstants_29_m128_f32_0;   // (1, 0, 0, 0)
extern __m128 g_vectorfConstants_30_m128_f32_0;   // (0, 1, 0, 0)
extern __m128 g_vectorfConstants_31_m128_f32_0;   // (0, 0, 1, 0)
extern __m128 g_vectorfConstants_32_m128_f32_0;   // (0, 0, 0, 1)
extern __m128 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)

// hkString::memSet (src: Havok; the address is bound under another name)
void hkString_memSet(void* dst, int c, int n) throw();


// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};




typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

// src: Havok (hknpShapeInstance, reduced)
struct hknpShapeInstance
{
    HK_FORCE_INLINE hknpShapeInstance()
    {
        _mm_storeu_ps((float*)&m_transform.m_rotation[0], g_vectorfConstants_29_m128_f32_0);
        _mm_storeu_ps((float*)&m_transform.m_rotation[1], g_vectorfConstants_30_m128_f32_0);
        _mm_storeu_ps((float*)&m_transform.m_rotation[2], g_vectorfConstants_31_m128_f32_0);
        _mm_storeu_ps((float*)&m_transform.m_translation, g_vectorfConstants_32_m128_f32_0);
        _mm_storeu_ps((float*)&m_scale, g_vectorfConstants_3_m128_f32_0);
        m_shape.m_pntr = 0;
        m_shapeTag = -1;
        m_transform.m_rotation[0].m_quad.m128_i32[3] = 0x3f000040;
        hkString_memSet(m_padding, 0, sizeof(m_padding));
    }

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    static HK_FORCE_INLINE void setEmpty(hknpShapeInstance& element, unsigned int next)
    {
        new (&element) hknpShapeInstance();
        element.m_padding[4] = 0xff;
        *(unsigned int*)element.m_padding = next;
    }

    hkTransformf m_transform;               // 00
    hkVector4f m_scale;                         // 40
    hkRefPtr<const hknpShape> m_shape;      // 50
    int m_shapeTag;                         // 58
    unsigned char m_padding[30];            // 5c
};

// src: Havok (hkFreeListArrayElement<T>)
template <typename T>
struct hkFreeListArrayElement
{
    T m_element;
};


// src: Havok (hkFreeListArray)
template <typename T, typename INDEX, int GROWTH, typename OPS>
struct hkFreeListArray
{
    void release(INDEX index);

    hkArray<hkFreeListArrayElement<T> > m_elements;    // 00
    int m_firstFree;                                    // 10
};

template <typename T, typename INDEX, int GROWTH, typename OPS>
void hkFreeListArray<T, INDEX, GROWTH, OPS>::release(INDEX index)
{
    T& element = m_elements[index.value()].m_element;
    element.~T();
    OPS::setEmpty(element, m_firstFree);
    m_firstFree = index.value();
}

template struct hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance>;
}   // namespace ns_hkFreeListArray_release_hknpShapeInstance
#pragma pop_macro("HK_FORCE_INLINE")
