// hkSkinBinding: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkMeshShape.h"

class hkSkinBinding : public hkMeshShape
{
public:
    virtual ~hkSkinBinding();
    int findBone(const char *) const;

    __declspec(align(8)) uint8_t m_skin[0x8];   // hkRefPtr<hkMeshShape>, 0x10
    __declspec(align(8)) uint8_t m_worldFromBoneTransforms[0x10];   // hkArray<hkMatrix4f,hkContainerHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t m_boneNames[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x28
};   // 0x38
