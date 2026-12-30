// BSSpeedSampleStateData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiBinaryStream;

struct BSSpeedSampleStateData
{
public:
    void LoadBinary(NiBinaryStream &);

    __declspec(align(8)) uint8_t DirSampleA[0x18];   // BSTArray<BSSpeedSampleStateData::DirectionSampleData,BSTArrayHeapAllocator>, 0x0
    int iState;   // 0x18
    float fDirectionMin;   // 0x1c
    float fDirectionMax;   // 0x20
    float fInputSpeedMin;   // 0x24
    float fInputSpeedMax;   // 0x28
};   // 0x30
