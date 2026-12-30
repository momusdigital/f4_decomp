// BGSDirectionalAmbientLightingColors: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESFile;

class BGSDirectionalAmbientLightingColors
{
public:
    void Load(TESFile *);

    unsigned int uiColorValuesA[7];   // 0x0
    float fFresnelPower;   // 0x1c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Copy(const BGSDirectionalAmbientLightingColors &);
    bool Compare(const BGSDirectionalAmbientLightingColors &);
    unsigned int QColor(int) const;
    float QFresnel() const;
};   // 0x20
