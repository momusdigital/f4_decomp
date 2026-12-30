// Functions of bsshader/DrawWorld in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "BSTArray.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include <emmintrin.h>
#include <DirectXMath.h>
#include <intrin.h>
#include <string.h>
#include <math.h>
#include "shared/ImageSpaceEffectParam.h"
#include "shared/NiColor.h"
#include "shared/BSShader.h"
#include "shared/NiTPrimitiveArray.h"
#include "types/BSPortalGraphEntry.h"
#include "types/BSLensFlareRenderData.h"
#include "types/BSComputeShader.h"
#include "types/NiCamera.h"
#include "types/BSShaderProperty.h"
#include "types/BSGeometry.h"
#include "types/BSLight.h"
#include "types/BSTriShape.h"
#include "enums/BSGraphics.h"

// @f4 0x1428529b0  bsshader/DrawWorld.cpp:2490
#pragma push_macro("ClearComputeTexture")
#pragma push_macro("GET_SHADOW_STATE")
#pragma push_macro("IS_UNCOLORED")
#pragma push_macro("NDEBUG")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
#pragma push_macro("SET_CACHED_STATE")
#pragma push_macro("SetBlend")
#pragma push_macro("SetCull")
#pragma push_macro("SetDepth")
#pragma push_macro("SetStencil")
#pragma push_macro("SetWrite")
namespace ns_DrawWorld_DeferredLightsImpl {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NDEBUG

class BSGeometry;
class BSShaderAccumulator;
class BSShaderProperty;
class BSRenderPass;
class BSCullingGroup;
class BSLight;
class BSShadowLight;



struct NiRefObjectVTable {
    void* deletingDestructor;
    void (*deleteThis)(NiRefObject*);
};

// The derived classes have not yet been fully declared; their typed method tables
// describe the virtual slots used here.
template <class Table>
static inline const Table& GetMethodTable(const NiRefObject& object)
{
    const Table* table;
    memcpy(&table, &object, sizeof(table));
    return *table;
}

class NiAVObject;
struct NiAVObjectVTable : NiRefObjectVTable {
    void* objectMethods[43];
    void (*setAppCulled)(NiAVObject*, bool);
};

class NiAVObject : public NiRefObject {
public:
    void SetWorldRotate(const NiMatrix3&);
    void SetAppCulled(bool culled) {
        GetMethodTable<NiAVObjectVTable>(*this).setAppCulled(this, culled);
    }

    unsigned char objectData[0x20];
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
};

class NiLight : public NiAVObject {
public:
    unsigned char lightObjectData[0x48];
    unsigned int flags;
    unsigned char lightingData[0x20];
    NiColor diffuse;
    float radius;
};

class NiCamera : public NiAVObject {
public:
    unsigned char cameraData[0xa0];
    float frustumLeft, frustumRight, frustumTop, frustumBottom, frustumNear, frustumFar;
};

struct RenderPassArray {
    BSRenderPass* first;
};

struct BSShaderPropertyVTable {
    void* methods[43];
    RenderPassArray* (*getRenderPasses)(BSShaderProperty*, BSGeometry*, unsigned int, BSShaderAccumulator*);
};

class BSShaderProperty {
public:
    const BSShaderPropertyVTable* vtable;

    RenderPassArray* GetRenderPasses(BSGeometry* geometry, unsigned int flags, BSShaderAccumulator* accumulator) {
        return vtable->getRenderPasses(this, geometry, flags, accumulator);
    }
};

class BSGeometry : public NiAVObject {
public:
    unsigned char geometryData[0x78];
    BSShaderProperty* shaderProperty;
};

class BSShader;
struct BSShaderVTable : NiRefObjectVTable {
    void* techniqueMethods[6];
    void (*restoreGeometry)(BSShader*, BSRenderPass*);
};

class BSShader : public NiRefObject {
public:
    void RestoreGeometry(BSRenderPass* pass) {
        GetMethodTable<BSShaderVTable>(*this).restoreGeometry(this, pass);
    }
};

class BSDFLightShader : public BSShader {
public:
    bool SetupPointLightGeometry(BSLight*, unsigned int, bool);

    unsigned char shaderData[0x110];
    BSGeometry* fullscreenGeometry;
    BSGeometry* debugSphere;
};

class BSShaderManager {
public:
    static BSShader* GetShader(int type);
};

struct RenderPassFlags {
    unsigned char group;
    bool noBatch;
};

class BSRenderPass {
public:
    BSRenderPass(BSShader*, BSShaderProperty*, BSGeometry*, unsigned int, unsigned char, BSLight**);
    ~BSRenderPass();

    unsigned char bindings[0x48];
    unsigned int technique;
    unsigned char sortGroup;
    RenderPassFlags flags;
    unsigned char lod;
    unsigned char lightCount;
    unsigned char lightData[0xf];
};

static_assert(sizeof(BSRenderPass) == 0x60, "Render pass storage");
static_assert(offsetof(BSRenderPass, technique) == 0x48, "Render technique");

class BSBatchRenderer {
public:
    static bool RenderPassImmediately(BSRenderPass*, unsigned int, bool);
    static void EndPass();
    static void Draw(BSRenderPass*);
};

class BSShaderAccumulator {
public:
    void RenderGeometryGroup(unsigned int, bool);
    bool QPassesWithinRange(int, unsigned int, unsigned int);
};

class BSCullingGroup {
public:
    void Add(NiAVObject*, const NiBound&, unsigned int);
    void Cleanup(bool, bool);
};


struct PortalObject {
    unsigned char sceneData[0x150];
    BSPortalGraphEntry* portalEntry;

    BSPortalGraphEntry* GetPortalEntry() const { return portalEntry; }
};

struct ShadowLightMap {
    unsigned char mapData[0x40];
    NiCamera* camera;
    BSShaderAccumulator* accumulator;
    unsigned char passData[4];
    int renderTarget;
    unsigned char cullingData[0x88];
    PortalObject* portalObject;

    BSShaderAccumulator* GetAccumulator() const { return accumulator; }
};

class NiTexture;
class BSLight : public NiRefObject {
public:
    unsigned char sceneData[8];
    unsigned int renderIndex;
    unsigned char visibilityData[0x9c];
    NiLight* light;
    unsigned char boundsData[0x88];
    BSGeometry* volume;
    unsigned char volumeData[8];
    NiTexture* projectedTexture;
    unsigned char localLightData[0x18];
    bool feature9;
    bool feature11;
    bool feature14;
    bool feature15;
    bool skipShadow;
    bool drawStencil;
    unsigned char featurePadding[2];
    unsigned int lightKind;
    BSLensFlareRenderData* lensFlare;
};

struct BSShadowLightVTable : NiRefObjectVTable {
    void* lightMethods[3];
    bool (*isSpot)(BSShadowLight*);
    void* shadowKind;
    bool (*isParabolic)(BSShadowLight*);
    bool (*isDualParabolic)(BSShadowLight*);
    void (*accumulate)(BSShadowLight*, BSCullingGroup*);
    void (*renderShadowMaps)(BSShadowLight*, unsigned int);
    void* mapMethods[3];
    bool (*updateCameras)(BSShadowLight*, const NiCamera*);
    void (*resetShadowDistances)(BSShadowLight*);
};

class BSShadowLight : public BSLight {
public:
    bool QIsGodrayEmitter() const;
    float QGodrayIntensity() const;
    bool IsSpot() { return ShadowMethods().isSpot(this); }
    bool IsParabolic() { return ShadowMethods().isParabolic(this); }
    bool IsDualParabolic() { return ShadowMethods().isDualParabolic(this); }
    bool UpdateCameras(const NiCamera* camera) { return ShadowMethods().updateCameras(this, camera); }
    void Accumulate(BSCullingGroup* group) { ShadowMethods().accumulate(this, group); }
    void RenderShadowMaps(unsigned int mask) { ShadowMethods().renderShadowMaps(this, mask); }

    unsigned char shadowMapCountData[8];
    ShadowLightMap* shadowMaps;
    unsigned char shadowData[0x34];
    bool drawVolumetricScattering;

protected:
    const BSShadowLightVTable& ShadowMethods() const {
        return GetMethodTable<BSShadowLightVTable>(*this);
    }
};

class BSShadowDirectionalLight : public BSShadowLight {
public:
    void AccumulateFromLists(BSCullingGroup&);
    void ResetShadowDistances() { ShadowMethods().resetShadowDistances(this); }
};

class BSShadowFrustumLight : public BSShadowLight {
public:
    void UpdateCameraFocused(const NiPoint3&, const NiPoint3&, const NiCamera*);

    unsigned char focusedShadowData[0x30];
    NiAVObject* focusVolume;
};

class ShadowSceneNode {
public:
    BSLight* GetAmbientLight(unsigned int) const;
    void UpdateQueuedLight(BSLight*);

