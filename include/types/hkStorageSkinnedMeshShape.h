// hkStorageSkinnedMeshShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkSkinnedMeshShape.h"
#include "types/hkStringPtr.h"

class hkClass;
class hkStorageSkinnedMeshShape : public hkSkinnedMeshShape
{
public:
    virtual ~hkStorageSkinnedMeshShape();
    virtual int getNumBoneSections() const;
    virtual int getNumParts() const;
    virtual const char *getName() const;

    __declspec(align(8)) uint8_t m_bonesBuffer[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_boneSets[0x10];   // hkArray<hkSkinnedMeshShape::BoneSet,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_boneSections[0x10];   // hkArray<hkSkinnedMeshShape::BoneSection,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_parts[0x10];   // hkArray<hkSkinnedMeshShape::Part,hkContainerHeapAllocator>, 0x40
    hkStringPtr m_name;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x58
