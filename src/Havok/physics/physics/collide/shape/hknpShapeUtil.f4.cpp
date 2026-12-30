// Functions of Havok/physics/physics/collide/shape/hknpShapeUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkStridedVertices.h"
#include "types/hkGeometry.h"

// @f4 0x1417baa50  Havok/physics/physics/collide/shape/hknpShapeUtil.cpp:427
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpShapeUtil_buildHullMassProperties {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        BuildConfig();

        hkBool m_allowLowerDimensions;

    private:
        hkBool m_sourceIndexOption;
        hkReal m_planeAngleTolerance;
        hkBool m_planeOption;
        hkBool m_buildIndices;

    public:
        hkBool m_buildMassProperties;

    private:
        hkBool m_otherOptions[4];
    };

    struct AbsoluteScaleConfig
    {
        AbsoluteScaleConfig();

    private:
        int m_method;
        hkReal m_tolerance;
        hkReal m_minimumScale;
    };

    hkgpConvexHull();
    virtual ~hkgpConvexHull();

    int build(const hkVector4f* vertices, int numVertices, const BuildConfig& config);
    hkReal absoluteScale(hkReal offset, const AbsoluteScaleConfig& config);
    hkBool hasValidMassProperties() const;
    void getLocalInertia(hkTransformf& transform, hkVector4f& diagonal) const;
    hkSimdFloat32 getVolume() const;

private:
    hkgpConvexHullImpl* m_impl;
    void* m_userData;
    hkBaseObject* m_userObject;
};

class hknpShape
{
public:
    struct MassConfig
    {
        int m_quality;
        hkReal m_inertiaFactor;
        hkReal m_massOrNegativeDensity;

        hkReal calcMassFromVolume(hkReal volume) const
        {
            return m_massOrNegativeDensity >= 0.0f ? m_massOrNegativeDensity : -(m_massOrNegativeDensity * volume);
        }
    };
};

struct hkDiagonalizedMassProperties
{
    hkReal m_volume;
    hkReal m_mass;
    unsigned char m_padding[8];
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};

class hknpShapeUtil
{
public:
    static hkResult buildSphereMassProperties(const hknpShape::MassConfig&, const hkVector4f&, hkReal,
                                             hkDiagonalizedMassProperties&);
    static hkResult buildCapsuleMassProperties(const hknpShape::MassConfig&, const hkVector4f&, const hkVector4f&,
                                              hkReal, hkDiagonalizedMassProperties&);
    static hkResult buildTriangleMassProperties(const hknpShape::MassConfig&, const hkVector4f*, hkReal,
                                               hkDiagonalizedMassProperties&);
    static hkResult buildQuadMassProperties(const hknpShape::MassConfig&, const hkVector4f*, hkReal,
                                           hkDiagonalizedMassProperties&);
    static hkResult buildPolygonMassProperties(const hknpShape::MassConfig&, const hkVector4f*, int, hkReal,
                                              hkDiagonalizedMassProperties&);
    static hkResult buildHullMassProperties(const hknpShape::MassConfig&, const hkVector4f*, int, hkReal,
                                           hkDiagonalizedMassProperties&);
};

