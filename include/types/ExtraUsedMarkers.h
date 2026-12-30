// ExtraUsedMarkers: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class Actor;
struct MarkerUsedData;

class ExtraUsedMarkers : public BSExtraData
{
public:
    virtual ~ExtraUsedMarkers();
    bool GetMarkerUsed(unsigned int) const;
    void SetMarkerUsed(unsigned int, Actor &, bool);

    BSTArray<MarkerUsedData,BSTArrayHeapAllocator> UsedMarkerArray;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool HasUsedMarker() const;
};   // 0x30
