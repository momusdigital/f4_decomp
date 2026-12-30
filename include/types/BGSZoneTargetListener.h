// BGSZoneTargetListener: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class ZoneEntry;

class BGSZoneTargetListener
{
public:
    virtual ~BGSZoneTargetListener();
    virtual void CreateZoneEntry();
    virtual void CreateTargetEntry();
    void RemoveZoneEntry(ZoneEntry *);

    ZoneEntry *pZones;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    ZoneEntry *QZoneEntryList();
    void EmptyList();
};   // 0x10
