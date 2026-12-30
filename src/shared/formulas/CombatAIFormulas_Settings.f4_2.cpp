// Functions of shared/formulas/CombatAIFormulas_Settings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a0d780  shared/formulas/CombatAIFormulas_Settings.cpp:1435
// src: PC_PDB_2019 0x142a0d780: fCombatSearchLocationCoverDistanceMax. One definition, two functions: its dynamic initializer 0x142a0d780 and its atexit
// destructor 0x142b8e0d0.
SettingT<GameSettingCollection> fCombatSearchLocationCoverDistanceMax("fCombatSearchLocationCoverDistanceMax", 1280.0f);

// @f4 0x142a0d7f0  shared/formulas/CombatAIFormulas_Settings.cpp:1434
// src: PC_PDB_2019 0x142a0d7f0: fCombatSearchLocationCoverDistanceMin. One definition, two functions: its dynamic initializer 0x142a0d7f0 and its atexit
// destructor 0x142b8e110.
SettingT<GameSettingCollection> fCombatSearchLocationCoverDistanceMin("fCombatSearchLocationCoverDistanceMin", 768.0f);

// @f4 0x142a0d860  shared/formulas/CombatAIFormulas_Settings.cpp:1461
// src: PC_PDB_2019 0x142a0d860: fCombatSearchLocationCriticalScore. One definition, two functions: its dynamic initializer 0x142a0d860 and its atexit
// destructor 0x142b8e150.
SettingT<GameSettingCollection> fCombatSearchLocationCriticalScore("fCombatSearchLocationCriticalScore", 40.0f);

// @f4 0x142a0d8d0  shared/formulas/CombatAIFormulas_Settings.cpp:1458
// src: PC_PDB_2019 0x142a0d8d0: fCombatSearchLocationDetectionEventScore. One definition, two functions: its dynamic initializer 0x142a0d8d0 and its atexit
// destructor 0x142b8e190.
SettingT<GameSettingCollection> fCombatSearchLocationDetectionEventScore("fCombatSearchLocationDetectionEventScore", 35.0f);

// @f4 0x142a0d940  shared/formulas/CombatAIFormulas_Settings.cpp:1443
// src: PC_PDB_2019 0x142a0d940: fCombatSearchLocationDuplicateDistance. One definition, two functions: its dynamic initializer 0x142a0d940 and its atexit
// destructor 0x142b8e1d0.
SettingT<GameSettingCollection> fCombatSearchLocationDuplicateDistance("fCombatSearchLocationDuplicateDistance", 128.0f);

// @f4 0x142a0d9b0  shared/formulas/CombatAIFormulas_Settings.cpp:1451
// src: PC_PDB_2019 0x142a0d9b0: fCombatSearchLocationEventHeardRadius. One definition, two functions: its dynamic initializer 0x142a0d9b0 and its atexit
// destructor 0x142b8e210.
SettingT<GameSettingCollection> fCombatSearchLocationEventHeardRadius("fCombatSearchLocationEventHeardRadius", 256.0f);

// @f4 0x142a0da20  shared/formulas/CombatAIFormulas_Settings.cpp:1452
// src: PC_PDB_2019 0x142a0da20: fCombatSearchLocationEventInitialRadius. One definition, two functions: its dynamic initializer 0x142a0da20 and its atexit
// destructor 0x142b8e250.
SettingT<GameSettingCollection> fCombatSearchLocationEventInitialRadius("fCombatSearchLocationEventInitialRadius", 256.0f);

// @f4 0x142a0da90  shared/formulas/CombatAIFormulas_Settings.cpp:1450
// src: PC_PDB_2019 0x142a0da90: fCombatSearchLocationEventSeenRadius. One definition, two functions: its dynamic initializer 0x142a0da90 and its atexit
// destructor 0x142b8e290.
SettingT<GameSettingCollection> fCombatSearchLocationEventSeenRadius("fCombatSearchLocationEventSeenRadius", 64.0f);

// @f4 0x142a0db00  shared/formulas/CombatAIFormulas_Settings.cpp:1453
// src: PC_PDB_2019 0x142a0db00: fCombatSearchLocationFindPartnerDistance. One definition, two functions: its dynamic initializer 0x142a0db00 and its atexit
// destructor 0x142b8e2d0.
SettingT<GameSettingCollection> fCombatSearchLocationFindPartnerDistance("fCombatSearchLocationFindPartnerDistance", 384.0f);

// @f4 0x142a0db70  shared/formulas/CombatAIFormulas_Settings.cpp:1462
// src: PC_PDB_2019 0x142a0db70: fCombatSearchLocationImportantScore. One definition, two functions: its dynamic initializer 0x142a0db70 and its atexit
// destructor 0x142b8e310.
SettingT<GameSettingCollection> fCombatSearchLocationImportantScore("fCombatSearchLocationImportantScore", 30.0f);

// @f4 0x142a0dbe0  shared/formulas/CombatAIFormulas_Settings.cpp:1441
// src: PC_PDB_2019 0x142a0dbe0: fCombatSearchLocationInitialCheckTime. One definition, two functions: its dynamic initializer 0x142a0dbe0 and its atexit
// destructor 0x142b8e350.
SettingT<GameSettingCollection> fCombatSearchLocationInitialCheckTime("fCombatSearchLocationInitialCheckTime", 2.0f);

// @f4 0x142a0dcc0  shared/formulas/CombatAIFormulas_Settings.cpp:1437
// src: PC_PDB_2019 0x142a0dcc0: fCombatSearchLocationLOSDistance. One definition, two functions: its dynamic initializer 0x142a0dcc0 and its atexit
// destructor 0x142b8e3d0.
SettingT<GameSettingCollection> fCombatSearchLocationLOSDistance("fCombatSearchLocationLOSDistance", 768.0f);

// @f4 0x142a0de10  shared/formulas/CombatAIFormulas_Settings.cpp:1444
// src: PC_PDB_2019 0x142a0de10: fCombatSearchLocationRadiusStandard. One definition, two functions: its dynamic initializer 0x142a0de10 and its atexit
// destructor 0x142b8e490.
SettingT<GameSettingCollection> fCombatSearchLocationRadiusStandard("fCombatSearchLocationRadiusStandard", 64.0f);

// @f4 0x142a0e040  shared/formulas/CombatAIFormulas_Settings.cpp:1463
// src: PC_PDB_2019 0x142a0e040: fCombatSearchLocationStandardScore. One definition, two functions: its dynamic initializer 0x142a0e040 and its atexit
// destructor 0x142b8e5d0.
SettingT<GameSettingCollection> fCombatSearchLocationStandardScore("fCombatSearchLocationStandardScore", 0.0f);

// @f4 0x142a0e200  shared/formulas/CombatAIFormulas_Settings.cpp:1408
// src: PC_PDB_2019 0x142a0e200: fCombatSearchSightRadius. One definition, two functions: its dynamic initializer 0x142a0e200 and its atexit
// destructor 0x142b8e6d0.
SettingT<GameSettingCollection> fCombatSearchSightRadius("fCombatSearchSightRadius", 1536.0f);

// @f4 0x142a0e270  shared/formulas/CombatAIFormulas_Settings.cpp:1476
// src: PC_PDB_2019 0x142a0e270: fCombatSearchStartAttackLocationTimeLimit. One definition, two functions: its dynamic initializer 0x142a0e270 and its atexit
// destructor 0x142b8e710.
SettingT<GameSettingCollection> fCombatSearchStartAttackLocationTimeLimit("fCombatSearchStartAttackLocationTimeLimit", 10.0f);

// @f4 0x142a0e2e0  shared/formulas/CombatAIFormulas_Settings.cpp:1478
// src: PC_PDB_2019 0x142a0e2e0: fCombatSearchStartDetectionEventTimeLimit. One definition, two functions: its dynamic initializer 0x142a0e2e0 and its atexit
// destructor 0x142b8e750.
SettingT<GameSettingCollection> fCombatSearchStartDetectionEventTimeLimit("fCombatSearchStartDetectionEventTimeLimit", 5.0f);

// @f4 0x142a0f3f0  shared/formulas/CombatAIFormulas_Settings.cpp:1352
// src: PC_PDB_2019 0x142a0f3f0: fCombatStealthPointMax. One definition, two functions: its dynamic initializer 0x142a0f3f0 and its atexit
// destructor 0x142b8f110.
SettingT<GameSettingCollection> fCombatStealthPointMax("fCombatStealthPointMax", 100.0f);

// @f4 0x142a0f770  shared/formulas/CombatAIFormulas_Settings.cpp:1371
// src: PC_PDB_2019 0x142a0f770: fCombatStealthPointRegenMin. One definition, two functions: its dynamic initializer 0x142a0f770 and its atexit
// destructor 0x142b8f310.
SettingT<GameSettingCollection> fCombatStealthPointRegenMin("fCombatStealthPointRegenMin", 1.0f);

// @f4 0x142a0fa80  shared/formulas/CombatAIFormulas_Settings.cpp:436
// src: PC_PDB_2019 0x142a0fa80: fCombatStrafeCrouchChance. One definition, two functions: its dynamic initializer 0x142a0fa80 and its atexit
// destructor 0x142b8f4d0.
SettingT<GameSettingCollection> fCombatStrafeCrouchChance("fCombatStrafeCrouchChance", 0.75f);

// @f4 0x142a0fb60  shared/formulas/CombatAIFormulas_Settings.cpp:440
// src: PC_PDB_2019 0x142a0fb60: fCombatStrafeDelayTimeMax. One definition, two functions: its dynamic initializer 0x142a0fb60 and its atexit
// destructor 0x142b8f550.
SettingT<GameSettingCollection> fCombatStrafeDelayTimeMax("fCombatStrafeDelayTimeMax", 5.0f);

// @f4 0x142a0fd20  shared/formulas/CombatAIFormulas_Settings.cpp:430
// src: PC_PDB_2019 0x142a0fd20: fCombatStrafeMaxAngle. One definition, two functions: its dynamic initializer 0x142a0fd20 and its atexit
// destructor 0x142b8f650.
SettingT<GameSettingCollection> fCombatStrafeMaxAngle("fCombatStrafeMaxAngle", 45.0f);

// @f4 0x142a0fe00  shared/formulas/CombatAIFormulas_Settings.cpp:431
// src: PC_PDB_2019 0x142a0fe00: fCombatStrafeOffsetMult. One definition, two functions: its dynamic initializer 0x142a0fe00 and its atexit
// destructor 0x142b8f6d0.
SettingT<GameSettingCollection> fCombatStrafeOffsetMult("fCombatStrafeOffsetMult", 0.25f);

// @f4 0x142a0fe70  shared/formulas/CombatAIFormulas_Settings.cpp:441
// src: PC_PDB_2019 0x142a0fe70: fCombatStrafeShuffleChance. One definition, two functions: its dynamic initializer 0x142a0fe70 and its atexit
// destructor 0x142b8f710.
SettingT<GameSettingCollection> fCombatStrafeShuffleChance("fCombatStrafeShuffleChance", 1.0f);

// @f4 0x142a0fee0  shared/formulas/CombatAIFormulas_Settings.cpp:443
// src: PC_PDB_2019 0x142a0fee0: fCombatStrafeShuffleDistanceMult. One definition, two functions: its dynamic initializer 0x142a0fee0 and its atexit
// destructor 0x142b8f750.
SettingT<GameSettingCollection> fCombatStrafeShuffleDistanceMult("fCombatStrafeShuffleDistanceMult", 0.67f);

// @f4 0x142a0ff50  shared/formulas/CombatAIFormulas_Settings.cpp:442
// src: PC_PDB_2019 0x142a0ff50: fCombatStrafeShuffleDistanceOffset. One definition, two functions: its dynamic initializer 0x142a0ff50 and its atexit
// destructor 0x142b8f790.
SettingT<GameSettingCollection> fCombatStrafeShuffleDistanceOffset("fCombatStrafeShuffleDistanceOffset", 192.0f);

// @f4 0x142a0ffc0  shared/formulas/CombatAIFormulas_Settings.cpp:1757
// src: PC_PDB_2019 0x142a0ffc0: fCombatSuppressiveFireAdvanceDistance. One definition, two functions: its dynamic initializer 0x142a0ffc0 and its atexit
// destructor 0x142b8f7d0.
SettingT<GameSettingCollection> fCombatSuppressiveFireAdvanceDistance("fCombatSuppressiveFireAdvanceDistance", 128.0f);

// @f4 0x142a100a0  shared/formulas/CombatAIFormulas_Settings.cpp:1755
// src: PC_PDB_2019 0x142a100a0: fCombatSuppressiveFireOrderChance. One definition, two functions: its dynamic initializer 0x142a100a0 and its atexit
// destructor 0x142b8f850.
SettingT<GameSettingCollection> fCombatSuppressiveFireOrderChance("fCombatSuppressiveFireOrderChance", 0.5f);

// @f4 0x142a10110  shared/formulas/CombatAIFormulas_Settings.cpp:1756
// src: PC_PDB_2019 0x142a10110: fCombatSuppressiveFireOrderChanceFallback. One definition, two functions: its dynamic initializer 0x142a10110 and its atexit
// destructor 0x142b8f890.
SettingT<GameSettingCollection> fCombatSuppressiveFireOrderChanceFallback("fCombatSuppressiveFireOrderChanceFallback", 1.0f);

// @f4 0x142a10180  shared/formulas/CombatAIFormulas_Settings.cpp:1754
// src: PC_PDB_2019 0x142a10180: fCombatSuppressiveFirePathingWaitTime. One definition, two functions: its dynamic initializer 0x142a10180 and its atexit
// destructor 0x142b8f8d0.
SettingT<GameSettingCollection> fCombatSuppressiveFirePathingWaitTime("fCombatSuppressiveFirePathingWaitTime", 0.5f);

// @f4 0x142a101f0  shared/formulas/CombatAIFormulas_Settings.cpp:1750
// src: PC_PDB_2019 0x142a101f0: fCombatSuppressiveFireReloadCheckCoverTime. One definition, two functions: its dynamic initializer 0x142a101f0 and its atexit
// destructor 0x142b8f910.
SettingT<GameSettingCollection> fCombatSuppressiveFireReloadCheckCoverTime("fCombatSuppressiveFireReloadCheckCoverTime", 1.0f);

// @f4 0x142a10260  shared/formulas/CombatAIFormulas_Settings.cpp:1749
// src: PC_PDB_2019 0x142a10260: fCombatSuppressiveFireReloadCheckTime. One definition, two functions: its dynamic initializer 0x142a10260 and its atexit
// destructor 0x142b8f950.
SettingT<GameSettingCollection> fCombatSuppressiveFireReloadCheckTime("fCombatSuppressiveFireReloadCheckTime", 1.5f);

// @f4 0x142a10420  shared/formulas/CombatAIFormulas_Settings.cpp:1748
// src: PC_PDB_2019 0x142a10420: fCombatSuppressiveFireScoreAngleMax. One definition, two functions: its dynamic initializer 0x142a10420 and its atexit
// destructor 0x142b8fa50.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreAngleMax("fCombatSuppressiveFireScoreAngleMax", 4.0f);

// @f4 0x142a10730  shared/formulas/CombatAIFormulas_Settings.cpp:46
// src: PC_PDB_2019 0x142a10730: fCombatTargetEngagedLastSeenDistance. One definition, two functions: its dynamic initializer 0x142a10730 and its atexit
// destructor 0x142b8fc10.
SettingT<GameSettingCollection> fCombatTargetEngagedLastSeenDistance("fCombatTargetEngagedLastSeenDistance", 128.0f);

// @f4 0x142a10810  shared/formulas/CombatAIFormulas_Settings.cpp:44
// src: PC_PDB_2019 0x142a10810: fCombatTargetEngagedLastSeenTimeMin. One definition, two functions: its dynamic initializer 0x142a10810 and its atexit
// destructor 0x142b8fc90.
SettingT<GameSettingCollection> fCombatTargetEngagedLastSeenTimeMin("fCombatTargetEngagedLastSeenTimeMin", 3.0f);

// @f4 0x142a10880  shared/formulas/CombatAIFormulas_Settings.cpp:675
// src: PC_PDB_2019 0x142a10880: fCombatTargetLocationAvoidNodeRadiusOffset. One definition, two functions: its dynamic initializer 0x142a10880 and its atexit
// destructor 0x142b8fcd0.
SettingT<GameSettingCollection> fCombatTargetLocationAvoidNodeRadiusOffset("fCombatTargetLocationAvoidNodeRadiusOffset", -16.0f);

// @f4 0x142a10960  shared/formulas/CombatAIFormulas_Settings.cpp:676
// src: PC_PDB_2019 0x142a10960: fCombatTargetLocationGoalDistanceOffsetAngle. One definition, two functions: its dynamic initializer 0x142a10960 and its atexit
// destructor 0x142b8fd50.
SettingT<GameSettingCollection> fCombatTargetLocationGoalDistanceOffsetAngle("fCombatTargetLocationGoalDistanceOffsetAngle", 120.0f);

// @f4 0x142a109d0  shared/formulas/CombatAIFormulas_Settings.cpp:673
// src: PC_PDB_2019 0x142a109d0: fCombatTargetLocationMaxDistance. One definition, two functions: its dynamic initializer 0x142a109d0 and its atexit
// destructor 0x142b8fd90.
SettingT<GameSettingCollection> fCombatTargetLocationMaxDistance("fCombatTargetLocationMaxDistance", 2048.0f);

// @f4 0x142a10a40  shared/formulas/CombatAIFormulas_Settings.cpp:671
// src: PC_PDB_2019 0x142a10a40: fCombatTargetLocationMinDistanceMult. One definition, two functions: its dynamic initializer 0x142a10a40 and its atexit
// destructor 0x142b8fdd0.
SettingT<GameSettingCollection> fCombatTargetLocationMinDistanceMult("fCombatTargetLocationMinDistanceMult", 0.67f);

// @f4 0x142a10ab0  shared/formulas/CombatAIFormulas_Settings.cpp:666
// src: PC_PDB_2019 0x142a10ab0: fCombatTargetLocationRadiusSizeMult. One definition, two functions: its dynamic initializer 0x142a10ab0 and its atexit
// destructor 0x142b8fe10.
SettingT<GameSettingCollection> fCombatTargetLocationRadiusSizeMult("fCombatTargetLocationRadiusSizeMult", 1.25f);

// @f4 0x142a10b20  shared/formulas/CombatAIFormulas_Settings.cpp:672
// src: PC_PDB_2019 0x142a10b20: fCombatTargetLocationRepositionAngleMult. One definition, two functions: its dynamic initializer 0x142a10b20 and its atexit
// destructor 0x142b8fe50.
SettingT<GameSettingCollection> fCombatTargetLocationRepositionAngleMult("fCombatTargetLocationRepositionAngleMult", 0.67f);

// @f4 0x142a10b90  shared/formulas/CombatAIFormulas_Settings.cpp:669
// src: PC_PDB_2019 0x142a10b90: fCombatTargetLocationWidthMax. One definition, two functions: its dynamic initializer 0x142a10b90 and its atexit
// destructor 0x142b8fe90.
SettingT<GameSettingCollection> fCombatTargetLocationWidthMax("fCombatTargetLocationWidthMax", 180.0f);

// @f4 0x142a10c00  shared/formulas/CombatAIFormulas_Settings.cpp:668
// src: PC_PDB_2019 0x142a10c00: fCombatTargetLocationWidthMin. One definition, two functions: its dynamic initializer 0x142a10c00 and its atexit
// destructor 0x142b8fed0.
SettingT<GameSettingCollection> fCombatTargetLocationWidthMin("fCombatTargetLocationWidthMin", 10.0f);

