// BSLensFlareSpriteRenderData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "types/BSLensFlareSpriteData.h"

class NiTexture;

class BSLensFlareSpriteRenderData : public NiRefObject
{
public:
    virtual ~BSLensFlareSpriteRenderData();
    virtual void StartTextureLoad();
    NiPointer<NiTexture> &GetLoadedTexture();
    void FinishTextureLoad();

    BSLensFlareSpriteData Data;   // 0x10
    BSFixedString TextureName;   // 0x38
    __declspec(align(8)) uint8_t hTexture[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<B, 0x40
    NiPointer<NiTexture> spLoadedTexture;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ClearTexture();
};   // 0x50
