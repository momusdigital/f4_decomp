// src: PC_PDB_2019 0x141f07a60 (hkcdPlanarGeometry.obj, hkcdPlanarGeometry::split)
// src: Havok 2013.2 SDK (Source/Geometry/Collide/DataStructures/Planar/Geometry/hkcdPlanarGeometry.cpp:551-694)
// src: Havok 2014.1.0 SDK (hk2014_1_0_r1, hkcdCollide.lib hkcdPlanarGeometry.obj)
// Shared header: kit hkPlanarPrelude.h
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"

// src: Havok 2014.1.0 SDK (Source/Common/Base/Container/LocalArray/hkLocalBuffer.h:14-100)
template <typename T>
class hkFixedArray
{
public:
    __forceinline T& operator[](int i) { return m_data[i]; }
    __forceinline const T& operator[](int i) const { return m_data[i]; }

protected:
    __forceinline hkFixedArray() {}

    hkPadSpu<T*> m_data;
    hkPadSpu<int> m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    __forceinline hkLocalBuffer(int capacity, const char* = 0)
    {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_size = capacity;
    }

    __forceinline ~hkLocalBuffer()
    {
        hkDeallocateStack(this->m_data.val(), this->m_size);
    }
};

// src: Havok 2014.1.0 SDK (Source/Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPrimitivesCollection.h:19-169, .inl:12-405)
namespace hkcdPlanarGeometryPrimitives
{
    template <int LogMaxN>
    class Collection : public hkReferencedObject
    {
    public:
        enum
        {
            LOG_MIN_BLOCK_SIZE = 2,
            LOG_MAX_BLOCK_SIZE = LogMaxN,
            MIN_BLOCK_SIZE = (1 << LOG_MIN_BLOCK_SIZE),
            MAX_BLOCK_SIZE = (1 << LOG_MAX_BLOCK_SIZE),
            LOG_MAX_DIVISIONS = 5,
            MAX_DIVISIONS = (1 << LOG_MAX_DIVISIONS),
            NUM_SECONDARY_BMPS = LOG_MAX_BLOCK_SIZE - LOG_MIN_BLOCK_SIZE,
            INVALID_BLOCK_ADDR = 0,
            END_PAYLOAD_BIT = LogMaxN + 1,
            END_BLOCK_BIT = END_PAYLOAD_BIT + 1,
            FREE_BLOCK_BIT = END_BLOCK_BIT + 1,
            END_PAYLOAD_FLAG = 1 << END_PAYLOAD_BIT,
            END_BLOCK_FLAG = 1 << END_BLOCK_BIT,
            FREE_BLOCK_FLAG = 1 << FREE_BLOCK_BIT,
            BLOCK_FLAGS_MASK = (hkUint32)(-1 << END_PAYLOAD_BIT),
            PAYLOAD_MASK = ~BLOCK_FLAGS_MASK
        };

    protected:
        struct Block
        {
            __forceinline void setAllocated()
            {
                m_prevBlockAddr &= ~FREE_BLOCK_FLAG;
                reinterpret_cast<int*>(this)[m_size - 1] &= ~FREE_BLOCK_FLAG;
            }

            __forceinline void setFree()
            {
                m_prevBlockAddr |= FREE_BLOCK_FLAG;
                reinterpret_cast<int*>(this)[m_size - 1] |= FREE_BLOCK_FLAG;
            }

            __forceinline void setSize(int size)
            {
                m_size = size;
                reinterpret_cast<int*>(this)[size - 2] = size;
                reinterpret_cast<int*>(this)[size - 1] |= END_BLOCK_FLAG;
            }

            __forceinline hkUint32 getSize() const
            {
                return m_size;
            }

            __forceinline hkUint32 getPrevBlockAddress() const
            {
                return m_prevBlockAddr & PAYLOAD_MASK;
            }

            __forceinline void setPrevBlockAddress(hkUint32 prevAddr)
            {
                m_prevBlockAddr = (prevAddr & PAYLOAD_MASK) | (m_prevBlockAddr & BLOCK_FLAGS_MASK);
            }

