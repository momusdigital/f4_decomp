// BSLightingShaderProperty: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "shared/NiColorA.h"
#include "types/BSShaderProperty.h"

class BSGeometry;
class BSRenderPass;
class BSShaderAccumulator;
class BSShaderData;
class BSShaderProperty;
class BSTextureSet;
class NiAlphaProperty;
class NiCloningProcess;
class NiColor;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
class NiTexture;

class BSFixedString;
class BSLightingShaderMaterialBase;
class NiAVObject;
class BSLightingShaderProperty : public BSShaderProperty
{
public:
    virtual ~BSLightingShaderProperty();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSLightingShaderProperty *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual void PostLinkObject(NiStream &);
    void MakeValidForRendering(BSGeometry *);
    virtual bool CanMerge(const BSShaderProperty *) const;
    void SetDiffuseTexture(NiTexture *);
    void SetLandscapeTextureSet(unsigned int, BSTextureSet *, BSShaderData &);
    void LoadTextureSet(const char *);
    static BSLightingShaderProperty *FindPerPixelLighting(NiNode *);
    static BSLightingShaderProperty *FindPerPixelLighting_Recurse(NiNode *);
    NiColor GetEmitColor() const;
    void ReplaceEmitColor(NiColor *);
    unsigned int DetermineBaseTechnique(BSGeometry *) const;
    virtual void *GetRenderPasses(BSGeometry *, unsigned int, BSShaderAccumulator *);
    void GetRenderPasses_Forward(BSGeometry *, unsigned int, BSShaderAccumulator *);
    virtual void *GetRenderPasses_ShadowMapOrMask(BSGeometry *, unsigned int, BSShaderAccumulator *);
    virtual void *GetRenderPasses_LocalMap(BSGeometry *, unsigned int, BSShaderAccumulator *);
    virtual BSRenderPass *GetRenderDepthPass(BSGeometry *);
    virtual BSRenderPass *CreateVatsMaskRenderPass(BSGeometry *);
    static unsigned int AddToDebugTintTable(const NiColor &);
    void UpdateStencilRef(unsigned short);
    virtual bool AcceptsEffectData() const;
    unsigned int ComputeCRC32(NiAlphaProperty *) const;

    NiColorA kProjectedUVParams;   // 0x70
    NiColorA kProjectedUVColor;   // 0x80
    __declspec(align(8)) uint8_t kDepthMapRenderPassListA[0x18];   // BSShaderProperty::RenderPassArray[24], 0x90
    BSRenderPass *pDepthRenderPass;   // 0xa8
    __declspec(align(8)) uint8_t kForwardPassList[0x8];   // BSShaderProperty::RenderPassArray, 0xb0
    NiColor *pEmitColor;   // 0xb8
    BSFixedString rootName;   // 0xc0
    float fEmitColorScale;   // 0xc8
    float fForcedDarkness;   // 0xcc
    float fSpecularLODFade;   // 0xd0
    float fEnvmapLODFade;   // 0xd4
    unsigned int uiBaseTechniqueID;   // 0xd8
    unsigned int ClearCommandBufferCount;   // 0xdc
    unsigned short usDebugTintIndex;   // 0xe0
    unsigned short uiStencilRef;   // 0xe2

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void InitINISettings();
    void SetNormalTexture(NiTexture *);
    void SetTextureSet(BSTextureSet *);
    float QSmoothness() const;
    void SetSmoothness(float);
    void SetFresnelPower(float);
    void SetWetnessControl_SpecScale(float);
    void SetWetnessControl_SpecPowerScale(float);
    void SetWetnessControl_SpecMin(float);
    void SetWetnessControl_EnvMapScale(float);
    void SetWetnessControl_FresnelPower(float);
    void SetWetnessControl_Metalness(float);
    void SetWetnessControl_ScreenSpaceReflection(bool);
    void SetSpecularColor(const NiColor &);
    void SetSpecularColorScale(float);
    void SetEmitColorScale(float);
    void SetRefractionPower(float);
    void SetRootName(const BSFixedString &);
    void SetSubSurfaceLightRolloff(float);
    void SetRimLightPower(float);
    void SetBackLightPower(float);
    void SetEmitColor(const NiColor &);
    static void SetRefractionRecurse(NiAVObject *, bool, float, bool);
    void SetStencilRef(unsigned short);
    BSLightingShaderMaterialBase *QWritableLightingShaderMaterial();
};   // 0xe8
