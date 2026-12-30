// src: rebuilt from the listing, PDB line map and PDB layouts; helpers ported from Havok 2014 SDK hkcdPlanarGeometryPrimitivesCollection.inl:582-603, hkcdConvexCellsCollection.inl:84-121, hkcdPlanarGeometryPolygonCollection.inl:26-42,153-163 (cited at each helper)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"
#include "types/hkCriticalSection.h"
#include "types/hkcdPlanarEntity.h"
#include "types/hkcdPlanarEntityDebugger.h"

namespace hkcdPlanarGeometryPrimitives {
    template<int V0> class Collection;
}
template<class T0, class T1, class T2> class hkcdConvexCellsTree;
class hkcdConvexCellsCollection;
class hkcdConvexCellsTree3D;
class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;
namespace hkcdPlanarGeometryPrimitives {
    struct Plane;
}
namespace hkcdPlanarGeometryPrimitives {
    template<> class Collection<28> : public hkReferencedObject
    {
    public:
        hkArray<int,hkContainerHeapAllocator> m_storage;
        unsigned int m_primaryBitmap;
        unsigned int m_secondaryBitmaps[26];
        unsigned int m_freeBlocks[26][32];
        enum { MIN_BLOCK_SIZE = 4, INVALID_BLOCK_ADDR = 0, END_PAYLOAD_FLAG = 0x20000000, END_BLOCK_FLAG = 0x40000000, FREE_BLOCK_FLAG = 0x80000000u };
        struct Block
        {
            unsigned int m_prevBlockAddr;
            unsigned int m_nextBlockAddr;
            unsigned int m_size;
            unsigned int m_endTerminator;
            __forceinline int isFree() const { const unsigned int f = (m_prevBlockAddr & FREE_BLOCK_FLAG); return f; }
            __forceinline int isAllocated() const { return !isFree(); }
            __forceinline unsigned int getSize() const { return m_size; }
        };
        __forceinline const Block* getFreeBlock(unsigned int polyId) const { return reinterpret_cast<const Block*>(&m_storage[polyId]); }
        // src: Havok 2014 SDK hkcdPlanarGeometryPrimitivesCollection.inl:582-603 (HK_FORCE_INLINE getNextAllocatedAddress), Block .inl:20-62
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
class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct Cell;
    struct CellIdDiscriminant;
    struct Cell
    {
        unsigned int m_userData;
        unsigned int m_flags;
    };
    struct CellIdDiscriminant
    {
    };
    typedef hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant> CellId;
    // src: Havok 2014 SDK hkcdConvexCellsCollection.inl:103-121 (getFirstCellId/getNextCellId, HK_FORCE_INLINE), :84-92 (getNumBoundaryPolygons)
    __forceinline CellId getFirstCellId() const { return getNextCellId(CellId(INVALID_BLOCK_ADDR)); }
    __forceinline CellId getNextCellId(CellId cellId) const { return CellId(getNextAllocatedAddress(cellId.valueUnchecked())); }
    __forceinline int getNumBoundaryPolygons(CellId cellId) const
    {
        const int* polys = &m_storage[cellId.value() + 1];
        int count = 0;
        while (!(polys[count++] & END_PAYLOAD_FLAG)) {}
        return count - 1;
    }
};
template<> class hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection> : public hkcdPlanarEntity
{
public:
    hkRefPtr<hkcdConvexCellsCollection> m_cells;
    hkRefPtr<hkcdPlanarGeometry> m_mesh;
};
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant;
    struct PolygonIdDiscriminant
    {
    };
    typedef hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    typedef hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    // src: Havok 2014 SDK hkcdPlanarGeometryPolygonCollection.h:32-77 (Polygon layout), .inl:26-29, :39-42 (HK_FORCE_INLINE), :90-93 (getPolygon), :153-163 (getNumBoundaryPlanes)
    struct Polygon
    {
        __forceinline PlaneId getSupportPlaneId() const { return PlaneId(m_supportId & 0xfffffff); }
        __forceinline PlaneId getBoundaryPlaneId(int i) const { return PlaneId((&m_supportId)[1 + (i << 1)] & 0xfffffff); }
        unsigned int m_materialId;
        unsigned int m_posCellId;
        unsigned int m_negCellId;
        unsigned int m_supportId;
    };
    __forceinline const Polygon& getPolygon(PolygonId polyId) const { return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]); }
    __forceinline int getNumBoundaryPlanes(PolygonId polyId) const
    {
        const int* planes = &m_storage[polyId.value() + 3];
        int count = 0;
        while (!(planes[count] & END_PAYLOAD_FLAG)) { count += 2; }
        return (count >> 1);
    }
};
class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection>
{
public:
    void debugPrint() const;
    hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> m_boundingPolys[6];
    bool m_buildCellConnectivity;
};
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    struct VertexStorage;
    struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d,hkContainerHeapAllocator>
    {
    };
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
    hkRefPtr<hkcdPlanarGeometry::VertexStorage> m_vertices;
};
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    hkVector4f m_offsetAndScale;
    hkArray<hkcdPlanarGeometryPrimitives::Plane,hkContainerHeapAllocator> m_planes;
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
    hkCriticalSection* m_criticalAccess;
};


