// src: Havok 2013.2 Geometry/Collide/DataStructures/Planar/ConvexCellsTree/hkcdConvexCellsTree3D.cpp:923 (findOutputCell), 951 (inferCellsLabels);
//      Havok 2013.2 hkcdConvexCellsTree3D.inl:12,75-90, hkcdConvexCellsCollection.inl:12-95, hkcdPlanarGeometryPolygonCollection.inl:12-86, hkcdPlanarGeometryPrimitivesCollection.inl;
//      PC_PDB_2019 0x141fd9d20 (name, parameter and local names, layouts)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntity.h"
#include "types/hkcdPlanarEntityDebugger.h"

namespace hkcdPlanarGeometryPrimitives {
    template<int V0> class Collection;
    struct PlaneIdDiscriminant;
}
template<class T0, class T1, class T2> class hkcdConvexCellsTree;
class hkcdConvexCellsCollection;
class hkcdConvexCellsTree3D;
class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;


namespace hkcdPlanarGeometryPrimitives {
    // src: PC_PDB_2019 hkcdPlanarGeometryPrimitives::Collection<28> (size 0xd90);
    //      Havok 2013.2 hkcdPlanarGeometryPrimitivesCollection.h/.inl
    template<> class Collection<28> : public hkReferencedObject
    {
    public:
        hkArray<int,hkContainerHeapAllocator> m_storage;   // 0x10
        unsigned int m_primaryBitmap;   // 0x20
        unsigned int m_secondaryBitmaps[26];   // 0x24
        unsigned int m_freeBlocks[26][32];   // 0x8c
        enum
        {
            END_PAYLOAD_BIT     = 29,
            END_BLOCK_BIT       = 30,
            FREE_BLOCK_BIT      = 31,
            END_PAYLOAD_FLAG    = 1 << END_PAYLOAD_BIT,
            END_BLOCK_FLAG      = 1 << END_BLOCK_BIT,
            FREE_BLOCK_FLAG     = 1u << FREE_BLOCK_BIT,
            INVALID_BLOCK_ADDR  = 0,
            MIN_BLOCK_SIZE      = 4,
            BLOCK_FLAGS_MASK    = 0xE0000000,
            PAYLOAD_MASK        = 0x1FFFFFFF
        };
        struct Block
        {
            __forceinline int isFree() const { return (m_prevBlockAddr & FREE_BLOCK_FLAG); }
            __forceinline int isAllocated() const { return !isFree(); }
            __forceinline unsigned int getSize() const { return m_size; }
            unsigned int m_prevBlockAddr;
            unsigned int m_nextBlockAddr;
            unsigned int m_size;
        };
        __forceinline const Block* getFreeBlock(unsigned int polyId) const { return reinterpret_cast<const Block*>(&m_storage[polyId]); }
        __forceinline unsigned int getNextAllocatedAddress(unsigned int blockAddr) const
        {
            const unsigned int maxAddr = m_storage.getSize() - MIN_BLOCK_SIZE;
            do
            {
                const Block* block = getFreeBlock(blockAddr);
                if (block->isAllocated())
                {
                    while (!(m_storage[blockAddr++] & END_BLOCK_FLAG)) {}
                }
                else
                {
                    const unsigned int blockSize = block->getSize();
                    blockAddr += blockSize;
                }
            } while ((blockAddr < maxAddr) && getFreeBlock(blockAddr)->isFree());
            return (blockAddr < maxAddr) ? blockAddr : (int)INVALID_BLOCK_ADDR;
        }
    };
}

// src: PC_PDB_2019 hkcdPlanarGeometryPolygonCollection (size 0xd90);
//      Havok 2013.2 hkcdPlanarGeometryPolygonCollection.h/.inl
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant
    {
    };
    struct Polygon
    {
        typedef hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
        __forceinline unsigned int getMaterialId() const { return m_materialId & PAYLOAD_MASK; }   // src: Havok 2013.2 hkcdPlanarGeometryPolygonCollection.inl:12
        __forceinline PlaneId getSupportPlaneId() const { return PlaneId(m_supportId & PAYLOAD_MASK); }   // src: Havok 2013.2 hkcdPlanarGeometryPolygonCollection.inl:26
        __forceinline unsigned int getNegCellId() const { return m_negCellId & PAYLOAD_MASK; }   // src: Havok 2013.2 hkcdPlanarGeometryPolygonCollection.inl:61
        __forceinline unsigned int getPosCellId() const { return m_posCellId & PAYLOAD_MASK; }   // src: Havok 2013.2 hkcdPlanarGeometryPolygonCollection.inl:71
        unsigned int m_materialId;   // 0x0
        unsigned int m_posCellId;   // 0x4
        unsigned int m_negCellId;   // 0x8
        unsigned int m_supportId;   // 0xc
    };
    typedef hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    __forceinline const Polygon& getPolygon(PolygonId polyId) const { return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]); }   // src: Havok 2013.2 hkcdPlanarGeometryPolygonCollection.inl:86
};

