// HUDMarkerData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiPoint3.h"

class BSFixedStringCS;

class HUDMarkerData
{
public:
    const BSFixedStringCS &GetMajorFrame() const;
    const BSFixedStringCS &GetMinorFrame() const;
    const BSFixedStringCS &GetFlashSymbolNameForMapMarker() const;
    float CalculateQuestMarkerDisplayScale() const;
    float CalculateLocationMarkerScale() const;
    float CalculateLocationMarkerAlpha() const;
    bool IsMatchFor(const HUDMarkerData &) const;
    float CalculateFloatingQuestMarkerAlpha() const;
    bool IsQuestMarker() const;
    void SetMarkerDataInvalid();

    __declspec(align(4)) uint8_t hMarkerTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x0
    NiPoint3 tMarkerLocation;   // 0x4
    NiPoint2 MovieCoords;   // 0x10
    float fHeading;   // 0x18
    float fDistanceToPlayerSqr;   // 0x1c
    float fMarkerDisplayDistance;   // 0x20
    int eMarkerIconType;   // 0x24
    int eRelativeMarkerHeight;   // 0x28
    int eMapMarkerSubCategories;   // 0x2c
    int eMapMarkerType;   // 0x30
    bool bShowFloatingQuestMarker;   // 0x34
    bool bHostile;   // 0x35

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float QQuestMarkerDisplayDistance() const;
    bool QIsHostile() const;
    bool IsTargetTypeValid() const;
    bool DisplaysMarkerDistance() const;
};   // 0x38
