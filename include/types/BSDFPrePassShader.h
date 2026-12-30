// BSDFPrePassShader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSShader.h"

class BSRenderPass;
class BSShaderMaterial;

class BSDFPrePassShader : public BSShader
{
public:
    virtual ~BSDFPrePassShader();
    virtual void RestoreTechnique(unsigned int);
    virtual bool SetupTechnique(unsigned int);
    virtual void SetupMaterial(const BSShaderMaterial *);
    virtual void RestoreMaterial(const BSShaderMaterial *);
    virtual void SetupGeometry(BSRenderPass *);
    void *CreateCommandBuffer(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    static void SetDefaultZMode(int);

    unsigned int uiCurrentTechniqueID;   // 0x118
    unsigned int uiCurrentDecl;   // 0x11c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void KillSDM();
    static void InitChargenBoneTintTextures();
    static void FreeChargenBoneTintTextures();
};   // 0x120
