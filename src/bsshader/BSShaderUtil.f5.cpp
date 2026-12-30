// Functions of bsshader/BSShaderUtil in the original source (src: PDB 1.10.155).
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "shared/NiColor.h"
#include "shared/BSShader.h"
#include "shared/ImageSpaceEffectParam.h"
#include "NiAVObject.h"
#include "types/BSCuller.h"
#include "types/BSCompoundFrustum.h"
#include "types/NiCamera.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"
#include "types/BSDFLightShader.h"
#include "types/BSDFCompositeShader.h"

// @f4 0x14281b3c0  bsshader/BSShaderUtil.cpp:1631
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
// Names and layouts: src: PC_PDB_2019
#define NIPOINT4_SPECIAL_MEMBERS

class NiCullingProcess;
class NiProperty;
class NiTexture;
class BSShaderAccumulator;
class ShadowSceneNode;
class BSLight;
class BSShadowLight;
class BSShaderProperty;
class ImageSpaceEffect;
class ImageSpaceEffectScalableAmbientObscuranceCS;
class BSRenderPass;

namespace CullingJob
{
    struct SubGroup;
}


class NiNode : public NiAVObject
{
public:
    unsigned char pad120[0x20];
};

class NiLight : public NiAVObject
{
public:
    NiColor m_kAmb;   // 0x120
    NiColor m_kDiff;  // 0x12c
    NiColor m_kSpec;  // 0x138
};



class NiProperty : public NiRefObject
{
public:
    unsigned char pad10[0x18];
};

class BSShaderProperty : public NiProperty
{
public:
    struct RenderPassArray
    {
        BSRenderPass* pPassList;
    };

    virtual void GetRTTI();  virtual void v3();  virtual void v4();  virtual void IsSwitchNode();
    virtual void IsFadeNode();  virtual void IsMultiBoundNode();  virtual void IsGeometry();  virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom();
    virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables();
    virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject();
    virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup();
    virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void Type(); virtual void Update();
    virtual void SetupGeometry();
    virtual RenderPassArray* GetRenderPasses(BSGeometry* apGeometry, unsigned int auiPassEnum, BSShaderAccumulator* apAccumulator) = 0; // slot 43 (+0x158)
};

class BSLight : public NiRefObject
{
public:
    enum eShape
    {
        BSL_SHAPE_NONE = 0,
        BSL_SHAPE_SCREENQUAD = 1,
        BSL_SHAPE_SPHERE = 2,
        BSL_SHAPE_HEMISPHERE = 3,
        BSL_SHAPE_OVOID = 4,
        BSL_SHAPE_BOX = 5,
        BSL_SHAPE_CONE = 6
    };

    virtual void SetLight(NiLight* apLight); // slot 2 (+0x10)
    virtual bool GetIsShadowLight();         // slot 3 (+0x18)
    virtual void GetProjection(unsigned int auiIndex, void* arOut); // slot 4 (+0x20)

    unsigned int TestFrustumCull(NiCullingProcess& arCuller);

    NiPointer<BSGeometry> QRenderGeometry() const { return spGeometry; }

    float fLODDimmer;                   // 0x10
    float fLuminance;                   // 0x14
    unsigned int usFrustumCull;         // 0x18
    unsigned char pad1C[0x9C];
    NiPointer<NiLight> spLight;         // 0xb8
    unsigned char padC0[0x88];
    NiPointer<BSGeometry> spGeometry;   // 0x148
    NiPointer<NiCamera> spCamera;       // 0x150
    NiPointer<NiTexture> spGoboTexture; // 0x158
    unsigned char pad160[0x18];
    bool bSpecular;                     // 0x178
    bool bAttenuationOnly;              // 0x179
    bool bIgnoreRoughness;              // 0x17a
    bool bIgnoreRim;                    // 0x17b
    unsigned char pad17C[0x4];
    eShape kShape;                      // 0x180
    unsigned char pad184[0xC];
};

class BSCullingGroup;

class BSShadowLight : public BSLight
{
public:
    struct ShadowMapData
    {
        unsigned char pad00[0x50];
        int iShadowMap;          // 0x50
        unsigned char pad54[0x9C];
    };

    virtual bool GetIsFrustumLight();                        // slot 5 (+0x28)
    virtual bool GetIsDirectionalLight();                    // slot 6 (+0x30)
    virtual bool GetIsParabolicLight();                      // slot 7 (+0x38)
    virtual bool GetIsDualParabolicLight();                  // slot 8 (+0x40)
    virtual void Accumulate(BSCullingGroup* apGroup);        // slot 9 (+0x48)
    virtual void Render(unsigned int auiMask);               // slot 10 (+0x50)
    virtual void SetShadowMapCount(unsigned int auiCount);   // slot 11 (+0x58)
    virtual unsigned int GetPassExtraParam(unsigned int);    // slot 12 (+0x60)
    virtual bool GetNeedsClipPlanes();                       // slot 13 (+0x68)
    virtual bool UpdateCamerasI(const NiCamera* apCamera);   // slot 14 (+0x70)

