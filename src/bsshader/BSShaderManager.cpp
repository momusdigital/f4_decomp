// Functions of bsshader/BSShaderManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPoint2.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/RefBase.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TableEntry.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "Setting.h"
#include "shared/NiColorA.h"
#include "shared/NiColor.h"
#include "NiPointer.h"
#include "shared/OwnedObject.h"
#include "types/BSGeometry.h"
#include "NiAVObject.h"
#include "types/NiRTTI.h"
#include "types/BSLightingShaderProperty.h"
#include "types/BSShaderManager.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x1427d4dd0  bsshader/BSShaderManager.cpp:808
namespace ns_BSShaderManager_GetShader {
class BSShader;
extern void* BSShaderManager_pspShader[];

void* BSShaderManager_GetShader(int32_t aiShaderIndex)
{
    return BSShaderManager_pspShader[aiShaderIndex];
}
}   // namespace ns_BSShaderManager_GetShader

// @f4 0x1427d4df0  bsshader/BSShaderManager.cpp:559

struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    unsigned int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern Object* __restrict BSShaderManager_St_spPipboyFXTexture_m_pObject;
extern Object2* BSShaderManager_St_spClipVolumeGeom_m_pObject;
extern Object5* BSShaderManager_spMainCamera;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern int BSShaderManager_DismembermentTextureArray_iSize;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSGraphics_gState[];
extern unsigned char BSShaderManager_bInitialized;
extern bool BSShaderManager_pspShader[];
extern void* BSShaderManager_pCurrentShaderAccumulator;
extern void* BSShaderManager_spCamera;
extern void* BSShaderManager_DismembermentTextureArray;
extern void* ImageSpaceManager_pInstance;
void* BSsprintf_char_uint64(void*, int, const char*, int, int);
void* MemoryManager_Deallocate(void*, void*, int32_t);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSGraphics_State_DestroyDefaultTextures(void*);
void* ImageSpaceManager_dtor(void*);
void* BSDismemberCompute_KillSDM();
void* BSLight_KillSDM();
void* BSDFDecals_Compute_KillSDM();
void* BSSkinnedDecalCompute_KillSDM();
void* BSMeshCombinerComputeShader_KillSDM();

void BSShaderManager::Free(bool apArg1)
{
    unsigned char tmp[256];
    if (apArg1 != 0)
    {
        BSGraphics_State_DestroyDefaultTextures(BSGraphics_gState);
        if (BSShaderManager_St_spPipboyFXTexture_m_pObject != 0)
        {
            Object* value2 = BSShaderManager_St_spPipboyFXTexture_m_pObject;
            BSShaderManager_St_spPipboyFXTexture_m_pObject = 0;
            long count0 = _InterlockedDecrement((long*)&value2->m8);
            if (!count0)
            {
                value2->vf1();
            }
        }
        if (BSShaderManager_St_spClipVolumeGeom_m_pObject != 0)
        {
            Object2* value4 = BSShaderManager_St_spClipVolumeGeom_m_pObject;
            BSShaderManager_St_spClipVolumeGeom_m_pObject = 0;
            if (_InterlockedDecrement((long*)&value4->m8) == 0)
            {
                value4->vf1();
            }
        }
        BSShaderManager_spCamera = 0;
        void* value10 = ImageSpaceManager_pInstance;
        if (ImageSpaceManager_pInstance != 0)
        {
            void* value6 = ImageSpaceManager_pInstance;
            ImageSpaceManager_dtor(ImageSpaceManager_pInstance);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value6, 0);
            value10 = value6;
        }
        ImageSpaceManager_pInstance = 0;
        int cur2 = 0;
        Object3* cur = (Object3*)BSShaderManager_pspShader;
        do
        {
            if (cur->m0 != 0)
            {
                if (1 < cur->m0->m8)
                {
                    BSsprintf_char_uint64(tmp, 0xff, "Shader %i is leaking.  There are %u references to it on shutdown.", cur2, cur->m0->m8);
                }
                if (cur->m0 != 0)
                {
                    Object4* value14 = cur->m0;
                    (&cur->m0)[0] = 0;
                    if (_InterlockedDecrement((long*)&value14->m8) == 0)
                    {
                        value14->vf1();
                    }
                }
            }
            auto t1 = (uint8_t*)cur;
            cur = (Object3*)(t1 + 0x8);
            cur2 = cur2 + 1;
        } while ((cur2) < 0xd);
        BSShaderManager_bInitialized = 0;
        BSShaderManager_pCurrentShaderAccumulator = 0;
        BSLight_KillSDM();
        BSDismemberCompute_KillSDM();
        BSDFDecals_Compute_KillSDM();
        BSMeshCombinerComputeShader_KillSDM();
        BSSkinnedDecalCompute_KillSDM();
    }
    if (BSShaderManager_spMainCamera != 0)
    {
        Object5* value21 = BSShaderManager_spMainCamera;
        BSShaderManager_spMainCamera = 0;
        if (_InterlockedDecrement((long*)&value21->m8) == 0)
        {
            value21->vf1();
        }
    }
    if (BSShaderManager_DismembermentTextureArray != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&BSShaderManager_DismembermentTextureArray);
        BSShaderManager_DismembermentTextureArray_iSize = 0;
    }
}


// @f4 0x1427d5c60  bsshader/BSShaderManager.cpp:630
namespace ns_BSShaderManager_Reinitialize {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct ImageSpaceManager;

extern bool BSShaderManager_bInitialized;
extern ImageSpaceManager* ImageSpaceManager_pInstance;

void BSShaderManager_Initialize();
void BSBatchRenderer_InitSDM();
void ImageSpaceManager_dtor(ImageSpaceManager* manager);
ImageSpaceManager* ImageSpaceManager_ctor(void* memory);

// Rebuilds the global manager, or takes the other path when the feature is off.
void BSShaderManager_Reinitialize()
{
    if (!BSShaderManager_bInitialized) {
        BSShaderManager_Initialize();
        return;
    }
    BSBatchRenderer_InitSDM();
    ImageSpaceManager* old = ImageSpaceManager_pInstance;
    if (old) {
        ImageSpaceManager_dtor(old);
        MemoryManager_Deallocate(GetMemoryManager(), old, false);
        ImageSpaceManager_pInstance = nullptr;
    }
    void* memory = MemoryManager_Allocate(GetMemoryManager(), 0x1b8, 0, false);
    ImageSpaceManager_pInstance = memory ? ImageSpaceManager_ctor(memory) : nullptr;
}
}   // namespace ns_BSShaderManager_Reinitialize

// @f4 0x1427d5d40  bsshader/BSShaderManager.cpp:663

// Reference: FO3 stream loader registration; target strings and factory addresses checked in private image.
struct Object;
typedef Object* (*Loader)();
int NiStream_RegisterLoader(const char*,Loader);
void RegisterBSFadeNode();
Object* BSLightingShaderProperty_CreateObject();
Object* CreateNS_BSWaterShaderProperty_Create();
Object* BSEffectShaderProperty_CreateObject();
Object* CreateNS_BSSkyShaderProperty_Create();
Object* BSGrassShaderProperty_CreateObject();
Object* CreateNS_BSShaderTextureSet_Create();
Object* CreateNS_BSTreeNode_Create();
Object* CreateNS_BSLightingShaderPropertyFloatController_Create();
Object* CreateNS_BSLightingShaderPropertyUShortController_Create();
Object* CreateNS_BSLightingShaderPropertyColorController_Create();
Object* CreateNS_BSEffectShaderPropertyFloatController_Create();
Object* CreateNS_BSEffectShaderPropertyColorController_Create();
Object* CreateNS_BSNiAlphaPropertyTestRefController_Create();
Object* CreateNS_BSPSysSimpleColorModifier_Create();
Object* CreateNS_BSPSysLODModifier_Create();
Object* CreateNS_BSOrderedNode_Create();
Object* CreateNS_BSLeafAnimNode_Create();
Object* CreateNS_BSMeshLODTriShape_Create();
Object* CreateNS_BSPackedCombinedGeomDataExtra_Create();
Object* CreateNS_BSEyeCenterExtraData_Create();
Object* CreateNS_BSPackedCombinedSharedGeomDataExtra_Create();
void BSShaderManager::RegisterStreamables(){
    NiStream_RegisterLoader("BSLightingShaderProperty",BSLightingShaderProperty_CreateObject);
    NiStream_RegisterLoader("BSWaterShaderProperty",CreateNS_BSWaterShaderProperty_Create);
    NiStream_RegisterLoader("BSEffectShaderProperty",BSEffectShaderProperty_CreateObject);
    NiStream_RegisterLoader("BSSkyShaderProperty",CreateNS_BSSkyShaderProperty_Create);
    NiStream_RegisterLoader("BSGrassShaderProperty",BSGrassShaderProperty_CreateObject);
    NiStream_RegisterLoader("BSShaderTextureSet",CreateNS_BSShaderTextureSet_Create);
    RegisterBSFadeNode();
    NiStream_RegisterLoader("BSTreeNode",CreateNS_BSTreeNode_Create);
    NiStream_RegisterLoader("BSLightingShaderPropertyFloatController",CreateNS_BSLightingShaderPropertyFloatController_Create);
    NiStream_RegisterLoader("BSLightingShaderPropertyUShortController",CreateNS_BSLightingShaderPropertyUShortController_Create);
    NiStream_RegisterLoader("BSLightingShaderPropertyColorController",CreateNS_BSLightingShaderPropertyColorController_Create);
    NiStream_RegisterLoader("BSEffectShaderPropertyFloatController",CreateNS_BSEffectShaderPropertyFloatController_Create);
    NiStream_RegisterLoader("BSEffectShaderPropertyColorController",CreateNS_BSEffectShaderPropertyColorController_Create);
    NiStream_RegisterLoader("BSNiAlphaPropertyTestRefController",CreateNS_BSNiAlphaPropertyTestRefController_Create);
    NiStream_RegisterLoader("BSPSysSimpleColorModifier",CreateNS_BSPSysSimpleColorModifier_Create);
    NiStream_RegisterLoader("BSPSysLODModifier",CreateNS_BSPSysLODModifier_Create);
    NiStream_RegisterLoader("BSOrderedNode",CreateNS_BSOrderedNode_Create);
    NiStream_RegisterLoader("BSLeafAnimNode",CreateNS_BSLeafAnimNode_Create);
    NiStream_RegisterLoader("BSMeshLODTriShape",CreateNS_BSMeshLODTriShape_Create);
    NiStream_RegisterLoader("BSPackedCombinedGeomDataExtra",CreateNS_BSPackedCombinedGeomDataExtra_Create);
    NiStream_RegisterLoader("BSEyeCenterExtraData",CreateNS_BSEyeCenterExtraData_Create);
    NiStream_RegisterLoader("BSPackedCombinedSharedGeomDataExtra",CreateNS_BSPackedCombinedSharedGeomDataExtra_Create);
}