            __forceinline hkUint32 getNextBlockAddress() const
            {
                return m_nextBlockAddr;
            }

            __forceinline void setNextBlockAddress(hkUint32 nextAddr)
            {
                m_nextBlockAddr = nextAddr;
            }

            hkUint32 m_prevBlockAddr;
            hkUint32 m_nextBlockAddr;
            hkUint32 m_size;
            hkUint32 m_endTerminator;
        };

    public:
        hkUint32 blockAlloc(hkUint32& allocSizeOut);
        __forceinline void expandStorage(hkUint32 allocSize);

    protected:
        __forceinline Block* accessFreeBlock(hkUint32 polyId)
        {
            return reinterpret_cast<Block*>(&m_storage[polyId]);
        }

        __forceinline void computeMapIndicesAlloc(hkUint32 allocSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const
        {
            const hkUint32 M = 31 - hkMath::countLeadingZeros(allocSize);
            hkUint32 n = allocSize & (~(1 << M));
            const hkUint32 G = hkMath::min2<hkUint32, hkUint32>(M - LOG_MIN_BLOCK_SIZE, LOG_MAX_DIVISIONS);
            n = HK_NEXT_MULTIPLE_OF(1 << (M - G), n);
            const hkUint32 K = n >> (M - G);

            primaryIdxOut = M + (K >> G) - LOG_MIN_BLOCK_SIZE;
            secondaryIdxOut = K & (~(1 << G));
        }

        __forceinline void computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const
        {
            const hkUint32 M = 31 - hkMath::countLeadingZeros(blockSize);
            hkUint32 n = blockSize & (~(1 << M));
            const hkUint32 G = hkMath::min2<hkUint32, hkUint32>(M - LOG_MIN_BLOCK_SIZE, LOG_MAX_DIVISIONS);
            const hkUint32 K = n >> (M - G);

            primaryIdxOut = M - LOG_MIN_BLOCK_SIZE;
            secondaryIdxOut = K;
        }

        __forceinline void insert(hkUint32 blockAddr)
        {
            Block* block = accessFreeBlock(blockAddr);
            const hkUint32 blockSize = block->getSize();
            hkUint32 primaryIdx, secondaryIdx;
            computeMapIndicesSearch(blockSize, primaryIdx, secondaryIdx);

            {
                hkUint32& headAddr = m_freeBlocks[primaryIdx][secondaryIdx];
                Block* head = accessFreeBlock(headAddr);

                block->setNextBlockAddress(headAddr);
                block->setPrevBlockAddress(INVALID_BLOCK_ADDR);
                head->setPrevBlockAddress(blockAddr);
                headAddr = blockAddr;

                m_primaryBitmap |= (1 << primaryIdx);
                m_secondaryBitmaps[primaryIdx] |= (1 << secondaryIdx);
            }
        }

        __forceinline void remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx)
        {
            Block* block = accessFreeBlock(blockAddr);
            const hkUint32 nextBlockAddr = block->getNextBlockAddress();
            const hkUint32 prevBlockAddr = block->getPrevBlockAddress();

            Block* next = accessFreeBlock(nextBlockAddr);
            Block* prev = accessFreeBlock(prevBlockAddr);
            next->setPrevBlockAddress(prevBlockAddr);
            prev->setNextBlockAddress(nextBlockAddr);

            if (m_freeBlocks[primaryIdx][secondaryIdx] == blockAddr)
            {
                m_freeBlocks[primaryIdx][secondaryIdx] = nextBlockAddr;
                if (nextBlockAddr == INVALID_BLOCK_ADDR)
                {
                    m_secondaryBitmaps[primaryIdx] &= ~(1 << secondaryIdx);
                    if (!m_secondaryBitmaps[primaryIdx])
                    {
                        m_primaryBitmap &= ~(1 << primaryIdx);
                    }
                }
            }
        }