// @f4 0x142a10c70  shared/formulas/CombatAIFormulas_Settings.cpp:667
// src: PC_PDB_2019 0x142a10c70: fCombatTargetLocationWidthSizeMult. One definition, two functions: its dynamic initializer 0x142a10c70 and its atexit
// destructor 0x142b8ff10.
SettingT<GameSettingCollection> fCombatTargetLocationWidthSizeMult("fCombatTargetLocationWidthSizeMult", 2.0f);

// @f4 0x142a10dc0  shared/formulas/CombatAIFormulas_Settings.cpp:1731
// src: PC_PDB_2019 0x142a10dc0: fCombatTargetSelectorAimConeOffset. One definition, two functions: its dynamic initializer 0x142a10dc0 and its atexit
// destructor 0x142b8ffd0.
SettingT<GameSettingCollection> fCombatTargetSelectorAimConeOffset("fCombatTargetSelectorAimConeOffset", 15.0f);

// @f4 0x142a10e30  shared/formulas/CombatAIFormulas_Settings.cpp:1686
// src: PC_PDB_2019 0x142a10e30: fCombatTargetSelectorDetectionTimeLimit. One definition, two functions: its dynamic initializer 0x142a10e30 and its atexit
// destructor 0x142b90010.
SettingT<GameSettingCollection> fCombatTargetSelectorDetectionTimeLimit("fCombatTargetSelectorDetectionTimeLimit", 2.0f);

// @f4 0x142a11450  shared/formulas/CombatAIFormulas_Settings.cpp:1698
// src: PC_PDB_2019 0x142a11450: fCombatTargetSelectorScoreDistanceMax. One definition, two functions: its dynamic initializer 0x142a11450 and its atexit
// destructor 0x142b90390.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreDistanceMax("fCombatTargetSelectorScoreDistanceMax", 1000.0f);

// @f4 0x142a114c0  shared/formulas/CombatAIFormulas_Settings.cpp:1697
// src: PC_PDB_2019 0x142a114c0: fCombatTargetSelectorScoreDistanceMin. One definition, two functions: its dynamic initializer 0x142a114c0 and its atexit
// destructor 0x142b903d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreDistanceMin("fCombatTargetSelectorScoreDistanceMin", 1250.0f);

// @f4 0x142a11530  shared/formulas/CombatAIFormulas_Settings.cpp:1729
// src: PC_PDB_2019 0x142a11530: fCombatTargetSelectorScoreFocusTarget. One definition, two functions: its dynamic initializer 0x142a11530 and its atexit
// destructor 0x142b90410.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreFocusTarget("fCombatTargetSelectorScoreFocusTarget", -500.0f);

// @f4 0x142a115a0  shared/formulas/CombatAIFormulas_Settings.cpp:1737
// src: PC_PDB_2019 0x142a115a0: fCombatTargetSelectorScoreLastKnownTime. One definition, two functions: its dynamic initializer 0x142a115a0 and its atexit
// destructor 0x142b90450.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreLastKnownTime("fCombatTargetSelectorScoreLastKnownTime", -1.0f);

// @f4 0x142a11610  shared/formulas/CombatAIFormulas_Settings.cpp:1738
// src: PC_PDB_2019 0x142a11610: fCombatTargetSelectorScorePreferredTarget. One definition, two functions: its dynamic initializer 0x142a11610 and its atexit
// destructor 0x142b90490.
SettingT<GameSettingCollection> fCombatTargetSelectorScorePreferredTarget("fCombatTargetSelectorScorePreferredTarget", 10000.0f);

// @f4 0x142a11680  shared/formulas/CombatAIFormulas_Settings.cpp:1708
// src: PC_PDB_2019 0x142a11680: fCombatTargetSelectorScoreTargetBehind. One definition, two functions: its dynamic initializer 0x142a11680 and its atexit
// destructor 0x142b904d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetBehind("fCombatTargetSelectorScoreTargetBehind ", 100.0f);

// @f4 0x142a11760  shared/formulas/CombatAIFormulas_Settings.cpp:1703
// src: PC_PDB_2019 0x142a11760: fCombatTargetSelectorScoreTargetDirection. One definition, two functions: its dynamic initializer 0x142a11760 and its atexit
// destructor 0x142b90550.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetDirection("fCombatTargetSelectorScoreTargetDirection", 100.0f);

// @f4 0x142a11840  shared/formulas/CombatAIFormulas_Settings.cpp:1701
// src: PC_PDB_2019 0x142a11840: fCombatTargetSelectorScoreTargetEngaged. One definition, two functions: its dynamic initializer 0x142a11840 and its atexit
// destructor 0x142b905d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetEngaged("fCombatTargetSelectorScoreTargetEngaged", 100.0f);

// @f4 0x142a118b0  shared/formulas/CombatAIFormulas_Settings.cpp:1734
// src: PC_PDB_2019 0x142a118b0: fCombatTargetSelectorScoreTargetFleeing. One definition, two functions: its dynamic initializer 0x142a118b0 and its atexit
// destructor 0x142b90610.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetFleeing("fCombatTargetSelectorScoreTargetFleeing", -500.0f);

// @f4 0x142a11920  shared/formulas/CombatAIFormulas_Settings.cpp:1735
// src: PC_PDB_2019 0x142a11920: fCombatTargetSelectorScoreTargetMountedMelee. One definition, two functions: its dynamic initializer 0x142a11920 and its atexit
// destructor 0x142b90650.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetMountedMelee("fCombatTargetSelectorScoreTargetMountedMelee", -1000.0f);

// @f4 0x142a11990  shared/formulas/CombatAIFormulas_Settings.cpp:1705
// src: PC_PDB_2019 0x142a11990: fCombatTargetSelectorScoreTargetSharedBonus. One definition, two functions: its dynamic initializer 0x142a11990 and its atexit
// destructor 0x142b90690.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetSharedBonus("fCombatTargetSelectorScoreTargetSharedBonus", 50.0f);

// @f4 0x142a11a00  shared/formulas/CombatAIFormulas_Settings.cpp:1706
// src: PC_PDB_2019 0x142a11a00: fCombatTargetSelectorScoreTargetSharedPenalty. One definition, two functions: its dynamic initializer 0x142a11a00 and its atexit
// destructor 0x142b906d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetSharedPenalty("fCombatTargetSelectorScoreTargetSharedPenalty", -100.0f);

// @f4 0x142a11a70  shared/formulas/CombatAIFormulas_Settings.cpp:1732
// src: PC_PDB_2019 0x142a11a70: fCombatTargetSelectorScoreTargetSpaceInvalid. One definition, two functions: its dynamic initializer 0x142a11a70 and its atexit
// destructor 0x142b90710.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetSpaceInvalid("fCombatTargetSelectorScoreTargetSpaceInvalid", -2500.0f);

// @f4 0x142a12b80  shared/formulas/CombatAIFormulas_Settings.cpp:1341
// src: PC_PDB_2019 0x142a12b80: fCombatThreatExplosionMinimumRadius. One definition, two functions: its dynamic initializer 0x142a12b80 and its atexit
// destructor 0x142b910d0.
SettingT<GameSettingCollection> fCombatThreatExplosionMinimumRadius("fCombatThreatExplosionMinimumRadius", 32.0f);

// @f4 0x142a12bf0  shared/formulas/CombatAIFormulas_Settings.cpp:1334
// src: PC_PDB_2019 0x142a12bf0: fCombatThreatExplosiveObjectThreatTime. One definition, two functions: its dynamic initializer 0x142a12bf0 and its atexit
// destructor 0x142b91110.
SettingT<GameSettingCollection> fCombatThreatExplosiveObjectThreatTime("fCombatThreatExplosiveObjectThreatTime", 3.0f);

// @f4 0x142a12c60  shared/formulas/CombatAIFormulas_Settings.cpp:1337
// src: PC_PDB_2019 0x142a12c60: fCombatThreatGrenadeStartTime. One definition, two functions: its dynamic initializer 0x142a12c60 and its atexit
// destructor 0x142b91150.
SettingT<GameSettingCollection> fCombatThreatGrenadeStartTime("fCombatThreatGrenadeStartTime", 0.5f);

// @f4 0x142a12cd0  shared/formulas/CombatAIFormulas_Settings.cpp:1345
// src: PC_PDB_2019 0x142a12cd0: fCombatThreatLOFExpireTime. One definition, two functions: its dynamic initializer 0x142a12cd0 and its atexit
// destructor 0x142b91190.
SettingT<GameSettingCollection> fCombatThreatLOFExpireTime("fCombatThreatLOFExpireTime", 0.25f);

// @f4 0x142a12db0  shared/formulas/CombatAIFormulas_Settings.cpp:1343
// src: PC_PDB_2019 0x142a12db0: fCombatThreatLOFSpeedThreshold. One definition, two functions: its dynamic initializer 0x142a12db0 and its atexit
// destructor 0x142b91210.
SettingT<GameSettingCollection> fCombatThreatLOFSpeedThreshold("fCombatThreatLOFSpeedThreshold", 2500.0f);

// @f4 0x142a12e20  shared/formulas/CombatAIFormulas_Settings.cpp:1346
// src: PC_PDB_2019 0x142a12e20: fCombatThreatMeleeExpireTime. One definition, two functions: its dynamic initializer 0x142a12e20 and its atexit
// destructor 0x142b91250.
SettingT<GameSettingCollection> fCombatThreatMeleeExpireTime("fCombatThreatMeleeExpireTime", 0.5f);

// @f4 0x142a12e90  shared/formulas/CombatAIFormulas_Settings.cpp:1338
// src: PC_PDB_2019 0x142a12e90: fCombatThreatMineEndTime. One definition, two functions: its dynamic initializer 0x142a12e90 and its atexit
// destructor 0x142b91290.
SettingT<GameSettingCollection> fCombatThreatMineEndTime("fCombatThreatMineEndTime", 3.0f);

// @f4 0x142a12fe0  shared/formulas/CombatAIFormulas_Settings.cpp:1320
// src: PC_PDB_2019 0x142a12fe0: fCombatThreatProjectileCacheVelocityTime. One definition, two functions: its dynamic initializer 0x142a12fe0 and its atexit
// destructor 0x142b91350.
SettingT<GameSettingCollection> fCombatThreatProjectileCacheVelocityTime("fCombatThreatProjectileCacheVelocityTime", 0.1f);

// @f4 0x142a131a0  shared/formulas/CombatAIFormulas_Settings.cpp:1330
// src: PC_PDB_2019 0x142a131a0: fCombatThreatSetupPathEndTime. One definition, two functions: its dynamic initializer 0x142a131a0 and its atexit
// destructor 0x142b91450.
SettingT<GameSettingCollection> fCombatThreatSetupPathEndTime("fCombatThreatSetupPathEndTime", 10.0f);

// @f4 0x142a13360  shared/formulas/CombatAIFormulas_Settings.cpp:1321
// src: PC_PDB_2019 0x142a13360: fCombatThreatUpdateTimeMin. One definition, two functions: its dynamic initializer 0x142a13360 and its atexit
// destructor 0x142b91550.
SettingT<GameSettingCollection> fCombatThreatUpdateTimeMin("fCombatThreatUpdateTimeMin", 0.125f);

// @f4 0x142a133d0  shared/formulas/CombatAIFormulas_Settings.cpp:1318
// src: PC_PDB_2019 0x142a133d0: fCombatThreatViewCone. One definition, two functions: its dynamic initializer 0x142a133d0 and its atexit
// destructor 0x142b91590.
SettingT<GameSettingCollection> fCombatThreatViewCone("fCombatThreatViewCone", 120.0f);

// @f4 0x142a13600  shared/formulas/CombatAIFormulas_Settings.cpp:1638
// src: PC_PDB_2019 0x142a13600: fCombatUseTurretTargetAngleThreshold. One definition, two functions: its dynamic initializer 0x142a13600 and its atexit
// destructor 0x142b916d0.
SettingT<GameSettingCollection> fCombatUseTurretTargetAngleThreshold("fCombatUseTurretTargetAngleThreshold", 50.0f);

// @f4 0x142a13670  shared/formulas/CombatAIFormulas_Settings.cpp:1640
// src: PC_PDB_2019 0x142a13670: fCombatUseTurretUpdateTime. One definition, two functions: its dynamic initializer 0x142a13670 and its atexit
// destructor 0x142b91710.
SettingT<GameSettingCollection> fCombatUseTurretUpdateTime("fCombatUseTurretUpdateTime", 0.5f);

// @f4 0x142a13750  shared/formulas/CombatAIFormulas_Settings.cpp:1149
// src: PC_PDB_2019 0x142a13750: fCombatViewAngleThresholdMin. One definition, two functions: its dynamic initializer 0x142a13750 and its atexit
// destructor 0x142b91790.
SettingT<GameSettingCollection> fCombatViewAngleThresholdMin("fCombatViewAngleThresholdMin", 90.0f);

// @f4 0x142a137c0  shared/formulas/CombatAIFormulas_Settings.cpp:1151
// src: PC_PDB_2019 0x142a137c0: fCombatViewDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a137c0 and its atexit
// destructor 0x142b917d0.
SettingT<GameSettingCollection> fCombatViewDistanceThreshold("fCombatViewDistanceThreshold", 384.0f);

// @f4 0x142a13830  shared/formulas/CombatAIFormulas_Settings.cpp:1153
// src: PC_PDB_2019 0x142a13830: fCombatViewGlanceTimeMax. One definition, two functions: its dynamic initializer 0x142a13830 and its atexit
// destructor 0x142b91810.
SettingT<GameSettingCollection> fCombatViewGlanceTimeMax("fCombatViewGlanceTimeMax", 0.4f);

// @f4 0x142a138a0  shared/formulas/CombatAIFormulas_Settings.cpp:1152
// src: PC_PDB_2019 0x142a138a0: fCombatViewGlanceTimeMin. One definition, two functions: its dynamic initializer 0x142a138a0 and its atexit
// destructor 0x142b91850.
SettingT<GameSettingCollection> fCombatViewGlanceTimeMin("fCombatViewGlanceTimeMin", 0.25f);

// @f4 0x142a13980  shared/formulas/CombatAIFormulas_Settings.cpp:1156
// src: PC_PDB_2019 0x142a13980: fCombatViewPathDistanceMin. One definition, two functions: its dynamic initializer 0x142a13980 and its atexit
// destructor 0x142b918d0.
SettingT<GameSettingCollection> fCombatViewPathDistanceMin("fCombatViewPathDistanceMin", 128.0f);

// @f4 0x142a13a60  shared/formulas/CombatAIFormulas_Settings.cpp:1159
// src: PC_PDB_2019 0x142a13a60: fCombatViewPathUpdateTime. One definition, two functions: its dynamic initializer 0x142a13a60 and its atexit
// destructor 0x142b91950.
SettingT<GameSettingCollection> fCombatViewPathUpdateTime("fCombatViewPathUpdateTime", 0.1f);

// @f4 0x142a13ad0  shared/formulas/CombatAIFormulas_Settings.cpp:1155
// src: PC_PDB_2019 0x142a13ad0: fCombatViewPathWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a13ad0 and its atexit
// destructor 0x142b91990.
SettingT<GameSettingCollection> fCombatViewPathWaitTimeMax("fCombatViewPathWaitTimeMax", 5.0f);

// @f4 0x142a13c90  shared/formulas/CombatAIFormulas_Settings.cpp:1112
// src: PC_PDB_2019 0x142a13c90: iCombatAimMaxIterations. One definition, two functions: its dynamic initializer 0x142a13c90 and its atexit
// destructor 0x142b91a90.
SettingT<GameSettingCollection> iCombatAimMaxIterations("iCombatAimMaxIterations", 10);

// @f4 0x142a13cf0  shared/formulas/CombatAIFormulas_Settings.cpp:1772
// src: PC_PDB_2019 0x142a13cf0: iCombatAlternateTargetAttractionMinGroupCount. One definition, two functions: its dynamic initializer 0x142a13cf0 and its atexit
// destructor 0x142b91ad0.
SettingT<GameSettingCollection> iCombatAlternateTargetAttractionMinGroupCount("iCombatAlternateTargetAttractionMinGroupCount", 4);

// @f4 0x142a13d50  shared/formulas/CombatAIFormulas_Settings.cpp:582
// src: PC_PDB_2019 0x142a13d50: iCombatChargingAngleOffsetCount. One definition, two functions: its dynamic initializer 0x142a13d50 and its atexit
// destructor 0x142b91b10.
SettingT<GameSettingCollection> iCombatChargingAngleOffsetCount("iCombatChargingAngleOffsetCount", 2);

// @f4 0x142a13db0  shared/formulas/CombatAIFormulas_Settings.cpp:583
// src: PC_PDB_2019 0x142a13db0: iCombatChargingAngleOffsetGoalCount. One definition, two functions: its dynamic initializer 0x142a13db0 and its atexit
// destructor 0x142b91b50.
SettingT<GameSettingCollection> iCombatChargingAngleOffsetGoalCount("iCombatChargingAngleOffsetGoalCount", 2);

// @f4 0x142a13e10  shared/formulas/CombatAIFormulas_Settings.cpp:584
// src: PC_PDB_2019 0x142a13e10: iCombatChargingDirectionOffsetCount. One definition, two functions: its dynamic initializer 0x142a13e10 and its atexit
// destructor 0x142b91b90.
SettingT<GameSettingCollection> iCombatChargingDirectionOffsetCount("iCombatChargingDirectionOffsetCount", 2);

// @f4 0x142a13e70  shared/formulas/CombatAIFormulas_Settings.cpp:802
// src: PC_PDB_2019 0x142a13e70: iCombatCoverBlindFireMinClipCount. One definition, two functions: its dynamic initializer 0x142a13e70 and its atexit
// destructor 0x142b91bd0.
SettingT<GameSettingCollection> iCombatCoverBlindFireMinClipCount("iCombatCoverBlindFireMinClipCount", 5);

// @f4 0x142a13ed0  shared/formulas/CombatAIFormulas_Settings.cpp:867
// src: PC_PDB_2019 0x142a13ed0: iCombatCoverFlankMemberCount. One definition, two functions: its dynamic initializer 0x142a13ed0 and its atexit
// destructor 0x142b91c10.
SettingT<GameSettingCollection> iCombatCoverFlankMemberCount("iCombatCoverFlankMemberCount", 2);

// @f4 0x142a13f30  shared/formulas/CombatAIFormulas_Settings.cpp:729
// src: PC_PDB_2019 0x142a13f30: iCombatCoverMantleCollisionQueryCount. One definition, two functions: its dynamic initializer 0x142a13f30 and its atexit
// destructor 0x142b91c50.
SettingT<GameSettingCollection> iCombatCoverMantleCollisionQueryCount("iCombatMantleCollisionQueryCount", 6);

// @f4 0x142a13f90  shared/formulas/CombatAIFormulas_Settings.cpp:522
// src: PC_PDB_2019 0x142a13f90: iCombatFlankingAngleOffsetCount. One definition, two functions: its dynamic initializer 0x142a13f90 and its atexit
// destructor 0x142b91c90.
SettingT<GameSettingCollection> iCombatFlankingAngleOffsetCount("iCombatFlankingAngleOffsetCount", 2);

// @f4 0x142a13ff0  shared/formulas/CombatAIFormulas_Settings.cpp:523
// src: PC_PDB_2019 0x142a13ff0: iCombatFlankingAngleOffsetGoalCount. One definition, two functions: its dynamic initializer 0x142a13ff0 and its atexit
// destructor 0x142b91cd0.
SettingT<GameSettingCollection> iCombatFlankingAngleOffsetGoalCount("iCombatFlankingAngleOffsetGoalCount", 2);

// @f4 0x142a14050  shared/formulas/CombatAIFormulas_Settings.cpp:524
// src: PC_PDB_2019 0x142a14050: iCombatFlankingDirectionOffsetCount. One definition, two functions: its dynamic initializer 0x142a14050 and its atexit
// destructor 0x142b91d10.
SettingT<GameSettingCollection> iCombatFlankingDirectionOffsetCount("iCombatFlankingDirectionOffsetCount", 2);

