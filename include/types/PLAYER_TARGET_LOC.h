// PLAYER_TARGET_LOC: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class DoorTeleportData;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;

struct PLAYER_TARGET_LOC
{
public:
    bool QIsValid() const;
    void SaveData(BGSSaveFormBuffer *) const;
    void LoadData(BGSLoadFormBuffer *);
    void Reset();

    TESWorldSpace *pWorld;   // 0x0
    TESObjectCELL *pInterior;   // 0x8
    DoorTeleportData *pTransitionTel;   // 0x10
    NiPoint3 Location;   // 0x18
    NiPoint3 Angle;   // 0x24
    TESObjectREFR *pWalkThroughDoor;   // 0x30
    void *pfnArrivalFunc;   // function *, 0x38
    __int64 iArrivalFuncData;   // 0x40
    __declspec(align(4)) uint8_t hFurnitureRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x48
    __declspec(align(4)) uint8_t hFastTravelMarker[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x4c
    float fFastTravelDist;   // 0x50
    bool bResetWeather;   // 0x54
    bool bAllowAutoSave;   // 0x55
    bool bPreventLoadMenu;   // 0x56
    bool bSkyTransition;   // 0x57
    bool bIsValid;   // 0x58
};   // 0x60
