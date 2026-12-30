// Functions of bsshader/BSInstanceGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "BSTArray.h"
#include <string.h>
#include "NiTransform.h"
#include "NiPoint2.h"
#include <emmintrin.h>
#include <intrin.h>
#include <new>
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "shared/NiColor.h"
#include "MemoryManager.h"
#include "types/BSLightingShaderMaterialBase.h"
#include "types/NiNode.h"
#include "types/BSShaderProperty.h"

// @f4 0x1428a1180  bsshader/BSInstanceGroup.cpp:32
namespace ns_BSInstanceGroup_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

class BSInstanceGroupBase_BSGeometry_ctor
{
public:
    BSInstanceGroupBase_BSGeometry_ctor() throw();
    virtual ~BSInstanceGroupBase_BSGeometry_ctor();

    char pad08[0x158 - 0x8];
};

// src: RTTI (class name)
class BSInstanceGroup : public BSInstanceGroupBase_BSGeometry_ctor
{
public:
    BSInstanceGroup();
    virtual ~BSInstanceGroup();

    uint8_t state;                      // 0x158
    char pad159[0x160 - 0x159];
    LocalBSTArray<void*> parts;    // 0x160
    uint8_t flag;                       // 0x178
    char pad179[0x180 - 0x179];
    char slots[0x5460];                 // 0x180
    uint32_t counter;                   // 0x55e0
};

BSInstanceGroup::BSInstanceGroup()
{
    flag = 0;
    counter = 0;
    state = 0xe;
    memset(slots, 0, sizeof(slots));
}
}   // namespace ns_BSInstanceGroup_ctor

// @f4 0x1428a1200  bsshader/BSInstanceGroup.cpp:38
namespace ns_BSInstanceGroup_CullInstances_BSCullingProcess {
extern "C" float powf(float, float);

struct BSLightingShaderProperty {
    char shadeProperty[0x30];
    unsigned __int64 ulFlags;
    char shaderData[0x58 - 0x38];
    BSLightingShaderMaterialBase *pMaterial;
    char lightingData[0xb8 - 0x60];
    NiColor *pEmitColor;
    char emittanceSource[8];
    float fEmitColorScale;
    NiColor GetEmittanceColor() const {
        NiColor result(*pEmitColor);
        return result;
    }
};
struct NiAlphaProperty {
    char property[0x28];
    unsigned short m_uFlags;
    unsigned char m_ucAlphaTestRef;
    bool alphaTest() const { return ((m_uFlags >> 9) & 1) != 0; }
};
extern __m128 DirectX_g_XMMask3;
extern __m128i DirectX_g_XMIdentityR3;
extern unsigned BSShaderManager_St_uiTextureTransformCurrentBuffer;

struct ShaderMatrix {
    __m128 row[4];
    void store(ShaderMatrix &dest) const {
        dest.row[0] = row[0];
        dest.row[1] = row[1];
        dest.row[2] = row[2];
        dest.row[3] = row[3];
    }
    ShaderMatrix transpose() const {
        ShaderMatrix result;
        __m128 a = _mm_shuffle_ps(row[0], row[1], 0x44);
        __m128 b = _mm_shuffle_ps(row[0], row[1], 0xee);
        __m128 c = _mm_shuffle_ps(row[2], row[3], 0x44);
        __m128 d = _mm_shuffle_ps(row[2], row[3], 0xee);
        result.row[0] = _mm_shuffle_ps(a, c, 0x88);
        result.row[1] = _mm_shuffle_ps(a, c, 0xdd);
        result.row[2] = _mm_shuffle_ps(b, d, 0x88);
        result.row[3] = _mm_shuffle_ps(b, d, 0xdd);
        return result;
    }
};
static inline ShaderMatrix matrix(const NiTransform &transform) {
    __m128 position = *reinterpret_cast<const __m128 *>(&transform.m_Translate);
    ShaderMatrix result;
    __m128 s = _mm_shuffle_ps(position, position, 255);
    __m128 translation = _mm_and_ps(position, DirectX_g_XMMask3);
    result.row[3] = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(translation), DirectX_g_XMIdentityR3));
    result.row[0] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[0].m_pt), s);
    result.row[1] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[1].m_pt), s);
    result.row[2] = _mm_mul_ps(_mm_load_ps(transform.m_Rotate.m_pEntry[2].m_pt), s);
    return result;
}
struct BSGeometry {
    char sceneData[0x70];
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    char geometryState[0x30];
    NiAlphaProperty *alpha;
    BSLightingShaderProperty *shader;
    char renderingState[0x20];
};
class BSCullingProcess {
  public:
    struct Methods {
        void *baseMethods[31];
        bool (*TestBound)(BSCullingProcess *, const NiBound &);
    } *methods;
};
struct NiColorA {
    float r, g, b, a;
    NiColorA(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}
    static NiColorA linear(const NiColorA &source) {
        NiColorA c(powf(source.r, 2.2f), powf(source.g, 2.2f), powf(source.b, 2.2f), source.a);
        return c;
    }
};
class BSInstanceGroup : public BSGeometry {
  public:
    struct GeometryArray : BSTArrayHeapAllocator, BSTArrayBase {
    } kGeomArray;
    bool bLandscape;
    __declspec(align(16)) float kInstanceDataArray[5400];
    unsigned uiVisibleCount;
    bool CullInstances(BSCullingProcess &arCuller);
};

