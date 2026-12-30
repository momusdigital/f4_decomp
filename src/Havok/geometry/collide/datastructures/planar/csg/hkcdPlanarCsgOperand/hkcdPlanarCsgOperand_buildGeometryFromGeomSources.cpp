// src: Havok 2013.2 Geometry/Collide/DataStructures/Planar/CSG/hkcdPlanarCsgOperand.cpp:23-83,346-508 (SrcPoly, buildGeometryFromGeomSources)
// src: Havok 2014.1.0 SDK hkcdPlanarCsgOperand.h/.inl, hkcdPlanarGeometry.h/.inl, hkcdPlanarSolid.h/.inl,
//      hkcdConvexCellsTree3D.h/.inl, hkcdPlanarGeometryBooleanUtil.h, hkcdPlanarGeometryPolygonCollection.h/.inl,
//      hkcdPlanarGeometryPrimitives.h, hkcdPlanarGeometryPrimitivesCollection.h, hkFreeListArray.h/.inl, hkSort.h/.inl
// src: PC_PDB_2019 0x141efbe50 (names, layouts, 2014.1 adaptations)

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
class hkcdPlanarCsgOperand;
class hkcdPlanarGeometry;
class hkcdPlanarGeometryBooleanUtil;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;
class hkcdPlanarSolid;

// src: Havok 2014.1.0 Common/Base/Algorithm/Sort/hkSort.h:180,195 + hkSort.inl:142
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
}
#define hkSort hkAlgorithm::quickSort

// src: Havok 2014.1.0 Common/Base/Container/FreeListArray/hkFreeListArray.h/.inl
template <typename VALUE_TYPE, typename INDEX_TYPE, int GROWTH>
class hkFreeListArray
{
public:
    __forceinline hkFreeListArray() : m_firstFree(-1) {}
protected:
    hkArray<VALUE_TYPE> m_elements;
    hkInt32 m_firstFree;
};



// src: Havok 2014.1.0 hkcdPlanarGeometryPrimitivesCollection.h:19 (size 0xd90)
namespace hkcdPlanarGeometryPrimitives {
    template<> class Collection<28> : public hkReferencedObject
    {
    public:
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

        __forceinline Collection() {}
        void clear();

        hkArray<int, hkContainerHeapAllocator> m_storage;   // 0x10
        unsigned int m_primaryBitmap;                       // 0x20
        unsigned int m_secondaryBitmaps[26];                // 0x24
        unsigned int m_freeBlocks[26][32];                  // 0x8c
    };
}

// src: Havok 2014.1.0 hkcdPlanarGeometryPlanesCollection.h:21 (size 0x40)
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    hkVector4f m_offsetAndScale;                                            // 0x10
    hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> m_planes; // 0x20
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;        // 0x30
    hkCriticalSection* m_criticalAccess;                                    // 0x38

    __forceinline int getNumPlanes() const { return m_planes.getSize(); }
};

// src: Havok 2014.1.0 hkcdPlanarGeometryPolygonCollection.h/.inl (size 0xd90)
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant {};
    typedef hkHandle<unsigned int, 0, PolygonIdDiscriminant> PolygonId;
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

    struct Polygon
    {
        __forceinline PlaneId getSupportPlaneId() const { return PlaneId(m_supportId & PAYLOAD_MASK); }

        unsigned int m_materialId;   // 0x0
        unsigned int m_posCellId;    // 0x4
        unsigned int m_negCellId;    // 0x8
        unsigned int m_supportId;    // 0xc
    };

    __forceinline const Polygon& getPolygon(PolygonId polyId) const
    {
        return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]);
    }
};

// src: Havok 2014.1.0 hkcdConvexCellsCollection.h (size 0xd90)
class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct CellIdDiscriminant {};
    typedef hkHandle<unsigned int, 0, CellIdDiscriminant> CellId;
    struct Cell
    {
        unsigned int m_userData;   // 0x0
        unsigned int m_flags;      // 0x4
    };
};

