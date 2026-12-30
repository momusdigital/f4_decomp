// src: PC_PDB_2019 0x141f0f820 (name, params, unit, layouts)
// src: Havok 2013.2 hkcdPlanarGeometry.cpp:88 hkcdPlanarGeometry::setPlanesCollection (body, statement order, names)
// src: Havok 2014.1.0 hkcdPlanarGeometry.h/.inl, hkcdPlanarGeometryPolygonCollection.h/.inl, hkcdPlanarGeometryPlanesCollection.h/.inl, hkcdPlanarGeometryPrimitivesCollection.h/.inl, hkcdPlanarEntity.h
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif
// src: Havok 2014.1.0 hkSseVector4Comparison_D.inl:9 (static HK_ALIGN16 hkVector4dComparison_maskToComparison)
extern "C" __declspec(align(16)) const __int64 hkVector4dComparison_maskToComparison_hkcdPlanarGeometry[4*2];
#include "hkPlanarPrelude.h"

class hkcdPlanarEntityDebugger;
class hkCriticalSection;

// src: Havok 2014.1.0 hkcdPlanarGeometryPrimitivesCollection.h:19, .inl:20,36,57,233,582
namespace hkcdPlanarGeometryPrimitives
{
    template <int LogMaxN>
    class Collection : public hkReferencedObject
    {
        public:
            enum
            {
                LOG_MIN_BLOCK_SIZE  = 2,
                LOG_MAX_BLOCK_SIZE  = LogMaxN,
                MIN_BLOCK_SIZE      = (1 << LOG_MIN_BLOCK_SIZE),
                MAX_BLOCK_SIZE      = (1 << LOG_MAX_BLOCK_SIZE),
                LOG_MAX_DIVISIONS   = 5,
                MAX_DIVISIONS       = (1 << LOG_MAX_DIVISIONS),
                NUM_SECONDARY_BMPS  = LOG_MAX_BLOCK_SIZE - LOG_MIN_BLOCK_SIZE,

                INVALID_BLOCK_ADDR  = 0,

                END_PAYLOAD_BIT     = LogMaxN           + 1,
                END_BLOCK_BIT       = END_PAYLOAD_BIT   + 1,
                FREE_BLOCK_BIT      = END_BLOCK_BIT     + 1,
                END_PAYLOAD_FLAG    = 1 << END_PAYLOAD_BIT,
                END_BLOCK_FLAG      = 1 << END_BLOCK_BIT,
                FREE_BLOCK_FLAG     = 1 << FREE_BLOCK_BIT,

                BLOCK_FLAGS_MASK    = (hkUint32)(-1 << END_PAYLOAD_BIT),
                PAYLOAD_MASK        = ~BLOCK_FLAGS_MASK,
            };

        protected:
            struct Block
            {
                __forceinline int isAllocated() const;
                __forceinline int isFree() const;
                __forceinline hkUint32 getSize() const;

                hkUint32 m_prevBlockAddr;
                hkUint32 m_nextBlockAddr;
                hkUint32 m_size;
                hkUint32 m_endTerminator;
            };

        public:
            __forceinline hkUint32 getNextAllocatedAddress(hkUint32 blockAddr) const;

        protected:
            __forceinline const Block* getFreeBlock(hkUint32 polyId) const;

        protected:
            hkArray<int> m_storage;
            hkUint32 m_primaryBitmap;
            hkUint32 m_secondaryBitmaps[NUM_SECONDARY_BMPS];
            hkUint32 m_freeBlocks[NUM_SECONDARY_BMPS][MAX_DIVISIONS];
    };

    template <int LogMaxN>
    __forceinline int Collection<LogMaxN>::Block::isAllocated() const
    {
        return !isFree();
    }

    // src: Havok 2014.1.0 hkcdPlanarGeometryPrimitivesCollection.inl:36
    template <int LogMaxN>
    __forceinline int Collection<LogMaxN>::Block::isFree() const
    {
        const hkUint32 f = (m_prevBlockAddr & FREE_BLOCK_FLAG);
        return f;
    }

    template <int LogMaxN>
    __forceinline hkUint32 Collection<LogMaxN>::Block::getSize() const
    {
        return m_size;
    }

    template <int LogMaxN>
    __forceinline const typename Collection<LogMaxN>::Block* Collection<LogMaxN>::getFreeBlock(hkUint32 polyId) const
    {
        return reinterpret_cast<const Block*>(&m_storage[polyId]);
    }

