// CalculateCompassMarkersFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class CalculateCompassMarkersFunctor
{
public:
    void UpdateLocationMarkers();
    void UpdateEnemyMarkers();
    void ClearParamList();

    __declspec(align(8)) uint8_t HUDMarkerDataA[0x38];   // BSTObjectArena<HUDMarkerData,BSTObjectArenaHeapAlloc,48>, 0x0
    BSTArray<unsigned int,BSTArrayHeapAllocator> CompassLocationIndices;   // 0x38
    unsigned int uiLocationUpdateIndex;   // 0x50
};   // 0x58
