// Functions of Havok/physics/physics/dynamics/solver/mxjacobiansorter/hknpMxJacobianSorter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1419d2820  Havok/physics/physics/dynamics/solver/mxjacobiansorter/hknpMxJacobianSorter.cpp:13
struct hknpCsContactJacWriter {
    uint64_t m_blockStream;
    char* m_currentBlock;
    int32_t m_currentByteLocation;
    int32_t m_currentBlockNumElems;
};

struct hknpMxJacobianSorter {
    uint8_t unk000[0x810];
    hknpCsContactJacWriter* m_jacWriter;
    int getJacobianLocation(unsigned int unused, void** out1, void** out2);
};

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(hknpCsContactJacWriter* block);

int hknpMxJacobianSorter::getJacobianLocation(unsigned int bodyIdsHashCode, void** jacOut, void** jacOnPpuOut)
{
    hknpCsContactJacWriter* block = m_jacWriter;
    int32_t offset = block->m_currentByteLocation;
    void* result;
    if (offset + 0x150 <= 0xfe0)
        result = block->m_currentBlock + 0x20 + offset;
    else
        result = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(block);

    *jacOut = result;
    *jacOnPpuOut = result;

    hknpCsContactJacWriter* block2 = m_jacWriter;
    block2->m_currentByteLocation += 0x150;
    ++block2->m_currentBlockNumElems;
    return 0;
}
