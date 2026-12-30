// Functions of shared/formulas/GamePlayFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "shared/HandleManager.h"
#include "BSTSingletonImplicit.h"
#include "types/BGSKeyword.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x1406649f0  shared/formulas/GamePlayFormulas.cpp:1675
class ActorValueInfo;
class TBO_InstanceData;




struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}



class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& actorValue) const;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {};

class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
    NiPointer() : ptr(0) {}
    T* get() const { return ptr; }

private:
    T* ptr;
};

template <class T> class RetainedRef {
public:
    explicit RetainedRef(T* ptr) : ptr(ptr) {}
    ~RetainedRef() {
        if (ptr) {
            ptr->DecRefCount();
        }
    }

    T* const ptr;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Storage = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Storage {};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};


class ActorValue {
public:
    ActorValueInfo* precedingValues[17];
    ActorValueInfo* barterActorValue;
};

class AiFormulas {
public:
    static float GetBarterValue(float value, float actorValue, bool selling, TESObjectREFR* merchant);
};

extern Setting* ExtraHealth_HealthPrefixData;
extern Setting* ExtraHealth_HealthPrefixData_5_pHealthGS;
extern TESObjectREFR* pPlayer_2;
extern BSPointerHandle<Actor> nsCalculateItemValue_hBarterRef;
extern bool nsCalculateItemValue_bSellingItem;

namespace GamePlayFormulas {
// src: PC_PDB_2019 0x1406649f0
float CalculateItemValue(float value, float valueModifier) {
    float minimum;
    float spread;
    if (ExtraHealth_HealthPrefixData && ExtraHealth_HealthPrefixData_5_pHealthGS) {
        minimum = ExtraHealth_HealthPrefixData->uValue.f;
        spread = ExtraHealth_HealthPrefixData_5_pHealthGS->uValue.f - minimum;
    } else {
        minimum = 1.0f;
        spread = 0.0f;
    }
    const float maximum = spread + minimum;

    NiPointer<Actor> resolved;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(nsCalculateItemValue_hBarterRef, resolved);
    const RetainedRef<Actor> merchant(resolved.get());
    if (merchant.ptr) {
        TESObjectREFR* player = pPlayer_2;
        const ActorValueInfo& actorValue = *BSTSingletonImplicit<ActorValue>::QInstance().barterActorValue;
        const float playerValue = player->GetActorValue(actorValue);
        value = AiFormulas::GetBarterValue(value, playerValue, nsCalculateItemValue_bSellingItem, merchant.ptr);
    }
    if (maximum > 1.0f) {
        value *= (valueModifier - 1.0f) / (maximum - 1.0f) + 1.0f;
    }
    return value;
}
}

// @f4 0x142a29920  shared/formulas/GamePlayFormulas.cpp:552
namespace ns_init_fAPRestoredOnPowerArmorExit {
// src: PC_PDB_2019 0x142a29920: fAPRestoredOnPowerArmorExit. One definition, two functions: its dynamic initializer 0x142a29920 and its atexit
// destructor 0x142b9e270.
SettingT<GameSettingCollection> fAPRestoredOnPowerArmorExit("fAPRestoredOnPowerArmorExit", 30.0f);
}   // namespace ns_init_fAPRestoredOnPowerArmorExit

// @f4 0x142a29990  shared/formulas/GamePlayFormulas.cpp:407
namespace ns_init_fActorAnimZAdjust {
// src: PC_PDB_2019 0x142a29990: fActorAnimZAdjust. One definition, two functions: its dynamic initializer 0x142a29990 and its atexit
// destructor 0x142b9e2b0.
SettingT<GameSettingCollection> fActorAnimZAdjust("fActorAnimZAdjust", 1.8f);
}   // namespace ns_init_fActorAnimZAdjust

// @f4 0x142a29a00  shared/formulas/GamePlayFormulas.cpp:46
namespace ns_init_fActorArmorDesirabilityDamageMult {
// src: PC_PDB_2019 0x142a29a00: fActorArmorDesirabilityDamageMult. One definition, two functions: its dynamic initializer 0x142a29a00 and its atexit
// destructor 0x142b9e2f0.
SettingT<GameSettingCollection> fActorArmorDesirabilityDamageMult("fActorArmorDesirabilityDamageMult", 0.5f);
}   // namespace ns_init_fActorArmorDesirabilityDamageMult

// @f4 0x142a29ae0  shared/formulas/GamePlayFormulas.cpp:97
namespace ns_init_fActorLeaveWaterBreathTimer {
// src: PC_PDB_2019 0x142a29ae0: fActorLeaveWaterBreathTimer. One definition, two functions: its dynamic initializer 0x142a29ae0 and its atexit
// destructor 0x142b9e370.
SettingT<GameSettingCollection> fActorLeaveWaterBreathTimer("fActorLeaveWaterBreathTimer", 4.0f);
}   // namespace ns_init_fActorLeaveWaterBreathTimer

// @f4 0x142a29bc0  shared/formulas/GamePlayFormulas.cpp:94
namespace ns_init_fActorStrengthEncumbranceMult {
// src: PC_PDB_2019 0x142a29bc0: fActorStrengthEncumbranceMult. One definition, two functions: its dynamic initializer 0x142a29bc0 and its atexit
// destructor 0x142b9e3f0.
SettingT<GameSettingCollection> fActorStrengthEncumbranceMult("fActorStrengthEncumbranceMult", 5.0f);
}   // namespace ns_init_fActorStrengthEncumbranceMult

// @f4 0x142a29ca0  shared/formulas/GamePlayFormulas.cpp:95
namespace ns_init_fActorSwimBreathTime {
// src: PC_PDB_2019 0x142a29ca0: fActorSwimBreathTime. One definition, two functions: its dynamic initializer 0x142a29ca0 and its atexit
// destructor 0x142b9e470.
SettingT<GameSettingCollection> fActorSwimBreathTime("fActorSwimBreathTime", 35.0f);
}   // namespace ns_init_fActorSwimBreathTime

// @f4 0x142a29df0  shared/formulas/GamePlayFormulas.cpp:1592
namespace ns_init_fAlchemyIngredientInitMult {
// src: PC_PDB_2019 0x142a29df0: fAlchemyIngredientInitMult. One definition, two functions: its dynamic initializer 0x142a29df0 and its atexit
// destructor 0x142b9e530.
SettingT<GameSettingCollection> fAlchemyIngredientInitMult("fAlchemyIngredientInitMult", 4.0f);
}   // namespace ns_init_fAlchemyIngredientInitMult

// @f4 0x142a29ed0  shared/formulas/GamePlayFormulas.cpp:41
namespace ns_init_fArmorWeightLightMaxMod {
// src: PC_PDB_2019 0x142a29ed0: fArmorWeightLightMaxMod. One definition, two functions: its dynamic initializer 0x142a29ed0 and its atexit
// destructor 0x142b9e5b0.
SettingT<GameSettingCollection> fArmorWeightLightMaxMod("fArmorWeightLightMaxMod", 0.6f);
}   // namespace ns_init_fArmorWeightLightMaxMod

// @f4 0x142a29f60  shared/formulas/GamePlayFormulas.cpp:36
namespace ns_init_fBSUnitsPerFoot {
// src: PC_PDB_2019 0x142a29f60: fBSUnitsPerFoot. One definition, two functions: its dynamic initializer 0x142a29f60 and its atexit
// destructor 0x142b9e5f0.
SettingT<GameSettingCollection> fBSUnitsPerFoot("fBSUnitsPerFoot", 22.0f);
}   // namespace ns_init_fBSUnitsPerFoot

// @f4 0x142a2a5f0  shared/formulas/GamePlayFormulas.cpp:183
namespace ns_init_fChaseDetectionTimerSetting {
// src: PC_PDB_2019 0x142a2a5f0: fChaseDetectionTimerSetting. One definition, two functions: its dynamic initializer 0x142a2a5f0 and its atexit
// destructor 0x142b9e9b0.
SettingT<GameSettingCollection> fChaseDetectionTimerSetting("fChaseDetectionTimerSetting", 3.0f);
}   // namespace ns_init_fChaseDetectionTimerSetting

// @f4 0x142a2a660  shared/formulas/GamePlayFormulas.cpp:313
namespace ns_init_fClothingArmorBase {
// src: PC_PDB_2019 0x142a2a660: fClothingArmorBase. One definition, two functions: its dynamic initializer 0x142a2a660 and its atexit
// destructor 0x142b9e9f0.
SettingT<GameSettingCollection> fClothingArmorBase("fClothingArmorBase", 0.0f);
}   // namespace ns_init_fClothingArmorBase

// @f4 0x142a2cce0  shared/formulas/GamePlayFormulas.cpp:1115
namespace ns_init_fDiffMultXP_TSV {
// src: PC_PDB_2019 0x142a2cce0: fDiffMultXP_TSV. One definition, two functions: its dynamic initializer 0x142a2cce0 and its atexit
// destructor 0x142b9fff0.
SettingT<GameSettingCollection> fDiffMultXP_TSV("fDiffMultXPTSV", 2.0f);
}   // namespace ns_init_fDiffMultXP_TSV

// @f4 0x142a2fee0  shared/formulas/GamePlayFormulas.cpp:319
namespace ns_init_fNPCAttributeHealthMult {
// src: PC_PDB_2019 0x142a2fee0: fNPCAttributeHealthMult. One definition, two functions: its dynamic initializer 0x142a2fee0 and its atexit
// destructor 0x142ba1c70.
SettingT<GameSettingCollection> fNPCAttributeHealthMult("fNPCAttributeHealthMult", 0.5f);
}   // namespace ns_init_fNPCAttributeHealthMult

// @f4 0x142a301f0  shared/formulas/GamePlayFormulas.cpp:391
namespace ns_init_fObjectHitWeaponReach {
// src: PC_PDB_2019 0x142a301f0: fObjectHitWeaponReach. One definition, two functions: its dynamic initializer 0x142a301f0 and its atexit
// destructor 0x142ba1e30.
SettingT<GameSettingCollection> fObjectHitWeaponReach("fObjectHitWeaponReach", 150.0f);
}   // namespace ns_init_fObjectHitWeaponReach

// @f4 0x142a30260  shared/formulas/GamePlayFormulas.cpp:90
namespace ns_init_fOutOfBreathActionPointsRegenDelay {
// src: PC_PDB_2019 0x142a30260: fOutOfBreathActionPointsRegenDelay. One definition, two functions: its dynamic initializer 0x142a30260 and its atexit
// destructor 0x142ba1e70.
SettingT<GameSettingCollection> fOutOfBreathActionPointsRegenDelay("fOutOfBreathActionPointsRegenDelay", 2.0f);
}   // namespace ns_init_fOutOfBreathActionPointsRegenDelay

// @f4 0x142a302d0  shared/formulas/GamePlayFormulas.cpp:124
// src: PC_PDB_2019 0x142a302d0: fPCBaseHealthMult. One definition, two functions: its dynamic initializer 0x142a302d0 and its atexit
// destructor 0x142ba1eb0.
SettingT<GameSettingCollection> fPCBaseHealthMult("fPCBaseHealthMult", 2.0f);

// @f4 0x142a303b0  shared/formulas/GamePlayFormulas.cpp:125
namespace ns_init_fPCHealthLevelBonus {
// src: PC_PDB_2019 0x142a303b0: fPCHealthLevelBonus. One definition, two functions: its dynamic initializer 0x142a303b0 and its atexit
// destructor 0x142ba1f30.
SettingT<GameSettingCollection> fPCHealthLevelBonus("fPCHealthLevelBonus", 5.0f);
}   // namespace ns_init_fPCHealthLevelBonus

// @f4 0x142a30490  shared/formulas/GamePlayFormulas.cpp:1477
namespace ns_init_fPartialPickAverage {
// src: PC_PDB_2019 0x142a30490: fPartialPickAverage. One definition, two functions: its dynamic initializer 0x142a30490 and its atexit
// destructor 0x142ba1fb0.
SettingT<GameSettingCollection> fPartialPickAverage("fPartialPickAverage", 26.0f);
}   // namespace ns_init_fPartialPickAverage

// @f4 0x142a30500  shared/formulas/GamePlayFormulas.cpp:1476
namespace ns_init_fPartialPickEasy {
// src: PC_PDB_2019 0x142a30500: fPartialPickEasy. One definition, two functions: its dynamic initializer 0x142a30500 and its atexit
// destructor 0x142ba1ff0.
SettingT<GameSettingCollection> fPartialPickEasy("fPartialPickEasy", 26.0f);
}   // namespace ns_init_fPartialPickEasy

// @f4 0x142a308f0  shared/formulas/GamePlayFormulas.cpp:74
namespace ns_init_fPerkHeavyArmorMasterSpeedMult {
// src: PC_PDB_2019 0x142a308f0: fPerkHeavyArmorMasterSpeedMult. One definition, two functions: its dynamic initializer 0x142a308f0 and its atexit
// destructor 0x142ba2230.
SettingT<GameSettingCollection> fPerkHeavyArmorMasterSpeedMult("fPerkHeavyArmorMasterSpeedMult", 0.0f);
}   // namespace ns_init_fPerkHeavyArmorMasterSpeedMult

// @f4 0x142a30dc0  shared/formulas/GamePlayFormulas.cpp:135
// src: PC_PDB_2019 0x142a30dc0: fPersAdmireResp. One definition, two functions: its dynamic initializer 0x142a30dc0 and its atexit
// destructor 0x142ba24f0.
SettingT<GameSettingCollection> fPersAdmireResp("fPersAdmireResp", 2.0f);

// @f4 0x142a30e30  shared/formulas/GamePlayFormulas.cpp:136
// src: PC_PDB_2019 0x142a30e30: fPersAdmireStre. One definition, two functions: its dynamic initializer 0x142a30e30 and its atexit
// destructor 0x142ba2530.
SettingT<GameSettingCollection> fPersAdmireStre("fPersAdmireStre", 1.0f);

// @f4 0x142a30ea0  shared/formulas/GamePlayFormulas.cpp:138
// src: PC_PDB_2019 0x142a30ea0: fPersAdmireWillp. One definition, two functions: its dynamic initializer 0x142a30ea0 and its atexit
// destructor 0x142ba2570.
SettingT<GameSettingCollection> fPersAdmireWillp("fPersAdmireWillp", -2.0f);

// @f4 0x142a30f10  shared/formulas/GamePlayFormulas.cpp:159
// src: PC_PDB_2019 0x142a30f10: fPersBoastAggr. One definition, two functions: its dynamic initializer 0x142a30f10 and its atexit
// destructor 0x142ba25b0.
SettingT<GameSettingCollection> fPersBoastAggr("fPersBoastAggr", 10.0f);

// @f4 0x142a30ff0  shared/formulas/GamePlayFormulas.cpp:161
// src: PC_PDB_2019 0x142a30ff0: fPersBoastEner. One definition, two functions: its dynamic initializer 0x142a30ff0 and its atexit
// destructor 0x142ba2630.
SettingT<GameSettingCollection> fPersBoastEner("fPersBoastEner", -1.0f);

// @f4 0x142a31450  shared/formulas/GamePlayFormulas.cpp:157
// src: PC_PDB_2019 0x142a31450: fPersBullyPers. One definition, two functions: its dynamic initializer 0x142a31450 and its atexit
// destructor 0x142ba28b0.
SettingT<GameSettingCollection> fPersBullyPers("fPersBullyPers", -2.0f);

// @f4 0x142a314c0  shared/formulas/GamePlayFormulas.cpp:153
// src: PC_PDB_2019 0x142a314c0: fPersBullyResp. One definition, two functions: its dynamic initializer 0x142a314c0 and its atexit
// destructor 0x142ba28f0.
SettingT<GameSettingCollection> fPersBullyResp("fPersBullyResp", -1.0f);

// @f4 0x142a31530  shared/formulas/GamePlayFormulas.cpp:154
// src: PC_PDB_2019 0x142a31530: fPersBullyStre. One definition, two functions: its dynamic initializer 0x142a31530 and its atexit
// destructor 0x142ba2930.
SettingT<GameSettingCollection> fPersBullyStre("fPersBullyStre", 2.0f);

// @f4 0x142a315a0  shared/formulas/GamePlayFormulas.cpp:156
// src: PC_PDB_2019 0x142a315a0: fPersBullyWillp. One definition, two functions: its dynamic initializer 0x142a315a0 and its atexit
// destructor 0x142ba2970.
SettingT<GameSettingCollection> fPersBullyWillp("fPersBullyWillp", 1.0f);

// @f4 0x142a31610  shared/formulas/GamePlayFormulas.cpp:141
// src: PC_PDB_2019 0x142a31610: fPersJokeAggr. One definition, two functions: its dynamic initializer 0x142a31610 and its atexit
// destructor 0x142ba29b0.
SettingT<GameSettingCollection> fPersJokeAggr("fPersJokeAggr", 5.0f);

// @f4 0x142a31680  shared/formulas/GamePlayFormulas.cpp:142
// src: PC_PDB_2019 0x142a31680: fPersJokeConf. One definition, two functions: its dynamic initializer 0x142a31680 and its atexit
// destructor 0x142ba29f0.
SettingT<GameSettingCollection> fPersJokeConf("fPersJokeConf", -1.0f);

// @f4 0x142a318b0  shared/formulas/GamePlayFormulas.cpp:145
// src: PC_PDB_2019 0x142a318b0: fPersJokeStre. One definition, two functions: its dynamic initializer 0x142a318b0 and its atexit
// destructor 0x142ba2b30.
SettingT<GameSettingCollection> fPersJokeStre("fPersJokeStre", 1.0f);

// @f4 0x142a340c0  shared/formulas/GamePlayFormulas.cpp:283
// src: PC_PDB_2019 0x142a340c0: fSplashSoundMedium. One definition, two functions: its dynamic initializer 0x142a340c0 and its atexit
// destructor 0x142ba41f0.
SettingT<GameSettingCollection> fSplashSoundMedium("fSplashSoundMedium", 25.0f);

// @f4 0x142a34130  shared/formulas/GamePlayFormulas.cpp:287
// src: PC_PDB_2019 0x142a34130: fSplashSoundOutMult. One definition, two functions: its dynamic initializer 0x142a34130 and its atexit
// destructor 0x142ba4230.
SettingT<GameSettingCollection> fSplashSoundOutMult("fSplashSoundOutMult", 0.5f);

// @f4 0x142a341a0  shared/formulas/GamePlayFormulas.cpp:285
// src: PC_PDB_2019 0x142a341a0: fSplashSoundTimer. One definition, two functions: its dynamic initializer 0x142a341a0 and its atexit
// destructor 0x142ba4270.
SettingT<GameSettingCollection> fSplashSoundTimer("fSplashSoundTimer", 0.25f);

// @f4 0x142a344b0  shared/formulas/GamePlayFormulas.cpp:535
// src: PC_PDB_2019 0x142a344b0: fSprintBatteryDrainRate. One definition, two functions: its dynamic initializer 0x142a344b0 and its atexit
// destructor 0x142ba4430.
SettingT<GameSettingCollection> fSprintBatteryDrainRate("fSprintBatteryDrainRate", 15.0f);

