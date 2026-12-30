// Functions of shared/formulas/AiFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include <math.h>
#include "shared/DetectionFormulaData.h"
#include "Actor.h"
#include "enums/BSContainer.h"
#include "types/BGSEntryPoint.h"

// @f4 0x14065c080  shared/formulas/AiFormulas.cpp:806
extern "C" float BSRandom_Float(float, float);
extern "C" float real_41c00000;

extern "C" float AiFormulas_RandomHour(float a, float b)
{
    if (a > b) {
        b += real_41c00000;
    }
    float r = BSRandom_Float(a, b);
    float orig = r;
    float t = r - real_41c00000;
    if (t < 0.0f) {
        t = orig;
    }
    return t;
}

// @f4 0x14065c300  shared/formulas/AiFormulas.cpp:1094
namespace ns_AiFormulas_CalculateDetectionEventFormula {
extern "C" float powf(float, float);
extern SettingT<GameSettingCollection> fSneakPerceptionSkillMin;
extern SettingT<GameSettingCollection> fSneakPerceptionSkillMax;
extern SettingT<GameSettingCollection> fSneakAlertMod;
extern SettingT<GameSettingCollection> fSneakSleepMod;
extern SettingT<GameSettingCollection> fSneakCombatMod;
extern SettingT<GameSettingCollection> fSneakExteriorDistanceMult;
extern SettingT<GameSettingCollection> fDetectEventMaxDistanceMult;
extern SettingT<GameSettingCollection> fSneakMaxDistance;
extern SettingT<GameSettingCollection> fSneakDistanceAttenuationExponent;
extern SettingT<GameSettingCollection> fSneakSoundBaseValue;
extern SettingT<GameSettingCollection> fSneakActionMult;
extern SettingT<GameSettingCollection> fSneakSoundLosMult;
extern SettingT<GameSettingCollection> fSneakSoundsMult;
extern SettingT<GameSettingCollection> fSneakVisualBaseValue;
extern SettingT<GameSettingCollection> fSneakLightExteriorMult;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> fDetectionSneakLightMod;
extern SettingT<GameSettingCollection> fSneakSkillMult;
class AiFormulas {
public:
  static void CalculateDetectionEventFormula(DetectionFormulaData &arDetectionData);
};
inline float attenuation(float limit, float distance) {
  float factor = (limit - distance) / limit;
  return powf(factor > 0 ? factor : 0,
              fSneakDistanceAttenuationExponent.uValue.f);
}
inline float interpolate(float minimum, float maximum, float fraction) {
  return minimum + (maximum - minimum) * fraction;
}
// src: PC_PDB_2019 0x14065c300
void AiFormulas::CalculateDetectionEventFormula(DetectionFormulaData &arDetectionData) {
  DetectionFormulaData &detection = arDetectionData;
  detection.fBasePerception = interpolate(fSneakPerceptionSkillMin.uValue.f,
                                          fSneakPerceptionSkillMax.uValue.f,
                                          detection.fPerception * 0.1f);
  float alert = detection.bAlert ? fSneakAlertMod.uValue.f : 0;
  float sleep = detection.bSleeping ? fSneakSleepMod.uValue.f : 0;
  float combat = detection.bAlert && !detection.bCombatTarget
                     ? fSneakCombatMod.uValue.f
                     : 0;
  float perception = (1.0f + alert + sleep + combat) * detection.fBasePerception;
  float exterior = detection.bExterior ? fSneakExteriorDistanceMult.uValue.f : 1.0f;
  float range = detection.fSoundDetectionDistance * fDetectEventMaxDistanceMult.uValue.f;
  range = range < fSneakMaxDistance.uValue.f ? range : fSneakMaxDistance.uValue.f;
  float distance = attenuation(range * exterior, detection.fTargetDistance);
  float action = detection.iTargetActionSound * fSneakActionMult.uValue.f;
  detection.fSoundDetectionLevel = fSneakSoundBaseValue.uValue.f;
  if (detection.fDeafness < 100.0f) {
    float hearing = (100.0f - detection.fDeafness) / 100.0f;
    float los = detection.b360LOS ? 1.0f : fSneakSoundLosMult.uValue.f;
    float sound = los * distance * fSneakSoundsMult.uValue.f * action * hearing;
    detection.fSoundDetectionLevel += sound > 0 ? sound : 0;
  }
  detection.fVisualDetectionLevel = fSneakVisualBaseValue.uValue.f;
  if (detection.bLOS && !detection.bSleeping) {
    float lightMult = detection.bExterior ? fSneakLightExteriorMult.uValue.f
                                          : fSneakLightMult.uValue.f;
    float visibility = detection.fModifiedLightLevel * lightMult + fDetectionSneakLightMod.uValue.f;
    float vision = (100.0f - detection.fBlindness) / 100.0f;
    detection.fVisualDetectionLevel +=
        distance * perception * fSneakSkillMult.uValue.f +
        distance * visibility * vision;
  }
}
}   // namespace ns_AiFormulas_CalculateDetectionEventFormula

