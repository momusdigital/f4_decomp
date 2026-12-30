// MultiBoundMarkerData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class TESFile;

class NiNode;
class NiPoint3;
class MultiBoundMarkerData
{
public:
    bool Load(TESFile *);

    NiPoint3 HalfExtents;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool Compare(MultiBoundMarkerData *);
    void Copy(MultiBoundMarkerData *);
    const NiPoint3 &GetHalfExtents();
    void SetHalfExtents(const NiPoint3 &);
    static NiNode *DrawMultiBound(MultiBoundMarkerData *);
};   // 0xc
