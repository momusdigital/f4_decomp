// Functions of bsshader/shaders/BSDFLightShader in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiAVObject.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <DirectXMath.h>
#include <math.h>
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "shared/BSShader.h"
#include "types/D3D11_VIEWPORT.h"
#include "types/D3D11_MAPPED_SUBRESOURCE.h"
#include "types/ID3D11Resource.h"
#include "types/BSLensFlareRenderData.h"
#include "types/BSGeometry.h"
#include "types/ImageSpaceBaseData.h"
#include "types/ImageSpaceData.h"
#include "types/ID3D11PixelShader.h"
#include "types/ID3D11Buffer.h"
#include "types/ImageSpaceModData.h"

// @f4 0x1428c0780  bsshader/shaders/BSDFLightShader.cpp:272
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NDEBUG")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSDFLightShader_SetupGeometry {
struct NiTexture;
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// PC_PDB_2019 supplies the light layouts and the names kcolor, ktoview, kxfer, fsplitdistcache,
// kfrust, kworld, klightproj, kinvview and krect. The helpers and local types are reconstructed.
// Our names cover the inline helpers and accessors, shortened fields, shape values and other locals.
// ShadowViewport, ShadowMaps, ShaderVector, AmbientTransforms and Accumulator are local views.
// Q14: compile the inline matrix loads without the debug assertion path.
#define NDEBUG
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
struct ID3D11VertexShader;
enum D3D11_MAP { D3D11_MAP_WRITE_DISCARD = 4 };
struct ID3D11DeviceContext {
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void VSSetConstantBuffers();
    virtual void PSSetShaderResources();
    virtual void PSSetShader();
    virtual void PSSetSamplers();
    virtual void VSSetShader();
    virtual void DrawIndexed();
    virtual void Draw();
    virtual long Map(ID3D11Resource *pResource, unsigned Subresource, D3D11_MAP MapType, unsigned MapFlags,
                     D3D11_MAPPED_SUBRESOURCE *pMappedResource);
};


using namespace DirectX;

class NiColor {
  public:
    float red, green, blue;
    NiColor() {}
    NiColor(float r, float g, float b) { red = r; green = g; blue = b; }
    NiColor &operator*=(float scale) {
        red *= scale;
        green *= scale;
        blue *= scale;
        return *this;
    }
    NiColor operator*(float scale) const { NiColor result(*this); result *= scale; return result; }
};

// Q14: read aligned rows and the packed translation and scale through vector references.
inline const XMVECTOR &RotationRow(const NiTransform &transform, unsigned row) {
    return *reinterpret_cast<const XMVECTOR *>(&transform.m_Rotate.m_pEntry[row]);
}
inline const XMVECTOR &PositionScale(const NiTransform &transform) {
    return *reinterpret_cast<const XMVECTOR *>(&transform.m_Translate);
}
struct NiFrustum {
    float left, right, top, bottom, nearPlane, farPlane;
    bool orthographic;
};
// Q14: use a four-scalar constructor for the ratio and individual fields for the frustum and limits.
struct ShaderVector {
    ShaderVector(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    float x, y, z, w;
};
struct NiCamera : NiAVObject {
    float m_aafWorldToCam[4][4];
    NiFrustum m_kViewFrustum;
};
// Q14: copy each atlas rectangle by value and compute the width and horizontal center separately.
template<class T> struct NiRect {
    T left, right, top, bottom;
    T Width() const { return right - left; }
    float CenterX() const { return (right + left) * 0.5f; }
};
typedef NiRect<unsigned> ShadowViewport;
struct NiLight : NiAVObject {
    NiColor m_kAmb, m_kDiff, m_kSpec;
    float m_fDimmer;
    XMVECTOR ModelBound;
    void *m_pvRendererData;
};
struct NiDirectionalLight : NiLight {
    NiPoint3 m_kWorldDir;
};
struct NiPointLight : NiLight {
    float m_fAtten0, m_fAtten1, m_fAtten2;
    // Q14: access the three adjacent attenuation coefficients as one point through the light getter.
    const NiPoint3 &Attenuation() const { return *reinterpret_cast<const NiPoint3 *>(&m_fAtten0); }
};

struct ShadowMapData;
struct BSLight : NiRefObject {
    virtual void SetLight(NiLight *light);
    virtual bool IsShadowLight() const;
    virtual void GetProjection(unsigned index, XMFLOAT4X4A &projection) const;
    float fLODDimmer, fLuminance;
    unsigned usFrustumCull;
    XMFLOAT4X4A kGoboProjection;
    NiMatrix3 kShapeRotation;
    // Q14: use aligned vector references for the local box axes and the directional Y axis.
    const XMVECTOR &ShapeRow(unsigned row) const {
        return *reinterpret_cast<const XMVECTOR *>(&kShapeRotation.m_pEntry[row]);
    }
    NiPoint3A bPointPosition;
    union {
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];
    };
    NiPointer<NiLight> spLight;
    struct FadeNodes {
        void *head, *tail;
        uint32_t count;
        void *allocator;
    } lFadeNodeList;
    BSSpinLock FadeNodeListLock;
    void *kGeomListFence;
    struct PointerArray {
        BSTArrayHeapAllocator storage;
        BSTArrayBase count;
    };
    PointerArray kMultiboundRooms, kPortals, kProcessedNodes;
    void *pPortalGraph, *pCullingProcess, *spGeometry;
    NiPointer<NiCamera> spCamera;
    struct NiTexture *spGoboTexture;
    unsigned uiAddFadeNodeLock, LensFlareLastFrame, LensFlareFrameCount, LensFlareIndex;
    bool bPointLight, bAmbientLight, bDynamicLight, bPortalStrict;
    bool bShowDebugTexture, bAffectLand, bAffectWater, bLODFade;
    bool bSpecular, bAttenuationOnly, bIgnoreRoughness, bIgnoreRim, bOccluded, bStencilVolume, bTemporary;
    enum eShape { Point = 2, Hemisphere = 3, Box = 5, Cone = 6 };
    eShape kShape;
    BSLensFlareRenderData* pLensFlare;
};
namespace BSGraphics {
class Texture;
}
struct NiTexture : NiRefObject {
    const char *m_kName;
    unsigned uiFlags;
    NiTexture *m_pkPrev, *m_pkNext;
    void *spStream;
    BSGraphics::Texture *pRendererTexture;
};
struct NiPlane {
    NiPoint3 m_kNormal;
    float m_fConstant;
};
struct ShadowMapData {
    XMFLOAT4X4A kProjection;
    NiPointer<NiCamera> spCamera;
    void *spAccumulator;
    int iShadowMap, iShadowMapIndex;
    struct NiFrustumPlanes {
        NiPlane m_akCullingPlanes[6];
        unsigned m_uiActivePlanes, m_uiBasePlaneStates;
        unsigned m_Pad[2];
    } kClipPlanes;
    float fUnitsPerTexel;
    int iUnitsPerTexel;
    ShadowViewport kShadowMapRect;
    void *pCullingProcess;
    bool bVisible, bClearRenderTarget, bResolveRenderTarget;
};
struct BSShadowLight : BSLight {
    unsigned uiShadowMapCount;
    // Q14: use the shared buffer accessor for indexed maps.
    struct ShadowMaps {
        BSTArrayHeapAllocator storage;
        BSTArrayBase count;
        ShadowMapData &operator[](unsigned index) {
            return static_cast<ShadowMapData *>(storage.QBuffer())[index];
        }
        // Q14: read frusta directly from the map array through the camera smart pointer.
        const NiFrustum &Frustum(unsigned index) const {
            return static_cast<const ShadowMapData *>(storage.data)[index].spCamera->m_kViewFrustum;
        }
    } lShadowMapData;
    unsigned uiMaskIndex, uiAccumulationIndex;
    PointerArray kSceneAccumA;
    float fShadowBias;
    bool bVolumetricLight;
    float fVolumetricLightIntensity;
    bool bIsGodrayEmitter;
    float fGodrayIntensity, fGodrayNearClipDistance;
    unsigned uiGodrayGridResolution;
    ShadowViewport kProjectedBoundingBox;
};
struct BSShadowDirectionalLight : BSShadowLight {
    NiPoint3A kSunVector, kLastSunVector;
    float fSunUpdate;
    __declspec(align(16)) NiPoint3A kLastViewVector, kLastViewPos;
    float fsplits[4];
};
struct Accumulator : NiRefObject {
    NiCamera *camera;
};
struct RenderTargetProperties {
    unsigned uiWidth, uiHeight, eFormat, uiMultiSample;
    bool bCopyable, bSupportUnorderedAccess, bAllowMipGeneration, bForceLinear;
    int iMipLevel;
    unsigned uiTextureTarget;
    bool bEnableFastClear;
};
struct DepthTargetProperties {
    unsigned uiWidth, uiHeight, uiArraySize, uiMultiSample;
    int iAlias;
    bool bSampleable, bHTILE, Stencil, Use16BitsDepth;
};
struct CubeTargetProperties {
    unsigned uiWidth, uiHeight, eFormat, uiMultiSample;
    bool bSampleable;
    int iAlias, i360Alias, i360Group, i360TileHeight;
};
namespace BSGraphics {
enum class TextureAddressMode : int {};
enum class TextureFilterMode : int {};
struct RenderTargetManager {
    RenderTargetProperties color[100];
    DepthTargetProperties depth[12];
    CubeTargetProperties cube;
    uint32_t colorIDs[100], depthIDs[12], cubeID;
    float dynamicWidthRatio, dynamicHeightRatio;
    // Q14: use both singleton accessors and the depth property getter.
    static RenderTargetManager &GetSingleton();
    const DepthTargetProperties &GetDepthProperties(int target) const { return depth[target]; }
    // Q14: read atlas width through the getter in both branches and depth height through its getter twice.
    unsigned QDepthHeight(int target) const { return GetDepthProperties(target).uiHeight; }
    unsigned QDepthWidth(int target) const { return GetDepthProperties(target).uiWidth; }
    float QDynamicWidthRatio() const { return dynamicWidthRatio; }
    float QDynamicHeightRatio() const { return dynamicHeightRatio; }
    unsigned QCurrentRenderTargetWidth() const;
    unsigned QCurrentRenderTargetHeight() const;
    void SetTextureRenderTarget(unsigned slot, int target, bool useSRGB);
    void SetTextureDepth(unsigned slot, int target);
    void SetTextureDepth(unsigned slot, int target, TextureAddressMode addressMode);
    void SetCurrentViewportDefault();
};
}
using BSGraphics::RenderTargetManager;
static_assert(offsetof(BSShadowDirectionalLight, fsplits) == 0x250, "cascade layout");
static_assert(offsetof(RenderTargetManager, depth) == 0xc80 && sizeof(DepthTargetProperties) == 0x18,
              "OG depth target layout");