extern const char str_DataStructures_Planar_ConvexCellsTree_hk[];
extern const char str_Cell_id_d[];

// src: Havok 2013.2 hkcdConvexCellsTree3D.cpp:1268 (debugPrint; planeIds[3] and prev/crt loop)
void hkcdConvexCellsTree3D::debugPrint() const
{
    for (hkcdConvexCellsCollection::CellId cellId = m_cells->getFirstCellId(); cellId.isValid(); cellId = m_cells->getNextCellId(cellId))
    {
        const hkcdConvexCellsCollection::Cell& cell = *reinterpret_cast<const hkcdConvexCellsCollection::Cell*>(&m_cells->m_storage[cellId.value()]);
        hkStringBuf str;
        str.printf(str_Cell_id_d, cellId.value());
        {
            char reportBuf[512];
            hkErrStream ostr(reportBuf, sizeof(reportBuf));
            ostr << str;
            hkError::messageReport(-1, reportBuf, str_DataStructures_Planar_ConvexCellsTree_hk, 1307);
        }
        const int numPolys = m_cells->getNumBoundaryPolygons(cellId);
        str.printf("num polys is %d", numPolys);
        {
            char reportBuf[512];
            hkErrStream ostr(reportBuf, sizeof(reportBuf));
            ostr << str;
            hkError::messageReport(-1, reportBuf, str_DataStructures_Planar_ConvexCellsTree_hk, 1311);
        }
        for (int p = 0; p < numPolys; p++)
        {
            hkcdPlanarGeometryPolygonCollection::PolygonId polyId((&cell.m_flags)[1 + p] & 0x1fffffff);
            const hkcdPlanarGeometryPolygonCollection* polys = m_mesh->m_polys;
            const hkcdPlanarGeometryPolygonCollection::Polygon& poly = polys->getPolygon(polyId);
            const int numVerts = polys->getNumBoundaryPlanes(polyId);
            str.printf("POLY %d has %d vertices", p, numVerts);
            {
                char reportBuf[512];
                hkErrStream ostr(reportBuf, sizeof(reportBuf));
                ostr << str;
                hkError::messageReport(-1, reportBuf, str_DataStructures_Planar_ConvexCellsTree_hk, 1323);
            }
            int planeIds[3];
            planeIds[0] = poly.getSupportPlaneId().value();
            for (int prev = numVerts - 1, crt = 0; crt < numVerts; prev = crt, crt++)
            {
                planeIds[1] = poly.getBoundaryPlaneId(prev).value();
                planeIds[2] = poly.getBoundaryPlaneId(crt).value();
                str.printf("vertex %d, %d, %d", planeIds[0], planeIds[1], planeIds[2]);
                {
                    char reportBuf[512];
                    hkErrStream ostr(reportBuf, sizeof(reportBuf));
                    ostr << str;
                    hkError::messageReport(-1, reportBuf, str_DataStructures_Planar_ConvexCellsTree_hk, 1333);
                }
            }
        }
    }
}
