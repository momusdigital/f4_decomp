// Functions of bsshader/shaders/BSDFLightShader in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "NiTransform.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "shared/HandleOwner.h"
#include "shared/NiColorA.h"
#include "shared/BSShader.h"
#include "shared/NiColor.h"
#include "shared/RenderTargetManager.h"
#include "types/BSShaderMaterial.h"
#include "types/BSDFLightShader.h"
#include "enums/BSGraphics.h"
#include "types/BSLight.h"

// @f4 0x1428c0130  bsshader/shaders/BSDFLightShader.cpp:71
namespace ns_BSDFLightShader_ctor {
struct NiObject {
  virtual ~NiObject();
  virtual void DeleteThis();
  long references;

  unsigned retain() { return _InterlockedIncrement(&references); }
  unsigned release() {
    unsigned n = _InterlockedDecrement(&references);
    if (!n)
      DeleteThis();
    return n;
  }
};

struct GeometrySource {
  virtual ~GeometrySource();
  virtual void query1();
  virtual void query2();
  virtual void query3();
  virtual void query4();
  virtual void query5();
  virtual void query6();
  virtual void query7();
  virtual NiObject *getGeometry();
};
struct GeneratedMesh : NiObject {
  char sceneData[0x118];
  GeometrySource **sources;
};

struct GeometryPtr {
  NiObject *value;
  void operator=(NiObject *next) {
    NiObject *old = value;
    if (old != next) {
      if (next)
        next->retain();
      value = next;
      if (old)
        old->release();
    }
  }
};
struct BSDFLightShader {
  struct Header {
    void initialize();
    const void *methods;
    unsigned long long baseState;
    const void *interfaceMethods;
    unsigned type;
    char programState[0x104];
  } header;
  GeometryPtr quad, sphere, cone, lightVolume;
};
extern const unsigned char BSDFLightShader_vftable_NiRefObject[], BSDFLightShader_vftable_BSReloadShaderI[];
extern BSDFLightShader *BSDFLightShader_pInstance;
extern __declspec(thread) unsigned etMemContextS;
extern unsigned uiOrthoShadowFilter_uValue_str, uiShadowFilter_uValue_str, BSDFLightShader_uiOrthoFilter, BSDFLightShader_uiNonOrthoFilter;
extern const NiColorA NiColorA_BLACK;
extern void BSShader_ctor(BSDFLightShader::Header *, const char *);
extern NiObject *BSGraphics_Utility_CreateTriShape(unsigned, const unsigned short *, unsigned,
                               const NiPoint3 *, const NiPoint2 *, void *,
                               void *, void *, void *, void *, void *, void *,
                               void *, void *, void *, bool);
extern GeneratedMesh *BSShaderUtil_GenerateSphere(float, NiColorA, NiColorA, unsigned,
                                    unsigned);
extern NiObject *BSShaderUtil_GenerateHemisphere(float, NiColorA);
extern NiObject *BSShaderUtil_GenerateUnscaledBox();

struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned c) : saved(etMemContextS) { etMemContextS = c; }
  void restore() { etMemContextS = saved; }
};
inline void BSDFLightShader::Header::initialize() {
  BSShader_ctor(this, "DFLight");
  methods = BSDFLightShader_vftable_NiRefObject;
  interfaceMethods = BSDFLightShader_vftable_BSReloadShaderI;
}
BSDFLightShader *BSDFLightShader_ctor(BSDFLightShader *shader) {
  shader->header.initialize();
  shader->quad.value = 0;
  shader->sphere.value = 0;
  shader->cone.value = 0;
  shader->lightVolume.value = 0;
  MemoryContext context(26);
  shader->header.type = 4;
  BSDFLightShader_pInstance = shader;
  NiPoint3 pos[4] = {{-1, 1, 0}, {-1, -1, 0}, {1, -1, 0}, {1, 1, 0}};
  NiPoint2 texcoord[4] = {{0, 0}, {0, 1}, {1, 1}, {1, 0}};
  unsigned short pindices[6] = {0, 1, 2, 0, 2, 3};
  shader->quad = BSGraphics_Utility_CreateTriShape(2, pindices, 4, pos, texcoord, 0, 0, 0, 0, 0, 0, 0,
                               0, 0, 0, false);
  GeneratedMesh *mesh =
      BSShaderUtil_GenerateSphere(1.22077f, NiColorA_BLACK, NiColorA_BLACK, 18, 18);
  if (mesh)
    mesh->retain();
  shader->sphere = (*mesh->sources)->getGeometry();
  mesh->release();
  shader->cone = BSShaderUtil_GenerateHemisphere(1.22077f, NiColorA_BLACK);
  shader->lightVolume = BSShaderUtil_GenerateUnscaledBox();
  context.restore();
  BSDFLightShader_uiOrthoFilter = uiOrthoShadowFilter_uValue_str < 5 ? uiOrthoShadowFilter_uValue_str : 5;
  BSDFLightShader_uiNonOrthoFilter = uiShadowFilter_uValue_str < 3 ? uiShadowFilter_uValue_str : 3;
  return shader;
}
}   // namespace ns_BSDFLightShader_ctor

// @f4 0x1428c0430  bsshader/shaders/BSDFLightShader.cpp:118
namespace ns_BSDFLightShader_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// src: RTTI (??_7BSDFLightShader@@6B@ at BSDFLightShader_vftable_NiRefObject and ??_7BSDFLightShader@@6BBSReloadShaderI@@@ at BSDFLightShader_vftable_BSReloadShaderI,
// the two vtables this teardown installs).
extern const void* BSDFLightShader_vftable_NiRefObject;
extern const void* BSDFLightShader_vftable_BSReloadShaderI;

struct BSDFLightShader;

// The shader's single instance, cleared when it is torn down.
extern BSDFLightShader* BSDFLightShader_pInstance;

