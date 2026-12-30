// src: PC_PDB_2019 0x1418f6480
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkBlockStreamAllocator.h"

struct hkBlockStreamBase {
    struct Block;
    class Stream {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
};

struct hknpSolverData {
    struct ThreadData {
        hkBlockStreamBase::Stream m_activePairStream;
        hkBlockStreamBase::Stream m_jacMovingStream;
        hkBlockStreamBase::Stream m_jacFixedStream;
        hkBlockStreamBase::Stream m_jacConstraintsStream;
        hkBlockStreamBase::Stream m_solverTempsStream;
        ~ThreadData();
    };
};

template <>
class hkArrayBase<hknpSolverData::ThreadData> {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };
    hknpSolverData::ThreadData* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _setSize(hkMemoryAllocator& alloc, int n);
};

void hkArrayBase<hknpSolverData::ThreadData>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & CAPACITY_MASK;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, sizeof(hknpSolverData::ThreadData));
    }
    hkArrayUtil::destruct(m_data + n, m_size - n, hkTrait::TypeIsClass());
    hkArrayUtil::construct(m_data + m_size, n - m_size, hkTrait::TypeIsClass());
    m_size = n;
}
