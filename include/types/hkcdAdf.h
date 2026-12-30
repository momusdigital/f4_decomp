// hkcdAdf: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkAabb.h"
#include "types/hkVector4f.h"

struct hkcdAdf
{
public:
    float m_accuracy;   // 0x0
    hkAabb m_domain;   // 0x10
    hkVector4f m_origin;   // 0x30
    hkVector4f m_scale;   // 0x40
    float m_range[2];   // 0x50
    __declspec(align(8)) uint8_t m_nodes[0x10];   // hkArray<unsigned int,hkContainerHeapAllocator>, 0x58
    __declspec(align(8)) uint8_t m_voxels[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x68
};   // 0x80