    unsigned char sceneData[0x148];
    unsigned int pointLightCount;
    unsigned int shadowLightCount;
    unsigned int ambientLightCount;
    unsigned char pointListData[0x14];
    uint16_t pointListSize;
    unsigned char shadowListData[0x16];
    uint16_t shadowListSize;
    unsigned char ambientListData[0x16];
    uint16_t ambientListSize;
    unsigned char sunData[0x6e];
    BSShadowDirectionalLight* sun;
};

struct LightingOverride {
    unsigned char lightingData[0x210];
    BSLight* light;
};

class BSImagespaceShaderLensFlare {
public:
    static void QueueLight(BSLight*);
};

namespace BSGraphics {
class StructuredBuffer;
enum SetRenderTargetMode { kClearTarget = 0, kKeepTarget = 3 };
enum ClearDepthStencilTarget { kClearStencil = 2 };
enum TextureFilterMode { kPointFilter = 0 };
enum AlphaBlendMode { kBlendOff = 0, kBlendFocusedLighting = 3, kBlendAdditive = 5 };
enum AlphaBlendWriteMode { kWriteNone = 0, kWriteColor = 1, kWriteSecondary = 2 };
enum DepthStencilDepthMode { kDepthDefault = 3, kDepthReadOnly = 5 };
enum DepthStencilExtraMode { kStencilOff = 0, kStencilVolumeFront = 1, kStencilVolumeBack = 2,
    kStencilRegionFront = 3, kStencilRegionBack = 4, kStencilRegionLighting = 5, kStencilGlobalLighting = 6,
    kStencilResolve = 11, kStencilClear = 14 };
enum RasterStateCullMode { kCullNone = 0, kCullBack = 1, kCullFront = 2 };

class RenderTargetManager {
public:
    void SetCurrentRenderTarget(int, int, SetRenderTargetMode);
    void SetCurrentDepthStencilTarget(int, SetRenderTargetMode, int, bool);
    void SetCurrentViewportDefault();
    void SetCurrentViewportForceToRenderTargetDimensions();
    void SetCSTextureDepthStencil(unsigned int, int);
    void SetCSTextureRenderTarget(unsigned int, int, bool);
    void SetCSUnorderedAccessTarget(unsigned int, int);
};

class State {
public:
    void SetCameraData(const NiCamera*, bool, float, float);
};

class Renderer {
public:
    void SetComputeConstants(unsigned char*, unsigned int);
    void UpdateStructuredBuffer(StructuredBuffer*, const void*, unsigned int, unsigned int);
    void CSSetStructuredBufferUAV(unsigned int, StructuredBuffer*);
    void CSSetStructuredBufferSR(unsigned int, StructuredBuffer*);
    void Flush();
    void SetClearColor(float, float, float, float);
    void SetClearColor(const NiColor& color, float alpha) { SetClearColor(color.r, color.g, color.b, alpha); }
    void SetClearStencil(unsigned int);
    void ClearDepthStencil(ClearDepthStencilTarget);
    void AlphaBlendStateSetMode(AlphaBlendMode);
    void AlphaBlendStateSetWriteMode(AlphaBlendWriteMode);
    void DepthStencilStateSetDepthMode(DepthStencilDepthMode);
    void DepthStencilStateSetExMode(DepthStencilExtraMode);
    void RasterStateSetCullMode(RasterStateCullMode);
};

struct RendererShadowState {
    unsigned int dirty;
    unsigned char bindings[0x18];
    unsigned int computeTexturesDirty;
    unsigned char inputState[0x88];
    DepthStencilDepthMode depth;
    unsigned char depthState[4];
    DepthStencilExtraMode stencil;
    unsigned char stencilState[8];
    RasterStateCullMode cull;
    unsigned char rasterState[8];
    AlphaBlendMode blend;
    unsigned char blendState[4];
    AlphaBlendWriteMode write;
    unsigned char graphicsResources[0x44c];
    void* computeTextures[4];
    unsigned char cameraData[0x1e0];
    DirectX::XMMATRIX viewProjection;
};

struct RenderContext {
    unsigned char rendererData[0x1b70];
    RendererShadowState state;
};
static_assert(offsetof(RenderContext, state) == 0x1b70, "Render context shadow state");
static_assert(offsetof(RendererShadowState, viewProjection) == 0x720, "Shadow state camera matrix");

}


#pragma pack(push, 4)
class ImageSpaceTexture {
public:
    ImageSpaceTexture() : owned(false), texture(nullptr), renderTarget(-1), depthTarget(-1), cubeTarget(-1),
        arraySlice(0), mipLevel(0), useSRGB(false) {}
    ~ImageSpaceTexture();
    void SetTextureDepthBuffer(int);

    bool owned;
    unsigned char ownershipData[7];
    NiTexture* texture;
    int renderTarget;
    int depthTarget;
    int cubeTarget;
    unsigned int arraySlice;
    unsigned int mipLevel;
    bool useSRGB;
};
#pragma pack(pop)

class ImageSpaceEffect {
public:
    void SetTexture(int, ImageSpaceTexture*, BSGraphics::TextureFilterMode);

    unsigned char effectData[0x128];
};

struct ImageSpaceShaderPrefix {
    unsigned char shaderData[0x118];
};

class ImageSpaceVLSEffect : public ImageSpaceShaderPrefix, public ImageSpaceEffect {
public:
    BSShadowLight* scatteringLight;
};

struct ImageSpaceEffectTable {
    ImageSpaceEffect* effects[0xb0];
};

class ImageSpaceManager {
public:
    enum ImageSpaceEffectEnum { kVolumetricLight = 0xac };
    void RenderEffect(ImageSpaceEffectEnum, int, ImageSpaceEffectParam*);

