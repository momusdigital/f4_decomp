// hkaAnimationContainer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkaAnimationContainer : public hkReferencedObject
{
public:
    virtual ~hkaAnimationContainer();

    __declspec(align(8)) uint8_t m_skeletons[0x10];   // hkArray<hkRefPtr<hkaSkeleton>,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_animations[0x10];   // hkArray<hkRefPtr<hkaAnimation>,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_bindings[0x10];   // hkArray<hkRefPtr<hkaAnimationBinding>,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_attachments[0x10];   // hkArray<hkRefPtr<hkaBoneAttachment>,hkContainerHeapAllocator>, 0x40
    __declspec(align(8)) uint8_t m_skins[0x10];   // hkArray<hkRefPtr<hkaMeshBinding>,hkContainerHeapAllocator>, 0x50
};   // 0x60
