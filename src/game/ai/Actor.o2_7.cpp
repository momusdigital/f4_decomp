// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Actor
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/bhkNPCollisionObject.h"
#include "AIProcess.h"
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_Actor[16 * 4];

// @f4 0x140d703b0  game/ai/Actor.cpp:20041
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace ns_Actor_GetUnderWaterLocationOnReference {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Actor
#define g_vectorfConstants g_vectorfConstants_2

#undef g_vectorfConstants

extern "C" const hkSimdReal vHk2BSScaleSC_Actor; // Havok-to-world distance scale.

class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A(const NiPoint3A& point) {
        const __m128 pointX = _mm_load_ss(&point.x);
        const __m128 pointY = _mm_load_ss(&point.y);
        const __m128 pointZ = _mm_load_ss(&point.z);
        _mm_store_ss(&x, pointX);
        _mm_store_ss(&y, pointY);
        _mm_store_ss(&z, pointZ);
    }
    void SetFromHavok(const hkVector4& point) {
        hkVector4 world = point;
        world.mul(vHk2BSScaleSC_Actor);
        _mm_store_ps(&x, world.getQuad());
    }

private:
    float x, y, z;
};



class Actor {
public:
    NiPoint3A GetUnderWaterLocationOnReference() const;
    bool ShouldBeRagdolled() const;

private:
    uint8_t referenceData[0xD0];
    NiPoint3A location;
    uint8_t actorData[0x300 - 0xE0];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d703b0
NiPoint3A Actor::GetUnderWaterLocationOnReference() const {
    NiPoint3A result(location);
    if (ShouldBeRagdolled() && pCurrentProcess) {
        const bhkNPCollisionObject* poseBound = pCurrentProcess->GetPoseBound();
        if (poseBound) {
            hkAabb ragdollPoseAABB;
            if (poseBound->GetAabb(ragdollPoseAABB)) {
                hkVector4 center;
                hkVector4 halfExtents;
                ragdollPoseAABB.getCenter(center);
                ragdollPoseAABB.getHalfExtents(halfExtents);
                hkSimdReal zero;
                zero.setZero();
                halfExtents.setComponent(0, zero);
                halfExtents.setComponent(1, zero);
                halfExtents.setComponent(3, zero);
                center.sub(halfExtents);
                result.SetFromHavok(center);
            }
        }
    }
    return result;
}
}   // namespace ns_Actor_GetUnderWaterLocationOnReference
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