    unsigned char managerData[0x18];
    ImageSpaceEffectTable* effects;
};

class ImageSpaceEffectVLS {
public:
    static bool SetEnabled(bool);
};

class ImageSpaceEffectVLSLight {
public:
    static void SetNewFrame();
};

namespace NVGodrays {
struct MediumSettings;
bool IsEnabled();
void BeginAccumulation(NiCamera*, unsigned int, unsigned int, MediumSettings*);
void SetupDepthPass();
void RenderVolume(BSShadowLight*, int);
void EndAccumulation();
}

namespace BSDFLightShaderCommonFeatures {
unsigned int ConvertFilterSettingToFeature(unsigned int);
}

namespace SettingHandlerMap {
void SettingUpdated(const Setting&);
}

extern SettingT<INIPrefSettingCollection> bComputeShaderDeferredTiledLighting;
extern void BSShaderAccumulator_ClearGroupPasses(BSShaderAccumulator*, unsigned int, char);
extern bool CullingJob_QBatchEnabled();
extern void BSShaderManager_SetCurrentAccumulator(BSShaderAccumulator*);
extern BSLight* ShadowSceneNode_GetLight_uint(ShadowSceneNode*, unsigned int);
extern BSShadowLight* ShadowSceneNode_GetShadowLight(ShadowSceneNode*, uint32_t);

extern NiCamera* DrawWorld_pCamera;
extern NiCamera* DrawWorld_pVisCamera;
extern NiCamera* BSShaderManager_spCamera;
extern NVGodrays::MediumSettings DrawWorld_kGodrayMediumSettings;
extern BSShaderAccumulator* DrawWorld_spDrawWorldAccum;
extern ShadowSceneNode* DrawWorld_pShadowSceneNode;
extern BSShadowFrustumLight** DrawWorld_spFocusLight;
extern BSGeometry* BSShaderManager_St_spClipVolumeGeom_m_pObject;
extern LightingOverride* BSShaderManager_St;
extern NiAVObject* DrawWorld_p1stPerson;
extern BSCullingGroup DrawWorld_kCullingGroup;
extern BSCullingGroup DrawWorld_kUmbraCullingGroup;
extern BSShader* BSDFLightShader_pInstance;
extern PortalObject* DrawWorld_pDrawWorldGeomListCullProc0;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern BSGraphics::State BSGraphics_gState;
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::RenderContext* BSGraphics_pDefaultContext;
extern __declspec(thread) BSGraphics::RenderContext* BSGraphics_pCurContext;
extern BSGraphics::StructuredBuffer* BSDFTiledLighting_pSBLightData[2];
extern BSGraphics::StructuredBuffer* BSDFTiledLighting_pSBLightIndices;
extern BSGraphics::StructuredBuffer* BSDFTiledLighting_pSBDepthBound;
extern BSComputeShader* BSDFTiledLighting_pDFTLCS;
extern unsigned int BSDFTiledLighting_uiNumLights[2];
extern uint32_t BSDFTiledLighting_uiBuffer;
extern unsigned int BSDFTiledLighting_uiThreads;
extern unsigned int BSDFTiledLighting_uiThreads_1;
extern unsigned int BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth;
extern unsigned int BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight;
extern unsigned int DrawWorld_uiCurrentFocusLightCount;
extern unsigned int BSDFLightShader_uiOrthoFilter;
extern unsigned int BSDFLightShader_uiNonOrthoFilter;
extern unsigned int BSShadowDirectionalLight_Compute_iDirShadowSplits_uValue_str;
extern unsigned int BSShaderManager_St_usDebugMode;
extern bool DrawWorld_bTiledLighting, BSShaderManager_St_ForceDisableGodrays, DrawWorld_bRenderGodrays, BSDFTiledLighting_bAmbientInTiled;
extern bool BSShaderManager_St_bDeferredRGBSpec, BSShaderManager_St_CharacterLightEnabled, DrawWorld_AnyActorsVisible, BSShaderManager_St_ForceDisableDirLights;
extern bool DrawWorld_bShadows, DrawWorld_bHasGodrays, DrawWorld_b1stPersonEnable;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio, DrawWorld_fFullFar, DrawWorld_fFullNear;
extern NiColor BSShaderManager_kBackgroundColor;
extern float DrawWorld_kGodrayPostSettings;
extern float NiColor_BLACK, NiColor_BLACK_g, NiColor_BLACK_b, BSShadowLight_fSunShadowBlend;
extern NiMatrix3 NiMatrix3_IDENTITY;
extern NiTransform BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;

namespace {
using namespace BSGraphics;

template <class T> inline T min(T a, T b) { return b < a ? b : a; }
template <class T> inline T max(T a, T b) { return a < b ? b : a; }

struct TiledLight {
    __m128 positionAndRadius;
    __m128 color;
    __m128 directionAndType;
};

struct TiledConstants {
    float nearPlane, farPlane, tilePitch, padding;
    float left, right, top, bottom;
    float lightCount, depthScale, tilesX, tilesY;
    float invWidth, invHeight, tileWidth, tileHeight;
    DirectX::XMMATRIX sunViewProjection;
};

static_assert(sizeof(TiledLight) == 0x30, "Tiled light stride");
static_assert(sizeof(TiledConstants) == 0x80, "Tiled compute constants");

struct RetainedObjects {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Clear() {
        if (allocator.data) {
            NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(allocator.data);
            const uint32_t count = array.size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~NiPointer<NiRefObject>();
            array.size = 0;
        }
    }
};

#define GET_SHADOW_STATE(output) RendererShadowState* output; if (RenderContext* context = BSGraphics_pCurContext) output = &context->state; else output = &BSGraphics_pDefaultContext->state

// These shadow-state setters update the cached value and its dirty group together.
#define SET_CACHED_STATE(field, value, mask) do { GET_SHADOW_STATE(state); if (state->field != (value)) { state->field = (value); state->dirty |= (mask); } } while (false)
#define SetDepth(value) SET_CACHED_STATE(depth, value, 4)
#define SetStencil(value) SET_CACHED_STATE(stencil, value, 4)
#define SetCull(value) SET_CACHED_STATE(cull, value, 8)
#define SetBlend(value) SET_CACHED_STATE(blend, value, 0x10)
#define SetWrite(value) SET_CACHED_STATE(write, value, 0x10)
#define ClearComputeTexture(slot) do { GET_SHADOW_STATE(state); if (state->computeTextures[slot]) { state->computeTexturesDirty |= 1u << (slot); state->computeTextures[slot] = nullptr; } } while (false)

inline void GetColumn(const NiMatrix3& matrix, int column, NiPoint3& result) {
    result.x = matrix.m_pEntry[column].v.x;
    result.y = matrix.m_pEntry[column].v.y;
    result.z = matrix.m_pEntry[column].v.z;
}

inline DirectX::XMMATRIX LoadTransform(const NiTransform& transform) {
    using namespace DirectX;
    const float* values = &transform.m_Rotate.m_pEntry[0].v.x;
    XMVECTOR rowX = _mm_load_ps(values);
    XMVECTOR rowY = _mm_load_ps(values + 4);
    XMVECTOR rowZ = _mm_load_ps(values + 8);
    const XMVECTOR translation = _mm_load_ps(values + 12);
    const XMVECTOR scale = _mm_shuffle_ps(translation, translation, _MM_SHUFFLE(3, 3, 3, 3));
    rowX = _mm_mul_ps(rowX, scale);
    rowY = _mm_mul_ps(rowY, scale);
    rowZ = _mm_mul_ps(rowZ, scale);
    __m128i position;
    _mm_store_si128(&position, _mm_or_si128(_mm_castps_si128(_mm_and_ps(translation, g_XMMask3)), g_XMIdentityR3));
    return XMMATRIX(rowX, rowY, rowZ, _mm_castsi128_ps(position));
}

inline void DrawPass(BSRenderPass& pass) {
    BSBatchRenderer::RenderPassImmediately(&pass, pass.technique, false);
}

#define IS_UNCOLORED(color) ((color).r == NiColor_BLACK && (color).g == NiColor_BLACK_g && (color).b == NiColor_BLACK_b)


const unsigned int stencilTechnique = 0x100;
const unsigned int ambientTechnique = 0x20000;
}

extern TiledLight BSDFTiledLighting_pLightDataList[2][625];
extern RetainedObjects DrawWorld_kAccumOneA, DrawWorld_kAccumTwoA, DrawWorld_kAccumNonShadowA;

namespace DrawWorld {
// src: PC_PDB_2019 0x1428529b0
void DeferredLightsImpl() {
    using namespace BSGraphics;
    const bool enableTiledLighting = DrawWorld_bTiledLighting;
    if (NVGodrays::IsEnabled() && !BSShaderManager_St_ForceDisableGodrays) {
        DrawWorld_bRenderGodrays = true;
        NVGodrays::BeginAccumulation(DrawWorld_pCamera, 1, 1, &DrawWorld_kGodrayMediumSettings);
        NVGodrays::SetupDepthPass();
        DrawWorld_spDrawWorldAccum->RenderGeometryGroup(0x16, false);
        BSShaderAccumulator_ClearGroupPasses(DrawWorld_spDrawWorldAccum, 0x16, false);
    } else {
        DrawWorld_bRenderGodrays = false;
    }
    ImageSpaceEffectVLS::SetEnabled(false);
    ImageSpaceEffectVLSLight::SetNewFrame();

    bool tiledAmbient = false;
    const bool hasFocusedShadows = DrawWorld_uiCurrentFocusLightCount > 0;
    if (enableTiledLighting) {
        BSGraphics_gState.SetCameraData(DrawWorld_pCamera, true, 0.0f, 1.0f);
        const float width = static_cast<float>(static_cast<unsigned int>(BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth * BSGraphics_gRenderTargetManager_fDynamicWidthRatio));
        const float height = static_cast<float>(static_cast<unsigned int>(BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight * BSGraphics_gRenderTargetManager_fDynamicHeightRatio));
        const unsigned int tileWidth = static_cast<int>(ceilf(width * 0.125f));
        unsigned int tilesX, tilesY;
        if (bComputeShaderDeferredTiledLighting.uValue.b) {
            bComputeShaderDeferredTiledLighting.uValue.b = true;
            SettingHandlerMap::SettingUpdated(bComputeShaderDeferredTiledLighting);
            BSDFTiledLighting_uiThreads = tilesX = tileWidth;
            BSDFTiledLighting_uiThreads_1 = tilesY = static_cast<int>(ceilf(height * 0.125f));
        } else {
            tilesY = BSDFTiledLighting_uiThreads_1;
            tilesX = BSDFTiledLighting_uiThreads;
        }
        if (tilesX && tilesY) {
            tiledAmbient = !hasFocusedShadows && !BSShaderManager_St_spClipVolumeGeom_m_pObject && DrawWorld_pShadowSceneNode->ambientLightCount == 0;
            // The general tiled technique does not consume the sun matrix.
            TiledConstants pcameraData;
            const NiCamera& camera = *DrawWorld_pCamera;
            pcameraData.nearPlane = camera.frustumNear;
            pcameraData.farPlane = camera.frustumFar;
            pcameraData.padding = 0.0f;
            pcameraData.tilePitch = static_cast<float>(tileWidth);
            pcameraData.left = camera.frustumLeft;
            pcameraData.right = camera.frustumRight;
            pcameraData.top = camera.frustumTop;
            pcameraData.bottom = camera.frustumBottom;
            pcameraData.lightCount = static_cast<float>(BSDFTiledLighting_uiNumLights[BSDFTiledLighting_uiBuffer]);
            pcameraData.depthScale = 1.0f;
            pcameraData.tilesX = static_cast<float>(tilesX);
            pcameraData.tilesY = static_cast<float>(tilesY);
            pcameraData.invWidth = 1.0f / width;
            pcameraData.invHeight = 1.0f / height;
            pcameraData.tileWidth = (camera.frustumRight - camera.frustumLeft) / pcameraData.tilesX;
            pcameraData.tileHeight = (camera.frustumTop - camera.frustumBottom) / pcameraData.tilesY;
            if (tiledAmbient) {
                using namespace DirectX;
                const XMMATRIX kworldtocolor = LoadTransform(BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x);
                GET_SHADOW_STATE(state);
                const XMMATRIX kviewtoworld = XMMatrixTranspose(state->viewProjection);
                pcameraData.sunViewProjection = XMMatrixMultiplyTranspose(kviewtoworld, kworldtocolor);
            }
            BSGraphics_gRenderer.SetComputeConstants(reinterpret_cast<unsigned char*>(&pcameraData), sizeof(pcameraData));
            BSGraphics_gRenderer.UpdateStructuredBuffer(BSDFTiledLighting_pSBLightData[BSDFTiledLighting_uiBuffer], BSDFTiledLighting_pLightDataList[BSDFTiledLighting_uiBuffer],
                sizeof(TiledLight), BSDFTiledLighting_uiNumLights[BSDFTiledLighting_uiBuffer]);
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, -1, kKeepTarget);
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, -1, kKeepTarget);
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(2, -1, kKeepTarget);
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(3, -1, kKeepTarget);
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(4, -1, kKeepTarget);
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(5, -1, kKeepTarget);
            BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, kKeepTarget, 0, false);
            BSGraphics_gRenderer.Flush();
            BSGraphics_gRenderTargetManager.SetCSTextureDepthStencil(0, 1);
            BSGraphics_gRenderer.CSSetStructuredBufferUAV(5, BSDFTiledLighting_pSBDepthBound);
            BSDFTiledLighting_pDFTLCS->Run(0, BSDFTiledLighting_uiThreads, BSDFTiledLighting_uiThreads_1, 1);
            BSGraphics_gRenderer.CSSetStructuredBufferUAV(5, nullptr);
            BSGraphics_gRenderer.CSSetStructuredBufferSR(5, BSDFTiledLighting_pSBDepthBound);
            BSGraphics_gRenderer.CSSetStructuredBufferSR(6, BSDFTiledLighting_pSBLightData[BSDFTiledLighting_uiBuffer]);
            BSGraphics_gRenderer.CSSetStructuredBufferUAV(7, BSDFTiledLighting_pSBLightIndices);
            const float lightCount = static_cast<float>(BSDFTiledLighting_uiNumLights[BSDFTiledLighting_uiBuffer]);
            const unsigned int lightBins = min(max(static_cast<unsigned int>(ceilf(sqrtf(lightCount))), 10u), 25u);
            BSDFTiledLighting_pDFTLCS->Run(lightBins - 7, BSDFTiledLighting_uiThreads, BSDFTiledLighting_uiThreads_1, 1);
            BSGraphics_gRenderer.CSSetStructuredBufferUAV(7, nullptr);
            BSGraphics_gRenderer.CSSetStructuredBufferSR(7, BSDFTiledLighting_pSBLightIndices);
            BSGraphics_gRenderTargetManager.SetCSTextureRenderTarget(1, 0x1a, false);
            BSGraphics_gRenderTargetManager.SetCSTextureRenderTarget(2, 0x1b, false);
            BSGraphics_gRenderTargetManager.SetCSTextureRenderTarget(3, 0x1d, false);
            BSGraphics_gRenderTargetManager.SetCSTextureRenderTarget(4, 0x1e, false);
            BSGraphics_gRenderTargetManager.SetCSUnorderedAccessTarget(0, 0x23);
            BSGraphics_gRenderTargetManager.SetCSUnorderedAccessTarget(1, 0x24);
            BSDFTiledLighting_pDFTLCS->Run(tiledAmbient ? 2u : 1u, BSDFTiledLighting_uiThreads, BSDFTiledLighting_uiThreads_1, 1);
            ClearComputeTexture(0);
            ClearComputeTexture(1);
            ClearComputeTexture(2);
            ClearComputeTexture(3);
            BSGraphics_gRenderer.CSSetStructuredBufferSR(5, nullptr);
            BSGraphics_gRenderer.CSSetStructuredBufferSR(7, nullptr);
            BSGraphics_gRenderer.CSSetStructuredBufferSR(6, nullptr);
            BSGraphics_gRenderTargetManager.SetCSUnorderedAccessTarget(0, -1);
            BSGraphics_gRenderTargetManager.SetCSUnorderedAccessTarget(1, -1);
            BSGraphics_gRenderer.Flush();
            BSDFTiledLighting_uiBuffer ^= 1;
        }
    } else {
        BSDFTiledLighting_uiNumLights[BSDFTiledLighting_uiBuffer] = 0;
    }
    BSDFTiledLighting_bAmbientInTiled = tiledAmbient;

    DrawWorld_p1stPerson->SetAppCulled(true);
    BSGraphics_gRenderer.SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    SetWrite(kWriteSecondary);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 0x21, kClearTarget);
    if (BSShaderManager_St_bDeferredRGBSpec)
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, 0x22, kClearTarget);
    else
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, -1, kKeepTarget);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(2, -1, kKeepTarget);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(3, -1, kKeepTarget);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(4, -1, kKeepTarget);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(5, -1, kKeepTarget);
    BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, kKeepTarget, 0, false);
    BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();

    if (BSShaderManager_St_CharacterLightEnabled && DrawWorld_AnyActorsVisible) {
        SetStencil(kStencilClear);
        SetWrite(kWriteNone);
        BSRenderPass clear(BSDFLightShader_pInstance, nullptr, static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->fullscreenGeometry,
            stencilTechnique, 0, nullptr);
        DrawPass(clear);
        BSBatchRenderer::EndPass();
        SetWrite(kWriteColor);
        SetStencil(kStencilOff);
    } else {
        BSGraphics_gRenderer.SetClearStencil(0);
        BSGraphics_gRenderer.Flush();
        BSGraphics_gRenderer.ClearDepthStencil(kClearStencil);
    }

    BSGraphics_gState.SetCameraData(DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
    BSGraphics_gRenderer.Flush();
    float clearColor[3];
    clearColor[0] = powf(BSShaderManager_kBackgroundColor.r, 2.2f);
    clearColor[1] = powf(BSShaderManager_kBackgroundColor.g, 2.2f);
    clearColor[2] = powf(BSShaderManager_kBackgroundColor.b, 2.2f);
    BSGraphics_gRenderer.SetClearColor(clearColor[0], clearColor[1], clearColor[2], 1.0f);
    SetWrite(kWriteColor);

    bool drawSun = true;
    if (BSShaderManager_St_ForceDisableDirLights)
        drawSun = false;
    BSShadowDirectionalLight* sun = DrawWorld_pShadowSceneNode->sun;
    BSLight* psunlight = sun;
    if (DrawWorld_bShadows) {
        if (!CullingJob_QBatchEnabled()) {
            sun->UpdateCameras(DrawWorld_pVisCamera);
            sun->AccumulateFromLists(DrawWorld_kCullingGroup);
        }
        SetBlend(kBlendOff);
        BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
        BSGraphics_gRenderer.Flush();
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, -1, kKeepTarget);
        sun->RenderShadowMaps(7);
        if (DrawWorld_bRenderGodrays && sun->QIsGodrayEmitter() &&
            sun->QGodrayIntensity() > 0.01f && DrawWorld_kGodrayPostSettings > 0.01f) {
            NVGodrays::RenderVolume(sun, -1);
            DrawWorld_bHasGodrays = true;
        }
    } else {
        sun->ResetShadowDistances();
    }

    // Directional light, including stencil-bounded overrides and focused shadows.
    if (drawSun) {
        BSGraphics_gState.SetCameraData(DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
        BSShaderManager_spCamera = DrawWorld_pCamera;
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 0x21, kKeepTarget);
        if (BSShaderManager_St_bDeferredRGBSpec)
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, 0x22, kKeepTarget);
        BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, kKeepTarget, 0, false);
        BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
        BSShaderManager_SetCurrentAccumulator(DrawWorld_spDrawWorldAccum);

        unsigned int technique = 0x201;
        if (DrawWorld_bShadows) {
            technique = BSDFLightShaderCommonFeatures::ConvertFilterSettingToFeature(BSDFLightShader_uiOrthoFilter) | 0x202;
            if (BSShadowDirectionalLight_Compute_iDirShadowSplits_uValue_str == 3)
                technique |= 0x8000000;
        }
        if (!tiledAmbient && !hasFocusedShadows && (!DrawWorld_bShadows || DrawWorld_uiCurrentFocusLightCount == 0) &&
            DrawWorld_pShadowSceneNode->ambientLightCount == 0)
            technique |= ambientTechnique;

        if (BSShaderManager_St_spClipVolumeGeom_m_pObject && !DrawWorld_bShadows && BSShaderManager_St->light) {
            BSLight* plocalsunlight = BSShaderManager_St->light;
            BSRenderPass region(BSDFLightShader_pInstance, nullptr, BSShaderManager_St_spClipVolumeGeom_m_pObject, technique | 0x2000000, 1, &plocalsunlight);
            region.technique |= stencilTechnique;
            region.flags.noBatch = false;
            SetStencil(kStencilRegionFront);
            SetCull(kCullNone);
            SetBlend(kBlendOff);
            SetWrite(kWriteNone);
            DrawPass(region);

            SetStencil(kStencilRegionBack);
            SetCull(kCullFront);
            SetBlend(kBlendAdditive);
            if (!IS_UNCOLORED(plocalsunlight->light->diffuse) || (technique & ambientTechnique)) {
                SetWrite(kWriteColor);
                region.technique &= ~stencilTechnique;
            }
            DrawPass(region);
            BSBatchRenderer::EndPass();
            SetCull(kCullBack);
            SetWrite(kWriteColor);
            if (!IS_UNCOLORED(psunlight->light->diffuse) || (technique & ambientTechnique)) {
                SetStencil(kStencilRegionLighting);
                SetBlend(kBlendAdditive);
                BSRenderPass tempfullpass(BSDFLightShader_pInstance, nullptr, static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->fullscreenGeometry,
                    technique, 1, &psunlight);
                tempfullpass.flags.noBatch = false;
                DrawPass(tempfullpass);
                BSBatchRenderer::EndPass();
            }
            SetStencil(kStencilOff);
        } else if (!IS_UNCOLORED(psunlight->light->diffuse) || (technique & ambientTechnique)) {
            if (BSShadowLight_fSunShadowBlend > 0.0f && DrawWorld_bShadows)
                technique |= 0x1000000;
            SetStencil(kStencilGlobalLighting);
            SetBlend(kBlendAdditive);
            BSRenderPass fullScreen(BSDFLightShader_pInstance, nullptr, static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->fullscreenGeometry,
                technique, 1, &psunlight);
            fullScreen.flags.noBatch = false;
            DrawPass(fullScreen);
            BSBatchRenderer::EndPass();
            SetStencil(kStencilOff);
            SetBlend(kBlendOff);
        }

        if (DrawWorld_bShadows && DrawWorld_uiCurrentFocusLightCount) {
            const NiMatrix3& rotate = sun->shadowMaps->camera->local.m_Rotate;
            NiPoint3 klightdir, klightup;
            GetColumn(rotate, 0, klightdir);
            GetColumn(rotate, 1, klightup);
            for (unsigned int i = 0; i < DrawWorld_uiCurrentFocusLightCount; ++i) {
                if (BSShaderManager_St_bDeferredRGBSpec)
                    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, -1, kKeepTarget);
                BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
                DrawWorld_spFocusLight[i]->UpdateCameraFocused(klightdir, klightup, DrawWorld_pCamera);
                DrawWorld_spFocusLight[i]->Accumulate(nullptr);
                if (DrawWorld_spFocusLight[i]->shadowMaps->GetAccumulator()->QPassesWithinRange(1, 0, 0xffffffff)) {
                    DrawWorld_spFocusLight[i]->RenderShadowMaps(0xff);
                    BSGraphics_gState.SetCameraData(DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
                    BSShaderManager_spCamera = DrawWorld_pCamera;
                    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 0x21, kKeepTarget);
                    BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
                    if (BSShaderManager_St_bDeferredRGBSpec)
                        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, 0x22, kKeepTarget);
                    BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, kKeepTarget, 0, false);
                    BSShaderManager_SetCurrentAccumulator(DrawWorld_spDrawWorldAccum);
                    const unsigned int focusedTechnique =
                        BSDFLightShaderCommonFeatures::ConvertFilterSettingToFeature(BSDFLightShader_uiOrthoFilter) | 0x50202;
                    BSLight* plightarray[2] = { psunlight, DrawWorld_spFocusLight[i] };
                    BSGeometry* volume = DrawWorld_spFocusLight[i]->volume;
                    if (volume)
                        volume->IncRefCount();
                    BSRenderPass focused(BSDFLightShader_pInstance, nullptr, volume, focusedTechnique, 2, plightarray);
                    if (volume)
                        volume->DecRefCount();
                    focused.technique |= stencilTechnique;
                    focused.flags.group = 0;
                    focused.flags.noBatch = false;

                    SetStencil(kStencilVolumeFront);
                    SetCull(kCullNone);
                    SetWrite(kWriteNone);
                    SetBlend(kBlendOff);
                    BSGraphics_gRenderer.Flush();
                    DrawPass(focused);
                    focused.technique &= ~stencilTechnique;
                    SetStencil(kStencilVolumeBack);
                    SetCull(kCullFront);
                    SetWrite(kWriteColor);
                    SetBlend(kBlendFocusedLighting);
                    BSGraphics_gRenderer.Flush();
                    DrawPass(focused);
                    BSBatchRenderer::EndPass();
                    SetStencil(kStencilOff);
                    SetCull(kCullBack);
                    SetWrite(kWriteColor);
                }
                NiAVObject* volume = DrawWorld_spFocusLight[i]->focusVolume;
                DrawWorld_kCullingGroup.Add(volume, volume->worldBound, 0);
            }
            SetStencil(kStencilOff);
            SetCull(kCullBack);
            SetWrite(kWriteColor);
        }
    }

    if (BSShaderManager_St_CharacterLightEnabled && DrawWorld_AnyActorsVisible) {
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 0x21, kKeepTarget);
        if (BSShaderManager_St_bDeferredRGBSpec)
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, 0x22, kKeepTarget);
        BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
        SetDepth(kDepthReadOnly);
        SetStencil(kStencilResolve);
        SetBlend(kBlendAdditive);
        BSRenderPass resolve(BSDFLightShader_pInstance, nullptr, static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->fullscreenGeometry, 0x4000000, 0, nullptr);
        resolve.flags.noBatch = false;
        DrawPass(resolve);
        BSBatchRenderer::EndPass();
        SetDepth(kDepthDefault);
        SetStencil(kStencilOff);
        SetBlend(kBlendOff);
    }

    // Ambient volumes and the screen-space ambient pass share the lighting targets.
    if (hasFocusedShadows || (DrawWorld_bShadows && DrawWorld_uiCurrentFocusLightCount > 0) || DrawWorld_pShadowSceneNode->ambientLightCount > 0) {
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 0x21, kKeepTarget);
        if (BSShaderManager_St_bDeferredRGBSpec)
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, 0x22, kKeepTarget);
        BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, kKeepTarget, 0, false);
        BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
        if (DrawWorld_pShadowSceneNode->ambientLightCount > 0) {
            for (unsigned int i = 0; i < DrawWorld_pShadowSceneNode->ambientListSize; ++i) {
                BSLight* plight = DrawWorld_pShadowSceneNode->GetAmbientLight(i);
                if (plight->renderIndex == 0xff || (DrawWorld_bTiledLighting && plight->renderIndex == 0xfe))
                    continue;
                BSGeometry* volume = plight->volume;
                if (volume)
                    volume->IncRefCount();
                BSRenderPass ambient(BSDFLightShader_pInstance, nullptr, volume, ambientTechnique, 1, &plight);
                if (volume)
                    volume->DecRefCount();
                ambient.technique |= stencilTechnique;
                ambient.flags.noBatch = false;
                SetStencil(kStencilRegionFront);
                SetCull(kCullNone);
                SetWrite(kWriteNone);
                SetBlend(kBlendOff);
                DrawPass(ambient);
                ambient.technique &= ~stencilTechnique;
                SetStencil(kStencilRegionBack);
                SetCull(kCullFront);
                SetWrite(kWriteColor);
                SetBlend(kBlendAdditive);
                DrawPass(ambient);
            }
            SetStencil(kStencilOff);
            SetCull(kCullBack);
            SetWrite(kWriteColor);

            if (BSShaderManager_St_spClipVolumeGeom_m_pObject && !DrawWorld_bShadows && BSShaderManager_St->light) {
                BSLight* plocalsunlight = BSShaderManager_St->light;
                BSRenderPass tempvpass(BSDFLightShader_pInstance, nullptr, BSShaderManager_St_spClipVolumeGeom_m_pObject,
                    ambientTechnique | 0x2000000, 1, &plocalsunlight);
                tempvpass.technique |= stencilTechnique;
                tempvpass.flags.noBatch = false;
                SetStencil(kStencilRegionFront);
                SetCull(kCullNone);
                SetWrite(kWriteNone);
                SetBlend(kBlendOff);
                DrawPass(tempvpass);
                tempvpass.technique &= ~stencilTechnique;
                SetStencil(kStencilRegionBack);
                SetCull(kCullFront);
                SetWrite(kWriteColor);
                SetBlend(kBlendAdditive);
                DrawPass(tempvpass);
                BSBatchRenderer::EndPass();
            }

            SetStencil(kStencilRegionLighting);
            SetBlend(kBlendAdditive);
            BSRenderPass rest(BSDFLightShader_pInstance, nullptr, static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->fullscreenGeometry, ambientTechnique, 0, nullptr);
            rest.flags.noBatch = false;
            DrawPass(rest);
            BSBatchRenderer::EndPass();
        } else if (!tiledAmbient) {
            SetStencil(kStencilGlobalLighting);
            SetBlend(kBlendAdditive);
            BSRenderPass global(BSDFLightShader_pInstance, nullptr, static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->fullscreenGeometry, ambientTechnique, 0, nullptr);
            global.flags.noBatch = false;
            DrawPass(global);
            BSBatchRenderer::EndPass();
        }
    }
    SetStencil(kStencilOff);

    // Stencilled light volumes break up the immediate point-light batch.
    if (DrawWorld_pShadowSceneNode->pointLightCount > 0) {
        BSDFLightShader* shader = static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5));
        bool newBatch = true;
        for (unsigned int i = 0; i < DrawWorld_pShadowSceneNode->pointListSize; ++i) {
            BSLight* plight = ShadowSceneNode_GetLight_uint(DrawWorld_pShadowSceneNode, i);
            if (plight->renderIndex == 0xff || (DrawWorld_bTiledLighting && plight->renderIndex == 0xfe))
                continue;
            bool useStencil = plight->drawStencil;
            unsigned int technique = 4;
            if (plight->lightKind == 6)
                technique = 0x400;
            if (plight->feature11)
                technique |= 0x800;
            else if (plight->feature9)
                technique |= 0x200;
            if (plight->feature14)
                technique |= 0x4000;
            if (plight->feature15)
                technique |= 0x8000;
            if (plight->projectedTexture)
                technique |= 0x1000;
            BSGeometry* volume = plight->volume;
            if (volume)
                volume->IncRefCount();
            BSRenderPass point(BSDFLightShader_pInstance, nullptr, volume, technique, 1, &plight);
            if (volume)
                volume->DecRefCount();
            point.flags.noBatch = false;
            if (useStencil) {
                BSBatchRenderer::EndPass();
                point.technique |= stencilTechnique;
                SetStencil(kStencilVolumeFront);
                SetCull(kCullNone);
                SetWrite(kWriteNone);
                SetBlend(kBlendOff);
                BSGraphics_gRenderer.Flush();
                DrawPass(point);
                point.technique &= ~stencilTechnique;
                SetStencil(kStencilVolumeBack);
                SetCull(kCullFront);
                SetWrite(kWriteColor);
                SetBlend(kBlendAdditive);
                BSGraphics_gRenderer.Flush();
                DrawPass(point);
                BSBatchRenderer::EndPass();
                newBatch = true;
            } else {
                shader->SetupPointLightGeometry(plight, point.technique, newBatch);
                BSBatchRenderer::Draw(&point);
                newBatch = false;
            }
            if (BSShaderManager_St_usDebugMode == 0x20) {
                SetBlend(kBlendAdditive);
                BSGeometry* sphere = static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->debugSphere;
                sphere->world.m_Translate = plight->light->world.m_Translate;
                sphere->world.m_fScale = plight->light->radius;
                sphere->world.m_Rotate = NiMatrix3_IDENTITY;
                BSRenderPass* debug = sphere->shaderProperty->GetRenderPasses(sphere, 0xff, DrawWorld_spDrawWorldAccum)->first;
                DrawPass(*debug);
            }
            if (plight->lensFlare)
                BSImagespaceShaderLensFlare::QueueLight(plight);
        }
        BSBatchRenderer::EndPass();
        SetCull(kCullBack);
        SetDepth(kDepthDefault);
        SetStencil(kStencilOff);
        SetBlend(kBlendOff);
        BSShaderManager::GetShader(5)->RestoreGeometry(nullptr);
    }

    // Recheck queued shadow lights against the current camera and portal visibility.
    if (DrawWorld_pShadowSceneNode->shadowLightCount) {
        for (unsigned int i = 0; i < DrawWorld_pShadowSceneNode->shadowListSize; ++i) {
            BSLight* plight = ShadowSceneNode_GetShadowLight(DrawWorld_pShadowSceneNode, i);
            BSShadowLight* shadow = static_cast<BSShadowLight*>(plight);
            if ((plight->light->flags & 1) || plight->skipShadow || !shadow->UpdateCameras(DrawWorld_pCamera))
                continue;
            PortalObject* portal = shadow->shadowMaps->portalObject;
            if (!portal || !portal->portalEntry || !DrawWorld_pDrawWorldGeomListCullProc0->GetPortalEntry()->GetHasSharedVisibleRoom(portal->portalEntry))
                continue;
            DrawWorld_pShadowSceneNode->UpdateQueuedLight(shadow);
            if (plight->renderIndex == 0xff || (plight->light->flags & 1))
                continue;
            shadow->Accumulate(&DrawWorld_kCullingGroup);

            if (shadow->shadowMaps->renderTarget != -1) {
                unsigned int technique = shadow->IsDualParabolic() ? 8 : (shadow->IsParabolic() ? 0x10 : 0x20);
                technique |= BSDFLightShaderCommonFeatures::ConvertFilterSettingToFeature(BSDFLightShader_uiNonOrthoFilter);
                if (plight->feature11)
                    technique |= 0x800;
                else if (plight->feature9)
                    technique |= 0x200;
                if (plight->feature14)
                    technique |= 0x4000;
                if (plight->feature15)
                    technique |= 0x8000;
                if (plight->projectedTexture)
                    technique |= 0x1000;
                BSGeometry* volume = shadow->volume;
                if (volume) {
                    volume->IncRefCount();
                    volume->DecRefCount();
                }
                const bool useStencil = plight->drawStencil;
                {
                    BSRenderPass shadowed(BSDFLightShader_pInstance, nullptr, volume, technique, 1, &plight);
                    shadowed.flags.group = 0;
                    shadowed.flags.noBatch = false;
                    BSGraphics_gRenderer.AlphaBlendStateSetMode(kBlendOff);
                    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, -1, kKeepTarget);
                    shadow->RenderShadowMaps(0xff);
                    if (DrawWorld_bRenderGodrays && shadow->QIsGodrayEmitter() && shadow->IsSpot() &&
                        shadow->QGodrayIntensity() > 0.01f && DrawWorld_kGodrayPostSettings > 0.01f) {
                        NVGodrays::RenderVolume(shadow, -1);
                        DrawWorld_bHasGodrays = true;
                    }
                    BSGraphics_gState.SetCameraData(DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
                    BSShaderManager_spCamera = DrawWorld_pCamera;
                    BSGraphics_gRenderer.DepthStencilStateSetDepthMode(kDepthReadOnly);
                    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 0x21, kKeepTarget);
                    if (BSShaderManager_St_bDeferredRGBSpec)
                        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, 0x22, kKeepTarget);
                    BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, kKeepTarget, 0, false);
                    BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
                    BSGraphics_gRenderer.Flush();

                    if (useStencil) {
                        shadowed.technique |= stencilTechnique;
                        BSGraphics_gRenderer.DepthStencilStateSetExMode(kStencilVolumeFront);
                        BSGraphics_gRenderer.RasterStateSetCullMode(kCullNone);
                        BSGraphics_gRenderer.AlphaBlendStateSetWriteMode(kWriteNone);
                        BSGraphics_gRenderer.AlphaBlendStateSetMode(kBlendOff);
                        BSGraphics_gRenderer.Flush();
                        DrawPass(shadowed);
                        shadowed.technique &= ~stencilTechnique;
                        BSGraphics_gRenderer.DepthStencilStateSetExMode(kStencilVolumeBack);
                        BSGraphics_gRenderer.AlphaBlendStateSetWriteMode(kWriteColor);
                        BSGraphics_gRenderer.Flush();
                    }
                    BSGraphics_gRenderer.RasterStateSetCullMode(kCullFront);
                    BSGraphics_gRenderer.AlphaBlendStateSetMode(kBlendAdditive);
                    DrawPass(shadowed);
                    BSBatchRenderer::EndPass();
                    BSGraphics_gRenderer.DepthStencilStateSetExMode(kStencilOff);

                    if (BSShaderManager_St_usDebugMode == 0x20) {
                        volume->world.m_Translate = plight->light->world.m_Translate;
                        if (shadow->IsSpot()) {
                            volume->world.m_fScale = 1.0f;
                            volume->SetWorldRotate(plight->light->world.m_Rotate);
                        } else {
                            volume->world.m_fScale = plight->light->radius;
                            volume->SetWorldRotate(NiMatrix3_IDENTITY);
                        }
                        DrawPass(*(volume->shaderProperty->GetRenderPasses(volume, 0xff, DrawWorld_spDrawWorldAccum)->first));
                    }
                }
                if (shadow->drawVolumetricScattering && shadow->IsSpot()) {
                    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, -1, kKeepTarget);
                    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, -1, kKeepTarget);
                    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(2, -1, kKeepTarget);
                    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(3, -1, kKeepTarget);
                    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(4, -1, kKeepTarget);
                    BSGraphics_gRenderer.DepthStencilStateSetDepthMode(kDepthReadOnly);
                    BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, kKeepTarget, 0, false);
                    BSGraphics_gRenderer.Flush();
                    {
                        ImageSpaceEffect* slice = ImageSpaceManager_pInstance->effects->effects[0xaa];
                        static_cast<ImageSpaceVLSEffect*>(slice)->scatteringLight = shadow;
                        ImageSpaceTexture depthtex;
                        depthtex.SetTextureDepthBuffer(1);
                        slice->SetTexture(1, &depthtex, kPointFilter);
                    }
                    static_cast<ImageSpaceVLSEffect*>(ImageSpaceManager_pInstance->effects->effects[0xab])->scatteringLight = shadow;
                    static_cast<ImageSpaceVLSEffect*>(ImageSpaceManager_pInstance->effects->effects[0xac])->scatteringLight = shadow;
                    ImageSpaceManager_pInstance->RenderEffect(ImageSpaceManager::kVolumetricLight, 0, nullptr);
                    static_cast<ImageSpaceVLSEffect*>(ImageSpaceManager_pInstance->effects->effects[0xad])->scatteringLight = shadow;
                    static_cast<ImageSpaceVLSEffect*>(ImageSpaceManager_pInstance->effects->effects[0xaf])->scatteringLight = shadow;
                    ImageSpaceEffectVLS::SetEnabled(true);
                }
            }
            if (plight->lensFlare)
                BSImagespaceShaderLensFlare::QueueLight(plight);
        }
        BSShaderManager::GetShader(5)->RestoreGeometry(nullptr);
    }

    SetBlend(kBlendOff);
    NVGodrays::EndAccumulation();
    DrawWorld_kCullingGroup.Cleanup(true, true);
    DrawWorld_kUmbraCullingGroup.Cleanup(true, true);
    DrawWorld_kAccumOneA.Clear();
    DrawWorld_kAccumTwoA.Clear();
    DrawWorld_kAccumNonShadowA.Clear();
    if (DrawWorld_b1stPersonEnable)
        DrawWorld_p1stPerson->SetAppCulled(false);
}
}