// src: PC_PDB_2019 hkcdConvexCellsCollection (size 0xd90);
//      Havok 2013.2 hkcdConvexCellsCollection.h/.inl
class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    enum Labels { CELL_UNKNOWN = 0, CELL_EMPTY = 1, CELL_SOLID = 2 };
    enum
    {
        CELL_EMPTY_BIT      = 0,
        CELL_SOLID_BIT      = 1,
        CELL_LEAF_BIT       = 2,
        CELL_VISITED_BIT    = 3,
        CELL_EMPTY_MASK     = (1 << CELL_EMPTY_BIT),
        CELL_SOLID_MASK     = (1 << CELL_SOLID_BIT),
        CELL_LEAF_MASK      = (1 << CELL_LEAF_BIT),
        CELL_VISITED_MASK   = (1 << CELL_VISITED_BIT)
    };
    typedef hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    struct Cell
    {
        __forceinline bool isLeaf() const { return (m_flags & CELL_LEAF_MASK) != 0; }   // src: Havok 2013.2 hkcdConvexCellsCollection.inl:12
        __forceinline void setEmpty() { m_flags &= ~CELL_SOLID_MASK; m_flags |= CELL_EMPTY_MASK; }
        __forceinline void setSolid() { m_flags &= ~CELL_EMPTY_MASK; m_flags |= CELL_SOLID_MASK; }
        __forceinline int isVisited() const { return (m_flags & CELL_VISITED_MASK); }
        __forceinline void setVisited(bool visited) { if (visited) m_flags = m_flags | CELL_VISITED_MASK; else m_flags = m_flags & (~CELL_VISITED_MASK); }
        __forceinline void setUserData(unsigned int data) { m_userData = (m_userData & (~PAYLOAD_MASK)) | (data & PAYLOAD_MASK); }
        __forceinline unsigned int getUserData() const { return m_userData & PAYLOAD_MASK; }   // src: Havok 2013.2 hkcdConvexCellsCollection.inl:51
        __forceinline PolygonId getBoundaryPolygonId(int i) const { return PolygonId((&m_flags)[1 + i] & PAYLOAD_MASK); }   // src: Havok 2013.2 hkcdConvexCellsCollection.inl:64
        __forceinline void setLabel(Labels l) { if (l == CELL_SOLID) { setSolid(); } else { setEmpty(); } }
        unsigned int m_userData;   // 0x0
        unsigned int m_flags;   // 0x4
    };
    struct CellIdDiscriminant
    {
    };
    typedef hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant> CellId;
    __forceinline Cell& accessCell(CellId cellId) { return *reinterpret_cast<Cell*>(&m_storage[cellId.value()]); }
    __forceinline const Cell& getCell(CellId cellId) const { return *reinterpret_cast<const Cell*>(&m_storage[cellId.value()]); }   // src: Havok 2013.2 hkcdConvexCellsCollection.inl:80
    static const int FLAGS_OFFSET = 1;   // src: Havok 2013.2 hkcdConvexCellsCollection.h:61
    __forceinline int getNumBoundaryPolygons(CellId cellId) const
    {
        // src: Havok 2013.2 hkcdConvexCellsCollection.inl:91-95
        const int* polys = &m_storage[cellId.value() + FLAGS_OFFSET];
        int count = 0;
        while ( !(polys[count++] & END_PAYLOAD_FLAG) ) {}
        return count - 1;
    }
    __forceinline CellId getFirstCellId() const { return getNextCellId(CellId(INVALID_BLOCK_ADDR)); }
    __forceinline CellId getNextCellId(CellId cellId) const { return CellId(getNextAllocatedAddress(cellId.valueUnchecked())); }
};

// src: PC_PDB_2019 hkcdConvexCellsTree<Cell, CellId, hkcdConvexCellsCollection> (size 0x28)
template<> class hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection> : public hkcdPlanarEntity
{
public:
    hkRefPtr<hkcdConvexCellsCollection> m_cells;   // 0x18
    hkRefPtr<hkcdPlanarGeometry> m_mesh;   // 0x20
};

