#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "Setting.h"
extern "C" {
extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_Actor[64];
}
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Actor
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <math.h>

#include "NiPoint3A.h"
#include "Actor.h"

// The movement interface returns a float through its sixth virtual slot.
struct MovementQueries {
  void *otherQueries[5];
  float (*DoGetMovementSpeed)(const IMovementState *);
};

class TESRace {
public:
  char raceData[0x1a0];
  unsigned flags;
  char raceStats[8];
  int size;
  bool test(unsigned bit) const {
    return static_cast<unsigned char>(flags >> bit) & 1;
  }
};
class bhkCharacterController;
// The size enum travels as a 32-bit integer.
extern float AiFormulas_GetWaterKnockdownMult(int aeSize);
extern bool ActorState_DoGetMoveModeBits(ActorState const *self, unsigned short asBits);
extern bool Actor_IsJumping(Actor *self);
extern bool Actor_IsFalling(Actor *self);
namespace PowerArmor {
bool QActorInPowerArmor(const Actor &arActor);
}
extern void IMovementState_GetDirectionVector(IMovementState const *self,
                          class NiPoint3 &arRetVector, bool abHeadingOnly);
extern float IMovementState_GetMaxSpeed(IMovementState const *self);
extern class bhkCharacterController *AIProcess_GetCharController(AIProcess *self);
extern void bhkCharacterController_SetVelocityModifier(bhkCharacterController *self,
                          class NiPoint3A const &arVelocity, float afTime);
extern SettingT<GameSettingCollection> fWaterKnockdownVelocity;
extern "C" const float fHk2BSScaleSC_Actor;

// Actor::ApplyCurrent uses the actor as the receiver and takes delta time
// second. The shared Actor declaration lacks the method, so pass the receiver explicitly.
// src: PC_PDB_2019 0x140d9c5e0
bool ApplyCurrent(Actor &actor, float afDeltaTime, const hkVector4f &arLinVel,
                  const hkVector4f &) {
  float multiplier = AiFormulas_GetWaterKnockdownMult(actor.pRace ? actor.pRace->size : 1);
  float threshold = fWaterKnockdownVelocity.uValue.f;
  threshold *= multiplier;
  if (ActorState_DoGetMoveModeBits(&actor, 0x400) || Actor_IsJumping(&actor) ||
      Actor_IsFalling(&actor) ||
      arLinVel.lengthSquared<3>().getReal() > threshold * threshold) {
    if ((actor.pRace->test(8) || !actor.pRace->test(6) || actor.pRace->test(7)) &&
        !PowerArmor::QActorInPowerArmor(actor)) {
      NiPoint3A velocity;
      NiPoint3 water;
      float &currentX = water.x;
      currentX = arLinVel.getComponent(0).getReal() * fHk2BSScaleSC_Actor;
      water.y = arLinVel.getComponent(1).getReal() * fHk2BSScaleSC_Actor;
      water.z = arLinVel.getComponent(2).getReal() * fHk2BSScaleSC_Actor;
      if (arLinVel.lengthSquared<3>().getReal() <= threshold * threshold) {
        NiPoint3 &curVelocityVector = velocity;
        IMovementState_GetDirectionVector(&actor, curVelocityVector, true);
        const IMovementState *state = &actor;
        const MovementQueries *queries =
            *reinterpret_cast<const MovementQueries *const *>(state);
        float speed = queries->DoGetMovementSpeed(state);
        curVelocityVector *= speed;
        NiPoint3 total;
        total.x = currentX + curVelocityVector.x;
        total.y = water.y + curVelocityVector.y;
        total.z = water.z + curVelocityVector.z;
        float length = total.Length();
        if (length > 0) {
          float maxSpeed = IMovementState_GetMaxSpeed(&actor);
          if (length > maxSpeed) {
            float scale = maxSpeed / length;
            total.x *= scale;
            total.y *= scale;
            currentX = total.x - curVelocityVector.x;
            water.y = total.y - curVelocityVector.y;
          }
        }
      }
      velocity.x = currentX;
      velocity.y = water.y;
      velocity.z = water.z;
      bhkCharacterController_SetVelocityModifier(actor.pCurrentProcess ? AIProcess_GetCharController(actor.pCurrentProcess) : 0,
                    velocity, afDeltaTime);
      return true;
    }
  }
  return false;
}
