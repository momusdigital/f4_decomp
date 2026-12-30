// Functions of Havok/physics/physics/dynamics/motion/hknpMotionCinfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "hknpCollisionTypes.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeQueryInfo.h"
#include "hknpSolverInfo.h"

// @f4 0x141722600  Havok/physics/physics/dynamics/motion/hknpMotionCinfo.cpp:95
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMotionCinfo_initialize {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

struct hkMassProperties
{
    hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }

    hkReal m_volume;
    hkReal m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkDiagonalizedMassProperties
{
    void unpack(hkMassProperties* properties) const;

    hkReal m_volume;
    hkReal m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertia;
    hkQuaternionf m_inertiaOrientation;
};

struct hkCompressedMassProperties
{
    void unpack(hkMassProperties& properties) const;

    hkInt16 m_centerOfMass[4];
    hkInt16 m_inertia[4];
    hkInt16 m_inertiaOrientation[4];
    hkReal m_mass;
    hkReal m_volume;
};

struct hkMassElement
{
    hkMassElement() { m_transform.setIdentity(); }

    hkMassProperties m_properties;
    hkTransformf m_transform;
};

class hkInertiaTensorComputer
{
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& properties);
};

class hkRefCountedProperties
{
public:
    hkReferencedObject* accessProperty(hkUint16 key) const;
};

struct hknpShapeMassProperties : hkReferencedObject
{
    hkCompressedMassProperties m_massProperties;
};

class hknpShapeSignals;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
class hknpCollisionQueryCollector;

class hkcdGsk
{
public:
    struct Cache;
};

template <typename T>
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
            QUALITY_LOW
        };

        MassConfig()
        {
            m_massOrNegativeDensity = -1.0f;
            m_inertiaFactor = 1.5f;
            m_quality = QUALITY_LOW;
        }

        Quality m_quality;
        hkReal m_inertiaFactor;
        hkReal m_massOrNegativeDensity;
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
    virtual void convertVertexIdsToVertices(const hkUint8*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex*) const;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const hkcdGsk::Cache*, bool, hkUint32,
                                  hkVector4f&, int&) const;
    virtual hkReal calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(const hknpCdBody&, hkReal, int,
                                          hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32*, int, hkUint32, const GetShapeKeysConfig&) const;
    virtual int getLeafShapes(const hkUint32*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(hknpCollisionQueryContext*, const hknpRayCastQuery&, const hknpQueryFilterData&,
                             const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(hknpCollisionQueryContext*, const hknpPointQuery&, const hknpQueryFilterData&,
                                const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<hkUint32>*, hkAabb*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*,
                               hkAabb*) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo&, const hknpCdBody&, int) const;
    virtual void buildMassProperties(const MassConfig&, hkDiagonalizedMassProperties&) const;

    __forceinline hkResult getMassProperties(hkMassProperties& properties) const
    {
        const hkReferencedObject* stored = m_properties ? m_properties->accessProperty(0xf100) : nullptr;
        if (!stored) {
            return HK_FAILURE;
        }
        static_cast<const hknpShapeMassProperties*>(stored)->m_massProperties.unpack(properties);
        return HK_SUCCESS;
    }

    hkUint8 m_shapeSettings[16];
    const hkRefCountedProperties* m_properties;
};

struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    hkUint8 m_bodySettings[40];
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkUint8 m_attachmentSettings[16];
};

struct hknpMotionCinfo
{
    void initialize(const hknpBodyCinfo* bodyCinfos, int numBodies);
    void setOrientationAndInertiaLocal(const hkQuaternionf& orientation, const hkMatrix3f& inertiaTensor);

    hkUint16 m_motionPropertiesId;
    hkBool m_enableDeactivation;
    hkReal m_inverseMass;
    hkReal m_massFactor;
    hkReal m_maxLinearAccelerationDistancePerStep;
    hkReal m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
};