// @f4 0x1427d5ef0  bsshader/BSShaderManager.cpp:202
namespace ns_BSShaderManager_State_ctor {


// BSShaderManager::State (src: PDB 1.10.155)
struct State {
    void* pShadowSceneNode[5];                      // 0x00
    float fTimerValues[6];                          // 0x28
    unsigned int uiFrameCount;                      // 0x40
    NiColorA LoadedRange;                           // 0x44
    bool bInterior;                                 // 0x54
    bool bLiteBrite;                                // 0x55
    bool bDeferredRGBEmit;                          // 0x56
    bool bDeferredRGBSpec;                          // 0x57
    bool bMenuScreenPremultAlpha;                   // 0x58
    bool bMenuScreenPostAA;                         // 0x59
    unsigned char pad5a[2];
    float fMenuScreenAlpha;                         // 0x5c
    bool CharacterLightEnabled;                     // 0x60
    bool ScreenSpaceReflectionsEnabled;             // 0x61
    bool ScreenSpaceSubsurfaceScatteringEnabled;    // 0x62
    unsigned char pad63;
    unsigned int uiPipboyScreenTarget;              // 0x64
    void* spPipboyFXTexture;                        // 0x68
    float fPipboyScreenEmitIntensity;               // 0x70
    float fPipboyScreenDiffuseIntensity;            // 0x74
    float fPipboyScreenEmitIntensityWA;             // 0x78
    float fPipboyScreenDiffuseIntensityWA;          // 0x7c
    float fSpecularLODStartFadeSquared;             // 0x80
    float fSpecularLODEndSquared;                   // 0x84
    float fLandLOFadeSeconds;                       // 0x88
    float fLeafAnimDampenDistStartSPU;              // 0x8c
    float fLeafAnimDampenDistEndSPU;                // 0x90
    NiPoint2 kOldGridArrayCenter;                   // 0x94
    NiPoint2 kGridArrayCenter;                      // 0x9c
    float kfGriddArrayLerpStart;                    // 0xa4
    bool bLODFadeInProgress;                        // 0xa8
    unsigned char cSceneGraph;                      // 0xa9
    unsigned char padAA[2];
    unsigned int usDebugMode;                       // 0xac
    unsigned int uiDebugColorWrite;                 // 0xb0
    unsigned char padB4[0x0c];
    NiTransform DirectionalAmbientTransform;        // 0xc0
    NiTransform LocalDirectionalAmbientTransform;   // 0x100
    NiColorA AmbientSpecular;                       // 0x140
    bool bAmbientSpecularEnabled;                   // 0x150
    unsigned char pad151[3];
    unsigned int uiTextureTransformCurrentBuffer;   // 0x154
    unsigned int uiTextureTransformFlipMode;        // 0x158
    unsigned int uiCameraInWaterState;              // 0x15c
    float fCameraNear;                              // 0x160
    float fCameraFar;                               // 0x164
    float fWaterIntersect;                          // 0x168
    NiColorA MenuScreenBlendParams;                 // 0x16c
    NiColorA DebugTintColor;                        // 0x17c
    float fBoneTintingTiming;                       // 0x18c
    unsigned char pad190[0x24];                     // ForwardLightOffset, ClipVolume
    void* spClipVolumeGeom;                         // 0x1b8
    NiColorA MaskRectParams;                        // 0x1c0
    NiColorA pUIMaskRectsA[16];                     // 0x1d0
    NiColorA pUIMaskRectColorsA[16];                // 0x2d0
    NiColorA CharacterLightParams;                  // 0x3d0
    unsigned int uiForceDisableFrame;               // 0x3e0
    bool bEffectShaderVATSHighlight;                // 0x3e4
    bool ForceEffectShaderPremultAlpha;             // 0x3e5
    bool ForceDisableSSR;                           // 0x3e6
    bool ForceDisableGodrays;                       // 0x3e7
    bool ForceDisableDirLights;                     // 0x3e8
    bool PendingForceDisableSSR;                    // 0x3e9
    bool PendingForceDisableGodrays;                // 0x3ea
    bool PendingForceDisableDirLights;              // 0x3eb
};

extern "C" {
extern unsigned NiColorA_BLACK;  // NiColorA::BLACK.r  (src: PDB 1.10.155)
extern unsigned NiColorA_BLACK_g;  // NiColorA::BLACK.g  (src: PDB 1.10.155)
extern unsigned NiColorA_BLACK_b;  // NiColorA::BLACK.b  (src: PDB 1.10.155)
extern unsigned NiColorA_BLACK_a;  // NiColorA::BLACK.a  (src: PDB 1.10.155)
extern unsigned __int64 NiPoint2_ZERO;  // NiPoint2::ZERO  (src: PDB 1.10.155)
}

// BSShaderManager::State::State  (src: PDB 1.10.155)
State* BSShaderManager_State_ctor(State* pState)
{
    State* st = pState;
    int colorCount = 15;
    int maskCount = 15;

    st->uiFrameCount = 0;
    *reinterpret_cast<unsigned*>(&st->LoadedRange.r) = NiColorA_BLACK;
    *reinterpret_cast<unsigned*>(&st->LoadedRange.g) = NiColorA_BLACK_g;
    *reinterpret_cast<unsigned*>(&st->LoadedRange.b) = NiColorA_BLACK_b;
    *reinterpret_cast<unsigned*>(&st->LoadedRange.a) = NiColorA_BLACK_a;
    st->bInterior = 0;
    st->bLiteBrite = 0;
    st->bDeferredRGBEmit = 1;
    st->bDeferredRGBSpec = 1;
    std::atomic_signal_fence(std::memory_order_release);

    st->bMenuScreenPremultAlpha = 0;
    st->bMenuScreenPostAA = 0;
    st->fMenuScreenAlpha = 0.0f;
    st->CharacterLightEnabled = 1;
    st->ScreenSpaceReflectionsEnabled = 0;
    st->ScreenSpaceSubsurfaceScatteringEnabled = 0;

    st->uiPipboyScreenTarget = 0;
    st->spPipboyFXTexture = nullptr;
    st->fPipboyScreenEmitIntensity = 0.0f;
    st->fPipboyScreenDiffuseIntensity = 0.0f;
    st->fPipboyScreenEmitIntensityWA = 0.0f;
    st->fPipboyScreenDiffuseIntensityWA = 0.0f;
    st->fSpecularLODStartFadeSquared = 0.0f;
    st->fSpecularLODEndSquared = 0.0f;
    st->fLandLOFadeSeconds = 1.0f;
    st->fLeafAnimDampenDistStartSPU = 0.0f;

    st->fLeafAnimDampenDistEndSPU = 0.0f;
    st->kOldGridArrayCenter = *reinterpret_cast<NiPoint2*>(&NiPoint2_ZERO);
    NiPoint2 zeroPoint = *reinterpret_cast<NiPoint2*>(&NiPoint2_ZERO);
    st->kfGriddArrayLerpStart = 0.0f;
    st->kGridArrayCenter = zeroPoint;
    std::atomic_signal_fence(std::memory_order_release);

    st->bLODFadeInProgress = 0;
    st->cSceneGraph = 0;
    st->usDebugMode = BSShaderManager::BSSM_RENDER_NORMAL;
    st->uiDebugColorWrite = 5;

    st->DirectionalAmbientTransform.m_fScale = 1.0f;
    st->LocalDirectionalAmbientTransform.m_fScale = 1.0f;
    st->AmbientSpecular.r = 0.0f;
    st->AmbientSpecular.g = 0.0f;
    st->AmbientSpecular.b = 0.0f;
    st->AmbientSpecular.a = 0.0f;
    st->bAmbientSpecularEnabled = 0;
    st->uiTextureTransformCurrentBuffer = 0;
    st->uiTextureTransformFlipMode = 1;
    st->uiCameraInWaterState = 0;

    st->fCameraNear = 0.0f;
    st->fCameraFar = 0.0f;
    st->fWaterIntersect = 0.0f;
    st->MenuScreenBlendParams.r = 0.0f;
    st->MenuScreenBlendParams.g = 0.0f;
    st->MenuScreenBlendParams.b = 0.0f;
    st->MenuScreenBlendParams.a = 0.0f;
    st->DebugTintColor.r = 0.0f;
    st->DebugTintColor.g = 0.0f;
    st->DebugTintColor.b = 0.0f;
    st->DebugTintColor.a = 0.0f;
    st->fBoneTintingTiming = 0.0f;
    st->spClipVolumeGeom = nullptr;

    st->MaskRectParams.r = 0.0f;
    st->MaskRectParams.g = 0.0f;
    st->MaskRectParams.b = 0.0f;
    st->MaskRectParams.a = 0.0f;

    std::atomic_signal_fence(std::memory_order_acquire);
    float* pMask = &st->pUIMaskRectsA[0].b;
    do {
        --maskCount;
        *(reinterpret_cast<unsigned __int64*>(pMask) - 1) = 0;
        *reinterpret_cast<unsigned __int64*>(pMask) = 0;
        pMask += 4;
    } while (maskCount >= 0);

    float* pColor = &st->pUIMaskRectColorsA[0].b;
    do {
        --colorCount;
        *(reinterpret_cast<unsigned __int64*>(pColor) - 1) = 0;
        *reinterpret_cast<unsigned __int64*>(pColor) = 0;
        pColor += 4;
    } while (colorCount >= 0);

    st->CharacterLightParams.r = 0.02f;
    st->CharacterLightParams.g = 0.0f;
    st->CharacterLightParams.b = 0.0f;
    st->CharacterLightParams.a = 0.0f;

    std::atomic_signal_fence(std::memory_order_acquire);
    st->uiForceDisableFrame = 0;
    st->bEffectShaderVATSHighlight = 1;
    st->ForceEffectShaderPremultAlpha = 0;
    st->ForceDisableSSR = 0;
    st->ForceDisableGodrays = 0;
    st->ForceDisableDirLights = 0;
    st->PendingForceDisableSSR = 0;
    st->PendingForceDisableGodrays = 0;
    st->PendingForceDisableDirLights = 0;

    memset(st->pShadowSceneNode, 0, sizeof(st->pShadowSceneNode));
    st->fTimerValues[5] = 0.0f;

    return st;
}
}   // namespace ns_BSShaderManager_State_ctor

// @f4 0x1427d60b0  bsshader/BSShaderManager.cpp:226
namespace ns_BSShaderManager_State_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_37 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

void BSShaderManager_State_dtor(uint64_t self)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self + 0x1b8);
    if (!(value131 == 0)) {
        const uint32_t atomicValue251 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue251 != 0)) {
            const uint64_t value311 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<NiRefObject*>(value131)->DeleteThis();
        }
    }
    const uint64_t value371 = *reinterpret_cast<const uint64_t*>(self + 0x68);
    if (!(value371 == 0)) {
        const uint32_t atomicValue461 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value371)->value));
        if (!(atomicValue461 != 0)) {
            const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value371);
            reinterpret_cast<DispatchInterface_37*>(value371)->DeleteThis();
        }
    }
}
}   // namespace ns_BSShaderManager_State_dtor

// @f4 0x1427d6100  bsshader/BSShaderManager.cpp:544

extern uint8_t BSShaderManager_St_bInterior;
extern float BSShadowLight_fFadeDistance;
extern float BSShadowLight_fFadeDistanceSquared;

void BSShaderManager::SetInterior(bool value)
{
    BSShaderManager_St_bInterior = value;
    BSShadowLight_fFadeDistance = 200000.0f;
    BSShadowLight_fFadeDistanceSquared = 40000000000.0f;
}


// @f4 0x1427d6130  bsshader/BSShaderManager.cpp:731
namespace ns_BSShaderManager_SetEmittanceRecurse {
class NiAVObject;
extern "C" void BSVisit_TraverseScenegraphGeometries_SetEmittanceFunctor(void* arg1, void** arg2);

extern "C" void BSShaderManager_SetEmittanceRecurse(NiAVObject* apObject, void* aColor)
{
    if (apObject != nullptr)
    {
        void* setEmittance = aColor;
        BSVisit_TraverseScenegraphGeometries_SetEmittanceFunctor(apObject, &setEmittance);
    }
}
}   // namespace ns_BSShaderManager_SetEmittanceRecurse

// @f4 0x1427d6160  bsshader/BSShaderManager.cpp:770
namespace ns_BSShaderManager_SetExternalEmittanceRecurse {
class NiAVObject;
class NiColor;
extern "C" void BSVisit_TraverseScenegraphGeometries_SetExternalEmittanceFunctor(void* arg1, void** arg2);

extern "C" void BSShaderManager_SetExternalEmittanceRecurse(NiAVObject* apObject, NiColor* apColor)
{
    if (apObject != nullptr)
    {
        void* setExternalEmittance = apColor;
        BSVisit_TraverseScenegraphGeometries_SetExternalEmittanceFunctor(apObject, &setExternalEmittance);
    }
}
}   // namespace ns_BSShaderManager_SetExternalEmittanceRecurse

// @f4 0x1427d6190  bsshader/BSShaderManager.cpp:784

class ShadowSceneNode;
extern void* BSShaderManager_St[];

// Stores value in slot index of the global table at 0x146721b70.
void BSShaderManager::SetShadowSceneNode(int32_t index, ShadowSceneNode* value)
{
    BSShaderManager_St[index] = value;
}


