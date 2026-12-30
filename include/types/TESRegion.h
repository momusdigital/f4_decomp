// TESRegion: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "types/TESRegionPointList.h"
#include "f4_common.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "shared/NiColor.h"

class TESFile;
class TESRegionDataList;
class TESRegionPointList;
class TESWeather;
class TESWorldSpace;

class TESRegion : public TESForm
{
public:
    virtual ~TESRegion();
    virtual bool Validate();
    virtual bool Load(TESFile *);
    virtual void ClearData();
    void SetCurrentWeather(TESWeather *);
    TESWeather *SelectWeather() const;
    float GetRegionMinX();
    float GetRegionMaxX();
    float GetRegionMinY();
    float GetRegionMaxY();

    TESRegionDataList *pDataList;   // 0x20
    BSSimpleList<TESRegionPointList *> *pPointLists;   // 0x28
    TESWorldSpace *pWorldSpace;   // 0x30
    TESWeather *pCurrentWeather;   // 0x38
    NiColor EmittanceColor;   // 0x40
    float LODDistanceModifier;   // 0x4c
    float OcclusionAccuracy;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    TESRegionDataList *GetRegionDataList();
    BSSimpleList<TESRegionPointList *> *GetRegionPointLists() const;
    TESWorldSpace *GetWorldSpace() const;
    TESWeather *GetWeatherOfType(unsigned int) const;
    bool UsesWeather(TESWeather *) const;
};   // 0x58
