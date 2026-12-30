// Functions of bsshader/ShadowSceneNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "types/BSLensFlareRenderData.h"
#include "types/BSPortalGraph.h"

// @f4 0x14280f330  bsshader/ShadowSceneNode.cpp:682
namespace ns_ShadowSceneNode_AddLight_LIGHT_CREATE_PARAMS {
// src: PC_PDB_2019 0x14280f330
// src: PDB 1.10.155 (base layouts and virtual slots)

class NiRTTI;
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};
class NiTexture : public NiObject {};

template<class T>
class NiPointer {
public:
    NiPointer& operator=(T* object) {
        T* old = m_pObject;
        if (old != object) {
            if (object)
                _InterlockedIncrement(&object->m_uiRefCount);
            m_pObject = object;
            if (old) {
                unsigned int count = _InterlockedDecrement(&old->m_uiRefCount);
                if (count == 0)
                    old->DeleteThis();
            }
        }
        return *this;
    }

private:
    T* m_pObject;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template<class U> unsigned int Add(U item);
};

struct NiPoint4 {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW) {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
    NiPoint4& operator=(const NiPoint4& other) {
        Set(other.x, other.y, other.z, other.w);
        return *this;
    }
};
struct __declspec(align(16)) NiMatrix3 {
    NiPoint4 m_pEntry[3];
};
class NiNode;
class NiAVObject : public NiObject {
    const char* m_kName;
    NiPointer<class NiTimeController> m_spControllers;
    class NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    NiTransform m_kLocal, m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<class NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags, uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};
class NiLight : public NiAVObject {};
template<class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
private:
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};
class NiNode : public NiAVObject {
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};
class BSLight : public NiRefObject {
public:
    enum eShape { BSL_SHAPE_BOX = 5, BSL_SHAPE_CONE = 6 };
    BSLight();
    static void* operator new(size_t);
    virtual void SetLight(NiLight* light);
    void SetShape(eShape, float, float, float, float, float, float);

    float fLODDimmer, fLuminance;
    unsigned int usFrustumCull;
    __declspec(align(16)) float kGoboProjection[4][4];
    NiMatrix3 kShapeRotation;
    __declspec(align(16)) NiPoint3 bPointPosition;
    __declspec(align(16)) float fCenterAndHalfExtents[6];
    NiPointer<NiLight> spLight;
    struct FadeNodeList {
        void* m_pkHead;
        void* m_pkTail;
        unsigned int m_kAllocator;
        void* pFence;
    } lFadeNodeList;
    BSSpinLock FadeNodeListLock;
    void* kGeomListFence;
    BSTArray<class BSMultiBoundNode*> kMultiboundRooms;
    BSTArray<class BSPortal*> kPortals;
    BSTArray<NiNode*> kProcessedNodes;
    BSPortalGraph* pPortalGraph;
    class BSCullingProcess* pCullingProcess;
    NiPointer<class BSGeometry> spGeometry;
    NiPointer<class NiCamera> spCamera;
    NiPointer<NiTexture> spGoboTexture;
    unsigned int uiAddFadeNodeLock, LensFlareLastFrame, LensFlareFrameCount, LensFlareIndex;
    bool bPointLight, bAmbientLight, bDynamicLight, bPortalStrict, bShowDebugTexture;
    bool bAffectLand, bAffectWater, bLODFade, bSpecular, bAttenuationOnly;
    bool bIgnoreRoughness, bIgnoreRim, bOccluded, bStencilVolume, bTemporary;
    eShape kShape;
    BSLensFlareRenderData* pLensFlare;
};
class BSShadowLight : public BSLight {
public:
    void SetGodrayEmitter(bool);

