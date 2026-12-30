// Functions of shared/formulas/GamePlayFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ba24b0
// src: PC_PDB_2019 0x142a30d50: fPersAdmirePers. One definition, two functions: its dynamic initializer 0x142a30d50 and its atexit
// destructor 0x142ba24b0.
SettingT<GameSettingCollection> fPersAdmirePers("fPersAdmirePers", -1.0f);

// @f4 0x142ba24f0
// src: PC_PDB_2019 0x142a30dc0: fPersAdmireResp. One definition, two functions: its dynamic initializer 0x142a30dc0 and its atexit
// destructor 0x142ba24f0.
SettingT<GameSettingCollection> fPersAdmireResp("fPersAdmireResp", 2.0f);

// @f4 0x142ba2530
// src: PC_PDB_2019 0x142a30e30: fPersAdmireStre. One definition, two functions: its dynamic initializer 0x142a30e30 and its atexit
// destructor 0x142ba2530.
SettingT<GameSettingCollection> fPersAdmireStre("fPersAdmireStre", 1.0f);

// @f4 0x142ba2570
// src: PC_PDB_2019 0x142a30ea0: fPersAdmireWillp. One definition, two functions: its dynamic initializer 0x142a30ea0 and its atexit
// destructor 0x142ba2570.
SettingT<GameSettingCollection> fPersAdmireWillp("fPersAdmireWillp", -2.0f);

// @f4 0x142ba25b0
// src: PC_PDB_2019 0x142a30f10: fPersBoastAggr. One definition, two functions: its dynamic initializer 0x142a30f10 and its atexit
// destructor 0x142ba25b0.
SettingT<GameSettingCollection> fPersBoastAggr("fPersBoastAggr", 10.0f);

// @f4 0x142ba25f0
// src: PC_PDB_2019 0x142a30f80: fPersBoastConf. One definition, two functions: its dynamic initializer 0x142a30f80 and its atexit
// destructor 0x142ba25f0.
SettingT<GameSettingCollection> fPersBoastConf("fPersBoastConf", -2.0f);

// @f4 0x142ba2630
// src: PC_PDB_2019 0x142a30ff0: fPersBoastEner. One definition, two functions: its dynamic initializer 0x142a30ff0 and its atexit
// destructor 0x142ba2630.
SettingT<GameSettingCollection> fPersBoastEner("fPersBoastEner", -1.0f);

// @f4 0x142ba2670
// src: PC_PDB_2019 0x142a31060: fPersBoastIntel. One definition, two functions: its dynamic initializer 0x142a31060 and its atexit
// destructor 0x142ba2670.
SettingT<GameSettingCollection> fPersBoastIntel("fPersBoastIntel", 2.0f);

// @f4 0x142ba26b0
// src: PC_PDB_2019 0x142a310d0: fPersBoastPers. One definition, two functions: its dynamic initializer 0x142a310d0 and its atexit
// destructor 0x142ba26b0.
SettingT<GameSettingCollection> fPersBoastPers("fPersBoastPers", -2.0f);

// @f4 0x142ba26f0
// src: PC_PDB_2019 0x142a31140: fPersBoastResp. One definition, two functions: its dynamic initializer 0x142a31140 and its atexit
// destructor 0x142ba26f0.
SettingT<GameSettingCollection> fPersBoastResp("fPersBoastResp", 1.0f);

// @f4 0x142ba2730
// src: PC_PDB_2019 0x142a311b0: fPersBoastStre. One definition, two functions: its dynamic initializer 0x142a311b0 and its atexit
// destructor 0x142ba2730.
SettingT<GameSettingCollection> fPersBoastStre("fPersBoastStre", 1.0f);

// @f4 0x142ba2770
// src: PC_PDB_2019 0x142a31220: fPersBoastWillp. One definition, two functions: its dynamic initializer 0x142a31220 and its atexit
// destructor 0x142ba2770.
SettingT<GameSettingCollection> fPersBoastWillp("fPersBoastWillp", -1.0f);

// @f4 0x142ba27b0
// src: PC_PDB_2019 0x142a31290: fPersBullyAggr. One definition, two functions: its dynamic initializer 0x142a31290 and its atexit
// destructor 0x142ba27b0.
SettingT<GameSettingCollection> fPersBullyAggr("fPersBullyAggr", -10.0f);

// @f4 0x142ba27f0
// src: PC_PDB_2019 0x142a31300: fPersBullyConf. One definition, two functions: its dynamic initializer 0x142a31300 and its atexit
// destructor 0x142ba27f0.
SettingT<GameSettingCollection> fPersBullyConf("fPersBullyConf", 2.0f);

// @f4 0x142ba2830
// src: PC_PDB_2019 0x142a31370: fPersBullyEner. One definition, two functions: its dynamic initializer 0x142a31370 and its atexit
// destructor 0x142ba2830.
SettingT<GameSettingCollection> fPersBullyEner("fPersBullyEner", 1.0f);

// @f4 0x142ba2870
// src: PC_PDB_2019 0x142a313e0: fPersBullyIntel. One definition, two functions: its dynamic initializer 0x142a313e0 and its atexit
// destructor 0x142ba2870.
SettingT<GameSettingCollection> fPersBullyIntel("fPersBullyIntel", -1.0f);

// @f4 0x142ba28b0
// src: PC_PDB_2019 0x142a31450: fPersBullyPers. One definition, two functions: its dynamic initializer 0x142a31450 and its atexit
// destructor 0x142ba28b0.
SettingT<GameSettingCollection> fPersBullyPers("fPersBullyPers", -2.0f);

// @f4 0x142ba28f0
// src: PC_PDB_2019 0x142a314c0: fPersBullyResp. One definition, two functions: its dynamic initializer 0x142a314c0 and its atexit
// destructor 0x142ba28f0.
SettingT<GameSettingCollection> fPersBullyResp("fPersBullyResp", -1.0f);

// @f4 0x142ba2930
// src: PC_PDB_2019 0x142a31530: fPersBullyStre. One definition, two functions: its dynamic initializer 0x142a31530 and its atexit
// destructor 0x142ba2930.
SettingT<GameSettingCollection> fPersBullyStre("fPersBullyStre", 2.0f);

// @f4 0x142ba2970
// src: PC_PDB_2019 0x142a315a0: fPersBullyWillp. One definition, two functions: its dynamic initializer 0x142a315a0 and its atexit
// destructor 0x142ba2970.
SettingT<GameSettingCollection> fPersBullyWillp("fPersBullyWillp", 1.0f);

// @f4 0x142ba29b0
// src: PC_PDB_2019 0x142a31610: fPersJokeAggr. One definition, two functions: its dynamic initializer 0x142a31610 and its atexit
// destructor 0x142ba29b0.
SettingT<GameSettingCollection> fPersJokeAggr("fPersJokeAggr", 5.0f);

// @f4 0x142ba29f0
// src: PC_PDB_2019 0x142a31680: fPersJokeConf. One definition, two functions: its dynamic initializer 0x142a31680 and its atexit
// destructor 0x142ba29f0.
SettingT<GameSettingCollection> fPersJokeConf("fPersJokeConf", -1.0f);

// @f4 0x142ba2a30
// src: PC_PDB_2019 0x142a316f0: fPersJokeEner. One definition, two functions: its dynamic initializer 0x142a316f0 and its atexit
// destructor 0x142ba2a30.
SettingT<GameSettingCollection> fPersJokeEner("fPersJokeEner", 2.0f);

// @f4 0x142ba2a70
// src: PC_PDB_2019 0x142a31760: fPersJokeIntel. One definition, two functions: its dynamic initializer 0x142a31760 and its atexit
// destructor 0x142ba2a70.
SettingT<GameSettingCollection> fPersJokeIntel("fPersJokeIntel", -2.0f);

// @f4 0x142ba2ab0
// src: PC_PDB_2019 0x142a317d0: fPersJokePers. One definition, two functions: its dynamic initializer 0x142a317d0 and its atexit
// destructor 0x142ba2ab0.
SettingT<GameSettingCollection> fPersJokePers("fPersJokePers", 1.0f);

// @f4 0x142ba2af0
// src: PC_PDB_2019 0x142a31840: fPersJokeResp. One definition, two functions: its dynamic initializer 0x142a31840 and its atexit
// destructor 0x142ba2af0.
SettingT<GameSettingCollection> fPersJokeResp("fPersJokeResp", -2.0f);

// @f4 0x142ba2b30
// src: PC_PDB_2019 0x142a318b0: fPersJokeStre. One definition, two functions: its dynamic initializer 0x142a318b0 and its atexit
// destructor 0x142ba2b30.
SettingT<GameSettingCollection> fPersJokeStre("fPersJokeStre", 1.0f);

// @f4 0x142ba2b70
// src: PC_PDB_2019 0x142a31920: fPersJokeWillp. One definition, two functions: its dynamic initializer 0x142a31920 and its atexit
// destructor 0x142ba2b70.
SettingT<GameSettingCollection> fPersJokeWillp("fPersJokeWillp", 2.0f);

// @f4 0x142ba2bb0
// src: PC_PDB_2019 0x142a31990: fPersuasionAccuracyMaxDisposition. One definition, two functions: its dynamic initializer 0x142a31990 and its atexit
// destructor 0x142ba2bb0.
SettingT<GameSettingCollection> fPersuasionAccuracyMaxDisposition("fPersuasionAccuracyMaxDisposition", 1.0f);

// @f4 0x142ba2bf0
// src: PC_PDB_2019 0x142a31a00: fPersuasionAccuracyMaxSelect. One definition, two functions: its dynamic initializer 0x142a31a00 and its atexit
// destructor 0x142ba2bf0.
SettingT<GameSettingCollection> fPersuasionAccuracyMaxSelect("fPersuasionAccuracyMaxSelect", 100.0f);

// @f4 0x142ba2c30
// src: PC_PDB_2019 0x142a31a70: fPersuasionAccuracyMinDisposition. One definition, two functions: its dynamic initializer 0x142a31a70 and its atexit
// destructor 0x142ba2c30.
SettingT<GameSettingCollection> fPersuasionAccuracyMinDisposition("fPersuasionAccuracyMinDispostion", 0.05f);

// @f4 0x142ba2c70
// src: PC_PDB_2019 0x142a31ae0: fPersuasionAccuracyMinSelect. One definition, two functions: its dynamic initializer 0x142a31ae0 and its atexit
// destructor 0x142ba2c70.
SettingT<GameSettingCollection> fPersuasionAccuracyMinSelect("fPersuasionAccuracyMinSelect", 0.0f);

// @f4 0x142ba2cb0
// src: PC_PDB_2019 0x142a31b50: fPersuasionBaseValueMaxDisposition. One definition, two functions: its dynamic initializer 0x142a31b50 and its atexit
// destructor 0x142ba2cb0.
SettingT<GameSettingCollection> fPersuasionBaseValueMaxDisposition("fPersuasionBaseValueMaxDisposition", 5.0f);

// @f4 0x142ba2cf0
// src: PC_PDB_2019 0x142a31bc0: fPersuasionBaseValueMaxSelect. One definition, two functions: its dynamic initializer 0x142a31bc0 and its atexit
// destructor 0x142ba2cf0.
SettingT<GameSettingCollection> fPersuasionBaseValueMaxSelect("fPersuasionBaseValueMaxSelect", 100.0f);

