// Functions of bsshader/ImageSpaceEffectVLS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <stddef.h>
#include <math.h>
#include "shared/Member40_Object.h"
#include "enums/BSGraphics.h"

// @f4 0x1428d79f0  bsshader/ImageSpaceEffectVLS.cpp:38
namespace ns_ImageSpaceEffectVLSLight_ctor {
// src: PC_PDB_2019 0x1428d79f0
extern "C" void ImageSpaceEffect_ctor(void* self);       // ImageSpaceEffect ctor
extern "C" void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void* arr, uint32_t count); // NiTArray::SetSize
extern uint8_t ImageSpaceEffectVLSLight_vftable[];                  // ??_7ImageSpaceEffectVLSLight@@6B@

struct ImageSpaceEffectVLSLight
{
    uint64_t         vptr;    // 0x00
    volatile uint8_t f08;     // 0x08
    char             pad[0x37]; // 0x09 .. 0x3f
    char             array[0x70]; // 0x40 .. 0xaf
    volatile uint64_t fB0;    // 0xb0
    uint64_t pLight;    // 0xb8
};

ImageSpaceEffectVLSLight* ImageSpaceEffectVLSLight_ctor(ImageSpaceEffectVLSLight* self)
{
    uint64_t* tail = &self->pLight;
    ImageSpaceEffect_ctor(self);
    self->vptr = (uint64_t)ImageSpaceEffectVLSLight_vftable;
    uint64_t z = 0;
    self->fB0 = z;
    *tail = z;
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(self->array, 10);
    self->f08 = 1;
    return self;
}
}   // namespace ns_ImageSpaceEffectVLSLight_ctor

// @f4 0x1428d7a40  bsshader/ImageSpaceEffectVLS.cpp:45
namespace ns_ImageSpaceEffectVLSLight_dtor {
uint64_t ImageSpaceEffect_dtor(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
class ImageSpaceEffectParam {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char ImageSpaceEffectVLSLight_vftable[];

struct ImageSpaceEffectVLSLight {
    uint64_t field0;
    uint8_t unknown8[40];
    uint64_t pEffectParamList_m_pBase;
    uint8_t unknown38[2];
    uint16_t pEffectParamList_m_usSize;
    uint16_t pEffectParamList_m_usESize;
    uint8_t unknown3e[114];
    uint64_t spNoiseLUT;
};

uint64_t ImageSpaceEffectVLSLight_dtor(ImageSpaceEffectVLSLight* typed1)
{
    typed1->field0 = reinterpret_cast<uintptr_t>(ImageSpaceEffectVLSLight_vftable);
    const uint64_t value191 = typed1->pEffectParamList_m_pBase;
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(value191 + 0x38);
    if (!(value231 == 0)) {
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value231);
        reinterpret_cast<ImageSpaceEffectParam*>(value231)->Invoke(1);
        const uint16_t value471 = typed1->pEffectParamList_m_usSize;
        if (!(static_cast<uint16_t>(7) < value471)) {
            typed1->pEffectParamList_m_usSize = static_cast<uint16_t>(8);
        } else {
            const uint64_t value641 = typed1->pEffectParamList_m_pBase;
            const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value641 + 0x38);
            if (!(value681 == 0)) {
                typed1->pEffectParamList_m_usESize = (typed1->pEffectParamList_m_usESize + static_cast<uint16_t>(0xffff));
            }
        }
        const uint64_t value841 = typed1->pEffectParamList_m_pBase;
        *reinterpret_cast<uint64_t*>(value841 + 0x38) = 0;
    }
    const uint64_t value961 = typed1->spNoiseLUT;
    if (!(value961 == 0)) {
        const uint32_t atomicValue1081 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value961)->value));
        if (!(atomicValue1081 != 0)) {
            const uint64_t value1141 = *reinterpret_cast<const uint64_t*>(value961);
            reinterpret_cast<NiRefObject*>(value961)->DeleteThis();
        }
    }
    return ImageSpaceEffect_dtor(reinterpret_cast<uintptr_t>(typed1));
}
}   // namespace ns_ImageSpaceEffectVLSLight_dtor