// @f4 0x142a140b0  shared/formulas/CombatAIFormulas_Settings.cpp:1553
// src: PC_PDB_2019 0x142a140b0: iCombatFollowTargetGoalLocationCount. One definition, two functions: its dynamic initializer 0x142a140b0 and its atexit
// destructor 0x142b91d50.
SettingT<GameSettingCollection> iCombatFollowTargetGoalLocationCount("iCombatFollowTargetGoalLocationCount", 24);

// @f4 0x142a14110  shared/formulas/CombatAIFormulas_Settings.cpp:85
// src: PC_PDB_2019 0x142a14110: iCombatGroupMemberKilledGlanceCount. One definition, two functions: its dynamic initializer 0x142a14110 and its atexit
// destructor 0x142b91d90.
SettingT<GameSettingCollection> iCombatGroupMemberKilledGlanceCount("iCombatGroupMemberKilledGlanceCount", 2);

// @f4 0x142a14170  shared/formulas/CombatAIFormulas_Settings.cpp:977
// src: PC_PDB_2019 0x142a14170: iCombatHoverLocationCheckCount. One definition, two functions: its dynamic initializer 0x142a14170 and its atexit
// destructor 0x142b91dd0.
SettingT<GameSettingCollection> iCombatHoverLocationCheckCount("iCombatHoverLocationCheckCount", 8);

// @f4 0x142a141d0  shared/formulas/CombatAIFormulas_Settings.cpp:459
// src: PC_PDB_2019 0x142a141d0: iCombatMaintainOptimalRangeLocationCount. One definition, two functions: its dynamic initializer 0x142a141d0 and its atexit
// destructor 0x142b91e10.
SettingT<GameSettingCollection> iCombatMaintainOptimalRangeLocationCount("iCombatMaintainOptimalRangeLocationCount", 5);

// @f4 0x142a14230  shared/formulas/CombatAIFormulas_Settings.cpp:38
// src: PC_PDB_2019 0x142a14230: iCombatOptimalRangeTargetVisibilityGroupCount. One definition, two functions: its dynamic initializer 0x142a14230 and its atexit
// destructor 0x142b91e50.
SettingT<GameSettingCollection> iCombatOptimalRangeTargetVisibilityGroupCount("iCombatOptimalRangeTargetVisibilityGroupCount", 2);

// @f4 0x142a14290  shared/formulas/CombatAIFormulas_Settings.cpp:1521
// src: PC_PDB_2019 0x142a14290: iCombatPathingSplineSubSegmentCount. One definition, two functions: its dynamic initializer 0x142a14290 and its atexit
// destructor 0x142b91e90.
SettingT<GameSettingCollection> iCombatPathingSplineSubSegmentCount("iCombatPathingSplineSubSegmentCount", 10);

// @f4 0x142a142f0  shared/formulas/CombatAIFormulas_Settings.cpp:1534
// src: PC_PDB_2019 0x142a142f0: iCombatPathingStraightPathIntervalMaxCount. One definition, two functions: its dynamic initializer 0x142a142f0 and its atexit
// destructor 0x142b91ed0.
SettingT<GameSettingCollection> iCombatPathingStraightPathIntervalMaxCount("iCombatPathingStraightPathIntervalMaxCount", 4);

// @f4 0x142a14350  shared/formulas/CombatAIFormulas_Settings.cpp:352
// src: PC_PDB_2019 0x142a14350: iCombatRangedGrenadeThrowAtGroupTargetCountMax. One definition, two functions: its dynamic initializer 0x142a14350 and its atexit
// destructor 0x142b91f10.
SettingT<GameSettingCollection> iCombatRangedGrenadeThrowAtGroupTargetCountMax("iCombatRangedGrenadeThrowAtGroupTargetCountMax", 3);

// @f4 0x142a143b0  shared/formulas/CombatAIFormulas_Settings.cpp:351
// src: PC_PDB_2019 0x142a143b0: iCombatRangedGrenadeThrowAtGroupTargetCountMin. One definition, two functions: its dynamic initializer 0x142a143b0 and its atexit
// destructor 0x142b91f50.
SettingT<GameSettingCollection> iCombatRangedGrenadeThrowAtGroupTargetCountMin("iCombatRangedGrenadeThrowAtGroupTargetCountMin", 2);

// @f4 0x142a14410  shared/formulas/CombatAIFormulas_Settings.cpp:146
// src: PC_PDB_2019 0x142a14410: iCombatRetargetAttackMinimumTargetCount. One definition, two functions: its dynamic initializer 0x142a14410 and its atexit
// destructor 0x142b91f90.
SettingT<GameSettingCollection> iCombatRetargetAttackMinimumTargetCount("iCombatRetargetAttackMinimumTargetCount", 2);

// @f4 0x142a14470  shared/formulas/CombatAIFormulas_Settings.cpp:1489
// src: PC_PDB_2019 0x142a14470: iCombatSearchDoorFailureMax. One definition, two functions: its dynamic initializer 0x142a14470 and its atexit
// destructor 0x142b91fd0.
SettingT<GameSettingCollection> iCombatSearchDoorFailureMax("iCombatSearchDoorFailureMax", 3);

// @f4 0x142a144d0  shared/formulas/CombatAIFormulas_Settings.cpp:1356
// src: PC_PDB_2019 0x142a144d0: iCombatStealthPointDetectionSoundThreshold. One definition, two functions: its dynamic initializer 0x142a144d0 and its atexit
// destructor 0x142b92010.
SettingT<GameSettingCollection> iCombatStealthPointDetectionSoundThreshold("iCombatStealthPointDetectionSoundThreshold", 30);

// @f4 0x142a14530  shared/formulas/CombatAIFormulas_Settings.cpp:1354
// src: PC_PDB_2019 0x142a14530: iCombatStealthPointDetectionVisualThreshold. One definition, two functions: its dynamic initializer 0x142a14530 and its atexit
// destructor 0x142b92050.
SettingT<GameSettingCollection> iCombatStealthPointDetectionVisualThreshold("iCombatStealthPointDetectionVisualThreshold", 25);

// @f4 0x142a14590  shared/formulas/CombatAIFormulas_Settings.cpp:1355
// src: PC_PDB_2019 0x142a14590: iCombatStealthPointSneakDetectionSoundThreshold. One definition, two functions: its dynamic initializer 0x142a14590 and its atexit
// destructor 0x142b92090.
SettingT<GameSettingCollection> iCombatStealthPointSneakDetectionSoundThreshold("iCombatStealthPointSneakDetectionSoundThreshold", 40);

// @f4 0x142a145f0  shared/formulas/CombatAIFormulas_Settings.cpp:1353
// src: PC_PDB_2019 0x142a145f0: iCombatStealthPointSneakDetectionVisualThreshold. One definition, two functions: its dynamic initializer 0x142a145f0 and its atexit
// destructor 0x142b920d0.
SettingT<GameSettingCollection> iCombatStealthPointSneakDetectionVisualThreshold("iCombatStealthPointSneakDetectionVisualThreshold", 70);

// @f4 0x142a14650  shared/formulas/CombatAIFormulas_Settings.cpp:670
// src: PC_PDB_2019 0x142a14650: iCombatTargetLocationCount. One definition, two functions: its dynamic initializer 0x142a14650 and its atexit
// destructor 0x142b92110.
SettingT<GameSettingCollection> iCombatTargetLocationCount("iCombatTargetLocationCount", 24);

// @f4 0x142a146b0  shared/formulas/CombatAIFormulas_Settings.cpp:1726
// src: PC_PDB_2019 0x142a146b0: iCombatTargetSelectorFocusTargetMinLevel. One definition, two functions: its dynamic initializer 0x142a146b0 and its atexit
// destructor 0x142b92150.
SettingT<GameSettingCollection> iCombatTargetSelectorFocusTargetMinLevel("iCombatTargetSelectorFocusTargetMinLevel", 25);

// @f4 0x142a14710  shared/formulas/CombatAIFormulas_Settings.cpp:1704
// src: PC_PDB_2019 0x142a14710: iCombatTargetSelectorTargetSharedPenaltyThreshold. One definition, two functions: its dynamic initializer 0x142a14710 and its atexit
// destructor 0x142b92190.
SettingT<GameSettingCollection> iCombatTargetSelectorTargetSharedPenaltyThreshold("iCombatTargetSelectorTargetSharedPenaltyThreshold", 2);

// @f4 0x142a14770  shared/formulas/CombatAIFormulas_Settings.cpp:61
// src: PC_PDB_2019 0x142a14770: iCombatUnloadedActorLastSeenTimeLimit. One definition, two functions: its dynamic initializer 0x142a14770 and its atexit
// destructor 0x142b921d0.
SettingT<GameSettingCollection> iCombatUnloadedActorLastSeenTimeLimit("iCombatUnloadedActorLastSeenTimeLimit", 6);

// @f4 0x142a147d0  shared/formulas/CombatAIFormulas_Settings.cpp:603
// src: PC_PDB_2019 0x142a147d0: uiCombatChargingRepathThresholdFail. One definition, two functions: its dynamic initializer 0x142a147d0 and its atexit
// destructor 0x142b92210.
SettingT<GameSettingCollection> uiCombatChargingRepathThresholdFail("uiCombatChargingRepathThresholdFail", 6u);

// @f4 0x142a14830  shared/formulas/CombatAIFormulas_Settings.cpp:602
// src: PC_PDB_2019 0x142a14830: uiCombatChargingRepathThresholdGoDirect. One definition, two functions: its dynamic initializer 0x142a14830 and its atexit
// destructor 0x142b92250.
SettingT<GameSettingCollection> uiCombatChargingRepathThresholdGoDirect("uiCombatChargingRepathThresholdGoDirect", 3u);

// @f4 0x142b7b050
// src: PC_PDB_2019 0x1429ec2c0: bCombatChargingAimPowerAttacks. One definition, two functions: its dynamic initializer 0x1429ec2c0 and its atexit
// destructor 0x142b7b050.
SettingT<GameSettingCollection> bCombatChargingAimPowerAttacks("bCombatChargingAimPowerAttacks", true);

// @f4 0x142b7b090
// src: PC_PDB_2019 0x1429ec320: bCombatFurnitureShouldReload. One definition, two functions: its dynamic initializer 0x1429ec320 and its atexit
// destructor 0x142b7b090.
SettingT<GameSettingCollection> bCombatFurnitureShouldReload("bCombatFurnitureShouldReload", false);

// @f4 0x142b7b0d0
// src: PC_PDB_2019 0x1429ec380: fCombatAcquireArmorFindBatteryDistance. One definition, two functions: its dynamic initializer 0x1429ec380 and its atexit
// destructor 0x142b7b0d0.
SettingT<GameSettingCollection> fCombatAcquireArmorFindBatteryDistance("fCombatAcquireArmorFindBatteryDistance", 384.0f);

// @f4 0x142b7b110
// src: PC_PDB_2019 0x1429ec3f0: fCombatAcquireItemPickupAnimationDelay. One definition, two functions: its dynamic initializer 0x1429ec3f0 and its atexit
// destructor 0x142b7b110.
SettingT<GameSettingCollection> fCombatAcquireItemPickupAnimationDelay("fCombatAcquireItemPickupAnimationDelay", 0.0f);

// @f4 0x142b7b150
// src: PC_PDB_2019 0x1429ec460: fCombatAcquireItemReachMult. One definition, two functions: its dynamic initializer 0x1429ec460 and its atexit
// destructor 0x142b7b150.
SettingT<GameSettingCollection> fCombatAcquireItemReachMult("fCombatAcquireItemReachMult", 2.0f);

// @f4 0x142b7b190
// src: PC_PDB_2019 0x1429ec4d0: fCombatAcquireItemSecondaryReachMult. One definition, two functions: its dynamic initializer 0x1429ec4d0 and its atexit
// destructor 0x142b7b190.
SettingT<GameSettingCollection> fCombatAcquireItemSecondaryReachMult("fCombatAcquireItemSecondaryReachMult", 3.0f);

// @f4 0x142b7b1d0
// src: PC_PDB_2019 0x1429ec540: fCombatAcquireObjectAvoidTargetRadius. One definition, two functions: its dynamic initializer 0x1429ec540 and its atexit
// destructor 0x142b7b1d0.
SettingT<GameSettingCollection> fCombatAcquireObjectAvoidTargetRadius("fCombatAcquireObjectAvoidTargetRadius", 256.0f);

// @f4 0x142b7b210
// src: PC_PDB_2019 0x1429ec5b0: fCombatAcquireObjectCloseDistanceMax. One definition, two functions: its dynamic initializer 0x1429ec5b0 and its atexit
// destructor 0x142b7b210.
SettingT<GameSettingCollection> fCombatAcquireObjectCloseDistanceMax("fCombatAcquireObjectCloseDistanceMax", 768.0f);

// @f4 0x142b7b250
// src: PC_PDB_2019 0x1429ec620: fCombatAcquireObjectCloseDistanceMin. One definition, two functions: its dynamic initializer 0x1429ec620 and its atexit
// destructor 0x142b7b250.
SettingT<GameSettingCollection> fCombatAcquireObjectCloseDistanceMin("fCombatAcquireObjectCloseDistanceMin", 256.0f);

// @f4 0x142b7b290
// src: PC_PDB_2019 0x1429ec690: fCombatAcquireObjectDisarmedAcquireTime. One definition, two functions: its dynamic initializer 0x1429ec690 and its atexit
// destructor 0x142b7b290.
SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedAcquireTime("fCombatAcquireObjectDisarmedAcquireTime", 0.5f);

// @f4 0x142b7b2d0
// src: PC_PDB_2019 0x1429ec700: fCombatAcquireObjectDisarmedDistanceMax. One definition, two functions: its dynamic initializer 0x1429ec700 and its atexit
// destructor 0x142b7b2d0.
SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedDistanceMax("fCombatAcquireObjectDisarmedDistanceMax", 2048.0f);

// @f4 0x142b7b310
// src: PC_PDB_2019 0x1429ec770: fCombatAcquireObjectDisarmedDistanceMin. One definition, two functions: its dynamic initializer 0x1429ec770 and its atexit
// destructor 0x142b7b310.
SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedDistanceMin("fCombatAcquireObjectDisarmedDistanceMin", 512.0f);

// @f4 0x142b7b350
// src: PC_PDB_2019 0x1429ec7e0: fCombatAcquireObjectDisarmedTime. One definition, two functions: its dynamic initializer 0x1429ec7e0 and its atexit
// destructor 0x142b7b350.
SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedTime("fCombatAcquireObjectDisarmedTime", 30.0f);

// @f4 0x142b7b390
// src: PC_PDB_2019 0x1429ec850: fCombatAcquireObjectMaximumDistance. One definition, two functions: its dynamic initializer 0x1429ec850 and its atexit
// destructor 0x142b7b390.
SettingT<GameSettingCollection> fCombatAcquireObjectMaximumDistance("fCombatAcquireObjectMaximumDistance", 6144.0f);

// @f4 0x142b7b3d0
// src: PC_PDB_2019 0x1429ec8c0: fCombatAcquireObjectMinimumDefensiveScoreMult. One definition, two functions: its dynamic initializer 0x1429ec8c0 and its atexit
// destructor 0x142b7b3d0.
SettingT<GameSettingCollection> fCombatAcquireObjectMinimumDefensiveScoreMult("fCombatAcquireObjectMinimumDefensiveScoreMult", 3.0f);

// @f4 0x142b7b410
// src: PC_PDB_2019 0x1429ec930: fCombatAcquireObjectMinimumOffensiveScoreMult. One definition, two functions: its dynamic initializer 0x1429ec930 and its atexit
// destructor 0x142b7b410.
SettingT<GameSettingCollection> fCombatAcquireObjectMinimumOffensiveScoreMult("fCombatAcquireObjectMinimumOffensiveScoreMult", 3.0f);

// @f4 0x142b7b450
// src: PC_PDB_2019 0x1429ec9a0: fCombatAcquireObjectMinimumTargetDistance. One definition, two functions: its dynamic initializer 0x1429ec9a0 and its atexit
// destructor 0x142b7b450.
SettingT<GameSettingCollection> fCombatAcquireObjectMinimumTargetDistance("fCombatAcquireObjectMinimumTargetDistance", 384.0f);

// @f4 0x142b7b490
// src: PC_PDB_2019 0x1429eca10: fCombatAcquireObjectOptimalRangeOffset. One definition, two functions: its dynamic initializer 0x1429eca10 and its atexit
// destructor 0x142b7b490.
SettingT<GameSettingCollection> fCombatAcquireObjectOptimalRangeOffset("fCombatAcquireObjectOptimalRangeOffset", 384.0f);

// @f4 0x142b7b4d0
// src: PC_PDB_2019 0x1429eca80: fCombatAcquireObjectPickupSecondaryItemScoreMult. One definition, two functions: its dynamic initializer 0x1429eca80 and its atexit
// destructor 0x142b7b4d0.
SettingT<GameSettingCollection> fCombatAcquireObjectPickupSecondaryItemScoreMult("fCombatAcquireObjectPickupSecondaryItemScoreMult", 0.75f);

// @f4 0x142b7b510
// src: PC_PDB_2019 0x1429ecaf0: fCombatAcquireObjectRangedDistanceMax. One definition, two functions: its dynamic initializer 0x1429ecaf0 and its atexit
// destructor 0x142b7b510.
SettingT<GameSettingCollection> fCombatAcquireObjectRangedDistanceMax("fCombatAcquireObjectRangedDistanceMax", 2048.0f);

// @f4 0x142b7b550
// src: PC_PDB_2019 0x1429ecb60: fCombatAcquireObjectRangedDistanceMin. One definition, two functions: its dynamic initializer 0x1429ecb60 and its atexit
// destructor 0x142b7b550.
SettingT<GameSettingCollection> fCombatAcquireObjectRangedDistanceMin("fCombatAcquireObjectRangedDistanceMin", 512.0f);

// @f4 0x142b7b590
// src: PC_PDB_2019 0x1429ecbd0: fCombatAcquireObjectRetryDelay. One definition, two functions: its dynamic initializer 0x1429ecbd0 and its atexit
// destructor 0x142b7b590.
SettingT<GameSettingCollection> fCombatAcquireObjectRetryDelay("fCombatAcquireObjectRetryDelay", 0.25f);

// @f4 0x142b7b5d0
// src: PC_PDB_2019 0x1429ecc40: fCombatAcquireObjectScoreCostMult. One definition, two functions: its dynamic initializer 0x1429ecc40 and its atexit
// destructor 0x142b7b5d0.
SettingT<GameSettingCollection> fCombatAcquireObjectScoreCostMult("fCombatAcquireObjectScoreCostMult", 4096.0f);

// @f4 0x142b7b610
// src: PC_PDB_2019 0x1429eccb0: fCombatAcquireObjectScoreRatioMax. One definition, two functions: its dynamic initializer 0x1429eccb0 and its atexit
// destructor 0x142b7b610.
SettingT<GameSettingCollection> fCombatAcquireObjectScoreRatioMax("fCombatAcquireObjectScoreRatioMax", 5.0f);

// @f4 0x142b7b650
// src: PC_PDB_2019 0x1429ecd20: fCombatAcquireObjectSearchDisarmedFailedDelay. One definition, two functions: its dynamic initializer 0x1429ecd20 and its atexit
// destructor 0x142b7b650.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchDisarmedFailedDelay("fCombatAcquireObjectSearchDisarmedFailedDelay", 2.0f);

// @f4 0x142b7b690
// src: PC_PDB_2019 0x1429ecd90: fCombatAcquireObjectSearchDistanceBuffer. One definition, two functions: its dynamic initializer 0x1429ecd90 and its atexit
// destructor 0x142b7b690.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchDistanceBuffer("fCombatAcquireObjectSearchDistanceBuffer", 1024.0f);

