// Functions of game/ai/combat/CombatAimController in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x140ff4960  game/ai/combat/CombatAimController.cpp:1261
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class CombatAimControllerStub
{
public:
    void* vtable;
    uint64_t refCount;
    void* pCombatController;
    NiPoint3 AimLocation;
    uint32_t hTarget;
    int32_t ePriority;
    int32_t eCurrentPriority;
    uint32_t uiOwnerID;
    int32_t Flags;
    float timerStart;
    float timerTarget;
};

class BGSProjectile;
class NiAVObject;
class CombatProjectileAimController : public CombatAimControllerStub
{
public:
    BGSProjectile* pProjectile;
    float fProjectileSpeed;
    float fProjectileRadius;
    float fProjectileDelay;
    NiPoint3 AnticipatedLocation;
    NiPoint3 AnticipatedRotation;
    NiPoint2 AnticipatedAimAngles;
    NiPoint3 AnticipatedFireLocation;
    NiPoint3 TargetLocation;
    NiPoint3 TargetLocationOffset;
    NiPoint3 AimOffset;
    float fImpactTime;
    float fFireTime;
    float fMinRange;
    float fMaxRange;
    float fAimVariance;
    NiAVObject* spFireNode;

    void CalculateFireLocation(Actor* apActor, const NiPoint3& arActorLocation,
                       const NiPoint3& arActorRotation, const NiPoint2& arAimAngles,
                       NiPoint3& arFireLocation) const;
};

float Actor_GetAimHeading(const Actor*);
NiPoint3& CombatUtilities_CalculateHeadingVector(float, NiPoint3&);
float Actor_GetForwardLength(const Actor*) throw();
float Actor_GetAimLooking(const Actor*);
float ActorUtils_GetActorAimHeading(const NiPoint3*, const NiPoint2*);
void BSUtilities_RotateVector(NiPoint3*, float, unsigned int);
void* Actor_GetFullStance(void*, void*);
bool CombatProjectileAimController_CalculateFireLocationOffset(Actor*, uint32_t, void*, const NiPoint2*, NiPoint3*);
void ActorUtils_ApplyActorRotation(const NiPoint3*, NiPoint3*);

void CombatProjectileAimController::CalculateFireLocation(
    Actor* apActor, const NiPoint3& arActorLocation,
    const NiPoint3& arActorRotation, const NiPoint2& arAimAngles,
    NiPoint3& arFireLocation) const
{
    void* fireNode = spFireNode;
    if (fireNode != 0 &&
        ((((uint32_t)*(const uint32_t*)((const uint8_t*)apActor + 0x134) >> 14) & 0xfU) - 5U) <= 3U)
    {
        NiPoint3 offsetVector;
        offsetVector.x = *(float*)((uint8_t*)fireNode + 0xa0) - *(const float*)((const uint8_t*)apActor + 0xd0);
        offsetVector.y = *(float*)((uint8_t*)fireNode + 0xa4) - *(const float*)((const uint8_t*)apActor + 0xd4);
        offsetVector.z = *(float*)((uint8_t*)fireNode + 0xa8) - *(const float*)((const uint8_t*)apActor + 0xd8);

        float heading = Actor_GetAimHeading(apActor);
        NiPoint3 headingVector;
        CombatUtilities_CalculateHeadingVector(heading, headingVector);

        float dot = headingVector * offsetVector;

        float limit = Actor_GetForwardLength(apActor);

        if (dot < limit)
        {
            arFireLocation = offsetVector;
        }
        else
        {
            dot = dot - limit;
            NiPoint3 corrected = offsetVector - headingVector * dot;
            arFireLocation.y = corrected.y;
            arFireLocation.z = corrected.z;
            (&arFireLocation.x)[0] = corrected.x;

            float aimLooking = Actor_GetAimLooking(apActor);
            arFireLocation.z = tanf(aimLooking) * dot + arFireLocation.z;
        }

        float aimHeading = ActorUtils_GetActorAimHeading(&arActorRotation, &arAimAngles);
        float headingDiff = heading - aimHeading;
        BSUtilities_RotateVector(&arFireLocation, headingDiff, 2);

        arFireLocation.x = arActorLocation.x + arFireLocation.x;
        arFireLocation.y = arActorLocation.y + arFireLocation.y;
        arFireLocation.z = arActorLocation.z + arFireLocation.z;
    }
    else
    {
        uint32_t equipIndex = *(const uint8_t*)((const uint8_t*)this + 0x30);
        uint64_t stanceStorage;
        void* stance = Actor_GetFullStance(apActor, &stanceStorage);
        CombatProjectileAimController_CalculateFireLocationOffset(apActor, equipIndex, stance, &arAimAngles, &arFireLocation);
        ActorUtils_ApplyActorRotation(&arActorRotation, &arFireLocation);

        arFireLocation.x = arActorLocation.x + arFireLocation.x;
        arFireLocation.y = arActorLocation.y + arFireLocation.y;
        arFireLocation.z = arActorLocation.z + arFireLocation.z;
    }
}
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
