// Functions of Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/hknpSparseCompactMap.h"
#include "shared/hkPtrAndInt.h"
#include "hknpCollisionTypes.h"
#include "shared/hkFixedInplaceArray.h"
#include "shared/hkSignal.h"
#include "shared/hknpShapeKeyPath.h"
#include "hknpSolverInfo.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hkAabb16.h"
#include "types/hkDataClassImpl.h"
#include "types/hkDataClass_MemberInfo.h"

// @f4 0x14165a090  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:445
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompoundShape_getChildShape {
// src: PC_PDB_2019 0x14165a090 hknpCompoundShape::getChildShape and related layouts
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkSignal1;
template<class T0> struct hkFreeListArrayElement;
class hkRefCountedProperties;
struct hkSignal0;
struct hkSlot;
class hkcdVertex;
class hknpCompositeShape;
class hknpCompoundShape;
class hknpConvexShape;
class hknpDecoratorShape;
class hknpScaledConvexShapeBase;
class hknpShape;
struct hknpShapeCollector;
struct hknpShapeInstance;
struct hknpShapeInstanceIdDiscriminant;
class hknpShapeSignals;
struct hknpShapeTagPathEntry;
template<> struct hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>
{
    hkArray<hkFreeListArrayElement<hknpShapeInstance>,hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};


class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum { IS_CONVEX_SHAPE = 1 };
    const hknpConvexShape* asConvexShape() const;
    enum ScaleMode { SCALE_SURFACE = 0, SCALE_VERTICES = 1 };
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char pad_0028[0x8];
};

template<> class hknpSparseCompactMap<unsigned short>
{
public:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<unsigned short,hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
};

struct hknpShapeInstance
{
    enum Flags { HAS_TRANSLATION = 2, HAS_ROTATION = 4, SCALE_SURFACE = 32 };
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<hknpShape const > m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    unsigned char m_padding[30];
};

template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
    unsigned __int64 m_ptrAndInt;
};

struct hkSlot
{
    virtual ~hkSlot();
    hkPtrAndInt<hkSlot,unsigned int,3> m_next;
    void* m_object;
};


struct hkSignal0 : public hkSignal
{
};

template<> struct hkSignal1<unsigned char> : public hkSignal
{
};

class hknpShapeSignals
{
public:
    struct ShapeDestroyedSignal;
    struct ShapeMutatedSignal;
    struct ShapeMutatedSignal : public hkSignal1<unsigned char>
    {
    };
    struct ShapeDestroyedSignal : public hkSignal0
    {
    };
    hknpShapeSignals::ShapeMutatedSignal m_shapeMutated;
    hknpShapeSignals::ShapeDestroyedSignal m_shapeDestroyed;
};

class hknpCompoundShape : public hknpCompositeShape
{
public:
    unsigned int getChildShape(unsigned int key, hknpShapeCollector* collector) const;
    hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};

struct hknpShapeInstanceIdDiscriminant
{
};

struct hknpShapeTagPathEntry
{
    unsigned short m_shapeTag;
    const hknpShape* m_parentShape;
    unsigned int m_shapeKey;
    const hknpShape* m_shape;
};

template<> class hkFixedInplaceArray<hknpShapeTagPathEntry,8>
{
public:
    hknpShapeTagPathEntry m_data[8];
    int m_size;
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
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned int m_flags;
    const hknpShape* m_shapeOut;
    unsigned short m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hkFixedInplaceArray<hknpShapeTagPathEntry,8> m_shapeTagPath;
    hkVector4f m_vertices[40];
    unsigned short m_shapeTags[10];
    unsigned short m_trianglesFlags[10];
    float m_convexRadius;
    unsigned char pad_043c[0x4];
    unsigned char m_shapeBuffer[2048];
    int m_debugNumShapesStored;
};

template<> class hkRelArray<hkcdVertex>
{
public:
    unsigned short m_size;
    unsigned short m_offset;
};

class hkcdVertex : public hkVector4f
{
public:
};

class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char pad_0034[0xc];
};

class hknpDecoratorShape : public hknpShape
{
public:
    const hknpShape* m_coreShape;
    int m_coreShapeSize;
};

class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
public:
    hknpScaledConvexShapeBase(hknpConvexShape const * childShape, hkVector4f const & scale, hknpShape::ScaleMode mode);
    hkVector4f m_scale;
    hkVector4f m_translation;
    static hknpScaledConvexShapeBase* createInPlace(const hknpConvexShape*, const hkVector4f&, hknpShape::ScaleMode, unsigned char*, int);
};

template<class V> struct hkFreeListArrayElement { V m_pod; };   // src: Havok 2014.1.0 Common/Base/Container/FreeListArray/hkFreeListArray.h (hkFreeListArrayElement)

