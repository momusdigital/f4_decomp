// TESRegionDataList: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"
#include "types/TESRegionData.h"

class TESRegionData;

class TESRegion;
class TESRegionDataList : public BSSimpleList<TESRegionData *>
{
public:
    bool RemoveRDL(const int);
    bool RemoveRDL(TESRegionData *);
    void Clear();
    TESRegionData *Find(const int);
    bool Validate();

    bool bOwnsDataMemory;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool Add(TESRegionData *);
    TESRegionDataList *Copy(TESRegionDataList *);
    void Initialize(TESRegion *);
};   // 0x18
