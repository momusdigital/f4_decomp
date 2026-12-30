// hkbGenerateNodesJobNodeSetup: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbNode;

struct hkbGenerateNodesJobNodeSetup
{
public:
    hkbNode *m_node;   // 0x0
    void *m_data;   // 0x8
    void *m_tracks;   // hkbGeneratorOutput::Tracks *, 0x10
    int m_trackSizeBytes;   // 0x18
    int m_dataSizeBytes;   // 0x1c
    int m_firstChildIndex;   // 0x20
    int m_numChildren;   // 0x24
    __declspec(align(4)) uint8_t m_nodeType[0x4];   // hkEnum<enum hkbNodeType,int>, 0x28
    int m_spuOutputIndex;   // 0x2c
    int m_cpuOutputIndex;   // 0x30
    int m_trackReadWriteFlags;   // 0x34
    signed char m_variableAndAttributeSetupIndex;   // 0x38
};   // 0x40
