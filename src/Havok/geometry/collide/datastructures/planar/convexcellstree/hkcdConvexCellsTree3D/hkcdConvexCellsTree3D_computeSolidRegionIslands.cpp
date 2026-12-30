// hkcdConvexCellsTree3D::computeSolidRegionIslands: groups the solid leaf cells of the tree into islands of cells
// connected through their boundary polygons. Every leaf cell's visited flag is cleared, then each unvisited solid leaf
// cell seeds a new island, which is flood-filled across the polygons it shares with other unvisited solid cells.
// The islands array is emptied first.
// src: PC_PDB_2019 0x141fd96b0 (function name, parameter and local names)
// src: Havok 2014.1.0 SDK, Geometry/Collide/DataStructures/Planar/ConvexCellsTree/hkcdConvexCellsTree.h,
//      hkcdConvexCellsTree3D.h and .inl, Memory/hkcdConvexCellsCollection.h and .inl,
//      Memory/hkcdPlanarGeometryPolygonCollection.h and .inl, Memory/hkcdPlanarGeometryPrimitivesCollection.h,
//      hkcdPlanarEntity.h, Geometry/hkcdPlanarGeometry.h and .inl (the classes, their members and inline bodies)
#include "f4_common.h"
#include "hkPlanarPrelude.h"

namespace hkcdPlanarGeometryPrimitives
{
    template <int SizeBits>
    class Collection : public hkReferencedObject
    {
    public:
        enum
        {
            INVALID_BLOCK_ADDR = 0,
            END_PAYLOAD_BIT = SizeBits + 1,
            END_PAYLOAD_FLAG = 1 << END_PAYLOAD_BIT,
            BLOCK_FLAGS_MASK = (hkUint32)(-1 << END_PAYLOAD_BIT),
            PAYLOAD_MASK = ~BLOCK_FLAGS_MASK,
        };

    protected:
        hkArray<int> m_storage;
        hkUint32 m_primaryBitmap;
        hkUint32 m_secondaryBitmaps[26];
        hkUint32 m_freeBlocks[26][32];
    };
}

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, PolygonIdDiscriminant> PolygonId;

    struct Polygon
    {
    public:
        __forceinline hkUint32 getNegCellId() const;
        __forceinline hkUint32 getPosCellId() const;

    protected:
        hkUint32 m_materialId;
        hkUint32 m_posCellId;
        hkUint32 m_negCellId;
        hkUint32 m_supportId;
    };

public:
    __forceinline const Polygon& getPolygon(PolygonId polyId) const;
};

__forceinline hkUint32 hkcdPlanarGeometryPolygonCollection::Polygon::getNegCellId() const
{
    return m_negCellId & PAYLOAD_MASK;
}

__forceinline hkUint32 hkcdPlanarGeometryPolygonCollection::Polygon::getPosCellId() const
{
    return m_posCellId & PAYLOAD_MASK;
}

__forceinline const hkcdPlanarGeometryPolygonCollection::Polygon& hkcdPlanarGeometryPolygonCollection::getPolygon(PolygonId polyId) const
{
    return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]);
}

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
public:
    struct CellIdDiscriminant;
    typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, CellIdDiscriminant> CellId;
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

    enum
    {
        CELL_EMPTY_BIT = 0,
        CELL_SOLID_BIT = 1,
        CELL_LEAF_BIT = 2,
        CELL_VISITED_BIT = 3,
        CELL_EMPTY_MASK = (1 << CELL_EMPTY_BIT),
        CELL_SOLID_MASK = (1 << CELL_SOLID_BIT),
        CELL_LEAF_MASK = (1 << CELL_LEAF_BIT),
        CELL_VISITED_MASK = (1 << CELL_VISITED_BIT),
    };

    struct Cell
    {
        enum
        {
            USER_DATA_OFFSET = 0,
            FLAGS_OFFSET = 1,
            BOUNDARY_POLY_OFFSET = 2,
        };

    public:
        __forceinline PolygonId getBoundaryPolygonId(int i) const;
        __forceinline int isSolid() const;
        __forceinline int isVisited() const;
        __forceinline void setVisited(bool visited);

    protected:
        hkUint32 m_userData;
        hkUint32 m_flags;
    };

public:
    __forceinline const Cell& getCell(CellId cellId) const;
    __forceinline Cell& accessCell(CellId cellId);
    __forceinline int getNumBoundaryPolygons(CellId cellId) const;
};

__forceinline int hkcdConvexCellsCollection::Cell::isSolid() const { return (m_flags & CELL_SOLID_MASK); }
__forceinline int hkcdConvexCellsCollection::Cell::isVisited() const { return (m_flags & CELL_VISITED_MASK); }
__forceinline void hkcdConvexCellsCollection::Cell::setVisited(bool visited) { if (visited) m_flags = m_flags | CELL_VISITED_MASK; else m_flags = m_flags & (~CELL_VISITED_MASK); }

__forceinline hkcdConvexCellsCollection::PolygonId hkcdConvexCellsCollection::Cell::getBoundaryPolygonId(int i) const
{
    return PolygonId((&m_flags)[1 + i] & PAYLOAD_MASK);
}

__forceinline const hkcdConvexCellsCollection::Cell& hkcdConvexCellsCollection::getCell(CellId cellId) const
{
    return *reinterpret_cast<const Cell*>(&m_storage[cellId.value()]);
}

__forceinline hkcdConvexCellsCollection::Cell& hkcdConvexCellsCollection::accessCell(CellId cellId)
{
    return *reinterpret_cast<Cell*>(&m_storage[cellId.value()]);
}

__forceinline int hkcdConvexCellsCollection::getNumBoundaryPolygons(CellId cellId) const
{
    const int* polys = &m_storage[cellId.value() + hkcdConvexCellsCollection::Cell::FLAGS_OFFSET];
    int count = 0;
    while (!(polys[count++] & END_PAYLOAD_FLAG)) {}
    return count - 1;
}

class hkcdPlanarEntityDebugger;

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

protected:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    struct VertexStorage;   // an hkReferencedObject holding an hkArray<hkVector4d> in the SDK

    __forceinline const Polygon& getPolygon(PolygonId polyId) const;

protected:
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
    hkRefPtr<VertexStorage> m_vertices;
};

__forceinline const hkcdPlanarGeometry::Polygon& hkcdPlanarGeometry::getPolygon(PolygonId polyId) const
{
    return m_polys->getPolygon(polyId);
}

template <class T, class TId, class TStore>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
public:
    typedef T Cell;
    typedef TId CellId;

protected:
    hkRefPtr<TStore> m_cells;
    hkRefPtr<hkcdPlanarGeometry> m_mesh;
};

class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection>
{
public:
    void collectLeafCells(hkArray<CellId>& cellIdsOut) const;
    void computeSolidRegionIslands(hkArray< hkArray<CellId> >& islands);

    __forceinline const Cell& getCell(CellId cellId) const;
    __forceinline Cell& accessCell(CellId cellId);
    __forceinline int getNumBoundaryPlanes(CellId cellId) const;

protected:
    PolygonId m_boundingPolys[6];   // PlanesCollection::NUM_BOUNDS
    bool m_buildCellConnectivity;
};

__forceinline const hkcdConvexCellsTree3D::Cell& hkcdConvexCellsTree3D::getCell(CellId cellId) const { return m_cells->getCell(cellId); }
__forceinline hkcdConvexCellsTree3D::Cell& hkcdConvexCellsTree3D::accessCell(CellId cellId) { return m_cells->accessCell(cellId); }

__forceinline int hkcdConvexCellsTree3D::getNumBoundaryPlanes(CellId cellId) const
{
    return m_cells->getNumBoundaryPolygons(cellId);
}

// src: PC_PDB_2019 0x141fd96b0
void hkcdConvexCellsTree3D::computeSolidRegionIslands(hkArray< hkArray<CellId> >& islands)
{
    // Collect the leaf cells and clear their visited flags
    hkArray<CellId> leafIds;
    collectLeafCells(leafIds);

    const int numLeaves = leafIds.getSize();
    for (int k = numLeaves - 1; k >= 0; k--)
    {
        accessCell(leafIds[k]).setVisited(false);
    }

    // The cells found but not yet expanded, with room for every leaf cell
    hkArray<CellId> pending(numLeaves);

    islands.setSize(0);
    islands.reserve(8);

    for (;;)
    {
        // Find an unvisited solid cell to start the next island from
        CellId seedCellId = CellId::invalid();
        for (int k = numLeaves - 1; k >= 0; k--)
        {
            const CellId cellId = leafIds[k];
            const Cell& cell = getCell(cellId);
            if (!cell.isVisited() && cell.isSolid())
            {
                seedCellId = cellId;
                break;
            }
        }

        if (!seedCellId.isValid())
        {
            break;
        }

        int numPending = 0;
        int numExpanded = 0;
        pending[numPending++] = seedCellId;
        accessCell(seedCellId).setVisited(true);

        // Flood-fill the island through the boundary polygons shared with other solid cells
        hkArray<CellId>& island = islands.expandOne();
        while (numExpanded < numPending)
        {
            const CellId cellId = pending[numExpanded++];
            const Cell& cell = getCell(cellId);
            island.pushBack(cellId);

            const int numPolys = getNumBoundaryPlanes(cellId);
            for (int p = 0; p < numPolys; p++)
            {
                const Polygon& poly = m_mesh->getPolygon(cell.getBoundaryPolygonId(p));
                const CellId neighborId((poly.getNegCellId() == cellId.value()) ? poly.getPosCellId() : poly.getNegCellId());

                if (neighborId.isValid())
                {
                    Cell& neighbor = accessCell(neighborId);
                    if (!neighbor.isVisited() && neighbor.isSolid())
                    {
                        pending[numPending++] = neighborId;
                        neighbor.setVisited(true);
                    }
                }
            }
        }
    }
}
