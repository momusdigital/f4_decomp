// TESEffectShader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "types/EffectShaderData.h"
#include "types/TESModel.h"
#include "types/TESTexture.h"

class BSEffectShaderData;
class BSGeometry;
class NiAVObject;
class NiTexture;
class TESFile;
class TESTexture;

class BGSSoundDescriptorForm;
class TESEffectShader : public TESForm, public TESModel
{
public:
    virtual ~TESEffectShader();
    virtual bool Load(TESFile *);
    TESTexture *GetTextureShaderTexture();
    TESTexture *GetPaletteTexture();
    TESTexture *GetBlockOutTexture();
    BSEffectShaderData *CreateEffectShaderData(NiAVObject *, NiTexture *, NiTexture *, NiTexture *);
    void ResetEffectShaderData(BSEffectShaderData &, NiAVObject *, NiTexture *, NiTexture *, NiTexture *);
    unsigned int StartEffectShader(NiAVObject *, BSEffectShaderData *, bool);
    void StopEffectShader(NiAVObject *, BSEffectShaderData *);
    void AnimateEffectShader(BSEffectShaderData *, float, float, float, bool);
    float AnimateFillEffectAlpha(float, float, float, bool);
    float AnimateValue(float, float, float, bool, float, float, float, float, float, float);
    float GetFullEffectTime() const;
    float GetFadeInTime() const;

    EffectShaderData Data;   // 0x50
    TESTexture TextureShaderTexture;   // 0xf8
    TESTexture BlockOutTexture;   // 0x108
    TESTexture PaletteTexture;   // 0x118
    NiPointer<BSGeometry> spShareableGeometry;   // 0x128

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int GetTextureBlendModeSource() const;
    int GetTextureBlendModeDest() const;
    int GetTextureZTestFunction() const;
    BGSSoundDescriptorForm *QAmbientSound() const;
    float AnimateEdgeEffectAlpha(float, float, float, bool);
    bool IsFlagSet(int) const;
};   // 0x130
