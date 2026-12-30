// Functions of shared/regions/TESRegionDataWeather in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <math.h>
#include "NiPoint3.h"
#include "TESForm.h"
#include "types/WeatherEntry.h"
#include "types/TESWeatherList.h"
#include "types/TESRegionData.h"
#include "types/TESRegionDataWeather.h"

// @f4 0x140290b10  shared/regions/TESRegionDataWeather.cpp:106
extern bool TESRegionData_SetPriority(TESRegionData *, unsigned char);

// src: PC_PDB_2019 0x140290b10
void TESRegionDataWeather::BlendInto(TESRegionData const *apRegionData,
                                     unsigned aiTotalBlending) {
  if (!apRegionData || apRegionData->GetID() != 3 || !aiTotalBlending)
    return;
  const TESRegionDataWeather *pOther =
      static_cast<const TESRegionDataWeather *>(apRegionData);
  if (bIgnore) {
    bOverride = pOther->bOverride;
    TESRegionData_SetPriority(this, pOther->cPriority);
    weatherList.CopyComponent(&pOther->weatherList, false);
  } else if (!pOther->bIgnore) {
    if (bOverride) {
      if (pOther->bOverride && pOther->cPriority > cPriority) {
        bOverride = pOther->bOverride;
        TESRegionData_SetPriority(this, pOther->cPriority);
        weatherList.CopyComponent(&pOther->weatherList, false);
      }
    } else if (pOther->bOverride) {
      bOverride = pOther->bOverride;
      TESRegionData_SetPriority(this, pOther->cPriority);
      weatherList.CopyComponent(&pOther->weatherList, false);
    } else {
      weatherList.CopyComponent(&pOther->weatherList, true);
      int own = cPriority, other = pOther->cPriority;
      float ownWeight = float(own * own) + float((100 - own) * other);
      float otherWeight = float((100 - other) * own + other * other);
      TESRegionData_SetPriority(this, static_cast<unsigned char>(
                              floorf((ownWeight + otherWeight) * 0.005f)));
    }
  }
}