// @f4 0x1427d61b0  bsshader/BSShaderManager.cpp:798
namespace ns_BSShaderManager_SetFogProperty {
extern void* BSShaderManager_St[];
void ShadowSceneNode_SetFogProperty(void* entry);

// Calls ShadowSceneNode_SetFogProperty on slot index of the table at 0x146721b70.
void BSShaderManager_SetFogProperty(int32_t aiShadowSceneNode)
{
    ShadowSceneNode_SetFogProperty(BSShaderManager_St[aiShadowSceneNode]);
}
}   // namespace ns_BSShaderManager_SetFogProperty

// @f4 0x1427d61d0  bsshader/BSShaderManager.cpp:793
namespace ns_BSShaderManager_GetFogProperty {
class BSFogProperty;
extern void* BSShaderManager_St[];

// The pointer at +0x230 of entry index of the table at 0x146721b70.
void* BSShaderManager_GetFogProperty(int32_t aiShadowSceneNode)
{
    return *reinterpret_cast<void**>(static_cast<char*>(BSShaderManager_St[aiShadowSceneNode]) + 0x230);
}
}   // namespace ns_BSShaderManager_GetFogProperty

// @f4 0x1427d6390  bsshader/BSShaderManager.cpp:1072

int32_t BSTextureDB_Reload(const char* text);

// True for an empty or missing text, or one BSTextureDB_Reload does not classify as 3.
bool BSShaderManager::ReloadTexture(const char* text)
{
    if (text && *text) {
        return BSTextureDB_Reload(text) != 3;
    }
    return true;
}


// @f4 0x1427d63c0  bsshader/BSShaderManager.cpp:1097

extern uint32_t BSShaderManager_usRenderMode;
extern void* BSShaderAccumulator_pRegisterObjectFunc[];
extern void* BSShaderAccumulator_pFinishAccumulatingFunc[];
extern void* BSShaderAccumulator_RegisterObjectCurrent;
extern void* BSShaderAccumulator_FinishAccumulatingCurrent;

// Selects entry index of both tables (entry 0 when it is empty) as the current pair.
void BSShaderManager::SetRenderMode(uint32_t index)
{
    BSShaderManager_usRenderMode = index;
    void* first = BSShaderAccumulator_pRegisterObjectFunc[index];
    if (!first) {
        first = BSShaderAccumulator_pRegisterObjectFunc[0];
    }
    BSShaderAccumulator_RegisterObjectCurrent = first;
    void* second = BSShaderAccumulator_pFinishAccumulatingFunc[index];
    if (!second) {
        second = BSShaderAccumulator_pFinishAccumulatingFunc[0];
    }
    BSShaderAccumulator_FinishAccumulatingCurrent = second;
}


// @f4 0x1427d6420  bsshader/BSShaderManager.cpp:1398
namespace ns_BSShaderManager_SetFlatAmbientColor {
class NiPoint4 {
public:
    float x, y, z, w;

    // Q14: Matrix rows use component-wise assignment.
    NiPoint4& operator=(const NiPoint4& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
        return *this;
    }
};
class __declspec(align(16)) NiMatrix3 {
public:
    NiPoint4 entry[3];
};
class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};
class BSShaderManager {
public:
    static void SetFlatAmbientColor(const NiColor& arColor);
};

extern NiColor BSShaderManager_DirectionalAmbientColorsA[3][2];
extern const NiMatrix3 NiMatrix3_ZERO;
extern NiTransform BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
extern const NiColorA NiColorA_BLACK;
extern __declspec(align(16)) NiColorA BSShaderManager_St_AmbientSpecular_r;
extern bool BSShaderManager_St_bAmbientSpecularEnabled;

// src: PC_PDB_2019 0x1427d6420
void BSShaderManager::SetFlatAmbientColor(const NiColor& arColor) {
    for (unsigned axis = 0; axis < 3; ++axis) {
        for (unsigned side = 0; side < 2; ++side)
            BSShaderManager_DirectionalAmbientColorsA[axis][side] = arColor;
    }
    BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.rotate = NiMatrix3_ZERO;
    BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.translate.x = arColor.r;
    BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.translate.y = arColor.g;
    BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.translate.z = arColor.b;
    BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.scale = 1.0f;
    BSShaderManager_St_AmbientSpecular_r = NiColorA_BLACK;
    BSShaderManager_St_bAmbientSpecularEnabled = false;
}
}   // namespace ns_BSShaderManager_SetFlatAmbientColor

// @f4 0x1427d64e0  bsshader/BSShaderManager.cpp:1428
namespace ns_BSShaderManager_SetDirectionalAmbientColors {
struct NiColor {
    float x, y, z;
    NiColor() {}
    NiColor(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    NiColor operator+(const NiColor& rhs) const {
        NiColor result = *this;
        result.x += rhs.x;
        result.y += rhs.y;
        result.z += rhs.z;
        return result;
    }
    NiColor operator-(const NiColor& rhs) const {
        NiColor result = *this;
        result.x -= rhs.x;
        result.y -= rhs.y;
        result.z -= rhs.z;
        return result;
    }
    NiColor operator*(float scale) const {
        return NiColor(x * scale, y * scale, z * scale);
    }
};

struct AxisLine {
    NiColor ends[2];
};

struct AxisTransformRow {
    NiColor direction;
    float w;
};

struct AxisTransform {
    AxisTransformRow basis[3];
    NiColor translation;
    float scale;
};

extern NiColor NiColor_BLACK;
extern AxisLine BSShaderManager_DirectionalAmbientColorsA[3];
extern AxisTransform BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;

extern NiColor BSShaderManager_St_AmbientSpecular_r;
extern float BSShaderManager_St_AmbientSpecular_a;
extern bool BSShaderManager_St_bAmbientSpecularEnabled;

void BSShaderManager_SetDirectionalAmbientColors(const AxisLine* aColorA, const NiColor& arSpecularTint, float afFresnelTerm)
{
    NiColor center = NiColor_BLACK;
    for (int i = 0; i < 3; ++i) {
        const NiColor& start = aColorA[i].ends[0];
        const NiColor& end = aColorA[i].ends[1];
        BSShaderManager_DirectionalAmbientColorsA[i].ends[0] = start;
        BSShaderManager_DirectionalAmbientColorsA[i].ends[1] = end;
        const NiColor sum = start + end;
        center.x += sum.x;
        center.y += sum.y;
        center.z += sum.z;
        BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.basis[i].direction = (end - start) * 0.5f;
    }
    BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.translation = center * (1.0f / 6.0f);
    BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.scale = 1.0f;
    BSShaderManager_St_bAmbientSpecularEnabled = arSpecularTint.x + arSpecularTint.y + arSpecularTint.z > 0.0f;
    BSShaderManager_St_AmbientSpecular_r.x = arSpecularTint.x;
    BSShaderManager_St_AmbientSpecular_r.y = arSpecularTint.y;
    BSShaderManager_St_AmbientSpecular_r.z = arSpecularTint.z;
    BSShaderManager_St_AmbientSpecular_a = afFresnelTerm > 1.0f ? afFresnelTerm : 1.0f;
}
}   // namespace ns_BSShaderManager_SetDirectionalAmbientColors

// @f4 0x1427d67b0  bsshader/BSShaderManager.cpp:1471
namespace ns_BSShaderManager_GetDirectionalAmbientColors {
struct AxisPoint {
    float x, y, z;

    float &operator[](unsigned axis) {
        return (&x)[axis];
    }
};

struct __declspec(align(16)) AxisVector {
    union {
        float v[4];
        __m128 reg;
    };
    AxisVector &operator+=(AxisVector rhs) {
        reg = _mm_add_ps(reg, rhs.reg);
        return *this;
    }
    AxisVector operator+(AxisVector rhs) const {
        AxisVector sum = *this;
        sum += rhs;
        return sum;
    }
};

struct AxisLine {
    AxisPoint ends[2];
};

struct AxisTransform {
    float basis[3][4];
    AxisPoint translation;
    float scale;
};

extern AxisLine BSShaderManager_DirectionalAmbientColorsA[3];
extern AxisTransform BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
extern AxisPoint NiPoint3_ZERO;

void BSShaderManager_GetDirectionalAmbientColors(AxisLine *aOutColorsA, bool abOriginalSettings) {
    if (abOriginalSettings) {
        for (unsigned i = 0; i < 3; ++i)
            for (int j = 0; j < 2; ++j) {
                aOutColorsA[i].ends[j] = BSShaderManager_DirectionalAmbientColorsA[i].ends[j];
            }
        return;
    }

    for (unsigned axis = 0; axis < 3; ++axis) {
        for (unsigned end = 0; end < 2; ++end) {
            AxisPoint normal = NiPoint3_ZERO;
            normal[axis] = end ? 1.0f : -1.0f;
            const AxisTransform &t = BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
            AxisVector offset;
            offset.v[0] = t.translation.x;
            offset.v[1] = t.translation.y;
            offset.v[2] = t.translation.z;
            __declspec(align(16)) float rotated[4];
            rotated[0] = t.basis[1][0] * normal.y + t.basis[0][0] * normal.x + t.basis[2][0] * normal.z;
            rotated[1] = t.basis[1][1] * normal.y + t.basis[0][1] * normal.x + t.basis[2][1] * normal.z;
            rotated[2] = t.basis[1][2] * normal.y + t.basis[0][2] * normal.x + t.basis[2][2] * normal.z;
            AxisVector step;
            step.reg = _mm_mul_ps(_mm_load_ps(rotated), _mm_set1_ps(t.scale));
            AxisVector result = offset + step;
            __m128 point = result.reg;
            aOutColorsA[axis].ends[end].x = point.m128_f32[0];
            aOutColorsA[axis].ends[end].y = point.m128_f32[1];
            aOutColorsA[axis].ends[end].z = point.m128_f32[2];
        }
    }
}
}   // namespace ns_BSShaderManager_GetDirectionalAmbientColors

// @f4 0x1427d69c0  bsshader/BSShaderManager.cpp:1514
namespace ns_BSShaderManager_SetLocalDirectionalAmbientColors {
struct AxisPoint {
    float x, y, z;
    AxisPoint() {}
    AxisPoint(float xValue, float yValue, float zValue) : x(xValue), y(yValue), z(zValue) {}
    AxisPoint operator+(const AxisPoint& rhs) const {
        AxisPoint result = *this;
        result.x += rhs.x;
        result.y += rhs.y;
        result.z += rhs.z;
        return result;
    }
    AxisPoint operator-(const AxisPoint& rhs) const {
        AxisPoint result = *this;
        result.x -= rhs.x;
        result.y -= rhs.y;
        result.z -= rhs.z;
        return result;
    }
    AxisPoint operator*(float scale) const {
        return AxisPoint(x * scale, y * scale, z * scale);
    }
};

struct AxisLine {
    AxisPoint ends[2];
};

struct AxisTransformRow {
    AxisPoint direction;
    float w;
};

struct AxisTransform {
    AxisTransformRow basis[3];
    AxisPoint translation;
    float scale;
};

extern AxisPoint NiColor_BLACK;
extern AxisLine BSShaderManager_LocalDirectionalAmbientColorsA[3];
extern AxisTransform BSShaderManager_St_LocalDirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;

void BSShaderManager_SetLocalDirectionalAmbientColors(const AxisLine* aColorA)
{
    AxisPoint center = NiColor_BLACK;
    for (int i = 0; i < 3; ++i) {
        const AxisPoint& start = aColorA[i].ends[0];
        const AxisPoint& end = aColorA[i].ends[1];
        BSShaderManager_LocalDirectionalAmbientColorsA[i].ends[0] = start;
        BSShaderManager_LocalDirectionalAmbientColorsA[i].ends[1] = end;
        const AxisPoint sum = start + end;
        center.x += sum.x;
        center.y += sum.y;
        center.z += sum.z;
        BSShaderManager_St_LocalDirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.basis[i].direction = (end - start) * 0.5f;
    }
    BSShaderManager_St_LocalDirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.translation = center * (1.0f / 6.0f);
    BSShaderManager_St_LocalDirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x.scale = 1.0f;
}
}   // namespace ns_BSShaderManager_SetLocalDirectionalAmbientColors

// @f4 0x1427d6c20  bsshader/BSShaderManager.cpp:1551
namespace ns_BSShaderManager_GetLocalDirectionalAmbientColors {
struct AxisPoint {
    union {
        struct {
            float x, y, z;
        };
        float coordinates[3];
    };