        __forceinline hkUint32 searchForSuitableBlock(hkUint32& primaryIdx, hkUint32& secondaryIdx) const
        {
            hkUint32 secondaryMap = m_secondaryBitmaps[primaryIdx] & (-1 << secondaryIdx);
            if (!secondaryMap)
            {
                const hkUint32 primaryMap = m_primaryBitmap & (-1 << (primaryIdx + 1));
                if (!primaryMap)
                {
                    return INVALID_BLOCK_ADDR;
                }

                primaryIdx = hkMath::countTrailingZeros(primaryMap);
                secondaryMap = m_secondaryBitmaps[primaryIdx];
            }

            secondaryIdx = hkMath::countTrailingZeros(secondaryMap);
            return m_freeBlocks[primaryIdx][secondaryIdx];
        }

        __forceinline int isPrevPhysicalBlockFree(hkUint32 blockAddr) const
        {
            const hkUint32 prevBlockEnd = m_storage[blockAddr - 1];
            return (int)(prevBlockEnd & FREE_BLOCK_FLAG);
        }

        __forceinline hkUint32 getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const
        {
            return m_storage[blockAddr - 2];
        }

        hkArray<int> m_storage;
        hkUint32 m_primaryBitmap;
        hkUint32 m_secondaryBitmaps[NUM_SECONDARY_BMPS];
        hkUint32 m_freeBlocks[NUM_SECONDARY_BMPS][MAX_DIVISIONS];
    };

    template <int LogMaxN>
    __forceinline void Collection<LogMaxN>::expandStorage(hkUint32 allocSize)
    {
        hkUint32 blockAddr = m_storage.getSize() - MIN_BLOCK_SIZE;
        m_storage.setSize(blockAddr);
        m_storage.setSize(blockAddr + allocSize + MIN_BLOCK_SIZE, 0);
        m_storage.setSize(m_storage.getCapacity(), 0);
        const hkUint32 lastAddr = m_storage.getSize() - MIN_BLOCK_SIZE;
        const hkUint32 freeSize = lastAddr - blockAddr;

        Block* freeBlock = accessFreeBlock(blockAddr);
        Block* lastBlock = accessFreeBlock(lastAddr);

        freeBlock->setSize(freeSize);
        lastBlock->setSize(MIN_BLOCK_SIZE);
        freeBlock->setFree();
        lastBlock->setAllocated();
        freeBlock->setNextBlockAddress(0);
        lastBlock->setNextBlockAddress(0);
        freeBlock->setPrevBlockAddress(0);
        lastBlock->setPrevBlockAddress(0);

        if (isPrevPhysicalBlockFree(blockAddr))
        {
            const hkUint32 prevBlockSize = getPrevFreePhysicalBlockSize(blockAddr);
            const hkUint32 prevBlockAddr = blockAddr - prevBlockSize;
            Block* prevBlock = accessFreeBlock(prevBlockAddr);

            hkUint32 primaryIdx, secondaryIdx;
            computeMapIndicesSearch(prevBlockSize, primaryIdx, secondaryIdx);
            remove(prevBlockAddr, primaryIdx, secondaryIdx);

            m_storage[blockAddr - 1] = m_storage[blockAddr] = 0;

            prevBlock->setSize(prevBlockSize + freeSize);
            prevBlock->setFree();
            prevBlock->setNextBlockAddress(0);
            prevBlock->setPrevBlockAddress(0);

            blockAddr = prevBlockAddr;
        }

        insert(blockAddr);
    }