// src: shared symbol map, 0x1417baa50
hkResult hknpShapeUtil::buildHullMassProperties(const hknpShape::MassConfig& massConfig, const hkVector4f* vertices,
                                               int numVertices, hkReal radius,
                                               hkDiagonalizedMassProperties& massPropertiesOut)
{
    switch (numVertices) {
    case 1:
        return buildSphereMassProperties(massConfig, vertices[0], radius, massPropertiesOut);
    case 2:
        return buildCapsuleMassProperties(massConfig, vertices[0], vertices[1], radius, massPropertiesOut);
    case 3:
        return buildTriangleMassProperties(massConfig, vertices, radius, massPropertiesOut);
    }

    hkgpConvexHull hull;
    hkgpConvexHull::BuildConfig hullBuildConfig;
    hullBuildConfig.m_allowLowerDimensions = true;
    hullBuildConfig.m_buildMassProperties = true;

    switch (hull.build(vertices, numVertices, hullBuildConfig)) {
    case 0:
        return buildSphereMassProperties(massConfig, vertices[0], radius, massPropertiesOut);

    case 1: {
        hkAabb aabb;
        aabb.setEmpty();
        for (int vertex = 0; vertex < numVertices; ++vertex) {
            aabb.includePoint(vertices[vertex]);
        }
        return buildCapsuleMassProperties(massConfig, aabb.m_max, aabb.m_min, radius, massPropertiesOut);
    }

    case 2:
        if (numVertices == 4) {
            return buildQuadMassProperties(massConfig, vertices, radius, massPropertiesOut);
        }
        return buildPolygonMassProperties(massConfig, vertices, numVertices, radius, massPropertiesOut);

    case 3: {
        if (radius > 0.0f) {
            hull.absoluteScale(radius, hkgpConvexHull::AbsoluteScaleConfig());
        }
        if (hull.hasValidMassProperties()) {
            hkDiagonalizedMassProperties massProperties;
            hkTransformf xform;
            hull.getLocalInertia(xform, massProperties.m_inertiaTensor);
            massProperties.m_centerOfMass = xform.getTranslation();
            massProperties.m_majorAxisSpace.set(xform.getRotation());
            massProperties.m_volume = hull.getVolume().getReal();
            massProperties.m_mass = massConfig.calcMassFromVolume(massProperties.m_volume);
            hkSimdFloat32 inertiaScale;
            inertiaScale.setFromFloat(massProperties.m_mass * massConfig.m_inertiaFactor);
            massProperties.m_inertiaTensor.mul(inertiaScale);
            massPropertiesOut = massProperties;
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    default:
        return HK_FAILURE;
    }
}
}   // namespace ns_hknpShapeUtil_buildHullMassProperties
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1417bb1e0  Havok/physics/physics/collide/shape/hknpShapeUtil.cpp:598
namespace ns_hknpShapeUtil_createConvexHullGeometry_hkVector4f {

class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        BuildConfig();

        hkBool m_allowLowerDimensions;
        hkUint8 m_inputOptions[3];
        hkReal m_planeMergeCosine;
        hkUint8 m_outputOptions[7];
    };

    enum Inputs
    {
        SOURCE_VERTICES = 0
    };

    hkgpConvexHull();
    virtual ~hkgpConvexHull();

    int build(const hkStridedVertices& vertices, const BuildConfig& config);
    hkBool expandByPlanarMargin(hkReal margin);
    void generateGeometry(Inputs inputs, hkGeometry& geometry, int material, bool append) const;

private:
    hkgpConvexHullImpl* m_impl;
    void* m_auxiliaryData;
    void* m_userObject;
};

class hknpShape
{
public:
    enum ConvexRadiusDisplayMode
    {
        CONVEX_RADIUS_DISPLAY_NONE,
        CONVEX_RADIUS_DISPLAY_PLANAR,
        CONVEX_RADIUS_DISPLAY_ROUNDED
    };
};

class hknpShapeUtil
{
public:
    static hkResult createConvexHullGeometry(const hkVector4f* vertices, int numVertices, hkReal convexRadius,
                                              hknpShape::ConvexRadiusDisplayMode displayMode, hkGeometry* geometry,
                                              int material);
};

struct ShapeDisplayData
{
    hkUint8 m_triangleTemplate[0x100];
    hkArrayBase<hkVector4f> m_sphereDirections;
};

extern "C" const ShapeDisplayData* hkSingleton_hknpGlobals_s_instance;

