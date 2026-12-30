// src: PC_PDB_2019 0x141f0dc60 (name, params, unit, layouts)
// src: Havok 2013.2 hkcdPlanarGeometry.cpp:214 hkcdPlanarGeometry::appendGeometryPolygons (body, statement order, names)
// src: Havok 2014.1.0 hkcdPlanarGeometry.h/.inl, hkcdPlanarGeometryPolygonCollection.h/.inl, hkcdPlanarGeometryPlanesCollection.inl (inline helpers, vertex ids)
// ref: Ghidra decompile of the Havok 2014 prebuilt hkcdCollide (debug): the vertex-id lines the 2014 build adds to the boundary loop
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
// src: Havok 2014.1.0 hkSseVector4Comparison_D.inl:9 (static HK_ALIGN16 hkVector4dComparison_maskToComparison): the double mask table is 16-byte aligned, as the listing's movapd loads show
extern "C" __declspec(align(16)) const __int64 hkVector4dComparison_maskToComparison_hkcdPlanarGeometry[4*2];
#include "hkPlanarPrelude.h"

class hkcdPlanarEntityDebugger;

// src: Havok 2013.2 hkcdPlanarGeometryPrimitivesCollection.h/.inl (Collection<LogMaxN>, blockAlloc at .inl:349 and the inline members it uses)
namespace hkcdPlanarGeometryPrimitives {
    // src: Havok 2013.2 hkcdPlanarGeometryPrimitivesCollection.h:17 (class Collection)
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
                __forceinline void setAllocated();
                __forceinline void setFree();
                __forceinline void setSize(int size);
                __forceinline hkUint32 getSize() const;
                __forceinline hkUint32 getPrevBlockAddress() const;
                __forceinline void setPrevBlockAddress(hkUint32 prevAddr);
                __forceinline hkUint32 getNextBlockAddress() const;
                __forceinline void setNextBlockAddress(hkUint32 nextAddr);

