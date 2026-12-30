// Functions of Havok/physics/physics/collide/shape/hknpShapeUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417ba360  Havok/physics/physics/collide/shape/hknpShapeUtil.cpp:321
namespace ns_hknpShapeUtil_buildQuadMassProperties {
struct hkMassProperties {
    hkReal m_volume;            // +0x00
    hkReal m_mass;              // +0x04
    hkVector4f m_centerOfMass;  // +0x10
    hkMatrix3f m_inertiaTensor; // +0x20..+0x4f

    hkMassProperties() : m_volume(0.0f), m_mass(0.0f) {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }
};

struct hkMassElement {
    hkMassProperties m_properties; // +0x00..+0x4f
    hkTransformf m_transform;      // +0x50..+0x8f

    hkMassElement() {
        m_transform.setIdentity();
    }
};

class hkDiagonalizedMassProperties {
public:
    void pack(const hkMassProperties& mp);
};

class hkInertiaTensorComputer {
public:
    static hkResult computeTriangleSurfaceMassProperties(
        const hkVector4f& v0, const hkVector4f& v1, const hkVector4f& v2,
        hkReal mass, hkReal surfaceThickness, hkMassProperties& result);
    static hkResult combineMassProperties(
        const hkArray<hkMassElement>& elements, hkMassProperties& result);
};

hkResult hknpShapeUtil_buildQuadMassProperties(
    void*,
    const hkVector4f* vertices,
    hkReal radius,
    hkDiagonalizedMassProperties* massPropertiesOut)
{
    hkInplaceArray<hkMassElement, 2> massElements(2);
    if (hkInertiaTensorComputer::computeTriangleSurfaceMassProperties(vertices[0], vertices[1], vertices[2], 1.0f, radius, massElements[0].m_properties) == HK_FAILURE) {
        return HK_FAILURE;
    }
    if (hkInertiaTensorComputer::computeTriangleSurfaceMassProperties(vertices[2], vertices[3], vertices[0], 1.0f, radius, massElements[1].m_properties) == HK_FAILURE) {
        return HK_FAILURE;
    }
    hkMassProperties mp;
    hkInertiaTensorComputer::combineMassProperties(massElements, mp);
    massPropertiesOut->pack(mp);
    if (mp.m_volume == 0.0f) {
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}
}   // namespace ns_hknpShapeUtil_buildQuadMassProperties

// @f4 0x1417ba540  Havok/physics/physics/collide/shape/hknpShapeUtil.cpp:354
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpShapeUtil_buildPolygonMassProperties {
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkMassProperties
{
    hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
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
    float m_volume;
    float m_mass;
    unsigned char m_padding[8];
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;

    void pack(const hkMassProperties& properties);
    void unpack(hkMassProperties* properties) const;
};

struct hkMassElement
{
    hkMassElement() { m_transform.setIdentity(); }

    hkMassProperties m_properties;
    hkTransformf m_transform;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->clear();
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

private:
    T* m_localMemory;
    int m_initialCapacity;
};

class hkInertiaTensorComputer
{
public:
    static hkResult computeTriangleSurfaceMassProperties(const hkVector4f& a, const hkVector4f& b,
                                                         const hkVector4f& c, float mass, float thickness,
                                                         hkMassProperties& properties);
    static hkResult combineMassProperties(const hkArray<hkMassElement>& massElements, hkMassProperties& properties);
};

class hknpShape
{
public:
    struct MassConfig
    {
        enum Quality : int
        {
            QUALITY_LOW = 0,
            QUALITY_MEDIUM = 1,
            QUALITY_HIGH = 2
        };

        MassConfig()
        {
            m_massOrNegativeDensity = -1.0f;
            m_inertiaFactor = 1.5f;
            m_quality = QUALITY_HIGH;
        }

        static inline MassConfig fromMass(float mass, float inertiaFactor = 1.0f, Quality quality = QUALITY_HIGH)
        {
            return MassConfig(mass, inertiaFactor, quality);
        }

        static inline MassConfig fromDensity(float density, float inertiaFactor = 1.0f, Quality quality = QUALITY_HIGH)
        {
            return MassConfig(-density, inertiaFactor, quality);
        }

        inline float getMassOrNegativeDensity() const { return m_massOrNegativeDensity; }
        inline float getInertiaFactor() const { return m_inertiaFactor; }

        inline float calcMassFromVolume(float volume) const
        {
            float m = m_massOrNegativeDensity;
            if (m < 0.0f)
            {
                m = -(m * volume);
            }
            return m;
        }

        Quality m_quality;
        float m_inertiaFactor;
        float m_massOrNegativeDensity;

    protected:
        MassConfig(float massOrNegativeDensity, float inertiaFactor, Quality quality)
        {
            m_massOrNegativeDensity = massOrNegativeDensity;
            m_inertiaFactor = inertiaFactor;
            m_quality = quality;
        }
    };
};

class hknpShapeUtil
{
public:
    static hkResult buildPolygonMassProperties(const hknpShape::MassConfig& massConfig,
                                               const hkVector4f* vertices, int numVertices, float radius,
                                               hkDiagonalizedMassProperties& massPropertiesOut);
};

// src: PC_PDB_2019 0x1417ba540
hkResult hknpShapeUtil::buildPolygonMassProperties(const hknpShape::MassConfig& massConfig,
                                                   const hkVector4f* vertices, int numVertices, float radius,
                                                   hkDiagonalizedMassProperties& massPropertiesOut)
{
    hkVector4f vertexSum = vertices[0];
    for (int i = 1; i < numVertices; ++i)
    {
        vertexSum.add(vertices[i]);
    }
    const float invNumVertices = 1.0f / static_cast<float>(numVertices);
    vertexSum.mul(hkSimdFloat32::fromFloat(invNumVertices));

    hkLocalArray<hkMassElement> massElements(numVertices);
    massElements.setSize(numVertices);
    const float thickness = radius > 0.0001f ? radius : 0.0001f;

    // Distribute a fixed mass evenly across the triangle fan; negative values encode uniform density.
    hknpShape::MassConfig triangleMassConfig;
    const float mass = massConfig.getMassOrNegativeDensity();
    if (mass >= 0.0f)
    {
        triangleMassConfig = hknpShape::MassConfig::fromMass(mass * invNumVertices, massConfig.m_inertiaFactor,
                                                             massConfig.m_quality);
    }
    else
    {
        triangleMassConfig = hknpShape::MassConfig::fromDensity(-mass, massConfig.m_inertiaFactor,
                                                                massConfig.m_quality);
    }

    struct
    {
        hkVector4f center;
        hkVector4f a;
        hkVector4f b;
    } triangleVertices;
    triangleVertices.center = vertexSum;

    for (int i = 0; i < numVertices; ++i)
    {
        triangleVertices.a = vertices[i];
        triangleVertices.b = vertices[(i + 1) % numVertices];
        hkMassProperties& surface = massElements[i].m_properties;
        const hkResult result = hkInertiaTensorComputer::computeTriangleSurfaceMassProperties(
            triangleVertices.center, triangleVertices.a, triangleVertices.b, 1.0f, thickness, surface);
        if (result == HK_FAILURE || surface.m_volume == 0.0f)
        {
            return HK_FAILURE;
        }

        hkDiagonalizedMassProperties triangleMassProperties;
        triangleMassProperties.pack(surface);
        const float mass = triangleMassConfig.calcMassFromVolume(triangleMassProperties.m_volume);
        hkSimdFloat32 inertiaScale;
        inertiaScale.setFromFloat(triangleMassConfig.getInertiaFactor() * mass);
        triangleMassProperties.m_mass = mass;
        triangleMassProperties.m_inertiaTensor.mul(inertiaScale);
        triangleMassProperties.unpack(&surface);
    }

    hkMassProperties combinedMassProperties;
    const hkResult result = hkInertiaTensorComputer::combineMassProperties(massElements, combinedMassProperties);
    if (result == HK_FAILURE || combinedMassProperties.m_volume == 0.0f)
    {
        return HK_FAILURE;
    }
    massPropertiesOut.pack(combinedMassProperties);
    return HK_SUCCESS;
}
}   // namespace ns_hknpShapeUtil_buildPolygonMassProperties
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
