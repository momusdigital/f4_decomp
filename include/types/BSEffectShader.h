// BSEffectShader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSShader.h"

class BSRenderPass;
class BSShaderMaterial;

class BSEffectShader : public BSShader
{
public:
    virtual ~BSEffectShader();
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupMaterial(const BSShaderMaterial *);
    virtual void SetupGeometry(BSRenderPass *);

    unsigned int uiCurrentTechniqueID;   // 0x118
    unsigned int uiCurrentDecl;   // 0x11c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void SetBloodParams(float, float);
    void Shutdown();
};   // 0x120
