// BGSLargeRefData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESFile;
class TESObjectCELL;
class TESObjectREFR;

class BGSLargeRefData
{
public:
    void LoadChunk(TESFile *);
    void AddOverlapData(unsigned int, unsigned int, unsigned int);
    void RemoveOverlapDataForRef(unsigned int);
    void AddOverlapDataForRef(TESObjectREFR *);
    static bool IsLargeRef(TESObjectREFR *);
    static bool ShouldAttachLargeRef(TESObjectREFR *);
    void HandleCellAttachDetach(TESObjectCELL *, bool);
    void PromoteLargeRefsForCell(TESObjectCELL *);
    void DemoteLargeRefsForCell(TESObjectCELL *);
    void ClearPromoteTask(TESObjectCELL *);

    __declspec(align(8)) uint8_t CellOverlappingRefMap[0x30];   // BSTHashMap<unsigned int,BSTArray<BGSLargeRefData::REF_CELL_DATA,BSTArrayHeapAllocator> *,B, 0x0
    __declspec(align(8)) uint8_t CellPromoteTaskMap[0x30];   // BSTHashMap<unsigned int,NiPointer<QueuedPromoteLargeReferencesTask>,BSTDefaultScatterTable, 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ClearAllOverlapData();
};   // 0x60
