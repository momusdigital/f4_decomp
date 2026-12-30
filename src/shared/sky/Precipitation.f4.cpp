// Functions of shared/sky/Precipitation in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiTransform.h"
#include "Setting.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/BSGeometry.h"
#include "types/NiCamera.h"
#include "types/NiAccumulator.h"
#include "types/BSCuller.h"
#include "types/BSCompoundFrustum.h"
#include "enums/BSGraphics.h"

// @f4 0x140649190  shared/sky/Precipitation.cpp:112
namespace ns_Precipitation_dtor {


struct TextureEntry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(TextureEntry* apEntry);
extern "C" void BSResource_EntryQueue_Push_NiTexture(void* apQueue, TextureEntry* apEntry);

struct TextureEntryQueue
{
    uint64_t m_kHead;
    uint64_t m_kTail;
    uint64_t m_kLock;

    void Push(TextureEntry* apEntry)
    {
        BSResource_EntryQueue_Push_NiTexture(this, apEntry);
    }
};

struct TextureEntryDB
{
    TextureEntry* m_apEntryTable[0x44e0];
    TextureEntryQueue m_kQueues[64];
    uint32_t m_uiCurrentQueue;

    void Release(TextureEntry* apEntry)
    {
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        {
            uint32_t uiIdx = m_uiCurrentQueue + 0x3fu;
            const uint32_t* pIdx = &uiIdx;
            m_kQueues[*pIdx & 0x3fu].Push(apEntry);
        }
    }
};

extern "C" TextureEntryDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

struct TextureHandle
{
    TextureEntry* m_pEntry;

    ~TextureHandle()
    {
        if (m_pEntry)
            BSTSingletonSDMBase_pinstanceS_BSTextureDB->Release(m_pEntry);
    }
};

class BSFixedString
{
public:
    ~BSFixedString();

    const char* m_pData;
};

class Precipitation
{
private:
    virtual ~Precipitation();

public:
    struct OcclusionMapData
    {
        ~OcclusionMapData();

        uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
        uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
        uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    };

    uint64_t m_kAlignPad;
    OcclusionMapData kOcclusionData;
    BSFixedString WaterEnvMapName;
    TextureHandle hWaterEnvMapTexture;
    NiPointer<BSGeometry> spCurrentPrecip;
    NiPointer<BSGeometry> spLastPrecip;
    float fLastCubeSize;
    float fCurrentParticleDensity;
    float fLastParticleDensity;
    float PrevWetness;
};

// src: PC_PDB_2019 0x140649190
Precipitation::~Precipitation()
{
    spCurrentPrecip = 0;
    spLastPrecip = 0;
}
}   // namespace ns_Precipitation_dtor

