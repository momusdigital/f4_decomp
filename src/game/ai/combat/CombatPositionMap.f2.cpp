// Functions of game/ai/combat/CombatPositionMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/CombatState.h"
#include "TESObjectREFR.h"
#include "types/CombatInventory.h"

// @f4 0x1408c1a50  game/ai/combat/CombatPositionMap.cpp:489
namespace ns_CombatPositionMap_CreateLOF {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
inline float ClampRadius(float r) { return r > 0.0001f ? r : 0.0001f; }
struct Segment {
  NiPoint3 start, direction;
  float lengthSquared;
  Segment &operator=(const Segment &s) {
    start = s.start;
    direction = s.direction;
    lengthSquared = s.lengthSquared;
    return *this;
  }
  Segment(const NiPoint3 &from, const NiPoint3 &to) {
    start = from;
    direction = to - from;
    lengthSquared = direction.LengthSquared();
  }
};
class Capsule {
public:
  ShapeData shape;
  Segment axis;
  float radius;
  Capsule(const NiPoint3 &from, const NiPoint3 &to, float r)
      : axis(from, to), radius(r) {}
};
} // namespace CombatMathUtilities

class CombatController {
public:
  char controllerState[0x48];
  CombatState *state;
  CombatInventory *ranges;
};
class ActorState;
struct ActorStateMethods {
  void *stateMethods[16];
  float (*height)(const ActorState *);
};
class ActorState {
public:
  ActorStateMethods *methods;
  unsigned movement;
  unsigned weaponFlags : 1;
  unsigned weaponState : 3;
};
class Actor {
public:
  char referenceData[0x128];
  ActorState actorState;
  char actorData[0x328 - 0x138];
  CombatController *combatController;
};
class CameraAim {
public:
  char cameraData[0x720];
  NiPoint3 target;
};
extern float fCombatPositionLOFMinimumRange_uValue_str;
extern Actor *TESObjectREFR_pPlayerRefr;
extern CameraAim *pPlayer_2;
extern NiPoint3 NiPoint3_ZERO;
extern float CombatUtilities_CalculateAttackRange(Actor *, TESObjectREFR *);
extern bool CombatController_IsFighting(const CombatController *);
extern bool CombatState_GetTargetLastVisibleLocation(const CombatState *, NiPoint3 &);
extern float Actor_GetWidth(const Actor *);
class CombatPositionMap {
protected:
  bool CreateLOF(Actor *, const NiPoint3 &,
                 CombatMathUtilities::Capsule &) const;
};
// src: PC_PDB_2019 0x1408c1a50
bool CombatPositionMap::CreateLOF(Actor *apActor, const NiPoint3 &arLocation,
                                  CombatMathUtilities::Capsule &arLOF) const {
  float range;
  if (apActor == TESObjectREFR_pPlayerRefr)
    range = CombatUtilities_CalculateAttackRange(apActor, 0);
  else if (apActor->combatController &&
           CombatController_IsFighting(apActor->combatController)) {
    CombatInventory *ranges = apActor->combatController->ranges;
    range = ranges->fMaxRange - ranges->fActorExtents;
  } else
    range = 0;
  if (range < fCombatPositionLOFMinimumRange_uValue_str)
    return false;
  NiPoint3 lofLocation;
  lofLocation = NiPoint3_ZERO;
  if (apActor == TESObjectREFR_pPlayerRefr &&
      static_cast<int>(apActor->actorState.weaponState) >= 3)
    lofLocation = pPlayer_2->target;
  else if (!apActor->combatController ||
           !CombatState_GetTargetLastVisibleLocation(apActor->combatController->state, lofLocation))
    return false;
  NiPoint3 from;
  from = arLocation;
  from.z += apActor->actorState.methods->height(&apActor->actorState);
  arLOF = CombatMathUtilities::Capsule(from, lofLocation,
                                       Actor_GetWidth(apActor) * 0.5f);
  return true;
}
}   // namespace ns_CombatPositionMap_CreateLOF
