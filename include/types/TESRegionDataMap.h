// TESRegionDataMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSLocalizedString.h"
#include "types/TESRegionData.h"

class TESRegionData;

class TESFile;
class TESRegionDataMap : public TESRegionData
{
public:
    virtual ~TESRegionDataMap();
    virtual void BlendInto(const TESRegionData *, unsigned int);

    BGSLocalizedString MapName;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool LoadRegionDataMap(TESFile *);
};   // 0x18