#undef IS_UNCOLORED
#undef ClearComputeTexture
#undef SetWrite
#undef SetBlend
#undef SetCull
#undef SetStencil
#undef SetDepth
#undef SET_CACHED_STATE
#undef GET_SHADOW_STATE
}   // namespace ns_DrawWorld_DeferredLightsImpl
#pragma pop_macro("ClearComputeTexture")
#pragma pop_macro("GET_SHADOW_STATE")
#pragma pop_macro("IS_UNCOLORED")
#pragma pop_macro("NDEBUG")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
#pragma pop_macro("SET_CACHED_STATE")
#pragma pop_macro("SetBlend")
#pragma pop_macro("SetCull")
#pragma pop_macro("SetDepth")
#pragma pop_macro("SetStencil")
#pragma pop_macro("SetWrite")

// @f4 0x142855e60  bsshader/DrawWorld.cpp:3699
namespace ns_DrawWorld_DeferredComposite {
class ImageSpaceManager;




// Offsets below are the ones this function reads; the names of the last two fields are inferred.
class BSDFCompositeShader : public BSShader {
public:
  char cTechniqueState[8];
  BSGeometry *pScreenGeometry; // 0x120
};

class BSRenderPass {
public:
  BSRenderPass(BSShader *apShader, BSShaderProperty *apProperty, BSGeometry *apGeometry, unsigned int auiPassEnum,
               unsigned char aucNumLights, BSLight **appLights);
  ~BSRenderPass();
  char cLinks[0x48];       // not decoded here
  unsigned int uiPassEnum; // 0x48
  unsigned char ucFlags;   // 0x4c (inferred)
  unsigned char ucNumLights;
  unsigned char ucLODMode; // 0x4e (inferred)
  char cTail[0x11];
};

class ImageSpaceEffectParam {
public:
  virtual ~ImageSpaceEffectParam() {}
};

class BSImagespaceShaderCopyParam : public ImageSpaceEffectParam {
public:
  BSImagespaceShaderCopyParam() : bPointSample(true) {}
  bool bPointSample; // 0x8 (name inferred)
};

class ImageSpaceEffect {
public:
  struct EffectDesc;
  virtual ~ImageSpaceEffect();
  virtual void Render(BSTriShape *apTriShape, ImageSpaceEffectParam *apParam);
  virtual void SetupTechnique(ImageSpaceEffectParam *apParam, bool abCompute, unsigned int auiIndex, EffectDesc *apDesc);
  virtual void Setup(ImageSpaceManager *apManager, ImageSpaceEffectParam *apParam);
  virtual void Shutdown();
  virtual void BorrowTextures(ImageSpaceEffectParam *apParam);
  virtual void ReturnTextures();
  virtual void UpdateComputeShaderParam(unsigned int auiIndex);
  virtual bool IsActive();
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {};

// The effect in slot 71 keeps an enable byte at 0x121 (class and field names inferred).
class ImageSpaceEffectOption : public ImageSpaceEffect {
public:
  char cEffectState[0x119];
  bool bEnabled; // 0x121
};


class ImageSpaceManager {
public:
  ImageSpaceEffect *GetEffect(int aiEffect) const { return pEffectList.GetAt(aiEffect); }
  BSImagespaceShader *GetShaderEffect(int aiEffect) const { return static_cast<BSImagespaceShader *>(GetEffect(aiEffect)); }
  NiPointer<BSTriShape> GetDynamicScreenTriShape() const { return spDynamicScreenTriShape; }
  void RenderEffect(int aiEffect, ImageSpaceEffectParam *apParam) {
    BSImagespaceShader *pShader = GetShaderEffect(aiEffect);
    pShader->Render(GetDynamicScreenTriShape(), apParam);
  }

