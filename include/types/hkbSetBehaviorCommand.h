// hkbSetBehaviorCommand: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkClass;
class hkbSetBehaviorCommand : public hkReferencedObject
{
public:
    virtual ~hkbSetBehaviorCommand();

    unsigned __int64 m_characterId;   // 0x10
    __declspec(align(8)) uint8_t m_behavior[0x8];   // hkRefPtr<hkbBehaviorGraph>, 0x18
    __declspec(align(8)) uint8_t m_rootGenerator[0x8];   // hkRefPtr<hkbGenerator>, 0x20
    __declspec(align(8)) uint8_t m_referencedBehaviors[0x10];   // hkArray<hkRefPtr<hkbBehaviorGraph>,hkContainerHeapAllocator>, 0x28
    int m_startStateIndex;   // 0x38
    hkBool m_randomizeSimulation;   // 0x3c
    int m_padding;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x48
