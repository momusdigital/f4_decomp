// hkDisplayMesh: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDisplayGeometry.h"

class hkDisplayMesh : public hkDisplayGeometry
{
public:
    virtual ~hkDisplayMesh();
    void serializeMeshData();
    void freeSerializedMeshData();
    int getSeriaizedMeshDataSize() const;
    const char *getSeriaizedMeshData() const;

    __declspec(align(8)) uint8_t m_mesh[0x8];   // hkRefPtr<hkMeshBody>, 0x70
    __declspec(align(8)) uint8_t m_meshAsTagfile[0x10];   // hkArray<char,hkContainerHeapAllocator>, 0x78
};   // 0x90
