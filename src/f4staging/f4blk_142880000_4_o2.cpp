// src/f4staging/f4blk_142880000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>

// @f4 0x142884090
namespace f4m_142884090 {
class BSShaderMaterial;

class BSFaceCustomizationShader {
public:
    virtual void SetupMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSFaceCustomizationShader::SetupMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_142884090

// @f4 0x1428840a0
namespace f4m_1428840a0 {
class BSShaderMaterial;

class BSFaceCustomizationShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSFaceCustomizationShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace f4m_1428840a0

// @f4 0x1428840b0
namespace f4m_1428840b0 {
struct FaceColor {
  float r, g, b, a;
};
struct FaceLayout {
  unsigned char shaderData[0x58];
  unsigned char offsets[0x18];
};
struct ConstantGroup {
  void *buffer;
  float *data;
  FaceColor &at(unsigned char offset) {
    return *reinterpret_cast<FaceColor *>(data + offset);
  }
};
struct MappedResource {
  void *data;
  unsigned rowPitch, depthPitch;
};
struct DeviceContext;
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceMethods {
  void *baseMethods[7];
  BindBuffers VSSetConstantBuffers;
  void *drawMethods[6];
  long (*Map)(DeviceContext *, void *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*Unmap)(DeviceContext *, void *, unsigned);
  BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
  DeviceMethods *methods;
};
struct FaceBindings {
  unsigned dirty;
  char blendState[0xcc];
  unsigned blendOption;
  char otherBindings[0x630 - 0xd4];
  void *vertex;
  void *otherVertexBuffers[2];
  void *pixel;
};
struct FaceRenderer {
  char deviceData[0xa08];
  void *customizationBuffer;
  char otherResources[0x1b50 - 0xa10];
  void *activeCustomization;
  char contextState[0x18];
  FaceBindings bindings;
};

extern FaceRenderer *DAT_1461ddc68;
extern __declspec(thread) DeviceContext *DAT_146a8cb18;
extern __declspec(thread) FaceRenderer *DAT_146a8cb20;
extern FaceLayout *DAT_146732e10, *DAT_146732e28;
extern FaceColor DAT_146722240, DAT_146722200;
extern void FUN_141d1ebb0();
extern ConstantGroup *FUN_141d099e0(FaceRenderer *, FaceLayout *, unsigned);
extern ConstantGroup *FUN_141d09a70(FaceRenderer *, FaceLayout *, unsigned);

static inline FaceBindings &currentBindings() {
  return DAT_146a8cb20 ? DAT_146a8cb20->bindings : DAT_1461ddc68->bindings;
}

extern float DAT_146732c68, DAT_14384ff30, DAT_14384ff34;
extern void *DAT_146732c70, *DAT_146732c78, *DAT_146732c80, *DAT_146732c88;

static inline void mapConstants(ConstantGroup &group) {
  if (group.buffer) {
    MappedResource mapped;
    DAT_146a8cb18->methods->Map(DAT_146a8cb18, group.buffer, 0, 4, 0, &mapped);
    group.data = static_cast<float *>(mapped.data);
  }
}
static inline void unmapConstants(ConstantGroup &group) {
  if (group.buffer)
    DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, group.buffer, 0);
}

static inline char *mapBuffer(void *buffer) {
  MappedResource mapped;
  DAT_146a8cb18->methods->Map(DAT_146a8cb18, buffer, 0, 4, 0, &mapped);
  return static_cast<char *>(mapped.data);
}
struct BSFaceCustomizationShader {
  void FUN_1428840b0();
};

// src: RTTI BSFaceCustomizationShader, shader geometry override.
void BSFaceCustomizationShader::FUN_1428840b0() {
  FaceLayout *layout = DAT_146732e10;
  FUN_141d1ebb0();
  ConstantGroup &vertex = *FUN_141d099e0(DAT_146a8cb20, layout, 2);
  mapConstants(vertex);
  layout = DAT_146732e28;
  FUN_141d1ebb0();
  ConstantGroup &pixel = *FUN_141d09a70(DAT_146a8cb20, layout, 2);
  mapConstants(pixel);
  unsigned char slot = DAT_146732e10->offsets[17];
  FaceColor &uv = slot != 255 ? vertex.at(slot) : DAT_146722200;
  uv.r = 1;
  uv.g = 1;
  uv.b = 0;
  uv.a = 0;
  slot = DAT_146732e28->offsets[0];
  FaceColor &color = slot != 255 ? pixel.at(slot) : DAT_146722240;
  memcpy(&color.r, &DAT_146732c68, sizeof(float));
  memcpy(&color.g, &DAT_14384ff30, sizeof(float));
  memcpy(&color.b, &DAT_14384ff34, sizeof(float));
  FUN_141d1ebb0();
  unmapConstants(vertex);
  unmapConstants(pixel);
  FUN_141d1ebb0();
  FaceBindings &state = currentBindings();
  if (vertex.buffer != state.vertex) {
    DAT_146a8cb18->methods->VSSetConstantBuffers(DAT_146a8cb18, 2, 1,
                                                 &vertex.buffer);
    state.vertex = vertex.buffer;
  }
  if (pixel.buffer != state.pixel) {
    DAT_146a8cb18->methods->PSSetConstantBuffers(DAT_146a8cb18, 2, 1,
                                                 &pixel.buffer);
    state.pixel = pixel.buffer;
  }
  FUN_141d1ebb0();
  void *&buffer = DAT_146a8cb20->activeCustomization;
  buffer = DAT_146a8cb20->customizationBuffer;
  char *data = mapBuffer(buffer);
  memcpy_s(data, 512, DAT_146732c70, 512);
  memcpy_s(data + 512, 2048, DAT_146732c78, 2048);
  memcpy_s(data + 2560, 512, DAT_146732c80, 512);
  memcpy_s(data + 3072, 2048, DAT_146732c88, 2048);
  FUN_141d1ebb0();
  if (buffer)
    DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, buffer, 0);
  FUN_141d1ebb0();
  DAT_146a8cb18->methods->PSSetConstantBuffers(DAT_146a8cb18, 12, 1, &buffer);
  FaceBindings &endState = currentBindings();
  if (endState.blendOption != 2) {
    endState.dirty |= 16;
    endState.blendOption = 2;
  }
}
}   // namespace f4m_1428840b0

// @f4 0x1428843f0
namespace f4m_1428843f0 {
class BSRenderPass;

class BSFaceCustomizationShader {
public:
    virtual void RestoreGeometry(BSRenderPass* currentPass);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSFaceCustomizationShader::RestoreGeometry(BSRenderPass* currentPass)
{
}
}   // namespace f4m_1428843f0

// @f4 0x142884400
namespace f4m_142884400 {
// Returns zero.
int FUN_142884400() { return 0; }
}   // namespace f4m_142884400

// @f4 0x142884410
namespace f4m_142884410 {
void FUN_1400431d0(void* buffer, uint32_t size, const char* text);

// Writes "BSFaceCustomization" into the buffer.
void FUN_142884410(void* unused1, void* unused2, void* buffer, uint32_t size)
{
    FUN_1400431d0(buffer, size, "BSFaceCustomization");
}
}   // namespace f4m_142884410

// @f4 0x142884430
namespace f4m_142884430 {
// mov eax, 1. // src: reasoned name

int FUN_142884430(void)
{
    return 1;
}
}   // namespace f4m_142884430

// @f4 0x142884440
namespace f4m_142884440 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Allocator DAT_1438cc980;extern void* DAT_143099588[];extern void* DAT_1430995f8[];extern void* DAT_146732c38;struct Ref{virtual void v0();virtual void DeleteThis();long count;};
struct Object{void* vtable;void* field08;void* secondVtable;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;Ref* ref;void FUN_142890d10();Object* FUN_142884440(unsigned);};Object* Object::FUN_142884440(unsigned flags){vtable=DAT_143099588;secondVtable=DAT_1430995f8;DAT_146732c38=0;Ref* p=ref;if(p&&!_InterlockedDecrement(&p->count))p->DeleteThis();FUN_142890d10();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(this,false);}return this;}
}   // namespace f4m_142884440