                hkUint32 m_prevBlockAddr;
                hkUint32 m_nextBlockAddr;
                hkUint32 m_size;
                hkUint32 m_endTerminator;
            };

        public:

            hkUint32 blockAlloc(hkUint32& blockSize);   // 0x141f18920

            __forceinline void expandStorage(hkUint32 allocSize);

        protected:

            __forceinline Block* accessFreeBlock(hkUint32 polyId);
            __forceinline void computeMapIndicesAlloc(hkUint32 allocSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;
            __forceinline hkUint32 searchForSuitableBlock(hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;
            __forceinline void computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;
            __forceinline void insert(hkUint32 blockAddr);
            __forceinline void remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx);
            __forceinline int isPrevPhysicalBlockFree(hkUint32 blockAddr) const;
            __forceinline hkUint32 getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const;

        protected:

            hkArray<int, hkContainerHeapAllocator> m_storage;            // 0x10
            hkUint32 m_primaryBitmap;                                     // 0x20
            hkUint32 m_secondaryBitmaps[NUM_SECONDARY_BMPS];              // 0x24
            hkUint32 m_freeBlocks[NUM_SECONDARY_BMPS][MAX_DIVISIONS];     // 0x8c
    };

    // src: Havok 2013.2 hkcdPlanarGeometryPrimitivesCollection.inl:12-104 (Block)
    template <int LogMaxN>
    __forceinline void Collection<LogMaxN>::Block::setAllocated()
    {
        m_prevBlockAddr &= ~FREE_BLOCK_FLAG;
        reinterpret_cast<int*>(this)[m_size - 1] &= ~FREE_BLOCK_FLAG;
    }

    template <int LogMaxN>
    __forceinline void Collection<LogMaxN>::Block::setFree()
    {
        m_prevBlockAddr |= FREE_BLOCK_FLAG;
        reinterpret_cast<int*>(this)[m_size - 1] |= FREE_BLOCK_FLAG;
    }

    template <int LogMaxN>
    __forceinline void Collection<LogMaxN>::Block::setSize(int size)
    {
        // Store the size twice, once in m_size and another time in this[size - 1],
        // so we can retrieve it when accessing a block from the left
        m_size = size;
        reinterpret_cast<int*>(this)[size - 2] = size;
        reinterpret_cast<int*>(this)[size - 1] |= END_BLOCK_FLAG;
    }

    template <int LogMaxN>
    __forceinline hkUint32 Collection<LogMaxN>::Block::getSize() const
    {
        return m_size;
    }

    template <int LogMaxN>
    __forceinline hkUint32 Collection<LogMaxN>::Block::getPrevBlockAddress() const
    {
        return m_prevBlockAddr & PAYLOAD_MASK;
    }

    template <int LogMaxN>
    __forceinline void Collection<LogMaxN>::Block::setPrevBlockAddress(hkUint32 prevAddr)
    {
        m_prevBlockAddr = (prevAddr & PAYLOAD_MASK) | (m_prevBlockAddr & BLOCK_FLAGS_MASK);
    }

    template <int LogMaxN>
    __forceinline hkUint32 Collection<LogMaxN>::Block::getNextBlockAddress() const
    {
        return m_nextBlockAddr;
    }

    template <int LogMaxN>
    __forceinline void Collection<LogMaxN>::Block::setNextBlockAddress(hkUint32 nextAddr)
    {
        m_nextBlockAddr = nextAddr;
    }

    // src: Havok 2013.2 hkcdPlanarGeometryPrimitivesCollection.inl:110 computeMapIndicesAlloc
    template <int LogMaxN>
    __forceinline void Collection<LogMaxN>::computeMapIndicesAlloc(hkUint32 allocSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const
    {
        const hkUint32 M    = 31 - hkMath::countLeadingZeros(allocSize);
        hkUint32 n          = allocSize & (~(1 << M));
        const hkUint32 G    = hkMath::min2<hkUint32, hkUint32>(M - LOG_MIN_BLOCK_SIZE, LOG_MAX_DIVISIONS);
        n                   = HK_NEXT_MULTIPLE_OF(1 << (M - G), n);
        const hkUint32 K    = n >> (M - G);

        // Propagate "carry" bit from K and store output
        primaryIdxOut   = M + (K >> G) - LOG_MIN_BLOCK_SIZE;
        secondaryIdxOut = K & (~(1 << G));
    }

    // src: Havok 2013.2 hkcdPlanarGeometryPrimitivesCollection.inl:128 computeMapIndicesSearch
    template <int LogMaxN>
    __forceinline void Collection<LogMaxN>::computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const
    {
        const hkUint32 M    = 31 - hkMath::countLeadingZeros(blockSize);
        hkUint32 n          = blockSize & (~(1 << M));
        const hkUint32 G    = hkMath::min2<hkUint32, hkUint32>(M - LOG_MIN_BLOCK_SIZE, LOG_MAX_DIVISIONS);
        const hkUint32 K    = n >> (M - G);

        // Store output
        primaryIdxOut   = M - LOG_MIN_BLOCK_SIZE;
        secondaryIdxOut = K;
    }

    // src: Havok 2013.2 hkcdPlanarGeometryPrimitivesCollection.inl:144 insert
    template <int LogMaxN>
    __forceinline void Collection<LogMaxN>::insert(hkUint32 blockAddr)
    {
        // Get block and compute the indices in the lists
        Block* block        = accessFreeBlock(blockAddr);
        const hkUint32 blockSize    = block->getSize();
        hkUint32 primaryIdx, secondaryIdx;
        computeMapIndicesSearch(blockSize, primaryIdx, secondaryIdx);

        // Insert
        {
            hkUint32& headAddr  = m_freeBlocks[primaryIdx][secondaryIdx];
            Block* head = accessFreeBlock(headAddr);

            block->setNextBlockAddress(headAddr);
            block->setPrevBlockAddress(INVALID_BLOCK_ADDR);
            head->setPrevBlockAddress(blockAddr);
            headAddr = blockAddr;

            // Mark the bitmaps appropriately
            m_primaryBitmap                 |= (1 << primaryIdx);
            m_secondaryBitmaps[primaryIdx]  |= (1 << secondaryIdx);
        }
    }

    // src: Havok 2013.2 hkcdPlanarGeometryPrimitivesCollection.inl:173 remove
    template <int LogMaxN>
    __forceinline void Collection<LogMaxN>::remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx)
    {
        // Get block and the pointers to the prev and next free blocks
        Block* block            = accessFreeBlock(blockAddr);
        const hkUint32 nextBlockAddr    = block->getNextBlockAddress();
        const hkUint32 prevBlockAddr    = block->getPrevBlockAddress();

        // Remove block from the list
        Block* next = accessFreeBlock(nextBlockAddr);
        Block* prev = accessFreeBlock(prevBlockAddr);
        next->setPrevBlockAddress(prevBlockAddr);
        prev->setNextBlockAddress(nextBlockAddr);

        // If this block is the head of the free list, set new head.
        if ( m_freeBlocks[primaryIdx][secondaryIdx] == blockAddr )
        {
            m_freeBlocks[primaryIdx][secondaryIdx] = nextBlockAddr;

            // If the new head is null, clear the bitmap.
            if ( nextBlockAddr == INVALID_BLOCK_ADDR )
            {
                m_secondaryBitmaps[primaryIdx] &= ~(1 << secondaryIdx);

                // If the second bitmap is now empty, clear the fl bitmap.
                if ( !m_secondaryBitmaps[primaryIdx] )
                {
                    m_primaryBitmap &= ~(1 << primaryIdx);
                }
            }
        }
    }

    // src: Havok 2013.2 hkcdPlanarGeometryPrimitivesCollection.inl:207 searchForSuitableBlock
    template <int LogMaxN>
    __forceinline hkUint32 Collection<LogMaxN>::searchForSuitableBlock(hkUint32& primaryIdx, hkUint32& secondaryIdx) const
    {
        // Search for a block with size >= requested size among all secondary lists.
        hkUint32 secondaryMap = m_secondaryBitmaps[primaryIdx] & (-1 << secondaryIdx);
        if ( !secondaryMap )
        {
            // No block exists. Search in the next largest first-level list.
            const hkUint32 primaryMap = m_primaryBitmap & (-1 << (primaryIdx + 1));
            if ( !primaryMap )
            {
                // No free blocks available, memory has been exhausted!
                return INVALID_BLOCK_ADDR;
            }

            primaryIdx      = hkMath::countTrailingZeros(primaryMap);
            secondaryMap    = m_secondaryBitmaps[primaryIdx];
        }

        secondaryIdx = hkMath::countTrailingZeros(secondaryMap);

        // Return the first block in the free list.
        return m_freeBlocks[primaryIdx][secondaryIdx];
    }

    // src: Havok 2013.2 hkcdPlanarGeometryPrimitivesCollection.inl:240 accessFreeBlock
    template <int LogMaxN>
    __forceinline typename Collection<LogMaxN>::Block* Collection<LogMaxN>::accessFreeBlock(hkUint32 polyId)
    {
        return reinterpret_cast<Block*>(&m_storage[polyId]);
    }

    // src: Havok 2013.2 hkcdPlanarGeometryPrimitivesCollection.inl:249 isPrevPhysicalBlockFree
    template <int LogMaxN>
    __forceinline int Collection<LogMaxN>::isPrevPhysicalBlockFree(hkUint32 blockAddr) const
    {
        // Check the last entry of the previous block
        const hkUint32 prevBlockEnd = m_storage[blockAddr - 1];
        return (int)(prevBlockEnd & FREE_BLOCK_FLAG);
    }

    // src: Havok 2013.2 hkcdPlanarGeometryPrimitivesCollection.inl:261 getPrevFreePhysicalBlockSize
    template <int LogMaxN>
    __forceinline hkUint32 Collection<LogMaxN>::getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const
    {
        return m_storage[blockAddr - 2];
    }

    // src: Havok 2013.2 hkcdPlanarGeometryPrimitivesCollection.inl:294 expandStorage
    template <int LogMaxN>
    __forceinline void Collection<LogMaxN>::expandStorage(hkUint32 allocSize)
    {
        // Need to grow the array
        hkUint32 blockAddr = m_storage.getSize() - MIN_BLOCK_SIZE;
        m_storage.setSize(blockAddr);                               // Remove last guard block
        m_storage.setSize(blockAddr + allocSize + MIN_BLOCK_SIZE, 0);
        m_storage.setSize(m_storage.getCapacity(), 0);              // Take advantage of all the allocated space
        const hkUint32 lastAddr = m_storage.getSize() - MIN_BLOCK_SIZE;
        const hkUint32 freeSize = lastAddr - blockAddr;

        // Set-up the blocks
        Block* freeBlock    = accessFreeBlock(blockAddr);
        Block* lastBlock    = accessFreeBlock(lastAddr);

        // Configure blocks
        freeBlock->setSize(freeSize);           lastBlock->setSize(MIN_BLOCK_SIZE);
        freeBlock->setFree();                   lastBlock->setAllocated();
        freeBlock->setNextBlockAddress(0);      lastBlock->setNextBlockAddress(0);
        freeBlock->setPrevBlockAddress(0);      lastBlock->setPrevBlockAddress(0);

        // Try to merge with the previous block
        if ( isPrevPhysicalBlockFree(blockAddr) )
        {
            // Get previous block
            const hkUint32 prevBlockSize    = getPrevFreePhysicalBlockSize(blockAddr);
            const hkUint32 prevBlockAddr    = blockAddr - prevBlockSize;
            Block* prevBlock        = accessFreeBlock(prevBlockAddr);

            // Remove previous block from the free lists
            hkUint32 primaryIdx, secondaryIdx;
            computeMapIndicesSearch(prevBlockSize, primaryIdx, secondaryIdx);
            remove(prevBlockAddr, primaryIdx, secondaryIdx);

            // Remove all start & end block markers from the two blocks
            m_storage[blockAddr - 1] = m_storage[blockAddr] = 0;

            // Configure prevBlock to expand over the newly allocated block
            prevBlock->setSize(prevBlockSize + freeSize);
            prevBlock->setFree();
            prevBlock->setNextBlockAddress(0);
            prevBlock->setPrevBlockAddress(0);

            blockAddr = prevBlockAddr;
        }

        // Insert the block into the free list
        insert(blockAddr);
    }

    // src: Havok 2013.2 hkcdPlanarGeometryPrimitivesCollection.inl:349 blockAlloc
    template <int LogMaxN>
    hkUint32 Collection<LogMaxN>::blockAlloc(hkUint32& allocSizeOut)
    {
        // Search for a big enough free block
        const hkUint32 allocSize = allocSizeOut;
        hkUint32 primaryIdx = 0, secondaryIdx = 0;
        computeMapIndicesAlloc(allocSize, primaryIdx, secondaryIdx);
        hkUint32 blockAddr = searchForSuitableBlock(primaryIdx, secondaryIdx);

        // Expand storage if necessary
        if ( blockAddr == INVALID_BLOCK_ADDR )
        {
            const hkUint32 M            = (primaryIdx + LOG_MIN_BLOCK_SIZE);
            const hkUint32 G            = hkMath::min2<hkUint32, hkUint32>(primaryIdx, LOG_MAX_DIVISIONS);
            const hkUint32 expandSize   = (1 << M) + secondaryIdx * (1 << (M - G));

            expandStorage(expandSize);
            blockAddr = searchForSuitableBlock(primaryIdx, secondaryIdx);
        }

        // Get block
        Block* block        = accessFreeBlock(blockAddr);
        const hkUint32 blockSize    = block->getSize();

        // Remove it from the free list
        remove(blockAddr, primaryIdx, secondaryIdx);

        // Trim any trailing free block space at the end of block
        allocSizeOut = blockSize;
        if ( blockSize >= allocSize + MIN_BLOCK_SIZE )
        {
            // Calculate the amount of space left in the remaining block.
            const hkUint32 remainingSize        = blockSize - allocSize;
            const hkUint32 remainingBlockAddr   = blockAddr + allocSize;
            Block* remainingBlock       = accessFreeBlock(remainingBlockAddr);

            // Configure blocks
            block->setSize(allocSize);
            remainingBlock->setSize(remainingSize);
            remainingBlock->setFree();
            remainingBlock->setNextBlockAddress(0);
            remainingBlock->setPrevBlockAddress(0);

            // Insert the remaining block into the free list
            allocSizeOut = allocSize;
            insert(remainingBlockAddr);
        }

        // Mark the block as allocated
        block->setAllocated();
        return blockAddr;
    }
}