static_assert(sizeof(hkMassProperties) == 0x50, "hkMassProperties layout");
static_assert(sizeof(hkMassElement) == 0x90, "hkMassElement layout");
static_assert(sizeof(hknpBodyCinfo) == 0x60, "hknpBodyCinfo layout");

// src: shared symbol map
void hknpMotionCinfo::initialize(const hknpBodyCinfo* bodyCinfos, int numCinfos)
{
    const hkQuaternionf& orientation = bodyCinfos[0].m_orientation;
    hkTransformf refTransform;
    refTransform.setRotation(orientation);
    const hkVector4f position = bodyCinfos[0].m_position;

    hkMassProperties massProps;
    refTransform.getTranslation().setXYZ_W(position, hkVector4f::getZero());
    if (numCinfos == 1) {
        const hknpShape* shape = bodyCinfos[0].m_shape;
        if (shape->getMassProperties(massProps) != HK_SUCCESS) {
            const hknpShape::MassConfig config;
            hkDiagonalizedMassProperties diagonalized;
            shape->buildMassProperties(config, diagonalized);
            diagonalized.unpack(&massProps);
        }
    } else {
        hkArray<hkMassElement> massElements;
        massElements.setSize(numCinfos);
        for (int i = 0; i < numCinfos; ++i) {
            hkMassElement& element = massElements[i];
            const hknpShape* shape = bodyCinfos[i].m_shape;
            if (shape->getMassProperties(element.m_properties) != HK_SUCCESS) {
                const hknpShape::MassConfig config;
                hkDiagonalizedMassProperties diagonalized;
                shape->buildMassProperties(config, diagonalized);
                diagonalized.unpack(&element.m_properties);
            }
            hkTransformf bodyTransform;
            bodyTransform.setRotation(bodyCinfos[i].m_orientation);
            bodyTransform.setTranslation(bodyCinfos[i].m_position);
            massElements[i].m_transform.setMulMulInverse(bodyTransform, refTransform);
        }
        hkInertiaTensorComputer::combineMassProperties(massElements, massProps);
    }
    m_inverseMass = 1.0f / massProps.m_mass;
    m_massFactor = 1.0f;
    setOrientationAndInertiaLocal(orientation, massProps.m_inertiaTensor);
    m_centerOfMassWorld.setTransformedPos(refTransform, massProps.m_centerOfMass);
}
}   // namespace ns_hknpMotionCinfo_initialize
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141722940  Havok/physics/physics/dynamics/motion/hknpMotionCinfo.cpp:124
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpMotionCinfo_initializeWithMass {
// The Havok vector constants and SSE reciprocal coefficient used in this unit.
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo
#undef g_vectorfConstants

struct hkMassProperties
{
    float m_volume;
    float m_mass;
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
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_inertiaOrientation;

    void unpack(hkMassProperties* propertiesOut) const;
};

struct hkCompressedMassProperties
{
    hkInt16 m_centerOfMass[4];
    hkInt16 m_inertiaTensor[4];
    hkInt16 m_inertiaOrientation[4];
    float m_mass;
    float m_volume;

    void unpack(hkMassProperties& propertiesOut) const;
};

struct hknpShapeMassProperties : hkReferencedObject
{
    hkCompressedMassProperties m_massProperties;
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
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& propertiesOut);
};

class hkRefCountedProperties
{
public:
    hkReferencedObject* accessProperty(hkUint16 key) const;
};

class hknpShapeSignals;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpRayCastQuery;
class hknpCollisionQueryCollector;
struct hknpPointQuery;
struct hknpAabbQuery;