// @f4 0x1428844e0
namespace f4m_1428844e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void FUN_1428844e0(UnkObject* self, void* value) {
    self->unk18 = value;
}
}   // namespace f4m_1428844e0

// @f4 0x142884610
namespace f4m_142884610 {
extern "C" {
extern unsigned char DAT_143099658[];
extern uint32_t DAT_143848ca0;
extern uint32_t DAT_143848ca4;
extern uint32_t DAT_143848ca8;
extern uint32_t DAT_143848cac;
void FUN_14283ab50(void*);
void* FUN_141b41ca0(void*);
}

class NiTexture
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

private:
    void* m_vtable;
    volatile long m_uiRefCount;
};

extern "C" {
extern NiTexture* DAT_146542000;
extern NiTexture* DAT_146541ff8;
extern NiTexture* DAT_146541fb0;
}

static inline void AssignTexture(NiTexture*& field, NiTexture* const& value)
{
    field = value;
    NiTexture* texture = value;
    if (texture)
        texture->IncRefCount();
    field = texture;
}

struct NiColorA
{
    uint32_t r;
    uint32_t g;
    uint32_t b;
    uint32_t a;
};

struct BSEffectShaderMaterial
{
    void* vtable;
    uint8_t pad08[0x30];
    NiColorA kFalloffData;
    NiColorA kBaseColor;
    NiTexture* spBaseTexture;
    NiTexture* spGrayscaleTexture;
    NiTexture* spEnvMap;
    NiTexture* spEnvMapMask;
    NiTexture* spNormalMap;
    float fSoftFalloffDepth;
    float fBaseColorScale;
    BSFixedString strTextureFilename;
    BSFixedString strGrayscaleTextureFilename;
    BSFixedString strEnvmapFilename;
    BSFixedString strEnvmapMaskFilename;
    BSFixedString strNormalFilename;
    float fEnvmapScale;
    uint8_t ucTextureClampMode;
    uint8_t ucLightingInfluence;
    uint8_t ucEnvmapMinLOD;
    uint8_t padB7;
};

