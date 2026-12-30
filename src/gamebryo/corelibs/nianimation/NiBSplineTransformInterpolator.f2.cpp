// Functions of gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>
#include "types/NiBSplineBasisData.h"

// @f4 0x141c397d0  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:54
struct NiPoint3
{
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& v) { x=v.x; y=v.y; z=v.z; return *this; }
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c)
    {}
};
struct NiQuaternion
{
    float w, x, y, z;
    NiQuaternion(float a, float b, float c, float d)
    {
        NiQuaternion_ctor(a, b, c, d);
    }
    void NiQuaternion_ctor(float, float, float, float);
    void NiQuaternion_FastNormalize();
};
struct NiQuatTransform
{
    NiPoint3 translation;
    NiQuaternion rotation;
    float scale;
    bool Valid() const
    {
        return scale != -3.4028234663852886e+38f || rotation.x != -3.4028234663852886e+38f ||
               translation.x != -3.4028234663852886e+38f;
    }
};
struct NiBSplineData
{
    void NiBSplineData_GetValueDegree3(float, float*, unsigned, void*, unsigned);
};
struct NiBSplineTransformInterpolator
{
    unsigned char prefix[0x10];
    float lastTime, reserved, startTime, endTime;
    NiBSplineData* data;
    NiBSplineBasisData* basis;
    NiQuatTransform transform;
    unsigned translationHandle, rotationHandle, scaleHandle;
    bool NiBSplineTransformInterpolator_Update_NiQuatTransform(float, void*, NiQuatTransform&);
};
bool NiBSplineTransformInterpolator::NiBSplineTransformInterpolator_Update_NiQuatTransform(float fTime, void*, NiQuatTransform& kValue)

{

    if (lastTime == fTime)

    {

        kValue = transform;

        if (!transform.Valid())

            return false;

        return true;

    }

    float ratio = (fTime - startTime) / (endTime - startTime);

    float afValues[4];

    if (translationHandle != 0xffff)

    {

        data->NiBSplineData_GetValueDegree3(ratio, afValues, 3, basis, translationHandle);

        transform.translation = NiPoint3(afValues[0], afValues[1], afValues[2]);

    }

    if (rotationHandle != 0xffff)

    {

        data->NiBSplineData_GetValueDegree3(ratio, afValues, 4, basis, rotationHandle);

        NiQuaternion kQuat(afValues[0], afValues[1], afValues[2], afValues[3]);

        kQuat.NiQuaternion_FastNormalize();

        transform.rotation = kQuat;

    }

    if (scaleHandle != 0xffff)

    {

        data->NiBSplineData_GetValueDegree3(ratio, afValues, 1, basis, scaleHandle);

        transform.scale = afValues[0];

    }

    kValue = transform;

    if (!transform.Valid())

        return false;

    lastTime = fTime;

    return true;

}

// @f4 0x141c39ba0  gamebryo/corelibs/nianimation/NiBSplineTransformInterpolator.cpp:113
struct TransformInterpolator {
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
virtual void slot42();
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
virtual void AlwaysUpdate();
virtual void IsNiBoolInterpolator();
virtual void GetActiveTimeRangeImpl();
virtual void GetChannelCount();
virtual unsigned GetNumCPs(unsigned short);
 unsigned char reserved[0x28];float x;unsigned char gap[12];float y;unsigned char gap2[8];float z;
 bool NiBSplineTransformInterpolator_GetChannelPosed(unsigned short);
};
bool TransformInterpolator::NiBSplineTransformInterpolator_GetChannelPosed(unsigned short usChannel) {
 switch(usChannel){
 case 0:if(GetNumCPs(usChannel)>0)return false;return x != -3.4028234663852886e+38f;
 case 1:if(GetNumCPs(usChannel)>0)return false;return y != -3.4028234663852886e+38f;
 case 2:if(GetNumCPs(usChannel)>0)return false;return z != -3.4028234663852886e+38f;
 default:return false;
 }
}

// @f4 0x142af1760  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiBSplineTransformInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiBSplineTransformInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiBSplineTransformInterpolator = result;
}

// @f4 0x142af1780  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiBSplineTransformInterpolator;

void init_ISQRT_FACTOR_NiBSplineTransformInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiBSplineTransformInterpolator = result;
}
