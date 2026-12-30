// Functions of game/interface/Interface3DRenderer in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "shared/NiColor.h"
#include "types/BSLight.h"

// @f4 0x140ae9fb0  game/interface/Interface3DRenderer.cpp:567
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Interface3D_Renderer_UpdateLights {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

static inline void SetRow(NiPoint4 &row, const NiPoint3 &point) {
    row.v.x = point.x;
    row.v.y = point.y;
    row.v.z = point.z;
    row.v.w = 0.f;
}
class NiUpdateData {
public:
    float fTime;
    class NiCamera *pCamera;
    unsigned Flags, RenderObjects;
    unsigned FadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
class NiAVObject : public NiRefObject {
public:
    char objectState[0x28 - 0x10];
    class NiNode *m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    void Update(NiUpdateData &);
    static inline void Set(NiPoint4 &to, float x, float y, float z, float w) {
        to.v.x = x;
        to.v.y = y;
        to.v.z = z;
        to.v.w = w;
    }
    static inline void CopyRow(NiPoint4 &to, const NiPoint4 &from) {
        Set(to, from.v.x, from.v.y, from.v.z, from.v.w);
    }
    void SetRotate(const NiMatrix3 &rot) {

        for (int i = 0; i < 3; ++i) {
            CopyRow(m_kLocal.m_Rotate.m_pEntry[i], rot.m_pEntry[i]);
        }
    }
};
class NiLight : public NiAVObject {
public:
    char objectProperties[0x120 - 0xc0];
    NiColor m_kAmb, m_kDiff;
    NiColor m_kSpec;
};
class ShadowSceneNode : public NiAVObject {
public:
    // AttachChild follows 58 virtual entries, including the two from NiRefObject.
    virtual void NodeSlot2();
    virtual void NodeSlot3();
    virtual void NodeSlot4();
    virtual void NodeSlot5();
    virtual void NodeSlot6();
    virtual void NodeSlot7();
    virtual void NodeSlot8();
    virtual void NodeSlot9();
    virtual void NodeSlot10();
    virtual void NodeSlot11();
    virtual void NodeSlot12();
    virtual void NodeSlot13();
    virtual void NodeSlot14();
    virtual void NodeSlot15();
    virtual void NodeSlot16();
    virtual void NodeSlot17();
    virtual void NodeSlot18();
    virtual void NodeSlot19();
    virtual void NodeSlot20();
    virtual void NodeSlot21();
    virtual void NodeSlot22();
    virtual void NodeSlot23();
    virtual void NodeSlot24();
    virtual void NodeSlot25();
    virtual void NodeSlot26();
    virtual void NodeSlot27();
    virtual void NodeSlot28();
    virtual void NodeSlot29();
    virtual void NodeSlot30();
    virtual void NodeSlot31();
    virtual void NodeSlot32();
    virtual void NodeSlot33();
    virtual void NodeSlot34();
    virtual void NodeSlot35();
    virtual void NodeSlot36();
    virtual void NodeSlot37();
    virtual void NodeSlot38();
    virtual void NodeSlot39();
    virtual void NodeSlot40();
    virtual void NodeSlot41();
    virtual void NodeSlot42();
    virtual void NodeSlot43();
    virtual void NodeSlot44();
    virtual void NodeSlot45();
    virtual void NodeSlot46();
    virtual void NodeSlot47();
    virtual void NodeSlot48();
    virtual void NodeSlot49();
    virtual void NodeSlot50();
    virtual void NodeSlot51();
    virtual void NodeSlot52();
    virtual void NodeSlot53();
    virtual void NodeSlot54();
    virtual void NodeSlot55();
    virtual void NodeSlot56();
    virtual void NodeSlot57();
    virtual void AttachChild(NiAVObject *, bool);
    void RemoveAllLights();
    void ProcessQueuedRemovals();
    struct LIGHT_CREATE_PARAMS {
        bool bDynamic, bShadowLight, bPortalStrict, bAffectLand, bAffectWater, bLODFade;
        float fFOV, fFalloff, fNearPlane, fShadowBias, fRadius;
        NiAVObject *pRestrictedScene;
        bool bSpecular, bAttenuationOnly, bIgnoreRoughness, bIgnoreRim, bAmbientOnly, bVolumetric;
        float fVolumetricIntensity;
        bool bIsGodrayEmitter;
        float fGodrayIntensity, fGodrayNearClipDistance;
        unsigned uiGodrayGridResolution;
        class BSLensFlareRenderData *pLensFlare;
        int kShape;
        class NiTexture *pGoboTexture;
        NiPoint3 kPrimitiveCenter, kPrimitiveHalfExtents;
        NiMatrix3 kPrimitiveRot;
        LIGHT_CREATE_PARAMS()
            : bDynamic(false), bShadowLight(false), bPortalStrict(false), bAffectLand(true), bAffectWater(true),
              bLODFade(true), fFOV(1), fFalloff(1), fNearPlane(5), fShadowBias(.05f), fRadius(128),
              pRestrictedScene(0), bSpecular(true), bAttenuationOnly(false), bIgnoreRoughness(false),
              bIgnoreRim(false), bAmbientOnly(false), bVolumetric(false), fVolumetricIntensity(0),
              bIsGodrayEmitter(false), fGodrayIntensity(1), fGodrayNearClipDistance(-1), uiGodrayGridResolution(1),
              pLensFlare(0), kShape(2), pGoboTexture(0) {}
    };
    BSLight *AddLight(NiLight *, const LIGHT_CREATE_PARAMS &);
};
extern const NiPoint3 NiPoint3_UNIT_Y;
extern const float DEG_TO_RAD_Interface3DRenderer;
template <class T, class Alloc> class BSTArray : public Alloc, public BSTArrayBase {
public:
    T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
namespace Interface3D {
class Renderer {
public:
    struct LightParams {
        int Type;
        float fSpotFOV;
        NiPoint3 LookAtPos;
        NiAVObject *spLookAtObject;
        NiLight *spLight;
    };

private:
    void UpdateLights(BSTArray<LightParams, BSTArrayHeapAllocator> &LightList, ShadowSceneNode *apSSN,
                      bool &arNeedsSetup);
};
} // namespace Interface3D
// src: PC_PDB_2019 0x140ae9fb0
void Interface3D::Renderer::UpdateLights(BSTArray<LightParams, BSTArrayHeapAllocator> &LightList,
                                         ShadowSceneNode *apSSN, bool &arNeedsSetup) {
    if (arNeedsSetup) {
        apSSN->RemoveAllLights();
        apSSN->ProcessQueuedRemovals();
    }
    for (unsigned i = 0; i < LightList.size; ++i) {
        LightParams &params = LightList[i];
        NiLight *light = params.spLight;
        if (light)
            light->IncRefCount();
        NiUpdateData upd;
        light->Update(upd);
        apSSN->AttachChild(light, true);
        ShadowSceneNode::LIGHT_CREATE_PARAMS create;
        if (params.Type == 2 && arNeedsSetup) {
            create.kShape = BSLight::BSL_SHAPE_SPHERE;
            create.fRadius = light->m_kSpec.r;
        } else {
            float radius = params.spLookAtObject ? params.spLookAtObject->m_kWorldBound.m_fRadius : 1.f;
            const NiPoint3 target =
                params.spLookAtObject ? params.spLookAtObject->m_kWorldBound.m_kCenter : NiPoint3::ZERO;
            const NiPoint3 position = light->m_kWorld.m_Translate;
            const NiPoint3 up = NiPoint3_UNIT_Y;
            NiPoint3 forward = position - target;
            forward.Unitize();
            NiPoint3 up1 = up.UnitCross(forward);
            NiPoint3 side = forward.UnitCross(up1);
            NiMatrix3 rot;
            SetRow(rot.m_pEntry[0], -forward);
            SetRow(rot.m_pEntry[1], side);
            SetRow(rot.m_pEntry[2], up1);
            light->SetRotate(rot);
            if (arNeedsSetup) {
                create.fFOV = params.fSpotFOV * DEG_TO_RAD_Interface3DRenderer;
                const float distance = (target - position).Length();
                create.kShape = BSLight::BSL_SHAPE_CONE;
                create.fRadius = (distance + radius) * 4.f;
                create.bShadowLight = params.Type == 1;
                create.fNearPlane = (distance - radius) * .5f;
                create.fShadowBias = .05f;
                create.bDynamic = true;
            }
        }
        if (arNeedsSetup)
            apSSN->AddLight(light, create);
        light->DecRefCount();
    }
    if (arNeedsSetup) {
        NiUpdateData upd;
        apSSN->Update(upd);
    }
    arNeedsSetup = false;
}
}   // namespace ns_Interface3D_Renderer_UpdateLights
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