// src: PC_PDB_2019 hkcdPlanarGeometry (size 0x30)
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
    struct VertexStorage;
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;   // 0x18
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;   // 0x20
    hkRefPtr<hkcdPlanarGeometry::VertexStorage> m_vertices;   // 0x28
    __forceinline const Polygon& getPolygon(PolygonId polyId) const { return m_polys->getPolygon(polyId); }   // src: Havok 2013.2 hkcdPlanarGeometry.inl:14
};

// src: PC_PDB_2019 hkcdConvexCellsTree3D (size 0x48);
//      Havok 2013.2 hkcdConvexCellsTree3D.h
class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection>
{
public:
    typedef hkcdConvexCellsCollection::Cell Cell;
    typedef hkcdConvexCellsCollection::CellId CellId;
    typedef hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    typedef hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    // src: Havok 2013.2 hkcdConvexCellsTree3D.h:28-37
    enum PolygonSurfaceType
    {
        POLY_SURFACE_OPEN       = 0,
        POLY_SURFACE_DIRECT     = 0x01,
        POLY_SURFACE_INDIRECT   = 0x02,
        POLY_SURFACE_WATERTIGHT = POLY_SURFACE_DIRECT | POLY_SURFACE_INDIRECT,
        POLY_SURFACE_INVALID    = 0x04,
        POLY_VISITED_FLAG       = 0x10
    };
    __forceinline Cell& accessCell(CellId cellId) { return m_cells->accessCell(cellId); }   // src: Havok 2013.2 hkcdConvexCellsTree3D.inl:12
    __forceinline const Cell& getCell(CellId cellId) const;   // src: Havok 2013.2 hkcdConvexCellsTree3D.inl:12
    void collectLeafCells(hkArray<CellId>& cellIdsOut) const;

protected:
    __forceinline bool canGoFromCellThroughPoly(CellId fromCellId, PolygonId throughPolygonId, bool fromOutside);   // src: Havok 2013.2 hkcdConvexCellsTree3D.inl:75
    CellId findOutputCell();
    void inferCellsLabels(hkcdPlanarEntityDebugger* debugger);

public:
    hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> m_boundingPolys[6];   // 0x28
    bool m_buildCellConnectivity;   // 0x40
};

// src: Havok 2013.2 hkcdConvexCellsTree3D.inl:12
__forceinline const hkcdConvexCellsTree3D::Cell& hkcdConvexCellsTree3D::getCell(CellId cellId) const { return m_cells->getCell(cellId); }

typedef hkcdPlanarGeometry::Polygon Polygon;

// src: Havok 2013.2 hkcdConvexCellsTree3D.inl:75-90 (canGoFromCellThroughPoly)
__forceinline bool hkcdConvexCellsTree3D::canGoFromCellThroughPoly(CellId fromCellId, PolygonId throughPolygonId, bool fromOutside)
{
    const Polygon& poly = m_mesh->getPolygon(throughPolygonId);
    // Quick exits
    if ( poly.getMaterialId() == POLY_SURFACE_OPEN )        return true;
    if ( poly.getMaterialId() == POLY_SURFACE_WATERTIGHT )  return false;

    // Check if we are going in the right direction
    const PlaneId polyPlaneId      = poly.getSupportPlaneId();
    const PlaneId cellPolyPlaneId  = ( poly.getPosCellId() == fromCellId.value() ) ? polyPlaneId : hkcdPlanarGeometryPrimitives::getOppositePlaneId(polyPlaneId);
    const PlaneId surfacePlaneId   = ( poly.getMaterialId() == POLY_SURFACE_DIRECT ) ? polyPlaneId : hkcdPlanarGeometryPrimitives::getOppositePlaneId(polyPlaneId);
    const bool surfaceTowardsCell  = ( cellPolyPlaneId.value() == surfacePlaneId.value() );

    return ( fromOutside ) ? surfaceTowardsCell : !surfaceTowardsCell;
}

