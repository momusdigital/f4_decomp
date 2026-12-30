// BGSImpactData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "types/DecalData.h"
#include "types/TESModel.h"

class BGSExplosion;
class BGSHazard;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class NiPoint3A;

class BGSImpactData : public TESForm, public TESModel
{
public:
    virtual ~BGSImpactData();
    virtual void InitializeData();
    virtual void InitItemImpl();
    float GetMaxFootstepParticleDist() const;
    static void CalculateOrientationVector(int, const NiPoint3A &, const NiPoint3A &, bool, NiPoint3A &);

    __declspec(align(8)) uint8_t Data[0x18];   // BGSImpactData::IMPACT_DATA_DATA, 0x50
    BGSTextureSet *pDecalTextureSet;   // 0x68
    BGSTextureSet *pDecalTextureSet2;   // 0x70
    BGSSoundDescriptorForm *pSound1;   // 0x78
    BGSSoundDescriptorForm *pSound2;   // 0x80
    BGSExplosion *pExplosion;   // 0x88
    BGSHazard *pHazard;   // 0x90
    DecalData DData;   // 0x98
    float MaxFootstepParticleDist;   // 0xbc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetUseTextureSetDecalData() const;
    float GetDecalMinWidth() const;
    float GetDecalMaxWidth() const;
    float GetDecalMinHeight() const;
    float GetDecalMaxHeight() const;
    float GetDecalDepth() const;
    float GetDecalShininess() const;
    float GetDecalAngleThreshold() const;
    float GetPlacementRadius() const;
    bool HasParallaxShadows() const;
    bool GetAlphaBlending() const;
    bool GetMultiplicativeBlending() const;
    bool GetAlphaTesting() const;
    float GetDecalParallaxScale() const;
    unsigned char GetDecalParallaxPasses() const;
    float GetEffectDuration() const;
    int GetImpactOrientation() const;
    unsigned int GetDecalColor() const;
    bool QDecalDoNotSubdivide() const;
    BGSTextureSet *GetDecalTextureSet() const;
    void SetDecalTextureSet(BGSTextureSet *);
    BGSTextureSet *GetSecondaryDecalTextureSet() const;
    void SetSecondaryDecalTextureSet(BGSTextureSet *);
    BGSSoundDescriptorForm *GetSound1() const;
    void SetSound1(BGSSoundDescriptorForm *);
    BGSSoundDescriptorForm *GetSound2() const;
    void SetSound2(BGSSoundDescriptorForm *);
    int GetSoundLevelValue() const;
    void SetExplosion(BGSExplosion *);
    void SetHazard(BGSHazard *);
};   // 0xc0