// @f4 0x142a34520  shared/formulas/GamePlayFormulas.cpp:671
// src: PC_PDB_2019 0x142a34520: fSprintEncumbranceMult. One definition, two functions: its dynamic initializer 0x142a34520 and its atexit
// destructor 0x142ba4470.
SettingT<GameSettingCollection> fSprintEncumbranceMult("fSprintEncumbranceMult", 1.0f);

// @f4 0x142a34d70  shared/formulas/GamePlayFormulas.cpp:524
// src: PC_PDB_2019 0x142a34d70: fTrainingMultCost. One definition, two functions: its dynamic initializer 0x142a34d70 and its atexit
// destructor 0x142ba4930.
SettingT<GameSettingCollection> fTrainingMultCost("fTrainingMultCost", 2.0f);

// @f4 0x142a34de0  shared/formulas/GamePlayFormulas.cpp:537
// src: PC_PDB_2019 0x142a34de0: fTryTalkAnimationTimer. One definition, two functions: its dynamic initializer 0x142a34de0 and its atexit
// destructor 0x142ba4970.
SettingT<GameSettingCollection> fTryTalkAnimationTimer("fTryTalkAnimationTimer", 3.0f);

// @f4 0x142a34e50  shared/formulas/GamePlayFormulas.cpp:1723
// src: PC_PDB_2019 0x142a34e50: fVATSCriticalChargeBase. One definition, two functions: its dynamic initializer 0x142a34e50 and its atexit
// destructor 0x142ba49b0.
SettingT<GameSettingCollection> fVATSCriticalChargeBase("fVATSCriticalChargeBase", 5.0f);

// @f4 0x142a34ec0  shared/formulas/GamePlayFormulas.cpp:1724
// src: PC_PDB_2019 0x142a34ec0: fVATSCriticalChargeBonusMult. One definition, two functions: its dynamic initializer 0x142a34ec0 and its atexit
// destructor 0x142ba49f0.
SettingT<GameSettingCollection> fVATSCriticalChargeBonusMult("fVATSCriticalChargeBonusMult", 1.0f);

// @f4 0x142a34fa0  shared/formulas/GamePlayFormulas.cpp:504
// src: PC_PDB_2019 0x142a34fa0: fVATSSmartCameraCheckHeightMin. One definition, two functions: its dynamic initializer 0x142a34fa0 and its atexit
// destructor 0x142ba4a70.
SettingT<GameSettingCollection> fVATSSmartCameraCheckHeightMin("fVATSSmartCameraCheckHeightMin", 60.0f);

// @f4 0x142a358e0  shared/formulas/GamePlayFormulas.cpp:390
// src: PC_PDB_2019 0x142a358e0: iActivatePickLength. One definition, two functions: its dynamic initializer 0x142a358e0 and its atexit
// destructor 0x142ba4fb0.
SettingT<GameSettingCollection> iActivatePickLength("iActivatePickLength", 150);

// @f4 0x142a35940  shared/formulas/GamePlayFormulas.cpp:38
// src: PC_PDB_2019 0x142a35940: iActorLuckSkillBase. One definition, two functions: its dynamic initializer 0x142a35940 and its atexit
// destructor 0x142ba4ff0.
SettingT<GameSettingCollection> iActorLuckSkillBase("iActorLuckSkillBase", -20);

// @f4 0x142a359a0  shared/formulas/GamePlayFormulas.cpp:42
// src: PC_PDB_2019 0x142a359a0: iArmorBaseSkill. One definition, two functions: its dynamic initializer 0x142a359a0 and its atexit
// destructor 0x142ba5030.
SettingT<GameSettingCollection> iArmorBaseSkill("iArmorBaseSkill", 50);

// @f4 0x142a35a00  shared/formulas/GamePlayFormulas.cpp:354
// src: PC_PDB_2019 0x142a35a00: iClassAcrobat. One definition, two functions: its dynamic initializer 0x142a35a00 and its atexit
// destructor 0x142ba5070.
SettingT<GameSettingCollection> iClassAcrobat("iClassAcrobat", 145320);

// @f4 0x142a35a60  shared/formulas/GamePlayFormulas.cpp:355
// src: PC_PDB_2019 0x142a35a60: iClassAgent. One definition, two functions: its dynamic initializer 0x142a35a60 and its atexit
// destructor 0x142ba50b0.
SettingT<GameSettingCollection> iClassAgent("iClassAgent", 145298);

// @f4 0x142a35ac0  shared/formulas/GamePlayFormulas.cpp:368
// src: PC_PDB_2019 0x142a35ac0: iClassArcher. One definition, two functions: its dynamic initializer 0x142a35ac0 and its atexit
// destructor 0x142ba50f0.
SettingT<GameSettingCollection> iClassArcher("iClassArcher", 145291);

// @f4 0x142a35b20  shared/formulas/GamePlayFormulas.cpp:356
// src: PC_PDB_2019 0x142a35b20: iClassAssassin. One definition, two functions: its dynamic initializer 0x142a35b20 and its atexit
// destructor 0x142ba5130.
SettingT<GameSettingCollection> iClassAssassin("iClassAssassin", 145299);

// @f4 0x142a35b80  shared/formulas/GamePlayFormulas.cpp:365
// src: PC_PDB_2019 0x142a35b80: iClassBarbarian. One definition, two functions: its dynamic initializer 0x142a35b80 and its atexit
// destructor 0x142ba5170.
SettingT<GameSettingCollection> iClassBarbarian("iClassBarbarian", 145288);

// @f4 0x142a35be0  shared/formulas/GamePlayFormulas.cpp:361
// src: PC_PDB_2019 0x142a35be0: iClassBard. One definition, two functions: its dynamic initializer 0x142a35be0 and its atexit
// destructor 0x142ba51b0.
SettingT<GameSettingCollection> iClassBard("iClassBard", 116772);

// @f4 0x142a35c40  shared/formulas/GamePlayFormulas.cpp:373
// src: PC_PDB_2019 0x142a35c40: iClassBattlemage. One definition, two functions: its dynamic initializer 0x142a35c40 and its atexit
// destructor 0x142ba51f0.
SettingT<GameSettingCollection> iClassBattlemage("iClassBattlemage", 145815);

// @f4 0x142a35ca0  shared/formulas/GamePlayFormulas.cpp:377
// src: PC_PDB_2019 0x142a35ca0: iClassCharactergenClass. One definition, two functions: its dynamic initializer 0x142a35ca0 and its atexit
// destructor 0x142ba5230.
SettingT<GameSettingCollection> iClassCharactergenClass("iClassCharactergenClass", 143590);

// @f4 0x142a35d00  shared/formulas/GamePlayFormulas.cpp:366
// src: PC_PDB_2019 0x142a35d00: iClassCrusader. One definition, two functions: its dynamic initializer 0x142a35d00 and its atexit
// destructor 0x142ba5270.
SettingT<GameSettingCollection> iClassCrusader("iClassCrusader", 145289);

// @f4 0x142a35d60  shared/formulas/GamePlayFormulas.cpp:359
// src: PC_PDB_2019 0x142a35d60: iClassHealer. One definition, two functions: its dynamic initializer 0x142a35d60 and its atexit
// destructor 0x142ba52b0.
SettingT<GameSettingCollection> iClassHealer("iClassHealer", 2320);

// @f4 0x142a35dc0  shared/formulas/GamePlayFormulas.cpp:358
// src: PC_PDB_2019 0x142a35dc0: iClassKnight. One definition, two functions: its dynamic initializer 0x142a35dc0 and its atexit
// destructor 0x142ba52f0.
SettingT<GameSettingCollection> iClassKnight("iClassKnight", 2102);

// @f4 0x142a35e20  shared/formulas/GamePlayFormulas.cpp:360
// src: PC_PDB_2019 0x142a35e20: iClassMage. One definition, two functions: its dynamic initializer 0x142a35e20 and its atexit
// destructor 0x142ba5330.
SettingT<GameSettingCollection> iClassMage("iClassMage", 67030);

// @f4 0x142a35e80  shared/formulas/GamePlayFormulas.cpp:371
// src: PC_PDB_2019 0x142a35e80: iClassMonk. One definition, two functions: its dynamic initializer 0x142a35e80 and its atexit
// destructor 0x142ba5370.
SettingT<GameSettingCollection> iClassMonk("iClassMonk", 145321);

// @f4 0x142a35ee0  shared/formulas/GamePlayFormulas.cpp:376
// src: PC_PDB_2019 0x142a35ee0: iClassNightblade. One definition, two functions: its dynamic initializer 0x142a35ee0 and its atexit
// destructor 0x142ba53b0.
SettingT<GameSettingCollection> iClassNightblade("iClassNightblade", 146440);

// @f4 0x142a35f40  shared/formulas/GamePlayFormulas.cpp:357
// src: PC_PDB_2019 0x142a35f40: iClassPilgrim. One definition, two functions: its dynamic initializer 0x142a35f40 and its atexit
// destructor 0x142ba53f0.
SettingT<GameSettingCollection> iClassPilgrim("iClassPilgrim", 2098);

// @f4 0x142a35fa0  shared/formulas/GamePlayFormulas.cpp:363
// src: PC_PDB_2019 0x142a35fa0: iClassPriest. One definition, two functions: its dynamic initializer 0x142a35fa0 and its atexit
// destructor 0x142ba5430.
SettingT<GameSettingCollection> iClassPriest("iClassPriest", 145285);

// @f4 0x142a36000  shared/formulas/GamePlayFormulas.cpp:369
// src: PC_PDB_2019 0x142a36000: iClassRogue. One definition, two functions: its dynamic initializer 0x142a36000 and its atexit
// destructor 0x142ba5470.
SettingT<GameSettingCollection> iClassRogue("iClassRogue", 145292);

// @f4 0x142a36060  shared/formulas/GamePlayFormulas.cpp:367
// src: PC_PDB_2019 0x142a36060: iClassScout. One definition, two functions: its dynamic initializer 0x142a36060 and its atexit
// destructor 0x142ba54b0.
SettingT<GameSettingCollection> iClassScout("iClassScout", 145290);

// @f4 0x142a360c0  shared/formulas/GamePlayFormulas.cpp:372
// src: PC_PDB_2019 0x142a360c0: iClassSorcerer. One definition, two functions: its dynamic initializer 0x142a360c0 and its atexit
// destructor 0x142ba54f0.
SettingT<GameSettingCollection> iClassSorcerer("iClassSorcerer", 145324);

// @f4 0x142a36120  shared/formulas/GamePlayFormulas.cpp:375
// src: PC_PDB_2019 0x142a36120: iClassSpellsword. One definition, two functions: its dynamic initializer 0x142a36120 and its atexit
// destructor 0x142ba5530.
SettingT<GameSettingCollection> iClassSpellsword("iClassSpellsword", 146439);

// @f4 0x142a36180  shared/formulas/GamePlayFormulas.cpp:370
// src: PC_PDB_2019 0x142a36180: iClassThief. One definition, two functions: its dynamic initializer 0x142a36180 and its atexit
// destructor 0x142ba5570.
SettingT<GameSettingCollection> iClassThief("iClassThief", 145295);

// @f4 0x142a361e0  shared/formulas/GamePlayFormulas.cpp:364
// src: PC_PDB_2019 0x142a361e0: iClassWarrior. One definition, two functions: its dynamic initializer 0x142a361e0 and its atexit
// destructor 0x142ba55b0.
SettingT<GameSettingCollection> iClassWarrior("iClassWarrior", 145287);

// @f4 0x142a36240  shared/formulas/GamePlayFormulas.cpp:374
// src: PC_PDB_2019 0x142a36240: iClassWitchhunter. One definition, two functions: its dynamic initializer 0x142a36240 and its atexit
// destructor 0x142ba55f0.
SettingT<GameSettingCollection> iClassWitchhunter("iClassWitchhunter", 145816);

// @f4 0x142a362a0  shared/formulas/GamePlayFormulas.cpp:115
// src: PC_PDB_2019 0x142a362a0: iCrimeDaysInPrisonMod. One definition, two functions: its dynamic initializer 0x142a362a0 and its atexit
// destructor 0x142ba5630.
SettingT<GameSettingCollection> iCrimeDaysInPrisonMod("iCrimeDaysInPrisonMod", 100);

// @f4 0x142a36300  shared/formulas/GamePlayFormulas.cpp:99
// src: PC_PDB_2019 0x142a36300: iCrimeGoldAttack. One definition, two functions: its dynamic initializer 0x142a36300 and its atexit
// destructor 0x142ba5670.
SettingT<GameSettingCollection> iCrimeGoldAttack("iCrimeGoldAttack", 40);

// @f4 0x142a36360  shared/formulas/GamePlayFormulas.cpp:106
// src: PC_PDB_2019 0x142a36360: iCrimeGoldEscape. One definition, two functions: its dynamic initializer 0x142a36360 and its atexit
// destructor 0x142ba56b0.
SettingT<GameSettingCollection> iCrimeGoldEscape("iCrimeGoldEscape", 100);

// @f4 0x142a363c0  shared/formulas/GamePlayFormulas.cpp:105
// src: PC_PDB_2019 0x142a363c0: iCrimeGoldMinValue. One definition, two functions: its dynamic initializer 0x142a363c0 and its atexit
// destructor 0x142ba56f0.
SettingT<GameSettingCollection> iCrimeGoldMinValue("iCrimeGoldMinValue", 10);

// @f4 0x142a36420  shared/formulas/GamePlayFormulas.cpp:100
// src: PC_PDB_2019 0x142a36420: iCrimeGoldMurder. One definition, two functions: its dynamic initializer 0x142a36420 and its atexit
// destructor 0x142ba5730.
SettingT<GameSettingCollection> iCrimeGoldMurder("iCrimeGoldMurder", 1000);

// @f4 0x142a36480  shared/formulas/GamePlayFormulas.cpp:102
// src: PC_PDB_2019 0x142a36480: iCrimeGoldPickpocket. One definition, two functions: its dynamic initializer 0x142a36480 and its atexit
// destructor 0x142ba5770.
SettingT<GameSettingCollection> iCrimeGoldPickpocket("iCrimeGoldPickpocket", 25);

// @f4 0x142a364e0  shared/formulas/GamePlayFormulas.cpp:104
// src: PC_PDB_2019 0x142a364e0: iCrimeGoldStealHorse. One definition, two functions: its dynamic initializer 0x142a364e0 and its atexit
// destructor 0x142ba57b0.
SettingT<GameSettingCollection> iCrimeGoldStealHorse("iCrimeGoldStealHorse", 25);

// @f4 0x142a36540  shared/formulas/GamePlayFormulas.cpp:103
// src: PC_PDB_2019 0x142a36540: iCrimeGoldTrespass. One definition, two functions: its dynamic initializer 0x142a36540 and its atexit
// destructor 0x142ba57f0.
SettingT<GameSettingCollection> iCrimeGoldTrespass("iCrimeGoldTrespass", 5);

// @f4 0x142a365a0  shared/formulas/GamePlayFormulas.cpp:116
// src: PC_PDB_2019 0x142a365a0: iCrimeMaxNumberofDaysinJail. One definition, two functions: its dynamic initializer 0x142a365a0 and its atexit
// destructor 0x142ba5830.
SettingT<GameSettingCollection> iCrimeMaxNumberofDaysinJail("iCrimeMaxNumberofDaysinJail", 7);

// @f4 0x142a36600  shared/formulas/GamePlayFormulas.cpp:118
// src: PC_PDB_2019 0x142a36600: iCrimeValueAttackValue. One definition, two functions: its dynamic initializer 0x142a36600 and its atexit
// destructor 0x142ba5870.
SettingT<GameSettingCollection> iCrimeValueAttackValue("iCrimeValueAttackValue", 100);

// @f4 0x142a36660  shared/formulas/GamePlayFormulas.cpp:184
// src: PC_PDB_2019 0x142a36660: iDeathDropWeaponChance. One definition, two functions: its dynamic initializer 0x142a36660 and its atexit
// destructor 0x142ba58b0.
SettingT<GameSettingCollection> iDeathDropWeaponChance("iDeathDropWeaponChance", 0);

// @f4 0x142a366c0  shared/formulas/GamePlayFormulas.cpp:471
// src: PC_PDB_2019 0x142a366c0: iDialogueDispositionFriendValue. One definition, two functions: its dynamic initializer 0x142a366c0 and its atexit
// destructor 0x142ba58f0.
SettingT<GameSettingCollection> iDialogueDispositionFriendValue("iDialogueDispositionFriendValue", 50);

// @f4 0x142a36720  shared/formulas/GamePlayFormulas.cpp:87
// src: PC_PDB_2019 0x142a36720: iFallLegDamageChance. One definition, two functions: its dynamic initializer 0x142a36720 and its atexit
// destructor 0x142ba5930.
SettingT<GameSettingCollection> iFallLegDamageChance("iFallLegDamageChance", 50);

// @f4 0x142a36780  shared/formulas/GamePlayFormulas.cpp:395
// src: PC_PDB_2019 0x142a36780: iFlyLandingPreferredSpeed. One definition, two functions: its dynamic initializer 0x142a36780 and its atexit
// destructor 0x142ba5970.
SettingT<GameSettingCollection> iFlyLandingPreferredSpeed("iFlyLandingPreferredSpeed", 2);

// @f4 0x142a367e0  shared/formulas/GamePlayFormulas.cpp:396
// src: PC_PDB_2019 0x142a367e0: iFlyMountedFastTravelPreferredSpeed. One definition, two functions: its dynamic initializer 0x142a367e0 and its atexit
// destructor 0x142ba59b0.
SettingT<GameSettingCollection> iFlyMountedFastTravelPreferredSpeed("iFlyMountedFastTravelPreferredSpeed", 2);

// @f4 0x142a36840  shared/formulas/GamePlayFormulas.cpp:445
// src: PC_PDB_2019 0x142a36840: iGameplayiSpeakingEmotionDeltaChange. One definition, two functions: its dynamic initializer 0x142a36840 and its atexit
// destructor 0x142ba59f0.
SettingT<GameSettingCollection> iGameplayiSpeakingEmotionDeltaChange("iGameplayiSpeakingEmotionDeltaChange", 10);

// @f4 0x142a368a0  shared/formulas/GamePlayFormulas.cpp:446
// src: PC_PDB_2019 0x142a368a0: iGameplayiSpeakingEmotionListenValue. One definition, two functions: its dynamic initializer 0x142a368a0 and its atexit
// destructor 0x142ba5a30.
SettingT<GameSettingCollection> iGameplayiSpeakingEmotionListenValue("iGameplayiSpeakingEmotionListenValue", 50);

// @f4 0x142a36900  shared/formulas/GamePlayFormulas.cpp:1325
// src: PC_PDB_2019 0x142a36900: iHackingMaxWords. One definition, two functions: its dynamic initializer 0x142a36900 and its atexit
// destructor 0x142ba5a70.
SettingT<GameSettingCollection> iHackingMaxWords("iHackingMaxWords", 20);

