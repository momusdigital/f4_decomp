// ExtraReservedMarkers: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class Actor;
struct MarkerUsedData;

class ExtraReservedMarkers : public BSExtraData
{
public:
    virtual ~ExtraReservedMarkers();
    bool GetMarkerReserved(unsigned int) const;
    void SetMarkerReserved(unsigned int, Actor *, bool);

    BSTArray<MarkerUsedData,BSTArrayHeapAllocator> ReservedMarkerArray;   // 0x18
};   // 0x30
