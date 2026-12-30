// hkbManualSelectorGeneratorInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbManualSelectorGeneratorInternalState : public hkReferencedObject
{
public:
    virtual ~hkbManualSelectorGeneratorInternalState();

    short m_currentGeneratorIndex;   // 0x10
    short m_generatorIndexAtActivate;   // 0x12
    __declspec(align(8)) uint8_t m_activeTransitions[0x10];   // hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator>, 0x18
};   // 0x28