// @f4 0x1428d7ad0  bsshader/ImageSpaceEffectVLS.cpp:201
namespace ns_ImageSpaceEffectVLSLight_Setup {
struct EngineHeap;
extern EngineHeap MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(EngineHeap*,unsigned*);
extern void* MemoryManager_Allocate(EngineHeap*,size_t,unsigned,bool);
struct LightPass;
extern LightPass* ImageSpaceShaderParam_ctor(void*);
inline LightPass* createLightPass() {
    if (MemoryManager_Instance_uiinitFence!=2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
    void* memory=MemoryManager_Allocate(&MemoryManager_Instance_cbuffer,0x90,0,false);
    return memory ? ImageSpaceShaderParam_ctor(memory) : 0;
}
struct EffectBase { char effectState[0x118]; };
struct ShaderInterface { void* methods; };
struct LightShader : EffectBase, ShaderInterface {
    char shaderState[0xd0];
    unsigned stages;
    char parameters[0x14];
    unsigned textures;
};
struct ShaderBank {
    char precedingShaders[0x538];
    ShaderInterface *first,*second,*other,*finalShader;
};
struct ImageSpaceManager { char renderState[0x18]; ShaderBank* shaders; };
struct ImageSpaceEffectVLSLight {
    char effectState[0x30];
    LightPass** passes;
    unsigned short capacity, size, used;
    void setAt(unsigned short index,LightPass* pass) {
        if(index>=size) {
            size=index+1;
            if(pass) ++used;
        } else if(pass) {
            if(!passes[index]) ++used;
        } else if(passes[index]) --used;
        passes[index]=pass;
    }
};
extern void ImageSpaceEffect_SetEffectCount(ImageSpaceEffectVLSLight*,unsigned);
extern void ImageSpaceShaderParam_ResizeConstantGroup(LightPass*,unsigned,unsigned);
extern void ImageSpaceEffect_SetEffect(ImageSpaceEffectVLSLight*,unsigned,ShaderInterface*,LightPass*,unsigned);
extern void ImageSpaceEffect_SetEffectInputs(ImageSpaceEffectVLSLight*,unsigned,unsigned,unsigned);
void ImageSpaceEffectVLSLight_Setup(ImageSpaceEffectVLSLight* effect,ImageSpaceManager* apManager) {
    ImageSpaceEffect_SetEffectCount(effect,9);
    LightPass* pass=createLightPass();
    LightShader* shader=static_cast<LightShader*>(apManager->shaders->first);
    ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->stages-1,shader->textures);
    ImageSpaceEffect_SetEffect(effect,7,shader,pass,0);
    effect->setAt(7,pass);
    ImageSpaceEffect_SetEffectInputs(effect,7,0,BSGraphics::TEXTURE_FILTER_MODE_BILERP);

    pass=createLightPass();
    shader=static_cast<LightShader*>(apManager->shaders->second);
    ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->stages-1,shader->textures);
    ImageSpaceEffect_SetEffect(effect,8,shader,pass,0);
    effect->setAt(8,pass);
    ImageSpaceEffect_SetEffectInputs(effect,8,0,BSGraphics::TEXTURE_FILTER_MODE_BILERP);

    pass=createLightPass();
    shader=static_cast<LightShader*>(apManager->shaders->finalShader);
    ImageSpaceShaderParam_ResizeConstantGroup(pass,shader->stages-1,shader->textures);
    ImageSpaceEffect_SetEffect(effect,0,shader,pass,0);
    effect->setAt(0,pass);
    ImageSpaceEffect_SetEffectInputs(effect,0,0,BSGraphics::TEXTURE_FILTER_MODE_BILERP);
}
}   // namespace ns_ImageSpaceEffectVLSLight_Setup

