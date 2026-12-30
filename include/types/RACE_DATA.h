// RACE_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BGSDebris;
class BGSExplosion;
class BGSImpactDataSet;

struct RACE_DATA
{
public:
    float fHeight[2];   // 0x0
    NiPoint3 kWeight[2];   // 0x8
    int iFlags;   // 0x20
    float fAccelerate;   // 0x24
    float fDecelerate;   // 0x28
    int eRaceSize;   // 0x2c
    int eHeadObject;   // 0x30
    int eHairObject;   // 0x34
    int eBeardObject;   // 0x38
    float fInjuredHealthPercent;   // 0x3c
    int eShieldObject;   // 0x40
    int eBodyObject;   // 0x44
    float fAimAngleTolerance;   // 0x48
    float fFlightRadius;   // 0x4c
    float fAngleAccelerate;   // 0x50
    float fAngleTolerance;   // 0x54
    unsigned int uiFlags2;   // 0x58
    NiPoint3 MountOffset;   // 0x5c
    NiPoint3 DismountOffset;   // 0x68
    NiPoint3 MountCameraOffset;   // 0x74
    int ePipboyObject;   // 0x80
    short sXPValue;   // 0x84
    BGSExplosion *pOnCrippleExplosion;   // 0x88
    BGSDebris *pOnCrippleGenericDebris;   // 0x90
    BGSImpactDataSet *pOnCrippleImpactDataSet;   // 0x98
    float fOnCrippleGenericDebrisScale;   // 0xa0
    unsigned char cOnCrippleGenericDebrisCount;   // 0xa4
    unsigned char cOnCrippleDecalCount;   // 0xa5
    BGSExplosion *pDismemberExplosion;   // 0xa8
    BGSDebris *pDismemberGenericDebris;   // 0xb0
    BGSImpactDataSet *pDismemberImpactDataSet;   // 0xb8
    float fDismemberGenericDebrisScale;   // 0xc0
    unsigned char cDismemberGenericDebrisCount;   // 0xc4
    unsigned char cDismemberDecalCount;   // 0xc5
    BGSExplosion *pExplosion;   // 0xc8
    BGSDebris *pExplosionGenericDebris;   // 0xd0
    BGSImpactDataSet *pExplosionImpactDataSet;   // 0xd8
    float fExplosionGenericDebrisScale;   // 0xe0
    unsigned char cExplosionGenericDebrisCount;   // 0xe4
    unsigned char cExplosionDecalCount;   // 0xe5
    BGSExplosion *pSubsegmentExplosion;   // 0xe8
    float fMaxPitch;   // 0xf0
    float fMaxRoll;   // 0xf4
    float fDefaultHeadHeight;   // 0xf8
};   // 0x100
