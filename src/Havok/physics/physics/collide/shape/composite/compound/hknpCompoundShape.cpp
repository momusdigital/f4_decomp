// Functions of Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include <atomic>
#include <windows.h>
#include <string.h>
#include <cstdint>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/ThreadData.h"
#include "shared/HashTable.h"
#include "hknpCollisionTypes.h"
#include "shared/hkFixedInplaceArray.h"
#include "hknpSolverInfo.h"
#include "hkbGeneratorOutput.h"
#include "fields/hknpCompoundShape.h"
#include "types/hknpShapeInstanceIdDiscriminant.h"
#include "types/hknpCompositeShape.h"
#include "types/hknpShapeSignals.h"
#include "types/hknpShapeKeyMask.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x141659f80  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:25
namespace ns_hknpCompoundShapeCinfo_ctor {
struct hknpCompoundShapeCinfo;

class hknpShapeInstance;
struct hknpCompoundShapeCinfo
{
    hknpShapeInstance* m_instances; // +0x0
    void* m8; // +0x8
    unsigned char m_isMutable; // +0x10
    uint8_t pad11[0x7];
    void* m_massConfig; // +0x18
    void* m_instanceIdsOut; // +0x20
};


hknpCompoundShapeCinfo* hknpCompoundShapeCinfo_ctor(hknpCompoundShapeCinfo* apArg1)
{
    apArg1->m_instances = 0;
    apArg1->m8 = 0;
    apArg1->m_isMutable = 0;
    apArg1->m_massConfig = 0;
    apArg1->m_instanceIdsOut = 0;
    return apArg1;
}
}   // namespace ns_hknpCompoundShapeCinfo_ctor

// @f4 0x141659fa0  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:36
namespace ns_hknpCompoundShapeCinfo_ctor_hknpShapeInstance {
struct hknpCompoundShapeCinfo;

class hknpShapeInstance;
struct hknpCompoundShapeCinfo
{
    void* m_instances; // +0x0
    int m_numInstances; // +0x8
    int m_capacity; // +0xc
    unsigned char m_isMutable; // +0x10
    uint8_t pad11[0x7];
    void* m_massConfig; // +0x18
    void* m_instanceIdsOut; // +0x20
};


hknpCompoundShapeCinfo* hknpCompoundShapeCinfo_ctor_hknpShapeInstance(hknpCompoundShapeCinfo* apArg1, void* instances, int numInstances, void* massConfig)
{
    apArg1->m_instances = instances;
    apArg1->m_numInstances = numInstances;
    apArg1->m_capacity = 0;
    apArg1->m_isMutable = 0;
    apArg1->m_instanceIdsOut = 0;
    apArg1->m_massConfig = massConfig;
    return apArg1;
}
}   // namespace ns_hknpCompoundShapeCinfo_ctor_hknpShapeInstance

// @f4 0x141659fd0  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:696
typedef uint64_t vfunc_t(...);

void hkSignal1_unsigned_char_fire(uint8_t *, uint8_t);

void hknpCompoundShape_setInstanceEnabled(uint8_t *self,short instanceId,uint8_t isEnabled)
{
    char v1;
    struct { uint8_t v; } w_v2;
    uint32_t v3;
    int64_t instances_m_elements_m_data;

    instances_m_elements_m_data = (int64_t)instanceId * 0x80 + *(int64_t *)&((fields::hknpCompoundShape *)self)->m_instances_m_elements_m_data;
    v3 = *(uint32_t *)(instances_m_elements_m_data + 0xc);
    if (((uint8_t)(v3 >> 6) & 1) != isEnabled) {
        if (isEnabled != 0) {
            v3 = v3 & 0xc0ffffff | 0x40;
        }
        else {
            v3 = v3 & 0xc0ffffbf;
        }
        *(uint32_t *)(instances_m_elements_m_data + 0xc) = v3 | 0x3f000000;
        v1 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0xf0)))(self));
        w_v2.v = '\x02';
        if (v1 != '\0') {
            w_v2.v = '\x03';
        }
        hkSignal1_unsigned_char_fire((uint8_t *)(self + 0xa8),w_v2.v);
    }
    return;
}

// @f4 0x14165a050  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:716
namespace ns_hknpCompoundShape_setInstanceShapeTag {
// src: PC_PDB_2019 0x14165a050



struct hkVector4
{
    float m_quad[4];
};



template <typename T>
class hkSignal1
{
public:
    void fire(T value);

    void* m_slots;
    int m_size;
    int m_capacity;
};

class hknpShapeInstance
{
public:
    unsigned char m_padding0[88];
    unsigned short m_shapeTag;
    unsigned char m_padding1[38];
};

struct hkFreeListArray
{
    hknpShapeInstance* m_data;
    int m_size;
    int m_capacityAllocated;
    long long m_freeList[2];
};


class hknpCompoundShape : public hknpCompositeShape
{
public:
    void setInstanceShapeTag(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId, unsigned short tag);

    hkFreeListArray m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hkSignal1<unsigned char> m_mutationSignals;
};

void hknpCompoundShape::setInstanceShapeTag(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId, unsigned short tag)
{
    hknpShapeInstance& instance = m_instances.m_data[instanceId.m_value];
    if (instance.m_shapeTag != tag)
    {
        instance.m_shapeTag = tag;
        m_mutationSignals.fire(4);
    }
}
}   // namespace ns_hknpCompoundShape_setInstanceShapeTag

// @f4 0x14165a300  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:102
struct Object;

struct Object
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
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
};


void hknpCompoundShape_postFinish(Object* apArg1)
{
    apArg1->vf30();
}