// src: PC_PDB_2019 0x1428a1200
bool BSInstanceGroup::CullInstances(BSCullingProcess &arCuller) {
    uiVisibleCount = 0;
    for (unsigned i = 0; i < kGeomArray.size; ++i) {
        BSGeometry *geom = static_cast<BSGeometry **>(kGeomArray.data)[i];
        if (!geom || !arCuller.methods->TestBound(&arCuller, geom->m_kWorldBound))
            continue;
        // Each instance keeps three rows per transform. The next field replaces the fourth.
        {
            ShaderMatrix source = matrix(geom->m_kWorld);
            ShaderMatrix &output =
                *reinterpret_cast<ShaderMatrix *>(&kInstanceDataArray[uiVisibleCount * 36]);
            ShaderMatrix result = source.transpose();
            result.store(output);
        }
        {
            ShaderMatrix source = matrix(geom->m_kPreviousWorld);
            ShaderMatrix &output =
                *reinterpret_cast<ShaderMatrix *>(&kInstanceDataArray[uiVisibleCount * 36 + 12]);
            ShaderMatrix result = source.transpose();
            result.store(output);
        }
        BSLightingShaderProperty *shader = geom->shader;
        BSLightingShaderMaterialBase *material = shader->pMaterial;
        float *uv = &kInstanceDataArray[uiVisibleCount * 36 + 24];
        uv[0] = material->kTexCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
        uv[1] = material->kTexCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
        uv[2] = material->kTexCoordScale[BSShaderManager_St_uiTextureTransformCurrentBuffer].x;
        uv[3] = material->kTexCoordScale[BSShaderManager_St_uiTextureTransformCurrentBuffer].y;
        float *surface = &kInstanceDataArray[uiVisibleCount * 36 + 28];
        surface[2] = material->fBackLightPower;
        surface[3] = material->fSubSurfaceLightRolloff;
        surface[0] = material->fSmoothness;
        surface[1] = ((shader->ulFlags & 1) > 0) ? material->fSpecularColorScale : 0.f;
        float *color = &kInstanceDataArray[uiVisibleCount * 36 + 32];
        color[0] = shader->GetEmittanceColor().r * shader->fEmitColorScale;
        color[1] = shader->GetEmittanceColor().g * shader->fEmitColorScale;
        color[2] = shader->GetEmittanceColor().b * shader->fEmitColorScale;
        color[3] = 1.f;
        NiColorA &emittance = *reinterpret_cast<NiColorA *>(color);
        emittance = NiColorA::linear(emittance);
        NiAlphaProperty *alpha = geom->alpha;
        if (alpha && alpha->alphaTest()) {
            color[3] = alpha->m_ucAlphaTestRef * (1.f / 255.f) + 0.0039215293f;
            if (alpha->m_ucAlphaTestRef == 4)
                color[3] += 1.f / 255.f;
        }
        ++uiVisibleCount;
    }
    return uiVisibleCount > 0;
}
}   // namespace ns_BSInstanceGroup_CullInstances_BSCullingProcess

