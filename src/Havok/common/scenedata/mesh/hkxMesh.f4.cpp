// Functions of Havok/common/scenedata/mesh/hkxMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkxMeshSection.h"

// @f4 0x141a88060  Havok/common/scenedata/mesh/hkxMesh.cpp:18
// src: PC_PDB_2019 0x141a88060

extern "C" void* hkContainerHeapAllocator_s_alloc[];







class hkxMesh : public hkReferencedObject {
public:
    hkArray<hkRefPtr<hkxMeshSection>> m_sections;
    hkArray<hkRefPtr<hkxMeshSection>> m_userChannelInfos;

    virtual ~hkxMesh();
};

hkxMesh::~hkxMesh() {
}
