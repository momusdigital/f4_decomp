// Functions of bsshader/ImageSpaceEffectBlur in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>
#include "shared/ImageSpaceEffectParam.h"
#include "types/ImageSpaceTexture.h"
#include "types/MemoryManager.h"
#include "enums/BSGraphics.h"

// @f4 0x142897730  bsshader/ImageSpaceEffectBlur.cpp:176
namespace ns_ImageSpaceEffectBlur_ctor {
// Initialises an image-space blur effect and its inherited effect arrays.
// src: RTTI (??_7ImageSpaceEffectBlur@@6B@)

void ImageSpaceEffect_ctor(void* effect);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void* array, uint16_t count);

class __declspec(novtable) ImageSpaceEffect {
public:
    ImageSpaceEffect() { ImageSpaceEffect_ctor(this); }
    virtual void update();

    unsigned char m_gap[0x38];
    unsigned char m_array[0x70];
};

class ImageSpaceEffectBlur : public ImageSpaceEffect {
public:
    ImageSpaceEffectBlur();
    virtual void update();

    int32_t m_blurAmount;
    struct {
        char m_passLow : 8;
        char m_passHigh : 8;
    };
    uint8_t m_enabled;
};

ImageSpaceEffectBlur::ImageSpaceEffectBlur() {
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(m_array, 4);
    m_blurAmount = -1;
    m_passLow = 0;
    m_passHigh = 1;
    m_enabled = 0;
}
}   // namespace ns_ImageSpaceEffectBlur_ctor

// @f4 0x142897780  bsshader/ImageSpaceEffectBlur.cpp:186
namespace ns_ImageSpaceEffectBlur_dtor {
extern "C" void* ImageSpaceEffectBlur_vftable;
extern "C" void ImageSpaceEffect_dtor(void* self);

struct ImageSpaceEffectBlur {
    void* vtable;
    uint8_t unk08[0x28];
    void** pEffectParamList_m_pBase;
    uint8_t unk38[2];
    uint16_t pEffectParamList_m_usSize;
    uint16_t pEffectParamList_m_usESize;
};

extern "C" void ImageSpaceEffectBlur_dtor(ImageSpaceEffectBlur* self)
{
    self->vtable = &ImageSpaceEffectBlur_vftable;
    void** slot = self->pEffectParamList_m_pBase;
    void* obj = slot[0];
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(obj, 1);
        if (0 >= self->pEffectParamList_m_usSize) {
            self->pEffectParamList_m_usSize = 1;
        } else {
            void** s = self->pEffectParamList_m_pBase;
            if (s[0] != nullptr) {
                self->pEffectParamList_m_usESize += 0xffff;
            }
        }
        void** s2 = self->pEffectParamList_m_pBase;
        s2[0] = nullptr;
    }
    void** slot2 = self->pEffectParamList_m_pBase;
    void* obj2 = slot2[1];
    if (obj2 != nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(obj2);
        reinterpret_cast<void(*)(void*, int)>(vtbl2[0])(obj2, 1);
        if (1 >= self->pEffectParamList_m_usSize) {
            self->pEffectParamList_m_usSize = 2;
        } else {
            void** s = self->pEffectParamList_m_pBase;
            if (s[1] != nullptr) {
                self->pEffectParamList_m_usESize += 0xffff;
            }
        }
        void** s2 = self->pEffectParamList_m_pBase;
        s2[1] = nullptr;
    }
    ImageSpaceEffect_dtor(self);
}
}   // namespace ns_ImageSpaceEffectBlur_dtor

