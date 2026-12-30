// TESRegionDataGrass: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/TESRegionData.h"

class TESFile;
class TESRegionData;
class TESRegionGrassObjectList;

class TESRegionDataGrass : public TESRegionData
{
public:
    virtual ~TESRegionDataGrass();
    virtual bool LoadRegionDataGrass(TESFile *);
    virtual TESRegionGrassObjectList *GetObjectList();
    virtual TESRegionData *Copy() const;
    virtual void BlendInto(const TESRegionData *, unsigned int);

    TESRegionGrassObjectList *pObjects;   // 0x10
};   // 0x18