inline const hknpConvexShape* hknpShape::asConvexShape() const
{
    // Q14: Use an early return for the convex case.
    if (m_flags.anyIsSet(IS_CONVEX_SHAPE))
        return static_cast<const hknpConvexShape*>(this);
    return 0;
}

inline hknpScaledConvexShapeBase* hknpScaledConvexShapeBase::createInPlace(
    const hknpConvexShape* child, const hkVector4f& scale, hknpShape::ScaleMode mode, unsigned char* buffer, int)
{
    hknpScaledConvexShapeBase* p = new (buffer) hknpScaledConvexShapeBase(child, scale, mode);
    p->setMemorySizeAndFlags(0);
    return p;
}

// src: Havok 2014.1.0 Common/Base/Math/Vector/hkVector4f.inl and Common/Base/Object/hkReferencedObject.inl
unsigned int hknpCompoundShape::getChildShape(unsigned int key, hknpShapeCollector* collector) const
{
    // src: Havok 2014.1.0 Common/Base/Types/hkBaseDefs.h (HK_RESTRICT)
    // Q14: The compound instance and the output collector occupy separate storage.
    const short instanceIndex = (short)(key >> (hkUint8)(32 - m_numShapeKeyBits));
    const hknpShapeInstance* __restrict instance = &m_instances.m_elements[instanceIndex].m_pod;
    const hkUint32 instFlags = instance->m_transform.getColumn<0>().getInt24W();

    // Q14: Both transform paths share the final flag store.
    hkUint32 transformFlags;
    if (instFlags & hknpShapeInstance::HAS_ROTATION)
    {
        hkTransformf instanceToCompound;
        hkTransformf instanceToWorld;
        instanceToCompound.setColumn<0>(instance->m_transform.getColumn<0>());
        instanceToCompound.setColumn<1>(instance->m_transform.getColumn<1>());
        instanceToCompound.setColumn<2>(instance->m_transform.getColumn<2>());
        instanceToCompound.getTranslation().setMul(instance->m_transform.getTranslation(), collector->m_scaleOut);
        if (collector->m_flags & hknpShapeCollector::TRANSFORM_IS_IDENTITY)
        {
            collector->m_transformOut = instanceToCompound;
        }
        else if (collector->m_flags & hknpShapeCollector::ROTATION_IS_IDENTITY)
        {
            collector->m_transformOut.setColumn<0>(instanceToCompound.getColumn<0>());
            collector->m_transformOut.setColumn<1>(instanceToCompound.getColumn<1>());
            collector->m_transformOut.setColumn<2>(instanceToCompound.getColumn<2>());
            collector->m_transformOut.getTranslation().add(instanceToCompound.getTranslation());
        }
        else
        {
            const hkRotationf rotation = collector->m_transformOut.getRotation();
            for (int i = 3; i >= 0; i--)
            {
                instanceToWorld.getColumn(i)._setRotatedDir(rotation, instanceToCompound.getColumn(i));
            }
            instanceToWorld.getTranslation().add(collector->m_transformOut.getTranslation());
            collector->m_transformOut = instanceToWorld;
        }
        transformFlags = collector->m_flags &
            ~(hknpShapeCollector::TRANSFORM_IS_IDENTITY | hknpShapeCollector::ROTATION_IS_IDENTITY);
    }
    else if (instFlags & hknpShapeInstance::HAS_TRANSLATION)
    {
        hkVector4f translation;
        translation.setMul(instance->m_transform.getTranslation(), collector->m_scaleOut);
        if (collector->m_flags & hknpShapeCollector::ROTATION_IS_IDENTITY)
        {
            collector->m_transformOut.getTranslation().add(translation);
        }
        else
        {
            hkVector4f worldTranslation;
            worldTranslation._setTransformedPos(collector->m_transformOut, translation);
            collector->m_transformOut.getTranslation() = worldTranslation;
        }
        transformFlags = collector->m_flags & ~hknpShapeCollector::TRANSFORM_IS_IDENTITY;
    }
    else
    {
        goto afterFlags;
    }
    collector->m_flags = transformFlags | hknpShapeCollector::TRANSFORM_MODIFIED;
afterFlags:

    // Q14: Store the parent before publishing the combined scale and the child tag.
    hkVector4f scale = instance->m_scale;
    scale.mul(collector->m_scaleOut);
    collector->m_parentShape = this;
    collector->m_scaleOut = scale;
    collector->m_shapeTags[0] = instance->m_shapeTag;
    const hknpShape* shape = instance->m_shape;

    if (shape->m_dispatchType == hknpCollisionDispatchType::CONVEX &&
        !scale.equal(hkVector4f::getConstant<HK_QUADREAL_1>()).allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
    {
        // Q14: Resolve the scale mode before preparing the in-place shape.
        const hknpShape::ScaleMode mode = (instFlags & hknpShapeInstance::SCALE_SURFACE)
            ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES;
        unsigned char* buffer = collector->m_shapeBuffer;
        collector->m_shapeOut = (const hknpShape*)buffer;
        hknpScaledConvexShapeBase::createInPlace(shape->asConvexShape(), collector->m_scaleOut,
            mode, buffer, sizeof(collector->m_shapeBuffer));
        collector->m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
    }
    else
    {
        collector->m_shapeOut = shape;
    }
    collector->m_flags &= ~hknpShapeCollector::COLLECTOR_HAS_BEEN_RESET;
    return ((key + 1) << m_numShapeKeyBits) - 1;
}
}   // namespace ns_hknpCompoundShape_getChildShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14165a860  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:552
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpCompoundShape_buildMassProperties {
// Base of the shared Havok float vector constant table.
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

struct hkMassProperties
{
    hkReal m_volume;
    hkReal m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;

    hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }
};

