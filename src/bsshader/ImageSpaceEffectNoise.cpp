// Functions of bsshader/ImageSpaceEffectNoise in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include <math.h>
#include <xmmintrin.h>
#include "shared/NiTMallocInterface.h"
#include "shared/NiTArray.h"
#include "shared/NiTPrimitiveArray.h"
#include "shared/ImageSpaceEffectParam.h"
#include "shared/ImageSpaceEffect.h"
#include "types/BSTriShape.h"
#include "types/ImageSpaceManager.h"
#include "types/ImageSpaceTexture.h"
#include "enums/BSGraphics.h"

// @f4 0x1428d50c0  bsshader/ImageSpaceEffectNoise.cpp:57
namespace ns_ImageSpaceEffectNoise_ctor {



class NiTexture;
class ImageSpaceTexture
{
public:
    ImageSpaceTexture()
        : bAcquiredTarget(false), pTexture(0), iRenderTarget(-1), iDepthTarget(-1), iStencilTarget(-1),
          eFilterMode(0), eClampMode(0), bIsRenderTarget(false)
    {
    }

    bool bAcquiredTarget;
    NiTexture* pTexture;
    int iRenderTarget;
    int iDepthTarget;
    int iStencilTarget;
    int eFilterMode;
    int eClampMode;
    bool bIsRenderTarget;
};

class ImageSpaceEffect
{
public:
    ImageSpaceEffect();
    virtual ~ImageSpaceEffect();

    char cUnk08[0x38];
    NiTPrimitiveArray<ImageSpaceTexture*> kTextures;   // +0x40
    char cUnk58[0x58];
};

class ImageSpaceEffectNoise : public ImageSpaceEffect
{
public:
    ImageSpaceEffectNoise();
    virtual ~ImageSpaceEffectNoise();

    ImageSpaceTexture pNoiseMap;              // +0xb0
    ImageSpaceTexture pTexBuffer;             // +0xd8
    ImageSpaceTexture pPermutedTex2D;         // +0x100
    ImageSpaceTexture pPermutedGradientTex;   // +0x128
    unsigned char p[512];                     // +0x150
    float fTexRatio0[4];                      // +0x350
    float fTexRatio1[4];                      // +0x360
    bool bIsLoaded;                           // +0x370
};

extern const unsigned char permutation_ImageSpaceEffectNoise[256];   // permutation
extern ImageSpaceEffectNoise* ImageSpaceEffectNoise_pInstance;      // the effect instance
// noise offsets passed to the shader as pixel constants
extern NiPoint3 ImageSpaceEffectNoise_fTexScroll0;
extern NiPoint3 ImageSpaceEffectNoise_fTexScroll1;
extern NiPoint3 ImageSpaceEffectNoise_fTexScroll2;
extern NiPoint3 ImageSpaceEffectNoise_fTexScale;
extern NiPoint3 ImageSpaceEffectNoise_fAmplitude;

// src: PC_PDB_2019 0x1428d50c0
ImageSpaceEffectNoise::ImageSpaceEffectNoise()
{
    fTexRatio0[0] = 0.0f;
    fTexRatio0[1] = 0.0f;
    fTexRatio0[2] = 0.0f;
    fTexRatio0[3] = 0.0f;
    fTexRatio1[0] = 0.0f;
    fTexRatio1[1] = 0.0f;
    fTexRatio1[2] = 0.0f;
    fTexRatio1[3] = 0.0f;
    ImageSpaceEffectNoise_pInstance = this;
    bIsLoaded = false;
    for (unsigned int i = 0; i < 256; i++)
        p[i] = p[256 + i] = permutation_ImageSpaceEffectNoise[i];
    ImageSpaceEffectNoise_fTexScroll0.x = 0.0f;
    ImageSpaceEffectNoise_fTexScroll0.y = 0.0f;
    ImageSpaceEffectNoise_fTexScroll0.z = 0.0f;
    ImageSpaceEffectNoise_fTexScroll1.x = 0.0f;
    ImageSpaceEffectNoise_fTexScroll1.y = 0.0f;
    ImageSpaceEffectNoise_fTexScroll1.z = 0.0f;
    ImageSpaceEffectNoise_fTexScroll2.x = 0.0f;
    ImageSpaceEffectNoise_fTexScroll2.y = 0.0f;
    ImageSpaceEffectNoise_fTexScroll2.z = 0.0f;
    ImageSpaceEffectNoise_fTexScale.x = 0.0f;
    ImageSpaceEffectNoise_fTexScale.y = 0.0f;
    ImageSpaceEffectNoise_fTexScale.z = 0.0f;
    ImageSpaceEffectNoise_fAmplitude.x = 0.0f;
    ImageSpaceEffectNoise_fAmplitude.y = 0.0f;
    ImageSpaceEffectNoise_fAmplitude.z = 0.0f;
}
}   // namespace ns_ImageSpaceEffectNoise_ctor