// @f4 0x142898310  bsshader/ImageSpaceEffectBlur.cpp:351
namespace ns_ImageSpaceEffectFullScreenBlur_ctor {
struct EffectArray
{
    void* vtable;
    void** entries;
    uint16_t capacity;
    uint16_t length;
    uint16_t count;
    uint16_t growth;
};

class ImageSpaceEffect;

ImageSpaceEffect* ImageSpaceEffect_ctor(ImageSpaceEffect* effect);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(EffectArray* textures, uint16_t capacity);

extern float NiPoint3_UNIT_ALL;
extern float NiPoint3_UNIT_ALL_y;
extern float NiPoint3_UNIT_ALL_z;
extern float ImageSpaceEffectFullScreenBlur_kCamDir;
extern float ImageSpaceEffectFullScreenBlur_kCamDir_y;
extern float ImageSpaceEffectFullScreenBlur_kCamDir_z;

class __declspec(novtable) ImageSpaceEffect
{
public:
    ImageSpaceEffect() { ImageSpaceEffect_ctor(this); }
    virtual void Render();

protected:
    uint16_t flags;
    EffectArray childEffects;
    EffectArray parameters;
    EffectArray inputTextures;
    EffectArray outputTextures;
    EffectArray inputs;
    EffectArray samplerIndices;
    bool active;
    uint32_t passCount;
    bool enabled;
};

class NiTexture;
struct ImageSpaceTexture
{
    bool enabled;
    NiTexture* texture;
    int32_t target;
    int32_t source;
    int32_t sampler;
    uint32_t width;
    uint32_t height;
    bool persistent;

    ImageSpaceTexture()
        : enabled(false), texture(0), target(-1), source(-1), sampler(-1),
          width(0), height(0), persistent(false)
    {
    }
};

class ImageSpaceEffectFullScreenBlur : public ImageSpaceEffect
{
public:
    __forceinline ImageSpaceEffectFullScreenBlur()
    {
        NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&inputTextures, 4);
        ImageSpaceEffectFullScreenBlur_kCamDir = NiPoint3_UNIT_ALL;
        ImageSpaceEffectFullScreenBlur_kCamDir_y = NiPoint3_UNIT_ALL_y;
        ImageSpaceEffectFullScreenBlur_kCamDir_z = NiPoint3_UNIT_ALL_z;
    }
    virtual void Render();
    ImageSpaceEffectFullScreenBlur* ImageSpaceEffectFullScreenBlur_ctor();

private:
    ImageSpaceTexture bindings[3];
};

ImageSpaceEffectFullScreenBlur* ImageSpaceEffectFullScreenBlur::ImageSpaceEffectFullScreenBlur_ctor()
{
    this->ImageSpaceEffectFullScreenBlur::ImageSpaceEffectFullScreenBlur();
    return this;
}
}   // namespace ns_ImageSpaceEffectFullScreenBlur_ctor

// @f4 0x142898410  bsshader/ImageSpaceEffectBlur.cpp:358
namespace ns_ImageSpaceEffectFullScreenBlur_dtor {
extern "C" void ImageSpaceTexture_dtor(void* self);
extern "C" void ImageSpaceEffect_dtor(void* self);
extern "C" void* ImageSpaceEffectFullScreenBlur_vftable;

struct ImageSpaceEffectFullScreenBlur {
    void* vftable;
    uint8_t unk08[0x28];
    void** pEffectParamList_m_pBase;
    uint8_t unk38[2];
    uint16_t pEffectParamList_m_usSize;
    uint16_t pEffectParamList_m_usESize;
    uint8_t unk3e[0xea];
};

extern "C" void ImageSpaceEffectFullScreenBlur_dtor(ImageSpaceEffectFullScreenBlur* self)
{
    self->vftable = &ImageSpaceEffectFullScreenBlur_vftable;
    uint32_t edi = 0;
    do {
        void** arr = self->pEffectParamList_m_pBase;
        void* ptr = arr[edi];
        if (ptr != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(ptr);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(ptr, 1);
            if (edi >= self->pEffectParamList_m_usSize) {
                self->pEffectParamList_m_usSize = static_cast<uint16_t>(edi + 1);
            } else {
                void** arr2 = self->pEffectParamList_m_pBase;
                if (arr2[edi] != nullptr) {
                    self->pEffectParamList_m_usESize = static_cast<uint16_t>(self->pEffectParamList_m_usESize - 1);
                }
            }
            void** arr3 = self->pEffectParamList_m_pBase;
            arr3[edi] = nullptr;
        }
        ++edi;
    } while (static_cast<int>(edi) < 0x12);

    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x128;
    int esi = 2;
    do {
        p -= 0x28;
        ImageSpaceTexture_dtor(p);
        --esi;
    } while (esi >= 0);

    ImageSpaceEffect_dtor(self);
}
}   // namespace ns_ImageSpaceEffectFullScreenBlur_dtor

