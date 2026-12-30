// src: PC_PDB_2019 0x141fddc70 (names, layouts: Geiger-1 hklayout)
// src: Havok 2013.2 hkcdVertexGeometry.cpp:941 hkcdVertexGeometry::createFromPlanarGeometry (body, statement order, names)
// src: Havok 2013.2 hkcdVertexGeometry.h/.inl, hkcdPlanarGeometry.inl, hkcdPlanarEntity.h (inline helpers)
// src: Havok 2014.1 hkcdPlanarGeometryPolygonCollection.inl (boundary planes interleaved with cell ids, as the listing shows)
// src: Havok 2013.2 hkcdPlanarGeometryPrimitivesCollection.h/.inl (Collection<LogMaxN>, blockAlloc at .inl:349 and the inline members it uses)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#include "hkPlanarPrelude.h"

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;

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

// src: Havok 2013.2 hkcdPlanarEntity.h
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    __forceinline hkcdPlanarEntityDebugger* accessDebugger() { return m_debugger; }

    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;   // 0x10
};

// src: Havok 2014.1 hkcdPlanarGeometryPolygonCollection.h/.inl
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant {};
    typedef hkHandle<unsigned int, 0, PolygonIdDiscriminant> PolygonId;
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

    struct Polygon
    {
        __forceinline unsigned int getMaterialId() const { return m_materialId & PAYLOAD_MASK; }
        __forceinline PlaneId getSupportPlaneId() const { return PlaneId(m_supportId & PAYLOAD_MASK); }
        __forceinline PlaneId getBoundaryPlaneId(int i) const { return PlaneId((&m_supportId)[1 + (i << 1)] & PAYLOAD_MASK); }

        unsigned int m_materialId;
        unsigned int m_posCellId;
        unsigned int m_negCellId;
        unsigned int m_supportId;
    };

    __forceinline const Polygon& getPolygon(PolygonId polyId) const
    {
        return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]);
    }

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
};

// src: Havok 2013.2 hkcdPlanarGeometry.h/.inl
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
    typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;

    __forceinline const Polygon& getPolygon(PolygonId polyId) const { return m_polys->getPolygon(polyId); }
    __forceinline int getNumBoundaryPlanes(PolygonId polyId) const { return m_polys->getNumBoundaryPlanes(polyId); }
    __forceinline hkcdPlanarGeometryPlanesCollection* accessPlanesCollection() { return m_planes; }

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;    // 0x18
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;    // 0x20
    hkRefPtr<hkReferencedObject> m_vertices;                  // 0x28
};

// src: Havok 2013.2 hkcdVertexGeometry.h/.inl
class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
    typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
    typedef hkcdPlanarGeometryPolygonCollection::Polygon Polygon;

    struct hkcdVertexGeometry_Vertex   // Vertex in the SDK (renamed: the bare name is a shared-header type)
    {
        __forceinline void setPlanesAndId(PlaneId planeIdA, PlaneId planeIdB, PlaneId planeIdC, int vtxId)
        {
            const int mask = ~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG;
            hkIntVector vtx;    vtx.set(planeIdA.value() & mask, planeIdB.value() & mask, planeIdC.value() & mask, vtxId);
            m_planes.setSortS32<3, HK_SORT_ASCENDING>(vtx);
        }

        hkIntVector m_planes;   // 0x0
        hkIntVector m_pos;      // 0x10
    };

    struct LineIdDiscriminant {};
    typedef hkHandle<unsigned int, 0xFFFFFFFFU, LineIdDiscriminant> LineId;

    struct Line
    {
        __forceinline void set(PlaneId planeIdA, PlaneId planeIdB, LineId lineId)
        {
            const int mask = ~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG;
            hkIntVector v;  v.set(planeIdA.value() & mask, planeIdB.value() & mask, 0, lineId.value());

            m_data.setSortS32<2, HK_SORT_ASCENDING>(v);
        }

        hkIntVector m_data;
    };

    enum EdgeIdConstants
    {
        NUM_BITS_EDGE_ID = 28,
        FLIPPED_EDGE_BIT = NUM_BITS_EDGE_ID,
        FLIPPED_EDGE_FLAG = 1 << FLIPPED_EDGE_BIT,
    };

    struct EdgeIdDiscriminant {};
    typedef hkHandle<unsigned int, 0xFFFFFFFFU, EdgeIdDiscriminant> EdgeId;

    struct Edge
    {
        __forceinline void set(int vtxA, int vtxB, LineId lineId, EdgeId edgeId)
        {
            hkIntVector v;  v.set(vtxA, vtxB, lineId.valueUnchecked(), edgeId.valueUnchecked());
            m_data.setSortS32<2, HK_SORT_ASCENDING>(v);
        }

        __forceinline int getStartVertex() const { return m_data.getComponent<0>(); }

        hkIntVector m_data;
    };

    struct VPolygonIdDiscriminant {};
    typedef hkHandle<unsigned int, 0, VPolygonIdDiscriminant> VPolygonId;

    struct VPolygon
    {
        __forceinline void setMaterialId(int mtlId)
        {
            m_materialId = (mtlId & hkcdPlanarGeometryPrimitives::Collection<28>::PAYLOAD_MASK) | (m_materialId & hkcdPlanarGeometryPrimitives::Collection<28>::BLOCK_FLAGS_MASK);
        }

        __forceinline void setBoundaryEdgeId(int i, EdgeId pid)
        {
            unsigned int& p = (&m_userData)[1 + i];
            p = (p & hkcdPlanarGeometryPrimitives::Collection<28>::BLOCK_FLAGS_MASK) | (pid.valueUnchecked() & hkcdPlanarGeometryPrimitives::Collection<28>::PAYLOAD_MASK);
        }

        __forceinline void setUserData(unsigned int userData)
        {
            m_userData = (m_userData & hkcdPlanarGeometryPrimitives::Collection<28>::BLOCK_FLAGS_MASK) | (userData & hkcdPlanarGeometryPrimitives::Collection<28>::PAYLOAD_MASK);
        }

        unsigned int m_materialId;
        unsigned int m_userData;
    };

    class VPolygonCollectionBase : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
    public:
        __forceinline VPolygonId alloc(unsigned int materialId, unsigned int userData, int numEdges)
        {
            // Allocate polygon storage
            unsigned int allocSize = hkMath::max2<unsigned int>(MIN_BLOCK_SIZE, (sizeof(VPolygon) / sizeof(int)) + numEdges);
            const VPolygonId polyId(blockAlloc(allocSize));

            // Set it up
            VPolygon& poly = *reinterpret_cast<VPolygon*>(&m_storage[polyId.value()]);
            poly.setMaterialId(materialId);
            poly.setUserData(userData);

            // Get edges and mark the last one
            unsigned int* edges = &poly.m_userData;
            edges[numEdges] |= END_PAYLOAD_FLAG;

            return polyId;
        }
    };

    struct VPolygonCollection : public VPolygonCollectionBase
    {
        __forceinline VPolygon& accessPolygon(VPolygonId polyId)
        {
            return *reinterpret_cast<VPolygon*>(&m_storage[polyId.value()]);
        }
    };

    hkcdVertexGeometry(hkcdPlanarGeometryPlanesCollection* planesCollection, hkcdPlanarEntityDebugger* debugger);   // 0x141fdd9d0

    static hkcdVertexGeometry* createFromPlanarGeometry(const hkcdPlanarGeometry* srcGeom, const hkArray<PolygonId, hkContainerHeapAllocator>& allPolys);

    void weldIdenticalVertices();   // 0x141fde220
    void weldIdenticalLines();      // 0x141fdfca0
    void weldVertices();            // 0x141fde410
    void weldLines();               // 0x141fdfe90
    void repairTJunctions();        // 0x141fe11a0
    void weldIdenticalEdges();      // 0x141fe0fb0

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;               // 0x18
    hkArray<hkcdVertexGeometry_Vertex, hkContainerHeapAllocator> m_vertices;   // 0x20
    hkArray<Line, hkContainerHeapAllocator> m_lines;                     // 0x30
    hkArray<Edge, hkContainerHeapAllocator> m_edges;                     // 0x40
    VPolygonCollection m_polys;                                          // 0x50
};

