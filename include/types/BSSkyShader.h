// BSSkyShader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSShader.h"

class BSRenderPass;

class BSSkyShader : public BSShader
{
public:
    virtual ~BSSkyShader();
    virtual void RestoreTechnique(unsigned int);
    virtual bool SetupTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void GetTechniqueName(unsigned int, char *, unsigned int);
    static void ResetCloudTexcoordOffsets();

    unsigned int uiCurrentTechnique;   // 0x118

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetTechniqueID(unsigned int);
    static unsigned int GetTechniqueCount();
};   // 0x120