// @f4 0x142a36960  shared/formulas/GamePlayFormulas.cpp:1324
// src: PC_PDB_2019 0x142a36960: iHackingMinWords. One definition, two functions: its dynamic initializer 0x142a36960 and its atexit
// destructor 0x142ba5ab0.
SettingT<GameSettingCollection> iHackingMinWords("iHackingMinWords", 6);

// @f4 0x142a369c0  shared/formulas/GamePlayFormulas.cpp:80
// src: PC_PDB_2019 0x142a369c0: iHorseTurnDegreesPerSecond. One definition, two functions: its dynamic initializer 0x142a369c0 and its atexit
// destructor 0x142ba5af0.
SettingT<GameSettingCollection> iHorseTurnDegreesPerSecond("iHorseTurnDegreesPerSecond", 45);

// @f4 0x142a36a20  shared/formulas/GamePlayFormulas.cpp:81
// src: PC_PDB_2019 0x142a36a20: iHorseTurnDegreesRampUpPerSecond. One definition, two functions: its dynamic initializer 0x142a36a20 and its atexit
// destructor 0x142ba5b30.
SettingT<GameSettingCollection> iHorseTurnDegreesRampUpPerSecond("iHorseTurnDegreesRampUpPerSecond", 80);

// @f4 0x142a36a80  shared/formulas/GamePlayFormulas.cpp:317
// src: PC_PDB_2019 0x142a36a80: iLowLevelNPCMaxLevel. One definition, two functions: its dynamic initializer 0x142a36a80 and its atexit
// destructor 0x142ba5b70.
SettingT<GameSettingCollection> iLowLevelNPCMaxLevel("iLowLevelNPCMaxLevel", 3);

// @f4 0x142a36ae0  shared/formulas/GamePlayFormulas.cpp:318
// src: PC_PDB_2019 0x142a36ae0: iNPCBasePerLevelHealthMult. One definition, two functions: its dynamic initializer 0x142a36ae0 and its atexit
// destructor 0x142ba5bb0.
SettingT<GameSettingCollection> iNPCBasePerLevelHealthMult("iNPCBasePerLevelHealthMult", 4);

// @f4 0x142a36b40  shared/formulas/GamePlayFormulas.cpp:425
// src: PC_PDB_2019 0x142a36b40: iNumExplosionDecalCDPoint. One definition, two functions: its dynamic initializer 0x142a36b40 and its atexit
// destructor 0x142ba5bf0.
SettingT<GameSettingCollection> iNumExplosionDecalCDPoint("iNumExplosionDecalCDPoint", 250);

// @f4 0x142a36ba0  shared/formulas/GamePlayFormulas.cpp:385
// src: PC_PDB_2019 0x142a36ba0: iNumberActorsGoThroughLoadDoorInCombat. One definition, two functions: its dynamic initializer 0x142a36ba0 and its atexit
// destructor 0x142ba5c30.
SettingT<GameSettingCollection> iNumberActorsGoThroughLoadDoorInCombat("iNumberActorsGoThroughLoadDoorInCombat", 2);

// @f4 0x142a36c00  shared/formulas/GamePlayFormulas.cpp:270
// src: PC_PDB_2019 0x142a36c00: iPCStartSpellSkillLevel. One definition, two functions: its dynamic initializer 0x142a36c00 and its atexit
// destructor 0x142ba5c70.
SettingT<GameSettingCollection> iPCStartSpellSkillLevel("iPCStartSpellSkillLevel", 30);

// @f4 0x142a36c60  shared/formulas/GamePlayFormulas.cpp:70
// src: PC_PDB_2019 0x142a36c60: iPerkHeavyArmorJumpSum. One definition, two functions: its dynamic initializer 0x142a36c60 and its atexit
// destructor 0x142ba5cb0.
SettingT<GameSettingCollection> iPerkHeavyArmorJumpSum("iPerkHeavyArmorJumpSum", 35);

// @f4 0x142a36cc0  shared/formulas/GamePlayFormulas.cpp:71
// src: PC_PDB_2019 0x142a36cc0: iPerkHeavyArmorSinkSum. One definition, two functions: its dynamic initializer 0x142a36cc0 and its atexit
// destructor 0x142ba5cf0.
SettingT<GameSettingCollection> iPerkHeavyArmorSinkSum("iPerkHeavyArmorSinkSum", 35);

// @f4 0x142a36d20  shared/formulas/GamePlayFormulas.cpp:173
// src: PC_PDB_2019 0x142a36d20: iPersuasionAngleMax. One definition, two functions: its dynamic initializer 0x142a36d20 and its atexit
// destructor 0x142ba5d30.
SettingT<GameSettingCollection> iPersuasionAngleMax("iPersuasionAngleMax", 90);

// @f4 0x142a36d80  shared/formulas/GamePlayFormulas.cpp:172
// src: PC_PDB_2019 0x142a36d80: iPersuasionAngleMin. One definition, two functions: its dynamic initializer 0x142a36d80 and its atexit
// destructor 0x142ba5d70.
SettingT<GameSettingCollection> iPersuasionAngleMin("iPersuasionAngleMin", 10);

// @f4 0x142a36de0  shared/formulas/GamePlayFormulas.cpp:221
// src: PC_PDB_2019 0x142a36de0: iPersuasionBribeCrime. One definition, two functions: its dynamic initializer 0x142a36de0 and its atexit
// destructor 0x142ba5db0.
SettingT<GameSettingCollection> iPersuasionBribeCrime("iPersuasionBribeCrime", 90);

// @f4 0x142a36e40  shared/formulas/GamePlayFormulas.cpp:174
// src: PC_PDB_2019 0x142a36e40: iPersuasionBribeGold. One definition, two functions: its dynamic initializer 0x142a36e40 and its atexit
// destructor 0x142ba5df0.
SettingT<GameSettingCollection> iPersuasionBribeGold("iPersuasionBribeGold", 10);

// @f4 0x142a36ea0  shared/formulas/GamePlayFormulas.cpp:220
// src: PC_PDB_2019 0x142a36ea0: iPersuasionBribeRefuse. One definition, two functions: its dynamic initializer 0x142a36ea0 and its atexit
// destructor 0x142ba5e30.
SettingT<GameSettingCollection> iPersuasionBribeRefuse("iPersuasionBribeRefuse", 60);

// @f4 0x142a36f00  shared/formulas/GamePlayFormulas.cpp:219
// src: PC_PDB_2019 0x142a36f00: iPersuasionBribeScale. One definition, two functions: its dynamic initializer 0x142a36f00 and its atexit
// destructor 0x142ba5e70.
SettingT<GameSettingCollection> iPersuasionBribeScale("iPersuasionBribeScale", 5);

// @f4 0x142a36f60  shared/formulas/GamePlayFormulas.cpp:181
// src: PC_PDB_2019 0x142a36f60: iPersuasionDemandDisposition. One definition, two functions: its dynamic initializer 0x142a36f60 and its atexit
// destructor 0x142ba5eb0.
SettingT<GameSettingCollection> iPersuasionDemandDisposition("iPersuasionDemandDisposition", -2);

// @f4 0x142a36fc0  shared/formulas/GamePlayFormulas.cpp:175
// src: PC_PDB_2019 0x142a36fc0: iPersuasionDemandGold. One definition, two functions: its dynamic initializer 0x142a36fc0 and its atexit
// destructor 0x142ba5ef0.
SettingT<GameSettingCollection> iPersuasionDemandGold("iPersuasionDemandGold", 10);

// @f4 0x142a37020  shared/formulas/GamePlayFormulas.cpp:223
// src: PC_PDB_2019 0x142a37020: iPersuasionDemandRefuse. One definition, two functions: its dynamic initializer 0x142a37020 and its atexit
// destructor 0x142ba5f30.
SettingT<GameSettingCollection> iPersuasionDemandRefuse("iPersuasionDemandRefuse", 75);

// @f4 0x142a37080  shared/formulas/GamePlayFormulas.cpp:222
// src: PC_PDB_2019 0x142a37080: iPersuasionDemandScale. One definition, two functions: its dynamic initializer 0x142a37080 and its atexit
// destructor 0x142ba5f70.
SettingT<GameSettingCollection> iPersuasionDemandScale("iPersuasionDemandScale", 5);

// @f4 0x142a370e0  shared/formulas/GamePlayFormulas.cpp:179
// src: PC_PDB_2019 0x142a370e0: iPersuasionInner. One definition, two functions: its dynamic initializer 0x142a370e0 and its atexit
// destructor 0x142ba5fb0.
SettingT<GameSettingCollection> iPersuasionInner("iPersuasionInner", 15);

// @f4 0x142a37140  shared/formulas/GamePlayFormulas.cpp:178
// src: PC_PDB_2019 0x142a37140: iPersuasionMiddle. One definition, two functions: its dynamic initializer 0x142a37140 and its atexit
// destructor 0x142ba5ff0.
SettingT<GameSettingCollection> iPersuasionMiddle("iPersuasionMiddle", 25);

// @f4 0x142a371a0  shared/formulas/GamePlayFormulas.cpp:177
// src: PC_PDB_2019 0x142a371a0: iPersuasionOuter. One definition, two functions: its dynamic initializer 0x142a371a0 and its atexit
// destructor 0x142ba6030.
SettingT<GameSettingCollection> iPersuasionOuter("iPersuasionOuter", 50);

// @f4 0x142a37200  shared/formulas/GamePlayFormulas.cpp:168
// src: PC_PDB_2019 0x142a37200: iPersuasionPower1. One definition, two functions: its dynamic initializer 0x142a37200 and its atexit
// destructor 0x142ba6070.
SettingT<GameSettingCollection> iPersuasionPower1("iPersuasionPower1", 5);

// @f4 0x142a37260  shared/formulas/GamePlayFormulas.cpp:169
// src: PC_PDB_2019 0x142a37260: iPersuasionPower2. One definition, two functions: its dynamic initializer 0x142a37260 and its atexit
// destructor 0x142ba60b0.
SettingT<GameSettingCollection> iPersuasionPower2("iPersuasionPower2", 20);

// @f4 0x142a372c0  shared/formulas/GamePlayFormulas.cpp:170
// src: PC_PDB_2019 0x142a372c0: iPersuasionPower3. One definition, two functions: its dynamic initializer 0x142a372c0 and its atexit
// destructor 0x142ba60f0.
SettingT<GameSettingCollection> iPersuasionPower3("iPersuasionPower3", 40);

// @f4 0x142a37320  shared/formulas/GamePlayFormulas.cpp:362
// src: PC_PDB_2019 0x142a37320: iPlayerCustomClass. One definition, two functions: its dynamic initializer 0x142a37320 and its atexit
// destructor 0x142ba6130.
SettingT<GameSettingCollection> iPlayerCustomClass("iPlayerCustomClass", 141379);

// @f4 0x142a37380  shared/formulas/GamePlayFormulas.cpp:323
// src: PC_PDB_2019 0x142a37380: iPlayerHealthHeartbeatFadeMS. One definition, two functions: its dynamic initializer 0x142a37380 and its atexit
// destructor 0x142ba6170.
SettingT<GameSettingCollection> iPlayerHealthHeartbeatFadeMS("iPlayerHealthHeartbeatFadeMS", 1000);

// @f4 0x142a373e0  shared/formulas/GamePlayFormulas.cpp:404
// src: PC_PDB_2019 0x142a373e0: iRemoveExcessDeadComplexCount. One definition, two functions: its dynamic initializer 0x142a373e0 and its atexit
// destructor 0x142ba61b0.
SettingT<GameSettingCollection> iRemoveExcessDeadComplexCount("iRemoveExcessDeadComplexCount", 3);

// @f4 0x142a37440  shared/formulas/GamePlayFormulas.cpp:405
// src: PC_PDB_2019 0x142a37440: iRemoveExcessDeadComplexTotalActorCount. One definition, two functions: its dynamic initializer 0x142a37440 and its atexit
// destructor 0x142ba61f0.
SettingT<GameSettingCollection> iRemoveExcessDeadComplexTotalActorCount("iRemoveExcessDeadComplexTotalActorCount", 20);

// @f4 0x142a374a0  shared/formulas/GamePlayFormulas.cpp:401
// src: PC_PDB_2019 0x142a374a0: iRemoveExcessDeadCount. One definition, two functions: its dynamic initializer 0x142a374a0 and its atexit
// destructor 0x142ba6230.
SettingT<GameSettingCollection> iRemoveExcessDeadCount("iRemoveExcessDeadCount", 15);

// @f4 0x142a37500  shared/formulas/GamePlayFormulas.cpp:402
// src: PC_PDB_2019 0x142a37500: iRemoveExcessDeadTotalActorCount. One definition, two functions: its dynamic initializer 0x142a37500 and its atexit
// destructor 0x142ba6270.
SettingT<GameSettingCollection> iRemoveExcessDeadTotalActorCount("iRemoveExcessDeadTotalActorCount", 20);

// @f4 0x142a37560  shared/formulas/GamePlayFormulas.cpp:1522
// src: PC_PDB_2019 0x142a37560: iSkillUsageSneakFullDetection. One definition, two functions: its dynamic initializer 0x142a37560 and its atexit
// destructor 0x142ba62b0.
SettingT<GameSettingCollection> iSkillUsageSneakFullDetection("iSkillUsageSneakFullDetection", 100);

// @f4 0x142a375c0  shared/formulas/GamePlayFormulas.cpp:1521
// src: PC_PDB_2019 0x142a375c0: iSkillUsageSneakMinDetection. One definition, two functions: its dynamic initializer 0x142a375c0 and its atexit
// destructor 0x142ba62f0.
SettingT<GameSettingCollection> iSkillUsageSneakMinDetection("iSkillUsageSneakMinDetection", -18);

// @f4 0x142a37620  shared/formulas/GamePlayFormulas.cpp:521
// src: PC_PDB_2019 0x142a37620: iTrainingExpertCost. One definition, two functions: its dynamic initializer 0x142a37620 and its atexit
// destructor 0x142ba6330.
SettingT<GameSettingCollection> iTrainingExpertCost("iTrainingExpertCost", 3);

// @f4 0x142a37680  shared/formulas/GamePlayFormulas.cpp:518
// src: PC_PDB_2019 0x142a37680: iTrainingExpertSkill. One definition, two functions: its dynamic initializer 0x142a37680 and its atexit
// destructor 0x142ba6370.
SettingT<GameSettingCollection> iTrainingExpertSkill("iTrainingExpertSkill", 75);

// @f4 0x142a376e0  shared/formulas/GamePlayFormulas.cpp:520
// src: PC_PDB_2019 0x142a376e0: iTrainingJourneymanCost. One definition, two functions: its dynamic initializer 0x142a376e0 and its atexit
// destructor 0x142ba63b0.
SettingT<GameSettingCollection> iTrainingJourneymanCost("iTrainingJourneymanCost", 1);

// @f4 0x142a37740  shared/formulas/GamePlayFormulas.cpp:517
// src: PC_PDB_2019 0x142a37740: iTrainingJourneymanSkill. One definition, two functions: its dynamic initializer 0x142a37740 and its atexit
// destructor 0x142ba63f0.
SettingT<GameSettingCollection> iTrainingJourneymanSkill("iTrainingJourneymanSkill", 50);

// @f4 0x142a377a0  shared/formulas/GamePlayFormulas.cpp:522
// src: PC_PDB_2019 0x142a377a0: iTrainingMasterCost. One definition, two functions: its dynamic initializer 0x142a377a0 and its atexit
// destructor 0x142ba6430.
SettingT<GameSettingCollection> iTrainingMasterCost("iTrainingMasterCost", 5);

// @f4 0x142a37800  shared/formulas/GamePlayFormulas.cpp:519
// src: PC_PDB_2019 0x142a37800: iTrainingMasterSkill. One definition, two functions: its dynamic initializer 0x142a37800 and its atexit
// destructor 0x142ba6470.
SettingT<GameSettingCollection> iTrainingMasterSkill("iTrainingMasterSkill", 90);

// @f4 0x142a37860  shared/formulas/GamePlayFormulas.cpp:516
// src: PC_PDB_2019 0x142a37860: iTrainingNumAllowedPerLevel. One definition, two functions: its dynamic initializer 0x142a37860 and its atexit
// destructor 0x142ba64b0.
SettingT<GameSettingCollection> iTrainingNumAllowedPerLevel("iTrainingNumAllowedPerLevel", 5);

// @f4 0x142a378c0  shared/formulas/GamePlayFormulas.cpp:538
// src: PC_PDB_2019 0x142a378c0: iTryTalkAnimationAmount. One definition, two functions: its dynamic initializer 0x142a378c0 and its atexit
// destructor 0x142ba64f0.
SettingT<GameSettingCollection> iTryTalkAnimationAmount("iTryTalkAnimationAmount", 5);

// @f4 0x142a37920  shared/formulas/GamePlayFormulas.cpp:1056
// src: PC_PDB_2019 0x142a37920: iXPBase. One definition, two functions: its dynamic initializer 0x142a37920 and its atexit
// destructor 0x142ba6530.
SettingT<GameSettingCollection> iXPBase("iXPBase", 1000);

// @f4 0x142a37980  shared/formulas/GamePlayFormulas.cpp:1057
// src: PC_PDB_2019 0x142a37980: iXPBumpBase. One definition, two functions: its dynamic initializer 0x142a37980 and its atexit
// destructor 0x142ba6570.
SettingT<GameSettingCollection> iXPBumpBase("iXPBumpBase", 100);

// @f4 0x142a379e0  shared/formulas/GamePlayFormulas.cpp:467
// src: PC_PDB_2019 0x142a379e0: iXPRewardDiscoverMapMarker. One definition, two functions: its dynamic initializer 0x142a379e0 and its atexit
// destructor 0x142ba65b0.
SettingT<GameSettingCollection> iXPRewardDiscoverMapMarker("iXPRewardDiscoverMapMarker", 10);

// @f4 0x142a37a40  shared/formulas/GamePlayFormulas.cpp:468
// src: PC_PDB_2019 0x142a37a40: iXPRewardDiscoverSecretArea. One definition, two functions: its dynamic initializer 0x142a37a40 and its atexit
// destructor 0x142ba65f0.
SettingT<GameSettingCollection> iXPRewardDiscoverSecretArea("iXPRewardDiscoverSecretArea", 10);

// @f4 0x142a37aa0  shared/formulas/GamePlayFormulas.cpp:466
// src: PC_PDB_2019 0x142a37aa0: iXPRewardKillOpponent. One definition, two functions: its dynamic initializer 0x142a37aa0 and its atexit
// destructor 0x142ba6630.
SettingT<GameSettingCollection> iXPRewardKillOpponent("iXPRewardKillOpponent", 20);

// @f4 0x142a37b00  shared/formulas/GamePlayFormulas.cpp:417
// src: PC_PDB_2019 0x142a37b00: sExplosionSplashParticles. One definition, two functions: its dynamic initializer 0x142a37b00 and its atexit
// destructor 0x142ba6670.
SettingT<GameSettingCollection> sExplosionSplashParticles("sExplosionSplashParticles", "Effects\\ExplosionSplash.NIF");