// @f4 0x1428a1b20  bsshader/BSInstanceGroup.cpp:242
struct vc0 {
    virtual void s0();
    virtual void s1();
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[];
extern unsigned char BSTScatterTableKernel_deadbeef_NiObject_bool_256[];
extern unsigned char NiPoint3_UNIT_ALL[];
extern unsigned char NiPoint3_UNIT_ALL_y[];
extern unsigned char NiPoint3_UNIT_ALL_z[];
extern unsigned char NiObjectNET_ms_cAppendCharacter[];
extern unsigned char NiObjectNET_ms_eCopyType[];
extern "C" __int64 BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(__int64);
extern "C" void BSTScatterTableBase_dtor_NiObject_bool_256(__int64);
extern "C" int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
extern "C" __int64 NiObject_Clone_NiCloningProcess(void*, void*);

__int64 BSInstanceGroup_Add(__int64 self, __int64 apGeom)
{
    struct { __int64 q[17]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    unsigned int v1011;
    unsigned int addUninitialized;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    float v1029;
    float v1030;
    __int64 v1031;
    __int64 v1032;
    float v1033;
    __int64 v1034;
    unsigned int v1035;
    unsigned int v1036;
    __int64 v1037;
    __int64 v1038;
    __int64 niCloningProcess;
    __int64 v1052;
    __int64 v1053;
    __int64 v1067;
    __int64 v1081;
    __int64 v1094;
    __int64 v1095;
    __int64 v1096;
    __int64 v_l8;
    __int64 t6;
    __int64 t13;
    int t15;
    __int64 t17;
    int t19;
    __int64 v_w_rsp;
    v1004 = (__int64)((__int64)(self) + (__int64)352);
    v1005 = (__int64)((__int64)(apGeom));
    v1006 = (__int64)((__int64)(self));
    v1007 = (unsigned int)(*(int*)((char*)(v1004) + 8));
    v1008 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    v1009 = (__int64)((__int64)&lframe);
    v1010 = (__int64)(v1004 + (__int64)16);
    v1011 = (unsigned int)((int)8);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1008);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1004);
    addUninitialized = (int)BSTArrayBase_AddUninitialized((__int64)(v1010), (__int64)(v1009), (int)((int)(v1007)), (int)((int)(v1011)));
    if (addUninitialized != (unsigned int)(-1)) {
        v1025 = (unsigned int)(addUninitialized);
        v1026 = (__int64)(*(__int64*)((char*)(v1004)));
        t6 = (__int64)(v1025 << (int)3);
        v1027 = (__int64)(v1026 + t6);
        if (v1027 != (__int64)0) {
            *(__int64*)((char*)(v1027)) = (__int64)(v1005);
        }
    }
    v1028 = (__int64)((__int64)34359738368);
    *(__int64*)((char*)(v1005) + 264) |= v1028;
    if ((__int64)*(__int64*)((char*)(v1006) + 312) == (__int64)0) {
        v1029 = (float)((float)(*(float*)NiPoint3_UNIT_ALL));
        v1030 = (float)((float)(*(float*)NiPoint3_UNIT_ALL_y));
        v1031 = (unsigned int)((unsigned int)0);
        v1032 = (__int64)((__int64)BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256);
        *(__int64*)((char*)((__int64)&lframe) + 28) = (__int64)(v1031);
        *(int*)((char*)((__int64)&lframe) + 36) = (int)((unsigned int)(v1031));
        *(float*)((char*)((__int64)&lframe) + 120) = (float)(v1029);
        v1033 = (float)((float)(*(float*)NiPoint3_UNIT_ALL_z));
        *(float*)((char*)((__int64)&lframe) + 124) = (float)(v1030);
        *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1032);
        v1034 = (__int64)((__int64)BSTScatterTableKernel_deadbeef_NiObject_bool_256);
        *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1031);
        *(float*)((char*)((__int64)&lframe) + 128) = (float)(v1033);
        *(__int64*)((char*)((__int64)&lframe) + 88) = (__int64)(v1034);
        v1035 = (unsigned int)((int)(*(int*)NiObjectNET_ms_eCopyType));
        *(__int64*)((char*)((__int64)&lframe) + 76) = (__int64)(v1031);
        *(int*)((char*)((__int64)&lframe) + 112) = (int)(v1035);
        v1036 = (unsigned int)((unsigned char)(*(unsigned char*)NiObjectNET_ms_cAppendCharacter));
        *(int*)((char*)((__int64)&lframe) + 84) = (int)((unsigned int)(v1031));
        *(__int64*)((char*)((__int64)&lframe) + 104) = (__int64)(v1031);
        v1037 = (__int64)(*(__int64*)((char*)(v1005) + 312));
        v1038 = (__int64)((__int64)&lframe + (__int64)16);
        *(unsigned char*)((char*)((__int64)&lframe) + 116) = (unsigned char)((unsigned char)(v1036));
        niCloningProcess = (__int64)NiObject_Clone_NiCloningProcess((void*)v1037, (void*)v1038);
        v1052 = (__int64)(*(__int64*)((char*)(v1006) + 312));
        if (v1052 != niCloningProcess) {
            if (niCloningProcess != (__int64)0) {
                t13 = (__int64)((__int64)&*(int*)((char*)(niCloningProcess) + 8));
                t15 = (int)_InterlockedIncrement((long*)(t13));
            }
            *(__int64*)((char*)(v1006) + 312) = (__int64)(niCloningProcess);
            if (v1052 != (__int64)0) {
                t17 = (__int64)((__int64)&*(int*)((char*)(v1052) + 8));
                t19 = (int)_InterlockedDecrement((long*)(t17));
                if (t19 == (int)0) {
                    v1053 = (__int64)(*(__int64*)((char*)(v1052)));
                    ((vc0*)(v1052))->s1();
                }
            }
        }
        v1067 = (__int64)((__int64)&lframe + (__int64)72);
        BSTScatterTableBase_dtor_NiObject_bool_256((__int64)(v1067));
        v1081 = (__int64)((__int64)&lframe + (__int64)24);
        v1028 = (__int64)BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256((__int64)(v1081));
    }
    v1094 = (__int64)((__int64)&v_l8);
    v1095 = (__int64)(*(__int64*)((char*)(v1094) + 24));
    v1096 = (__int64)(*(__int64*)((char*)(v1094) + 32));
    v_w_rsp = (__int64)(v1094);
    return (__int64)(v1028);
}