    float& operator[](unsigned axis) {
        return coordinates[axis];
    }
};

struct __declspec(align(16)) AxisVector {
    // Only the three spatial lanes are stored in an endpoint.
    union {
        float coordinates[3];
        __m128 packed;
    };

    AxisVector operator*(float scale) const {
        AxisVector result;
        result.packed = _mm_mul_ps(_mm_load_ps(packed.m128_f32), _mm_set1_ps(scale));
        return result;
    }

    AxisVector& operator+=(AxisVector rhs) {
        packed = _mm_add_ps(packed, rhs.packed);
        return *this;
    }

    AxisVector operator+(AxisVector rhs) const {
        AxisVector sum = *this;
        sum += rhs;
        return sum;
    }
};

struct AxisLine {
    AxisPoint ends[2];
};

struct AxisTransform {
    float basis[3][4];
    AxisPoint translation;
    float scale;
};

extern AxisLine BSShaderManager_LocalDirectionalAmbientColorsA[3];
extern AxisTransform BSShaderManager_St_LocalDirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
extern AxisPoint NiPoint3_ZERO;

void BSShaderManager_GetLocalDirectionalAmbientColors(AxisLine* aOutColorsA, bool abOriginalSettings) {
    if (abOriginalSettings) {
        for (unsigned axis = 0; axis < 3; ++axis) {
            for (int end = 0; end < 2; ++end) {
                aOutColorsA[axis].ends[end] = BSShaderManager_LocalDirectionalAmbientColorsA[axis].ends[end];
            }
        }
        return;
    }

    for (unsigned axis = 0; axis < 3; ++axis) {
        for (unsigned end = 0; end < 2; ++end) {
            AxisPoint normal = NiPoint3_ZERO;
            normal[axis] = end ? 1.0f : -1.0f;
            const AxisTransform& transform = BSShaderManager_St_LocalDirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
            AxisVector offset;
            offset.coordinates[0] = transform.translation.x;
            offset.coordinates[1] = transform.translation.y;
            offset.coordinates[2] = transform.translation.z;
            AxisVector rotated;
            rotated.coordinates[0] = transform.basis[1][0] * normal.y + transform.basis[0][0] * normal.x +
                                     transform.basis[2][0] * normal.z;
            rotated.coordinates[1] = transform.basis[1][1] * normal.y + transform.basis[0][1] * normal.x +
                                     transform.basis[2][1] * normal.z;
            rotated.coordinates[2] = transform.basis[1][2] * normal.y + transform.basis[0][2] * normal.x +
                                     transform.basis[2][2] * normal.z;
            const AxisVector result = offset + rotated * transform.scale;
            aOutColorsA[axis].ends[end].x = result.coordinates[0];
            aOutColorsA[axis].ends[end].y = result.coordinates[1];
            aOutColorsA[axis].ends[end].z = result.coordinates[2];
        }
    }
}
}   // namespace ns_BSShaderManager_GetLocalDirectionalAmbientColors

// @f4 0x1427d6e30  bsshader/BSShaderManager.cpp:1599

// Does nothing (an empty override or callback).
void BSShaderManager::UpdateSLIMode()
{
}


// @f4 0x1427d6e40  bsshader/BSShaderManager.cpp:818
namespace ns_BSShaderManager_ReloadShaders_bool {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t BSShaderManager_pspShader[];
extern uint64_t ImageSpaceManager_pInstance;
extern void BSSystemFileStreamer_UncacheAll(uint8_t);
extern void ImageSpaceManager_ReloadShaders(uint64_t);
extern void BSDismemberCompute_ReloadShaders(void);
extern void BSDFDecals_Compute_ReloadShaders(void);
extern void BSSkinnedDecalCompute_ReloadShaders(void);
extern void BSMeshCombinerComputeShader_ReloadShaders(void);

void BSShaderManager_ReloadShaders_bool(bool abClear)
{
  int64_t *value1;
  int64_t *value2;
  int64_t value3;

  BSSystemFileStreamer_UncacheAll((uint8_t)(1));
  value2 = (int64_t *)BSShaderManager_pspShader;
  value3 = 0xd;
  do {
    value1 = (int64_t *)*value2;
    if (value1 != (int64_t *)0x0) {
      ((Callback2V)(*(uint64_t *)(*value1 + 0x58)))((uint64_t)(value1), (uint64_t)(abClear));
    }
    value2 = value2 + 1;
    value3 = value3 + -1;
  } while (value3 != 0);
  ImageSpaceManager_ReloadShaders((uint64_t)(ImageSpaceManager_pInstance));
  BSDFDecals_Compute_ReloadShaders();
  BSDismemberCompute_ReloadShaders();
  BSSkinnedDecalCompute_ReloadShaders();
  BSMeshCombinerComputeShader_ReloadShaders();
  return;
}
}   // namespace ns_BSShaderManager_ReloadShaders_bool

// @f4 0x1427d6ec0  bsshader/BSShaderManager.cpp:858
namespace ns_BSShaderManager_ReloadShaders_char {
// Does nothing (an empty override or callback).
void BSShaderManager_ReloadShaders_char()
{
}
}   // namespace ns_BSShaderManager_ReloadShaders_char

// @f4 0x1427d6ed0  bsshader/BSShaderManager.cpp:883
namespace ns_BSShaderManager_RegisterShaderLoader {
// Does nothing (an empty override or callback).
void BSShaderManager_RegisterShaderLoader()
{
}
}   // namespace ns_BSShaderManager_RegisterShaderLoader

// @f4 0x1427d6ee0  bsshader/BSShaderManager.cpp:900
// Does nothing (an empty override or callback).
void BSShaderManager_UnregisterShaderLoader()
{
}

// @f4 0x1427d6ef0  bsshader/BSShaderManager.cpp:916
// BSShaderManager::SetLoadedRange  // src: PDB 1.10.155
// Stores the loaded rectangle's centre and half-extents into the global range.

extern float BSShaderManager_St_LoadedRange_r; // r
extern float BSShaderManager_St_LoadedRange_g; // g
extern float BSShaderManager_St_LoadedRange_b; // b
extern float BSShaderManager_St_LoadedRange_a; // a

struct tagRECT {
    int left;
    int top;
    int right;
    int bottom;
};

void BSShaderManager_SetLoadedRange(tagRECT* apLoadedRect)
{
    int halfWidth = (apLoadedRect->right - apLoadedRect->left) / 2;
    int halfHeight = (apLoadedRect->top - apLoadedRect->bottom) / 2;

    BSShaderManager_St_LoadedRange_r = (float)apLoadedRect->left + (float)halfWidth;
    BSShaderManager_St_LoadedRange_g = (float)apLoadedRect->bottom + (float)halfHeight;
    BSShaderManager_St_LoadedRange_b = (float)halfWidth;
    BSShaderManager_St_LoadedRange_a = (float)halfHeight;
}

// @f4 0x1427d6f60  bsshader/BSShaderManager.cpp:1584
namespace ns_BSShaderManager_ClearAllRenderPasses {
struct Node
{
    uint32_t        BSPortalGraph_GetAlwaysRenderArrayCount();               // child count
    Node* BSPortalGraph_GetAlwaysRenderAt(uint32_t index); // child
};

struct Root
{
    uint8_t         unk000[0x238];
    Node* children; // 0x238
};

extern Root* BSShaderManager_St;

inline Node* Children()
{
    return BSShaderManager_St->children;
}

void BSShaderUtil_ClearRenderPasses(void* object);

// Processes the root and then each of its children.
void BSShaderManager_ClearAllRenderPasses()
{
    BSShaderUtil_ClearRenderPasses(BSShaderManager_St);
    if (Children())
    {
        for (uint32_t i = 0; i < Children()->BSPortalGraph_GetAlwaysRenderArrayCount(); ++i)
        {
            BSShaderUtil_ClearRenderPasses(Children()->BSPortalGraph_GetAlwaysRenderAt(i));
        }
    }
}
}   // namespace ns_BSShaderManager_ClearAllRenderPasses

// @f4 0x1427d6ff0  bsshader/BSShaderManager.cpp:694
namespace ns_BSShaderManager_GetCurrentAccumulator {
class BSShaderAccumulator;
extern void* BSShaderManager_pCurrentShaderAccumulator;

void* BSShaderManager_GetCurrentAccumulator()
{
    return BSShaderManager_pCurrentShaderAccumulator;
}
}   // namespace ns_BSShaderManager_GetCurrentAccumulator

// @f4 0x1427d7000  bsshader/BSShaderManager.cpp:702

class BSShaderAccumulator;
extern void* BSShaderManager_pCurrentShaderAccumulator;

void BSShaderManager::SetCurrentAccumulator(BSShaderAccumulator* rcx)
{
    BSShaderManager_pCurrentShaderAccumulator = rcx;
}


// @f4 0x1427d7010  bsshader/BSShaderManager.cpp:1139
namespace ns_BSShaderManager_RecursiveSetForcedDarkness {
struct FloatTarget
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void* GetRTTI();
    uint8_t field08[0xc4];
    float value;
};

struct Holder
{
    uint8_t unk00[0x138];
    FloatTarget* target;
};

struct Parent
{
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void* unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Holder* IsGeometry();
    uint8_t field08[0x120];
    Parent** children;
    uint8_t unk130[2];
    uint16_t childCount;
};

extern uint8_t BSLightingShaderProperty_ms_RTTI;
extern uint8_t BSGrassShaderProperty_ms_RTTI;

void BSShaderManager_RecursiveSetForcedDarkness(Parent* apObj, float afForcedDarkness)
{
    Holder* holder = apObj->IsGeometry();
    if (holder)
    {
        FloatTarget* target = holder->target;
        if (target)
        {
            if (target->GetRTTI() == &BSLightingShaderProperty_ms_RTTI || target->GetRTTI() == &BSGrassShaderProperty_ms_RTTI)
                target->value = afForcedDarkness;
        }
    }

    if (apObj->unk20())
    {
        for (uint32_t index = 0; index < apObj->childCount; ++index)
        {
            Parent* child = apObj->children[index];
            if (child)
                BSShaderManager_RecursiveSetForcedDarkness(child, afForcedDarkness);
        }
    }
}
}   // namespace ns_BSShaderManager_RecursiveSetForcedDarkness

// @f4 0x1427d70d0  bsshader/BSShaderManager.cpp:1180

// Does nothing (an empty override or callback).
void BSShaderManager::ClearAllShaderPassStages()
{
}


// @f4 0x1427d70e0  bsshader/BSShaderManager.cpp:1188

extern float real_3c8efa2e;  // degrees to radians
extern float real_3f278d36;  // reference half angle, radians
extern float BSParticleShader_fFOVAdjust;  // field-of-view scale

// Tangent from sine and cosine.
inline float TangentOf(float angle) {
    return sinf(angle) / cosf(angle);
}

// Sets the field-of-view scale: tan of half the new angle relative to the reference half angle.
void BSShaderManager::SetFOV(float fieldOfView) {
    float halfAngle = fieldOfView * 0.5f * real_3c8efa2e;
    BSParticleShader_fFOVAdjust = TangentOf(halfAngle) / TangentOf(real_3f278d36);
}


// @f4 0x1427d7270  bsshader/BSShaderManager.cpp:1348
namespace ns_BSShaderManager_AddToMapForInstancing {
class NiNode;
extern char BSShaderManager_IMap[];
void* BSVisit_TraverseScenegraphAVObjects_DoAddToInstanceMap(void* object, void** value);

// Calls BSVisit_TraverseScenegraphAVObjects_DoAddToInstanceMap with the address of the global at 0x1438c50c8.
void* BSShaderManager_AddToMapForInstancing(NiNode* apSceneRoot)
{
    void* addToInstanceMap = BSShaderManager_IMap;
    return BSVisit_TraverseScenegraphAVObjects_DoAddToInstanceMap(apSceneRoot, &addToInstanceMap);
}
}   // namespace ns_BSShaderManager_AddToMapForInstancing