namespace hkcdGsk
{
struct Cache;
}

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
            QUALITY_LOW
        };

        Quality m_quality;
        float m_inertiaFactor;
        float m_massOrDensity;

        MassConfig(Quality quality, float massOrDensity, float inertiaFactor)
        {
            m_massOrDensity = massOrDensity;
            m_inertiaFactor = inertiaFactor;
            m_quality = quality;
        }
    };

    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertexOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int face, hkVector4f& planeOut, int& angleOut) const;
    virtual int getFaceVertices(int face, hkVector4f& planeOut, hkcdVertex verticesOut[]) const;
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& position, const hkcdGsk::Cache* cache,
                                  bool useCache, unsigned int previousFace, hkVector4f& planeOut, int& angleOut) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contactsOut) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& body, float maxDistance, int vertexOffset,
                                          hkBlockStream<SdfContactPoint>::Writer& writer) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int* keysOut, int capacity, unsigned int previousKey,
                             const GetShapeKeysConfig& config) const;
    virtual int getLeafShapes(const unsigned int* keys, int count, hknpShapeCollector* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* context, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& filter, const hknpShapeQueryInfo& shapeInfo,
                             hknpCollisionQueryCollector* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                const hknpQueryFilterData& filter, const hknpShapeQueryInfo& shapeInfo,
                                hknpCollisionQueryCollector* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryInfo, const hknpQueryFilterData& filter,
                               const hknpShapeQueryInfo& targetInfo, hkArray<unsigned int>* keysOut, hkAabb* aabbOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryInfo, const hknpQueryFilterData& filter,
                               const hknpShapeQueryInfo& targetInfo, hknpCollisionQueryCollector* collector,
                               hkAabb* aabbOut) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo& solverInfo, const hknpCdBody& body, int lod) const;
    virtual void buildMassProperties(const MassConfig& config, hkDiagonalizedMassProperties& propertiesOut) const;

    __forceinline hkResult getMassProperties(hkMassProperties& propertiesOut) const
    {
        if (m_properties)
        {
            const hknpShapeMassProperties* properties =
                static_cast<const hknpShapeMassProperties*>(m_properties->accessProperty(MASS_PROPERTIES_KEY));
            if (properties)
            {
                properties->m_massProperties.unpack(propertiesOut);
                return HK_SUCCESS;
            }
        }
        return HK_FAILURE;
    }

private:
    enum { MASS_PROPERTIES_KEY = 0xf100 };

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
};

struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    char m_bodySettings[0x28];
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    char m_creationSettings[0x10];
};

struct hknpMotionCinfo
{
    hkUint16 m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;

    void initializeWithMass(const hknpBodyCinfo* bodyCinfos, int numBodies, float mass);
    void setOrientationAndInertiaLocal(const hkQuaternionf& orientation, const hkMatrix3f& inertia);
};

static_assert(sizeof(hknpBodyCinfo) == 0x60, "hknpBodyCinfo layout");
static_assert(sizeof(hkMassProperties) == 0x50, "hkMassProperties layout");
static_assert(sizeof(hkMassElement) == 0x90, "hkMassElement layout");

static __forceinline void getOrBuildMassProperties(const hknpShape* shape, hkMassProperties& propertiesOut)
{
    if (shape->getMassProperties(propertiesOut) != HK_SUCCESS)
    {
        const hknpShape::MassConfig config(hknpShape::MassConfig::QUALITY_LOW, -1.0f, 1.5f);
        hkDiagonalizedMassProperties diagonalized;
        shape->buildMassProperties(config, diagonalized);
        diagonalized.unpack(&propertiesOut);
    }
}

