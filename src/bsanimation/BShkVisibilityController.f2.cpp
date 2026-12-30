// Functions of bsanimation/BShkVisibilityController in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14171c160  bsanimation/BShkVisibilityController.cpp:56
extern float BShkFloatController_GetRawValue();

class NiAVObject {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetEnabled(bool enabled);

    char data[0x100];
    bool enabled : 1;
};

struct EnableOwner {
    char header[0x10];
    NiAVObject* target;
};

// src: reasoned name (enables the target when the current value is zero, only when its state bit differs)
void EnableOwner_Sync(EnableOwner* owner)
{
    NiAVObject* target = owner->target;
    if (target) {
        float value = BShkFloatController_GetRawValue();
        bool enabled = target->enabled;
        bool enable = value == 0.0f;
        if (enabled != enable) {
            target->SetEnabled(enable);
        }
    }
}