// @f4 0x142b7b6d0
// src: PC_PDB_2019 0x1429ece00: fCombatAcquireObjectSearchFailedDelay. One definition, two functions: its dynamic initializer 0x1429ece00 and its atexit
// destructor 0x142b7b6d0.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchFailedDelay("fCombatAcquireObjectSearchFailedDelay", 5.0f);

// @f4 0x142b7b710
// src: PC_PDB_2019 0x1429ece70: fCombatAcquireObjectSearchRadiusBuffer. One definition, two functions: its dynamic initializer 0x1429ece70 and its atexit
// destructor 0x142b7b710.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchRadiusBuffer("fCombatAcquireObjectSearchRadiusBuffer", 384.0f);

// @f4 0x142b7b750
// src: PC_PDB_2019 0x1429ecee0: fCombatAcquireObjectSearchSuccessDelay. One definition, two functions: its dynamic initializer 0x1429ecee0 and its atexit
// destructor 0x142b7b750.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchSuccessDelay("fCombatAcquireObjectSearchSuccessDelay", 15.0f);

// @f4 0x142b7b790
// src: PC_PDB_2019 0x1429ecf50: fCombatAcquireObjectTargetDistanceCheck. One definition, two functions: its dynamic initializer 0x1429ecf50 and its atexit
// destructor 0x142b7b790.
SettingT<GameSettingCollection> fCombatAcquireObjectTargetDistanceCheck("fCombatAcquireObjectTargetDistanceCheck", 256.0f);

// @f4 0x142b7b7d0
// src: PC_PDB_2019 0x1429ecfc0: fCombatAcquireObjectTargetSeenRecentlyTime. One definition, two functions: its dynamic initializer 0x1429ecfc0 and its atexit
// destructor 0x142b7b7d0.
SettingT<GameSettingCollection> fCombatAcquireObjectTargetSeenRecentlyTime("fCombatAcquireObjectTargetSeenRecentlyTime", 5.0f);

// @f4 0x142b7b810
// src: PC_PDB_2019 0x1429ed030: fCombatAcquireObjectUnarmedDistanceMax. One definition, two functions: its dynamic initializer 0x1429ed030 and its atexit
// destructor 0x142b7b810.
SettingT<GameSettingCollection> fCombatAcquireObjectUnarmedDistanceMax("fCombatAcquireObjectUnarmedDistanceMax", 2048.0f);

// @f4 0x142b7b850
// src: PC_PDB_2019 0x1429ed0a0: fCombatAcquireObjectUnarmedDistanceMin. One definition, two functions: its dynamic initializer 0x1429ed0a0 and its atexit
// destructor 0x142b7b850.
SettingT<GameSettingCollection> fCombatAcquireObjectUnarmedDistanceMin("fCombatAcquireObjectUnarmedDistanceMin", 256.0f);

// @f4 0x142b7b890
// src: PC_PDB_2019 0x1429ed110: fCombatAcquireOptimalRangeAvoidTargetDistance. One definition, two functions: its dynamic initializer 0x1429ed110 and its atexit
// destructor 0x142b7b890.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeAvoidTargetDistance("fCombatAcquireOptimalRangeAvoidTargetDistance", 192.0f);

// @f4 0x142b7b8d0
// src: PC_PDB_2019 0x1429ed180: fCombatAcquireOptimalRangeAvoidTargetOffset. One definition, two functions: its dynamic initializer 0x1429ed180 and its atexit
// destructor 0x142b7b8d0.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeAvoidTargetOffset("fCombatAcquireOptimalRangeAvoidTargetOffset", 32.0f);

// @f4 0x142b7b910
// src: PC_PDB_2019 0x1429ed1f0: fCombatAcquireOptimalRangeFindPartnerDistance. One definition, two functions: its dynamic initializer 0x1429ed1f0 and its atexit
// destructor 0x142b7b910.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeFindPartnerDistance("fCombatAcquireOptimalRangeFindPartnerDistance", 768.0f);

// @f4 0x142b7b950
// src: PC_PDB_2019 0x1429ed260: fCombatAcquireOptimalRangeInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429ed260 and its atexit
// destructor 0x142b7b950.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeInitialUpdateTime("fCombatAcquireOptimalRangeInitialUpdateTime", 1.0f);

// @f4 0x142b7b990
// src: PC_PDB_2019 0x1429ed2d0: fCombatAcquireOptimalRangeMinMovementDistance. One definition, two functions: its dynamic initializer 0x1429ed2d0 and its atexit
// destructor 0x142b7b990.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeMinMovementDistance("fCombatAcquireOptimalRangeMinMovementDistance", 256.0f);

// @f4 0x142b7b9d0
// src: PC_PDB_2019 0x1429ed340: fCombatAcquireOptimalRangeUpdateTime. One definition, two functions: its dynamic initializer 0x1429ed340 and its atexit
// destructor 0x142b7b9d0.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeUpdateTime("fCombatAcquireOptimalRangeUpdateTime", 0.5f);

// @f4 0x142b7ba10
// src: PC_PDB_2019 0x1429ed3b0: fCombatAcquireTargetRange. One definition, two functions: its dynamic initializer 0x1429ed3b0 and its atexit
// destructor 0x142b7ba10.
SettingT<GameSettingCollection> fCombatAcquireTargetRange("fCombatAcquireTargetRange", 128.0f);

// @f4 0x142b7ba50
// src: PC_PDB_2019 0x1429ed420: fCombatAcquireTurretFindAmmoDistance. One definition, two functions: its dynamic initializer 0x1429ed420 and its atexit
// destructor 0x142b7ba50.
SettingT<GameSettingCollection> fCombatAcquireTurretFindAmmoDistance("fCombatAcquireTurretFindAmmoDistance", 384.0f);

// @f4 0x142b7ba90
// src: PC_PDB_2019 0x1429ed490: fCombatAcquireTurretTargetAngleThreshold. One definition, two functions: its dynamic initializer 0x1429ed490 and its atexit
// destructor 0x142b7ba90.
SettingT<GameSettingCollection> fCombatAcquireTurretTargetAngleThreshold("fCombatAcquireTurretTargetAngleThreshold", 40.0f);

// @f4 0x142b7bad0
// src: PC_PDB_2019 0x1429ed500: fCombatAcquireWeaponFindAmmoDistance. One definition, two functions: its dynamic initializer 0x1429ed500 and its atexit
// destructor 0x142b7bad0.
SettingT<GameSettingCollection> fCombatAcquireWeaponFindAmmoDistance("fCombatAcquireWeaponFindAmmoDistance", 384.0f);

// @f4 0x142b7bb10
// src: PC_PDB_2019 0x1429ed570: fCombatAcquireWeaponMeleeScoreMult. One definition, two functions: its dynamic initializer 0x1429ed570 and its atexit
// destructor 0x142b7bb10.
SettingT<GameSettingCollection> fCombatAcquireWeaponMeleeScoreMult("fCombatAcquireWeaponMeleeScoreMult", 0.5f);

// @f4 0x142b7bb50
// src: PC_PDB_2019 0x1429ed5e0: fCombatActiveOptimalRangeMaxRangeOffset. One definition, two functions: its dynamic initializer 0x1429ed5e0 and its atexit
// destructor 0x142b7bb50.
SettingT<GameSettingCollection> fCombatActiveOptimalRangeMaxRangeOffset("fCombatActiveOptimalRangeMaxRangeOffset", 128.0f);

// @f4 0x142b7bb90
// src: PC_PDB_2019 0x1429ed650: fCombatActiveOptimalRangeTargetHeightMult. One definition, two functions: its dynamic initializer 0x1429ed650 and its atexit
// destructor 0x142b7bb90.
SettingT<GameSettingCollection> fCombatActiveOptimalRangeTargetHeightMult("fCombatActiveOptimalRangeTargetHeightMult", 2.0f);

// @f4 0x142b7bbd0
// src: PC_PDB_2019 0x1429ed6c0: fCombatAdjustRangeAngleChanceMax. One definition, two functions: its dynamic initializer 0x1429ed6c0 and its atexit
// destructor 0x142b7bbd0.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleChanceMax("fCombatAdjustRangeAngleChanceMax", 0.75f);

// @f4 0x142b7bc10
// src: PC_PDB_2019 0x1429ed730: fCombatAdjustRangeAngleChanceMin. One definition, two functions: its dynamic initializer 0x1429ed730 and its atexit
// destructor 0x142b7bc10.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleChanceMin("fCombatAdjustRangeAngleChanceMin", 0.5f);

// @f4 0x142b7bc50
// src: PC_PDB_2019 0x1429ed7a0: fCombatAdjustRangeAngleMax. One definition, two functions: its dynamic initializer 0x1429ed7a0 and its atexit
// destructor 0x142b7bc50.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleMax("fCombatAdjustRangeAngleMax", 45.0f);

// @f4 0x142b7bc90
// src: PC_PDB_2019 0x1429ed810: fCombatAdjustRangeAngleMin. One definition, two functions: its dynamic initializer 0x1429ed810 and its atexit
// destructor 0x142b7bc90.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleMin("fCombatAdjustRangeAngleMin", 30.0f);

// @f4 0x142b7bcd0
// src: PC_PDB_2019 0x1429ed880: fCombatAdjustRangeAngleTargetAimCone. One definition, two functions: its dynamic initializer 0x1429ed880 and its atexit
// destructor 0x142b7bcd0.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleTargetAimCone("fCombatAdjustRangeAngleTargetAimCone", 2.5f);

// @f4 0x142b7bd10
// src: PC_PDB_2019 0x1429ed8f0: fCombatAdjustRangeBufferDistance. One definition, two functions: its dynamic initializer 0x1429ed8f0 and its atexit
// destructor 0x142b7bd10.
SettingT<GameSettingCollection> fCombatAdjustRangeBufferDistance("fCombatAdjustRangeBufferDistance", 64.0f);

// @f4 0x142b7bd50
// src: PC_PDB_2019 0x1429ed960: fCombatAdjustRangeChanceMax. One definition, two functions: its dynamic initializer 0x1429ed960 and its atexit
// destructor 0x142b7bd50.
SettingT<GameSettingCollection> fCombatAdjustRangeChanceMax("fCombatAdjustRangeChanceMax", 1.0f);

// @f4 0x142b7bd90
// src: PC_PDB_2019 0x1429ed9d0: fCombatAdjustRangeChanceMin. One definition, two functions: its dynamic initializer 0x1429ed9d0 and its atexit
// destructor 0x142b7bd90.
SettingT<GameSettingCollection> fCombatAdjustRangeChanceMin("fCombatAdjustRangeChanceMin", 0.0f);

// @f4 0x142b7bdd0
// src: PC_PDB_2019 0x1429eda40: fCombatAdjustRangeCrouchChance. One definition, two functions: its dynamic initializer 0x1429eda40 and its atexit
// destructor 0x142b7bdd0.
SettingT<GameSettingCollection> fCombatAdjustRangeCrouchChance("fCombatAdjustRangeCrouchChance", 0.75f);

// @f4 0x142b7be10
// src: PC_PDB_2019 0x1429edab0: fCombatAdjustRangeCrouchDistanceMax. One definition, two functions: its dynamic initializer 0x1429edab0 and its atexit
// destructor 0x142b7be10.
SettingT<GameSettingCollection> fCombatAdjustRangeCrouchDistanceMax("fCombatAdjustRangeCrouchDistanceMax", 192.0f);

// @f4 0x142b7be50
// src: PC_PDB_2019 0x1429edb20: fCombatAdjustRangeDelayTimeMax. One definition, two functions: its dynamic initializer 0x1429edb20 and its atexit
// destructor 0x142b7be50.
SettingT<GameSettingCollection> fCombatAdjustRangeDelayTimeMax("fCombatAdjustRangeDelayTimeMax", 5.0f);

// @f4 0x142b7be90
// src: PC_PDB_2019 0x1429edb90: fCombatAdjustRangeDelayTimeMin. One definition, two functions: its dynamic initializer 0x1429edb90 and its atexit
// destructor 0x142b7be90.
SettingT<GameSettingCollection> fCombatAdjustRangeDelayTimeMin("fCombatAdjustRangeDelayTimeMin", 0.5f);

// @f4 0x142b7bed0
// src: PC_PDB_2019 0x1429edc00: fCombatAdjustRangeDirectionChanceMax. One definition, two functions: its dynamic initializer 0x1429edc00 and its atexit
// destructor 0x142b7bed0.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionChanceMax("fCombatAdjustRangeDirectionChanceMax", 0.9f);

// @f4 0x142b7bf10
// src: PC_PDB_2019 0x1429edc70: fCombatAdjustRangeDirectionChanceMid. One definition, two functions: its dynamic initializer 0x1429edc70 and its atexit
// destructor 0x142b7bf10.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionChanceMid("fCombatAdjustRangeDirectionChanceMid", 0.5f);

// @f4 0x142b7bf50
// src: PC_PDB_2019 0x1429edce0: fCombatAdjustRangeDirectionChanceMin. One definition, two functions: its dynamic initializer 0x1429edce0 and its atexit
// destructor 0x142b7bf50.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionChanceMin("fCombatAdjustRangeDirectionChanceMin", 0.1f);

// @f4 0x142b7bf90
// src: PC_PDB_2019 0x1429edd50: fCombatAdjustRangeDirectionDistanceMultMax. One definition, two functions: its dynamic initializer 0x1429edd50 and its atexit
// destructor 0x142b7bf90.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionDistanceMultMax("fCombatAdjustRangeDirectionDistanceMultMax", 0.75f);

// @f4 0x142b7bfd0
// src: PC_PDB_2019 0x1429eddc0: fCombatAdjustRangeDirectionDistanceMultMin. One definition, two functions: its dynamic initializer 0x1429eddc0 and its atexit
// destructor 0x142b7bfd0.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionDistanceMultMin("fCombatAdjustRangeDirectionDistanceMultMin", 0.25f);

// @f4 0x142b7c010
// src: PC_PDB_2019 0x1429ede30: fCombatAdjustRangeDistanceMultMax. One definition, two functions: its dynamic initializer 0x1429ede30 and its atexit
// destructor 0x142b7c010.
SettingT<GameSettingCollection> fCombatAdjustRangeDistanceMultMax("fCombatAdjustRangeDistanceMultMax", 8.0f);

// @f4 0x142b7c050
// src: PC_PDB_2019 0x1429edea0: fCombatAdjustRangeDistanceMultMin. One definition, two functions: its dynamic initializer 0x1429edea0 and its atexit
// destructor 0x142b7c050.
SettingT<GameSettingCollection> fCombatAdjustRangeDistanceMultMin("fCombatAdjustRangeDistanceMultMin", 4.0f);

// @f4 0x142b7c090
// src: PC_PDB_2019 0x1429edf10: fCombatAdjustRangeShuffleChance. One definition, two functions: its dynamic initializer 0x1429edf10 and its atexit
// destructor 0x142b7c090.
SettingT<GameSettingCollection> fCombatAdjustRangeShuffleChance("fCombatAdjustRangeShuffleChance", 1.0f);

// @f4 0x142b7c0d0
// src: PC_PDB_2019 0x1429edf80: fCombatAdjustRangeShuffleDistanceMult. One definition, two functions: its dynamic initializer 0x1429edf80 and its atexit
// destructor 0x142b7c0d0.
SettingT<GameSettingCollection> fCombatAdjustRangeShuffleDistanceMult("fCombatAdjustRangeShuffleDistanceMult", 0.67f);

// @f4 0x142b7c110
// src: PC_PDB_2019 0x1429edff0: fCombatAdjustRangeShuffleDistanceOffset. One definition, two functions: its dynamic initializer 0x1429edff0 and its atexit
// destructor 0x142b7c110.
SettingT<GameSettingCollection> fCombatAdjustRangeShuffleDistanceOffset("fCombatAdjustRangeShuffleDistanceOffset", 192.0f);

// @f4 0x142b7c150
// src: PC_PDB_2019 0x1429ee060: fCombatAdvanceInnerRadiusMax. One definition, two functions: its dynamic initializer 0x1429ee060 and its atexit
// destructor 0x142b7c150.
SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMax("fCombatAdvanceInnerRadiusMax", 512.0f);

// @f4 0x142b7c190
// src: PC_PDB_2019 0x1429ee0d0: fCombatAdvanceInnerRadiusMid. One definition, two functions: its dynamic initializer 0x1429ee0d0 and its atexit
// destructor 0x142b7c190.
SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMid("fCombatAdvanceInnerRadiusMid", 0.0f);

// @f4 0x142b7c1d0
// src: PC_PDB_2019 0x1429ee140: fCombatAdvanceInnerRadiusMin. One definition, two functions: its dynamic initializer 0x1429ee140 and its atexit
// destructor 0x142b7c1d0.
SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMin("fCombatAdvanceInnerRadiusMin", 0.0f);

// @f4 0x142b7c210
// src: PC_PDB_2019 0x1429ee1b0: fCombatAdvanceLastAttackedThreshold. One definition, two functions: its dynamic initializer 0x1429ee1b0 and its atexit
// destructor 0x142b7c210.
SettingT<GameSettingCollection> fCombatAdvanceLastAttackedThreshold("fCombatAdvanceLastAttackedThreshold", 10.0f);

// @f4 0x142b7c250
// src: PC_PDB_2019 0x1429ee220: fCombatAdvanceOuterRadiusMax. One definition, two functions: its dynamic initializer 0x1429ee220 and its atexit
// destructor 0x142b7c250.
SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMax("fCombatAdvanceOuterRadiusMax", 1024.0f);

// @f4 0x142b7c290
// src: PC_PDB_2019 0x1429ee290: fCombatAdvanceOuterRadiusMid. One definition, two functions: its dynamic initializer 0x1429ee290 and its atexit
// destructor 0x142b7c290.
SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMid("fCombatAdvanceOuterRadiusMid", 512.0f);

// @f4 0x142b7c2d0
// src: PC_PDB_2019 0x1429ee300: fCombatAdvanceOuterRadiusMin. One definition, two functions: its dynamic initializer 0x1429ee300 and its atexit
// destructor 0x142b7c2d0.
SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMin("fCombatAdvanceOuterRadiusMin", 256.0f);

// @f4 0x142b7c310
// src: PC_PDB_2019 0x1429ee370: fCombatAdvancePathRetryTime. One definition, two functions: its dynamic initializer 0x1429ee370 and its atexit
// destructor 0x142b7c310.
SettingT<GameSettingCollection> fCombatAdvancePathRetryTime("fCombatAdvancePathRetryTime", 1.0f);

// @f4 0x142b7c350
// src: PC_PDB_2019 0x1429ee3e0: fCombatAdvanceRadiusStaggerMult. One definition, two functions: its dynamic initializer 0x1429ee3e0 and its atexit
// destructor 0x142b7c350.
SettingT<GameSettingCollection> fCombatAdvanceRadiusStaggerMult("fCombatAdvanceRadiusStaggerMult", 0.0f);

// @f4 0x142b7c390
// src: PC_PDB_2019 0x1429ee450: fCombatAimDeltaThreshold. One definition, two functions: its dynamic initializer 0x1429ee450 and its atexit
// destructor 0x142b7c390.
SettingT<GameSettingCollection> fCombatAimDeltaThreshold("fCombatAimDeltaThreshold", 0.033f);

// @f4 0x142b7c3d0
// src: PC_PDB_2019 0x1429ee4c0: fCombatAimLastAttackLocationTimeLimit. One definition, two functions: its dynamic initializer 0x1429ee4c0 and its atexit
// destructor 0x142b7c3d0.
SettingT<GameSettingCollection> fCombatAimLastAttackLocationTimeLimit("fCombatAimLastAttackLocationTimeLimit", 10.0f);

