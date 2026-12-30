// LOADED_REF_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPointer.h"

class TESWaterForm;

struct LOADED_REF_DATA
{
public:
    void SetFlag(unsigned int, bool);
    bool GetFlag(unsigned int);

    __declspec(align(8)) uint8_t HandleList[0x8];   // BSModelDB::HandleListHead, 0x0
    NiPointer<NiAVObject> m_spData3D;   // 0x8
    TESWaterForm *pCurrentWaterType;   // 0x10
    float fRelevantWaterHeight;   // 0x18
    float fCachedRadius;   // 0x1c
    unsigned short iFlags;   // 0x20
    short iUnderwaterCount;   // 0x22
};   // 0x28