// @f4 0x14165a310  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:119
namespace ns_hknpCompoundShape_calcAabb {
struct hknpCompoundShape;

struct hknpCompoundShape
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void hkAabbUtil_calcAabb_hkTransformf(void*, void*);

void hknpCompoundShape_calcAabb(hknpCompoundShape* apArg1, void* transform)
{
    hkAabbUtil_calcAabb_hkTransformf(transform, &apArg1->m80);
}
}   // namespace ns_hknpCompoundShape_calcAabb

// @f4 0x14165a330  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:259
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompoundShape_getLeafShapes {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
struct hknpShapeCollector;
class hknpShapeProperties;
template <typename T>
class hkBlockStream
{
public:
    class Writer;
};
struct hkcdGsk
{
    struct Cache;
};
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    enum ScaleMode
    {
        SCALE_SURFACE,
        SCALE_VERTICES
    };
    enum DispatchType
    {
        DISPATCH_CONVEX = 1,
        DISPATCH_COMPOSITE = 2
    };
    enum Flags
    {
        IS_CONVEX_SHAPE = 1
    };
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(const unsigned char*, int, hkcdVertex*) const;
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
    virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hknpShapeProperties> m_properties;
};
class hknpCompositeShape : public hknpShape
{
    hkPointerMap<unsigned int, unsigned char> m_edgeWeldingMap;
    hkArray<unsigned char, hkContainerHeapAllocator> m_edgeWeldingInfo;
    hkArray<unsigned int, hkContainerHeapAllocator> m_shapeTagTable;
    unsigned int m_shapeTagCodecInfo;
};
struct hknpShapeInstance
{
    enum Flags
    {
        HAS_TRANSLATION = 2,
        HAS_ROTATION = 4,
        SCALE_SURFACE = 32
    };
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    hkAabb m_aabb;
};
template <typename T, typename Handle, int BlockSize, typename FreeListOps>
class hkFreeListArray
{
public:
    const T& operator[](Handle handle) const
    {
        return m_elements[handle.value()];
    }
private:
    hkArray<T, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
    int m_peakIndex;
};
typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
class hknpCompoundShape : public hknpCompositeShape
{
public:
    virtual int getLeafShapes(const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const;
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};
class hknpConvexShape : public hknpShape
{
};
class hknpScaledConvexShapeBase : public hknpShape
{
public:
    hknpScaledConvexShapeBase(const hknpConvexShape*, const hkVector4f&, hknpShape::ScaleMode) throw();
    virtual ~hknpScaledConvexShapeBase();
};
extern const unsigned int hknpShapeKeyPath_usedBitsMaskTable[33];
struct hknpShapeKeyPath
{
    void appendSubKey(unsigned int instanceIndex, int numSubKeyBits)
    {
        // The mask keeps the high bits of the path. The new suffix ends in all ones.
        // Q14: Saving both fields before composing the child keeps the width loads in order.
        const unsigned int oldKey = m_key;
        const int oldLen = m_numBits;
        const unsigned char shift = static_cast<unsigned char>(sizeof(unsigned int) * 8 - (numSubKeyBits + oldLen));
        const unsigned int child = ((instanceIndex + 1) << shift) - 1;
        m_key = (oldKey & hknpShapeKeyPath_usedBitsMaskTable[oldLen]) | child;
        m_numBits = numSubKeyBits + oldLen;
    }
    unsigned int m_key;
    int m_numBits;
};
struct hknpShapeTagPathEntry
{
    unsigned short m_shapeTag;
    const hknpShape* m_parentShape;
    unsigned int m_shapeKey;
    const hknpShape* m_shape;
};
struct hknpShapeCollector
{
    enum Flags
    {
        TRANSFORM_IS_IDENTITY = 1,
        TRANSFORM_MODIFIED = 2,
        ROTATION_IS_IDENTITY = 4,
        COLLECTOR_HAS_BEEN_RESET = 8
    };
    __forceinline void transformBy(const hkTransformf& transform)
    {
        const unsigned int flags = m_flags;
        if (flags & TRANSFORM_IS_IDENTITY)
        {
            m_transformOut = transform;
        }
        else if (flags & ROTATION_IS_IDENTITY)
        {
            m_transformOut.setRotation(transform.getRotation());
            m_transformOut.getTranslation().add(transform.getTranslation());
        }
        else
        {
            hkTransformf instanceToWorld;
            hkVector4Util::rotatePoints(m_transformOut.getRotation(),
                &transform.getColumn<0>(), 4, &instanceToWorld.getColumn(0));
            instanceToWorld.getTranslation().add(m_transformOut.getTranslation());
            m_transformOut = instanceToWorld;
        }
    }
    __forceinline void translateBy(const hkVector4f& translation)
    {
        if (m_flags & ROTATION_IS_IDENTITY)
        {
            m_transformOut.getTranslation().add(translation);
        }
        else
        {
            hkVector4f rotated;
            rotated._setRotatedDir(m_transformOut.getRotation(), translation);
            m_transformOut.getTranslation().add(rotated);
        }
    }
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned int m_flags;
    const hknpShape* m_shapeOut;
    unsigned short m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10];
    unsigned short m_trianglesFlags[10];
    float m_convexRadius;
    __declspec(align(16)) unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};
