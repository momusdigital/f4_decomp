// MapMarker: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiAVObject;
class NiPoint3;
class TESWorldSpace;

class MapMarker
{
public:
    // src: PC_PDB_2019
    enum MARKER_SCOPE
    {
        MS_WORLD,
        MS_LOCAL,
    };

    static bool GetPlayerMapPosition(NiPoint3 &, TESWorldSpace *, NiAVObject *);
    static void CreatePlayerMarker();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void DeletePlayerMarker();
};   // 0x1
