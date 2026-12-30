// Functions of gamebryo/corelibs/niparticle/NiPSysSphericalCollider in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <math.h>
#include <cmath>
#include "types/NiParticleInfo.h"
#include "types/NiPSysSpawnModifier.h"
#include "types/NiPSysColliderManager.h"
#include "NiAVObject.h"

// @f4 0x141c79d00  gamebryo/corelibs/niparticle/NiPSysSphericalCollider.cpp:249
namespace ns_NiPSysSphericalCollider_IsEqual {
// NiPSysSphericalCollider::IsEqual (vtable slot 31): equal when the base
// collider data matches, both collider objects are equal (or both missing)
// and the radius is the same.
struct NiPSysSphericalCollider
{
	char pad00[0x40];
	NiObject* colliderObj;  // +0x40
	float radius;           // +0x48
};

bool NiPSysCollider_IsEqual(NiPSysSphericalCollider* self, NiPSysSphericalCollider* other);

bool NiPSysSphericalCollider_IsEqual(NiPSysSphericalCollider* self, NiPSysSphericalCollider* pkObject)
{
	if (!NiPSysCollider_IsEqual(self, pkObject))
		return false;
	if (self->colliderObj && !pkObject->colliderObj || !self->colliderObj && pkObject->colliderObj)
		return false;
	if (self->colliderObj && pkObject->colliderObj && !self->colliderObj->IsEqual(pkObject->colliderObj))
		return false;
	if (self->radius != pkObject->radius)
		return false;
	return true;
}
}   // namespace ns_NiPSysSphericalCollider_IsEqual

// @f4 0x141c7a0a0  gamebryo/corelibs/niparticle/NiPSysSphericalCollider.cpp:53
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysSphericalCollider_Resolve {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


class NiPSysData {
  public:
    char particlesData[0x90];
    NiParticleInfo* m_pkParticleInfo;
};


class NiPSysCollider : public NiRefObject {
  public:
    virtual NiPSysCollider* Resolve(float fInitialTime, float& fCollisionTime, NiPSysData* pkData,
                                    unsigned short usCurParticle, const NiPoint3& arPosition);
    float m_fBounce;
    bool m_bSpawnOnCollide, m_bDieOnCollide;
    NiPSysSpawnModifier* m_pkSpawnModifier;
    NiPoint3 m_kCollisionPoint;
    float m_fCollisionTime;
    NiPSysColliderManager* m_pkManager;
    NiPSysCollider* m_spNext; // The next collider occupies one pointer slot before the sphere data.
};

class NiPSysSphericalCollider : public NiPSysCollider {
  public:
    virtual NiPSysCollider* Resolve(float fInitialTime, float& fCollisionTime, NiPSysData* pkData,
                                    unsigned short usCurParticle, const NiPoint3& arPosition);
    NiAVObject* m_pkColliderObj;
    float m_fRadius, m_fScaledRadius, m_fRadiusSq;
    NiPoint3 m_kPosition;
};

// src: PC_PDB_2019 0x141c7a0a0
NiPSysCollider* NiPSysSphericalCollider::Resolve(float fInitialTime, float& fCollisionTime,
                                                 NiPSysData* pkData, unsigned short usCurParticle,
                                                 const NiPoint3& arPosition) {
    const NiPoint3& velocity = pkData->m_pkParticleInfo[usCurParticle].m_kVelocity;
    bool hit = false;
    NiPoint3 delta(arPosition);
    delta -= m_kPosition;
    float radiusSquared = m_fRadiusSq;
    float radialDifference = delta.Dot(delta) - radiusSquared;
    bool inside = -radialDifference > 0.001f;
    if (inside || radialDifference > 0.001f) {
        float travelTime = -velocity.Dot(delta);
        if (inside || travelTime > 0.0f) {
            float speedSquared = velocity.Dot(velocity);

            travelTime /= speedSquared;
            NiPoint3 nearest = velocity;
            nearest *= travelTime;
            nearest += arPosition;
            nearest -= m_kPosition;
            float missSquared = nearest.Dot(nearest);
            if (inside || missSquared < radiusSquared) {
                float signedHalfChordSq = radiusSquared - missSquared;
                if (missSquared < radiusSquared)
                    travelTime += sqrtf(signedHalfChordSq / speedSquared);
                else
                    travelTime -= sqrtf(-signedHalfChordSq / speedSquared);
                if (travelTime < fCollisionTime - fInitialTime) {
                    fCollisionTime = fInitialTime + travelTime;
                    m_fCollisionTime = fCollisionTime;
                    m_kCollisionPoint = velocity;
                    m_kCollisionPoint *= travelTime;
                    m_kCollisionPoint += arPosition;
                    hit = true;
                }
            }
        }
    }
    NiPSysCollider* next =
        NiPSysCollider::Resolve(fInitialTime, fCollisionTime, pkData, usCurParticle, arPosition);
    if (next)
        return next;
    return hit ? this : 0;
}
}   // namespace ns_NiPSysSphericalCollider_Resolve
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142af3dc0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysSphericalCollider;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysSphericalCollider()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysSphericalCollider = result;
}

// @f4 0x142af3de0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysSphericalCollider;

void init_ISQRT_FACTOR_NiPSysSphericalCollider()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysSphericalCollider = result;
}