// @f4-second-body 0x141fda9c0
// src: Havok 2013.2 Geometry/Collide/DataStructures/Planar/ConvexCellsTree/hkcdConvexCellsTree3D.cpp:923 (findOutputCell)
hkcdConvexCellsTree3D::CellId hkcdConvexCellsTree3D::findOutputCell()
{
    for (CellId cellId = m_cells->getFirstCellId(); cellId.isValid(); cellId = m_cells->getNextCellId(cellId))
    {
        // Check if leaf
        const Cell& cell = getCell(cellId);
        if ( cell.isLeaf() )
        {
            // Check if it has a boundary belonging to the bounding box
            const int numPolys  = m_cells->getNumBoundaryPolygons(cellId);
            for (int pi = 0; pi < numPolys; pi++)
            {
                const PolygonId polyId  = cell.getBoundaryPolygonId(pi);
                const Polygon& poly     = m_mesh->getPolygon(polyId);
                if ( poly.getNegCellId() == CellId::invalid().valueUnchecked() || poly.getPosCellId() == CellId::invalid().valueUnchecked() )
                {
                    return cellId;
                }
            }
        }
    }

    return CellId::invalid();
}

// src: Havok 2013.2 Geometry/Collide/DataStructures/Planar/ConvexCellsTree/hkcdConvexCellsTree3D.cpp:951 (inferCellsLabels);
//      PC_PDB_2019 0x141fd9d20 (name, parameter and local names, line map convexcellstree/hkcdConvexCellsTree3D.cpp)
void hkcdConvexCellsTree3D::inferCellsLabels(hkcdPlanarEntityDebugger* debugger)
{
    // Get all cells
    hkArray<CellId> leafIds;
    collectLeafCells(leafIds);
    for (int i = leafIds.getSize() - 1 ; i >= 0 ; i--) { accessCell(leafIds[i]).setVisited(false); accessCell(leafIds[i]).setUserData(0); }
    hkArray<CellId> cellQueue(leafIds.getSize());

    hkUint32 currentLevel   = 1;            // even number is outside, odd number inside (0 is invalid level)
    int nbLabeledRegions    = 0;
    bool outLevel;
    int queueHead, queueTail;

    // Start flood/peeling alg
    CellId nextStartingCellId = findOutputCell();
    accessCell(nextStartingCellId).setUserData(currentLevel);

    // Loop over the "peeling" levels, usually small loop number (2 for standard filled geometry)
    while ( nextStartingCellId.isValid() )
    {
        currentLevel                            = getCell(nextStartingCellId).getUserData();
        outLevel                                = ( currentLevel % 2 == 1 );
        queueHead = queueTail                   = 0;
        cellQueue[queueTail++]                  = nextStartingCellId;
        accessCell(nextStartingCellId).setVisited(true);

        // flood the in/out information
        while ( queueHead < queueTail )
        {
            // Get the current cell
            const CellId cellId = cellQueue[queueHead++];
            Cell& cell          = accessCell(cellId);
            cell.setLabel(outLevel ? hkcdConvexCellsCollection::CELL_EMPTY : hkcdConvexCellsCollection::CELL_SOLID);
            cell.setUserData(currentLevel);
            nbLabeledRegions++;

            // Look at all its neighbors
            const int numPolys  = m_cells->getNumBoundaryPolygons(cellId);
            for (int pi = 0; pi < numPolys; pi++)
            {
                const PolygonId polyId  = cell.getBoundaryPolygonId(pi);
                const Polygon& poly     = m_mesh->getPolygon(polyId);

                // Get the neighbor cell id
                const CellId nCellId    = CellId(( poly.getNegCellId() == cellId.value() ) ? poly.getPosCellId() : poly.getNegCellId());
                if ( nCellId.isValid() && !getCell(nCellId).isVisited() )
                {
                    Cell& nCell = accessCell(nCellId);
                    // If the poly represent a boundary (stored in material of poly), we cannot go through!
                    if ( canGoFromCellThroughPoly(cellId, polyId, outLevel) )
                    {
                        // Add the neighbor to list
                        cellQueue[queueTail++] = nCellId;
                        nCell.setVisited(true);
                    }
                    else
                    {
                        // We may have found a inside cell candidate for the next peeling stage
                        if ( nCell.getUserData() == 0 )  nCell.setUserData(currentLevel + 1);
                    }
                }
            }
        }

        // If we don't have a starting cell, but not all cells are labeled, find one
        nextStartingCellId                      = CellId::invalid();
        if ( nbLabeledRegions < leafIds.getSize() )
        {
            hkUint32 minLevelFound  = 0xffffffff;
            for (int i = leafIds.getSize() - 1 ; i >= 0 ; i--)
            {
                const CellId cellId = leafIds[i];
                Cell& cell          = accessCell(cellId);
                if ( !cell.isVisited() && cell.getUserData() > 0 && cell.getUserData() < minLevelFound )
                {
                    nextStartingCellId  = cellId;
                    minLevelFound       = cell.getUserData();
                }
            }
        }
    }
}
