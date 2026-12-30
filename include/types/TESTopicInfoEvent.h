// TESTopicInfoEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

struct TESTopicInfoEvent
{
public:
    NiPointer<TESObjectREFR> hSpeakerRef;   // 0x0
    __declspec(align(8)) uint8_t pCallback[0x8];   // BSTSmartPointer<REFREventCallbacks::IEventCallback,BSTSmartPointerIntrusiveRefCount>, 0x8
    unsigned int uiTopicInfoFormID;   // 0x10
    int eType;   // 0x14
    unsigned short usStage;   // 0x18
};   // 0x20