// src: PC_PDB_2019 0x14165a330
int hknpCompoundShape::getLeafShapes(
    const unsigned int* keys, int numKeys, hknpShapeCollector* collector) const
{
    unsigned int subKeys[10];
    // Q14: The width is promoted to int before the size_t shift calculation.
    const int keyWidth = m_numShapeKeyBits;
    const size_t instanceKeyShift = static_cast<size_t>(sizeof(unsigned int) * 8 - keyWidth);
    const unsigned int index = keys[0] >> instanceKeyShift;
    const hknpShapeInstanceId instanceId(static_cast<short>(index));
    const hknpShapeInstance* instance = &m_instances[instanceId];
    const int flags = instance->m_transform.getColumn<0>().getInt24W();
    const hknpShape* shape = instance->m_shape;
    unsigned char* const shapeBuffer = collector->m_shapeBuffer;
    bool transformed = true;
    unsigned int transformFlags;
    if (flags & hknpShapeInstance::HAS_ROTATION)
    {
        hkTransformf instanceToCompound;
        instanceToCompound.setRotation(instance->m_transform.getRotation());
        instanceToCompound.getTranslation().setMul(instance->m_transform.getTranslation(), collector->m_scaleOut);
        collector->transformBy(instanceToCompound);
        transformFlags = collector->m_flags & ~(hknpShapeCollector::TRANSFORM_IS_IDENTITY | hknpShapeCollector::ROTATION_IS_IDENTITY);
    }
    else if (flags & hknpShapeInstance::HAS_TRANSLATION)
    {
        hkVector4f translation;
        translation.setMul(instance->m_transform.getTranslation(), collector->m_scaleOut);
        collector->translateBy(translation);
        transformFlags = collector->m_flags & ~hknpShapeCollector::TRANSFORM_IS_IDENTITY;
    }
    else
    {
        transformed = false;
    }
    if (transformed)
    {
        collector->m_flags = transformFlags | hknpShapeCollector::TRANSFORM_MODIFIED;
    }
    hkVector4f scale;
    scale.setMul(instance->m_scale, collector->m_scaleOut);
    collector->m_parentShape = this;
    collector->m_scaleOut = scale;
    if (shape->m_dispatchType == hknpShape::DISPATCH_COMPOSITE)
    {
        int numSubKeys = 1;
        hknpShapeKeyPath& path = collector->m_parentShapeKeyPath;
        path.appendSubKey(static_cast<unsigned int>(instanceId.value()), m_numShapeKeyBits);
        hkFixedInplaceArray<hknpShapeTagPathEntry, 8>& tagPath = collector->m_shapeTagPath;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        hknpShapeTagPathEntry& entry = tagPath.expandOne();
        const size_t numShapeKeyBits = m_numShapeKeyBits;
        entry.m_shapeTag = instance->m_shapeTag;
        entry.m_shapeKey = path.m_key;
        const unsigned int firstSubKey = keys[0] << numShapeKeyBits;
        entry.m_parentShape = this;
        entry.m_shape = shape;
        subKeys[0] = firstSubKey;
        const int maxKeys = hkMath::min2(numKeys, 10);
        for (int i = numSubKeys; i < maxKeys; ++i)
        {
            const unsigned int key = keys[i];
            if (hknpShapeInstanceId(key >> (static_cast<size_t>(32) - numShapeKeyBits)) != instanceId)
            {
                break;
            }
            subKeys[numSubKeys++] = key << static_cast<unsigned int>(numShapeKeyBits);
        }
        return shape->getLeafShapes(subKeys, numSubKeys, collector);
    }
    if (!collector->m_scaleOut.equal(hkVector4f::getConstant<HK_QUADREAL_1>())
            .allAreSet<hkVector4ComparisonMask::MASK_XYZ>() &&
        shape->m_dispatchType == hknpShape::DISPATCH_CONVEX)
    {
        const hknpShape::ScaleMode scaleMode = (flags & hknpShapeInstance::SCALE_SURFACE) ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES;
        collector->m_shapeOut = reinterpret_cast<hknpScaledConvexShapeBase*>(shapeBuffer);
        // Q14: Initialize the optional convex view before the placement constructor.
        const hknpConvexShape* convex = 0;
        if (shape->m_flags & hknpShape::IS_CONVEX_SHAPE)
            convex = static_cast<const hknpConvexShape*>(shape);
        hknpScaledConvexShapeBase* scaled = new (shapeBuffer)
            hknpScaledConvexShapeBase(convex, collector->m_scaleOut, scaleMode);
        scaled->setMemorySizeAndFlags(0);
        collector->m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
    }
    else
    {
        collector->m_shapeOut = shape;
    }
    collector->m_shapeTags[0] = instance->m_shapeTag;
    collector->m_flags &= ~hknpShapeCollector::COLLECTOR_HAS_BEEN_RESET;
    return 1;
}
static_assert(sizeof(hknpCompoundShape) == 192, "compound size");
static_assert(sizeof(hknpShapeCollector) == 3152, "collector size");
static_assert(sizeof(hknpShapeSignals) == 0x10, "mutation signals");
static_assert(offsetof(hknpCompoundShape, m_aabb) == 0x80, "compound bounds");
static_assert(offsetof(hknpCompoundShape, m_isMutable) == 0xa0, "mutable");
static_assert(offsetof(hknpCompoundShape, m_mutationSignals) == 0xa8, "signals");
static_assert(offsetof(hknpShapeCollector, m_debugNumShapesStored) == 0xc40, "stored count");
static_assert(offsetof(hknpShape, m_dispatchType)==0x13, "dispatch");
static_assert(offsetof(hknpShape, m_numShapeKeyBits)==0x12, "key width");
static_assert(offsetof(hknpCompoundShape, m_instances)==0x60, "instances");
static_assert(sizeof(hknpShapeInstance)==0x80, "instance stride");
static_assert(offsetof(hknpShapeInstance, m_scale)==0x40, "instance scale");
static_assert(offsetof(hknpShapeInstance, m_shape)==0x50, "instance shape");
static_assert(offsetof(hknpShapeInstance, m_shapeTag)==0x58, "instance tag");
static_assert(offsetof(hknpShapeCollector, m_scaleOut)==0x40, "scale");
static_assert(offsetof(hknpShapeCollector, m_flags)==0x50, "collector flags");
static_assert(offsetof(hknpShapeCollector, m_shapeOut)==0x58, "leaf");
static_assert(offsetof(hknpShapeCollector, m_parentShape)==0x70, "parent");
static_assert(offsetof(hknpShapeCollector, m_parentShapeKeyPath)==0x78, "key path");
static_assert(offsetof(hknpShapeCollector, m_shapeTagPath)==0x80, "tag path");
static_assert(offsetof(hknpShapeCollector, m_shapeTags)==0x410, "shape tags");
static_assert(offsetof(hknpShapeCollector, m_shapeBuffer)==0x440, "shape buffer");
static_assert(sizeof(hknpShapeTagPathEntry)==0x20, "tag stride");
}   // namespace ns_hknpCompoundShape_getLeafShapes
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14165a6c0  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:127
namespace ns_hknpCompoundShape_getMutationSignals {
class hknpShapeSignals;
struct hknpCompoundShape;

struct hknpCompoundShape
{
    uint8_t pad0[0xa0];
    unsigned char m_isMutable; // +0xa0
    uint8_t pada1[0x7];
    unsigned char ma8; // +0xa8
};


void* hknpCompoundShape_getMutationSignals(hknpCompoundShape* apArg1)
{
    if (apArg1->m_isMutable != 0)
    {
        return &apArg1->ma8;
    }
    return 0;
}
}   // namespace ns_hknpCompoundShape_getMutationSignals

// @f4 0x14165a6e0  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:189
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpCompoundShape_getShapeKeys {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpShapeCollector;
namespace hknpShapeType { enum Enum : int; }
struct hkcdGsk { struct Cache; };
template<class T> class hkBlockStream { public: class Writer; };
struct __declspec(align(16)) hknpShape : hkReferencedObject {
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    struct SdfQuery; struct SdfContactPoint; struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &,hkAabb &) const;
    virtual hknpShapeSignals * getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const * getSupportVertices(hkcdVertex *,int) const;
    virtual void getSupportingVertex(hkVector4f const &,hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *,int,hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int,hkVector4f &,int &) const;
    virtual int getFaceVertices(int,hkVector4f &,hkcdVertex * const) const;
    virtual int getSupportingFace(hkVector4f const &,hkVector4f const &,hkcdGsk::Cache const *,bool,unsigned int,hkVector4f &,int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &,SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &,float,int,hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask * createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *,int,unsigned int,GetShapeKeysConfig const &) const;
};
class hknpCompositeShape : public hknpShape {
    char m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};

typedef hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
struct hknpCompoundShapeKeyMask : hknpShapeKeyMask {
    virtual unsigned isInstanceEnabled(hknpShapeInstanceId) const;
};
struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short m_shapeTag, m_destructionTag;
    unsigned char m_padding[30];
};
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    void append(unsigned key, int bits) {
        unsigned suffix = ((key + 1) << (hkUlong(32) - (m_size + bits))) - 1;
        m_key = (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]) | suffix;
        m_size += bits;
    }
};
struct hknpShape::GetShapeKeysConfig {
    hknpShapeKeyPath m_parentShapeKeyPath;
    const hknpShapeKeyMask *m_mask;
    int m_levelOfDetail;
};
class hknpCompoundShape : public hknpCompositeShape {
    struct Instances {
        hkArray<hknpShapeInstance> m_elements;
        int m_firstFree;
        int getSize() const { return m_elements.getSize(); }
        const hknpShapeInstance &operator[](short id) const { return m_elements[id]; }
    } m_instances;
public:
    virtual int getShapeKeys(unsigned *, int, unsigned, const GetShapeKeysConfig &) const;
};

// src: 0x14165a6e0 compound shape virtual method symbol
int hknpCompoundShape::getShapeKeys(unsigned *shapeKeysOut, int capacity, unsigned previousKey,
                                    const GetShapeKeysConfig &config) const {
    GetShapeKeysConfig childConfig = config;
    int numKeys = 0;
    int i;
    if (previousKey == ~0u) {
        i = 0;
    } else {
        i = previousKey >> (hkUlong(32) - m_numShapeKeyBits);
        previousKey <<= m_numShapeKeyBits;
    }
    const int count = m_instances.getSize();
    for (; i < count; ++i, previousKey = ~0u) {
        hknpShapeInstanceId id(i);
        if (m_instances[id.m_value].m_padding[4])
            continue;
        const hknpShapeInstance &instance = m_instances[id.m_value];
        if (!(instance.m_transform.getColumn<0>().getInt16W() & 64))
            continue;
        if (config.m_mask && !static_cast<const hknpCompoundShapeKeyMask *>(config.m_mask)->isInstanceEnabled(id))
            continue;
        childConfig.m_parentShapeKeyPath = config.m_parentShapeKeyPath;
        childConfig.m_parentShapeKeyPath.append(i, m_numShapeKeyBits);
        childConfig.m_mask = 0;
        numKeys += instance.m_shape->getShapeKeys(shapeKeysOut + numKeys, capacity - numKeys, previousKey, childConfig);
        if (numKeys == capacity)
            return capacity;
    }
    return numKeys;
}
}   // namespace ns_hknpCompoundShape_getShapeKeys
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14165ae70  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:734
namespace ns_hknpCompoundShape_checkConsistency {
// src: PC_PDB_2019 (hknpCompoundShape), 192 bytes
class hknpCompoundShape {
public:
    virtual void checkConsistency() const;
};

// src: PC_PDB_2019 0x14165ae70
void hknpCompoundShape::checkConsistency() const
{
}
}   // namespace ns_hknpCompoundShape_checkConsistency

// @f4 0x14165ae80  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:136
extern unsigned char hknpCompoundShapeClass[];

void* hknpCompoundShape_getClassType()
{
    return hknpCompoundShapeClass;
}

// @f4 0x14165b090  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:98
namespace ns_hknpCompoundShape_ctor_hkFinishLoadedObjectFlag {

class hknpShape
{
public:
    hknpShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpShape();

