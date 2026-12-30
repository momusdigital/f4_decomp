// TESRegionGrassObjectList: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"

class TESRegionGrassObject;

class TESRegionGrassObjectList : public BSSimpleList<TESRegionGrassObject *>
{
public:
    virtual ~TESRegionGrassObjectList();
    void AddTailSimple(TESRegionGrassObject *);
    bool RemoveTOL(unsigned int, int);
    bool RemoveTOL(TESRegionGrassObject *);
    void Clear();
    TESRegionGrassObject *Find(unsigned int, int);
    TESRegionGrassObjectList *Copy(TESRegionGrassObjectList *);
    void MergeLists(float, TESRegionGrassObjectList *, float);

    bool bOwnsTESRegionGrassObjectMemory;   // 0x18
    unsigned int iCount;   // 0x1c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool Add(TESRegionGrassObject *);
};   // 0x20