// @f4 0x142ba2d30
// src: PC_PDB_2019 0x142a31c30: fPersuasionBaseValueMinDisposition. One definition, two functions: its dynamic initializer 0x142a31c30 and its atexit
// destructor 0x142ba2d30.
SettingT<GameSettingCollection> fPersuasionBaseValueMinDisposition("fPersuasionBaseValueMinDispostion", 0.4f);

// @f4 0x142ba2d70
// src: PC_PDB_2019 0x142a31ca0: fPersuasionBaseValueMinSelect. One definition, two functions: its dynamic initializer 0x142a31ca0 and its atexit
// destructor 0x142ba2d70.
SettingT<GameSettingCollection> fPersuasionBaseValueMinSelect("fPersuasionBaseValueMinSelect", 0.0f);

// @f4 0x142ba2db0
// src: PC_PDB_2019 0x142a31d10: fPersuasionBaseValueShape. One definition, two functions: its dynamic initializer 0x142a31d10 and its atexit
// destructor 0x142ba2db0.
SettingT<GameSettingCollection> fPersuasionBaseValueShape("fPersuasionBaseValueShape", 14.5f);

// @f4 0x142ba2df0
// src: PC_PDB_2019 0x142a31d80: fPersuasionMaxDisposition. One definition, two functions: its dynamic initializer 0x142a31d80 and its atexit
// destructor 0x142ba2df0.
SettingT<GameSettingCollection> fPersuasionMaxDisposition("fPersuasionMaxDisposition", 50.0f);

// @f4 0x142ba2e30
// src: PC_PDB_2019 0x142a31df0: fPersuasionMaxInput. One definition, two functions: its dynamic initializer 0x142a31df0 and its atexit
// destructor 0x142ba2e30.
SettingT<GameSettingCollection> fPersuasionMaxInput("fPersuasionMaxInput", 100.0f);

// @f4 0x142ba2e70
// src: PC_PDB_2019 0x142a31e60: fPersuasionMaxSelect. One definition, two functions: its dynamic initializer 0x142a31e60 and its atexit
// destructor 0x142ba2e70.
SettingT<GameSettingCollection> fPersuasionMaxSelect("fPersuasionMaxSelect", 100.0f);

// @f4 0x142ba2eb0
// src: PC_PDB_2019 0x142a31ed0: fPersuasionMinDisposition. One definition, two functions: its dynamic initializer 0x142a31ed0 and its atexit
// destructor 0x142ba2eb0.
SettingT<GameSettingCollection> fPersuasionMinDisposition("fPersuasionMinDispostion", 5.0f);

// @f4 0x142ba2ef0
// src: PC_PDB_2019 0x142a31f40: fPersuasionMinInput. One definition, two functions: its dynamic initializer 0x142a31f40 and its atexit
// destructor 0x142ba2ef0.
SettingT<GameSettingCollection> fPersuasionMinInput("fPersuasionMinInput", 0.0f);

// @f4 0x142ba2f30
// src: PC_PDB_2019 0x142a31fb0: fPersuasionMinPercentCircle. One definition, two functions: its dynamic initializer 0x142a31fb0 and its atexit
// destructor 0x142ba2f30.
SettingT<GameSettingCollection> fPersuasionMinPercentCircle("fPersuasionMinPercentCircle", 25.0f);

// @f4 0x142ba2f70
// src: PC_PDB_2019 0x142a32020: fPersuasionMinSelect. One definition, two functions: its dynamic initializer 0x142a32020 and its atexit
// destructor 0x142ba2f70.
SettingT<GameSettingCollection> fPersuasionMinSelect("fPersuasionMinSelect", 0.0f);

// @f4 0x142ba2fb0
// src: PC_PDB_2019 0x142a32090: fPersuasionShape. One definition, two functions: its dynamic initializer 0x142a32090 and its atexit
// destructor 0x142ba2fb0.
SettingT<GameSettingCollection> fPersuasionShape("fPersuasionShape", 10.0f);

// @f4 0x142ba2ff0
// src: PC_PDB_2019 0x142a32100: fPickpocketSkillUsesCurve. One definition, two functions: its dynamic initializer 0x142a32100 and its atexit
// destructor 0x142ba2ff0.
SettingT<GameSettingCollection> fPickpocketSkillUsesCurve("fPickpocketSkillUsesCurve", 1.0f);

// @f4 0x142ba3030
// src: PC_PDB_2019 0x142a32170: fPlayerDetectActorValue. One definition, two functions: its dynamic initializer 0x142a32170 and its atexit
// destructor 0x142ba3030.
SettingT<GameSettingCollection> fPlayerDetectActorValue("fPlayerDetectActorValue", -35.0f);

// @f4 0x142ba3070
// src: PC_PDB_2019 0x142a321e0: fPlayerDropDistance. One definition, two functions: its dynamic initializer 0x142a321e0 and its atexit
// destructor 0x142ba3070.
SettingT<GameSettingCollection> fPlayerDropDistance("fPlayerDropDistance", 100.0f);

// @f4 0x142ba30b0
// src: PC_PDB_2019 0x142a32250: fPlayerFireWeaponEvent. One definition, two functions: its dynamic initializer 0x142a32250 and its atexit
// destructor 0x142ba30b0.
SettingT<GameSettingCollection> fPlayerFireWeaponEvent("fPlayerFireWeaponEvent", 10.0f);

// @f4 0x142ba30f0
// src: PC_PDB_2019 0x142a322c0: fPlayerFlyingMountMaxPitch. One definition, two functions: its dynamic initializer 0x142a322c0 and its atexit
// destructor 0x142ba30f0.
SettingT<GameSettingCollection> fPlayerFlyingMountMaxPitch("fPlayerFlyingMountMaxPitch", 30.0f);

// @f4 0x142ba3130
// src: PC_PDB_2019 0x142a32330: fPlayerFlyingMountMaxRoll. One definition, two functions: its dynamic initializer 0x142a32330 and its atexit
// destructor 0x142ba3130.
SettingT<GameSettingCollection> fPlayerFlyingMountMaxRoll("fPlayerFlyingMountMaxRoll", 45.0f);

// @f4 0x142ba3170
// src: PC_PDB_2019 0x142a323a0: fPlayerHealthHeartbeatFast. One definition, two functions: its dynamic initializer 0x142a323a0 and its atexit
// destructor 0x142ba3170.
SettingT<GameSettingCollection> fPlayerHealthHeartbeatFast("fPlayerHealthHeartbeatFast", 0.1f);

// @f4 0x142ba31b0
// src: PC_PDB_2019 0x142a32410: fPlayerHealthHeartbeatSlow. One definition, two functions: its dynamic initializer 0x142a32410 and its atexit
// destructor 0x142ba31b0.
SettingT<GameSettingCollection> fPlayerHealthHeartbeatSlow("fPlayerHealthHeartbeatSlow", 0.2f);

// @f4 0x142ba31f0
// src: PC_PDB_2019 0x142a32480: fPlayerMaxBlockResistance. One definition, two functions: its dynamic initializer 0x142a32480 and its atexit
// destructor 0x142ba31f0.
SettingT<GameSettingCollection> fPlayerMaxBlockResistance("fPlayerMaxBlockResistance", 100.0f);

// @f4 0x142ba3230
// src: PC_PDB_2019 0x142a324f0: fPotionGoldValueMult. One definition, two functions: its dynamic initializer 0x142a324f0 and its atexit
// destructor 0x142ba3230.
SettingT<GameSettingCollection> fPotionGoldValueMult("fPotionGoldValueMult", 1.0f);

// @f4 0x142ba3270
// src: PC_PDB_2019 0x142a32560: fPotionMortPestleMult. One definition, two functions: its dynamic initializer 0x142a32560 and its atexit
// destructor 0x142ba3270.
SettingT<GameSettingCollection> fPotionMortPestleMult("fPotionMortPestleMult", 0.25f);

// @f4 0x142ba32b0
// src: PC_PDB_2019 0x142a325d0: fPotionT1AleDurMult. One definition, two functions: its dynamic initializer 0x142a325d0 and its atexit
// destructor 0x142ba32b0.
SettingT<GameSettingCollection> fPotionT1AleDurMult("fPotionT1AleDurMult", -0.01f);

// @f4 0x142ba32f0
// src: PC_PDB_2019 0x142a32640: fPotionT1AleMagMult. One definition, two functions: its dynamic initializer 0x142a32640 and its atexit
// destructor 0x142ba32f0.
SettingT<GameSettingCollection> fPotionT1AleMagMult("fPotionT1AleMagMult", -0.01f);

// @f4 0x142ba3330
// src: PC_PDB_2019 0x142a326b0: fPotionT1CalDurMult. One definition, two functions: its dynamic initializer 0x142a326b0 and its atexit
// destructor 0x142ba3330.
SettingT<GameSettingCollection> fPotionT1CalDurMult("fPotionT1CalDurMult", 0.0025f);

// @f4 0x142ba3370
// src: PC_PDB_2019 0x142a32720: fPotionT1CalMagMult. One definition, two functions: its dynamic initializer 0x142a32720 and its atexit
// destructor 0x142ba3370.
SettingT<GameSettingCollection> fPotionT1CalMagMult("fPotionT1CalMagMult", 0.0035f);

// @f4 0x142ba33b0
// src: PC_PDB_2019 0x142a32790: fPotionT1MagMult. One definition, two functions: its dynamic initializer 0x142a32790 and its atexit
// destructor 0x142ba33b0.
SettingT<GameSettingCollection> fPotionT1MagMult("fPotionT1MagMult", 2.5f);

// @f4 0x142ba33f0
// src: PC_PDB_2019 0x142a32800: fPotionT1RetDurMult. One definition, two functions: its dynamic initializer 0x142a32800 and its atexit
// destructor 0x142ba33f0.
SettingT<GameSettingCollection> fPotionT1RetDurMult("fPotionT1RetDurMult", 0.003f);

// @f4 0x142ba3430
// src: PC_PDB_2019 0x142a32870: fPotionT1RetMagMult. One definition, two functions: its dynamic initializer 0x142a32870 and its atexit
// destructor 0x142ba3430.
SettingT<GameSettingCollection> fPotionT1RetMagMult("fPotionT1RetMagMult", 0.005f);

// @f4 0x142ba3470
// src: PC_PDB_2019 0x142a328e0: fPotionT2AleDurMult. One definition, two functions: its dynamic initializer 0x142a328e0 and its atexit
// destructor 0x142ba3470.
SettingT<GameSettingCollection> fPotionT2AleDurMult("fPotionT2AleDurMult", -0.02f);

// @f4 0x142ba34b0
// src: PC_PDB_2019 0x142a32950: fPotionT2CalDurMult. One definition, two functions: its dynamic initializer 0x142a32950 and its atexit
// destructor 0x142ba34b0.
SettingT<GameSettingCollection> fPotionT2CalDurMult("fPotionT2CalDurMult", 0.0025f);

// @f4 0x142ba34f0
// src: PC_PDB_2019 0x142a329c0: fPotionT2RetDurMult. One definition, two functions: its dynamic initializer 0x142a329c0 and its atexit
// destructor 0x142ba34f0.
SettingT<GameSettingCollection> fPotionT2RetDurMult("fPotionT2RetDurMult", 0.0035f);

