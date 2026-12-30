// BSGeometrySegmentFlagData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

class BSFixedString;
class BSGeometrySegmentData;

class BSGeometrySegmentFlagData
{
public:
    void SetAllSegmentBoneNames(const BSFixedString &);
    void SetSegmentBoneName(const unsigned int, const BSFixedString &);
    const char *GetSegmentBoneName(const unsigned int) const;
    bool GetAllSegmentsAreEnabled() const;
    void ApplyTo(BSGeometrySegmentData &) const;

    __declspec(align(8)) uint8_t SegmentDeltas[0x30];   // BSTHashMap<unsigned int,BSFixedString,BSTDefaultScatterTable>, 0x0
    BSFixedString BaseBoneName;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void EnableAll();
    bool GetEnabled(const unsigned int) const;
};   // 0x38
