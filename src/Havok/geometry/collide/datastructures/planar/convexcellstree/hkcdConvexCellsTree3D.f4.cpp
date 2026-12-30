// Functions of Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"

// @f4 0x141fd8e80  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D.cpp:663
namespace ns_hkcdConvexCellsTree3D_buildSolidFromSubsetOfCells {
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant {};
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

class hkcdConvexCellsCollection
{
public:
    struct Cell;
    struct CellIdDiscriminant {};
    typedef hkHandle<hkUint32, 0, CellIdDiscriminant> CellId;
};

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    virtual ~hkcdPlanarEntity();
    hkcdPlanarEntityDebugger* getDebugger() const { return m_debugger.val(); }

protected:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planes, int polygonCapacity,
                       hkcdPlanarEntityDebugger* debugger);
    virtual ~hkcdPlanarGeometry();

    hkcdPlanarGeometryPlanesCollection* getPlanesCollection() const { return m_planes.val(); }
    void getAllPolygonsPlanes(const hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& polygons,
                             hkArray<hkcdPlanarGeometryPrimitives::PlaneId>& planes, bool includeOppositePlanes) const;

private:
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polygons;
    hkUlong m_polygonData;
};

class hkPseudoRandomGenerator
{
public:
    explicit hkPseudoRandomGenerator(hkUint32 seed) : m_seed(seed), m_current(seed) {}

private:
    hkUint32 m_seed;
    hkUint32 m_current;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    hkcdPlanarSolid(const hkcdPlanarGeometryPlanesCollection* planes, int nodeCapacity,
                    hkcdPlanarEntityDebugger* debugger);
    virtual ~hkcdPlanarSolid();

    void buildTree(hkcdPlanarGeometry& geometry, hkPseudoRandomGenerator& random,
                   hkArray<hkcdPlanarGeometryPrimitives::PlaneId>& planes,
                   const hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& polygons,
                   bool useBoundaryPlanes, hkcdPlanarEntityDebugger* debugger);

private:
    struct NodeStorage;
    struct NodeIdDiscriminant {};
    hkRefPtr<NodeStorage> m_nodes;
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
    hkHandle<hkUint32, 0xffffffffU, NodeIdDiscriminant> m_rootNodeId;
};

template <typename Cell, typename CellId, typename Collection>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
protected:
    hkRefPtr<Collection> m_cells;
    hkRefPtr<hkcdPlanarGeometry> m_geometry;
};

class hkcdConvexCellsTree3D
    : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId,
                                hkcdConvexCellsCollection>
{
public:
    hkcdPlanarSolid* buildSolidFromSubsetOfCells(const hkArray<hkcdConvexCellsCollection::CellId>& cellIds);
    void extractBoundaryPolygonsFromCellIds(const hkArray<hkcdConvexCellsCollection::CellId>& cellIds,
                                            hkcdPlanarGeometry& geometry,
                                            hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& polygons);
    void getUniquePolygonIdsFromCellIds(const hkArray<hkcdConvexCellsCollection::CellId>& cellIds,
                                        hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& polygons);

private:
    hkUint8 m_connectivityData[24];
    bool m_hasConnectivity;
};

// src: PC_PDB_2019 0x141fd8e80
hkcdPlanarSolid* hkcdConvexCellsTree3D::buildSolidFromSubsetOfCells(
    const hkArray<hkcdConvexCellsCollection::CellId>& cellIdsIn)
{
    hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId> boundaryPolygonIds;
    hkRefPtr<hkcdPlanarGeometry> geometry;
    if (m_hasConnectivity) {
        geometry.setAndDontIncrementRefCount(
            new hkcdPlanarGeometry(m_geometry->getPlanesCollection(), 0, m_geometry->getDebugger()));
        extractBoundaryPolygonsFromCellIds(cellIdsIn, *geometry, boundaryPolygonIds);
    } else {
        geometry = m_geometry;
        getUniquePolygonIdsFromCellIds(cellIdsIn, boundaryPolygonIds);
    }

    if (boundaryPolygonIds.getSize() != 0) {
        hkcdPlanarSolid* solid = new hkcdPlanarSolid(geometry->getPlanesCollection(), 0, geometry->getDebugger());
        hkArray<hkcdPlanarGeometryPrimitives::PlaneId> planeIds;
        geometry->getAllPolygonsPlanes(boundaryPolygonIds, planeIds, false);
        hkPseudoRandomGenerator rng(13);
        solid->buildTree(*geometry, rng, planeIds, boundaryPolygonIds, false, 0);
        return solid;
    }
    return 0;
}
}   // namespace ns_hkcdConvexCellsTree3D_buildSolidFromSubsetOfCells