// src: Havok 2014.1.0 hkcdPlanarGeometryPlanesCollection.h/.inl
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
    public:
        typedef hkcdPlanarGeometryPrimitives::Plane Plane;
        typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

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

        __forceinline PlaneId addPlane(const Plane& plane)
        {
            const PlaneId planeId(m_planes.getSize());
            m_planes.pushBack(plane);
            return planeId;
        }

    protected:
        hkVector4 m_offsetAndScale;                                      // 0x10
        hkArray<Plane, hkContainerHeapAllocator> m_planes;               // 0x20
        hkReferencedObject* m_cache;                                     // 0x30
        hkReferencedObject* m_criticalAccess;                            // 0x38
};

// src: Havok 2014.1.0 hkcdPlanarGeometryPolygonCollection.h/.inl
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
    public:
        struct PolygonIdDiscriminant {};
        typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
        struct VertexIdDiscriminant {};
        typedef hkHandle<hkUint32, PAYLOAD_MASK, VertexIdDiscriminant> VertexId;
        typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

        struct Polygon
        {
            enum { SUPPORT_PLANE_ID_OFFSET = 3 };

            __forceinline hkUint32 getMaterialId() const { return m_materialId & PAYLOAD_MASK; }
            __forceinline void setMaterialId(int mtlId) { m_materialId = (mtlId & PAYLOAD_MASK) | (m_materialId & BLOCK_FLAGS_MASK); }

            __forceinline PlaneId getSupportPlaneId() const { return PlaneId(m_supportId & PAYLOAD_MASK); }
            __forceinline void setSupportPlaneId(PlaneId pid) { m_supportId = (m_supportId & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK); }

            __forceinline PlaneId getBoundaryPlaneId(int i) const { return PlaneId((&m_supportId)[1 + (i << 1)] & PAYLOAD_MASK); }
            __forceinline void setBoundaryPlaneId(int i, PlaneId pid)
            {
                hkUint32& p = (&m_supportId)[1 + (i << 1)];
                p = (p & BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & PAYLOAD_MASK);
            }

            __forceinline VertexId getVertexId(int i) const { return VertexId((&m_supportId)[2 + (i << 1)] & PAYLOAD_MASK); }
            __forceinline void setVertexId(int i, VertexId vid)
            {
                hkUint32& v = (&m_supportId)[2 + (i << 1)];
                v = (v & BLOCK_FLAGS_MASK) | (vid.valueUnchecked() & PAYLOAD_MASK);
            }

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
            // Allocate polygon storage
            const int numDataElem   = numBoundaryPlanes << 1;
            hkUint32 allocSize      = hkMath::max2<hkUint32>(MIN_BLOCK_SIZE, (sizeof(Polygon) / sizeof(int)) + numDataElem);
            const PolygonId polyId(blockAlloc(allocSize));

            // Set it up
            Polygon& poly = accessPolygon(polyId);
            poly.setMaterialId(materialId);
            poly.setSupportPlaneId(supportPlaneId);

            // Get planes and mark the last one
            hkUint32* planes = &poly.m_supportId;
            planes[numDataElem] |= END_PAYLOAD_FLAG;

            return polyId;
        }

        __forceinline int getNumBoundaryPlanes(PolygonId polyId) const
        {
            const int* planes = &m_storage[polyId.value() + Polygon::SUPPORT_PLANE_ID_OFFSET];

            int count = 0;
            while ( !(planes[count] & END_PAYLOAD_FLAG) )
            {
                count += 2;
            }
            return (count >> 1);
        }
};

