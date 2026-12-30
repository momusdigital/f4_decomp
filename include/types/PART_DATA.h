// PART_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class ActorValueInfo;
class BGSArtObject;
class BGSDebris;
class BGSExplosion;
class BGSImpactDataSet;

struct PART_DATA
{
public:
    void Initialize();

    float fDamageMult;   // 0x0
    BGSDebris *pExplosionGenericDebris;   // 0x8
    BGSExplosion *pExplosion;   // 0x10
    float fExplosionGenericDebrisScale;   // 0x18
    BGSDebris *pDismemberGenericDebris;   // 0x20
    BGSExplosion *pDismemberExplosion;   // 0x28
    float fDismemberGenericDebrisScale;   // 0x30
    BGSDebris *pOnCrippleGenericDebris;   // 0x38
    BGSExplosion *pOnCrippleExplosion;   // 0x40
    float fOnCrippleGenericDebrisScale;   // 0x48
    NiPoint3 kGoreTranslate;   // 0x4c
    NiPoint3 kGoreRotate;   // 0x58
    BGSImpactDataSet *pDismemberImpactDataSet;   // 0x68
    BGSImpactDataSet *pExplosionImpactDataSet;   // 0x70
    BGSImpactDataSet *pOnCrippleImpactDataSet;   // 0x78
    ActorValueInfo *pActorValue;   // 0x80
    BGSArtObject *pArtObject;   // 0x88
    float fExplosionSpecialDebrisScale;   // 0x90
    unsigned char cFlags;   // 0x94
    unsigned char cType;   // 0x95
    unsigned char cHealthPercent;   // 0x96
    unsigned char cToHitChance;   // 0x97
    unsigned char cExplosionChance;   // 0x98
    unsigned char ucNonLethalDismembermentChance;   // 0x99
    unsigned char cDismemberGenericDebrisCount;   // 0x9a
    unsigned char cOnCrippleGenericDebrisCount;   // 0x9b
    unsigned char cExplosionGenericDebrisCount;   // 0x9c
    unsigned char cDismemberDecalCount;   // 0x9d
    unsigned char cOnCrippleDecalCount;   // 0x9e
    unsigned char cExplosionDecalCount;   // 0x9f
    unsigned char cGeometrySegmentIndex;   // 0xa0
};   // 0xa8
