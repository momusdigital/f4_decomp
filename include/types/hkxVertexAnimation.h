// hkxVertexAnimation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkxVertexBuffer.h"

class hkxVertexAnimation : public hkReferencedObject
{
public:
    virtual ~hkxVertexAnimation();

    float m_time;   // 0x10
    hkxVertexBuffer m_vertData;   // 0x18
    __declspec(align(8)) uint8_t m_vertexIndexMap[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0xa0
    __declspec(align(8)) uint8_t m_componentMap[0x10];   // hkArray<hkxVertexAnimation::UsageMap,hkContainerHeapAllocator>, 0xb0
};   // 0xc0