// src: PC_PDB_2019 0x141722940
void hknpMotionCinfo::initializeWithMass(const hknpBodyCinfo* bodyCinfos, int numCinfos, float mass)
{
    const hkQuaternionf& orientation = bodyCinfos[0].m_orientation;
    hkTransformf refTransform;
    refTransform.setRotation(orientation);
    hkMassProperties massProps;
    refTransform.setTranslation(bodyCinfos[0].m_position);
    refTransform.getTranslation().setW(hkVector4f::getConstant<HK_QUADREAL_0>());

    if (numCinfos == 1)
    {
        getOrBuildMassProperties(bodyCinfos[0].m_shape, massProps);
    }
    else
    {
        hkArray<hkMassElement> elements;
        elements.setSize(numCinfos);
        for (int i = 0; i < numCinfos; ++i)
        {
            const hknpShape* shape = bodyCinfos[i].m_shape;
            hkMassProperties& elementProperties = elements[i].m_properties;
            getOrBuildMassProperties(shape, elementProperties);
            hkTransformf bodyTransform;
            bodyTransform.set(bodyCinfos[i].m_orientation, bodyCinfos[i].m_position);
            elements[i].m_transform.setMulMulInverse(bodyTransform, refTransform);
        }
        hkInertiaTensorComputer::combineMassProperties(elements, massProps);
    }

    m_inverseMass = 1.0f / mass;
    hkSimdFloat32 massFactor = hkSimdFloat32::fromFloat(mass);
    massFactor.div(hkSimdFloat32::fromFloat(massProps.m_mass));
    m_massFactor = massFactor.getReal();
    massProps.m_inertiaTensor.mul(massFactor);
    setOrientationAndInertiaLocal(orientation, massProps.m_inertiaTensor);
    m_centerOfMassWorld.setTransformedPos(refTransform, massProps.m_centerOfMass);
}
}   // namespace ns_hknpMotionCinfo_initializeWithMass
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141722cd0  Havok/physics/physics/dynamics/motion/hknpMotionCinfo.cpp:160
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpMotionCinfo_initializeWithDensity {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

struct hkMassProperties
{
    inline hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }

    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkDiagonalizedMassProperties
{
    void unpack(hkMassProperties* properties) const;

    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};

struct hkCompressedMassProperties
{
    void unpack(hkMassProperties& properties) const;

    __declspec(align(16)) hkUint8 m_packed[32];
};

struct hknpShapeMassProperties : public hkReferencedObject
{
    hkCompressedMassProperties m_massProperties;
};

struct hkMassElement
{
    inline hkMassElement()
    {
        m_transform.setIdentity();
    }

    hkMassProperties m_properties;
    hkTransformf m_transform;
};

class hkInertiaTensorComputer
{
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& properties);
};

class hkRefCountedProperties
{
public:
    hkReferencedObject* accessProperty(hkUint16 key) const;
};


class hknpShapeSignals;
namespace hkcdGsk { struct Cache; }
template <class T>
class hkBlockStream
{
public:
    class Writer;
};
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
class hknpCollisionQueryCollector;

class hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;

    struct MassConfig
    {
        enum Quality { QUALITY_LOW };

        inline MassConfig()
        {
            m_massOrDensity = -1.0f;
            m_inertiaFactor = 1.5f;
            m_quality = QUALITY_LOW;
        }

        Quality m_quality;
        float m_inertiaFactor;
        float m_massOrDensity;
    };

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
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const hkcdGsk::Cache*, bool, hkUint32,
                                  hkVector4f&, int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(const hknpCdBody&, float, int, hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32*, int, hkUint32, const GetShapeKeysConfig&) const;
    virtual int getLeafShapes(const hkUint32*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(hknpCollisionQueryContext*, const hknpRayCastQuery&, const hknpQueryFilterData&,
                             const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(hknpCollisionQueryContext*, const hknpPointQuery&, const hknpQueryFilterData&,
                                const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*,
                               hkAabb*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<hkUint32>*, hkAabb*) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo&, const hknpCdBody&, int) const;
    virtual void buildMassProperties(const MassConfig& config, hkDiagonalizedMassProperties& properties) const;

    inline hkResult getMassProperties(hkMassProperties& properties) const
    {
        const hkReferencedObject* property = m_properties ? m_properties->accessProperty(MASS_PROPERTIES) : 0;
        if (property) {
            static_cast<const hknpShapeMassProperties*>(property)->m_massProperties.unpack(properties);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

private:
    enum { MASS_PROPERTIES = 0xf100 };

    hkUint8 m_shapeData[16];
    hkRefCountedProperties* m_properties;
};

struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    hkUint8 m_bodyData[40];
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkUint8 m_attachmentData[16];
};

struct hknpMotionCinfo
{
    void initializeWithDensity(const hknpBodyCinfo* bodyCinfos, int numBodies, float density);
    void setOrientationAndInertiaLocal(const hkQuaternionf& orientation, const hkMatrix3f& inertiaTensor);

    hkUint16 m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
};

static_assert(sizeof(hkMassProperties) == 0x50, "mass properties layout");
static_assert(sizeof(hkDiagonalizedMassProperties) == 0x40, "diagonalized mass properties layout");
static_assert(sizeof(hkMassElement) == 0x90, "mass element layout");
static_assert(sizeof(hknpBodyCinfo) == 0x60, "body configuration stride");

// src: shared executable symbol map, 0x141722cd0
void hknpMotionCinfo::initializeWithDensity(const hknpBodyCinfo* bodyCinfos, int numCinfos, float density)
{
    const hkQuaternionf& firstOrientation = bodyCinfos[0].m_orientation;
    hkTransformf refTransform;
    refTransform.setRotation(firstOrientation);
    hkVector4f firstPosition;
    firstPosition.setXYZ_W(bodyCinfos[0].m_position, hkVector4f::getConstant<HK_QUADREAL_0>());
    hkMassProperties massProps;
    refTransform.setTranslation(firstPosition);

    if (numCinfos == 1) {
        const hknpShape* shape = bodyCinfos[0].m_shape;
        if (shape->getMassProperties(massProps) != HK_SUCCESS) {
            hknpShape::MassConfig config;
            hkDiagonalizedMassProperties diagonalized;
            shape->buildMassProperties(config, diagonalized);
            diagonalized.unpack(&massProps);
        }
    } else {
        hkArray<hkMassElement> elements;
        elements.setSize(numCinfos);
        for (int i = 0; i < numCinfos; ++i) {
            const hknpShape* shape = bodyCinfos[i].m_shape;
            hkMassProperties& bodyMassProperties = elements[i].m_properties;
            if (shape->getMassProperties(bodyMassProperties) != HK_SUCCESS) {
                hknpShape::MassConfig config;
                hkDiagonalizedMassProperties diagonalized;
                shape->buildMassProperties(config, diagonalized);
                diagonalized.unpack(&bodyMassProperties);
            }
            hkTransformf worldFromBody;
            worldFromBody.setRotation(bodyCinfos[i].m_orientation);
            worldFromBody.setTranslation(bodyCinfos[i].m_position);
            elements[i].m_transform.setMulMulInverse(worldFromBody, refTransform);
        }
        hkInertiaTensorComputer::combineMassProperties(elements, massProps);
    }

    const float mass = massProps.m_volume * density;
    m_inverseMass = 1.0f / mass;
    hkSimdFloat32 massFactor = hkSimdFloat32::fromFloat(mass);
    massFactor.div(hkSimdFloat32::fromFloat(massProps.m_mass));
    m_massFactor = massFactor.getReal();
    massProps.m_inertiaTensor.mul(massFactor);
    setOrientationAndInertiaLocal(firstOrientation, massProps.m_inertiaTensor);
    m_centerOfMassWorld.setTransformedPos(refTransform, massProps.m_centerOfMass);
}
}   // namespace ns_hknpMotionCinfo_initializeWithDensity
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141723070  Havok/physics/physics/dynamics/motion/hknpMotionCinfo.cpp:197
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMotionCinfo_initializeAsKeyFramed {
// The Havok vector constant table used by this physics unit.
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

struct hkMassProperties {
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

struct hkDiagonalizedMassProperties {
    hkReal m_volume;
    hkReal m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertia;
    hkQuaternionf m_majorAxisSpace;

    void unpack(hkMassProperties* properties) const;
};

struct hkCompressedMassProperties {
    hkInt16 m_centerOfMass[4];
    hkInt16 m_inertia[4];
    hkUint16 m_majorAxisSpace[4];
    hkReal m_volume;
    hkReal m_mass;

    void unpack(hkMassProperties& properties) const;
};

struct hknpShapeMassProperties : hkReferencedObject {
    hkCompressedMassProperties m_massProperties;
};

class hkRefCountedProperties {
public:
    hkReferencedObject* accessProperty(hkUint16 key) const;
};

namespace hknpShapeType {
enum Enum : int;
}
class hknpShapeSignals;
class hkcdGsk {
public:
    struct Cache;
};
template <typename T>
class hkBlockStream {
public:
    class Writer;
};
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
class hknpCollisionQueryCollector;

class hknpShape : public hkReferencedObject {
public:
    enum PropertyKey { MASS_PROPERTIES = 0xf100 };

    struct MassConfig {
        enum Quality { QUALITY_LOW };

        Quality m_quality;
        hkReal m_inertiaFactor;
        hkReal m_massOrNegativeDensity;

        MassConfig()
        {
            m_massOrNegativeDensity = -1.0f;
            m_inertiaFactor = 1.5f;
            m_quality = QUALITY_LOW;
        }
    };
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int face, hkVector4f& plane, int& minAngle) const;
    virtual int getFaceVertices(int face, hkVector4f& plane, hkcdVertex* vertices) const;
    virtual int getSupportingFace(const hkVector4f& point, const hkVector4f& direction, const hkcdGsk::Cache* cache,
                                  bool useB, hkUint32 key, hkVector4f& plane, int& minAngle) const;
    virtual hkReal calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contacts) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& body, hkReal maxDistance, int vertexOffset,
                                          hkBlockStream<SdfContactPoint>::Writer& contacts) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32* keys, int capacity, hkUint32 previousKey, const GetShapeKeysConfig& config) const;
    virtual int getLeafShapes(const hkUint64* keys, int numKeys, hknpShapeCollector* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* context, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& shapeInfo,
                             hknpCollisionQueryCollector* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& shapeInfo,
                                hknpCollisionQueryCollector* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryInfo, const hknpQueryFilterData& filterData,
                               const hknpShapeQueryInfo& shapeInfo, hknpCollisionQueryCollector* collector,
                               hkAabb* aabb) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryInfo, const hknpQueryFilterData& filterData,
                               const hknpShapeQueryInfo& shapeInfo, hkArray<hkUint32>* keys,
                               hkAabb* aabb) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo& solverInfo, const hknpCdBody& body, int lod) const;
    virtual void buildMassProperties(const MassConfig& config, hkDiagonalizedMassProperties& properties) const;

    hkUint8 m_shapeData[0x10];
    hkRefCountedProperties* m_properties;
};

