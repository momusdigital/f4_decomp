// src: Havok 2013.2 Geometry/Collide/DataStructures/Planar/ConvexCellsTree/hkcdConvexCellsTree3D.cpp:501-596 (computeCellVertices, vectorEq),
//      hkcdConvexCellsTree3D.h/.inl, hkcdConvexCellsTree.h, hkcdConvexCellsCollection.h/.inl,
//      hkcdPlanarGeometry.h/.inl, hkcdPlanarGeometryPlanesCollection.h/.inl, hkcdPlanarGeometryPolygonCollection.h/.inl,
//      hkcdPlanarGeometryPrimitivesCollection.h/.inl, Common/Base/Algorithm/Sort/hkSort.h:180,250 + hkSort.inl:142;
//      PC_PDB_2019 0x141fd7d80 (names and layouts)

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
    // src: PC_PDB_2019 hkcdPlanarGeometryPrimitives::Collection<28> (size 0xd90);
    //      Havok 2013.2 hkcdPlanarGeometryPrimitivesCollection.h/.inl
    template<> class Collection<28> : public hkReferencedObject
    {
    public:
        hkArray<int,hkContainerHeapAllocator> m_storage;   // 0x10
        unsigned int m_primaryBitmap;                      // 0x20
        unsigned int m_secondaryBitmaps[26];               // 0x24
        unsigned int m_freeBlocks[26][32];                 // 0x8c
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
    };
}

// src: PC_PDB_2019 hkcdPlanarGeometryPlanesCollection (size 0x40);
//      Havok 2013.2 hkcdPlanarGeometryPlanesCollection.h/.inl:12-25,66-88
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
    enum Bounds
    {
        BOUND_POS_X = 0,
        BOUND_NEG_X = 1,
        BOUND_POS_Y = 2,
        BOUND_NEG_Y = 3,
        BOUND_POS_Z = 4,
        BOUND_NEG_Z = 5,
        NUM_BOUNDS  = 6
    };

    hkVector4f m_offsetAndScale;                                                     // 0x10
    hkArray<hkcdPlanarGeometryPrimitives::Plane,hkContainerHeapAllocator> m_planes;   // 0x20
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;                 // 0x30
    hkCriticalSection* m_criticalAccess;                                             // 0x38

    __forceinline void getPlane(PlaneId planeId, Plane& planeOut) const
    {
        const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
        const Plane& p = m_planes[idx];
        if ( planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG )
        {
            planeOut.setOpposite(p);
        }
        else
        {
            planeOut = p;
        }
    }
    __forceinline const hkVector4& getPositionOffset() const { return m_offsetAndScale; }
    __forceinline const hkSimdReal getPositionScale() const { return m_offsetAndScale.getComponent<3>(); }
    __forceinline void convertFixedPosition(hkIntVectorParameter vSrc, hkVector4& vDst) const
    {
        hkSimdReal invScale; invScale.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(m_offsetAndScale.getComponent<3>());
        hkVector4 v;         vSrc.convertS32ToF32(v);
        v.mul(invScale);
        vDst.setAdd(v, m_offsetAndScale);
    }
};

// src: PC_PDB_2019 hkcdPlanarGeometryPolygonCollection (size 0xd90);
//      Havok 2013.2 hkcdPlanarGeometryPolygonCollection.h/.inl:26-42,86,153-163
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant
    {
    };
    struct Polygon
    {
        typedef hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
        __forceinline PlaneId getSupportPlaneId() const { return PlaneId(m_supportId & 0xfffffff); }
        __forceinline PlaneId getBoundaryPlaneId(int i) const { return PlaneId((&m_supportId)[1 + (i << 1)] & 0xfffffff); }
        unsigned int m_materialId;   // 0x0
        unsigned int m_posCellId;    // 0x4
        unsigned int m_negCellId;    // 0x8
        unsigned int m_supportId;    // 0xc
    };
    typedef hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    __forceinline const Polygon& getPolygon(PolygonId polyId) const { return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]); }
    __forceinline int getNumBoundaryPlanes(PolygonId polyId) const
    {
        const int* planes = &m_storage[polyId.value() + 3];
        int count = 0;
        while ( !(planes[count] & END_PAYLOAD_FLAG) ) { count += 2; }
        return (count >> 1);
    }
};