static_assert(sizeof(BSEffectShaderMaterial) == 184, "layout");

extern "C" BSEffectShaderMaterial* FUN_142884610(BSEffectShaderMaterial* apArg1)
{
    FUN_14283ab50(apArg1);
    apArg1->vtable = DAT_143099658;
    *(uint64_t*)&apArg1->kFalloffData = 0;
    *((uint64_t*)&apArg1->kFalloffData + 1) = 0;
    apArg1->kBaseColor.r = DAT_143848ca0;
    apArg1->kBaseColor.g = DAT_143848ca4;
    apArg1->kBaseColor.b = DAT_143848ca8;
    apArg1->kBaseColor.a = DAT_143848cac;
    AssignTexture(apArg1->spBaseTexture, DAT_146542000);
    AssignTexture(apArg1->spGrayscaleTexture, DAT_146541ff8);
    AssignTexture(apArg1->spEnvMap, DAT_146542000);
    AssignTexture(apArg1->spEnvMapMask, DAT_146541fb0);
    AssignTexture(apArg1->spNormalMap, DAT_146541ff8);
    apArg1->fSoftFalloffDepth = 100.0f;
    apArg1->fBaseColorScale = 1.0f;
    FUN_141b41ca0(&apArg1->strTextureFilename);
    FUN_141b41ca0(&apArg1->strGrayscaleTextureFilename);
    FUN_141b41ca0(&apArg1->strEnvmapFilename);
    FUN_141b41ca0(&apArg1->strEnvmapMaskFilename);
    FUN_141b41ca0(&apArg1->strNormalFilename);
    apArg1->fEnvmapScale = 1.0f;
    apArg1->ucTextureClampMode = (uint8_t)3;
    apArg1->ucLightingInfluence = (uint8_t)0xff;
    apArg1->ucEnvmapMinLOD = (uint8_t)0;
    return apArg1;
}
}   // namespace f4m_142884610

