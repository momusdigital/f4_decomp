// Functions of Havok/physics/physics/collide/shape/convex/sphere/hknpSphereShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkGeometry.h"
#include "types/hknpShapeKeyMask.h"

// @f4 0x141578420  Havok/physics/physics/collide/shape/convex/sphere/hknpSphereShape.cpp:59
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShapeProperties;
class hkgpConvexHullImpl;

// src: RTTI and inferred shape layout
class hknpShape : public hkReferencedObject
{
public:
    enum ConvexRadiusDisplayMode : int;

    // src: PC_PDB_2019 0x141578420
    struct BuildSurfaceGeometryConfig
    {
        ConvexRadiusDisplayMode m_radiusMode;
        hkBool m_storeShapeKeyInTriangleMaterial;
        hknpShapeKeyMask* m_shapeKeyMask;
        int m_levelOfDetail;
    };

protected:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hknpShapeProperties* m_properties;
};

// src: inferred relative array layout
struct ShapeVertexArray
{
    hkUint16 m_size;
    hkUint16 m_offset;

    const hkVector4f* begin() const
    {
        return hkAddByteOffsetConst(reinterpret_cast<const hkVector4f*>(this), m_offset);
    }
};

// src: RTTI and inferred vertex layout
class hknpConvexShape : public hknpShape
{
protected:
    __declspec(align(16)) ShapeVertexArray m_vertices;
};

// src: RTTI
class hknpSphereShape : public hknpConvexShape
{
public:
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig& config,
                                          hkGeometry* geometryOut) const;
};

// src: inferred vertex stream layout
struct hkStridedVertices
{
    explicit hkStridedVertices(const hkArrayBase<hkVector4f>& vertices)
        : m_vertices(reinterpret_cast<const hkReal*>(vertices.begin())),
          m_numVertices(vertices.getSize()),
          m_striding(sizeof(hkVector4f))
    {
    }

    const hkReal* m_vertices;
    int m_numVertices;
    int m_striding;
};

// src: PC_PDB_2019 0x1418118c0
class hkgpConvexHull
{
public:
    // src: PC_PDB_2019 0x141811850, fields inferred from use
    struct BuildConfig
    {
        BuildConfig();

        hkReal m_minCosAngle;
        hkReal m_vertexTolerance;
        hkReal m_planeTolerance;
        hkBool m_allowLowerDimensions;
        hkBool m_buildIndices;
        hkBool m_buildMassProperties;
        hkBool m_sortInputs;
    };

    // src: inferred source vertex selection
    enum Inputs
    {
        SOURCE_VERTICES
    };

    hkgpConvexHull();
    virtual ~hkgpConvexHull();
    int build(const hkStridedVertices& vertices, const BuildConfig& config);
    void generateGeometry(Inputs inputs, hkGeometry& geometry, int, bool) const;

private:
    BuildConfig m_config;
    hkgpConvexHullImpl* m_impl;
    void* m_userObject;
    void (*m_deleteUserObject)(void*);
};

// src: PC_PDB_2019 0x141805b00
class hkGeometryProcessing
{
public:
    static void octahedronToNormal(const hkVector4f& uv, hkVector4f& normal);
};

// src: PC_PDB_2019 0x141578420
hkResult hknpSphereShape::buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig& config,
                                               hkGeometry* geometryOut) const
{
    const hkVector4f* center = m_vertices.begin();
    hkVector4f radius;
    radius.setAll(m_convexRadius);
    const int resolution = 16;
    hkArray<hkVector4f> vertices;
    vertices.reserveExactly(resolution * resolution);

    const float step = 1.0f / (resolution - 1);
    int u = 0;
    do
    {
        hkVector4f uv;
        int v = 0;
        uv.setZero();
        uv(0) = static_cast<float>(u) * step;

        do
        {
            hkVector4f n;
            uv(1) = static_cast<float>(v) * step;
            hkGeometryProcessing::octahedronToNormal(uv, n);
            n.mul(radius);
            n.add(*center);
            vertices.pushBackUnchecked(n);
        } while (++v < resolution);
    } while (++u < resolution);

    hkgpConvexHull hull;
    if (hull.build(hkStridedVertices(vertices), hkgpConvexHull::BuildConfig()) == 3)
    {
        hull.generateGeometry(hkgpConvexHull::SOURCE_VERTICES, *geometryOut, -1, true);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
