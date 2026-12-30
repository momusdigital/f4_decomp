#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "f4_common.h"
#include <xmmintrin.h>

#include "Actor.h"
#include "NiTransform.h"
#include "shared/CFilter.h"
#include "types/TESModel.h"
#include "types/EffectItem.h"
#include "types/MagicCaster.h"

// The primary table calls Get3D at slot 140, beyond the declared form virtuals.
struct ReferenceDispatch {
  void *beforeGet3D[140];
  NiAVObject *(*Get3D)(const TESObjectREFR *);
};
static inline NiAVObject *Get3D(const Actor &actor) {
  return (*reinterpret_cast<const ReferenceDispatch *const *>(&actor))
      ->Get3D(&actor);
}
class PlayerCharacter : public Actor {
public:
  char playerState[0xdfe - sizeof(Actor)];
  bool bAiControlledFromPos : 1;
  bool bAiControlledPackage : 1;
  bool bReturnToLastKnownGoodPosition : 1;
  bool bBeingChased : 1;
  bool bIs3rdPersonModelShown : 1;
};
class BGSExplosion;
class BGSImpactData : public TESForm, public TESModel {
public:
  struct IMPACT_DATA_DATA {
    float fEffectDuration;
    char placement[0x14];
  } Data;
  void *pDecalTextureSet, *pDecalTextureSet2, *pSound1, *pSound2;
  BGSExplosion *pExplosion;
  float GetMaxFootstepParticleDist() const;
};
class MagicItem;
struct SpawnExplosionData {
  BGSExplosion *pExplosionBase;
  TESObjectCELL *pCell;
  TESObjectREFR *pOwnerRef;
  TESObjectREFR *pExplodedRef;
  TESObjectREFR *pSpawnRef;
  MagicItem *pSpell;
  EffectItem *pEffect;
  MagicCaster *pCaster;
  NiPoint3 Origin;
  NiMatrix3 Rotation;
  float fScale;
  SpawnExplosionData()
      : pExplosionBase(0), pCell(0), pOwnerRef(0), pExplodedRef(0),
        pSpawnRef(0), pSpell(0), pEffect(0), pCaster(0), fScale(1.0f) {}
};
namespace BGSBodyPartDefs {
enum LIMB_ENUM { LeftFoot = 23, RightFoot = 24 };
}
class bhkPickData {
public:
  char queryAndHitPosition[0x70];
  __m128 normal;
  char hitBodyAndCollector[0x60];
  bhkPickData(CFilter, const NiPoint3 &, const NiPoint3 &, float);
  ~bhkPickData();
  bool HasHit() const;
};
class BGSImpactManager {
  void DoFootstepFX(const BGSImpactData &, Actor &, const char *);
};
extern __declspec(thread) unsigned etMemContextS;
extern PlayerCharacter *pPlayer_2;
extern Actor *TESObjectREFR_pPlayerRefr;
extern const __m128 hkVector4fComparison_maskToComparison_4_BGSImpactManager, hkVector4fComparison_maskToComparison_8_BGSImpactManager, hkVector4fComparison_maskToComparison_16_BGSImpactManager;
extern const NiMatrix3 NiMatrix3_IDENTITY;
class bhkWorld {
public:
  bool PickObject(bhkPickData &arPickData);
};
class TESObjectCELL {
public:
  bhkWorld *GetHavokWorld();
};
class Explosion {
public:
  static Explosion *SpawnExplosion(SpawnExplosionData &arData);
};
class BSUtilities {
public:
  static void GetRotationZToVectorTranspose(const NiPoint3A &apVector,
                                            NiMatrix3 &arResult);
};
class BSTempEffectParticle {
public:
  static BSTempEffectParticle *
  Spawn(TESObjectCELL *apCell, float afLifetime, const char *apParticleFilename,
        const NiMatrix3 &aRotation, const NiPoint3 &aPosition, float afScale,
        unsigned auiFlags, NiAVObject *apFollowObject);
};
namespace ActorUtils {
NiAVObject *GetBodyPart3D(const Actor &arActor,
                          const BGSBodyPartDefs::LIMB_ENUM &arePart,
                          bool abCheckFirst, bool abTarget);
}
extern const char *BSstristr(const char *apString1, const char *apString2);
// Both calls pass the object first. The shared declarations omit these members.
extern const NiPoint3 &Actor_GetLocationOnActor(const Actor *self);
extern float TESObjectREFR_GetDistanceSqFromPoint(const TESObjectREFR *self, const NiPoint3 &aPt);