// @f4 0x142884770
namespace f4m_142884770 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x50];
    Object2* m58; // +0x58
    Object3* m60; // +0x60
    Object4* m68; // +0x68
    Object6* m70; // +0x70
    Object5* m78; // +0x78
    uint8_t pad80[0x8];
    unsigned char m88; // +0x88
    uint8_t pad89[0x7];
    unsigned char m90; // +0x90
    uint8_t pad91[0x7];
    unsigned char m98; // +0x98
    uint8_t pad99[0x7];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    unsigned char ma8; // +0xa8
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char DAT_143099658[];
void* FUN_141b41e60(void*);
void FUN_14283aba0(void*);

void FUN_142884770(Object* apArg1)
{
    apArg1->m0 = DAT_143099658;
    if (apArg1->m58 != 0)
    {
        Object2* value = apArg1->m58;
        apArg1->m58 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m60 != 0)
    {
        Object3* value3 = apArg1->m60;
        apArg1->m60 = 0;
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    if (apArg1->m68 != 0)
    {
        Object4* value5 = apArg1->m68;
        apArg1->m68 = 0;
        if (_InterlockedDecrement((long*)&value5->m8) == 0)
        {
            value5->vf1();
        }
    }
    if (apArg1->m78 != 0)
    {
        Object5* value7 = apArg1->m78;
        apArg1->m78 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf1();
        }
    }
    FUN_141b41e60(&apArg1->ma8);
    FUN_141b41e60(&apArg1->ma0);
    FUN_141b41e60(&apArg1->m98);
    FUN_141b41e60(&apArg1->m90);
    FUN_141b41e60(&apArg1->m88);
    if (apArg1->m78 != 0)
    {
        Object5* value14 = apArg1->m78;
        if (_InterlockedDecrement((long*)&apArg1->m78->m8) == 0)
        {
            value14->vf1();
        }
    }
    if (apArg1->m70 != 0)
    {
        Object6* value16 = apArg1->m70;
        if (_InterlockedDecrement((long*)&apArg1->m70->m8) == 0)
        {
            value16->vf1();
        }
    }
    if (apArg1->m68 != 0)
    {
        Object4* value18 = apArg1->m68;
        if (_InterlockedDecrement((long*)&apArg1->m68->m8) == 0)
        {
            value18->vf1();
        }
    }
    if (apArg1->m60 != 0)
    {
        Object3* value20 = apArg1->m60;
        if (_InterlockedDecrement((long*)&apArg1->m60->m8) == 0)
        {
            value20->vf1();
        }
    }
    if (apArg1->m58 != 0)
    {
        Object2* value22 = apArg1->m58;
        if (_InterlockedDecrement((long*)&apArg1->m58->m8) == 0)
        {
            value22->vf1();
        }
    }
    FUN_14283aba0(apArg1);
}
}   // namespace f4m_142884770

// @f4 0x1428848c0
namespace f4m_1428848c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);
void FUN_142884610(void*);

void FUN_1428848c0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 184, 0, 0);
    if (result != 0) {
        FUN_142884610(result);
    }
}
}   // namespace f4m_1428848c0