// @f4 0x14065c500  shared/formulas/AiFormulas.cpp:1134
namespace ns_AiFormulas_CalculateDetectionFormula {
extern "C" float powf(float, float);
extern SettingT<GameSettingCollection> fSneakAmbushTargetMod;
extern SettingT<GameSettingCollection> fSneakSkillMovementMult;
extern SettingT<GameSettingCollection> fSneakVisualMinDistanceMin;
extern SettingT<GameSettingCollection> fSneakVisualMinDistanceMax;
extern SettingT<GameSettingCollection> fSneakVisualMinAngle;
extern SettingT<GameSettingCollection> fSneakVisualMinValue;
extern SettingT<GameSettingCollection> fSneakAgilitySkillMin;
extern SettingT<GameSettingCollection> fSneakAgilitySkillMax;
extern SettingT<GameSettingCollection> fSneakVisualBaseValue;
extern SettingT<GameSettingCollection> fSneakSoundBaseValue;
extern SettingT<GameSettingCollection> fSneakEquippedWeightBase;
extern SettingT<GameSettingCollection> fSneakEquippedWeightMult;
extern SettingT<GameSettingCollection> fSneakSkillMult;
extern SettingT<GameSettingCollection> fSneakSoundLosMult;
extern SettingT<GameSettingCollection> fSneakRunningMult;
extern SettingT<GameSettingCollection> fSneakLightMult;
extern SettingT<GameSettingCollection> fSneakLightExteriorMult;
extern SettingT<GameSettingCollection> fSneakSoundsMult;
extern SettingT<GameSettingCollection> iLightLevelMax;
extern SettingT<GameSettingCollection> fSneakActionMult;
extern SettingT<GameSettingCollection> fDetectionSneakLightMod;
extern SettingT<GameSettingCollection> fSneakLightMoveMult;
extern SettingT<GameSettingCollection> fSneakLightRunMult;
extern SettingT<GameSettingCollection> fSneakSleepMod;
extern SettingT<GameSettingCollection> fSneakAlertMod;
extern SettingT<GameSettingCollection> fSneakPerceptionSkillMin;
extern SettingT<GameSettingCollection> fSneakPerceptionSkillMax;
extern SettingT<GameSettingCollection> fSneakDistanceAttenuationExponent;
extern SettingT<GameSettingCollection> fSneakStealthBoyMult;
extern SettingT<GameSettingCollection> fSneakSleepBonus;
extern SettingT<GameSettingCollection> fSneakLargeActorDistanceMult;
extern SettingT<GameSettingCollection> fSneakDetectionSizeSmall;
extern SettingT<GameSettingCollection> fSneakDetectionSizeNormal;
extern SettingT<GameSettingCollection> fSneakDetectionSizeLarge;
extern SettingT<GameSettingCollection> fSneakDetectionSizeVeryLarge;
extern SettingT<GameSettingCollection> fSneakCombatMod;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class BGSEntryPoint {
public:
  enum ENTRY_POINT : int;
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...) throw();
};
extern float DEG_1_AiFormulas;
class AiFormulas {
public:
  static void CalculateDetectionFormula(Actor &, Actor &,
                                        DetectionFormulaData &);
};
inline float attenuation(float limit, float distance) {
  float factor = (limit - distance) / limit;
  return powf(factor > 0 ? factor : 0,
              fSneakDistanceAttenuationExponent.uValue.f);
}
inline float interpolate(float minimum, float maximum, float fraction) {
  return minimum + (maximum - minimum) * fraction;
}
// src: PC_PDB_2019 0x14065c500
void AiFormulas::CalculateDetectionFormula(
    Actor &arActor, Actor &arTarget, DetectionFormulaData &arDetectionData) {
  DetectionFormulaData &detection = arDetectionData;
  detection.fBasePerception = interpolate(fSneakPerceptionSkillMin.uValue.f,
                                          fSneakPerceptionSkillMax.uValue.f,
                                          detection.fPerception * 0.1f);
  float alert = detection.bAlert ? fSneakAlertMod.uValue.f : 0;
  float sleep = detection.bSleeping ? fSneakSleepMod.uValue.f : 0;
  float combat = detection.bAlert && !detection.bCombatTarget
                     ? fSneakCombatMod.uValue.f
                     : 0;
  float ambush = detection.iAmbush ? fSneakAmbushTargetMod.uValue.f : 0;
  float perception =
      (1.0f + alert + sleep + combat + ambush) * detection.fBasePerception;
  float stealth =
      detection.bTargetSneaking
          ? (fSneakAgilitySkillMax.uValue.f - fSneakAgilitySkillMin.uValue.f) *
                    detection.fTargetAgility * 0.1f +
                (fSneakAgilitySkillMin.uValue.f + detection.fTargetSneakSkill)
          : 0;
  detection.fTargetBaseStealth = stealth;
  detection.fSoundDetectionLevel = fSneakSoundBaseValue.uValue.f;
  if (detection.fDeafness < 100.0f) {
    float los = detection.b360LOS || detection.iAmbush == 1
                    ? 1.0f
                    : fSneakSoundLosMult.uValue.f;
    float distance = attenuation(detection.fSoundDetectionDistance,
                                 detection.fTargetDistance) *
                     los;
    float movement;
    if (detection.bTargetMoving) {
      float running = detection.bTargetRunning ? fSneakRunningMult.uValue.f : 1;
      float noise = detection.fTargetMovementNoiseMult < 0
                        ? 0
                        : detection.fTargetMovementNoiseMult;
      movement = (fSneakEquippedWeightBase.uValue.f +
                  fSneakEquippedWeightMult.uValue.f *
                      detection.fTargetEquippedWeight) *
                 noise * running;
    } else
      movement = 0;
    float action = detection.iTargetActionSound * fSneakActionMult.uValue.f;
    float hearing = (100.0f - detection.fDeafness) / 100.0f;
    float detected = distance * perception;
    float sound = ((1.0f + detection.iAmbush) * detected - stealth) *
                      fSneakSkillMovementMult.uValue.f +
                  movement;
    sound = sound > 0 ? sound : 0;
    float sleeping = detection.bSleeping ? fSneakSleepBonus.uValue.f : 0;
    float audible = sound + action;
    audible *= distance * fSneakSoundsMult.uValue.f;
    audible *= sleeping + 1;
    audible *= hearing;
    detection.fSoundDetectionLevel += audible;
  }
  detection.fVisualDetectionLevel = fSneakVisualBaseValue.uValue.f;
  if (detection.bLOS && !detection.bSleeping) {
    float distance = attenuation(detection.fVisualDetectionDistance,
                                 detection.fTargetDistance);
    float ftargetMovementOffset =
        (detection.bTargetMoving ? fSneakLightMoveMult.uValue.f : 0) +
        (detection.bTargetRunning ? fSneakLightRunMult.uValue.f : 0);
    BGSObjectInstance actorInstance(&arActor, 0);
    BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(48),
                                    &arTarget, &actorInstance,
                                    &ftargetMovementOffset);
    float movement = 1.0f + ftargetMovementOffset;
    float lightMult = detection.bExterior ? fSneakLightExteriorMult.uValue.f
                                          : fSneakLightMult.uValue.f;
    float light = detection.fModifiedLightLevel;
    float visibility = light * lightMult + fDetectionSneakLightMod.uValue.f;
    float vision = (100.0f - detection.fBlindness) * 0.01f;
    float size = 1;
    switch (detection.iTargetRaceSize) {
    case 0:
      size = fSneakDetectionSizeSmall.uValue.f;
      break;
    case 1:
      size = fSneakDetectionSizeNormal.uValue.f;
      break;
    case 2:
      size = fSneakDetectionSizeLarge.uValue.f;
      break;
    case 3:
      size = fSneakDetectionSizeVeryLarge.uValue.f;
      break;
    }
    float sizeFactor = fSneakLargeActorDistanceMult.uValue.f * size;
    float invisible =
        detection.bTargetInvisible ? fSneakStealthBoyMult.uValue.f : 1;
    float sight =
        movement * distance * visibility * vision * invisible * sizeFactor;
    float maxLight = static_cast<float>(iLightLevelMax.uValue.i);
    float darkness = (maxLight - light) / maxLight;
    detection.fTargetStealth = (darkness > 0 ? darkness : 0) *
                               detection.fTargetBaseStealth *
                               fSneakSkillMult.uValue.f;
    detection.fVisualDetectionLevel +=
        (distance * perception * fSneakSkillMult.uValue.f -
         detection.fTargetStealth) +
        sight;
    if (!detection.bTargetInvisible &&
        detection.fVisualDetectionLevel < fSneakVisualMinValue.uValue.f &&
        detection.fTargetDistance > 0 &&
        detection.fTargetDistance < fSneakVisualMinDistanceMax.uValue.f &&
        detection.fTargetAngle <
            fSneakVisualMinAngle.uValue.f * DEG_1_AiFormulas) {
      float amount =
          (detection.fTargetDistance - fSneakVisualMinDistanceMax.uValue.f) /
          (fSneakVisualMinDistanceMin.uValue.f -
           fSneakVisualMinDistanceMax.uValue.f);
      float positive = amount > 0 ? amount : 0;
      float clamped = positive < 1 ? positive : 1;
      detection.fVisualDetectionLevel +=
          (fSneakVisualMinValue.uValue.f - detection.fVisualDetectionLevel) *
          clamped;
    }
  }
}
}   // namespace ns_AiFormulas_CalculateDetectionFormula

