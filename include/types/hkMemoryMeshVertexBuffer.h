// hkMemoryMeshVertexBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkMeshVertexBuffer.h"

class hkMeshVertexBuffer;
struct hkVertexFormat;

class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    virtual ~hkMemoryMeshVertexBuffer();
    virtual void getVertexFormat(hkVertexFormat &);
    virtual int getNumVertices();
    virtual hkMeshVertexBuffer *clone();
    virtual bool isSharable();
    void setVertexFormat(const hkVertexFormat &);
    void setNumVerticesAndZero(int);
    static int calculateElementOffsets(const hkVertexFormat &, int *);
    static int calculateElementOffset(const hkVertexFormat &, int, int);
    void handleEndian();

    __declspec(align(8)) uint8_t m_format[0x104];   // hkVertexFormat, 0x10
    int m_elementOffsets[32];   // 0x114
    __declspec(align(8)) uint8_t m_memory[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x198
    int m_vertexStride;   // 0x1a8
    hkBool m_locked;   // 0x1ac
    int m_numVertices;   // 0x1b0
    hkBool m_isBigEndian;   // 0x1b4
    hkBool m_isSharable;   // 0x1b5
};   // 0x1b8
