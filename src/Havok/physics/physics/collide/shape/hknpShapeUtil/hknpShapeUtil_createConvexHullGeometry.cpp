#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkRefCountedProperties.h"

class hkcdVertex : public hkVector4f {};
class hknpShapeSignals;
struct hknpShapeType { enum Enum : int; };
struct hknpCollisionDispatchType { enum Enum : unsigned char; };

class hknpShape : public hkReferencedObject
{
public:
    enum ConvexRadiusDisplayMode
    {
        CONVEX_RADIUS_DISPLAY_NONE,
        CONVEX_RADIUS_DISPLAY_PLANAR,
        CONVEX_RADIUS_DISPLAY_ROUNDED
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
    virtual void getFaceInfo(int face, hkVector4f& plane, int& minHalfAngle) const;
    virtual int getFaceVertices(int face, hkVector4f& plane, hkcdVertex* vertices) const;

    hkReal getConvexRadius() const { return m_convexRadius; }

private:
    enum FlagsEnum : unsigned short;
    hkFlags<FlagsEnum, hkUint16> m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
};

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hkGeometryUtils
{
public:
    static void weldVertices(hkGeometry& geometry, hkReal tolerance);
};

class hkgpConvexHullImpl;
class hkgpConvexHull : public hkReferencedObject
{
public:
    enum Inputs { SOURCE, INTERNAL };

    struct BuildConfig
    {
        BuildConfig();

        hkBool m_allowLowerDimensions;
        hkBool m_alwaysComputeProjectionPlane;
        hkReal m_minCosAngle;
        hkBool m_setSourceIndices;
        hkBool m_buildIndices;
        hkBool m_buildMassProperties;
        hkBool m_sortInputs;
        hkBool m_internalInputs;
        hkBool m_checkForDegeneratedMassProperties;
        hkBool m_ensurePlaneEnclosing;
    };

    hkgpConvexHull();
    virtual ~hkgpConvexHull();
    int buildFromPlanes(const hkVector4f* planes, int numPlanes, const BuildConfig& config = BuildConfig());
    void generateGeometry(Inputs inputs, hkGeometry& geometry, int material, bool planarTwoSided) const;

private:
    hkgpConvexHullImpl* m_impl;
    void* m_userData;
    hkBaseObject* m_userObject;
};

class hknpShapeUtil
{
public:

    static hkResult createConvexHullGeometry(const hknpShape& shape, hknpShape::ConvexRadiusDisplayMode radiusMode,
                                             hkGeometry* geometry, int material);
    static hkResult createConvexHullGeometry(const hkVector4f* vertices, int numVertices, hkReal radius,
                                             hknpShape::ConvexRadiusDisplayMode radiusMode, hkGeometry* geometry,
                                             int material);
};

// The temporary array allocator is shared with the point-based geometry overload.
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

struct GeometryTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
};

template <>
void hkArrayBase<hkVector4f>::_append(hkMemoryAllocator& allocator, const hkVector4f* vertices, int numVertices);

template <>
__forceinline hkGeometry::Triangle& hkArrayBase<hkGeometry::Triangle>::_expandOne(hkMemoryAllocator& allocator)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(allocator, this, sizeof(hkGeometry::Triangle));
    }
    return m_data[m_size++];
}

// src: Havok symbol map
hkResult hknpShapeUtil::createConvexHullGeometry(const hknpShape& shape, hknpShape::ConvexRadiusDisplayMode radiusMode,
                                                hkGeometry* geometryInOut, int material)
{
    const int numFaces = shape.getNumberOfFaces();
    if (numFaces && (0.0f == shape.getConvexRadius() || radiusMode == hknpShape::CONVEX_RADIUS_DISPLAY_NONE))
    {
        for (int face = 0; face < numFaces; ++face)
        {
            hkVector4f dummyPlane;
            enum { MAX_FACE_VERTICES = 16 };
            hkcdVertex buffer[MAX_FACE_VERTICES];
            const int numFaceVertices = shape.getFaceVertices(face, dummyPlane, buffer);
            const int baseVertex = geometryInOut->m_vertices.getSize();
            geometryInOut->m_vertices.append(buffer, numFaceVertices);
            for (int vertex = 2; vertex < numFaceVertices; ++vertex)
            {
                const int index = baseVertex + vertex;
                hkGeometry::Triangle& triangle = geometryInOut->m_triangles.expandOne();
                triangle.m_c = index;
                triangle.m_a = baseVertex;
                triangle.m_material = material;
                triangle.m_b = index - 1;
            }
            hkGeometryUtils::weldVertices(*geometryInOut, 0.001f);
        }
        return HK_SUCCESS;
    }

    if (numFaces && radiusMode == hknpShape::CONVEX_RADIUS_DISPLAY_PLANAR)
    {
        hkArray<hkVector4f, GeometryTempAllocator> planes(numFaces);
        for (int face = 0; face < numFaces; ++face)
        {
            hkVector4f& dummyPlane = planes[face];
            int minHalfAngle;
            shape.getFaceInfo(face, dummyPlane, minHalfAngle);
            dummyPlane(3) -= shape.getConvexRadius();
        }

        hkgpConvexHull hull;
        hkgpConvexHull::BuildConfig config;
        config.m_allowLowerDimensions = true;
        if (hull.buildFromPlanes(planes.begin(), numFaces) != -1)
        {
            hull.generateGeometry(hkgpConvexHull::SOURCE, *geometryInOut, material, true);
            return HK_SUCCESS;
        }
    }

    const int numVertices = shape.getNumberOfSupportVertices();
    if (numVertices > 0)
    {
        hkArray<hkcdVertex, GeometryTempAllocator> supportVertices;
        supportVertices.setSize(numVertices);
        const hkcdVertex* vertices = shape.getSupportVertices(supportVertices.begin(), numVertices);
        return createConvexHullGeometry(vertices, numVertices, shape.getConvexRadius(), radiusMode, geometryInOut, material);
    }
    return HK_FAILURE;
}