    // src: Havok 2014.1.0 SDK (hkcdPlanarGeometryPrimitivesCollection.inl:348-405, header template; standing go 5b)
    template <int LogMaxN>
    hkUint32 Collection<LogMaxN>::blockAlloc(hkUint32& allocSizeOut)
    {
        const hkUint32 allocSize = allocSizeOut;
        hkUint32 primaryIdx = 0, secondaryIdx = 0;
        computeMapIndicesAlloc(allocSize, primaryIdx, secondaryIdx);
        hkUint32 blockAddr = searchForSuitableBlock(primaryIdx, secondaryIdx);

        if (blockAddr == INVALID_BLOCK_ADDR)
        {
            const hkUint32 M = (primaryIdx + LOG_MIN_BLOCK_SIZE);
            const hkUint32 G = hkMath::min2<hkUint32, hkUint32>(primaryIdx, LOG_MAX_DIVISIONS);
            const hkUint32 expandSize = (1 << M) + secondaryIdx * (1 << (M - G));

            expandStorage(expandSize);
            blockAddr = searchForSuitableBlock(primaryIdx, secondaryIdx);
        }

        Block* block = accessFreeBlock(blockAddr);
        const hkUint32 blockSize = block->getSize();

        remove(blockAddr, primaryIdx, secondaryIdx);

        allocSizeOut = blockSize;
        if (blockSize >= allocSize + MIN_BLOCK_SIZE)
        {
            const hkUint32 remainingSize = blockSize - allocSize;
            const hkUint32 remainingBlockAddr = blockAddr + allocSize;
            Block* remainingBlock = accessFreeBlock(remainingBlockAddr);

            block->setSize(allocSize);
            remainingBlock->setSize(remainingSize);
            remainingBlock->setFree();
            remainingBlock->setNextBlockAddress(0);
            remainingBlock->setPrevBlockAddress(0);

            allocSizeOut = allocSize;
            insert(remainingBlockAddr);
        }

        block->setAllocated();
        return blockAddr;
    }
}

// src: Havok 2014.1.0 SDK (Source/Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPolygonCollection.h:17-129, .inl:12-163)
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

        enum { SUPPORT_PLANE_ID_OFFSET = 3 };

        __forceinline hkUint32 getMaterialId() const { return m_materialId & PAYLOAD_MASK; }

        __forceinline void setMaterialId(int mtlId)
        {
            m_materialId = (mtlId & PAYLOAD_MASK) | (m_materialId & BLOCK_FLAGS_MASK);
        }

        __forceinline PlaneId getSupportPlaneId() const { return PlaneId(m_supportId & PAYLOAD_MASK); }

        __forceinline void setSupportPlaneId(PlaneId pid)
        {
            m_supportId = (m_supportId & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK);
        }

        __forceinline PlaneId getBoundaryPlaneId(int i) const
        {
            return PlaneId((&m_supportId)[1 + (i << 1)] & PAYLOAD_MASK);
        }

        __forceinline void setBoundaryPlaneId(int i, PlaneId pid)
        {
            hkUint32& p = (&m_supportId)[1 + (i << 1)];
            p = (p & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK);
        }

        __forceinline VertexId getVertexId(int i) const
        {
            return VertexId((&m_supportId)[2 + (i << 1)] & PAYLOAD_MASK);
        }

        __forceinline void setVertexId(int i, VertexId vid)
        {
            hkUint32& v = (&m_supportId)[2 + (i << 1)];
            v = (v & BLOCK_FLAGS_MASK) | (vid.valueUnchecked() & PAYLOAD_MASK);
        }

    protected:
        hkUint32 m_materialId;
        hkUint32 m_posCellId;
        hkUint32 m_negCellId;
        hkUint32 m_supportId;
    };

    __forceinline const Polygon& getPolygon(PolygonId polyId) const
    {
        return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]);
    }

    __forceinline Polygon& accessPolygon(PolygonId polyId)
    {
        return *reinterpret_cast<Polygon*>(&m_storage[polyId.value()]);
    }

    __forceinline PolygonId alloc(PlaneId supportPlaneId, hkUint32 materialId, int numBoundaryPlanes)
    {
        const int numDataElem = numBoundaryPlanes << 1;
        hkUint32 allocSize = hkMath::max2<hkUint32>(MIN_BLOCK_SIZE, (sizeof(Polygon) / sizeof(int)) + numDataElem);
        const PolygonId polyId(blockAlloc(allocSize));

        Polygon& poly = accessPolygon(polyId);
        poly.setMaterialId(materialId);
        poly.setSupportPlaneId(supportPlaneId);

        hkUint32* planes = &poly.m_supportId;
        planes[numDataElem] |= END_PAYLOAD_FLAG;
        return polyId;
    }

    __forceinline int getNumBoundaryPlanes(PolygonId polyId) const
    {
        const int* planes = &m_storage[polyId.value() + Polygon::SUPPORT_PLANE_ID_OFFSET];
        int count = 0;
        while (!(planes[count] & END_PAYLOAD_FLAG))
        {
            count += 2;
        }
        return (count >> 1);
    }
};

