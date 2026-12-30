extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdConvexCellsTree2D[16 * 4];

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdConvexCellsTree2D
#define hkVector4Comparison_maskToFirstIndex hkVector4Comparison_maskToFirstIndex_2
#include "hkPlanarPrelude.h"
#undef hkVector4Comparison_maskToFirstIndex

using hkcdPlanarGeometryPrimitives::Plane;
using hkcdPlanarGeometryPrimitives::PlaneId;

namespace hkcdPlanarGeometryPrimitives
{
template <int NumBits>
class Collection : public hkReferencedObject
{
public:
    hkUint32 blockAlloc(hkUint32& numWords);

protected:
    hkArray<hkUint32> m_storage;
};
}

class hkcdPlanarEntityDebugger;

class hkcdPlanarEntity : public hkReferencedObject
{
protected:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    __forceinline void getPlane(PlaneId planeId, Plane& planeOut) const
    {
        using namespace hkcdPlanarGeometryPrimitives;
        const hkLong id = static_cast<int>(planeId.valueUnchecked());
        const Plane& plane = m_planes.begin()[id & ~static_cast<hkLong>(FLIPPED_PLANE_FLAG)];
        if (planeId.valueUnchecked() & FLIPPED_PLANE_FLAG)
        {
            planeOut.setOpposite(plane);
        }
        else
        {
            planeOut = plane;
        }
    }

private:
    hkVector4f m_offsetAndScale;
    hkArray<Plane> m_planes;
};

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant {};
    struct VertexIdDiscriminant {};
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
    typedef hkHandle<hkUint32, 0x1fffffff, VertexIdDiscriminant> VertexId;

    struct Polygon
    {
        enum
        {
            DATA_MASK = 0x1fffffff,
            END_FLAG = 0x20000000
        };

        struct Boundary
        {
            hkUint32 m_planeId;
            hkUint32 m_vertexId;
        };

        __forceinline Boundary& accessBoundary(int index)
        {
            return reinterpret_cast<Boundary*>(this + 1)[index];
        }

        hkUint32 m_materialId;
        hkUint32 m_positiveCellId;
        hkUint32 m_negativeCellId;
        hkUint32 m_supportPlaneId;
    };

    __forceinline Polygon& accessPolygon(PolygonId id)
    {
        return *reinterpret_cast<Polygon*>(m_storage.begin() + static_cast<int>(id.valueUnchecked()));
    }

    __forceinline PolygonId alloc(PlaneId supportPlaneId, hkUint32 materialId, int numBoundaryPlanes)
    {
        hkUint32 numWords = hkMath::max2<hkUint32>(4, 4 + 2 * numBoundaryPlanes);
        const PolygonId id(blockAlloc(numWords));
        Polygon& polygon = accessPolygon(id);
        polygon.m_supportPlaneId &= ~Polygon::DATA_MASK;
        polygon.m_supportPlaneId |= supportPlaneId.valueUnchecked() & Polygon::DATA_MASK;
        polygon.m_materialId &= ~Polygon::DATA_MASK;
        polygon.m_materialId |= materialId & Polygon::DATA_MASK;
        polygon.accessBoundary(numBoundaryPlanes - 1).m_vertexId |= Polygon::END_FLAG;
        return id;
    }
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
    typedef hkcdPlanarGeometryPolygonCollection::VertexId VertexId;

    __forceinline const hkcdPlanarGeometryPlanesCollection* getPlanesCollection() const
    {
        return m_planes.val();
    }

    __forceinline PolygonId addPolygon(PlaneId supportPlaneId, hkUint32 materialId, int numBoundaryPlanes)
    {
        const PolygonId id = m_polygons->alloc(supportPlaneId, materialId, numBoundaryPlanes);
        Polygon& polygon = accessPolygon(id);
        for (int edge = 0; edge < numBoundaryPlanes; ++edge)
        {
            polygon.accessBoundary(edge).m_vertexId |= VertexId::InvalidValue;
        }
        return id;
    }

    __forceinline Polygon& accessPolygon(PolygonId id)
    {
        return m_polygons->accessPolygon(id);
    }

    void computePolygonApproxVertices(const PolygonId& id);

private:
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polygons;
};

template <typename Cell, typename CellId, typename Geometry>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
protected:
    hkRefPtr<Geometry> m_cells;
    hkRefPtr<Geometry> m_sourceGeometry;
};

class hkcdConvexCellsTree2D
    : public hkcdConvexCellsTree<hkcdPlanarGeometry::Polygon, hkcdPlanarGeometry::PolygonId, hkcdPlanarGeometry>
{
public:
    hkcdPlanarGeometry::PolygonId createBoundaryCell();

private:
    PlaneId m_supportPlaneId;
};

extern const hkUint32 hkcdConvexCellsTree2D_s_polyBounds[6][4];

// src: PC_PDB_2019 0x142037440
hkcdPlanarGeometry::PolygonId hkcdConvexCellsTree2D::createBoundaryCell()
{
    const PlaneId supportPlaneId = m_supportPlaneId;
    Plane supportPlane;
    m_sourceGeometry->getPlanesCollection()->getPlane(supportPlaneId, supportPlane);

    hkInt64Vector4 iN;
    supportPlane.getExactNormal(iN);
    hkInt64Vector4 absN;
    absN.setAbs(iN);
    const int axis = absN.getIndexOfMaxComponent<3>();
    const int side = static_cast<int>(iN.getComponent(axis) >> 63) & 1;
    const int face = 2 * axis + side;
    const hkUint32 (&boundaryPlanes)[4] = hkcdConvexCellsTree2D_s_polyBounds[face];

    hkcdPlanarGeometry::PolygonId cellId = m_cells->addPolygon(supportPlaneId, 0, 4);
    hkcdPlanarGeometry::Polygon& cell = m_cells->accessPolygon(cellId);
    for (int edge = 0; edge < 4; ++edge)
    {
        hkUint32& word = cell.accessBoundary(edge).m_planeId;
        const hkUint32 dataMask = hkcdPlanarGeometry::Polygon::DATA_MASK;
        word = (word & ~dataMask) | (boundaryPlanes[edge] & dataMask);
    }
    m_cells->computePolygonApproxVertices(cellId);
    return cellId;
}
