// hkcdPlanarGeometryPrimitives::Collection<28>::blockAlloc(hkUint32& allocSizeOut)
// src: PC_PDB_2019 0x141f18920 (function name)
// src: Havok 2013.2.0 SDK, Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPrimitivesCollection.h and .inl (Collection and its Block: declarations and bodies)
// src: Havok 2014.1.0 SDK, Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPrimitivesCollection.h and .inl (every line used here reads the same)
// src: Havok 2013.2.0 SDK, Common/Base/Types/hkBaseDefs.h (HK_NEXT_MULTIPLE_OF)
#include "f4_common.h"
#include "hkPlanarPrelude.h"

#define HK_NEXT_MULTIPLE_OF(ALIGNMENT, VALUE)  ( ((VALUE) + ((ALIGNMENT)-1)) & (~((ALIGNMENT)+(VALUE)*0-1)) )

namespace hkcdPlanarGeometryPrimitives
{
    template <int LogMaxN>
    class Collection : public hkReferencedObject
    {
        public:

            /// Constants. We store free blocks in lists as follows:
            ///        32 - LOG_MIN_BLOCK_SIZE master lists, each storing free blocks with sizes between [2^M, 2^(M + 1) - 1]
            ///        Each master list is divided into a set of sub-lists, the number of divisions being maximum 32.
            enum
            {
                LOG_MIN_BLOCK_SIZE    = 2,                                        ///< L = log_2(MIN_BLOCK_SIZE)
                LOG_MAX_BLOCK_SIZE    = LogMaxN,                                    ///< Cannot allocate more than this, as we would overwrite our block flags
                MIN_BLOCK_SIZE        = (1 << LOG_MIN_BLOCK_SIZE),                ///< Minimum block size is 4 ints.
                MAX_BLOCK_SIZE        = (1 << LOG_MAX_BLOCK_SIZE),                ///< Maximum block size in ints.
                LOG_MAX_DIVISIONS    = 5,                                        ///< log_2(MAX_DIVISIONS)
                MAX_DIVISIONS        = (1 << LOG_MAX_DIVISIONS),                    ///< We divide blocks into at most 32 subdivisions
                NUM_SECONDARY_BMPS    = LOG_MAX_BLOCK_SIZE - LOG_MIN_BLOCK_SIZE,    ///< The number of secondary bitmaps

                /// The first block is reserved for internal use, so we use address 0 to mark invalid addresses.
                INVALID_BLOCK_ADDR    = 0,

                /// Special block markers
                END_PAYLOAD_BIT        = LogMaxN            + 1,    ///< Marks the end of the used data in an allocated block.
                END_BLOCK_BIT        = END_PAYLOAD_BIT    + 1,    ///< Marks the end of the allocated block.
                FREE_BLOCK_BIT        = END_BLOCK_BIT        + 1,    ///< Marks a free block
                END_PAYLOAD_FLAG    = 1 << END_PAYLOAD_BIT,
                END_BLOCK_FLAG        = 1 << END_BLOCK_BIT,
                FREE_BLOCK_FLAG        = 1 << FREE_BLOCK_BIT,

                BLOCK_FLAGS_MASK    = (hkUint32)(-1 << END_PAYLOAD_BIT),
                PAYLOAD_MASK        = ~BLOCK_FLAGS_MASK,
            };

        protected:

            // A free memory block
            struct Block
            {
                /// Marks the block as allocated
                __forceinline void setAllocated();
                __forceinline int isAllocated() const;

                /// Marks the block as free
                __forceinline void setFree();
                __forceinline int isFree() const;

                /// Gets / Sets the size of the block
                __forceinline void setSize(int size);
                __forceinline hkUint32 getSize() const;

                // Gets / Sets the previous block address
                __forceinline hkUint32 getPrevBlockAddress() const;
                __forceinline void setPrevBlockAddress(hkUint32 prevAddr);

                // Gets / Sets the next block address
                __forceinline hkUint32 getNextBlockAddress() const;
                __forceinline void setNextBlockAddress(hkUint32 nextAddr);

                hkUint32 m_prevBlockAddr;        ///< Address of the previous free block in the list
                hkUint32 m_nextBlockAddr;        ///< Address of the next free block in the list
                hkUint32 m_size;                ///< Block size (in ints)
                hkUint32 m_endTerminator;        ///< Block end terminator
            };

        public:

            /// Allocates a block having the given size (in ints).
            hkUint32 blockAlloc(hkUint32& blockSize);

            /// Frees the given polygon
            __forceinline void blockFree(hkUint32 blockAddr);
            void blockFree(hkUint32 blockAddr, hkUint32 payloadLen);

            /// Creates the collection with the given initial size
            void create(int initialFreeSize);

            /// Deallocates all polygons
            void clear();

            /// Copies the given polygon collection over this
            void copy(const Collection& other);

            // Expands the available storage by at least the requested size.
            __forceinline void expandStorage(hkUint32 allocSize);

        protected:

            // Retrieves the free block at the given Id.
            __forceinline const Block* getFreeBlock(hkUint32 polyId) const;
            __forceinline Block* accessFreeBlock(hkUint32 polyId);

