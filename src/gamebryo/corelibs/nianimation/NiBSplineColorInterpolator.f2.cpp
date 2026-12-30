// Functions of gamebryo/corelibs/nianimation/NiBSplineColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <stdint.h>
#include "shared/NiColorA.h"
#include "types/NiBSplineData.h"
#include "types/NiBSplineBasisData.h"

// @f4 0x141c36530  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:192

// src: RTTI (.?AVNiBSplineColorInterpolator@@); fields from this function, names from the modding community (Gamebryo)
class NiBSplineColorInterpolator {
public:
    virtual ~NiBSplineColorInterpolator();

    void* unk08;
    void* unk10;
    void* unk18;
    NiBSplineData* m_spData_m_pObject;
    NiBSplineBasisData* m_spBasisData_m_pObject;
    NiColorA color;          // 30
    uint32_t colorHandle;    // 40
};

bool NiBSplineInterpolator_IsEqual(NiBSplineColorInterpolator* interpolator, NiBSplineColorInterpolator* other);  // NiBSplineInterpolator::IsEqual

// src: modding community (NiObject::IsEqual, overridden by NiBSplineColorInterpolator) and RTTI. Equal when the
// B-spline base is equal, the constant colour matches and both use the same control-point handle.
bool IsEqual(NiBSplineColorInterpolator* interpolator, NiBSplineColorInterpolator* pkObject)
{
    if (!NiBSplineInterpolator_IsEqual(interpolator, pkObject)) {
        return false;
    }
    if (interpolator->color.r != pkObject->color.r || interpolator->color.g != pkObject->color.g ||
        interpolator->color.b != pkObject->color.b || interpolator->color.a != pkObject->color.a) {
        return false;
    }
    if (pkObject->colorHandle != interpolator->colorHandle) {
        return false;
    }
    return true;
}

// @f4 0x141c36710  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:49
struct Color {float r,g,b,a;};
struct Spline {
    void NiBSplineData_GetValueDegree3(float time,Color* output,int dimension,void* data,unsigned int start);
};
struct Interpolator {
    virtual void slot0();
    void* field08;
    float lastTime;
    int field14;
    float startTime,endTime;
    Spline* spline;
    void* controlData;
    Color cached;
    unsigned int startIndex;


    bool NiBSplineColorInterpolator_Update_NiColorA(float time,void* object,Color* output);
};
bool Interpolator::NiBSplineColorInterpolator_Update_NiColorA(float fTime,void*,Color* kValue)
{
    if(lastTime==fTime){*kValue=cached;return true;}
    if(startIndex!=0xffff) {
        Color afValues;
        Color sampled;
        spline->NiBSplineData_GetValueDegree3((fTime-startTime)/(endTime-startTime),&afValues,4,controlData,startIndex);
        sampled.r=afValues.r;
        sampled.g=afValues.g;
        sampled.b=afValues.b;
        sampled.a=afValues.a;
        cached=sampled;
    }
    *kValue=cached;
    lastTime=fTime;
    return true;
}
