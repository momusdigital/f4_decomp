// TESRegionList: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"

class NiPoint2;
class NiPoint3;
class TESRegion;
class TESRegionData;
class TESRegionPoint;
class TESWorldSpace;

class TESRegionList : public BSSimpleList<TESRegion *>
{
public:
    virtual ~TESRegionList();
    bool Add(TESRegion *);
    bool RemoveRL(unsigned int);
    bool RemoveRL(TESRegion *);
    void Clear();
    TESRegion *Find(const char *);
    TESRegion *Find(BSStringT<char,-1,DynamicMemoryManagementPol> *);
    TESRegion *Find(unsigned int);
    TESRegionData *GetDerivedData(int, TESRegionPoint *, const TESWorldSpace *);
    TESRegionData *GetDerivedData(int, const NiPoint3 &, const TESWorldSpace *);
    TESRegionData *GetDerivedData(int, const NiPoint2 &, const TESWorldSpace *);

    bool bOwnsRegionMemory;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool HasData(int, bool);
};   // 0x20