    // src: Havok 2014.1.0 hkcdPlanarGeometryPrimitivesCollection.inl:582
    template <int LogMaxN>
    __forceinline hkUint32 Collection<LogMaxN>::getNextAllocatedAddress(hkUint32 blockAddr) const
    {
        const hkUint32 maxAddr = m_storage.getSize() - MIN_BLOCK_SIZE;

        do
        {
            const Block* block = getFreeBlock(blockAddr);
            if ( block->isAllocated() )
            {
                while ( !(m_storage[blockAddr++] & END_BLOCK_FLAG) ) {}
            }
            else
            {
                const hkUint32 blockSize = block->getSize();
                blockAddr += blockSize;
            }
        } while ( (blockAddr < maxAddr) && getFreeBlock(blockAddr)->isFree() );

        return (blockAddr < maxAddr) ? blockAddr : (int)INVALID_BLOCK_ADDR;
    }
}

// src: Havok 2014.1.0 hkcdPlanarGeometryPolygonCollection.h:17, .inl:26-48,153-189
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
    public:
        struct PolygonIdDiscriminant;
        typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, PolygonIdDiscriminant> PolygonId;
        struct VertexIdDiscriminant;
        typedef hkHandle<hkUint32, PAYLOAD_MASK, VertexIdDiscriminant> VertexId;
        typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

        struct Polygon
        {
            friend class hkcdPlanarGeometryPolygonCollection;
            enum
            {
                MATERIAL_ID_OFFSET      = 0,
                POSITIVE_CELL_ID_OFFSET = 1,
                NEGATIVE_CELL_ID_OFFSET = 2,
                SUPPORT_PLANE_ID_OFFSET = 3,
                BOUNDARY_PLANES_OFFSET  = 4,
            };

            public:
                __forceinline PlaneId getSupportPlaneId() const;
                __forceinline void setSupportPlaneId(PlaneId pid);
                __forceinline PlaneId getBoundaryPlaneId(int i) const;
                __forceinline void setBoundaryPlaneId(int i, PlaneId pid);

            protected:
                hkUint32 m_materialId;
                hkUint32 m_posCellId;
                hkUint32 m_negCellId;
                hkUint32 m_supportId;
        };

        __forceinline Polygon& accessPolygon(PolygonId polyId);
        __forceinline int getNumBoundaryPlanes(PolygonId polyId) const;
        __forceinline PolygonId getFirstPolygonId() const;
        __forceinline PolygonId getNextPolygonId(PolygonId polyId) const;
};

__forceinline hkcdPlanarGeometryPolygonCollection::PlaneId hkcdPlanarGeometryPolygonCollection::Polygon::getSupportPlaneId() const
{
    return PlaneId(m_supportId & PAYLOAD_MASK);
}

__forceinline void hkcdPlanarGeometryPolygonCollection::Polygon::setSupportPlaneId(PlaneId pid)
{
    m_supportId = (m_supportId & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK);
}

__forceinline hkcdPlanarGeometryPolygonCollection::PlaneId hkcdPlanarGeometryPolygonCollection::Polygon::getBoundaryPlaneId(int i) const
{
    return PlaneId((&m_supportId)[1 + (i << 1)] & PAYLOAD_MASK);
}

__forceinline void hkcdPlanarGeometryPolygonCollection::Polygon::setBoundaryPlaneId(int i, PlaneId pid)
{
    hkUint32& p = (&m_supportId)[1 + (i << 1)];
    p = (p & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK);
}

__forceinline hkcdPlanarGeometryPolygonCollection::Polygon& hkcdPlanarGeometryPolygonCollection::accessPolygon(PolygonId polyId)
{
    return *reinterpret_cast<Polygon*>(&m_storage[polyId.value()]);
}

__forceinline int hkcdPlanarGeometryPolygonCollection::getNumBoundaryPlanes(PolygonId polyId) const
{
    const int* planes = &m_storage[polyId.value() + Polygon::SUPPORT_PLANE_ID_OFFSET];
    int count = 0;
    while ( !(planes[count] & END_PAYLOAD_FLAG) )
    {
        count += 2;
    }
    return (count >> 1);
}

__forceinline hkcdPlanarGeometryPolygonCollection::PolygonId hkcdPlanarGeometryPolygonCollection::getFirstPolygonId() const
{
    return getNextPolygonId(PolygonId(INVALID_BLOCK_ADDR));
}

