// BSWaterShaderMaterial: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/NiColorA.h"
#include "types/BSShaderMaterial.h"
#include "types/NiPlane.h"

class BSShaderMaterial;
class NiTexture;

class BSWaterShaderMaterial : public BSShaderMaterial
{
public:
    virtual ~BSWaterShaderMaterial();
    virtual void CopyMembers(const BSShaderMaterial *);
    virtual unsigned int ComputeCRC32(unsigned int, bool) const;
    NiTexture *QStaticReflectionTexture() const;
    virtual bool DoIsCopy(const BSShaderMaterial *) const;

    NiPointer<NiTexture> spStaticReflectionMap;   // 0x38
    NiPointer<NiTexture> spNormalMap01;   // 0x40
    NiPointer<NiTexture> spNormalMap02;   // 0x48
    NiPointer<NiTexture> spNormalMap03;   // 0x50
    NiColorA kShallowColor;   // 0x58
    NiColorA kDeepColor;   // 0x68
    NiColorA kReflectionColor;   // 0x78
    NiColorA kUnderwaterFogColor;   // 0x88
    NiColorA kLightSiltColor;   // 0x98
    NiColorA kDarkSiltColor;   // 0xa8
    NiColorA kVarAmounts;   // 0xb8
    NiColorA kWaterParams;   // 0xc8
    NiColorA kWaterParams2;   // 0xd8
    NiColorA kWaterParams3;   // 0xe8
    NiColorA kWaterParams4;   // 0xf8
    NiColorA kNormalsScroll1;   // 0x108
    NiColorA kNormalsScroll2;   // 0x118
    NiColorA kNormalsScale;   // 0x128
    NiColorA kNormalsAmplitude;   // 0x138
    NiPlane kReflectPlane;   // 0x148
    int uwTexOffsetX;   // 0x158
    int uwTexOffsetY;   // 0x15c
    bool bUpdateConstants;   // 0x160
    bool bUseDefaultReflectionTexture;   // 0x161
    bool bUseSSR;   // 0x162

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void CreateDefault();
    static void DestroyDefault();
    NiTexture *QNormalTexture01() const;
};   // 0x168