// @f4 0x142ba3530
// src: PC_PDB_2019 0x142a32a30: fPotionT3AleMagMult. One definition, two functions: its dynamic initializer 0x142a32a30 and its atexit
// destructor 0x142ba3530.
SettingT<GameSettingCollection> fPotionT3AleMagMult("fPotionT3AleMagMult", -0.01f);

// @f4 0x142ba3570
// src: PC_PDB_2019 0x142a32aa0: fPotionT3CalMagMult. One definition, two functions: its dynamic initializer 0x142a32aa0 and its atexit
// destructor 0x142ba3570.
SettingT<GameSettingCollection> fPotionT3CalMagMult("fPotionT3CalMagMult", 0.003f);

// @f4 0x142ba35b0
// src: PC_PDB_2019 0x142a32b10: fPotionT3RetMagMult. One definition, two functions: its dynamic initializer 0x142a32b10 and its atexit
// destructor 0x142ba35b0.
SettingT<GameSettingCollection> fPotionT3RetMagMult("fPotionT3RetMagMult", 0.005f);

// @f4 0x142ba36b0
// src: PC_PDB_2019 0x142a32cd0: fPowerArmorPowerDrainPerActionPoint. One definition, two functions: its dynamic initializer 0x142a32cd0 and its atexit
// destructor 0x142ba36b0.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerActionPoint("fPowerArmorPowerDrainPerActionPoint", 0.5f);

// @f4 0x142ba36f0
// src: PC_PDB_2019 0x142a32d40: fPowerArmorPowerDrainPerImpactLand. One definition, two functions: its dynamic initializer 0x142a32d40 and its atexit
// destructor 0x142ba36f0.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerImpactLand("fPowerArmorPowerDrainPerImpactLand", 10.0f);

// @f4 0x142ba3730
// src: PC_PDB_2019 0x142a32db0: fPowerArmorPowerDrainPerJump. One definition, two functions: its dynamic initializer 0x142a32db0 and its atexit
// destructor 0x142ba3730.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerJump("fPowerArmorPowerDrainPerJump", 5.0f);

// @f4 0x142ba3770
// src: PC_PDB_2019 0x142a32e20: fPowerArmorPowerDrainPerMeleeAttack. One definition, two functions: its dynamic initializer 0x142a32e20 and its atexit
// destructor 0x142ba3770.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerMeleeAttack("fPowerArmorPowerDrainPerMeleeAttack", 5.0f);

// @f4 0x142ba37b0
// src: PC_PDB_2019 0x142a32e90: fPowerArmorPowerDrainPerSecondRunning. One definition, two functions: its dynamic initializer 0x142a32e90 and its atexit
// destructor 0x142ba37b0.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerSecondRunning("fPowerArmorPowerDrainPerSecondRunning", 0.5f);

// @f4 0x142ba37f0
// src: PC_PDB_2019 0x142a32f00: fReFocusOnDialogueActor. One definition, two functions: its dynamic initializer 0x142a32f00 and its atexit
// destructor 0x142ba37f0.
SettingT<GameSettingCollection> fReFocusOnDialogueActor("fReFocusOnDialogueActor", 1.0f);

// @f4 0x142ba3830
// src: PC_PDB_2019 0x142a32f70: fRechargeGoldMult. One definition, two functions: its dynamic initializer 0x142a32f70 and its atexit
// destructor 0x142ba3830.
SettingT<GameSettingCollection> fRechargeGoldMult("fRechargeGoldMult", 2.0f);

// @f4 0x142ba3870
// src: PC_PDB_2019 0x142a32fe0: fRemoveExcessDeadComplexTime. One definition, two functions: its dynamic initializer 0x142a32fe0 and its atexit
// destructor 0x142ba3870.
SettingT<GameSettingCollection> fRemoveExcessDeadComplexTime("fRemoveExcessComplexDeadTime", 2.5f);

// @f4 0x142ba38b0
// src: PC_PDB_2019 0x142a33050: fRemoveExcessDeadTime. One definition, two functions: its dynamic initializer 0x142a33050 and its atexit
// destructor 0x142ba38b0.
SettingT<GameSettingCollection> fRemoveExcessDeadTime("fRemoveExcessDeadTime", 10.0f);

// @f4 0x142ba38f0
// src: PC_PDB_2019 0x142a330c0: fRepairMax. One definition, two functions: its dynamic initializer 0x142a330c0 and its atexit
// destructor 0x142ba38f0.
SettingT<GameSettingCollection> fRepairMax("fRepairMax", 2.0f);

// @f4 0x142ba3930
// src: PC_PDB_2019 0x142a33130: fRepairMin. One definition, two functions: its dynamic initializer 0x142a33130 and its atexit
// destructor 0x142ba3930.
SettingT<GameSettingCollection> fRepairMin("fRepairMin", 0.5f);

// @f4 0x142ba3970
// src: PC_PDB_2019 0x142a331a0: fRepairScavengeMult. One definition, two functions: its dynamic initializer 0x142a331a0 and its atexit
// destructor 0x142ba3970.
SettingT<GameSettingCollection> fRepairScavengeMult("fRepairScavengeMult", 0.05f);

// @f4 0x142ba39b0
// src: PC_PDB_2019 0x142a33210: fRepairSkillBase. One definition, two functions: its dynamic initializer 0x142a33210 and its atexit
// destructor 0x142ba39b0.
SettingT<GameSettingCollection> fRepairSkillBase("fRepairSkillBase", 4.0f);

// @f4 0x142ba39f0
// src: PC_PDB_2019 0x142a33280: fRepairSkillMax. One definition, two functions: its dynamic initializer 0x142a33280 and its atexit
// destructor 0x142ba39f0.
SettingT<GameSettingCollection> fRepairSkillMax("fRepairSkillMax", 9.0f);

// @f4 0x142ba3a30
// src: PC_PDB_2019 0x142a332f0: fRumbleBlockStrength. One definition, two functions: its dynamic initializer 0x142a332f0 and its atexit
// destructor 0x142ba3a30.
SettingT<GameSettingCollection> fRumbleBlockStrength("fRumbleBlockStrength", 0.5f);

// @f4 0x142ba3a70
// src: PC_PDB_2019 0x142a33360: fRumbleBlockTime. One definition, two functions: its dynamic initializer 0x142a33360 and its atexit
// destructor 0x142ba3a70.
SettingT<GameSettingCollection> fRumbleBlockTime("fRumbleBlockTime", 0.3f);

// @f4 0x142ba3ab0
// src: PC_PDB_2019 0x142a333d0: fRumbleHitBlockedStrength. One definition, two functions: its dynamic initializer 0x142a333d0 and its atexit
// destructor 0x142ba3ab0.
SettingT<GameSettingCollection> fRumbleHitBlockedStrength("fRumbleHitBlockedStrength", 1.0f);

// @f4 0x142ba3af0
// src: PC_PDB_2019 0x142a33440: fRumbleHitBlockedTime. One definition, two functions: its dynamic initializer 0x142a33440 and its atexit
// destructor 0x142ba3af0.
SettingT<GameSettingCollection> fRumbleHitBlockedTime("fRumbleHitBlockedTime", 0.3f);

// @f4 0x142ba3b30
// src: PC_PDB_2019 0x142a334b0: fRumbleHitStrength. One definition, two functions: its dynamic initializer 0x142a334b0 and its atexit
// destructor 0x142ba3b30.
SettingT<GameSettingCollection> fRumbleHitStrength("fRumbleHitStrength", 0.5f);

// @f4 0x142ba3b70
// src: PC_PDB_2019 0x142a33520: fRumbleHitTime. One definition, two functions: its dynamic initializer 0x142a33520 and its atexit
// destructor 0x142ba3b70.
SettingT<GameSettingCollection> fRumbleHitTime("fRumbleHitTime", 0.3f);

// @f4 0x142ba3bb0
// src: PC_PDB_2019 0x142a33590: fRumblePainStrength. One definition, two functions: its dynamic initializer 0x142a33590 and its atexit
// destructor 0x142ba3bb0.
SettingT<GameSettingCollection> fRumblePainStrength("fRumblePainStrength", 0.75f);

// @f4 0x142ba3bf0
// src: PC_PDB_2019 0x142a33600: fRumblePainTime. One definition, two functions: its dynamic initializer 0x142a33600 and its atexit
// destructor 0x142ba3bf0.
SettingT<GameSettingCollection> fRumblePainTime("fRumblePainTime", 0.5f);

// @f4 0x142ba3c30
// src: PC_PDB_2019 0x142a33670: fRumbleShakeRadiusMult. One definition, two functions: its dynamic initializer 0x142a33670 and its atexit
// destructor 0x142ba3c30.
SettingT<GameSettingCollection> fRumbleShakeRadiusMult("fRumbleShakeRadiusMult", 1.0f);

// @f4 0x142ba3c70
// src: PC_PDB_2019 0x142a336e0: fRumbleShakeTimeMult. One definition, two functions: its dynamic initializer 0x142a336e0 and its atexit
// destructor 0x142ba3c70.
SettingT<GameSettingCollection> fRumbleShakeTimeMult("fRumbleShakeTimeMult", 1.0f);

// @f4 0x142ba3cb0
// src: PC_PDB_2019 0x142a33750: fRumbleStruckStrength. One definition, two functions: its dynamic initializer 0x142a33750 and its atexit
// destructor 0x142ba3cb0.
SettingT<GameSettingCollection> fRumbleStruckStrength("fRumbleStruckStrength", 0.75f);

// @f4 0x142ba3cf0
// src: PC_PDB_2019 0x142a337c0: fRumbleStruckTime. One definition, two functions: its dynamic initializer 0x142a337c0 and its atexit
// destructor 0x142ba3cf0.
SettingT<GameSettingCollection> fRumbleStruckTime("fRumbleStruckTime", 0.3f);

// @f4 0x142ba3d30
// src: PC_PDB_2019 0x142a33830: fSayOncePerDayInfoTimer. One definition, two functions: its dynamic initializer 0x142a33830 and its atexit
// destructor 0x142ba3d30.
SettingT<GameSettingCollection> fSayOncePerDayInfoTimer("fSayOncePerDayInfoTimer", 12.0f);

// @f4 0x142ba3d70
// src: PC_PDB_2019 0x142a338a0: fShouldersUnderwaterThreshold. One definition, two functions: its dynamic initializer 0x142a338a0 and its atexit
// destructor 0x142ba3d70.
SettingT<GameSettingCollection> fShouldersUnderwaterThreshold("fShouldersUnderwaterThreshold", 0.7f);

// @f4 0x142ba3db0
// src: PC_PDB_2019 0x142a33910: fSkillUsageLockPickAverage. One definition, two functions: its dynamic initializer 0x142a33910 and its atexit
// destructor 0x142ba3db0.
SettingT<GameSettingCollection> fSkillUsageLockPickAverage("fSkillUsageLockPickAverage", 3.0f);

