#include "f4_common.h"

extern const float real_3f800000;

class BSEffectShaderProperty {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Type();
    virtual void Update();
    virtual void SetupGeometry();
    virtual void GetRenderPasses();
    virtual void GetRenderPasses_ShadowMapOrMask();
    virtual void GetRenderPasses_LocalMap();
    virtual void CreateVatsMaskRenderPass();
    virtual void GetNumberofPasses();
    virtual void GetRenderDepthPass();
    virtual void CanMerge();
    virtual void SetAlpha(float alpha);
};

struct FadeGeometry {
    uint8_t unk00[0x138];
    BSEffectShaderProperty* target;
};

class NiObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual FadeGeometry* GetGeometry();
};

struct NiNode {
    uint8_t unk00[0x28];
    struct FadeList* list;
};
struct FadeList;
void BGSDecalNode_RemoveFromDecalList(FadeList* list, class BSTempEffectGeometryDecal* controller);

class BSTempEffectGeometryDecal {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual void Update();
    virtual NiObject* GetNode();

    bool BSTempEffectGeometryDecal_Update();
    bool BSTempEffect_Update();
    void BSTempEffectGeometryDecal_DetachFromWorld();

    uint64_t unk08;
    float fLifetime;
    uint32_t unk14;
    uint64_t pCell;
    float fAge;
    uint8_t unk24[0x3c];
    NiNode* spDecalParent;
    uint8_t unk68[0x62];
    bool bFading;
};

// Advances the fade; true when it just started.
bool BSTempEffectGeometryDecal::BSTempEffectGeometryDecal_Update() {
    bool started = BSTempEffect_Update();
    if (!spDecalParent) {
        return false;
    }
    if (bFading) {
        if (GetNode()) {
            FadeGeometry* geometry = GetNode()->GetGeometry();
            if (geometry && geometry->target) {
                float alpha = real_3f800000 - fAge / fLifetime;
                float clamped = 0.0f;
                if (alpha >= 0.0f) {
                    clamped = alpha;
                }
                geometry->target->SetAlpha(clamped);
            }
        }
    } else if (!(fLifetime >= fAge)) {
        fAge = 0.0f;
        fLifetime = 1.0f;
        bFading = true;
        started = true;
    }
    if (bFading && !started) {
        if (FadeList* list = spDecalParent->list) {
            BGSDecalNode_RemoveFromDecalList(list, this);
        }
        BSTempEffectGeometryDecal_DetachFromWorld();
    }
    return started;
}