    unsigned int uiShadowMapCount;
    struct ShadowMapData;
    BSTArray<ShadowMapData> lShadowMapData;
    unsigned int uiMaskIndex, uiAccumulationIndex;
    BSTArray<NiPointer<NiAVObject> > kSceneAccumA;
    float fShadowBias;
    bool bVolumetricLight;
    float fVolumetricLightIntensity;
    bool bIsGodrayEmitter;
    float fGodrayIntensity, fGodrayNearClipDistance;
    unsigned int uiGodrayGridResolution;
    unsigned int kProjectedBoundingBox[4];
};
class BSShadowFrustumLight : public BSShadowLight {
public:
    BSShadowFrustumLight(float, float, float, float, float);
    float fNearClip, fFarClip;
    class BSFadeNode* pFocusObject;
};
class BSShadowParabolicLight : public BSShadowLight {
public:
    explicit BSShadowParabolicLight(bool);
};
class ShadowSceneNode : public NiNode {
public:
    struct LIGHT_CREATE_PARAMS {
        bool bDynamic, bShadowLight, bPortalStrict, bAffectLand, bAffectWater, bLODFade;
        float fFOV, fFalloff, fNearPlane, fShadowBias, fRadius;
        NiAVObject* pRestrictedScene;
        bool bSpecular, bAttenuationOnly, bIgnoreRoughness, bIgnoreRim, bAmbientOnly, bVolumetric;
        float fVolumetricIntensity;
        bool bIsGodrayEmitter;
        float fGodrayIntensity, fGodrayNearClipDistance;
        unsigned int uiGodrayGridResolution;
        BSLensFlareRenderData* pLensFlare;
        BSLight::eShape kShape;
        NiTexture* pGoboTexture;
        NiPoint3 kPrimitiveCenter, kPrimitiveHalfExtents;
        NiMatrix3 kPrimitiveRot;
    };
    BSLight* AddLight(NiLight* apLight, const LIGHT_CREATE_PARAMS& aParams);

    bool bFrustumAddedToVis;
    float fStoredFarClip;
    unsigned int uiVisibleNonShadowLights, uiVisibleShadowLights, uiVisibleAmbientLights;
    BSTArray<NiPointer<BSLight> > lLightList, lShadowLightList, lAmbientLightList, lLightQueueAdd, lLightQueueRemove;
    BSSpinLock SSNLightQueueCrit;
    BSTArray<NiPointer<class BSDFDecal> > DecalList;
    unsigned int DecalListLock;
    BSLight* pSunLight;
    BSLight* pCloudSunLight;
    class BSShadowDirectionalLight* pSunShadowLight;
    BSLight* pLocalSunLight;
    NiPoint3 AverageLightPos;
    unsigned char cSceneGraphIndex;
    bool bDisableLightUpdate, bWireframe, bOpaqueWireframe, bAlwaysUpdateLights;
    NiPointer<class BSFogProperty> spFog;
    BSPortalGraph* pBSPortalGraph;
};

extern __declspec(thread) unsigned int etMemContextS;
extern const NiRTTI NiDirectionalLight_ms_RTTI, NiPointLight_ms_RTTI;
extern const float ShadowSceneNode_HEMISPHERE_FOV_RAD, ShadowSceneNode_OMNI_FOV_RAD, DEG_TO_RAD_ShadowSceneNode;

void BSShadowLight_SetGodrayIntensity(BSShadowLight*, float);
void BSShadowLight_SetGodrayNearClipDistance(BSShadowLight*, float);
void BSShadowLight_SetGodrayGridResolution(BSShadowLight*, unsigned int);
extern "C" float tanf(float);
extern "C" float cosf(float);
extern "C" float sqrtf(float);

class LockGuard {
public:
    explicit LockGuard(BSSpinLock& lock) : target(lock) { target.Lock(); }
    ~LockGuard() { target.Unlock(); }

private:
    BSSpinLock& target;
};
class ContextScope {
public:
    ContextScope() : saved(etMemContextS) { etMemContextS = 0x1b; }
    ~ContextScope() { etMemContextS = saved; }

private:
    unsigned int saved;
};

