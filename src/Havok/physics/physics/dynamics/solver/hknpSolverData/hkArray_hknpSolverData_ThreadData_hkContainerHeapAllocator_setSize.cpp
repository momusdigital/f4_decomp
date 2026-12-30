// src: PC_PDB_2019 0x1418f6a70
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

extern "C" hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

template <>
class hkArray<hknpSolverData::ThreadData, hkContainerHeapAllocator> : public hkArrayBase<hknpSolverData::ThreadData> {
public:
    void setSize(int size);
};

void hkArray<hknpSolverData::ThreadData, hkContainerHeapAllocator>::setSize(int size) {
    hkArrayBase<hknpSolverData::ThreadData>::_setSize(hkContainerHeapAllocator_s_alloc, size);
}
