// TESScenePhaseEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct TESScenePhaseEvent
{
public:
    unsigned int uiSceneFormID;   // 0x0
    unsigned int uiPhaseIndex;   // 0x4
    int eType;   // 0x8
    unsigned short usQuestStageID;   // 0xc
    __declspec(align(8)) uint8_t pCallback[0x8];   // BSTSmartPointer<REFREventCallbacks::IEventCallback,BSTSmartPointerIntrusiveRefCount>, 0x10
};   // 0x18
