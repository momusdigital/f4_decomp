// EffectShaderData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSSoundDescriptorForm;

struct EffectShaderData
{
public:
    int eTextureBlendModeSource;   // 0x0
    int eTextureBlendOperation;   // 0x4
    int eTextureZTestFunction;   // 0x8
    unsigned int uiFillColor1;   // 0xc
    float fFillAlphaFadeInTime;   // 0x10
    float fFillAlphaFullTime;   // 0x14
    float fFillAlphaFadeOutTime;   // 0x18
    float fFillAlphaPersistentPercent;   // 0x1c
    float fFillAlphaPulseAmplitude;   // 0x20
    float fFillAlphaPulseFrequency;   // 0x24
    float fFillTextureUAnimSpeed;   // 0x28
    float fFillTextureVAnimSpeed;   // 0x2c
    float fEdgeExponentValue;   // 0x30
    unsigned int uiEdgeColor;   // 0x34
    float fEdgeAlphaFadeInTime;   // 0x38
    float fEdgeAlphaFullTime;   // 0x3c
    float fEdgeAlphaFadeOutTime;   // 0x40
    float fEdgeAlphaPersistentPercent;   // 0x44
    float fEdgeAlphaPulseAmplitude;   // 0x48
    float fEdgeAlphaPulseFrequency;   // 0x4c
    float fFillAlphaFullPercent;   // 0x50
    float fEdgeAlphaFullPercent;   // 0x54
    int eTextureBlendModeDest;   // 0x58
    float fAlphaTestStartTime;   // 0x5c
    float fAlphaTestEndTime;   // 0x60
    float fAlphaTestStartValue;   // 0x64
    float fAlphaTestEndValue;   // 0x68
    BGSSoundDescriptorForm *pAmbientSound;   // 0x70
    unsigned int uiFillColor2;   // 0x78
    unsigned int uiFillColor3;   // 0x7c
    float fFillColorScaleA[3];   // 0x80
    float fFillColorTimeA[3];   // 0x8c
    unsigned int uiFlags;   // 0x98
    float fFillTextureUScale;   // 0x9c
    float fFillTextureVScale;   // 0xa0
    unsigned char ucBoneDepth;   // 0xa4
};   // 0xa8
