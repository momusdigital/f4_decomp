// hkSkinnedRefMeshShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkMeshShape.h"
#include "types/hkStringPtr.h"

class hkMeshShape;
class hkQTransformf;

class hkSkinnedRefMeshShape : public hkMeshShape
{
public:
    virtual ~hkSkinnedRefMeshShape();
    static hkSkinnedRefMeshShape *create(const hkMeshShape **, const hkQTransformf *, int);
    virtual const char *getName() const;

    __declspec(align(8)) uint8_t m_skinnedMeshShape[0x8];   // hkRefPtr<hkSkinnedMeshShape>, 0x10
    __declspec(align(8)) uint8_t m_bones[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t m_localFromRootTransforms[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x28
    hkStringPtr m_name;   // 0x38
};   // 0x40
