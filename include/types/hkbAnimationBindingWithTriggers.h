// hkbAnimationBindingWithTriggers: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
    virtual ~hkbAnimationBindingWithTriggers();

    __declspec(align(8)) uint8_t m_binding[0x8];   // hkRefPtr<hkaAnimationBinding>, 0x10
    __declspec(align(8)) uint8_t m_triggers[0x10];   // hkArray<hkbAnimationBindingWithTriggers::Trigger,hkContainerHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t m_name[0x8];   // hkDebugOnlyMember<hkStringPtr>, 0x28
};   // 0x30