// @f4 0x142ba3df0
// src: PC_PDB_2019 0x142a33980: fSkillUsageLockPickBroken. One definition, two functions: its dynamic initializer 0x142a33980 and its atexit
// destructor 0x142ba3df0.
SettingT<GameSettingCollection> fSkillUsageLockPickBroken("fSkillUsageLockPickBroken", 1.0f);

// @f4 0x142ba3e30
// src: PC_PDB_2019 0x142a339f0: fSkillUsageLockPickEasy. One definition, two functions: its dynamic initializer 0x142a339f0 and its atexit
// destructor 0x142ba3e30.
SettingT<GameSettingCollection> fSkillUsageLockPickEasy("fSkillUsageLockPickEasy", 2.0f);

// @f4 0x142ba3e70
// src: PC_PDB_2019 0x142a33a60: fSkillUsageLockPickHard. One definition, two functions: its dynamic initializer 0x142a33a60 and its atexit
// destructor 0x142ba3e70.
SettingT<GameSettingCollection> fSkillUsageLockPickHard("fSkillUsageLockPickHard", 4.0f);

// @f4 0x142ba3eb0
// src: PC_PDB_2019 0x142a33ad0: fSkillUsageLockPickVeryHard. One definition, two functions: its dynamic initializer 0x142a33ad0 and its atexit
// destructor 0x142ba3eb0.
SettingT<GameSettingCollection> fSkillUsageLockPickVeryHard("fSkillUsageLockPickVeryHard", 5.0f);

// @f4 0x142ba3ef0
// src: PC_PDB_2019 0x142a33b40: fSkillUsageRechargeMult. One definition, two functions: its dynamic initializer 0x142a33b40 and its atexit
// destructor 0x142ba3ef0.
SettingT<GameSettingCollection> fSkillUsageRechargeMult("fSkillUsageRechargeMult", 1.0f);

// @f4 0x142ba3f30
// src: PC_PDB_2019 0x142a33bb0: fSkillUsageSneakHidden. One definition, two functions: its dynamic initializer 0x142a33bb0 and its atexit
// destructor 0x142ba3f30.
SettingT<GameSettingCollection> fSkillUsageSneakHidden("fSkillUsageSneakHidden", 2.5f);

// @f4 0x142ba3f70
// src: PC_PDB_2019 0x142a33c20: fSkillUsageSneakPerSecond. One definition, two functions: its dynamic initializer 0x142a33c20 and its atexit
// destructor 0x142ba3f70.
SettingT<GameSettingCollection> fSkillUsageSneakPerSecond("fSkillUsageSneakPerSecond", 0.5f);

// @f4 0x142ba3fb0
// src: PC_PDB_2019 0x142a33cd0: fSmithingArmorMax. One definition, two functions: its dynamic initializer 0x142a33cd0 and its atexit
// destructor 0x142ba3fb0.
SettingT<GameSettingCollection> fSmithingArmorMax("fSmithingArmorMax", 10.0f);

// @f4 0x142ba3ff0
// src: PC_PDB_2019 0x142a33d40: fSmithingWeaponMax. One definition, two functions: its dynamic initializer 0x142a33d40 and its atexit
// destructor 0x142ba3ff0.
SettingT<GameSettingCollection> fSmithingWeaponMax("fSmithingWeaponMax", 10.0f);

// @f4 0x142ba4030
// src: PC_PDB_2019 0x142a33db0: fSpeechCraftBase. One definition, two functions: its dynamic initializer 0x142a33db0 and its atexit
// destructor 0x142ba4030.
SettingT<GameSettingCollection> fSpeechCraftBase("fSpeechCraftBase", 100.0f);

// @f4 0x142ba4070
// src: PC_PDB_2019 0x142a33e20: fSpeechCraftMult. One definition, two functions: its dynamic initializer 0x142a33e20 and its atexit
// destructor 0x142ba4070.
SettingT<GameSettingCollection> fSpeechCraftMult("fSpeechCraftMult", 1.0f);

// @f4 0x142ba40b0
// src: PC_PDB_2019 0x142a33e90: fSplashScale1. One definition, two functions: its dynamic initializer 0x142a33e90 and its atexit
// destructor 0x142ba40b0.
SettingT<GameSettingCollection> fSplashScale1("fSplashScale1", 1.0f);

// @f4 0x142ba40f0
// src: PC_PDB_2019 0x142a33f00: fSplashScale2. One definition, two functions: its dynamic initializer 0x142a33f00 and its atexit
// destructor 0x142ba40f0.
SettingT<GameSettingCollection> fSplashScale2("fSplashScale2", 0.75f);

// @f4 0x142ba4130
// src: PC_PDB_2019 0x142a33f70: fSplashScale3. One definition, two functions: its dynamic initializer 0x142a33f70 and its atexit
// destructor 0x142ba4130.
SettingT<GameSettingCollection> fSplashScale3("fSplashScale3", 0.4f);

// @f4 0x142ba4170
// src: PC_PDB_2019 0x142a33fe0: fSplashSoundHeavy. One definition, two functions: its dynamic initializer 0x142a33fe0 and its atexit
// destructor 0x142ba4170.
SettingT<GameSettingCollection> fSplashSoundHeavy("fSplashSoundHeavy", 50.0f);

// @f4 0x142ba41b0
// src: PC_PDB_2019 0x142a34050: fSplashSoundLight. One definition, two functions: its dynamic initializer 0x142a34050 and its atexit
// destructor 0x142ba41b0.
SettingT<GameSettingCollection> fSplashSoundLight("fSplashSoundLight", 5.0f);

// @f4 0x142ba41f0
// src: PC_PDB_2019 0x142a340c0: fSplashSoundMedium. One definition, two functions: its dynamic initializer 0x142a340c0 and its atexit
// destructor 0x142ba41f0.
SettingT<GameSettingCollection> fSplashSoundMedium("fSplashSoundMedium", 25.0f);

// @f4 0x142ba4230
// src: PC_PDB_2019 0x142a34130: fSplashSoundOutMult. One definition, two functions: its dynamic initializer 0x142a34130 and its atexit
// destructor 0x142ba4230.
SettingT<GameSettingCollection> fSplashSoundOutMult("fSplashSoundOutMult", 0.5f);

// @f4 0x142ba4270
// src: PC_PDB_2019 0x142a341a0: fSplashSoundTimer. One definition, two functions: its dynamic initializer 0x142a341a0 and its atexit
// destructor 0x142ba4270.
SettingT<GameSettingCollection> fSplashSoundTimer("fSplashSoundTimer", 0.25f);

// @f4 0x142ba42b0
// src: PC_PDB_2019 0x142a34210: fSplashSoundVelocityMult. One definition, two functions: its dynamic initializer 0x142a34210 and its atexit
// destructor 0x142ba42b0.
SettingT<GameSettingCollection> fSplashSoundVelocityMult("fSplashSoundVelocityMult", 0.05f);

// @f4 0x142ba42f0
// src: PC_PDB_2019 0x142a34280: fSprintActionPointsDrainMult. One definition, two functions: its dynamic initializer 0x142a34280 and its atexit
// destructor 0x142ba42f0.
SettingT<GameSettingCollection> fSprintActionPointsDrainMult("fSprintActionPointsDrainMult", 15.0f);

// @f4 0x142ba4330
// src: PC_PDB_2019 0x142a342f0: fSprintActionPointsEndBase. One definition, two functions: its dynamic initializer 0x142a342f0 and its atexit
// destructor 0x142ba4330.
SettingT<GameSettingCollection> fSprintActionPointsEndBase("fSprintActionPointsEndBase", 1.0f);

// @f4 0x142ba4370
// src: PC_PDB_2019 0x142a34360: fSprintActionPointsEndMult. One definition, two functions: its dynamic initializer 0x142a34360 and its atexit
// destructor 0x142ba4370.
SettingT<GameSettingCollection> fSprintActionPointsEndMult("fSprintActionPointsEndMult", 0.0f);

// @f4 0x142ba43b0
// src: PC_PDB_2019 0x142a343d0: fSprintActionPointsWeightBase. One definition, two functions: its dynamic initializer 0x142a343d0 and its atexit
// destructor 0x142ba43b0.
SettingT<GameSettingCollection> fSprintActionPointsWeightBase("fSprintActionPointsWeightBase", 1.0f);

// @f4 0x142ba43f0
// src: PC_PDB_2019 0x142a34440: fSprintActionPointsWeightMult. One definition, two functions: its dynamic initializer 0x142a34440 and its atexit
// destructor 0x142ba43f0.
SettingT<GameSettingCollection> fSprintActionPointsWeightMult("fSprintActionPointsWeightMult", 0.0f);

// @f4 0x142ba4430
// src: PC_PDB_2019 0x142a344b0: fSprintBatteryDrainRate. One definition, two functions: its dynamic initializer 0x142a344b0 and its atexit
// destructor 0x142ba4430.
SettingT<GameSettingCollection> fSprintBatteryDrainRate("fSprintBatteryDrainRate", 15.0f);

// @f4 0x142ba4470
// src: PC_PDB_2019 0x142a34520: fSprintEncumbranceMult. One definition, two functions: its dynamic initializer 0x142a34520 and its atexit
// destructor 0x142ba4470.
SettingT<GameSettingCollection> fSprintEncumbranceMult("fSprintEncumbranceMult", 1.0f);

// @f4 0x142ba44b0
// src: PC_PDB_2019 0x142a34590: fStatsHealthLevelMult. One definition, two functions: its dynamic initializer 0x142a34590 and its atexit
// destructor 0x142ba44b0.
SettingT<GameSettingCollection> fStatsHealthLevelMult("fStatsHealthLevelMult", 0.1f);

// @f4 0x142ba44f0
// src: PC_PDB_2019 0x142a34600: fStatsHealthStartMult. One definition, two functions: its dynamic initializer 0x142a34600 and its atexit
// destructor 0x142ba44f0.
SettingT<GameSettingCollection> fStatsHealthStartMult("fStatsHealthStartMult", 0.5f);

// @f4 0x142ba4530
// src: PC_PDB_2019 0x142a34670: fSubmergedAngularDamping. One definition, two functions: its dynamic initializer 0x142a34670 and its atexit
// destructor 0x142ba4530.
SettingT<GameSettingCollection> fSubmergedAngularDamping("fSubmergedAngularDamping", 0.75f);

// @f4 0x142ba4570
// src: PC_PDB_2019 0x142a346e0: fSubmergedLODDistance. One definition, two functions: its dynamic initializer 0x142a346e0 and its atexit
// destructor 0x142ba4570.
SettingT<GameSettingCollection> fSubmergedLODDistance("fSubmergedLODDistance", 384.0f);

// @f4 0x142ba45b0
// src: PC_PDB_2019 0x142a34750: fSubmergedLinearDampingH. One definition, two functions: its dynamic initializer 0x142a34750 and its atexit
// destructor 0x142ba45b0.
SettingT<GameSettingCollection> fSubmergedLinearDampingH("fSubmergedLinearDampingH", 2.0f);

// @f4 0x142ba45f0
// src: PC_PDB_2019 0x142a347c0: fSubmergedLinearDampingV. One definition, two functions: its dynamic initializer 0x142a347c0 and its atexit
// destructor 0x142ba45f0.
SettingT<GameSettingCollection> fSubmergedLinearDampingV("fSubmergedLinearDampingV", 4.0f);