// src: Havok 2014.1.0 hkcdPlanarEntity.h
class hkcdPlanarEntity : public hkReferencedObject
{
    protected:
        hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;   // 0x10
};

// src: Havok 2014.1.0 hkcdPlanarGeometry.h/.inl
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
    public:
        typedef hkcdPlanarGeometryPrimitives::Plane Plane;
        typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
        typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
        typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
        typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;
        typedef hkcdPlanarGeometryPolygonCollection::VertexId VertexId;

        struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d>
        {
        };

        void appendGeometryPolygons(const hkcdPlanarGeometry& srcGeom, int* __restrict planeRemapTable, hkUint32 maxPlaneIdValue, const hkArray<PolygonId>& polygonIdsToAdd, hkArray<PolygonId>& addedPolygonIdsOut, bool flipWinding, int materialOffset);

        __forceinline PolygonId addPolygon(PlaneId supportPlane, hkUint32 material, int numBounds)
        {
            const PolygonId newPolyId   = m_polys->alloc(supportPlane, material, numBounds);
            Polygon& newPoly            = accessPolygon(newPolyId);

            // init the vertices ids
            for (int i = 0 ; i < numBounds ; i++)
            {
                newPoly.setVertexId(i, VertexId::invalid());
            }
            return newPolyId;
        }

        __forceinline const Polygon& getPolygon(PolygonId polyId) const { return m_polys->getPolygon(polyId); }
        __forceinline Polygon& accessPolygon(PolygonId polyId) { return m_polys->accessPolygon(polyId); }
        __forceinline int getNumBoundaryPlanes(PolygonId polyId) const { return m_polys->getNumBoundaryPlanes(polyId); }
        __forceinline const PlanesCollection* getPlanesCollection() const { return m_planes; }
        __forceinline PlanesCollection* accessPlanesCollection() { return m_planes; }

    protected:
        hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;    // 0x18
        hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;    // 0x20
        hkRefPtr<VertexStorage> m_vertices;                       // 0x28
};

