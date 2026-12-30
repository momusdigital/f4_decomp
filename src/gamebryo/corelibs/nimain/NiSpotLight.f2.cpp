// Functions of gamebryo/corelibs/nimain/NiSpotLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141bd48d0  gamebryo/corelibs/nimain/NiSpotLight.cpp:98
// src: RTTI (.?AVNiSpotLight@@); fields from this function, names from the modding community (Gamebryo)
class NiTimeController;
class NiExtraDataContainer;
class NiNode;
class NiCollisionObject;
class NiSpotLight {
public:
    virtual ~NiSpotLight();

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
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    uint32_t m_kWorldDir_z;
    float outerSpotAngle;  // 19C
    float innerSpotAngle;  // 1A0
    float spotExponent;    // 1A4
};

bool NiPointLight_IsEqual(NiSpotLight* light, NiSpotLight* other);  // NiPointLight::IsEqual

// src: modding community (NiObject::IsEqual, overridden by NiSpotLight) and RTTI. Equal when the point light part is
// equal and the spot angles and exponent are the same.
bool IsEqual(NiSpotLight* light, NiSpotLight* pObject)
{
    if (!NiPointLight_IsEqual(light, pObject)) {
        return false;
    }
    if (light->outerSpotAngle != pObject->outerSpotAngle ||
        light->spotExponent != pObject->spotExponent ||
        light->innerSpotAngle != pObject->innerSpotAngle) {
        return false;
    }
    return true;
}

// @f4 0x142af00e0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiSpotLight;

void init_ISQRT_ADDITIVE_CONSTANT_NiSpotLight()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiSpotLight = result;
}

// @f4 0x142af0100  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiSpotLight;

void init_ISQRT_FACTOR_NiSpotLight()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiSpotLight = result;
}
