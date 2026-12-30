// Functions of gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141c38790  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:189
struct NiBSplineFloatInterpolator { char pad0[0x30]; float m_fValue; int m_nValue; };
bool NiBSplineInterpolator_IsEqual(const NiBSplineFloatInterpolator* a, const NiBSplineFloatInterpolator* b);
bool NiBSplineFloatInterpolator_IsEqual(NiBSplineFloatInterpolator* self, const NiBSplineFloatInterpolator* pkObject)
{
    if (!NiBSplineInterpolator_IsEqual(self, pkObject))
        return false;
    if (self->m_fValue != pkObject->m_fValue)
        return false;
    return (pkObject->m_nValue == self->m_nValue) ? true : false;
}

// @f4 0x141c38930  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:49
struct NiBSplineData {
    void NiBSplineData_GetValueDegree3(float time,float* output,int dimension,void* data,unsigned int start);
};
struct Interpolator {
    virtual void slot0();
    void* field08;
    float lastTime;
    int field14;
    float startTime,endTime;
    NiBSplineData* spline;
    void* controlData;
    float cached;
    unsigned int startIndex;


    bool NiBSplineFloatInterpolator_Update(float time,void* object,float* output);
};
bool Interpolator::NiBSplineFloatInterpolator_Update(float fTime,void*,float* fValue)
{
    if(lastTime==fTime){*fValue=cached;return true;}
    if(startIndex!=0xffff) {
        spline->NiBSplineData_GetValueDegree3((fTime-startTime)/(endTime-startTime),&cached,1,controlData,startIndex);
    }
    *fValue=cached;
    lastTime=fTime;
    return true;
}
