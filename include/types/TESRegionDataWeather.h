// TESRegionDataWeather: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/TESRegionData.h"
#include "types/TESWeatherList.h"

class TESFile;
class TESRegion;
class TESRegionData;

class TESWeather;
class TESRegionDataWeather : public TESRegionData
{
public:
    virtual ~TESRegionDataWeather();
    virtual void LoadRegionDataWeather(TESFile *, TESRegion *);
    virtual void BlendInto(const TESRegionData *, unsigned int);

    TESWeatherList weatherList;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    TESWeather *GetRandomWeather();
    TESWeather *GetWeatherOfType(unsigned int) const;
};   // 0x20
