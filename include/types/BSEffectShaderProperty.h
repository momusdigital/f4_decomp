// BSEffectShaderProperty: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSShaderProperty.h"

class BSGeometry;
class BSParticleShaderCubeEmitter;
class BSRenderPass;
class BSShaderAccumulator;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiColor;
class NiObject;
class NiRTTI;
class NiStream;

class BSFixedString;
class NiColorA;
class NiTexture;
class BSEffectShaderProperty : public BSShaderProperty
{
public:
    virtual ~BSEffectShaderProperty();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual void PostLinkObject(NiStream &);
    virtual bool SetupGeometry(BSGeometry *);
    virtual void *GetRenderPasses(BSGeometry *, unsigned int, BSShaderAccumulator *);
    virtual BSRenderPass *CreateVatsMaskRenderPass(BSGeometry *);
    virtual void ClearUnusedMaterialValues();
    void LoadTextures(bool);
    static void SetBaseColorAlphaRecurse(NiAVObject *, const float);
    unsigned int DetermineTechniqueID(BSGeometry *, NiAlphaProperty *) const;

    BSParticleShaderCubeEmitter *pEnvCubeEmitter;   // 0x70
    const NiColor *pExternalEmitColor;   // 0x78
    unsigned int uiBaseTextureIndex;   // 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSEffectShaderProperty *, NiCloningProcess &);
    NiTexture *QBaseTexture() const;
    NiTexture *QEnvMap() const;
    NiTexture *QEnvMapMask() const;
    void SetEnvmapTextureFilename(const BSFixedString &);
    void SetEnvmapMaskTextureFilename(const BSFixedString &);
    void SetNormalTextureFilename(const BSFixedString &);
    NiTexture *QNormalMap();
    void SetBaseTextureFilename(const BSFixedString &);
    NiTexture *QGrayscaleTexture() const;
    void SetGrayscaleTextureFilename(const BSFixedString &);
    void SetClampMode(int);
    void SetFalloffData(const NiColorA &);
    float QBaseColorScale() const;
    void SetEnvMapScale(const float);
    void SetBaseColor(const NiColor &);
    void SetBaseColor(const NiColorA &);
    void SetBaseColorScale(float);
    float QSoftFalloffDepth() const;
    void SetSoftFalloffDepth(float);
    void SetLightingInfluence(float);
    static void SetBaseColorRecurse(NiAVObject *, const NiColorA &);
    void SetExternalEmitColor(const NiColor *);
    void SetEnvCubeEmitter(BSParticleShaderCubeEmitter *);
    BSParticleShaderCubeEmitter *QEnvCubeEmitter() const;
};   // 0x88