struct hkMassElement {
    hkMassProperties m_properties;
    hkTransformf m_transform;

    hkMassElement() { m_transform.setIdentity(); }
};

class hkInertiaTensorComputer {
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& properties);
};

struct hknpBodyCinfo {
    const hknpShape* m_shape;
    hkUint8 m_bodyData[0x28];
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkUint8 m_bodyOptions[0x10];
};

struct hknpMotionPropertiesId : hkHandle<hkUint16, 0xffff, hknpMotionPropertiesId> {
    enum Preset { KEYFRAMED = 2 };

    explicit hknpMotionPropertiesId(int value) { m_value = static_cast<hkUint16>(value); }
};

struct hknpMotionCinfo {
    hknpMotionPropertiesId m_motionPropertiesId;
    hkBool m_enableDeactivation;
    hkReal m_inverseMass;
    hkReal m_massFactor;
    hkReal m_maxLinearAccelerationDistancePerStep;
    hkReal m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;

    void initializeAsKeyFramed(const hknpBodyCinfo* bodyCinfos, int numBodies);
};

static inline const hknpShapeMassProperties* getShapeMassProperties(const hknpShape* shape)
{
    return shape->m_properties
        ? static_cast<const hknpShapeMassProperties*>(shape->m_properties->accessProperty(hknpShape::MASS_PROPERTIES))
        : 0;
}