// @f4 0x142898510  bsshader/ImageSpaceEffectBlur.cpp:381
namespace ns_ImageSpaceEffectFullScreenBlur_Setup {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int* state);
void* MemoryManager_Allocate(MemoryManager*, size_t size, unsigned alignment, bool aligned);

struct ShaderPass;
struct ShaderBase {
    char shaderState[0x118];
};
struct ImageSpaceEffect { const void* dispatch; };
struct ImageShader : ShaderBase, ImageSpaceEffect {
    char effectState[0xa0];
    bool enabled;
    char textureState[0x2f];
    unsigned textureCount;
    char targetState[0x14];
    unsigned targetCount;
};
struct ImageSpaceManager {
    char managerState[0x18];
    ImageSpaceEffect** pEffectList_m_pBase;
};
struct PassArray {
    ShaderPass** entries;
    unsigned short capacity, size, occupied, growBy;

    void SetAt(unsigned short index, ShaderPass* pass) {
        if (index >= size) {
            size = index + 1;
            if (pass) ++occupied;
        } else if (pass) {
            if (!entries[index]) ++occupied;
        } else if (entries[index]) {
            --occupied;
        }
        entries[index] = pass;
    }
};
struct RenderTargets {
    const void* dispatch;
    void** entries;
    unsigned short capacity, size, occupied, growBy;
};
struct ImageSpaceEffectFullScreenBlur {
    char effectState[0x30];
    PassArray passes;
    RenderTargets pTextures;
};

ShaderPass* ImageSpaceShaderParam_ctor(void* storage);
void ImageSpaceShaderParam_SetBlurClearMode(ShaderPass*);
void ImageSpaceShaderParam_ResizeConstantGroup(ShaderPass*, unsigned textures, unsigned targets);
void ImageSpaceShaderParam_SetPixelConstant_3(ShaderPass*, unsigned slot, const float* constants, unsigned size);
void ImageSpaceEffect_SetEffectCount(ImageSpaceEffectFullScreenBlur*, unsigned passCount);
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(RenderTargets*, unsigned count);
void ImageSpaceEffect_SetEffect(ImageSpaceEffectFullScreenBlur*, unsigned index, ImageSpaceEffect& shader, ShaderPass* pass, unsigned flags);
extern const float fDownSample1024[];

static inline ShaderPass* NewShaderPass() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x90, 0, false);
    return storage ? ImageSpaceShaderParam_ctor(storage) : 0;
}


