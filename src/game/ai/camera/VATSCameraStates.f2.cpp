// Functions of game/ai/camera/VATSCameraStates in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_VATSCameraStates
#include "f4_common.h"
#include "Actor.h"
#include "hkPlanarPrelude.h"
#include "NiMatrix3.h"
#include "NiPointer.h"
#include "types/bhkNPCollisionObject.h"
#include "types/PlayerCamera.h"

// @f4 0x14083e560  game/ai/camera/VATSCameraStates.cpp:106
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_VATSCameraStates

extern bhkNPCollisionObject *AIProcess_GetPoseBound(const AIProcess *self);
extern bool bhkNPCollisionObject_GetAabb(const bhkNPCollisionObject *self, hkAabb &arAabbOut);
extern const __m128 xmm_3f0000003f0000003f0000003f000000;

struct ReferenceBoundsSlots {
  void *formAndReferenceMethods[147];
  // Both virtual queries return a point through the second argument.
  NiPoint3 *(*GetBoundMin)(const TESObjectREFR *, NiPoint3 *);
  NiPoint3 *(*GetBoundMax)(const TESObjectREFR *, NiPoint3 *);
};

static inline const ReferenceBoundsSlots &boundsMethods(const TESObjectREFR &ref) {
  return **reinterpret_cast<const ReferenceBoundsSlots *const *>(&ref);
}

static inline AIProcess *getProcess(const Actor &actor) { return actor.pCurrentProcess; }

namespace VATSCamera {
// src: PC_PDB_2019 0x14083fac0
// @f4-second-body 0x14083fac0
bool GetBoundValues(const TESObjectREFR &arRefr, NiPoint3 &arCenter, float &arMaxExtent) {
  const float unitsPerMeter = 69.99125f;
  const float margin = 30.0f;
  const Actor *actor = arRefr.cFormType == 0x41 ? static_cast<const Actor *>(&arRefr) : 0;
  AIProcess *process = actor ? getProcess(*actor) : 0;
  if (process) {
    bhkNPCollisionObject *poseBound = AIProcess_GetPoseBound(process);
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
  arCenter = NiPoint3A(
      _mm_mul_ps(_mm_add_ps(_mm_load_ps(&boundMin.x), _mm_load_ps(&boundMax.x)), xmm_3f0000003f0000003f0000003f000000));
  arCenter += arRefr.data.Location;
  __declspec(align(16)) NiPoint3A extents(
      _mm_sub_ps(_mm_load_ps(&boundMax.x), _mm_load_ps(&boundMin.x)));
  float maximum = extents.x > extents.y ? extents.x : extents.y;
  arMaxExtent = (maximum > extents.z ? maximum : extents.z) + margin;
  return true;
}
}

// Actor::IsOnMovingObject reads the actor and a minimum speed flag.
extern bool Actor_IsOnMovingObject(Actor const *self, bool aCheckMinimumSpeed);
extern Actor *pPlayer_2;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern unsigned BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight;
extern const float RAD_TO_DEG_VATSCameraStates, fDefaultFOV_uValue_str, fVATSTargetSelectMinFOVDegrees_uValue_str;
namespace MovementUtils {
float ComputePitchFromVector(const NiPoint3 &);
float ComputeHeadingFromVector(const NiPoint3 &);
}
namespace BSSpring {
template <class T> class SpringState {
public:
  T Position, Velocity;
  float fSpringConstant;
  void Simulate(float, const T &);
};
template <> inline void SpringState<float>::Simulate(float afTimeDeltaSec, const float &arTarget) {
  const float delta = Position - arTarget;
  const float omega = sqrtf(fSpringConstant);
  const float decay = expf(-(omega * afTimeDeltaSec));
  const float offset = (delta + (Velocity + omega * delta) * afTimeDeltaSec) * decay;
  Velocity = (Velocity - (Velocity * omega + fSpringConstant * delta) * afTimeDeltaSec) * decay;
  Position = arTarget + offset;
}
}

namespace VATSCamera {
struct StateOutput {
  NiMatrix3 Rotation;
  NiPoint3 Translation;
  float fFOV;
};
class ModFuncLookAtRefr {
public:
  struct Data {
    const NiPointer<TESObjectREFR> &spTarget;
    BSSpring::SpringState<NiPoint3> &rPositionSpring;
    BSSpring::SpringState<float> &rMaxExtentSpring;
    float fTimeDelta;
  };
  static void Execute(StateOutput &, Data &);
};

// src: PC_PDB_2019 0x14083e560
void ModFuncLookAtRefr::Execute(StateOutput &arOutput, Data &arInput) {
  float fmaxExtent;
  NiPoint3 targetPos;
  TESObjectREFR *target = arInput.spTarget;
  if (!target || !GetBoundValues(*target, targetPos, fmaxExtent))
    return;
  arInput.rMaxExtentSpring.Simulate(arInput.fTimeDelta, fmaxExtent);
  const float extent = arInput.rMaxExtentSpring.Position;
  arInput.rPositionSpring.Simulate(arInput.fTimeDelta, targetPos);
  const NiPoint3 &pos = arInput.rPositionSpring.Position;
  NiPoint3 targetDir;
  NiPoint3 direction = pos - arOutput.Translation;
  float distance =
      sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
  if (distance > 0.000001f) {
    const float k = 1.0f / distance;
    direction *= k;
    targetDir = direction;
  } else {
    targetDir = NiPoint3(0, 0, 0);
    distance = 0;
  }
  arOutput.Rotation.FromEulerAnglesZXY(MovementUtils::ComputeHeadingFromVector(targetDir),
                                       -MovementUtils::ComputePitchFromVector(targetDir), 0.0f);
  float fov = atanf(extent * 0.5f / distance) * RAD_TO_DEG_VATSCameraStates * 2.0f;
  const float aspect = float(BSGraphics_gState_uiBackBufferWidth) / float(BSGraphics_gState_uiBackBufferHeight);
  fov *= aspect > 1.0f ? aspect : 1.0f;
  if (fov > fDefaultFOV_uValue_str)
    fov = fDefaultFOV_uValue_str;
  else if (fov < fVATSTargetSelectMinFOVDegrees_uValue_str)
    fov = fVATSTargetSelectMinFOVDegrees_uValue_str;
  arOutput.fFOV = fov;
  if (Actor_IsOnMovingObject(pPlayer_2, false)) {
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->Get1stPersonCameraPosition(arOutput.Translation);
    NiPoint3 &position = arOutput.Translation;
    position += pPlayer_2->data.Location;
  }
}
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
