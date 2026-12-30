// hkbProjectStringData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

class hkbProjectStringData : public hkReferencedObject
{
public:
    virtual ~hkbProjectStringData();

    __declspec(align(8)) uint8_t m_animationFilenames[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_behaviorFilenames[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_characterFilenames[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_eventNames[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x40
    hkStringPtr m_animationPath;   // 0x50
    hkStringPtr m_behaviorPath;   // 0x58
    hkStringPtr m_characterPath;   // 0x60
    hkStringPtr m_scriptsPath;   // 0x68
    hkStringPtr m_fullPathToSource;   // 0x70
    hkStringPtr m_rootPath;   // 0x78
};   // 0x80
