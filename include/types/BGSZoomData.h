// BGSZoomData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"

class TESFile;
class TESImageSpaceModifier;

class BGSZoomData : public TESForm
{
public:
    virtual ~BGSZoomData();
    virtual bool Load(TESFile *);

    __declspec(align(8)) uint8_t ZoomData[0x18];   // BGSZoomData::Data, 0x20
    TESImageSpaceModifier *pISMod;   // 0x38
};   // 0x40
