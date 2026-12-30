// DISMEMBERMENT_CREATION_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "shared/BGSObjectInstance.h"

class ActorValueInfo;
class BSShaderTextureSet;
class NiNode;

struct DISMEMBERMENT_CREATION_DATA
{
public:
    NiTransform ReferencePose;   // 0x0
    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x40
    NiPointer<NiNode> spModelRoot;   // 0x48
    NiPointer<NiNode> spDismemberBone;   // 0x50
    NiPointer<BSShaderTextureSet> spDismemberTexSet;   // 0x58
    NiPointer<BSShaderTextureSet> spMeatCollarTexSet;   // 0x60
    BGSObjectInstance DismemberObject;   // 0x68
    const ActorValueInfo *pDismemberLocation;   // 0x78
    float fCutOffset;   // 0x80
    float fCutRadius;   // 0x84
    float fTessellationFactor;   // 0x88
    int eLimb;   // 0x8c
    int eDismemberCause;   // 0x90
    unsigned int uiSeg;   // 0x94
    bool bAlreadyDismembered;   // 0x98
    bool bBodyBloodSpray;   // 0x99
    bool bSpawnEffects;   // 0x9a
    bool bExplode;   // 0x9b
    bool bBloodyMess;   // 0x9c
    bool bModelSwapDismemberment;   // 0x9d
    bool bNoBodyStump;   // 0x9e
    bool bFindFirstValidChildBone;   // 0x9f
};   // 0xa0
