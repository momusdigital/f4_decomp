// BSDFCompositeShader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/BSShader.h"

class BSRenderPass;
class BSShaderMaterial;
class BSTriShape;

class BSDFCompositeShader : public BSShader
{
public:
    virtual ~BSDFCompositeShader();
    virtual void RestoreTechnique(unsigned int);
    virtual bool SetupTechnique(unsigned int);
    virtual void SetupMaterial(const BSShaderMaterial *);
    virtual void RestoreMaterial(const BSShaderMaterial *);
    virtual void SetupGeometry(BSRenderPass *);
    void SetupDecalGeometry(void *, unsigned int, bool);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void GetTechniqueName(unsigned int, char *, unsigned int);

    unsigned int uiCurrentTechniqueID;   // 0x118
    unsigned int uiCurrentDecl;   // 0x11c
    NiPointer<BSTriShape> spScreenTriShape;   // 0x120

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetShaderDeclFromID(unsigned int);
    BSTriShape *QScreenTriShape() const;
};   // 0x128
