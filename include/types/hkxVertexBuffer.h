// hkxVertexBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkxVertexDescription.h"

class hkxVertexDescription;

class hkxVertexBuffer : public hkReferencedObject
{
public:
    virtual ~hkxVertexBuffer();
    int getNumVertices() const;
    void setNumVertices(int, const hkxVertexDescription &);
    const hkxVertexDescription &getVertexDesc() const;
    void copy(const hkxVertexBuffer &, bool);
    void copyVertex(const hkxVertexBuffer &, int, int);

    __declspec(align(8)) uint8_t m_data[0x68];   // hkxVertexBuffer::VertexData, 0x10
    hkxVertexDescription m_desc;   // 0x78
};   // 0x88