struct hkDiagonalizedMassProperties
{
    hkReal m_volume;
    hkReal m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;

    void unpack(hkMassProperties* properties) const;
    void pack(const hkMassProperties& properties);
};

struct hkCompressedMassProperties
{
    hkInt16 m_centerOfMass[4];
    hkInt16 m_inertiaTensor[4];
    hkUint16 m_majorAxisSpace[4];
    hkReal m_mass;
    hkReal m_volume;

    void unpack(hkDiagonalizedMassProperties* properties) const;
};

struct hknpShapeMassProperties : hkReferencedObject
{
    hkCompressedMassProperties m_massProperties;
};

class hkRefCountedProperties
{
public:
    hkReferencedObject* accessProperty(hkUint16 key) const;
};

struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf m_transform;

    hkMassElement() { m_transform.setIdentity(); }
};

class hkInertiaTensorComputer
{
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& properties);
};

template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

private:
    T* m_localMemory;
    int m_initialCapacity;
};

struct hknpShapeSignals;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
class hknpCollisionQueryCollector;
struct hkcdGsk
{
    struct Cache;
};
template <class T>
class hkBlockStream
{
public:
    class Writer;
};

class hknpShape : public hkReferencedObject
{
public:
    struct MassConfig
    {
        enum Quality
        {
            QUALITY_LOW,
            QUALITY_MEDIUM,
            QUALITY_HIGH
        };

        Quality m_quality;
        hkReal m_inertiaFactor;
        hkReal m_massOrNegativeDensity;
    };

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceIndex, hkVector4f& plane, int& angle) const;
    virtual int getFaceVertices(int faceIndex, int capacity, hkVector4f& plane, hkcdVertex* vertices) const;
    virtual int getSupportingFace(const hkVector4f& surfacePoint, const hkVector4f& direction,
                                  const hkcdGsk::Cache* cache, bool useCache, hkUint32 previousFace,
                                  hkVector4f& plane, int& angle) const;
    virtual hkReal calcMinAngleBetweenFaces() const;

    struct SdfQuery;
    struct SdfContactPoint;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contacts) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& body, hkReal maxDistance, int vertexOffset,
                                          hkBlockStream<SdfContactPoint>::Writer& writer) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;

    struct GetShapeKeysConfig;
    virtual int getShapeKeys(hkUint32* shapeKeys, int capacity, hkUint32 previousKey,
                             const GetShapeKeysConfig& config) const;
    virtual int getLeafShapes(const hkUint32* shapeKeys, int count, hknpShapeCollector* collectors) const;
    virtual void castRayImpl(hknpCollisionQueryContext* context, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& filter, const hknpShapeQueryInfo& target,
                             hknpCollisionQueryCollector* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                const hknpShapeQueryInfo& target, hknpCollisionQueryCollector* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShape, const hknpQueryFilterData& filter,
                               const hknpShapeQueryInfo& target, hknpCollisionQueryCollector* collector,
                               hkAabb* nearMiss) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShape, const hknpQueryFilterData& filter,
                               const hknpShapeQueryInfo& target, hkArray<hkUint32>* shapeKeys) const;

protected:
    virtual int selectLevelOfDetail(const hknpSolverInfo& solverInfo, const hknpCdBody& body, int lod) const;

public:
    virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& properties) const;

    hkResult getMassProperties(hkDiagonalizedMassProperties& properties) const
    {
        const hkUint16 massPropertiesKey = 0xf100;
        if (m_properties) {
            const hknpShapeMassProperties* property =
                static_cast<const hknpShapeMassProperties*>(m_properties->accessProperty(massPropertiesKey));
            if (property) {
                property->m_massProperties.unpack(&properties);
                return HK_SUCCESS;
            }
        }
        return HK_FAILURE;
    }