// @f4 0x142a37b60  shared/formulas/GamePlayFormulas.cpp:288
// src: PC_PDB_2019 0x142a37b60: sSplashParticles. One definition, two functions: its dynamic initializer 0x142a37b60 and its atexit
// destructor 0x142ba66b0.
SettingT<GameSettingCollection> sSplashParticles("sSplashParticles", "Effects\\waterSplash.NIF");

// @f4 0x142b9e270
namespace ns_atexit_fAPRestoredOnPowerArmorExit {
// src: PC_PDB_2019 0x142a29920: fAPRestoredOnPowerArmorExit. One definition, two functions: its dynamic initializer 0x142a29920 and its atexit
// destructor 0x142b9e270.
SettingT<GameSettingCollection> fAPRestoredOnPowerArmorExit("fAPRestoredOnPowerArmorExit", 30.0f);
}   // namespace ns_atexit_fAPRestoredOnPowerArmorExit

// @f4 0x142b9e2b0
namespace ns_atexit_fActorAnimZAdjust {
// src: PC_PDB_2019 0x142a29990: fActorAnimZAdjust. One definition, two functions: its dynamic initializer 0x142a29990 and its atexit
// destructor 0x142b9e2b0.
SettingT<GameSettingCollection> fActorAnimZAdjust("fActorAnimZAdjust", 1.8f);
}   // namespace ns_atexit_fActorAnimZAdjust

// @f4 0x142b9e2f0
namespace ns_atexit_fActorArmorDesirabilityDamageMult {
// src: PC_PDB_2019 0x142a29a00: fActorArmorDesirabilityDamageMult. One definition, two functions: its dynamic initializer 0x142a29a00 and its atexit
// destructor 0x142b9e2f0.
SettingT<GameSettingCollection> fActorArmorDesirabilityDamageMult("fActorArmorDesirabilityDamageMult", 0.5f);
}   // namespace ns_atexit_fActorArmorDesirabilityDamageMult

// @f4 0x142b9e330
// src: PC_PDB_2019 0x142a29a70: fActorArmorDesirabilitySkillMult. One definition, two functions: its dynamic initializer 0x142a29a70 and its atexit
// destructor 0x142b9e330.
SettingT<GameSettingCollection> fActorArmorDesirabilitySkillMult("fActorArmorDesirabilitySkillMult", 10.0f);

// @f4 0x142b9e370
namespace ns_atexit_fActorLeaveWaterBreathTimer {
// src: PC_PDB_2019 0x142a29ae0: fActorLeaveWaterBreathTimer. One definition, two functions: its dynamic initializer 0x142a29ae0 and its atexit
// destructor 0x142b9e370.
SettingT<GameSettingCollection> fActorLeaveWaterBreathTimer("fActorLeaveWaterBreathTimer", 4.0f);
}   // namespace ns_atexit_fActorLeaveWaterBreathTimer

// @f4 0x142b9e3b0
// src: PC_PDB_2019 0x142a29b50: fActorLuckSkillMult. One definition, two functions: its dynamic initializer 0x142a29b50 and its atexit
// destructor 0x142b9e3b0.
SettingT<GameSettingCollection> fActorLuckSkillMult("fActorLuckSkillMult", 0.4f);

// @f4 0x142b9e3f0
namespace ns_atexit_fActorStrengthEncumbranceMult {
// src: PC_PDB_2019 0x142a29bc0: fActorStrengthEncumbranceMult. One definition, two functions: its dynamic initializer 0x142a29bc0 and its atexit
// destructor 0x142b9e3f0.
SettingT<GameSettingCollection> fActorStrengthEncumbranceMult("fActorStrengthEncumbranceMult", 5.0f);
}   // namespace ns_atexit_fActorStrengthEncumbranceMult

// @f4 0x142b9e430
// src: PC_PDB_2019 0x142a29c30: fActorSwimBreathDamage. One definition, two functions: its dynamic initializer 0x142a29c30 and its atexit
// destructor 0x142b9e430.
SettingT<GameSettingCollection> fActorSwimBreathDamage("fActorSwimBreathDamage", 0.2f);

// @f4 0x142b9e470
// src: PC_PDB_2019 0x142a29ca0: fActorSwimBreathTime. One definition, two functions: its dynamic initializer 0x142a29ca0 and its atexit
// destructor 0x142b9e470.
SettingT<GameSettingCollection> fActorSwimBreathTime("fActorSwimBreathTime", 35.0f);

// @f4 0x142b9e4b0
// src: PC_PDB_2019 0x142a29d10: fActorWeaponDesirabilityDamageMult. One definition, two functions: its dynamic initializer 0x142a29d10 and its atexit
// destructor 0x142b9e4b0.
SettingT<GameSettingCollection> fActorWeaponDesirabilityDamageMult("fActorWeaponDesirabilityDamageMult", 0.5f);

// @f4 0x142b9e4f0
// src: PC_PDB_2019 0x142a29d80: fActorWeaponDesirabilitySkillMult. One definition, two functions: its dynamic initializer 0x142a29d80 and its atexit
// destructor 0x142b9e4f0.
SettingT<GameSettingCollection> fActorWeaponDesirabilitySkillMult("fActorWeaponDesirabilitySkillMult", 10.0f);

// @f4 0x142b9e530
namespace ns_atexit_fAlchemyIngredientInitMult {
// src: PC_PDB_2019 0x142a29df0: fAlchemyIngredientInitMult. One definition, two functions: its dynamic initializer 0x142a29df0 and its atexit
// destructor 0x142b9e530.
SettingT<GameSettingCollection> fAlchemyIngredientInitMult("fAlchemyIngredientInitMult", 4.0f);
}   // namespace ns_atexit_fAlchemyIngredientInitMult

// @f4 0x142b9e570
// src: PC_PDB_2019 0x142a29e60: fAlchemySkillFactor. One definition, two functions: its dynamic initializer 0x142a29e60 and its atexit
// destructor 0x142b9e570.
SettingT<GameSettingCollection> fAlchemySkillFactor("fAlchemySkillFactor", 2.0f);

// @f4 0x142b9e5b0
namespace ns_atexit_fArmorWeightLightMaxMod {
// src: PC_PDB_2019 0x142a29ed0: fArmorWeightLightMaxMod. One definition, two functions: its dynamic initializer 0x142a29ed0 and its atexit
// destructor 0x142b9e5b0.
SettingT<GameSettingCollection> fArmorWeightLightMaxMod("fArmorWeightLightMaxMod", 0.6f);
}   // namespace ns_atexit_fArmorWeightLightMaxMod

// @f4 0x142b9e5f0
namespace ns_atexit_fBSUnitsPerFoot {
// src: PC_PDB_2019 0x142a29f60: fBSUnitsPerFoot. One definition, two functions: its dynamic initializer 0x142a29f60 and its atexit
// destructor 0x142b9e5f0.
SettingT<GameSettingCollection> fBSUnitsPerFoot("fBSUnitsPerFoot", 22.0f);
}   // namespace ns_atexit_fBSUnitsPerFoot

// @f4 0x142b9e630
// src: PC_PDB_2019 0x142a29fd0: fBowZoomActionPointsDrainMult. One definition, two functions: its dynamic initializer 0x142a29fd0 and its atexit
// destructor 0x142b9e630.
SettingT<GameSettingCollection> fBowZoomActionPointsDrainMult("fBowZoomActionPointsDrainMult", 15.0f);

// @f4 0x142b9e670
// src: PC_PDB_2019 0x142a2a040: fBowZoomActionPointsRegenDelay. One definition, two functions: its dynamic initializer 0x142a2a040 and its atexit
// destructor 0x142b9e670.
SettingT<GameSettingCollection> fBowZoomActionPointsRegenDelay("fBowZoomActionPointsRegenDelay", 0.0f);

// @f4 0x142b9e6b0
// src: PC_PDB_2019 0x142a2a0b0: fBribeBase. One definition, two functions: its dynamic initializer 0x142a2a0b0 and its atexit
// destructor 0x142b9e6b0.
SettingT<GameSettingCollection> fBribeBase("fBribeBase", 10.0f);

// @f4 0x142b9e6f0
// src: PC_PDB_2019 0x142a2a120: fBribeMult. One definition, two functions: its dynamic initializer 0x142a2a120 and its atexit
// destructor 0x142b9e6f0.
SettingT<GameSettingCollection> fBribeMult("fBribeMult", 0.3f);

// @f4 0x142b9e730
// src: PC_PDB_2019 0x142a2a190: fBuildableScrapCountMultBase. One definition, two functions: its dynamic initializer 0x142a2a190 and its atexit
// destructor 0x142b9e730.
SettingT<GameSettingCollection> fBuildableScrapCountMultBase("fBuildableScrapCountMultBase", 0.5f);

// @f4 0x142b9e770
// src: PC_PDB_2019 0x142a2a200: fBuoyancyMultBody. One definition, two functions: its dynamic initializer 0x142a2a200 and its atexit
// destructor 0x142b9e770.
SettingT<GameSettingCollection> fBuoyancyMultBody("fBuoyancyMultBody", 1.0f);

// @f4 0x142b9e7b0
// src: PC_PDB_2019 0x142a2a270: fBuoyancyMultExtremity. One definition, two functions: its dynamic initializer 0x142a2a270 and its atexit
// destructor 0x142b9e7b0.
SettingT<GameSettingCollection> fBuoyancyMultExtremity("fBuoyancyMultExtremity", -0.3f);

// @f4 0x142b9e7f0
// src: PC_PDB_2019 0x142a2a2e0: fCameraShakeDistFadeDelta. One definition, two functions: its dynamic initializer 0x142a2a2e0 and its atexit
// destructor 0x142b9e7f0.
SettingT<GameSettingCollection> fCameraShakeDistFadeDelta("fCameraShakeDistFadeDelta", 2500.0f);

// @f4 0x142b9e830
// src: PC_PDB_2019 0x142a2a350: fCameraShakeDistFadeStart. One definition, two functions: its dynamic initializer 0x142a2a350 and its atexit
// destructor 0x142b9e830.
SettingT<GameSettingCollection> fCameraShakeDistFadeStart("fCameraShakeDistFadeStart", 2000.0f);

// @f4 0x142b9e870
// src: PC_PDB_2019 0x142a2a3c0: fCameraShakeDistMin. One definition, two functions: its dynamic initializer 0x142a2a3c0 and its atexit
// destructor 0x142b9e870.
SettingT<GameSettingCollection> fCameraShakeDistMin("fCameraShakeDistMin", 300.0f);

// @f4 0x142b9e8b0
// src: PC_PDB_2019 0x142a2a430: fCameraShakeExplosionDistMult. One definition, two functions: its dynamic initializer 0x142a2a430 and its atexit
// destructor 0x142b9e8b0.
SettingT<GameSettingCollection> fCameraShakeExplosionDistMult("fCameraShakeExplosionDistMult", 0.001f);

// @f4 0x142b9e8f0
// src: PC_PDB_2019 0x142a2a4a0: fCameraShakeFadeTime. One definition, two functions: its dynamic initializer 0x142a2a4a0 and its atexit
// destructor 0x142b9e8f0.
SettingT<GameSettingCollection> fCameraShakeFadeTime("fCameraShakeFadeTime", 0.25f);

// @f4 0x142b9e930
// src: PC_PDB_2019 0x142a2a510: fCameraShakeMultMin. One definition, two functions: its dynamic initializer 0x142a2a510 and its atexit
// destructor 0x142b9e930.
SettingT<GameSettingCollection> fCameraShakeMultMin("fCameraShakeMultMin", 0.0f);

// @f4 0x142b9e970
// src: PC_PDB_2019 0x142a2a580: fCameraShakeTime. One definition, two functions: its dynamic initializer 0x142a2a580 and its atexit
// destructor 0x142b9e970.
SettingT<GameSettingCollection> fCameraShakeTime("fCameraShakeTime", 1.25f);

// @f4 0x142b9e9b0
namespace ns_atexit_fChaseDetectionTimerSetting {
// src: PC_PDB_2019 0x142a2a5f0: fChaseDetectionTimerSetting. One definition, two functions: its dynamic initializer 0x142a2a5f0 and its atexit
// destructor 0x142b9e9b0.
SettingT<GameSettingCollection> fChaseDetectionTimerSetting("fChaseDetectionTimerSetting", 3.0f);
}   // namespace ns_atexit_fChaseDetectionTimerSetting

// @f4 0x142b9e9f0
namespace ns_atexit_fClothingArmorBase {
// src: PC_PDB_2019 0x142a2a660: fClothingArmorBase. One definition, two functions: its dynamic initializer 0x142a2a660 and its atexit
// destructor 0x142b9e9f0.
SettingT<GameSettingCollection> fClothingArmorBase("fClothingArmorBase", 0.0f);
}   // namespace ns_atexit_fClothingArmorBase

// @f4 0x142b9ea30
// src: PC_PDB_2019 0x142a2a6d0: fClothingArmorScale. One definition, two functions: its dynamic initializer 0x142a2a6d0 and its atexit
// destructor 0x142b9ea30.
SettingT<GameSettingCollection> fClothingArmorScale("fClothingArmorScale", 0.25f);

// @f4 0x142b9ea70
// src: PC_PDB_2019 0x142a2a740: fClothingBase. One definition, two functions: its dynamic initializer 0x142a2a740 and its atexit
// destructor 0x142b9ea70.
SettingT<GameSettingCollection> fClothingBase("fClothingBase", 0.0f);

// @f4 0x142b9eab0
// src: PC_PDB_2019 0x142a2a7b0: fClothingClassScale. One definition, two functions: its dynamic initializer 0x142a2a7b0 and its atexit
// destructor 0x142b9eab0.
SettingT<GameSettingCollection> fClothingClassScale("fClothingClassScale", 2.0f);

// @f4 0x142b9eaf0
// src: PC_PDB_2019 0x142a2a820: fClothingJewelryBase. One definition, two functions: its dynamic initializer 0x142a2a820 and its atexit
// destructor 0x142b9eaf0.
SettingT<GameSettingCollection> fClothingJewelryBase("fClothingJewelryBase", 5.0f);

// @f4 0x142b9eb30
// src: PC_PDB_2019 0x142a2a890: fClothingJewelryScale. One definition, two functions: its dynamic initializer 0x142a2a890 and its atexit
// destructor 0x142b9eb30.
SettingT<GameSettingCollection> fClothingJewelryScale("fClothingJewelryScale", 0.05f);

// @f4 0x142b9eb70
// src: PC_PDB_2019 0x142a2a900: fCommentOnPlayerActionsTimer. One definition, two functions: its dynamic initializer 0x142a2a900 and its atexit
// destructor 0x142b9eb70.
SettingT<GameSettingCollection> fCommentOnPlayerActionsTimer("fCommentOnPlayerActionsTimer", 10.0f);

// @f4 0x142b9ebb0
// src: PC_PDB_2019 0x142a2a970: fCommentOnPlayerKnockingThings. One definition, two functions: its dynamic initializer 0x142a2a970 and its atexit
// destructor 0x142b9ebb0.
SettingT<GameSettingCollection> fCommentOnPlayerKnockingThings("fCommentOnPlayerKnockingThings", 20.0f);

// @f4 0x142b9ebf0
// src: PC_PDB_2019 0x142a2a9e0: fConcussionIModInterval. One definition, two functions: its dynamic initializer 0x142a2a9e0 and its atexit
// destructor 0x142b9ebf0.
SettingT<GameSettingCollection> fConcussionIModInterval("fConcussionIModInterval", 40.0f);

// @f4 0x142b9ec30
// src: PC_PDB_2019 0x142a2aa50: fConeProjectileEnvironmentDistance. One definition, two functions: its dynamic initializer 0x142a2aa50 and its atexit
// destructor 0x142b9ec30.
SettingT<GameSettingCollection> fConeProjectileEnvironmentDistance("fConeProjectileEnvironmentDistance", 500.0f);

// @f4 0x142b9ec70
// src: PC_PDB_2019 0x142a2aac0: fConeProjectileEnvironmentTimer. One definition, two functions: its dynamic initializer 0x142a2aac0 and its atexit
// destructor 0x142b9ec70.
SettingT<GameSettingCollection> fConeProjectileEnvironmentTimer("fConeProjectileEnvironmentTimer", 0.1f);

// @f4 0x142b9ecb0
// src: PC_PDB_2019 0x142a2ab30: fConeProjectileForceBase. One definition, two functions: its dynamic initializer 0x142a2ab30 and its atexit
// destructor 0x142b9ecb0.
SettingT<GameSettingCollection> fConeProjectileForceBase("fConeProjectileForceBase", 0.5f);

// @f4 0x142b9ecf0
// src: PC_PDB_2019 0x142a2aba0: fConeProjectileForceMult. One definition, two functions: its dynamic initializer 0x142a2aba0 and its atexit
// destructor 0x142b9ecf0.
SettingT<GameSettingCollection> fConeProjectileForceMult("fConeProjectileForceMult", 1.0f);

// @f4 0x142b9ed30
// src: PC_PDB_2019 0x142a2ac10: fConeProjectileForceMultAngular. One definition, two functions: its dynamic initializer 0x142a2ac10 and its atexit
// destructor 0x142b9ed30.
SettingT<GameSettingCollection> fConeProjectileForceMultAngular("fConeProjectileForceMultAngular", 0.5f);

// @f4 0x142b9ed70
// src: PC_PDB_2019 0x142a2ac80: fConeProjectileForceMultLinear. One definition, two functions: its dynamic initializer 0x142a2ac80 and its atexit
// destructor 0x142b9ed70.
SettingT<GameSettingCollection> fConeProjectileForceMultLinear("fConeProjectileForceMultLinear", 1.0f);

// @f4 0x142b9edb0
// src: PC_PDB_2019 0x142a2acf0: fConeProjectileWaterScaleMult. One definition, two functions: its dynamic initializer 0x142a2acf0 and its atexit
// destructor 0x142b9edb0.
SettingT<GameSettingCollection> fConeProjectileWaterScaleMult("fConeProjectileWaterScaleMult", 100.0f);

// @f4 0x142b9edf0
// src: PC_PDB_2019 0x142a2ad60: fCrimeDispAttack. One definition, two functions: its dynamic initializer 0x142a2ad60 and its atexit
// destructor 0x142b9edf0.
SettingT<GameSettingCollection> fCrimeDispAttack("fCrimeDispAttack", -10.0f);

// @f4 0x142b9ee30
// src: PC_PDB_2019 0x142a2add0: fCrimeDispMurder. One definition, two functions: its dynamic initializer 0x142a2add0 and its atexit
// destructor 0x142b9ee30.
SettingT<GameSettingCollection> fCrimeDispMurder("fCrimeDispMurder", -50.0f);

// @f4 0x142b9ee70
// src: PC_PDB_2019 0x142a2ae40: fCrimeDispPersonal. One definition, two functions: its dynamic initializer 0x142a2ae40 and its atexit
// destructor 0x142b9ee70.
SettingT<GameSettingCollection> fCrimeDispPersonal("fCrimeDispPersonal", 2.0f);

// @f4 0x142b9eeb0
// src: PC_PDB_2019 0x142a2aeb0: fCrimeDispPickpocket. One definition, two functions: its dynamic initializer 0x142a2aeb0 and its atexit
// destructor 0x142b9eeb0.
SettingT<GameSettingCollection> fCrimeDispPickpocket("fCrimeDispPickpocket", -25.0f);