  int ScissorRect[4];
  NiTPrimitiveArray<ImageSpaceEffect *> pEffectList;
  BSTriShape *spScreenTriShape, *spScreenTriShapeColors, *spDynamicScreenTriShape;
};

namespace BSGraphics {
class State;
class Renderer;
class RenderTargetManager;

// The part of the per-thread render state this function touches (field names inferred).
struct RendererShadowState {
  unsigned int uiStateUpdateFlags;
  char cShaderState[0x14];
  unsigned int uiPSTextureDirtyFlags; // 0x18
  char cRenderState[0xc8 - 0x1c];
  unsigned int uiAlphaBlendMode; // 0xc8
  unsigned int uiPad0cc;
  unsigned int uiDepthStencilDepthMode; // 0xd0
  char cTextureState[0x3a0 - 0xd4];
  unsigned int uiPSTextureFilterMode[16]; // 0x3a0
};
struct Context {
  char cDeviceData[0x1b70];
  RendererShadowState ShadowState;
};
} // namespace BSGraphics

extern BSGraphics::Context *BSGraphics_pDefaultContext;
extern __declspec(thread) BSGraphics::Context *BSGraphics_pCurContext;

static inline BSGraphics::RendererShadowState &CurrentShadowState() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
}
static inline unsigned int GetDepthStencilDepthMode() { return CurrentShadowState().uiDepthStencilDepthMode; }
static inline void SetDepthStencilDepthMode(unsigned int auiMode) {
  BSGraphics::RendererShadowState &rState = CurrentShadowState();
  if (rState.uiDepthStencilDepthMode != auiMode) {
    rState.uiStateUpdateFlags |= 0x10;
    rState.uiDepthStencilDepthMode = auiMode;
  }
}
static inline void SetAlphaBlendMode(unsigned int auiMode) {
  BSGraphics::RendererShadowState &rState = CurrentShadowState();
  if (rState.uiAlphaBlendMode != auiMode) {
    rState.uiStateUpdateFlags |= 0x10;
    rState.uiAlphaBlendMode = auiMode;
  }
}
static inline void SetTextureFilterMode(unsigned int auiStage, unsigned int auiMode) {
  BSGraphics::RendererShadowState &rState = CurrentShadowState();
  if (rState.uiPSTextureFilterMode[auiStage] != auiMode) {
    rState.uiPSTextureDirtyFlags |= 1 << auiStage;
    rState.uiPSTextureFilterMode[auiStage] = auiMode;
  }
}

struct BSBatchRendererState {
  char cPassState[0x1c];
  int iCount; // 0x1c (inferred)
};
class BSShaderAccumulator {
public:
  char cAccumulationState[0x478];
  BSBatchRendererState *pDecalState; // 0x478 (inferred)
};
class ShadowSceneNode {
public:
  char cSceneState[0x2f8];
  float fFogAmount; // 0x2f8 (inferred)
};

extern BSGraphics::State BSGraphics_gState;
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern unsigned int DrawWorld_CompositeThreadStage;
extern NiCamera *DrawWorld_pCamera;
extern BSShaderAccumulator *DrawWorld_spDrawWorldAccum;
extern ShadowSceneNode *DrawWorld_pShadowSceneNode;
extern ImageSpaceManager *ImageSpaceManager_pInstance;
extern BSShader *BSDFCompositeShader_pInstance;
extern bool BSShaderManager_St_ScreenSpaceReflectionsEnabled, BSShaderManager_St_ForceDisableSSR, BSShaderManager_St_ScreenSpaceSubsurfaceScatteringEnabled, DrawWorld_bTiledLighting, DrawWorld_hasWaterPrepass, BSWaterShader_bUnderWater, DrawWorld_b1stPersonEnable;
extern float DrawWorld_fFullFar, DrawWorld_fFullNear;
extern int ImageSpaceEffectTemporalAA_MaskS;

extern void BSDFCompositeShaderEnvmapAccumulator_CopyPendingTexturesToArray();
extern void BSThreadStagesManager_SetThreadStage(unsigned int auiStage);
extern void BSGraphics_State_SetCameraData(BSGraphics::State *self, const NiCamera *apCamera, bool aAddJitter, float aDepthNear,
                          float aDepthFar);
extern bool BSShaderAccumulator_GetPassesInGroup(BSShaderAccumulator *self, int aiGroup);
extern void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics::RenderTargetManager *self, int aIndex, int aRenderTarget, int aMode);
extern void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(BSGraphics::RenderTargetManager *self, int aDepthStencilTarget, int aMode, int aSlice,
                          bool abUseHTILE);