// @f4 0x142ba4630
// src: PC_PDB_2019 0x142a34830: fSubmergedMaxSpeed. One definition, two functions: its dynamic initializer 0x142a34830 and its atexit
// destructor 0x142ba4630.
SettingT<GameSettingCollection> fSubmergedMaxSpeed("fSubmergedMaxSpeed", 2.0f);

// @f4 0x142ba4670
// src: PC_PDB_2019 0x142a348a0: fSubmergedMaxWaterDistance. One definition, two functions: its dynamic initializer 0x142a348a0 and its atexit
// destructor 0x142ba4670.
SettingT<GameSettingCollection> fSubmergedMaxWaterDistance("fSubmergedMaxWaterDistance", 48.0f);

// @f4 0x142ba46b0
// src: PC_PDB_2019 0x142a34910: fSweetSpotAverage. One definition, two functions: its dynamic initializer 0x142a34910 and its atexit
// destructor 0x142ba46b0.
SettingT<GameSettingCollection> fSweetSpotAverage("fSweetSpotAverage", 8.0f);

// @f4 0x142ba46f0
// src: PC_PDB_2019 0x142a34980: fSweetSpotEasy. One definition, two functions: its dynamic initializer 0x142a34980 and its atexit
// destructor 0x142ba46f0.
SettingT<GameSettingCollection> fSweetSpotEasy("fSweetSpotEasy", 17.0f);

// @f4 0x142ba4730
// src: PC_PDB_2019 0x142a349f0: fSweetSpotHard. One definition, two functions: its dynamic initializer 0x142a349f0 and its atexit
// destructor 0x142ba4730.
SettingT<GameSettingCollection> fSweetSpotHard("fSweetSpotHard", 5.0f);

// @f4 0x142ba4770
// src: PC_PDB_2019 0x142a34a60: fSweetSpotVeryHard. One definition, two functions: its dynamic initializer 0x142a34a60 and its atexit
// destructor 0x142ba4770.
SettingT<GameSettingCollection> fSweetSpotVeryHard("fSweetSpotVeryHard", 3.0f);

// @f4 0x142ba47b0
// src: PC_PDB_2019 0x142a34ad0: fTimerForPlayerFurnitureEnter. One definition, two functions: its dynamic initializer 0x142a34ad0 and its atexit
// destructor 0x142ba47b0.
SettingT<GameSettingCollection> fTimerForPlayerFurnitureEnter("fTimerForPlayerFurnitureEnter", 3.0f);

// @f4 0x142ba47f0
// src: PC_PDB_2019 0x142a34b40: fTorchEvaluationTimer. One definition, two functions: its dynamic initializer 0x142a34b40 and its atexit
// destructor 0x142ba47f0.
SettingT<GameSettingCollection> fTorchEvaluationTimer("fTorchEvaluationTimer", 5.0f);

// @f4 0x142ba4830
// src: PC_PDB_2019 0x142a34bb0: fTorchLightLevelInterior. One definition, two functions: its dynamic initializer 0x142a34bb0 and its atexit
// destructor 0x142ba4830.
SettingT<GameSettingCollection> fTorchLightLevelInterior("fTorchLightLevelInterior", 40.0f);

// @f4 0x142ba4870
// src: PC_PDB_2019 0x142a34c20: fTorchLightLevelMorning. One definition, two functions: its dynamic initializer 0x142a34c20 and its atexit
// destructor 0x142ba4870.
SettingT<GameSettingCollection> fTorchLightLevelMorning("fTorchLightLevelMorning", 0.6f);

// @f4 0x142ba48b0
// src: PC_PDB_2019 0x142a34c90: fTorchLightLevelNight. One definition, two functions: its dynamic initializer 0x142a34c90 and its atexit
// destructor 0x142ba48b0.
SettingT<GameSettingCollection> fTorchLightLevelNight("fTorchLightLevelNight", 1.2f);

// @f4 0x142ba48f0
// src: PC_PDB_2019 0x142a34d00: fTrainingBaseCost. One definition, two functions: its dynamic initializer 0x142a34d00 and its atexit
// destructor 0x142ba48f0.
SettingT<GameSettingCollection> fTrainingBaseCost("fTrainingBaseCost", 50.0f);

// @f4 0x142ba4930
// src: PC_PDB_2019 0x142a34d70: fTrainingMultCost. One definition, two functions: its dynamic initializer 0x142a34d70 and its atexit
// destructor 0x142ba4930.
SettingT<GameSettingCollection> fTrainingMultCost("fTrainingMultCost", 2.0f);

// @f4 0x142ba4970
// src: PC_PDB_2019 0x142a34de0: fTryTalkAnimationTimer. One definition, two functions: its dynamic initializer 0x142a34de0 and its atexit
// destructor 0x142ba4970.
SettingT<GameSettingCollection> fTryTalkAnimationTimer("fTryTalkAnimationTimer", 3.0f);

// @f4 0x142ba49b0
// src: PC_PDB_2019 0x142a34e50: fVATSCriticalChargeBase. One definition, two functions: its dynamic initializer 0x142a34e50 and its atexit
// destructor 0x142ba49b0.
SettingT<GameSettingCollection> fVATSCriticalChargeBase("fVATSCriticalChargeBase", 5.0f);

// @f4 0x142ba49f0
// src: PC_PDB_2019 0x142a34ec0: fVATSCriticalChargeBonusMult. One definition, two functions: its dynamic initializer 0x142a34ec0 and its atexit
// destructor 0x142ba49f0.
SettingT<GameSettingCollection> fVATSCriticalChargeBonusMult("fVATSCriticalChargeBonusMult", 1.0f);

// @f4 0x142ba4a30
// src: PC_PDB_2019 0x142a34f30: fVATSCriticalChargeMult. One definition, two functions: its dynamic initializer 0x142a34f30 and its atexit
// destructor 0x142ba4a30.
SettingT<GameSettingCollection> fVATSCriticalChargeMult("fVATSCriticalChargeMult", 1.5f);

// @f4 0x142ba4a70
// src: PC_PDB_2019 0x142a34fa0: fVATSSmartCameraCheckHeightMin. One definition, two functions: its dynamic initializer 0x142a34fa0 and its atexit
// destructor 0x142ba4a70.
SettingT<GameSettingCollection> fVATSSmartCameraCheckHeightMin("fVATSSmartCameraCheckHeightMin", 60.0f);

// @f4 0x142ba4ab0
// src: PC_PDB_2019 0x142a35010: fVATSSmartCameraCheckHeightOffset. One definition, two functions: its dynamic initializer 0x142a35010 and its atexit
// destructor 0x142ba4ab0.
SettingT<GameSettingCollection> fVATSSmartCameraCheckHeightOffset("fVATSSmartCameraCheckHeightOffset", -30.0f);

// @f4 0x142ba4af0
// src: PC_PDB_2019 0x142a35080: fVATSSmartCameraCheckStepCount. One definition, two functions: its dynamic initializer 0x142a35080 and its atexit
// destructor 0x142ba4af0.
SettingT<GameSettingCollection> fVATSSmartCameraCheckStepCount("fVATSSmartCameraCheckStepCount", 5.0f);

// @f4 0x142ba4b30
// src: PC_PDB_2019 0x142a350f0: fVATSSmartCameraCheckStepDistance. One definition, two functions: its dynamic initializer 0x142a350f0 and its atexit
// destructor 0x142ba4b30.
SettingT<GameSettingCollection> fVATSSmartCameraCheckStepDistance("fVATSSmartCameraCheckStepDistance", 128.0f);

// @f4 0x142ba4b70
// src: PC_PDB_2019 0x142a35160: fValueofItemForNoOwnership. One definition, two functions: its dynamic initializer 0x142a35160 and its atexit
// destructor 0x142ba4b70.
SettingT<GameSettingCollection> fValueofItemForNoOwnership("fValueofItemForNoOwnership", 45.0f);

// @f4 0x142ba4bb0
// src: PC_PDB_2019 0x142a351d0: fXPDeathRewardHealthThreshold. One definition, two functions: its dynamic initializer 0x142a351d0 and its atexit
// destructor 0x142ba4bb0.
SettingT<GameSettingCollection> fXPDeathRewardHealthThreshold("fXPDeathRewardHealthThreshold", 0.75f);

// @f4 0x142ba4bf0
// src: PC_PDB_2019 0x142a35240: fZKeyComplexHelperMinDistance. One definition, two functions: its dynamic initializer 0x142a35240 and its atexit
// destructor 0x142ba4bf0.
SettingT<GameSettingCollection> fZKeyComplexHelperMinDistance("fZKeyComplexHelperMinDistance", 6.0f);

// @f4 0x142ba4c30
// src: PC_PDB_2019 0x142a352b0: fZKeyComplexHelperScale. One definition, two functions: its dynamic initializer 0x142a352b0 and its atexit
// destructor 0x142ba4c30.
SettingT<GameSettingCollection> fZKeyComplexHelperScale("fZKeyComplexHelperScale", 2.0f);

// @f4 0x142ba4c70
// src: PC_PDB_2019 0x142a35320: fZKeyComplexHelperWeightMax. One definition, two functions: its dynamic initializer 0x142a35320 and its atexit
// destructor 0x142ba4c70.
SettingT<GameSettingCollection> fZKeyComplexHelperWeightMax("fZKeyComplexHelperWeightMax", 100.0f);

// @f4 0x142ba4cb0
// src: PC_PDB_2019 0x142a35390: fZKeyComplexHelperWeightMin. One definition, two functions: its dynamic initializer 0x142a35390 and its atexit
// destructor 0x142ba4cb0.
SettingT<GameSettingCollection> fZKeyComplexHelperWeightMin("fZKeyComplexHelperWeightMin", 0.0f);

// @f4 0x142ba4cf0
// src: PC_PDB_2019 0x142a35400: fZKeyHeavyWeight. One definition, two functions: its dynamic initializer 0x142a35400 and its atexit
// destructor 0x142ba4cf0.
SettingT<GameSettingCollection> fZKeyHeavyWeight("fZKeyHeavyWeight", 75.0f);

// @f4 0x142ba4d30
// src: PC_PDB_2019 0x142a35470: fZKeyMaxContactDistance. One definition, two functions: its dynamic initializer 0x142a35470 and its atexit
// destructor 0x142ba4d30.
SettingT<GameSettingCollection> fZKeyMaxContactDistance("fZKeyMaxContactDistance", 10.0f);

// @f4 0x142ba4d70
// src: PC_PDB_2019 0x142a354e0: fZKeyMaxContactMassRatio. One definition, two functions: its dynamic initializer 0x142a354e0 and its atexit
// destructor 0x142ba4d70.
SettingT<GameSettingCollection> fZKeyMaxContactMassRatio("fZKeyMaxContactMassRatio", 4.0f);

// @f4 0x142ba4db0
// src: PC_PDB_2019 0x142a35550: fZKeyMaxForce. One definition, two functions: its dynamic initializer 0x142a35550 and its atexit
// destructor 0x142ba4db0.
SettingT<GameSettingCollection> fZKeyMaxForce("fZKeyMaxForce", 250.0f);

