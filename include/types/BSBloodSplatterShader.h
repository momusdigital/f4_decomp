// BSBloodSplatterShader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSShader.h"

class BSRenderPass;
class NiCamera;

class BSBloodSplatterShader : public BSShader
{
public:
    virtual ~BSBloodSplatterShader();
    virtual void RestoreTechnique(unsigned int);
    virtual bool SetupTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void GetTechniqueName(unsigned int, char *, unsigned int);
    static void ComputeScreenSpaceLightLoc(NiCamera *);

    unsigned int uiCurrentTechniqueID;   // 0x118
};   // 0x120
