// DetectionData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/DetectionFormulaData.h"
#include "shared/DetectionLevels.h"

struct DetectionData : public DetectionFormulaData
{
public:
    NiPoint3 DetectedLocation;   // 0x74
    DetectionLevels DetectionLevel;   // 0x80
    int eDetectionType;   // 0x84
};   // 0x88
