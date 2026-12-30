// Functions of bsshader/BSShadowFrustumLight in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "NiTransform.h"
#include "BSSpinLock.h"
#include "NiMatrix3.h"
#include <new>
#include <math.h>
#include "NiObjectNET.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/BSCullingProcess.h"
#include "types/BSMultiBoundRoom.h"
#include "types/BSPortal.h"
#include "types/BSPortalGraph.h"
#include "types/NiTimeController.h"
#include "types/ShadowSceneNode.h"

// @f4 0x1428d9820  bsshader/BSShadowFrustumLight.cpp:192
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_BSShadowFrustumLight_UpdateCameraFocused {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS

class BSShaderAccumulator;
class NiCamera;

// src: CommonLibF4, RE/N/NiCamera.h, NiAVObject.h and NiBound.h
class NiFrustum {
  public:
    float left, right, top, bottom, nearPlane, farPlane;
    bool orthographic;
};
struct CullingPlane {
    NiPoint3 normal;
    float constant;
};
struct FrustumPlanes {
    CullingPlane planes[6];
    unsigned int activePlanes;
    unsigned int pad64[3];
};
template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    void operator=(T* value) {
        T* old = m_pObject;
        if (old != value) {
            if (value)
                value->IncRefCount();
            m_pObject = value;
            if (old)
                old->DecRefCount();
        }
    }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class NiNode;
class NiUpdateData {
  public:
    NiUpdateData() : time(0.0f), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
    float time;
    NiCamera* camera;
    unsigned int flags, renderObjects, fadeNodeDepth;
};
class NiBound {
  public:
    NiPoint3 center;
    float radius;
};
class NiAVObject : public NiObjectNET {
  public:
    NiNode* parent;
    NiTransform local, world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiPointer<NiCollisionObject> collisionObject;
    unsigned __int64 flags, userData;
    float fadeAmount;
    char multType, meshLODFadingLevel, currentMeshLODLevel, previousMeshLODLevel;
    void SetTranslate(const NiPoint3& at) { local.m_Translate = at; }
    void SetRotate(const NiMatrix3& m) {
        for (unsigned i = 0; i < 3; ++i) {
            const NiPoint4::NiPoint4Struct& s = m.m_pEntry[i].v;
            NiPoint4::NiPoint4Struct& out = local.m_Rotate.m_pEntry[i].v;
            out.x = s.x;
            out.y = s.y;
            out.z = s.z;
            out.w = s.w;
        }
    }
    void Update(NiUpdateData&);
};
class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {};
class NiCamera : public NiAVObject {
  public:
    float worldToCamera[4][4];
    NiFrustum m_kViewFrustum;
    float minNearPlaneDistance, maxFarNearRatio;
    struct Port {
        float left, right, top, bottom;
        Port(float l, float r, float t, float b) : left(l), right(r), top(t), bottom(b) {}
    };
    Port port;
    float lodAdjust;

    void SetViewFrustum(const NiFrustum&);
};
namespace BSGraphics {
// src: CommonLibF4 render-target properties and the PC_PDB_2019 receiver.
struct DepthStencilTargetProperties {
    unsigned int width, height;
    unsigned char remainingProperties[0x10];
};
class RenderTargetManager {
  public:
    unsigned char renderTargets[0xc80];
    DepthStencilTargetProperties depthStencilTargets[12];
    unsigned int QShadowMapArrayDepthStencil();
};
} // namespace BSGraphics
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;

class NiLight;
// src: CommonLibF4, RE/B/BSLight.h, BSShadowLight.h and BSShadowFrustumLight.h
class NiTexture;
class BSLight : public NiRefObject {
  public:
    virtual ~BSLight();
    enum eShape { DIRECTIONAL = 1, BOX = 5 };
    void SetShape(eShape, float, float, float, float, float, float);
    virtual void SetLight(NiLight*);
    virtual bool IsShadowLight();
    float currentFade, luminance;
    unsigned int cullResult;
    unsigned char unk01C[0x44];
    NiMatrix3 rotation;
    unsigned char unk090[0x10];
    struct BoxShape {
        NiPoint3 center, halfExtents;
    };
    BoxShape box;
    NiPointer<NiLight> light;
    void* associationHead;
    void* associationTail;
    unsigned int associationCount;
    void* associationAllocator;
    BSSpinLock associationLock;
    unsigned char unk0E8[8];
    BSTArray<BSMultiBoundRoom*, BSTArrayHeapAllocator> rooms;
    BSTArray<BSPortal*, BSTArrayHeapAllocator> portals;
    unsigned char unk120[0x18];
    BSPortalGraph* portalGraph;
    BSCullingProcess* cullingProcess;
    NiPointer<NiAVObject> spotConeGeometry;
    unsigned char unk150[8];
    NiTexture* projectedTexture;
    unsigned char unk160[0x11];
    bool specialList, field172, portalStrict;
    unsigned char bShowDebugTexture;
    bool field175, affectWater, field177, specular, attenuationOnly, zeroRoughness, suppressRim;
    unsigned char unk17C[2];
    bool excludeFromPointLuminance;
    unsigned int shape;
    unsigned char unk184[0xc];
};
class BSShadowLight : public BSLight {
  public:
    BSShadowLight();
    virtual void SetShadowMapCount(unsigned int);
    struct ShadowMap {
        float worldToShadow[4][4];
        NiCamera* camera;
        NiPointer<BSShaderAccumulator> accumulator;
        int depthStencilTarget;
        unsigned int arraySlice;
        FrustumPlanes clipPlanes;
        float worldUnitsPerTexel;
        int gridQuantizer;
        int viewport[4];
        BSCullingProcess* cullingProcess;
        unsigned char unkE8;
        bool isFirstMap, isLastMap;
    };

    unsigned int shadowMapCount;
    ShadowMap* shadowMapData;
    unsigned int shadowMapDataCapacity;
    unsigned char unk1A4[4];
    unsigned int shadowMapDataSize;
    unsigned char unk1AC[0xc];
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> shadowCasters;
    float shadowDepthBias;
    unsigned char unk1D4[8];
    bool godrayEmitter;
    float godrayIntensity, godrayNearClip;
    unsigned int godrayGridResolution;
    unsigned char unk1EC[0x14];
};

enum ShadowRenderMode { kDirectionalShadowMap = 0x10 };
enum BATCHRENDERER_CREATION_MODE { SHADOW_BATCH = 0x63 };
class BSShaderAccumulator : public NiRefObject {
  public:
    BSShaderAccumulator(BATCHRENDERER_CREATION_MODE mode);
    unsigned char accumulationState[0x548];
    ShadowSceneNode* activeShadowSceneNode;
    unsigned int renderMode;
    BSShadowLight* shadowLight;
    NiPoint3 eyePosition;
    unsigned int unk57C;
    unsigned int depthPassIndex;
};
extern ShadowSceneNode* BSShaderManager_St;
extern __declspec(thread) unsigned int etMemContextS;
extern float focusShadowMapDoubleEveryXUnit_uValue_str;
class BSShadowFrustumLight : public BSShadowLight {
  public:
    void UpdateCameraFocused(const NiPoint3&, const NiPoint3&, const NiCamera*);
    float fNearClip, fFarClip;
    BSFadeNode* pFocusObject;
};
static_assert(offsetof(NiAVObject, world) == 0x70, "world transform");
static_assert(offsetof(NiCamera, m_kViewFrustum) == 0x160, "camera frustum");
static_assert(offsetof(BSShaderAccumulator, depthPassIndex) == 0x580, "accumulator depth pass");
static_assert(offsetof(BSShadowFrustumLight, pFocusObject) == 0x208, "focus node");

namespace {
inline NiPoint3 eyeFromBound(const NiPoint3& target, const NiPoint3& dir, float radius) {
    return target - radius * dir;
}
inline void setColumn(NiPoint4& column, const NiPoint3& vector) {
    column.m_pt[0] = vector.x;
    column.m_pt[1] = vector.y;
    column.m_pt[2] = vector.z;
    column.m_pt[3] = 0;
}
inline void copyColumn(NiPoint4& dst, float x, float y, float z, float w) {
    dst.v.x = x;
    dst.v.y = y;
    dst.v.z = z;
    dst.v.w = w;
}
inline void copyRow(NiPoint4& dest, const NiPoint4& src) {
    copyColumn(dest, src.v.x, src.v.y, src.v.z, src.v.w);
}
inline void makeCameraRotation(NiMatrix3& dest, const NiPoint3& forward, const NiPoint3& up,
                               const NiPoint3& right) {
    setColumn(dest.m_pEntry[0], forward);
    setColumn(dest.m_pEntry[1], up);
    setColumn(dest.m_pEntry[2], right);
}
inline NiMatrix3 buildRotation(const NiPoint3& forward, const NiPoint3& up, const NiPoint3& right) {
    NiMatrix3 m;
    makeCameraRotation(m, forward, up, right);
    return m;
}
class ShadowMemoryContext {
  public:
    ShadowMemoryContext() : previous(etMemContextS) { etMemContextS = 27; }
    ~ShadowMemoryContext() { etMemContextS = previous; }

  private:
    unsigned int previous;
};
} // namespace

// src: PC_PDB_2019 0x1428d9820, scene and renderer fields from CommonLibF4
void BSShadowFrustumLight::UpdateCameraFocused(const NiPoint3& aLightDirection, const NiPoint3& aLightUp,
                                               const NiCamera* apWorldCamera) {
    ShadowMap& firstMap = *shadowMapData;
    NiCamera* camera = firstMap.camera;
    firstMap.depthStencilTarget = BSGraphics_gRenderTargetManager.QShadowMapArrayDepthStencil();
    const NiAVObject* focus = pFocusObject;
    NiFrustum kfrustum = camera->m_kViewFrustum;
    const float radius = focus->worldBound.radius;
    // Fit an orthographic view to the focus sphere along the light direction.
    const NiPoint3 eye = eyeFromBound(focus->worldBound.center, aLightDirection, radius);
    camera->SetTranslate(eye);
    const NiMatrix3 cameraRotation =
        buildRotation(aLightDirection, aLightUp, aLightDirection.Cross(aLightUp));
    camera->SetRotate(cameraRotation);
    kfrustum.nearPlane = radius * 0.1f;
    kfrustum.farPlane = radius * 2.2f;
    kfrustum.left = -radius;
    kfrustum.right = radius;
    kfrustum.top = radius;
    kfrustum.bottom = -radius;
    kfrustum.orthographic = true;
    camera->SetViewFrustum(kfrustum);

    // Select the shadow-map resolution from the distance to the world camera.
    const NiPoint3 delta = pFocusObject->world.m_Translate - apWorldCamera->world.m_Translate;
    const float distance = sqrtf(delta.Dot(delta));
    float power = (4.0f * focusShadowMapDoubleEveryXUnit_uValue_str - distance) / focusShadowMapDoubleEveryXUnit_uValue_str;
    if (power < 0.0f)
        power = 0.0f;
    const float pixels = 128.0f * powf(2.0f, power);
    const unsigned int requested = static_cast<unsigned int>(pixels);
    const unsigned int maximum = BSGraphics_gRenderTargetManager.depthStencilTargets[shadowMapData->depthStencilTarget].height;
    const unsigned int size = maximum < requested ? maximum : requested;
    shadowMapData->viewport[0] = 0;
    shadowMapData->viewport[1] = size;
    shadowMapData->viewport[3] = 0;
    shadowMapData->viewport[2] = size;
    const float fraction = pixels / maximum;
    NiCamera::Port port(0, 0, 0, 0);
    port.right = fraction > 1.0f ? 1.0f : fraction;
    port.top = fraction > 1.0f ? 1.0f : fraction;
    shadowMapData->camera->port = port;

    NiUpdateData kupdata;
    camera->Update(kupdata);
    SetShape(BOX, 0, 0, 0, 1, 1, 1);
    NiPoint3 center = aLightDirection * 2000.0f;
    center += focus->worldBound.center;
    box.center = center;
    box.halfExtents.x = radius + 2000.0f;
    box.halfExtents.y = radius;
    box.halfExtents.z = radius;
    for (unsigned row = 0; row < 3; ++row)
        copyRow(rotation.m_pEntry[row], camera->world.m_Rotate.m_pEntry[row]);

    if (!shadowMapData->accumulator.m_pObject) {
        ShadowMemoryContext memory;
        void* storage = MemoryManager::Instance().Allocate(0x590, 0, false);
        shadowMapData->accumulator = storage ? new (storage) BSShaderAccumulator(SHADOW_BATCH) : 0;
        shadowMapData->accumulator->renderMode = kDirectionalShadowMap;
        shadowMapData->accumulator->depthPassIndex = 0;
    }
    shadowMapData->accumulator->activeShadowSceneNode = BSShaderManager_St;
}
}   // namespace ns_BSShadowFrustumLight_UpdateCameraFocused
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")