// A BSDFLightShader: the shader base part (torn down by BSShader_dtor) with the reload-shader interface's vtable at
// +0x10, up to +0x120, then four reference-counted pointers of its own.
struct BSDFLightShader
{
	const void* m_vtable;        // 000
	uint64_t    unk008;          // 008
	const void* m_reloadVtable;  // 010
	uint64_t unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050;  // 018-057
	uint64_t unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090;  // 058-097
	uint64_t unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0, unk0C8, unk0D0;  // 098-0D7
	uint64_t unk0D8, unk0E0, unk0E8, unk0F0, unk0F8, unk100, unk108, unk110;  // 0D8-117
	uint64_t unk118;                                                          // 118-11F
	NiPointer<NiRefObject> m_object120;  // 120
	NiPointer<NiRefObject> m_object128;  // 128
	NiPointer<NiRefObject> m_object130;  // 130
	NiPointer<NiRefObject> m_object138;  // 138

	void* BSDFLightShader_dtor();
	void* BSShader_dtor();
};

// The destructor written out: installs the class's two vtables, clears the single instance, releases the pointers at
// +0x138, +0x130, +0x128 and +0x120, then the base part's teardown.
void* BSDFLightShader::BSDFLightShader_dtor()
{
	m_vtable = &BSDFLightShader_vftable_NiRefObject;
	m_reloadVtable = &BSDFLightShader_vftable_BSReloadShaderI;
	BSDFLightShader_pInstance = 0;
	m_object138.Release();
	m_object130.Release();
	m_object128.Release();
	m_object120.Release();
	return BSShader_dtor();
}
}   // namespace ns_BSDFLightShader_dtor

// @f4 0x1428c04e0  bsshader/shaders/BSDFLightShader.cpp:224
namespace ns_BSDFLightShader_RestoreTechnique {
// Shader virtual function slot 3: render state setup for a technique,
// then runs the shared technique setup.

struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// Render state block of a renderer context; the word at +0 records which states changed.
struct RenderStateBlock {
    uint32_t& Dirty() { return RenderField<uint32_t>(this, 0); }
    uint32_t& DirtyViews() { return RenderField<uint32_t>(this, 0x14); }
    uint8_t& ViewSlotSet() { return RenderField<uint8_t>(this, 0x28); }
    uint8_t& AlphaToCoverage() { return RenderField<uint8_t>(this, 0x2a); }
    uint32_t& StencilMode() { return RenderField<uint32_t>(this, 0xc4); }
    uint32_t& DepthMode() { return RenderField<uint32_t>(this, 0xd0); }
    uint32_t& ModeC0() { return RenderField<uint32_t>(this, 0xc0); }
    uint32_t& ModeC8() { return RenderField<uint32_t>(this, 0xc8); }
    uint32_t& ModeBc() { return RenderField<uint32_t>(this, 0xbc); }
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void ClearView(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            View(slot) = 0;
        }
    }