    unsigned char m_padding08_10[0x10 - 0x08];
    unsigned short m_flags;
    unsigned char m_padding12_60[0x60 - 0x12];
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpCompositeShape(hkFinishLoadedObjectFlag flag);
    virtual ~hknpCompositeShape();
};

inline hknpCompositeShape::hknpCompositeShape(hkFinishLoadedObjectFlag flag)
    : hknpShape(flag)
{
    if (flag.m_finishing)
        m_flags |= 4;
}

struct hknpShapeSignals
{
    void* m_shapeMutated_m_slots_m_ptrAndInt;
    void* m_shapeDestroyed_m_slots_m_ptrAndInt;

    hknpShapeSignals()
        : m_shapeMutated_m_slots_m_ptrAndInt(nullptr)
        , m_shapeDestroyed_m_slots_m_ptrAndInt(nullptr)
    {
    }
};

class hknpCompoundShape : public hknpCompositeShape
{
public:
    hknpCompoundShape(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding60_A8[0xa8 - 0x60];
    hknpShapeSignals m_mutationSignals;
};

// src: PC_PDB_2019 0x14165b090
hknpCompoundShape::hknpCompoundShape(hkFinishLoadedObjectFlag flag)
    : hknpCompositeShape(flag)
{
}
}   // namespace ns_hknpCompoundShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x14165b0e0  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:671
namespace ns_hknpCompoundShape_selectLevelOfDetail {



struct hknpCdBody
{
    const hknpBody* m_shape;
};

extern const hkSimdFloat32 g_vectorfConstants_18_m128_f32_0;

class hknpCompoundShape
{
public:
    virtual int selectLevelOfDetail(const hknpSolverInfo& si, const hknpCdBody& partner, int previousLevelOfDetail) const;
};

// src: PC_PDB_2019 0x14165b0e0
int hknpCompoundShape::selectLevelOfDetail(const hknpSolverInfo& si, const hknpCdBody& partner, int previousLevelOfDetail) const
{
    hkSimdFloat32 factor;
    factor.m_real = _mm_setzero_ps();

    hkSimdFloat32 threshold;
    threshold.m_real = _mm_load_ss((const float*)&(const float&)0.3f);
    threshold.m_real = _mm_shuffle_ps(threshold.m_real, threshold.m_real, 0);

    hkSimdFloat32 comparison;
    comparison.m_real = _mm_load_ss((const float*)&(const float&)0.3f);
    comparison.m_real = _mm_shuffle_ps(comparison.m_real, comparison.m_real, 0);

    factor.m_real = _mm_cvtsi32_ss(factor.m_real, (int)partner.m_shape->m_maxContactDistance);
    factor.m_real = _mm_shuffle_ps(factor.m_real, factor.m_real, 0);
    factor.m_real = _mm_mul_ps(factor.m_real, si.m_linearTimToDistance.m_real);
    factor.m_real = _mm_mul_ps(factor.m_real, threshold.m_real);

    if (previousLevelOfDetail == 1)
        comparison.m_real = _mm_mul_ps(comparison.m_real, g_vectorfConstants_18_m128_f32_0.m_real);

    return _mm_ucomilt_ss(comparison.m_real, factor.m_real) != 0;
}
}   // namespace ns_hknpCompoundShape_selectLevelOfDetail

// @f4 0x14165b2b0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkMassElement {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    void* allocateStack(int numBytes)
    {
        int bytes = (numBytes + 127) & ~127;
        char* p = cur;
        char* next = p + bytes;
        if (bytes > slabSize || next > end)
            return allocateFromNewSlab(bytes);
        cur = next;
        return p;
    }

protected:
    void* allocateFromNewSlab(int size);

    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20
};

struct hkMassElement
{
    char data[144];
};

template <typename T>
T* hkAllocateStack(int n, const char* what);

// src: PC_PDB_2019 0x14165b2b0
template <>
hkMassElement* hkAllocateStack<hkMassElement>(int n, const char* what)
{
    hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return (hkMassElement*)a->allocateStack(n * (int)sizeof(hkMassElement));
}
}   // namespace ns_hkAllocateStack_hkMassElement

// @f4 0x14165b300  Havok/common/base/memory/router/hkMemoryRouter.h:385
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int numBytes);


void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int numBytes);  // src: reasoned

extern DWORD hkMemoryRouter_s_memoryRouter;  // src: reasoned


// src: PC_PDB_2019 0x14165b300
void hkDeallocateStack_hkMassElement(hkbGeneratorOutput* ptr, int n) {
    int bytes = (n * 144 + 127) & ~127;
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    stack->fastBlockFree(ptr, bytes);
}

// @f4 0x14165b530
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpShapeInstance_ctor_hknpCompoundShape {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;



// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct hkVector4f {
    __m128 m_quad;
};
// A rotation matrix as three columns.  src: modding community (Buffout 4 PDB)
struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

// A shape placed with a transform and a scale.  src: PC_PDB_2019 (class name, field names and types of 0x14165b530)
class hknpShapeInstance {
public:
    // The game's copy is the one the compiler writes: every member in order.  src: PC_PDB_2019 0x14165b530
    hknpShapeInstance(const hknpShapeInstance& other);

    hkTransformf m_transform;             // +00
    hkVector4f m_scale;                   // +40
    hkRefPtr<const hknpShape> m_shape;    // +50
    unsigned short m_shapeTag;            // +58
    unsigned short m_destructionTag;      // +5A
    unsigned char m_padding[30];          // +5C
};