//
//	Adds all polygons from the given geometry to this geometry. The planes are assumed to be already present in this geometry,
//	and a mapping from other to this geometry planes is expected as input

void hkcdPlanarGeometry::appendGeometryPolygons(const hkcdPlanarGeometry& srcGeom, int* __restrict planeRemapTable, hkUint32 maxPlaneIdValue, const hkArray<PolygonId>& polygonIdsToAdd, hkArray<PolygonId>& addedPolygonIdsOut, bool flipWinding, int materialOffset)
{
	const PlanesCollection* srcPlanes					= srcGeom.getPlanesCollection();
	const PlanesCollection* thisPlanes					= getPlanesCollection();
	const int inc = flipWinding ? 1 : -1;
	addedPolygonIdsOut.setSize(0);

	for (int pidx = polygonIdsToAdd.getSize() - 1 ; pidx >= 0 ; pidx--)
	{
		const PolygonId srcPolyId	= polygonIdsToAdd[pidx];
		const Polygon& srcPoly		= srcGeom.getPolygon(srcPolyId);
		const int numEdges			= srcGeom.getNumBoundaryPlanes(srcPolyId);
		const PlaneId srcSupportId	= srcPoly.getSupportPlaneId();
		const hkUint32 srcMtlId		= srcPoly.getMaterialId();

		// Add polygon if it has a valid remap value for its support plane
		const int suppPlaneIdx		= srcSupportId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
		if ( (maxPlaneIdValue == 0) || (srcSupportId.isValid() && PlaneId(planeRemapTable[suppPlaneIdx]).isValid() && (PlaneId(planeRemapTable[suppPlaneIdx]).value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)) < maxPlaneIdValue) )
		{
			// Allocate polygon in the merged geometry
			const PolygonId dstPolyId	= addPolygon(PlaneId::invalid(), srcMtlId + materialOffset, numEdges);
			Polygon& dstPoly			= accessPolygon(dstPolyId);
			addedPolygonIdsOut.pushBack(dstPolyId);

			// Map support plane
			if ( srcSupportId.isValid() )
			{
				const int oldPlaneIdx		= srcSupportId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
				int newPlaneIdx				= planeRemapTable[oldPlaneIdx] & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
				Plane oldPlane;				srcPlanes->getPlane(srcSupportId, oldPlane);
				// We may want to add the plane now (only processed if maxPlaneIdValue == 0, to allow including dangling polygons whose support plane might not be part of the solid)
				if ( !PlaneId(newPlaneIdx).isValid() )
				{
					newPlaneIdx						= accessPlanesCollection()->addPlane(oldPlane).value();
					planeRemapTable[oldPlaneIdx]	= newPlaneIdx;
				}
				Plane newPlane;				thisPlanes->getPlane(PlaneId(newPlaneIdx), newPlane);
				PlaneId newPlaneId			( newPlaneIdx | (hkcdPlanarGeometryPredicates::sameOrientation(oldPlane, newPlane) ? 0 : hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG));
				newPlaneId					= flipWinding ? hkcdPlanarGeometryPrimitives::getOppositePlaneId(newPlaneId) : newPlaneId;

				dstPoly.setSupportPlaneId(newPlaneId);
			}

			// Map boundary planes
			for (int sbi = numEdges - 1, dbi = flipWinding ? 0 : sbi, dvi = 0, svi = 0; sbi >= 0; sbi--, dbi += inc, dvi++, svi -= inc)
			{
				if ( svi == -1 )
				{
					svi = numEdges - 1;
				}

				const PlaneId oldPlaneId = srcPoly.getBoundaryPlaneId(sbi);

				if ( oldPlaneId.isValid() )
				{
					const int oldPlaneIdx		= oldPlaneId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
					int newPlaneIdx				= planeRemapTable[oldPlaneIdx] & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
					Plane oldPlane;				srcPlanes->getPlane(oldPlaneId, oldPlane);
					// We may want to add the plane now
					if ( !PlaneId(newPlaneIdx).isValid() )
					{
						newPlaneIdx						= accessPlanesCollection()->addPlane(oldPlane).value();
						planeRemapTable[oldPlaneIdx]	= newPlaneIdx;
					}
					Plane newPlane;				thisPlanes->getPlane(PlaneId(newPlaneIdx), newPlane);
					const PlaneId newPlaneId	( newPlaneIdx | (hkcdPlanarGeometryPredicates::sameOrientation(oldPlane, newPlane) ? 0 : hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG));

					dstPoly.setBoundaryPlaneId(dbi, newPlaneId);

					// Copy the vertex
					hkVector4d& dstVtx = m_vertices->expandOne();
					dstVtx = (*srcGeom.m_vertices)[srcPoly.getVertexId(svi).value()];
					dstPoly.setVertexId(dvi, VertexId(m_vertices->getSize() - 1));
				}
			}
		}
	}
}