// @f4 0x14065ca10  shared/formulas/AiFormulas.cpp:1204
namespace ns_AiFormulas_CalculateDetectionRange {
extern float fSneakVisualBaseValue_uValue_str;
extern float real_3f800000;
extern float fSneakDistanceAttenuationExponent_uValue_str;
extern float real_ff7fffff;

struct DetectionFormulaData {
    uint32_t eLOSLocation;
    uint32_t fTimeStamp;
    uint32_t iAmbush;
    uint32_t iTargetRaceSize;
    uint32_t iTargetActionSound;
    uint32_t fLightLevel;
    uint32_t fModifiedLightLevel;
    float fVisualDetectionDistance;
    uint32_t fSoundDetectionDistance;
    uint32_t fPerception;
    uint32_t fBasePerception;
    uint32_t fBlindness;
    uint32_t fDeafness;
    float fTargetDistance;
    uint32_t fTargetAngle;
    uint32_t fTargetVerticalAngle;
    uint32_t fTargetAgility;
    uint32_t fTargetSneakSkill;
    uint32_t fTargetBaseStealth;
    uint32_t fTargetEquippedWeight;
    uint32_t fTargetMovementNoiseMult;
    float fTargetStealth;
    uint32_t fTargetVisibility;
    float fVisualDetectionLevel;
};

float AiFormulas_CalculateDetectionRange(const DetectionFormulaData& arDetectionData, float afDesiredDetectionLevel)
{
    float threshold = fSneakVisualBaseValue_uValue_str;
    float rangeEnd = arDetectionData.fVisualDetectionLevel;
    if (rangeEnd > threshold) {
        float rangeStart = arDetectionData.fTargetStealth;
        float adjusted = (afDesiredDetectionLevel - threshold) + rangeStart;
        if (adjusted > 0.0f) {
            float maxValue = arDetectionData.fVisualDetectionDistance;
            float ratio = adjusted / ((rangeEnd - threshold) + rangeStart);
            float exponent = real_3f800000 / fSneakDistanceAttenuationExponent_uValue_str;
            float scaled = (float)powf(ratio, exponent);
            float result = maxValue - (scaled * (maxValue - arDetectionData.fTargetDistance));
            if (result < maxValue) {
                return result;
            }
            return maxValue;
        }
        return arDetectionData.fVisualDetectionDistance;
    }
    return real_ff7fffff;
}
}   // namespace ns_AiFormulas_CalculateDetectionRange