extern void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(BSGraphics::RenderTargetManager *self);
extern BSShader *BSShaderManager_GetShader(int aiShaderIndex);
extern bool BSBatchRenderer_RenderPassImmediately(BSRenderPass *apRenderpass, unsigned int uicurrentPass, bool abAlphaPass);
extern void BSBatchRenderer_EndPass();
extern void BSShaderAccumulator_RenderGeometryGroup(BSShaderAccumulator *self, unsigned int auiGeometryGroup, bool abAlphaPass);
extern void BSGraphics_RenderTargetManager_AcquireDepthStencil(BSGraphics::RenderTargetManager *self, int aDepthTarget);
extern void BSGraphics_Renderer_SetClearColor(BSGraphics::Renderer *self, float r, float g, float b, float a);
extern void BSGraphics_RenderTargetManager_ReleaseDepthStencil(BSGraphics::RenderTargetManager *self, int aDepthTarget);
extern void BSGraphics_RenderTargetManager_AcquireRenderTarget(BSGraphics::RenderTargetManager *self, int aRenderTarget);
extern void BSGraphics_RenderTargetManager_ReleaseRenderTarget(BSGraphics::RenderTargetManager *self, int aRenderTarget);
extern void BSGraphics_Renderer_RestorePreviousClearColor(BSGraphics::Renderer *self);
extern void BSGraphics_RenderTargetManager_SetTextureRenderTarget_TextureAddressMode(BSGraphics::RenderTargetManager *self, unsigned int aStage, int aRenderTarget, int aMode,
                          bool aCopy);