// @f4 0x142b9eef0
// src: PC_PDB_2019 0x142a2af20: fCrimeDispSteal. One definition, two functions: its dynamic initializer 0x142a2af20 and its atexit
// destructor 0x142b9eef0.
SettingT<GameSettingCollection> fCrimeDispSteal("fCrimeDispSteal", -0.5f);

// @f4 0x142b9ef30
// src: PC_PDB_2019 0x142a2af90: fCrimeDispTresspass. One definition, two functions: its dynamic initializer 0x142a2af90 and its atexit
// destructor 0x142b9ef30.
SettingT<GameSettingCollection> fCrimeDispTresspass("fCrimeDispTresspass", -20.0f);

// @f4 0x142b9ef70
// src: PC_PDB_2019 0x142a2b000: fCrimeGoldSkillPenaltyMult. One definition, two functions: its dynamic initializer 0x142a2b000 and its atexit
// destructor 0x142b9ef70.
SettingT<GameSettingCollection> fCrimeGoldSkillPenaltyMult("fCrimeGoldSkillPenaltyMult", 0.1f);

// @f4 0x142b9efb0
// src: PC_PDB_2019 0x142a2b070: fCrimeGoldSteal. One definition, two functions: its dynamic initializer 0x142a2b070 and its atexit
// destructor 0x142b9efb0.
SettingT<GameSettingCollection> fCrimeGoldSteal("fCrimeGoldSteal", 0.5f);

// @f4 0x142b9eff0
// src: PC_PDB_2019 0x142a2b0e0: fDamagedAPRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b0e0 and its atexit
// destructor 0x142b9eff0.
SettingT<GameSettingCollection> fDamagedAPRegenDelay("fDamagedAPRegenDelay", 1.0f);

// @f4 0x142b9f030
// src: PC_PDB_2019 0x142a2b150: fDamagedAVRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b150 and its atexit
// destructor 0x142b9f030.
SettingT<GameSettingCollection> fDamagedAVRegenDelay("fDamagedAVRegenDelay", 1.0f);

// @f4 0x142b9f070
// src: PC_PDB_2019 0x142a2b1c0: fDamagedConditionRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b1c0 and its atexit
// destructor 0x142b9f070.
SettingT<GameSettingCollection> fDamagedConditionRegenDelay("fDamagedConditionRegenDelay", 5.0f);

// @f4 0x142b9f0b0
// src: PC_PDB_2019 0x142a2b230: fDamagedHealthRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b230 and its atexit
// destructor 0x142b9f0b0.
SettingT<GameSettingCollection> fDamagedHealthRegenDelay("fDamagedHealthRegenDelay", 1.0f);

// @f4 0x142b9f0f0
// src: PC_PDB_2019 0x142a2b2a0: fDamagedRadsRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b2a0 and its atexit
// destructor 0x142b9f0f0.
SettingT<GameSettingCollection> fDamagedRadsRegenDelay("fDamagedRadsRegenDelay", 1.0f);

// @f4 0x142b9f130
// src: PC_PDB_2019 0x142a2b310: fDamagedStaminaRegenDelay. One definition, two functions: its dynamic initializer 0x142a2b310 and its atexit
// destructor 0x142b9f130.
SettingT<GameSettingCollection> fDamagedStaminaRegenDelay("fDamagedStaminaRegenDelay", 1.0f);

// @f4 0x142b9f170
// src: PC_PDB_2019 0x142a2b380: fDeathSoundMaxDistance. One definition, two functions: its dynamic initializer 0x142a2b380 and its atexit
// destructor 0x142b9f170.
SettingT<GameSettingCollection> fDeathSoundMaxDistance("fDeathSoundMaxDistance", 1000.0f);

// @f4 0x142b9f1b0
// src: PC_PDB_2019 0x142a2b3f0: fDemandBase. One definition, two functions: its dynamic initializer 0x142a2b3f0 and its atexit
// destructor 0x142b9f1b0.
SettingT<GameSettingCollection> fDemandBase("fDemandBase", 10.0f);

// @f4 0x142b9f1f0
// src: PC_PDB_2019 0x142a2b460: fDemandMult. One definition, two functions: its dynamic initializer 0x142a2b460 and its atexit
// destructor 0x142b9f1f0.
SettingT<GameSettingCollection> fDemandMult("fDemandMult", 0.3f);

// @f4 0x142b9f230
// src: PC_PDB_2019 0x142a2b4d0: fDetectionNightEyeBonus. One definition, two functions: its dynamic initializer 0x142a2b4d0 and its atexit
// destructor 0x142b9f230.
SettingT<GameSettingCollection> fDetectionNightEyeBonus("fDetectionNightEyeBonus", 3.0f);

// @f4 0x142b9f270
// src: PC_PDB_2019 0x142a2b540: fDialogueChangeRateFOV. One definition, two functions: its dynamic initializer 0x142a2b540 and its atexit
// destructor 0x142b9f270.
SettingT<GameSettingCollection> fDialogueChangeRateFOV("fDialogueChangeRateFOV", 1.0f);

// @f4 0x142b9f2b0
// src: PC_PDB_2019 0x142a2b5b0: fDialogueDefaultInterruptPercent. One definition, two functions: its dynamic initializer 0x142a2b5b0 and its atexit
// destructor 0x142b9f2b0.
SettingT<GameSettingCollection> fDialogueDefaultInterruptPercent("fDialogueDefaultInterruptPercent", 0.08f);

// @f4 0x142b9f2f0
// src: PC_PDB_2019 0x142a2b620: fDialogueFirstMenuFOV. One definition, two functions: its dynamic initializer 0x142a2b620 and its atexit
// destructor 0x142b9f2f0.
SettingT<GameSettingCollection> fDialogueFirstMenuFOV("fDialogueFirstMenuFOV", 50.0f);

// @f4 0x142b9f330
// src: PC_PDB_2019 0x142a2b690: fDialogueMenuFOV. One definition, two functions: its dynamic initializer 0x142a2b690 and its atexit
// destructor 0x142b9f330.
SettingT<GameSettingCollection> fDialogueMenuFOV("fDialogueMenuFOV", 50.0f);

// @f4 0x142b9f370
// src: PC_PDB_2019 0x142a2b700: fDialogueMenuPlayerSlowDownMult. One definition, two functions: its dynamic initializer 0x142a2b700 and its atexit
// destructor 0x142b9f370.
SettingT<GameSettingCollection> fDialogueMenuPlayerSlowDownMult("fDialogueMenuPlayerSlowDownMult", 0.4f);

// @f4 0x142b9f3b0
// src: PC_PDB_2019 0x142a2b770: fDialoguePaddedAudioLengthMin. One definition, two functions: its dynamic initializer 0x142a2b770 and its atexit
// destructor 0x142b9f3b0.
SettingT<GameSettingCollection> fDialoguePaddedAudioLengthMin("fDialoguePaddedAudioLengthMin", 2.5f);

// @f4 0x142b9f3f0
// src: PC_PDB_2019 0x142a2b7e0: fDialoguePaddedAudioSubtitlePercent. One definition, two functions: its dynamic initializer 0x142a2b7e0 and its atexit
// destructor 0x142b9f3f0.
SettingT<GameSettingCollection> fDialoguePaddedAudioSubtitlePercent("fDialoguePaddedAudioSubtitlePercent", 0.3f);

// @f4 0x142b9f430
// src: PC_PDB_2019 0x142a2b850: fDialogueSmartCameraCheckHeightOffset. One definition, two functions: its dynamic initializer 0x142a2b850 and its atexit
// destructor 0x142b9f430.
SettingT<GameSettingCollection> fDialogueSmartCameraCheckHeightOffset("fDialogueSmartCameraCheckHeightOffset", -10.0f);

// @f4 0x142b9f470
// src: PC_PDB_2019 0x142a2b8c0: fDiffMultEffectDuration_E. One definition, two functions: its dynamic initializer 0x142a2b8c0 and its atexit
// destructor 0x142b9f470.
SettingT<GameSettingCollection> fDiffMultEffectDuration_E("fDiffMultEffectDuration_E", 1.0f);

// @f4 0x142b9f4b0
// src: PC_PDB_2019 0x142a2b930: fDiffMultEffectDuration_H. One definition, two functions: its dynamic initializer 0x142a2b930 and its atexit
// destructor 0x142b9f4b0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_H("fDiffMultEffectDuration_H", 1.0f);

// @f4 0x142b9f4f0
// src: PC_PDB_2019 0x142a2b9a0: fDiffMultEffectDuration_N. One definition, two functions: its dynamic initializer 0x142a2b9a0 and its atexit
// destructor 0x142b9f4f0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_N("fDiffMultEffectDuration_N", 1.0f);

// @f4 0x142b9f530
// src: PC_PDB_2019 0x142a2ba10: fDiffMultEffectDuration_SV. One definition, two functions: its dynamic initializer 0x142a2ba10 and its atexit
// destructor 0x142b9f530.
SettingT<GameSettingCollection> fDiffMultEffectDuration_SV("fDiffMultEffectDuration_SV", 0.1f);

// @f4 0x142b9f570
// src: PC_PDB_2019 0x142a2ba80: fDiffMultEffectDuration_TSV. One definition, two functions: its dynamic initializer 0x142a2ba80 and its atexit
// destructor 0x142b9f570.
SettingT<GameSettingCollection> fDiffMultEffectDuration_TSV("fDiffMultEffectDuration_TSV", 0.1f);

// @f4 0x142b9f5b0
// src: PC_PDB_2019 0x142a2baf0: fDiffMultEffectDuration_VE. One definition, two functions: its dynamic initializer 0x142a2baf0 and its atexit
// destructor 0x142b9f5b0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_VE("fDiffMultEffectDuration_VE", 1.0f);

// @f4 0x142b9f5f0
// src: PC_PDB_2019 0x142a2bb60: fDiffMultEffectDuration_VH. One definition, two functions: its dynamic initializer 0x142a2bb60 and its atexit
// destructor 0x142b9f5f0.
SettingT<GameSettingCollection> fDiffMultEffectDuration_VH("fDiffMultEffectDuration_VH", 1.0f);

// @f4 0x142b9f630
// src: PC_PDB_2019 0x142a2bbd0: fDiffMultEffectMagnitude_E. One definition, two functions: its dynamic initializer 0x142a2bbd0 and its atexit
// destructor 0x142b9f630.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_E("fDiffMultEffectMagnitude_E", 1.0f);

// @f4 0x142b9f670
// src: PC_PDB_2019 0x142a2bc40: fDiffMultEffectMagnitude_H. One definition, two functions: its dynamic initializer 0x142a2bc40 and its atexit
// destructor 0x142b9f670.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_H("fDiffMultEffectMagnitude_H", 1.0f);

// @f4 0x142b9f6b0
// src: PC_PDB_2019 0x142a2bcb0: fDiffMultEffectMagnitude_N. One definition, two functions: its dynamic initializer 0x142a2bcb0 and its atexit
// destructor 0x142b9f6b0.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_N("fDiffMultEffectMagnitude_N", 1.0f);

// @f4 0x142b9f6f0
// src: PC_PDB_2019 0x142a2bd20: fDiffMultEffectMagnitude_SV. One definition, two functions: its dynamic initializer 0x142a2bd20 and its atexit
// destructor 0x142b9f6f0.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_SV("fDiffMultEffectMagnitude_SV", 0.1f);

// @f4 0x142b9f730
// src: PC_PDB_2019 0x142a2bd90: fDiffMultEffectMagnitude_TSV. One definition, two functions: its dynamic initializer 0x142a2bd90 and its atexit
// destructor 0x142b9f730.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_TSV("fDiffMultEffectMagnitude_TSV", 0.1f);

// @f4 0x142b9f770
// src: PC_PDB_2019 0x142a2be00: fDiffMultEffectMagnitude_VE. One definition, two functions: its dynamic initializer 0x142a2be00 and its atexit
// destructor 0x142b9f770.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_VE("fDiffMultEffectMagnitude_VE", 1.0f);

// @f4 0x142b9f7b0
// src: PC_PDB_2019 0x142a2be70: fDiffMultEffectMagnitude_VH. One definition, two functions: its dynamic initializer 0x142a2be70 and its atexit
// destructor 0x142b9f7b0.
SettingT<GameSettingCollection> fDiffMultEffectMagnitude_VH("fDiffMultEffectMagnitude_VH", 1.0f);

// @f4 0x142b9f7f0
// src: PC_PDB_2019 0x142a2bee0: fDiffMultHPByPC_E. One definition, two functions: its dynamic initializer 0x142a2bee0 and its atexit
// destructor 0x142b9f7f0.
SettingT<GameSettingCollection> fDiffMultHPByPC_E("fDiffMultHPByPCE", 1.5f);

// @f4 0x142b9f830
// src: PC_PDB_2019 0x142a2bf50: fDiffMultHPByPC_H. One definition, two functions: its dynamic initializer 0x142a2bf50 and its atexit
// destructor 0x142b9f830.
SettingT<GameSettingCollection> fDiffMultHPByPC_H("fDiffMultHPByPCH", 0.75f);

// @f4 0x142b9f870
// src: PC_PDB_2019 0x142a2bfc0: fDiffMultHPByPC_N. One definition, two functions: its dynamic initializer 0x142a2bfc0 and its atexit
// destructor 0x142b9f870.
SettingT<GameSettingCollection> fDiffMultHPByPC_N("fDiffMultHPByPCN", 1.0f);

// @f4 0x142b9f8b0
// src: PC_PDB_2019 0x142a2c030: fDiffMultHPByPC_SV. One definition, two functions: its dynamic initializer 0x142a2c030 and its atexit
// destructor 0x142b9f8b0.
SettingT<GameSettingCollection> fDiffMultHPByPC_SV("fDiffMultHPByPCSV", 0.5f);

// @f4 0x142b9f8f0
// src: PC_PDB_2019 0x142a2c0a0: fDiffMultHPByPC_TSV. One definition, two functions: its dynamic initializer 0x142a2c0a0 and its atexit
// destructor 0x142b9f8f0.
SettingT<GameSettingCollection> fDiffMultHPByPC_TSV("fDiffMultHPByPCTSV", 0.5f);

// @f4 0x142b9f930
// src: PC_PDB_2019 0x142a2c110: fDiffMultHPByPC_VE. One definition, two functions: its dynamic initializer 0x142a2c110 and its atexit
// destructor 0x142b9f930.
SettingT<GameSettingCollection> fDiffMultHPByPC_VE("fDiffMultHPByPCVE", 2.0f);

// @f4 0x142b9f970
// src: PC_PDB_2019 0x142a2c180: fDiffMultHPByPC_VH. One definition, two functions: its dynamic initializer 0x142a2c180 and its atexit
// destructor 0x142b9f970.
SettingT<GameSettingCollection> fDiffMultHPByPC_VH("fDiffMultHPByPCVH", 0.5f);

// @f4 0x142b9f9b0
// src: PC_PDB_2019 0x142a2c1f0: fDiffMultHPToPC_E. One definition, two functions: its dynamic initializer 0x142a2c1f0 and its atexit
// destructor 0x142b9f9b0.
SettingT<GameSettingCollection> fDiffMultHPToPC_E("fDiffMultHPToPCE", 0.75f);

// @f4 0x142b9f9f0
// src: PC_PDB_2019 0x142a2c260: fDiffMultHPToPC_H. One definition, two functions: its dynamic initializer 0x142a2c260 and its atexit
// destructor 0x142b9f9f0.
SettingT<GameSettingCollection> fDiffMultHPToPC_H("fDiffMultHPToPCH", 1.5f);

// @f4 0x142b9fa30
// src: PC_PDB_2019 0x142a2c2d0: fDiffMultHPToPC_N. One definition, two functions: its dynamic initializer 0x142a2c2d0 and its atexit
// destructor 0x142b9fa30.
SettingT<GameSettingCollection> fDiffMultHPToPC_N("fDiffMultHPToPCN", 1.0f);

// @f4 0x142b9fa70
// src: PC_PDB_2019 0x142a2c340: fDiffMultHPToPC_SV. One definition, two functions: its dynamic initializer 0x142a2c340 and its atexit
// destructor 0x142b9fa70.
SettingT<GameSettingCollection> fDiffMultHPToPC_SV("fDiffMultHPToPCSV", 2.0f);

// @f4 0x142b9fab0
// src: PC_PDB_2019 0x142a2c3b0: fDiffMultHPToPC_TSV. One definition, two functions: its dynamic initializer 0x142a2c3b0 and its atexit
// destructor 0x142b9fab0.
SettingT<GameSettingCollection> fDiffMultHPToPC_TSV("fDiffMultHPToPCTSV", 2.0f);

// @f4 0x142b9faf0
// src: PC_PDB_2019 0x142a2c420: fDiffMultHPToPC_VE. One definition, two functions: its dynamic initializer 0x142a2c420 and its atexit
// destructor 0x142b9faf0.
SettingT<GameSettingCollection> fDiffMultHPToPC_VE("fDiffMultHPToPCVE", 0.5f);

// @f4 0x142b9fb30
// src: PC_PDB_2019 0x142a2c490: fDiffMultHPToPC_VH. One definition, two functions: its dynamic initializer 0x142a2c490 and its atexit
// destructor 0x142b9fb30.
SettingT<GameSettingCollection> fDiffMultHPToPC_VH("fDiffMultHPToPCVH", 2.0f);

// @f4 0x142b9fb70
// src: PC_PDB_2019 0x142a2c500: fDiffMultLegendaryChance_E. One definition, two functions: its dynamic initializer 0x142a2c500 and its atexit
// destructor 0x142b9fb70.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_E("fDiffMultLegendaryChance_E", 1.0f);

// @f4 0x142b9fbb0
// src: PC_PDB_2019 0x142a2c570: fDiffMultLegendaryChance_H. One definition, two functions: its dynamic initializer 0x142a2c570 and its atexit
// destructor 0x142b9fbb0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_H("fDiffMultLegendaryChance_H", 5.0f);

// @f4 0x142b9fbf0
// src: PC_PDB_2019 0x142a2c5e0: fDiffMultLegendaryChance_N. One definition, two functions: its dynamic initializer 0x142a2c5e0 and its atexit
// destructor 0x142b9fbf0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_N("fDiffMultLegendaryChance_N", 2.0f);

// @f4 0x142b9fc30
// src: PC_PDB_2019 0x142a2c650: fDiffMultLegendaryChance_SV. One definition, two functions: its dynamic initializer 0x142a2c650 and its atexit
// destructor 0x142b9fc30.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_SV("fDiffMultLegendaryChance_SV", 20.0f);

// @f4 0x142b9fc70
// src: PC_PDB_2019 0x142a2c6c0: fDiffMultLegendaryChance_TSV. One definition, two functions: its dynamic initializer 0x142a2c6c0 and its atexit
// destructor 0x142b9fc70.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_TSV("fDiffMultLegendaryChance_TSV", 20.0f);

