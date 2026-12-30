// BSLightingShader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSShader.h"

class BSLightingShaderMaterialBase;
class BSLightingShaderMaterialLandscape;
class BSLightingShaderProperty;
class BSMultiIndexTriShape;
class BSRenderPass;
class BSShaderMaterial;
class NiColor;
class NiColorA;
class NiMatrix3;
class NiPoint3;
class NiTransform;

class NiTexture;
class BSLightingShader : public BSShader
{
public:
    // src: PC_PDB_2019
    enum Space
    {
        WORLDSPACE,
        MODELSPACE,
    };

    virtual ~BSLightingShader();
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupMaterial(const BSShaderMaterial *);
    virtual void RestoreMaterial(const BSShaderMaterial *);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void GetTechniqueName(unsigned int, char *, unsigned int);
    static void GeometrySetupConstantWorldViewProj(void *, const NiTransform &);
    static void GeometrySetupConstantWorld(void *, const NiTransform &);
    static void GeometrySetupConstantDirectionalAmbientLight(void *, const NiMatrix3 &, int);
    static void MaterialSetupConstantSpecular(void *, const BSLightingShaderMaterialBase *);
    static void GeometrySetupConstantEmit(void *, BSLightingShaderProperty *);
    static void GeometrySetupConstantLandBlendParams(void *, const NiPoint3 &, float, float);
    static void TechniqueSetupConstantHighDetailRange(void *);
    static void GeometrySetupConstantTreeParams(void *, BSLightingShaderProperty *);
    static void GeometrySetupConstantProjectedUVData(void *, BSMultiIndexTriShape *, BSLightingShaderProperty *);
    static void MaterialSetupVertexConstant(void *, unsigned int, const NiColorA &);
    static void MaterialSetupVertexConstant(void *, unsigned int, const NiColor &);
    static void MaterialSetupVertexConstant(void *, unsigned int, const NiPoint3 &);
    static void MaterialSetupVertexConstant(void *, unsigned int, float, float, float, float);
    static void MaterialSetupVertexConstant(void *, unsigned int, float, float, float);
    static void MaterialSetupVertexConstant(void *, unsigned int, float, float);
    static void MaterialSetupVertexConstant(void *, unsigned int, float);
    static void MaterialSetupMultiTextureLandscapeTextures(const BSLightingShaderMaterialLandscape *);

    unsigned int uiCurrentDecl;   // 0x118
    unsigned int uiCurrentTechniqueID;   // 0x11c
    __declspec(align(8)) uint8_t PixelShaderPackageMap[0x30];   // BSTHashMap<unsigned int,unsigned int,BSTDefaultScatterTable>, 0x120
    unsigned int uiFrameID;   // 0x150

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int FindLoadedTechniqueID(unsigned int);
    void IncrementFrameID();
    static void MaterialSetupTexture(unsigned int, NiTexture *, const BSLightingShaderMaterialBase *, bool);
    static void MaterialSetupTextureFilterAniso(unsigned int);
};   // 0x158
