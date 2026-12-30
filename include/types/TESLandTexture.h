// TESLandTexture: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "NiPointer.h"
#include "f4_common.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "types/TEXTURE_HAVOK_DATA.h"

class BGSMaterialType;
class BGSTextureSet;
class QueuedFile;
class TESFile;
class TESGrass;

class NiTexture;
class TESLandTexture : public TESForm
{
public:
    virtual ~TESLandTexture();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    void QueueTexture(int, QueuedFile *);
    BSSimpleList<TESGrass *> *GetGrassList();

    BGSTextureSet *pTextureSet;   // 0x20
    TEXTURE_HAVOK_DATA HavokData;   // 0x28
    BGSMaterialType *pMaterialType;   // 0x30
    unsigned char cSpecularExponent;   // 0x38
    int iShaderTextureIndex;   // 0x3c
    BSSimpleList<TESGrass *> TextureGrassList;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AddGrass(TESGrass *);
    BGSTextureSet *GetTextureSet() const;
    void SetTextureSet(BGSTextureSet *);
    void GetBaseImage(NiPointer<NiTexture> &) const;
    float GetHavokFrictionValue() const;
    float GetHavokRestitutionValue() const;
    unsigned char GetSpecularExponent() const;
    void SetSpecularExponent(unsigned char);
};   // 0x50
