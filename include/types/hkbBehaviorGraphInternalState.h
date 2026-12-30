// hkbBehaviorGraphInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbBehaviorGraphInternalState : public hkReferencedObject
{
public:
    virtual ~hkbBehaviorGraphInternalState();

    __declspec(align(8)) uint8_t m_nodeInternalStateInfos[0x10];   // hkArray<hkRefPtr<hkbNodeInternalStateInfo>,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_variableValueSet[0x8];   // hkRefPtr<hkbVariableValueSet>, 0x20
};   // 0x28