private:
    char m_shapeMetadata[0x10];
    hkRefCountedProperties* m_properties;
    char m_shapeReserved[8];
};

class hknpCompositeShape : public hknpShape
{
    char m_compositeData[0x30];
};

struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    hkUint16 m_shapeTag;
    hkUint32 m_nextFree;
    hkUint8 m_isEmpty;
    char m_instanceReserved[31];

    bool isEnabled() const
    {
        const int enabledFlag = 1 << 6;
        return (m_transform.getRotation().getColumn<0>().getInt24W() & enabledFlag) != 0;
    }

    const hknpShape* getShape() const { return m_shape; }
    void getFullTransform(hkTransformf& transform) const;

    static bool isEmpty(const hknpShapeInstance& instance) { return instance.m_isEmpty != 0; }
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

template <class T>
struct hkFreeListArrayElement
{
    T m_element;
};

template <class T, class Handle, int Growth, class Operations>
class hkFreeListArray
{
public:
    int getCapacity() const { return m_elements.getSize(); }

    class Iterator
    {
    public:
        explicit Iterator(const hkFreeListArray& array) : m_array(&array), m_index(0)
        {
            findNextUsed(m_array->getCapacity(), m_index);
        }

        bool isValid() const { return m_index != -1; }
        const T& operator*() const { return m_array->m_elements[Handle(m_index).value()].m_element; }

        void next()
        {
            const int capacity = m_array->getCapacity();
            findNextUsed(capacity, advanceIndex());
        }

    private:
        int advanceIndex()
        {
            const int nextIndex = m_index + 1;
            m_index = nextIndex;
            return nextIndex;
        }

        void findNextUsed(int capacity, int index)
        {
            if (index < capacity) {
                do {
                    if (!Operations::isEmpty(**this)) {
                        return;
                    }
                } while (advanceIndex() < capacity);
            }
            m_index = -1;
        }

        const hkFreeListArray* m_array;
        int m_index;
    };

private:
    hkArray<hkFreeListArrayElement<T> > m_elements;
};

class hknpCompoundShape : public hknpCompositeShape
{
public:
    void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& properties) const override;

private:
    typedef hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> ShapeInstances;
    ShapeInstances m_instances;
};

