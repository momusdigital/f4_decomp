// ExtraBendableSplineParams: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

class ExtraBendableSplineParams : public BSExtraData
{
public:
    virtual ~ExtraBendableSplineParams();
    void LoadGame(BGSLoadFormBuffer *);
    void SaveGame(BGSSaveFormBuffer *);

    __declspec(align(8)) uint8_t Data[0x18];   // ExtraBendableSplineParams::ParamData, 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsDefault() const;
};   // 0x30
