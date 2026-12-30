// WeatherEntry: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESGlobal;
class TESWeather;

struct WeatherEntry
{
public:
    unsigned int GetChance() const;

    TESWeather *pWeather;   // 0x0
    unsigned int uiChance;   // 0x8
    TESGlobal *pChanceVar;   // 0x10
};   // 0x18
