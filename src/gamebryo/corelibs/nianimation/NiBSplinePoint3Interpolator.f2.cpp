// Functions of gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141c38dd0  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:193
// Compares a point B-spline interpolator with another: equal when their base data are equal and they have the
// same constant value and control-point handle.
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
// src: RTTI (NiBSplineInterpolator)
class NiBSplineInterpolator : public NiObject
{
public:
    bool NiBSplineInterpolator_IsEqual(NiObject* object);   // NiBSplineInterpolator::IsEqual, the base class's own
};

// src: RTTI (NiBSplinePoint3Interpolator); its two fields as the NIF format names them (NifTools nif.xml).
class NiBSplinePoint3Interpolator : public NiBSplineInterpolator
{
public:
    bool NiBSplinePoint3Interpolator_IsEqual(NiObject* object);

    unsigned char unknown010[0x20];
    NiPoint3 value;
    uint32_t handle;
};

bool NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator_IsEqual(NiObject* pkObject)
{
    bool equal = false;
    if (NiBSplineInterpolator::NiBSplineInterpolator_IsEqual(pkObject))
    {
        NiBSplinePoint3Interpolator* other = static_cast<NiBSplinePoint3Interpolator*>(pkObject);
        if (value.x == other->value.x && value.y == other->value.y && value.z == other->value.z)
            equal = other->handle == handle;
    }
    return equal;
}

// @f4 0x141c38fa0  gamebryo/corelibs/nianimation/NiBSplinePoint3Interpolator.cpp:49
struct Point {float x,y,z;Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;}};
struct NiBSplineData {
    void NiBSplineData_GetValueDegree3(float time,Point* output,int dimension,void* data,unsigned int start);
};
struct Interpolator {
    virtual void slot0();
    void* field08;
    float lastTime;
    int field14;
    float startTime,endTime;
    NiBSplineData* spline;
    void* controlData;
    Point cached;
    unsigned int startIndex;


    bool NiBSplinePoint3Interpolator_Update_NiPoint3(float time,void* object,Point* output);
};
bool Interpolator::NiBSplinePoint3Interpolator_Update_NiPoint3(float fTime,void*,Point* kValue)
{
    if(lastTime==fTime){*kValue=cached;return true;}
    if(startIndex!=0xffff) {
        Point afValues;
        Point sampled;
        spline->NiBSplineData_GetValueDegree3((fTime-startTime)/(endTime-startTime),&afValues,3,controlData,startIndex);
        sampled.x=afValues.x;
        sampled.y=afValues.y;
        sampled.z=afValues.z;
        cached=sampled;
    }
    *kValue=cached;
    lastTime=fTime;
    return true;
}