// src: Havok 2014.1.0 hkcdConvexCellsTree.h:24 (size 0x28)
template<> class hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection> : public hkcdPlanarEntity
{
public:
    hkRefPtr<hkcdConvexCellsCollection> m_cells;   // 0x18
    hkRefPtr<hkcdPlanarGeometry> m_mesh;           // 0x20
};

// src: Havok 2014.1.0 hkcdPlanarGeometry.h/.inl (size 0x30)
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
    typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

    struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d, hkContainerHeapAllocator>
    {
    };

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;    // 0x18
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;    // 0x20
    hkRefPtr<VertexStorage> m_vertices;                       // 0x28

    __forceinline void* __cdecl operator new(hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));
        return b;
    }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }

    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planesCollection = 0, int initialPolyCapacity = 0, hkcdPlanarEntityDebugger* debugger = 0);
    virtual ~hkcdPlanarGeometry();

    void appendGeometryPolygons(const hkcdPlanarGeometry& srcGeom, const hkArray<PolygonId>& srcPolygonIds, bool flipWinding, hkArray<PolygonId>& dstPolygonIds, int materialOffset = 0);

    __forceinline const Polygon& getPolygon(PolygonId polyId) const { return m_polys->getPolygon(polyId); }
};

// src: Havok 2014.1.0 hkcdConvexCellsTree3D.h/.inl (size 0x48)
class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection>
{
public:
    typedef hkcdConvexCellsCollection::Cell Cell;
    typedef hkcdConvexCellsCollection::CellId CellId;
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

    __forceinline void* __cdecl operator new(hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)));
        return b;
    }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }

    hkcdConvexCellsTree3D(hkcdPlanarGeometry* geom, bool buildCellConnectivity = false);

    void buildFromSolid(hkcdPlanarSolid* solid);
    void collectSolidCells(hkArray<CellId>& solidCellIdsOut) const;
    void extractBoundaryPolygonsFromCellIds(const hkArray<CellId>& cellIds, hkcdPlanarGeometry& boundaryGeomOut, hkArray<PolygonId>& boundaryPolyIdsOut);

    __forceinline bool hasManifoldCells() const { return m_buildCellConnectivity; }

    PolygonId m_boundingPolys[6];    // 0x28
    bool m_buildCellConnectivity;    // 0x40
};

// src: Havok 2014.1.0 hkcdPlanarSolid.h/.inl (size 0x30)
class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    struct NodeIdDiscriminant {};
    typedef hkHandle<unsigned int, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

    struct NodeStorage : public hkReferencedObject {};

    struct ArraySlot
    {
        hkUint32 m_offset;
        hkUint32 m_size;
    };
    struct ArrayIdDiscriminant {};
    typedef hkHandle<hkUint32, 0xFFFFFFFFU, ArrayIdDiscriminant> ArrayId;

    struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
    public:
        __forceinline ArrayMgr() { clear(); }
        virtual ~ArrayMgr();
    protected:
        hkFreeListArray<ArraySlot, ArrayId, 128> m_arrays;
    };

    __forceinline const NodeId getRootNodeId() const { return m_rootNodeId; }

    __forceinline void classifyPolygons(hkcdPlanarGeometry& polySoup, const hkArray<PolygonId>& polygonsIn,
                                        hkArray<PolygonId>& insidePieces, hkArray<PolygonId>& boundaryPieces, hkArray<PolygonId>& outsidePieces, ArrayMgr* arrayMgr = 0) const
    {
        if (arrayMgr == 0)
        {
            ArrayMgr localArrayMgr;
            classifyPolygons(polySoup, getRootNodeId(), polygonsIn, insidePieces, boundaryPieces, outsidePieces, localArrayMgr);
        }
        else
        {
            classifyPolygons(polySoup, getRootNodeId(), polygonsIn, insidePieces, boundaryPieces, outsidePieces, *arrayMgr);
        }
    }

protected:
    void classifyPolygons(hkcdPlanarGeometry& polySoup, NodeId nodeId, const hkArray<PolygonId>& polygonsIn,
                          hkArray<PolygonId>& insidePieces, hkArray<PolygonId>& boundaryPieces, hkArray<PolygonId>& outsidePieces, ArrayMgr& arrayMgr) const;