// src: PC_PDB_2019 0x1417bb1e0
hkResult hknpShapeUtil::createConvexHullGeometry(const hkVector4f* vertices, int numVertices, hkReal convexRadius,
                                                hknpShape::ConvexRadiusDisplayMode radiusMode, hkGeometry* geometryInOut,
                                                int material)
{
    hkArray<hkVector4f, hkContainerTempAllocator> expandedVertices;
    if (radiusMode == hknpShape::CONVEX_RADIUS_DISPLAY_ROUNDED && convexRadius > 0.0f) {
        const hkArrayBase<hkVector4f>& directions = hkSingleton_hknpGlobals_s_instance->m_sphereDirections;
        const int numDirections = directions.getSize();
        expandedVertices.reserve(numVertices * numDirections);

        hkVector4f radius;
        radius.setAll(hkSimdFloat32::fromFloat(convexRadius));
        for (int vertexIndex = 0; vertexIndex < numVertices; ++vertexIndex) {
            // The expanded vertices are stored separately from both input arrays.
            hkVector4f* __restrict expanded = expandedVertices.expandBy(numDirections);
            const hkVector4f& vertex = vertices[vertexIndex];
            for (int directionIndex = 0; directionIndex < numDirections; ++directionIndex) {
                expanded[directionIndex].setAddMul(vertex, directions[directionIndex], radius);
            }
        }
    } else {
        expandedVertices.setDataUserFree(const_cast<hkVector4f*>(vertices), numVertices, numVertices);
    }

    hkgpConvexHull hull;
    hkgpConvexHull::BuildConfig config;
    config.m_allowLowerDimensions = true;

    const hkStridedVertices input = {
        reinterpret_cast<const hkReal*>(expandedVertices.begin()), expandedVertices.getSize(), sizeof(hkVector4f)
    };
    if (hull.build(input, config) == -1) {
        return HK_FAILURE;
    }

    if (radiusMode == hknpShape::CONVEX_RADIUS_DISPLAY_PLANAR && convexRadius > 0.0f) {
        hull.expandByPlanarMargin(convexRadius);
    }
    hull.generateGeometry(hkgpConvexHull::SOURCE_VERTICES, *geometryInOut, material, true);
    return HK_SUCCESS;
}
}   // namespace ns_hknpShapeUtil_createConvexHullGeometry_hkVector4f

// @f4 0x1417bdd30  Havok/physics/physics/collide/shape/hknpShapeUtil.cpp:49
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_buildShapeDisplayGeometriesRecursive {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkSphere
{
public:
    hkSphere(hkVector4fParameter pos, hkReal radius)
    {
        m_pos = pos;
        m_pos(3) = radius;
    }
    const hkVector4& getPosition() const { return m_pos; }
    void setPosition(hkVector4fParameter pos) { m_pos.setXYZ(pos); }
    hkReal getRadius() const { return m_pos(3); }
    void setRadius(hkReal r) { m_pos(3) = r; }

    hkVector4 m_pos;                         // 0x00
};

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;                             // 0x00
        int m_b;                             // 0x04
        int m_c;                             // 0x08
        int m_material;                      // 0x0c
    };

    hkGeometry() {}

    hkArray<hkVector4> m_vertices;           // 0x10
    hkArray<Triangle> m_triangles;           // 0x20
};

class hkDisplayGeometry : public hkReferencedObject
{
public:
    virtual ~hkDisplayGeometry();
    virtual void buildGeometry();
    virtual void getWireframeGeometry(hkArrayBase<hkVector4>& lines, hkMemoryAllocator& a);

    void setTransform(const hkTransform& transform) { m_transform = transform; }

    int m_type;                              // 0x10
    hkTransform m_transform;                 // 0x20
    hkGeometry* m_geometry;                  // 0x60
};

class hkDisplaySphere : public hkDisplayGeometry
{
public:
    hkDisplaySphere(const hkSphere& sphere, int xRes);

    hkSphere m_sphere;                       // 0x70
    int m_xRes;                              // 0x80
    int m_yRes;                              // 0x84
};

class hkDisplayCapsule : public hkDisplayGeometry
{
public:
    hkDisplayCapsule(const hkVector4& top, const hkVector4& bottom, hkReal radius, int numSides = 8, int numHeightSegments = 1);