typedef char hkcdVertexGeometry_size_check[sizeof(hkcdVertexGeometry) == 0xde0 ? 1 : -1];

//
//	Creates a vertex geometry from the given planar geometry

hkcdVertexGeometry* hkcdVertexGeometry::createFromPlanarGeometry(const hkcdPlanarGeometry* srcGeom, const hkArray<PolygonId, hkContainerHeapAllocator>& allPolys)
{
    // Create an empty geometry
    hkcdPlanarGeometry* ncGeom  = const_cast<hkcdPlanarGeometry*>(srcGeom);
    hkcdVertexGeometry* vRep    = new hkcdVertexGeometry(ncGeom->accessPlanesCollection(), ncGeom->accessDebugger());

    // Collect the raw vertices and lines (i.e. "infinite" polygon edges)
    const int numPolys = allPolys.getSize();
    for (int k = 0; k < numPolys; k++)
    {
        const PolygonId polyId  = allPolys[k];
        const Polygon& srcPoly  = srcGeom->getPolygon(polyId);
        const int numVerts      = srcGeom->getNumBoundaryPlanes(polyId);

        // Add a vertex polygon
        const VPolygonId vPolyId = vRep->m_polys.alloc(srcPoly.getMaterialId(), polyId.value(), numVerts);
        VPolygon& vPoly = vRep->m_polys.accessPolygon(vPolyId);

        // Add all vertices, edges, and lines
        const int vtxBase                   = vRep->m_vertices.getSize();
        hkcdVertexGeometry_Vertex* dstVtx   = vRep->m_vertices.expandBy(numVerts);
        Edge* dstEdge                       = vRep->m_edges.expandBy(numVerts);
        Line* dstLine                       = vRep->m_lines.expandBy(numVerts);

        const PlaneId supportPlaneId    = srcPoly.getSupportPlaneId();
        PlaneId prevPlaneId             = srcPoly.getBoundaryPlaneId(numVerts - 1);
        for (int crt = 0; crt < numVerts; crt++)
        {
            const PlaneId crtPlaneId    = srcPoly.getBoundaryPlaneId(crt);
            const int vtxId             = vtxBase + crt;
            const LineId lineId         (vtxId);

            dstVtx[crt].setPlanesAndId(supportPlaneId, prevPlaneId, crtPlaneId, vtxId);
            dstLine[crt].set(supportPlaneId, crtPlaneId, lineId);
            dstEdge[crt].set(vtxId, vtxBase + ((crt + 1) % numVerts), lineId, EdgeId(vtxId));

            const EdgeId eid((dstEdge[crt].getStartVertex() == vtxId) ? vtxId : vtxId | FLIPPED_EDGE_FLAG);
            vPoly.setBoundaryEdgeId(crt, eid);

            prevPlaneId = crtPlaneId;
        }
    }

    // Weld identical vertices
    vRep->weldIdenticalVertices();

    // Weld identical lines
    vRep->weldIdenticalLines();

    // Weld all vertices
    vRep->weldVertices();

    // Weld all lines
    vRep->weldLines();

    // Fix T-junctions. After this step, the polygons may have colinear boundary segments!
    vRep->repairTJunctions();

    // Collapse all duplicate edges
    vRep->weldIdenticalEdges();

    // Return geometry
    return vRep;
}
