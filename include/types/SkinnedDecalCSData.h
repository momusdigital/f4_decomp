// SkinnedDecalCSData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

struct SkinnedDecalCSData
{
public:
    void DeleteBuffers();

    unsigned int IndexCount;   // 0x0
    unsigned int VertCount;   // 0x4
    unsigned int Stride;   // 0x8
    unsigned __int64 VertexDesc;   // 0x10
    void *pOutputSkinnedData;   // SkinnedDecalCSData::SkinnedData *, 0x18
    unsigned int *pOutputIndexData;   // 0x20
    unsigned char *pOutputPackedData;   // 0x28
    void *pSBOutputSkinnedData;   // BSGraphics::StructuredBuffer *, 0x30
    void *pSBOutputIndexData;   // BSGraphics::StructuredBuffer *, 0x38
    void *pSBOutputPackedData;   // BSGraphics::StructuredBuffer *, 0x40
    NiPoint3 geomPosition;   // 0x48
};   // 0x58
