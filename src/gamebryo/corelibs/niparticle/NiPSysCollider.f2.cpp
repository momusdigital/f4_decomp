// Functions of gamebryo/corelibs/niparticle/NiPSysCollider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <cmath>

// @f4 0x141c80f20  gamebryo/corelibs/niparticle/NiPSysCollider.cpp:202
// NiPSysCollider::IsEqual (vtable slot 31): equal when the base class data matches and
// the bounce, spawn/die flags, spawn modifier, both colliders in the chain and the collider object match.

struct NiPSysCollider
{
	char pad00[0x10];
	float m_fBounce;  // +0x10
	bool m_bSpawnOnCollide;  // +0x14
	bool m_bDieOnCollide;  // +0x15
	char pad16[0x2];
	NiObject* m_pkSpawnModifier;  // +0x18
	char pad20[0x10];
	NiObject* m_pkManager;  // +0x30
	NiObject* m_spNext_m_pObject;  // +0x38
};

bool NiObject_IsEqual(NiPSysCollider* self, NiPSysCollider* other);

bool NiPSysCollider_IsEqual(NiPSysCollider* self, NiPSysCollider* pkObject)
{
	return NiObject_IsEqual(self, pkObject) && self->m_fBounce == pkObject->m_fBounce
		&& self->m_bSpawnOnCollide == pkObject->m_bSpawnOnCollide
		&& self->m_bDieOnCollide == pkObject->m_bDieOnCollide
		&& !(self->m_pkSpawnModifier && !pkObject->m_pkSpawnModifier || !self->m_pkSpawnModifier && pkObject->m_pkSpawnModifier) && (!self->m_pkSpawnModifier || !pkObject->m_pkSpawnModifier || self->m_pkSpawnModifier->IsEqual(pkObject->m_pkSpawnModifier))
		&& !(self->m_pkManager && !pkObject->m_pkManager || !self->m_pkManager && pkObject->m_pkManager)
		&& !(self->m_spNext_m_pObject && !pkObject->m_spNext_m_pObject || !self->m_spNext_m_pObject && pkObject->m_spNext_m_pObject) && (!self->m_spNext_m_pObject || !pkObject->m_spNext_m_pObject || self->m_spNext_m_pObject->IsEqual(pkObject->m_spNext_m_pObject));
}

// @f4 0x142af41e0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysCollider;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysCollider()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysCollider = result;
}

// @f4 0x142af4200  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysCollider;

void init_ISQRT_FACTOR_NiPSysCollider()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysCollider = result;
}