class BSRenderPass {
  public:
    void *pCommandBuffer, *pShader, *pShaderProperty;
    NiAVObject *pGeometry;
    void *pInstanceGroupPass, *pDebrisInstanceGroupPass;
    BSLight **ppSceneLights;
    BSRenderPass *pNext, *pPassGroupNext;
    unsigned uiPassEnum;
    unsigned char eAccumulationHint, ucExtraParam, ucLODMode;
    bool bFirstPerson;
    unsigned char ucNumLights;
};
struct TechniqueMap {
    uint64_t unk00;
    unsigned unk08, capacity, freeCount, freeIndex;
    void *sentinel;
    uint64_t allocatorState;
    void *entries;
};
class BSDFLightShader : public BSShader {
  public:
    virtual void SetupGeometry(BSRenderPass *apCurrentPass);
    unsigned uiCurrentTechniqueID;
    unsigned uiCurrentDecl;
    BSGeometry* spScreenShape;
    BSGeometry* spSphereShape;
    BSGeometry* spHemisphereShape;
    BSGeometry* spBoxShape;
};
static_assert(sizeof(BSDFLightShader) == 320, "Deferred light shader layout");
static_assert(offsetof(BSDFLightShader, uiCurrentTechniqueID) == 280, "Deferred light technique");
namespace BSGraphics {
class ConstantGroup {
  public:
    ID3D11Buffer *pBuffer;
    float *pData;
    bool DataIsCpuWorkBuffer;
    void Map();
};
class PixelShader {
  public:
    uint32_t uiID;
    ID3D11PixelShader *pShader;
    ConstantGroup ConstantBuffers[3];
    unsigned char ConstantTable[32];
};
class VertexShader {
  public:
    uint32_t uiID;
    ID3D11VertexShader *pShader;
    uint32_t uiByteCodeSize;
    ConstantGroup ConstantBuffers[3];
    uint64_t uiShaderDesc;
    unsigned char ConstantTable[32];
};
enum class ConstantGroupLevel : int { Geometry = 2 };
enum class RasterStateCullMode : int {};
enum class DepthStencilDepthMode : int {};
class Renderer {
  public:
    static Renderer &GetSingleton();
    ConstantGroup *GetShaderConstantGroup(VertexShader *shader, ConstantGroupLevel level);
    ConstantGroup *GetShaderConstantGroup(PixelShader *shader, ConstantGroupLevel level);
    void RasterStateSetCullMode(RasterStateCullMode mode);
    void DepthStencilStateSetDepthMode(DepthStencilDepthMode mode);
    void SetTextureMode(unsigned slot, TextureAddressMode addressMode, TextureFilterMode filterMode);
    void SetTexture(unsigned slot, Texture *texture);
    void FlushConstantGroup(ConstantGroup *vertex, ConstantGroup *pixel);
    void ApplyConstantGroupVSPS(ConstantGroup *vertex, ConstantGroup *pixel, ConstantGroupLevel level);
};
}
using BSGraphics::ConstantGroup;
using BSGraphics::PixelShader;
using BSGraphics::VertexShader;