// src: PC_PDB_2019 hkcdConvexCellsCollection (size 0xd90);
//      Havok 2013.2 hkcdConvexCellsCollection.h/.inl:64,80,91-95
class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    typedef hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    struct Cell
    {
        __forceinline PolygonId getBoundaryPolygonId(int i) const { return PolygonId((&m_flags)[1 + i] & PAYLOAD_MASK); }
        unsigned int m_userData;   // 0x0
        unsigned int m_flags;      // 0x4
    };
    struct CellIdDiscriminant
    {
    };
    typedef hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant> CellId;
    __forceinline const Cell& getCell(CellId cellId) const { return *reinterpret_cast<const Cell*>(&m_storage[cellId.value()]); }
    static const int FLAGS_OFFSET = 1;
    __forceinline int getNumBoundaryPolygons(CellId cellId) const
    {
        const int* polys = &m_storage[cellId.value() + FLAGS_OFFSET];
        int count = 0;
        while ( !(polys[count++] & END_PAYLOAD_FLAG) ) {}
        return count - 1;
    }
};

// src: PC_PDB_2019 hkcdConvexCellsTree<Cell, CellId, hkcdConvexCellsCollection> (size 0x28)
template<> class hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection> : public hkcdPlanarEntity
{
public:
    hkRefPtr<hkcdConvexCellsCollection> m_cells;   // 0x18
    hkRefPtr<hkcdPlanarGeometry> m_mesh;           // 0x20
};

// src: PC_PDB_2019 hkcdPlanarGeometry (size 0x30);
//      Havok 2013.2 hkcdPlanarGeometry.h/.inl:14,27,41
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
    struct VertexStorage;
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;     // 0x18
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;     // 0x20
    hkRefPtr<hkcdPlanarGeometry::VertexStorage> m_vertices;    // 0x28
    __forceinline const Polygon& getPolygon(PolygonId polyId) const { return m_polys->getPolygon(polyId); }
    __forceinline int getNumBoundaryPlanes(PolygonId polyId) const { return m_polys->getNumBoundaryPlanes(polyId); }
    __forceinline const hkcdPlanarGeometryPlanesCollection* getPlanesCollection() const { return m_planes; }
};

// src: PC_PDB_2019 hkcdConvexCellsTree3D (size 0x48);
//      Havok 2013.2 hkcdConvexCellsTree3D.h:77
class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection>
{
public:
    typedef hkcdConvexCellsCollection::Cell Cell;
    typedef hkcdConvexCellsCollection::CellId CellId;
    typedef hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    typedef hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    typedef hkcdPlanarGeometry::Polygon Polygon;

    __forceinline const Cell& getCell(CellId cellId) const;
    void computeCellVertices(CellId cellId, hkArray<hkVector4>& verticesPos, bool useFastConversion = false) const;

    hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> m_boundingPolys[6];   // 0x28
    bool m_buildCellConnectivity;                                                                             // 0x40
};

// src: Havok 2013.2 hkcdConvexCellsTree3D.inl:12
__forceinline const hkcdConvexCellsTree3D::Cell& hkcdConvexCellsTree3D::getCell(CellId cellId) const { return m_cells->getCell(cellId); }

// src: Havok 2013.2 Common/Base/Algorithm/Sort/hkSort.h:180,195,250,394 + hkSort.inl:142
namespace hkAlgorithm
{
    template<typename T, typename L>
    void __cdecl quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template<typename T, typename L>
    __forceinline void __cdecl quickSort(T* pArr, int iSize, L cmpLess)
    {
        if (iSize > 1)
        {
            int low = 0;
            int high = iSize - 1;
            quickSortRecursive(pArr, low, high, cmpLess);
        }
    }

    template <typename T, typename Eq>
    __forceinline int removeDuplicatesFromSortedList(T* __restrict elements, int numElements, Eq eq)
    {
        if ( !numElements )
        {
            return 0;
        }

        int prev = 0;
        for (int crt = 1; crt < numElements; crt++)
        {
            if ( !eq(elements[prev], elements[crt]) )
            {
                elements[++prev] = elements[crt];
            }
        }

        return prev + 1;
    }
}
#define hkSort hkAlgorithm::quickSort