    hkVector4 m_top;                         // 0x70
    hkVector4 m_bottom;                      // 0x80
    hkReal m_radius;                         // 0x90
    int m_numSides;                          // 0x94
    int m_numHeightSegments;                 // 0x98
};

class hkDisplayConvex : public hkDisplayGeometry
{
public:
    hkDisplayConvex(hkGeometry* geom);
};

class hkDisplayAABB : public hkDisplayGeometry
{
public:
    hkDisplayAABB(const hkVector4& min, const hkVector4& max);

    hkVector4 m_minExtent;                   // 0x70
    hkVector4 m_maxExtent;                   // 0x80
};

class hkDisplayWireframe : public hkDisplayGeometry
{
public:
    hkDisplayWireframe();

    hkArray<hkVector4> m_lines;              // 0x70
};

class hknpConvexShape;

class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
public:
    enum ScaleMode
    {
        SCALE_SURFACE,
        SCALE_VERTICES
    };

    enum ConvexRadiusDisplayMode
    {
        CONVEX_RADIUS_DISPLAY_NONE,
        CONVEX_RADIUS_DISPLAY_PLANAR,
        CONVEX_RADIUS_DISPLAY_ROUNDED
    };

    struct BuildSurfaceGeometryConfig
    {
        BuildSurfaceGeometryConfig()
            : m_radiusMode(CONVEX_RADIUS_DISPLAY_NONE), m_storeShapeKeyInTriangleMaterial(false), m_unk08(0), m_unk10(0)
        {
        }

        ConvexRadiusDisplayMode m_radiusMode;     // 0x00
        hkBool m_storeShapeKeyInTriangleMaterial; // 0x04
        void* m_unk08;                            // 0x08
        int m_unk10;                              // 0x10
    };

    virtual int getType() const;
    virtual void calcSize();
    virtual void calcAabb(const hkTransform& transform, hkAabb& aabbOut) const;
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
    virtual void unkc0();
    virtual void unkc8();
    virtual void selectLevelOfDetail();
    virtual void buildMassProperties();
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig& config, hkGeometry* geometryOut) const;

    const hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const hknpConvexShape*>(this) : 0;
    }

    hkUint16 m_flags;                        // 0x10
    hkUint8 m_numShapeKeyBits;               // 0x12
    hkUint8 m_dispatchType;                  // 0x13
    hkReal m_convexRadius;                   // 0x14
    hkUint64 m_userData;                     // 0x18
    hkRefCountedProperties* m_properties;                      // 0x20
    hkUint64 m_unk28;                        // 0x28
};

class hknpConvexShape : public hknpShape
{
public:
    const hkVector4* getVertices() const
    {
        return reinterpret_cast<const hkVector4*>(reinterpret_cast<const hkUint8*>(&m_numVertices) + m_verticesOffset);
    }

    hkUint16 m_numVertices;                  // 0x30
    hkUint16 m_verticesOffset;               // 0x32
};

class hknpSphereShape : public hknpConvexShape
{
};

class hknpCapsuleShape : public hknpConvexShape
{
public:
    hkVector4 unk40;                         // 0x40
    hkVector4 m_a;                         // 0x50
    hkVector4 m_b;                           // 0x60
};

class hknpScaledConvexShapeBase : public hknpShape
{
public:
    hknpScaledConvexShapeBase(const hknpConvexShape* childShape, const hkVector4& scale, hknpShape::ScaleMode mode);

    const hknpConvexShape* m_childShape;     // 0x30
    hkUint64 unk38;                          // 0x38
    hkVector4 m_scale;                       // 0x40
    hkVector4 m_translation;                 // 0x50
};

struct hknpShapeInstance
{
    enum Flags
    {
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    int getFlags() const { return m_transform.getRotation().getColumn<0>().getInt24W(); }
    hkBool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }

