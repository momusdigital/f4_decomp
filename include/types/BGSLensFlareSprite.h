// BGSLensFlareSprite: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSLensFlareSpriteRenderData.h"
#include "types/TESTexture.h"

class TESFile;

class BGSLensFlareSprite : public BSLensFlareSpriteRenderData
{
public:
    virtual ~BGSLensFlareSprite();
    virtual void StartTextureLoad();
    bool Load(TESFile *);

    TESTexture SpriteTexture;   // 0x50
};   // 0x60
