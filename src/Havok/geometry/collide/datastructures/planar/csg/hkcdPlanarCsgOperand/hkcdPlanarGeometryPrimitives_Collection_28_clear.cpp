// hkcdPlanarGeometryPrimitives::Collection<28>::clear()
// src: PC_PDB_2019 0x141f036d0 (function name)
// src: Havok 2013.2.0 SDK, Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPrimitivesCollection.h and .inl (Collection and its Block: declarations and bodies)
// src: Havok 2014.1.0 SDK, Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPrimitivesCollection.h and .inl (every line used here reads the same)
#include "f4_common.h"
#include "hkPlanarPrelude.h"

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
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setNextBlockAddress(hkUint32 nextAddr)
{
    m_nextBlockAddr = nextAddr;
}


template <int LogMaxN>
__forceinline void hkcdPlanarGeometryPrimitives::Collection<LogMaxN>::Block::setPrevBlockAddress(hkUint32 prevAddr)
{
    m_prevBlockAddr = (prevAddr & PAYLOAD_MASK) | (m_prevBlockAddr & BLOCK_FLAGS_MASK);
}


template <>
void hkcdPlanarGeometryPrimitives::Collection<28>::clear()
{
    // We will create two allocated blocks, marking the beginning and end of the entire memory buffer.
    m_storage.setSize(0);
    m_storage.setSize((MIN_BLOCK_SIZE << 1), 0);
    Block* firstBlock    = accessFreeBlock(0);
    Block* lastBlock    = accessFreeBlock(MIN_BLOCK_SIZE);

    // Configure blocks
    firstBlock->setSize(MIN_BLOCK_SIZE);    lastBlock->setSize(MIN_BLOCK_SIZE);
    firstBlock->setAllocated();                lastBlock->setAllocated();
    firstBlock->setNextBlockAddress(0);        lastBlock->setNextBlockAddress(0);
    firstBlock->setPrevBlockAddress(0);        lastBlock->setPrevBlockAddress(0);

    // No free blocks
    m_primaryBitmap    = 0;
    for (int i = 0; i < NUM_SECONDARY_BMPS; i++)
    {
        m_secondaryBitmaps[i] = 0;
        for (int j = 0; j < MAX_DIVISIONS; j++)
        {
            m_freeBlocks[i][j] = INVALID_BLOCK_ADDR;
        }
    }
}