// src: PC_PDB_2019 0x14165b530
hknpShapeInstance::hknpShapeInstance(const hknpShapeInstance& other) :
    m_transform(other.m_transform), m_scale(other.m_scale), m_shape(other.m_shape), m_shapeTag(other.m_shapeTag),
    m_destructionTag(other.m_destructionTag)
{
    memcpy(m_padding, other.m_padding, sizeof(m_padding));
}
}   // namespace ns_hknpShapeInstance_ctor_hknpCompoundShape
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14165b5e0
namespace ns_hknpShapeSignals_ctor {
struct hknpShapeSignals;

struct hknpShapeSignals
{
    void* m_shapeMutated; // +0x0
    void* m_shapeDestroyed; // +0x8
};


hknpShapeSignals* hknpShapeSignals_ctor(hknpShapeSignals* apArg1)
{
    apArg1->m_shapeMutated = 0;
    apArg1->m_shapeDestroyed = 0;
    return apArg1;
}
}   // namespace ns_hknpShapeSignals_ctor

// @f4 0x14165b5f0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpShapeInstance {
// src: PC_PDB_2019 0x140060630 (twin 0x14165b5f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[16];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpShapeInstance

// @f4 0x14165b660  Havok/common/base/container/freelistarray/hkfreelistarray.inl:24
namespace ns_hkFreeListArray_dtor_hknpShapeInstance {
struct HkAllocator
{
    void** m_vtbl;
};

extern HkAllocator hkContainerHeapAllocator_s_alloc;

struct hkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void Release();
    uint32_t m_memSizeAndRefCount;
};

struct hkFreeListArray
{
    uint8_t* m_data;
    int m_size;
    uint32_t m_capacityAndFlags;
    int m_firstFree;
};

static inline void HkRemoveReference(hkReferencedObject* object)
{
    if (((object->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&object->m_memSizeAndRefCount;
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            uint32_t oldBits = (uint32_t)oldValue;
            uint32_t newBits = (oldBits & 0xffff0000) | (((oldBits - 1) & 0xffff));
            newValue = (long)newBits;
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
        {
            object->Release();
        }
    }
}

// src: PC_PDB_2019 0x14165b660
void hkFreeListArray_dtor_hknpShapeInstance(hkFreeListArray* array)
{
    int index = 0;
    if (array->m_size > 0)
    {
        uint64_t offset = 0;
        do
        {
            uint8_t* element = array->m_data + offset;
            if (element[0x60] == 0)
            {
                hkReferencedObject* object = *(hkReferencedObject**)(element + 0x50);
                if (object != 0)
                {
                    HkRemoveReference(object);
                }
                *(void**)(element + 0x50) = 0;
            }
            ++index;
            offset += 0x80;
        } while (index < array->m_size);
    }
    array->m_size = 0;
    uint32_t& capacity = array->m_capacityAndFlags;
    if ((int)capacity >= 0)
    {
        uint32_t byteCount = (capacity & 0x3fffffffu) * 128u;
        void** vtbl = hkContainerHeapAllocator_s_alloc.m_vtbl;
        ((void (__fastcall*)(HkAllocator*, void*, uint32_t))vtbl[4])(
            &hkContainerHeapAllocator_s_alloc, array->m_data, byteCount);
    }
    (&array->m_capacityAndFlags)[0] = 0x80000000;
    array->m_data = 0;
}
}   // namespace ns_hkFreeListArray_dtor_hknpShapeInstance

// @f4 0x14165b840
namespace ns_hknpShapeSignals_dtor {
struct hknpShapeSignals;

struct hknpShapeSignals
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkSignal_destroy(void*);

void hknpShapeSignals_dtor(hknpShapeSignals* apArg1)
{
    hkSignal_destroy(&apArg1->m8);
    hkSignal_destroy(apArg1);
}
}   // namespace ns_hknpShapeSignals_dtor

// @f4 0x14165b870  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.h:75
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpCompoundShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14165b8e0
namespace ns_hknpCompoundShape_scalar_deleting_dtor {
// src: PC_PDB_2019 0x14165b8e0
// Havok's memory router keeps its heap allocator in a thread-local router; the allocator hands
// out and takes back raw blocks of memory.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index



struct hknpShapeInstance;

// src: PC_PDB_2019 (hknpCompoundShape: hknpCompositeShape plus the instance array, bounds,
// a mutability flag and the mutation signals; 192 bytes)
class hknpCompoundShape;

// Releases a shape the way the deleting destructor does: tear the object down, then give its
// memory back to the heap allocator of the threading router.
void* hknpCompoundShape_scalar_deleting_dtor(hknpCompoundShape* self, unsigned int flags);

class hknpCompoundShape
{
    friend void* hknpCompoundShape_scalar_deleting_dtor(hknpCompoundShape* self, unsigned int flags);

public:
    // The reference count and, above it, the size the object was allocated with.
    unsigned short m_refCount;    // +0x08
    unsigned short m_memSize;     // +0x0a

protected:
    virtual ~hknpCompoundShape();

    char m_baseTail[0x54];
    hknpShapeInstance* m_instances[4];   // +0x60
    hkAabb m_aabb;                       // +0x80
    bool m_isMutable;                    // +0xa0
    char m_mutablePad[7];
    hknpShapeSignals m_mutationSignals;  // +0xa8
};

void* hknpCompoundShape_scalar_deleting_dtor(hknpCompoundShape* self, unsigned int flags)
{
    self->hknpCompoundShape::~hknpCompoundShape();
    if (flags & 1)
    {
        unsigned int numBytes = sizeof(hknpCompoundShape);
        unsigned short recorded = self->m_memSize;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(self, numBytes);
    }
    return self;
}
}   // namespace ns_hknpCompoundShape_scalar_deleting_dtor

// @f4 0x14165b940  Havok/common/base/container/freelistarray/hkfreelistarray.inl:71
namespace ns_hkFreeListArray_clear_hknpShapeInstance_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_8_hkTrait {

struct ShapeEntry
{
	char m_pad0[0x50];
	hkReferencedObject* m_pShape;
	char m_pad1[8];
	bool m_bOwnedShape;
	char m_pad2[0x1f];
};

class ShapeList
{
public:
	ShapeEntry* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clear();
};

// src: PC_PDB_2019 0x14165b940
void ShapeList::_clear()
{
	for (int i = 0; i < m_size; ++i)
	{
		ShapeEntry& entry = m_data[i];
		if (!entry.m_bOwnedShape)
		{
			if (entry.m_pShape != 0)
				entry.m_pShape->removeReference();
			entry.m_pShape = 0;
		}
	}
	m_size = 0;
}
}   // namespace ns_hkFreeListArray_clear_hknpShapeInstance_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_8_hkTrait

// @f4 0x14165ba00  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkFreeListArrayElement_hknpShapeInstance_clearAndDeallocate {


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

struct Elem
{
	char m_pad[128];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkFreeListArrayElement_hknpShapeInstance_clearAndDeallocate

// @f4 0x14165ba60  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal1_unsigned_char_fire_hknpCompoundShape {
class hkSlot {
public:
    enum { FLAGS_MASK = 3 };
    virtual ~hkSlot();
    virtual void matchMethod();
    bool hasFlags() const { return (*reinterpret_cast<const uint8_t*>(&m_next) & FLAGS_MASK) != 0; }
    uintptr_t m_next;   // 08: next slot | flags
};

template <typename P0>
class hkSlot1 : public hkSlot {
public:
    virtual void call(P0 p0) = 0;   // 10 (vslot 2)
};

class hkSignal {
public:
    enum { FIRING = 1, DIRTY = 2, FLAGS_MASK = 3 };
    uintptr_t m_slots;   // slot list | flags
};

template <typename P0>
class hkSignal1 : public hkSignal {
public:
    void _fire(P0 p0);
};

// src: PC_PDB_2019 0x14165ba60
template <>
void hkSignal1<unsigned char>::_fire(unsigned char p0) {
    m_slots &= ~static_cast<uintptr_t>(DIRTY);
    m_slots |= FIRING;
    uintptr_t* prevLink = &m_slots;
    hkSlot1<unsigned char>* slot = reinterpret_cast<hkSlot1<unsigned char>*>(m_slots & ~static_cast<uintptr_t>(FLAGS_MASK));
    while (slot) {
        hkSlot1<unsigned char>* next = reinterpret_cast<hkSlot1<unsigned char>*>(slot->m_next & ~static_cast<uintptr_t>(hkSlot::FLAGS_MASK));
        if (slot->hasFlags()) {
            delete slot;
            *prevLink = (*prevLink & FLAGS_MASK) | reinterpret_cast<uintptr_t>(next);
        } else {
            slot->call(p0);
            if (slot->hasFlags()) {
                delete slot;
                *prevLink = (*prevLink & FLAGS_MASK) | reinterpret_cast<uintptr_t>(next);
            } else {
                prevLink = &slot->m_next;
            }
        }
        slot = next;
    }
    m_slots &= ~static_cast<uintptr_t>(FLAGS_MASK);
}
}   // namespace ns_hkSignal1_unsigned_char_fire_hknpCompoundShape

// @f4 0x14165bb30  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal0_fire_hknpCompoundShape {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal0_fire_hknpCompoundShape(uint64_t* head)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal0_fire_hknpCompoundShape

// @f4 0x14165bc00  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_hkFreeListArrayElement_hknpShapeInstance_reserveExactly {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkFreeListArrayElement_hknpShapeInstance_reserveExactly(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        hkArrayUtil_reserve(slot, alloc, table, n, 0x80);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkFreeListArrayElement_hknpShapeInstance_reserveExactly

// @f4 0x14165bc50  Havok/common/base/container/freelistarray/hkfreelistarray.inl:121
struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint32_t unk58;
    int32_t nextFree;
};