// @f4 0x141fda150  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D.cpp:817
namespace ns_hkcdConvexCellsTree3D_markBoundaryCells {
// void hkcdConvexCellsTree3D::markBoundaryCells(
//     hkcdPlanarGeometry const& originalGeom,
//     hkArray<PolygonId,hkContainerHeapAllocator> const& originalBoundaryPolygonIds,
//     hkcdPlanarEntityDebugger* debugger)
// src: PC_PDB_2019 0x141fda150


class hkcdPlanarGeometryPrimitivesCollection
{
public:
    hkReferencedObject m_base; // 0x00
};

class hkcdPlanarGeometryPlanesCollection
{
public:
    char m_reserved[0x20];
    hkArray<hkVector4d> m_planes; // 0x20
};

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitivesCollection
{
public:
    struct PolygonIdDiscriminant {};
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    enum
    {
        PAYLOAD_MASK     = 0x1FFFFFFF,
        BLOCK_FLAGS_MASK = 0xE0000000
    };

    // A polygon: material/surface id followed by the supporting and the
    // boundary plane ids. src: reasoned (Havok planar geometry)
    struct Polygon
    {
        hkUint32 m_materialId;  // 0x0, low 29 bits
        hkUint32 m_posCellId;   // 0x4
        hkUint32 m_negCellId;   // 0x8
        hkUint32 m_supportId;   // 0xC

        hkUint32 getMaterialId() const
        {
            return m_materialId & PAYLOAD_MASK;
        }

        void setMaterialId(hkUint32 mtlId)
        {
            m_materialId ^= (m_materialId ^ (m_materialId | mtlId)) & (hkUint32)PAYLOAD_MASK;
        }

        hkUint32 getSupportPlaneIndex() const
        {
            return m_supportId & hkcdPlanarGeometryPrimitives::INVALID_PLANE_ID;
        }

        hkcdPlanarGeometryPrimitives::PlaneId getSupportPlaneId() const
        {
            return hkcdPlanarGeometryPrimitives::PlaneId(
                (int)(m_supportId & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK));
        }
    };

    hkArray<int> m_storage; // 0x10

    const Polygon& getPolygon(PolygonId polyId) const
    {
        return *(const Polygon*)&m_storage[(int)polyId.value()];
    }

    Polygon& accessPolygon(PolygonId polyId)
    {
        return *(Polygon*)&m_storage[(int)polyId.value()];
    }
};

class hkcdPlanarGeometry
{
public:
    char m_entity[0x18];
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;  // 0x18
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;   // 0x20
};

class hkcdConvexCellsCollection
{
public:
    struct CellIdDiscriminant {};
};

typedef hkHandle<hkUint32, 0, hkcdConvexCellsCollection::CellIdDiscriminant> CellId;

class hkcdConvexCellsTree3D
{
public:
    enum PolygonSurfaceType
    {
        POLY_SURFACE_DIRECT   = 0x01,
        POLY_SURFACE_INDIRECT = 0x02,
        POLY_SURFACE_INVALID  = 0x04
    };

    char m_treeBase[0x20];
    hkRefPtr<hkcdPlanarGeometry> m_mesh;                        // 0x20
    hkHandle<hkUint32, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>
        m_boundingPolys[6];                                     // 0x28
    bool m_buildCellConnectivity;                               // 0x40