// @f4 0x1427d72a0  bsshader/BSShaderManager.cpp:1358
namespace ns_BSShaderManager_FinishInstancing {
// src: PC_PDB_2019 0x1427d72a0

struct InstancingEntry
{
    void* m_a;              // 0x00
    void* m_b;              // 0x08
    void* m_instancing;     // 0x10
};

struct InstancingCounts
{
    int m_count;            // 0x00
    int m_active;           // 0x04
    int m_total;            // 0x08
};

class BSShaderManager
{
public:
    static void FinishInstancing();
};

extern InstancingEntry* BSShaderManager_IMap_pTable;
extern InstancingCounts BSShaderManager_IMap_uiSize;

extern "C" void BSShaderManager_lambda_76939555_operator_call(void* self, void* a, void* b);

void BSShaderManager::FinishInstancing()
{
    if (BSShaderManager_IMap_pTable != 0)
    {
        int count = BSShaderManager_IMap_uiSize.m_count;
        if (count != 0)
        {
            InstancingEntry* entry = BSShaderManager_IMap_pTable;
            while (count)
            {
                --count;
                if (entry->m_instancing != 0)
                {
                    char closure;
                    BSShaderManager_lambda_76939555_operator_call(&closure, entry->m_a, entry->m_b);
                    entry->m_instancing = 0;
                }
                ++entry;
            }
            BSShaderManager_IMap_uiSize.m_active = BSShaderManager_IMap_uiSize.m_count;
            BSShaderManager_IMap_uiSize.m_total = BSShaderManager_IMap_uiSize.m_count;
        }
        else
        {
            BSShaderManager_IMap_uiSize.m_active = BSShaderManager_IMap_uiSize.m_count;
            BSShaderManager_IMap_uiSize.m_total = BSShaderManager_IMap_uiSize.m_count;
        }
    }
    else
    {
        BSShaderManager_IMap_uiSize.m_count = 0;
        BSShaderManager_IMap_uiSize.m_active = 0;
        BSShaderManager_IMap_uiSize.m_total = 0;
    }
}
}   // namespace ns_BSShaderManager_FinishInstancing

// @f4 0x1427d7350  bsshader/BSShaderManager.cpp:347
namespace ns_BSShaderManager_ctor {
class NiTexture:public NiRefObject {};
class BSShaderManager {
    BSShaderManager();
public:static void SetFlatAmbientColor(const NiColor&);
};
extern void* BSShaderManager_pTimerFunction;
extern bool BSShaderManager_bInitialized,BSShaderManager_bImageSpaceEffects,BSShaderManager_bOcclusionQuery,BSShaderManager_St_cSceneGraph;
extern unsigned int BSShaderManager_iSelfIllumCount;
extern NiPointer<NiTexture> BSShaderManager_pspShader[13];
extern const float real_3f278d2e,real_3f278d36;
extern float BSParticleShader_fFOVAdjust;
extern void* BSShaderManager_spCamera;
extern void* ImageSpaceManager_pInstance;
extern const NiColor NiColor_WHITE;
// src: PC_PDB_2019 0x1427d7350
BSShaderManager::BSShaderManager() {
    BSShaderManager_pTimerFunction=0;
    BSShaderManager_bInitialized=false;
    for(int i=0;i<13;++i)BSShaderManager_pspShader[i]=0;
    BSShaderManager_St_cSceneGraph=false;
    BSShaderManager_bImageSpaceEffects=true;
    BSShaderManager_iSelfIllumCount=0;
    BSShaderManager_bOcclusionQuery=false;
    BSParticleShader_fFOVAdjust=(sinf(real_3f278d2e)/cosf(real_3f278d2e))/(sinf(real_3f278d36)/cosf(real_3f278d36));
    BSShaderManager_spCamera=0;
    ImageSpaceManager_pInstance=0;
    SetFlatAmbientColor(NiColor_WHITE);
}
}   // namespace ns_BSShaderManager_ctor

// @f4 0x1427d7460  bsshader/BSShaderManager.cpp:1361
namespace ns_BSShaderManager_lambda_76939555_operator_call {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* Unknown_Allocate(MemoryManager& manager, size_t size, uint32_t alignment, bool aligned)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&manager, &MemoryManager_Instance_uiinitFence);
    }
    return manager.Allocate(size, alignment, aligned);
}

inline void Unknown_Deallocate(MemoryManager& manager, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&manager, &MemoryManager_Instance_uiinitFence);
    }
    manager.Deallocate(block, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The out-of-line destructors of the BSTArray bases.  src: f4decomp_symbols.json
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();


// A group of geometry drawn as instances.  src: f4decomp_symbols.json (BSInstanceGroup)
class BSInstanceGroup {
public:
    BSInstanceGroup() throw();
    virtual ~BSInstanceGroup();
    virtual void DeleteThis();

    void Add(BSGeometry* geometry);

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
    char unk0c[0xbc - 0x0c];
    float m_kWorldBound_m_iRadiusAsInt;
    char unkc0[0x108 - 0xc0];
    uint64_t flags;
};

// A counted reference to an instance group.
class Unknown_Ptr {
public:
    explicit Unknown_Ptr(BSInstanceGroup* object) : object(object)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    Unknown_Ptr& operator=(BSInstanceGroup* newObject)
    {
        BSInstanceGroup* old = object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    BSInstanceGroup* operator->() const { return object; }

    BSInstanceGroup* object;
};

// A BSTArray of instance groups on the heap allocator.
class Unknown_Groups : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Ptr& operator[](uint32_t index) { return static_cast<Unknown_Ptr*>(data)[index]; }

    uint32_t Add()
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Ptr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Unknown_Ptr* slot = static_cast<Unknown_Ptr*>(data) + index;
            if (slot) {
                new (slot) Unknown_Ptr(nullptr);
            }
        }
        return index;
    }
};

// A BSTArray of geometry on the heap allocator.
class Unknown_GeometryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSGeometry*& operator[](int64_t index) { return static_cast<BSGeometry**>(data)[index]; }

    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// The graph of rooms and portals.  src: f4decomp_symbols.json (BSPortalGraph)
static const size_t kBSInstanceGroupSize = 0x55f0;

// The graph of rooms and portals.  src: f4decomp_symbols.json (BSPortalGraph)
class BSPortalGraph {
public:
    void AttachAlwaysRenderChild(NiAVObject* child);
};

// The object that holds the portal graph.
class Unknown_Scene {
public:
    char unk00[0x238];
    BSPortalGraph* portalGraph;
};

extern Unknown_Groups BSShaderManager_InstanceGroups;
extern Unknown_Scene* BSShaderManager_St;

// The visitor of BSShaderManager that turns a list of geometry into one instance group: the group is kept, attached
// to the portal graph as always rendered, and the list is freed.
// src: PC_PDB_2019 0x1427d7460
class Unknown_Visitor {
public:
    uint32_t BSShaderManager_lambda_76939555_operator_call(void* parameter0, Unknown_GeometryArray* apGArray);
};