            /// Computes the primary and secondary map indices for allocating a block of size n.
            /// The size is augmented to a higher value such that the indices always point to blocks with size >= n.
            __forceinline void computeMapIndicesAlloc(hkUint32 allocSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

            /// Searches for a suitable free block
            __forceinline hkUint32 searchForSuitableBlock(hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

            /// Computes the primary and secondary map indices for inserting a block of size n into the free lists.
            __forceinline void computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const;

            /// Inserts a free block into one of the lists
            __forceinline void insert(hkUint32 blockAddr);

            // Removes a free block from the given free list.
            __forceinline void remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx);

            // Returns true if the previous physical block relative to the given address is free
            __forceinline int isPrevPhysicalBlockFree(hkUint32 blockAddr) const;

            // Returns the size of the previous block. This function will succeed only if the block is free and assert otherwise!
            __forceinline hkUint32 getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const;

            // Computes the size of the given allocated block
            __forceinline hkUint32 computeBlockSize(hkUint32 blockAddr) const;

            /// Computes the payload size of the given allocated block
            __forceinline hkUint32 computePayloadSize(hkUint32 blockAddr) const;

            /// Returns the next allocated block address
            __forceinline hkUint32 getNextAllocatedAddress(hkUint32 blockAddr) const;

            /// Returns the previous allocated block address
            __forceinline hkUint32 getPrevAllocatedAddress(int blockAddr) const;

        protected:

            hkArray<int> m_storage;    ///< The memory buffer

            /// Primary free blocks bit-field. If the I-th bit is set, we have available
            /// free blocks with sizes in [2^(I + L), 2^(I + L + 1) - 1]
            hkUint32 m_primaryBitmap;

            /// Secondary free blocks bit-fields. If the I-th bit of the M-th bitmap is set, we have available
            /// free blocks with sizes[2^(M + L) + I * 2^(M + L - G), 2^(M + L) + (I + 1) * 2^(M + L - G) - 1],
            /// where G = min(M, LOG_MAX_DIVISIONS)
            hkUint32 m_secondaryBitmaps[NUM_SECONDARY_BMPS];

            /// Heads of the free block lists
            hkUint32 m_freeBlocks[NUM_SECONDARY_BMPS][MAX_DIVISIONS];
    };
}

template <int LogMaxN>
__forceinline typename hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block*
    hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::accessFreeBlock(hkUint32 polyId)
{
    return reinterpret_cast<Block*>(&m_storage[polyId]);
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setSize(int size)
{
    // Store the size twice, once in m_size and another time in this[size - 1],
    // so we can retrieve it when accessing a block from the left
    m_size = size;
    reinterpret_cast<int*>(this)[size - 2] = size;
    reinterpret_cast<int*>(this)[size - 1] |= END_BLOCK_FLAG;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setAllocated()
{
    m_prevBlockAddr &= ~FREE_BLOCK_FLAG;
    reinterpret_cast<int*>(this)[m_size - 1] &= ~FREE_BLOCK_FLAG;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setFree()
{
    m_prevBlockAddr |= FREE_BLOCK_FLAG;
    reinterpret_cast<int*>(this)[m_size - 1] |= FREE_BLOCK_FLAG;
}

template <int LogMaxN>
__forceinline int hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::isFree() const
{
    const hkUint32 f = (m_prevBlockAddr & FREE_BLOCK_FLAG);
    return f;
}


template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getSize() const
{
    return m_size;
}


template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getNextBlockAddress() const
{
    return m_nextBlockAddr;
}

template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::getPrevBlockAddress() const
{
    return m_prevBlockAddr & PAYLOAD_MASK;
}

template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setNextBlockAddress(hkUint32 nextAddr)
{
    m_nextBlockAddr = nextAddr;
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setPrevBlockAddress(hkUint32 prevAddr)
{
    m_prevBlockAddr = (prevAddr & PAYLOAD_MASK) | (m_prevBlockAddr & BLOCK_FLAGS_MASK);
}


template <int LogMaxN>
__forceinline int hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::isPrevPhysicalBlockFree(hkUint32 blockAddr) const
{
    // Check the last entry of the previous block
    const hkUint32 prevBlockEnd = m_storage[blockAddr - 1];
    return (int)(prevBlockEnd & FREE_BLOCK_FLAG);
}


template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::getPrevFreePhysicalBlockSize(hkUint32 blockAddr) const
{
    return m_storage[blockAddr - 2];
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computeMapIndicesSearch(hkUint32 blockSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const
{
    const hkUint32 M    = 31 - hkMath::countLeadingZeros(blockSize);                                    // Compute M such that allocSize is in [2^M, 2^(M + 1) - 1]
    hkUint32 n            = blockSize & (~(1 << M));                                                        // Cancel-out the base alloc size, i.e. 2^M
    const hkUint32 G    = hkMath::min2<hkUint32, hkUint32>(M - LOG_MIN_BLOCK_SIZE, LOG_MAX_DIVISIONS);    // Compute the granularity for this size
    const hkUint32 K    = n >> (M - G);                                                                    // Compute K such that n is in [k * 2^(M - G), (k + 1) * 2^(M - G + 1) - 1]

    // Store output
    primaryIdxOut    = M - LOG_MIN_BLOCK_SIZE;
    secondaryIdxOut    = K;
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::computeMapIndicesAlloc(hkUint32 allocSize, hkUint32& primaryIdxOut, hkUint32& secondaryIdxOut) const
{
    const hkUint32 M    = 31 - hkMath::countLeadingZeros(allocSize);                                    // Compute M such that allocSize is in [2^M, 2^(M + 1) - 1]
    hkUint32 n            = allocSize & (~(1 << M));                                                        // Cancel-out the base alloc size, i.e. 2^M
    const hkUint32 G    = hkMath::min2<hkUint32, hkUint32>(M - LOG_MIN_BLOCK_SIZE, LOG_MAX_DIVISIONS);    // Compute the granularity for this size
    n                    = HK_NEXT_MULTIPLE_OF(1 << (M - G), n);                                            // Augment n to the next multiple of 2^(M - G) so we are certain the block size is >= n
    const hkUint32 K    = n >> (M - G);                                                                    // Compute K such that n is in [k * 2^(M - G), (k + 1) * 2^(M - G + 1) - 1]

    // Propagate "carry" bit from K and store output
    primaryIdxOut    = M + (K >> G) - LOG_MIN_BLOCK_SIZE;
    secondaryIdxOut    = K & (~(1 << G));
}


template <int LogMaxN>
__forceinline hkUint32 hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::searchForSuitableBlock(hkUint32& primaryIdx, hkUint32& secondaryIdx) const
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

        primaryIdx        = hkMath::countTrailingZeros(primaryMap);
        secondaryMap    = m_secondaryBitmaps[primaryIdx];
    }

    // Sanity check - second level bitmap should be non-null
    secondaryIdx = hkMath::countTrailingZeros(secondaryMap);

    // Return the first block in the free list.
    return m_freeBlocks[primaryIdx][secondaryIdx];
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::expandStorage(hkUint32 allocSize)
{
    // Need to grow the array
    hkUint32 blockAddr = m_storage.getSize() - MIN_BLOCK_SIZE;
    m_storage.setSize(blockAddr);                                // Remove last guard block
    m_storage.setSize(blockAddr + allocSize + MIN_BLOCK_SIZE, 0);
    m_storage.setSize(m_storage.getCapacity(), 0);                // Take advantage of all the allocated space
    const hkUint32 lastAddr    = m_storage.getSize() - MIN_BLOCK_SIZE;
    const hkUint32 freeSize    = lastAddr - blockAddr;

    // Set-up the blocks
    Block* freeBlock    = accessFreeBlock(blockAddr);
    Block* lastBlock    = accessFreeBlock(lastAddr);

    // Configure blocks
    freeBlock->setSize(freeSize);            lastBlock->setSize(MIN_BLOCK_SIZE);
    freeBlock->setFree();                    lastBlock->setAllocated();
    freeBlock->setNextBlockAddress(0);        lastBlock->setNextBlockAddress(0);
    freeBlock->setPrevBlockAddress(0);        lastBlock->setPrevBlockAddress(0);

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


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::insert(hkUint32 blockAddr)
{
    // Get block and compute the indices in the lists
    Block* block        = accessFreeBlock(blockAddr);
    const hkUint32 blockSize    = block->getSize();
    hkUint32 primaryIdx, secondaryIdx;
    computeMapIndicesSearch(blockSize, primaryIdx, secondaryIdx);

    // Insert
    {
        // Add block to the head of its list. List heads are always valid (i.e. either at
        // address 0 or another valid block). If the list head is 0, we can always change its prev
        // to point anywhere, as the other block's next will point to 0, i.e. invalid entry.
        hkUint32& headAddr    = m_freeBlocks[primaryIdx][secondaryIdx];
        Block* head    = accessFreeBlock(headAddr);

        block->setNextBlockAddress(headAddr);
        block->setPrevBlockAddress(INVALID_BLOCK_ADDR);
        head->setPrevBlockAddress(blockAddr);
        headAddr = blockAddr;

        // Mark the bitmaps appropriately
        m_primaryBitmap                    |= (1 << primaryIdx);
        m_secondaryBitmaps[primaryIdx]    |= (1 << secondaryIdx);
    }
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::remove(hkUint32 blockAddr, hkUint32 primaryIdx, hkUint32 secondaryIdx)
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


template <>
hkUint32 hkcdPlanarGeometryPrimitives::Collection<28>::blockAlloc(hkUint32& allocSizeOut)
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
        const hkUint32 expandSize    = (1 << M) + secondaryIdx * (1 << (M - G));

        expandStorage(expandSize);
        blockAddr = searchForSuitableBlock(primaryIdx, secondaryIdx);
    }

    // We found a block, mark it as used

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
        const hkUint32 remainingBlockAddr    = blockAddr + allocSize;
        Block* remainingBlock        = accessFreeBlock(remainingBlockAddr);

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