    unsigned int uiShadowMapCount;              // 0x190
    unsigned int pad194;
    ShadowMapData* pShadowMapData;              // 0x198
    unsigned char pad1A0[0x18];
    void* pSceneAccumData;                      // 0x1b8
    unsigned int uiSceneAccumAlloc;             // 0x1c0
    unsigned int uiSceneAccumCap;               // 0x1c4
    unsigned int uiSceneAccumSize;              // 0x1c8
    unsigned char pad1CC[0x34];
};

class ShadowSceneNode : public NiNode
{
public:
    void UpdateQueuedLight(BSLight* apLight);

    unsigned char pad140[0x18];
    void* pLightListData;                // 0x158
    unsigned int uiLightListCap;         // 0x160
    unsigned int uiLightListAlloc;       // 0x164
    unsigned int uiLightListSize;        // 0x168
    unsigned int pad16C;
    void* pShadowLightListData;          // 0x170
    unsigned int uiShadowLightListCap;   // 0x178
    unsigned int uiShadowLightListAlloc; // 0x17c
    unsigned int uiShadowLightListSize;  // 0x180
    unsigned char pad184[0x174];
    float fWorldWetnessLevel;            // 0x2f8
    unsigned char pad2FC[0x34];

    unsigned short GetLightCount() const { return static_cast<unsigned short>(uiLightListSize); }
    unsigned short GetShadowLightCount() const { return static_cast<unsigned short>(uiShadowLightListSize); }
};

class BSRenderPass
{
public:
    BSRenderPass(BSShader* apShader, BSShaderProperty* apProperty, BSGeometry* apGeometry, unsigned int auiPassEnum, unsigned char aucNumLights, BSLight** appLights);
    ~BSRenderPass();

    char* pCommandBuffer;                // 0x00
    BSShader* pShader;                   // 0x08
    BSShaderProperty* pShaderProperty;   // 0x10
    BSGeometry* pGeometry;               // 0x18
    unsigned char pad20[0x28];
    unsigned int uiPassEnum;             // 0x48
    unsigned char eAccumulationHint;     // 0x4c
    unsigned char ucExtraParam;          // 0x4d
    unsigned char ucLODMode;             // 0x4e
    bool bFirstPerson;                   // 0x4f
    unsigned char ucNumLights;           // 0x50
    unsigned char pad51[0x7];
};

class BSBatchRenderer
{
public:
    class GeometryGroup
    {
    public:
        unsigned char pad00[0x1C];
        unsigned int uiCount; // 0x1c
        unsigned char pad20[0x8];
    };

    static bool RenderPassImmediately(BSRenderPass* apPass, unsigned int auiPassEnum, bool abSkipSetup);
    static void EndPass();

    unsigned char pad00[0x358];
    GeometryGroup* pGeometryGroupsA[23]; // 0x358
    unsigned char pad410[0x70];
};

class BSShaderAccumulator
{
public:
    static void FinishAccumulating_Standard_PostResolveDepth(BSShaderAccumulator* apAccum);
    void RenderOpaqueDecals();
    void RenderBlendedDecals();
    void RenderBatches(int aiStart, bool abClear, int aiEnd);
    void RenderBatchesInOrder(int aiGroup, bool abClear);
    void RenderGeometryGroup(unsigned int auiGroup, bool abClear);
    void SortAlphaPasses();
    bool QPassesWithinRange(int aiGroup, unsigned int auiMin, unsigned int auiMax);
    void RenderAlphaGeometry();

    unsigned char pad00[0xC8];
    BSBatchRenderer BatchRenderer; // 0xc8 -> pGeometryGroupsA[15] at 0xc8 + 0x358 + 15*8 = 0x498
};

class BSDistantObjectInstanceRenderer
{
public:
    static BSDistantObjectInstanceRenderer& QInstance();
    void Render();
};




class BSShaderManager
{
public:
    static BSShader* GetShader(int aiType);
};

namespace BSDFLightShaderCommonFeatures
{
    unsigned int ConvertFilterSettingToFeature(unsigned int auiFilter);
}

namespace NVHBAO
{
    bool QEnabled();
}

class DrawWorld
{
public:
    static void NvidiaHBAO();
};

class ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffect();
    virtual void Render();
    virtual void Dispatch();
    virtual void Setup();
    virtual void Shutdown();
    virtual void BorrowTextures();
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam();
    virtual bool IsActive(); // slot 8 (+0x40)

    unsigned char pad08[0xA8];
};

class ImageSpaceEffectScalableAmbientObscuranceCS : public ImageSpaceEffect
{
public:
    void ActivateFullResolution();

    unsigned char padB0[0x71];
    bool AOEnabled; // 0x121
    unsigned char pad122[0x6];
};