// @f4 0x1428a1ca0  bsshader/BSInstanceGroup.cpp:255
namespace ns_BSInstanceGroup_Remove {
class BSGeometry;
extern "C" void BSTArrayBase_MoveItems(void* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct BSInstanceGroup {
    uint8_t unk00[0x160];
    void** kGeomArray_pBuffer;
    uint8_t unk168[8];
    uint32_t kGeomArray_iSize;
};

extern "C" void BSInstanceGroup_Remove(BSInstanceGroup* self, BSGeometry* apGeom)
{
    uint32_t* pSize = &self->kGeomArray_iSize;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    uint32_t count = *pSize;
    if (count == 0) {
        return;
    }
    uint64_t off = 0;
    do {
        if (idx != 0xFFFFFFFF) {
            break;
        }
        if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->kGeomArray_pBuffer) + off) == apGeom) {
            idx = i;
        }
        ++i;
        off += 8;
    } while (i < count);
    if (idx == 0xFFFFFFFF) {
        return;
    }
    void** data = self->kGeomArray_pBuffer;
    uint32_t n = 1;
    uint32_t avail = count - idx - 1;
    if (avail < n) {
        n = avail;
    }
    uint32_t srcIndex = count - n;
    BSTArrayBase_MoveItems(pSize, data, idx, srcIndex, n, 8);
    --*pSize;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(apGeom) + 0x108) &= 0xfffffff7ffffffffULL;
}
}   // namespace ns_BSInstanceGroup_Remove

