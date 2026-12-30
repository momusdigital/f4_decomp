// hkxMeshSection: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hkGeometry;

class hkxMeshSection : public hkReferencedObject
{
public:
    virtual ~hkxMeshSection();
    void getTriangleIndices(unsigned int, unsigned int &, unsigned int &, unsigned int &) const;
    void appendGeometry(hkGeometry &, int);

    __declspec(align(8)) uint8_t m_vertexBuffer[0x8];   // hkRefPtr<hkxVertexBuffer>, 0x10
    __declspec(align(8)) uint8_t m_indexBuffers[0x10];   // hkArray<hkRefPtr<hkxIndexBuffer>,hkContainerHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t m_material[0x8];   // hkRefPtr<hkxMaterial>, 0x28
    __declspec(align(8)) uint8_t m_userChannels[0x10];   // hkArray<hkRefVariant,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_vertexAnimations[0x10];   // hkArray<hkRefPtr<hkxVertexAnimation>,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_linearKeyFrameHints[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x50
    __declspec(align(8)) uint8_t m_boneMatrixMap[0x10];   // hkArray<hkMeshBoneIndexMapping,hkContainerHeapAllocator>, 0x60

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int getNumTriangles() const;
};   // 0x70