// @f4 0x1428d8190  bsshader/ImageSpaceEffectVLS.cpp:68
struct LightTriple {
    float x, y, z;
    void scale(float factor) {
        x *= factor;
        y *= factor;
        z *= factor;
    }
    LightTriple linear() const {
        LightTriple result;
        result.x = powf(x, 2.2f);
        result.y = powf(y, 2.2f);
        result.z = powf(z, 2.2f);
        return result;
    }
};
struct ShaderVector {
    float x, y, z, w;
    void set(const LightTriple &v, float a) { set(v.x, v.y, v.z, a); }
    void set(const float *v) { set(v[0], v[1], v[2], v[3]); }
    void set(float a, float b, float c, float d) {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};

struct ShaderMatrix {
    __m128 rows[4];

    ShaderMatrix transpose() const {
        __m128 a = _mm_shuffle_ps(rows[0], rows[1], 0x44);
        __m128 b = _mm_shuffle_ps(rows[0], rows[1], 0xee);
        __m128 c = _mm_shuffle_ps(rows[2], rows[3], 0x44);
        __m128 d = _mm_shuffle_ps(rows[2], rows[3], 0xee);
        ShaderMatrix transposed = {{_mm_shuffle_ps(a, c, 0x88), _mm_shuffle_ps(a, c, 0xdd),
                                    _mm_shuffle_ps(b, d, 0x88), _mm_shuffle_ps(b, d, 0xdd)}};
        return transposed;
    }
    __m128 apply(__m128 v) const {
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
        __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), rows[3]);
        return _mm_add_ps(_mm_add_ps(w, y), _mm_add_ps(z, x));
    }
    ShaderMatrix multiplyTranspose(ShaderMatrix right) const {
        ShaderMatrix result = {
            {right.apply(rows[0]), right.apply(rows[1]), right.apply(rows[2]), right.apply(rows[3])}};
        return result.transpose();
    }
    __m128 point(__m128 v) const {
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
        return _mm_add_ps(_mm_add_ps(y, x), _mm_add_ps(z, rows[3]));
    }
};

struct __declspec(align(16)) StoredMatrix {
    float cells[4][4];
    ShaderMatrix load() const {
        ShaderMatrix matrix;
        matrix.rows[0] = _mm_load_ps(cells[0]);
        matrix.rows[1] = _mm_load_ps(cells[1]);
        matrix.rows[2] = _mm_load_ps(cells[2]);
        matrix.rows[3] = _mm_load_ps(cells[3]);
        return matrix;
    }
    void store(const ShaderMatrix &matrix) {
        _mm_store_ps(cells[0], matrix.rows[0]);
        _mm_store_ps(cells[1], matrix.rows[1]);
        _mm_store_ps(cells[2], matrix.rows[2]);
        _mm_store_ps(cells[3], matrix.rows[3]);
    }
};
struct LightShape {
    char header[0x30];
    ShaderMatrix projection;
    LightTriple direction;
    float directionW;
    LightTriple coefficients;
    float coefficientW;
    char settings[0x12c - 0x90];
    LightTriple color;
    float radius;
    float attenuation[2];
    float intensity;
};

struct LightVolume;
struct LightMethods {
    void *baseMethods[4];
    void (*getTransform)(LightVolume *, unsigned, StoredMatrix *);
};

struct LightVolume {
    const LightMethods *methods;
    char sceneData[0x88];
    __m128 position;
    float settings[2];
    char geometry[0x10];
    LightShape *shape;
    char lightData[0x1d8 - 0xc0];
    float alpha;
    char falloff[0x200 - 0x1dc];
    float rangeEnd, rangeStart;
};

struct ColorChannels {
    LightTriple rgb;
    float alpha;
};
union CameraPosition {
    ColorChannels channels;
    __m128 simd;
    ShaderVector values;
};
struct DrawState {
    char rendererState[0x6b0];
    CameraPosition eye;
    char cameraMatrices[0x720 - 0x6c0];
    ShaderMatrix view;
};
struct ScatterRenderContext {
    char renderer[0x1b70];
    DrawState state;
};
extern __declspec(thread) ScatterRenderContext *BSGraphics_pCurContext;
extern ScatterRenderContext *BSGraphics_pDefaultContext;
struct ScatterPlane;
extern void NiPlane_ctor(ScatterPlane *);
struct ScatterPlane {
    float x, y, z, distance;
    ScatterPlane() { NiPlane_ctor(this); }
};
struct ClipVolume {
    ScatterPlane planes[6];
    unsigned active, mask;
};
extern void BSShadowLight_QClipPlanes(LightVolume *, unsigned, ClipVolume *);

