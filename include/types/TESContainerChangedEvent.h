// TESContainerChangedEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct TESContainerChangedEvent
{
public:
    unsigned int uiOldContainerFormID;   // 0x0
    unsigned int uiNewContainerFormID;   // 0x4
    unsigned int uiBaseObjFormID;   // 0x8
    int iItemCount;   // 0xc
    unsigned int uiReferenceFormID;   // 0x10
    unsigned short usUniqueID;   // 0x14
};   // 0x18
