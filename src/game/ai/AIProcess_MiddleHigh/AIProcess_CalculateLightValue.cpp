#include "Setting.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "AITimeStamp.h"
#include "NiRefObject.h"
#include "Actor.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/BSLight.h"
#include "types/TESObjectCELL.h"
#include "types/BSShadowLight.h"
#include "types/DetectionManager.h"
#include "types/BSLightingShaderProperty.h"
#include "types/MiddleHighProcessData.h"
#include "types/MiddleLowProcessData.h"

class NiLight : public NiRefObject {};
struct REFR_LIGHT {
  NiPointer<NiLight> spLight;
  NiPointer<BSLight> spBSLight;
  float fWantDimmer;
};
// The location query dispatches through the primary actor table.
struct ActorMethods {
  void *methods[0x113];
  NiPoint3 *(*CalculateLOSLocation)(const Actor *, NiPoint3 *, int);
};
extern void Actor_InitLightingPropertyPtr(Actor *, NiAVObject *);
extern bool TESObjectREFR_GetLight(const TESObjectREFR *, REFR_LIGHT &);
extern NiAVObject *TESObjectREFR_Get3D(const TESObjectREFR *);
class AiFormulas {
public:
  static bool GetInDetectionExterior(Actor *);
};
extern Actor *TESObjectREFR_pPlayerRefr, *pPlayer_2;
extern Setting fLightRecalcTimerPlayer, fLightRecalcTimer, iLightLevelExteriorMod, iLightLevelInteriorMod;
extern float AITimer_fTimer;
class BSBitFieldHeapAllocator {
public:
  BSBitFieldHeapAllocator() : data(0) {}
  unsigned *data;
  void Allocate(unsigned);
};
template <class Alloc> class BSBitField : public Alloc {
public:
  union {
    unsigned *words;
    unsigned local;
  };
  unsigned size;
  explicit BSBitField(unsigned bits) : words(0), size((bits + 31) >> 5) {
    if (size > 1) {
      this->Allocate(size);
      words = this->data;
    }
    if (size > 1)
      memset(words, 0, sizeof(unsigned) * size);
    else
      local = 0;
  }
  ~BSBitField() {
    if (size > 1) {
      void *p = this->data;
      MemoryManager::Instance().Deallocate(p, false);
    }
  }
  void Set(unsigned bit) {
    unsigned word = bit >> 5, shift = bit & 31;
    if (word < size)
      (size == 1 ? local : words[word]) |= 1u << shift;
  }
};

class ShadowSceneNode {
public:
  char sceneData[0x180];
  unsigned short shadowLightCount;
  char otherLights[0x1f8 - 0x182];
  BSLight *pSunLight, *pCloudSunLight;
  BSShadowLight *pSunShadowLight;
  float GetLuminanceAtPoint(NiPoint3, int &, float &, float &, NiLight *,
                            const BSBitField<BSBitFieldHeapAllocator> *);
};
extern ShadowSceneNode *BSShaderManager_St;
extern BSShadowLight *ShadowSceneNode_GetShadowLight(const ShadowSceneNode *, unsigned);
extern DetectionManager *pDetectionManager;
struct LightingState {
  char state[0x98];
  float directionalScale;
};
extern LightingState *ImageSpaceManager_pInstance;
class AIProcess;
struct LightVisitor {
  float *value;
};
struct LightVisitArgs {
  LightVisitor *visitor;
};
// The visitor receives the address of the running total through the argument block.
extern void AIProcess_ForEachEquippedItem_lambda_813b97e1(const AIProcess *, unsigned char,
                          const LightVisitArgs &);
