// hkbStateMachineInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkbStateMachineInternalState : public hkReferencedObject
{
public:
    virtual ~hkbStateMachineInternalState();

    __declspec(align(8)) uint8_t m_activeTransitions[0x10];   // hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_transitionFlags[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_wildcardTransitionFlags[0x10];   // hkArray<unsigned char,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_delayedTransitions[0x10];   // hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator>, 0x40
    float m_timeInState;   // 0x50
    float m_lastLocalTime;   // 0x54
    int m_currentStateId;   // 0x58
    int m_previousStateId;   // 0x5c
    int m_nextStartStateIndexOverride;   // 0x60
    hkBool m_stateOrTransitionChanged;   // 0x64
    hkBool m_echoNextUpdate;   // 0x65
    hkBool m_hasEventlessWildcardTransitions;   // 0x66
};   // 0x68