// @f4 0x14065cac0  shared/formulas/AiFormulas.cpp:1232
namespace ns_AiFormulas_CalculateSoundDetectionRange {
extern float fSneakSoundBaseValue_uValue_str;
extern float real_3f800000;
extern float fSneakDistanceAttenuationExponent_uValue_str;
extern float real_ff7fffff;

extern "C" float powf(float x, float y);

struct DetectionFormulaData {
    uint8_t unk00[0x20];
    float fSoundDetectionDistance;
    uint8_t unk24[0x10];
    float fSoundDetectionLevel;
    uint8_t unk38[0x28];
    float fDeafness;
};

class AiFormulas {
public:
    static float CalculateSoundDetectionRange(DetectionFormulaData const& arDetectionData, float afDesiredDetectionLevel);
};

// src: PC_PDB_2019 0x14065cac0
float AiFormulas::CalculateSoundDetectionRange(DetectionFormulaData const& arDetectionData, float afDesiredDetectionLevel)
{
    float soundLevel = arDetectionData.fDeafness;
    float threshold = fSneakSoundBaseValue_uValue_str;

    if (soundLevel > threshold)
    {
        float desired = afDesiredDetectionLevel - threshold;

        if (desired > 0.0f)
        {
            float range = soundLevel - threshold;
            float exponent = real_3f800000 / fSneakDistanceAttenuationExponent_uValue_str;
            float base = arDetectionData.fSoundDetectionDistance;
            float ratio = desired / range;
            float factor = powf(ratio, exponent);
            float difference = base - arDetectionData.fSoundDetectionLevel;
            float result = base - factor * difference;

            if (result < base)
                return result;

            return base;
        }

        return arDetectionData.fSoundDetectionDistance;
    }

    return real_ff7fffff;
}
}   // namespace ns_AiFormulas_CalculateSoundDetectionRange

