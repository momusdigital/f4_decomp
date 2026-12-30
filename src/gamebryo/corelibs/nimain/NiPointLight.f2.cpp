// Functions of gamebryo/corelibs/nimain/NiPointLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <cmath>

// @f4 0x141ba8680  gamebryo/corelibs/nimain/NiPointLight.cpp:92
// src: RTTI (.?AVNiPointLight@@); fields from this function, names from the modding community (Gamebryo)
class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiCollisionObject;
class NiPointLight {
public:
    virtual ~NiPointLight();

    void* unk008;
    void* m_kName_pData;
    NiTimeController* m_spControllers_m_pObject;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    NiCollisionObject* m_spCollisionObject_m_pObject;
    void* m_uFlags_Flags;
    void* uiUserData;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* m_pvRendererData;
    void* unk168;
    float constantAttenuation;   // 170
    float linearAttenuation;     // 174
    float quadraticAttenuation;  // 178
};

bool NiLight_IsEqual(NiPointLight* light, NiPointLight* other);  // NiLight::IsEqual

// src: modding community (NiObject::IsEqual, overridden by NiPointLight) and RTTI. Equal when the base light is equal
// and all three attenuation terms are the same.
bool IsEqual(NiPointLight* light, NiPointLight* pObject)
{
    if (!NiLight_IsEqual(light, pObject)) {
        return false;
    }
    if (light->constantAttenuation != pObject->constantAttenuation ||
        light->linearAttenuation != pObject->linearAttenuation ||
        light->quadraticAttenuation != pObject->quadraticAttenuation) {
        return false;
    }
    return true;
}

// @f4 0x142aeee40  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_ADDITIVE_CONSTANT_NiPointLight;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_NiPointLight()
{
    float divisor = real_3f758559;
    float factor = real_3f800a31;
    ISQRT_ADDITIVE_CONSTANT_NiPointLight = factor / sqrtf(divisor);
}

// @f4 0x142aeee60  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPointLight;

void init_ISQRT_FACTOR_NiPointLight()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPointLight = result;
}
