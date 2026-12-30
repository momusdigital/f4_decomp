// TESRegionObjectList: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"

class TESRegionObject;

class TESRegionObjectList : public BSSimpleList<TESRegionObject *>
{
public:
    virtual ~TESRegionObjectList();
    bool Add(TESRegionObject *);
    void Clear();
    TESRegionObjectList *Copy(TESRegionObjectList *);

    bool bOwnsTESRegionObjectMemory;   // 0x18
    unsigned int iCount;   // 0x1c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool RemoveTOL(TESRegionObject *);
    bool IsInListTOL(TESRegionObject *, bool, bool);
    TESRegionObject *FindByFormID(unsigned int);
    TESRegionObject *CheckForZeroRadius(TESRegionObject *);
};   // 0x20