// @f4 0x142ba4df0
// src: PC_PDB_2019 0x142a355c0: fZKeyMaxForceScaleHigh. One definition, two functions: its dynamic initializer 0x142a355c0 and its atexit
// destructor 0x142ba4df0.
SettingT<GameSettingCollection> fZKeyMaxForceScaleHigh("fZKeyMaxForceScaleHigh", 1.0f);

// @f4 0x142ba4e30
// src: PC_PDB_2019 0x142a35630: fZKeyMaxForceScaleLow. One definition, two functions: its dynamic initializer 0x142a35630 and its atexit
// destructor 0x142ba4e30.
SettingT<GameSettingCollection> fZKeyMaxForceScaleLow("fZKeyMaxForceScaleLow", 0.2f);

// @f4 0x142ba4e70
// src: PC_PDB_2019 0x142a356a0: fZKeyMaxForceWeightHigh. One definition, two functions: its dynamic initializer 0x142a356a0 and its atexit
// destructor 0x142ba4e70.
SettingT<GameSettingCollection> fZKeyMaxForceWeightHigh("fZKeyMaxForceWeightHigh", 300.0f);

// @f4 0x142ba4eb0
// src: PC_PDB_2019 0x142a35710: fZKeyMaxForceWeightLow. One definition, two functions: its dynamic initializer 0x142a35710 and its atexit
// destructor 0x142ba4eb0.
SettingT<GameSettingCollection> fZKeyMaxForceWeightLow("fZKeyMaxForceWeightLow", 0.0f);

// @f4 0x142ba4ef0
// src: PC_PDB_2019 0x142a35780: fZKeyObjectDamping. One definition, two functions: its dynamic initializer 0x142a35780 and its atexit
// destructor 0x142ba4ef0.
SettingT<GameSettingCollection> fZKeyObjectDamping("fZKeyObjectDamping", 0.75f);

// @f4 0x142ba4f30
// src: PC_PDB_2019 0x142a357f0: fZKeySpringDamping. One definition, two functions: its dynamic initializer 0x142a357f0 and its atexit
// destructor 0x142ba4f30.
SettingT<GameSettingCollection> fZKeySpringDamping("fZKeySpringDamping", 0.5f);

// @f4 0x142ba4f70
// src: PC_PDB_2019 0x142a35860: fZKeySpringElasticity. One definition, two functions: its dynamic initializer 0x142a35860 and its atexit
// destructor 0x142ba4f70.
SettingT<GameSettingCollection> fZKeySpringElasticity("fZKeySpringElasticity", 0.2f);

// @f4 0x142ba4fb0
// src: PC_PDB_2019 0x142a358e0: iActivatePickLength. One definition, two functions: its dynamic initializer 0x142a358e0 and its atexit
// destructor 0x142ba4fb0.
SettingT<GameSettingCollection> iActivatePickLength("iActivatePickLength", 150);

// @f4 0x142ba4ff0
// src: PC_PDB_2019 0x142a35940: iActorLuckSkillBase. One definition, two functions: its dynamic initializer 0x142a35940 and its atexit
// destructor 0x142ba4ff0.
SettingT<GameSettingCollection> iActorLuckSkillBase("iActorLuckSkillBase", -20);

// @f4 0x142ba5030
// src: PC_PDB_2019 0x142a359a0: iArmorBaseSkill. One definition, two functions: its dynamic initializer 0x142a359a0 and its atexit
// destructor 0x142ba5030.
SettingT<GameSettingCollection> iArmorBaseSkill("iArmorBaseSkill", 50);

// @f4 0x142ba5070
// src: PC_PDB_2019 0x142a35a00: iClassAcrobat. One definition, two functions: its dynamic initializer 0x142a35a00 and its atexit
// destructor 0x142ba5070.
SettingT<GameSettingCollection> iClassAcrobat("iClassAcrobat", 145320);

// @f4 0x142ba50b0
// src: PC_PDB_2019 0x142a35a60: iClassAgent. One definition, two functions: its dynamic initializer 0x142a35a60 and its atexit
// destructor 0x142ba50b0.
SettingT<GameSettingCollection> iClassAgent("iClassAgent", 145298);

// @f4 0x142ba50f0
// src: PC_PDB_2019 0x142a35ac0: iClassArcher. One definition, two functions: its dynamic initializer 0x142a35ac0 and its atexit
// destructor 0x142ba50f0.
SettingT<GameSettingCollection> iClassArcher("iClassArcher", 145291);

// @f4 0x142ba5130
// src: PC_PDB_2019 0x142a35b20: iClassAssassin. One definition, two functions: its dynamic initializer 0x142a35b20 and its atexit
// destructor 0x142ba5130.
SettingT<GameSettingCollection> iClassAssassin("iClassAssassin", 145299);

// @f4 0x142ba5170
// src: PC_PDB_2019 0x142a35b80: iClassBarbarian. One definition, two functions: its dynamic initializer 0x142a35b80 and its atexit
// destructor 0x142ba5170.
SettingT<GameSettingCollection> iClassBarbarian("iClassBarbarian", 145288);

// @f4 0x142ba51b0
// src: PC_PDB_2019 0x142a35be0: iClassBard. One definition, two functions: its dynamic initializer 0x142a35be0 and its atexit
// destructor 0x142ba51b0.
SettingT<GameSettingCollection> iClassBard("iClassBard", 116772);

// @f4 0x142ba51f0
// src: PC_PDB_2019 0x142a35c40: iClassBattlemage. One definition, two functions: its dynamic initializer 0x142a35c40 and its atexit
// destructor 0x142ba51f0.
SettingT<GameSettingCollection> iClassBattlemage("iClassBattlemage", 145815);

// @f4 0x142ba5230
// src: PC_PDB_2019 0x142a35ca0: iClassCharactergenClass. One definition, two functions: its dynamic initializer 0x142a35ca0 and its atexit
// destructor 0x142ba5230.
SettingT<GameSettingCollection> iClassCharactergenClass("iClassCharactergenClass", 143590);

// @f4 0x142ba5270
// src: PC_PDB_2019 0x142a35d00: iClassCrusader. One definition, two functions: its dynamic initializer 0x142a35d00 and its atexit
// destructor 0x142ba5270.
SettingT<GameSettingCollection> iClassCrusader("iClassCrusader", 145289);

// @f4 0x142ba52b0
// src: PC_PDB_2019 0x142a35d60: iClassHealer. One definition, two functions: its dynamic initializer 0x142a35d60 and its atexit
// destructor 0x142ba52b0.
SettingT<GameSettingCollection> iClassHealer("iClassHealer", 2320);

// @f4 0x142ba52f0
// src: PC_PDB_2019 0x142a35dc0: iClassKnight. One definition, two functions: its dynamic initializer 0x142a35dc0 and its atexit
// destructor 0x142ba52f0.
SettingT<GameSettingCollection> iClassKnight("iClassKnight", 2102);

// @f4 0x142ba5330
// src: PC_PDB_2019 0x142a35e20: iClassMage. One definition, two functions: its dynamic initializer 0x142a35e20 and its atexit
// destructor 0x142ba5330.
SettingT<GameSettingCollection> iClassMage("iClassMage", 67030);

// @f4 0x142ba5370
// src: PC_PDB_2019 0x142a35e80: iClassMonk. One definition, two functions: its dynamic initializer 0x142a35e80 and its atexit
// destructor 0x142ba5370.
SettingT<GameSettingCollection> iClassMonk("iClassMonk", 145321);

// @f4 0x142ba53b0
// src: PC_PDB_2019 0x142a35ee0: iClassNightblade. One definition, two functions: its dynamic initializer 0x142a35ee0 and its atexit
// destructor 0x142ba53b0.
SettingT<GameSettingCollection> iClassNightblade("iClassNightblade", 146440);

// @f4 0x142ba53f0
// src: PC_PDB_2019 0x142a35f40: iClassPilgrim. One definition, two functions: its dynamic initializer 0x142a35f40 and its atexit
// destructor 0x142ba53f0.
SettingT<GameSettingCollection> iClassPilgrim("iClassPilgrim", 2098);

// @f4 0x142ba5430
// src: PC_PDB_2019 0x142a35fa0: iClassPriest. One definition, two functions: its dynamic initializer 0x142a35fa0 and its atexit
// destructor 0x142ba5430.
SettingT<GameSettingCollection> iClassPriest("iClassPriest", 145285);

// @f4 0x142ba5470
// src: PC_PDB_2019 0x142a36000: iClassRogue. One definition, two functions: its dynamic initializer 0x142a36000 and its atexit
// destructor 0x142ba5470.
SettingT<GameSettingCollection> iClassRogue("iClassRogue", 145292);

// @f4 0x142ba54b0
// src: PC_PDB_2019 0x142a36060: iClassScout. One definition, two functions: its dynamic initializer 0x142a36060 and its atexit
// destructor 0x142ba54b0.
SettingT<GameSettingCollection> iClassScout("iClassScout", 145290);

// @f4 0x142ba54f0
// src: PC_PDB_2019 0x142a360c0: iClassSorcerer. One definition, two functions: its dynamic initializer 0x142a360c0 and its atexit
// destructor 0x142ba54f0.
SettingT<GameSettingCollection> iClassSorcerer("iClassSorcerer", 145324);

// @f4 0x142ba5530
// src: PC_PDB_2019 0x142a36120: iClassSpellsword. One definition, two functions: its dynamic initializer 0x142a36120 and its atexit
// destructor 0x142ba5530.
SettingT<GameSettingCollection> iClassSpellsword("iClassSpellsword", 146439);

// @f4 0x142ba5570
// src: PC_PDB_2019 0x142a36180: iClassThief. One definition, two functions: its dynamic initializer 0x142a36180 and its atexit
// destructor 0x142ba5570.
SettingT<GameSettingCollection> iClassThief("iClassThief", 145295);

// @f4 0x142ba55b0
// src: PC_PDB_2019 0x142a361e0: iClassWarrior. One definition, two functions: its dynamic initializer 0x142a361e0 and its atexit
// destructor 0x142ba55b0.
SettingT<GameSettingCollection> iClassWarrior("iClassWarrior", 145287);

// @f4 0x142ba55f0
// src: PC_PDB_2019 0x142a36240: iClassWitchhunter. One definition, two functions: its dynamic initializer 0x142a36240 and its atexit
// destructor 0x142ba55f0.
SettingT<GameSettingCollection> iClassWitchhunter("iClassWitchhunter", 145816);

// @f4 0x142ba5630
// src: PC_PDB_2019 0x142a362a0: iCrimeDaysInPrisonMod. One definition, two functions: its dynamic initializer 0x142a362a0 and its atexit
// destructor 0x142ba5630.
SettingT<GameSettingCollection> iCrimeDaysInPrisonMod("iCrimeDaysInPrisonMod", 100);

// @f4 0x142ba5670
// src: PC_PDB_2019 0x142a36300: iCrimeGoldAttack. One definition, two functions: its dynamic initializer 0x142a36300 and its atexit
// destructor 0x142ba5670.
SettingT<GameSettingCollection> iCrimeGoldAttack("iCrimeGoldAttack", 40);

// @f4 0x142ba56b0
// src: PC_PDB_2019 0x142a36360: iCrimeGoldEscape. One definition, two functions: its dynamic initializer 0x142a36360 and its atexit
// destructor 0x142ba56b0.
SettingT<GameSettingCollection> iCrimeGoldEscape("iCrimeGoldEscape", 100);