// @f4 0x142b7c410
// src: PC_PDB_2019 0x1429ee530: fCombatAimLastKnownLocationTimeLimit. One definition, two functions: its dynamic initializer 0x1429ee530 and its atexit
// destructor 0x142b7c410.
SettingT<GameSettingCollection> fCombatAimLastKnownLocationTimeLimit("fCombatAimLastKnownLocationTimeLimit", 10.0f);

// @f4 0x142b7c450
// src: PC_PDB_2019 0x1429ee5a0: fCombatAimLastSeenLocationTimeLimit. One definition, two functions: its dynamic initializer 0x1429ee5a0 and its atexit
// destructor 0x142b7c450.
SettingT<GameSettingCollection> fCombatAimLastSeenLocationTimeLimit("fCombatAimLastSeenLocationTimeLimit", 10.0f);

// @f4 0x142b7c490
// src: PC_PDB_2019 0x1429ee610: fCombatAimMatchTargetAimDistance. One definition, two functions: its dynamic initializer 0x1429ee610 and its atexit
// destructor 0x142b7c490.
SettingT<GameSettingCollection> fCombatAimMatchTargetAimDistance("fCombatAimMatchTargetAimDistance", 2048.0f);

// @f4 0x142b7c4d0
// src: PC_PDB_2019 0x1429ee680: fCombatAimMatchTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee680 and its atexit
// destructor 0x142b7c4d0.
SettingT<GameSettingCollection> fCombatAimMatchTargetUpdateTime("fCombatAimMatchTargetUpdateTime", 0.25f);

// @f4 0x142b7c510
// src: PC_PDB_2019 0x1429ee6f0: fCombatAimMeleeHighPriorityPlayerUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee6f0 and its atexit
// destructor 0x142b7c510.
SettingT<GameSettingCollection> fCombatAimMeleeHighPriorityPlayerUpdateTime("fCombatAimMeleeHighPriorityPlayerUpdateTime", 0.0f);

// @f4 0x142b7c550
// src: PC_PDB_2019 0x1429ee760: fCombatAimMeleeHighPriorityUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee760 and its atexit
// destructor 0x142b7c550.
SettingT<GameSettingCollection> fCombatAimMeleeHighPriorityUpdateTime("fCombatAimMeleeHighPriorityUpdateTime", 0.1f);

// @f4 0x142b7c590
// src: PC_PDB_2019 0x1429ee7d0: fCombatAimMeleeUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee7d0 and its atexit
// destructor 0x142b7c590.
SettingT<GameSettingCollection> fCombatAimMeleeUpdateTime("fCombatAimMeleeUpdateTime", 0.25f);

// @f4 0x142b7c5d0
// src: PC_PDB_2019 0x1429ee840: fCombatAimProjectileAdjacentLocationDistance. One definition, two functions: its dynamic initializer 0x1429ee840 and its atexit
// destructor 0x142b7c5d0.
SettingT<GameSettingCollection> fCombatAimProjectileAdjacentLocationDistance("fCombatAimProjectileAdjacentLocationDistance", 384.0f);

// @f4 0x142b7c610
// src: PC_PDB_2019 0x1429ee8b0: fCombatAimProjectileBlockedPartialTime. One definition, two functions: its dynamic initializer 0x1429ee8b0 and its atexit
// destructor 0x142b7c610.
SettingT<GameSettingCollection> fCombatAimProjectileBlockedPartialTime("fCombatAimProjectileBlockedPartialTime", 0.75f);

// @f4 0x142b7c650
// src: PC_PDB_2019 0x1429ee920: fCombatAimProjectileBlockedTime. One definition, two functions: its dynamic initializer 0x1429ee920 and its atexit
// destructor 0x142b7c650.
SettingT<GameSettingCollection> fCombatAimProjectileBlockedTime("fCombatAimProjectileBlockedTime", 1.5f);

// @f4 0x142b7c690
// src: PC_PDB_2019 0x1429ee990: fCombatAimProjectileDestructibleExplosionMinDamage. One definition, two functions: its dynamic initializer 0x1429ee990 and its atexit
// destructor 0x142b7c690.
SettingT<GameSettingCollection> fCombatAimProjectileDestructibleExplosionMinDamage("fCombatAimProjectileDestructibleExplosionMinDamage", 30.0f);

// @f4 0x142b7c6d0
// src: PC_PDB_2019 0x1429eea00: fCombatAimProjectileDestructibleMaxDamage. One definition, two functions: its dynamic initializer 0x1429eea00 and its atexit
// destructor 0x142b7c6d0.
SettingT<GameSettingCollection> fCombatAimProjectileDestructibleMaxDamage("fCombatAimProjectileDestructibleMaxDamage", 500.0f);

// @f4 0x142b7c710
// src: PC_PDB_2019 0x1429eea70: fCombatAimProjectileDestructibleMinDistance. One definition, two functions: its dynamic initializer 0x1429eea70 and its atexit
// destructor 0x142b7c710.
SettingT<GameSettingCollection> fCombatAimProjectileDestructibleMinDistance("fCombatAimProjectileDestructibleMinDistance", 512.0f);

// @f4 0x142b7c750
// src: PC_PDB_2019 0x1429eeae0: fCombatAimProjectileGroundMinRadius. One definition, two functions: its dynamic initializer 0x1429eeae0 and its atexit
// destructor 0x142b7c750.
SettingT<GameSettingCollection> fCombatAimProjectileGroundMinRadius("fCombatAimProjectileGroundMinRadius", 128.0f);

// @f4 0x142b7c790
// src: PC_PDB_2019 0x1429eeb50: fCombatAimProjectileLOSCheckTime. One definition, two functions: its dynamic initializer 0x1429eeb50 and its atexit
// destructor 0x142b7c790.
SettingT<GameSettingCollection> fCombatAimProjectileLOSCheckTime("fCombatAimProjectileLOSCheckTime", 0.5f);

// @f4 0x142b7c7d0
// src: PC_PDB_2019 0x1429eebc0: fCombatAimProjectileSuppressiveFireHitFraction. One definition, two functions: its dynamic initializer 0x1429eebc0 and its atexit
// destructor 0x142b7c7d0.
SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFireHitFraction("fCombatAimProjectileSuppressiveFireHitFraction", 0.5f);

// @f4 0x142b7c810
// src: PC_PDB_2019 0x1429eec30: fCombatAimProjectileSuppressiveFireLastVisibleHeightMult. One definition, two functions: its dynamic initializer 0x1429eec30 and its atexit
// destructor 0x142b7c810.
SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFireLastVisibleHeightMult("fCombatAimProjectileSuppressiveFireLastVisibleHeightMult", 0.5f);

// @f4 0x142b7c850
// src: PC_PDB_2019 0x1429eeca0: fCombatAimProjectileSuppressiveFirePullbackDistance. One definition, two functions: its dynamic initializer 0x1429eeca0 and its atexit
// destructor 0x142b7c850.
SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFirePullbackDistance("fCombatAimProjectileSuppressiveFirePullbackDistance", 16.0f);

// @f4 0x142b7c890
// src: PC_PDB_2019 0x1429eed10: fCombatAimProjectileUpdateDistanceMax. One definition, two functions: its dynamic initializer 0x1429eed10 and its atexit
// destructor 0x142b7c890.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateDistanceMax("fCombatAimProjectileUpdateDistanceMax", 512.0f);

// @f4 0x142b7c8d0
// src: PC_PDB_2019 0x1429eed80: fCombatAimProjectileUpdateDistanceMin. One definition, two functions: its dynamic initializer 0x1429eed80 and its atexit
// destructor 0x142b7c8d0.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateDistanceMin("fCombatAimProjectileUpdateDistanceMin", 256.0f);

// @f4 0x142b7c910
// src: PC_PDB_2019 0x1429eedf0: fCombatAimProjectileUpdateTimeMax. One definition, two functions: its dynamic initializer 0x1429eedf0 and its atexit
// destructor 0x142b7c910.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateTimeMax("fCombatAimProjectileUpdateTimeMax", 0.25f);

// @f4 0x142b7c950
// src: PC_PDB_2019 0x1429eee60: fCombatAimProjectileUpdateTimeMin. One definition, two functions: its dynamic initializer 0x1429eee60 and its atexit
// destructor 0x142b7c950.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateTimeMin("fCombatAimProjectileUpdateTimeMin", 0.0f);

// @f4 0x142b7c990
// src: PC_PDB_2019 0x1429eeed0: fCombatAimProjectileVarianceFeetMult. One definition, two functions: its dynamic initializer 0x1429eeed0 and its atexit
// destructor 0x142b7c990.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceFeetMult("fCombatAimProjectileVarianceFeetMult", 0.5f);

// @f4 0x142b7c9d0
// src: PC_PDB_2019 0x1429eef40: fCombatAimProjectileVarianceHeadMult. One definition, two functions: its dynamic initializer 0x1429eef40 and its atexit
// destructor 0x142b7c9d0.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceHeadMult("fCombatAimProjectileVarianceHeadMult", 0.33f);

// @f4 0x142b7ca10
// src: PC_PDB_2019 0x1429eefb0: fCombatAimProjectileVarianceLocationMult. One definition, two functions: its dynamic initializer 0x1429eefb0 and its atexit
// destructor 0x142b7ca10.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceLocationMult("fCombatAimProjectileVarianceLocationMult", 1.0f);

// @f4 0x142b7ca50
// src: PC_PDB_2019 0x1429ef020: fCombatAimProjectileVarianceTorsoMult. One definition, two functions: its dynamic initializer 0x1429ef020 and its atexit
// destructor 0x142b7ca50.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceTorsoMult("fCombatAimProjectileVarianceTorsoMult", 0.75f);

// @f4 0x142b7ca90
// src: PC_PDB_2019 0x1429ef090: fCombatAimTrackTargetLastKnownThreshold. One definition, two functions: its dynamic initializer 0x1429ef090 and its atexit
// destructor 0x142b7ca90.
SettingT<GameSettingCollection> fCombatAimTrackTargetLastKnownThreshold("fCombatAimTrackTargetLastKnownThreshold", 1.0f);

// @f4 0x142b7cad0
// src: PC_PDB_2019 0x1429ef100: fCombatAimTrackTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429ef100 and its atexit
// destructor 0x142b7cad0.
SettingT<GameSettingCollection> fCombatAimTrackTargetUpdateTime("fCombatAimTrackTargetUpdateTime", 0.33f);

// @f4 0x142b7cb10
// src: PC_PDB_2019 0x1429ef170: fCombatAlternateTargetAttackTime. One definition, two functions: its dynamic initializer 0x1429ef170 and its atexit
// destructor 0x142b7cb10.
SettingT<GameSettingCollection> fCombatAlternateTargetAttackTime("fCombatAlternateTargetAttackTime", 3.0f);

// @f4 0x142b7cb50
// src: PC_PDB_2019 0x1429ef1e0: fCombatAlternateTargetAttractionMaximumRange. One definition, two functions: its dynamic initializer 0x1429ef1e0 and its atexit
// destructor 0x142b7cb50.
SettingT<GameSettingCollection> fCombatAlternateTargetAttractionMaximumRange("fCombatAlternateTargetAttractionMaximumRange", 2048.0f);

// @f4 0x142b7cb90
// src: PC_PDB_2019 0x1429ef250: fCombatAlternateTargetCheckBlockedTime. One definition, two functions: its dynamic initializer 0x1429ef250 and its atexit
// destructor 0x142b7cb90.
SettingT<GameSettingCollection> fCombatAlternateTargetCheckBlockedTime("fCombatAlternateTargetCheckBlockedTime", 0.5f);

// @f4 0x142b7cbd0
// src: PC_PDB_2019 0x1429ef2c0: fCombatAlternateTargetDPSMult. One definition, two functions: its dynamic initializer 0x1429ef2c0 and its atexit
// destructor 0x142b7cbd0.
SettingT<GameSettingCollection> fCombatAlternateTargetDPSMult("fCombatAlternateTargetDPSMult", 1.0f);

// @f4 0x142b7cc10
// src: PC_PDB_2019 0x1429ef330: fCombatAlternateTargetMinimumRange. One definition, two functions: its dynamic initializer 0x1429ef330 and its atexit
// destructor 0x142b7cc10.
SettingT<GameSettingCollection> fCombatAlternateTargetMinimumRange("fCombatAlternateTargetMinimumRange", 512.0f);

// @f4 0x142b7cc50
// src: PC_PDB_2019 0x1429ef3a0: fCombatAlternateTargetSearchBoundDistance. One definition, two functions: its dynamic initializer 0x1429ef3a0 and its atexit
// destructor 0x142b7cc50.
SettingT<GameSettingCollection> fCombatAlternateTargetSearchBoundDistance("fCombatAlternateTargetSearchBoundDistance", 256.0f);

// @f4 0x142b7cc90
// src: PC_PDB_2019 0x1429ef410: fCombatAlternateTargetSearchDistance. One definition, two functions: its dynamic initializer 0x1429ef410 and its atexit
// destructor 0x142b7cc90.
SettingT<GameSettingCollection> fCombatAlternateTargetSearchDistance("fCombatAlternateTargetSearchDistance", 512.0f);

// @f4 0x142b7ccd0
// src: PC_PDB_2019 0x1429ef480: fCombatAlternateTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429ef480 and its atexit
// destructor 0x142b7ccd0.
SettingT<GameSettingCollection> fCombatAlternateTargetUpdateTime("fCombatAlternateTargetUpdateTime", 1.0f);

// @f4 0x142b7cd10
// src: PC_PDB_2019 0x1429ef4f0: fCombatAnimationDirectionTweenSpeed. One definition, two functions: its dynamic initializer 0x1429ef4f0 and its atexit
// destructor 0x142b7cd10.
SettingT<GameSettingCollection> fCombatAnimationDirectionTweenSpeed("fCombatAnimationDirectionTweenSpeed", 180.0f);

// @f4 0x142b7cd50
// src: PC_PDB_2019 0x1429ef560: fCombatAnticipateAttackReachMult. One definition, two functions: its dynamic initializer 0x1429ef560 and its atexit
// destructor 0x142b7cd50.
SettingT<GameSettingCollection> fCombatAnticipateAttackReachMult("fCombatAnticipateAttackReachMult", 1.5f);

// @f4 0x142b7cd90
// src: PC_PDB_2019 0x1429ef5d0: fCombatAnticipateAttackStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429ef5d0 and its atexit
// destructor 0x142b7cd90.
SettingT<GameSettingCollection> fCombatAnticipateAttackStrikeAngleMult("fCombatAnticipateAttackStrikeAngleMult", 1.25f);

// @f4 0x142b7cdd0
// src: PC_PDB_2019 0x1429ef640: fCombatAnticipateTime. One definition, two functions: its dynamic initializer 0x1429ef640 and its atexit
// destructor 0x142b7cdd0.
SettingT<GameSettingCollection> fCombatAnticipateTime("fCombatAnticipateTime", 0.5f);

// @f4 0x142b7ce10
// src: PC_PDB_2019 0x1429ef6b0: fCombatAnticipatedLocationCheckDistance. One definition, two functions: its dynamic initializer 0x1429ef6b0 and its atexit
// destructor 0x142b7ce10.
SettingT<GameSettingCollection> fCombatAnticipatedLocationCheckDistance("fCombatAnticipatedLocationCheckDistance", 32.0f);

// @f4 0x142b7ce50
// src: PC_PDB_2019 0x1429ef720: fCombatAnticipatedLocationMinTime. One definition, two functions: its dynamic initializer 0x1429ef720 and its atexit
// destructor 0x142b7ce50.
SettingT<GameSettingCollection> fCombatAnticipatedLocationMinTime("fCombatAnticipatedLocationMinTime", 0.0167f);

// @f4 0x142b7ce90
// src: PC_PDB_2019 0x1429ef790: fCombatApproachTargetSlowdownDecelerationMult. One definition, two functions: its dynamic initializer 0x1429ef790 and its atexit
// destructor 0x142b7ce90.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownDecelerationMult("fCombatApproachTargetSlowdownDecelerationMult", 10.0f);

// @f4 0x142b7ced0
// src: PC_PDB_2019 0x1429ef800: fCombatApproachTargetSlowdownDistance. One definition, two functions: its dynamic initializer 0x1429ef800 and its atexit
// destructor 0x142b7ced0.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownDistance("fCombatApproachTargetSlowdownDistance", 96.0f);

// @f4 0x142b7cf10
// src: PC_PDB_2019 0x1429ef870: fCombatApproachTargetSlowdownUpdateTime. One definition, two functions: its dynamic initializer 0x1429ef870 and its atexit
// destructor 0x142b7cf10.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownUpdateTime("fCombatApproachTargetSlowdownUpdateTime", 0.05f);

// @f4 0x142b7cf50
// src: PC_PDB_2019 0x1429ef8e0: fCombatApproachTargetSlowdownVelocityAngle. One definition, two functions: its dynamic initializer 0x1429ef8e0 and its atexit
// destructor 0x142b7cf50.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownVelocityAngle("fCombatApproachTargetSlowdownVelocityAngle", 45.0f);

// @f4 0x142b7cf90
// src: PC_PDB_2019 0x1429ef950: fCombatApproachTargetSprintBufferDistance. One definition, two functions: its dynamic initializer 0x1429ef950 and its atexit
// destructor 0x142b7cf90.
SettingT<GameSettingCollection> fCombatApproachTargetSprintBufferDistance("fCombatApproachTargetSprintBufferDistance", 128.0f);

// @f4 0x142b7cfd0
// src: PC_PDB_2019 0x1429ef9c0: fCombatApproachTargetSprintStopMovingRange. One definition, two functions: its dynamic initializer 0x1429ef9c0 and its atexit
// destructor 0x142b7cfd0.
SettingT<GameSettingCollection> fCombatApproachTargetSprintStopMovingRange("fCombatApproachTargetSprintStopMovingRange", 0.0f);

// @f4 0x142b7d010
// src: PC_PDB_2019 0x1429efa30: fCombatApproachTargetSprintStopRange. One definition, two functions: its dynamic initializer 0x1429efa30 and its atexit
// destructor 0x142b7d010.
SettingT<GameSettingCollection> fCombatApproachTargetSprintStopRange("fCombatApproachTargetSprintStopRange", 768.0f);

// @f4 0x142b7d050
// src: PC_PDB_2019 0x1429efaa0: fCombatApproachTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429efaa0 and its atexit
// destructor 0x142b7d050.
SettingT<GameSettingCollection> fCombatApproachTargetUpdateTime("fCombatApproachTargetUpdateTime", 0.25f);

// @f4 0x142b7d090
// src: PC_PDB_2019 0x1429efb10: fCombatAreaHoldPositionAttackRangeBufferDistance. One definition, two functions: its dynamic initializer 0x1429efb10 and its atexit
// destructor 0x142b7d090.
SettingT<GameSettingCollection> fCombatAreaHoldPositionAttackRangeBufferDistance("fCombatAreaHoldPositionAttackRangeBufferDistance", 128.0f);

// @f4 0x142b7d0d0
// src: PC_PDB_2019 0x1429efb80: fCombatAreaHoldPositionMinimumHeight. One definition, two functions: its dynamic initializer 0x1429efb80 and its atexit
// destructor 0x142b7d0d0.
SettingT<GameSettingCollection> fCombatAreaHoldPositionMinimumHeight("fCombatAreaHoldPositionMinimumHeight", 128.0f);

// @f4 0x142b7d110
// src: PC_PDB_2019 0x1429efbf0: fCombatAreaHoldPositionMinimumRadius. One definition, two functions: its dynamic initializer 0x1429efbf0 and its atexit
// destructor 0x142b7d110.
SettingT<GameSettingCollection> fCombatAreaHoldPositionMinimumRadius("fCombatAreaHoldPositionMinimumRadius", 256.0f);