// The timestamp getter takes the process first and a return buffer second.
// The shared process layout omits this member and the light calculation.
class AIProcess {
public:
  MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  __forceinline float CalculateDynamicLightValue() const {
    float extra = 0.0f;
    LightVisitor visitor = {&extra};
    LightVisitArgs args = {&visitor};
    AIProcess_ForEachEquippedItem_lambda_813b97e1(this, 0x2b, args);
    return extra;
  }
  AITimeStamp GetLightLevelTimeStamp() const;
  void SetLightLevelTimeStamp(AITimeStamp);
  void SetActorLightLevel(float);
  static AITimeStamp CurrentTime() {
    AITimeStamp t = {AITimer_fTimer};
    return t;
  }
  void CalculateLightValue(Actor *, bool);
};
template <class T>
static inline T NiMax(T a, T b) {
  return a > b ? a : b;
}
template <class T>
static inline T NiMin(T a, T b) {
  return a < b ? a : b;
}
// src: PC_PDB_2019 0x140e76a60
void AIProcess::CalculateLightValue(Actor *apActor, bool abIgnoreTorch) {
  if (!pMiddleHigh)
    return;
  bool interior =
      apActor->pParentCell && (apActor->pParentCell->sCellFlags & 1);
  if (!pMiddleHigh->bCalcLight && !interior)
    return;
  float sceneLight = 0.0f;
  float interval = apActor == TESObjectREFR_pPlayerRefr ? fLightRecalcTimerPlayer.Float()
                                            : fLightRecalcTimer.Float();
  if (AITimer_fTimer - GetLightLevelTimeStamp().fTimeStamp > interval) {
    if (pMiddleHigh->pLightingProperty) {
      float fambientpoint = 0.0f, fdirpoint = 0.0f;
      NiLight *ignore = 0;
      if (abIgnoreTorch) {
        REFR_LIGHT lightData;
        if (TESObjectREFR_GetLight(apActor, lightData))
          ignore = lightData.spLight;
      }
      ShadowSceneNode *scene = BSShaderManager_St;
      if (!scene) {
        Actor_InitLightingPropertyPtr(apActor, TESObjectREFR_Get3D(apActor));
      } else {
        bool exterior = AiFormulas::GetInDetectionExterior(apActor);
        BSLight *sun = scene->pSunLight;
        int inumberlights = 0;
        NiPoint3 point;
        const ActorMethods *methods =
            *reinterpret_cast<const ActorMethods *const *>(apActor);
        methods->CalculateLOSLocation(apActor, &point, 3);
        float luminance;
        if (apActor == pPlayer_2) {
          BSBitField<BSBitFieldHeapAllocator> shadowLightMask(
              scene->shadowLightCount);
          for (unsigned i = 0; i < scene->shadowLightCount; ++i) {
            BSShadowLight *shadow = ShadowSceneNode_GetShadowLight(scene, i);
            if (pDetectionManager->CheckLightVisibility(shadow, apActor, point))
              shadowLightMask.Set(i);
          }
          luminance =
              scene->GetLuminanceAtPoint(point, inumberlights, fambientpoint,
                                         fdirpoint, ignore, &shadowLightMask);
          BSShadowLight *shadow = scene->pSunShadowLight;
          if (exterior && shadow &&
              !pDetectionManager->CheckLightVisibility(shadow, apActor, point))
            sun = 0;
        } else {
          luminance = BSShaderManager_St->GetLuminanceAtPoint(
              point, inumberlights, fambientpoint, fdirpoint, ignore, 0);
        }
        luminance += CalculateDynamicLightValue();
        float illumination =
            (interior || sun)
                ? fambientpoint + fdirpoint * ImageSpaceManager_pInstance->directionalScale
                : fambientpoint;
        float level = (illumination + luminance) * 100.0f;
        if (exterior) {
          float baseline = static_cast<float>(iLightLevelExteriorMod.uValue.i);
          sceneLight = NiMax(level - baseline, 0.0f);
        } else {
          float cap = static_cast<float>(iLightLevelInteriorMod.uValue.i);
          float baseline = NiMin(fambientpoint * 100.0f, cap);
          sceneLight = NiMax(level - baseline, 0.0f);
        }
      }
    }
    SetActorLightLevel(sceneLight);
    // Extend the lifetime of the timestamp through the by-value call.
    const AITimeStamp &now = CurrentTime();
    SetLightLevelTimeStamp(now);
    pMiddleHigh->bCalcLight = false;
  }
}
