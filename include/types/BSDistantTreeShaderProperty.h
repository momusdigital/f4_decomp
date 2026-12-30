// BSDistantTreeShaderProperty: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSShaderProperty.h"

class BSGeometry;
class BSRenderPass;
class BSShaderAccumulator;
class NiCloningProcess;
class NiObject;
class NiTexture;

class BSDistantTreeShaderProperty : public BSShaderProperty
{
public:
    virtual ~BSDistantTreeShaderProperty();
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSDistantTreeShaderProperty *, NiCloningProcess &);
    virtual void *GetRenderPasses(BSGeometry *, unsigned int, BSShaderAccumulator *);
    virtual BSRenderPass *GetRenderDepthPass(BSGeometry *);

    unsigned int uiInstanceCount;   // 0x70
    NiPointer<NiTexture> spTexture[1];   // 0x78
    BSRenderPass *pDepthRenderPass;   // 0x80

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    NiTexture *GetTexture(unsigned int) const;
};   // 0x88
