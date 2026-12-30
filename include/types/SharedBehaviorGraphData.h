// SharedBehaviorGraphData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbBehaviorGraph;

struct SharedBehaviorGraphData
{
public:
    __declspec(align(8)) uint8_t AnimationBindingMap[0x30];   // BSTHashMap<BSFixedString,BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHa, 0x0
    __declspec(align(8)) uint8_t mNameToEventID[0x30];   // BSTHashMap<BSFixedString,int,BSTDefaultScatterTable>, 0x30
    __declspec(align(8)) uint8_t mNameToVariableID[0x30];   // BSTHashMap<BSFixedString,int,BSTDefaultScatterTable>, 0x60
    __declspec(align(8)) uint8_t mNameToCharacterPropertyID[0x30];   // BSTHashMap<BSFixedString,int,BSTDefaultScatterTable>, 0x90
    hkbBehaviorGraph *pRootSubGraph;   // 0xc0
    __declspec(align(8)) uint8_t LoadedSubBehaviorA[0x18];   // BSTSmallArray<LoadedBehavior,1>, 0xc8
    __declspec(align(8)) uint8_t StateMachineTemplateMap[0x30];   // BSTHashMap<unsigned short,hkbStateMachine *,BSTDefaultScatterTable>, 0xe0
    __declspec(align(8)) uint8_t spGlobalTransitionData[0x8];   // BSTSmartPointer<BShkbGlobalTransitionData,BSTSmartPointerHavokRefCount>, 0x110
};   // 0x118
