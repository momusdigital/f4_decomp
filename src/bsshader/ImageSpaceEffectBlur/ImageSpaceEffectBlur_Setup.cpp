#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "shared/BSShader.h"
#include "types/ImageSpaceTexture.h"
#include "shared/NiTMallocInterface.h"
#include "types/ImageSpaceEffectParam.h"

// src: PC_PDB_2019 0x142897840 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts)


extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


// src: PDB 1.10.155 (the game's global new over the memory manager, and its parameter)
inline void* operator new(unsigned __int64 aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}


// src: PDB 1.10.155 (members, the virtual destructor, SetSize, GetAt, SetAt and their parameters); SetAt keeps the count of
// used slots and of non-empty ones as it stores
template <class T, class MemoryPolicy>
class NiTArray
{
public:
    virtual ~NiTArray();

    void SetSize(unsigned int uiMaxSize);

    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void SetAt(unsigned int uiIndex, const T& element)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = static_cast<unsigned short>(uiIndex + 1);
            if (element != 0)
                ++m_usESize;
        }
        else if (element != 0)
        {
            if (m_pBase[uiIndex] == 0)
                ++m_usESize;
        }
        else if (m_pBase[uiIndex] != 0)
        {
            --m_usESize;
        }
        m_pBase[uiIndex] = element;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
};


// src: PDB 1.10.155 (the constructor, ResizeConstantGroup and its parameters, SetBlurClearMode; the size, 0x90)
class ImageSpaceShaderParam : public ImageSpaceEffectParam
{
public:
    ImageSpaceShaderParam();

    void ResizeConstantGroup(int aiVSize, int aiPSize);
    void SetBlurClearMode();

private:
    uint8_t unknown008[0x88];
};

// src: PDB 1.10.155 (the texture filter modes)
namespace BSGraphics
{
enum TextureFilterMode
{
    TEXTURE_FILTER_MODE_NEAREST = 0,
    TEXTURE_FILTER_MODE_BILERP = 1,
    TEXTURE_FILTER_MODE_TRILERP = 2,
    TEXTURE_FILTER_MODE_ANISO = 3,
    TEXTURE_FILTER_MODE_COMP_BILERP = 4
};
}

class ImageSpaceManager;

// src: PDB 1.10.155 (members, Setup, SetEffectCount, both SetEffectInputs overloads used here, SetEffect,
// SetDynamicResolution and their parameters)
class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();

    void SetEffectCount(unsigned int aiCount);
    void SetEffectInputs(int aiEffectIndex, int aiInput1, int aiInput2, BSGraphics::TextureFilterMode aiFilterMode1,
                         BSGraphics::TextureFilterMode aiFilterMode2);
    void SetEffectInputs(int aiEffectIndex, int aiInput1, BSGraphics::TextureFilterMode aiFilterMode1);
    void SetEffect(int aiEffectIndex, ImageSpaceEffect* apEffect, ImageSpaceEffectParam* apParam, int aiOutput);
    void SetDynamicResolution(bool abUseDynamicResolution) { bUseDynamicResolution = abUseDynamicResolution; }

protected:
    uint8_t unknown008[0x20];
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;
    uint8_t unknown058[0x50];
    bool bUseDynamicResolution;
    uint8_t unknown0a9[0x7];
};

// src: PDB 1.10.155 (members, the effects this function picks among, GetEffect and its parameter)
class ImageSpaceManager
{
public:
    enum ImageSpaceEffectEnum
    {
        EFFECT_SHADER_BLUR_START = 0x72,
        EFFECT_SHADER_NONHDR_BLUR_START = 0x7C,
        EFFECT_SHADER_BRIGHTPASS_BLUR_START = 0x83,
        EFFECT_SHADER_CS_V_START = 0xD0,
        EFFECT_SHADER_CS_H_START = 0xD8,
        EFFECT_SHADER_BRIGHTPASS_CS_V_START = 0xE0
    };

    ImageSpaceEffect* GetEffect(ImageSpaceEffectEnum aiIndex) const { return pEffectList.GetAt(aiIndex); }

private:
    uint8_t unknown000[0x10];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the count)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
};


// src: PDB 1.10.155 (bases, members, the constant group counts: one less than the vertex constant names, and the
// pixel constant names, as the game's own copies of them, 0x142834330 and 0x1428342f0, count them)
class BSImagespaceShader : public BSShader, public ImageSpaceEffect
{
public:
    int QVertexConstantGroupCount() const { return VertexConstantNamesA.GetSize() - 1; }
    int QPixelConstantGroupCount() const { return PixelConstantNamesA.GetSize(); }

private:
    uint8_t unknown1c8[0x18];
    BSTArray<const char*, BSTArrayHeapAllocator> VertexConstantNamesA;
    BSTArray<const char*, BSTArrayHeapAllocator> PixelConstantNamesA;
    uint8_t unknown210[0x30];
};

// src: PDB 1.10.155 (base, members, Setup and its parameters)
class ImageSpaceEffectBlur : public ImageSpaceEffect
{
public:
    void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*);

private:
    int iRadius;
    bool bBrightPass;
    bool bHDRPass;
    bool bComputeShader;
};

// Sets up the blur's two passes, vertical then horizontal, each with its own shader parameters: the blur shaders for
// the radius, bright-pass, HDR or not, and their compute-shader versions (the same blocks further on in the effect
// list) when it runs in compute shaders.
void ImageSpaceEffectBlur::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam*)
{
    SetEffectCount(2);
    if (bBrightPass)
        pTextures.SetSize(4);
    else
        pTextures.SetSize(3);

    // the blur effects of each kind are ordered by radius
    int radiusOffset = iRadius - 1;
    int horizontal = (bHDRPass || bComputeShader) ? ImageSpaceManager::EFFECT_SHADER_BLUR_START
                                                  : ImageSpaceManager::EFFECT_SHADER_NONHDR_BLUR_START;
    int vertical = bBrightPass ? ImageSpaceManager::EFFECT_SHADER_BRIGHTPASS_BLUR_START : horizontal;
    if (bComputeShader)
    {
        horizontal += ImageSpaceManager::EFFECT_SHADER_CS_H_START - ImageSpaceManager::EFFECT_SHADER_BLUR_START;
        vertical += bBrightPass ? ImageSpaceManager::EFFECT_SHADER_BRIGHTPASS_CS_V_START -
                                      ImageSpaceManager::EFFECT_SHADER_BRIGHTPASS_BLUR_START
                                : ImageSpaceManager::EFFECT_SHADER_CS_V_START -
                                      ImageSpaceManager::EFFECT_SHADER_BLUR_START;
    }
    ImageSpaceManager::ImageSpaceEffectEnum verticalEffect =
        static_cast<ImageSpaceManager::ImageSpaceEffectEnum>(vertical + radiusOffset);
    ImageSpaceManager::ImageSpaceEffectEnum horizontalEffect =
        static_cast<ImageSpaceManager::ImageSpaceEffectEnum>(horizontal + radiusOffset);

    ImageSpaceShaderParam* verticalParam = new ImageSpaceShaderParam;
    BSImagespaceShader* verticalShader = static_cast<BSImagespaceShader*>(
        apManager->GetEffect(verticalEffect));
    verticalShader->SetDynamicResolution(false);
    verticalParam->ResizeConstantGroup(verticalShader->QVertexConstantGroupCount(),
                                       verticalShader->QPixelConstantGroupCount());
    verticalParam->SetBlurClearMode();
    pEffectParamList.SetAt(0, verticalParam);
    if (bBrightPass)
        SetEffectInputs(0, 1, 3, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    else
        SetEffectInputs(0, 1, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    SetEffect(0, verticalShader, verticalParam, 2);

    ImageSpaceShaderParam* horizontalParam = new ImageSpaceShaderParam;
    BSImagespaceShader* horizontalShader = static_cast<BSImagespaceShader*>(
        apManager->GetEffect(horizontalEffect));
    horizontalShader->SetDynamicResolution(false);
    horizontalParam->ResizeConstantGroup(horizontalShader->QVertexConstantGroupCount(),
                                         horizontalShader->QPixelConstantGroupCount());
    horizontalParam->SetBlurClearMode();
    pEffectParamList.SetAt(1, horizontalParam);
    SetEffectInputs(1, 2, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    SetEffect(1, horizontalShader, horizontalParam, 0);
}
