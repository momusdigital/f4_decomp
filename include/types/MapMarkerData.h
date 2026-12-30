// MapMarkerData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/TESFullName.h"

class TESFile;

class MapMarkerData
{
public:
    bool Load(TESFile *);
    const char *GetLocationName() const;
    void SetLocationName(const char *);
    bool GetVisible() const;
    void SetVisible(bool);
    bool GetTravelLoc() const;
    void SetTravelLoc(bool);
    bool GetHidden() const;
    void SetHidden(bool);
    int GetMarkerType() const;

    TESFullName LocationName;   // 0x0
    unsigned char cFlags;   // 0x10
    unsigned char cOriginalFlags;   // 0x11
    unsigned short sType;   // 0x12

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Copy(MapMarkerData *);
    bool Compare(MapMarkerData *);
    bool GetUseLocName() const;
    void SetMarkerType(int);
    void SetFlags(unsigned char);
};   // 0x18
