// ExtraOcclusionPlaneRefData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class OcclusionPlaneLinkedRefData;

class ExtraOcclusionPlaneRefData : public BSExtraData
{
public:
    virtual ~ExtraOcclusionPlaneRefData();
    void Clear();

    OcclusionPlaneLinkedRefData *pData;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetOcclusionPlaneLinkedRefData(OcclusionPlaneLinkedRefData *);
};   // 0x20
