// Functions of gamebryo/corelibs/niparticle/NiPSysFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <cmath>

// @f4 0x141c80520  gamebryo/corelibs/niparticle/NiPSysFieldModifier.cpp:129
// NiPSysFieldModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the field object, magnitude, attenuation, max-distance flag and max distance are the same.

struct NiPSysFieldModifier
{
	char pad00[0x30];
	NiObject* m_pkFieldObj;  // +0x30
	float m_fMagnitude;  // +0x38
	float m_fAttenuation;  // +0x3C
	bool m_bUseMaxDistance;  // +0x40
	char pad41[0x3];
	float m_fMaxDistance;  // +0x44
};

bool NiPSysModifier_IsEqual(NiPSysFieldModifier* self, NiPSysFieldModifier* other);

bool NiPSysFieldModifier_IsEqual(NiPSysFieldModifier* self, NiPSysFieldModifier* pkObject)
{
	return NiPSysModifier_IsEqual(self, pkObject) && !(self->m_pkFieldObj && !pkObject->m_pkFieldObj || !self->m_pkFieldObj && pkObject->m_pkFieldObj) && (!self->m_pkFieldObj || !pkObject->m_pkFieldObj || self->m_pkFieldObj->IsEqual(pkObject->m_pkFieldObj))
		&& pkObject->m_fMagnitude == self->m_fMagnitude
		&& pkObject->m_fAttenuation == self->m_fAttenuation
		&& pkObject->m_bUseMaxDistance == self->m_bUseMaxDistance
		&& pkObject->m_fMaxDistance == self->m_fMaxDistance;
}

// @f4 0x142af4100  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysFieldModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysFieldModifier = result;
}

// @f4 0x142af4120  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysFieldModifier;

void init_ISQRT_FACTOR_NiPSysFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysFieldModifier = result;
}
