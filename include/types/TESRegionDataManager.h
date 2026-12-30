// TESRegionDataManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESFile;
class TESRegion;
class TESRegionData;
class TESRegionDataGrass;
class TESRegionDataLandscape;
class TESRegionDataMap;
class TESRegionDataObjects;
class TESRegionDataSound;
class TESRegionDataWeather;

class TESRegionDataManager
{
public:
    virtual ~TESRegionDataManager();
    virtual TESRegion *GetLastLoadedRegion() const;
    virtual TESRegionData *ConstructRegionData(int) const;
    virtual TESRegionDataObjects *IsRegionDataObjects(TESRegionData *) const;
    virtual TESRegionDataWeather *IsRegionDataWeather(TESRegionData *) const;
    virtual TESRegionDataMap *IsRegionDataMap(TESRegionData *) const;
    virtual TESRegionDataLandscape *IsRegionDataLandscape(TESRegionData *) const;
    virtual TESRegionDataGrass *IsRegionDataGrass(TESRegionData *) const;
    virtual TESRegionDataSound *IsRegionDataSound(TESRegionData *) const;
    virtual bool LoadRegionData(TESFile *, TESRegion *);

    TESRegion *pLastLoadedRegion;   // 0x8
};   // 0x10