    void SetDepthMode(uint32_t mode)
    {
        if (DepthMode() != mode) {
            Dirty() |= 0x10;
            DepthMode() = mode;
        }
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(BSGraphics_pDefaultContext, stateOffset);
}

struct BSDFLightShader {
    uint32_t& Flags() { return RenderField<uint32_t>(this, 0x118); }
    void RestoreTechnique(uint32_t technique);
};

void BSShader_EndTechnique(BSDFLightShader* shader);

void BSDFLightShader::RestoreTechnique(uint32_t auiCurrentPass)
{
    uint32_t flags = Flags();
    if (!((flags >> 8) & 1) && !(flags & 1) && !(flags & 2) && flags != 0x20000) {
        StateOf(BSGraphics_pCurContext).SetDepthMode(1);
        {
            RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
            if (state.BlendMode() != 3) {
                state.Dirty() |= 4;
                state.BlendMode() = 3;
            }
        }
        {
            RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
            if (state.ModeBc() != 1) {
                state.Dirty() |= 8;
                state.ModeBc() = 1;
            }
        }
    }
    StateOf(BSGraphics_pCurContext).ClearView(4);
    StateOf(BSGraphics_pCurContext).ClearView(0);
    StateOf(BSGraphics_pCurContext).ClearView(2);
    StateOf(BSGraphics_pCurContext).ClearView(1);
    StateOf(BSGraphics_pCurContext).ClearView(3);
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSDFLightShader_RestoreTechnique

// @f4 0x1428c06a0  bsshader/shaders/BSDFLightShader.cpp:171
namespace ns_BSDFLightShader_SetupTechnique {
class BSDFLightShader {
public:
    bool SetupTechnique(uint32_t technique);
};

class RenderContext;

struct ActiveTechnique {
    uint32_t technique;
    uint32_t passIndex;
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

uint32_t BSDFLightShaderMacros_GetVertexShaderID(uint32_t technique);
uint32_t BSDFLightShaderMacros_GetPixelShaderID(uint32_t technique);
bool BSShader_BeginTechnique(BSDFLightShader* shader, uint32_t vertexTechnique, uint32_t geometryTechnique,
                   uint32_t hullTechnique, uint32_t pixelTechnique);

// src: RTTI (owning class); reasoned name from selecting shaders and recording the active technique.
bool BSDFLightShader::SetupTechnique(uint32_t auiCurrentPass)
{
    const uint32_t vertexTechnique = BSDFLightShaderMacros_GetVertexShaderID(auiCurrentPass);
    const uint32_t pixelTechnique = BSDFLightShaderMacros_GetPixelShaderID(auiCurrentPass);
    const bool configured = BSShader_BeginTechnique(this, vertexTechnique, 0, 0, pixelTechnique);
    if (configured) {
        ActiveTechnique* activeTechnique = reinterpret_cast<ActiveTechnique*>(
            this + 0x118);
        activeTechnique->technique = auiCurrentPass;
        activeTechnique->passIndex = 0;

        const uint32_t techniqueKeepsRenderMode = 1u << 8;
        if ((auiCurrentPass & techniqueKeepsRenderMode) == 0) {
            RenderContext* context = BSGraphics_pCurContext;
            unsigned char* state;
            if (context) {
                state = reinterpret_cast<unsigned char*>(context) + 0x1b70;
            } else {
                state = reinterpret_cast<unsigned char*>(BSGraphics_pDefaultContext) + 0x1b70;
            }
            uint32_t& dirtyFlags = *reinterpret_cast<uint32_t*>(state);
            uint32_t& renderMode = *reinterpret_cast<uint32_t*>(state + 0xd0);
            const uint32_t requiredRenderMode = 2;
            const uint32_t renderModeDirtyBit = 0x10;
            if (renderMode != requiredRenderMode) {
                dirtyFlags |= renderModeDirtyBit;
                renderMode = requiredRenderMode;
            }
        }
    }
    return configured;
}
}   // namespace ns_BSDFLightShader_SetupTechnique

// @f4 0x1428c0760  bsshader/shaders/BSDFLightShader.cpp:255


// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSDFLightShader::SetupMaterial(const BSShaderMaterial* material)
{
}

// @f4 0x1428c0770  bsshader/shaders/BSDFLightShader.cpp:264
namespace ns_BSDFLightShader_RestoreMaterial {

class BSDFLightShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSDFLightShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSDFLightShader_RestoreMaterial

// @f4 0x1428c31a0  bsshader/shaders/BSDFLightShader.cpp:966
namespace ns_BSDFLightShader_SetupPointLightGeometryStencil {
class BSLight;
class BSDFLightShader : public BSShader {
public:
    bool SetupPointLightGeometryStencil(BSLight *apLight);
};
struct ConstantGroup { void *buffer; };
struct DeviceContext;
struct ContextMethods {
    void *deviceMethods[7];
    void (*VSSetConstantBuffers)(DeviceContext *, unsigned, unsigned, void **);
    void *shaderMethods[7];
    void (*Unmap)(DeviceContext *, void *, unsigned);
};
struct DeviceContext { ContextMethods *methods; };
struct ShadowState {
    unsigned dirty;
    unsigned resourceState[4];
    unsigned dirtyTextures;
    char targets[0xb0-0x18];
    unsigned cullMode;
    char rasterState[8];
    unsigned depthMode;
    char depthState[8];
    unsigned alphaMode;
    unsigned blendState;
    unsigned writeMode;
    char resourceBindings[0x3e0-0xd4];
    void *textures[4];
    char otherBindings[0x630-0x400];
    void *geometryConstantBuffer;
    void clearTexture(unsigned slot) {
        if (textures[slot]) {
            dirtyTextures |= 1u << slot;
            textures[slot] = 0;
        }
    }
};
struct RendererState { char deviceData[0x1b70]; ShadowState shadow; };
extern RendererState *BSGraphics_pDefaultContext;
extern __declspec(thread) RendererState *BSGraphics_pCurContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern char BSGraphics_gRenderer;
extern void *BSShader_pCurrentVertexShader;
static inline ShadowState &shadowState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->shadow : BSGraphics_pDefaultContext->shadow;
}
extern unsigned BSDFLightShaderMacros_GetVertexShaderID(unsigned);
extern unsigned BSDFLightShaderMacros_GetPixelShaderID(unsigned);
extern bool BSShader_BeginTechnique(BSShader *,unsigned,unsigned,unsigned,unsigned);
extern ConstantGroup *BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(void *, void *, int);
extern void BSDFLightShader_SetupPointLightTransforms(BSDFLightShader *, BSLight *, ConstantGroup *);
extern void BSGraphics_CheckCurrentThread();
// src: PC_PDB_2019 0x1428c31a0
bool BSDFLightShader::SetupPointLightGeometryStencil(BSLight *apLight) {
    unsigned vs = BSDFLightShaderMacros_GetVertexShaderID(260);
    unsigned ps = BSDFLightShaderMacros_GetPixelShaderID(260);
    bool success = BSShader_BeginTechnique(this, vs, 0, 0, ps);
    if (success) {
        ShadowState &raster = shadowState();
        if (raster.cullMode != 1) {
            raster.dirty |= 4;
            raster.cullMode = 1;
        }
        ShadowState &depth = shadowState();
        if (depth.depthMode) {
            depth.dirty |= 8;
            depth.depthMode = 0;
        }
        ShadowState &write = shadowState();
        if (write.writeMode) {
            write.dirty |= 16;
            write.writeMode = 0;
        }
        ShadowState &blend = shadowState();
        if (blend.alphaMode) {
            blend.dirty |= 16;
            blend.alphaMode = 0;
        }
        ConstantGroup *group = BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(&BSGraphics_gRenderer,BSShader_pCurrentVertexShader,BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
        BSDFLightShader_SetupPointLightTransforms(this, apLight, group);
        BSGraphics_CheckCurrentThread();
        if (group->buffer)
            BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group->buffer, 0);
        BSGraphics_CheckCurrentThread();
        ShadowState &bindings = shadowState();
        if (group->buffer != bindings.geometryConstantBuffer) {
            BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 2, 1, &group->buffer);
            bindings.geometryConstantBuffer = group->buffer;
        }
        shadowState().clearTexture(0);
        shadowState().clearTexture(2);
        shadowState().clearTexture(1);
        shadowState().clearTexture(3);
    }
    return success;
}
}   // namespace ns_BSDFLightShader_SetupPointLightGeometryStencil

// @f4 0x1428c3490  bsshader/shaders/BSDFLightShader.cpp:911
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_BSDFLightShader_SetupPointLightTransforms {
#define NIPOINT3A_SPECIAL_MEMBERS

extern const __m128 DirectX_g_XMOne;
extern const __m128 DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2;

namespace DirectX
{
struct XMMATRIX
{
    __m128 r[4];
    XMMATRIX& operator=(const XMMATRIX& other)
    {
        r[0] = other.r[0];
        r[1] = other.r[1];
        r[2] = other.r[2];
        r[3] = other.r[3];
        return *this;
    }
};

static __forceinline __m128 TransformRow(__m128 row, const XMMATRIX& matrix)
{
    __m128 x = _mm_shuffle_ps(row, row, 0);
    __m128 y = _mm_shuffle_ps(row, row, 0x55);
    __m128 z = _mm_shuffle_ps(row, row, 0xaa);
    __m128 w = _mm_shuffle_ps(row, row, 0xff);
    x = _mm_mul_ps(x, matrix.r[0]);
    y = _mm_mul_ps(y, matrix.r[1]);
    z = _mm_mul_ps(z, matrix.r[2]);
    w = _mm_mul_ps(w, matrix.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    return _mm_add_ps(x, y);
}
// @f4-second-body 0x14064bb00
XMMATRIX XMMatrixMultiplyTranspose(const XMMATRIX& M1, const XMMATRIX& M2)
{
    __m128 row0 = TransformRow(M1.r[0], M2);
    __m128 row1 = TransformRow(M1.r[1], M2);
    __m128 row2 = TransformRow(M1.r[2], M2);
    __m128 row3 = TransformRow(M1.r[3], M2);
    __m128 low01 = _mm_shuffle_ps(row0, row1, 0x44);
    __m128 high01 = _mm_shuffle_ps(row0, row1, 0xee);
    __m128 low23 = _mm_shuffle_ps(row2, row3, 0x44);
    __m128 high23 = _mm_shuffle_ps(row2, row3, 0xee);
    XMMATRIX result;
    result.r[0] = _mm_shuffle_ps(low01, low23, 0x88);
    result.r[1] = _mm_shuffle_ps(low01, low23, 0xdd);
    result.r[2] = _mm_shuffle_ps(high01, high23, 0x88);
    result.r[3] = _mm_shuffle_ps(high01, high23, 0xdd);
    return result;
}
}
using DirectX::XMMATRIX;


class NiLight
{
  public:
    char sceneData[0x70];
    NiTransform m_kWorld;
    char boundAndProperties[0x138 - 0xb0];
    NiColor m_kSpec;
};

class BSLight
{
  public:
    char properties[0x60];
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    // Two packed xyz triples hold the center and half extents.
    NiPoint3 fCenterAndHalfExtents[2];
    NiLight* spLight;
    char lightData[0x180 - 0xc0];
    unsigned kShape;
};
struct LightViewState
{
    char bindings[0x6b0];
    __m128 origin;
    char cameraData[0x7a0 - 0x6c0];
    XMMATRIX viewProjection;
};
struct LightRenderer
{
    char deviceData[0x1b70];
    LightViewState state;
};
struct LightShaderLayout
{
    unsigned char offsets[0x80];
};
namespace BSGraphics
{
class ConstantGroup
{
  public:
    void* pBuffer;
    float* pData;
};
}
class BSDFLightShader
{
  public:
    void SetupPointLightTransforms(BSLight* apLight, BSGraphics::ConstantGroup* apVertexGroup);
};
extern __declspec(thread) LightRenderer* BSGraphics_pCurContext;
extern LightRenderer* BSGraphics_pDefaultContext;
extern LightShaderLayout* BSShader_pCurrentVertexShader;
extern XMMATRIX BSGraphics_Renderer_GetShaderConstantPointer_tmp;
extern unsigned BSDFLightShaderVertexConstants_GetSize(unsigned auiIndex);

static inline LightViewState& viewState()
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

static inline __m128 relativePosition(__m128 pos, __m128 origin)
{
    pos = _mm_sub_ps(pos, origin);
    pos = _mm_shuffle_ps(pos, pos, 0x27);
    pos = _mm_move_ss(pos, DirectX_g_XMOne);
    return _mm_shuffle_ps(pos, pos, 0x27);
}

static inline __m128 axis(const NiMatrix3& rotation, unsigned index)
{
    return _mm_load_ps(rotation.m_pEntry[index].m_pt);
}
static inline __m128 packedPosition(const NiTransform& transform)
{
    return _mm_load_ps(&transform.m_Translate.x);
}

static __forceinline XMMATRIX toWorld(const NiTransform& transform, const __m128& pos)
{
    const __m128& origin = viewState().origin;
    const __m128 scale = _mm_shuffle_ps(pos, pos, 0xff);
    const __m128 position = relativePosition(pos, origin);
    XMMATRIX result = {{_mm_mul_ps(axis(transform.m_Rotate, 0), scale),
                        _mm_mul_ps(axis(transform.m_Rotate, 1), scale),
                        _mm_mul_ps(axis(transform.m_Rotate, 2), scale), position}};
    return result;
}

// src: PC_PDB_2019 0x1428c3490
void BSDFLightShader::SetupPointLightTransforms(BSLight* apLight, BSGraphics::ConstantGroup* apVertexGroup)
{
    const NiLight& light = *apLight->spLight;
    BSDFLightShaderVertexConstants_GetSize(0);
    unsigned char slot = BSShader_pCurrentVertexShader->offsets[0x68];
    XMMATRIX& ktoview = slot != 255 ? *reinterpret_cast<XMMATRIX*>(apVertexGroup->pData + slot) : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
    const __m128 origin = viewState().origin;
    const NiTransform& transform = light.m_kWorld;
    const __m128 centerScale = packedPosition(transform);
    XMMATRIX kworld;
    if (apLight->kShape == ::BSLight::BSL_SHAPE_SPHERE)
    {
        const __m128 size = _mm_set1_ps(light.m_kSpec.r);
        kworld.r[0] = _mm_mul_ps(DirectX_g_XMIdentityR0, size);
        kworld.r[1] = _mm_mul_ps(DirectX_g_XMIdentityR1, size);
        kworld.r[2] = _mm_mul_ps(DirectX_g_XMIdentityR2, size);
        kworld.r[3] = relativePosition(centerScale, origin);
    }
    else if (apLight->kShape == ::BSLight::BSL_SHAPE_HEMISPHERE)
    {
        const float radius = light.m_kSpec.r;
        NiTransform scaled = transform;
        scaled.m_fScale = radius;
        kworld = toWorld(scaled, packedPosition(scaled));
    }
    else if (apLight->kShape == ::BSLight::BSL_SHAPE_BOX)
    {
        const __declspec(align(16)) NiPoint3A boxCenter(apLight->fCenterAndHalfExtents[0]);
        const __declspec(align(16)) NiPoint3A boxExtents(apLight->fCenterAndHalfExtents[1]);
        const __m128 uniform = _mm_shuffle_ps(centerScale, centerScale, 0xff);
        const __m128 axisX = _mm_mul_ps(axis(apLight->kShapeRotation, 0), uniform);
        const __m128 axisY = _mm_mul_ps(axis(apLight->kShapeRotation, 1), uniform);
        const __m128 axisZ = _mm_mul_ps(axis(apLight->kShapeRotation, 2), uniform);
        const __m128 extent = _mm_load_ps(&boxExtents.x);
        kworld.r[3] = _mm_load_ps(&boxCenter.x);
        kworld.r[0] = _mm_mul_ps(axisX, _mm_shuffle_ps(extent, extent, 0));
        kworld.r[1] = _mm_mul_ps(axisY, _mm_shuffle_ps(extent, extent, 0x55));
        kworld.r[2] = _mm_mul_ps(axisZ, _mm_shuffle_ps(extent, extent, 0xaa));
        kworld.r[3] = relativePosition(kworld.r[3], origin);
    }
    else
    {
        kworld = toWorld(light.m_kWorld, packedPosition(light.m_kWorld));
    }
    ktoview = DirectX::XMMatrixMultiplyTranspose(kworld, viewState().viewProjection);
}
}   // namespace ns_BSDFLightShader_SetupPointLightTransforms
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x1428c37a0  bsshader/shaders/BSDFLightShader.cpp:1000
namespace ns_BSDFLightShader_SetupPointLightGeometry {
extern "C" float powf(float, float);

typedef __m128 XMVECTOR;
struct XMMATRIX {
    XMVECTOR r[4];
    XMMATRIX() {}
    XMMATRIX(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
    }
    XMMATRIX &operator=(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
};
struct __declspec(align(16)) XMFLOAT4X4A {
    float m[4][4];
};
struct XMFLOAT4 {
    float x, y, z, w;
    __forceinline XMFLOAT4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
};

__forceinline XMMATRIX XMLoadFloat4x4A(const XMFLOAT4X4A *pSource) {
    XMMATRIX M;
    M.r[0] = _mm_load_ps(&pSource->m[0][0]);
    M.r[1] = _mm_load_ps(&pSource->m[1][0]);
    M.r[2] = _mm_load_ps(&pSource->m[2][0]);
    M.r[3] = _mm_load_ps(&pSource->m[3][0]);
    return M;
}
__forceinline XMVECTOR XMVectorInsertW(XMVECTOR v, XMVECTOR w) {
    XMVECTOR result = _mm_shuffle_ps(v, v, 0x27);
    result = _mm_move_ss(result, w);
    return _mm_shuffle_ps(result, result, 0x27);
}
__forceinline XMVECTOR XMVector3Transform(XMVECTOR v, const XMMATRIX &m) {
    XMVECTOR x = _mm_shuffle_ps(v, v, 0x00);
    XMVECTOR y = _mm_shuffle_ps(v, v, 0x55);
    XMVECTOR z = _mm_shuffle_ps(v, v, 0xaa);
    x = _mm_mul_ps(x, m.r[0]);
    y = _mm_mul_ps(y, m.r[1]);
    z = _mm_mul_ps(z, m.r[2]);
    z = _mm_add_ps(z, m.r[3]);
    y = _mm_add_ps(y, x);
    return _mm_add_ps(y, z);
}
__forceinline XMVECTOR XMVector3TransformCoord(XMVECTOR v, const XMMATRIX &m) {
    XMVECTOR result = _mm_shuffle_ps(v, v, 0xaa);
    result = _mm_mul_ps(result, m.r[2]);
    result = _mm_add_ps(result, m.r[3]);
    XMVECTOR temp = _mm_shuffle_ps(v, v, 0x55);
    temp = _mm_mul_ps(temp, m.r[1]);
    result = _mm_add_ps(result, temp);
    temp = _mm_shuffle_ps(v, v, 0x00);
    temp = _mm_mul_ps(temp, m.r[0]);
    result = _mm_add_ps(result, temp);
    temp = _mm_shuffle_ps(result, result, 0xff);
    return _mm_div_ps(result, temp);
}
__forceinline XMMATRIX XMMatrixTranspose(const XMMATRIX &m) {
    XMVECTOR temp1 = _mm_shuffle_ps(m.r[0], m.r[1], 0x44);
    XMVECTOR temp3 = _mm_shuffle_ps(m.r[0], m.r[1], 0xee);
    XMVECTOR temp2 = _mm_shuffle_ps(m.r[2], m.r[3], 0x44);
    XMVECTOR temp4 = _mm_shuffle_ps(m.r[2], m.r[3], 0xee);
    XMMATRIX result;
    result.r[0] = _mm_shuffle_ps(temp1, temp2, 0x88);
    result.r[1] = _mm_shuffle_ps(temp1, temp2, 0xdd);
    result.r[2] = _mm_shuffle_ps(temp3, temp4, 0x88);
    result.r[3] = _mm_shuffle_ps(temp3, temp4, 0xdd);
    return result;
}

class NiColor {
public:
    float r, g, b;
    NiColor() {}
    NiColor(float fR, float fG, float fB) {
        r = fR;
        g = fG;
        b = fB;
    }
    NiColor operator*(float fScalar) const {
        NiColor result = *this;
        result.r *= fScalar;
        result.g *= fScalar;
        result.b *= fScalar;
        return result;
    }
};

struct __declspec(align(16)) NiTransform {
    XMVECTOR rotate[3];
    float translate[3];
    float scale;
};
// Private stand-in for NiLight/NiPointLight: only the members this function reads, at their listing offsets.
struct NiLight {
    char objectData[0x70];
    NiTransform kWorld;
    char lightData[0x12c - 0xb0];
    NiColor kDiffuse;
    // The PDB has NiColor m_kSpec here; the listing reads only its first float, as the light radius.
    float fRadius;
    char specular[0x144 - 0x13c];
    float fDimmer;
    char lightState[0x170 - 0x148];
    float kAttenuation[3];
};
struct NiTexture {
    char textureData[0x38];
    void *pRendererTexture;
};
// Private stand-in for BSLight: the vtable is padded so GetProjection lands on slot 4 (call [rax+0x20]).
class BSLight {
public:
    virtual void Unknown0();
    virtual void DeleteThis();
    virtual void SetLight();
    virtual void GetIsShadowLight();
    virtual void GetProjection(unsigned int auiIndex, XMFLOAT4X4A &aProjection) const;
    char refData[0x8];
    float fLODDimmer;
    char lightData[0xa0 - 0x14];
    float fSpotParam[2];
    char boundsData[0xb8 - 0xa8];
    NiLight *spLight;
    char listData[0x158 - 0xc0];
    NiTexture *spGoboTexture;
    char flags[0x17d - 0x160];
    bool bStencilVolume;
    char flags2[0x180 - 0x17e];
    int kShape;
};

struct RendererState {
    unsigned int uiDirty;
    char stateData[0x14];
    unsigned int uiSamplerDirty;
    char renderState[0xa8 - 0x1c];
    unsigned int eDepthStencilMode;
    unsigned int eStencilRef;
    unsigned int eCullMode;
    char rasterState[8];
    unsigned int eDepthMode;
    char depthState[8];
    unsigned int eAlphaMode;
    unsigned int eBlendState;
    unsigned int eWriteMode;
    char resourceState[0x360 - 0xd4];
    unsigned int eAddressMode[16];
    unsigned int eFilterMode[16];
    char bindings[0x630 - 0x3e0];
    void *pVertexConstantBuffer;
    char bindings2[0x648 - 0x638];
    void *pPixelConstantBuffer;
    char cameraData[0x6b0 - 0x650];
    XMVECTOR kPosAdjust;
    char cameraState[0x720 - 0x6c0];
    XMMATRIX kViewMat;
    __forceinline void SetTextureMode(unsigned int auiStage, unsigned int aeAddress, unsigned int aeFilter) {
        if (aeAddress != eAddressMode[auiStage]) {
            eAddressMode[auiStage] = aeAddress;
            uiSamplerDirty |= 1u << auiStage;
        }
        if (aeFilter != eFilterMode[auiStage]) {
            eFilterMode[auiStage] = aeFilter;
            uiSamplerDirty |= 1u << auiStage;
        }
    }

};
struct Renderer {
    char deviceData[0x1b70];
    RendererState kState;
};
struct PixelShader {
    unsigned char ucOffsets[0x80];
};
struct ConstantGroup {
    void *pBuffer;
    float *pData;
};
struct Device;
struct DeviceMethods {
    void *baseMethods[7];
    void (*VSSetConstantBuffers)(Device *, unsigned int, unsigned int, void **);
    void *shaderMethods[7];
    void (*Unmap)(Device *, void *, unsigned int);
    void (*PSSetConstantBuffers)(Device *, unsigned int, unsigned int, void **);
};
struct Device {
    DeviceMethods *pMethods;
};
struct RendererShadowState;

extern __declspec(thread) Renderer *BSGraphics_pCurContext;
extern __declspec(thread) Device *BSGraphics_pContext;
extern Renderer *BSGraphics_pDefaultContext;
extern RendererShadowState BSGraphics_gRenderer;
extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern PixelShader *BSShader_pCurrentVertexShader, *BSShader_pCurrentPixelShader;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[];

class BSDFLightShader : public BSShader {
public:
    bool SetupPointLightGeometry(BSLight *apLight, unsigned int auiTechnique, bool abSetupState);
    unsigned int uiCurrentTechniqueID;
};

// The PDB gives GetShaderVersion no parameter; the listing loads the technique into ecx before the call.
extern unsigned int BSDFLightShaderMacros_GetVertexShaderID(unsigned int auiTechnique);
extern unsigned int BSDFLightShaderMacros_GetPixelShaderID(unsigned int auiID);
extern ConstantGroup *BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(RendererShadowState *self, PixelShader *apShader, int aeLevel);
extern void BSDFLightShader_SetupPointLightTransforms(BSDFLightShader *self, BSLight *apLight, ConstantGroup *apVertexGroup);
extern ConstantGroup *BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(RendererShadowState *self, PixelShader *apShader, int aeLevel);
extern unsigned int BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(RenderTargetManager *self);
extern unsigned int BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(RenderTargetManager *self);
extern XMMATRIX DirectX_XMMatrixMultiplyTranspose(const XMMATRIX &M1, const XMMATRIX &M2);
extern void BSGraphics_Renderer_SetTexture_Interface3DRenderer(RendererShadowState *self, unsigned int auiStage, void *apTexture);
extern void BSGraphics_CheckCurrentThread();
extern void BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(RenderTargetManager *self, unsigned int aStage, int aRenderTarget, bool aCopy);
extern void BSGraphics_RenderTargetManager_SetTextureDepth_TextureAddressMode(RenderTargetManager *self, unsigned int aStage, int aDepthTarget, int aMode);
// Not in the PDB map; declared from the call sites (index in ecx, technique in edx).
extern unsigned int BSDFLightShaderPixelConstants_GetSize(unsigned int auiIndex, unsigned int auiTechnique);

__forceinline RendererState &CurrentState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->kState : BSGraphics_pDefaultContext->kState;
}
__forceinline void SetState(unsigned int RendererState::*apField, unsigned int aeValue, unsigned int auiDirty) {
    RendererState &kstate = CurrentState();
    if (kstate.*apField != aeValue) {
        kstate.*apField = aeValue;
        kstate.uiDirty |= auiDirty;
    }

}
__forceinline float *PixelConstant(ConstantGroup *apGroup, unsigned int auiIndex, unsigned int auiTechnique) {
    BSDFLightShaderPixelConstants_GetSize(auiIndex, auiTechnique);
    unsigned char ucOffset = BSShader_pCurrentPixelShader->ucOffsets[0x58 + auiIndex];
    return ucOffset != 255 ? apGroup->pData + ucOffset : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
}
__forceinline bool PixelConstantUsed(unsigned int auiIndex) {
    return BSShader_pCurrentPixelShader->ucOffsets[0x58 + auiIndex] != 255;
}
__forceinline XMMATRIX &AsMatrix(float *p) {
    return *reinterpret_cast<XMMATRIX *>(p);
}
__forceinline XMVECTOR &AsVector(float *p) {
    return *reinterpret_cast<XMVECTOR *>(p);
}

// src: PC_PDB_2019 0x1428c37a0
bool BSDFLightShader::SetupPointLightGeometry(BSLight *apLight, unsigned int auiTechnique, bool abSetupState) {
    uiCurrentTechniqueID = auiTechnique;
    unsigned int uiVertexShader = BSDFLightShaderMacros_GetVertexShaderID(auiTechnique);
    unsigned int uiPixelShader = BSDFLightShaderMacros_GetPixelShaderID(auiTechnique);
    bool bResult = BeginTechnique(uiVertexShader, 0, 0, uiPixelShader);
    if (bResult) {
        if (abSetupState) {
            if (apLight->bStencilVolume) {
                SetState(&RendererState::eCullMode, 2, 4);
                SetState(&RendererState::eDepthMode, 2, 8);
                SetState(&RendererState::eWriteMode, 2, 0x10);
                SetState(&RendererState::eAlphaMode, 5, 0x10);
            } else {
                SetState(&RendererState::eCullMode, 0, 4);
                SetState(&RendererState::eDepthMode, 2, 8);
                SetState(&RendererState::eDepthStencilMode, 5, 4);
                SetState(&RendererState::eWriteMode, 2, 0x10);
                SetState(&RendererState::eAlphaMode, 5, 0x10);
            }
        }
        ConstantGroup *pVertexGroup = BSGraphics_Renderer_GetShaderConstantGroup_VertexShader(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
        if (!apLight->bStencilVolume)
            BSDFLightShader_SetupPointLightTransforms(this, apLight, pVertexGroup);
        NiLight *pLight = apLight->spLight;
        ConstantGroup *pPixelGroup = BSGraphics_Renderer_GetShaderConstantGroup_PixelShader(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
        float *pPosition = PixelConstant(pPixelGroup, 1, auiTechnique);
        float *pColor = PixelConstant(pPixelGroup, 2, auiTechnique);
        XMVECTOR kPosAdjust = CurrentState().kPosAdjust;
        XMVECTOR kPos = _mm_sub_ps(_mm_load_ps(pLight->kWorld.translate), kPosAdjust);
        // Not PDB locals (kPosAdjust, kPos, vRadius, kview): the listing loads the radius at +0x3c2, before the
        // subtract, and keeps the view rows in xmm12-xmm15 for the whole function.
        XMVECTOR vRadius = _mm_set_ss(pLight->fRadius);
        XMMATRIX kview = CurrentState().kViewMat;
        AsVector(pPosition) = XMVectorInsertW(XMVector3TransformCoord(kPos, kview), vRadius);
        // Not a PDB local: the by-value copy is what brings the rbp frame of the listing (lea rbp at +0x0d).
        NiColor kDiffuse = pLight->kDiffuse;
        float fFade = apLight->fLODDimmer;
        float fDimmer = pLight->fDimmer;
        NiColor kcolor;
        kcolor = NiColor(powf(kDiffuse.r, 2.2f), powf(kDiffuse.g, 2.2f), powf(kDiffuse.b, 2.2f));
        kcolor = kcolor * fFade;
        kcolor = kcolor * fDimmer;
        pColor[0] = kcolor.r;
        pColor[1] = kcolor.g;
        pColor[3] = 0.0f;
        pColor[2] = kcolor.b;
        float *pInvSize = PixelConstant(pPixelGroup, 0, auiTechnique);
        float fWidthRatio = BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
        float fWidth = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(&BSGraphics_gRenderTargetManager) * fWidthRatio;
        float fHeightRatio = BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
        float fHeight = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(&BSGraphics_gRenderTargetManager) * fHeightRatio;
        pInvSize[0] = 1.0f / fWidth;
        pInvSize[1] = 1.0f / fHeight;
        if (PixelConstantUsed(15)) {
            float fWidthRatio = BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
            float fHeightRatio = BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
            float *pRatio = PixelConstant(pPixelGroup, 15, auiTechnique);
            *reinterpret_cast<XMFLOAT4 *>(pRatio) = XMFLOAT4(fWidthRatio, fHeightRatio, 0.0f, 0.0f);
        }
        float *pAttenuation = PixelConstant(pPixelGroup, 3, auiTechnique);
        pAttenuation[0] = pLight->kAttenuation[0];
        pAttenuation[1] = pLight->kAttenuation[1];
        pAttenuation[2] = pLight->kAttenuation[2];
        if (apLight->kShape == ::BSLight::BSL_SHAPE_CONE) {
            float *pSpotDirection = PixelConstant(pPixelGroup, 5, auiTechnique);
            XMVECTOR kDirection = XMVector3TransformCoord(pLight->kWorld.rotate[0], kview);
            AsVector(pSpotDirection) = XMVectorInsertW(kDirection, _mm_load_ss(&apLight->fSpotParam[1]));
            float *pSpotParam = PixelConstant(pPixelGroup, 13, auiTechnique);
            pSpotParam[0] = apLight->fSpotParam[0];
        }
        NiTexture *pGoboTexture = apLight->spGoboTexture;
        if (pGoboTexture && (auiTechnique & 0x1000)) {
            float *pGoboProjection = PixelConstant(pPixelGroup, 9, auiTechnique);
            XMMATRIX kinvview = XMMatrixTranspose(kview);
            XMFLOAT4X4A kxfer;
            apLight->GetProjection(0, kxfer);
            // Not a PDB local: the rows stay in xmm2-xmm4 (+0x7a9) and are stored to klightproj after the shuffles.
            XMMATRIX kxfermat = XMLoadFloat4x4A(&kxfer);
            kxfermat.r[3] = XMVector3Transform(kPosAdjust, kxfermat);
            XMMATRIX klightproj = kxfermat;
            AsMatrix(pGoboProjection) = DirectX_XMMatrixMultiplyTranspose(kinvview, klightproj);
            BSGraphics_Renderer_SetTexture_Interface3DRenderer(&BSGraphics_gRenderer, 7, pGoboTexture->pRendererTexture);
            CurrentState().SetTextureMode(7, 0, 1);
        }
        BSGraphics_CheckCurrentThread();
        if (pVertexGroup->pBuffer)
            BSGraphics_pContext->pMethods->Unmap(BSGraphics_pContext, pVertexGroup->pBuffer, 0);
        if (pPixelGroup->pBuffer)
            BSGraphics_pContext->pMethods->Unmap(BSGraphics_pContext, pPixelGroup->pBuffer, 0);
        BSGraphics_CheckCurrentThread();
        RendererState &kbindings = CurrentState();
        if (pVertexGroup->pBuffer != kbindings.pVertexConstantBuffer) {
            BSGraphics_pContext->pMethods->VSSetConstantBuffers(BSGraphics_pContext, 2, 1, &pVertexGroup->pBuffer);
            kbindings.pVertexConstantBuffer = pVertexGroup->pBuffer;
        }
        if (pPixelGroup->pBuffer != kbindings.pPixelConstantBuffer) {
            BSGraphics_pContext->pMethods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1, &pPixelGroup->pBuffer);
            kbindings.pPixelConstantBuffer = pPixelGroup->pBuffer;
        }
        if (abSetupState) {
            BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 0, 0x1a, false);
            BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 2, 0x1e, false);
            BSGraphics_RenderTargetManager_SetTextureRenderTarget_BSGraphicsRenderTargetManager(&BSGraphics_gRenderTargetManager, 1, 0x1b, false);
            BSGraphics_RenderTargetManager_SetTextureDepth_TextureAddressMode(&BSGraphics_gRenderTargetManager, 3, 1, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
            CurrentState().SetTextureMode(0, 0, 0);
            CurrentState().SetTextureMode(2, 0, 0);
            CurrentState().SetTextureMode(1, 0, 0);
            CurrentState().SetTextureMode(3, 0, 0);
        }
    }
    return bResult;
}
}   // namespace ns_BSDFLightShader_SetupPointLightGeometry

// @f4 0x1428c4290  bsshader/shaders/BSDFLightShader.cpp:1140
namespace ns_BSDFLightShader_RestoreGeometry {
// Shader virtual function slot 3: render state setup for a technique,
// then runs the shared technique setup.

struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// Render state block of a renderer context; the word at +0 records which states changed.
struct RenderStateBlock {
    uint32_t& Dirty() { return RenderField<uint32_t>(this, 0); }
    uint32_t& DirtyViews() { return RenderField<uint32_t>(this, 0x14); }
    uint8_t& ViewSlotSet() { return RenderField<uint8_t>(this, 0x28); }
    uint8_t& AlphaToCoverage() { return RenderField<uint8_t>(this, 0x2a); }
    uint32_t& StencilMode() { return RenderField<uint32_t>(this, 0xc4); }
    uint32_t& DepthMode() { return RenderField<uint32_t>(this, 0xd0); }
    uint32_t& ModeC0() { return RenderField<uint32_t>(this, 0xc0); }
    uint32_t& ModeC8() { return RenderField<uint32_t>(this, 0xc8); }
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void ClearView(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            View(slot) = 0;
        }
    }

    void SetBlendMode(uint32_t mode)
    {
        if (BlendMode() != mode) {
            Dirty() |= 4;
            BlendMode() = mode;
        }
    }

    void ClearViewAndSlot(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            Dirty() |= 1;
            View(slot) = 0;
            ViewSlotSet() = 0;
        }
    }

    void SetDepthMode(uint32_t mode)
    {
        if (DepthMode() != mode) {
            Dirty() |= 0x10;
            DepthMode() = mode;
        }
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(BSGraphics_pDefaultContext, stateOffset);
}

struct BSDFLightShader {
    uint32_t& Flags() { return RenderField<uint32_t>(this, 0x118); }
    void RestoreGeometry();
};

void BSDFLightShader::RestoreGeometry()
{
    if (!(Flags() & 0x100)) {
        StateOf(BSGraphics_pCurContext).ClearViewAndSlot(3);
        StateOf(BSGraphics_pCurContext).ClearViewAndSlot(4);
        StateOf(BSGraphics_pCurContext).ClearViewAndSlot(5);
        StateOf(BSGraphics_pCurContext).ClearView(8);
    }
}
}   // namespace ns_BSDFLightShader_RestoreGeometry

// @f4 0x1428c43b0  bsshader/shaders/BSDFLightShader.cpp:126
int BSDFLightShader_GetShaderDeclFromID()
{
    return 0;
}

// @f4 0x1428c43c0  bsshader/shaders/BSDFLightShader.cpp:1163
namespace ns_BSDFLightShader_GetTechniqueName {
extern const char str_BSDFLight[];
extern const char str_Dir[];
extern const char str_Pointomni[];

int FormatTextBuffer(char* output, size_t size, const char* format, ...);

struct BSDFLightShader {
    void GetTechniqueName(uint32_t flags, char* output, uint32_t size) const;
};

void BSDFLightShader::GetTechniqueName(uint32_t auiTechniqueID, char* apBuffer, uint32_t auiBufferSize) const
{
    FormatTextBuffer(apBuffer, auiBufferSize, str_BSDFLight);
    if (auiTechniqueID & 1) {
        strcat_s(apBuffer, auiBufferSize, str_Dir);
    }
    if (auiTechniqueID & 4) {
        strcat_s(apBuffer, auiBufferSize, str_Pointomni);
    }
}
}   // namespace ns_BSDFLightShader_GetTechniqueName

// @f4 0x1428c4450  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSDFLightShader_lambda_c9393e93_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSDFLightShader_lambda_c9393e93_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSDFLightShader_lambda_c9393e93_operator_call

// @f4 0x1428c44e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSDFLightShader_lambda_f3711cc4_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSDFLightShader_lambda_f3711cc4_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSDFLightShader_lambda_f3711cc4_operator_call

// @f4 0x1428c4500  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSDFLightShader_lambda_f3711cc4_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}

// @f4 0x1428c4590  WindowsKits/8.0/include/um/directxmathmatrix.inl:3046
struct Matrix {
    __m128 rows[4];
};
Matrix* DirectX_XMMatrixMultiply(Matrix* result, const Matrix* a, const void* b);

// Replaces the matrix with DirectX_XMMatrixMultiply's product of it and b.
Matrix* DirectX_XMMATRIX_operator_mul_assign(Matrix* matrix, const void* b)
{
    Matrix product;
    *matrix = *DirectX_XMMatrixMultiply(&product, matrix, b);
    return matrix;
}

// @f4 0x1428c45d0
namespace ns_BSDFLightShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSDFLightShader_dtor(void*, int);

void* BSDFLightShader_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSDFLightShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSDFLightShader_scalar_deleting_dtor

// @f4 0x142b4fa80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDFLightShader {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSDFLightShader;

void init_BSResource_StreamerTraits_MaxKeyValue_BSDFLightShader()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSDFLightShader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDFLightShader

// @f4 0x142c0b7c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDFLightShader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDFLightShader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDFLightShader
