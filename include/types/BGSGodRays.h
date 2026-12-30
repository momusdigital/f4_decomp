// BGSGodRays: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"

class TESFile;

class BGSGodRays : public TESForm
{
public:
    virtual ~BGSGodRays();
    virtual bool Load(TESFile *);

    __declspec(align(8)) uint8_t Data[0x3c];   // BGSGodRays::GodRaysData, 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float QIntensity() const;
};   // 0x60