// @f4 0x14065d550  shared/formulas/AiFormulas.cpp:1334
// Maps an integer level to a 0..60 factor: scales and offsets it with three runtime settings, measures its
// distance from 100 in hundredths, and returns 60 - 40 * distance (0 when the distance is zero or the result is
// negative). Real name unknown.

extern float fAIEnergyLevelMult_uValue_str;   // scale
extern float fAIEnergyLevelBase_uValue_str;   // offset
extern float fAIIdleWaitTime_uValue_str;   // extra offset

float AiFormulas_ComputeTimeTillNextIdle(int level)
{
    float value = (float)level * fAIEnergyLevelMult_uValue_str + fAIEnergyLevelBase_uValue_str + fAIIdleWaitTime_uValue_str;
    float distance = fabsf((100.0f - value) * 0.01f);
    if (distance > 0.0f) {
        float result = 60.0f - distance * 40.0f;
        if (result >= 0.0f)
            return result;
    }
    return 0.0f;
}

// @f4 0x14065d800  shared/formulas/AiFormulas.cpp:1627
namespace ns_AiFormulas_CalcBleedoutHealth {
struct TESActorBase {
    uint8_t unk00[0x70];
    uint32_t actorData_iActorBaseFlags;
    uint8_t unk74[0xc];
    int16_t actorData_sBleedoutOverride;
};

struct TESClass {
    uint8_t unk00[0x6c];
    float data_fBleedoutDefault;
};

struct ActorValueOwner {
    virtual void unk00();
    virtual float GetActorValue();
    virtual float GetPermanentActorValue(void* arg);
};

extern float fBleedoutDefault_uValue_str;

void* BSTSingletonImplicit_ActorValue_QInstance(ActorValueOwner* object);

float AiFormulas_CalcBleedoutHealth(ActorValueOwner* apActor, TESActorBase* apActorBase, TESClass* apClass)
{
    if (apActorBase != 0 && (uint8_t)(apActorBase->actorData_iActorBaseFlags >> 0x12) & 1)
        return (float)apActorBase->actorData_sBleedoutOverride;

    float scale = fBleedoutDefault_uValue_str;
    if (apClass != 0 && apClass->data_fBleedoutDefault != 0.0f)
        scale = apClass->data_fBleedoutDefault;

    void* data = BSTSingletonImplicit_ActorValue_QInstance(apActor);
    float value = apActor->GetPermanentActorValue(*(void**)((uint8_t*)data + 0xd8));
    return value * scale;
}
}   // namespace ns_AiFormulas_CalcBleedoutHealth