static inline float normalComponent(__m128 normal, __m128 mask) {
  __m128 component = _mm_and_ps(mask, normal);
  component = _mm_or_ps(_mm_shuffle_ps(component, component, 0x4e), component);
  return _mm_cvtss_f32(
      _mm_or_ps(_mm_shuffle_ps(component, component, 0xb1), component));
}

static inline bool withinParticleDistance(const BGSImpactData &impact,
                                          const Actor &actor) {
  float distance = impact.GetMaxFootstepParticleDist();
  return !(TESObjectREFR_GetDistanceSqFromPoint(pPlayer_2, Actor_GetLocationOnActor(&actor)) >
           distance * distance);
}

struct MemoryContext {
  unsigned saved;
  explicit MemoryContext(unsigned id) : saved(etMemContextS) {
    etMemContextS = id;
  }
  ~MemoryContext() { etMemContextS = saved; }
};
// src: PC_PDB_2019 0x140d1b560
void BGSImpactManager::DoFootstepFX(const BGSImpactData &arImpactData,
                                    Actor &arStepper, const char *apFootTag) {
  MemoryContext context(0x5c);
  TESObjectCELL *cell = arStepper.pParentCell;
  const char *model = arImpactData.GetModel();
  bool visible =
      &arStepper != TESObjectREFR_pPlayerRefr || pPlayer_2->bIs3rdPersonModelShown;
  bool inRange = model && *model && visible &&
                 withinParticleDistance(arImpactData, arStepper);
  if ((arImpactData.pExplosion || inRange) && apFootTag && *apFootTag && cell) {
    bhkWorld *world = cell->GetHavokWorld();
    NiAVObject *foot;
    if (BSstristr(apFootTag, "left")) {
      BGSBodyPartDefs::LIMB_ENUM limb = BGSBodyPartDefs::LeftFoot;
      foot = ActorUtils::GetBodyPart3D(arStepper, limb, false, false);
    } else if (BSstristr(apFootTag, "right")) {
      BGSBodyPartDefs::LIMB_ENUM limb = BGSBodyPartDefs::RightFoot;
      foot = ActorUtils::GetBodyPart3D(arStepper, limb, false, false);
    } else {
      foot = Get3D(arStepper);
    }
    if (foot && world) {
      NiPoint3 projDir(0, 0, -1);
      const NiPoint4::NiPoint4Struct &axis =
          foot->m_kWorld.m_Rotate.m_pEntry[2].v;
      NiPoint3 position = foot->m_kWorld.m_Translate;
      position += NiPoint3(axis.x, axis.y, axis.z) * 5.0f;

      CFilter filter = {6};
      bhkPickData pd(filter, position - projDir * 15.0f, projDir, 128.0f);
      if (world->PickObject(pd) && pd.HasHit()) {
        float nx = normalComponent(pd.normal, hkVector4fComparison_maskToComparison_4_BGSImpactManager);
        float ny = normalComponent(pd.normal, hkVector4fComparison_maskToComparison_8_BGSImpactManager);
        float nz = normalComponent(pd.normal, hkVector4fComparison_maskToComparison_16_BGSImpactManager);
        if (arImpactData.pExplosion) {
          SpawnExplosionData data;
          // Q14: The identity rows alternate with the other initialization
          // stores.
          data.pExplosionBase = arImpactData.pExplosion;
          data.pOwnerRef = &arStepper;
          _mm_store_ps(data.Rotation.m_pEntry[0].m_pt,
                       _mm_load_ps(NiMatrix3_IDENTITY.m_pEntry[0].m_pt));
          data.pCell = cell;
          data.pSpawnRef = &arStepper;
          _mm_store_ps(data.Rotation.m_pEntry[1].m_pt,
                       _mm_load_ps(NiMatrix3_IDENTITY.m_pEntry[1].m_pt));
          data.Origin = position;
          _mm_store_ps(data.Rotation.m_pEntry[2].m_pt,
                       _mm_load_ps(NiMatrix3_IDENTITY.m_pEntry[2].m_pt));
          Explosion::SpawnExplosion(data);
        }
        if (visible) {
          NiPoint3A normal;
          normal.x = nx;
          normal.y = ny;
          normal.z = nz;
          NiMatrix3 particleRot;
          BSUtilities::GetRotationZToVectorTranspose(normal, particleRot);
          BSTempEffectParticle::Spawn(cell, arImpactData.Data.fEffectDuration,
                                      model, particleRot,
                                      foot->m_kWorld.m_Translate, 1, 7, 0);
        }
      }
    }
  }
}