struct Pool
{
    Node* nodes;
    uint64_t unk08;
    int32_t freeHead;
};

void hkFreeListArray_grow_hknpShapeInstance(Pool* pool, int32_t size);
void hknpShapeInstance_ctor_hknpCompoundShape(Node* node, void* arg);

uint16_t* hkFreeListArray_allocate_hknpShapeInstance(Pool* pool, uint16_t* outIndex, void* arg)
{
    if (pool->freeHead < 0)
        hkFreeListArray_grow_hknpShapeInstance(pool, 8);

    int32_t index = pool->freeHead;
    Node* node = (Node*)((char*)pool->nodes + ((int64_t)(int16_t)index << 7));
    pool->freeHead = node->nextFree;
    hknpShapeInstance_ctor_hknpCompoundShape(node, arg);
    *outIndex = (uint16_t)index;
    return outIndex;
}

// @f4 0x14165bcc0  Havok/common/base/types/geometry/geometry/hkGeometry.inl:19
struct hkGeometry
{
    hkResult appendGeometry(const hkGeometry& geometry, const hkMatrix4f* transform);
    hkResult appendGeometry(const hkGeometry& geometry, const hkTransformf& transform);
};
// src: PC_PDB_2019 0x14165bcc0
hkResult hkGeometry::appendGeometry(const hkGeometry& geometry, const hkTransformf& transform)
{
    hkMatrix4f transformMatrix;
    transformMatrix.set(transform);
    return appendGeometry(geometry, &transformMatrix);
}