class ImageSpaceManager
{
public:
    enum ImageSpaceEffectEnum
    {
        EFFECT_AO = 69,
        EFFECT_SAO = 70,
        EFFECT_SAO_CS = 71,
        EFFECT_TOP_LEVEL_END = 72
    };

    void RenderEffect(ImageSpaceEffectEnum aeEffect, int aiSource, int aiTarget, ImageSpaceEffectParam* apParam);

    unsigned char pad00[0x18];
    ImageSpaceEffect** ppEffectList; // 0x18 (NiTPrimitiveArray::m_pBase at +0x10 + 0x08)
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page;

    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0)
    {
    }
    ~BSTObjectArena();

    Page* pHead;         // 0x00
    Page** ppTail;       // 0x08
    Page* pCurr;         // 0x10
    Page* pAvail;        // 0x18
    char* pCurrAddPos;   // 0x20
    char* pCurrHeadPos;  // 0x28
    unsigned int Size;   // 0x30
};

class __declspec(align(16)) BSCullingGroup
{
public:
    struct CullerArenaAlloc
    {
    };

    BSCullingGroup()
        : pCurN(0), pCurP1(0), pCurP2(0), pCompoundFrustum(0), pCamera(0),
          bUseExistingVis(false), bCallFadeNodeOnVisible(false), bIgnorePrecull(false)
    {
    }
    ~BSCullingGroup()
    {
        Cleanup(true, true);
    }

    void StartAdding(const NiCamera* apCamera);
    void Add(NiAVObject* apObject, const NiBound& arBound, unsigned int auiFlags);
    void Cleanup(bool abKeepCamera, bool abReset);

    NiPoint4 pCullingPlanes[6];                                                     // 0x000
    BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;        // 0x060
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;                      // 0x098
    BSCuller* pCurN;                                                                // 0x0d0
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;                    // 0x0d8
    BSCuller* pCurP1;                                                               // 0x110
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;                    // 0x118
    BSCuller* pCurP2;                                                               // 0x150
    BSCompoundFrustum* pCompoundFrustum;                                            // 0x158
    const NiCamera* pCamera;                                                        // 0x160
    bool bUseExistingVis;                                                           // 0x168
    bool bCallFadeNodeOnVisible;                                                    // 0x169
    bool bIgnorePrecull;                                                            // 0x16a
};

namespace BSGraphics
{
    enum SetRenderTargetMode
    {
        SRTM_CLEAR = 0,
        SRTM_CLEAR_DEPTH = 1,
        SRTM_CLEAR_STENCIL = 2,
        SRTM_NO_CLEAR = 3,
        SRTM_RESTORE = 3,
        SRTM_FORCE_COPY_RESTORE = 4,
        SRTM_INIT = 5
    };

    enum ClearDepthStencilTarget
    {
        CLEAR_DEPTH_STENCIL_TARGET_DEPTH = 1,
        CLEAR_DEPTH_STENCIL_TARGET_STENCIL = 2,
        CLEAR_DEPTH_STENCIL_TARGET_ALL = 3
    };

    enum DepthStencilDepthMode
    {
        DEPTH_STENCIL_DEPTH_MODE_DISABLED = 0,
        DEPTH_STENCIL_DEPTH_MODE_TEST = 1,
        DEPTH_STENCIL_DEPTH_MODE_WRITE = 2,
        DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE = 3,
        DEPTH_STENCIL_DEPTH_MODE_TESTEQUAL = 4,
        DEPTH_STENCIL_DEPTH_MODE_TESTGREATEREQUAL = 5
    };

    enum DepthStencilExtraMode
    {
        DEPTH_STENCIL_EX_DISABLED = 0,
        DEPTH_STENCIL_EX_DFLIGHT_STEP0 = 1,
        DEPTH_STENCIL_EX_DFLIGHT_STEP1 = 2
    };

    enum RasterStateFillMode
    {
        RASTER_STATE_FILL_MODE_SOLID = 0
    };

    enum RasterStateCullMode
    {
        RASTER_STATE_CULL_MODE_NONE = 0,
        RASTER_STATE_CULL_MODE_BACK = 1,
        RASTER_STATE_CULL_MODE_FRONT = 2
    };

    enum RasterStateDepthBiasMode
    {
        RASTER_STATE_DEPTHBIAS_MODE_NONE = 0
    };

    enum AlphaBlendMode
    {
        ALPHA_BLEND_MODE_DISABLED = 0,
        ALPHA_BLEND_MODE_ONE_ONE = 5
    };

    enum AlphaBlendWriteMode
    {
        ALPHA_BLEND_WRITE_MODE_DISABLED = 0,
        ALPHA_BLEND_WRITE_MODE_RGB = 1,
        ALPHA_BLEND_WRITE_MODE_RGBA = 2
    };