// @f4 0x1428d5270  bsshader/ImageSpaceEffectNoise.cpp:93
namespace ns_ImageSpaceEffectNoise_dtor {
struct ImageSpaceEffectNoise;
struct Type1_30;
class Type2_0;
class Type3_8;

struct Memberb0_Object
{
	char data[0x28];
};

struct Memberd8_Object
{
	char data[0x28];
};


struct Member128_Object
{
	char data[0x8];
};

struct ImageSpaceEffectNoise
{
	void** pVtable;
	char pad08[0x28];
	Type1_30* pEffectParamList_m_pBase;
	char pad38[0x2];
	unsigned short pEffectParamList_m_usSize;
	unsigned short pEffectParamList_m_usESize;
	char pad3e[0x72];
	Memberb0_Object pNoiseMap;
	Memberd8_Object pTexBuffer;
	ImageSpaceTexture pPermutedTex2D;
	Member128_Object pPermutedGradientTex;
};

struct Type1_30
{
	Type2_0* p0;
	Type3_8* p8;
};

class Type2_0
{

public:
	virtual void V0(unsigned int);
};

class Type3_8
{

public:
	virtual void V0(unsigned int);
};

extern void* ImageSpaceEffectNoise_vftable[];
void ImageSpaceTexture_dtor(void*);
void ImageSpaceEffect_dtor(ImageSpaceEffectNoise*);

void ImageSpaceEffectNoise_dtor(ImageSpaceEffectNoise* apThis)
{
	apThis->pVtable = ImageSpaceEffectNoise_vftable;
	Type2_0* v0 = apThis->pEffectParamList_m_pBase->p0;
	if (v0)
	{
	v0->V0(1);
	if (0 >= apThis->pEffectParamList_m_usSize)
	{
	apThis->pEffectParamList_m_usSize = 1;
	}
	else
	{
	if (apThis->pEffectParamList_m_pBase->p0)
	{
	apThis->pEffectParamList_m_usESize = apThis->pEffectParamList_m_usESize + 0xffff;
	}
	}
	apThis->pEffectParamList_m_pBase->p0 = 0;
	}
	Type3_8* v1 = apThis->pEffectParamList_m_pBase->p8;
	if (v1)
	{
	v1->V0(1);
	if (1 >= apThis->pEffectParamList_m_usSize)
	{
	apThis->pEffectParamList_m_usSize = 2;
	}
	else
	{
	if (apThis->pEffectParamList_m_pBase->p8)
	{
	apThis->pEffectParamList_m_usESize = apThis->pEffectParamList_m_usESize + 0xffff;
	}
	}
	apThis->pEffectParamList_m_pBase->p8 = 0;
	}
	ImageSpaceTexture_dtor(&apThis->pPermutedGradientTex);
	ImageSpaceTexture_dtor(&apThis->pPermutedTex2D);
	ImageSpaceTexture_dtor(&apThis->pTexBuffer);
	ImageSpaceTexture_dtor(&apThis->pNoiseMap);
	ImageSpaceEffect_dtor(apThis);
}
}   // namespace ns_ImageSpaceEffectNoise_dtor

