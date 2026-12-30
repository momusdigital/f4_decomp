#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"

// Layouts: hkcdPlanarGeometry from PC_PDB_2019 (size 48, m_planes, m_polys, m_vertices); the collections and the
// polygon record are reasoned from the accesses in this function.

namespace hkcdPlanarGeometryPrimitives
{
    template<int B> class Collection : public hkReferencedObject
    {
    public:
        hkArray<int> m_storage;
        unsigned m_primaryBitmap;
        unsigned m_secondaryBitmaps[B-2];
        unsigned m_freeBlocks[B-2][32];

        // Next allocated primitive after id (0 at the end).  src: reasoned name
        unsigned getNextAllocatedId(unsigned id) const
        {
            const int* data = m_storage.begin();
            const unsigned limit = m_storage.getSize() - 4;
            do
            {
                 const unsigned start = id;
                const int* record = &data[int(start)];
                hkUlong offset = start;
                if (!(*record & 0x80000000u))
                {
                    do { ++id; } while (!(data[offset++] & 0x40000000));
                }
                else
                    id = unsigned(start) + record[2];
            } while (id < limit && (data[int(id)] & 0x80000000u));
            return id < limit ? id : 0;
        }
    };
}

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant {};
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
    // src: reasoned names (record layout from the accesses)
    struct Polygon
    {
        unsigned m_materialId;
        unsigned m_posCellId;
        unsigned m_negCellId;
        unsigned m_supportId;
        unsigned m_boundaries[2];  // boundary plane id and vertex id per edge, repeated

        int getBoundaryPlaneId(int i) const
        {
            return m_boundaries[2 * i] & hkcdPlanarGeometryPrimitives::PLANE_ID_MASK;
        }
        void setVertexId(int i, int index)
        {
            using namespace hkcdPlanarGeometryPrimitives;
            unsigned& v = m_boundaries[2 * i + 1];
            v = (v & ~PLANE_ID_MASK) | (index & PLANE_ID_MASK);
        }
    };
    Polygon& accessPolygon(PolygonId id)
    {
        return *reinterpret_cast<Polygon*>(&m_storage[int(id.value())]);
    }
    int getNumBoundaryPlanes(PolygonId id) const
    {
        const int* first = &m_storage[int(id.value())+3];
        int words = 0;
        while (!(first[words] & 0x20000000))
            words += 2;
        return words >> 1;
    }
    PolygonId getNextPolygonId(PolygonId id) const
    {
        return PolygonId(getNextAllocatedId(id.valueUnchecked()));
    }
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    hkVector4f m_offsetAndScale;
    hkArray<Plane> m_planes;
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
    hkCriticalSection* m_criticalAccess;

    // src: PC_PDB_2019 0x141f1db20
    __forceinline void getPlane(hkcdPlanarGeometryPrimitives::PlaneId planeId, Plane& planeOut) const
    {
        using namespace hkcdPlanarGeometryPrimitives;
        const int id = int(planeId.value());
        const Plane& src = m_planes[id & ~FLIPPED_PLANE_FLAG];
        if (id & FLIPPED_PLANE_FLAG)
            planeOut.setOpposite(src);
        else
            planeOut = src;
    }
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d>
    {
    public:
        using hkReferencedObject::operator new;
        using hkReferencedObject::operator delete;
    };
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
    hkRefPtr<VertexStorage> m_vertices;
    void recomputeVerticesCache(int nbEstimatedVertices);
};

// src: PC_PDB_2019 0x141f127e0
void hkcdPlanarGeometry::recomputeVerticesCache(int nbEstimatedVertices)
{
    using namespace hkcdPlanarGeometryPrimitives;
    const hkcdPlanarGeometryPlanesCollection& collection = *m_planes;
    if (!m_vertices.val())
        m_vertices.setAndDontIncrementRefCount(new VertexStorage);
    m_vertices->setSize(0);
    if (nbEstimatedVertices > 0)
        m_vertices->reserve(nbEstimatedVertices);

    Plane planes[3];
    typedef hkcdPlanarGeometryPolygonCollection Polys;
    Polys::PolygonId id = m_polys->getNextPolygonId(Polys::PolygonId::invalid());
    while (id.valueUnchecked())
    {
        const unsigned index = id.valueUnchecked();
        Polys::Polygon& polygon = m_polys->accessPolygon(Polys::PolygonId(index));
        const int count = m_polys->getNumBoundaryPlanes(Polys::PolygonId(index));
        const int support = polygon.m_supportId & PLANE_ID_MASK;
        int previous = polygon.getBoundaryPlaneId(count - 1);
        collection.getPlane(PlaneId(support), planes[0]);
        for (int i = 0; i < count; ++i)
        {
            const PlaneId current(polygon.getBoundaryPlaneId(i));
            collection.getPlane(PlaneId(previous), planes[1]);
            collection.getPlane(current, planes[2]);
            hkVector4d& out = m_vertices->expandOne();
            hkcdPlanarGeometryPredicates::approximateIntersectionFast(planes, out);
            polygon.setVertexId(i, m_vertices->getSize() - 1);
            previous = current.value();
        }
        id = m_polys->getNextPolygonId(id);
    }
}