    struct RendererShadowState
    {
        int uiDirty;                                        // 0x00
        unsigned char pad04[0xA4];
        DepthStencilDepthMode eDepthStencilDepthMode;       // 0xa8
        int eDepthStencilStencilMode;                       // 0xac
        DepthStencilExtraMode eDepthStencilExMode;          // 0xb0
        unsigned int uiStencilRef;                          // 0xb4
        RasterStateFillMode eRasterStateFillMode;           // 0xb8
        RasterStateCullMode eRasterStateCullMode;           // 0xbc
        RasterStateDepthBiasMode eRasterStateDepthBiasMode; // 0xc0
        int eRasterStateScissorMode;                        // 0xc4
        AlphaBlendMode eAlphaBlendMode;                     // 0xc8
        int eAlphaBlendAlphaToCoverage;                     // 0xcc
        AlphaBlendWriteMode eAlphaBlendWriteMode;           // 0xd0
    };

    struct Context
    {
        unsigned char pad00[0x1B70];
        RendererShadowState ShadowState;
    };

    class State
    {
    public:
        void SetCameraData(const NiCamera* apCamera, bool abJitter, float afNear, float afFar);
        void CacheCameraData(const NiCamera* apCamera, bool abPrevious);
        void UpdateAllPreviousFrameCameraData();
    };

    class Renderer
    {
    public:
        void Flush();
        void SetClearColor(float afR, float afG, float afB, float afA);
        void SetClearStencil(unsigned int auiStencil);
        void ClearDepthStencil(ClearDepthStencilTarget aeTarget);
        void DoZPrePass(NiCamera* apCamera1, NiCamera* apCamera2, float af1, float af2, float af3, float af4);
    };

    class RenderTargetManager
    {
    public:
        void SetCurrentRenderTarget(int aiSlot, int aiTarget, SetRenderTargetMode aeMode);
        void SetCurrentDepthStencilTarget(int aiTarget, SetRenderTargetMode aeMode, int aiSlice, bool abReadOnly);
        void SetCurrentViewportDefault();
    };

    extern Renderer gRenderer;
}