// @f4 0x1428d5590  bsshader/ImageSpaceEffectNoise.cpp:136
namespace ns_ImageSpaceEffectNoise_Render {
struct EffectDesc;
class NiTexture;

// src: CommonLibF4 ImageSpaceEffect interface and array layout.
template<class T>
struct EffectArray {
    void* vtable;
    T* data;
    uint16_t capacity, end, size, growBy;
};

class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    virtual void Render(BSTriShape*, ImageSpaceEffectParam*);
    virtual void Dispatch(ImageSpaceEffectParam*, bool, uint32_t, EffectDesc*);
    virtual void Setup(ImageSpaceManager*, ImageSpaceEffectParam*);
    virtual void Shutdown();
    virtual void BorrowTextures(ImageSpaceEffectParam*);
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam(uint32_t);
    virtual bool IsActive();
    virtual bool UpdateParams(ImageSpaceEffectParam*);

    bool isActive, paramsChanged;
    EffectArray<ImageSpaceEffect*> effectList;
    EffectArray<ImageSpaceEffectParam*> effectParamList;
    EffectArray<ImageSpaceTexture*> textures;
    EffectArray<ImageSpaceTexture*> vsTextures;
    EffectArray<void*> effectInputs;
    EffectArray<int32_t*> effectOutput;
    bool isComputeShader;
    uint32_t nbOutput;
    bool useDynamicResolution;
};

class ImageSpaceEffectNoise : public ImageSpaceEffect {
public:
    virtual void Render(BSTriShape* geometry, ImageSpaceEffectParam* param);
    uint8_t unknownB0[0x28];
    ImageSpaceTexture intermediate;
};

struct NoiseVector { float x, y, z, w; };
extern float ImageSpaceEffectNoise_fNoiseScale;
extern NoiseVector ImageSpaceEffectNoise_fTexScroll0, ImageSpaceEffectNoise_fTexScroll1, ImageSpaceEffectNoise_fTexScroll2, ImageSpaceEffectNoise_fTexScale, ImageSpaceEffectNoise_fAmplitude;

void ImageSpaceShaderParam_SetPixelConstant_2(ImageSpaceEffectParam*, int index, float x, float y, float z, float w);
void ImageSpaceEffect_SetTexture(ImageSpaceEffect*, int slot, ImageSpaceTexture*, int filter);
void ImageSpaceTexture_SetClampMode(ImageSpaceTexture*, int addressMode);

static_assert(sizeof(ImageSpaceEffect) == 0xb0, "effect layout");