void ImageSpaceEffect_SetEffectInputs(ImageSpaceEffectFullScreenBlur*,unsigned,unsigned,unsigned);
void ImageSpaceEffect_SetEffectInputs_2(ImageSpaceEffectFullScreenBlur*,unsigned,unsigned,unsigned,unsigned,unsigned);
void ImageSpaceEffectFullScreenBlur_Setup(ImageSpaceEffectFullScreenBlur* effect, ImageSpaceManager* apManager) {
    ImageSpaceEffect_SetEffectCount(effect,18);
    {
        ShaderPass* pass=NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageShader* shader=static_cast<ImageShader*>(apManager->pEffectList_m_pBase[102]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        ImageSpaceShaderParam_SetPixelConstant_3(pass,2,fDownSample1024,64);
        ImageSpaceEffect_SetEffect(effect,0,*shader,pass,2);
        effect->passes.SetAt(0,pass);
    }
    ImageSpaceEffect_SetEffectInputs(effect,0,1,BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    effect->passes.SetAt(1,0);
    ImageSpaceEffect_SetEffectInputs_2(effect,1,2,3,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect,1,*apManager->pEffectList_m_pBase[23],0,2);
    effect->passes.SetAt(2,0);
    ImageSpaceEffect_SetEffectInputs_2(effect,2,2,3,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect,2,*apManager->pEffectList_m_pBase[24],0,2);
    effect->passes.SetAt(3,0);
    ImageSpaceEffect_SetEffectInputs_2(effect,3,2,3,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect,3,*apManager->pEffectList_m_pBase[25],0,2);
    effect->passes.SetAt(4,0);
    ImageSpaceEffect_SetEffectInputs_2(effect,4,2,3,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect,4,*apManager->pEffectList_m_pBase[26],0,2);
    effect->passes.SetAt(5,0);
    ImageSpaceEffect_SetEffectInputs_2(effect,5,2,3,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect,5,*apManager->pEffectList_m_pBase[27],0,2);
    effect->passes.SetAt(6,0);
    ImageSpaceEffect_SetEffectInputs_2(effect,6,2,3,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect,6,*apManager->pEffectList_m_pBase[28],0,2);
    effect->passes.SetAt(7,0);
    ImageSpaceEffect_SetEffectInputs_2(effect,7,2,3,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect,7,*apManager->pEffectList_m_pBase[29],0,2);
    effect->passes.SetAt(10,0);
    ImageSpaceEffect_SetEffectInputs_2(effect,10,2,3,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect,10,*apManager->pEffectList_m_pBase[47],0,2);
    effect->passes.SetAt(11,0);
    ImageSpaceEffect_SetEffectInputs_2(effect,11,2,3,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect,11,*apManager->pEffectList_m_pBase[48],0,2);
    effect->passes.SetAt(12,0);
    ImageSpaceEffect_SetEffectInputs_2(effect,12,2,3,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect,12,*apManager->pEffectList_m_pBase[49],0,2);
    effect->passes.SetAt(13,0);
    ImageSpaceEffect_SetEffectInputs_2(effect,13,2,3,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect,13,*apManager->pEffectList_m_pBase[50],0,2);
    effect->passes.SetAt(14,0);
    ImageSpaceEffect_SetEffectInputs_2(effect,14,2,3,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect,14,*apManager->pEffectList_m_pBase[51],0,2);
    effect->passes.SetAt(15,0);
    ImageSpaceEffect_SetEffectInputs_2(effect,15,2,3,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect,15,*apManager->pEffectList_m_pBase[52],0,2);
    effect->passes.SetAt(16,0);
    ImageSpaceEffect_SetEffectInputs_2(effect,16,2,3,BSGraphics::TEXTURE_FILTER_MODE_NEAREST,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetEffect(effect,16,*apManager->pEffectList_m_pBase[53],0,2);
    {
        ShaderPass* pass=NewShaderPass();
        ImageSpaceShaderParam_SetBlurClearMode(pass);
        ImageShader* shader=static_cast<ImageShader*>(apManager->pEffectList_m_pBase[102]);
        ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->textureCount-1,shader->targetCount);
        ImageSpaceShaderParam_SetPixelConstant_3(pass,2,fDownSample1024,64);
        ImageSpaceEffect_SetEffect(effect,8,*shader,pass,0);
        effect->passes.SetAt(8,pass);
    }
    ImageSpaceEffect_SetEffectInputs(effect,8,2,BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    ImageSpaceEffect_SetEffect(effect,9,*apManager->pEffectList_m_pBase[72],0,0);
    effect->passes.SetAt(9,0);
    ImageSpaceEffect_SetEffectInputs(effect,9,1,BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
}
}   // namespace ns_ImageSpaceEffectFullScreenBlur_Setup

// @f4 0x142899170  bsshader/ImageSpaceEffectBlur.cpp:615
namespace ns_ImageSpaceEffectFullScreenBlur_BorrowTextures {


void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture* apTexture, unsigned int auiTarget); // ImageSpaceTexture: borrow a render target

class ImageSpaceEffect
{
public:
	virtual ~ImageSpaceEffect();
	virtual void BorrowTextures(ImageSpaceEffectParam* apParam);

	void SetTexture(unsigned short ausIndex, ImageSpaceTexture* apTexture)
	{
		if (ausIndex >= usTextureCount)
		{
			usTextureCount = ausIndex + 1;
			if (apTexture)
				++usUsedTextures;
		}
		else if (apTexture)
		{
			if (!pTextures[ausIndex])
				++usUsedTextures;
		}
		else if (pTextures[ausIndex])
			--usUsedTextures;
		pTextures[ausIndex] = apTexture;
	}

	char pad08[0x48 - 0x8];
	ImageSpaceTexture** pTextures;
	char pad50[0x52 - 0x50];
	unsigned short usTextureCount;
	unsigned short usUsedTextures;
	char pad56[0xb0 - 0x56];
};

class ImageSpaceEffectFullScreenBlur : public ImageSpaceEffect
{
public:
	virtual void BorrowTextures(ImageSpaceEffectParam*);

	ImageSpaceTexture pBufferA[3];
};

// src: PC_PDB_2019 0x142899170 (BSShader/ImageSpaceEffectBlur.cpp)
void ImageSpaceEffectFullScreenBlur::BorrowTextures(ImageSpaceEffectParam*)
{
	ImageSpaceTexture_SetTextureRenderTarget(&pBufferA[0], 0x18);
	SetTexture(2, &pBufferA[0]);
	ImageSpaceTexture_SetTextureRenderTarget(&pBufferA[1], 0x19);
	SetTexture(3, &pBufferA[1]);
}
}   // namespace ns_ImageSpaceEffectFullScreenBlur_BorrowTextures

// @f4 0x142899260  bsshader/ImageSpaceEffectBlur.cpp:629
namespace ns_ImageSpaceEffectFullScreenBlur_ReturnTextures {
// Gamebryo NiTArray (src: Gamebryo SDK layout): sizes are 16-bit.
template <class T>
class NiTArray
{
public:
    virtual ~NiTArray();

    void SetAt(uint32_t index, const T& element)
    {
        if (index >= size)
        {
            size = (uint16_t)(index + 1);
            if (element != T(0))
                ++usedSize;
        }
        else if (element != T(0))
        {
            if (base[index] == T(0))
                ++usedSize;
        }
        else if (base[index] != T(0))
        {
            --usedSize;
        }
        base[index] = element;
    }

    T* base;            // 0x08
    uint16_t maxSize;   // 0x10
    uint16_t size;      // 0x12
    uint16_t usedSize;  // 0x14
    uint16_t growBy;    // 0x16
};

class ImageSpaceTexture;

// src: RTTI (class name)
class ImageSpaceEffectFullScreenBlur
{
public:
    void ReturnTextures();

    void* vtable;                                   // 0x00
    char pad08[0x40 - 0x8];
    NiTArray<ImageSpaceTexture*> textures;          // 0x40
};

// Virtual slot 6: clears texture slots 2 and 3.
void ImageSpaceEffectFullScreenBlur::ReturnTextures()
{
    textures.SetAt(2, 0);
    textures.SetAt(3, 0);
}
}   // namespace ns_ImageSpaceEffectFullScreenBlur_ReturnTextures

// @f4 0x1428992d0  bsshader/ImageSpaceEffectBlur.cpp:640
namespace ns_ImageSpaceEffectFullScreenBlur_CheckCamera {
// src: PDB 1.10.155
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

struct NiMatrix3
{
    NiPoint4 m_pEntry[3];
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

struct NiCamera
{
    char m_unk00[0x30];
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

inline NiPoint3 operator-(const NiPoint3& a, const NiPoint3& b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator/(const NiPoint3& a, const NiPoint3& b) { return NiPoint3(a.x / b.x, a.y / b.y, a.z / b.z); }

// Remembered camera state: the flag telling the blur that the camera moved, the
// remembered view direction and the remembered position.
extern unsigned char ImageSpaceEffectFullScreenBlur_bMoving;
// NiPoint3::UNIT_ALL, the value both lists start from.
extern const NiPoint3 NiPoint3_UNIT_ALL;
extern NiPoint3 ImageSpaceEffectFullScreenBlur_kCamDir;
extern NiPoint3 ImageSpaceEffectFullScreenBlur_kCamLoc;

class ImageSpaceEffectFullScreenBlur
{
public:
    static void CheckCamera(NiCamera* apCam);
};

// src: PC_PDB_2019 0x1428992d0
// Compares the camera's world position and view direction with the ones remembered
// from the previous frame; a change of more than one percent on any axis marks the
// camera as moving. The new transform is remembered for the next frame.
void ImageSpaceEffectFullScreenBlur::CheckCamera(NiCamera* apCam)
{
    if (apCam == nullptr)
    {
        ImageSpaceEffectFullScreenBlur_bMoving = 0;
        ImageSpaceEffectFullScreenBlur_kCamDir = NiPoint3_UNIT_ALL;
        return;
    }

    NiPoint3 kLoc = apCam->m_kWorld.m_Translate;   // where the camera looks from
    NiPoint3 kDir;
    kDir.x = apCam->m_kWorld.m_Rotate.m_pEntry[0].x;
    kDir.y = apCam->m_kWorld.m_Rotate.m_pEntry[0].y;
    kDir.z = apCam->m_kWorld.m_Rotate.m_pEntry[0].z;

    // relative move and turn since the remembered transform
    NiPoint3 kLocDiff = kLoc - ImageSpaceEffectFullScreenBlur_kCamLoc;
    NiPoint3 kDirDiff = kDir - ImageSpaceEffectFullScreenBlur_kCamDir;
    NiPoint3 kLocDelta = kLocDiff / ImageSpaceEffectFullScreenBlur_kCamLoc;
    NiPoint3 kDirDelta = kDirDiff / ImageSpaceEffectFullScreenBlur_kCamDir;

    if (kLocDelta.x > 0.01f || kLocDelta.y > 0.01f || kLocDelta.z > 0.01f
        || kDirDelta.x > 0.01f || kDirDelta.y > 0.01f || kDirDelta.z > 0.01f)
    {
        ImageSpaceEffectFullScreenBlur_bMoving = 1;
    }
    else
    {
        ImageSpaceEffectFullScreenBlur_bMoving = 0;
    }

    ImageSpaceEffectFullScreenBlur_kCamLoc = kLoc;
    ImageSpaceEffectFullScreenBlur_kCamDir = kDir;
}
}   // namespace ns_ImageSpaceEffectFullScreenBlur_CheckCamera

// @f4 0x1428994e0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectBlur_dtor(void*, int);

void* ImageSpaceEffectBlur_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectBlur_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x142899540
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectFullScreenBlur_dtor(void*, int);

void* ImageSpaceEffectFullScreenBlur_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectFullScreenBlur_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x1428995b0  bsshader/ImageSpaceEffectBlur.h:76
namespace ns_ImageSpaceEffectBlur_SetBrightPass {
struct ImageSpaceEffectBlur {
    char m_pad_0x0[0xb4];
    unsigned char bBrightPass;
};

void ImageSpaceEffectBlur_SetBrightPass(ImageSpaceEffectBlur* self, bool abBrightPass) { self->bBrightPass = abBrightPass; }
}   // namespace ns_ImageSpaceEffectBlur_SetBrightPass

// @f4 0x1428995c0  bsshader/ImageSpaceEffectBlur.h:86
namespace ns_ImageSpaceEffectBlur_SetComputeShader {
struct ImageSpaceEffectBlur {
    char m_pad_0x0[0xb6];
    unsigned char bComputeShader;
};

void ImageSpaceEffectBlur_SetComputeShader(ImageSpaceEffectBlur* self, bool abComputeShader) { self->bComputeShader = abComputeShader; }
}   // namespace ns_ImageSpaceEffectBlur_SetComputeShader

// @f4 0x1428995d0  bsshader/ImageSpaceShaderParam.h:85
struct Object {
    char pad00[0x80];
    uint32_t width;   // 80
    uint32_t height;  // 84
};

// Stores the two values at +0x80 and +0x84.
void ImageSpaceShaderParam_SetDispatchValues(Object* object, uint32_t width, uint32_t height)
{
    object->width = width;
    object->height = height;
}

// @f4 0x1428995e0  bsshader/ImageSpaceEffectBlur.h:81
namespace ns_ImageSpaceEffectBlur_SetHDRPass {
struct ImageSpaceEffectBlur {
    char m_pad_0x0[0xb5];
    unsigned char bHDRPass;
};

void ImageSpaceEffectBlur_SetHDRPass(ImageSpaceEffectBlur* self, bool abHDRPass) { self->bHDRPass = abHDRPass; }
}   // namespace ns_ImageSpaceEffectBlur_SetHDRPass

// @f4 0x1428995f0  bsshader/ImageSpaceEffectBlur.h:70
namespace ns_ImageSpaceEffectBlur_SetRadius {
struct ImageSpaceEffectBlur {
    char m_pad_0x0[0xb0];
    int iRadius;
};

void ImageSpaceEffectBlur_SetRadius(ImageSpaceEffectBlur* self, int aiRadius) { self->iRadius = aiRadius; }
}   // namespace ns_ImageSpaceEffectBlur_SetRadius

// @f4 0x142b4eee0  bsshader/ImageSpaceEffectBlur.cpp:48
struct BlurSample
{
    float offsetX, offsetY;
    float weight;
    float reserved;
};

extern float aBlurSums[7];
extern BlurSample aBlurWeights[7][15];

void init_aBlurWeights()
{
    const float scale1 = 1.0f / aBlurSums[0];
    aBlurWeights[0][0].weight = 0.0f * scale1;
    aBlurWeights[0][1].weight = 0.0f * scale1;
    aBlurWeights[0][2].weight = 0.0f * scale1;
    aBlurWeights[0][3].weight = 0.0f * scale1;
    aBlurWeights[0][4].weight = 0.0f * scale1;
    aBlurWeights[0][5].weight = 0.0f * scale1;
    aBlurWeights[0][6].weight = 0.135335f * scale1;
    aBlurWeights[0][7].weight = scale1;
    aBlurWeights[0][8].weight = 0.135335f * scale1;
    aBlurWeights[0][9].weight = 0.0f * scale1;
    aBlurWeights[0][10].weight = 0.0f * scale1;
    aBlurWeights[0][11].weight = 0.0f * scale1;
    aBlurWeights[0][12].weight = 0.0f * scale1;
    aBlurWeights[0][13].weight = 0.0f * scale1;
    aBlurWeights[0][14].weight = 0.0f * scale1;

    const float scale2 = 1.0f / aBlurSums[1];
    aBlurWeights[1][0].weight = 0.0f * scale2;
    aBlurWeights[1][1].weight = 0.0f * scale2;
    aBlurWeights[1][2].weight = 0.0f * scale2;
    aBlurWeights[1][3].weight = 0.0f * scale2;
    aBlurWeights[1][4].weight = 0.0f * scale2;
    aBlurWeights[1][5].weight = 0.135335f * scale2;
    aBlurWeights[1][6].weight = 0.606531f * scale2;
    aBlurWeights[1][7].weight = scale2;
    aBlurWeights[1][8].weight = 0.606531f * scale2;
    aBlurWeights[1][9].weight = 0.135335f * scale2;
    aBlurWeights[1][10].weight = 0.0f * scale2;
    aBlurWeights[1][11].weight = 0.0f * scale2;
    aBlurWeights[1][12].weight = 0.0f * scale2;
    aBlurWeights[1][13].weight = 0.0f * scale2;
    aBlurWeights[1][14].weight = 0.0f * scale2;

    const float scale3 = 1.0f / aBlurSums[2];
    aBlurWeights[2][0].weight = 0.0f * scale3;
    aBlurWeights[2][1].weight = 0.0f * scale3;
    aBlurWeights[2][2].weight = 0.0f * scale3;
    aBlurWeights[2][3].weight = 0.0f * scale3;
    aBlurWeights[2][4].weight = 0.135335f * scale3;
    aBlurWeights[2][5].weight = 0.411112f * scale3;
    aBlurWeights[2][6].weight = 0.800737f * scale3;
    aBlurWeights[2][7].weight = scale3;
    aBlurWeights[2][8].weight = 0.800737f * scale3;
    aBlurWeights[2][9].weight = 0.411112f * scale3;
    aBlurWeights[2][10].weight = 0.135335f * scale3;
    aBlurWeights[2][11].weight = 0.0f * scale3;
    aBlurWeights[2][12].weight = 0.0f * scale3;
    aBlurWeights[2][13].weight = 0.0f * scale3;
    aBlurWeights[2][14].weight = 0.0f * scale3;

    const float scale4 = 1.0f / aBlurSums[3];
    aBlurWeights[3][0].weight = 0.0f * scale4;
    aBlurWeights[3][1].weight = 0.0f * scale4;
    aBlurWeights[3][2].weight = 0.0f * scale4;
    aBlurWeights[3][3].weight = 0.135335f * scale4;
    aBlurWeights[3][4].weight = 0.324652f * scale4;
    aBlurWeights[3][5].weight = 0.606531f * scale4;
    aBlurWeights[3][6].weight = 0.882497f * scale4;
    aBlurWeights[3][7].weight = scale4;
    aBlurWeights[3][8].weight = 0.882497f * scale4;
    aBlurWeights[3][9].weight = 0.606531f * scale4;
    aBlurWeights[3][10].weight = 0.324652f * scale4;
    aBlurWeights[3][11].weight = 0.135335f * scale4;
    aBlurWeights[3][12].weight = 0.0f * scale4;
    aBlurWeights[3][13].weight = 0.0f * scale4;
    aBlurWeights[3][14].weight = 0.0f * scale4;

    const float scale5 = 1.0f / aBlurSums[4];
    aBlurWeights[4][0].weight = 0.0f * scale5;
    aBlurWeights[4][1].weight = 0.0f * scale5;
    aBlurWeights[4][2].weight = 0.135335f * scale5;
    aBlurWeights[4][3].weight = 0.278037f * scale5;
    aBlurWeights[4][4].weight = 0.486752f * scale5;
    aBlurWeights[4][5].weight = 0.726149f * scale5;
    aBlurWeights[4][6].weight = 0.923116f * scale5;
    aBlurWeights[4][7].weight = scale5;
    aBlurWeights[4][8].weight = 0.923116f * scale5;
    aBlurWeights[4][9].weight = 0.726149f * scale5;
    aBlurWeights[4][10].weight = 0.486752f * scale5;
    aBlurWeights[4][11].weight = 0.278037f * scale5;
    aBlurWeights[4][12].weight = 0.135335f * scale5;
    aBlurWeights[4][13].weight = 0.0f * scale5;
    aBlurWeights[4][14].weight = 0.0f * scale5;

    const float scale6 = 1.0f / aBlurSums[5];
    aBlurWeights[5][0].weight = 0.0f * scale6;
    aBlurWeights[5][1].weight = 0.135335f * scale6;
    aBlurWeights[5][2].weight = 0.249352f * scale6;
    aBlurWeights[5][3].weight = 0.411112f * scale6;
    aBlurWeights[5][4].weight = 0.606531f * scale6;
    aBlurWeights[5][5].weight = 0.800737f * scale6;
    aBlurWeights[5][6].weight = 0.945959f * scale6;
    aBlurWeights[5][7].weight = scale6;
    aBlurWeights[5][8].weight = 0.945959f * scale6;
    aBlurWeights[5][9].weight = 0.800737f * scale6;
    aBlurWeights[5][10].weight = 0.606531f * scale6;
    aBlurWeights[5][11].weight = 0.411112f * scale6;
    aBlurWeights[5][12].weight = 0.249352f * scale6;
    aBlurWeights[5][13].weight = 0.135335f * scale6;
    aBlurWeights[5][14].weight = 0.0f * scale6;

    const float scale7 = 1.0f / aBlurSums[6];
    aBlurWeights[6][0].weight = 0.135335f * scale7;
    aBlurWeights[6][1].weight = 0.230066f * scale7;
    aBlurWeights[6][2].weight = 0.360448f * scale7;
    aBlurWeights[6][3].weight = 0.52045f * scale7;
    aBlurWeights[6][4].weight = 0.692569f * scale7;
    aBlurWeights[6][5].weight = 0.849366f * scale7;
    aBlurWeights[6][6].weight = 0.960005f * scale7;
    aBlurWeights[6][7].weight = scale7;
    aBlurWeights[6][8].weight = 0.960005f * scale7;
    aBlurWeights[6][9].weight = 0.849366f * scale7;
    aBlurWeights[6][10].weight = 0.692569f * scale7;
    aBlurWeights[6][11].weight = 0.52045f * scale7;
    aBlurWeights[6][12].weight = 0.360448f * scale7;
    aBlurWeights[6][13].weight = 0.230066f * scale7;
    aBlurWeights[6][14].weight = 0.135335f * scale7;
}