// @f4 0x14165bd70  Havok/common/base/container/freelistarray/hkfreelistarray.inl:41
namespace ns_hkFreeListArray_clear_hknpCompoundShape {

struct ShapeEntry
{
	char m_pad0[0x50];
	hkReferencedObject* m_pShape;
	char m_pad1[8];
	bool m_bOwnedShape;
	char m_pad2[0x1f];
};

class ShapeList
{
public:
	ShapeEntry* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x14165bd70
void ShapeList::clear()
{
	for (int i = 0; i < m_size; ++i)
	{
		ShapeEntry& entry = m_data[i];
		if (!entry.m_bOwnedShape)
		{
			if (entry.m_pShape != 0)
				entry.m_pShape->removeReference();
			entry.m_pShape = 0;
		}
	}
	m_size = 0;
}
}   // namespace ns_hkFreeListArray_clear_hknpCompoundShape

// @f4 0x14165be30  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpShapeInstance {
// src: PC_PDB_2019 0x140060630 (twin 0x14165be30)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[16];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpShapeInstance

// @f4 0x14165be90  Havok/physics/physics/collide/shape/decorator/scaled/hknpScaledConvexShape.inl:62
namespace ns_hknpScaledConvexShapeBase_createInPlace {
struct hknpScaledConvexShapeBase {
    uint8_t unk00[8];
    uint32_t m_memSizeAndRefCount;
};

hknpScaledConvexShapeBase* hknpScaledConvexShapeBase_ctor_hknpConvexShape(void* first, void* second, void* third, uint32_t fourth);

hknpScaledConvexShapeBase* hknpScaledConvexShapeBase_createInPlace(void* childShape, void* scale, uint32_t scaleMode, void* buffer)
{
    hknpScaledConvexShapeBase* obj;
    if (buffer != 0)
        obj = hknpScaledConvexShapeBase_ctor_hknpConvexShape(buffer, childShape, scale, scaleMode);
    else
        obj = 0;

    uint32_t oldValue;
    do {
        oldValue = obj->m_memSizeAndRefCount;
    } while (_InterlockedCompareExchange((long*)&obj->m_memSizeAndRefCount, (uint16_t)oldValue, oldValue) != oldValue);

    return obj;
}
}   // namespace ns_hknpScaledConvexShapeBase_createInPlace

// @f4 0x14165bf20  Havok/common/base/types/hkSignalSlots.hxx:120
struct SignalSlot {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot() {}
    virtual void pad1() = 0;
    virtual void Call(bool arg) = 0;
};

struct Signal {
    uintptr_t slots;

    void Fire(bool arg);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x14165bf20
void Signal::Fire(bool arg) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot* cur = reinterpret_cast<SignalSlot*>(slots & ~3ull);
    while (cur) {
        SignalSlot* next = reinterpret_cast<SignalSlot*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}

// @f4 0x14165bff0  Havok/common/base/types/hkSignalSlots.hxx:120
namespace ns_hkSignal0_fire_hknpCompoundShape_2 {
struct ListNode;

struct ListNodeVtbl {
    void* (*unk00)(ListNode* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode* self);
};

struct ListNode {
    ListNodeVtbl* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void hkSignal0_fire_hknpCompoundShape_2(uint64_t* head)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode* node = (ListNode*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace ns_hkSignal0_fire_hknpCompoundShape_2

// @f4 0x14165c240  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_reserveExactly_hknpShapeInstance {

struct SourceStruct
{
    uint64_t unk00;
    uint32_t unk08;
    int field;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

uint32_t* hkArray_reserveExactly_hknpShapeInstance(SourceStruct* src, uint32_t* out, int size)
{
    if ((src->field & 0x3fffffff) < size)
        hkArrayUtil_reserve((HashSlot*)out, (void*)&hkContainerHeapAllocator_s_alloc, (HashTable*)src, size, 0x80);
    else
        *out = 0;
    return out;
}
}   // namespace ns_hkArray_reserveExactly_hknpShapeInstance

// @f4 0x14165c360  Havok/physics/physics/collide/shape/composite/compound/hknpShapeInstance.inl:114
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setEmpty@hknpShapeInstance@@SAXAEAU1@I@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Shape/Composite/Compound/hknpCompoundShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hknpShapeInstance;
struct hknpShapeInstance
{
	static void setEmpty(hknpShapeInstance & shapeInstance, unsigned int next);
	hkTransformf m_transform;
	hkVector4f m_scale;
	hkRefPtr<hknpShape const > m_shape;
	unsigned short m_shapeTag;
	unsigned short m_destructionTag;
	unsigned char m_padding[30];
};
extern "C" int hkString_memSet(void const * buf1, void const * buf2, int n);
extern __declspec(align(16)) const hkVector4f g_vectorfConstants_29_m128_f32_0;
extern __declspec(align(16)) const hkVector4f g_vectorfConstants_30_m128_f32_0;
extern __declspec(align(16)) const hkVector4f g_vectorfConstants_31_m128_f32_0;
extern __declspec(align(16)) const hkVector4f g_vectorfConstants_32_m128_f32_0;
extern __declspec(align(16)) const hkVector4f g_vectorfConstants_3_m128_f32_0;

void hknpShapeInstance::setEmpty(hknpShapeInstance& shapeInstance, unsigned int next)
{
    hknpShapeInstance* p = &shapeInstance;
    if (p)
    {
        _mm_storeu_ps((float*)p, g_vectorfConstants_29_m128_f32_0.m_quad);
        _mm_storeu_ps((float*)p + 4, g_vectorfConstants_30_m128_f32_0.m_quad);
        _mm_storeu_ps((float*)p + 8, g_vectorfConstants_31_m128_f32_0.m_quad);
        _mm_storeu_ps((float*)p + 12, g_vectorfConstants_32_m128_f32_0.m_quad);
        _mm_storeu_ps((float*)p + 16, g_vectorfConstants_3_m128_f32_0.m_quad);
        *(void**)&p->m_shape = 0;
        p->m_shapeTag = 0xffff;
        p->m_destructionTag = 0xffff;
        ((hkVector4f*)p)->m_quad.m128_u32[3] = 0x3f000040;
        hkString_memSet(p->m_padding, 0, 30);
    }
    p->m_padding[4] = 0xff;
    *(unsigned int*)p->m_padding = next;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
