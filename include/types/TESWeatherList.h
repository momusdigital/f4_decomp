// TESWeatherList: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"
#include "CHUNK_ID.h"

class TESFile;
class TESForm;
class TESWeather;
struct WeatherEntry;

class TESWeatherList : public BSSimpleList<WeatherEntry *>
{
public:
    void CopyComponent(const TESWeatherList *, bool);
    void FlushList();
    TESWeather *GetRandomWeather();
    TESWeather *GetWeatherOfType(unsigned int) const;
    bool UsesWeather(TESWeather *) const;
    static bool IsWeatherListChunk(CHUNK_ID);
    static void LoadWeatherListChunk(TESWeatherList *, TESFile *, TESForm *);
    static int SortCompare(WeatherEntry *, WeatherEntry *);
};   // 0x10