    hkTransform m_transform;                 // 0x00
    hkVector4 m_scale;                       // 0x40
    const hknpShape* m_shape;                // 0x50
    hkUint16 m_shapeTag;                     // 0x58
    hkUint16 m_destructionTag;               // 0x5a
    hkUint32 unk5c;                          // 0x5c
    hkUint8 m_isEmpty;                       // 0x60
    hkUint8 unk61;                           // 0x61
    hkUint16 unk62;                          // 0x62
    hkUint32 unk64;                          // 0x64
    hkUint64 unk68;                          // 0x68
    hkUint64 unk70;                          // 0x70
    hkUint64 unk78;                          // 0x78
};

struct hknpShapeInstanceId
{
    explicit hknpShapeInstanceId(int i) : m_value((hkInt16)i) {}
    hkInt16 value() const { return m_value; }
    hkInt16 m_value;
};

struct hknpShapeInstanceArray
{
    struct Iterator
    {
        Iterator(const hknpShapeInstanceArray& a) : m_array(a), m_index(-1) { next(); }

        void next()
        {
            while (++m_index < m_array.m_elements.getSize())
            {
                if (!m_array.m_elements[getIndex().value()].m_isEmpty)
                    return;
            }
            m_index = -1;
        }

        bool isValid() const { return m_index != -1; }
        hknpShapeInstanceId getIndex() const { return hknpShapeInstanceId(m_index); }
        const hknpShapeInstance& getValue() const { return m_array.m_elements[getIndex().value()]; }

        const hknpShapeInstanceArray& m_array;
        int m_index;
    };

    hkArray<hknpShapeInstance> m_elements;   // 0x00
};

class hknpCompoundShape : public hknpShape
{
public:
    hkUint64 unk30;                          // 0x30
    hkUint64 unk38;                          // 0x38
    hkUint64 unk40;                          // 0x40
    hkUint64 unk48;                          // 0x48
    hkUint64 unk50;                          // 0x50
    hkUint64 unk58;                          // 0x58
    hknpShapeInstanceArray m_instances;      // 0x60
};