// src: Havok 2014.1.0 SDK (Source/Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPlanesCollection.h:21-155, .inl:12-25,122-130)
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
    typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12> OrientationCache;

    __forceinline void getPlane(PlaneId planeId, Plane& planeOut) const
    {
        const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
        const Plane& p = m_planes[idx];

        if (planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)
        {
            planeOut.setOpposite(p);
        }
        else
        {
            planeOut = p;
        }
    }

    __forceinline OrientationCache* getOrientationCache() const
    {
        if (!m_cache)
        {
            m_cache = new OrientationCache();
        }

        return m_cache;
    }

protected:
    hkVector4f m_offsetAndScale;
    hkArray<Plane> m_planes;
    mutable OrientationCache* m_cache;
    class hkCriticalSection* m_criticalAccess;
};


// src: Havok 2014.1.0 SDK (Source/Geometry/Collide/DataStructures/Planar/hkcdPlanarEntity.h:45-106)
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
    typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
    typedef hkcdPlanarGeometryPredicates::Orientation Orientation;
    typedef hkcdPlanarGeometryPlanesCollection::OrientationCache OrientationCache;
    typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;

protected:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

// src: Havok 2014.1.0 SDK (Source/Geometry/Collide/DataStructures/Planar/Geometry/hkcdPlanarGeometry.h:18-181, .inl:9-51)
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPolygonCollection::VertexId VertexId;

    struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d>
    {
        virtual ~VertexStorage();
    };

    void split(PolygonId polygonId, PlaneId splitPlaneId, PolygonId& insidePolygonIdOut, PolygonId& outsidePolygonIdOut);
    void computePolygonApproxVertices(const PolygonId& polyId);

    __forceinline const PlanesCollection* getPlanesCollection() const { return m_planes; }
    __forceinline const Polygon& getPolygon(PolygonId polyId) const { return m_polys->getPolygon(polyId); }
    __forceinline Polygon& accessPolygon(PolygonId polyId) { return m_polys->accessPolygon(polyId); }
    __forceinline int getNumBoundaryPlanes(PolygonId polyId) const { return m_polys->getNumBoundaryPlanes(polyId); }

    __forceinline PolygonId addPolygon(PlaneId supportPlane, hkUint32 material, int numBounds)
    {
        const PolygonId newPolyId = m_polys->alloc(supportPlane, material, numBounds);
        Polygon& newPoly = accessPolygon(newPolyId);

        for (int i = 0; i < numBounds; i++)
        {
            newPoly.setVertexId(i, VertexId::invalid());
        }
        return newPolyId;
    }

protected:
    hkRefPtr<PlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
    hkRefPtr<VertexStorage> m_vertices;
};

