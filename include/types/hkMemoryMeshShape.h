// hkMemoryMeshShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkMeshShape.h"
#include "types/hkStringPtr.h"

struct hkMeshSection;

class hkMemoryMeshShape : public hkMeshShape
{
public:
    virtual ~hkMemoryMeshShape();
    virtual int getNumSections() const;
    virtual void lockSection(int, unsigned char, hkMeshSection &) const;

    __declspec(align(8)) uint8_t m_sections[0x10];   // hkArray<hkMemoryMeshShape::Section,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_indices16[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_indices32[0x10];   // hkArray<unsigned int,hkContainerHeapAllocator>, 0x30
    hkStringPtr m_name;   // 0x40
};   // 0x48
