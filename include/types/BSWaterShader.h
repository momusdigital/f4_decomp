// BSWaterShader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSShader.h"

class BSRenderPass;
class BSShaderMaterial;
class NiTransform;

class BSWaterShader : public BSShader
{
public:
    virtual ~BSWaterShader();
    virtual void RestoreTechnique(unsigned int);
    virtual bool SetupTechnique(unsigned int);
    virtual void SetupMaterial(const BSShaderMaterial *);
    virtual void RestoreMaterial(const BSShaderMaterial *);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void GetTechniqueName(unsigned int, char *, unsigned int);
    void GeometrySetupConstantWorldViewProj(void *, const NiTransform &);
    void GeometrySetupConstantTextureProj(void *, const NiTransform &);
    void GeometrySetupConstantWorld(void *, const NiTransform &);

    unsigned int uiCurrentDecl;   // 0x118
    unsigned int uiCurrentTechniqueID;   // 0x11c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetTechniqueCount();
};   // 0x120
