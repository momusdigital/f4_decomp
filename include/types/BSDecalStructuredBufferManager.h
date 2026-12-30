// BSDecalStructuredBufferManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSDecalStructuredBufferManager
{
public:
    void ReleaseBuffers();
    void InvalidateBuffers();
    void CheckBuffers(unsigned int);

    void *pInputBuffer[2];   // BSGraphics::StructuredBuffer *, 0x0
    void *pOutputBuffer;   // BSGraphics::StructuredBuffer *, 0x10
    unsigned int BufferSize;   // 0x18
    unsigned int AverageSize;   // 0x1c
    unsigned int RemainingFrameCount;   // 0x20
    unsigned int BufferIndex;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void UpdateInputBuffer(unsigned int, unsigned int, const void *);
};   // 0x28
