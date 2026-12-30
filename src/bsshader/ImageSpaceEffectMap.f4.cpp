// Functions of bsshader/ImageSpaceEffectMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/NiTMallocInterface.h"
#include "shared/NiTArray.h"
#include "shared/NiTPrimitiveArray.h"
#include "shared/BSShader.h"
#include "types/ImageSpaceTexture.h"
#include "types/ImageSpaceEffectParam.h"

// @f4 0x1428d4ea0  bsshader/ImageSpaceEffectMap.cpp:33
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
};




class ImageSpaceManager;


class ImageSpaceShaderParam : public ImageSpaceEffectParam
{
public:
    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    ImageSpaceShaderParam();
    void ResizeConstantGroup(int32_t aiVertexCount, int32_t aiPixelCount);

    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pfVertexConstantGroup;
    uint64_t unk38;
    uint64_t pfPixelConstantGroup;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t pInputTextures_m_pBase;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t pInputFilterModes_m_pBase;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

namespace BSGraphics
{
    enum TextureFilterMode
    {
        TEXTURE_FILTER_MODE_NEAREST = 0,
        TEXTURE_FILTER_MODE_BILERP = 1,
    };
}

class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(void* apGeometry, ImageSpaceEffectParam* apParam);
    virtual void Dispose();
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam);

    void SetEffectCount(uint32_t auiCount);
    void SetEffectInputs(int32_t aiEffect, int32_t aiInput, BSGraphics::TextureFilterMode aeFilter);
    void SetEffect(int32_t aiIndex, ImageSpaceEffect* apEffect, ImageSpaceEffectParam* apParam, int32_t aiTarget);

    uint64_t unk8;
    uint64_t unk10;
    uint64_t pEffectList_m_pBase;
    uint64_t unk20;
    NiTPrimitiveArray<ImageSpaceEffectParam*> EffectParamList;              // +0x28
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > Textures; // +0x40
    uint64_t unk58;
    uint64_t pVSTextures_m_pBase;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t pEffectInputs_m_pBase;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t pEffectOutput_m_pBase;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
};

class ImageSpaceManager
{
public:
    int32_t ScissorRect[4];                          // +0x00
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList; // +0x10
};


class BSImagespaceShader : public BSShader, public ImageSpaceEffect
{
public:
    uint64_t pTechniqueName;
    uint64_t pFXFilename;
    uint64_t unk1d8;
    uint64_t VertexConstantNamesA_pBuffer;
    uint64_t unk1e8;
    int32_t iVertexConstantCount; // +0x1f0
    uint32_t unk1f4;
    uint64_t PixelConstantNamesA_pBuffer;
    uint64_t unk200;
    int32_t iPixelConstantCount;  // +0x208
};

class ImageSpaceEffectMap : public ImageSpaceEffect
{
public:
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 0x1428d4ea0
void ImageSpaceEffectMap::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*)
{
    SetEffectCount(1);
    Textures.SetSize(2);
    ImageSpaceShaderParam* pParam = new ImageSpaceShaderParam();
    BSImagespaceShader* pShader = static_cast<BSImagespaceShader*>(apManager->pEffectList.GetAt(83));
    pParam->ResizeConstantGroup(pShader->iVertexConstantCount - 1, pShader->iPixelConstantCount);
    EffectParamList.SetAt(0, pParam);
    SetEffectInputs(0, 1, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    SetEffect(0, pShader, pParam, 0);
}
