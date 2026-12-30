// BSParticleShader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSShader.h"

class BSRenderPass;
class NiTransform;

class BSParticleShader : public BSShader
{
public:
    virtual ~BSParticleShader();
    virtual void RestoreTechnique(unsigned int);
    virtual bool SetupTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    void GeometrySetupConstantWorldViewProj(unsigned int, void *, const NiTransform &);

    unsigned int uiCurrentTechniqueID;   // 0x118
};   // 0x120
