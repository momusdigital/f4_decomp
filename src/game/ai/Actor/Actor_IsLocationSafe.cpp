#define NIPOINT3_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "Actor.h"
#include "AIProcess.h"
#include "hkPlanarPrelude.h"
#include "types/TESWaterForm.h"
#include "types/bhkNPCollisionObject.h"
#include "types/TESObjectCELL.h"
class CFilter {
public:
  unsigned uiFilter;
  CFilter(unsigned filter = 0) : uiFilter(filter) {}
};
class bhkCharacterController : public bhkNPCollisionObject {
public:
  struct CheckGoodType {
    bool bCheckDangerous, bCheckActors, bCheckGround, bCheckEnvironment, bUseHitToleranceCheck;
  };
  bool CheckGoodPos(const NiPoint3 &, const CheckGoodType &, bool);
};
class hknpBSWorld : public hkReferencedObject {};
class bhkPickData {
public:
  char npCastQuery[0x60];
  struct {
    hkVector4f m_position;
    char resultData[0x50];
  } npResult;
  hkRefPtr<const hknpBSWorld> spCastWorld;
  uint64_t CustomCollideLayers;
  class hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
  bhkPickData(CFilter, const NiPoint3 &, const NiPoint3 &);
};
class bhkWorld {
public:
  bool PickObject(bhkPickData &);
};
extern bhkWorld *TESObjectCELL_GetbhkWorld(const TESObjectCELL *self);
extern float Actor_GetHeight(const Actor *self);
extern bhkCharacterController *AIProcess_GetCharController(AIProcess *self);
static inline bhkCharacterController *GetController(Actor *actor) {
  return actor->pCurrentProcess ? AIProcess_GetCharController(actor->pCurrentProcess) : 0;
}
static inline CFilter CollisionFilter(Actor *actor) {
  bhkCharacterController *controller = GetController(actor);
  const CFilter &filter = controller ? controller->GetCollisionFilterInfo() : CFilter();
  return CFilter(filter.uiFilter);
}
extern const __m128 hkVector4fComparison_maskToComparison_4_Actor, hkVector4fComparison_maskToComparison_8_Actor, hkVector4fComparison_maskToComparison_16_Actor;
extern float fHk2BSScaleSC_Actor;
extern float fCheckPositionFallDistance_uValue_str;
extern const float real_42000000;
static inline float MaskedComponent(const __m128 &mask, __m128 v) {
  __m128 a = _mm_and_ps(mask, v);
  __m128 b = _mm_or_ps(_mm_shuffle_ps(a, a, 0x4e), a);
  return _mm_cvtss_f32(_mm_or_ps(_mm_shuffle_ps(b, b, 0xb1), b));
}

// The actor arrives first. The shared layout has no declaration for this method.
// src: PC_PDB_2019 0x140da2370
bool IsLocationSafe(Actor *self, NiPoint3 &aLocation) {
  NiPoint3 footPoint(aLocation.x, aLocation.y, aLocation.z);
  NiPoint3 from, to;
  from.x = footPoint.x;
  from.y = footPoint.y;
  to.x = footPoint.x;
  to.y = footPoint.y;
  struct CastHeights {
    float top, bottom;
  } heights = {footPoint.z, footPoint.z};
  float height = Actor_GetHeight(self) * 0.25f;
  heights.top += height < real_42000000 ? height : real_42000000;
  heights.bottom -= fCheckPositionFallDistance_uValue_str;
  from.z = heights.top;
  to.z = heights.bottom;
  bhkPickData positionFinder(CollisionFilter(self), from, to);
  TESObjectCELL *cell = self->pParentCell;
  if (cell && !TESObjectCELL_GetbhkWorld(cell)->PickObject(positionFinder))
    return false;

  footPoint.x =
      MaskedComponent(hkVector4fComparison_maskToComparison_4_Actor, positionFinder.npResult.m_position.m_quad) * fHk2BSScaleSC_Actor;
  footPoint.y =
      MaskedComponent(hkVector4fComparison_maskToComparison_8_Actor, positionFinder.npResult.m_position.m_quad) * fHk2BSScaleSC_Actor;
  footPoint.z =
      MaskedComponent(hkVector4fComparison_maskToComparison_16_Actor, positionFinder.npResult.m_position.m_quad) * fHk2BSScaleSC_Actor;
  TESWaterForm *water = cell ? cell->GetWaterType() : 0;
  if (water && water->GetDangerous()) {
    float waterHeight = 0.0f;
    cell->GetWaterHeight(footPoint, waterHeight, 0);
    if (waterHeight > footPoint.z) {
      float actorHeight = Actor_GetHeight(self);
      if (actorHeight != 0 && (waterHeight - footPoint.z) / actorHeight >= 0.01f)
        return false;
    }
  }
  bhkCharacterController *controller = GetController(self);
  if (controller) {
    bhkCharacterController::CheckGoodType checks = {true, true, true, true, false};
    return controller->CheckGoodPos(footPoint, checks, false);
  }
  return true;
}