// src: ImageSpaceEffectNoise RTTI, Render slot 1. The intermediate texture moves from slot 0 to slot 1 for the second pass.
void ImageSpaceEffectNoise::Render(BSTriShape* apGeometry, ImageSpaceEffectParam* apParam)
{
    if (paramsChanged)
        paramsChanged = UpdateParams(apParam);

    ImageSpaceEffect* pass = effectList.data[0];
    ImageSpaceEffectParam* constants = effectParamList.data[0];
    ImageSpaceShaderParam_SetPixelConstant_2(constants, 0, ImageSpaceEffectNoise_fTexScroll0.x, ImageSpaceEffectNoise_fTexScroll0.y, 0, 0);
    ImageSpaceShaderParam_SetPixelConstant_2(constants, 1, ImageSpaceEffectNoise_fTexScroll1.x, ImageSpaceEffectNoise_fTexScroll1.y, 0, 0);
    ImageSpaceShaderParam_SetPixelConstant_2(constants, 2, ImageSpaceEffectNoise_fTexScroll2.x, ImageSpaceEffectNoise_fTexScroll2.y, 0, 0);
    ImageSpaceShaderParam_SetPixelConstant_2(constants, 3, ImageSpaceEffectNoise_fNoiseScale, 0, 0, 0);
    ImageSpaceShaderParam_SetPixelConstant_2(constants, 4, ImageSpaceEffectNoise_fTexScale.x, ImageSpaceEffectNoise_fTexScale.y, ImageSpaceEffectNoise_fTexScale.z, 0);
    ImageSpaceShaderParam_SetPixelConstant_2(constants, 5, ImageSpaceEffectNoise_fAmplitude.x, ImageSpaceEffectNoise_fAmplitude.y, ImageSpaceEffectNoise_fAmplitude.z, 0);
    ImageSpaceEffect_SetTexture(pass, 0, &intermediate, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetTexture(pass, 1, textures.data[1], BSGraphics::TEXTURE_FILTER_MODE_BILERP);
    ImageSpaceTexture_SetClampMode(textures.data[0], BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
    ImageSpaceTexture_SetClampMode(textures.data[1], BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
    pass->Render(apGeometry, constants);

    pass = effectList.data[1];
    constants = effectParamList.data[1];
    ImageSpaceShaderParam_SetPixelConstant_2(constants, 0, ImageSpaceEffectNoise_fTexScroll0.x, ImageSpaceEffectNoise_fTexScroll0.y, 0, 0);
    ImageSpaceShaderParam_SetPixelConstant_2(constants, 1, ImageSpaceEffectNoise_fTexScroll1.x, ImageSpaceEffectNoise_fTexScroll1.y, 0, 0);
    ImageSpaceShaderParam_SetPixelConstant_2(constants, 2, ImageSpaceEffectNoise_fTexScroll2.x, ImageSpaceEffectNoise_fTexScroll2.y, 0, 0);
    ImageSpaceShaderParam_SetPixelConstant_2(constants, 3, ImageSpaceEffectNoise_fNoiseScale, 0, 0, 0);
    ImageSpaceEffect_SetTexture(pass, 0, textures.data[0], BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceEffect_SetTexture(pass, 1, &intermediate, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
    ImageSpaceTexture_SetClampMode(textures.data[0], BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
    ImageSpaceTexture_SetClampMode(textures.data[1], BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
    pass->Render(apGeometry, constants);
}
}   // namespace ns_ImageSpaceEffectNoise_Render

// @f4 0x1428d5870  bsshader/ImageSpaceEffectNoise.cpp:191
namespace ns_ImageSpaceEffectNoise_InitializeUtilityBuffers {
extern float BSShaderManager_St_fTimerValues_1;
extern const unsigned char permutation_ImageSpaceEffectNoise[256];



class ImageSpaceEffectNoise : public ImageSpaceEffect
{
public:
    ImageSpaceTexture pNoiseMap;
    ImageSpaceTexture pTexBuffer;
    ImageSpaceTexture pPermutedTex2D;
    ImageSpaceTexture pPermutedGradientTex;
    unsigned char p[512];
    float fTexRatio0[4];
    float fTexRatio1[4];
    bool bIsLoaded;

    void InitializeUtilityBuffers();
};

// src: PC_PDB_2019 0x1428d5870
void ImageSpaceEffectNoise::InitializeUtilityBuffers()
{
    unsigned int uiOffset = ((unsigned int)BSShaderManager_St_fTimerValues_1 * 0x5391313du + 0x22fc2945u) >> 24;
    for (unsigned int i = 0; i < 256; ++i)
    {
        p[i] = p[256 + i] = permutation_ImageSpaceEffectNoise[(i + uiOffset) & 0xFF];
    }
    bIsLoaded = true;
}
}   // namespace ns_ImageSpaceEffectNoise_InitializeUtilityBuffers

// @f4 0x1428d59b0  bsshader/ImageSpaceEffectNoise.cpp:181
namespace ns_ImageSpaceEffectNoise_UpdateParams {
struct ImageSpaceEffectNoise;

struct ImageSpaceEffectNoise
{
	char pad00[0x370];
	unsigned char bIsLoaded;
};

void ImageSpaceEffectNoise_InitializeUtilityBuffers();

unsigned char ImageSpaceEffectNoise_UpdateParams(ImageSpaceEffectNoise* apThis)
{
	if (!apThis->bIsLoaded)
	{
	ImageSpaceEffectNoise_InitializeUtilityBuffers();
	}
	return 1;
}
}   // namespace ns_ImageSpaceEffectNoise_UpdateParams

// @f4 0x1428d59d0  bsshader/ImageSpaceEffectNoise.cpp:284
namespace ns_ImageSpaceEffectNoise_ImprovedNoise2 {
class ImageSpaceEffectNoise
{
    struct PassArray
    {
        void* vtable;
        void** entries;
        unsigned short capacity, extent, occupied, growBy;
    };

    struct TextureBinding
    {
        bool active;
        void* texture;
        int targetIndices[3];
        unsigned int samplerModes[2];
        bool bound;
    };

    void* vtable;
    unsigned short effectFlags;
    PassArray effects, parameters, inputTextures, outputTextures, inputs, indices;
    bool passFlag;
    unsigned int passCount;
    bool enabled;
    TextureBinding noiseTextures[4];
    unsigned char permutation[512];
public:
    float ImprovedNoise2(float x, float y,
                              unsigned int width, unsigned int height,
                              bool repeatX, bool repeatY) const;
};

namespace {
inline float fade(float t)
{
    return t * t * t * (t * (6.0f * t - 15.0f) + 10.0f);
}

inline float interpolate(float t, float a, float b)
{
    return a + t * (b - a);
}

inline int nextCell(int cell, unsigned int period, bool repeat)
{
    int next = cell + 1;
    if (repeat)
        return next < 0 ? (abs(next) * (period - 1)) % period : next % period;
    return next;
}
}

// Interpolate gradients from the four corners of the noise cell.
float ImageSpaceEffectNoise::ImprovedNoise2(float x, float y,
                    unsigned int frequencyX, unsigned int frequencyY,
                    bool tileX, bool tileY) const
{
    int ix = static_cast<int>(x - 0.5f);
    int iy = static_cast<int>(y - 0.5f);
    x -= ix;
    y -= iy;
    ix &= 255;
    iy &= 255;
    float u = fade(x), v = fade(y);
    int nx = nextCell(ix, frequencyX, tileX);
    int ny = nextCell(iy, frequencyY, tileY);
    int xy00 = permutation[ix] + iy, xy10 = permutation[nx] + iy;
    int xy01 = permutation[ix] + ny, xy11 = permutation[nx] + ny;
    const float farX = x - 1.0f, farY = y - 1.0f;
    float upperRight;
    switch (permutation[xy11] & 7) {
    case 0: upperRight = farX + farY; break;
    case 1: upperRight = farX - farY; break;
    case 2: upperRight = farY - farX; break;
    case 3: upperRight = -farX - farY; break;
    case 4: upperRight = farX; break;
    case 5: upperRight = -farX; break;
    case 6: upperRight = farY; break;
    default: upperRight = -farY; break;
    }
    float upperLeft;
    switch (permutation[xy01] & 7) {
    case 0: upperLeft = x + farY; break;
    case 1: upperLeft = x - farY; break;
    case 2: upperLeft = farY - x; break;
    case 3: upperLeft = -x - farY; break;
    case 4: upperLeft = x; break;
    case 5: upperLeft = -x; break;
    case 6: upperLeft = farY; break;
    default: upperLeft = -farY; break;
    }
    float lowerRight;
    switch (permutation[xy10] & 7) {
    case 0: lowerRight = farX + y; break;
    case 1: lowerRight = farX - y; break;
    case 2: lowerRight = y - farX; break;
    case 3: lowerRight = -farX - y; break;
    case 4: lowerRight = farX; break;
    case 5: lowerRight = -farX; break;
    case 6: lowerRight = y; break;
    default: lowerRight = -y; break;
    }
    float lowerLeft;
    switch (permutation[xy00] & 7) {
    case 0: lowerLeft = x + y; break;
    case 1: lowerLeft = x - y; break;
    case 2: lowerLeft = y - x; break;
    case 3: lowerLeft = -x - y; break;
    case 4: lowerLeft = x; break;
    case 5: lowerLeft = -x; break;
    case 6: lowerLeft = y; break;
    default: lowerLeft = -y; break;
    }
    return interpolate(v, interpolate(u, lowerLeft, lowerRight), interpolate(u, upperLeft, upperRight));
}
}   // namespace ns_ImageSpaceEffectNoise_ImprovedNoise2

// @f4 0x1428d5d30  bsshader/ImageSpaceEffectNoise.cpp:326
namespace ns_ImageSpaceEffectNoise_ImprovedNoise3 {
class ImageSpaceEffectNoise
{
    struct PassArray
    {
        void* vtable;
        void** entries;
        unsigned short capacity, extent, occupied, growBy;
    };

    struct TextureBinding
    {
        bool active;
        void* texture;
        int targetIndices[3];
        unsigned int samplerModes[2];
        bool bound;
    };

    void* vtable;
    unsigned short effectFlags;
    PassArray effects, parameters, inputTextures, outputTextures, inputs, indices;
    bool passFlag;
    unsigned int passCount;
    bool enabled;
    TextureBinding noiseTextures[4];
    unsigned char permutation[512];
public:
    float ImprovedNoise3(float x, float y, float z,
                              unsigned int width, unsigned int height, unsigned int depth,
                              bool repeatX, bool repeatY, bool repeatZ) const;
};

namespace {
inline float fade(float t)
{
    return t * t * t * (t * (6.0f * t - 15.0f) + 10.0f);
}

inline float interpolate(float t, float a, float b)
{
    return a + t * (b - a);
}

inline float gradient(int hash, float x, float y, float z)
{
    int direction = hash & 15;
    float u = direction < 8 ? x : y;
    float v = direction < 4 ? y : (direction == 12 || direction == 14 ? x : z);
    return ((direction & 1) ? -u : u) + ((direction & 2) ? -v : v);
}

inline int nextCell(int cell, unsigned int period, bool repeat)
{
    int next = cell + 1;
    if (repeat)
        return next < 0 ? (abs(next) * (period - 1)) % period : next % period;
    return next;
}
}

// Interpolate gradients from the eight corners of the noise cell.
float ImageSpaceEffectNoise::ImprovedNoise3(float x, float y, float z,
                    unsigned int frequencyX, unsigned int frequencyY, unsigned int frequencyZ,
                    bool tileX, bool tileY, bool tileZ) const
{
    int ix = static_cast<int>(x - 0.5f);
    int iy = static_cast<int>(y - 0.5f);
    int iz = static_cast<int>(z - 0.5f);
    x -= ix;
    y -= iy;
    z -= iz;
    ix &= 255;
    iy &= 255;
    iz &= 255;
    float u = fade(x), v = fade(y), w = fade(z);
    int nx = nextCell(ix, frequencyX, tileX);
    int ny = nextCell(iy, frequencyY, tileY);
    int nz = nextCell(iz, frequencyZ, tileZ);
    int xy00 = permutation[ix] + iy, xy10 = permutation[nx] + iy;
    int xy01 = permutation[ix] + ny, xy11 = permutation[nx] + ny;
    int corner000 = permutation[xy00] + iz, corner100 = permutation[xy10] + iz;
    int corner010 = permutation[xy01] + iz, corner110 = permutation[xy11] + iz;
    int corner001 = permutation[xy00] + nz, corner101 = permutation[xy10] + nz;
    int corner011 = permutation[xy01] + nz, corner111 = permutation[xy11] + nz;
    const float farX = x - 1.0f, farY = y - 1.0f, farZ = z - 1.0f;
    return interpolate(w,
        interpolate(v,
            interpolate(u,
                gradient(permutation[corner000], x, y, z),
                gradient(permutation[corner100], farX, y, z)),
            interpolate(u,
                gradient(permutation[corner010], x, farY, z),
                gradient(permutation[corner110], farX, farY, z))),
        interpolate(v,
            interpolate(u,
                gradient(permutation[corner001], x, y, farZ),
                gradient(permutation[corner101], farX, y, farZ)),
            interpolate(u,
                gradient(permutation[corner011], x, farY, farZ),
                gradient(permutation[corner111], farX, farY, farZ))));
}
}   // namespace ns_ImageSpaceEffectNoise_ImprovedNoise3

// @f4 0x1428d6320  bsshader/ImageSpaceEffectNoise.cpp:261
extern float real_bfb8aa3b;

// base raised to log(x) times the constant at 0x14309e188.
float ImageSpaceEffectNoise_Bias(void* unused, float base, float x)
{
    return powf(base, logf(x) * real_bfb8aa3b);
}

// @f4 0x1428d6430
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectNoise_dtor(void*, int);

void* ImageSpaceEffectNoise_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectNoise_dtor(apArg1, apArg2);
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

// @f4 0x1428d6490  bsshader/ImageSpaceEffectNoise.h:75
class ImageSpaceEffectNoise;

bool ImageSpaceEffectNoise_IsActive(const ImageSpaceEffectNoise*)
{
    return true;
}

// @f4 0x1428d64a0  bsshader/ImageSpaceEffectNoise.h:76
namespace ns_ImageSpaceEffectNoise_IsLoaded {
// ImageSpaceEffectNoise_IsLoaded: returns the byte at +0x370.
// src: reasoned (name unknown)
struct ImageSpaceEffectNoise {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t pEffectList_m_pBase;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t pEffectParamList_m_pBase;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pTextures_m_pBase;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t pVSTextures_m_pBase;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t pEffectInputs_m_pBase;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t pEffectOutput_m_pBase;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pNoiseMap_pTexture;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t pTexBuffer_pTexture;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t pPermutedTex2D_pTexture;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t pPermutedGradientTex_pTexture;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint8_t  bIsLoaded;  // 370

    uint8_t ImageSpaceEffectNoise_IsLoaded();
};

uint8_t ImageSpaceEffectNoise::ImageSpaceEffectNoise_IsLoaded()
{
    return bIsLoaded;
}
}   // namespace ns_ImageSpaceEffectNoise_IsLoaded

// @f4 0x1428d64b0  bsshader/ImageSpaceEffectNoise.h:65
namespace ns_ImageSpaceEffectNoise_Shutdown {
class ImageSpaceEffectNoise {
public:
    virtual void Shutdown();
};

// src: RTTI identifies the owner. The modding community documents this ImageSpaceEffect slot.
void ImageSpaceEffectNoise::Shutdown()
{
}
}   // namespace ns_ImageSpaceEffectNoise_Shutdown

// @f4 0x1428d64c0  bsshader/ImageSpaceEffectNoise.cpp:215
float fade(float afArg0)
{

	return ((((afArg0 * 6.0f) - 15.0f) * afArg0) + 10.0f) * ((afArg0 * afArg0) * afArg0);
}

// @f4 0x1428d6500  bsshader/ImageSpaceEffectNoise.cpp:227
// Combines two values according to the low three bits of a mode word.
float grad_ImageSpaceEffectNoise(int mode, float a, float b)
{
    switch (mode & 7) {
    case 0:
        return a + b;
    case 1:
        return a - b;
    case 2:
        return b - a;
    case 3:
        return -a - b;
    case 4:
        return a;
    case 5:
        return -a;
    case 6:
        return b;
    default:
        return -b;
    }
}

// @f4 0x1428d6570  bsshader/ImageSpaceEffectNoise.cpp:218
// Gradient function of improved Perlin noise: picks two of x, y, z from the low four bits of the hash
// and adds them with signs taken from bits 0 and 1. // src: reasoned (Ken Perlin's reference grad())
float grad_ImageSpaceEffectNoise_2(int aiHash, float afX, float afY, float afZ)
{
    int h = aiHash & 15;
    float u = h < 8 ? afX : afY;
    float v = h < 4 ? afY : (h == 12 || h == 14) ? afX : afZ;
    return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
}

// @f4 0x1428d65c0  bsshader/ImageSpaceEffectNoise.cpp:216
// Linear interpolation from a to b by t.
float lerp(float t, float a, float b)
{
    return (b - a) * t + a;
}
