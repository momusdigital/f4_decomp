// BSParticleShaderProperty: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "shared/NiColorA.h"
#include "types/BSShaderProperty.h"

class BSGeometry;
class BSParticleShaderCubeEmitter;
class BSParticleShaderEmitter;
class NiTexture;

class BSParticleShaderProperty : public BSShaderProperty
{
public:
    virtual ~BSParticleShaderProperty();

    bool bWorldspace;   // 0x70
    bool bGrayscaleToColor;   // 0x71
    bool bGrayscaleToAlpha;   // 0x72
    float fLifetime;   // 0x74
    float fLifeVar;   // 0x78
    float fNormalSpeed;   // 0x7c
    float fNormalSpeedVar;   // 0x80
    float fNormalAcceleration;   // 0x84
    NiPoint3 Velocity;   // 0x88
    NiPoint3 Acceleration;   // 0x94
    float fBirthOffset;   // 0xa0
    float fBirthOffsetRange;   // 0xa4
    float fRotate;   // 0xa8
    float fRotateVar;   // 0xac
    float fRotateSpeed;   // 0xb0
    float fRotateSpeedVar;   // 0xb4
    bool bTextureAnimated;   // 0xb8
    unsigned int uiStartFrame;   // 0xbc
    unsigned int uiStartFrameVar;   // 0xc0
    unsigned int uiEndFrame;   // 0xc4
    unsigned int uiLoopStartFrame;   // 0xc8
    unsigned int uiLoopStartVar;   // 0xcc
    unsigned int uiFrameCount;   // 0xd0
    unsigned int uiFrameCountVar;   // 0xd4
    float fColorScale;   // 0xd8
    float ColorTime1;   // 0xdc
    float ColorTime2;   // 0xe0
    float ColorTime3;   // 0xe4
    NiColorA Color1;   // 0xe8
    NiColorA Color2;   // 0xf8
    NiColorA Color3;   // 0x108
    float Scale1;   // 0x118
    float Scale2;   // 0x11c
    float ScaleTime1;   // 0x120
    float ScaleTime2;   // 0x124
    NiPointer<NiTexture> spBaseTexture;   // 0x128
    NiPointer<NiTexture> spPaletteTexture;   // 0x130
    BSTArray<NiPointer<BSParticleShaderEmitter>,BSTArrayHeapAllocator> Emitters;   // 0x138
    BSGeometry *pMyGeometry;   // 0x150
    float fAlpha;   // 0x158
    unsigned int uiTextureCountX;   // 0x15c
    unsigned int uiTextureCountY;   // 0x160
    NiPoint3 WindPoint;   // 0x164
    float fWindSpeed;   // 0x170
    BSParticleShaderCubeEmitter *pCubeEmitter;   // 0x178

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetWorldSpace() const;
};   // 0x180
