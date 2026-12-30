// hkaMeshBinding: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

class hkaMeshBinding : public hkReferencedObject
{
public:
    virtual ~hkaMeshBinding();

    __declspec(align(8)) uint8_t m_mesh[0x8];   // hkRefPtr<hkxMesh>, 0x10
    hkStringPtr m_originalSkeletonName;   // 0x18
    hkStringPtr m_name;   // 0x20
    __declspec(align(8)) uint8_t m_skeleton[0x8];   // hkRefPtr<hkaSkeleton>, 0x28
    __declspec(align(8)) uint8_t m_mappings[0x10];   // hkArray<hkaMeshBinding::Mapping,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_boneFromSkinMeshTransforms[0x10];   // hkArray<hkTransformf,hkContainerHeapAllocator>, 0x40
};   // 0x50