// @f4 0x14065d970  shared/formulas/AiFormulas.cpp:1707
namespace ns_AiFormulas_DetermineStimpakTarget {
struct ActorValueInfo;

struct ActorValue
{
    uint8_t pad0[0xd8];
    ActorValueInfo* pHEALTH;
};

struct AVStore
{
    uint8_t pad0[0x438];
    void* data;
    uint8_t pad440[0x8];
    uint32_t size;

    ActorValueInfo** begin()
    {
        return size == 0 ? 0 : (ActorValueInfo**)data;
    }

    ActorValueInfo** end()
    {
        return size == 0 ? 0 : (ActorValueInfo**)data + size;
    }
};
float Actor_GetActorValuePercentage(...);

struct Functor
{
    void* actor;
    float* flow;
    ActorValueInfo** result;

    void operator()(ActorValueInfo* info) const
    {
        float value = Actor_GetActorValuePercentage(actor, info);
        if (value < *flow)
        {
            *flow = value;
            *result = info;
        }
    }
};

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" float Actor_GetActorValuePercentage(void*, ActorValueInfo*);
extern "C" float Actor_GetHealthPercentage(void*);
extern "C" void TESDataHandler_ForEachFormOfType_lambda_cebdbe90(void*, int, void*);

static inline void ForEachActorValue(Functor const& functor, int aeType)
{
    if (aeType == 5)
    {
        AVStore* av = (AVStore*)BSTSingletonImplicit_ActorValue_QInstance();
        for (ActorValueInfo* info : *av)
        {
            if (info != 0)
                functor(info);
        }
    }
    else
    {
        void* tmp[2];
        tmp[0] = &aeType;
        tmp[1] = (void*)&functor;
        TESDataHandler_ForEachFormOfType_lambda_cebdbe90(BSTSingletonSDMBase_pinstanceS_TESDataHandler, AVIF_ID, tmp);
    }
}

ActorValueInfo* AiFormulas_DetermineStimpakTarget(void* arTarget)
{
    ActorValueInfo* presult = ((ActorValue*)BSTSingletonImplicit_ActorValue_QInstance())->pHEALTH;
    float flowpct = Actor_GetHealthPercentage(arTarget);
    Functor functor = { arTarget, &flowpct, &presult };
    ForEachActorValue(functor, 5);
    return presult;
}
}   // namespace ns_AiFormulas_DetermineStimpakTarget

