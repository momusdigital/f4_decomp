// Functions of bsshader/ImageSpaceEffectFullScreenColor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/NiTPrimitiveArray.h"
#include "shared/ImageSpaceEffectParam.h"

// @f4 0x1428a0e80  bsshader/ImageSpaceEffectFullScreenColor.cpp:40
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

namespace BSGraphics {
    enum TextureFilterMode {
    };
}

// src: PC_PDB_2019 (class name)
class ImageSpaceShaderParam {
public:
    ImageSpaceShaderParam();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    void ResizeConstantGroup(int aiGroup, int aiCount);
    void SetPixelConstant(int aiIndex, float afX, float afY, float afZ, float afW);

    uint8_t unk00[0x90];
};


// src: PC_PDB_2019 (class name)
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();

    void SetEffectCount(unsigned int auiCount);
    void SetEffect(int aiIndex, ImageSpaceEffect* apEffect, ImageSpaceEffectParam* apParam, int aiTarget);
    void SetEffectInputs(int aiIndex, int aiInputs, BSGraphics::TextureFilterMode aeFilter);

    uint8_t unk08[0x28 - 0x08];
    NiTPrimitiveArray<ImageSpaceShaderParam*> kEffectParams;
    NiTPrimitiveArray<void*> kTextures;
};

// NiTArray<ImageSpaceTexture*>::SetSize (bound in the shared symbol map)
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void* textures, unsigned int auiSize);

// src: PC_PDB_2019 (class name). Its ImageSpaceEffect base sits at +0x118, after the shader base.
class ImageSpaceShader {
public:
    ImageSpaceEffect* AsEffect() { return reinterpret_cast<ImageSpaceEffect*>(reinterpret_cast<char*>(this) + 0x118); }

    uint8_t unk000[0x120];
    bool bEnabled;
    uint8_t unk121[0x1c0 - 0x121];
    bool bUpdated;
    uint8_t unk1C1[0x1f0 - 0x1c1];
    int iConstantGroups;
    uint8_t unk1F4[0x208 - 0x1f4];
    int iConstantCount;

    static ImageSpaceShader* FromEffect(ImageSpaceEffect* apEffect)
    {
        return apEffect ? reinterpret_cast<ImageSpaceShader*>(reinterpret_cast<char*>(apEffect) - 0x118) : nullptr;
    }
};

// src: PC_PDB_2019 (class name)
class ImageSpaceManager {
public:
    ImageSpaceEffect* GetEffect(int aiIndex) const { return pEffectList.GetAt(aiIndex); }

    uint8_t unk00[0x10];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
};

extern int iRadialBlurLevel_uValue_str;   // index of the first optional image-space shader

// src: PC_PDB_2019 (class name)
class ImageSpaceEffectFullScreenColor : public ImageSpaceEffect {
public:
    virtual void Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam);
};

// src: PC_PDB_2019 0x1428a0e80
void ImageSpaceEffectFullScreenColor::Setup(ImageSpaceManager* apManager, ImageSpaceEffectParam* apParam)
{
    SetEffectCount(1);
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&kTextures, 2);
    ImageSpaceShaderParam* param = new ImageSpaceShaderParam();
    ImageSpaceShader* shader = ImageSpaceShader::FromEffect(apManager->GetEffect(205));
    shader->bEnabled = true;
    param->ResizeConstantGroup(shader->iConstantGroups - 1, shader->iConstantCount);
    param->SetPixelConstant(0, 0.0f, 0.0f, 0.0f, 0.0f);
    kEffectParams.SetAt(0, param);
    SetEffectInputs(0, 1, static_cast<BSGraphics::TextureFilterMode>(0));
    SetEffect(0, shader->AsEffect(), reinterpret_cast<ImageSpaceEffectParam*>(param), 0);
}