namespace
{

// src: PC_PDB_2019 0x1417bdd30
void _buildShapeDisplayGeometriesRecursive(const hknpShape* shape, const hkTransform& transform, hkVector4fParameter scale,
                                           hknpShape::ConvexRadiusDisplayMode radiusMode, hkBool flipOrientation,
                                           hkArray<hkDisplayGeometry*>& displayGeometriesOut)
{
    const int type = shape->getType();
    switch (type)
    {
    case 2:
        {
            const hknpSphereShape* sphereShape = static_cast<const hknpSphereShape*>(shape);
            hkSphere sphere(sphereShape->getVertices()[0], sphereShape->m_convexRadius);
            hkVector4 pos;
            pos.setMul(sphere.getPosition(), scale.getComponent<0>());
            sphere.setPosition(pos);
            sphere.setRadius(sphere.getRadius() * scale(0));
            hkDisplaySphere* displaySphere = new hkDisplaySphere(sphere, 2);
            displaySphere->setTransform(transform);
            displayGeometriesOut.pushBack(displaySphere);
        }
        return;

    case 3:
        {
            const hknpCapsuleShape* capsuleShape = static_cast<const hknpCapsuleShape*>(shape);
            hkVector4 a = capsuleShape->m_a;
            hkVector4 b = capsuleShape->m_b;
            a.mul(scale.getComponent<0>());
            b.mul(scale.getComponent<0>());
            hkReal radius = capsuleShape->m_convexRadius * scale(0);
            hkDisplayCapsule* displayCapsule = new hkDisplayCapsule(a, b, radius);
            displayCapsule->setTransform(transform);
            displayGeometriesOut.pushBack(displayCapsule);
        }
        return;

    case 7:
    case 8:
        {
            const hknpCompoundShape* compoundShape = static_cast<const hknpCompoundShape*>(shape);
            for (hknpShapeInstanceArray::Iterator it(compoundShape->m_instances); it.isValid(); it.next())
            {
                const hknpShapeInstance& instance = it.getValue();
                if (instance.isEnabled())
                {
                    hkTransform instanceTransform;
                    instanceTransform.getRotation() = instance.m_transform.getRotation();
                    instanceTransform.getTranslation().setMul(instance.m_transform.getTranslation(), scale);
                    hkTransform newTransform;
                    newTransform.setMul(transform, instanceTransform);

                    hkVector4 newScale;
                    newScale.setMul(instance.m_scale, scale);
                    hkBool flip = (instance.getFlags() & hknpShapeInstance::FLIP_ORIENTATION) != 0;
                    const hknpShape* childShape = instance.m_shape;
                    __declspec(align(16)) hkUint8 scaledShapeBuffer[sizeof(hknpScaledConvexShapeBase)];
                    if (childShape->m_dispatchType == 1 && !newScale.allExactlyEqual<3>(hkVector4::getConstant<HK_QUADREAL_1>()))
                    {
                        hknpShape::ScaleMode mode = (instance.getFlags() & hknpShapeInstance::SCALE_SURFACE) ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES;
                        hknpScaledConvexShapeBase* scaledShape = new (scaledShapeBuffer) hknpScaledConvexShapeBase(childShape->asConvexShape(), newScale, mode);
                        scaledShape->setMemorySizeAndFlags(0);
                        childShape = scaledShape;
                        newScale = hkVector4::getConstant<HK_QUADREAL_1>();
                    }
                    _buildShapeDisplayGeometriesRecursive(childShape, newTransform, newScale, radiusMode, flip, displayGeometriesOut);
                }
            }
        }
        return;

    default:
        if (type == 0xb)
        {
            const hknpScaledConvexShapeBase* scaledShape = static_cast<const hknpScaledConvexShapeBase*>(shape);
            const hknpConvexShape* childShape = scaledShape->m_childShape;
            if (childShape)
            {
                int childType = childShape->getType();
                if (childType == 2 || childType == 3)
                {
                    hkTransform offset;
                    offset.getRotation().setIdentity();
                    offset.getTranslation().setMul(scaledShape->m_translation, scale);
                    hkTransform newTransform;
                    newTransform.setMul(transform, offset);
                    hkVector4 newScale;
                    newScale.setMul(scaledShape->m_scale, scale);
                    _buildShapeDisplayGeometriesRecursive(scaledShape->m_childShape, newTransform, newScale, radiusMode, flipOrientation, displayGeometriesOut);
                    return;
                }
            }
        }

        {
            hkGeometry* geometry = new hkGeometry();
            hknpShape::BuildSurfaceGeometryConfig config;
            config.m_radiusMode = radiusMode;
            if (shape->buildSurfaceGeometry(config, geometry) == HK_SUCCESS)
            {
                if (flipOrientation)
                {
                    const int numTriangles = geometry->m_triangles.getSize();
                    for (int i = 0; i < numTriangles; i++)
                    {
                        int tmp = geometry->m_triangles[i].m_a;
                        geometry->m_triangles[i].m_a = geometry->m_triangles[i].m_b;
                        geometry->m_triangles[i].m_b = tmp;
                    }
                }
                const int numVertices = geometry->m_vertices.getSize();
                for (int i = 0; i < numVertices; i++)
                {
                    hkVector4& v = geometry->m_vertices[i];
                    v.mul(scale);
                }
                hkDisplayConvex* displayConvex = new hkDisplayConvex(geometry);
                displayConvex->setTransform(transform);
                displayGeometriesOut.pushBack(displayConvex);
            }
            else
            {
                delete geometry;
                hkAabb aabb;
                shape->calcAabb(transform, aabb);
                hkDisplayAABB displayAabb(aabb.m_min, aabb.m_max);
                hkDisplayWireframe* wireframe = new hkDisplayWireframe();
                // Q14: called through the base pointer, a virtual call as in the original
                hkDisplayGeometry* aabbGeometry = &displayAabb;
                aabbGeometry->getWireframeGeometry(wireframe->m_lines, hkContainerHeapAllocator::s_alloc);
                displayGeometriesOut.pushBack(wireframe);
            }
        }
        return;
    }
}

}
}   // namespace ns_buildShapeDisplayGeometriesRecursive
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