// @f4 0x14065dcc0  shared/formulas/AiFormulas.cpp:1795
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" void BGSEntryPoint_HandleEntryPoint(int a, void* b, void* c);
extern "C" float powf_2(float base, float exp);
extern "C" float fLethalRads_uValue_str;
extern "C" float fRadiationHealthMin_uValue_str;
extern "C" float fRadiationHealthCurve_uValue_str;

extern "C" float AiFormulas_AVDeriveRadHealthMax(void* self)
{
    void* mgr = BSTSingletonImplicit_ActorValue_QInstance();
    void** vtbl = *reinterpret_cast<void***>(self);
    float v7 = reinterpret_cast<float(*)(void*, void*)>(vtbl[2])(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 0xd8));

    mgr = BSTSingletonImplicit_ActorValue_QInstance();
    vtbl = *reinterpret_cast<void***>(self);
    float v = reinterpret_cast<float(*)(void*, void*)>(vtbl[1])(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 0x1d0));

    float local = v;
    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::MOD_RADS_FOR_RAD_HEALTH_MAX, reinterpret_cast<uint8_t*>(self) - 0x58, &local);

    float hundred = fLethalRads_uValue_str;
    float t = (hundred - local) / hundred;
    float scaled = fRadiationHealthMin_uValue_str * v7;
    float p = powf_2(t, fRadiationHealthCurve_uValue_str);
    float result = p * (v7 - scaled) + scaled;
    if (result < 0.0f) {
        result = 0.0f;
    }
    return result;
}

// @f4 0x14065e030  shared/formulas/AiFormulas.cpp:1712
namespace ns_AiFormulas_lambda_785c366e_operator_call {
extern "C" float Actor_GetActorValuePercentage(void* self);

struct AiFormulas_lambda_785c366e_operator_call_Struct {
    void* unk00;
    float* unk08;
    void** unk10;
};

extern "C" int AiFormulas_lambda_785c366e_operator_call(AiFormulas_lambda_785c366e_operator_call_Struct* self, void* arInfo)
{
    float result = Actor_GetActorValuePercentage(self->unk00);
    float* threshold = self->unk08;
    if (result < *threshold) {
        *threshold = result;
        void** slot = self->unk10;
        *slot = arInfo;
    }
    return BSContainer::Continue;
}
}   // namespace ns_AiFormulas_lambda_785c366e_operator_call

// @f4 0x14065e340  shared/ai/ActorValue.h:345
namespace ns_AiFormulas_lambda_cebdbe90_operator_call {
struct SearchOrigin;

// Candidate considered by the search.
struct Candidate
{
    uint8_t pad000[0x16c];
    uint32_t flags;  // 0x16c (bit 1: excluded)
    uint32_t type;   // 0x170

    bool IsExcluded() const { return (flags >> 1) & 1; }
};

float Actor_GetActorValuePercentage(SearchOrigin* origin, Candidate* candidate);

// Running closest-candidate result.
struct ClosestResult
{
    SearchOrigin* origin;  // 0x00
    float* bestDistance;   // 0x08
    Candidate** best;      // 0x10
};

// Visitor that keeps the closest candidate of the wanted type (10 accepts any type).
struct ClosestVisitor
{
    const uint32_t* wantedType;  // 0x00
    ClosestResult* result;       // 0x08