// @f4 0x142b7d150
// src: PC_PDB_2019 0x1429efc60: fCombatAreaHoldPositionUpdateTime. One definition, two functions: its dynamic initializer 0x1429efc60 and its atexit
// destructor 0x142b7d150.
SettingT<GameSettingCollection> fCombatAreaHoldPositionUpdateTime("fCombatAreaHoldPositionUpdateTime", 0.5f);

// @f4 0x142b7d190
// src: PC_PDB_2019 0x1429efcd0: fCombatAreaHoldPreferredPositionInvalidateAttackRangeMax. One definition, two functions: its dynamic initializer 0x1429efcd0 and its atexit
// destructor 0x142b7d190.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateAttackRangeMax("fCombatAreaHoldPreferredPositionInvalidateAttackRangeMax", 30.0f);

// @f4 0x142b7d1d0
// src: PC_PDB_2019 0x1429efd40: fCombatAreaHoldPreferredPositionInvalidateAttackRangeMin. One definition, two functions: its dynamic initializer 0x1429efd40 and its atexit
// destructor 0x142b7d1d0.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateAttackRangeMin("fCombatAreaHoldPreferredPositionInvalidateAttackRangeMin", 5.0f);

// @f4 0x142b7d210
// src: PC_PDB_2019 0x1429efdb0: fCombatAreaHoldPreferredPositionInvalidateBufferTime. One definition, two functions: its dynamic initializer 0x1429efdb0 and its atexit
// destructor 0x142b7d210.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateBufferTime("fCombatAreaHoldPreferredPositionInvalidateBufferTime", 3.0f);

// @f4 0x142b7d250
// src: PC_PDB_2019 0x1429efe20: fCombatAreaHoldPreferredPositionInvalidateHealthPercent. One definition, two functions: its dynamic initializer 0x1429efe20 and its atexit
// destructor 0x142b7d250.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateHealthPercent("fCombatAreaHoldPreferredPositionInvalidateHealthPercent", 0.75f);

// @f4 0x142b7d290
// src: PC_PDB_2019 0x1429efe90: fCombatAreaHoldPreferredPositionInvalidateHealthPercentTime. One definition, two functions: its dynamic initializer 0x1429efe90 and its atexit
// destructor 0x142b7d290.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateHealthPercentTime("fCombatAreaHoldPreferredPositionInvalidateHealthPercentTime", 5.0f);

// @f4 0x142b7d2d0
// src: PC_PDB_2019 0x1429eff00: fCombatAreaHoldPreferredPositionInvalidateSuspectedThreshold. One definition, two functions: its dynamic initializer 0x1429eff00 and its atexit
// destructor 0x142b7d2d0.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateSuspectedThreshold("fCombatAreaHoldPreferredPositionInvalidateSuspectedThreshold", 15.0f);

// @f4 0x142b7d310
// src: PC_PDB_2019 0x1429eff70: fCombatAreaHoldPreferredPositionInvalidateSuspectedTime. One definition, two functions: its dynamic initializer 0x1429eff70 and its atexit
// destructor 0x142b7d310.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateSuspectedTime("fCombatAreaHoldPreferredPositionInvalidateSuspectedTime", 60.0f);

// @f4 0x142b7d350
// src: PC_PDB_2019 0x1429effe0: fCombatAreaHoldPreferredPositionInvalidateTime. One definition, two functions: its dynamic initializer 0x1429effe0 and its atexit
// destructor 0x142b7d350.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateTime("fCombatAreaHoldPreferredPositionInvalidateTime", 120.0f);

// @f4 0x142b7d390
// src: PC_PDB_2019 0x1429f0050: fCombatAreaHoldPreferredPositionInvalidateUnobstructedTime. One definition, two functions: its dynamic initializer 0x1429f0050 and its atexit
// destructor 0x142b7d390.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateUnobstructedTime("fCombatAreaHoldPreferredPositionInvalidateUnobstructedTime", 15.0f);

// @f4 0x142b7d3d0
// src: PC_PDB_2019 0x1429f00c0: fCombatAreaStandardAttackedBufferDistance. One definition, two functions: its dynamic initializer 0x1429f00c0 and its atexit
// destructor 0x142b7d3d0.
SettingT<GameSettingCollection> fCombatAreaStandardAttackedBufferDistance("fCombatAreaStandardAttackedBufferDistance", 2048.0f);

// @f4 0x142b7d410
// src: PC_PDB_2019 0x1429f0130: fCombatAreaStandardAttackedTime. One definition, two functions: its dynamic initializer 0x1429f0130 and its atexit
// destructor 0x142b7d410.
SettingT<GameSettingCollection> fCombatAreaStandardAttackedTime("fCombatAreaStandardAttackedTime", 30.0f);

// @f4 0x142b7d450
// src: PC_PDB_2019 0x1429f01a0: fCombatAreaStandardAttackedUpdateTime. One definition, two functions: its dynamic initializer 0x1429f01a0 and its atexit
// destructor 0x142b7d450.
SettingT<GameSettingCollection> fCombatAreaStandardAttackedUpdateTime("fCombatAreaStandardAttackedUpdateTime", 1.0f);

// @f4 0x142b7d490
// src: PC_PDB_2019 0x1429f0210: fCombatAreaStandardBufferDistance. One definition, two functions: its dynamic initializer 0x1429f0210 and its atexit
// destructor 0x142b7d490.
SettingT<GameSettingCollection> fCombatAreaStandardBufferDistance("fCombatAreaStandardBufferDistance", 512.0f);

// @f4 0x142b7d4d0
// src: PC_PDB_2019 0x1429f0280: fCombatAreaStandardCheckViewConeDistanceMax. One definition, two functions: its dynamic initializer 0x1429f0280 and its atexit
// destructor 0x142b7d4d0.
SettingT<GameSettingCollection> fCombatAreaStandardCheckViewConeDistanceMax("fCombatAreaStandardCheckViewConeDistanceMax", 4096.0f);

// @f4 0x142b7d510
// src: PC_PDB_2019 0x1429f02f0: fCombatAreaStandardCheckViewConeDistanceMin. One definition, two functions: its dynamic initializer 0x1429f02f0 and its atexit
// destructor 0x142b7d510.
SettingT<GameSettingCollection> fCombatAreaStandardCheckViewConeDistanceMin("fCombatAreaStandardCheckViewConeDistanceMin", 1024.0f);

// @f4 0x142b7d550
// src: PC_PDB_2019 0x1429f0360: fCombatAreaStandardFlyingRadiusMult. One definition, two functions: its dynamic initializer 0x1429f0360 and its atexit
// destructor 0x142b7d550.
SettingT<GameSettingCollection> fCombatAreaStandardFlyingRadiusMult("fCombatAreaStandardFlyingRadiusMult", 2.0f);

// @f4 0x142b7d590
// src: PC_PDB_2019 0x1429f03d0: fCombatAreaStandardMinimumRadius. One definition, two functions: its dynamic initializer 0x1429f03d0 and its atexit
// destructor 0x142b7d590.
SettingT<GameSettingCollection> fCombatAreaStandardMinimumRadius("fCombatAreaStandardMinimumRadius", 4096.0f);

// @f4 0x142b7d5d0
// src: PC_PDB_2019 0x1429f0440: fCombatAreaStandardUpdateTime. One definition, two functions: its dynamic initializer 0x1429f0440 and its atexit
// destructor 0x142b7d5d0.
SettingT<GameSettingCollection> fCombatAreaStandardUpdateTime("fCombatAreaStandardUpdateTime", 0.5f);

// @f4 0x142b7d610
// src: PC_PDB_2019 0x1429f04b0: fCombatAttackAllowedOverrunDistance. One definition, two functions: its dynamic initializer 0x1429f04b0 and its atexit
// destructor 0x142b7d610.
SettingT<GameSettingCollection> fCombatAttackAllowedOverrunDistance("fCombatAttackAllowedOverrunDistance", 128.0f);

// @f4 0x142b7d650
// src: PC_PDB_2019 0x1429f0520: fCombatAttackAnimationDrivenDelayTime. One definition, two functions: its dynamic initializer 0x1429f0520 and its atexit
// destructor 0x142b7d650.
SettingT<GameSettingCollection> fCombatAttackAnimationDrivenDelayTime("fCombatAttackAnimationDrivenDelayTime", 1.5f);

// @f4 0x142b7d690
// src: PC_PDB_2019 0x1429f0590: fCombatAttackAnticipatedDistanceMin. One definition, two functions: its dynamic initializer 0x1429f0590 and its atexit
// destructor 0x142b7d690.
SettingT<GameSettingCollection> fCombatAttackAnticipatedDistanceMin("fCombatAttackAnticipatedDistanceMin", -64.0f);

// @f4 0x142b7d6d0
// src: PC_PDB_2019 0x1429f0600: fCombatAttackChanceBlockingMultMax. One definition, two functions: its dynamic initializer 0x1429f0600 and its atexit
// destructor 0x142b7d6d0.
SettingT<GameSettingCollection> fCombatAttackChanceBlockingMultMax("fCombatAttackChanceBlockingMultMax", 0.67f);

// @f4 0x142b7d710
// src: PC_PDB_2019 0x1429f0670: fCombatAttackChanceBlockingMultMin. One definition, two functions: its dynamic initializer 0x1429f0670 and its atexit
// destructor 0x142b7d710.
SettingT<GameSettingCollection> fCombatAttackChanceBlockingMultMin("fCombatAttackChanceBlockingMultMin", 0.2f);

// @f4 0x142b7d750
// src: PC_PDB_2019 0x1429f06e0: fCombatAttackChanceBlockingSwingMult. One definition, two functions: its dynamic initializer 0x1429f06e0 and its atexit
// destructor 0x142b7d750.
SettingT<GameSettingCollection> fCombatAttackChanceBlockingSwingMult("fCombatAttackChanceBlockingSwingMult", 0.0f);

// @f4 0x142b7d790
// src: PC_PDB_2019 0x1429f0750: fCombatAttackChanceCrippledMultipleMult. One definition, two functions: its dynamic initializer 0x1429f0750 and its atexit
// destructor 0x142b7d790.
SettingT<GameSettingCollection> fCombatAttackChanceCrippledMultipleMult("fCombatAttackChanceCrippledMultipleMult", 0.125f);

// @f4 0x142b7d7d0
// src: PC_PDB_2019 0x1429f07c0: fCombatAttackChanceCrippledSingleMult. One definition, two functions: its dynamic initializer 0x1429f07c0 and its atexit
// destructor 0x142b7d7d0.
SettingT<GameSettingCollection> fCombatAttackChanceCrippledSingleMult("fCombatAttackChanceCrippledSingleMult", 0.25f);

// @f4 0x142b7d810
// src: PC_PDB_2019 0x1429f0830: fCombatAttackChanceLastAttackBonus. One definition, two functions: its dynamic initializer 0x1429f0830 and its atexit
// destructor 0x142b7d810.
SettingT<GameSettingCollection> fCombatAttackChanceLastAttackBonus("fCombatAttackChanceLastAttackBonus", 1.5f);

// @f4 0x142b7d850
// src: PC_PDB_2019 0x1429f08a0: fCombatAttackChanceLastAttackBonusTime. One definition, two functions: its dynamic initializer 0x1429f08a0 and its atexit
// destructor 0x142b7d850.
SettingT<GameSettingCollection> fCombatAttackChanceLastAttackBonusTime("fCombatAttackChanceLastAttackBonusTime", 5.0f);

// @f4 0x142b7d890
// src: PC_PDB_2019 0x1429f0910: fCombatAttackChanceMax. One definition, two functions: its dynamic initializer 0x1429f0910 and its atexit
// destructor 0x142b7d890.
SettingT<GameSettingCollection> fCombatAttackChanceMax("fCombatAttackChanceMax", 1.0f);

// @f4 0x142b7d8d0
// src: PC_PDB_2019 0x1429f0980: fCombatAttackChanceMin. One definition, two functions: its dynamic initializer 0x1429f0980 and its atexit
// destructor 0x142b7d8d0.
SettingT<GameSettingCollection> fCombatAttackChanceMin("fCombatAttackChanceMin", 0.025f);

// @f4 0x142b7d910
// src: PC_PDB_2019 0x1429f09f0: fCombatAttackCheckTargetRangeDistance. One definition, two functions: its dynamic initializer 0x1429f09f0 and its atexit
// destructor 0x142b7d910.
SettingT<GameSettingCollection> fCombatAttackCheckTargetRangeDistance("fCombatAttackCheckTargetRangeDistance", 512.0f);

// @f4 0x142b7d950
// src: PC_PDB_2019 0x1429f0a60: fCombatAttackDirectionalStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429f0a60 and its atexit
// destructor 0x142b7d950.
SettingT<GameSettingCollection> fCombatAttackDirectionalStrikeAngleMult("fCombatAttackDirectionalStrikeAngleMult", 0.75f);

// @f4 0x142b7d990
// src: PC_PDB_2019 0x1429f0ad0: fCombatAttackMovingAttackDistance. One definition, two functions: its dynamic initializer 0x1429f0ad0 and its atexit
// destructor 0x142b7d990.
SettingT<GameSettingCollection> fCombatAttackMovingAttackDistance("fCombatAttackMovingAttackDistance", 32.0f);

// @f4 0x142b7d9d0
// src: PC_PDB_2019 0x1429f0b40: fCombatAttackMovingAttackReachMult. One definition, two functions: its dynamic initializer 0x1429f0b40 and its atexit
// destructor 0x142b7d9d0.
SettingT<GameSettingCollection> fCombatAttackMovingAttackReachMult("fCombatAttackMovingAttackReachMult", 0.9f);

// @f4 0x142b7da10
// src: PC_PDB_2019 0x1429f0bb0: fCombatAttackMovingStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429f0bb0 and its atexit
// destructor 0x142b7da10.
SettingT<GameSettingCollection> fCombatAttackMovingStrikeAngleMult("fCombatAttackMovingStrikeAngleMult", 1.5f);

// @f4 0x142b7da50
// src: PC_PDB_2019 0x1429f0c20: fCombatAttackPlayerAnticipateMult. One definition, two functions: its dynamic initializer 0x1429f0c20 and its atexit
// destructor 0x142b7da50.
SettingT<GameSettingCollection> fCombatAttackPlayerAnticipateMult("fCombatAttackPlayerAnticipateMult", 0.5f);

// @f4 0x142b7da90
// src: PC_PDB_2019 0x1429f0c90: fCombatAttackStationaryAttackDistance. One definition, two functions: its dynamic initializer 0x1429f0c90 and its atexit
// destructor 0x142b7da90.
SettingT<GameSettingCollection> fCombatAttackStationaryAttackDistance("fCombatAttackStationaryAttackDistance", 5.0f);

// @f4 0x142b7dad0
// src: PC_PDB_2019 0x1429f0d00: fCombatAttackStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429f0d00 and its atexit
// destructor 0x142b7dad0.
SettingT<GameSettingCollection> fCombatAttackStrikeAngleMult("fCombatAttackStrikeAngleMult", 0.67f);

// @f4 0x142b7db10
// src: PC_PDB_2019 0x1429f0d70: fCombatAttackWhenIncapacitatedTimeLimit. One definition, two functions: its dynamic initializer 0x1429f0d70 and its atexit
// destructor 0x142b7db10.
SettingT<GameSettingCollection> fCombatAttackWhenIncapacitatedTimeLimit("fCombatAttackWhenIncapacitatedTimeLimit", 1.0f);

// @f4 0x142b7db50
// src: PC_PDB_2019 0x1429f0de0: fCombatAvoidThreatAccelerationMult. One definition, two functions: its dynamic initializer 0x1429f0de0 and its atexit
// destructor 0x142b7db50.
SettingT<GameSettingCollection> fCombatAvoidThreatAccelerationMult("fCombatAvoidThreatAccelerationMult", 5.0f);

// @f4 0x142b7db90
// src: PC_PDB_2019 0x1429f0e50: fCombatAvoidThreatCalculateThreatScoreTime. One definition, two functions: its dynamic initializer 0x1429f0e50 and its atexit
// destructor 0x142b7db90.
SettingT<GameSettingCollection> fCombatAvoidThreatCalculateThreatScoreTime("fCombatAvoidThreatCalculateThreatScoreTime", 2.0f);

// @f4 0x142b7dbd0
// src: PC_PDB_2019 0x1429f0ec0: fCombatAvoidThreatChanceMax. One definition, two functions: its dynamic initializer 0x1429f0ec0 and its atexit
// destructor 0x142b7dbd0.
SettingT<GameSettingCollection> fCombatAvoidThreatChanceMax("fCombatAvoidThreatChanceMax", 1.0f);

// @f4 0x142b7dc10
// src: PC_PDB_2019 0x1429f0f30: fCombatAvoidThreatChanceMin. One definition, two functions: its dynamic initializer 0x1429f0f30 and its atexit
// destructor 0x142b7dc10.
SettingT<GameSettingCollection> fCombatAvoidThreatChanceMin("fCombatAvoidThreatChanceMin", 0.0f);

// @f4 0x142b7dc50
// src: PC_PDB_2019 0x1429f0fa0: fCombatAvoidThreatCheckThreatInitialTime. One definition, two functions: its dynamic initializer 0x1429f0fa0 and its atexit
// destructor 0x142b7dc50.
SettingT<GameSettingCollection> fCombatAvoidThreatCheckThreatInitialTime("fCombatAvoidThreatCheckThreatInitialTime", 1.0f);

// @f4 0x142b7dc90
// src: PC_PDB_2019 0x1429f1010: fCombatAvoidThreatCheckThreatTime. One definition, two functions: its dynamic initializer 0x1429f1010 and its atexit
// destructor 0x142b7dc90.
SettingT<GameSettingCollection> fCombatAvoidThreatCheckThreatTime("fCombatAvoidThreatCheckThreatTime", 0.25f);

// @f4 0x142b7dcd0
// src: PC_PDB_2019 0x1429f1080: fCombatAvoidThreatCoverHideWaitTime. One definition, two functions: its dynamic initializer 0x1429f1080 and its atexit
// destructor 0x142b7dcd0.
SettingT<GameSettingCollection> fCombatAvoidThreatCoverHideWaitTime("fCombatAvoidThreatCoverHideWaitTime", 2.0f);

// @f4 0x142b7dd10
// src: PC_PDB_2019 0x1429f10f0: fCombatAvoidThreatCoverWaitTime. One definition, two functions: its dynamic initializer 0x1429f10f0 and its atexit
// destructor 0x142b7dd10.
SettingT<GameSettingCollection> fCombatAvoidThreatCoverWaitTime("fCombatAvoidThreatCoverWaitTime", 1.0f);

// @f4 0x142b7dd50
// src: PC_PDB_2019 0x1429f1160: fCombatAvoidThreatDecelerationMult. One definition, two functions: its dynamic initializer 0x1429f1160 and its atexit
// destructor 0x142b7dd50.
SettingT<GameSettingCollection> fCombatAvoidThreatDecelerationMult("fCombatAvoidThreatDecelerationMult", 5.0f);

// @f4 0x142b7dd90
// src: PC_PDB_2019 0x1429f11d0: fCombatAvoidThreatGlanceTime. One definition, two functions: its dynamic initializer 0x1429f11d0 and its atexit
// destructor 0x142b7dd90.
SettingT<GameSettingCollection> fCombatAvoidThreatGlanceTime("fCombatAvoidThreatGlanceTime", 0.5f);

// @f4 0x142b7ddd0
// src: PC_PDB_2019 0x1429f1240: fCombatAvoidThreatPathingAnticipateTime. One definition, two functions: its dynamic initializer 0x1429f1240 and its atexit
// destructor 0x142b7ddd0.
SettingT<GameSettingCollection> fCombatAvoidThreatPathingAnticipateTime("fCombatAvoidThreatPathingAnticipateTime", 2.5f);

