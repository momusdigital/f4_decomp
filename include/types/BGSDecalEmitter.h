// BGSDecalEmitter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"

class BGSImpactData;
class BSTempEffectParticle;

class BGSDecalEmitter
{
public:
    void Update();

    int iDecalsToEmit;   // 0x0
    bool bFinished;   // 0x4
    BGSImpactData *pDecalImpactData;   // 0x8
    NiPointer<BSTempEffectParticle> spParticleData;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetFinished();
    const BSTempEffectParticle *QParticleData();
};   // 0x18
