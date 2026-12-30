// TESClimate: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "types/TESModel.h"
#include "types/TESTexture.h"
#include "types/TESWeatherList.h"

class TESFile;

class TESWeather;
class TESClimate : public TESForm
{
public:
    virtual ~TESClimate();
    virtual bool Load(TESFile *);
    void MakeDefault();

    TESModel mNightSky;   // 0x20
    TESWeatherList weatherList;   // 0x50
    TESTexture txSkyObjects[2];   // 0x60
    unsigned char ucData[6];   // 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned char GetTransTime(int) const;
    unsigned char GetVolatilityIndex() const;
    TESWeather *GetWeatherOfType(unsigned int) const;
};   // 0x88
