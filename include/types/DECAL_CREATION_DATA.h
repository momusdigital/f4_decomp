// DECAL_CREATION_DATA: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiMatrix3.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "shared/NiColor.h"

class BGSTextureSet;
class NiNode;
class TESObjectCELL;

class DECAL_CREATION_DATA
{
public:
    NiMatrix3 kProjection;   // 0x0
    NiPoint3A pOrigin;   // 0x30
    NiPoint3A pDirection;   // 0x40
    NiPoint3A pSurfaceNormal;   // 0x50
    __declspec(align(4)) uint8_t hObjRefr[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x60
    NiPointer<NiAVObject> spAVObj;   // 0x68
    NiNode *pClone;   // 0x70
    BGSTextureSet *pTexSet;   // 0x78
    BGSTextureSet *pTexSet2;   // 0x80
    int iIndex;   // 0x88
    float fDecalWidth;   // 0x8c
    float fDecalHeight;   // 0x90
    float fDecalDepth;   // 0x94
    TESObjectCELL *pParentCell;   // 0x98
    float fParallaxOcclusionScale;   // 0xa0
    NiNode *pSkinnedDecalNode;   // 0xa8
    float fSpecular;   // 0xb0
    float fDecalEpsilon;   // 0xb4
    float fPlacementRadius;   // 0xb8
    NiColor fVertexColor;   // 0xbc
    unsigned int iBodyParts;   // 0xc8
    unsigned char cSubTex;   // 0xcc
    bool bPermanent;   // 0xcd
    bool bParallaxOcclusionShadows;   // 0xce
    bool bAlphaTesting;   // 0xcf
    bool bAlphaBlending;   // 0xd0
    bool bMultiplicativeBlending;   // 0xd1
    unsigned char ucParallaxOcclusionMaxPasses;   // 0xd2
    bool bModelSpace;   // 0xd3
    bool bForceFade;   // 0xd4
    bool bTwoSided;   // 0xd5
    bool bPreprocessed;   // 0xd6
    bool bManualSaveLoad;   // 0xd7
    unsigned int uiSceneGraphIndex;   // 0xd8
    float fDecalLifetime;   // 0xdc
    bool bDynamic;   // 0xe0
    bool bUseGbufferNormal;   // 0xe1
};   // 0xf0