// @f4 0x142b9fcb0
// src: PC_PDB_2019 0x142a2c730: fDiffMultLegendaryChance_VE. One definition, two functions: its dynamic initializer 0x142a2c730 and its atexit
// destructor 0x142b9fcb0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_VE("fDiffMultLegendaryChance_VE", 0.5f);

// @f4 0x142b9fcf0
// src: PC_PDB_2019 0x142a2c7a0: fDiffMultLegendaryChance_VH. One definition, two functions: its dynamic initializer 0x142a2c7a0 and its atexit
// destructor 0x142b9fcf0.
SettingT<GameSettingCollection> fDiffMultLegendaryChance_VH("fDiffMultLegendaryChance_VH", 10.0f);

// @f4 0x142b9fd30
// src: PC_PDB_2019 0x142a2c810: fDiffMultLegendaryRarity_E. One definition, two functions: its dynamic initializer 0x142a2c810 and its atexit
// destructor 0x142b9fd30.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_E("fDiffMultLegendaryRarity_E", 5.0f);

// @f4 0x142b9fd70
// src: PC_PDB_2019 0x142a2c880: fDiffMultLegendaryRarity_H. One definition, two functions: its dynamic initializer 0x142a2c880 and its atexit
// destructor 0x142b9fd70.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_H("fDiffMultLegendaryRarity_H", 1.0f);

// @f4 0x142b9fdb0
// src: PC_PDB_2019 0x142a2c8f0: fDiffMultLegendaryRarity_N. One definition, two functions: its dynamic initializer 0x142a2c8f0 and its atexit
// destructor 0x142b9fdb0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_N("fDiffMultLegendaryRarity_N", 2.0f);

// @f4 0x142b9fdf0
// src: PC_PDB_2019 0x142a2c960: fDiffMultLegendaryRarity_SV. One definition, two functions: its dynamic initializer 0x142a2c960 and its atexit
// destructor 0x142b9fdf0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_SV("fDiffMultLegendaryRarity_SV", 0.1f);

// @f4 0x142b9fe30
// src: PC_PDB_2019 0x142a2c9d0: fDiffMultLegendaryRarity_TSV. One definition, two functions: its dynamic initializer 0x142a2c9d0 and its atexit
// destructor 0x142b9fe30.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_TSV("fDiffMultLegendaryRarity_TSV", 0.1f);

// @f4 0x142b9fe70
// src: PC_PDB_2019 0x142a2ca40: fDiffMultLegendaryRarity_VE. One definition, two functions: its dynamic initializer 0x142a2ca40 and its atexit
// destructor 0x142b9fe70.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_VE("fDiffMultLegendaryRarity_VE", 10.0f);

// @f4 0x142b9feb0
// src: PC_PDB_2019 0x142a2cab0: fDiffMultLegendaryRarity_VH. One definition, two functions: its dynamic initializer 0x142a2cab0 and its atexit
// destructor 0x142b9feb0.
SettingT<GameSettingCollection> fDiffMultLegendaryRarity_VH("fDiffMultLegendaryRarity_VH", 0.5f);

// @f4 0x142b9fef0
// src: PC_PDB_2019 0x142a2cb20: fDiffMultXP_E. One definition, two functions: its dynamic initializer 0x142a2cb20 and its atexit
// destructor 0x142b9fef0.
SettingT<GameSettingCollection> fDiffMultXP_E("fDiffMultXPE", 0.75f);

// @f4 0x142b9ff30
// src: PC_PDB_2019 0x142a2cb90: fDiffMultXP_H. One definition, two functions: its dynamic initializer 0x142a2cb90 and its atexit
// destructor 0x142b9ff30.
SettingT<GameSettingCollection> fDiffMultXP_H("fDiffMultXPH", 1.5f);

// @f4 0x142b9ff70
// src: PC_PDB_2019 0x142a2cc00: fDiffMultXP_N. One definition, two functions: its dynamic initializer 0x142a2cc00 and its atexit
// destructor 0x142b9ff70.
SettingT<GameSettingCollection> fDiffMultXP_N("fDiffMultXPN", 1.0f);

// @f4 0x142b9ffb0
// src: PC_PDB_2019 0x142a2cc70: fDiffMultXP_SV. One definition, two functions: its dynamic initializer 0x142a2cc70 and its atexit
// destructor 0x142b9ffb0.
SettingT<GameSettingCollection> fDiffMultXP_SV("fDiffMultXPSV", 2.0f);

// @f4 0x142b9fff0
namespace ns_atexit_fDiffMultXP_TSV {
// src: PC_PDB_2019 0x142a2cce0: fDiffMultXP_TSV. One definition, two functions: its dynamic initializer 0x142a2cce0 and its atexit
// destructor 0x142b9fff0.
SettingT<GameSettingCollection> fDiffMultXP_TSV("fDiffMultXPTSV", 2.0f);
}   // namespace ns_atexit_fDiffMultXP_TSV

// @f4 0x142ba0030
// src: PC_PDB_2019 0x142a2cd50: fDiffMultXP_VE. One definition, two functions: its dynamic initializer 0x142a2cd50 and its atexit
// destructor 0x142ba0030.
SettingT<GameSettingCollection> fDiffMultXP_VE("fDiffMultXPVE", 0.5f);

// @f4 0x142ba0070
// src: PC_PDB_2019 0x142a2cdc0: fDiffMultXP_VH. One definition, two functions: its dynamic initializer 0x142a2cdc0 and its atexit
// destructor 0x142ba0070.
SettingT<GameSettingCollection> fDiffMultXP_VH("fDiffMultXPVH", 2.0f);

// @f4 0x142ba00b0
// src: PC_PDB_2019 0x142a2ce30: fDifficultyDefaultValue. One definition, two functions: its dynamic initializer 0x142a2ce30 and its atexit
// destructor 0x142ba00b0.
SettingT<GameSettingCollection> fDifficultyDefaultValue("fDifficultyDefaultValue", 0.0f);

// @f4 0x142ba00f0
// src: PC_PDB_2019 0x142a2cea0: fDifficultyMaxValue. One definition, two functions: its dynamic initializer 0x142a2cea0 and its atexit
// destructor 0x142ba00f0.
SettingT<GameSettingCollection> fDifficultyMaxValue("fDifficultyMaxValue", 2.0f);

// @f4 0x142ba0130
// src: PC_PDB_2019 0x142a2cf10: fDifficultyMinValue. One definition, two functions: its dynamic initializer 0x142a2cf10 and its atexit
// destructor 0x142ba0130.
SettingT<GameSettingCollection> fDifficultyMinValue("fDifficultyMinValue", -2.0f);

// @f4 0x142ba0170
// src: PC_PDB_2019 0x142a2cf80: fDisenchantSkillUse. One definition, two functions: its dynamic initializer 0x142a2cf80 and its atexit
// destructor 0x142ba0170.
SettingT<GameSettingCollection> fDisenchantSkillUse("fDisenchantSkillUse", 6.0f);

// @f4 0x142ba01b0
// src: PC_PDB_2019 0x142a2cff0: fDistanceAutomaticallyActivateDoor. One definition, two functions: its dynamic initializer 0x142a2cff0 and its atexit
// destructor 0x142ba01b0.
SettingT<GameSettingCollection> fDistanceAutomaticallyActivateDoor("fDistanceAutomaticallyActivateDoor", 250.0f);

// @f4 0x142ba01f0
// src: PC_PDB_2019 0x142a2d060: fDistanceFadeActorAutoLoadDoor. One definition, two functions: its dynamic initializer 0x142a2d060 and its atexit
// destructor 0x142ba01f0.
SettingT<GameSettingCollection> fDistanceFadeActorAutoLoadDoor("fDistanceFadeActorAutoLoadDoor", 150.0f);

// @f4 0x142ba0230
// src: PC_PDB_2019 0x142a2d0d0: fEnchantingCostExponent. One definition, two functions: its dynamic initializer 0x142a2d0d0 and its atexit
// destructor 0x142ba0230.
SettingT<GameSettingCollection> fEnchantingCostExponent("fEnchantingCostExponent", 1.1f);

// @f4 0x142ba0270
// src: PC_PDB_2019 0x142a2d140: fEnchantingSkillCostBase. One definition, two functions: its dynamic initializer 0x142a2d140 and its atexit
// destructor 0x142ba0270.
SettingT<GameSettingCollection> fEnchantingSkillCostBase("fEnchantingSkillCostBase", 0.005f);

// @f4 0x142ba02b0
// src: PC_PDB_2019 0x142a2d1b0: fEnchantingSkillCostMult. One definition, two functions: its dynamic initializer 0x142a2d1b0 and its atexit
// destructor 0x142ba02b0.
SettingT<GameSettingCollection> fEnchantingSkillCostMult("fEnchantingSkillCostMult", 3.0f);

// @f4 0x142ba02f0
// src: PC_PDB_2019 0x142a2d220: fEnchantingSkillCostScale. One definition, two functions: its dynamic initializer 0x142a2d220 and its atexit
// destructor 0x142ba02f0.
SettingT<GameSettingCollection> fEnchantingSkillCostScale("fEnchantingSkillCostScale", 0.5f);

// @f4 0x142ba0330
// src: PC_PDB_2019 0x142a2d290: fEnchantingSkillFactor. One definition, two functions: its dynamic initializer 0x142a2d290 and its atexit
// destructor 0x142ba0330.
SettingT<GameSettingCollection> fEnchantingSkillFactor("fEnchantingSkillFactor", 3.0f);

// @f4 0x142ba0370
// src: PC_PDB_2019 0x142a2d300: fEnchantmentEffectPointsMult. One definition, two functions: its dynamic initializer 0x142a2d300 and its atexit
// destructor 0x142ba0370.
SettingT<GameSettingCollection> fEnchantmentEffectPointsMult("fEnchantmentEffectPointsMult", 0.4f);

// @f4 0x142ba03b0
// src: PC_PDB_2019 0x142a2d370: fEnchantmentPointsMult. One definition, two functions: its dynamic initializer 0x142a2d370 and its atexit
// destructor 0x142ba03b0.
SettingT<GameSettingCollection> fEnchantmentPointsMult("fEnchantmentPointsMult", 0.4f);

// @f4 0x142ba03f0
// src: PC_PDB_2019 0x142a2d3e0: fEssentialCompanionDeathTime. One definition, two functions: its dynamic initializer 0x142a2d3e0 and its atexit
// destructor 0x142ba03f0.
SettingT<GameSettingCollection> fEssentialCompanionDeathTime("fEssentialCompanionDeathTime", 10.0f);

// @f4 0x142ba0430
// src: PC_PDB_2019 0x142a2d450: fEssentialDeathTime. One definition, two functions: its dynamic initializer 0x142a2d450 and its atexit
// destructor 0x142ba0430.
SettingT<GameSettingCollection> fEssentialDeathTime("fEssentialDeathTime", 30.0f);

// @f4 0x142ba0470
// src: PC_PDB_2019 0x142a2d4c0: fEssentialHealthPercentReGain. One definition, two functions: its dynamic initializer 0x142a2d4c0 and its atexit
// destructor 0x142ba0470.
SettingT<GameSettingCollection> fEssentialHealthPercentReGain("fEssentialHealthPercentReGain", 0.3f);

// @f4 0x142ba04b0
// src: PC_PDB_2019 0x142a2d530: fEssentialStimpakTime. One definition, two functions: its dynamic initializer 0x142a2d530 and its atexit
// destructor 0x142ba04b0.
SettingT<GameSettingCollection> fEssentialStimpakTime("fEssentialStimpakTime", 2.0f);

// @f4 0x142ba04f0
// src: PC_PDB_2019 0x142a2d5a0: fExplosionDecalMinObjectSize. One definition, two functions: its dynamic initializer 0x142a2d5a0 and its atexit
// destructor 0x142ba04f0.
SettingT<GameSettingCollection> fExplosionDecalMinObjectSize("fExplosionDecalMinObjectSize", 64.0f);

// @f4 0x142ba0530
// src: PC_PDB_2019 0x142a2d610: fExplosionForceClutterUpBias. One definition, two functions: its dynamic initializer 0x142a2d610 and its atexit
// destructor 0x142ba0530.
SettingT<GameSettingCollection> fExplosionForceClutterUpBias("fExplosionForceClutterUpBias", 0.5f);

// @f4 0x142ba0570
// src: PC_PDB_2019 0x142a2d680: fExplosionForceKnockdownMinimum. One definition, two functions: its dynamic initializer 0x142a2d680 and its atexit
// destructor 0x142ba0570.
SettingT<GameSettingCollection> fExplosionForceKnockdownMinimum("fExplosionForceKnockdownMinimum", 0.15f);

// @f4 0x142ba05b0
// src: PC_PDB_2019 0x142a2d6f0: fExplosionForceMultAngular. One definition, two functions: its dynamic initializer 0x142a2d6f0 and its atexit
// destructor 0x142ba05b0.
SettingT<GameSettingCollection> fExplosionForceMultAngular("fExplosionForceMultAngular", 1.0f);

// @f4 0x142ba05f0
// src: PC_PDB_2019 0x142a2d760: fExplosionForceMultLinear. One definition, two functions: its dynamic initializer 0x142a2d760 and its atexit
// destructor 0x142ba05f0.
SettingT<GameSettingCollection> fExplosionForceMultLinear("fExplosionForceMultLinear", 1.0f);

// @f4 0x142ba0630
// src: PC_PDB_2019 0x142a2d7d0: fExplosionImageSpaceSwapPower. One definition, two functions: its dynamic initializer 0x142a2d7d0 and its atexit
// destructor 0x142ba0630.
SettingT<GameSettingCollection> fExplosionImageSpaceSwapPower("fExplosionImageSpaceSwapPower", 0.6f);

// @f4 0x142ba0670
// src: PC_PDB_2019 0x142a2d840: fExplosionKnockStateExplodeDownTime. One definition, two functions: its dynamic initializer 0x142a2d840 and its atexit
// destructor 0x142ba0670.
SettingT<GameSettingCollection> fExplosionKnockStateExplodeDownTime("fExplosionKnockStateExplodeDownTime", 15.0f);

// @f4 0x142ba06b0
// src: PC_PDB_2019 0x142a2d8b0: fExplosionLOSBuffer. One definition, two functions: its dynamic initializer 0x142a2d8b0 and its atexit
// destructor 0x142ba06b0.
SettingT<GameSettingCollection> fExplosionLOSBuffer("fExplosionLOSBuffer", 3.0f);

// @f4 0x142ba06f0
// src: PC_PDB_2019 0x142a2d920: fExplosionLOSBufferDistance. One definition, two functions: its dynamic initializer 0x142a2d920 and its atexit
// destructor 0x142ba06f0.
SettingT<GameSettingCollection> fExplosionLOSBufferDistance("fExplosionLOSBufferDistance", 24.0f);

// @f4 0x142ba0730
// src: PC_PDB_2019 0x142a2d990: fExplosionMaxImpulse. One definition, two functions: its dynamic initializer 0x142a2d990 and its atexit
// destructor 0x142ba0730.
SettingT<GameSettingCollection> fExplosionMaxImpulse("fExplosionMaxImpulse", 8000.0f);

// @f4 0x142ba0770
// src: PC_PDB_2019 0x142a2da00: fExplosionSourceRefMult. One definition, two functions: its dynamic initializer 0x142a2da00 and its atexit
// destructor 0x142ba0770.
SettingT<GameSettingCollection> fExplosionSourceRefMult("fExplosionSourceRefMult", 1.0f);

// @f4 0x142ba07b0
// src: PC_PDB_2019 0x142a2da70: fExplosionSplashRadius. One definition, two functions: its dynamic initializer 0x142a2da70 and its atexit
// destructor 0x142ba07b0.
SettingT<GameSettingCollection> fExplosionSplashRadius("fExplosionSplashRadius", 1.0f);

// @f4 0x142ba07f0
// src: PC_PDB_2019 0x142a2dae0: fExplosionWaterRadiusRatio. One definition, two functions: its dynamic initializer 0x142a2dae0 and its atexit
// destructor 0x142ba07f0.
SettingT<GameSettingCollection> fExplosionWaterRadiusRatio("fExplosionWaterRadiusRatio", 0.75f);

// @f4 0x142ba0830
// src: PC_PDB_2019 0x142a2db50: fFallLegDamageMult. One definition, two functions: its dynamic initializer 0x142a2db50 and its atexit
// destructor 0x142ba0830.
SettingT<GameSettingCollection> fFallLegDamageMult("fFallLegDamageMult", 0.5f);

// @f4 0x142ba0870
// src: PC_PDB_2019 0x142a2dbc0: fFastTravelSpeedMult. One definition, two functions: its dynamic initializer 0x142a2dbc0 and its atexit
// destructor 0x142ba0870.
SettingT<GameSettingCollection> fFastTravelSpeedMult("fFastTravelSpeedMult", 1.0f);

// @f4 0x142ba08b0
// src: PC_PDB_2019 0x142a2dc30: fFeetUnderwaterThreshold. One definition, two functions: its dynamic initializer 0x142a2dc30 and its atexit
// destructor 0x142ba08b0.
SettingT<GameSettingCollection> fFeetUnderwaterThreshold("fFeetUnderwaterThreshold", 0.3f);

// @f4 0x142ba08f0
// src: PC_PDB_2019 0x142a2dca0: fGameOutofDialogueCameraMenuTimer. One definition, two functions: its dynamic initializer 0x142a2dca0 and its atexit
// destructor 0x142ba08f0.
SettingT<GameSettingCollection> fGameOutofDialogueCameraMenuTimer("fGameOutofDialogueCameraMenuTimer", 0.1f);

// @f4 0x142ba0930
// src: PC_PDB_2019 0x142a2dd10: fGameOutofDialogueMenuTimer. One definition, two functions: its dynamic initializer 0x142a2dd10 and its atexit
// destructor 0x142ba0930.
SettingT<GameSettingCollection> fGameOutofDialogueMenuTimer("fGameOutofDialogueMenuTimer", 25.0f);

// @f4 0x142ba0970
// src: PC_PDB_2019 0x142a2dd80: fGameplayImpulseMinMass. One definition, two functions: its dynamic initializer 0x142a2dd80 and its atexit
// destructor 0x142ba0970.
SettingT<GameSettingCollection> fGameplayImpulseMinMass("fGameplayImpulseMinMass", 5.0f);

// @f4 0x142ba09b0
// src: PC_PDB_2019 0x142a2ddf0: fGameplayImpulseMultBiped. One definition, two functions: its dynamic initializer 0x142a2ddf0 and its atexit
// destructor 0x142ba09b0.
SettingT<GameSettingCollection> fGameplayImpulseMultBiped("fGameplayImpulseMultBiped", 0.2f);

// @f4 0x142ba09f0
// src: PC_PDB_2019 0x142a2de60: fGameplayImpulseMultClutter. One definition, two functions: its dynamic initializer 0x142a2de60 and its atexit
// destructor 0x142ba09f0.
SettingT<GameSettingCollection> fGameplayImpulseMultClutter("fGameplayImpulseMultClutter", 1.0f);

