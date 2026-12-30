// TESImageSpace: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "types/ImageSpaceBaseData.h"
#include "types/TESTexture.h"

class BSFixedString;
struct ImageSpaceLUTData;
class NiTexture;
class TESFile;

class TESImageSpace : public TESForm
{
public:
    virtual ~TESImageSpace();
    virtual bool Load(TESFile *);
    BSFixedString GetImagespaceLUTTexture() const;
    ImageSpaceLUTData *GetImageSpaceLUTData(ImageSpaceLUTData *);

    ImageSpaceBaseData Data;   // 0x20
    TESTexture LutTexture;   // 0x78
    NiPointer<NiTexture> spLutTexture;   // 0x88

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void MakeDefaultInterior();
    void MakeDefaultExterior();
};   // 0x90
