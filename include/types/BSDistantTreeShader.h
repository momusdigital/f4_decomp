// BSDistantTreeShader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSShader.h"

class BSRenderPass;

class BSDistantTreeShader : public BSShader
{
public:
    virtual ~BSDistantTreeShader();
    virtual bool SetupTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);

    unsigned int uiCurrentTechnique;   // 0x118
    unsigned int uiNumInstances;   // 0x11c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetTechniqueID(unsigned int);
    void Shutdown();
};   // 0x120