static inline DrawState &drawState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

extern float vlsshadowpower;

struct LightParameters {
    char header[0xc0];
    ShaderVector relative, positionType, reserved, coefficients, samplingMode, direction, range;
    ShaderVector projected[4], sampling, transform[4], color;
};

void ImageSpaceEffectVLSLight_SetShadowLight(LightParameters *out, LightVolume *light) {
    StoredMatrix storage;
    light->methods->getTransform(light, 0, &storage);
    StoredMatrix projected;
    projected.store(light->shape->projection);
    CameraPosition position;
    position.simd = light->position;
    ShaderMatrix view = drawState().view.transpose();
    const CameraPosition &camera = drawState().eye;
    ShaderMatrix object = storage.load();
    ShaderMatrix adjusted;
    adjusted.rows[0] = object.rows[0];
    adjusted.rows[1] = object.rows[1];
    adjusted.rows[2] = object.rows[2];
    adjusted.rows[3] = object.point(camera.simd);
    ShaderMatrix projection = view.multiplyTranspose(adjusted);
    projected.store(projection);
    const ShaderVector &eye = camera.values;
    const float x = position.simd.m128_f32[0] - eye.x;
    const float y = position.simd.m128_f32[1] - eye.y;
    const float z = position.simd.m128_f32[2] - eye.z;
    out->relative.set(x, y, z, 0.0f);
    out->relative.w = light->shape->radius;
    out->positionType.set(x, y, z, 0.0f);
    out->positionType.w = 2.0f;
    const LightShape *shape = light->shape;
    ShaderVector coefficients = {shape->coefficients.x, shape->coefficients.y, shape->coefficients.z,
                                 light->settings[1]};
    out->coefficients = coefficients;
    shape = light->shape;
    ShaderVector direction = {shape->direction.x, shape->direction.y, shape->direction.z, 0.0f};
    out->direction = direction;
    out->direction.w = 1.0f;
    out->samplingMode.set(1.0f, 1.0f, 0.0f, 2.0f);
    out->projected[0].set(projected.cells[0]);
    out->projected[1].set(projected.cells[1]);
    out->projected[2].set(projected.cells[2]);
    out->projected[3].set(projected.cells[3]);
    ShaderMatrix transposed = adjusted.transpose();
    out->transform[0].set(transposed.rows[0].m128_f32);
    out->transform[1].set(transposed.rows[1].m128_f32);
    out->transform[2].set(transposed.rows[2].m128_f32);
    out->transform[3].set(transposed.rows[3].m128_f32);
    ClipVolume clip;
    clip.active = 63;
    clip.mask = 63;
    BSShadowLight_QClipPlanes(light, 0, &clip);
    const float nearPlane = light->rangeStart;
    const float farPlane = light->rangeEnd;
    out->range.x = 32.0f;
    out->range.w = 1250000.0f;
    out->range.y = nearPlane;
    const float density = vlsshadowpower;
    out->range.z = farPlane;
    out->sampling.x = 0.01f;
    out->sampling.y = density;
    out->sampling.z = 0.0f;
    out->sampling.w = 0.0f;
    shape = light->shape;
    const float intensity = shape->intensity;
    const LightTriple &source = shape->color;
    ColorChannels &converted = position.channels;
    converted.rgb = source.linear();
    converted.rgb.scale(intensity);
    out->color.set(converted.rgb, converted.alpha);
    out->transform[3].set(converted.rgb, light->alpha);
}

// @f4 0x1428d8870  bsshader/ImageSpaceEffectVLS.cpp:56
extern unsigned char ImageSpaceEffectVLSLight_bNewFrame;