// @f4 0x142ba0a30
// src: PC_PDB_2019 0x142a2ded0: fGameplayImpulseMultDebrisLarge. One definition, two functions: its dynamic initializer 0x142a2ded0 and its atexit
// destructor 0x142ba0a30.
SettingT<GameSettingCollection> fGameplayImpulseMultDebrisLarge("fGameplayImpulseMultDebrisLarge", 1.0f);

// @f4 0x142ba0a70
// src: PC_PDB_2019 0x142a2df40: fGameplayImpulseMultProp. One definition, two functions: its dynamic initializer 0x142a2df40 and its atexit
// destructor 0x142ba0a70.
SettingT<GameSettingCollection> fGameplayImpulseMultProp("fGameplayImpulseMultProp", 0.1f);

// @f4 0x142ba0ab0
// src: PC_PDB_2019 0x142a2dfb0: fGameplayImpulseMultTrap. One definition, two functions: its dynamic initializer 0x142a2dfb0 and its atexit
// destructor 0x142ba0ab0.
SettingT<GameSettingCollection> fGameplayImpulseMultTrap("fGameplayImpulseMultTrap", 0.15f);

// @f4 0x142ba0af0
// src: PC_PDB_2019 0x142a2e020: fGameplayImpulseScale. One definition, two functions: its dynamic initializer 0x142a2e020 and its atexit
// destructor 0x142ba0af0.
SettingT<GameSettingCollection> fGameplayImpulseScale("fGameplayImpulseScale", 150.0f);

// @f4 0x142ba0b30
// src: PC_PDB_2019 0x142a2e090: fGameplaySpeakingEmotionMaxChangeValue. One definition, two functions: its dynamic initializer 0x142a2e090 and its atexit
// destructor 0x142ba0b30.
SettingT<GameSettingCollection> fGameplaySpeakingEmotionMaxChangeValue("fGameplaySpeakingEmotionMaxChangeValue", 1.5f);

// @f4 0x142ba0b70
// src: PC_PDB_2019 0x142a2e100: fGameplaySpeakingEmotionMinChangeValue. One definition, two functions: its dynamic initializer 0x142a2e100 and its atexit
// destructor 0x142ba0b70.
SettingT<GameSettingCollection> fGameplaySpeakingEmotionMinChangeValue("fGameplaySpeakingEmotionMinChangeValue", 0.0f);

// @f4 0x142ba0bb0
// src: PC_PDB_2019 0x142a2e170: fGameplayVoiceFilePadding. One definition, two functions: its dynamic initializer 0x142a2e170 and its atexit
// destructor 0x142ba0bb0.
SettingT<GameSettingCollection> fGameplayVoiceFilePadding("fGameplayVoiceFilePadding", 0.0f);

// @f4 0x142ba0bf0
// src: PC_PDB_2019 0x142a2e1e0: fGameplayiSpeakingEmotionMaxDeltaChange. One definition, two functions: its dynamic initializer 0x142a2e1e0 and its atexit
// destructor 0x142ba0bf0.
SettingT<GameSettingCollection> fGameplayiSpeakingEmotionMaxDeltaChange("fGameplayiSpeakingEmotionMaxDeltaChange", 30.0f);

// @f4 0x142ba0c30
// src: PC_PDB_2019 0x142a2e250: fGameplayiSpeakingEmotionMinDeltaChange. One definition, two functions: its dynamic initializer 0x142a2e250 and its atexit
// destructor 0x142ba0c30.
SettingT<GameSettingCollection> fGameplayiSpeakingEmotionMinDeltaChange("fGameplayiSpeakingEmotionMinDeltaChange", 30.0f);

// @f4 0x142ba0c70
// src: PC_PDB_2019 0x142a2e2c0: fGrabMaxWeightRunning. One definition, two functions: its dynamic initializer 0x142a2e2c0 and its atexit
// destructor 0x142ba0c70.
SettingT<GameSettingCollection> fGrabMaxWeightRunning("fGrabMaxWeightRunning", 50.0f);

// @f4 0x142ba0cb0
// src: PC_PDB_2019 0x142a2e330: fGrabMaxWeightWalking. One definition, two functions: its dynamic initializer 0x142a2e330 and its atexit
// destructor 0x142ba0cb0.
SettingT<GameSettingCollection> fGrabMaxWeightWalking("fGrabMaxWeightWalking", 100.0f);

// @f4 0x142ba0cf0
// src: PC_PDB_2019 0x142a2e3a0: fHackingExperienceBase. One definition, two functions: its dynamic initializer 0x142a2e3a0 and its atexit
// destructor 0x142ba0cf0.
SettingT<GameSettingCollection> fHackingExperienceBase("fHackingExperienceBase", 10.0f);

// @f4 0x142ba0d30
// src: PC_PDB_2019 0x142a2e410: fHazardDropMaxDistance. One definition, two functions: its dynamic initializer 0x142a2e410 and its atexit
// destructor 0x142ba0d30.
SettingT<GameSettingCollection> fHazardDropMaxDistance("fHazardDropMaxDistance", 1024.0f);

// @f4 0x142ba0d70
// src: PC_PDB_2019 0x142a2e480: fHorseMountOffsetX. One definition, two functions: its dynamic initializer 0x142a2e480 and its atexit
// destructor 0x142ba0d70.
SettingT<GameSettingCollection> fHorseMountOffsetX("fHorseMountOffsetX", -63.479f);

// @f4 0x142ba0db0
// src: PC_PDB_2019 0x142a2e4f0: fHorseMountOffsetY. One definition, two functions: its dynamic initializer 0x142a2e4f0 and its atexit
// destructor 0x142ba0db0.
SettingT<GameSettingCollection> fHorseMountOffsetY("fHorseMountOffsetY", 0.0f);

// @f4 0x142ba0df0
// src: PC_PDB_2019 0x142a2e560: fHostileActorExteriorDistance. One definition, two functions: its dynamic initializer 0x142a2e560 and its atexit
// destructor 0x142ba0df0.
SettingT<GameSettingCollection> fHostileActorExteriorDistance("fHostileActorExteriorDistance", 3000.0f);

// @f4 0x142ba0e30
// src: PC_PDB_2019 0x142a2e5d0: fHostileActorInteriorDistance. One definition, two functions: its dynamic initializer 0x142a2e5d0 and its atexit
// destructor 0x142ba0e30.
SettingT<GameSettingCollection> fHostileActorInteriorDistance("fHostileActorInteriorDistance", 2000.0f);

// @f4 0x142ba0e70
// src: PC_PDB_2019 0x142a2e640: fHostileFlyingActorExteriorDistance. One definition, two functions: its dynamic initializer 0x142a2e640 and its atexit
// destructor 0x142ba0e70.
SettingT<GameSettingCollection> fHostileFlyingActorExteriorDistance("fHostileFlyingActorExteriorDistance", 15000.0f);

// @f4 0x142ba0eb0
// src: PC_PDB_2019 0x142a2e6b0: fImpactShaderMaxDistance. One definition, two functions: its dynamic initializer 0x142a2e6b0 and its atexit
// destructor 0x142ba0eb0.
SettingT<GameSettingCollection> fImpactShaderMaxDistance("fImpactShaderMaxDistance", 5000.0f);

// @f4 0x142ba0ef0
// src: PC_PDB_2019 0x142a2e720: fImpactShaderMaxMagnitude. One definition, two functions: its dynamic initializer 0x142a2e720 and its atexit
// destructor 0x142ba0ef0.
SettingT<GameSettingCollection> fImpactShaderMaxMagnitude("fImpactShaderMaxMagnitude", 5.0f);

// @f4 0x142ba0f30
// src: PC_PDB_2019 0x142a2e790: fImpactShaderMinMagnitude. One definition, two functions: its dynamic initializer 0x142a2e790 and its atexit
// destructor 0x142ba0f30.
SettingT<GameSettingCollection> fImpactShaderMinMagnitude("fImpactShaderMinMagnitude", 0.1f);

// @f4 0x142ba0f70
// src: PC_PDB_2019 0x142a2e800: fItemRepairCostMult. One definition, two functions: its dynamic initializer 0x142a2e800 and its atexit
// destructor 0x142ba0f70.
SettingT<GameSettingCollection> fItemRepairCostMult("fItemRepairCostMult", 1.0f);

// @f4 0x142ba0fb0
// src: PC_PDB_2019 0x142a2e870: fJumpDoubleMult. One definition, two functions: its dynamic initializer 0x142a2e870 and its atexit
// destructor 0x142ba0fb0.
SettingT<GameSettingCollection> fJumpDoubleMult("fJumpDoubleMult", 0.5f);

// @f4 0x142ba0ff0
// src: PC_PDB_2019 0x142a2e8e0: fJumpFallHeightExponent. One definition, two functions: its dynamic initializer 0x142a2e8e0 and its atexit
// destructor 0x142ba0ff0.
SettingT<GameSettingCollection> fJumpFallHeightExponent("fJumpFallHeightExponent", 1.65f);

// @f4 0x142ba1030
// src: PC_PDB_2019 0x142a2e950: fJumpFallHeightExponentNPC. One definition, two functions: its dynamic initializer 0x142a2e950 and its atexit
// destructor 0x142ba1030.
SettingT<GameSettingCollection> fJumpFallHeightExponentNPC("fJumpFallHeightExponentNPC", 1.65f);

// @f4 0x142ba1070
// src: PC_PDB_2019 0x142a2e9c0: fJumpFallHeightMin. One definition, two functions: its dynamic initializer 0x142a2e9c0 and its atexit
// destructor 0x142ba1070.
SettingT<GameSettingCollection> fJumpFallHeightMin("fJumpFallHeightMin", 600.0f);

// @f4 0x142ba10b0
// src: PC_PDB_2019 0x142a2ea30: fJumpFallHeightMinNPC. One definition, two functions: its dynamic initializer 0x142a2ea30 and its atexit
// destructor 0x142ba10b0.
SettingT<GameSettingCollection> fJumpFallHeightMinNPC("fJumpFallHeightMinNPC", 300.0f);

// @f4 0x142ba10f0
// src: PC_PDB_2019 0x142a2eaa0: fJumpFallHeightMult. One definition, two functions: its dynamic initializer 0x142a2eaa0 and its atexit
// destructor 0x142ba10f0.
SettingT<GameSettingCollection> fJumpFallHeightMult("fJumpFallHeightMult", 0.1f);

// @f4 0x142ba1130
// src: PC_PDB_2019 0x142a2eb10: fJumpFallHeightMultNPC. One definition, two functions: its dynamic initializer 0x142a2eb10 and its atexit
// destructor 0x142ba1130.
SettingT<GameSettingCollection> fJumpFallHeightMultNPC("fJumpFallHeightMultNPC", 0.1f);

// @f4 0x142ba1170
// src: PC_PDB_2019 0x142a2eb80: fJumpFallRiderMult. One definition, two functions: its dynamic initializer 0x142a2eb80 and its atexit
// destructor 0x142ba1170.
SettingT<GameSettingCollection> fJumpFallRiderMult("fJumpFallRiderMult", 0.0f);

// @f4 0x142ba11b0
// src: PC_PDB_2019 0x142a2ebf0: fJumpFallSkillBase. One definition, two functions: its dynamic initializer 0x142a2ebf0 and its atexit
// destructor 0x142ba11b0.
SettingT<GameSettingCollection> fJumpFallSkillBase("fJumpFallSkillBase", 1.25f);

// @f4 0x142ba11f0
// src: PC_PDB_2019 0x142a2ec60: fJumpFallSkillMult. One definition, two functions: its dynamic initializer 0x142a2ec60 and its atexit
// destructor 0x142ba11f0.
SettingT<GameSettingCollection> fJumpFallSkillMult("fJumpFallSkillMult", -0.01f);

// @f4 0x142ba1230
// src: PC_PDB_2019 0x142a2ecd0: fJumpFallVelocityMin. One definition, two functions: its dynamic initializer 0x142a2ecd0 and its atexit
// destructor 0x142ba1230.
SettingT<GameSettingCollection> fJumpFallVelocityMin("fJumpFallVelocityMin", 600.0f);

// @f4 0x142ba1270
// src: PC_PDB_2019 0x142a2ed40: fJumpHeightMin. One definition, two functions: its dynamic initializer 0x142a2ed40 and its atexit
// destructor 0x142ba1270.
SettingT<GameSettingCollection> fJumpHeightMin("fJumpHeightMin", 64.0f);

// @f4 0x142ba12b0
// src: PC_PDB_2019 0x142a2edb0: fJumpMoveBase. One definition, two functions: its dynamic initializer 0x142a2edb0 and its atexit
// destructor 0x142ba12b0.
SettingT<GameSettingCollection> fJumpMoveBase("fJumpMoveBase", 0.0f);

// @f4 0x142ba12f0
// src: PC_PDB_2019 0x142a2ee20: fJumpMoveMult. One definition, two functions: its dynamic initializer 0x142a2ee20 and its atexit
// destructor 0x142ba12f0.
SettingT<GameSettingCollection> fJumpMoveMult("fJumpMoveMult", 0.3f);

// @f4 0x142ba1330
// src: PC_PDB_2019 0x142a2ee90: fJumpSwimmingMult. One definition, two functions: its dynamic initializer 0x142a2ee90 and its atexit
// destructor 0x142ba1330.
SettingT<GameSettingCollection> fJumpSwimmingMult("fJumpSwimmingMult", 2.0f);

// @f4 0x142ba1370
// src: PC_PDB_2019 0x142a2ef00: fLethalFatigue. One definition, two functions: its dynamic initializer 0x142a2ef00 and its atexit
// destructor 0x142ba1370.
SettingT<GameSettingCollection> fLethalFatigue("fLethalFatigue", 1000.0f);

// @f4 0x142ba13b0
// src: PC_PDB_2019 0x142a2ef70: fLethalRads. One definition, two functions: its dynamic initializer 0x142a2ef70 and its atexit
// destructor 0x142ba13b0.
SettingT<GameSettingCollection> fLethalRads("fLethalRads", 1000.0f);

// @f4 0x142ba13f0
// src: PC_PDB_2019 0x142a2efe0: fLockMaxChance. One definition, two functions: its dynamic initializer 0x142a2efe0 and its atexit
// destructor 0x142ba13f0.
SettingT<GameSettingCollection> fLockMaxChance("fLockMaxChance", 1.0f);

// @f4 0x142ba1430
// src: PC_PDB_2019 0x142a2f050: fLockMinChance. One definition, two functions: its dynamic initializer 0x142a2f050 and its atexit
// destructor 0x142ba1430.
SettingT<GameSettingCollection> fLockMinChance("fLockMinChance", 0.0f);

// @f4 0x142ba1470
// src: PC_PDB_2019 0x142a2f0c0: fLockSkillBase. One definition, two functions: its dynamic initializer 0x142a2f0c0 and its atexit
// destructor 0x142ba1470.
SettingT<GameSettingCollection> fLockSkillBase("fLockSkillBase", 0.0f);

// @f4 0x142ba14b0
// src: PC_PDB_2019 0x142a2f130: fLockSkillMult. One definition, two functions: its dynamic initializer 0x142a2f130 and its atexit
// destructor 0x142ba14b0.
SettingT<GameSettingCollection> fLockSkillMult("fLockSkillMult", 12.0f);

// @f4 0x142ba14f0
// src: PC_PDB_2019 0x142a2f1a0: fLockpickBreakAdept. One definition, two functions: its dynamic initializer 0x142a2f1a0 and its atexit
// destructor 0x142ba14f0.
SettingT<GameSettingCollection> fLockpickBreakAdept("fLockpickBreakAdept", 0.75f);

// @f4 0x142ba1530
// src: PC_PDB_2019 0x142a2f210: fLockpickBreakApprentice. One definition, two functions: its dynamic initializer 0x142a2f210 and its atexit
// destructor 0x142ba1530.
SettingT<GameSettingCollection> fLockpickBreakApprentice("fLockpickBreakApprentice", 1.0f);

// @f4 0x142ba1570
// src: PC_PDB_2019 0x142a2f280: fLockpickBreakExpert. One definition, two functions: its dynamic initializer 0x142a2f280 and its atexit
// destructor 0x142ba1570.
SettingT<GameSettingCollection> fLockpickBreakExpert("fLockpickBreakExpert", 0.5f);

// @f4 0x142ba15b0
// src: PC_PDB_2019 0x142a2f2f0: fLockpickBreakMaster. One definition, two functions: its dynamic initializer 0x142a2f2f0 and its atexit
// destructor 0x142ba15b0.
SettingT<GameSettingCollection> fLockpickBreakMaster("fLockpickBreakMaster", 0.25f);

// @f4 0x142ba15f0
// src: PC_PDB_2019 0x142a2f360: fLockpickBreakSkillBase. One definition, two functions: its dynamic initializer 0x142a2f360 and its atexit
// destructor 0x142ba15f0.
SettingT<GameSettingCollection> fLockpickBreakSkillBase("fLockpickBreakSkillBase", 1.0f);

// @f4 0x142ba1630
// src: PC_PDB_2019 0x142a2f3d0: fLockpickBreakSkillMult. One definition, two functions: its dynamic initializer 0x142a2f3d0 and its atexit
// destructor 0x142ba1630.
SettingT<GameSettingCollection> fLockpickBreakSkillMult("fLockpickBreakSkillMult", 0.005f);

// @f4 0x142ba1670
// src: PC_PDB_2019 0x142a2f440: fLockpickBrokenPicksMult. One definition, two functions: its dynamic initializer 0x142a2f440 and its atexit
// destructor 0x142ba1670.
SettingT<GameSettingCollection> fLockpickBrokenPicksMult("fLockpickBrokenPicksMult", 5.0f);

// @f4 0x142ba16b0
// src: PC_PDB_2019 0x142a2f4b0: fLockpickSkillPartialPickBase. One definition, two functions: its dynamic initializer 0x142a2f4b0 and its atexit
// destructor 0x142ba16b0.
SettingT<GameSettingCollection> fLockpickSkillPartialPickBase("fLockpickSkillPartialPickBase", 1.0f);

// @f4 0x142ba16f0
// src: PC_PDB_2019 0x142a2f520: fLockpickSkillPartialPickMult. One definition, two functions: its dynamic initializer 0x142a2f520 and its atexit
// destructor 0x142ba16f0.
SettingT<GameSettingCollection> fLockpickSkillPartialPickMult("fLockpickSkillPartialPickMult", 0.0f);

// @f4 0x142ba1730
// src: PC_PDB_2019 0x142a2f590: fLockpickSkillSweetSpotBase. One definition, two functions: its dynamic initializer 0x142a2f590 and its atexit
// destructor 0x142ba1730.
SettingT<GameSettingCollection> fLockpickSkillSweetSpotBase("fLockpickSkillSweetSpotBase", 0.82f);

// @f4 0x142ba1770
// src: PC_PDB_2019 0x142a2f600: fLockpickSkillSweetSpotMult. One definition, two functions: its dynamic initializer 0x142a2f600 and its atexit
// destructor 0x142ba1770.
SettingT<GameSettingCollection> fLockpickSkillSweetSpotMult("fLockpickSkillSweetSpotMult", 0.012f);