// @f4 0x140649be0  shared/sky/Precipitation.cpp:271
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Precipitation_RenderOcclusionMapImpl {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
template <class T> class NiPointer
{
  public:
    T* m_pObject;
    NiPointer(T* v)
    {
        if (v)
            v->IncRefCount();
        m_pObject = v;
    }
    NiPointer(const NiPointer& v)
    {
        T* o = v.m_pObject;
        if (o)
            o->IncRefCount();
        m_pObject = o;
    }
    operator T*() const { return m_pObject; }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};
namespace DirectX
{
struct XMMATRIX
{
    __m128 r[4];
    XMMATRIX& operator=(const XMMATRIX& m)
    {
        r[0] = m.r[0];
        r[1] = m.r[1];
        r[2] = m.r[2];
        r[3] = m.r[3];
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
extern const __m128 DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2;
extern XMMATRIX ImageSpaceEffectRainSplash_XmOcclusionS;
static inline XMMATRIX Translation(float x, float y, float z)
{
    XMMATRIX m;
    m.r[0] = DirectX_g_XMIdentityR0;
    m.r[1] = DirectX_g_XMIdentityR1;
    m.r[2] = DirectX_g_XMIdentityR2;
    m.r[3] = _mm_set_ps(1.f, z, y, x);
    return m;
}
struct CameraState
{
    char state[0x7a0];
    XMMATRIX viewProj;
};
struct GraphicsContext
{
    char state[0x1b70];
    CameraState cameraState;
};
extern __declspec(thread) GraphicsContext* BSGraphics_pCurContext;
extern GraphicsContext* BSGraphics_pDefaultContext;
struct SceneGraph
{
    char graph[0x140];
    NiCamera* camera;
};
extern SceneGraph* Main_spWorldRoot;
class BSParticleShaderCubeEmitter
{
  public:
    char emitterData[0xed0];
    XMMATRIX kOcclusionWorldViewProj;
};
class NiPlane
{
  public:
    NiPlane();
    NiPoint3 normal;
    float constant;
    NiPlane& operator=(const NiPlane& other)
    {
        normal.x = other.normal.x;
        normal.y = other.normal.y;
        normal.z = other.normal.z;
        constant = other.constant;
        return *this;
    }
};
class NiFrustumPlanes
{
  public:
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
    NiFrustumPlanes() : m_uiActivePlanes(63), m_uiBasePlaneStates(63) {}
};
class NiCullingProcess
{
  public:
    char cullState[0x11f];
    bool useCustomPlanes;
};
class BSCullingProcess : public NiCullingProcess
{
};
class BSShaderAccumulator : public NiAccumulator
{
};
namespace CullingJob
{
struct SubGroup;
}
template <class T, class A, unsigned N> class BSTObjectArena
{
  public:
    void *head, **next, *tail, *freePages;
    T *pEnd, *pBegin;
    unsigned size;
    BSTObjectArena() : head(0), next(&head), tail(0), freePages(0), pEnd(0), pBegin(0), size(0) {}
    ~BSTObjectArena();
};
class BSCullingGroup
{
  public:
    struct CullerArenaAlloc
    {
    };
    __m128 pCullingPlanes[6];
    BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis, bCallFadeNodeOnVisible, bIgnorePrecull;
    BSCullingGroup()
        : pCurN(0), pCurP1(0), pCurP2(0), pCompoundFrustum(0), pCamera(0), bUseExistingVis(false),
          bCallFadeNodeOnVisible(false), bIgnorePrecull(false)
    {
    }
};
class Precipitation
{
    struct OcclusionMapData
    {
        XMMATRIX kProjection;
        NiPointer<NiCamera> spCamera;
        NiPointer<BSShaderAccumulator> spAccumulator;
        int iOcclusionMap;
        BSCullingProcess* pCullingProcess;
    };
    char precipitationState[16];
    OcclusionMapData kOcclusionData;
    void ComputeProjection(NiPointer<NiCamera>) const;
    void RenderOcclusionMapImpl(BSParticleShaderCubeEmitter*);
};
class SceneRoot
{
  public:
    char sceneState[0x18];
    NiAVObject* root;
};
class World
{
  public:
    char worldState[0x128];
    SceneRoot* scene;
};
extern World* BSShaderManager_St;
extern char BSGraphics_gRenderer[], BSGraphics_gState[], BSGraphics_gRenderTargetManager[];
extern void BSGraphics_Renderer_Lock(void* self);
extern void BSGraphics_Renderer_SetClearColor(void* self, float r, float g, float b, float a);
extern void BSGraphics_State_SetCameraData(void* self, class NiCamera const* apCamera, bool aAddJitter, float aDepthNear,
                          float aDepthFar);
extern void BSGraphics_RenderTargetManager_AcquireRenderTarget(void* self, int aRenderTarget);
extern void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void* self, int aIndex, int aRenderTarget, int aMode);
extern void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void* self, int aDepthStencilTarget, int aMode, int aSlice, bool abUseHTILE);
extern void BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(void* self);
extern void BSCullingProcess_SetAccumulator(BSCullingProcess* self, class NiAccumulator* apAccumulator);
extern bool BSPreCulledObjects_QEnabled();
extern void BSCullingGroup_StartAdding(BSCullingGroup* self, class NiCamera const* apCamera);
extern void NiFrustumPlanes_Set_NiCamera(NiFrustumPlanes* self, class NiCamera const& kCam);
extern void NiCullingProcess_SetCustomCullPlanes(NiCullingProcess* self, class NiFrustumPlanes const& arPlanes);
extern void BSCullingGroup_SetClipPlanes(BSCullingGroup* self, class NiFrustumPlanes const& apPlanes);
extern void BSPreCulledObjects_AddToRainCullingGroup(class BSCullingGroup& arCullingGroup);
extern void BSCullingGroup_Process(BSCullingGroup* self, bool abFirstStageOnly);
extern void BSCullingGroup_AccumulatePasses(BSCullingGroup const* self, class BSShaderAccumulator* apAccumulator);
extern void BSCullingGroup_Cleanup(BSCullingGroup* self, bool abCleanP1, bool abCleanP2);
extern void BSShaderUtil_AccumulateScene(class NiCamera* apCamera, class NiAVObject* apScene,
                          class BSCullingProcess& aCuller, bool abFadeNodeOnVisible);
extern void BSShaderUtil_RenderScene(class NiCamera* apCamera, class BSShaderAccumulator* apAccumulator,
                          bool abAddTemporalAAJitter);
extern void BSGraphics_RenderTargetManager_ReleaseRenderTarget(void* self, int aRenderTarget);
extern void BSGraphics_Renderer_RestorePreviousClearColor(void* self);
extern void BSGraphics_Renderer_Unlock(void* self);

// src: PC_PDB_2019 0x140649be0
void Precipitation::RenderOcclusionMapImpl(BSParticleShaderCubeEmitter* apEmitter)
{
    ComputeProjection(kOcclusionData.spCamera);
    BSGraphics_Renderer_Lock(BSGraphics_gRenderer);
    BSGraphics_Renderer_SetClearColor(BSGraphics_gRenderer, 1.f, 1.f, 1.f, 1.f);
    BSGraphics_State_SetCameraData(BSGraphics_gState, kOcclusionData.spCamera, false, 0.f, 1.f);
    NiPointer<NiCamera> mainCamera(Main_spWorldRoot->camera);
    const NiCamera* camera = kOcclusionData.spCamera;
    const NiPoint3 eye = mainCamera.m_pObject->m_kWorld.m_Translate;
    const NiPoint3 origin = camera->m_kWorld.m_Translate;
    const NiPoint3 delta = eye - origin;
    XMMATRIX worldToView = Translation(delta.x, delta.y, delta.z);
    CameraState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->cameraState : BSGraphics_pDefaultContext->cameraState;
    XMMATRIX occlusionWorldViewProj = DirectX::XMMatrixMultiplyTranspose(worldToView, state.viewProj);
    if (apEmitter)
        apEmitter->kOcclusionWorldViewProj = occlusionWorldViewProj;
    ImageSpaceEffectRainSplash_XmOcclusionS = occlusionWorldViewProj;
    BSGraphics_RenderTargetManager_AcquireRenderTarget(BSGraphics_gRenderTargetManager, 86);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics_gRenderTargetManager, 0, 86, BSGraphics::SRTM_CLEAR);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(BSGraphics_gRenderTargetManager, 8, BSGraphics::SRTM_CLEAR, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(BSGraphics_gRenderTargetManager);
    BSCullingProcess_SetAccumulator(kOcclusionData.pCullingProcess, kOcclusionData.spAccumulator.m_pObject);
    NiAVObject* scene = BSShaderManager_St->scene->root;
    if (BSPreCulledObjects_QEnabled())
    {
        BSCullingGroup kcullgroup;
        BSCullingGroup_StartAdding(&kcullgroup, kOcclusionData.spCamera);
        NiFrustumPlanes ktempplanes;
        NiFrustumPlanes_Set_NiCamera(&ktempplanes, *kOcclusionData.spCamera);
        ktempplanes.m_akCullingPlanes[0] = ktempplanes.m_akCullingPlanes[1];
        NiCullingProcess_SetCustomCullPlanes(kOcclusionData.pCullingProcess, ktempplanes);
        kOcclusionData.pCullingProcess->useCustomPlanes = true;
        BSCullingGroup_SetClipPlanes(&kcullgroup, ktempplanes);
        BSPreCulledObjects_AddToRainCullingGroup(kcullgroup);
        BSCullingGroup_Process(&kcullgroup, false);
        BSCullingGroup_AccumulatePasses(&kcullgroup, kOcclusionData.spAccumulator.m_pObject);
        BSCullingGroup_Cleanup(&kcullgroup, true, true);
    }
    else
        BSShaderUtil_AccumulateScene(kOcclusionData.spCamera, scene, *kOcclusionData.pCullingProcess, false);
    BSShaderUtil_RenderScene(kOcclusionData.spCamera, kOcclusionData.spAccumulator.m_pObject, false);
    BSCullingProcess_SetAccumulator(kOcclusionData.pCullingProcess, 0);
    BSGraphics_RenderTargetManager_ReleaseRenderTarget(BSGraphics_gRenderTargetManager, 86);
    BSGraphics_Renderer_RestorePreviousClearColor(BSGraphics_gRenderer);
    BSGraphics_Renderer_Unlock(BSGraphics_gRenderer);
}
}   // namespace ns_Precipitation_RenderOcclusionMapImpl
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1429da4a0  shared/sky/Precipitation.cpp:74
namespace ns_init_fPrecipWindMult {
// src: PC_PDB_2019 0x1429da4a0: fPrecipWindMult. One definition, two functions: its dynamic initializer 0x1429da4a0 and its atexit
// destructor 0x142b70a80.
SettingT<GameSettingCollection> fPrecipWindMult("fPrecipWindMult", 500.0f);
}   // namespace ns_init_fPrecipWindMult

// @f4 0x142b70a80
// src: PC_PDB_2019 0x1429da4a0: fPrecipWindMult. One definition, two functions: its dynamic initializer 0x1429da4a0 and its atexit
// destructor 0x142b70a80.
SettingT<GameSettingCollection> fPrecipWindMult("fPrecipWindMult", 500.0f);