struct RendererShadowState {
    uint32_t stateFlags, vsResourceBits, vsSamplerBits, dsResourceBits, dsSamplerBits;
    uint32_t psResourceBits, psSamplerBits, csResourceBits, csSamplerBits, csUAVBits;
    bool readOnlyDepth, readOnlyStencil, usesIndexBuffer;
    int targets[8], depthStencil, depthSlice, cubeTarget, cubeView;
    int setTargetMode[8], setDepthMode, setCubeMode, currentTarget, currentDepth, currentCube;
    D3D11_VIEWPORT viewport;
    uint32_t depthMode, stencilMode, extraMode, stencilRef, fillMode, cullMode, biasMode, scissorMode;
    uint32_t blendMode, alphaToCoverage, writeMode;
    bool alphaTest;
    float alphaTestRef;
    unsigned vsAddress[16], vsFilter[16];
    void *vsTexture[16];
    unsigned vsMinLOD[16], dsAddress[16], dsFilter[16];
    void *dsTexture[16];
    unsigned dsMinLOD[16], psAddress[16], psFilter[16];
    void *psTexture[16];
    unsigned psMinLOD[16], csAddress[16], csFilter[16];
    void *csTexture[16];
    unsigned csMinLOD[16];
    void *csUAV[8], *vsBuffers[3], *psBuffers[3], *dsBuffers[3], *hsBuffers[3];
    uint64_t vertexDesc;
    void *currentVS, *currentDS, *currentHS, *currentPS;
    uint32_t topology;
    XMVECTOR posAdjust, previousPosAdjust;
    NiRect<float> kViewPort;
    NiPoint2 kViewDepthRange;
    XMVECTOR viewUp, viewRight, viewDir;
    XMMATRIX view, projection, viewProjection;
    void SetSampler(unsigned slot, unsigned address, unsigned filter) {
        // Q14: compute the sampler bit once for both state changes.
        const unsigned bit = 1u << slot;
        if (psAddress[slot] != address) {
            psAddress[slot] = address;
            psSamplerBits |= bit;
        }
        // Q14: read the current filter into a local before comparing it.
        const unsigned previousFilter = psFilter[slot];
        if (previousFilter != filter) {
            psFilter[slot] = filter;
            psSamplerBits |= bit;
        }
    }
};

static_assert(sizeof(BSShader) == 0x118, "shader layout");
static_assert(offsetof(BSRenderPass, ucNumLights) == 0x50, "Render pass layout");
static_assert(sizeof(NiAVObject) == 0x120, "scene object layout");
static_assert(offsetof(BSLight, bAmbientLight) == 0x171 && offsetof(BSLight, bLODFade) == 0x177 &&
              offsetof(BSLight, bStencilVolume) == 0x17d, "light flags");
static_assert(offsetof(BSLight, kShapeRotation) == 0x60 && offsetof(BSLight, fSpotParam) == 0xa0, "shape layout");
static_assert(offsetof(BSShadowLight, lShadowMapData) == 0x198, "map array");
static_assert(offsetof(NiLight, m_kSpec) == 0x138 && offsetof(NiLight, m_fDimmer) == 0x144, "light parameters");
static_assert(sizeof(NiLight) == 0x170, "light source layout");
static_assert(offsetof(BSLight, fLODDimmer) == 0x10 && offsetof(BSLight, spLight) == 0xb8 && offsetof(BSLight, kShape) == 0x180, "scene light layout");
static_assert(sizeof(ShadowMapData) == 0xf0 && offsetof(ShadowMapData, kShadowMapRect) == 0xd0, "shadow map layout");
static_assert(offsetof(BSShadowLight, fShadowBias) == 0x1d0, "shadow light layout");
static_assert(offsetof(RendererShadowState, view) == 0x720 && offsetof(RendererShadowState, posAdjust) == 0x6b0,
              "view layout");
static_assert(offsetof(VertexShader, ConstantTable) == 0x68 && offsetof(PixelShader, ConstantTable) == 0x58,
              "program layouts");

namespace BSGraphics {
class Context {
  public:
    ID3D11DeviceContext *deferredContext;
    ID3D11Buffer *shaderConstantBuffers[541];
    ID3D11Buffer *vsTechnique[20], *vsMaterial[10], *vsGeometry[28];
    ID3D11Buffer *hsTechnique[20], *hsMaterial[10], *hsGeometry[20];
    ID3D11Buffer *dsTechnique[20], *dsMaterial[10], *dsGeometry[20];
    ID3D11Buffer *psTechnique[36], *psMaterial[20], *psGeometry[40];
    ID3D11Buffer *csTechnique[20], *csMaterial[20], *csGeometry[34];
    ID3D11Buffer *alphaTest, *perFrame, *compute, *instanceTransform;
    ConstantGroup misc;
    RendererShadowState shadowState;
    ConstantGroup &GetConstantBuffer(VertexShader *shader, ConstantGroupLevel level);
    ConstantGroup &GetConstantBuffer(PixelShader *shader, ConstantGroupLevel level);
};
}
static_assert(offsetof(BSGraphics::Context, shadowState) == 0x1b70, "graphics context layout");
static_assert(offsetof(RenderTargetManager, dynamicWidthRatio) == 0xf88, "OG render target ratios");

extern __declspec(thread) ID3D11DeviceContext *BSGraphics_pContext;
extern __declspec(thread) BSGraphics::Context *BSGraphics_pCurContext;
extern BSGraphics::Context *BSGraphics_pDefaultContext;
extern VertexShader *BSShader_pCurrentVertexShader;
extern PixelShader *BSShader_pCurrentPixelShader;
extern XMMATRIX BSGraphics_Renderer_GetShaderConstantPointer_tmp;
extern XMMATRIX BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
extern const XMVECTOR xmm_3f7ffffe3f7ffffe3f7ffffe3f7ffffe;

