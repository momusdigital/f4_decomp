// BGSDualCastDataDEF: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSArtObject;
class BGSExplosion;
class BGSImpactDataSet;
class BGSProjectile;
class TESEffectShader;

struct BGSDualCastDataDEF
{
public:
    BGSProjectile *pProjectile;   // 0x0
    BGSExplosion *pExplosion;   // 0x8
    TESEffectShader *pEffectShader;   // 0x10
    BGSArtObject *pHitEffectArt;   // 0x18
    BGSImpactDataSet *pImpactDataSet;   // 0x20
    unsigned int uiFlags;   // 0x28
};   // 0x30
