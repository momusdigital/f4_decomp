// BSTempEffectSPG: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSTempEffect.h"

class BGSLoadGameBuffer;
class BGSShaderParticleGeometryData;
class BSGeometry;
class NiRTTI;

class BSTempEffectSPG : public BSTempEffect
{
public:
    virtual ~BSTempEffectSPG();
    virtual const NiRTTI *GetRTTI() const;
    virtual int GetType() const;
    virtual bool Update(float);
    static void FadeInSPG(BGSShaderParticleGeometryData *, float);
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
    void CreateGeometry();
    void KeepVisible();

    BGSShaderParticleGeometryData *pSPGData;   // 0x30
    NiPointer<BSGeometry> spGeometry;   // 0x38
    float fTotalFadeTime;   // 0x40
    float fFadeTime;   // 0x44
    bool bFadeIn;   // 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void FadeOutSPG(BGSShaderParticleGeometryData *, float);
};   // 0x50