extern RenderTargetManager BSGraphics_gRenderTargetManager;
inline RenderTargetManager &RenderTargetManager::GetSingleton() { return BSGraphics_gRenderTargetManager; }
extern BSGraphics::Renderer BSGraphics_gRenderer;
inline BSGraphics::Renderer &BSGraphics::Renderer::GetSingleton() { return BSGraphics_gRenderer; }
extern char ImageSpaceEffectHDR_spAdaptedLight;
extern float BSShadowLight_fFadeDistanceSquared, BSShadowLight_fDirShadowDistance, BSShadowLight_fDepthBiasScale, BSShadowLight_fSunShadowBlend, BSShadowLight_fSecondSplitBiasScale;
static_assert(offsetof(ImageSpaceData, kModData) + 16 * sizeof(float) == 0x98, "directional scale field");
struct AmbientTransforms {
    NiTransform directional, local;
    const NiTransform &QDirectionalAmbientTransform() const { return directional; }
    const NiTransform &QLocalDirectionalAmbientTransform() const { return local; }
};
extern AmbientTransforms BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
extern XMVECTOR BSShaderManager_St_CharacterLightParams_r;
extern NiCamera *BSShaderManager_spMainCamera;
extern ImageSpaceData *ImageSpaceManager_pInstance;
// The code at this address returns the current accumulator.
extern Accumulator *BSShaderManager_GetCurrentAccumulator();
extern int ImageSpaceEffectHDR_spAdaptedLight_iRenderTarget;
namespace BSDFLightShaderVertexConstants {
unsigned GetSize(unsigned constant);
}
extern uint32_t BSDFLightShaderPixelConstants_GetSize(unsigned, unsigned);
extern uint32_t ImageSpaceTexture_GetRenderTarget(void *);
namespace BSGraphics {
void CheckCurrentThread();
}
inline void ConstantGroup::Map() {
    if (pBuffer) {
        // Q14: keep a named map result for each shader stage.
        D3D11_MAPPED_SUBRESOURCE mapped;
        BSGraphics_pContext->Map(pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
        pData = static_cast<float *>(mapped.pData);
    }
}
inline ConstantGroup *BSGraphics::Renderer::GetShaderConstantGroup(VertexShader *shader, ConstantGroupLevel level) {
    CheckCurrentThread();
    ConstantGroup *group = &BSGraphics_pCurContext->GetConstantBuffer(shader, level);
    group->Map();
    return group;
}
inline ConstantGroup *BSGraphics::Renderer::GetShaderConstantGroup(PixelShader *shader, ConstantGroupLevel level) {
    CheckCurrentThread();
    ConstantGroup *group = &BSGraphics_pCurContext->GetConstantBuffer(shader, level);
    group->Map();
    return group;
}
inline RendererShadowState *CurrentState() {
    RendererShadowState *state;
    if (BSGraphics::Context *context = BSGraphics_pCurContext)
        state = &context->shadowState;
    else
        state = &BSGraphics_pDefaultContext->shadowState;
    return state;
}

// Offset 0xff sends unused constants to the scratch matrix for that stage.
// Q14: use current-program accessors and inline the typed constant lookups and color stores.
inline VertexShader *CurrentVS() { return BSShader_pCurrentVertexShader; }
inline PixelShader *CurrentPS() { return BSShader_pCurrentPixelShader; }
inline bool HasPixelConstant(unsigned constant) {
    return CurrentPS()->ConstantTable[constant] != 0xff;
}
template <class T> __forceinline T &PixelConstant(ConstantGroup *group, unsigned constant, unsigned technique) {
    BSDFLightShaderPixelConstants_GetSize(constant, technique);
    const unsigned char offset = CurrentPS()->ConstantTable[constant];
    return offset != 0xff ? *reinterpret_cast<T *>(group->pData + offset) : *reinterpret_cast<T *>(&BSGraphics_Renderer_GetShaderConstantPointer_tmp_2);
}
__forceinline XMMATRIX &WorldViewProjConstant(ConstantGroup *group) {
    BSDFLightShaderVertexConstants::GetSize(0);
    const unsigned char offset = CurrentVS()->ConstantTable[0];
    return offset != 0xff ? *reinterpret_cast<XMMATRIX *>(group->pData + offset) : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
}

inline XMVECTOR SwapXW(FXMVECTOR vector) {
    return XM_PERMUTE_PS(vector, _MM_SHUFFLE(0, 2, 1, 3));
}
// Q14: keep both shuffles inside the helper so each coordinate transform runs once.
inline XMVECTOR SetW(FXMVECTOR vector, FXMVECTOR w) {
    return SwapXW(_mm_move_ss(SwapXW(vector), w));
}
inline float GammaToLinear(float value) {
    return powf(value, 2.2f);
}
inline NiColor GammaToLinear(const NiColor &kcolor) {
    return NiColor(GammaToLinear(kcolor.red), GammaToLinear(kcolor.green), GammaToLinear(kcolor.blue));
}
__forceinline void SetLightColor(float *constants, const NiColor &diffuse, float dimmer) {
    NiColor kcolor;
    kcolor = GammaToLinear(diffuse);
    kcolor *= dimmer;
    constants[0] = kcolor.red;
    constants[1] = kcolor.green;
    constants[2] = kcolor.blue;
    constants[3] = 0.0f;
}
// Q14: fetch both factors here and apply fade before dimmer in separate color products.
__forceinline void SetLightColor(float *constants, const NiLight &light, const BSLight &sceneLight) {
    const NiColor &diffuse = light.m_kDiff;
    const float dimmer = light.m_fDimmer, fade = sceneLight.fLODDimmer;
    NiColor kcolor;
    kcolor = GammaToLinear(diffuse);
    kcolor = kcolor * fade;
    kcolor = kcolor * dimmer;
    constants[0] = kcolor.red;
    constants[1] = kcolor.green;
    constants[2] = kcolor.blue;
    constants[3] = 0.0f;
}
inline void ScaleConstant(float *constants, float scale) {
    for (unsigned i = 0; i < 4; ++i)
        constants[i] *= scale;
}
inline float ViewToDeviceDepth(float depth, float farPlane, float nearPlane) {
    const float inverseRange = 1.0f / (farPlane - nearPlane);
    const float nearOffset = farPlane * nearPlane * inverseRange;
    return (depth * farPlane * inverseRange - nearOffset) / depth;
}
inline XMVECTOR FarDeviceDepth(const NiFrustum &frustum) {
    float depth = ViewToDeviceDepth(frustum.farPlane, frustum.farPlane, frustum.nearPlane);
    if (depth >= 0.99999988f)
        depth = 0.99999988f;
    return XMVectorReplicate(depth);
}
// The full screen quad keeps its position and is moved to one depth.
inline XMMATRIX ScreenMatrix(FXMVECTOR depth) {
    // Q14: set W in the screen constructor with the permute macro.
    const XMMATRIX screen(g_XMIdentityR0, g_XMIdentityR1,
                          XM_PERMUTE_PS(_mm_move_ss(SwapXW(g_XMIdentityR2), depth), _MM_SHUFFLE(0, 2, 1, 3)),
                          g_XMIdentityR3);
    return screen;
}
// PC_PDB_2019 identifies this conversion as BSShaderUtil::GetXMFromNi.
// Q14: keep the conversion visible at all four sites and build rows in the order 1, 0, 3, 2.
// @f4-second-body 0x142833970
XMMATRIX BSShaderUtil_GetXMFromNi(const NiTransform &transform) {
    XMVECTOR position = PositionScale(transform);
    const RendererShadowState *state = CurrentState();
    const XMVECTOR scale = XMVectorSplatW(position);
    position = SetW(XMVectorSubtract(position, state->posAdjust), g_XMOne);
    XMMATRIX world;
    world.r[1] = XMVectorMultiply(RotationRow(transform, 1), scale);
    world.r[0] = XMVectorMultiply(RotationRow(transform, 0), scale);
    world.r[3] = position;
    world.r[2] = XMVectorMultiply(RotationRow(transform, 2), scale);
    return world;
}
// Q14: use separate box helpers with aligned center and extent copies. Scale row 1 before row 0 in both.
// Q14: pass scale by value to both helpers and pass origin by value only for the local box.
// Q14: write both box matrices through an output reference.
inline void SetDirectionalBox(XMMATRIX &box, const BSLight &light, XMVECTOR scale, FXMVECTOR origin) {
    __declspec(align(16)) const NiPoint3A center(*reinterpret_cast<const NiPoint3 *>(&light.fCenterAndHalfExtents[0]));
    __declspec(align(16)) const NiPoint3A extents(*reinterpret_cast<const NiPoint3 *>(&light.fCenterAndHalfExtents[3]));
    // Q14: convert the box center to a vector before the half extents.
    const XMVECTOR midpoint = center;
    // Q14: convert the half extents once and splat all three axes from that vector.
    const XMVECTOR size = _mm_load_ps(&extents.x);
    // Q14: finish the directional translation before scaling the axes. Store it last.
    const XMVECTOR position = SetW(XMVectorSubtract(midpoint, origin), g_XMOne);
    // Q14: bind Y by reference, load X and Z explicitly and use packed multiplies before the extent products.
    const XMVECTOR &axisY = light.ShapeRow(1);
    box.r[1] = _mm_mul_ps(axisY, scale);
    box.r[0] = _mm_mul_ps(_mm_load_ps(reinterpret_cast<const float *>(&light.kShapeRotation.m_pEntry[0])), scale);
    box.r[0] = XMVectorMultiply(box.r[0], XMVectorSplatX(size));
    box.r[1] = XMVectorMultiply(box.r[1], XMVectorSplatY(size));
    box.r[2] = _mm_mul_ps(_mm_load_ps(reinterpret_cast<const float *>(&light.kShapeRotation.m_pEntry[2])), scale);
    box.r[2] = XMVectorMultiply(box.r[2], XMVectorSplatZ(size));
    box.r[3] = position;
}
inline void SetBoxMatrix(XMMATRIX &box, const BSLight &light, XMVECTOR scale, XMVECTOR origin) {
    __declspec(align(16)) const NiPoint3A center(*reinterpret_cast<const NiPoint3 *>(&light.fCenterAndHalfExtents[0]));
    __declspec(align(16)) const NiPoint3A extents(*reinterpret_cast<const NiPoint3 *>(&light.fCenterAndHalfExtents[3]));
    // Q14: convert the box center to a vector before the half extents.
    const XMVECTOR midpoint = center;
    // Q14: bind Y by reference and splat each component directly from the local box extents.
    const XMVECTOR &axisY = light.ShapeRow(1);
    box.r[1] = XMVectorMultiply(axisY, scale);
    box.r[0] = XMVectorMultiply(light.ShapeRow(0), scale);
    box.r[0] = XMVectorMultiply(box.r[0], XMVectorSplatX(extents));
    // Q14: subtract the local origin after scaling X and set W at the final store.
    const XMVECTOR position = _mm_sub_ps(midpoint, origin);
    box.r[1] = XMVectorMultiply(box.r[1], XMVectorSplatY(extents));
    box.r[2] = XMVectorMultiply(light.ShapeRow(2), scale);
    box.r[2] = XMVectorMultiply(box.r[2], XMVectorSplatZ(extents));
    box.r[3] = SetW(position, g_XMOne);
}
// Q14: copy the hemisphere transform through an output reference before converting it.
inline void ScaleTransform(NiTransform &scaled, const NiLight &light, float radius) {
    // Q14: bind the world transform by reference before copying it.
    const NiTransform &transform = light.m_kWorld;
    scaled = transform;
    scaled.m_fScale = radius;
}
// Q14: write sphere rows directly. Use the vector helper for X and packed multiplies on the Y and Z vector members.
inline void SetSphereMatrix(XMMATRIX &world, FXMVECTOR position, FXMVECTOR radius) {
    world.r[0] = XMVectorMultiply(g_XMIdentityR0, radius);
    world.r[1] = _mm_mul_ps(radius, g_XMIdentityR1.v);
    world.r[2] = _mm_mul_ps(radius, g_XMIdentityR2.v);
    world.r[3] = SetW(position, g_XMOne);
}
// Q14: pair the horizontal products and add the Z product to the fourth row before combining the pairs.
// Q14: pass the position by value and split out the second horizontal product and the depth product by lane.
template<unsigned lane>
inline XMVECTOR AddScaledAxis(XMVECTOR position, FXMVECTOR axis, FXMVECTOR base) {
    const XMVECTOR component = _mm_shuffle_ps(position, position, _MM_SHUFFLE(lane, lane, lane, lane));
    return _mm_add_ps(_mm_mul_ps(component, axis), base);
}
// Q14: name the first component and product. Start with Y for the box shadow and X elsewhere.
template<unsigned first>
inline XMVECTOR AdjustProjection(XMVECTOR v, const XMMATRIX &m) {
    const XMVECTOR start = _mm_shuffle_ps(v, v, _MM_SHUFFLE(first, first, first, first));
    const XMVECTOR product = _mm_mul_ps(start, m.r[first]);
    const XMVECTOR xy = AddScaledAxis<1 - first>(v, m.r[1 - first], product);
    const XMVECTOR zw = AddScaledAxis<2>(v, m.r[2], m.r[3]);
    return _mm_add_ps(xy, zw);
}
// Q14: give the loop its own overload so the fourth row comes from the loaded projection.
inline XMVECTOR AdjustProjection(XMVECTOR v, const XMMATRIX &m, FXMVECTOR offset) {
    const XMVECTOR start = _mm_shuffle_ps(v, v, 0);
    const XMVECTOR product = _mm_mul_ps(start, m.r[0]);
    const XMVECTOR xy = AddScaledAxis<1>(v, m.r[1], product);
    const XMVECTOR zw = AddScaledAxis<2>(v, m.r[2], offset);
    return _mm_add_ps(xy, zw);
}
template<unsigned first>
inline XMMATRIX LightProjection(const XMFLOAT4X4A &kxfer, FXMVECTOR origin) {
    XMMATRIX result;
    // Q14: load the three axes separately from the aligned row array. Read the translation inputs from the transfer matrix.
    result.r[0] = _mm_load_ps(kxfer.m[0]);
    result.r[1] = _mm_load_ps(kxfer.m[1]);
    result.r[2] = _mm_load_ps(kxfer.m[2]);
    result.r[3] = AdjustProjection<first>(origin, *reinterpret_cast<const XMMATRIX *>(&kxfer));
    return result;
}
inline XMMATRIX LoadTransfer(const XMFLOAT4X4A &kxfer) {
    XMMATRIX result;
    // Q14: load the four aligned transfer rows separately before adjusting the translation.
    result.r[0] = _mm_load_ps(kxfer.m[0]);
    result.r[1] = _mm_load_ps(kxfer.m[1]);
    result.r[2] = _mm_load_ps(kxfer.m[2]);
    result.r[3] = _mm_load_ps(kxfer.m[3]);
    return result;
}
inline void StoreShadowRows(float *rows, const XMMATRIX &matrix) {
    reinterpret_cast<XMVECTOR *>(rows)[0] = matrix.r[0];
    reinterpret_cast<XMVECTOR *>(rows)[1] = matrix.r[1];
    reinterpret_cast<XMVECTOR *>(rows)[2] = matrix.r[2];
}
// Q14: share the transfer object and three vector stores. Pass the inverse view by reference for the unrolled cascades.
inline void SetCascadeRows(XMFLOAT4X4A &kxfer, float *constants, BSShadowLight &light,
                           unsigned index, const XMMATRIX &kinvview, FXMVECTOR origin) {
    light.GetProjection(index, kxfer);
    // Q14: assign the translated matrix after declaration and reuse it for the combined transform.
    XMMATRIX klightproj;
    klightproj = LightProjection<0>(kxfer, origin);
    klightproj = XMMatrixMultiplyTranspose(kinvview, klightproj);
    StoreShadowRows(constants, klightproj);
}
// Q14: adjust the loaded fourth row in a separate step using the three original transfer axes.
inline void AdjustTranslation(XMMATRIX &klightproj, const XMFLOAT4X4A &kxfer, FXMVECTOR origin) {
    klightproj.r[3] = AdjustProjection(origin, *reinterpret_cast<const XMMATRIX *>(&kxfer), klightproj.r[3]);
}
// Q14: pass the inverse view by value in the loop and load the full projection before adjusting it.
inline void SetShadowRows(XMFLOAT4X4A &kxfer, float *constants, BSShadowLight &light,
                          unsigned index, XMMATRIX kinvview, FXMVECTOR origin) {
    light.GetProjection(index, kxfer);
    // Q14: assign the matrix after declaration and reuse it for the combined transform.
    XMMATRIX klightproj;
    klightproj = LoadTransfer(kxfer);
    AdjustTranslation(klightproj, kxfer, origin);
    klightproj = XMMatrixMultiplyTranspose(kinvview, klightproj);
    StoreShadowRows(constants, klightproj);
}
inline void SetShadowBias(float *bias, const BSShadowLight &light) {
    bias[0] = light.fShadowBias * 0.00025f * BSShadowLight_fDepthBiasScale;
    bias[1] = light.fShadowBias * 0.00025f * 0.63333333f * BSShadowLight_fSecondSplitBiasScale;
}

// src: PC_PDB_2019 0x1428c0780
void BSDFLightShader::SetupGeometry(BSRenderPass *apCurrentPass) {
    using namespace BSGraphics;
    const unsigned technique = apCurrentPass->uiPassEnum;
    uiCurrentTechniqueID = technique;
    ConstantGroup *vertexGroup = Renderer::GetSingleton().GetShaderConstantGroup(CurrentVS(), ConstantGroupLevel::Geometry);
    ConstantGroup *pixelGroup = Renderer::GetSingleton().GetShaderConstantGroup(CurrentPS(), ConstantGroupLevel::Geometry);
    const RendererShadowState *camera = CurrentState();

    if (HasPixelConstant(0)) {
        float *size = &PixelConstant<float>(pixelGroup, 0, technique);
        const float widthRatio = RenderTargetManager::GetSingleton().QDynamicWidthRatio();
        const float width = widthRatio * RenderTargetManager::GetSingleton().QCurrentRenderTargetWidth();
        const float heightRatio = RenderTargetManager::GetSingleton().QDynamicHeightRatio();
        const float height = heightRatio * RenderTargetManager::GetSingleton().QCurrentRenderTargetHeight();
        size[0] = 1.0f / width;
        size[1] = 1.0f / height;
    }
    float cascade = 0.0f;
    if (HasPixelConstant(15)) {
        const ShaderVector ratio(RenderTargetManager::GetSingleton().QDynamicWidthRatio(), RenderTargetManager::GetSingleton().QDynamicHeightRatio(), 0.0f, 0.0f);
        PixelConstant<ShaderVector>(pixelGroup, 15, technique) = ratio;
    }
    if (technique == 0x100) {
        const XMVECTOR depth = FarDeviceDepth(BSShaderManager_spMainCamera->m_kViewFrustum);
        XMMATRIX &output = WorldViewProjConstant(vertexGroup);
        output = ScreenMatrix(depth);
    }

    if ((technique & (1 << 17)) || (technique & (1 << 26))) {
        if (!(uiCurrentTechniqueID & 0x140) && HasPixelConstant(6)) {
            XMMATRIX &ambient = PixelConstant<XMMATRIX>(pixelGroup, 6, technique);
            const unsigned firstPerson = technique & (1 << 25);
            // Q14: select the adjacent transforms by reference and cache the packed translation before scaling.
            const NiTransform &transform = firstPerson != 0 ? BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.QLocalDirectionalAmbientTransform()
                                                            : BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.QDirectionalAmbientTransform();
            const XMVECTOR translation = PositionScale(transform);
            const XMVECTOR scale = XMVectorSplatW(translation);
            // Q14: use the vector multiply helper for all three ambient rotation rows.
            XMMATRIX lighting(XMVectorMultiply(RotationRow(transform, 0), scale),
                              XMVectorMultiply(RotationRow(transform, 1), scale),
                              XMVectorMultiply(RotationRow(transform, 2), scale),
                              XMVectorOrInt(XMVectorAndInt(g_XMMask3, translation), g_XMIdentityR3));
            if (apCurrentPass->ucNumLights > 0 && !firstPerson && apCurrentPass->ppSceneLights[0]->bAmbientLight) {
                const NiLight *light = apCurrentPass->ppSceneLights[0]->spLight;
                const float dimmer = light->m_fDimmer;
                NiColor kcolor;
                kcolor = GammaToLinear(light->m_kDiff);
                kcolor *= dimmer;
                const XMMATRIX tint = XMMatrixScaling(kcolor.red, kcolor.green, kcolor.blue);
                lighting = XMMatrixMultiply(lighting, tint);
            }
            // Q14: transpose the view into its own matrix before the multiply and transpose.
            const XMMATRIX ktoview = XMMatrixTranspose(camera->view);
            ambient = XMMatrixMultiplyTranspose(ktoview, lighting);
        }
        if (!(technique & 0x2000003)) {
            const XMVECTOR depth = FarDeviceDepth(BSShaderManager_spMainCamera->m_kViewFrustum);
            XMMATRIX &output = WorldViewProjConstant(vertexGroup);
            output = ScreenMatrix(depth);
        }
        if (technique & (1 << 26)) {
            if (ImageSpaceEffectHDR_spAdaptedLight_iRenderTarget >= 0) {
                RenderTargetManager::GetSingleton().SetTextureRenderTarget(8, ImageSpaceTexture_GetRenderTarget(&ImageSpaceEffectHDR_spAdaptedLight), false);
            } else {
                RendererShadowState *state = CurrentState();
                if (state->psTexture[8]) {
                    state->psResourceBits |= 1u << 8;
                    state->psTexture[8] = nullptr;
                }
            }
        }
    }

    if (technique & 0x2000003) {
        XMMATRIX &output = WorldViewProjConstant(vertexGroup);
        const NiLight *light = apCurrentPass->ppSceneLights[0]->spLight;
        const float nearPlane = BSShaderManager_spMainCamera->m_kViewFrustum.nearPlane, farPlane = BSShaderManager_spMainCamera->m_kViewFrustum.farPlane;
        const float inverseRange = 1.0f / (farPlane - nearPlane);
        const float nearOffset = farPlane * nearPlane * inverseRange;
        // Q14: use the vector minimum here and the scalar clamp for the screen passes.
        const XMVECTOR depth = XMVectorMin(
            XMVectorReplicate((farPlane * farPlane * inverseRange - nearOffset) / farPlane), xmm_3f7ffffe3f7ffffe3f7ffffe3f7ffffe);
        const unsigned interior = technique & (1 << 18);
        const bool box = interior && !(technique & (1 << 24));
        if (box) {
            const BSLight *boxLight = apCurrentPass->ppSceneLights[1];
            const XMVECTOR scale = XMVectorSplatW(PositionScale(light->m_kWorld));
            const XMVECTOR origin = CurrentState()->posAdjust;
            XMMATRIX kworld;
            SetDirectionalBox(kworld, *boxLight, scale, origin);
            output = XMMatrixMultiplyTranspose(kworld, camera->viewProjection);
        } else {
            if (technique & (1 << 25)) {
                // Q14: bind the geometry transform by reference before converting it.
                const NiTransform &transform = apCurrentPass->pGeometry->m_kWorld;
                const XMMATRIX kworld = BSShaderUtil_GetXMFromNi(transform);
                output = XMMatrixMultiplyTranspose(kworld, camera->viewProjection);
            } else {
                output = ScreenMatrix(depth);
            }
        }
        if (!(technique & 0x140)) {
            if (!interior) {
                float *colorOut = &PixelConstant<float>(pixelGroup, 2, technique);
                XMVECTOR &directionOut = PixelConstant<XMVECTOR>(pixelGroup, 1, technique);
                const float dimmer = light->m_fDimmer;
                SetLightColor(colorOut, light->m_kDiff, dimmer);
                if (!(technique & (1 << 25))) {
                    ScaleConstant(colorOut, ImageSpaceManager_pInstance->kModData.fDataA[16]);
                }
                const NiPoint3 &direction = static_cast<const NiDirectionalLight *>(light)->m_kWorldDir;
                // Q14: align the negated three-component direction before the two normal transforms.
                // The PDB does not list this local (toLight is our name). Helper and temporary forms break the match.
                __declspec(align(16)) const NiPoint3A toLight(NiPoint3(-direction.x, -direction.y, -direction.z));
                const XMVECTOR viewDirection = XMVector3TransformNormal(toLight, camera->view);
                directionOut = viewDirection;
                if (HasPixelConstant(4)) {
                    XMVECTOR &projected = PixelConstant<XMVECTOR>(pixelGroup, 4, technique);
                    projected = XMVector3TransformNormal(viewDirection, camera->projection);
                }
            }
            if (technique & 2) {
                const NiCamera *sceneCamera = BSShaderManager_GetCurrentAccumulator()->camera;
                BSShadowDirectionalLight *shadow = static_cast<BSShadowDirectionalLight *>(apCurrentPass->ppSceneLights[0]);
                const float filter = BSShadowLight_fDirShadowDistance;
                const float cameraNear = sceneCamera->m_kViewFrustum.nearPlane, cameraFar = sceneCamera->m_kViewFrustum.farPlane;
                const unsigned count = shadow->uiShadowMapCount < 4 ? shadow->uiShadowMapCount : 4;
                float fsplitdistcache[4];
                unsigned split = 0;
                for (; split < count; ++split)
                    fsplitdistcache[split] = ViewToDeviceDepth(shadow->fsplits[split], cameraFar, cameraNear);
                for (; split < 4; ++split)
                    fsplitdistcache[split] = fsplitdistcache[split - 1];
                float *bias = nullptr;
                if (HasPixelConstant(10)) {
                    bias = &PixelConstant<float>(pixelGroup, 10, technique);
                    const DepthTargetProperties &target =
                        RenderTargetManager::GetSingleton().GetDepthProperties(shadow->lShadowMapData[apCurrentPass->ucExtraParam].iShadowMap);
                    const unsigned width = target.uiWidth, height = target.uiHeight;
                    bias[2] = 1.0f / width;
                    bias[3] = 1.0f / height;
                }
                float *rows = &PixelConstant<float>(pixelGroup, 9, technique);
                const XMVECTOR origin = CurrentState()->posAdjust;
                const XMMATRIX kinvview = XMMatrixTranspose(camera->view);
                XMFLOAT4X4A kxfer;
                float nextCascade;
                if (box) {
                    BSShadowLight *boxLight = static_cast<BSShadowLight *>(apCurrentPass->ppSceneLights[1]);
                    // Q14: use the inverse view directly for the box and share the three-row store with the cascades.
                    boxLight->GetProjection(0, kxfer);
                    // Q14: initialize the box projection directly and assign its product to a separate matrix.
                    XMMATRIX klightproj = LightProjection<1>(kxfer, origin);
                    XMMATRIX combined;
                    combined = XMMatrixMultiplyTranspose(kinvview, klightproj);
                    StoreShadowRows(rows, combined);
                    if (bias)
                        bias[0] = BSShadowLight_fDepthBiasScale * 0.00025f;
                    fsplitdistcache[3] = 1.0f;
                    if (HasPixelConstant(11)) {
                        ShaderVector &size = PixelConstant<ShaderVector>(pixelGroup, 11, technique);
                        const NiFrustum kfrust = boxLight->lShadowMapData.Frustum(apCurrentPass->ucExtraParam);
                        size.x = kfrust.right - kfrust.left;
                        size.y = kfrust.top - kfrust.bottom;
                        size.z = kfrust.nearPlane;
                        size.w = kfrust.farPlane;
                    }
                    nextCascade = fsplitdistcache[2];
                } else {
                    if (HasPixelConstant(11)) {
                        ShaderVector *frustums = &PixelConstant<ShaderVector>(pixelGroup, 11, technique);
                        for (unsigned i = 0; i < shadow->uiShadowMapCount; ++i) {
                            const NiFrustum kfrust = shadow->lShadowMapData.Frustum(i);
                            frustums[i].x = kfrust.right - kfrust.left;
                            frustums[i].y = kfrust.top - kfrust.bottom;
                            frustums[i].z = kfrust.nearPlane;
                            frustums[i].w = kfrust.farPlane;
                        }
                    }
                    const unsigned first = apCurrentPass->ucExtraParam;
                    cascade = static_cast<float>(first);
                    // Q14: keep the next cascade separate until each branch has written its rows.
                    const float next = static_cast<float>(first + 1);
                    float *transition = &PixelConstant<float>(pixelGroup, 8, technique);
                    float distance = shadow->fsplits[first];
                    transition[0] = (distance * farPlane * inverseRange - nearOffset) / distance;
                    distance = BSShadowLight_fSunShadowBlend + shadow->fsplits[first];
                    transition[1] = (distance * farPlane * inverseRange - nearOffset) / distance;
                    if (shadow->uiShadowMapCount == 3) {
                        distance = shadow->fsplits[first + 1];
                        transition[2] = (distance * farPlane * inverseRange - nearOffset) / distance;
                        distance = BSShadowLight_fSunShadowBlend * 2.0f + shadow->fsplits[first + 1];
                        transition[3] = (distance * farPlane * inverseRange - nearOffset) / distance;
                    }
                    if (technique & (1 << 24)) {
                        SetCascadeRows(kxfer, rows, *shadow, first, kinvview, origin);
                        SetCascadeRows(kxfer, rows + 12, *shadow, first + 1, kinvview, origin);
                        if (shadow->uiShadowMapCount == 3)
                            SetCascadeRows(kxfer, rows + 24, *shadow, first + 2, kinvview, origin);
                        nextCascade = next;
                    } else {
                        for (unsigned i = 0; i < shadow->uiShadowMapCount; ++i)
                            SetShadowRows(kxfer, rows + 12 * i, *shadow, i, kinvview, origin);
                        nextCascade = next;
                        if (bias)
                            SetShadowBias(bias, *shadow);
                    }
                }
                if (HasPixelConstant(7)) {
                    ShaderVector &limits = PixelConstant<ShaderVector>(pixelGroup, 7, technique);
                    limits.x = fsplitdistcache[0];
                    limits.y = cascade;
                    limits.z = nextCascade;
                    limits.w = fsplitdistcache[3];
                }
                PixelConstant<float>(pixelGroup, 12, technique) = filter * filter;
                const int target = shadow->lShadowMapData[apCurrentPass->ucExtraParam].iShadowMap;
                RenderTargetManager::GetSingleton().SetTextureDepth(4, target);
                CurrentState()->SetSampler(4, 0, 0);
                RenderTargetManager::GetSingleton().SetTextureDepth(5, target);
                CurrentState()->SetSampler(5, 0, 4);
            }
        }
    } else if (apCurrentPass->ucNumLights > 0) {
        BSLight *sceneLight = apCurrentPass->ppSceneLights[0];
        const NiLight *light = sceneLight->spLight;
        XMMATRIX &output = WorldViewProjConstant(vertexGroup);
        const XMVECTOR origin = CurrentState()->posAdjust;
        // Q14: share the packed translation between position and scale and name the scale before the box call.
        const XMVECTOR translation = PositionScale(light->m_kWorld);
        const XMVECTOR position = XMVectorSubtract(translation, origin);
        const float lightRadius = light->m_kSpec.red;
        const XMVECTOR radius = XMVectorReplicate(lightRadius);
        {
            XMMATRIX kworld;
            if (sceneLight->kShape == BSLight::Point) {
                SetSphereMatrix(kworld, position, radius);
            } else if (sceneLight->kShape == BSLight::Hemisphere) {
                // Q14: copy the hemisphere transform separately before replacing its scale with the radius.
                // The PDB does not list this local (scaled is our name). Helper forms that hide it break the match.
                NiTransform scaled;
                ScaleTransform(scaled, *light, lightRadius);
                kworld = BSShaderUtil_GetXMFromNi(scaled);
            } else if (sceneLight->kShape == BSLight::Box) {
                const XMVECTOR scale = XMVectorSplatW(translation);
                SetBoxMatrix(kworld, *sceneLight, scale, origin);
            } else if (sceneLight->kShape == BSLight::Cone) {
                kworld = BSShaderUtil_GetXMFromNi(light->m_kWorld);
                if (HasPixelConstant(5)) {
                    XMVECTOR &cone = PixelConstant<XMVECTOR>(pixelGroup, 5, technique);
                    cone = SetW(XMVector3TransformCoord(RotationRow(light->m_kWorld, 0), camera->view), _mm_load_ss(&sceneLight->fSpotParam[1]));
                }
                if (HasPixelConstant(13))
                    PixelConstant<float>(pixelGroup, 13, technique) = sceneLight->fSpotParam[0];
            } else {
                kworld = BSShaderUtil_GetXMFromNi(light->m_kWorld);
            }
            output = XMMatrixMultiplyTranspose(kworld, camera->viewProjection);
        }
        if (HasPixelConstant(1)) {
            XMVECTOR &viewPosition = PixelConstant<XMVECTOR>(pixelGroup, 1, technique);
            viewPosition = SetW(XMVector3TransformCoord(position, camera->view), radius);
        }
        if (!(technique & 0x100)) {
            if (HasPixelConstant(2)) {
                float *colorOut = &PixelConstant<float>(pixelGroup, 2, technique);
                SetLightColor(colorOut, *light, *sceneLight);
            }
            if (HasPixelConstant(3))
                PixelConstant<NiPoint3>(pixelGroup, 3, technique) = static_cast<const NiPointLight *>(light)->Attenuation();
            if (!sceneLight->bStencilVolume) {
                Renderer::GetSingleton().RasterStateSetCullMode(static_cast<RasterStateCullMode>(2));
                Renderer::GetSingleton().DepthStencilStateSetDepthMode(static_cast<DepthStencilDepthMode>(5));
            }
            BSShadowLight *shadow = static_cast<BSShadowLight *>(apCurrentPass->ppSceneLights[0]);
            NiTexture *projected = shadow->spGoboTexture;
            const bool usesShadowMap = (technique & 0x38) != 0;
            if ((usesShadowMap || projected) && HasPixelConstant(9)) {
                XMMATRIX &textureMatrix = PixelConstant<XMMATRIX>(pixelGroup, 9, technique);
                XMFLOAT4X4A kxfer;
                shadow->GetProjection(0, kxfer);
                const XMMATRIX kinvview = XMMatrixTranspose(camera->view);
                XMMATRIX klightproj;
                // Q14: assign the local projection after declaration, just as for the cascades.
                klightproj = LightProjection<0>(kxfer, origin);
                // Q14: store the local product directly in the texture constant.
                textureMatrix = XMMatrixMultiplyTranspose(kinvview, klightproj);
                if (usesShadowMap) {
                    const int target = shadow->lShadowMapData[apCurrentPass->ucExtraParam].iShadowMap;
                    float *bias = &PixelConstant<float>(pixelGroup, 10, technique);
                    SetShadowBias(bias, *shadow);
                    const unsigned height = RenderTargetManager::GetSingleton().QDepthHeight(target);
                    const ShadowViewport &viewport = shadow->lShadowMapData[0].kShadowMapRect;
                    const unsigned viewportWidth = viewport.right - viewport.left, viewportHeight = viewport.top - viewport.bottom;
                    // Q14: compute the viewport scale and texel size as separate reciprocals of the map height.
                    const float mapHeight = static_cast<float>(height);
                    const float viewportScale = 1.0f / mapHeight;
                    const float texelSize = 1.0f / static_cast<float>(RenderTargetManager::GetSingleton().QDepthHeight(target));
                    bias[2] = viewportWidth * viewportScale * texelSize;
                    bias[3] = viewportHeight * viewportScale * texelSize;
                    float &filter = PixelConstant<float>(pixelGroup, 12, technique);
                    filter = shadow->bLODFade ? BSShadowLight_fFadeDistanceSquared : 100000000.0f;
                    if (technique & 0x20) {
                        float *atlas = &PixelConstant<float>(pixelGroup, 13, technique);
                        atlas[0] = sceneLight->fSpotParam[0];
                        const ShadowViewport krect = shadow->lShadowMapData[0].kShadowMapRect;
                        const unsigned width = RenderTargetManager::GetSingleton().QDepthWidth(target);
                        atlas[1] = krect.CenterX() / static_cast<float>(RenderTargetManager::GetSingleton().QDepthWidth(target));
                        atlas[2] = krect.Width() * 0.5f / static_cast<float>(width);
                    } else {
                        float *atlas = &PixelConstant<float>(pixelGroup, 13, technique);
                        const ShadowViewport krect = shadow->lShadowMapData[0].kShadowMapRect;
                        const unsigned width = RenderTargetManager::GetSingleton().QDepthWidth(target);
                        atlas[1] = 0.5f - krect.CenterX() / static_cast<float>(RenderTargetManager::GetSingleton().QDepthWidth(target));
                        atlas[2] = static_cast<float>(krect.Width()) / static_cast<float>(width);
                    }
                    RenderTargetManager::GetSingleton().SetTextureDepth(4, target);
                    RenderTargetManager::GetSingleton().SetTextureDepth(5, target);
                    Renderer::GetSingleton().SetTextureMode(5, static_cast<TextureAddressMode>(0), static_cast<TextureFilterMode>(4));
                    Renderer::GetSingleton().SetTextureMode(4, static_cast<TextureAddressMode>(0), static_cast<TextureFilterMode>(0));
                }
                if (projected) {
                    Renderer::GetSingleton().SetTexture(7, projected->pRendererTexture);
                    Renderer::GetSingleton().SetTextureMode(7, static_cast<TextureAddressMode>(0), static_cast<TextureFilterMode>(1));
                }
            }
        }
    }

    if (HasPixelConstant(14))
        _mm_storeu_ps(&PixelConstant<float>(pixelGroup, 14, technique), BSShaderManager_St_CharacterLightParams_r);
    if (!(technique & 0x100)) {
        RenderTargetManager::GetSingleton().SetTextureRenderTarget(0, 26, false);
        RenderTargetManager::GetSingleton().SetTextureRenderTarget(2, 30, false);
        RenderTargetManager::GetSingleton().SetTextureRenderTarget(1, 27, false);
        RenderTargetManager::GetSingleton().SetTextureDepth(3, 1, static_cast<TextureAddressMode>(0));
        CurrentState()->SetSampler(0, 0, 0);
        CurrentState()->SetSampler(2, 0, 0);
        CurrentState()->SetSampler(1, 0, 0);
        CurrentState()->SetSampler(3, 0, 0);
        RenderTargetManager::GetSingleton().SetCurrentViewportDefault();
    }
    Renderer::GetSingleton().FlushConstantGroup(vertexGroup, pixelGroup);
    Renderer::GetSingleton().ApplyConstantGroupVSPS(vertexGroup, pixelGroup, ConstantGroupLevel::Geometry);
}
}   // namespace ns_BSDFLightShader_SetupGeometry
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NDEBUG")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