// @f4 0x142884920
namespace f4m_142884920 {
// src: PC_PDB_2019 0x142884920 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_141b41ed0(uint8_t*, uint8_t*);
void FUN_14283ad60(uint8_t*, uint8_t*);

void FUN_142884920(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    uint64_t t6;
    uint64_t t7;
    int32_t r8;
    uint64_t t9;
    uint64_t t10;
    int32_t r11;
    uint64_t t12;
    uint64_t t13;
    int32_t r14;
    FUN_14283ad60(self, a1);
    t0 = *(uint64_t*)(self + 0x58);
    t1 = *(uint64_t*)(a1 + 0x58);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x58) = v0;
        if ((t0 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    t3 = *(uint64_t*)(self + 0x60);
    t4 = *(uint64_t*)(a1 + 0x60);
    if ((t3 != t4)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            v1 = t4;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x60) = v1;
        if ((t3 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
            if ((r5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
            }
        }
    }
    t6 = *(uint64_t*)(self + 0x68);
    t7 = *(uint64_t*)(a1 + 0x68);
    if ((t6 != t7)) {
        if ((t7 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t7 + 0x8));
            v2 = t7;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x68) = v2;
        if ((t6 != (uint64_t)0)) {
            r8 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t6 + 0x8));
            if ((r8 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t6) + 0x8))();
            }
        }
    }
    t9 = *(uint64_t*)(self + 0x70);
    t10 = *(uint64_t*)(a1 + 0x70);
    if ((t9 != t10)) {
        if ((t10 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t10 + 0x8));
            v3 = t10;
        } else {
            v3 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x70) = v3;
        if ((t9 != (uint64_t)0)) {
            r11 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t9 + 0x8));
            if ((r11 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t9) + 0x8))();
            }
        }
    }
    t12 = *(uint64_t*)(self + 0x78);
    t13 = *(uint64_t*)(a1 + 0x78);
    if ((t12 != t13)) {
        if ((t13 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t13 + 0x8));
            v4 = t13;
        } else {
            v4 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x78) = v4;
        if ((t12 != (uint64_t)0)) {
            r14 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t12 + 0x8));
            if ((r14 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t12) + 0x8))();
            }
        }
    }
    *(uint32_t*)(self + 0x38) = *(uint32_t*)(a1 + 0x38);
    *(uint32_t*)(self + 0x3c) = *(uint32_t*)(a1 + 0x3c);
    *(uint32_t*)(self + 0x40) = *(uint32_t*)(a1 + 0x40);
    *(uint32_t*)(self + 0x44) = *(uint32_t*)(a1 + 0x44);
    *(uint32_t*)(self + 0x80) = *(uint32_t*)(a1 + 0x80);
    *(uint32_t*)(self + 0x48) = *(uint32_t*)(a1 + 0x48);
    *(uint32_t*)(self + 0x4c) = *(uint32_t*)(a1 + 0x4c);
    *(uint32_t*)(self + 0x50) = *(uint32_t*)(a1 + 0x50);
    *(uint32_t*)(self + 0x54) = *(uint32_t*)(a1 + 0x54);
    *(uint32_t*)(self + 0x84) = *(uint32_t*)(a1 + 0x84);
    FUN_141b41ed0((self + 0x88), (a1 + 0x88));
    FUN_141b41ed0((self + 0x90), (a1 + 0x90));
    FUN_141b41ed0((self + 0x98), (a1 + 0x98));
    FUN_141b41ed0((self + 0xa8), (a1 + 0xa8));
    FUN_141b41ed0((self + 0xa0), (a1 + 0xa0));
    *(uint8_t*)(self + 0xb4) = (uint8_t)*(uint8_t*)(a1 + 0xb4);
    *(uint8_t*)(self + 0xb5) = (uint8_t)*(uint8_t*)(a1 + 0xb5);
    *(uint8_t*)(self + 0xb6) = (uint8_t)*(uint8_t*)(a1 + 0xb6);
    *(uint32_t*)(self + 0xb0) = *(uint32_t*)(a1 + 0xb0);
}
}   // namespace f4m_142884920