// src: PC_PDB_2019 0x14165a860
void hknpCompoundShape::buildMassProperties(const MassConfig& massConfig,
                                            hkDiagonalizedMassProperties& massPropertiesOut) const
{
    switch (massConfig.m_quality) {
    case MassConfig::QUALITY_LOW:
        hknpShape::buildMassProperties(massConfig, massPropertiesOut);
        break;

    case MassConfig::QUALITY_MEDIUM:
    case MassConfig::QUALITY_HIGH: {
        hkLocalArray<hkMassElement> massElements(m_instances.getCapacity());
        for (ShapeInstances::Iterator it(m_instances); it.isValid(); it.next()) {
            const hknpShapeInstance& instance = *it;
            if (instance.isEnabled()) {
                hkDiagonalizedMassProperties dmp;
                if (instance.getShape()->getMassProperties(dmp) != HK_SUCCESS) {
                    instance.getShape()->buildMassProperties(massConfig, dmp);
                }

                hkMassElement& element = massElements.expandOne();
                dmp.unpack(&element.m_properties);
                instance.getFullTransform(element.m_transform);
            }
        }

        hkMassProperties combinedMassProperties;
        hkInertiaTensorComputer::combineMassProperties(massElements, combinedMassProperties);
        massPropertiesOut.pack(combinedMassProperties);
        break;
    }
    default:
        break;
    }
}
}   // namespace ns_hknpCompoundShape_buildMassProperties
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14165abd0  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:615
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpCompoundShape_buildSurfaceGeometry {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpShapeCollector;
namespace hknpShapeType { enum Enum : int; }
class hknpShapeSignals;
struct hkcdGsk { struct Cache; };
template<class T> class hkBlockStream { public: class Writer; };
class hkRefCountedProperties;
struct __declspec(align(16)) hknpShape : hkReferencedObject {
    enum ScaleMode { Surface, Vertices };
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
    virtual int getLeafShapes(unsigned int const *,int,struct hknpShapeCollector *) const;

    struct MassConfig;
    struct BuildSurfaceGeometryConfig;
    virtual void castRayImpl(class hknpCollisionQueryContext*, const class hknpRayCastQuery&, const class hknpQueryFilterData&, const class hknpShapeQueryInfo&, class hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(hknpCollisionQueryContext*, const class hknpPointQuery&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const class hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<unsigned>*, hkAabb*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&, const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*, hkAabb*) const;
    virtual int selectLevelOfDetail(const class hknpSolverInfo&, const hknpCdBody&, int) const;
    virtual void buildMassProperties(const MassConfig&, class hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, struct hkGeometry*) const;
    virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape {
    char m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};

struct hknpShapeKeyMask : hkBaseObject {
    virtual void setShapeKeyEnabled(unsigned, bool);
    virtual bool commitChanges();
    virtual bool isShapeKeyEnabled(unsigned) const;
    virtual int calcSize() const;
};
typedef hkHandle<short, 32767, struct hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
struct hknpCompoundShapeKeyMask : hknpShapeKeyMask {
    virtual unsigned isInstanceEnabled(hknpShapeInstanceId) const;
};
struct hknpShape::BuildSurfaceGeometryConfig {
    int m_radiusMode;
    hkBool m_storeShapeKeyInTriangleMaterial;
    const hknpShapeKeyMask* m_shapeKeyMask;
    int m_levelOfDetail;
    explicit BuildSurfaceGeometryConfig(int mode)
        : m_radiusMode(mode), m_storeShapeKeyInTriangleMaterial(false), m_shapeKeyMask(0), m_levelOfDetail(0) {}
};
struct hkGeometry : hkReferencedObject {
    struct Triangle { int m_a, m_b, m_c, m_material; };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
    void clear();
    hkResult appendGeometry(const hkGeometry&, const hkMatrix4f*);
};
class hknpConvexShape : public hknpShape {};
class hknpDecoratorShape : public hknpShape {
    const hknpShape* m_coreShape;
    int m_coreShapeSize;
};
class hknpScaledConvexShapeBase : public hknpDecoratorShape {
    hkVector4f m_scale, m_translation;
public:
    hknpScaledConvexShapeBase(const hknpConvexShape*, const hkVector4f&, ScaleMode);
};
struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short m_shapeTag, m_destructionTag;
    unsigned char m_padding[30];
    void getFullTransform(hkTransformf&) const;
};
class hknpCompoundShape : public hknpCompositeShape {
    hkArray<hknpShapeInstance> m_instances;
public:
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, hkGeometry*) const;
};

// src: PC_PDB_2019 0x14165abd0
hkResult hknpCompoundShape::buildSurfaceGeometry(const BuildSurfaceGeometryConfig& config, hkGeometry* geometryOut) const {
    geometryOut->clear();
    const int count = m_instances.getSize();
    for (int i = 0; i < count; ++i) {
        const hknpShapeInstance& instance = m_instances[short(i)];
        if (instance.m_padding[4] || !(instance.m_transform.getColumn<0>().getInt16W() & 64))
            continue;
        if (config.m_shapeKeyMask && !static_cast<const hknpCompoundShapeKeyMask*>(config.m_shapeKeyMask)->isInstanceEnabled(hknpShapeInstanceId(i)))
            continue;
        const hknpShape* shape = instance.m_shape;
        unsigned type = shape->getType();
        unsigned flags = instance.m_transform.getColumn<0>().m_quad.m128_i32[3];
        hkTransformf transform;
        __declspec(align(16)) char scaledShapeBuffer[sizeof(hknpScaledConvexShapeBase)];
        if ((flags & 8) && type <= 1) {
            hknpScaledConvexShapeBase* scaled = new(scaledShapeBuffer) hknpScaledConvexShapeBase(
                (shape->m_flags & 1) ? static_cast<const hknpConvexShape*>(shape) : 0,
                instance.m_scale, ScaleMode(!(flags & 32)));
            scaled->setMemorySizeAndFlags(0);
            shape = scaled;
            transform = instance.m_transform;
        } else {
            instance.getFullTransform(transform);
        }
        hkGeometry geometry;
        shape->buildSurfaceGeometry(BuildSurfaceGeometryConfig(config.m_radiusMode), &geometry);
        hkMatrix4f matrix;
        matrix.set(transform);
        geometryOut->appendGeometry(geometry, &matrix);
    }
    return geometryOut->m_triangles.isEmpty() ? HK_FAILURE : HK_SUCCESS;
}
}   // namespace ns_hknpCompoundShape_buildSurfaceGeometry
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14165ae90  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:46
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpCompoundShape_ctor_hknpCompoundShapeCinfo {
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
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = bufAlloc(n);
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// The storage of Havok's dynamic array.  src: modding community (Havok headers)
template <class T>
class hkArrayBase {
public:
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    HK_FORCE_INLINE hkArrayBase(T* buffer, int size, int capacityAndFlags) : m_data(buffer), m_size(size), m_capacityAndFlags(capacityAndFlags) {}
    // Adds n copies of the given elements, growing through the allocator.  src: PC_PDB_2019 (bound name)
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() {}
    // An array over a buffer it does not own.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(T* buffer, int size, int capacity)
        : hkArrayBase<T>(buffer, size, capacity | DONT_DEALLOCATE_FLAG) {}
    // An array of n elements.  src: modding community (Havok headers)
    HK_FORCE_INLINE explicit hkArray(int n)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        construct(this->m_data, n, typename hkIsPodType<T>::type());
    }
    // An array of n copies of fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(int n, const T& fill)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        constructWithCopy(this->m_data, n, fill, typename hkIsPodType<T>::type());
    }
    // Default-constructs n elements.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsPod) {}
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T;
    }
    // Grows the storage when needed, at least doubling it.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
    }
    // Grows to n elements, filling the new ones with fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n, const T& fill)
    {
        const int oldSize = this->m_size;
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
        for (int i = oldSize; i < n; i++)
            this->m_data[i] = fill;
    }
    // Adds n elements at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void append(const T* a, int numElems) { this->_append(Allocator::get(), a, numElems); }
    // A copy of another array.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(const hkArray& a) { this->_append(Allocator::get(), a.m_data, a.m_size); }
    // Adds an element at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        this->m_data[this->m_size] = t;
        this->m_size++;
    }
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return this->m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(this->m_data, this->m_size);
        this->m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((this->m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, getCapacity() * (int)sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return this->m_size; }
    HK_FORCE_INLINE T* begin() { return this->m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return this->m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return this->m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(this->m_data + this->m_size, 1, t, typename hkIsPodType<T>::type());
        this->m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }

};

// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// A list of callbacks.  src: modding community (Buffout 4 PDB)
class hkSignal {
public:
    HK_FORCE_INLINE hkSignal() : m_slots(0) {}
    HK_FORCE_INLINE ~hkSignal() { destroy(); }
    // src: PC_PDB_2019 (bound name)
    void destroy();
    void* m_slots;
};
// A signal whose callbacks take no arguments.  src: modding community (Buffout 4 PDB)
class hkSignal0 : public hkSignal {
public:
    // src: PC_PDB_2019 (bound name)
    void fire();
};
// A signal whose callbacks take one argument.  src: modding community (Buffout 4 PDB)
template <class P0>
class hkSignal1 : public hkSignal {
};
// The base of every physics shape.  src: modding community (Buffout 4 PDB)
class hknpShape : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpShape();
    // How a shape's mass is worked out.  src: PC_PDB_2019 (type name); fields not needed here
    struct MassConfig;
    unsigned short m_flags;               // +10
    unsigned char m_numShapeKeyBits;      // +12
    unsigned char pad13[0x1d];
};
// A shape made of child shapes.  src: modding community (Buffout 4 PDB); fields not needed here
class hknpCompositeShape : public hknpShape {
public:
    // src: PC_PDB_2019 (bound name)
    hknpCompositeShape();
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;    // +30
    unsigned char pad58[0x8];
};
// The signals a shape fires when it changes.  src: PC_PDB_2019 (class name); field names src: reasoned
struct hknpShapeSignals {
    hkSignal1<const hknpShape*> m_shapeMutated;    // +00
    hkSignal0 m_shapeDestroyed;                    // +08
};
// The vector of HK_REAL_MAX in all four lanes, from Havok's constant table.  src: reasoned
extern const __m128 g_vectorfConstants_33_m128_f32_0;
// A rotation matrix as three columns.  src: modding community (Buffout 4 PDB)
class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
// One child of a compound shape.  src: modding community (Buffout 4 PDB); the empty flag's name src: reasoned
struct __declspec(align(16)) hknpShapeInstance {
public:
    // A free slot of the instance list is marked by its flag and holds the next free index.  src: reasoned
    static HK_FORCE_INLINE bool isEmpty(const hknpShapeInstance& instance) { return instance.m_isEmpty != 0; }
    static HK_FORCE_INLINE int getNext(const hknpShapeInstance& instance) { return instance.m_nextFree; }
    // src: PC_PDB_2019 (bound name)
    hknpShapeInstance(const hknpShapeInstance& other);