// @f4 0x142ba17b0
// src: PC_PDB_2019 0x142a2f670: fLockpickXPRewardAverage. One definition, two functions: its dynamic initializer 0x142a2f670 and its atexit
// destructor 0x142ba17b0.
SettingT<GameSettingCollection> fLockpickXPRewardAverage("fLockpickXPRewardAverage", 40.0f);

// @f4 0x142ba17f0
// src: PC_PDB_2019 0x142a2f6e0: fLockpickXPRewardEasy. One definition, two functions: its dynamic initializer 0x142a2f6e0 and its atexit
// destructor 0x142ba17f0.
SettingT<GameSettingCollection> fLockpickXPRewardEasy("fLockpickXPRewardEasy", 30.0f);

// @f4 0x142ba1830
// src: PC_PDB_2019 0x142a2f750: fLockpickXPRewardHard. One definition, two functions: its dynamic initializer 0x142a2f750 and its atexit
// destructor 0x142ba1830.
SettingT<GameSettingCollection> fLockpickXPRewardHard("fLockpickXPRewardHard", 50.0f);

// @f4 0x142ba1870
// src: PC_PDB_2019 0x142a2f7c0: fLockpickXPRewardVeryHard. One definition, two functions: its dynamic initializer 0x142a2f7c0 and its atexit
// destructor 0x142ba1870.
SettingT<GameSettingCollection> fLockpickXPRewardVeryHard("fLockpickXPRewardVeryHard", 60.0f);

// @f4 0x142ba18b0
// src: PC_PDB_2019 0x142a2f830: fLowHealthTutorialPercentage. One definition, two functions: its dynamic initializer 0x142a2f830 and its atexit
// destructor 0x142ba18b0.
SettingT<GameSettingCollection> fLowHealthTutorialPercentage("fLowHealthTutorialPercentage", 0.25f);

// @f4 0x142ba18f0
// src: PC_PDB_2019 0x142a2f8a0: fLowLevelNPCBaseHealthMult. One definition, two functions: its dynamic initializer 0x142a2f8a0 and its atexit
// destructor 0x142ba18f0.
SettingT<GameSettingCollection> fLowLevelNPCBaseHealthMult("fLowLevelNPCBaseHealthMult", 0.25f);

// @f4 0x142ba1930
// src: PC_PDB_2019 0x142a2f910: fLowMagickaTutorialPercentage. One definition, two functions: its dynamic initializer 0x142a2f910 and its atexit
// destructor 0x142ba1930.
SettingT<GameSettingCollection> fLowMagickaTutorialPercentage("fLowMagickaTutorialPercentage", 0.25f);

// @f4 0x142ba1970
// src: PC_PDB_2019 0x142a2f980: fLowStaminaTutorialPercentage. One definition, two functions: its dynamic initializer 0x142a2f980 and its atexit
// destructor 0x142ba1970.
SettingT<GameSettingCollection> fLowStaminaTutorialPercentage("fLowStaminaTutorialPercentage", 0.25f);

// @f4 0x142ba19b0
// src: PC_PDB_2019 0x142a2fa10: fMinDistanceUseHorse. One definition, two functions: its dynamic initializer 0x142a2fa10 and its atexit
// destructor 0x142ba19b0.
SettingT<GameSettingCollection> fMinDistanceUseHorse("fMinDistanceUseHorse", 10000.0f);

// @f4 0x142ba19f0
// src: PC_PDB_2019 0x142a2fa80: fMoveCharRunBase. One definition, two functions: its dynamic initializer 0x142a2fa80 and its atexit
// destructor 0x142ba19f0.
SettingT<GameSettingCollection> fMoveCharRunBase("fMoveCharRunBase", 370.0f);

// @f4 0x142ba1a30
// src: PC_PDB_2019 0x142a2faf0: fMoveCharWalkBase. One definition, two functions: its dynamic initializer 0x142a2faf0 and its atexit
// destructor 0x142ba1a30.
SettingT<GameSettingCollection> fMoveCharWalkBase("fMoveCharWalkBase", 85.0f);

// @f4 0x142ba1a70
// src: PC_PDB_2019 0x142a2fb60: fMoveEncumEffect. One definition, two functions: its dynamic initializer 0x142a2fb60 and its atexit
// destructor 0x142ba1a70.
SettingT<GameSettingCollection> fMoveEncumEffect("fMoveEncumEffect", 0.4f);

// @f4 0x142ba1ab0
// src: PC_PDB_2019 0x142a2fbd0: fMoveEncumEffectNoWeapon. One definition, two functions: its dynamic initializer 0x142a2fbd0 and its atexit
// destructor 0x142ba1ab0.
SettingT<GameSettingCollection> fMoveEncumEffectNoWeapon("fMoveEncumEffectNoWeapon", 0.3f);

// @f4 0x142ba1af0
// src: PC_PDB_2019 0x142a2fc40: fMoveFlyRunMult. One definition, two functions: its dynamic initializer 0x142a2fc40 and its atexit
// destructor 0x142ba1af0.
SettingT<GameSettingCollection> fMoveFlyRunMult("fMoveFlyRunMult", 20.0f);

// @f4 0x142ba1b30
// src: PC_PDB_2019 0x142a2fcb0: fMoveFlyWalkMult. One definition, two functions: its dynamic initializer 0x142a2fcb0 and its atexit
// destructor 0x142ba1b30.
SettingT<GameSettingCollection> fMoveFlyWalkMult("fMoveFlyWalkMult", 50.0f);

// @f4 0x142ba1b70
// src: PC_PDB_2019 0x142a2fd20: fMoveSprintMult. One definition, two functions: its dynamic initializer 0x142a2fd20 and its atexit
// destructor 0x142ba1b70.
SettingT<GameSettingCollection> fMoveSprintMult("fMoveSprintMult", 1.3f);

// @f4 0x142ba1bb0
// src: PC_PDB_2019 0x142a2fd90: fMoveWeightFactorSpeedPercentageMin. One definition, two functions: its dynamic initializer 0x142a2fd90 and its atexit
// destructor 0x142ba1bb0.
SettingT<GameSettingCollection> fMoveWeightFactorSpeedPercentageMin("fMoveWeightFactorSpeedPercentageMin", 0.5f);

// @f4 0x142ba1bf0
// src: PC_PDB_2019 0x142a2fe00: fMoveWeightMax. One definition, two functions: its dynamic initializer 0x142a2fe00 and its atexit
// destructor 0x142ba1bf0.
SettingT<GameSettingCollection> fMoveWeightMax("fMoveWeightMax", 150.0f);

// @f4 0x142ba1c30
// src: PC_PDB_2019 0x142a2fe70: fMoveWeightMin. One definition, two functions: its dynamic initializer 0x142a2fe70 and its atexit
// destructor 0x142ba1c30.
SettingT<GameSettingCollection> fMoveWeightMin("fMoveWeightMin", 0.0f);

// @f4 0x142ba1c70
// src: PC_PDB_2019 0x142a2fee0: fNPCAttributeHealthMult. One definition, two functions: its dynamic initializer 0x142a2fee0 and its atexit
// destructor 0x142ba1c70.
SettingT<GameSettingCollection> fNPCAttributeHealthMult("fNPCAttributeHealthMult", 0.5f);

// @f4 0x142ba1cb0
// src: PC_PDB_2019 0x142a2ff50: fNPCBaseMagickaMult. One definition, two functions: its dynamic initializer 0x142a2ff50 and its atexit
// destructor 0x142ba1cb0.
SettingT<GameSettingCollection> fNPCBaseMagickaMult("fNPCBaseMagickaMult", 0.2f);

// @f4 0x142ba1cf0
// src: PC_PDB_2019 0x142a2ffc0: fNPCHealthLevelBonus. One definition, two functions: its dynamic initializer 0x142a2ffc0 and its atexit
// destructor 0x142ba1cf0.
SettingT<GameSettingCollection> fNPCHealthLevelBonus("fNPCHealthLevelBonus", 5.0f);

// @f4 0x142ba1d30
// src: PC_PDB_2019 0x142a30030: fNecksUnderwaterThreshold. One definition, two functions: its dynamic initializer 0x142a30030 and its atexit
// destructor 0x142ba1d30.
SettingT<GameSettingCollection> fNecksUnderwaterThreshold("fNeckUnderwaterThreshold", 0.875f);

// @f4 0x142ba1db0
// src: PC_PDB_2019 0x142a30110: fObjectHitH2HReach. One definition, two functions: its dynamic initializer 0x142a30110 and its atexit
// destructor 0x142ba1db0.
SettingT<GameSettingCollection> fObjectHitH2HReach("fObjectHitH2HReach", 64.0f);

// @f4 0x142ba1df0
// src: PC_PDB_2019 0x142a30180: fObjectHitTwoHandReach. One definition, two functions: its dynamic initializer 0x142a30180 and its atexit
// destructor 0x142ba1df0.
SettingT<GameSettingCollection> fObjectHitTwoHandReach("fObjectHitTwoHandReach", 112.0f);

// @f4 0x142ba1e30
namespace ns_atexit_fObjectHitWeaponReach {
// src: PC_PDB_2019 0x142a301f0: fObjectHitWeaponReach. One definition, two functions: its dynamic initializer 0x142a301f0 and its atexit
// destructor 0x142ba1e30.
SettingT<GameSettingCollection> fObjectHitWeaponReach("fObjectHitWeaponReach", 150.0f);
}   // namespace ns_atexit_fObjectHitWeaponReach

// @f4 0x142ba1e70
namespace ns_atexit_fOutOfBreathActionPointsRegenDelay {
// src: PC_PDB_2019 0x142a30260: fOutOfBreathActionPointsRegenDelay. One definition, two functions: its dynamic initializer 0x142a30260 and its atexit
// destructor 0x142ba1e70.
SettingT<GameSettingCollection> fOutOfBreathActionPointsRegenDelay("fOutOfBreathActionPointsRegenDelay", 2.0f);
}   // namespace ns_atexit_fOutOfBreathActionPointsRegenDelay

// @f4 0x142ba1eb0
namespace ns_atexit_fPCBaseHealthMult {
// src: PC_PDB_2019 0x142a302d0: fPCBaseHealthMult. One definition, two functions: its dynamic initializer 0x142a302d0 and its atexit
// destructor 0x142ba1eb0.
SettingT<GameSettingCollection> fPCBaseHealthMult("fPCBaseHealthMult", 2.0f);
}   // namespace ns_atexit_fPCBaseHealthMult

// @f4 0x142ba1ef0
// src: PC_PDB_2019 0x142a30340: fPCBaseMagickaMult. One definition, two functions: its dynamic initializer 0x142a30340 and its atexit
// destructor 0x142ba1ef0.
SettingT<GameSettingCollection> fPCBaseMagickaMult("fPCBaseMagickaMult", 0.5f);

// @f4 0x142ba1f30
namespace ns_atexit_fPCHealthLevelBonus {
// src: PC_PDB_2019 0x142a303b0: fPCHealthLevelBonus. One definition, two functions: its dynamic initializer 0x142a303b0 and its atexit
// destructor 0x142ba1f30.
SettingT<GameSettingCollection> fPCHealthLevelBonus("fPCHealthLevelBonus", 5.0f);
}   // namespace ns_atexit_fPCHealthLevelBonus

// @f4 0x142ba1f70
// src: PC_PDB_2019 0x142a30420: fPainDelay. One definition, two functions: its dynamic initializer 0x142a30420 and its atexit
// destructor 0x142ba1f70.
SettingT<GameSettingCollection> fPainDelay("fPainDelay", 1.5f);

// @f4 0x142ba1fb0
namespace ns_atexit_fPartialPickAverage {
// src: PC_PDB_2019 0x142a30490: fPartialPickAverage. One definition, two functions: its dynamic initializer 0x142a30490 and its atexit
// destructor 0x142ba1fb0.
SettingT<GameSettingCollection> fPartialPickAverage("fPartialPickAverage", 26.0f);
}   // namespace ns_atexit_fPartialPickAverage

// @f4 0x142ba1ff0
namespace ns_atexit_fPartialPickEasy {
// src: PC_PDB_2019 0x142a30500: fPartialPickEasy. One definition, two functions: its dynamic initializer 0x142a30500 and its atexit
// destructor 0x142ba1ff0.
SettingT<GameSettingCollection> fPartialPickEasy("fPartialPickEasy", 26.0f);
}   // namespace ns_atexit_fPartialPickEasy

// @f4 0x142ba2030
// src: PC_PDB_2019 0x142a30570: fPartialPickHard. One definition, two functions: its dynamic initializer 0x142a30570 and its atexit
// destructor 0x142ba2030.
SettingT<GameSettingCollection> fPartialPickHard("fPartialPickHard", 26.0f);

// @f4 0x142ba2070
// src: PC_PDB_2019 0x142a305e0: fPartialPickVeryHard. One definition, two functions: its dynamic initializer 0x142a305e0 and its atexit
// destructor 0x142ba2070.
SettingT<GameSettingCollection> fPartialPickVeryHard("fPartialPickVeryHard", 26.0f);

// @f4 0x142ba20b0
// src: PC_PDB_2019 0x142a30650: fPerkComponentRadarCheckDistance. One definition, two functions: its dynamic initializer 0x142a30650 and its atexit
// destructor 0x142ba20b0.
SettingT<GameSettingCollection> fPerkComponentRadarCheckDistance("fPerkComponentRadarCheckDistance", 192.0f);

// @f4 0x142ba20f0
// src: PC_PDB_2019 0x142a306c0: fPerkComponentRadarDeactivateDistance. One definition, two functions: its dynamic initializer 0x142a306c0 and its atexit
// destructor 0x142ba20f0.
SettingT<GameSettingCollection> fPerkComponentRadarDeactivateDistance("fPerkComponentRadarDeactivateDistance", 96.0f);

// @f4 0x142ba2130
// src: PC_PDB_2019 0x142a30730: fPerkComponentRadarVATSBrightness. One definition, two functions: its dynamic initializer 0x142a30730 and its atexit
// destructor 0x142ba2130.
SettingT<GameSettingCollection> fPerkComponentRadarVATSBrightness("fPerkComponentRadarVATSBrightness", 0.33f);

// @f4 0x142ba2170
// src: PC_PDB_2019 0x142a307a0: fPerkComponentRadarVATSBurstAmount. One definition, two functions: its dynamic initializer 0x142a307a0 and its atexit
// destructor 0x142ba2170.
SettingT<GameSettingCollection> fPerkComponentRadarVATSBurstAmount("fPerkComponentRadarVATSBurstAmount", -1.5f);

// @f4 0x142ba21b0
// src: PC_PDB_2019 0x142a30810: fPerkHeavyArmorExpertSpeedMult. One definition, two functions: its dynamic initializer 0x142a30810 and its atexit
// destructor 0x142ba21b0.
SettingT<GameSettingCollection> fPerkHeavyArmorExpertSpeedMult("fPerkHeavyArmorExpertSpeedMult", 0.5f);

// @f4 0x142ba21f0
// src: PC_PDB_2019 0x142a30880: fPerkHeavyArmorJourneymanDamageMult. One definition, two functions: its dynamic initializer 0x142a30880 and its atexit
// destructor 0x142ba21f0.
SettingT<GameSettingCollection> fPerkHeavyArmorJourneymanDamageMult("fPerkHeavyArmorJourneymanDamageMult", 0.5f);

// @f4 0x142ba2230
namespace ns_atexit_fPerkHeavyArmorMasterSpeedMult {
// src: PC_PDB_2019 0x142a308f0: fPerkHeavyArmorMasterSpeedMult. One definition, two functions: its dynamic initializer 0x142a308f0 and its atexit
// destructor 0x142ba2230.
SettingT<GameSettingCollection> fPerkHeavyArmorMasterSpeedMult("fPerkHeavyArmorMasterSpeedMult", 0.0f);
}   // namespace ns_atexit_fPerkHeavyArmorMasterSpeedMult

// @f4 0x142ba2270
// src: PC_PDB_2019 0x142a30960: fPerkHeavyArmorNoviceDamageMult. One definition, two functions: its dynamic initializer 0x142a30960 and its atexit
// destructor 0x142ba2270.
SettingT<GameSettingCollection> fPerkHeavyArmorNoviceDamageMult("fPerkHeavyArmorNoviceDamageMult", 1.5f);

// @f4 0x142ba22b0
// src: PC_PDB_2019 0x142a309d0: fPerkHeavyArmorSinkGravityMult. One definition, two functions: its dynamic initializer 0x142a309d0 and its atexit
// destructor 0x142ba22b0.
SettingT<GameSettingCollection> fPerkHeavyArmorSinkGravityMult("fPerkHeavyArmorSinkGravityMult", 15.0f);

// @f4 0x142ba22f0
// src: PC_PDB_2019 0x142a30a40: fPerkLightArmorExpertSpeedMult. One definition, two functions: its dynamic initializer 0x142a30a40 and its atexit
// destructor 0x142ba22f0.
SettingT<GameSettingCollection> fPerkLightArmorExpertSpeedMult("fPerkLightArmorExpertSpeedMult", 0.0f);

// @f4 0x142ba2330
// src: PC_PDB_2019 0x142a30ab0: fPerkLightArmorJourneymanDamageMult. One definition, two functions: its dynamic initializer 0x142a30ab0 and its atexit
// destructor 0x142ba2330.
SettingT<GameSettingCollection> fPerkLightArmorJourneymanDamageMult("fPerkLightArmorJourneymanDamageMult", 0.5f);

// @f4 0x142ba2370
// src: PC_PDB_2019 0x142a30b20: fPerkLightArmorNoviceDamageMult. One definition, two functions: its dynamic initializer 0x142a30b20 and its atexit
// destructor 0x142ba2370.
SettingT<GameSettingCollection> fPerkLightArmorNoviceDamageMult("fPerkLightArmorNoviceDamageMult", 1.5f);

// @f4 0x142ba23b0
// src: PC_PDB_2019 0x142a30b90: fPersAdmireAggr. One definition, two functions: its dynamic initializer 0x142a30b90 and its atexit
// destructor 0x142ba23b0.
SettingT<GameSettingCollection> fPersAdmireAggr("fPersAdmireAggr", -5.0f);

// @f4 0x142ba23f0
// src: PC_PDB_2019 0x142a30c00: fPersAdmireConf. One definition, two functions: its dynamic initializer 0x142a30c00 and its atexit
// destructor 0x142ba23f0.
SettingT<GameSettingCollection> fPersAdmireConf("fPersAdmireConf", 1.0f);

// @f4 0x142ba2430
// src: PC_PDB_2019 0x142a30c70: fPersAdmireEner. One definition, two functions: its dynamic initializer 0x142a30c70 and its atexit
// destructor 0x142ba2430.
SettingT<GameSettingCollection> fPersAdmireEner("fPersAdmireEner", -2.0f);

// @f4 0x142ba2470
// src: PC_PDB_2019 0x142a30ce0: fPersAdmireIntel. One definition, two functions: its dynamic initializer 0x142a30ce0 and its atexit
// destructor 0x142ba2470.
SettingT<GameSettingCollection> fPersAdmireIntel("fPersAdmireIntel", -1.0f);
