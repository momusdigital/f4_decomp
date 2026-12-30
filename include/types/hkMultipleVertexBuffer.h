// hkMultipleVertexBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkMeshVertexBuffer.h"

class hkClass;
class hkMeshVertexBuffer;
struct hkVertexFormat;

class hkMultipleVertexBuffer : public hkMeshVertexBuffer
{
public:
    virtual ~hkMultipleVertexBuffer();
    virtual hkMeshVertexBuffer *clone();
    virtual bool isSharable();
    virtual void getVertexFormat(hkVertexFormat &);
    virtual int getNumVertices();
    void addElement(int, int);
    void addVertexBuffer(hkMeshVertexBuffer *);
    void completeConstruction();
    virtual const hkClass *getClassType() const;
    void _unlockVertexBuffers();

    __declspec(align(8)) uint8_t m_vertexFormat[0x104];   // hkVertexFormat, 0x10
    __declspec(align(8)) uint8_t m_lockedElements[0x10];   // hkArray<hkMultipleVertexBuffer::LockedElement,hkContainerHeapAllocator>, 0x118
    __declspec(align(8)) uint8_t m_lockedBuffer[0x8];   // hkRefPtr<hkMemoryMeshVertexBuffer>, 0x128
    __declspec(align(8)) uint8_t m_elementInfos[0x10];   // hkArray<hkMultipleVertexBuffer::ElementInfo,hkContainerHeapAllocator>, 0x130
    __declspec(align(8)) uint8_t m_vertexBufferInfos[0x10];   // hkArray<hkMultipleVertexBuffer::VertexBufferInfo,hkContainerHeapAllocator>, 0x140
    int m_numVertices;   // 0x150
    hkBool m_isLocked;   // 0x154
    unsigned int m_updateCount;   // 0x158
    hkBool m_writeLock;   // 0x15c
    hkBool m_isSharable;   // 0x15d
    hkBool m_constructionComplete;   // 0x15e
};   // 0x160
