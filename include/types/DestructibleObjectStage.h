// DestructibleObjectStage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

class BGSDebris;
class BGSExplosion;
class BGSModelMaterialSwap;

class DestructibleObjectStage
{
public:
    void CreateReplacementModel();

    unsigned char cModelDamageStage;   // 0x0
    unsigned char cHealthPercentage;   // 0x1
    unsigned char cFlags;   // 0x2
    unsigned int iSelfDamagePerSecond;   // 0x4
    BGSExplosion *pExplosion;   // 0x8
    BGSDebris *pDebris;   // 0x10
    unsigned int iDebrisCount;   // 0x18
    BGSModelMaterialSwap *pReplacementModel;   // 0x20
    BSFixedString cSequenceName;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Copy(DestructibleObjectStage *);
    void CheckReplacementModel();
};   // 0x30