// @f4 0x142b7de10
// src: PC_PDB_2019 0x1429f12b0: fCombatAvoidThreatPathingTargetDistance. One definition, two functions: its dynamic initializer 0x1429f12b0 and its atexit
// destructor 0x142b7de10.
SettingT<GameSettingCollection> fCombatAvoidThreatPathingTargetDistance("fCombatAvoidThreatPathingTargetDistance", 256.0f);

// @f4 0x142b7de50
// src: PC_PDB_2019 0x1429f1320: fCombatAvoidThreatSearchDistance. One definition, two functions: its dynamic initializer 0x1429f1320 and its atexit
// destructor 0x142b7de50.
SettingT<GameSettingCollection> fCombatAvoidThreatSearchDistance("fCombatAvoidThreatSearchDistance", 1536.0f);

// @f4 0x142b7de90
// src: PC_PDB_2019 0x1429f1390: fCombatAvoidThreatSprintChance. One definition, two functions: its dynamic initializer 0x1429f1390 and its atexit
// destructor 0x142b7de90.
SettingT<GameSettingCollection> fCombatAvoidThreatSprintChance("fCombatAvoidThreatSprintChance", 0.75f);

// @f4 0x142b7ded0
// src: PC_PDB_2019 0x1429f1400: fCombatAvoidThreatSprintHealthPercentage. One definition, two functions: its dynamic initializer 0x1429f1400 and its atexit
// destructor 0x142b7ded0.
SettingT<GameSettingCollection> fCombatAvoidThreatSprintHealthPercentage("fCombatAvoidThreatSprintHealthPercentage", 1.0f);

// @f4 0x142b7df10
// src: PC_PDB_2019 0x1429f1470: fCombatAvoidThreatSprintMinDistance. One definition, two functions: its dynamic initializer 0x1429f1470 and its atexit
// destructor 0x142b7df10.
SettingT<GameSettingCollection> fCombatAvoidThreatSprintMinDistance("fCombatAvoidThreatSprintMinDistance", 384.0f);

// @f4 0x142b7df50
// src: PC_PDB_2019 0x1429f14e0: fCombatAvoidThreatSprintStopDistance. One definition, two functions: its dynamic initializer 0x1429f14e0 and its atexit
// destructor 0x142b7df50.
SettingT<GameSettingCollection> fCombatAvoidThreatSprintStopDistance("fCombatAvoidThreatSprintStopDistance", 256.0f);

// @f4 0x142b7df90
// src: PC_PDB_2019 0x1429f1550: fCombatAvoidThreatStraightPathBufferDistance. One definition, two functions: its dynamic initializer 0x1429f1550 and its atexit
// destructor 0x142b7df90.
SettingT<GameSettingCollection> fCombatAvoidThreatStraightPathBufferDistance("fCombatAvoidThreatStraightPathBufferDistance", 128.0f);

// @f4 0x142b7dfd0
// src: PC_PDB_2019 0x1429f15c0: fCombatAvoidThreatStraightPathMinimumDistance. One definition, two functions: its dynamic initializer 0x1429f15c0 and its atexit
// destructor 0x142b7dfd0.
SettingT<GameSettingCollection> fCombatAvoidThreatStraightPathMinimumDistance("fCombatAvoidThreatStraightPathMinimumDistance", 32.0f);

// @f4 0x142b7e010
// src: PC_PDB_2019 0x1429f1630: fCombatAvoidThreatThreatScorePercentage. One definition, two functions: its dynamic initializer 0x1429f1630 and its atexit
// destructor 0x142b7e010.
SettingT<GameSettingCollection> fCombatAvoidThreatThreatScorePercentage("fCombatAvoidThreatThreatScorePercentage", 0.5f);

// @f4 0x142b7e050
// src: PC_PDB_2019 0x1429f16a0: fCombatAvoidThreatWaitTime. One definition, two functions: its dynamic initializer 0x1429f16a0 and its atexit
// destructor 0x142b7e050.
SettingT<GameSettingCollection> fCombatAvoidThreatWaitTime("fCombatAvoidThreatWaitTime", 1.0f);

// @f4 0x142b7e090
// src: PC_PDB_2019 0x1429f1710: fCombatBackoffChance. One definition, two functions: its dynamic initializer 0x1429f1710 and its atexit
// destructor 0x142b7e090.
SettingT<GameSettingCollection> fCombatBackoffChance("fCombatBackoffChance", 0.25f);

// @f4 0x142b7e0d0
// src: PC_PDB_2019 0x1429f1780: fCombatBackoffMinDistanceMult. One definition, two functions: its dynamic initializer 0x1429f1780 and its atexit
// destructor 0x142b7e0d0.
SettingT<GameSettingCollection> fCombatBackoffMinDistanceMult("fCombatBackoffMinDistanceMult", 0.75f);

// @f4 0x142b7e110
// src: PC_PDB_2019 0x1429f17f0: fCombatBashChanceMax. One definition, two functions: its dynamic initializer 0x1429f17f0 and its atexit
// destructor 0x142b7e110.
SettingT<GameSettingCollection> fCombatBashChanceMax("fCombatBashChanceMax", 0.2f);

// @f4 0x142b7e150
// src: PC_PDB_2019 0x1429f1860: fCombatBashChanceMin. One definition, two functions: its dynamic initializer 0x1429f1860 and its atexit
// destructor 0x142b7e150.
SettingT<GameSettingCollection> fCombatBashChanceMin("fCombatBashChanceMin", 0.025f);

// @f4 0x142b7e190
// src: PC_PDB_2019 0x1429f18d0: fCombatBashTargetBlockingMult. One definition, two functions: its dynamic initializer 0x1429f18d0 and its atexit
// destructor 0x142b7e190.
SettingT<GameSettingCollection> fCombatBashTargetBlockingMult("fCombatBashTargetBlockingMult", 0.0f);

// @f4 0x142b7e1d0
// src: PC_PDB_2019 0x1429f1940: fCombatBlockAttackChanceMax. One definition, two functions: its dynamic initializer 0x1429f1940 and its atexit
// destructor 0x142b7e1d0.
SettingT<GameSettingCollection> fCombatBlockAttackChanceMax("fCombatBlockAttackChanceMax", 1.0f);

// @f4 0x142b7e210
// src: PC_PDB_2019 0x1429f19b0: fCombatBlockAttackChanceMin. One definition, two functions: its dynamic initializer 0x1429f19b0 and its atexit
// destructor 0x142b7e210.
SettingT<GameSettingCollection> fCombatBlockAttackChanceMin("fCombatBlockAttackChanceMin", 0.0f);

// @f4 0x142b7e250
// src: PC_PDB_2019 0x1429f1a20: fCombatBlockChanceMax. One definition, two functions: its dynamic initializer 0x1429f1a20 and its atexit
// destructor 0x142b7e250.
SettingT<GameSettingCollection> fCombatBlockChanceMax("fCombatBlockChanceMax", 0.0f);

// @f4 0x142b7e290
// src: PC_PDB_2019 0x1429f1a90: fCombatBlockChanceMin. One definition, two functions: its dynamic initializer 0x1429f1a90 and its atexit
// destructor 0x142b7e290.
SettingT<GameSettingCollection> fCombatBlockChanceMin("fCombatBlockChanceMin", 0.0f);

// @f4 0x142b7e2d0
// src: PC_PDB_2019 0x1429f1b00: fCombatBlockChanceWeaponMult. One definition, two functions: its dynamic initializer 0x1429f1b00 and its atexit
// destructor 0x142b7e2d0.
SettingT<GameSettingCollection> fCombatBlockChanceWeaponMult("fCombatBlockChanceWeaponMult", 0.25f);

// @f4 0x142b7e310
// src: PC_PDB_2019 0x1429f1b70: fCombatBlockMaxTargetRetreatVelocity. One definition, two functions: its dynamic initializer 0x1429f1b70 and its atexit
// destructor 0x142b7e310.
SettingT<GameSettingCollection> fCombatBlockMaxTargetRetreatVelocity("fCombatBlockMaxTargetRetreatVelocity", 128.0f);

// @f4 0x142b7e350
// src: PC_PDB_2019 0x1429f1be0: fCombatBlockStartDistanceMax. One definition, two functions: its dynamic initializer 0x1429f1be0 and its atexit
// destructor 0x142b7e350.
SettingT<GameSettingCollection> fCombatBlockStartDistanceMax("fCombatBlockStartDistanceMax", 192.0f);

// @f4 0x142b7e390
// src: PC_PDB_2019 0x1429f1c50: fCombatBlockStartDistanceMin. One definition, two functions: its dynamic initializer 0x1429f1c50 and its atexit
// destructor 0x142b7e390.
SettingT<GameSettingCollection> fCombatBlockStartDistanceMin("fCombatBlockStartDistanceMin", 32.0f);

// @f4 0x142b7e3d0
// src: PC_PDB_2019 0x1429f1cc0: fCombatBlockStopDistanceMax. One definition, two functions: its dynamic initializer 0x1429f1cc0 and its atexit
// destructor 0x142b7e3d0.
SettingT<GameSettingCollection> fCombatBlockStopDistanceMax("fCombatBlockStopDistanceMax", 384.0f);

// @f4 0x142b7e410
// src: PC_PDB_2019 0x1429f1d30: fCombatBlockStopDistanceMin. One definition, two functions: its dynamic initializer 0x1429f1d30 and its atexit
// destructor 0x142b7e410.
SettingT<GameSettingCollection> fCombatBlockStopDistanceMin("fCombatBlockStopDistanceMin", 128.0f);

// @f4 0x142b7e450
// src: PC_PDB_2019 0x1429f1da0: fCombatBlockStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429f1da0 and its atexit
// destructor 0x142b7e450.
SettingT<GameSettingCollection> fCombatBlockStrikeAngleMult("fCombatBlockStrikeAngleMult", 0.9f);

// @f4 0x142b7e490
// src: PC_PDB_2019 0x1429f1e10: fCombatBlockThreatChanceMax. One definition, two functions: its dynamic initializer 0x1429f1e10 and its atexit
// destructor 0x142b7e490.
SettingT<GameSettingCollection> fCombatBlockThreatChanceMax("fCombatBlockThreatChanceMax", 1.0f);

// @f4 0x142b7e4d0
// src: PC_PDB_2019 0x1429f1e80: fCombatBlockThreatChanceMin. One definition, two functions: its dynamic initializer 0x1429f1e80 and its atexit
// destructor 0x142b7e4d0.
SettingT<GameSettingCollection> fCombatBlockThreatChanceMin("fCombatBlockThreatChanceMin", 0.0f);

// @f4 0x142b7e510
// src: PC_PDB_2019 0x1429f1ef0: fCombatBlockThreatCooldownTimeMax. One definition, two functions: its dynamic initializer 0x1429f1ef0 and its atexit
// destructor 0x142b7e510.
SettingT<GameSettingCollection> fCombatBlockThreatCooldownTimeMax("fCombatBlockThreatCooldownTimeMax", 4.0f);

// @f4 0x142b7e550
// src: PC_PDB_2019 0x1429f1f60: fCombatBlockThreatCooldownTimeMin. One definition, two functions: its dynamic initializer 0x1429f1f60 and its atexit
// destructor 0x142b7e550.
SettingT<GameSettingCollection> fCombatBlockThreatCooldownTimeMin("fCombatBlockThreatCooldownTimeMin", 2.0f);

// @f4 0x142b7e590
// src: PC_PDB_2019 0x1429f1fd0: fCombatBlockThreatUpdateTime. One definition, two functions: its dynamic initializer 0x1429f1fd0 and its atexit
// destructor 0x142b7e590.
SettingT<GameSettingCollection> fCombatBlockThreatUpdateTime("fCombatBlockThreatUpdateTime", 0.5f);

// @f4 0x142b7e5d0
// src: PC_PDB_2019 0x1429f2040: fCombatBlockTimeMax. One definition, two functions: its dynamic initializer 0x1429f2040 and its atexit
// destructor 0x142b7e5d0.
SettingT<GameSettingCollection> fCombatBlockTimeMax("fCombatBlockTimeMax", 16.0f);

// @f4 0x142b7e610
// src: PC_PDB_2019 0x1429f20b0: fCombatBlockTimeMid. One definition, two functions: its dynamic initializer 0x1429f20b0 and its atexit
// destructor 0x142b7e610.
SettingT<GameSettingCollection> fCombatBlockTimeMid("fCombatBlockTimeMid", 8.0f);

// @f4 0x142b7e650
// src: PC_PDB_2019 0x1429f2120: fCombatBlockTimeMin. One definition, two functions: its dynamic initializer 0x1429f2120 and its atexit
// destructor 0x142b7e650.
SettingT<GameSettingCollection> fCombatBlockTimeMin("fCombatBlockTimeMin", 4.0f);

// @f4 0x142b7e690
// src: PC_PDB_2019 0x1429f2190: fCombatBlockWhenIncapacitatedTimeLimit. One definition, two functions: its dynamic initializer 0x1429f2190 and its atexit
// destructor 0x142b7e690.
SettingT<GameSettingCollection> fCombatBlockWhenIncapacitatedTimeLimit("fCombatBlockWhenIncapacitatedTimeLimit", 1.0f);

// @f4 0x142b7e6d0
// src: PC_PDB_2019 0x1429f2200: fCombatCastConcentrationOffensiveMagicCastTimeMax. One definition, two functions: its dynamic initializer 0x1429f2200 and its atexit
// destructor 0x142b7e6d0.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicCastTimeMax("fCombatCastConcentrationOffensiveMagicCastTimeMax", 10.0f);

// @f4 0x142b7e710
// src: PC_PDB_2019 0x1429f2270: fCombatCastConcentrationOffensiveMagicCastTimeMin. One definition, two functions: its dynamic initializer 0x1429f2270 and its atexit
// destructor 0x142b7e710.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicCastTimeMin("fCombatCastConcentrationOffensiveMagicCastTimeMin", 4.0f);

// @f4 0x142b7e750
// src: PC_PDB_2019 0x1429f22e0: fCombatCastConcentrationOffensiveMagicChanceMax. One definition, two functions: its dynamic initializer 0x1429f22e0 and its atexit
// destructor 0x142b7e750.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicChanceMax("fCombatCastConcentrationOffensiveMagicChanceMax", 1.0f);

// @f4 0x142b7e790
// src: PC_PDB_2019 0x1429f2350: fCombatCastConcentrationOffensiveMagicChanceMin. One definition, two functions: its dynamic initializer 0x1429f2350 and its atexit
// destructor 0x142b7e790.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicChanceMin("fCombatCastConcentrationOffensiveMagicChanceMin", 0.25f);

// @f4 0x142b7e7d0
// src: PC_PDB_2019 0x1429f23c0: fCombatCastConcentrationOffensiveMagicWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429f23c0 and its atexit
// destructor 0x142b7e7d0.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicWaitTimeMax("fCombatCastConcentrationOffensiveMagicWaitTimeMax", 2.5f);

// @f4 0x142b7e810
// src: PC_PDB_2019 0x1429f2430: fCombatCastConcentrationOffensiveMagicWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429f2430 and its atexit
// destructor 0x142b7e810.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicWaitTimeMin("fCombatCastConcentrationOffensiveMagicWaitTimeMin", 0.5f);

// @f4 0x142b7e850
// src: PC_PDB_2019 0x1429f24a0: fCombatCastImmediateOffensiveMagicChanceMax. One definition, two functions: its dynamic initializer 0x1429f24a0 and its atexit
// destructor 0x142b7e850.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicChanceMax("fCombatCastImmediateOffensiveMagicChanceMax", 0.75f);

// @f4 0x142b7e890
// src: PC_PDB_2019 0x1429f2510: fCombatCastImmediateOffensiveMagicChanceMin. One definition, two functions: its dynamic initializer 0x1429f2510 and its atexit
// destructor 0x142b7e890.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicChanceMin("fCombatCastImmediateOffensiveMagicChanceMin", 0.05f);

// @f4 0x142b7e8d0
// src: PC_PDB_2019 0x1429f2580: fCombatCastImmediateOffensiveMagicHoldTimeAbsoluteMin. One definition, two functions: its dynamic initializer 0x1429f2580 and its atexit
// destructor 0x142b7e8d0.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicHoldTimeAbsoluteMin("fCombatCastImmediateOffensiveMagicHoldTimeAbsoluteMin", 0.1f);

// @f4 0x142b7e910
// src: PC_PDB_2019 0x1429f25f0: fCombatCastImmediateOffensiveMagicHoldTimeMax. One definition, two functions: its dynamic initializer 0x1429f25f0 and its atexit
// destructor 0x142b7e910.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicHoldTimeMax("fCombatCastImmediateOffensiveMagicHoldTimeMax", 1.5f);

// @f4 0x142b7e950
// src: PC_PDB_2019 0x1429f2660: fCombatCastImmediateOffensiveMagicHoldTimeMin. One definition, two functions: its dynamic initializer 0x1429f2660 and its atexit
// destructor 0x142b7e950.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicHoldTimeMin("fCombatCastImmediateOffensiveMagicHoldTimeMin", 0.5f);

// @f4 0x142b7e990
// src: PC_PDB_2019 0x1429f26d0: fCombatCastImmediateOffensiveMagicHoldTimeMinDistance. One definition, two functions: its dynamic initializer 0x1429f26d0 and its atexit
// destructor 0x142b7e990.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicHoldTimeMinDistance("fCombatCastImmediateOffensiveMagicHoldTimeMinDistance", 256.0f);

// @f4 0x142b7e9d0
// src: PC_PDB_2019 0x1429f2740: fCombatChangeProcessFaceTargetDistance. One definition, two functions: its dynamic initializer 0x1429f2740 and its atexit
// destructor 0x142b7e9d0.
SettingT<GameSettingCollection> fCombatChangeProcessFaceTargetDistance("fCombatChangeProcessFaceTargetDistance", 256.0f);

// @f4 0x142b7ea10
// src: PC_PDB_2019 0x1429f27b0: fCombatChargeAttackInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f27b0 and its atexit
// destructor 0x142b7ea10.
SettingT<GameSettingCollection> fCombatChargeAttackInitialUpdateTime("fCombatChargeAttackInitialUpdateTime", 0.5f);

// @f4 0x142b7ea50
// src: PC_PDB_2019 0x1429f2820: fCombatChargeAttackMinDistance. One definition, two functions: its dynamic initializer 0x1429f2820 and its atexit
// destructor 0x142b7ea50.
SettingT<GameSettingCollection> fCombatChargeAttackMinDistance("fCombatChargeAttackMinDistance", 192.0f);

// @f4 0x142b7ea90
// src: PC_PDB_2019 0x1429f2890: fCombatChargeAttackUpdateTime. One definition, two functions: its dynamic initializer 0x1429f2890 and its atexit
// destructor 0x142b7ea90.
SettingT<GameSettingCollection> fCombatChargeAttackUpdateTime("fCombatChargeAttackUpdateTime", 0.1f);

// @f4 0x142b7ead0
// src: PC_PDB_2019 0x1429f2900: fCombatChargingAOEAttackCloseEnoughRatio. One definition, two functions: its dynamic initializer 0x1429f2900 and its atexit
// destructor 0x142b7ead0.
SettingT<GameSettingCollection> fCombatChargingAOEAttackCloseEnoughRatio("fCombatChargingAOEAttackCloseEnoughRatio", 0.75f);

// @f4 0x142b7eb10
// src: PC_PDB_2019 0x1429f2970: fCombatChargingAOEAttackRange. One definition, two functions: its dynamic initializer 0x1429f2970 and its atexit
// destructor 0x142b7eb10.
SettingT<GameSettingCollection> fCombatChargingAOEAttackRange("fCombatChargingAOEAttackRange", 300.0f);