// Departs from the PDB (SyncDepthTarget(int)): the call site passes a second argument, so the address is shared
// with a two-parameter function.
extern void BSGraphics_RenderTargetManager_SyncRenderTarget(BSGraphics::RenderTargetManager *self, int aDepthTarget, bool abSecond);
extern void DrawWorld_Restore1stPersonToWorld();

namespace DrawWorld {
// src: PC_PDB_2019 0x142855e60
void DeferredComposite() {
  BSDFCompositeShaderEnvmapAccumulator_CopyPendingTexturesToArray();
  BSThreadStagesManager_SetThreadStage(DrawWorld_CompositeThreadStage);
  BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, 0.0f, 1.0f);
  bool bDecals = BSShaderAccumulator_GetPassesInGroup(DrawWorld_spDrawWorldAccum, 10);
  bool bSSR = BSShaderManager_St_ScreenSpaceReflectionsEnabled && !BSShaderManager_St_ForceDisableSSR;
  bool bWetness = BSShaderManager_St_ScreenSpaceSubsurfaceScatteringEnabled;
  bool bSplit = bSSR || bWetness;
  if (bSplit)
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 2, ::BSGraphics::SRTM_NO_CLEAR);
  else
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 1, ::BSGraphics::SRTM_NO_CLEAR);
  BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, ::BSGraphics::SRTM_NO_CLEAR);
  BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, ::BSGraphics::SRTM_NO_CLEAR, 0, false);
  BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
  unsigned int uiFlags = 8;
  if (!bSplit) {
    uiFlags |= 0x20;
    if (!bDecals)
      uiFlags |= 0x40;
    if (ImageSpaceManager_pInstance->GetEffect(69)->IsActive() || ImageSpaceManager_pInstance->GetEffect(70)->IsActive() ||
        static_cast<ImageSpaceEffectOption *>(ImageSpaceManager_pInstance->GetEffect(71))->bEnabled)
      uiFlags |= 0x200;
  }
  if (DrawWorld_pShadowSceneNode->fFogAmount > 0.0f)
    uiFlags |= 0x20000;
  if (DrawWorld_bTiledLighting)
    uiFlags |= 0x10000;
  if (bWetness)
    uiFlags |= 0x80;
  BSRenderPass temppass(BSDFCompositeShader_pInstance, 0, static_cast<BSDFCompositeShader *>(BSShaderManager_GetShader(6))->pScreenGeometry,
                        uiFlags, 0, 0);
  temppass.ucLODMode = 0;
  BSBatchRenderer_RenderPassImmediately(&temppass, temppass.uiPassEnum, false);
  BSBatchRenderer_EndPass();
  if (bDecals) {
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
    unsigned int uiOldDepthMode = GetDepthStencilDepthMode();
    SetDepthStencilDepthMode(9);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 30, ::BSGraphics::SRTM_NO_CLEAR);
    BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDrawWorldAccum, 21, false);
    SetDepthStencilDepthMode(uiOldDepthMode);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, -1, ::BSGraphics::SRTM_NO_CLEAR);
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, 0.0f, 1.0f);
    if (ImageSpaceEffectTemporalAA_MaskS == 0)
      ImageSpaceEffectTemporalAA_MaskS = 2;
  } else {
    if (ImageSpaceEffectTemporalAA_MaskS < 1 || ImageSpaceEffectTemporalAA_MaskS > 4 || ImageSpaceEffectTemporalAA_MaskS == 2)
      ImageSpaceEffectTemporalAA_MaskS = 0;
  }
  if (bSSR) {
    BSGraphics_RenderTargetManager_AcquireDepthStencil(&BSGraphics_gRenderTargetManager, 2);
    bool bHadDecals = DrawWorld_hasWaterPrepass;
    DrawWorld_hasWaterPrepass = DrawWorld_spDrawWorldAccum->pDecalState && DrawWorld_spDrawWorldAccum->pDecalState->iCount != 0;
    int iDepthMode = (bHadDecals || DrawWorld_hasWaterPrepass) ? 0 : 3;
    BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, 0.0f);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 4, ::BSGraphics::SRTM_NO_CLEAR);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, 8, ::BSGraphics::SRTM_CLEAR);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 2, iDepthMode, 0, false);
    if (DrawWorld_hasWaterPrepass) {
      BSImagespaceShader *pCopy = ImageSpaceManager_pInstance->GetShaderEffect(76);
      BSImagespaceShaderCopyParam copyParam;
      pCopy->Render(ImageSpaceManager_pInstance->GetDynamicScreenTriShape(), &copyParam);
      BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDrawWorldAccum, 11, false);
    }
    ImageSpaceManager_pInstance->RenderEffect(195, 0);
    BSGraphics_RenderTargetManager_ReleaseDepthStencil(&BSGraphics_gRenderTargetManager, 2);
    SetAlphaBlendMode(0);
    SetDepthStencilDepthMode(2);
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, 0.0f, 1.0f);
    ImageSpaceManager_pInstance->RenderEffect(196, 0);
    BSGraphics_RenderTargetManager_AcquireRenderTarget(&BSGraphics_gRenderTargetManager, 6);
    ImageSpaceManager_pInstance->RenderEffect(197, 0);
    ImageSpaceManager_pInstance->RenderEffect(198, 0);
    BSGraphics_RenderTargetManager_ReleaseRenderTarget(&BSGraphics_gRenderTargetManager, 6);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 1, ::BSGraphics::SRTM_NO_CLEAR);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, ::BSGraphics::SRTM_NO_CLEAR);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, ::BSGraphics::SRTM_NO_CLEAR, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
    BSGraphics_Renderer_RestorePreviousClearColor(&BSGraphics_gRenderer);
  } else {
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 1, ::BSGraphics::SRTM_NO_CLEAR);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, ::BSGraphics::SRTM_NO_CLEAR);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, ::BSGraphics::SRTM_NO_CLEAR, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
  }
  BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, false, DrawWorld_fFullNear, DrawWorld_fFullFar);
  if (bSplit) {
    unsigned int uiFogFlags = 0x20;
    if (!bDecals)
      uiFogFlags |= 0x40;
    if (bSSR)
      uiFogFlags |= 0x800;
    if (bWetness) {
      uiFogFlags |= 0x100;
      BSGraphics_RenderTargetManager_SetTextureRenderTarget_TextureAddressMode(&BSGraphics_gRenderTargetManager, 15, 40, ::BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T, false);
      SetTextureFilterMode(15, 0);
    }
    if (DrawWorld_bTiledLighting)
      uiFogFlags |= 0x10000;
    if (ImageSpaceManager_pInstance->GetEffect(69)->IsActive() || ImageSpaceManager_pInstance->GetEffect(70)->IsActive() ||
        static_cast<ImageSpaceEffectOption *>(ImageSpaceManager_pInstance->GetEffect(71))->bEnabled)
      uiFogFlags |= 0x200;
    if (uiFogFlags) {
      BSRenderPass temppassfog(BSDFCompositeShader_pInstance, 0,
                               static_cast<BSDFCompositeShader *>(BSShaderManager_GetShader(6))->pScreenGeometry, uiFogFlags, 0,
                               0);
      temppassfog.ucLODMode = 0;
      BSBatchRenderer_RenderPassImmediately(&temppassfog, temppassfog.uiPassEnum, false);
      BSBatchRenderer_EndPass();
    }
  }
  if (bDecals) {
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
    BSRenderPass temppass(BSDFCompositeShader_pInstance, 0, static_cast<BSDFCompositeShader *>(BSShaderManager_GetShader(6))->pScreenGeometry,
                          BSWaterShader_bUnderWater ? 0x8040 : 0x40, 0, 0);
    temppass.ucLODMode = 0;
    BSBatchRenderer_RenderPassImmediately(&temppass, temppass.uiPassEnum, false);
    BSBatchRenderer_EndPass();
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 1, ::BSGraphics::SRTM_NO_CLEAR);
    BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDrawWorldAccum, 10, false);
    BSGraphics_RenderTargetManager_SyncRenderTarget(&BSGraphics_gRenderTargetManager, 2, false);
  }
  BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
  if (DrawWorld_b1stPersonEnable)
    DrawWorld_Restore1stPersonToWorld();
}
} // namespace DrawWorld
}   // namespace ns_DrawWorld_DeferredComposite
