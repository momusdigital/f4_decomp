// Functions of bsshader/ImageSpaceEffectMotionBlur in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "shared/NiTMallocInterface.h"
#include "shared/BSShader.h"
#include "types/ImageSpaceEffectParam.h"

// @f4 0x142871640  bsshader/ImageSpaceEffectMotionBlur.cpp:35
// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSGraphics {
    enum TextureFilterMode {
        TEXTURE_FILTER_MODE_0 = 0
    };
}


template <class T, class TAlloc> class NiTArray
{
public:
    virtual ~NiTArray();

    // src: PC_PDB_2019 0x142805d00 (ImageSpaceTexture* instance)
    void SetSize(unsigned int maxSize);
    void SetAt(unsigned int index, const T& element);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T, class TAlloc>
inline void NiTArray<T, TAlloc>::SetAt(unsigned int index, const T& element)
{
    if (index >= m_usSize) {
        m_usSize = static_cast<unsigned short>(index + 1);
        if (element != 0) {
            m_usESize++;
        }
    } else {
        if (element != 0) {
            if (m_pBase[index] == 0) {
                m_usESize++;
            }
        } else {
            if (m_pBase[index] != 0) {
                m_usESize--;
            }
        }
    }
    m_pBase[index] = element;
}

template <class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
};

class ImageSpaceManager;
class ImageSpaceEffect;

// src: RTTI (ImageSpaceTexture)
class ImageSpaceTexture
{
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

    ImageSpaceTexture()
        : unk00(false), unk08(0), unk10(-1), unk18(-1), unk1C(0), unk20(0), unk24(false)
    {
    }

    bool unk00;
    uint64_t unk08;
    int64_t unk10;
    int32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    bool unk24;
};

void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture* texture, int value);
void ImageSpaceTexture_SetClampMode(ImageSpaceTexture* texture, int value);


// src: RTTI (ImageSpaceShaderParam)
class ImageSpaceShaderParam : public ImageSpaceEffectParam
{
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

    // src: PC_PDB_2019 0x14282c200
    ImageSpaceShaderParam();
    // src: PC_PDB_2019 0x1401e0c80
    void ResizeConstantGroup(int vertexCount, int pixelCount);

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
};

// src: RTTI (ImageSpaceEffect)
class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();
    virtual void Setup(ImageSpaceManager* manager, ImageSpaceEffectParam* param);

    // src: PC_PDB_2019 0x1428ce7e0
    void SetEffectCount(unsigned int count);
    // src: PC_PDB_2019 0x1428cf2d0
    void SetTexture(int index, ImageSpaceTexture* texture, BSGraphics::TextureFilterMode filterMode);
    // src: PC_PDB_2019 0x1428cee80
    void SetEffectInputs(int index, int input0, int input1, BSGraphics::TextureFilterMode filterMode0,
                         BSGraphics::TextureFilterMode filterMode1);
    // src: PC_PDB_2019 0x1428ce830
    void SetEffect(int index, ImageSpaceEffect* effect, ImageSpaceEffectParam* param, int target);

    bool unk08;
    NiTPrimitiveArray<ImageSpaceEffect*> effects;
    NiTPrimitiveArray<ImageSpaceEffectParam*> effectParams;
    NiTPrimitiveArray<ImageSpaceTexture*> textures;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    int32_t unk0D8;
    uint32_t unk0DC;
    uint64_t unk0E0;
    uint64_t unk0E8;
    int32_t unk0F0;
};


// src: RTTI (BSImagespaceShader)
class BSImagespaceShader : public BSShader, public ImageSpaceEffect
{
};

// src: RTTI (ImageSpaceManager)
class ImageSpaceManager
{
public:
    uint64_t unk00;
    uint64_t unk08;
    NiTPrimitiveArray<ImageSpaceEffect*> effects;
};

// src: RTTI (ImageSpaceEffectMotionBlur)
class ImageSpaceEffectMotionBlur : public ImageSpaceEffect
{
public:
    virtual void Setup(ImageSpaceManager* manager, ImageSpaceEffectParam* param);
};

// src: PC_PDB_2019 0x142871640
void ImageSpaceEffectMotionBlur::Setup(ImageSpaceManager* manager, ImageSpaceEffectParam*)
{
    SetEffectCount(1);
    textures.SetSize(3);
    SetTexture(2, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_0);

    ImageSpaceTexture* texture = textures.m_pBase[2];
    ImageSpaceTexture_SetTextureRenderTarget(texture, 0x20);
    ImageSpaceTexture_SetClampMode(texture, 0);

    ImageSpaceShaderParam* shaderParam = new ImageSpaceShaderParam;
    ImageSpaceEffect* effect = manager->effects.m_pBase[189];
    BSImagespaceShader* shader = static_cast<BSImagespaceShader*>(effect);
    shader->unk08 = true;
    shaderParam->ResizeConstantGroup(shader->unk0D8 - 1, shader->unk0F0);

    effectParams.SetAt(0, shaderParam);
    SetEffectInputs(0, 1, 2, BSGraphics::TEXTURE_FILTER_MODE_0, BSGraphics::TEXTURE_FILTER_MODE_0);
    SetEffect(0, shader, shaderParam, 0);
}

// @f4 0x142b4d3e0  bsshader/ImageSpaceEffectMotionBlur.cpp:11
namespace ns_init_bMBEnable {
// src: PC_PDB_2019 0x142b4d3e0: bMBEnable. One definition, two functions: its dynamic initializer 0x142b4d3e0 and its atexit
// destructor 0x142c0a5b0.
SettingT<INIPrefSettingCollection> bMBEnable("bMBEnable:Imagespace", true);
}   // namespace ns_init_bMBEnable

// @f4 0x142c0a5b0
// src: PC_PDB_2019 0x142b4d3e0: bMBEnable. One definition, two functions: its dynamic initializer 0x142b4d3e0 and its atexit
// destructor 0x142c0a5b0.
SettingT<INIPrefSettingCollection> bMBEnable("bMBEnable:Imagespace", true);