// @f4 0x142ba56f0
// src: PC_PDB_2019 0x142a363c0: iCrimeGoldMinValue. One definition, two functions: its dynamic initializer 0x142a363c0 and its atexit
// destructor 0x142ba56f0.
SettingT<GameSettingCollection> iCrimeGoldMinValue("iCrimeGoldMinValue", 10);

// @f4 0x142ba5730
// src: PC_PDB_2019 0x142a36420: iCrimeGoldMurder. One definition, two functions: its dynamic initializer 0x142a36420 and its atexit
// destructor 0x142ba5730.
SettingT<GameSettingCollection> iCrimeGoldMurder("iCrimeGoldMurder", 1000);

// @f4 0x142ba5770
// src: PC_PDB_2019 0x142a36480: iCrimeGoldPickpocket. One definition, two functions: its dynamic initializer 0x142a36480 and its atexit
// destructor 0x142ba5770.
SettingT<GameSettingCollection> iCrimeGoldPickpocket("iCrimeGoldPickpocket", 25);

// @f4 0x142ba57b0
// src: PC_PDB_2019 0x142a364e0: iCrimeGoldStealHorse. One definition, two functions: its dynamic initializer 0x142a364e0 and its atexit
// destructor 0x142ba57b0.
SettingT<GameSettingCollection> iCrimeGoldStealHorse("iCrimeGoldStealHorse", 25);

// @f4 0x142ba57f0
// src: PC_PDB_2019 0x142a36540: iCrimeGoldTrespass. One definition, two functions: its dynamic initializer 0x142a36540 and its atexit
// destructor 0x142ba57f0.
SettingT<GameSettingCollection> iCrimeGoldTrespass("iCrimeGoldTrespass", 5);

// @f4 0x142ba5830
// src: PC_PDB_2019 0x142a365a0: iCrimeMaxNumberofDaysinJail. One definition, two functions: its dynamic initializer 0x142a365a0 and its atexit
// destructor 0x142ba5830.
SettingT<GameSettingCollection> iCrimeMaxNumberofDaysinJail("iCrimeMaxNumberofDaysinJail", 7);

// @f4 0x142ba5870
// src: PC_PDB_2019 0x142a36600: iCrimeValueAttackValue. One definition, two functions: its dynamic initializer 0x142a36600 and its atexit
// destructor 0x142ba5870.
SettingT<GameSettingCollection> iCrimeValueAttackValue("iCrimeValueAttackValue", 100);

// @f4 0x142ba58b0
// src: PC_PDB_2019 0x142a36660: iDeathDropWeaponChance. One definition, two functions: its dynamic initializer 0x142a36660 and its atexit
// destructor 0x142ba58b0.
SettingT<GameSettingCollection> iDeathDropWeaponChance("iDeathDropWeaponChance", 0);

// @f4 0x142ba58f0
// src: PC_PDB_2019 0x142a366c0: iDialogueDispositionFriendValue. One definition, two functions: its dynamic initializer 0x142a366c0 and its atexit
// destructor 0x142ba58f0.
SettingT<GameSettingCollection> iDialogueDispositionFriendValue("iDialogueDispositionFriendValue", 50);

// @f4 0x142ba5930
// src: PC_PDB_2019 0x142a36720: iFallLegDamageChance. One definition, two functions: its dynamic initializer 0x142a36720 and its atexit
// destructor 0x142ba5930.
SettingT<GameSettingCollection> iFallLegDamageChance("iFallLegDamageChance", 50);

// @f4 0x142ba5970
// src: PC_PDB_2019 0x142a36780: iFlyLandingPreferredSpeed. One definition, two functions: its dynamic initializer 0x142a36780 and its atexit
// destructor 0x142ba5970.
SettingT<GameSettingCollection> iFlyLandingPreferredSpeed("iFlyLandingPreferredSpeed", 2);

// @f4 0x142ba59b0
// src: PC_PDB_2019 0x142a367e0: iFlyMountedFastTravelPreferredSpeed. One definition, two functions: its dynamic initializer 0x142a367e0 and its atexit
// destructor 0x142ba59b0.
SettingT<GameSettingCollection> iFlyMountedFastTravelPreferredSpeed("iFlyMountedFastTravelPreferredSpeed", 2);

// @f4 0x142ba59f0
// src: PC_PDB_2019 0x142a36840: iGameplayiSpeakingEmotionDeltaChange. One definition, two functions: its dynamic initializer 0x142a36840 and its atexit
// destructor 0x142ba59f0.
SettingT<GameSettingCollection> iGameplayiSpeakingEmotionDeltaChange("iGameplayiSpeakingEmotionDeltaChange", 10);

// @f4 0x142ba5a30
// src: PC_PDB_2019 0x142a368a0: iGameplayiSpeakingEmotionListenValue. One definition, two functions: its dynamic initializer 0x142a368a0 and its atexit
// destructor 0x142ba5a30.
SettingT<GameSettingCollection> iGameplayiSpeakingEmotionListenValue("iGameplayiSpeakingEmotionListenValue", 50);

// @f4 0x142ba5a70
// src: PC_PDB_2019 0x142a36900: iHackingMaxWords. One definition, two functions: its dynamic initializer 0x142a36900 and its atexit
// destructor 0x142ba5a70.
SettingT<GameSettingCollection> iHackingMaxWords("iHackingMaxWords", 20);

// @f4 0x142ba5ab0
// src: PC_PDB_2019 0x142a36960: iHackingMinWords. One definition, two functions: its dynamic initializer 0x142a36960 and its atexit
// destructor 0x142ba5ab0.
SettingT<GameSettingCollection> iHackingMinWords("iHackingMinWords", 6);

// @f4 0x142ba5af0
// src: PC_PDB_2019 0x142a369c0: iHorseTurnDegreesPerSecond. One definition, two functions: its dynamic initializer 0x142a369c0 and its atexit
// destructor 0x142ba5af0.
SettingT<GameSettingCollection> iHorseTurnDegreesPerSecond("iHorseTurnDegreesPerSecond", 45);

// @f4 0x142ba5b30
// src: PC_PDB_2019 0x142a36a20: iHorseTurnDegreesRampUpPerSecond. One definition, two functions: its dynamic initializer 0x142a36a20 and its atexit
// destructor 0x142ba5b30.
SettingT<GameSettingCollection> iHorseTurnDegreesRampUpPerSecond("iHorseTurnDegreesRampUpPerSecond", 80);

// @f4 0x142ba5b70
// src: PC_PDB_2019 0x142a36a80: iLowLevelNPCMaxLevel. One definition, two functions: its dynamic initializer 0x142a36a80 and its atexit
// destructor 0x142ba5b70.
SettingT<GameSettingCollection> iLowLevelNPCMaxLevel("iLowLevelNPCMaxLevel", 3);

// @f4 0x142ba5bb0
// src: PC_PDB_2019 0x142a36ae0: iNPCBasePerLevelHealthMult. One definition, two functions: its dynamic initializer 0x142a36ae0 and its atexit
// destructor 0x142ba5bb0.
SettingT<GameSettingCollection> iNPCBasePerLevelHealthMult("iNPCBasePerLevelHealthMult", 4);

// @f4 0x142ba5bf0
// src: PC_PDB_2019 0x142a36b40: iNumExplosionDecalCDPoint. One definition, two functions: its dynamic initializer 0x142a36b40 and its atexit
// destructor 0x142ba5bf0.
SettingT<GameSettingCollection> iNumExplosionDecalCDPoint("iNumExplosionDecalCDPoint", 250);

// @f4 0x142ba5c30
// src: PC_PDB_2019 0x142a36ba0: iNumberActorsGoThroughLoadDoorInCombat. One definition, two functions: its dynamic initializer 0x142a36ba0 and its atexit
// destructor 0x142ba5c30.
SettingT<GameSettingCollection> iNumberActorsGoThroughLoadDoorInCombat("iNumberActorsGoThroughLoadDoorInCombat", 2);

// @f4 0x142ba5c70
// src: PC_PDB_2019 0x142a36c00: iPCStartSpellSkillLevel. One definition, two functions: its dynamic initializer 0x142a36c00 and its atexit
// destructor 0x142ba5c70.
SettingT<GameSettingCollection> iPCStartSpellSkillLevel("iPCStartSpellSkillLevel", 30);

// @f4 0x142ba5cb0
// src: PC_PDB_2019 0x142a36c60: iPerkHeavyArmorJumpSum. One definition, two functions: its dynamic initializer 0x142a36c60 and its atexit
// destructor 0x142ba5cb0.
SettingT<GameSettingCollection> iPerkHeavyArmorJumpSum("iPerkHeavyArmorJumpSum", 35);

// @f4 0x142ba5cf0
// src: PC_PDB_2019 0x142a36cc0: iPerkHeavyArmorSinkSum. One definition, two functions: its dynamic initializer 0x142a36cc0 and its atexit
// destructor 0x142ba5cf0.
SettingT<GameSettingCollection> iPerkHeavyArmorSinkSum("iPerkHeavyArmorSinkSum", 35);

// @f4 0x142ba5d30
// src: PC_PDB_2019 0x142a36d20: iPersuasionAngleMax. One definition, two functions: its dynamic initializer 0x142a36d20 and its atexit
// destructor 0x142ba5d30.
SettingT<GameSettingCollection> iPersuasionAngleMax("iPersuasionAngleMax", 90);

// @f4 0x142ba5d70
// src: PC_PDB_2019 0x142a36d80: iPersuasionAngleMin. One definition, two functions: its dynamic initializer 0x142a36d80 and its atexit
// destructor 0x142ba5d70.
SettingT<GameSettingCollection> iPersuasionAngleMin("iPersuasionAngleMin", 10);

// @f4 0x142ba5db0
// src: PC_PDB_2019 0x142a36de0: iPersuasionBribeCrime. One definition, two functions: its dynamic initializer 0x142a36de0 and its atexit
// destructor 0x142ba5db0.
SettingT<GameSettingCollection> iPersuasionBribeCrime("iPersuasionBribeCrime", 90);

// @f4 0x142ba5df0
// src: PC_PDB_2019 0x142a36e40: iPersuasionBribeGold. One definition, two functions: its dynamic initializer 0x142a36e40 and its atexit
// destructor 0x142ba5df0.
SettingT<GameSettingCollection> iPersuasionBribeGold("iPersuasionBribeGold", 10);

// @f4 0x142ba5e30
// src: PC_PDB_2019 0x142a36ea0: iPersuasionBribeRefuse. One definition, two functions: its dynamic initializer 0x142a36ea0 and its atexit
// destructor 0x142ba5e30.
SettingT<GameSettingCollection> iPersuasionBribeRefuse("iPersuasionBribeRefuse", 60);

// @f4 0x142ba5e70
// src: PC_PDB_2019 0x142a36f00: iPersuasionBribeScale. One definition, two functions: its dynamic initializer 0x142a36f00 and its atexit
// destructor 0x142ba5e70.
SettingT<GameSettingCollection> iPersuasionBribeScale("iPersuasionBribeScale", 5);