// src: PC_PDB_2019 0x141f07a60 (hkcdPlanarGeometry.obj, hkcdPlanarGeometry::split)
void hkcdPlanarGeometry::split(PolygonId polygonId, PlaneId h, PolygonId& insidePolyId, PolygonId& outsidePolyId)
{
    const PlanesCollection* planeCollection = getPlanesCollection();
    OrientationCache* orientationCache = planeCollection->getOrientationCache();

    const Polygon& origPoly = getPolygon(polygonId);
    const PlaneId supportPlaneId = origPoly.getSupportPlaneId();

    if (hkcdPlanarGeometryPrimitives::coplanarPlaneIds(supportPlaneId, h))
    {
        if (hkcdPlanarGeometryPrimitives::sameOrientationPlaneIds(supportPlaneId, h))
        {
            insidePolyId = polygonId;
            outsidePolyId = PolygonId::invalid();
        }
        else
        {
            insidePolyId = PolygonId::invalid();
            outsidePolyId = polygonId;
        }
        return;
    }

    const int numOrigBounds = getNumBoundaryPlanes(polygonId);
    int numBoundsIn = 0;
    int numBoundsOut = 0;

    hkLocalBuffer<PlaneId> boundsTemp((numOrigBounds + 1) * 2);
    hkLocalBuffer<VertexId> vertTemp((numOrigBounds + 1) * 2);
    hkLocalBuffer<Orientation> orientations(numOrigBounds);
    PlaneId* boundsIn = &boundsTemp[0];
    PlaneId* boundsOut = &boundsTemp[numOrigBounds + 1];
    VertexId* vertsIn = &vertTemp[0];
    VertexId* vertsOut = &vertTemp[numOrigBounds + 1];

    Plane supportPlane;
    planeCollection->getPlane(supportPlaneId, supportPlane);
    Plane splitPlane;
    planeCollection->getPlane(h, splitPlane);
    const PlaneId invH = hkcdPlanarGeometryPrimitives::getOppositePlaneId(h);
    {
        {
            PlaneId boundPrevId = origPoly.getBoundaryPlaneId(numOrigBounds - 1);
            Plane boundPrev;
            planeCollection->getPlane(boundPrevId, boundPrev);
            hkIntVector vPlaneIds;
            vPlaneIds.set(supportPlaneId.value(), boundPrevId.value(), 0, h.value());

            for (int crt = 0; crt < numOrigBounds; crt++)
            {
                const PlaneId boundCrtId = origPoly.getBoundaryPlaneId(crt);
                const hkVector4d& crtVertex = (*m_vertices)[origPoly.getVertexId(crt).value()];
                Plane boundCrt;
                planeCollection->getPlane(boundCrtId, boundCrt);
                vPlaneIds.setComponent<2>(boundCrtId.value());
                orientations[crt] = hkcdPlanarGeometryPredicates::orientation(
                    crtVertex, supportPlane, boundPrev, boundCrt, splitPlane, vPlaneIds, orientationCache);
                boundPrevId = boundCrtId;
                boundPrev = boundCrt;
                vPlaneIds.setPermutation<hkVectorPermutation::XZZW>(vPlaneIds);
            }
        }

        VertexId newVert1 = VertexId::invalid();
        VertexId newVert2 = VertexId::invalid();
        {
            PlaneId boundPrevId = origPoly.getBoundaryPlaneId(numOrigBounds - 1);
            Orientation oPrev = orientations[numOrigBounds - 1];
            Plane planes[3];
            planeCollection->getPlane(supportPlaneId, planes[0]);
            planes[1] = splitPlane;
            for (int crt = 0; crt < numOrigBounds; crt++)
            {
                const Orientation oCrt = orientations[crt];
                if (oPrev == hkcdPlanarGeometryPredicates::IN_FRONT_OF &&
                    oCrt == hkcdPlanarGeometryPredicates::BEHIND)
                {
                    planeCollection->getPlane(boundPrevId, planes[2]);
                    hkVector4d& newVert = m_vertices->expandOne();
                    hkcdPlanarGeometryPredicates::approximateIntersectionFast(planes, newVert);
                    newVert1 = VertexId(m_vertices->getSize() - 1);
                }
                if (oPrev == hkcdPlanarGeometryPredicates::BEHIND &&
                    oCrt == hkcdPlanarGeometryPredicates::IN_FRONT_OF)
                {
                    planeCollection->getPlane(boundPrevId, planes[2]);
                    hkVector4d& newVert = m_vertices->expandOne();
                    hkcdPlanarGeometryPredicates::approximateIntersectionFast(planes, newVert);
                    newVert2 = VertexId(m_vertices->getSize() - 1);
                }
                oPrev = oCrt;
                boundPrevId = origPoly.getBoundaryPlaneId(crt);
            }
        }

        PlaneId boundCrtId = origPoly.getBoundaryPlaneId(numOrigBounds - 1);
        VertexId vertCrtId = origPoly.getVertexId(numOrigBounds - 1);
        VertexId vertPrevId = origPoly.getVertexId(numOrigBounds - 2);
        Orientation oPrev = orientations[numOrigBounds - 2];
        Orientation oCrt = orientations[numOrigBounds - 1];
        for (int next = 0; next < numOrigBounds; next++)
        {
            PlaneId boundNextId = origPoly.getBoundaryPlaneId(next);
            VertexId vertNextId = origPoly.getVertexId(next);
            // Retained from Havok 2013.2/2014.1.0 split (DCE'd here, present in hkcdCollide.lib).
            Plane boundNext;
            planeCollection->getPlane(boundNextId, boundNext);
            const Orientation oNext = orientations[next];

            if (oCrt == hkcdPlanarGeometryPredicates::BEHIND)
            {
                boundsIn[numBoundsIn] = boundCrtId;
                vertsIn[numBoundsIn++] = vertCrtId;
                if (oNext == hkcdPlanarGeometryPredicates::IN_FRONT_OF)
                {
                    boundsOut[numBoundsOut] = invH;
                    vertsOut[numBoundsOut++] = newVert1;
                    boundsOut[numBoundsOut] = boundCrtId;
                    vertsOut[numBoundsOut++] = newVert2;
                }
            }
            else if (oCrt == hkcdPlanarGeometryPredicates::IN_FRONT_OF)
            {
                if (oNext == hkcdPlanarGeometryPredicates::BEHIND)
                {
                    boundsIn[numBoundsIn] = h;
                    vertsIn[numBoundsIn++] = newVert2;
                    boundsIn[numBoundsIn] = boundCrtId;
                    vertsIn[numBoundsIn++] = newVert1;
                }
                boundsOut[numBoundsOut] = boundCrtId;
                vertsOut[numBoundsOut++] = vertCrtId;
            }
            else
            {
                if (oNext == hkcdPlanarGeometryPredicates::BEHIND)
                {
                    if (oPrev != hkcdPlanarGeometryPredicates::BEHIND)
                    {
                        boundsIn[numBoundsIn] = h;
                        if (oPrev == hkcdPlanarGeometryPredicates::IN_FRONT_OF)
                        {
                            vertsIn[numBoundsIn++] = newVert2;
                        }
                        else
                        {
                            vertsIn[numBoundsIn++] = vertPrevId;
                        }
                    }
                    boundsIn[numBoundsIn] = boundCrtId;
                    vertsIn[numBoundsIn++] = VertexId::invalid();
                }
                else if (oNext == hkcdPlanarGeometryPredicates::IN_FRONT_OF)
                {
                    if (oPrev != hkcdPlanarGeometryPredicates::IN_FRONT_OF)
                    {
                        boundsOut[numBoundsOut] = invH;
                        if (oPrev == hkcdPlanarGeometryPredicates::BEHIND)
                        {
                            vertsOut[numBoundsOut++] = newVert1;
                        }
                        else
                        {
                            vertsOut[numBoundsOut++] = vertPrevId;
                        }
                    }
                    boundsOut[numBoundsOut] = boundCrtId;
                    vertsOut[numBoundsOut++] = VertexId::invalid();
                }
            }

            oPrev = oCrt;
            oCrt = oNext;
            boundCrtId = boundNextId;
            vertPrevId = vertCrtId;
            vertCrtId = vertNextId;
        }
    }

    {
        const hkUint32 mtlId = origPoly.getMaterialId();
        insidePolyId = addPolygon(supportPlaneId, mtlId, numBoundsIn);
        outsidePolyId = addPolygon(supportPlaneId, mtlId, numBoundsOut);
        Polygon& insidePoly = accessPolygon(insidePolyId);
        Polygon& outsidePoly = accessPolygon(outsidePolyId);

        for (int k = numBoundsIn - 1; k >= 0; k--)
        {
            insidePoly.setBoundaryPlaneId(k, boundsIn[k]);
            insidePoly.setVertexId(k, vertsIn[k]);
        }
        for (int k = numBoundsOut - 1; k >= 0; k--)
        {
            outsidePoly.setBoundaryPlaneId(k, boundsOut[k]);
            outsidePoly.setVertexId(k, vertsOut[k]);
        }
    }
    computePolygonApproxVertices(insidePolyId);
    computePolygonApproxVertices(outsidePolyId);
}
