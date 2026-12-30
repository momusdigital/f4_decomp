// hkxIndexBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkClass;
class hkxIndexBuffer : public hkReferencedObject
{
public:
    virtual ~hkxIndexBuffer();
    int getNumTriangles() const;
    bool getTriangleIndices(unsigned int, unsigned int &, unsigned int &, unsigned int &);

    uint8_t m_indexType[0x1];   // hkEnum<enum hkxIndexBuffer::IndexType,signed char>, 0x10
    __declspec(align(8)) uint8_t m_indices16[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t m_indices32[0x10];   // hkArray<unsigned int,hkContainerHeapAllocator>, 0x28
    unsigned int m_vertexBaseOffset;   // 0x38
    unsigned int m_length;   // 0x3c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x40
