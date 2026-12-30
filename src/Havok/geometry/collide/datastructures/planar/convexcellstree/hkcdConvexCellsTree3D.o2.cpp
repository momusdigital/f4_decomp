// Functions of Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdConvexCellsTree3D
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdConvexCellsTree3D[16 * 4];

// @f4 0x141fdc600  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D.inl:35
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkVector4Comparison_maskToFirstIndex")


#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdConvexCellsTree3D
#define hkVector4Comparison_maskToFirstIndex hkVector4Comparison_maskToFirstIndex_2
#undef hkVector4Comparison_maskToFirstIndex

using hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG;
using hkcdPlanarGeometryPrimitives::PLANE_ID_MASK;
using hkcdPlanarGeometryPrimitives::Plane;
using hkcdPlanarGeometryPrimitives::PlaneId;

class hkcdConvexCellsCollection;


class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    __forceinline void getPlane(PlaneId planeId, Plane& planeOut) const
    {
        const int id = planeId.value();
        const Plane& plane = m_planes[id & ~FLIPPED_PLANE_FLAG];
        if (id & FLIPPED_PLANE_FLAG) {
            planeOut.setOpposite(plane);
        } else {
            planeOut = plane;
        }
    }

private:
    hkVector4f m_offsetAndScale;
    hkArray<Plane> m_planes;
};

class hkcdPlanarGeometryPolygonCollection : public hkReferencedObject
{
public:
    struct PolygonIdDiscriminant {};
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    __forceinline const hkUint32* getPolygonWords(PolygonId polygonId) const
    {
        return &m_storage[static_cast<int>(polygonId.value())];
    }

    static __forceinline PlaneId getBoundaryPlaneId(const hkUint32* polygon, int boundaryIndex)
    {
        enum { POLYGON_HEADER_WORDS = 4, BOUNDARY_WORDS = 2 };
        return PlaneId(polygon[POLYGON_HEADER_WORDS + BOUNDARY_WORDS * boundaryIndex] & PLANE_ID_MASK);
    }

private:
    hkArray<hkUint32> m_storage;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    __forceinline void getPlane(PlaneId planeId, Plane& planeOut) const
    {
        m_planes->getPlane(planeId, planeOut);
    }

    __forceinline const hkcdPlanarGeometryPolygonCollection& getPolygons() const { return *m_polygons; }

private:
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polygons;
};

class hkcdConvexCellsTree3D : public hkcdPlanarEntity
{
public:
    void createSplittingPolygon(PlaneId planeId, PlaneId* boundaryPlaneIdsOut) const;

private:
    hkRefPtr<hkcdConvexCellsCollection> m_cells;
    hkRefPtr<hkcdPlanarGeometry> m_mesh;
    hkcdPlanarGeometryPolygonCollection::PolygonId m_boundaryPolygons[6];
    bool m_buildConnectivity;
};

// src: PC_PDB_2019 0x141fdc600
void hkcdConvexCellsTree3D::createSplittingPolygon(PlaneId splitPlaneId, PlaneId* boundsOut) const
{
    Plane plane;
    m_mesh->getPlane(splitPlaneId, plane);

    hkInt64Vector4 normal;
    plane.getExactNormal(normal);
    const hkVector4fComparison negative = normal.lessZero();
    hkInt64Vector4 absN;
    absN.setFlipSign(normal, negative);
    const int axis = absN.getIndexOfMaxComponent<3>();
    const int face = (2 * axis) | ((negative.getMask() >> axis) & 1);
    const hkcdPlanarGeometryPolygonCollection::PolygonId polygonId = m_boundaryPolygons[face];

    const hkcdPlanarGeometryPolygonCollection& polygons = m_mesh->getPolygons();
    const hkUint32* polygon = polygons.getPolygonWords(polygonId);
    for (int i = 0; i < 4; ++i) {
        boundsOut[i] = hkcdPlanarGeometryPolygonCollection::getBoundaryPlaneId(polygon, i);
    }
}
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkVector4Comparison_maskToFirstIndex")
