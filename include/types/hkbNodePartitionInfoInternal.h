// hkbNodePartitionInfoInternal: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"

struct hkbNodePartitionInfoInternal
{
public:
    int m_partitionIndex;   // 0x0
    int m_nodeIndexInPartition;   // 0x4
    int m_spuOutputIndex;   // 0x8
    int m_numNodeSetups;   // 0xc
    __declspec(align(4)) uint8_t m_generatorType[0x4];   // hkEnum<enum hkbNodeType,int>, 0x10
    hkBool m_outputOnCpu;   // 0x14
};   // 0x18
