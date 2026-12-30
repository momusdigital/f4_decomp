// hkMemoryMeshBody: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkMatrix4f.h"
#include "types/hkMeshBody.h"
#include "types/hkStringPtr.h"

class hkMeshVertexBuffer;

class hkClass;
class hkMemoryMeshBody : public hkMeshBody
{
public:
    virtual ~hkMemoryMeshBody();
    virtual hkMeshVertexBuffer *getVertexBuffer(int);

    hkMatrix4f m_transform;   // 0x10
    __declspec(align(8)) uint8_t m_transformSet[0x8];   // hkRefPtr<hkIndexedTransformSet>, 0x50
    __declspec(align(8)) uint8_t m_shape[0x8];   // hkRefPtr<hkMeshShape const >, 0x58
    __declspec(align(8)) uint8_t m_vertexBuffers[0x10];   // hkArray<hkMeshVertexBuffer *,hkContainerHeapAllocator>, 0x60
    hkStringPtr m_name;   // 0x70

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x80
