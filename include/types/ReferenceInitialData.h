// ReferenceInitialData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class TESObjectCELL;
class TESWorldSpace;

struct CreatedReferenceInitialData;
struct MovedReferenceInitialData;
struct ReferenceLocationInitialData;
struct ReferenceInitialData
{
public:
    bool GetLocationCellAndWorld(TESObjectCELL *&, TESWorldSpace *&);
    bool GetOriginalLocationCellAndWorld(TESObjectCELL *&, TESWorldSpace *&);

    unsigned int iLocationID;   // 0x0
    unsigned int iBoundID;   // 0x4
    unsigned int iOriginalLocationID;   // 0x8
    int iOriginalCellX;   // 0xc
    int iOriginalCellY;   // 0x10
    NiPoint3 Location;   // 0x14
    NiPoint3 Angle;   // 0x20
    unsigned char cCreatedReferenceFlags;   // 0x2c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Initialize(MovedReferenceInitialData *);
    void Initialize(CreatedReferenceInitialData *);
    void Initialize(ReferenceLocationInitialData *);
};   // 0x30