    void markBoundaryCells(hkcdPlanarGeometry const& originalGeom,
                           hkArray<hkHandle<hkUint32, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,
                                   hkContainerHeapAllocator> const& originalBoundaryPolygonIds,
                           hkcdPlanarEntityDebugger* debugger);
};

void hkcdConvexCellsTree3D_collectLeafCells(const hkcdConvexCellsTree3D* self, hkArray<CellId, hkContainerHeapAllocator>& cellIdsOut);
void hkcdConvexCellsTree3D_getUniquePolygonIdsFromCellIds(hkcdConvexCellsTree3D* self, const hkArray<CellId, hkContainerHeapAllocator>& cellIdsIn,
                   hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId, hkContainerHeapAllocator>& polygonIdsOut);
bool hkcdPlanarGeometry_check2dIntersection(const hkcdPlanarGeometry& geomA,
                   const hkcdPlanarGeometryPolygonCollection::PolygonId& polygonIdA,
                   const hkcdPlanarGeometry& geomB,
                   const hkcdPlanarGeometryPolygonCollection::PolygonId& polygonIdB);

void hkcdConvexCellsTree3D::markBoundaryCells(
    const hkcdPlanarGeometry& originalGeom,
    const hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId, hkContainerHeapAllocator>& originalBoundaryPolygonIds,
    hkcdPlanarEntityDebugger* debugger)
{
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

    // Support plane index -> ids of the polygons lying on that plane
    hkArray<hkArray<PolygonId> > planeIdToPolyIds;

    const int numPlanes = m_mesh->m_planes->m_planes.getSize();
    planeIdToPolyIds.setSize(numPlanes);

    for (int i = originalBoundaryPolygonIds.getSize() - 1; i >= 0; --i)
    {
        const PolygonId& polyId = originalBoundaryPolygonIds[i];
        const hkcdPlanarGeometryPolygonCollection::Polygon& polygon =
            originalGeom.m_polys->getPolygon(polyId);
        planeIdToPolyIds[polygon.getSupportPlaneIndex()].pushBack(polyId);
    }

    hkArray<CellId> leafIds;
    hkcdConvexCellsTree3D_collectLeafCells(this, leafIds);

    hkArray<PolygonId> polyToCheckIds;
    hkcdConvexCellsTree3D_getUniquePolygonIdsFromCellIds(this, leafIds, polyToCheckIds);

    for (int i = polyToCheckIds.getSize() - 1; i >= 0; --i)
    {
        const PolygonId polyId = polyToCheckIds[i];
        if (this->m_mesh->m_polys->accessPolygon(polyId).getMaterialId() == POLY_SURFACE_INVALID)
        {
            continue;
        }

        hkcdPlanarGeometryPolygonCollection::Polygon& polygon =
            this->m_mesh->m_polys->accessPolygon(polyId);
        const hkcdPlanarGeometryPrimitives::PlaneId supportPlaneId = polygon.getSupportPlaneId();
        const int planeIndex = (int)(supportPlaneId.value() &
            ~(hkUint32)hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);

        hkArray<PolygonId>& polysOnPlane = planeIdToPolyIds[planeIndex];

        for (int j = polysOnPlane.getSize() - 1; j >= 0; --j)
        {
            const PolygonId candPolyId = polysOnPlane[j];
            const hkcdPlanarGeometryPolygonCollection::Polygon& candidate =
                originalGeom.m_polys->getPolygon(candPolyId);

            const bool samePlane = (supportPlaneId == candidate.getSupportPlaneId());

            if (samePlane)
            {
                if (polygon.getMaterialId() & POLY_SURFACE_DIRECT)
                {
                    continue;
                }
            }
            else if (polygon.getMaterialId() & POLY_SURFACE_INDIRECT)
            {
                continue;
            }

            if (hkcdPlanarGeometry_check2dIntersection(originalGeom, candPolyId, *this->m_mesh, polyId))
            {
                polygon.setMaterialId(samePlane ? POLY_SURFACE_DIRECT : POLY_SURFACE_INDIRECT);
            }
        }
    }
}
}   // namespace ns_hkcdConvexCellsTree3D_markBoundaryCells

// @f4 0x141fdb350  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.inl:37
namespace ns_hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_Cell_CellIdDiscriminant_hkcdConvexCellsTree3D {

class hkcdPlanarEntity : public hkReferencedObject {
public:
    hkcdPlanarEntity(const hkcdPlanarEntity& other) : m_debugger(other.m_debugger) {}
    virtual ~hkcdPlanarEntity();

private:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};


class hkcdPlanarGeometry : public hkcdPlanarEntity {
public:
    hkcdPlanarGeometry(const hkcdPlanarGeometry& other);

private:
    hkUint64 m_geometryState[3];
};

namespace hkcdPlanarGeometryPrimitives {
template <int NumBits>
class Collection : public hkReferencedObject {
public:
    void clear();
    void copy(const Collection& other);

protected:
    hkArray<unsigned, hkContainerHeapAllocator> m_storage;
};
}

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    struct Cell;
    struct CellIdDiscriminant;
    typedef hkHandle<unsigned, 0, CellIdDiscriminant> CellId;

    hkcdConvexCellsCollection() { clear(); }
    virtual ~hkcdConvexCellsCollection();

private:
    hkUint8 m_collectionState[0xd70];
};

template <class Cell, class CellId, class Cells>
class hkcdConvexCellsTree : public hkcdPlanarEntity {
public:
    hkcdConvexCellsTree(const hkcdConvexCellsTree& other);
    virtual ~hkcdConvexCellsTree();

private:
    hkRefPtr<Cells> m_cells;
    hkRefPtr<hkcdPlanarGeometry> m_geometry;
};

// src: PC_PDB_2019 0x141fdb350
template <>
hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId,
                    hkcdConvexCellsCollection>::hkcdConvexCellsTree(const hkcdConvexCellsTree& other)
    : hkcdPlanarEntity(other)
{
    m_geometry.setAndDontIncrementRefCount(new hkcdPlanarGeometry(*other.m_geometry));
    m_cells.setAndDontIncrementRefCount(new hkcdConvexCellsCollection);
    m_cells->copy(*other.m_cells);
}
}   // namespace ns_hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_Cell_CellIdDiscriminant_hkcdConvexCellsTree3D