void ImageSpaceEffectVLSLight_SetNewFrame()
{
    ImageSpaceEffectVLSLight_bNewFrame = 1;
}

// @f4 0x1428d8880  bsshader/ImageSpaceEffectVLS.cpp:380
namespace ns_ImageSpaceEffectVLS_ctor {
struct ImageSpaceEffectVLS;

struct ImageSpaceEffectVLS
{
	void** pVtable;
	char pad08[0x38];
	Member40_Object k40;
};

extern void* ImageSpaceEffectVLS_vftable[];
void ImageSpaceEffect_ctor();
void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void*, unsigned int);

ImageSpaceEffectVLS* ImageSpaceEffectVLS_ctor(ImageSpaceEffectVLS* apThis)
{
	ImageSpaceEffect_ctor();
	apThis->pVtable = ImageSpaceEffectVLS_vftable;
	NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&apThis->k40, 3);
	return apThis;
}
}   // namespace ns_ImageSpaceEffectVLS_ctor

// @f4 0x1428d88c0  bsshader/ImageSpaceEffectVLS.cpp:386
namespace ns_ImageSpaceEffectVLS_dtor {
// An object held in an image space effect's array, deleted through its virtual destructor.  src: reasoned
class ImageSpaceEffectParam {
public:
    virtual ~ImageSpaceEffectParam();
};

// NiTArray<ImageSpaceEffectItem*> (Gamebryo array: base, max size, size, used size, grow-by).  src: reasoned (layout)
struct ImageSpaceEffectItemArray {
    void SetAt(uint16_t index, ImageSpaceEffectParam* element)
    {
        if (index >= m_usSize) {
            m_usSize = index + 1;
            if (element) ++m_usESize;
        } else if (element) {
            if (!m_pBase[index]) ++m_usESize;
        } else if (m_pBase[index]) {
            --m_usESize;
        }
        m_pBase[index] = element;
    }

    const void* const* vtable;
    ImageSpaceEffectParam** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// ImageSpaceEffectVLS over its ImageSpaceEffect base.  src: RTTI
struct ImageSpaceEffectVLS_Object {
    const void* const* vtable;
    uint8_t base[0x20];
    ImageSpaceEffectItemArray items;
};

// vtable of ImageSpaceEffectVLS (src: RTTI)
extern const void* const ImageSpaceEffectVLS_vftable[];
// ImageSpaceEffect destructor
void ImageSpaceEffect_dtor(void* effect);

// src: RTTI (ImageSpaceEffectVLS vtable): its destructor
void DestroyImageSpaceEffectVLS(ImageSpaceEffectVLS_Object* effect)
{
    effect->vtable = ImageSpaceEffectVLS_vftable;
    if (ImageSpaceEffectParam* item = effect->items.m_pBase[0]) {
        delete item;
        effect->items.SetAt(0, nullptr);
    }
    ImageSpaceEffect_dtor(effect);
}
}   // namespace ns_ImageSpaceEffectVLS_dtor

// @f4 0x1428d8930  bsshader/ImageSpaceEffectVLS.cpp:474
extern uint8_t ImageSpaceEffectVLS_bEnable;

uint32_t ImageSpaceEffectVLS_IsActive()
{
    return ImageSpaceEffectVLS_bEnable;
}

// @f4 0x1428d8940  bsshader/ImageSpaceEffectVLS.cpp:407
extern uint8_t ImageSpaceEffectVLS_bEnable;

uint32_t ImageSpaceEffectVLS_SetEnabled(uint8_t value)
{
    uint8_t previous = ImageSpaceEffectVLS_bEnable;
    ImageSpaceEffectVLS_bEnable = value;
    return previous;
}

// @f4 0x1428d8cc0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectVLS_dtor(void*, int);

void* ImageSpaceEffectVLS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectVLS_dtor(apArg1, apArg2);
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

// @f4 0x1428d8d20
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceEffectVLSLight_dtor(void*, int);

void* ImageSpaceEffectVLSLight_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceEffectVLSLight_dtor(apArg1, apArg2);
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