// @f4 0x142ba5eb0
// src: PC_PDB_2019 0x142a36f60: iPersuasionDemandDisposition. One definition, two functions: its dynamic initializer 0x142a36f60 and its atexit
// destructor 0x142ba5eb0.
SettingT<GameSettingCollection> iPersuasionDemandDisposition("iPersuasionDemandDisposition", -2);

// @f4 0x142ba5ef0
// src: PC_PDB_2019 0x142a36fc0: iPersuasionDemandGold. One definition, two functions: its dynamic initializer 0x142a36fc0 and its atexit
// destructor 0x142ba5ef0.
SettingT<GameSettingCollection> iPersuasionDemandGold("iPersuasionDemandGold", 10);

// @f4 0x142ba5f30
// src: PC_PDB_2019 0x142a37020: iPersuasionDemandRefuse. One definition, two functions: its dynamic initializer 0x142a37020 and its atexit
// destructor 0x142ba5f30.
SettingT<GameSettingCollection> iPersuasionDemandRefuse("iPersuasionDemandRefuse", 75);

// @f4 0x142ba5f70
// src: PC_PDB_2019 0x142a37080: iPersuasionDemandScale. One definition, two functions: its dynamic initializer 0x142a37080 and its atexit
// destructor 0x142ba5f70.
SettingT<GameSettingCollection> iPersuasionDemandScale("iPersuasionDemandScale", 5);

// @f4 0x142ba5fb0
// src: PC_PDB_2019 0x142a370e0: iPersuasionInner. One definition, two functions: its dynamic initializer 0x142a370e0 and its atexit
// destructor 0x142ba5fb0.
SettingT<GameSettingCollection> iPersuasionInner("iPersuasionInner", 15);

// @f4 0x142ba5ff0
// src: PC_PDB_2019 0x142a37140: iPersuasionMiddle. One definition, two functions: its dynamic initializer 0x142a37140 and its atexit
// destructor 0x142ba5ff0.
SettingT<GameSettingCollection> iPersuasionMiddle("iPersuasionMiddle", 25);

// @f4 0x142ba6030
// src: PC_PDB_2019 0x142a371a0: iPersuasionOuter. One definition, two functions: its dynamic initializer 0x142a371a0 and its atexit
// destructor 0x142ba6030.
SettingT<GameSettingCollection> iPersuasionOuter("iPersuasionOuter", 50);

// @f4 0x142ba6070
// src: PC_PDB_2019 0x142a37200: iPersuasionPower1. One definition, two functions: its dynamic initializer 0x142a37200 and its atexit
// destructor 0x142ba6070.
SettingT<GameSettingCollection> iPersuasionPower1("iPersuasionPower1", 5);

// @f4 0x142ba60b0
// src: PC_PDB_2019 0x142a37260: iPersuasionPower2. One definition, two functions: its dynamic initializer 0x142a37260 and its atexit
// destructor 0x142ba60b0.
SettingT<GameSettingCollection> iPersuasionPower2("iPersuasionPower2", 20);

// @f4 0x142ba60f0
// src: PC_PDB_2019 0x142a372c0: iPersuasionPower3. One definition, two functions: its dynamic initializer 0x142a372c0 and its atexit
// destructor 0x142ba60f0.
SettingT<GameSettingCollection> iPersuasionPower3("iPersuasionPower3", 40);

// @f4 0x142ba6130
// src: PC_PDB_2019 0x142a37320: iPlayerCustomClass. One definition, two functions: its dynamic initializer 0x142a37320 and its atexit
// destructor 0x142ba6130.
SettingT<GameSettingCollection> iPlayerCustomClass("iPlayerCustomClass", 141379);

// @f4 0x142ba6170
// src: PC_PDB_2019 0x142a37380: iPlayerHealthHeartbeatFadeMS. One definition, two functions: its dynamic initializer 0x142a37380 and its atexit
// destructor 0x142ba6170.
SettingT<GameSettingCollection> iPlayerHealthHeartbeatFadeMS("iPlayerHealthHeartbeatFadeMS", 1000);

// @f4 0x142ba61b0
// src: PC_PDB_2019 0x142a373e0: iRemoveExcessDeadComplexCount. One definition, two functions: its dynamic initializer 0x142a373e0 and its atexit
// destructor 0x142ba61b0.
SettingT<GameSettingCollection> iRemoveExcessDeadComplexCount("iRemoveExcessDeadComplexCount", 3);

// @f4 0x142ba61f0
// src: PC_PDB_2019 0x142a37440: iRemoveExcessDeadComplexTotalActorCount. One definition, two functions: its dynamic initializer 0x142a37440 and its atexit
// destructor 0x142ba61f0.
SettingT<GameSettingCollection> iRemoveExcessDeadComplexTotalActorCount("iRemoveExcessDeadComplexTotalActorCount", 20);

// @f4 0x142ba6230
// src: PC_PDB_2019 0x142a374a0: iRemoveExcessDeadCount. One definition, two functions: its dynamic initializer 0x142a374a0 and its atexit
// destructor 0x142ba6230.
SettingT<GameSettingCollection> iRemoveExcessDeadCount("iRemoveExcessDeadCount", 15);

// @f4 0x142ba6270
// src: PC_PDB_2019 0x142a37500: iRemoveExcessDeadTotalActorCount. One definition, two functions: its dynamic initializer 0x142a37500 and its atexit
// destructor 0x142ba6270.
SettingT<GameSettingCollection> iRemoveExcessDeadTotalActorCount("iRemoveExcessDeadTotalActorCount", 20);

// @f4 0x142ba62b0
// src: PC_PDB_2019 0x142a37560: iSkillUsageSneakFullDetection. One definition, two functions: its dynamic initializer 0x142a37560 and its atexit
// destructor 0x142ba62b0.
SettingT<GameSettingCollection> iSkillUsageSneakFullDetection("iSkillUsageSneakFullDetection", 100);

// @f4 0x142ba62f0
// src: PC_PDB_2019 0x142a375c0: iSkillUsageSneakMinDetection. One definition, two functions: its dynamic initializer 0x142a375c0 and its atexit
// destructor 0x142ba62f0.
SettingT<GameSettingCollection> iSkillUsageSneakMinDetection("iSkillUsageSneakMinDetection", -18);

// @f4 0x142ba6330
// src: PC_PDB_2019 0x142a37620: iTrainingExpertCost. One definition, two functions: its dynamic initializer 0x142a37620 and its atexit
// destructor 0x142ba6330.
SettingT<GameSettingCollection> iTrainingExpertCost("iTrainingExpertCost", 3);

// @f4 0x142ba6370
// src: PC_PDB_2019 0x142a37680: iTrainingExpertSkill. One definition, two functions: its dynamic initializer 0x142a37680 and its atexit
// destructor 0x142ba6370.
SettingT<GameSettingCollection> iTrainingExpertSkill("iTrainingExpertSkill", 75);

// @f4 0x142ba63b0
// src: PC_PDB_2019 0x142a376e0: iTrainingJourneymanCost. One definition, two functions: its dynamic initializer 0x142a376e0 and its atexit
// destructor 0x142ba63b0.
SettingT<GameSettingCollection> iTrainingJourneymanCost("iTrainingJourneymanCost", 1);

// @f4 0x142ba63f0
// src: PC_PDB_2019 0x142a37740: iTrainingJourneymanSkill. One definition, two functions: its dynamic initializer 0x142a37740 and its atexit
// destructor 0x142ba63f0.
SettingT<GameSettingCollection> iTrainingJourneymanSkill("iTrainingJourneymanSkill", 50);

// @f4 0x142ba6430
// src: PC_PDB_2019 0x142a377a0: iTrainingMasterCost. One definition, two functions: its dynamic initializer 0x142a377a0 and its atexit
// destructor 0x142ba6430.
SettingT<GameSettingCollection> iTrainingMasterCost("iTrainingMasterCost", 5);

// @f4 0x142ba6470
// src: PC_PDB_2019 0x142a37800: iTrainingMasterSkill. One definition, two functions: its dynamic initializer 0x142a37800 and its atexit
// destructor 0x142ba6470.
SettingT<GameSettingCollection> iTrainingMasterSkill("iTrainingMasterSkill", 90);

// @f4 0x142ba64b0
// src: PC_PDB_2019 0x142a37860: iTrainingNumAllowedPerLevel. One definition, two functions: its dynamic initializer 0x142a37860 and its atexit
// destructor 0x142ba64b0.
SettingT<GameSettingCollection> iTrainingNumAllowedPerLevel("iTrainingNumAllowedPerLevel", 5);

// @f4 0x142ba64f0
// src: PC_PDB_2019 0x142a378c0: iTryTalkAnimationAmount. One definition, two functions: its dynamic initializer 0x142a378c0 and its atexit
// destructor 0x142ba64f0.
SettingT<GameSettingCollection> iTryTalkAnimationAmount("iTryTalkAnimationAmount", 5);

// @f4 0x142ba6530
// src: PC_PDB_2019 0x142a37920: iXPBase. One definition, two functions: its dynamic initializer 0x142a37920 and its atexit
// destructor 0x142ba6530.
SettingT<GameSettingCollection> iXPBase("iXPBase", 1000);

// @f4 0x142ba6570
// src: PC_PDB_2019 0x142a37980: iXPBumpBase. One definition, two functions: its dynamic initializer 0x142a37980 and its atexit
// destructor 0x142ba6570.
SettingT<GameSettingCollection> iXPBumpBase("iXPBumpBase", 100);

// @f4 0x142ba65b0
// src: PC_PDB_2019 0x142a379e0: iXPRewardDiscoverMapMarker. One definition, two functions: its dynamic initializer 0x142a379e0 and its atexit
// destructor 0x142ba65b0.
SettingT<GameSettingCollection> iXPRewardDiscoverMapMarker("iXPRewardDiscoverMapMarker", 10);

// @f4 0x142ba65f0
// src: PC_PDB_2019 0x142a37a40: iXPRewardDiscoverSecretArea. One definition, two functions: its dynamic initializer 0x142a37a40 and its atexit
// destructor 0x142ba65f0.
SettingT<GameSettingCollection> iXPRewardDiscoverSecretArea("iXPRewardDiscoverSecretArea", 10);

// @f4 0x142ba6630
// src: PC_PDB_2019 0x142a37aa0: iXPRewardKillOpponent. One definition, two functions: its dynamic initializer 0x142a37aa0 and its atexit
// destructor 0x142ba6630.
SettingT<GameSettingCollection> iXPRewardKillOpponent("iXPRewardKillOpponent", 20);

// @f4 0x142ba6670
// src: PC_PDB_2019 0x142a37b00: sExplosionSplashParticles. One definition, two functions: its dynamic initializer 0x142a37b00 and its atexit
// destructor 0x142ba6670.
SettingT<GameSettingCollection> sExplosionSplashParticles("sExplosionSplashParticles", "Effects\\ExplosionSplash.NIF");

// @f4 0x142ba66b0
// src: PC_PDB_2019 0x142a37b60: sSplashParticles. One definition, two functions: its dynamic initializer 0x142a37b60 and its atexit
// destructor 0x142ba66b0.
SettingT<GameSettingCollection> sSplashParticles("sSplashParticles", "Effects\\waterSplash.NIF");
