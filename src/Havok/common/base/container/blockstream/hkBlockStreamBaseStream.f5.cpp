// Functions of Havok/common/base/container/blockstream/hkBlockStreamBaseStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14175ddd0  Havok/common/base/container/blockstream/hkBlockStreamBaseStream.cpp:190
class hkThreadLocalBlockStreamAllocator;
class hkBlockStreamAllocator;

namespace hkBlockStreamBase
{
    struct Block
    {
        hkUint16 m_numElements;
        int m_blockIndexInStream;
        Block* m_next;
    };

    class Range
    {
    public:
        Block* m_startBlock;
        hkUint16 m_startByteLocation;
        hkUint16 m_startBlockNumElements;
        int m_numElements;
    };

    class Stream
    {
    public:
        void moveExclusiveRangeToBack(hkThreadLocalBlockStreamAllocator* __restrict tlAllocator,
                                      const Range* rangeInOut);

    private:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
}

// src: PC_PDB_2019 0x14175ddd0
void hkBlockStreamBase::Stream::moveExclusiveRangeToBack(
    hkThreadLocalBlockStreamAllocator* __restrict tlAllocator, const Range* rangeInOut)
{
    unsigned remaining = rangeInOut->m_numElements;
    if (!remaining)
        return;

    int count = 1;
    Block* block = rangeInOut->m_startBlock;
    while (remaining > block->m_numElements)
    {
        remaining -= block->m_numElements;
        block = block->m_next;
        ++count;
    }

    int start = rangeInOut->m_startBlock->m_blockIndexInStream;
    m_blocks.reserve(m_blocks.getSize() + count);
    m_blocks.insertAt(m_blocks.getSize(), &m_blocks[start], count);
    m_blocks.removeAtAndCopy(start, count);

    for (int i = start; i < m_blocks.getSize(); ++i)
        m_blocks[i]->m_blockIndexInStream = i;
    if (start > 0)
        m_blocks[start - 1]->m_next = m_blocks[start];
    int previous = m_blocks.getSize() - count - 1;
    if (previous >= 0)
        m_blocks[previous]->m_next = m_blocks[previous + 1];
    m_blocks.back()->m_next = 0;
}