extern "C"
{
    void BSGraphics_RenderTargetManager_SyncRenderTarget(BSGraphics::RenderTargetManager* apMgr, int aiTarget, unsigned int auiSlot);
    void BSGraphics_RenderTargetManager_SyncDepthTarget(BSGraphics::RenderTargetManager* apMgr, int aiTarget);
    BSLight* ShadowSceneNode_GetLight_uint(const ShadowSceneNode* apSSN, unsigned int auiIndex);
    BSShadowLight* ShadowSceneNode_GetShadowLight(const ShadowSceneNode* apSSN, unsigned int auiIndex);
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern BSGraphics::State BSGraphics_gState;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern const NiMatrix3 NiMatrix3_IDENTITY; // NiMatrix3::IDENTITY
extern bool ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled;            // ImageSpaceEffectScalableAmbientObscuranceCS::IsDownscaled
extern unsigned int BSDFLightShader_uiNonOrthoFilter;    // BSDFLightShader::uiNonOrthoFilter
extern const NiCamera* BSShaderManager_spCamera;
extern ShadowSceneNode* BSShaderManager_St;
extern bool BSShaderManager_St_bDeferredRGBEmit;
extern bool BSShaderManager_St_bDeferredRGBSpec;
extern unsigned int BSShaderManager_St_usDebugMode;
extern unsigned int BSShaderManager_St_uiCameraInWaterState;
extern NiColor BSShaderManager_kBackgroundColor;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern BSDFCompositeShader* BSDFCompositeShader_pInstance;
extern BSDFLightShader* BSDFLightShader_pInstance;

static __forceinline BSGraphics::RendererShadowState& GetShadowState()
{
    BSGraphics::Context* pCtx = BSGraphics_pCurContext;
    return pCtx ? pCtx->ShadowState : BSGraphics_pDefaultContext->ShadowState;
}

static __forceinline void SetDepthStencilDepthMode(BSGraphics::DepthStencilDepthMode aeMode)
{
    BSGraphics::RendererShadowState& s = GetShadowState();
    if (s.eDepthStencilDepthMode != aeMode)
    {
        s.eDepthStencilDepthMode = aeMode;
        s.uiDirty |= 0x4;
    }
}

static __forceinline void SetDepthStencilExMode(BSGraphics::DepthStencilExtraMode aeMode)
{
    BSGraphics::RendererShadowState& s = GetShadowState();
    if (s.eDepthStencilExMode != aeMode)
    {
        s.eDepthStencilExMode = aeMode;
        s.uiDirty |= 0x4;
    }
}

static __forceinline void SetRasterStateFillMode(BSGraphics::RasterStateFillMode aeMode)
{
    BSGraphics::RendererShadowState& s = GetShadowState();
    if (s.eRasterStateFillMode != aeMode)
    {
        s.eRasterStateFillMode = aeMode;
        s.uiDirty |= 0x8;
    }
}

static __forceinline void SetRasterStateCullMode(BSGraphics::RasterStateCullMode aeMode)
{
    BSGraphics::RendererShadowState& s = GetShadowState();
    if (s.eRasterStateCullMode != aeMode)
    {
        s.eRasterStateCullMode = aeMode;
        s.uiDirty |= 0x8;
    }
}

static __forceinline void SetRasterStateDepthBiasMode(BSGraphics::RasterStateDepthBiasMode aeMode)
{
    BSGraphics::RendererShadowState& s = GetShadowState();
    if (s.eRasterStateDepthBiasMode != aeMode)
    {
        s.eRasterStateDepthBiasMode = aeMode;
        s.uiDirty |= 0x8;
    }
}

static __forceinline void SetAlphaBlendMode(BSGraphics::AlphaBlendMode aeMode)
{
    BSGraphics::RendererShadowState& s = GetShadowState();
    if (s.eAlphaBlendMode != aeMode)
    {
        s.eAlphaBlendMode = aeMode;
        s.uiDirty |= 0x10;
    }
}

static __forceinline void SetAlphaBlendWriteMode(BSGraphics::AlphaBlendWriteMode aeMode)
{
    BSGraphics::RendererShadowState& s = GetShadowState();
    if (s.eAlphaBlendWriteMode != aeMode)
    {
        s.eAlphaBlendWriteMode = aeMode;
        s.uiDirty |= 0x10;
    }
}

class BSShaderUtil
{
public:
    static void RenderSceneDeferred(
        NiCamera* apCamera,
        BSShaderAccumulator* apAccumulator,
        NiCullingProcess& aCuller,
        ShadowSceneNode* apSSN,
        int auiOutputTarget,
        int auiDepthBuffer,
        bool aRenderAlphaMask,
        bool aCameraJitter);
};

// src: PC_PDB_2019 0x14281b3c0
void BSShaderUtil::RenderSceneDeferred(
    NiCamera* apCamera,
    BSShaderAccumulator* apAccumulator,
    NiCullingProcess& aCuller,
    ShadowSceneNode* apSSN,
    int auiOutputTarget,
    int auiDepthBuffer,
    bool aRenderAlphaMask,
    bool aCameraJitter)
{
    ShadowSceneNode* pActiveSSN = apSSN;
    if (!pActiveSSN)
        pActiveSSN = BSShaderManager_St;

    SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_DISABLED);

    BSGraphics_gState.CacheCameraData(apCamera, true);
    BSGraphics_gState.CacheCameraData(apCamera, false);
    BSGraphics_gState.UpdateAllPreviousFrameCameraData();
    BSGraphics_gState.SetCameraData(apCamera, aCameraJitter, 0.0f, 1.0f);

    BSGraphics::gRenderer.DoZPrePass(0, 0, 0.0f, 1.0f, 0.0f, 1.0f);

    apAccumulator->RenderOpaqueDecals();
    apAccumulator->RenderBatches(4, false, -1);
    apAccumulator->RenderGeometryGroup(0, false);
    BSDistantObjectInstanceRenderer::QInstance().Render();
    apAccumulator->RenderGeometryGroup(1, false);
    apAccumulator->RenderBlendedDecals();

    BSGraphics_RenderTargetManager_SyncRenderTarget(&BSGraphics_gRenderTargetManager, 26, 0);
    BSGraphics_RenderTargetManager_SyncRenderTarget(&BSGraphics_gRenderTargetManager, 27, 1);
    BSGraphics_RenderTargetManager_SyncRenderTarget(&BSGraphics_gRenderTargetManager, 29, 2);
    BSGraphics_RenderTargetManager_SyncRenderTarget(&BSGraphics_gRenderTargetManager, 30, 3);
    if (BSShaderManager_St_bDeferredRGBEmit)
    {
        BSGraphics_RenderTargetManager_SyncRenderTarget(&BSGraphics_gRenderTargetManager, 31, 4);
    }
    BSGraphics_RenderTargetManager_SyncRenderTarget(&BSGraphics_gRenderTargetManager, 32, 5);
    BSGraphics_RenderTargetManager_SyncDepthTarget(&BSGraphics_gRenderTargetManager, 1);

    if (ImageSpaceManager_pInstance->ppEffectList[ImageSpaceManager::EFFECT_SAO]->IsActive())
    {
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, -1, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(2, -1, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(3, -1, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(4, -1, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(5, -1, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(0, BSGraphics::SRTM_NO_CLEAR, 0, false);
        BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
        ImageSpaceManager_pInstance->RenderEffect(ImageSpaceManager::EFFECT_SAO, 0, 37, 0);
    }

    if (ImageSpaceManager_pInstance->ppEffectList[ImageSpaceManager::EFFECT_SAO_CS]->IsActive())
    {
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, -1, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(2, -1, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(3, -1, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(4, -1, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(5, -1, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(0, BSGraphics::SRTM_NO_CLEAR, 0, false);
        BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
        ImageSpaceManager_pInstance->RenderEffect(ImageSpaceManager::EFFECT_SAO_CS, 0, 37, 0);
    }

    if (NVHBAO::QEnabled())
    {
        ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled = false;
        static_cast<ImageSpaceEffectScalableAmbientObscuranceCS*>(
            ImageSpaceManager_pInstance->ppEffectList[ImageSpaceManager::EFFECT_SAO_CS])->ActivateFullResolution();
        DrawWorld::NvidiaHBAO();
    }

    SetRasterStateFillMode(BSGraphics::RASTER_STATE_FILL_MODE_SOLID);
    SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB);
    SetRasterStateDepthBiasMode(BSGraphics::RASTER_STATE_DEPTHBIAS_MODE_NONE);

    BSGraphics::gRenderer.SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_RGBA);

    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 33, BSGraphics::SRTM_CLEAR);
    if (BSShaderManager_St_bDeferredRGBSpec)
    {
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, 34, BSGraphics::SRTM_CLEAR);
    }
    else
    {
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_NO_CLEAR);
    }
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(2, -1, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, BSGraphics::SRTM_FORCE_COPY_RESTORE, 0, false);
    BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();

    BSGraphics_gState.SetCameraData(apCamera, aCameraJitter, 0.0f, 1.0f);
    BSGraphics::gRenderer.SetClearStencil(0);
    BSGraphics::gRenderer.Flush();
    BSGraphics::gRenderer.ClearDepthStencil(BSGraphics::CLEAR_DEPTH_STENCIL_TARGET_STENCIL);
    BSGraphics::gRenderer.SetClearColor(BSShaderManager_kBackgroundColor.r, BSShaderManager_kBackgroundColor.g, BSShaderManager_kBackgroundColor.b, 1.0f);
    SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB);

    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 33, BSGraphics::SRTM_NO_CLEAR);
    if (BSShaderManager_St_bDeferredRGBSpec)
    {
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, 34, BSGraphics::SRTM_NO_CLEAR);
    }
    BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, BSGraphics::SRTM_NO_CLEAR, 0, false);
    BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();

    for (unsigned int i = 0; i < apSSN->GetLightCount(); ++i)
    {
        BSLight* plight = ShadowSceneNode_GetLight_uint(apSSN, i);
        plight->TestFrustumCull(aCuller);
        if (plight->usFrustumCull != 0xFF)
        {
            unsigned int uiPass = (plight->kShape == BSLight::BSL_SHAPE_CONE) ? 0x400 : 0x4;
            if (plight->bAttenuationOnly)
            {
                uiPass |= 0x800;
            }
            else if (plight->bSpecular)
            {
                uiPass |= 0x200;
            }
            if (plight->bIgnoreRoughness)
            {
                uiPass |= 0x4000;
            }
            if (plight->bIgnoreRim)
            {
                uiPass |= 0x8000;
            }
            if (plight->spGoboTexture != 0)
            {
                uiPass |= 0x1000;
            }

            BSRenderPass temppass(BSDFLightShader_pInstance, 0, plight->QRenderGeometry(), uiPass, 1, &plight);
            temppass.ucLODMode = 0;
            temppass.uiPassEnum |= 0x100;

            SetDepthStencilExMode(BSGraphics::DEPTH_STENCIL_EX_DFLIGHT_STEP0);
            SetRasterStateCullMode(BSGraphics::RASTER_STATE_CULL_MODE_NONE);
            SetAlphaBlendMode(BSGraphics::ALPHA_BLEND_MODE_DISABLED);
            SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_DISABLED);
            BSGraphics::gRenderer.Flush();
            BSBatchRenderer::RenderPassImmediately(&temppass, temppass.uiPassEnum, false);

            temppass.uiPassEnum &= ~0x100u;
            SetDepthStencilExMode(BSGraphics::DEPTH_STENCIL_EX_DFLIGHT_STEP1);
            SetRasterStateCullMode(BSGraphics::RASTER_STATE_CULL_MODE_FRONT);
            SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB);
            SetAlphaBlendMode(BSGraphics::ALPHA_BLEND_MODE_ONE_ONE);
            BSGraphics::gRenderer.Flush();
            BSBatchRenderer::RenderPassImmediately(&temppass, temppass.uiPassEnum, false);
            BSBatchRenderer::EndPass();

            if (BSShaderManager_St_usDebugMode == 32)
            {
                BSGeometry* pSphere = static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->spSphereShape;
                pSphere->m_kWorld.m_Translate = plight->spLight->m_kWorld.m_Translate;
                pSphere->m_kWorld.m_fScale = plight->spLight->m_kSpec.r;
                pSphere->m_kWorld.m_Rotate = NiMatrix3_IDENTITY;
                SetAlphaBlendMode(BSGraphics::ALPHA_BLEND_MODE_ONE_ONE);
                BSShaderProperty::RenderPassArray* pPasses =
                    static_cast<BSShaderProperty*>(pSphere->spProperties[1].operator NiProperty*())->GetRenderPasses(pSphere, 0xFF, apAccumulator);
                BSBatchRenderer::RenderPassImmediately(pPasses->pPassList, pPasses->pPassList->uiPassEnum, false);
            }
        }

        BSBatchRenderer::EndPass();
        SetRasterStateCullMode(BSGraphics::RASTER_STATE_CULL_MODE_BACK);
        SetDepthStencilDepthMode(BSGraphics::DEPTH_STENCIL_DEPTH_MODE_TEST_WRITE);
        SetDepthStencilExMode(BSGraphics::DEPTH_STENCIL_EX_DISABLED);
        SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB);
        SetAlphaBlendMode(BSGraphics::ALPHA_BLEND_MODE_DISABLED);
    }

    for (unsigned int i = 0; i < apSSN->GetShadowLightCount(); ++i)
    {
        BSLight* plight = ShadowSceneNode_GetShadowLight(apSSN, i);
        BSShadowLight* pShadowLight = static_cast<BSShadowLight*>(plight);
        if (!(plight->spLight->m_uFlags & 1) && pShadowLight->UpdateCamerasI(apCamera))
        {
        apSSN->UpdateQueuedLight(pShadowLight);
        if (plight->usFrustumCull != 0xFF && !(plight->spLight->m_uFlags & 1))
        {

        SetAlphaBlendMode(BSGraphics::ALPHA_BLEND_MODE_DISABLED);
        BSCullingGroup kgroup;
        kgroup.StartAdding(apCamera);
        if (pShadowLight->uiSceneAccumSize == 0)
        {
            kgroup.Add(apSSN, apSSN->m_kWorldBound, 0);
        }
        pShadowLight->Accumulate(&kgroup);
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_NO_CLEAR);
        pShadowLight->Render(7);
        kgroup.Cleanup(true, true);

        BSGraphics_gState.SetCameraData(apCamera, false, 0.0f, 1.0f);
        BSShaderManager_spCamera = apCamera;

        if (pShadowLight->pShadowMapData[0].iShadowMap != -1)
        {
        unsigned int uiPass;
        BSGeometry* pGeom;
        if (pShadowLight->GetIsDualParabolicLight())
        {
            uiPass = 0x8;
            pGeom = static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->spSphereShape;
        }
        else if (pShadowLight->GetIsParabolicLight())
        {
            uiPass = 0x10;
            pGeom = static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->spSphereShape;
        }
        else
        {
            uiPass = 0x20;
            pGeom = plight->QRenderGeometry();
        }

        if (plight->bAttenuationOnly)
        {
            uiPass |= 0x800;
        }
        else if (plight->bSpecular)
        {
            uiPass |= 0x200;
        }
        if (plight->bIgnoreRoughness)
        {
            uiPass |= 0x4000;
        }
        if (plight->bIgnoreRim)
        {
            uiPass |= 0x8000;
        }
        if (plight->spGoboTexture != 0)
        {
            uiPass |= 0x1000;
        }
        uiPass |= BSDFLightShaderCommonFeatures::ConvertFilterSettingToFeature(BSDFLightShader_uiNonOrthoFilter);

        SetDepthStencilDepthMode(BSGraphics::DEPTH_STENCIL_DEPTH_MODE_TESTGREATEREQUAL);
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 33, BSGraphics::SRTM_NO_CLEAR);
        if (BSShaderManager_St_bDeferredRGBSpec)
        {
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, 34, BSGraphics::SRTM_NO_CLEAR);
        }
        BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, BSGraphics::SRTM_NO_CLEAR, 0, false);
        BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
        BSGraphics::gRenderer.Flush();

        BSRenderPass temppass(BSDFLightShader_pInstance, 0, pGeom, uiPass, 1, &plight);
        temppass.ucLODMode = 0;
        temppass.uiPassEnum |= 0x100;

        SetDepthStencilExMode(BSGraphics::DEPTH_STENCIL_EX_DFLIGHT_STEP0);
        SetRasterStateCullMode(BSGraphics::RASTER_STATE_CULL_MODE_NONE);
        SetAlphaBlendMode(BSGraphics::ALPHA_BLEND_MODE_DISABLED);
        SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_DISABLED);
        BSGraphics::gRenderer.Flush();
        BSBatchRenderer::RenderPassImmediately(&temppass, temppass.uiPassEnum, false);

        temppass.uiPassEnum &= ~0x100u;
        SetDepthStencilExMode(BSGraphics::DEPTH_STENCIL_EX_DFLIGHT_STEP1);
        SetRasterStateCullMode(BSGraphics::RASTER_STATE_CULL_MODE_FRONT);
        SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB);
        BSGraphics::gRenderer.Flush();
        SetRasterStateCullMode(BSGraphics::RASTER_STATE_CULL_MODE_FRONT);
        SetAlphaBlendMode(BSGraphics::ALPHA_BLEND_MODE_ONE_ONE);
        BSBatchRenderer::RenderPassImmediately(&temppass, temppass.uiPassEnum, false);
        BSBatchRenderer::EndPass();
        SetDepthStencilExMode(BSGraphics::DEPTH_STENCIL_EX_DISABLED);

        if (BSShaderManager_St_usDebugMode == 32)
        {
            pGeom->m_kWorld.m_Translate = plight->spLight->m_kWorld.m_Translate;
            if (pShadowLight->GetIsFrustumLight())
            {
                pGeom->m_kWorld.m_fScale = 1.0f;
                pGeom->m_kWorld.m_Rotate = plight->spLight->m_kWorld.m_Rotate;
            }
            else
            {
                pGeom->m_kWorld.m_fScale = plight->spLight->m_kSpec.r;
                pGeom->m_kWorld.m_Rotate = NiMatrix3_IDENTITY;
            }
            BSShaderProperty::RenderPassArray* pPasses =
                static_cast<BSShaderProperty*>(pGeom->spProperties[1].operator NiProperty*())->GetRenderPasses(pGeom, 0xFF, apAccumulator);
            BSBatchRenderer::RenderPassImmediately(pPasses->pPassList, pPasses->pPassList->uiPassEnum, false);
        }
        }
    }
        }
        }

    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, auiOutputTarget, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(auiDepthBuffer, BSGraphics::SRTM_NO_CLEAR, 0, false);
    BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();

    unsigned int uiCompositePass = 0x28;
    if (!apAccumulator->QPassesWithinRange(6, 0, 0xFFFFFFFF))
    {
        uiCompositePass = 0x68;
    }
    if (ImageSpaceManager_pInstance->ppEffectList[ImageSpaceManager::EFFECT_AO]->IsActive() ||
        ImageSpaceManager_pInstance->ppEffectList[ImageSpaceManager::EFFECT_SAO]->IsActive() ||
        static_cast<ImageSpaceEffectScalableAmbientObscuranceCS*>(
            ImageSpaceManager_pInstance->ppEffectList[ImageSpaceManager::EFFECT_SAO_CS])->AOEnabled)
    {
        uiCompositePass |= 0x200;
    }
    if (pActiveSSN->fWorldWetnessLevel > 0.0f)
    {
        uiCompositePass |= 0x20000;
    }
    if (aRenderAlphaMask)
    {
        uiCompositePass |= 0x100000;
    }

    BSRenderPass temppass(
        BSDFCompositeShader_pInstance,
        0,
        static_cast<BSDFCompositeShader*>(BSShaderManager::GetShader(6))->spScreenTriShape,
        uiCompositePass,
        0,
        0);
    temppass.ucLODMode = 0;
    BSBatchRenderer::RenderPassImmediately(&temppass, temppass.uiPassEnum, false);
    BSBatchRenderer::EndPass();

    apAccumulator->RenderBatches(6, false, -1);

    if ((uiCompositePass & 0x40) == 0)
    {
        BSRenderPass temppass2(
            BSDFCompositeShader_pInstance,
            0,
            static_cast<BSDFCompositeShader*>(BSShaderManager::GetShader(6))->spScreenTriShape,
            0x40,
            0,
            0);
        temppass2.ucLODMode = 0;
        BSBatchRenderer::RenderPassImmediately(&temppass2, temppass2.uiPassEnum, false);
        BSBatchRenderer::EndPass();
    }

    SetAlphaBlendWriteMode(BSGraphics::ALPHA_BLEND_WRITE_MODE_RGB);
    apAccumulator->RenderBatches(0, false, -1);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, 32, BSGraphics::SRTM_NO_CLEAR);
    apAccumulator->RenderBatchesInOrder(7, true);
    apAccumulator->RenderGeometryGroup(14, false);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_NO_CLEAR);
    apAccumulator->SortAlphaPasses();
    if (BSShaderManager_St_uiCameraInWaterState == 3)
    {
        apAccumulator->RenderAlphaGeometry();
    }
    apAccumulator->RenderGeometryGroup(8, false);
    BSShaderAccumulator::FinishAccumulating_Standard_PostResolveDepth(apAccumulator);

    if (static_cast<int>(apAccumulator->BatchRenderer.pGeometryGroupsA[15]->uiCount) > 0)
    {
        ImageSpaceManager_pInstance->RenderEffect(ImageSpaceManager::EFFECT_TOP_LEVEL_END, 1, 2, 0);
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 1, BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, BSGraphics::SRTM_NO_CLEAR, 0, false);
        apAccumulator->RenderGeometryGroup(15, false);
    }

    apAccumulator->RenderGeometryGroup(18, false);
}
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
