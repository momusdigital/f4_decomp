// hkxMesh: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hkGeometry;

class hkxMesh : public hkReferencedObject
{
public:
    virtual ~hkxMesh();
    void appendGeometry(hkGeometry &, void *) const;
    void removeUserChannel(int);

    __declspec(align(8)) uint8_t m_sections[0x10];   // hkArray<hkRefPtr<hkxMeshSection>,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_userChannelInfos[0x10];   // hkArray<hkRefPtr<hkxMesh::UserChannelInfo>,hkContainerHeapAllocator>, 0x20
};   // 0x30
