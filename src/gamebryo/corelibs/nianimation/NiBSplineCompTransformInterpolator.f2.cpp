// Functions of gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include <cmath>
#include <math.h>

// @f4 0x141c37ef0  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.cpp:233
// Compares a compressed transform B-spline interpolator with another: equal when their base data are equal and
// all six compression scalars match.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
// src: RTTI (NiBSplineTransformInterpolator)
class NiBSplineTransformInterpolator : public NiObject
{
public:
    bool NiBSplineTransformInterpolator_IsEqual(NiObject* object);   // NiBSplineTransformInterpolator::IsEqual, the base class's own
};

// src: RTTI (NiBSplineCompTransformInterpolator); a private stand-in until include/ has the type.
class NiBSplineCompTransformInterpolator : public NiBSplineTransformInterpolator
{
public:
    bool NiBSplineCompTransformInterpolator_IsEqual(NiObject* object);

    unsigned char unknown010[0x50];
    float compressionScalars[6];
};

bool NiBSplineCompTransformInterpolator::NiBSplineCompTransformInterpolator_IsEqual(NiObject* pkObject)
{
    if (!NiBSplineTransformInterpolator::NiBSplineTransformInterpolator_IsEqual(pkObject))
        return false;
    NiBSplineCompTransformInterpolator* other = static_cast<NiBSplineCompTransformInterpolator*>(pkObject);
    for (uint32_t i = 0; i < 6; ++i)
    {
        if (compressionScalars[i] != other->compressionScalars[i])
            return false;
    }
    return true;
}

// @f4 0x141c38120  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.cpp:48
// Source: FNV nibsplinetransforminterpolator.cpp; target handle layout and compressed spline parameters.
struct Vector {float x,y,z;Vector(float a,float b,float c):x(a),y(b),z(c){}};
struct Quaternion {float w,x,y,z;Quaternion(float a,float b,float c,float d):w(a),x(b),y(c),z(d){}void NiQuaternion_FastNormalize();};
struct Transform {Vector translation;Quaternion rotation;float scale;void SetRotation(const Quaternion& q){rotation.w=q.w;rotation.x=q.x;rotation.y=q.y;rotation.z=q.z;}bool Valid() const {return scale!=-3.4028234663852886e+38f||rotation.x!=-3.4028234663852886e+38f||translation.x!=-3.4028234663852886e+38f;}};
struct Spline {void NiBSplineData_GetCompactedValueDegree3(float,float*,unsigned int,void*,unsigned int,float,float);};
struct Interpolator {virtual void slot0();void* field08;float lastTime;int field14;float startTime,endTime;Spline* data;void* basis;Transform transform;unsigned int translationHandle,rotationHandle,scaleHandle;int field5c;float translationBias,translationMultiplier,rotationBias,rotationMultiplier,scaleBias,scaleMultiplier;bool NiBSplineCompTransformInterpolator_Update_NiQuatTransform(float,void*,Transform&);};
bool Interpolator::NiBSplineCompTransformInterpolator_Update_NiQuatTransform(float fTime,void*,Transform& kValue){
 if(lastTime==fTime){kValue=transform;if(!transform.Valid())return false;return true;}
 float ratio=(fTime-startTime)/(endTime-startTime);float afValues[4];
 if(translationHandle!=0xffff){data->NiBSplineData_GetCompactedValueDegree3(ratio,afValues,3,basis,translationHandle,translationBias,translationMultiplier);transform.translation.x=afValues[0];transform.translation.y=afValues[1];transform.translation.z=afValues[2];}
 if(rotationHandle!=0xffff){data->NiBSplineData_GetCompactedValueDegree3(ratio,afValues,4,basis,rotationHandle,rotationBias,rotationMultiplier);transform.SetRotation(Quaternion(afValues[0],afValues[1],afValues[2],afValues[3]));transform.rotation.NiQuaternion_FastNormalize();}
 if(scaleHandle!=0xffff){data->NiBSplineData_GetCompactedValueDegree3(ratio,afValues,1,basis,scaleHandle,scaleBias,scaleMultiplier);transform.scale=afValues[0];}
 kValue=transform;if(!transform.Valid())return false;lastTime=fTime;return true;
}

// @f4 0x142af16b0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiBSplineCompTransformInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiBSplineCompTransformInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiBSplineCompTransformInterpolator = result;
}

// @f4 0x142af16d0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiBSplineCompTransformInterpolator;

void init_ISQRT_FACTOR_NiBSplineCompTransformInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiBSplineCompTransformInterpolator = result;
}
