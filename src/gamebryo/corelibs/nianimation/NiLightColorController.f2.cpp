// Functions of gamebryo/corelibs/nianimation/NiLightColorController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <cmath>
#include <math.h>

// @f4 0x141c3c470  gamebryo/corelibs/nianimation/NiLightColorController.cpp:43
// Source: FNV nimaterialcolorcontroller.cpp, adapted to current target fields and two color slots.
struct Color {float r,g,b; void Clamp(){if(r<0)r=0;else if(r>1)r=1;if(g<0)g=0;else if(g>1)g=1;if(b<0)b=0;else if(b>1)b=1;}};
extern const float NiInterpController_INVALID_TIME;
extern const Color NiColor_BLACK;
struct Material {char fields[0x120];Color a,b;};
struct NiObject {
virtual void slot0();
virtual void DeleteThis();
virtual void GetRTTI();
virtual void slot3();
virtual void slot4();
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
virtual Material* GetMaterial();};
struct NiInterpolator {
virtual void slot0();
virtual void DeleteThis();
virtual void GetRTTI();
virtual void slot3();
virtual void slot4();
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
virtual void slot40();
virtual void slot41();
virtual bool Update(float,NiObject*,Color&);
virtual void slot43();
virtual void slot44();
virtual void slot45();
virtual void IsBoolValueSupported();
virtual void IsFloatValueSupported();
virtual void IsQuaternionValueSupported();
virtual void IsPoint3ValueSupported();
virtual void IsColorAValueSupported();
virtual void IsTransformValueSupported();
virtual void Collapse();
virtual void GuaranteeTimeRange();
virtual void GetSequenceInterpolator();
virtual void ResolveDependencies();
virtual void SetUpDependencies();
virtual bool AlwaysUpdate() const;
};
struct NiUpdateData {float time;};
struct NiLightColorController {virtual void slot0();int references,padC;unsigned short flags,pad12;float frequency,phase,lo,hi,start,last,weight,time;int pad34;NiObject* target;void* next;NiInterpolator* interp;unsigned short channel;
 bool GetManagerControlled() const {return (bool)((flags>>5)&1);}
 bool NiTimeController_DontDoUpdate(float);
 void NiLightColorController_Update(NiUpdateData&);
};
void NiLightColorController::NiLightColorController_Update(NiUpdateData& UpdateData){
 if(GetManagerControlled())time=NiInterpController_INVALID_TIME;
 else if(NiTimeController_DontDoUpdate(UpdateData.time)&&(!interp||!interp->AlwaysUpdate()))return;
 if(interp){Color kValue;if(interp->Update(time,target,kValue)){
 Color color; color.r=kValue.r;color.g=kValue.g;color.b=kValue.b;color.Clamp();
 if(target){Material* material=target->GetMaterial();if(channel&1){material->a=color;material->b=NiColor_BLACK;}else{material->a=NiColor_BLACK;material->b=color;}}
 }}
}

// @f4 0x142af18a0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiLightColorController;

void init_ISQRT_ADDITIVE_CONSTANT_NiLightColorController()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiLightColorController = result;
}

// @f4 0x142af18c0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiLightColorController;

void init_ISQRT_FACTOR_NiLightColorController()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiLightColorController = result;
}