    uint32_t AiFormulas_lambda_cebdbe90_operator_call(Candidate* candidate);
};

// Considers one candidate; always continues the walk.
uint32_t ClosestVisitor::AiFormulas_lambda_cebdbe90_operator_call(Candidate* apForm)
{
    if (apForm)
    {
        uint32_t type = *wantedType;
        if ((type == 10 || apForm->type == type) && !apForm->IsExcluded())
        {
            ClosestResult* closest = result;
            float distance = Actor_GetActorValuePercentage(closest->origin, apForm);
            if (distance < *closest->bestDistance)
            {
                *closest->bestDistance = distance;
                *closest->best = apForm;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_AiFormulas_lambda_cebdbe90_operator_call

// @f4 0x14065e3b0  bscore/bstarrayalg.inl:49
struct FollowerEntry {
  void *follower;
  float distanceSquared, followDistance;
  float radius;
};

struct FollowerOrder {
  bool operator()(const FollowerEntry &value, const FollowerEntry &pivot) const {
    return value.followDistance == pivot.followDistance
               ? pivot.distanceSquared < value.distanceSquared
               : value.followDistance > pivot.followDistance;
  }
};

struct FollowerEntries {
  void *allocator;
  FollowerEntry *entries;
  FollowerEntry &operator[](unsigned index) const { return entries[index]; }
};

extern void BSTArrayInternal_SwapElements(void *left, void *right, void *temporary,
                          unsigned itemSize);

unsigned ArrayPartitionRecursive_FollowerDist(FollowerEntries &array, const FollowerOrder &order,
                       unsigned first, unsigned end) {
  unsigned left = first;
  const FollowerEntry &pivot = array[first];
  FollowerEntry temporary;
  unsigned last = end;
  while (left < last) {
    while (left < last && order(array[last], pivot))
      --last;
    while (left < last && !order(array[left], pivot))
      ++left;
    if (left < last)
      BSTArrayInternal_SwapElements(&array[left], &array[last], &temporary,
                    sizeof(temporary));
  }
  BSTArrayInternal_SwapElements(&array[first], &array[last], &temporary,
                sizeof(temporary));
  return last;
}

// @f4 0x14065e680  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_785c366e {
struct ActorValueInfo;

struct AVStore
{
    uint8_t pad0[0x438];
    void* m_data;
    uint8_t pad440[0x8];
    uint32_t m_count;

    ActorValueInfo** begin()
    {
        return m_count == 0 ? 0 : (ActorValueInfo**)m_data;
    }

    ActorValueInfo** end()
    {
        return m_count == 0 ? 0 : (ActorValueInfo**)m_data + m_count;
    }
};

struct GetMaxFunctor
{
    void* m_actor;
    float* m_max;
    ActorValueInfo** m_result;
};

struct LambdaTmp
{
    void* m0;
    void* m8;
};

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" void TESDataHandler_ForEachFormOfType_lambda_cebdbe90(void*, int, void*);
extern "C" float Actor_GetActorValuePercentage(void*, ActorValueInfo*);

void ActorValue_ForEachActorValue_lambda_785c366e(GetMaxFunctor* arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVStore* av = (AVStore*)BSTSingletonImplicit_ActorValue_QInstance();
        for (ActorValueInfo* info : *av)
        {
            if (info != 0)
            {
                float value = Actor_GetActorValuePercentage(arFunctor->m_actor, info);
                if (value < *arFunctor->m_max)
                {
                    *arFunctor->m_max = value;
                    *arFunctor->m_result = info;
                }
            }
        }
        return;
    }

    LambdaTmp tmp;
    tmp.m8 = arFunctor;
    tmp.m0 = (void*)&aeType;
    TESDataHandler_ForEachFormOfType_lambda_cebdbe90(BSTSingletonSDMBase_pinstanceS_TESDataHandler, AVIF_ID, &tmp);
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_785c366e
