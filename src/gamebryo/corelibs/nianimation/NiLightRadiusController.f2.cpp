// Functions of gamebryo/corelibs/nianimation/NiLightRadiusController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <cmath>
#include <math.h>
#include "types/NiCamera.h"
#include "types/NiUpdateData.h"

// @f4 0x141c3cfc0  gamebryo/corelibs/nianimation/NiLightRadiusController.cpp:30
#pragma push_macro("FOUR")
#pragma push_macro("RESERVED")
namespace ns_NiLightRadiusController_Update {
extern const float NiInterpController_INVALID_TIME; // Invalid animation time (-FLT_MAX).

class NiPointLight;

#define RESERVED(n) virtual void Reserved##n();
#define FOUR(a,b,c,d) RESERVED(a) RESERVED(b) RESERVED(c) RESERVED(d)
class NiObject : public NiRefObject {
public:
    FOUR(2,3,4,5) FOUR(6,7,8,9) FOUR(10,11,12,13) FOUR(14,15,16,17)
    RESERVED(18) RESERVED(19)
    virtual NiPointLight* IsNodePointLight();
    FOUR(21,22,23,24) FOUR(25,26,27,28) FOUR(29,30,31,32)
    FOUR(33,34,35,36) FOUR(37,38,39,40) RESERVED(41)
};
class NiObjectNET : public NiObject {};
class NiPointLight : public NiObjectNET {
public:
    char lightData[0x128];
    NiPoint3 radius;
    void SetRadius(float value) {
        radius.x = value;
        radius.y = value;
        radius.z = value;
    }
};
class NiInterpolator : public NiObject {
public:
    RESERVED(42) RESERVED(43)
    virtual bool Update(float time, NiObjectNET* target, float& value);
    FOUR(45,46,47,48) FOUR(49,50,51,52) FOUR(53,54,55,56)
    virtual bool AlwaysUpdate() const;
};
class NiTimeController : public NiObject {
public:
    virtual void Update(NiUpdateData&);
    RESERVED(43) RESERVED(44) RESERVED(45)
    virtual float ComputeScaledTime(float time);
    unsigned short flags;
    float frequency, phase, lowKeyTime, highKeyTime, startTime;
    float lastTime, weightedLastTime, scaledTime;
    NiObjectNET* target;
    NiTimeController* next;

    bool GetFlag(unsigned short mask, unsigned int shift) const {
        return ((flags & mask) >> shift) != 0;
    }
    bool DontDoUpdate(float time) {
        if (!GetFlag(0x08, 3) || (time == lastTime && !GetFlag(0x80, 7)))
            return true;
        if (GetFlag(0x40, 6)) {
            float scaled = ComputeScaledTime(time);
            if (scaled == scaledTime && !GetFlag(0x80, 7))
                return true;
            scaledTime = scaled;
        }
        flags &= ~0x80;
        return false;
    }
};
class NiFloatInterpController : public NiTimeController {
public:
    NiInterpolator* interpolator;
};
class NiLightRadiusController : public NiFloatInterpController {
public:
    virtual void Update(NiUpdateData& arUpdateData);
};
#undef FOUR
#undef RESERVED

// src: PC_PDB_2019 0x141c3cfc0
void NiLightRadiusController::Update(NiUpdateData& arUpdateData) {
    if (GetFlag(0x20, 5))
        scaledTime = NiInterpController_INVALID_TIME;
    bool skip = DontDoUpdate(arUpdateData.fTime);
    if (interpolator && (!skip || interpolator->AlwaysUpdate())) {
        float fvalue = 0.0f;
        if (interpolator->Update(scaledTime, target, fvalue) && target) {
            NiPointLight* light = target->IsNodePointLight();
            if (light)
                light->SetRadius(fvalue);
        }
    }
}
}   // namespace ns_NiLightRadiusController_Update
#pragma pop_macro("FOUR")
#pragma pop_macro("RESERVED")

// @f4 0x142af1980  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiLightRadiusController;

void init_ISQRT_ADDITIVE_CONSTANT_NiLightRadiusController()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiLightRadiusController = result;
}

// @f4 0x142af19a0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiLightRadiusController;

void init_ISQRT_FACTOR_NiLightRadiusController()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiLightRadiusController = result;
}
