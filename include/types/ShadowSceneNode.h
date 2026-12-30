// ShadowSceneNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSNonReentrantSpinLock.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/NiNode.h"

class BSCompoundFrustum;
class BSCullingProcess;
class BSFadeNode;
class BSFogProperty;
class BSLight;
class BSMultiBoundNode;
class BSMultiBoundRoom;
class BSMultiBoundShape;
class BSPortal;
class BSPortalGraph;
class BSShadowDirectionalLight;
class BSShadowLight;
class NiAVObject;
class NiCamera;
class NiCullingProcess;
class NiDirectionalLight;
class NiFrustumPlanes;
class NiLight;
class NiNode;
class NiPoint3;
class NiRTTI;
class NiTexture;

class ShadowSceneNode : public NiNode
{
public:
    virtual ~ShadowSceneNode();
    virtual const NiRTTI *GetRTTI() const;
    virtual void OnVisible(NiCullingProcess &);
    void PreOnVisible(BSCullingProcess &);
    void AddLight(BSLight *);
    BSLight *AddLight(NiLight *, bool);
    BSLight *AddQueuedLight(BSLight *);
    void AddDecal(void *);
    unsigned int AddAllLightsFromNode_Recurse(NiNode *, float);
    void RemoveLight(const NiPointer<BSLight> &);
    void RemoveLight(NiLight *);
    void RemoveQueuedLight(const NiPointer<BSLight> &);
    void ProcessQueuedLights(BSCullingProcess *);
    void ProcessQueuedRemovals();
    static void ProcessAllQueuedLights(BSCullingProcess *);
    void RemoveAllLights();
    void RemoveObject(BSFadeNode *, bool, bool);
    void UpdateQueuedLight(BSLight *);
    void UpdateLightHavokCaster(BSLight *);
    static bool UpdateQueuedObjectLightingStart(BSFadeNode *, const ShadowSceneNode *, bool, bool, bool, bool);
    static bool UpdateQueuedObjectLightingStart(NiAVObject *, ShadowSceneNode *, bool, bool);
    void SetSunLight(NiDirectionalLight *);
    void SetCloudSunLight(NiDirectionalLight *);
    BSLight *GetLight(unsigned int) const;
    BSLight *GetLight(NiLight *);
    BSLight *GetAmbientLight(unsigned int) const;
    float GetLuminanceAtPoint(NiPoint3, int &, float &, float &, NiLight *, void *);
    unsigned short GetLightCount() const;
    unsigned short GetActiveLightCount();
    unsigned short GetShadowLightCount() const;
    void InvalidateShadowAccumFlags();
    unsigned int GetShadowAccumCount();
    bool IsShadowLightActive(NiLight *);
    void FindAndCullLight(NiNode *, bool, bool);
    bool GetDisableLightUpdate();
    void SetDisableLightUpdate(bool);
    void EnableTestLight(unsigned int, NiCamera *, float, float);
    void UpdateRoomAndPortalVisibility(BSMultiBoundRoom *, BSCullingProcess *, const NiFrustumPlanes &, bool, bool);
    BSCompoundFrustum *BuildSharedCompoundFrustum(BSCullingProcess *, BSPortal *);
    void UpdateOcclusionPlaneVisibility(NiCamera *);
    void UpdateMultiboundVisibility(BSMultiBoundShape *, const NiPoint3 &, BSCullingProcess &);
    void UpdateMultiboundVisibility(BSMultiBoundNode *, const NiPoint3 &, BSCullingProcess &);
    void SetFogProperty(BSFogProperty *);
    void ComputeAverageLightPos(const NiPoint3 &, const NiPoint3 &);
    BSPortalGraph *QPortalGraph();
    void SetPortalGraph(BSPortalGraph *);
    void RemoveQueuedObject(NiAVObject *);
    void RemoveObjectRecurse(NiNode *);
    void FindAndCullLightRecurse(NiNode *, bool, bool);
    unsigned int UpdateLightList(BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator> &, BSCullingProcess *);

    bool bFrustumAddedToVis;   // 0x140
    float fStoredFarClip;   // 0x144
    unsigned int uiVisibleNonShadowLights;   // 0x148
    unsigned int uiVisibleShadowLights;   // 0x14c
    unsigned int uiVisibleAmbientLights;   // 0x150
    BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator> lLightList;   // 0x158
    BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator> lShadowLightList;   // 0x170
    BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator> lAmbientLightList;   // 0x188
    BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator> lLightQueueAdd;   // 0x1a0
    BSTArray<NiPointer<BSLight>,BSTArrayHeapAllocator> lLightQueueRemove;   // 0x1b8
    BSSpinLock SSNLightQueueCrit;   // 0x1d0
    __declspec(align(8)) uint8_t DecalList[0x18];   // BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>,BSTArrayHeapAllocator>, 0x1d8
    BSNonReentrantSpinLock DecalListLock;   // 0x1f0
    BSLight *pSunLight;   // 0x1f8
    BSLight *pCloudSunLight;   // 0x200
    BSShadowDirectionalLight *pSunShadowLight;   // 0x208
    BSLight *pLocalSunLight;   // 0x210
    NiPoint3 AverageLightPos;   // 0x218
    unsigned char cSceneGraphIndex;   // 0x224
    bool bDisableLightUpdate;   // 0x225
    bool bWireframe;   // 0x226
    bool bOpaqueWireframe;   // 0x227
    bool bAlwaysUpdateLights;   // 0x228
    NiPointer<BSFogProperty> spFog;   // 0x230
    BSPortalGraph *pBSPortalGraph;   // 0x238
    BSTArray<BSShadowLight *,BSTArrayHeapAllocator> lShadowLightAccum;   // 0x240
    unsigned int ui1stPersonShadowMask;   // 0x258
    __declspec(align(4)) uint8_t kPrevViewProjTransform[0x80];   // D3DXMATRIX[128], 0x25c
    NiPoint3 kPrevViewTranslate[2];   // 0x2dc
    unsigned int uiPrevTransformIndex;   // 0x2f4
    float fWorldWetnessLevel;   // 0x2f8
    float fWorldRainLevel;   // 0x2fc
    NiPoint3 kLightingOffset;   // 0x300
    NiPoint3 kEyePosition;   // 0x30c
    bool bAllowLightRemoveQueues;   // 0x318
    NiPointer<NiTexture> spWetnessEnvMap;   // 0x320
    float fWindMagnitude;   // 0x328

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void RemoveDecal(void *);
    bool RemoveLightsFromObject(BSFadeNode *);
    void UpdateQueuedDynamicLight(BSLight *);
    void SetLocalSunLight(NiDirectionalLight *);
    BSLight *GetQueuedLight(NiLight *);
    BSShadowLight *GetShadowLight(unsigned int) const;
    void SetWetnessEnvMap(const NiPointer<NiTexture> &);
    void SetShadowAccumFlag(BSShadowLight *, unsigned int, unsigned int);
    BSShadowLight *GetShadowLightForAccumIndex(unsigned int);
    bool QAlwaysUpdateLights();
    void ClearVisibilityData();
    bool QWireframe() const;
    void SetWireframe(bool);
    bool QOpaqueWireframe() const;
    void ToggleWireframe();
    const NiPoint3 &QAverageLightPos() const;
    const NiPoint3 &QEyePosition();
    void SetWetnessLevel(float);
};   // 0x330
