// Functions of game/interface/menus/StatsMenuUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "ActorValue.h"
#include <intrin.h>
#include "enums/EffectArchetypes.h"

// @f4 0x140bc4c60  game/interface/menus/StatsMenuUtils.cpp:91
class TESForm {};
class MagicItem : public TESForm {};
class ActorValueInfo;
class EffectSetting {
public:
  char formData[112];
  unsigned iFlags;
  char effectData[84];
  float fTaperDuration;
  unsigned deliveryData, eArchetype;
  ActorValueInfo* pPrimaryAV;
  bool Flag(unsigned n) const { return ((iFlags >> n) & 1) != 0; }
};
class EffectItem {
public:
  char effectData[16];
  EffectSetting *pEffectSetting;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *held = instanceData;
    if (held && !_InterlockedDecrement(&held->refCount))
      delete held;
  }
};
class MagicTarget {
public:
  struct Methods {
    void *prior[8];
    float (*GetEffectMultiplier)(MagicTarget *, MagicItem *, EffectItem *,
                                 void *);
  } *methods;
};
class Actor : public TESForm {
public:
  char referenceState[272];
  MagicTarget magicTarget;
};
class PlayerCharacter : public Actor {};
extern PlayerCharacter *pPlayer_2;
extern float EffectItem_GetMagnitude(const EffectItem *);
extern int EffectItem_GetDuration(const EffectItem *);
extern bool BGSEntryPoint_HandleEntryPoint(int, Actor *, ...);
extern bool EffectItem_IsHostile(EffectItem *);
extern int PlayerCharacter_GetDifficultyLevel(const PlayerCharacter *);
extern void GamePlayFormulas_GetDifficultyEffectMultipliers(int, bool, float &, float &);
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
enum EffectEntryPoint {
  ModifyMagnitude = 29,
  ModifyDuration = 30,
  ModifySpellMagnitude = 41,
  ModifySpellDuration = 42
};
namespace nsStatsMenuUtils {
// src: PC_PDB_2019 0x140bc4c60
void GetEffectDisplayInfo(MagicItem *apEffectSource, EffectItem *apEffectInfo,
                          float &arMagnitude, float &arDuration) {
  if (apEffectSource && apEffectInfo) {
    arMagnitude = EffectItem_GetMagnitude(apEffectInfo);
    BGSObjectInstance spellInstance(apEffectSource, 0),
        targetInstance(pPlayer_2, 0);
    EffectSetting *setting = apEffectInfo->pEffectSetting;
    float taper = !(setting->iFlags & 0x600) ? setting->fTaperDuration : 0.0f;
    arDuration = EffectItem_GetDuration(apEffectInfo) + taper;
    MagicTarget *target = &pPlayer_2->magicTarget;
    float factor = target->methods->GetEffectMultiplier(target, apEffectSource,
                                                        apEffectInfo, 0);
    bool noDuration = arDuration == 0 || apEffectInfo->pEffectSetting->Flag(9);
    if (!noDuration) {
      BGSEntryPoint_HandleEntryPoint(ModifyDuration, pPlayer_2, &spellInstance,
                    &targetInstance, &arDuration);
      BGSEntryPoint_HandleEntryPoint(ModifySpellDuration, pPlayer_2, &spellInstance,
                    &arDuration);
    }
    BGSEntryPoint_HandleEntryPoint(ModifyMagnitude, pPlayer_2, &spellInstance,
                  &targetInstance, &arMagnitude);
    BGSEntryPoint_HandleEntryPoint(ModifySpellMagnitude, pPlayer_2, &spellInstance,
                  &arMagnitude);
    if (apEffectInfo->pEffectSetting->Flag(19) ||
        apEffectInfo->pEffectSetting->Flag(20)) {
      float magnitudeMult = 1.0f, durationMult = 1.0f;
      PlayerCharacter *player = pPlayer_2;
      GamePlayFormulas_GetDifficultyEffectMultipliers(PlayerCharacter_GetDifficultyLevel(player), EffectItem_IsHostile(apEffectInfo),
                    magnitudeMult, durationMult);
      if (apEffectInfo->pEffectSetting->Flag(19))
        arMagnitude *= magnitudeMult;
      if (apEffectInfo->pEffectSetting->Flag(20))
        arDuration *= durationMult;
    }
    arMagnitude *= factor;
    arDuration *= factor;
    if (apEffectInfo->pEffectSetting->eArchetype == EffectArchetypes::STIMPAK)
      arMagnitude = noDuration ? arMagnitude : arMagnitude * arDuration;
    if (apEffectInfo->pEffectSetting->Flag(2))
      arMagnitude = -arMagnitude;
    void *primary = apEffectInfo->pEffectSetting->pPrimaryAV;
    if (BSTSingletonImplicit_ActorValue_QInstance().pRADS == primary)
      arMagnitude = -arMagnitude;
  }
}
} // namespace nsStatsMenuUtils
