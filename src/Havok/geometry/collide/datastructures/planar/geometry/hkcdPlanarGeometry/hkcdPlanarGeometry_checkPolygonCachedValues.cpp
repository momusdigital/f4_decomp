// src: PC_PDB_2019 0x141f11430 (geometry/hkcdplanargeometry.cpp:1145-1175)
// src: Havok 2014.1.0 (Geometry/Collide/DataStructures/Planar/Geometry/hkcdPlanarGeometry.h/.inl, hkcdPlanarGeometryPolygonCollection.h/.inl, hkcdPlanarGeometryPlanesCollection.h/.inl, hkcdPlanarEntity.h)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntity.h"
#include "types/hkcdPlanarEntityDebugger.h"

namespace hkcdPlanarGeometryPrimitives {
    template<int V0> class Collection;
}
class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;


namespace hkcdPlanarGeometryPrimitives {
    // Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h:19 (size 0xd90)
    template<> class Collection<28> : public hkReferencedObject
    {
    public:
        hkArray<int, hkContainerHeapAllocator> m_storage; // 0x10
        unsigned int m_primaryBitmap; // 0x20
        unsigned int m_secondaryBitmaps[26]; // 0x24
        unsigned int m_freeBlocks[26][32]; // 0x8c
    };
}

// Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h:17 (size 0xd90)
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant {};
    struct VertexIdDiscriminant {};
    enum { END_PAYLOAD_BIT = 29, END_PAYLOAD_FLAG = 1 << END_PAYLOAD_BIT, BLOCK_FLAGS_MASK = (unsigned int)(-1 << END_PAYLOAD_BIT), PAYLOAD_MASK = ~BLOCK_FLAGS_MASK };
    typedef hkHandle<unsigned int, 0, PolygonIdDiscriminant> PolygonId;
    typedef hkHandle<unsigned int, PAYLOAD_MASK, VertexIdDiscriminant> VertexId;
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

    // 2014 SDK hkcdPlanarGeometryPolygonCollection.inl:153-163
    __forceinline int getNumBoundaryPlanes(PolygonId polyId) const
    {
        const int* planes = &m_storage[polyId.value() + 3];
        int count = 0;
        while (!(planes[count] & END_PAYLOAD_FLAG))
        {
            count += 2;
        }
        return (count >> 1);
    }

    // 2014 SDK hkcdPlanarGeometryPolygonCollection.inl:12-63,86-90
    struct Polygon
    {
        __forceinline PlaneId getSupportPlaneId() const
        {
            return PlaneId(m_supportId & PAYLOAD_MASK);
        }
        __forceinline PlaneId getBoundaryPlaneId(int i) const
        {
            return PlaneId((&m_supportId)[1 + (i << 1)] & PAYLOAD_MASK);
        }
        __forceinline VertexId getVertexId(int i) const
        {
            return VertexId((&m_supportId)[2 + (i << 1)] & PAYLOAD_MASK);
        }
        unsigned int m_materialId;
        unsigned int m_posCellId;
        unsigned int m_negCellId;
        unsigned int m_supportId;
    };

    __forceinline const Polygon& getPolygon(PolygonId polyId) const
    {
        return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]);
    }
};


// Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h:21 (size 0x40)
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    hkVector4f m_offsetAndScale; // 0x10
    hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> m_planes; // 0x20
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache; // 0x30
    hkCriticalSection* m_criticalAccess; // 0x38

    // 2014 SDK hkcdPlanarGeometryPlanesCollection.inl:12-25
    __forceinline void getPlane(hkcdPlanarGeometryPrimitives::PlaneId planeId, hkcdPlanarGeometryPrimitives::Plane& planeOut) const
    {
        const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
        const hkcdPlanarGeometryPrimitives::Plane& p = m_planes[idx];
        if (planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)
        {
            planeOut.setOpposite(p);
        }
        else
        {
            planeOut = p;
        }
    }
};

// Havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h:18 (size 0x30)
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d, hkContainerHeapAllocator>
    {
    };

    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
    typedef hkcdPlanarGeometryPolygonCollection::VertexId VertexId;
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

    void checkPolygonCachedValues(const PolygonId& polyId);

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes; // 0x18
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys; // 0x20
    hkRefPtr<VertexStorage> m_vertices; // 0x28
};

extern const char str_DataStructures_Planar_Geometry_hkcdPlana[];

void hkcdPlanarGeometry::checkPolygonCachedValues(const PolygonId& polyId)
{
    const hkcdPlanarGeometryPolygonCollection::Polygon& poly = m_polys->getPolygon(polyId);
    const int numBounds = m_polys->getNumBoundaryPlanes(polyId);
    const hkcdPlanarGeometryPlanesCollection* planesCollection = m_planes;

    PlaneId prevPlaneId = poly.getBoundaryPlaneId(numBounds - 1);
    Plane planes[3];
    planesCollection->getPlane(poly.getSupportPlaneId(), planes[0]);

    for (int i = 0; i < numBounds; i++)
    {
        const PlaneId crtPlaneId = poly.getBoundaryPlaneId(i);
        const VertexId vId = poly.getVertexId(i);

        planesCollection->getPlane(prevPlaneId, planes[1]);
        planesCollection->getPlane(crtPlaneId, planes[2]);
        const hkVector4d& vPos = (*m_vertices)[vId.value()];
        hkVector4d vCheck;
        hkcdPlanarGeometryPredicates::approximateIntersectionFast(planes, vCheck);

        if (vCheck.distanceTo(vPos).isGreater(hkSimdDouble64::fromFloat(2.0)))
        {
            {
                char reportBuf[512];
                hkErrStream ostr(reportBuf, sizeof(reportBuf));
                ostr << "Invalid caches value!!";
                hkError::messageReport(-1, reportBuf, str_DataStructures_Planar_Geometry_hkcdPlana, 1169);
            }
            __debugbreak();
        }

        prevPlaneId = crtPlaneId;
    }
}