BSLight* ShadowSceneNode::AddLight(NiLight* apLight, const LIGHT_CREATE_PARAMS& aParams) {
    ContextScope scope;
    if (!apLight || (apLight->GetRTTI() != &NiDirectionalLight_ms_RTTI && apLight->GetRTTI() != &NiPointLight_ms_RTTI))
        return 0;

    BSLight* light;
    if (aParams.bShadowLight) {
        ContextScope shadowScope;
        BSShadowLight* shadow;
        if (aParams.fFOV < ShadowSceneNode_HEMISPHERE_FOV_RAD) {
            shadow = new BSShadowFrustumLight(aParams.fFOV, aParams.fFOV, aParams.fFalloff,
                                              aParams.fNearPlane, aParams.fRadius);
        } else if (aParams.fFOV < ShadowSceneNode_OMNI_FOV_RAD) {
            shadow = new BSShadowParabolicLight(false);
        } else {
            shadow = new BSShadowParabolicLight(true);
        }
        shadow->fShadowBias = aParams.fShadowBias;
        shadow->bVolumetricLight = aParams.bVolumetric;
        shadow->fVolumetricLightIntensity = aParams.fVolumetricIntensity;
        shadow->SetGodrayEmitter(aParams.bIsGodrayEmitter);
        BSShadowLight_SetGodrayIntensity(shadow, aParams.fGodrayIntensity);
        BSShadowLight_SetGodrayNearClipDistance(shadow, aParams.fGodrayNearClipDistance);
        BSShadowLight_SetGodrayGridResolution(shadow, aParams.uiGodrayGridResolution);
        light = shadow;
    } else {
        void* storage = MemoryManager::Instance().Allocate(sizeof(BSLight), 16, true);
        light = storage ? ::new (storage) BSLight : 0;
    }

    float falloff = aParams.fFalloff;
    if (falloff < 1.0f)
        falloff = 1.0f;
    light->fCenterAndHalfExtents[0] = falloff;
    light->SetLight(apLight);
    light->bDynamicLight = aParams.bDynamic;
    light->bPortalStrict = aParams.bPortalStrict;
    light->bAffectLand = aParams.bAffectLand;
    light->bAffectWater = aParams.bAffectWater;
    light->bLODFade = aParams.bLODFade;
    bool specular = aParams.bSpecular;
    light->bSpecular = specular;
    if (specular)
        light->bAttenuationOnly = false;
    bool attenuationOnly = aParams.bAttenuationOnly;
    light->bAttenuationOnly = attenuationOnly;
    if (attenuationOnly)
        light->bSpecular = false;
    light->bIgnoreRoughness = aParams.bIgnoreRoughness;
    light->bIgnoreRim = aParams.bIgnoreRim;
    light->spGoboTexture = aParams.pGoboTexture;
    light->bAmbientLight = aParams.bAmbientOnly;
    bool stencilVolume;
    if (aParams.bAmbientOnly || aParams.kShape == BSLight::BSL_SHAPE_BOX)
        stencilVolume = true;
    else
        stencilVolume = false;
    light->bStencilVolume = stencilVolume;
    light->pLensFlare = aParams.pLensFlare;
    if (aParams.pLensFlare)
        aParams.pLensFlare->LoadTextures();

    if (aParams.kShape == BSLight::BSL_SHAPE_CONE) {
        float halfAngle = 0.5f * aParams.fFOV;
        float maxAngle = 160.0f * DEG_TO_RAD_ShadowSceneNode;
        float angle = (maxAngle < halfAngle) ? maxAngle : halfAngle;
        float clampedAngle = (DEG_TO_RAD_ShadowSceneNode > angle) ? DEG_TO_RAD_ShadowSceneNode : angle;
        float tangent = tanf(clampedAngle);
        float radius = aParams.fRadius;
        float extent = sqrtf(tangent * tangent * 2.0f) * 1.22077f;
        light->SetShape(BSLight::BSL_SHAPE_CONE, extent, extent * radius, radius, 1.0f, 1.0f, 1.0f);
        light->fCenterAndHalfExtents[1] = cosf(0.5f * aParams.fFOV);
    } else if (aParams.kShape == BSLight::BSL_SHAPE_BOX) {
        const NiPoint3& center = aParams.kPrimitiveCenter;
        const NiPoint3& half = aParams.kPrimitiveHalfExtents;
        light->SetShape(BSLight::BSL_SHAPE_BOX, center.x, center.y, center.z, half.x, half.y, half.z);
        light->kShapeRotation = aParams.kPrimitiveRot;
    } else {
        light->SetShape(aParams.kShape, aParams.fRadius, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
    }
    {
        LockGuard guard(SSNLightQueueCrit);
        lLightQueueAdd.Add(light);
    }
    light->pPortalGraph = pBSPortalGraph;
    return light;
}
}   // namespace ns_ShadowSceneNode_AddLight_LIGHT_CREATE_PARAMS