// src: Havok 2013.2 hkcdConvexCellsTree3D.cpp:501-519
namespace hkcdConvexCellsTreeImpl
{
    hkBool32 __cdecl vectorLess(hkIntVectorParameter vA, hkIntVectorParameter vB);   // hkcdConvexCellsTreeImpl::vectorLess

    __forceinline hkBool32 __cdecl vectorEq(hkIntVectorParameter vA, hkIntVectorParameter vB)
    {
        return vA.compareEqualS32(vB).horizontalAnd<3>().anyIsSet();
    }
}

// src: Havok 2013.2 Geometry/Collide/DataStructures/Planar/ConvexCellsTree/hkcdConvexCellsTree3D.cpp:524-596;
//      PC_PDB_2019 0x141fd7d80
void hkcdConvexCellsTree3D::computeCellVertices(CellId cellId, hkArray<hkVector4>& verticesPos, bool useFastConversion) const
{
    const Cell& cell    = getCell(cellId);
    const int numFaces  = m_cells->getNumBoundaryPolygons(cellId);

    hkInplaceArray<hkIntVector, 128> vtxIds;
    for (int fi = 0; fi < numFaces; fi++)
    {
        const PolygonId faceId      = cell.getBoundaryPolygonId(fi);
        const Polygon& face         = m_mesh->getPolygon(faceId);
        const int numEdges          = m_mesh->getNumBoundaryPlanes(faceId);
        const hkUint32 supportId    = face.getSupportPlaneId().value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);

        hkUint32 prevPlaneId    = face.getBoundaryPlaneId(numEdges - 1).value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
        hkIntVector* vbPtr      = vtxIds.expandBy(numEdges);
        for (int crt = 0; crt < numEdges; crt++)
        {
            const hkUint32 crtPlaneId   = face.getBoundaryPlaneId(crt).value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
            hkIntVector v;              v.set(supportId, prevPlaneId, crtPlaneId, 0);
            vbPtr[crt].setSortS32<3, HK_SORT_ASCENDING>(v);
            prevPlaneId = crtPlaneId;
        }
    }

    hkSort(vtxIds.begin(), vtxIds.getSize(), hkcdConvexCellsTreeImpl::vectorLess);
    const int numVerts = hkAlgorithm::removeDuplicatesFromSortedList(vtxIds.begin(), vtxIds.getSize(), hkcdConvexCellsTreeImpl::vectorEq);
    vtxIds.setSize(numVerts);

    verticesPos.setSize(numVerts);
    Plane planes[3];
    const PlanesCollection* planesCol = m_mesh->getPlanesCollection();

    hkDouble64 doubleBuff[4]; hkFloat32 realBuff[4];
    hkVector4 offset                    = planesCol->getPositionOffset();
    hkVector4d offsetD;                 offset.store<4, HK_IO_NATIVE_ALIGNED>(doubleBuff); offsetD.load<4, HK_IO_NATIVE_ALIGNED>(doubleBuff);
    hkSimdReal scale                    = planesCol->getPositionScale();
    hkSimdDouble64 scaleD;              scaleD.setFromFloat(scale.getReal());
    if ( useFastConversion )
    {
        scaleD.setReciprocal(scaleD);
    }

    for (int vi = numVerts - 1; vi >= 0; vi--)
    {
        hkIntVector vtx = vtxIds[vi];
        planesCol->getPlane(PlaneId(vtx.getComponent<0>()), planes[0]);
        planesCol->getPlane(PlaneId(vtx.getComponent<1>()), planes[1]);
        planesCol->getPlane(PlaneId(vtx.getComponent<2>()), planes[2]);

        hkVector4& vPos = verticesPos[vi];

        if ( useFastConversion )
        {
            hkVector4d fvd;
            hkcdPlanarGeometryPredicates::approximateIntersectionFast(planes, fvd);
            fvd.mul(scaleD); fvd.add(offsetD); fvd.store<4, HK_IO_NATIVE_ALIGNED>(realBuff);
            vPos.load<4, HK_IO_NATIVE_ALIGNED>(realBuff);
        }
        else
        {
            hkcdPlanarGeometryPredicates::approximateIntersection(planes, vtx);
            planesCol->convertFixedPosition(vtx, vPos);
        }
    }
}