    hkTransformf m_transform;               // +00
    hkVector4f m_scale;                     // +40
    hkRefPtr<const hknpShape> m_shape;      // +50
    unsigned char pad58[0x4];
    int m_nextFree;                         // +5C
    unsigned char m_isEmpty;                // +60
    unsigned char pad61[0x1f];
};
struct hknpShapeInstanceIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;
// The settings a compound shape is made from.  src: PC_PDB_2019 (struct, field names and types)
struct hknpCompoundShapeCinfo {
    const hknpShapeInstance* m_instances;       // +00
    int m_numInstances;                         // +08
    int m_capacity;                             // +0C
    bool m_isMutable;                           // +10
    const hknpShape::MassConfig* m_massConfig;  // +18
    hknpShapeInstanceId* m_instanceIdsOut;      // +20
};
// An array whose free slots are reused.  src: modding community (Havok headers)
template <class T, class INDEX, int GROWTH, class OPS>
class hkFreeListArray {
public:
    HK_FORCE_INLINE hkFreeListArray() : m_firstFree(-1) {}
    // src: PC_PDB_2019 (bound name)
    void grow(int growBy);
    // Puts a copy of t in the first free slot and gives back its index.  src: modding community (Havok headers)
    HK_FORCE_INLINE INDEX allocate(const T& t)
    {
        if (m_firstFree < 0)
            grow(GROWTH);
        const int index = m_firstFree;
        T& element = m_elements[static_cast<short>(index)];
        m_firstFree = OPS::getNext(element);
        new (&element) T(t);
        INDEX id;
        id.m_value = static_cast<short>(index);
        return id;
    }
    // Destroys the elements in use.  src: modding community (Havok headers)
    HK_FORCE_INLINE ~hkFreeListArray()
    {
        for (int i = 0; i < m_elements.getSize(); i++) {
            if (!OPS::isEmpty(m_elements[i])) {
                m_elements[i].~T();
            }
        }
        m_elements.m_size = 0;
    }
    hkArray<T> m_elements;    // +00
    int m_firstFree;          // +10
};
// A shape made of transformed instances of other shapes.  src: PC_PDB_2019 0x14165b140 (class, field names and
// types)
class hknpCompoundShape : public hknpCompositeShape {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpCompoundShape();
    // src: PC_PDB_2019 (bound name)
    hknpCompoundShape(const hknpCompoundShapeCinfo& cinfo);

    hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance> m_instances;    // +60
    hkAabb m_aabb;                          // +80
    hkBool m_isMutable;                     // +A0
    hknpShapeSignals m_mutationSignals;     // +A8
};

// Havok's small math helpers.  src: modding community (Havok headers)
namespace hkMath {
template <typename T>
HK_FORCE_INLINE T max2(T a, T b) { return a > b ? a : b; }
}
// Sizes the shape keys for the larger of the instance count and capacity, then copies in the instances.
// src: PC_PDB_2019 0x14165ae90
hknpCompoundShape::hknpCompoundShape(const hknpCompoundShapeCinfo& cinfo)
{
    const int maxInstances = hkMath::max2(cinfo.m_numInstances, cinfo.m_capacity);
    unsigned char numBits = 0;
    for (int n = maxInstances; n; n >>= 1) {
        numBits++;
    }
    m_numShapeKeyBits = hkMath::max2<unsigned char>(1, numBits);
    if (maxInstances > 0) {
        m_instances.grow(maxInstances);
    }
    if (cinfo.m_numInstances > 0) {
        hknpShapeInstanceId* ids = cinfo.m_instanceIdsOut;
        if (!ids) {
            ids = hkAllocateStack<hknpShapeInstanceId>(cinfo.m_numInstances);
        }
        for (int i = 0; i < cinfo.m_numInstances; i++) {
            ids[i] = m_instances.allocate(cinfo.m_instances[i]);
        }
        if (!cinfo.m_instanceIdsOut) {
            hkDeallocateStack<hknpShapeInstanceId>(ids, cinfo.m_numInstances);
        }
    }
    m_isMutable = cinfo.m_isMutable;
    m_aabb.setEmpty();
}
}   // namespace ns_hknpCompoundShape_ctor_hknpCompoundShapeCinfo
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14165b140  Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape.cpp:112
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpCompoundShape_dtor {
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
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(m_data, m_size);
        m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return m_size; }
    HK_FORCE_INLINE T* begin() { return m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};



// A list of callbacks.  src: modding community (Buffout 4 PDB)
class hkSignal {
public:
    HK_FORCE_INLINE ~hkSignal() { destroy(); }
    // src: PC_PDB_2019 (bound name)
    void destroy();
    void* m_slots;
};
// A signal whose callbacks take no arguments.  src: modding community (Buffout 4 PDB)
class hkSignal0 : public hkSignal {
public:
    // src: PC_PDB_2019 (bound name)
    void fire();
};
// A signal whose callbacks take one argument.  src: modding community (Buffout 4 PDB)
template <class P0>
class hkSignal1 : public hkSignal {
};
// The base of every physics shape.  src: modding community (Buffout 4 PDB)
class hknpShape : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpShape();
    unsigned char pad10[0x20];
};
// A shape made of child shapes.  src: modding community (Buffout 4 PDB); fields not needed here
class hknpCompositeShape : public hknpShape {
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;    // +30
    unsigned char pad58[0x8];
};
// The signals a shape fires when it changes.  src: PC_PDB_2019 (class name); field names src: reasoned
struct hknpShapeSignals {
    hkSignal1<const hknpShape*> m_shapeMutated;    // +00
    hkSignal0 m_shapeDestroyed;                    // +08
};
// A rotation matrix as three columns.  src: modding community (Buffout 4 PDB)
class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
// One child of a compound shape.  src: modding community (Buffout 4 PDB); the empty flag's name src: reasoned
class __declspec(align(16)) hknpShapeInstance {
public:
    // A free slot of the instance list is marked by its flag.  src: reasoned
    static HK_FORCE_INLINE bool isEmpty(const hknpShapeInstance& instance) { return instance.m_isEmpty != 0; }