static_assert(sizeof(hknpBodyCinfo) == 0x60, "hknpBodyCinfo stride");
static_assert(sizeof(hkMassElement) == 0x90, "hkMassElement stride");

// src: shared symbols, 0x141723070
void hknpMotionCinfo::initializeAsKeyFramed(const hknpBodyCinfo* bodyCinfos, int numCinfos)
{
    const hkQuaternionf& orientation = bodyCinfos[0].m_orientation;
    hkTransformf refTransform;
    refTransform.getRotation().set(orientation);
    refTransform.getTranslation().setXYZ_W(bodyCinfos[0].m_position, hkVector4f::getZero());

    hkMassProperties massProps;
    if (numCinfos == 1) {
        const hknpShape* shape = bodyCinfos[0].m_shape;
        if (const hknpShapeMassProperties* stored = getShapeMassProperties(shape)) {
            stored->m_massProperties.unpack(massProps);
        } else {
            const hknpShape::MassConfig config;
            hkDiagonalizedMassProperties diagonalized;
            shape->buildMassProperties(config, diagonalized);
            diagonalized.unpack(&massProps);
        }
    } else {
        hkArray<hkMassElement> elements;
        elements.setSize(numCinfos);
        for (int i = 0; i < numCinfos; ++i) {
            const hknpShape* shape = bodyCinfos[i].m_shape;
            hkMassProperties& elementProperties = elements[i].m_properties;
            if (const hknpShapeMassProperties* stored = getShapeMassProperties(shape)) {
                stored->m_massProperties.unpack(elementProperties);
            } else {
                const hknpShape::MassConfig config;
                hkDiagonalizedMassProperties diagonalized;
                shape->buildMassProperties(config, diagonalized);
                diagonalized.unpack(&elementProperties);
            }
            hkTransformf bodyTransformOther;
            bodyTransformOther.set(bodyCinfos[i].m_orientation, bodyCinfos[i].m_position);
            elements[i].m_transform.setMulMulInverse(bodyTransformOther, refTransform);
        }
        hkInertiaTensorComputer::combineMassProperties(elements, massProps);
    }

    m_centerOfMassWorld.setTransformedPos(refTransform, massProps.m_centerOfMass);
    m_orientation = orientation;
    m_inverseInertiaLocal.setZero();
    m_inverseMass = 0.0f;
    m_motionPropertiesId = hknpMotionPropertiesId(hknpMotionPropertiesId::KEYFRAMED);
}
}   // namespace ns_hknpMotionCinfo_initializeAsKeyFramed
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141723660  Havok/physics/physics/dynamics/motion/hknpMotionCinfo.cpp:33
#pragma push_macro("g_vectorfConstants")
namespace ns_getCombinedMassProperties {
#define g_vectorfConstants g_vectorfConstants_2

struct hkMassProperties
{
    hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }

    hkReal m_volume;
    hkReal m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassElement()
    {
        m_transform.setIdentity();
    }

    hkMassProperties m_properties;
    hkTransformf m_transform;
};

struct hkDiagonalizedMassProperties
{
    void unpack(hkMassProperties* propertiesOut) const;

    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
    hkReal m_volume;
    hkReal m_mass;
};

struct hkCompressedMassProperties
{
    void unpack(hkMassProperties& propertiesOut) const;

    hkInt16 m_centerOfMass[4];
    hkInt16 m_inertiaTensor[4];
    hkInt16 m_majorAxisSpace[4];
    hkReal m_volume;
    hkReal m_mass;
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

struct hkcdGsk
{
    struct Cache;
};
template <typename T>
class hkBlockStream
{
public:
    class Writer;
};
struct hkGeometry;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
class hknpCollisionQueryCollector;

namespace hknpShapeType
{
enum Enum : int;
}

// src: PC_PDB_2019 0x1414d9650 (shape mass interface and adjacent virtuals)
class hknpShape : public hkReferencedObject
{
public:
    struct MassConfig
    {
        enum Quality
        {
            QUALITY_LOW
        };

