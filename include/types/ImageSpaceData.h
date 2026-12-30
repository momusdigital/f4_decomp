// ImageSpaceData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ImageSpaceBaseData.h"
#include "types/ImageSpaceModData.h"

struct ImageSpaceBaseData;
struct ImageSpaceModData;

class ImageSpaceData
{
public:
    void ClearModData();
    void SetBaseData(const ImageSpaceBaseData *);
    void NormalizeColors();
    void ApplyBaseModifier(const ImageSpaceBaseData &, const ImageSpaceBaseData &, float);
    void ApplyModifierData(const ImageSpaceModData &);
    void ApplyModifierDataLimited(const ImageSpaceModData &);

    ImageSpaceBaseData kBaseData;   // 0x0
    ImageSpaceModData kModData;   // 0x58
    float fHighestTintAmount;   // 0xa8
    float fHighestFadeAmount;   // 0xac
};   // 0xb0
