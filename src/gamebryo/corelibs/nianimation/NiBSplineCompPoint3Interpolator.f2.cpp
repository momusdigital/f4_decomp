// Functions of gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <stdint.h>

// @f4 0x141c378a0  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.cpp:175
// Compares a compressed point B-spline interpolator with another: equal when their base data are equal and both
// compression scalars match.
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
// src: RTTI (NiBSplinePoint3Interpolator)
class NiBSplinePoint3Interpolator : public NiObject
{
public:
    bool NiBSplinePoint3Interpolator_IsEqual(NiObject* object);   // NiBSplinePoint3Interpolator::IsEqual, the base class's own
};

// src: RTTI (NiBSplineCompPoint3Interpolator); a private stand-in until include/ has the type.
class NiBSplineCompPoint3Interpolator : public NiBSplinePoint3Interpolator
{
public:
    bool NiBSplineCompPoint3Interpolator_IsEqual(NiObject* object);

    unsigned char unknown010[0x30];
    float compressionScalars[2];
};

bool NiBSplineCompPoint3Interpolator::NiBSplineCompPoint3Interpolator_IsEqual(NiObject* pkObject)
{
    if (!NiBSplinePoint3Interpolator::NiBSplinePoint3Interpolator_IsEqual(pkObject))
        return false;
    NiBSplineCompPoint3Interpolator* other = static_cast<NiBSplineCompPoint3Interpolator*>(pkObject);
    for (uint32_t i = 0; i < 2; ++i)
    {
        if (compressionScalars[i] != other->compressionScalars[i])
            return false;
    }
    return true;
}

// @f4 0x141c37a40  gamebryo/corelibs/nianimation/NiBSplineCompPoint3Interpolator.cpp:46
struct NiPoint3
{
    float x, y, z;
    NiPoint3()
    {}
    NiPoint3(float inX, float inY, float inZ) : x(inX), y(inY), z(inZ)
    {}
};
struct NiBSplineData
{
    void __thiscall NiBSplineData_GetCompactedValueDegree3(float time, float* output, unsigned int count, void* offset, unsigned int index,
                                 float scale, float bias);
};
struct SplineEvaluationState
{
    unsigned char prefix[0x10];
    float lastTime;
    float reserved;
    float startTime;
    float endTime;
    NiBSplineData* spline;
    void* componentOffset;
    NiPoint3 lastValue;
    unsigned int controlPointIndex;
    float scale;
    float bias;

    bool __thiscall NiBSplineCompPoint3Interpolator_Update_NiPoint3(float time, unsigned int unused, NiPoint3* out);
};
bool SplineEvaluationState::NiBSplineCompPoint3Interpolator_Update_NiPoint3(float fTime, unsigned int unused, NiPoint3* kValue)

{

    if (lastTime == fTime)

    {

        *kValue = lastValue;

        return true;

    }

    if (controlPointIndex != 0xffff)

    {

        float afValues[4];

        float normalized = (fTime - startTime) / (endTime - startTime);

        spline->NiBSplineData_GetCompactedValueDegree3(normalized, afValues, 3, componentOffset, controlPointIndex, scale, bias);

        NiPoint3 updatedValue(afValues[0], afValues[1], afValues[2]);

        lastValue.x=updatedValue.x; lastValue.y=updatedValue.y;lastValue.z=updatedValue.z;

    }

    *kValue = lastValue;

    lastTime = fTime;

    return true;

}