        Quality m_quality;
        hkReal m_inertiaFactor;
        hkReal m_massOrDensity;
    };

    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual class hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertexOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int face, hkVector4f& planeOut, int& vertexCountOut) const;
    virtual int getFaceVertices(int face, hkVector4f& planeOut, hkcdVertex* verticesOut) const;
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& position, const hkcdGsk::Cache* cache,
                                  bool useCache, hkUint32 previousFace, hkVector4f& planeOut, int& vertexCountOut) const;
    virtual hkReal calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contactsOut) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& body, hkReal maxDistance, int vertexOffset,
                                          hkBlockStream<SdfContactPoint>::Writer& contactsOut) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32* keys, int count, hkUint32 previousKey, const GetShapeKeysConfig& config) const;
    virtual int getLeafShapes(const hkUint32* keys, int count, hknpShapeCollector* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* context, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& targetShape,
                             hknpCollisionQueryCollector* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& targetShape,
                                hknpCollisionQueryCollector* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShape, const hknpQueryFilterData& filterData,
                               const hknpShapeQueryInfo& targetShape, hkArray<hkUint32>* keysOut, hkAabb* aabbOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShape, const hknpQueryFilterData& filterData,
                               const hknpShapeQueryInfo& targetShape, hknpCollisionQueryCollector* collector,
                               hkAabb* aabbOut) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo& solverInfo, const hknpCdBody& body, int level) const;
    virtual void buildMassProperties(const MassConfig& config, hkDiagonalizedMassProperties& propertiesOut) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    const hkRefCountedProperties* m_properties;
};

// src: reasoned field layout for the body creation parameters
struct hknpBodyCinfo
{
    hkRefPtr<const hknpShape> m_shape;
    hkUint32 m_motionId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint32 m_collisionFilterInfo;
    hkUint32 m_flags;
    const char* m_name;
    hkUlong m_userData;
    hkReal m_collisionLookAheadDistance;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkVector4f m_centerOfMass;
};

class hkInertiaTensorComputer
{
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& propertiesOut);
};

namespace
{
// src: PC_PDB_2019 0x141723660
void getCombinedMassProperties(const hknpBodyCinfo* bodyInfos, int numCinfos, const hkTransformf& refTransform,
                               hkMassProperties& massPropertiesOut)
{
    hkArray<hkMassElement> massElements;
    massElements.setSize(numCinfos);

    for (int i = 0; i < numCinfos; ++i)
    {
        const hknpShape* shape = bodyInfos[i].m_shape;
        hkMassElement& element = massElements[i];
        const hkUint16 massPropertiesKey = 0xf100;
        const hknpShapeMassProperties* shapeMassProperties = shape->m_properties
            ? static_cast<const hknpShapeMassProperties*>(shape->m_properties->accessProperty(massPropertiesKey))
            : 0;

        if (shapeMassProperties)
        {
            shapeMassProperties->m_massProperties.unpack(element.m_properties);
        }
        else
        {
            hkDiagonalizedMassProperties properties;
            hknpShape::MassConfig config;
            config.m_quality = hknpShape::MassConfig::QUALITY_LOW;
            config.m_massOrDensity = -1.0f;
            config.m_inertiaFactor = 1.5f;
            shape->buildMassProperties(config, properties);
            properties.unpack(&element.m_properties);
        }

        hkTransformf bodyTransform;
        bodyTransform.setRotation(bodyInfos[i].m_orientation);
        bodyTransform.setTranslation(bodyInfos[i].m_position);
        massElements[i].m_transform.setMulMulInverse(bodyTransform, refTransform);
    }

    hkInertiaTensorComputer::combineMassProperties(massElements, massPropertiesOut);
}
}
}   // namespace ns_getCombinedMassProperties
#pragma pop_macro("g_vectorfConstants")
