// BSDFLightShader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/BSShader.h"

class BSGeometry;
class BSLight;
class BSRenderPass;
class BSShaderMaterial;

class BSDFLightShader : public BSShader
{
public:
    virtual ~BSDFLightShader();
    virtual void RestoreTechnique(unsigned int);
    virtual bool SetupTechnique(unsigned int);
    virtual void SetupMaterial(const BSShaderMaterial *);
    virtual void RestoreMaterial(const BSShaderMaterial *);
    virtual void SetupGeometry(BSRenderPass *);
    bool SetupPointLightGeometryStencil(BSLight *);
    void SetupPointLightTransforms(BSLight *, void *);
    bool SetupPointLightGeometry(BSLight *, unsigned int, bool);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void GetTechniqueName(unsigned int, char *, unsigned int);

    unsigned int uiCurrentTechniqueID;   // 0x118
    unsigned int uiCurrentDecl;   // 0x11c
    NiPointer<BSGeometry> spScreenShape;   // 0x120
    NiPointer<BSGeometry> spSphereShape;   // 0x128
    NiPointer<BSGeometry> spHemisphereShape;   // 0x130
    NiPointer<BSGeometry> spBoxShape;   // 0x138

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetShaderDeclFromID(unsigned int);
    BSGeometry *QSphereShape() const;
    BSGeometry *QHemisphereShape() const;
    BSGeometry *QBoxShape() const;
    static unsigned int QNonOrthoFilter();
};   // 0x140
