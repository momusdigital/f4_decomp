// BSGeometrySegmentSharedData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "types/BSGeometrySegmentFlagData.h"

class BSFixedString;
class NiStream;

class BSGeometrySegmentFlagData;
class BSGeometrySegmentSharedData : public BSIntrusiveRefCounted
{
public:
    void SaveBinary(NiStream &);
    void LoadBinary(NiStream &);
    void LoadSSF(const BSFixedString &, const char *);

    BSFixedString SSFFileName;   // 0x8
    unsigned int uiNumSegments;   // 0x10
    unsigned int uiTotalNumSegments;   // 0x14
    unsigned int *pSegmentStarts;   // 0x18
    void *pPerSegmentSharedData;   // BSGeometrySegmentSharedData::PerSegmentSharedData *, 0x20
    BSGeometrySegmentFlagData SegmentsEnabledData;   // 0x28
    bool bProcessedCutOffsets;   // 0x60

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ClearValidCutOffsets();
    BSGeometrySegmentFlagData &QSegmentsEnabledData();
};   // 0x68