__forceinline hkcdPlanarGeometryPolygonCollection::PolygonId hkcdPlanarGeometryPolygonCollection::getNextPolygonId(PolygonId polyId) const
{
    return PolygonId(getNextAllocatedAddress(polyId.valueUnchecked()));
}

// src: Havok 2014.1.0 hkcdPlanarGeometryPlanesCollection.h:18, .inl:12
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
    public:
        typedef hkcdPlanarGeometryPrimitives::Plane Plane;
        typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
        typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12> OrientationCache;

        __forceinline void getPlane(PlaneId planeId, Plane& planeOut) const;

    protected:
        hkVector4 m_offsetAndScale;
        hkArray<Plane> m_planes;
        mutable OrientationCache* m_cache;
        mutable hkCriticalSection* m_criticalAccess;
};

__forceinline void hkcdPlanarGeometryPlanesCollection::getPlane(PlaneId planeId, Plane& planeOut) const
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

// src: Havok 2014.1.0 hkcdPlanarEntity.h
class hkcdPlanarEntity : public hkReferencedObject
{
    public:
        typedef hkcdPlanarGeometryPrimitives::Plane Plane;
        typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
        typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
        typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
        typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;

    protected:
        hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

// src: Havok 2014.1.0 hkcdPlanarGeometry.h:18, .inl:27-39
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
    public:
        typedef hkcdPlanarGeometryPolygonCollection::VertexId VertexId;
        struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d> {};

        void setPlanesCollection(PlanesCollection* newPlanes, const int* __restrict planeRemapTable);

        __forceinline Polygon& accessPolygon(PolygonId polyId);
        __forceinline int getNumBoundaryPlanes(PolygonId polyId) const;

    protected:
        hkRefPtr<PlanesCollection> m_planes;
        hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
        hkRefPtr<VertexStorage> m_vertices;
};

__forceinline hkcdPlanarGeometry::Polygon& hkcdPlanarGeometry::accessPolygon(PolygonId polyId)
{
    return m_polys->accessPolygon(polyId);
}

__forceinline int hkcdPlanarGeometry::getNumBoundaryPlanes(PolygonId polyId) const
{
    return m_polys->getNumBoundaryPlanes(polyId);
}

// src: Havok 2013.2 hkcdPlanarGeometry.cpp:88
void hkcdPlanarGeometry::setPlanesCollection(PlanesCollection* newPlanes, const int* __restrict planeRemapTable)
{
    if ( m_planes && newPlanes && planeRemapTable && (m_planes != newPlanes) )
    {
        // Remap all polygons
        for (PolygonId polyId = m_polys->getFirstPolygonId(); polyId.isValid(); polyId = m_polys->getNextPolygonId(polyId))
        {
            Polygon& poly       = accessPolygon(polyId);
            const int numBounds = getNumBoundaryPlanes(polyId);

            // Remap boundary
            for (int k = numBounds - 1; k >= 0; k--)
            {
                const PlaneId oldPlaneId = poly.getBoundaryPlaneId(k);

                if ( oldPlaneId.isValid() )
                {
                    const int oldPlaneIdx       = oldPlaneId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
                    const int newPlaneIdx       = planeRemapTable[oldPlaneIdx] & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
                    Plane oldPlane;             m_planes->getPlane(oldPlaneId, oldPlane);
                    Plane newPlane;             newPlanes->getPlane(PlaneId(newPlaneIdx), newPlane);
                    const PlaneId newPlaneId    ( newPlaneIdx | (hkcdPlanarGeometryPredicates::sameOrientation(oldPlane, newPlane) ? 0 : hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG));

                    poly.setBoundaryPlaneId(k, newPlaneId);
                }
            }

            // Remap support
            {
                const PlaneId oldPlaneId    = poly.getSupportPlaneId();

                if ( oldPlaneId.isValid() )
                {
                    const int oldPlaneIdx       = oldPlaneId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
                    const int newPlaneIdx       = planeRemapTable[oldPlaneIdx] & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
                    Plane oldPlane;             m_planes->getPlane(oldPlaneId, oldPlane);
                    Plane newPlane;             newPlanes->getPlane(PlaneId(newPlaneIdx), newPlane);
                    const PlaneId newPlaneId    ( newPlaneIdx | (hkcdPlanarGeometryPredicates::sameOrientation(oldPlane, newPlane) ? 0 : hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG));

                    poly.setSupportPlaneId(newPlaneId);
                }
            }
        }
    }

    m_planes = newPlanes;
}
