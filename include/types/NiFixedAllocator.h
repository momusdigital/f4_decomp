// NiFixedAllocator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSCriticalSection.h"

class NiFixedAllocator
{
public:
    void Reserve(unsigned __int64);
    void DoDeallocate(void *);
    void *VicinityFind(void *);
    void Init(unsigned __int64);
    void *Allocate();
    void Deallocate(void *);

    unsigned __int64 m_stBlockSize;   // 0x0
    unsigned char m_ucNumBlocks;   // 0x8
    void *m_pkChunks;   // NiFixedAllocator::Chunk *, 0x10
    unsigned __int64 m_stNumChunks;   // 0x18
    unsigned __int64 m_stMaxNumChunks;   // 0x20
    void *m_pkAllocChunk;   // NiFixedAllocator::Chunk *, 0x28
    void *m_pkDeallocChunk;   // NiFixedAllocator::Chunk *, 0x30
    void *m_pkEmptyChunk;   // NiFixedAllocator::Chunk *, 0x38
    BSCriticalSection m_kCriticalSection;   // 0x40
};   // 0x68