    hkTransformf m_transform;               // +00
    hkVector4f m_scale;                     // +40
    hkRefPtr<const hknpShape> m_shape;      // +50
    unsigned char pad58[0x8];
    unsigned char m_isEmpty;                // +60
    unsigned char pad61[0x1f];
};
struct hknpShapeInstanceIdDiscriminant;
// An array whose free slots are reused.  src: modding community (Havok headers)
template <class T, class INDEX, int GROWTH, class OPS>
class hkFreeListArray {
public:
    // Destroys the elements in use.  src: modding community (Havok headers)
    HK_FORCE_INLINE ~hkFreeListArray()
    {
        for (int i = 0; i < m_elements.getSize(); i++) {
            if (!OPS::isEmpty(m_elements[i])) {
                m_elements[i].~T();
            }
        }
        m_elements.m_size = 0;
    }
    hkArray<T> m_elements;    // +00
    int m_firstFree;          // +10
};
// A shape made of transformed instances of other shapes.  src: PC_PDB_2019 0x14165b140 (class, field names and
// types)
class hknpCompoundShape : public hknpCompositeShape {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpCompoundShape();

    hkFreeListArray<hknpShapeInstance, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>, 8, hknpShapeInstance> m_instances;    // +60
    hkAabb m_aabb;                          // +80
    hkBool m_isMutable;                     // +A0
    hknpShapeSignals m_mutationSignals;     // +A8
};

// Tells the listeners the shape is going away.  src: PC_PDB_2019 0x14165b140
hknpCompoundShape::~hknpCompoundShape()
{
    m_mutationSignals.m_shapeDestroyed.fire();
}
}   // namespace ns_hknpCompoundShape_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14165b410  Havok/common/base/container/localarray/hklocalarray.h:35
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkLocalArray_hkMassElement_ctor {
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
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = bufAlloc(n);
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;






// The allocator for short-lived containers.  src: reasoned (the allocator next to the heap one)
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
// The allocator for debug containers.  src: reasoned (the allocator next to the heap one)
extern hkMemoryAllocator hkContainerDebugAllocator_s_alloc;
template <> struct hkIsPodType<hkVector4f> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<hkQsTransformf> { typedef hkTypeIsPod type; };
// An array whose first block comes from the thread's stack allocator.  src: modding community (Havok headers)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    HK_FORCE_INLINE hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    T* m_localMemory;
    int m_initialCapacity;
};
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// A mass and inertia at a place.  src: modding community (Buffout 4 PDB); layout src: reasoned
struct __declspec(align(16)) hkMassElement {
    unsigned char pad00[0x90];
};

template hkLocalArray<hkMassElement>::hkLocalArray(int capacity);
}   // namespace ns_hkLocalArray_hkMassElement_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x14165b740  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkMassElement_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	void blockFree(void* p, int numBytes)
	{
		const int nbytes = (numBytes + 15) & ~15;
		if (numBytes <= m_slabSize && static_cast<char*>(p) + nbytes == m_cur && m_firstNonLifoEnd != p)
			m_cur = p;
		else
			slowBlockFree(p, nbytes);
	}

	uint64_t unk00;           // 00
	uint64_t m_impl;           // 08
	int m_slabSize;           // 10
	int pad14;                // 14
	void* m_cur;              // 18
	void* m_end;              // 20
	void* m_firstNonLifoEnd;  // 28

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct hkMemoryRouter
{
	static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
	hkLifoAllocator& stack() { return m_stack; }

	hkLifoAllocator m_stack;  // 00
};

template <class T> void hkDeallocateStack(T* ptr, int n)
{
	const int bytes = (n * static_cast<int>(sizeof(T)) + 127) & ~127;
	hkMemoryRouter::getInstance().stack().blockFree(ptr, bytes);
}

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator



struct hkMassElement { uint8_t raw[0x90]; };

template <class T> class hkLocalArray : public hkArray<T>
{
public:
	~hkLocalArray();
	T* m_localMemory;        // 10
	int m_initialCapacity;   // 18
};

// src: PC_PDB_2019 0x14165b740
template <>
hkLocalArray<hkMassElement>::~hkLocalArray()
{
	if (m_localMemory == this->m_data)
		this->m_size = 0;
	hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkMassElement_dtor
