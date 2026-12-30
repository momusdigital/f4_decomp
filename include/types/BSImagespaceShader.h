// BSImagespaceShader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/BSShader.h"
#include "shared/ImageSpaceEffect.h"

class BSRenderPass;
class BSTriShape;
class ImageSpaceEffectParam;

class BSImagespaceShader : public BSShader, public ImageSpaceEffect
{
public:
    virtual ~BSImagespaceShader();
    virtual void SetupComputeShaderResources(bool);
    virtual void PreRender();
    virtual void PostRender();
    virtual void Initialize();
    virtual void *GetImagespaceFXMacros(void *);
    virtual bool SetupTechnique(unsigned int);
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    int QVertexConstantGroupCount() const;
    int QPixelConstantGroupCount() const;
    virtual void Shutdown();

    const char *pTechniqueName;   // 0x1c8
    const char *pFXFilename;   // 0x1d0
    unsigned int uiVersion;   // 0x1d8
    unsigned char ucMinTempRegisters;   // 0x1dc
    BSTArray<char const *,BSTArrayHeapAllocator> VertexConstantNamesA;   // 0x1e0
    BSTArray<char const *,BSTArrayHeapAllocator> PixelConstantNamesA;   // 0x1f8
    BSTArray<char const *,BSTArrayHeapAllocator> TextureNamesA;   // 0x210
    BSTArray<char const *,BSTArrayHeapAllocator> VSTextureNamesA;   // 0x228
};   // 0x240