// @f4 0x142b7eb50
// src: PC_PDB_2019 0x1429f29e0: fCombatChargingAOEAttackRechargeTime. One definition, two functions: its dynamic initializer 0x1429f29e0 and its atexit
// destructor 0x142b7eb50.
SettingT<GameSettingCollection> fCombatChargingAOEAttackRechargeTime("fCombatChargingAOEAttackRechargeTime", 20.0f);

// @f4 0x142b7eb90
// src: PC_PDB_2019 0x1429f2a50: fCombatChargingAOEAttackZRange. One definition, two functions: its dynamic initializer 0x1429f2a50 and its atexit
// destructor 0x142b7eb90.
SettingT<GameSettingCollection> fCombatChargingAOEAttackZRange("fCombatChargingAOEAttackZRange", 100.0f);

// @f4 0x142b7ebd0
// src: PC_PDB_2019 0x1429f2ac0: fCombatChargingAllowDisengageDelay. One definition, two functions: its dynamic initializer 0x1429f2ac0 and its atexit
// destructor 0x142b7ebd0.
SettingT<GameSettingCollection> fCombatChargingAllowDisengageDelay("fCombatChargingAllowDisengageDelay", 5.0f);

// @f4 0x142b7ec10
// src: PC_PDB_2019 0x1429f2b30: fCombatChargingAngleOffset. One definition, two functions: its dynamic initializer 0x1429f2b30 and its atexit
// destructor 0x142b7ec10.
SettingT<GameSettingCollection> fCombatChargingAngleOffset("fCombatChargingAngleOffset", 22.5f);

// @f4 0x142b7ec50
// src: PC_PDB_2019 0x1429f2ba0: fCombatChargingAngleOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429f2ba0 and its atexit
// destructor 0x142b7ec50.
SettingT<GameSettingCollection> fCombatChargingAngleOffsetCostMult("fCombatChargingAngleOffsetCostMult", 10.0f);

// @f4 0x142b7ec90
// src: PC_PDB_2019 0x1429f2c10: fCombatChargingAngleOffsetMax. One definition, two functions: its dynamic initializer 0x1429f2c10 and its atexit
// destructor 0x142b7ec90.
SettingT<GameSettingCollection> fCombatChargingAngleOffsetMax("fCombatChargingAngleOffsetMax", 30.0f);

// @f4 0x142b7ecd0
// src: PC_PDB_2019 0x1429f2c80: fCombatChargingChargePastRoarChance. One definition, two functions: its dynamic initializer 0x1429f2c80 and its atexit
// destructor 0x142b7ecd0.
SettingT<GameSettingCollection> fCombatChargingChargePastRoarChance("fCombatChargingChargePastRoarChance", 0.25f);

// @f4 0x142b7ed10
// src: PC_PDB_2019 0x1429f2cf0: fCombatChargingChargePastRoarDelay. One definition, two functions: its dynamic initializer 0x1429f2cf0 and its atexit
// destructor 0x142b7ed10.
SettingT<GameSettingCollection> fCombatChargingChargePastRoarDelay("fCombatChargingChargePastRoarDelay", 15.0f);

// @f4 0x142b7ed50
// src: PC_PDB_2019 0x1429f2d60: fCombatChargingChargePastRunRangeMult. One definition, two functions: its dynamic initializer 0x1429f2d60 and its atexit
// destructor 0x142b7ed50.
SettingT<GameSettingCollection> fCombatChargingChargePastRunRangeMult("fCombatChargingChargePastRunRangeMult", 2.0f);

// @f4 0x142b7ed90
// src: PC_PDB_2019 0x1429f2dd0: fCombatChargingChargePastSprintRangeMult. One definition, two functions: its dynamic initializer 0x1429f2dd0 and its atexit
// destructor 0x142b7ed90.
SettingT<GameSettingCollection> fCombatChargingChargePastSprintRangeMult("fCombatChargingChargePastSprintRangeMult", 3.0f);

// @f4 0x142b7edd0
// src: PC_PDB_2019 0x1429f2e40: fCombatChargingDirectionDistanceMult. One definition, two functions: its dynamic initializer 0x1429f2e40 and its atexit
// destructor 0x142b7edd0.
SettingT<GameSettingCollection> fCombatChargingDirectionDistanceMult("fCombatChargingDirectionDistanceMult", 0.2f);

// @f4 0x142b7ee10
// src: PC_PDB_2019 0x1429f2eb0: fCombatChargingDirectionGoalAngleOffset. One definition, two functions: its dynamic initializer 0x1429f2eb0 and its atexit
// destructor 0x142b7ee10.
SettingT<GameSettingCollection> fCombatChargingDirectionGoalAngleOffset("fCombatChargingDirectionGoalAngleOffset", 15.0f);

// @f4 0x142b7ee50
// src: PC_PDB_2019 0x1429f2f20: fCombatChargingDirectionOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429f2f20 and its atexit
// destructor 0x142b7ee50.
SettingT<GameSettingCollection> fCombatChargingDirectionOffsetCostMult("fCombatChargingDirectionOffsetCostMult", 5.0f);

// @f4 0x142b7ee90
// src: PC_PDB_2019 0x1429f2f90: fCombatChargingDirectionRotateAngleOffset. One definition, two functions: its dynamic initializer 0x1429f2f90 and its atexit
// destructor 0x142b7ee90.
SettingT<GameSettingCollection> fCombatChargingDirectionRotateAngleOffset("fCombatChargingDirectionRotateAngleOffset", 15.0f);

// @f4 0x142b7eed0
// src: PC_PDB_2019 0x1429f3000: fCombatChargingDistanceMax. One definition, two functions: its dynamic initializer 0x1429f3000 and its atexit
// destructor 0x142b7eed0.
SettingT<GameSettingCollection> fCombatChargingDistanceMax("fCombatChargingDistanceMax", 1024.0f);

// @f4 0x142b7ef10
// src: PC_PDB_2019 0x1429f3070: fCombatChargingDistanceMin. One definition, two functions: its dynamic initializer 0x1429f3070 and its atexit
// destructor 0x142b7ef10.
SettingT<GameSettingCollection> fCombatChargingDistanceMin("fCombatChargingDistanceMin", 256.0f);

// @f4 0x142b7ef50
// src: PC_PDB_2019 0x1429f30e0: fCombatChargingFlipThrowCheckRadius. One definition, two functions: its dynamic initializer 0x1429f30e0 and its atexit
// destructor 0x142b7ef50.
SettingT<GameSettingCollection> fCombatChargingFlipThrowCheckRadius("fCombatChargingFlipThrowCheckRadius", 5000.0f);

// @f4 0x142b7ef90
// src: PC_PDB_2019 0x1429f3150: fCombatChargingFlipThrowCheckTime. One definition, two functions: its dynamic initializer 0x1429f3150 and its atexit
// destructor 0x142b7ef90.
SettingT<GameSettingCollection> fCombatChargingFlipThrowCheckTime("fCombatChargingFlipThrowCheckTime", 0.5f);

// @f4 0x142b7efd0
// src: PC_PDB_2019 0x1429f31c0: fCombatChargingFlipThrowCheckVeryNearRadius. One definition, two functions: its dynamic initializer 0x1429f31c0 and its atexit
// destructor 0x142b7efd0.
SettingT<GameSettingCollection> fCombatChargingFlipThrowCheckVeryNearRadius("fCombatChargingFlipThrowCheckVeryNearRadius", 700.0f);

// @f4 0x142b7f010
// src: PC_PDB_2019 0x1429f3230: fCombatChargingFlipThrowDamageToThrownRef. One definition, two functions: its dynamic initializer 0x1429f3230 and its atexit
// destructor 0x142b7f010.
SettingT<GameSettingCollection> fCombatChargingFlipThrowDamageToThrownRef("fCombatChargingFlipThrowDamageToThrownRef", 1.0f);

// @f4 0x142b7f050
// src: PC_PDB_2019 0x1429f32a0: fCombatChargingFlipThrowMaxDegrees. One definition, two functions: its dynamic initializer 0x1429f32a0 and its atexit
// destructor 0x142b7f050.
SettingT<GameSettingCollection> fCombatChargingFlipThrowMaxDegrees("fCombatChargingFlipThrowMaxAngle", 90.0f);

// @f4 0x142b7f090
// src: PC_PDB_2019 0x1429f3310: fCombatChargingFlipThrowMinUpSpeed. One definition, two functions: its dynamic initializer 0x1429f3310 and its atexit
// destructor 0x142b7f090.
SettingT<GameSettingCollection> fCombatChargingFlipThrowMinUpSpeed("fCombatChargingFlipThrowMinUpSpeed", 100.0f);

// @f4 0x142b7f0d0
// src: PC_PDB_2019 0x1429f3380: fCombatChargingFlipThrowPopUpSpeed. One definition, two functions: its dynamic initializer 0x1429f3380 and its atexit
// destructor 0x142b7f0d0.
SettingT<GameSettingCollection> fCombatChargingFlipThrowPopUpSpeed("fCombatChargingfFlipThrowPopUpSpeed", 400.0f);

// @f4 0x142b7f110
// src: PC_PDB_2019 0x1429f33f0: fCombatChargingFlipThrowPopUpTime. One definition, two functions: its dynamic initializer 0x1429f33f0 and its atexit
// destructor 0x142b7f110.
SettingT<GameSettingCollection> fCombatChargingFlipThrowPopUpTime("fCombatChargingfFlipThrowPopUpTime", 0.1f);

// @f4 0x142b7f150
// src: PC_PDB_2019 0x1429f3460: fCombatChargingFlipThrowQuickRechargeTime. One definition, two functions: its dynamic initializer 0x1429f3460 and its atexit
// destructor 0x142b7f150.
SettingT<GameSettingCollection> fCombatChargingFlipThrowQuickRechargeTime("fCombatChargingFlipThrowQuickRechargeTime", 0.5f);

// @f4 0x142b7f190
// src: PC_PDB_2019 0x1429f34d0: fCombatChargingFlipThrowRadiusPadding. One definition, two functions: its dynamic initializer 0x1429f34d0 and its atexit
// destructor 0x142b7f190.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRadiusPadding("fCombatChargingFlipThrowRadiusPadding", 75.0f);

// @f4 0x142b7f1d0
// src: PC_PDB_2019 0x1429f3540: fCombatChargingFlipThrowRechargeMaxTime. One definition, two functions: its dynamic initializer 0x1429f3540 and its atexit
// destructor 0x142b7f1d0.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRechargeMaxTime("fCombatChargingFlipThrowRechargeMaxTime", 60.0f);

// @f4 0x142b7f210
// src: PC_PDB_2019 0x1429f35b0: fCombatChargingFlipThrowRechargeMinTime. One definition, two functions: its dynamic initializer 0x1429f35b0 and its atexit
// destructor 0x142b7f210.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRechargeMinTime("fCombatChargingFlipThrowRechargeMinTime", 30.0f);

// @f4 0x142b7f250
// src: PC_PDB_2019 0x1429f3620: fCombatChargingFlipThrowRecheckPathTime. One definition, two functions: its dynamic initializer 0x1429f3620 and its atexit
// destructor 0x142b7f250.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRecheckPathTime("fCombatChargingFlipThrowRecheckPathTime", 1.0f);

// @f4 0x142b7f290
// src: PC_PDB_2019 0x1429f3690: fCombatChargingFlipThrowSpeed. One definition, two functions: its dynamic initializer 0x1429f3690 and its atexit
// destructor 0x142b7f290.
SettingT<GameSettingCollection> fCombatChargingFlipThrowSpeed("fCombatChargingFlipThrowSpeed", 750.0f);

// @f4 0x142b7f2d0
// src: PC_PDB_2019 0x1429f3700: fCombatChargingGoCloseIfNotHittingDistance. One definition, two functions: its dynamic initializer 0x1429f3700 and its atexit
// destructor 0x142b7f2d0.
SettingT<GameSettingCollection> fCombatChargingGoCloseIfNotHittingDistance("fCombatChargingGoCloseIfNotHittingDistance", 400.0f);

// @f4 0x142b7f310
// src: PC_PDB_2019 0x1429f3770: fCombatChargingGoCloseIfNotHittingTime. One definition, two functions: its dynamic initializer 0x1429f3770 and its atexit
// destructor 0x142b7f310.
SettingT<GameSettingCollection> fCombatChargingGoCloseIfNotHittingTime("fCombatChargingGoCloseIfNotHittingTime", 6.0f);

// @f4 0x142b7f350
// src: PC_PDB_2019 0x1429f37e0: fCombatChargingGoalAngleFarMax. One definition, two functions: its dynamic initializer 0x1429f37e0 and its atexit
// destructor 0x142b7f350.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMax("fCombatChargingGoalAngleFarMax", 30.0f);

// @f4 0x142b7f390
// src: PC_PDB_2019 0x1429f3850: fCombatChargingGoalAngleFarMaxDistance. One definition, two functions: its dynamic initializer 0x1429f3850 and its atexit
// destructor 0x142b7f390.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMaxDistance("fCombatChargingGoalAngleFarMaxDistance", 1024.0f);

// @f4 0x142b7f3d0
// src: PC_PDB_2019 0x1429f38c0: fCombatChargingGoalAngleFarMin. One definition, two functions: its dynamic initializer 0x1429f38c0 and its atexit
// destructor 0x142b7f3d0.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMin("fCombatChargingGoalAngleFarMin", 10.0f);

// @f4 0x142b7f410
// src: PC_PDB_2019 0x1429f3930: fCombatChargingGoalAngleFarMinDistance. One definition, two functions: its dynamic initializer 0x1429f3930 and its atexit
// destructor 0x142b7f410.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMinDistance("fCombatChargingGoalAngleFarMinDistance", 384.0f);

// @f4 0x142b7f450
// src: PC_PDB_2019 0x1429f39a0: fCombatChargingGoalAngleNear. One definition, two functions: its dynamic initializer 0x1429f39a0 and its atexit
// destructor 0x142b7f450.
SettingT<GameSettingCollection> fCombatChargingGoalAngleNear("fCombatChargingGoalAngleNear", 180.0f);

// @f4 0x142b7f490
// src: PC_PDB_2019 0x1429f3a10: fCombatChargingGoalCheckDistanceMax. One definition, two functions: its dynamic initializer 0x1429f3a10 and its atexit
// destructor 0x142b7f490.
SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMax("fCombatChargingGoalCheckDistanceMax", 512.0f);

// @f4 0x142b7f4d0
// src: PC_PDB_2019 0x1429f3a80: fCombatChargingGoalCheckDistanceMin. One definition, two functions: its dynamic initializer 0x1429f3a80 and its atexit
// destructor 0x142b7f4d0.
SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMin("fCombatChargingGoalCheckDistanceMin", 256.0f);

// @f4 0x142b7f510
// src: PC_PDB_2019 0x1429f3af0: fCombatChargingGoalCheckDistanceMult. One definition, two functions: its dynamic initializer 0x1429f3af0 and its atexit
// destructor 0x142b7f510.
SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMult("fCombatChargingGoalCheckDistanceMult", 0.75f);

// @f4 0x142b7f550
// src: PC_PDB_2019 0x1429f3b60: fCombatChargingHealthLow. One definition, two functions: its dynamic initializer 0x1429f3b60 and its atexit
// destructor 0x142b7f550.
SettingT<GameSettingCollection> fCombatChargingHealthLow("fCombatChargingHealthLow", 0.5f);

// @f4 0x142b7f590
// src: PC_PDB_2019 0x1429f3bd0: fCombatChargingLocationGridSize. One definition, two functions: its dynamic initializer 0x1429f3bd0 and its atexit
// destructor 0x142b7f590.
SettingT<GameSettingCollection> fCombatChargingLocationGridSize("fCombatChargingLocationGridSize", 32.0f);

// @f4 0x142b7f5d0
// src: PC_PDB_2019 0x1429f3c40: fCombatChargingMaxTurnAngle. One definition, two functions: its dynamic initializer 0x1429f3c40 and its atexit
// destructor 0x142b7f5d0.
SettingT<GameSettingCollection> fCombatChargingMaxTurnAngle("fCombatChargingMaxTurnAngle", 45.0f);

// @f4 0x142b7f610
// src: PC_PDB_2019 0x1429f3cb0: fCombatChargingMaxTurnAngleGoal. One definition, two functions: its dynamic initializer 0x1429f3cb0 and its atexit
// destructor 0x142b7f610.
SettingT<GameSettingCollection> fCombatChargingMaxTurnAngleGoal("fCombatChargingMaxTurnAngleGoal", 75.0f);

// @f4 0x142b7f650
// src: PC_PDB_2019 0x1429f3d20: fCombatChargingNearDistance. One definition, two functions: its dynamic initializer 0x1429f3d20 and its atexit
// destructor 0x142b7f650.
SettingT<GameSettingCollection> fCombatChargingNearDistance("fCombatChargingNearDistance", 384.0f);

// @f4 0x142b7f690
// src: PC_PDB_2019 0x1429f3d90: fCombatChargingProblematicTargetIgnoreSeconds. One definition, two functions: its dynamic initializer 0x1429f3d90 and its atexit
// destructor 0x142b7f690.
SettingT<GameSettingCollection> fCombatChargingProblematicTargetIgnoreSeconds("fCombatChargingProblematicTargetIgnoreSeconds", 5.0f);

// @f4 0x142b7f6d0
// src: PC_PDB_2019 0x1429f3e00: fCombatChargingRelentDistancePadding. One definition, two functions: its dynamic initializer 0x1429f3e00 and its atexit
// destructor 0x142b7f6d0.
SettingT<GameSettingCollection> fCombatChargingRelentDistancePadding("fCombatChargingRelentDistancePadding", 50.0f);

// @f4 0x142b7f710
// src: PC_PDB_2019 0x1429f3e70: fCombatChargingRelentTime. One definition, two functions: its dynamic initializer 0x1429f3e70 and its atexit
// destructor 0x142b7f710.
SettingT<GameSettingCollection> fCombatChargingRelentTime("fCombatChargingRelentTime", 5.0f);

// @f4 0x142b7f750
// src: PC_PDB_2019 0x1429f3ee0: fCombatChargingResolveContactMaxXYErrorPerSecond. One definition, two functions: its dynamic initializer 0x1429f3ee0 and its atexit
// destructor 0x142b7f750.
SettingT<GameSettingCollection> fCombatChargingResolveContactMaxXYErrorPerSecond("fCombatChargingResolveContactMaxXYErrorPerSecond", 25.0f);

// @f4 0x142b7f790
// src: PC_PDB_2019 0x1429f3f50: fCombatChargingResolveContactMinSampleTime. One definition, two functions: its dynamic initializer 0x1429f3f50 and its atexit
// destructor 0x142b7f790.
SettingT<GameSettingCollection> fCombatChargingResolveContactMinSampleTime("fCombatChargingResolveContactMinSampleTime", 0.25f);

// @f4 0x142b7f7d0
// src: PC_PDB_2019 0x1429f3fc0: fCombatChargingRotateAngle. One definition, two functions: its dynamic initializer 0x1429f3fc0 and its atexit
// destructor 0x142b7f7d0.
SettingT<GameSettingCollection> fCombatChargingRotateAngle("fCombatChargingRotateAngle", 135.0f);

// @f4 0x142b7f810
// src: PC_PDB_2019 0x1429f4030: fCombatChargingSideswipePosAngleSpread. One definition, two functions: its dynamic initializer 0x1429f4030 and its atexit
// destructor 0x142b7f810.
SettingT<GameSettingCollection> fCombatChargingSideswipePosAngleSpread("fCombatChargingSideswipePosAngleSpread", 15.0f);

// @f4 0x142b7f850
// src: PC_PDB_2019 0x1429f40a0: fCombatChargingSideswipeRechargeRadius. One definition, two functions: its dynamic initializer 0x1429f40a0 and its atexit
// destructor 0x142b7f850.
SettingT<GameSettingCollection> fCombatChargingSideswipeRechargeRadius("fCombatChargingSideswipeRechargeRadius", 280.0f);