public:
    hkRefPtr<NodeStorage> m_nodes;                                          // 0x18
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;            // 0x20
    NodeId m_rootNodeId;                                                    // 0x28
};

// src: Havok 2014.1.0 hkcdPlanarGeometryBooleanUtil.h:62
class hkcdPlanarGeometryBooleanUtil
{
public:
    typedef hkcdPlanarGeometry::PolygonId PolygonId;

    static void __cdecl addCoplanarPolygonsToMesh(hkcdPlanarGeometry& workingGeom, const hkArray<PolygonId>& coplanarPolysIn, int numPolysOfA, hkArray<PolygonId>& meshPolysOut);
};

// src: Havok 2014.1.0 hkcdPlanarCsgOperand.h/.inl (size 0x40)
class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    typedef hkcdPlanarGeometry::PlaneId PlaneId;
    typedef hkcdPlanarGeometry::PolygonId PolygonId;

    struct GeomSource
    {
        hkRefPtr<hkcdPlanarGeometry> m_geometry;   // 0x0
        int m_materialOffset;                      // 0x8
        int m_numMaterialIds;                      // 0xc
        unsigned int m_flipPolygons;               // 0x10
    };

    hkRefPtr<hkcdPlanarGeometry> m_geometry;           // 0x10
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;   // 0x18
    hkRefPtr<hkcdPlanarSolid> m_solid;                 // 0x20
    hkArray<GeomSource> m_geomSources;                 // 0x28
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;         // 0x38

    __forceinline void setGeometry(hkcdPlanarGeometry* geom) { m_geometry = geom; }
    __forceinline hkcdConvexCellsTree3D* accessRegions() { return m_regions; }
    __forceinline hkArray<GeomSource>& accessGeometrySources() { return m_geomSources; }
    const hkcdPlanarGeometryPlanesCollection* getPlanesCollection() const;
    __forceinline hkcdPlanarGeometryPlanesCollection* accessPlanesCollection()
    {
        const hkcdPlanarGeometryPlanesCollection* planesCol = getPlanesCollection();
        return const_cast<hkcdPlanarGeometryPlanesCollection*>(planesCol);
    }

    void createGeometryFromGeometrySource(int sourceIdx, hkcdPlanarGeometry* geomOut, hkUint32 nbOriginalPlanes, hkArray<PolygonId>& polyIdsOut, hkArray<int>& planeRemapTableOut);
    void buildGeometryFromGeomSources(bool useStandardClassify, bool intersectCoplanarPolygons);
};

// src: Havok 2013.2 hkcdPlanarCsgOperand.cpp:23-83; PC_PDB_2019 0x141eff770, 0x141effd50, 0x141f04df0
namespace hkcdOperandImpl
{
    typedef hkcdPlanarGeometry::PlaneId PlaneId;
    typedef hkcdPlanarGeometry::PolygonId PolygonId;

    struct SrcPoly
    {
        __forceinline void set(PolygonId polyId, PlaneId planeId, int polySource)
        {
            const hkUint32 uId = ((planeId.valueUnchecked() & ~(hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)) << 1);
            m_uid = uId | (polySource & 1);
            m_polyId = polyId;
        }

        PolygonId m_polyId;
        hkUint32 m_uid;
    };

    void __cdecl buildBSPsFromGeometryPlanes(hkcdPlanarGeometry* geomIn, const hkArray<PolygonId>& boundaryPolyIds, const hkcdPlanarGeometryPlanesCollection* planesCollection, void* cells, hkArray< hkRefPtr<hkcdPlanarSolid> >& BSPsOut);
    void __cdecl classifyPolygons(hkcdPlanarGeometry& geomIn, const hkArray< hkRefPtr<hkcdPlanarSolid> >& BSPsIn, const hkArray<PolygonId>& polyIdsIn, hkArray<PolygonId>& polyIdsOnBoundaryOut);
    bool __cdecl hkcdOperandImpl_SrcPoly_less(const SrcPoly& pa, const SrcPoly& pb);
}

