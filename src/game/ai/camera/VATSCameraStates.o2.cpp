// Functions of game/ai/camera/VATSCameraStates in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_VATSCameraStates
#include "f4_common.h"
#include "Actor.h"
#include "hkPlanarPrelude.h"

// @f4 0x14083fac0  game/ai/camera/VATSCameraStates.cpp:66
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define HKMASKALIGN_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_VATSCameraStates

class bhkNPCollisionObject;
extern bhkNPCollisionObject* AIProcess_GetPoseBound(const AIProcess* self);
extern bool bhkNPCollisionObject_GetAabb(const bhkNPCollisionObject* self, hkAabb& arAabbOut);
extern const __m128 xmm_3f0000003f0000003f0000003f000000;

struct ReferenceBoundsSlots {
    void* formAndReferenceMethods[147];
    // Both virtual queries return a point through the second argument.
    NiPoint3* (*GetBoundMin)(const TESObjectREFR*, NiPoint3*);
    NiPoint3* (*GetBoundMax)(const TESObjectREFR*, NiPoint3*);
};

static inline const ReferenceBoundsSlots& boundsMethods(const TESObjectREFR& ref)
{
    return **reinterpret_cast<const ReferenceBoundsSlots* const*>(&ref);
}

static inline AIProcess* getProcess(const Actor& actor)
{
    return actor.pCurrentProcess;
}

namespace VATSCamera {
// src: PC_PDB_2019 0x14083fac0
bool GetBoundValues(const TESObjectREFR& arRefr, NiPoint3& arCenter, float& arMaxExtent)
{
    const float unitsPerMeter = 69.99125f;
    const float margin = 30.0f;
    const Actor* actor = arRefr.cFormType == 0x41 ? static_cast<const Actor*>(&arRefr) : 0;
    AIProcess* process = actor ? getProcess(*actor) : 0;
    if (process) {
        bhkNPCollisionObject* poseBound = AIProcess_GetPoseBound(process);
        hkAabb aabb;
        if (poseBound && bhkNPCollisionObject_GetAabb(poseBound, aabb)) {
            hkVector4f extents, center;
            aabb.getExtents(extents);
            aabb.getCenter(center);
            arMaxExtent = extents.horizontalMax<3>().getReal() * unitsPerMeter + margin;
            arCenter.x = center.getComponent(0).getReal() * unitsPerMeter;
            arCenter.y = center.getComponent(1).getReal() * unitsPerMeter;
            arCenter.z = center.getComponent(2).getReal() * unitsPerMeter;
            return true;
        }
        return false;
    }

    NiPoint3 result;
    __declspec(align(16)) const NiPoint3A boundMin(*boundsMethods(arRefr).GetBoundMin(&arRefr, &result));
    __declspec(align(16)) const NiPoint3A boundMax(*boundsMethods(arRefr).GetBoundMax(&arRefr, &result));
    arCenter = NiPoint3A(_mm_mul_ps(_mm_add_ps(_mm_load_ps(&boundMin.x), _mm_load_ps(&boundMax.x)), xmm_3f0000003f0000003f0000003f000000));
    arCenter += arRefr.data.Location;
    __declspec(align(16)) NiPoint3A extents(_mm_sub_ps(_mm_load_ps(&boundMax.x), _mm_load_ps(&boundMin.x)));
    float maximum = extents.x > extents.y ? extents.x : extents.y;
    arMaxExtent = (maximum > extents.z ? maximum : extents.z) + margin;
    return true;
}
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