// @f4 0x1428a1d50  bsshader/BSInstanceGroup.cpp:265
namespace ns_BSInstanceGroup_RemoveAll {
extern "C" void BSTArrayHeapAllocator_Deallocate(void* block);

struct BSInstanceGeomArray
{
    void** data;
    uint8_t pad08[8];
    uint32_t count;
};

class BSGeometry
{
public:
    uint8_t pad00[0x108];
    uint64_t flags;
};

class BSInstanceGroup
{
public:
    uint8_t pad00[0x160];
    BSInstanceGeomArray kGeomArray;
public:
    void RemoveAll();
};

// src: PC_PDB_2019 0x1428a1d50
void BSInstanceGroup::RemoveAll()
{
    uint32_t index = 0;
    if (index < kGeomArray.count)
    {
        const uint64_t mask = 0xfffffff7ffffffffULL;
        do
        {
            BSGeometry* geom = (BSGeometry*)kGeomArray.data[index];
            if (geom)
                geom->flags &= mask;
            ++index;
        } while (index < kGeomArray.count);
    }
    BSInstanceGeomArray* array = &kGeomArray;
    if (array->data)
    {
        BSTArrayHeapAllocator_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace ns_BSInstanceGroup_RemoveAll

// @f4 0x1428a1dc0  bsshader/BSInstanceGroup.cpp:278
namespace ns_BSInstanceGroup_GetRenderPasses {
class BSShaderAccumulator;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  void restore() const { etMemContextS = previous; }
};
struct BSInstanceGroup;
struct BSRenderPass;
struct BSInstanceGroupPass {
  BSInstanceGroup *group;
  BSRenderPass *pass;
  unsigned count, type;
  char bufferHeader[8];
  __declspec(align(16)) float transforms[5400];
  BSInstanceGroupPass(BSInstanceGroup *g, unsigned t)
      : group(g), pass(0), count(0), type(t) {
    memset(transforms, 0, sizeof(transforms));
  }
  static void *operator new(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
  }
};
struct BSGeometry {
  char objectHeader[0x28];
  NiNode* extraData;
  char sceneData[0x108];
  void *renderData;
};
struct BSShader {
  char shaderHeader[24];
  int type;
};
struct BSRenderPass {
  void *owner;
  BSShader *shader;
  void *renderData;
  BSGeometry *geometry;
  BSInstanceGroupPass *instance;
  char passState[0x10];
  BSRenderPass *next;
  char sortState[8];
  unsigned flags;
};
struct RenderPassArray {
  BSRenderPass *head;
};
struct RenderProperty;
struct ShaderMethods {
  void *propertyMethods[43];
  RenderPassArray *(*normal)(RenderProperty *, BSGeometry *, unsigned, void *);
  RenderPassArray *(*special)(RenderProperty *, BSGeometry *, unsigned, void *);
};
struct RenderProperty {
  const ShaderMethods *methods;
};
struct BSInstanceGroup {
  char objectData[0x138];
  RenderProperty *property;
  char groupData[0x20];
  BSGeometry **geometries;
  char geometryState[16];
  bool filter;
  __declspec(align(16)) float transforms[5400];
  unsigned count;
    RenderPassArray * GetRenderPasses(unsigned technique, BSShaderAccumulator* context);
};
// src: instance transform copy and shader pass selection.
RenderPassArray *BSInstanceGroup::GetRenderPasses(unsigned auiRenderMode,
                        BSShaderAccumulator* apAccumulator) {
  MemoryContext memory(30);
  RenderPassArray *result = 0;
  if (count > 0) {
    if (filter) {
      unsigned i = 1;
      while (!geometries[0] || !geometries[0]->extraData)
        geometries[1] = geometries[i++];
    }
    BSGeometry *selected = geometries[0];
    if (auiRenderMode >= 13 && auiRenderMode <= 17)
      result = property->methods->special(property, selected,
                                                 auiRenderMode, apAccumulator);
    else
      result = property->methods->normal(property, selected,
                                                auiRenderMode, apAccumulator);
    if (result) {
      for (BSRenderPass *p = result->head; p; p = p->next) {
        int type = p->shader->type;
        unsigned flags = 0;
        switch (type) {
        case 1:
          flags = 0x800000;
          break;
        case 4:
          flags = 0x8000000;
          break;
        }
        p->flags |= flags;
        p->geometry = geometries[0];
        if (!p->instance) {
          p->instance = new BSInstanceGroupPass(this, type);
          p->instance->pass = p;
        }
        p->instance->count = count;
        p->renderData = geometries[0]->renderData;
        p->owner = 0;
        memcpy_s(p->instance->transforms, sizeof(p->instance->transforms),
                 transforms, sizeof(float) * (count * 36));
      }
    }
  }
  memory.restore();
  return result;
}
}   // namespace ns_BSInstanceGroup_GetRenderPasses

// @f4 0x1428a2020  bsshader/BSInstanceGroup.cpp:347
struct Payload;

void BSRenderPass_dtor(Payload* payload);
void BSRenderPass_operator_delete(void* memory, size_t size);

// Owner of a 0x58-byte payload at 0x08.
struct PayloadOwner
{
    void* current;
    Payload* payload;  // 0x08
};

// Destroys and frees the payload, then clears the current pointer.
void BSInstanceGroupPass_dtor(PayloadOwner* owner)
{
    Payload* payload = owner->payload;
    if (payload) {
        BSRenderPass_dtor(payload);
        BSRenderPass_operator_delete(payload, 0x58);
    }
    owner->current = 0;
}

// @f4 0x1428a2080  bsshader/BSInstanceGroup.cpp:353
namespace ns_BSInstanceGroupPass_Render_BSShaderAccumulator {
extern "C" void BSGraphics_Renderer_SetInstanceTransformConstants(void* a, void* b, uint32_t c);
extern "C" void BSBatchRenderer_RenderPassInstanceGroup(void* a, uint32_t b);
extern "C" char BSGraphics_gRenderer;

class BSRenderPass;
struct BSInstanceGroupPass {
    uint8_t unk00[0x8];
    BSRenderPass* pRenderPass;
    uint32_t uiVisibleCount;
    uint8_t unk14[0xc];
    uint8_t data20[1];
};

extern "C" void BSInstanceGroupPass_Render_BSShaderAccumulator(BSInstanceGroupPass* self, uint32_t apAccumulator, uint32_t aeAccumHint)
{
    void* p = self->pRenderPass;
    if (p == nullptr) {
        return;
    }
    if (*(reinterpret_cast<uint8_t*>(p) + 0x4c) != aeAccumHint) {
        return;
    }
    uint32_t count = self->uiVisibleCount;
    if (count == 0) {
        return;
    }
    BSGraphics_Renderer_SetInstanceTransformConstants(&BSGraphics_gRenderer, self->data20, count * 0x90);
    BSBatchRenderer_RenderPassInstanceGroup(self->pRenderPass, self->uiVisibleCount);
}
}   // namespace ns_BSInstanceGroupPass_Render_BSShaderAccumulator

// @f4 0x1428a20e0  bsshader/BSInstanceGroup.cpp:379
namespace ns_BSInstanceGroupPass_Render {
extern "C" void BSGraphics_Renderer_SetInstanceTransformConstants(void* self, void* src, uint32_t size);
extern "C" void BSBatchRenderer_RenderPassInstanceGroup(void* data, uint32_t count);
extern "C" void* BSGraphics_gRenderer;

class BSRenderPass;
struct BSInstanceGroupPass {
    uint64_t pGroup;
    BSRenderPass* pRenderPass;
    uint32_t uiVisibleCount;
    uint32_t iShader;
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" void BSInstanceGroupPass_Render(BSInstanceGroupPass* self)
{
    if (self->pRenderPass != nullptr && self->uiVisibleCount != 0) {
        uint32_t size = self->uiVisibleCount * 0x90;
        BSGraphics_Renderer_SetInstanceTransformConstants(&BSGraphics_gRenderer, &self->unk20, size);
        BSBatchRenderer_RenderPassInstanceGroup(self->pRenderPass, self->uiVisibleCount);
    }
}
}   // namespace ns_BSInstanceGroupPass_Render

// @f4 0x1428a2140  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSInstanceGroup_lambda_ebe87d63_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSInstanceGroup_lambda_ebe87d63_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSInstanceGroup_lambda_ebe87d63_operator_call

// @f4 0x1428a21d0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSInstanceGroup_lambda_acb57a91_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x1428a21f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSInstanceGroup_lambda_acb57a91_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSInstanceGroup_lambda_acb57a91_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSInstanceGroup_lambda_acb57a91_helper_func_cdecl

// @f4 0x1428a2220  bscore/bstarrayalg.h:197
namespace ns_Find_BSGeometry_ArrayEqualFunctor {
struct BSGeometry;  // BSGeometry

// BSTArray<BSGeometry*, BSTArrayHeapAllocator>
struct BSGeometryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSGeometry*, BSGeometry*>: tells whether two items are the same.
struct BSGeometryEqualFunctor {
    bool operator()(const BSGeometry* a, const BSGeometry* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find(BSGeometryPtrArray& arArray, BSGeometry*& arValue, uint32_t aiStartIndex, BSGeometryEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSGeometry**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSGeometry_ArrayEqualFunctor

// @f4 0x1428a2270  bscore/bstarrayalg.h:220
namespace ns_Find_BSGeometry_BSTArrayHeapAllocator_BSGeometry {
struct BSGeometry;  // BSGeometry

// BSTArray<BSGeometry*, BSTArrayHeapAllocator>
struct BSGeometryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSGeometryPtrArray& arArray, BSGeometry*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSGeometry**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSGeometry_BSTArrayHeapAllocator_BSGeometry

// @f4 0x1428a22c0  bsshader/BSInstanceGroup.h:70
struct Object {
    void* owner;      // 00
    void* pointer;    // 08
    uint32_t count;   // 10
    uint32_t kind;    // 14
    char pad18[8];
    char data[0x5460];  // 20
};

// Constructs the object for owner and kind, clearing its 0x5460-byte data block.
Object* BSInstanceGroupPass_ctor(Object* object, void* owner, uint32_t kind)
{
    object->owner = owner;
    object->kind = kind;
    object->pointer = 0;
    object->count = 0;
    memset(object->data, 0, sizeof(object->data));
    return object;
}

// @f4 0x1428a2300  bsshader/BSInstanceGroup.h:36
namespace ns_BSInstanceGroup_dtor {
// The instance group's element array: the heap allocator first, the element count
// behind it.  src: reasoned name
struct InstanceArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// A group of instances drawn with one transform.  src: RTTI (??_7BSInstanceGroup@@6B@)
struct BSInstanceGroup
{
    void* vtable;                   // 0x000
    unsigned char unknown08[0x158]; // 0x008
    InstanceArray array;            // 0x160

    ~BSInstanceGroup();
};

extern "C" unsigned char BSInstanceGroup_vftable[];  // src: RTTI - BSInstanceGroup vtable
extern "C" void BSInstanceGroup_RemoveAll(void* object);
extern "C" void BSTArrayBase_dtor(void* base);
extern "C" void BSTArrayHeapAllocator_dtor(void* allocator);
extern "C" void BSGeometry_dtor(void* object);

// Destroys the group: restores the vtable, tears down the element array and then
// the base object.
// src: RTTI (??_7BSInstanceGroup@@6B@)
BSInstanceGroup::~BSInstanceGroup()
{
    InstanceArray* array = &this->array;
    this->vtable = BSInstanceGroup_vftable;
    BSInstanceGroup_RemoveAll(this);

    if (array->allocator.data != 0)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
    BSGeometry_dtor(this);
}
}   // namespace ns_BSInstanceGroup_dtor

// @f4 0x1428a23a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSInstanceGroup_dtor(void*, int);

void* BSInstanceGroup_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSInstanceGroup_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}

// @f4 0x1428a2400  bsshader/BSInstanceGroup.h:31
namespace ns_BSInstanceGroup_GetRTTI {
class NiRTTI;
class BSInstanceGroup;
extern const NiRTTI BSInstanceGroup_ms_RTTI;

// src: RTTI identifies the receiver of BSInstanceGroup_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSInstanceGroup_GetRTTI(const BSInstanceGroup*)
{
    return &BSInstanceGroup_ms_RTTI;
}
}   // namespace ns_BSInstanceGroup_GetRTTI

// @f4 0x1428a2410  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSGeometry_BSTArrayHeapAllocator_MoveItems {
struct BSGeometry;  // BSGeometry

// BSTArray<BSGeometry*, BSTArrayHeapAllocator>
struct BSGeometryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSGeometryPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSGeometry*));
}
}   // namespace ns_BSTArray_BSGeometry_BSTArrayHeapAllocator_MoveItems

// @f4 0x1428a2440  bscore/BSTArray.inl:1146
void BSTArray_BSGeometry_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x142b4f640  bsshader/BSInstanceGroup.cpp:29
namespace ns_init_BSInstanceGroup_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSInstanceGroup_ms_RTTI;
extern TypeInfo BSGeometry_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSInstanceGroup type by name.  src: STRING "BSInstanceGroup"
void init_BSInstanceGroup_ms_RTTI()
{
    NiRTTI_ctor(&BSInstanceGroup_ms_RTTI, "BSInstanceGroup", &BSGeometry_ms_RTTI);
}
}   // namespace ns_init_BSInstanceGroup_ms_RTTI
