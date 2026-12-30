// hkDisplayWireframe: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDisplayGeometry.h"

class hkDisplayWireframe : public hkDisplayGeometry
{
public:
    virtual ~hkDisplayWireframe();
    virtual void buildGeometry();

    __declspec(align(8)) uint8_t m_lines[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x70
};   // 0x80