// src: Havok 2014.1.0 hkMonitorStream / hkTimerEntry layout; inlined HK_TIMER_BEGIN/HK_TIMER_END expansion
struct hkTimerEntry { const char* m_label; unsigned int m_ticks; };
struct hkMonitorStreamHolder { unsigned __int64 m_start; hkTimerEntry* m_cursor; unsigned __int64 m_pad; hkTimerEntry* m_end; };
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
inline void hkTimerRecord(hkMonitorStreamHolder* stream, const char* label)
{
    if (stream->m_cursor < stream->m_end)
    {
        hkTimerEntry* entry = stream->m_cursor;
        entry->m_label = label;
        entry->m_ticks = (unsigned int)__rdtsc();
        stream->m_cursor = entry + 1;
    }
}

// src: Havok 2013.2 Geometry/Collide/DataStructures/Planar/CSG/hkcdPlanarCsgOperand.cpp:346-508;
//      Havok 2014.1.0 hkcdPlanarCsgOperand.h (removed srcDanglingPolyIds, m_cutoutSolid, GeomExtraInfos, removeGeometrySources);
//      PC_PDB_2019 0x141efbe50
void hkcdPlanarCsgOperand::buildGeometryFromGeomSources(bool useStandardClassify, bool intersectCoplanarPolygons)
{
    typedef hkcdOperandImpl::SrcPoly SrcPoly;

    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance), "TtBuild geometry");

    // Create the output geometry
    hkcdPlanarGeometry tmpGeom(accessPlanesCollection());
    hkArray<PolygonId> currentPolyIds;

    // Add all the geometry sources
    hkArray<hkcdPlanarCsgOperand::GeomSource>& geomSources = accessGeometrySources();
    const int nbGeomSrc = geomSources.getSize();

    hkArray< hkRefPtr<hkcdPlanarSolid> > boundaryPlaneBSPs;
    if ( !useStandardClassify )
    {
        // First, get the boundary polygons
        hkRefPtr<hkcdConvexCellsTree3D> cells = accessRegions();
        if ( !cells || !cells->hasManifoldCells() )
        {
            hkcdPlanarGeometry* geom = new hkcdPlanarGeometry(accessPlanesCollection(), 0);
            cells.setAndDontIncrementRefCount(new hkcdConvexCellsTree3D(geom, true));
            geom->removeReference();
            cells->buildFromSolid(m_solid);
        }
        hkArray<hkcdConvexCellsTree3D::CellId> solidCellIds;
        cells->collectSolidCells(solidCellIds);
        hkArray<PolygonId> boundaryPolyIds;
        hkcdPlanarGeometry boundaryGeometry(accessPlanesCollection());
        cells->extractBoundaryPolygonsFromCellIds(solidCellIds, boundaryGeometry, boundaryPolyIds);

        // for each non empty planes, build a BSP tree
        hkcdOperandImpl::buildBSPsFromGeometryPlanes(&boundaryGeometry, boundaryPolyIds, getPlanesCollection(), cells, boundaryPlaneBSPs);
    }

    const hkUint32 nbOriginalPlanes = getPlanesCollection()->getNumPlanes();

    hkArray<PolygonId> danglingPolysIds;
    hkArray<PolygonId> srcPolyIds, insidePolyIds, boundaryPolyIds, outsidePolyIds, newPolyIds;
    for (int s = 0 ; s < nbGeomSrc ; s++)
    {
        // Create a unique temporary instance of the ith geom source for the operand planes collection
        hkRefPtr<hkcdPlanarGeometry> geomSrc;
        geomSrc.setAndDontIncrementRefCount(new hkcdPlanarGeometry(accessPlanesCollection()));
        hkArray<int> remapTable;
        createGeometryFromGeometrySource(s, geomSrc, nbOriginalPlanes, srcPolyIds, remapTable);

        // Classify the (non dangling) polys of the source against the solid
        if ( useStandardClassify )
        {
            m_solid->classifyPolygons(*geomSrc, srcPolyIds, insidePolyIds, boundaryPolyIds, outsidePolyIds);
        }
        else
        {
            // This (more complicated) classify handles the inverted geom sources cases
            hkcdOperandImpl::classifyPolygons(*geomSrc, boundaryPlaneBSPs, srcPolyIds, boundaryPolyIds);
        }

        // Add polys on the boundary to the mesh
        tmpGeom.appendGeometryPolygons(*geomSrc, boundaryPolyIds, false, newPolyIds);

        // For all coplanar polys, cut them to avoid overlapping and add them to the retained poly list
        if ( intersectCoplanarPolygons )
        {
            // Sort new and current polys by support plane Ids
            hkArray<SrcPoly> newPolys;
            const int numNewPolys = newPolyIds.getSize();
            newPolys.setSize(numNewPolys);
            for (int k = 0; k < numNewPolys; k++)
            {
                const PolygonId polyId = newPolyIds[k];
                const PlaneId supportId = tmpGeom.getPolygon(polyId).getSupportPlaneId();
                newPolys[k].set(polyId, supportId, 0);
            }
            hkArray<SrcPoly> currPolys;
            const int numCurrPolys = currentPolyIds.getSize();
            currPolys.setSize(numCurrPolys);
            for (int k = 0; k < numCurrPolys; k++)
            {
                const PolygonId polyId = currentPolyIds[k];
                const PlaneId supportId = tmpGeom.getPolygon(polyId).getSupportPlaneId();
                currPolys[k].set(polyId, supportId, 0);
            }
            hkSort(newPolys.begin(), newPolys.getSize(), hkcdOperandImpl::hkcdOperandImpl_SrcPoly_less);
            hkSort(currPolys.begin(), currPolys.getSize(), hkcdOperandImpl::hkcdOperandImpl_SrcPoly_less);

            // Add only the polygon on the boundary
            int currInd = 0, newInd = 0;
            hkArray<PolygonId> polyIdsOnPlane;
            currentPolyIds.setSize(0);
            while ( newInd < numNewPolys || currInd < numCurrPolys )
            {
                // Choose plane id value as minimum
                hkUint32 currPlaneId;
                if ( (newInd == numNewPolys) || (currInd == numCurrPolys) )
                {
                    currPlaneId = (newInd == numNewPolys) ? currPolys[currInd].m_uid : newPolys[newInd].m_uid;
                }
                else
                {
                    currPlaneId = (currPolys[currInd].m_uid < newPolys[newInd].m_uid) ? currPolys[currInd].m_uid : newPolys[newInd].m_uid;
                }

                // Get all the polys on this plane
                int numSrcPoly = 0;
                polyIdsOnPlane.setSize(0);
                while ( currInd < numCurrPolys && currPolys[currInd].m_uid == currPlaneId ) { polyIdsOnPlane.pushBack(currPolys[currInd].m_polyId); currInd++; numSrcPoly++; }
                while ( newInd < numNewPolys && newPolys[newInd].m_uid == currPlaneId ) { polyIdsOnPlane.pushBack(newPolys[newInd].m_polyId); newInd++; }

                // Add them to the geometry
                hkcdPlanarGeometryBooleanUtil::addCoplanarPolygonsToMesh(tmpGeom, polyIdsOnPlane, numSrcPoly, currentPolyIds);
            }
        }
        else
        {
            // Add simply all the boundary polys, without any self intersection test
            currentPolyIds.append(newPolyIds);
        }
    }

    // Create the new geometry with the final selected polygons
    hkRefPtr<hkcdPlanarGeometry> newGeom;
    newGeom.setAndDontIncrementRefCount(new hkcdPlanarGeometry(accessPlanesCollection()));
    hkArray<PolygonId> tmpPolyIds;
    newGeom->appendGeometryPolygons(tmpGeom, currentPolyIds, false, tmpPolyIds);
    newGeom->appendGeometryPolygons(tmpGeom, danglingPolysIds, false, tmpPolyIds);

    // Set the geometry on the operand
    setGeometry(newGeom);

    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance), str_Et);
}