uint32_t Unknown_Visitor::BSShaderManager_lambda_76939555_operator_call(void* parameter0, Unknown_GeometryArray* apGArray)
{
    uint32_t count = apGArray->size;
    if (static_cast<int32_t>(count) > 1) {
        uint32_t index = BSShaderManager_InstanceGroups.Add();
        BSShaderManager_InstanceGroups[index] = new (Unknown_Allocate(MemoryManager_Instance_cbuffer, kBSInstanceGroupSize, 16, true)) BSInstanceGroup;
        BSInstanceGroup* created = BSShaderManager_InstanceGroups[index].object;
        created->flags |= 0x800;
        created->m_kWorldBound_m_iRadiusAsInt = 1.0f;
        BSInstanceGroup* group = BSShaderManager_InstanceGroups[index].object;
        for (int64_t i = 0; i < count; ++i) {
            group->Add((*apGArray)[i]);
        }
        BSShaderManager_St->portalGraph->AttachAlwaysRenderChild(reinterpret_cast<NiAVObject*>(BSShaderManager_InstanceGroups[index].object));
        apGArray->Destroy();
        Unknown_Deallocate(MemoryManager_Instance_cbuffer, apGArray);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSShaderManager_lambda_76939555_operator_call

// @f4 0x1427d7680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSShaderManager_lambda_c2cd3784_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSShaderManager_lambda_c2cd3784_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSShaderManager_lambda_c2cd3784_operator_call

// @f4 0x1427d7710  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderManager_lambda_641810c8_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSShaderManager_lambda_641810c8_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSShaderManager_lambda_641810c8_operator_call

// @f4 0x1427d7730  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSShaderManager_lambda_641810c8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShaderManager_lambda_641810c8_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSShaderManager_lambda_641810c8_helper_func_cdecl

// @f4 0x1427d77f0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTArray_BSShaderManager {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTArray_BSShaderManager(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTArray_BSShaderManager(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTArray_BSShaderManager

// @f4 0x1427d7860  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSReloadShaderI {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSReloadShaderI(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSReloadShaderI

// @f4 0x1427d7920  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint64_BSGeometry {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_uint64_BSGeometry(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint64_BSGeometry

// @f4 0x1427d79e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_76939555 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry
{
    void* key;                      // 0x00
    uint64_t value;                 // 0x08
    MapEntry* next;       // 0x10
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry* buckets;    // 0x20
};

// The object that receives each entry.  src: reasoned name
struct EntryOwner;

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSShaderManager_lambda_76939555_operator_call(EntryOwner* owner, void* key, uint64_t value);
void MemoryManager_UpdateInitState(uint64_t* global, int* flag);
void MemoryManager_Deallocate(uint64_t* global, OwnedObject* block, int mode);

// Hands every chained entry to the owner, then frees the bucket block when asked to.
void BSTScatterTableBase_KillTable_lambda_76939555(HashMap* map, EntryOwner* aFunctor, bool abFreeMemory)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSShaderManager_lambda_76939555_operator_call(aFunctor, entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            entry = map->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_76939555

// @f4 0x1427d7aa0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_uint64_BSTArray_BSGeometry_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSTArray_BSGeometry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_uint64_BSTArray_BSGeometry_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_uint64_BSTArray_BSGeometry_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTArray_BSGeometry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_BSTArray_BSGeometry_NoOpPreviousValueFunctor

// @f4 0x1427d7c10  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSGeometry_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSTArray_BSGeometry(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_uint64_BSTArray_BSGeometry_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSGeometry_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_BSTArray_BSGeometry_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSTArray_BSGeometry(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSGeometry_BSTScatterTableKernel

// @f4 0x1427d7ca0  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_DoAddToInstanceMap {
struct TraversalVisitor;

int DoAddToInstanceMap_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_DoAddToInstanceMap(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = DoAddToInstanceMap_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_DoAddToInstanceMap(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_DoAddToInstanceMap

// @f4 0x1427d7d70  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_SetEmittanceFunctor {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int SetEmittanceFunctor_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_SetEmittanceFunctor(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = SetEmittanceFunctor_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_SetEmittanceFunctor(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_SetEmittanceFunctor

// @f4 0x1427d7e30  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_SetExternalEmittanceFunctor {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int SetExternalEmittanceFunctor_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_SetExternalEmittanceFunctor(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = SetExternalEmittanceFunctor_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_SetExternalEmittanceFunctor(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_SetExternalEmittanceFunctor

// @f4 0x1427d7f10  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSGeometry_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSGeometry_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSGeometry_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSGeometry_BSTArrayHeapAllocator_ctor

// @f4 0x1427d7f30  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_ctor

// @f4 0x1427d7f50  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_BSInstanceGroup_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiPointer_BSInstanceGroup_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiPointer_BSInstanceGroup_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_NiPointer_BSInstanceGroup_BSTArrayHeapAllocator_ctor

// @f4 0x1427d81b0  bsmain/Setting.h:992
namespace ns_SettingT_INIPrefSettingCollection_ctor_BSShaderManager {
extern "C" {
    extern void* SettingT_INIPrefSettingCollection_vftable[];
    extern __declspec(thread) uint32_t etMemContextS;
    extern void __fastcall SettingT_INIPrefSettingCollection_InitCollection();
}

struct Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" Coll* SettingT_INIPrefSettingCollection_pCollection;

struct Setting {
    void* vtbl;
    void* name;
    void* defVal;

    // src: reasoned name
    Setting(void* a2, void* a3);
};

Setting::Setting(void* apID, void* apString)
    : defVal(apID), name(apString), vtbl(SettingT_INIPrefSettingCollection_vftable)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Register(this);
    etMemContextS = saved;
}
}   // namespace ns_SettingT_INIPrefSettingCollection_ctor_BSShaderManager

// @f4 0x1427d8260  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSGeometry_BSTArrayHeapAllocator_dtor {
struct BSGeometry;  // BSGeometry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSGeometry*, BSTArrayHeapAllocator>
struct BSGeometryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSGeometry_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSGeometryPtrArray::BSTArray_BSGeometry_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSGeometry_BSTArrayHeapAllocator_dtor

// @f4 0x1427d82a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_dtor {
struct BSShaderTextureSet;  // BSShaderTextureSet
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSShaderTextureSet*, BSTArrayHeapAllocator>
struct BSShaderTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSShaderTextureSetPtrArray::BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_dtor

// @f4 0x1427d82e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSInstanceGroup_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSInstanceGroup_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BSInstanceGroup_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BSInstanceGroup_BSTArrayHeapAllocator_dtor

// @f4 0x1427d8380  bscore/bsthashmap.h:460
namespace ns_BSTHashMap_dtor_uint64 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_uint64_BSGeometry(void*);

void BSTHashMap_dtor_uint64(Object* apArg1)
{
    BSTScatterTableBase_dtor_uint64_BSGeometry(&apArg1->m8);
}
}   // namespace ns_BSTHashMap_dtor_uint64

// @f4 0x1427d8390  bscore/bsthashmap.h:163
namespace ns_BSTHashMapBase_dtor_BSReloadShaderI {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_BSReloadShaderI(void*);

void BSTHashMapBase_dtor_BSReloadShaderI(Object* apArg1)
{
    BSTScatterTableBase_dtor_BSReloadShaderI(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_dtor_BSReloadShaderI

// @f4 0x1427d83a0  bscore/bsthashmap.h:163
namespace ns_BSTHashMapBase_dtor_uint64 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_uint64_BSGeometry(void*);

void BSTHashMapBase_dtor_uint64(Object* apArg1)
{
    BSTScatterTableBase_dtor_uint64_BSGeometry(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_dtor_uint64

// @f4 0x1427d83b0
namespace ns_BSTScatterTable_dtor_BSReloadShaderI {
void BSTScatterTableBase_dtor_BSReloadShaderI();

void BSTScatterTable_dtor_BSReloadShaderI(void)
{
    BSTScatterTableBase_dtor_BSReloadShaderI();
    return;
}
}   // namespace ns_BSTScatterTable_dtor_BSReloadShaderI

// @f4 0x1427d83c0
namespace ns_BSTScatterTable_dtor_uint64 {
void BSTScatterTableBase_dtor_uint64_BSGeometry();

void BSTScatterTable_dtor_uint64(void)
{
    BSTScatterTableBase_dtor_uint64_BSGeometry();
    return;
}
}   // namespace ns_BSTScatterTable_dtor_uint64

// @f4 0x1427d83d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSReloadShaderI {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BSReloadShaderI(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BSReloadShaderI(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BSReloadShaderI(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSReloadShaderI

// @f4 0x1427d84a0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint64_BSGeometry {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSTArray_BSGeometry(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint64_BSGeometry(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSTArray_BSGeometry(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint64_BSGeometry

// @f4 0x1427d8630  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSInstanceGroup_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSInstanceGroup_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSInstanceGroup_operator_assign

// @f4 0x1427d8670  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSShader_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSShader_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSShader_operator_assign

// @f4 0x1427d8720  bsshader/BSShaderManager.cpp:1233
namespace ns_DoAddToInstanceMap_operator_call {
void* AllocateDefaultAlignedBytes(unsigned __int64 size);
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void BSCRC32_GenerateCRC(uint32_t* out, const void* data, uint32_t size, uint32_t seed);
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);
extern void* BSLightingShaderProperty_ms_RTTI;

struct BSTextureSet {
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI(); virtual void v03(); virtual void v04(); virtual void IsSwitchNode(); virtual void IsFadeNode();
    virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape();
    virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone();
    virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize();
    virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void GetTextureFilenameFS();
    virtual const void* GetTexturePath(uint32_t index);
    long m_uiRefCount;
};

struct BSLightingShaderMaterial {
    virtual void v00(); virtual void Create(); virtual void CopyMembers(); virtual void ComputeCRC32(); virtual void GetDefault();
    virtual uint32_t GetType();
    char pad08[0x70];
    BSTextureSet* spTextureSet; // +0x78
};

struct ShaderProperty {
    virtual void v00(); virtual void DeleteThis();
    virtual void* GetRTTI();
    char pad08[0x28];
    uint64_t flags;     // +0x30
    char pad38[0x20];
    BSLightingShaderMaterial* material; // +0x58
};

struct AlphaProperty {
    char pad00[0x28];
    uint16_t flags; // +0x28
};

struct Shape {
    char pad00[0x130];
    AlphaProperty* alpha;   // +0x130
    ShaderProperty* shader; // +0x138
    void* skin;             // +0x140
    uint64_t vertexDesc;    // +0x148
};

struct Object {
    virtual void v00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03(); virtual void v04();
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual Shape* AsShape();
    char pad08[0x100];
    uint8_t flags; // +0x108
};

struct ShapeList : BSTArrayHeapAllocator, BSTArrayBase {};

struct MaterialKey {
    uint32_t type;
    uint32_t textures[6];
    uint32_t srcBlend;
    uint32_t dstBlend;
    bool blend;
    bool flagA;
    bool flagB;
    bool flagC;
};

inline uint32_t HashKey(const uint64_t& k)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, k, 0);
    return hash;
}

struct BatchMap;
struct BatchMapEntry;
bool BSTScatterTableKernel_SetAt_uint64_BSTArray_BSGeometry_NoOpPreviousValueFunctor(BatchMap* map, void* entries, uint32_t hash, uint64_t* key, ShapeList** value, uint8_t* out);
void BSTScatterTableBase_Rehash_BSTArray_BSGeometry(BatchMap* map);

struct BatchMap {
    struct Entry {
        uint64_t key;
        ShapeList* value;
        Entry* next;
    };

    Entry* Find(const uint64_t& k) const
    {
        uint32_t hash = HashKey(k);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == k) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }

    bool Lookup(const uint64_t& k, ShapeList*& v) const
    {
        Entry* e = Find(k);
        bool ok = e != 0;
        if (ok)
            v = e->value;
        return ok;
    }

    uint32_t pad00;
    uint32_t capacity;  // +0x04
    uint64_t pad08;
    Entry* sentinel;    // +0x10
    uint64_t pad18;
    Entry* entries;     // +0x20
};


struct BatchTable {
    uint64_t pad00;
    BatchMap map; // +0x08
};

struct Batcher {
    BatchTable* table;
};

int DoAddToInstanceMap_operator_call(Batcher* self, Object* object)
{
    if (object->flags & 1)
        return BSVisit::SkipChildren;

    Shape* shape = object->AsShape();
    if (shape && !shape->skin) {
        ShaderProperty* shader = shape->shader;
        if (shader && shader->GetRTTI() == &BSLightingShaderProperty_ms_RTTI) {
            if (!((shader->flags & 0x2000000000000000ULL) > 0)) {
                AlphaProperty* alpha = shape->alpha;
                if (!alpha || !(alpha->flags & 1) || (shader->flags & 0x4000000) > 0) {
                    BSLightingShaderMaterial* material = shader->material;
                    BSTextureSet* textureSet = material->spTextureSet;
                    if (textureSet)
                        _InterlockedIncrement(&textureSet->m_uiRefCount);

                    MaterialKey db;
                    db.type = material->GetType();
                    if (textureSet) {
                        BSCRC32_GenerateCRC_char_ForceCaseMode(&db.textures[0], textureSet->GetTexturePath(0), 2, 0);
                        BSCRC32_GenerateCRC_char_ForceCaseMode(&db.textures[1], textureSet->GetTexturePath(1), 2, 0);
                        BSCRC32_GenerateCRC_char_ForceCaseMode(&db.textures[2], textureSet->GetTexturePath(2), 2, 0);
                        BSCRC32_GenerateCRC_char_ForceCaseMode(&db.textures[3], textureSet->GetTexturePath(7), 2, 0);
                        BSCRC32_GenerateCRC_char_ForceCaseMode(&db.textures[4], textureSet->GetTexturePath(4), 2, 0);
                        BSCRC32_GenerateCRC_char_ForceCaseMode(&db.textures[5], textureSet->GetTexturePath(2), 2, 0);
                    } else {
                        db.textures[0] = 0;
                        db.textures[1] = 0;
                        db.textures[2] = 0;
                        db.textures[3] = 0;
                        db.textures[4] = 0;
                        db.textures[5] = 0;
                    }
                    if (alpha) {
                        db.blend = alpha->flags & 1;
                        db.srcBlend = (alpha->flags >> 1) & 0xf;
                        db.dstBlend = (alpha->flags >> 5) & 0xf;
                    } else {
                        db.blend = false;
                        db.srcBlend = 6;
                        db.dstBlend = 7;
                    }
                    db.flagA = (shader->flags & 0x4000000) > 0;
                    db.flagB = (shader->flags & 0x1000) > 0;
                    db.flagC = (shader->flags & 0x2000000000000000ULL) > 0;

                    uint32_t uipropCRC = 0;
                    BSCRC32_GenerateCRC(&uipropCRC, &db, sizeof(db), 0);
                    uint64_t id = ((uint64_t)uipropCRC << 32) | shape->vertexDesc;

                    uint64_t ikey = id;

                    ShapeList* list;
                    ShapeList* pgeomarray;
                    if (self->table->map.Lookup(id, pgeomarray)) {
                        list = pgeomarray;
                    } else {
                        list = (ShapeList*)AllocateDefaultAlignedBytes(sizeof(ShapeList));
                        if (list) {
                            BSTArrayHeapAllocator_ctor(list);
                            BSTArrayBase_ctor(static_cast<BSTArrayBase*>(list));
                            pgeomarray = list;
                        } else {
                            list = 0;
                            pgeomarray = 0;
                        }
                        BatchMap* map = &self->table->map;
                        uint32_t hash = HashKey(id);
                        uint8_t out;
                        while (!BSTScatterTableKernel_SetAt_uint64_BSTArray_BSGeometry_NoOpPreviousValueFunctor(map, map->entries, hash, &ikey, &pgeomarray, &out))
                            BSTScatterTableBase_Rehash_BSTArray_BSGeometry(map);
                    }
                    uint32_t index = list->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(list), list->capacity, sizeof(Shape*));
                    if (index != (uint32_t)-1) {
                        Shape** item = &((Shape**)list->data)[index];
                        if (item)
                            *item = shape;
                    }

                    if (textureSet) {
                        if (_InterlockedDecrement(&textureSet->m_uiRefCount) == 0)
                            textureSet->DeleteThis();
                    }
                }
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_DoAddToInstanceMap_operator_call

// @f4 0x1427d8b30  bsshader/BSShaderManager.cpp:712
namespace ns_SetEmittanceFunctor_operator_call {
// A 12-byte integer triple.  src: reasoned name
struct Triple
{
    uint32_t m_auValue[3];
};

// The object whose virtual type is queried.  src: reasoned name
class Target
{
public:
    virtual void Slot0();        // 0x00
    virtual void DeleteThis();        // 0x08
    virtual void* GetType();     // 0x10

    uint8_t m_auUnk008[0x28];    // 0x18
    volatile uint32_t m_uiFlags; // 0x30
    uint8_t m_auUnk034[0x84];    // 0x34
    Triple* m_pTriple;           // 0xb8
};

// The argument that references the target.  src: reasoned name
struct Arg
{
    uint8_t m_auUnk000[0x138];
    Target* m_pTarget;           // 0x138
};

// The object that supplies the source triple.  src: reasoned name
struct Source
{
    Triple* m_pTriple;           // 0x00
};

extern "C" char BSLightingShaderProperty_ms_RTTI;

// Copies the triple into a matching target of the right type.  src: reasoned name
int32_t SetEmittanceFunctor_operator_call(Source* pSource, Arg* apGeometry)
{
    Target* pTarget = apGeometry->m_pTarget;
    if (pTarget != NULL)
    {
        uint64_t uiFlags = pTarget->m_uiFlags;
        if ((uiFlags & 0x20000000) > 0)
        {
            if (pTarget->GetType() == &BSLightingShaderProperty_ms_RTTI)
            {
                Triple* pDst = pTarget->m_pTriple;
                Triple* pSrc = pSource->m_pTriple;
                *pDst = *pSrc;
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_SetEmittanceFunctor_operator_call

// @f4 0x1427d8b90  bsshader/BSShaderManager.cpp:745
namespace ns_SetExternalEmittanceFunctor_operator_call {
namespace BSVisit
{
    enum BSVisitControl
    {
        BSVC_CONTINUE = 0,
        BSVC_STOP = 1
    };
}


class BSShaderProperty
{
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI();    // 0x10

    void SetFlag(uint32_t flag, bool value);

    char pad08[0x2c - 0x08];
    uint32_t emitMultiple;              // 0x2c
    uint64_t flags;                     // 0x30
    char pad38[0x78 - 0x38];
    NiColor* pEmitColor;                // 0x78
};


class BSGeometry
{
public:
    char pad00[0x138];
    BSShaderProperty* shaderProperty;   // 0x138
};

extern NiRTTI BSLightingShaderProperty_ms_RTTI;
extern NiRTTI BSEffectShaderProperty_ms_RTTI;

class SetExternalEmittanceFunctor
{
public:
    BSVisit::BSVisitControl operator()(BSGeometry* apGeometry);

    NiColor* pEmitColor;
};

// src: PC_PDB_2019 0x1427d8b90
BSVisit::BSVisitControl SetExternalEmittanceFunctor::operator()(BSGeometry* apGeometry)
{
    BSShaderProperty* pShader = apGeometry->shaderProperty;
    if (pShader && (pShader->flags & 0x20000000) > 0)
    {
        if (pShader->GetRTTI() == &BSLightingShaderProperty_ms_RTTI)
        {
            ((BSLightingShaderProperty*)pShader)->ReplaceEmitColor(pEmitColor);
        }
        else if (pShader->GetRTTI() == &BSEffectShaderProperty_ms_RTTI)
        {
            NiColor* color = pEmitColor;
            pShader->pEmitColor = color;
            pShader->SetFlag(0x3e, color == 0);
            pShader->emitMultiple = 0x7fffffff;
        }
    }
    return BSVisit::BSVC_CONTINUE;
}
}   // namespace ns_SetExternalEmittanceFunctor_operator_call

// @f4 0x1427d8c30
namespace ns_BSTArray_BSGeometry_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_BSGeometry_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_BSGeometry_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1427d8cb0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSReloadShaderI {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSReloadShaderI(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSReloadShaderI

// @f4 0x1427d8d10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_BSGeometry {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_BSGeometry(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_BSGeometry(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_BSGeometry

// @f4 0x1427d8d60
namespace ns_NiPointer_BSInstanceGroup_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_BSInstanceGroup_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiPointer_BSInstanceGroup_scalar_deleting_dtor

// @f4 0x1427d8dd0
namespace ns_ImageSpaceManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ImageSpaceManager_dtor(void*, int);

void* ImageSpaceManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ImageSpaceManager_dtor(apArg1, apArg2);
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
}   // namespace ns_ImageSpaceManager_scalar_deleting_dtor

// @f4 0x1427d8e50  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSGeometry_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSGeometry_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_BSGeometry_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSGeometry_BSTArrayHeapAllocator_Add

// @f4 0x1427d8eb0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_Add {
struct BSShaderTextureSet;  // BSShaderTextureSet

// BSTArray<BSShaderTextureSet*, BSTArrayHeapAllocator>
struct BSShaderTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSShaderTextureSet* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSShaderTextureSetPtrArray::Add(BSShaderTextureSet* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSShaderTextureSet*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSShaderTextureSet**>(data)[index]) BSShaderTextureSet*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_Add

// @f4 0x1427d8f10  bscore/BSTArray.inl:616
namespace ns_BSTArray_NiPointer_BSInstanceGroup_BSTArrayHeapAllocator_Add {
// Append one uninitialised pair-sized element to an engine array and clear it.
// src: reasoned name (engine array append idiom, measured at 0x141041bd0).
struct PairArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_NiPointer_BSInstanceGroup_BSTArrayHeapAllocator_Add(PairArray* array) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        void** slot = static_cast<void**>(array->allocator.data) + index;
        if (slot) {
            *slot = 0;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_BSInstanceGroup_BSTArrayHeapAllocator_Add

// @f4 0x1427d8f70  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSGeometry_BSTArrayHeapAllocator_AddUninitialized {
struct BSGeometry;  // BSGeometry

// BSTArray<BSGeometry*, BSTArrayHeapAllocator>
struct BSGeometryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSGeometryPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSGeometry*));
}
}   // namespace ns_BSTArray_BSGeometry_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1427d8fb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_AddUninitialized {
struct BSShaderTextureSet;  // BSShaderTextureSet

// BSTArray<BSShaderTextureSet*, BSTArrayHeapAllocator>
struct BSShaderTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSShaderTextureSetPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSShaderTextureSet*));
}
}   // namespace ns_BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1427d8ff0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSInstanceGroup {
struct NiPointerBSInstanceGroup;  // NiPointer<BSInstanceGroup>

// BSTArray<NiPointer<BSInstanceGroup>, BSTArrayHeapAllocator>
struct NiPointerBSInstanceGroupArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSInstanceGroupArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSInstanceGroup>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSInstanceGroup

// @f4 0x1427d9030  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTArray_BSGeometry {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSTArray_BSGeometry(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTArray_BSGeometry

// @f4 0x1427d9080  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSGeometry_BSTArrayHeapAllocator_Clear {
struct BSGeometry;  // BSGeometry

// BSTArray<BSGeometry*, BSTArrayHeapAllocator>
struct BSGeometryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGeometryPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSGeometry_BSTArrayHeapAllocator_Clear

// @f4 0x1427d90b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_Clear {
struct BSShaderTextureSet;  // BSShaderTextureSet

// BSTArray<BSShaderTextureSet*, BSTArrayHeapAllocator>
struct BSShaderTextureSetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSShaderTextureSetPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_Clear

// @f4 0x1427d90e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_BSInstanceGroup_BSTArrayHeapAllocator_Clear {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSInstanceGroup_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BSInstanceGroup_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSInstanceGroup_BSTArrayHeapAllocator_Clear

// @f4 0x1427d91b0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSReloadShaderI {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSReloadShaderI(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSReloadShaderI

// @f4 0x1427d91f0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTArray_BSGeometry {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSTArray_BSGeometry(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTArray_BSGeometry

// @f4 0x1427d9260  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_DestructItems

// @f4 0x1427d9270  bscore/BSTArray.inl:1452
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_NiPointer_BSInstanceGroup_BSTArrayHeapAllocator_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}

// @f4 0x1427d92e0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTArray_BSShaderManager_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTArray_BSShaderManager_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTArray_BSShaderManager_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTArray_BSShaderManager_2

// @f4 0x1427d9340  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSTArray_BSGeometry {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BSTArray_BSGeometry(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSTArray_BSGeometry

// @f4 0x1427d93e0  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<unsigned___int64, BSTArray<BSGeometry*,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry {
    uint64_t key;
    void* value;
    UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTArray<BSGeometry*,BSTArrayHeapAllocator>*: the counts of a hash table.
struct UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* GetNewEntry(UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntryKernel::GetNewEntry(UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* entries)
{
    UInt64BSTArrayBSGeometryBSTArrayHeapAllocatorEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x1427d94c0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSReloadShaderI {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSReloadShaderI()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSReloadShaderI

// @f4 0x1427d94d0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTArray_BSGeometry {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTArray_BSGeometry()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTArray_BSGeometry

// @f4 0x1427d94e0  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSReloadShaderI_QKey {
// Returns the pointer it is given (identity).
void* BSTScatterTableDefaultKVStorage_BSFixedString_BSReloadShaderI_QKey(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSReloadShaderI_QKey

// @f4 0x1427d94f0  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BSGeometry {
void* BSTScatterTableDefaultKVStorage_QKey_BSGeometry(void* self) {
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BSGeometry

// @f4 0x1427d9500  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_BSReloadShaderI {
void* BSTScatterTableEntry_QKey_BSReloadShaderI(void* self) {
    return self;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BSReloadShaderI

// @f4 0x1427d9510  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_BSGeometry {
void* BSTScatterTableEntry_QKey_BSGeometry(void* self) {
    return self;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BSGeometry

// @f4 0x1427d9520  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSReloadShaderI {
extern char BSTScatterTableKernel_deadbeef_BSReloadShaderI;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSReloadShaderI() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSReloadShaderI() const
{
    return &BSTScatterTableKernel_deadbeef_BSReloadShaderI;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSReloadShaderI

// @f4 0x1427d9530  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSGeometry {
extern char BSTScatterTableKernel_deadbeef_BSTArray_BSGeometry;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSGeometry() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSGeometry() const
{
    return &BSTScatterTableKernel_deadbeef_BSTArray_BSGeometry;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSGeometry

// @f4 0x1427d9540  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSReloadShaderI_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BSFixedString_BSReloadShaderI_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_BSReloadShaderI_QValue

// @f4 0x1427d9550  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSGeometry {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSGeometry(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSGeometry

// @f4 0x1427d9560  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSReloadShaderI {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSReloadShaderI(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSReloadShaderI

// @f4 0x1427d9570  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSGeometry {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSGeometry(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSGeometry

// @f4 0x1427d9580  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSTArray_BSGeometry {

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_uint64_BSTArray_BSGeometry_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSTArray_BSGeometry(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_uint64_BSTArray_BSGeometry_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTArray_BSGeometry

// @f4 0x1427d96f0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_uint64_BSTArray_BSGeometry_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTArray_BSGeometry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_uint64_BSTArray_BSGeometry_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTArray_BSGeometry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_uint64_BSTArray_BSGeometry_BSTScatterTableHeapAllocator

// @f4 0x1427d9840  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSGeometry_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_uint64_BSTArray_BSGeometry_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSTArray_BSGeometry(HashMap* map);

void BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSGeometry_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_uint64_BSTArray_BSGeometry_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSTArray_BSGeometry(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint64_BSTArray_BSGeometry_BSTScatterTableHeapAllocator

// @f4 0x1427d98d0  bsshader/shaders/BSEffectShaderProperty.h:277
namespace ns_BSEffectShaderProperty_SetExternalEmitColor {
uint64_t BSShaderProperty_SetFlag(uint64_t, uint32_t, bool);

uint64_t BSEffectShaderProperty_SetExternalEmitColor(uint64_t self, uint64_t apColor)
{
    *reinterpret_cast<uint64_t*>(self + 0x78) = apColor;
    const uint64_t callResult1 = BSShaderProperty_SetFlag(self, 0x3e, apColor == 0);
    *reinterpret_cast<uint32_t*>(self + 0x2c) = 0x7fffffff;
    return callResult1;
}
}   // namespace ns_BSEffectShaderProperty_SetExternalEmitColor

// @f4 0x142b4ad80  bsshader/BSShaderManager.cpp:305
namespace ns_init_BSShaderManager_DirectionalAmbientColorsA {
struct NiColor {
    float r, g, b;
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
};
__declspec(align(16)) extern NiColor BSShaderManager_DirectionalAmbientColorsA[6];
void init_BSShaderManager_DirectionalAmbientColorsA() {
    for (int i = 0; i < 6; ++i) {
        new (&BSShaderManager_DirectionalAmbientColorsA[i]) NiColor();
    }
}
}   // namespace ns_init_BSShaderManager_DirectionalAmbientColorsA

// @f4 0x142b4adb0  bsshader/BSShaderManager.cpp:247
namespace ns_init_BSShaderManager_DismembermentTextureArray {
extern unsigned char BSShaderManager_DismembermentTextureArray[];
extern unsigned char BSShaderManager_DismembermentTextureArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSShaderManager_DismembermentTextureArray();

void init_BSShaderManager_DismembermentTextureArray()
{
    BSTArrayHeapAllocator_ctor(BSShaderManager_DismembermentTextureArray);
    BSTArrayBase_ctor(BSShaderManager_DismembermentTextureArray_iSize);
    atexit_atonexit(atexit_BSShaderManager_DismembermentTextureArray);
}
}   // namespace ns_init_BSShaderManager_DismembermentTextureArray

// @f4 0x142b4ade0  bsshader/BSShaderManager.cpp:146
namespace ns_init_BSShaderManager_IMap {
void atexit_atonexit(void (*)());
void atexit_BSShaderManager_IMap();

void init_BSShaderManager_IMap()
{
    atexit_atonexit(atexit_BSShaderManager_IMap);
}
}   // namespace ns_init_BSShaderManager_IMap

// @f4 0x142b4adf0  bsshader/BSShaderManager.cpp:238
extern unsigned char BSShaderManager_Instance[];
void BSShaderManager_ctor(void*);

void init_BSShaderManager_Instance()
{
    BSShaderManager_ctor(BSShaderManager_Instance);
}

// @f4 0x142b4ae00  bsshader/BSShaderManager.cpp:145
namespace ns_init_BSShaderManager_InstanceGroups {
extern unsigned char BSShaderManager_InstanceGroups[];
extern unsigned char BSShaderManager_InstanceGroups_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSShaderManager_InstanceGroups();

void init_BSShaderManager_InstanceGroups()
{
    BSTArrayHeapAllocator_ctor(BSShaderManager_InstanceGroups);
    BSTArrayBase_ctor(BSShaderManager_InstanceGroups_iSize);
    atexit_atonexit(atexit_BSShaderManager_InstanceGroups);
}
}   // namespace ns_init_BSShaderManager_InstanceGroups

// @f4 0x142b4ae30  bsshader/BSShaderManager.cpp:306
namespace ns_init_BSShaderManager_LocalDirectionalAmbientColorsA {
struct NiColor {
    float r, g, b;
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
};
__declspec(align(16)) extern NiColor BSShaderManager_LocalDirectionalAmbientColorsA[6];
void init_BSShaderManager_LocalDirectionalAmbientColorsA() {
    for (int i = 0; i < 6; ++i) {
        new (&BSShaderManager_LocalDirectionalAmbientColorsA[i]) NiColor();
    }
}
}   // namespace ns_init_BSShaderManager_LocalDirectionalAmbientColorsA

// @f4 0x142b4ae60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderManager();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderManager

// @f4 0x142b4ae70  bsshader/BSShaderManager.cpp:340
namespace ns_init_BSShaderManager_ShaderLoaderMap {
void atexit_atonexit(void (*)());
void atexit_BSShaderManager_ShaderLoaderMap();

void init_BSShaderManager_ShaderLoaderMap()
{
    atexit_atonexit(atexit_BSShaderManager_ShaderLoaderMap);
}
}   // namespace ns_init_BSShaderManager_ShaderLoaderMap

// @f4 0x142b4ae80  bsshader/BSShaderManager.cpp:230
namespace ns_init_BSShaderManager_St {
struct GlobalObject;
extern GlobalObject BSShaderManager_St;
void BSShaderManager_State_ctor(GlobalObject* object);
void atexit_BSShaderManager_St();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BSShaderManager_St()
{
    BSShaderManager_State_ctor(&BSShaderManager_St);
    return atexit_atonexit(atexit_BSShaderManager_St);
}
}   // namespace ns_init_BSShaderManager_St

// @f4 0x142b4aea0  bsshader/BSShaderManager.cpp:303
namespace ns_init_BSShaderManager_fpInterfaceTint {
extern int NiColorA_BLACK;
extern int NiColorA_BLACK_g;
extern int NiColorA_BLACK_b;
extern int NiColorA_BLACK_a;
extern int BSShaderManager_fpInterfaceTint;
extern int BSShaderManager_fpInterfaceTint_g;
extern int BSShaderManager_fpInterfaceTint_b;
extern int BSShaderManager_fpInterfaceTint_a;

int init_BSShaderManager_fpInterfaceTint()
{
    BSShaderManager_fpInterfaceTint = NiColorA_BLACK;
    BSShaderManager_fpInterfaceTint_g = NiColorA_BLACK_g;
    BSShaderManager_fpInterfaceTint_b = NiColorA_BLACK_b;
    BSShaderManager_fpInterfaceTint_a = NiColorA_BLACK_a;
    return NiColorA_BLACK_a;
}
}   // namespace ns_init_BSShaderManager_fpInterfaceTint

// @f4 0x142b4aee0  bsshader/BSShaderManager.cpp:270
namespace ns_init_BSShaderManager_kBackgroundColor {
extern int NiColor_BLACK;
extern int NiColor_BLACK_g;
extern int NiColor_BLACK_b;
extern int BSShaderManager_kBackgroundColor;
extern int BSShaderManager_kBackgroundColor_g;
extern int BSShaderManager_kBackgroundColor_b;

int init_BSShaderManager_kBackgroundColor()
{
    BSShaderManager_kBackgroundColor = NiColor_BLACK;
    BSShaderManager_kBackgroundColor_g = NiColor_BLACK_g;
    BSShaderManager_kBackgroundColor_b = NiColor_BLACK_b;
    return NiColor_BLACK_b;
}
}   // namespace ns_init_BSShaderManager_kBackgroundColor

// @f4 0x142b4af10  bsshader/BSShaderManager.cpp:243
namespace ns_init_BSShaderManager_pspShader {
struct Block
{
    uint64_t words[13];
};

extern Block BSShaderManager_pspShader;

void atexit_BSShaderManager_pspShader();
int atexit_atonexit(void (*function)());

// Clears BSShaderManager_pspShader and schedules atexit_BSShaderManager_pspShader for exit.
void init_BSShaderManager_pspShader()
{
    for (int i = 0; i < 13; ++i)
        BSShaderManager_pspShader.words[i] = 0;
    atexit_atonexit(atexit_BSShaderManager_pspShader);
}
}   // namespace ns_init_BSShaderManager_pspShader

// @f4 0x142b4af40  bsshader/BSShaderManager.cpp:263
namespace ns_init_BSShaderManager_spMainCamera {
void atexit_atonexit(void (*)());
void atexit_BSShaderManager_spMainCamera();

void init_BSShaderManager_spMainCamera()
{
    atexit_atonexit(atexit_BSShaderManager_spMainCamera);
}
}   // namespace ns_init_BSShaderManager_spMainCamera

// @f4 0x142b4b1c0  bsshader/BSShaderManager.cpp:124
namespace ns_init_iTrilinearThreshold {
struct IniSetting;
struct IniSettingCollection
{
    virtual void Destroy();
    virtual void Register(IniSetting* setting);
};

extern IniSetting iTrilinearThreshold;
extern IniSettingCollection* SettingT_INISettingCollection_pCollection;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_INISettingCollection_InitCollection();
void atexit_iTrilinearThreshold();
void atexit_atonexit(void (*cleanup)());

void init_iTrilinearThreshold()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    *context = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(&iTrilinearThreshold);
    *context = previous;
    return atexit_atonexit(atexit_iTrilinearThreshold);
}
}   // namespace ns_init_iTrilinearThreshold

// @f4 0x142c08a10
namespace ns_atexit_BSShaderManager_DismembermentTextureArray {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSShaderManager_DismembermentTextureArray;
void BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSShaderManager_DismembermentTextureArray()
{
    if (BSShaderManager_DismembermentTextureArray.heap.data) {
        BSTArray_BSShaderTextureSet_BSTArrayHeapAllocator_DestructItems(&BSShaderManager_DismembermentTextureArray, 0, BSShaderManager_DismembermentTextureArray.base.size);
        BSShaderManager_DismembermentTextureArray.heap.Deallocate();
        BSShaderManager_DismembermentTextureArray.base.size = 0;
    }
    BSTArrayBase_dtor(&BSShaderManager_DismembermentTextureArray.base);
    BSTArrayHeapAllocator_dtor(&BSShaderManager_DismembermentTextureArray.heap);
}
}   // namespace ns_atexit_BSShaderManager_DismembermentTextureArray

// @f4 0x142c08a70
namespace ns_atexit_BSShaderManager_IMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSShaderManager_IMap_at_8;
void BSTScatterTableBase_dtor_uint64_BSGeometry(void *object);

void atexit_BSShaderManager_IMap() { BSTScatterTableBase_dtor_uint64_BSGeometry(&BSShaderManager_IMap_at_8); }
}   // namespace ns_atexit_BSShaderManager_IMap

// @f4 0x142c08a80
namespace ns_atexit_BSShaderManager_InstanceGroups {
struct Object;
struct NiRefObject;

struct Object
{
    NiRefObject* m0; // +0x0
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int BSShaderManager_InstanceGroups_iSize;
extern void* BSShaderManager_InstanceGroups;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_BSShaderManager_InstanceGroups()
{
    Object* value7 = (Object*)BSShaderManager_InstanceGroups;
    if (BSShaderManager_InstanceGroups != 0)
    {
        Object* value6 = (Object*)BSShaderManager_InstanceGroups;
        if (BSShaderManager_InstanceGroups_iSize != 0)
        {
            void* value = BSShaderManager_InstanceGroups;
            int value2 = BSShaderManager_InstanceGroups_iSize;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    NiRefObject* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value5->DeleteThis();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&BSShaderManager_InstanceGroups);
        BSShaderManager_InstanceGroups_iSize = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&BSShaderManager_InstanceGroups_iSize);
    BSTArrayHeapAllocator_dtor(&BSShaderManager_InstanceGroups);
}
}   // namespace ns_atexit_BSShaderManager_InstanceGroups

// @f4 0x142c08b00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderManager

// @f4 0x142c08b10
namespace ns_atexit_BSShaderManager_ShaderLoaderMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSShaderManager_ShaderLoaderMap_at_8;
void BSTScatterTableBase_dtor_BSReloadShaderI(void *object);

void atexit_BSShaderManager_ShaderLoaderMap() { BSTScatterTableBase_dtor_BSReloadShaderI(&BSShaderManager_ShaderLoaderMap_at_8); }
}   // namespace ns_atexit_BSShaderManager_ShaderLoaderMap

// @f4 0x142c08b20
namespace ns_atexit_BSShaderManager_St {
extern "C" void* BSShaderManager_St_spClipVolumeGeom_m_pObject;
extern "C" void* BSShaderManager_St_spPipboyFXTexture_m_pObject;

extern "C" void atexit_BSShaderManager_St()
{
    void* p = BSShaderManager_St_spClipVolumeGeom_m_pObject;
    if (p != nullptr) {
        long* refcount = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(p) + 8);
        if (_InterlockedDecrement(refcount) == 0) {
            void** vtable = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtable[1])(p);
        }
    }
    void* q = BSShaderManager_St_spPipboyFXTexture_m_pObject;
    if (q != nullptr) {
        long* refcount = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(q) + 8);
        if (_InterlockedDecrement(refcount) == 0) {
            void** vtable = *reinterpret_cast<void***>(q);
            reinterpret_cast<void(*)(void*)>(vtable[1])(q);
        }
    }
}
}   // namespace ns_atexit_BSShaderManager_St

// @f4 0x142c08b70
namespace ns_atexit_BSShaderManager_pspShader {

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

// A static array of thirteen reference-counted pointers; atexit_BSShaderManager_pspShader is its atexit destructor.
extern NiPointer<NiRefObject> BSShaderManager_pspShader[13];

void atexit_BSShaderManager_pspShader()
{
	NiPointer<NiRefObject>* element = BSShaderManager_pspShader + 13;
	for (int count = 12; count >= 0; --count) {
		--element;
		element->Release();
	}
}
}   // namespace ns_atexit_BSShaderManager_pspShader

// @f4 0x142c08bc0
namespace ns_atexit_BSShaderManager_spMainCamera {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern NiRefObject* BSShaderManager_spMainCamera;

void atexit_BSShaderManager_spMainCamera()
{
    NiRefObject* object = BSShaderManager_spMainCamera;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_BSShaderManager_spMainCamera

// @f4 0x142c08d60
namespace ns_atexit_iTrilinearThreshold {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* iTrilinearThreshold;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iTrilinearThreshold:Display" (the key of the setting at iTrilinearThreshold)
void DestroyINISetting_iTrilinearThreshold_Display()
{
	iTrilinearThreshold = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iTrilinearThreshold));
	Setting_dtor(&iTrilinearThreshold);
}
}   // namespace ns_atexit_iTrilinearThreshold
