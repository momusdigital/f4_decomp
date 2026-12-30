// hclScratchBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hclBuffer.h"

class hclScratchBufferDefinition;

class hclScratchBuffer : public hclBuffer
{
public:
    virtual ~hclScratchBuffer();
    virtual void *_prepareRuntimeBuffers(void *);

    const hclScratchBufferDefinition *m_definition;   // 0x110
};   // 0x120