// @f4 0x142884b10
namespace f4m_142884b10 {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    float m38;
    float m3c;
    float m40;
    float m44;
    float m48;
    float m4c;
    float m50;
    float m54;
    uint8_t pad58[0x28];
    float m80;
    float m84;
    unsigned char m88;
    uint8_t pad89[0x7];
    unsigned char m90;
    uint8_t pad91[0x7];
    unsigned char m98;
    uint8_t pad99[0x7];
    unsigned char ma0;
    uint8_t pada1[0x7];
    unsigned char ma8;
    uint8_t pada9[0x7];
    float mb0;
    unsigned char mb4;
    unsigned char mb5;
    unsigned char mb6;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    unsigned char m2c;
    unsigned char m2d;
    unsigned char m2e;
    unsigned char m2f;
};

void FUN_141b10470(void*, const char*, int, int);
void FUN_141b10740(void*, void*, int, int);
const char* FUN_141b41fe0(void*);
uint32_t FUN_14283ad90(void*);

uint32_t FUN_142884b10(Object* apArg1, uint32_t apArg2, bool apArg3)
{
    uint32_t crc;
    StackObj20 data;
    crc = FUN_14283ad90(apArg1);
    const char* text = FUN_141b41fe0(&apArg1->m88);
    FUN_141b10470(&crc, text, 2, crc);
    text = FUN_141b41fe0(&apArg1->m90);
    FUN_141b10470(&crc, text, 2, crc);
    text = FUN_141b41fe0(&apArg1->m98);
    FUN_141b10470(&crc, text, 2, crc);
    text = FUN_141b41fe0(&apArg1->ma8);
    FUN_141b10470(&crc, text, 2, crc);
    text = FUN_141b41fe0(&apArg1->ma0);
    FUN_141b10470(&crc, text, 2, crc);
    uint8_t b4 = apArg1->mb4;
    float f3c = apArg1->m3c;
    data.m0 = apArg1->m38;
    float f40 = apArg1->m40;
    data.m4 = f3c;
    data.m2c = b4;
    uint8_t b5 = apArg1->mb5;
    float f44 = apArg1->m44;
    data.m8 = f40;
    float f80 = apArg1->m80;
    data.m2d = b5;
    uint8_t b6 = apArg1->mb6;
    data.m10 = f80;
    float f48 = apArg1->m48;
    data.mc = f44;
    data.m2f = 0;
    data.m2e = b6;
    float f4c = apArg1->m4c;
    data.m14 = f48;
    float f50 = apArg1->m50;
    data.m18 = f4c;
    float f54 = apArg1->m54;
    data.m1c = f50;
    float f84 = apArg1->m84;
    data.m20 = f54;
    float fb0 = apArg1->mb0;
    data.m24 = f84;
    data.m28 = fb0;
    uint32_t result;
    FUN_141b10740(&result, &data, 0x30, crc);
    return result;
}
}   // namespace f4m_142884b10

// @f4 0x142884ca0
namespace f4m_142884ca0 {
extern void* DAT_146732ca0;

void* FUN_142884ca0()
{
    return DAT_146732ca0;
}
}   // namespace f4m_142884ca0

// @f4 0x142884cb0
namespace f4m_142884cb0 {
class BSEffectShaderMaterial;

unsigned int FUN_142884cb0(const BSEffectShaderMaterial*)
{
    return 1u;
}
}   // namespace f4m_142884cb0

// @f4 0x142884fd0
namespace f4m_142884fd0 {
extern void* DAT_146732ca0;
extern void* DAT_1459d96a0;
struct Description_142884fd0 {
    char data[0xb8];
};
void FUN_142884610(Description_142884fd0* description);
void FUN_142884770(Description_142884fd0* description);
void* FUN_14285fb00(void* factory, Description_142884fd0* description, void* a, void* b);

// Creates the object at 0x146732ca0 once, from a description built by FUN_142884610.
void FUN_142884fd0()
{
    if (!DAT_146732ca0) {
        Description_142884fd0 description;
        FUN_142884610(&description);
        DAT_146732ca0 = FUN_14285fb00(DAT_1459d96a0, &description, 0, 0);
        FUN_142884770(&description);
    }
}
}   // namespace f4m_142884fd0
