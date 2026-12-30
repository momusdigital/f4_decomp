// hkbAuxiliaryNodeInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

class hkClass;
class hkbAuxiliaryNodeInfo : public hkReferencedObject
{
public:
    virtual ~hkbAuxiliaryNodeInfo();

    uint8_t m_type[0x2];   // hkEnum<enum hkbToolNodeType::NodeType,unsigned short>, 0x10
    unsigned char m_depth;   // 0x12
    hkStringPtr m_referenceBehaviorName;   // 0x18
    __declspec(align(8)) uint8_t m_selfTransitionNames[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x30
