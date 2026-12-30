// Functions of shared/formulas/CombatAIFormulas_Settings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ec460  shared/formulas/CombatAIFormulas_Settings.cpp:1635
// src: PC_PDB_2019 0x1429ec460: fCombatAcquireItemReachMult. One definition, two functions: its dynamic initializer 0x1429ec460 and its atexit
// destructor 0x142b7b150.
SettingT<GameSettingCollection> fCombatAcquireItemReachMult("fCombatAcquireItemReachMult", 2.0f);

// @f4 0x1429ec4d0  shared/formulas/CombatAIFormulas_Settings.cpp:1636
// src: PC_PDB_2019 0x1429ec4d0: fCombatAcquireItemSecondaryReachMult. One definition, two functions: its dynamic initializer 0x1429ec4d0 and its atexit
// destructor 0x142b7b190.
SettingT<GameSettingCollection> fCombatAcquireItemSecondaryReachMult("fCombatAcquireItemSecondaryReachMult", 3.0f);

// @f4 0x1429ec540  shared/formulas/CombatAIFormulas_Settings.cpp:1628
// src: PC_PDB_2019 0x1429ec540: fCombatAcquireObjectAvoidTargetRadius. One definition, two functions: its dynamic initializer 0x1429ec540 and its atexit
// destructor 0x142b7b1d0.
SettingT<GameSettingCollection> fCombatAcquireObjectAvoidTargetRadius("fCombatAcquireObjectAvoidTargetRadius", 256.0f);

// @f4 0x1429ec5b0  shared/formulas/CombatAIFormulas_Settings.cpp:1607
// src: PC_PDB_2019 0x1429ec5b0: fCombatAcquireObjectCloseDistanceMax. One definition, two functions: its dynamic initializer 0x1429ec5b0 and its atexit
// destructor 0x142b7b210.
SettingT<GameSettingCollection> fCombatAcquireObjectCloseDistanceMax("fCombatAcquireObjectCloseDistanceMax", 768.0f);

// @f4 0x1429ec620  shared/formulas/CombatAIFormulas_Settings.cpp:1606
// src: PC_PDB_2019 0x1429ec620: fCombatAcquireObjectCloseDistanceMin. One definition, two functions: its dynamic initializer 0x1429ec620 and its atexit
// destructor 0x142b7b250.
SettingT<GameSettingCollection> fCombatAcquireObjectCloseDistanceMin("fCombatAcquireObjectCloseDistanceMin", 256.0f);

// @f4 0x1429ec690  shared/formulas/CombatAIFormulas_Settings.cpp:1613
// src: PC_PDB_2019 0x1429ec690: fCombatAcquireObjectDisarmedAcquireTime. One definition, two functions: its dynamic initializer 0x1429ec690 and its atexit
// destructor 0x142b7b290.
SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedAcquireTime("fCombatAcquireObjectDisarmedAcquireTime", 0.5f);

// @f4 0x1429ec700  shared/formulas/CombatAIFormulas_Settings.cpp:1611
// src: PC_PDB_2019 0x1429ec700: fCombatAcquireObjectDisarmedDistanceMax. One definition, two functions: its dynamic initializer 0x1429ec700 and its atexit
// destructor 0x142b7b2d0.
SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedDistanceMax("fCombatAcquireObjectDisarmedDistanceMax", 2048.0f);

// @f4 0x1429ec770  shared/formulas/CombatAIFormulas_Settings.cpp:1610
// src: PC_PDB_2019 0x1429ec770: fCombatAcquireObjectDisarmedDistanceMin. One definition, two functions: its dynamic initializer 0x1429ec770 and its atexit
// destructor 0x142b7b310.
SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedDistanceMin("fCombatAcquireObjectDisarmedDistanceMin", 512.0f);

// @f4 0x1429ec7e0  shared/formulas/CombatAIFormulas_Settings.cpp:1612
// src: PC_PDB_2019 0x1429ec7e0: fCombatAcquireObjectDisarmedTime. One definition, two functions: its dynamic initializer 0x1429ec7e0 and its atexit
// destructor 0x142b7b350.
SettingT<GameSettingCollection> fCombatAcquireObjectDisarmedTime("fCombatAcquireObjectDisarmedTime", 30.0f);

// @f4 0x1429ec850  shared/formulas/CombatAIFormulas_Settings.cpp:1603
// src: PC_PDB_2019 0x1429ec850: fCombatAcquireObjectMaximumDistance. One definition, two functions: its dynamic initializer 0x1429ec850 and its atexit
// destructor 0x142b7b390.
SettingT<GameSettingCollection> fCombatAcquireObjectMaximumDistance("fCombatAcquireObjectMaximumDistance", 6144.0f);

// @f4 0x1429ec8c0  shared/formulas/CombatAIFormulas_Settings.cpp:1619
// src: PC_PDB_2019 0x1429ec8c0: fCombatAcquireObjectMinimumDefensiveScoreMult. One definition, two functions: its dynamic initializer 0x1429ec8c0 and its atexit
// destructor 0x142b7b3d0.
SettingT<GameSettingCollection> fCombatAcquireObjectMinimumDefensiveScoreMult("fCombatAcquireObjectMinimumDefensiveScoreMult", 3.0f);

// @f4 0x1429ec930  shared/formulas/CombatAIFormulas_Settings.cpp:1618
// src: PC_PDB_2019 0x1429ec930: fCombatAcquireObjectMinimumOffensiveScoreMult. One definition, two functions: its dynamic initializer 0x1429ec930 and its atexit
// destructor 0x142b7b410.
SettingT<GameSettingCollection> fCombatAcquireObjectMinimumOffensiveScoreMult("fCombatAcquireObjectMinimumOffensiveScoreMult", 3.0f);

// @f4 0x1429ec9a0  shared/formulas/CombatAIFormulas_Settings.cpp:1621
// src: PC_PDB_2019 0x1429ec9a0: fCombatAcquireObjectMinimumTargetDistance. One definition, two functions: its dynamic initializer 0x1429ec9a0 and its atexit
// destructor 0x142b7b450.
SettingT<GameSettingCollection> fCombatAcquireObjectMinimumTargetDistance("fCombatAcquireObjectMinimumTargetDistance", 384.0f);

// @f4 0x1429eca80  shared/formulas/CombatAIFormulas_Settings.cpp:1620
// src: PC_PDB_2019 0x1429eca80: fCombatAcquireObjectPickupSecondaryItemScoreMult. One definition, two functions: its dynamic initializer 0x1429eca80 and its atexit
// destructor 0x142b7b4d0.
SettingT<GameSettingCollection> fCombatAcquireObjectPickupSecondaryItemScoreMult("fCombatAcquireObjectPickupSecondaryItemScoreMult", 0.75f);

// @f4 0x1429ecaf0  shared/formulas/CombatAIFormulas_Settings.cpp:1605
// src: PC_PDB_2019 0x1429ecaf0: fCombatAcquireObjectRangedDistanceMax. One definition, two functions: its dynamic initializer 0x1429ecaf0 and its atexit
// destructor 0x142b7b510.
SettingT<GameSettingCollection> fCombatAcquireObjectRangedDistanceMax("fCombatAcquireObjectRangedDistanceMax", 2048.0f);

// @f4 0x1429ecb60  shared/formulas/CombatAIFormulas_Settings.cpp:1604
// src: PC_PDB_2019 0x1429ecb60: fCombatAcquireObjectRangedDistanceMin. One definition, two functions: its dynamic initializer 0x1429ecb60 and its atexit
// destructor 0x142b7b550.
SettingT<GameSettingCollection> fCombatAcquireObjectRangedDistanceMin("fCombatAcquireObjectRangedDistanceMin", 512.0f);

// @f4 0x1429ecbd0  shared/formulas/CombatAIFormulas_Settings.cpp:1624
// src: PC_PDB_2019 0x1429ecbd0: fCombatAcquireObjectRetryDelay. One definition, two functions: its dynamic initializer 0x1429ecbd0 and its atexit
// destructor 0x142b7b590.
SettingT<GameSettingCollection> fCombatAcquireObjectRetryDelay("fCombatAcquireObjectRetryDelay", 0.25f);

// @f4 0x1429ecc40  shared/formulas/CombatAIFormulas_Settings.cpp:1615
// src: PC_PDB_2019 0x1429ecc40: fCombatAcquireObjectScoreCostMult. One definition, two functions: its dynamic initializer 0x1429ecc40 and its atexit
// destructor 0x142b7b5d0.
SettingT<GameSettingCollection> fCombatAcquireObjectScoreCostMult("fCombatAcquireObjectScoreCostMult", 4096.0f);

// @f4 0x1429eccb0  shared/formulas/CombatAIFormulas_Settings.cpp:1623
// src: PC_PDB_2019 0x1429eccb0: fCombatAcquireObjectScoreRatioMax. One definition, two functions: its dynamic initializer 0x1429eccb0 and its atexit
// destructor 0x142b7b610.
SettingT<GameSettingCollection> fCombatAcquireObjectScoreRatioMax("fCombatAcquireObjectScoreRatioMax", 5.0f);

// @f4 0x1429ecd20  shared/formulas/CombatAIFormulas_Settings.cpp:1627
// src: PC_PDB_2019 0x1429ecd20: fCombatAcquireObjectSearchDisarmedFailedDelay. One definition, two functions: its dynamic initializer 0x1429ecd20 and its atexit
// destructor 0x142b7b650.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchDisarmedFailedDelay("fCombatAcquireObjectSearchDisarmedFailedDelay", 2.0f);

// @f4 0x1429ecd90  shared/formulas/CombatAIFormulas_Settings.cpp:1617
// src: PC_PDB_2019 0x1429ecd90: fCombatAcquireObjectSearchDistanceBuffer. One definition, two functions: its dynamic initializer 0x1429ecd90 and its atexit
// destructor 0x142b7b690.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchDistanceBuffer("fCombatAcquireObjectSearchDistanceBuffer", 1024.0f);

// @f4 0x1429ece00  shared/formulas/CombatAIFormulas_Settings.cpp:1626
// src: PC_PDB_2019 0x1429ece00: fCombatAcquireObjectSearchFailedDelay. One definition, two functions: its dynamic initializer 0x1429ece00 and its atexit
// destructor 0x142b7b6d0.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchFailedDelay("fCombatAcquireObjectSearchFailedDelay", 5.0f);

// @f4 0x1429ece70  shared/formulas/CombatAIFormulas_Settings.cpp:1616
// src: PC_PDB_2019 0x1429ece70: fCombatAcquireObjectSearchRadiusBuffer. One definition, two functions: its dynamic initializer 0x1429ece70 and its atexit
// destructor 0x142b7b710.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchRadiusBuffer("fCombatAcquireObjectSearchRadiusBuffer", 384.0f);

// @f4 0x1429ecee0  shared/formulas/CombatAIFormulas_Settings.cpp:1625
// src: PC_PDB_2019 0x1429ecee0: fCombatAcquireObjectSearchSuccessDelay. One definition, two functions: its dynamic initializer 0x1429ecee0 and its atexit
// destructor 0x142b7b750.
SettingT<GameSettingCollection> fCombatAcquireObjectSearchSuccessDelay("fCombatAcquireObjectSearchSuccessDelay", 15.0f);

// @f4 0x1429ecf50  shared/formulas/CombatAIFormulas_Settings.cpp:1622
// src: PC_PDB_2019 0x1429ecf50: fCombatAcquireObjectTargetDistanceCheck. One definition, two functions: its dynamic initializer 0x1429ecf50 and its atexit
// destructor 0x142b7b790.
SettingT<GameSettingCollection> fCombatAcquireObjectTargetDistanceCheck("fCombatAcquireObjectTargetDistanceCheck", 256.0f);

// @f4 0x1429ecfc0  shared/formulas/CombatAIFormulas_Settings.cpp:1629
// src: PC_PDB_2019 0x1429ecfc0: fCombatAcquireObjectTargetSeenRecentlyTime. One definition, two functions: its dynamic initializer 0x1429ecfc0 and its atexit
// destructor 0x142b7b7d0.
SettingT<GameSettingCollection> fCombatAcquireObjectTargetSeenRecentlyTime("fCombatAcquireObjectTargetSeenRecentlyTime", 5.0f);

// @f4 0x1429ed030  shared/formulas/CombatAIFormulas_Settings.cpp:1609
// src: PC_PDB_2019 0x1429ed030: fCombatAcquireObjectUnarmedDistanceMax. One definition, two functions: its dynamic initializer 0x1429ed030 and its atexit
// destructor 0x142b7b810.
SettingT<GameSettingCollection> fCombatAcquireObjectUnarmedDistanceMax("fCombatAcquireObjectUnarmedDistanceMax", 2048.0f);

// @f4 0x1429ed0a0  shared/formulas/CombatAIFormulas_Settings.cpp:1608
// src: PC_PDB_2019 0x1429ed0a0: fCombatAcquireObjectUnarmedDistanceMin. One definition, two functions: its dynamic initializer 0x1429ed0a0 and its atexit
// destructor 0x142b7b850.
SettingT<GameSettingCollection> fCombatAcquireObjectUnarmedDistanceMin("fCombatAcquireObjectUnarmedDistanceMin", 256.0f);

// @f4 0x1429ed110  shared/formulas/CombatAIFormulas_Settings.cpp:484
// src: PC_PDB_2019 0x1429ed110: fCombatAcquireOptimalRangeAvoidTargetDistance. One definition, two functions: its dynamic initializer 0x1429ed110 and its atexit
// destructor 0x142b7b890.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeAvoidTargetDistance("fCombatAcquireOptimalRangeAvoidTargetDistance", 192.0f);

// @f4 0x1429ed180  shared/formulas/CombatAIFormulas_Settings.cpp:485
// src: PC_PDB_2019 0x1429ed180: fCombatAcquireOptimalRangeAvoidTargetOffset. One definition, two functions: its dynamic initializer 0x1429ed180 and its atexit
// destructor 0x142b7b8d0.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeAvoidTargetOffset("fCombatAcquireOptimalRangeAvoidTargetOffset", 32.0f);

// @f4 0x1429ed1f0  shared/formulas/CombatAIFormulas_Settings.cpp:481
// src: PC_PDB_2019 0x1429ed1f0: fCombatAcquireOptimalRangeFindPartnerDistance. One definition, two functions: its dynamic initializer 0x1429ed1f0 and its atexit
// destructor 0x142b7b910.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeFindPartnerDistance("fCombatAcquireOptimalRangeFindPartnerDistance", 768.0f);

// @f4 0x1429ed260  shared/formulas/CombatAIFormulas_Settings.cpp:482
// src: PC_PDB_2019 0x1429ed260: fCombatAcquireOptimalRangeInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429ed260 and its atexit
// destructor 0x142b7b950.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeInitialUpdateTime("fCombatAcquireOptimalRangeInitialUpdateTime", 1.0f);

// @f4 0x1429ed2d0  shared/formulas/CombatAIFormulas_Settings.cpp:480
// src: PC_PDB_2019 0x1429ed2d0: fCombatAcquireOptimalRangeMinMovementDistance. One definition, two functions: its dynamic initializer 0x1429ed2d0 and its atexit
// destructor 0x142b7b990.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeMinMovementDistance("fCombatAcquireOptimalRangeMinMovementDistance", 256.0f);

// @f4 0x1429ed340  shared/formulas/CombatAIFormulas_Settings.cpp:483
// src: PC_PDB_2019 0x1429ed340: fCombatAcquireOptimalRangeUpdateTime. One definition, two functions: its dynamic initializer 0x1429ed340 and its atexit
// destructor 0x142b7b9d0.
SettingT<GameSettingCollection> fCombatAcquireOptimalRangeUpdateTime("fCombatAcquireOptimalRangeUpdateTime", 0.5f);

// @f4 0x1429ed3b0  shared/formulas/CombatAIFormulas_Settings.cpp:67
// src: PC_PDB_2019 0x1429ed3b0: fCombatAcquireTargetRange. One definition, two functions: its dynamic initializer 0x1429ed3b0 and its atexit
// destructor 0x142b7ba10.
SettingT<GameSettingCollection> fCombatAcquireTargetRange("fCombatAcquireTargetRange", 128.0f);

// @f4 0x1429ed420  shared/formulas/CombatAIFormulas_Settings.cpp:1633
// src: PC_PDB_2019 0x1429ed420: fCombatAcquireTurretFindAmmoDistance. One definition, two functions: its dynamic initializer 0x1429ed420 and its atexit
// destructor 0x142b7ba50.
SettingT<GameSettingCollection> fCombatAcquireTurretFindAmmoDistance("fCombatAcquireTurretFindAmmoDistance", 384.0f);

// @f4 0x1429ed490  shared/formulas/CombatAIFormulas_Settings.cpp:1632
// src: PC_PDB_2019 0x1429ed490: fCombatAcquireTurretTargetAngleThreshold. One definition, two functions: its dynamic initializer 0x1429ed490 and its atexit
// destructor 0x142b7ba90.
SettingT<GameSettingCollection> fCombatAcquireTurretTargetAngleThreshold("fCombatAcquireTurretTargetAngleThreshold", 40.0f);

// @f4 0x1429ed500  shared/formulas/CombatAIFormulas_Settings.cpp:1631
// src: PC_PDB_2019 0x1429ed500: fCombatAcquireWeaponFindAmmoDistance. One definition, two functions: its dynamic initializer 0x1429ed500 and its atexit
// destructor 0x142b7bad0.
SettingT<GameSettingCollection> fCombatAcquireWeaponFindAmmoDistance("fCombatAcquireWeaponFindAmmoDistance", 384.0f);

// @f4 0x1429ed570  shared/formulas/CombatAIFormulas_Settings.cpp:1630
// src: PC_PDB_2019 0x1429ed570: fCombatAcquireWeaponMeleeScoreMult. One definition, two functions: its dynamic initializer 0x1429ed570 and its atexit
// destructor 0x142b7bb10.
SettingT<GameSettingCollection> fCombatAcquireWeaponMeleeScoreMult("fCombatAcquireWeaponMeleeScoreMult", 0.5f);

// @f4 0x1429ed5e0  shared/formulas/CombatAIFormulas_Settings.cpp:427
// src: PC_PDB_2019 0x1429ed5e0: fCombatActiveOptimalRangeMaxRangeOffset. One definition, two functions: its dynamic initializer 0x1429ed5e0 and its atexit
// destructor 0x142b7bb50.
SettingT<GameSettingCollection> fCombatActiveOptimalRangeMaxRangeOffset("fCombatActiveOptimalRangeMaxRangeOffset", 128.0f);

// @f4 0x1429ed650  shared/formulas/CombatAIFormulas_Settings.cpp:426
// src: PC_PDB_2019 0x1429ed650: fCombatActiveOptimalRangeTargetHeightMult. One definition, two functions: its dynamic initializer 0x1429ed650 and its atexit
// destructor 0x142b7bb90.
SettingT<GameSettingCollection> fCombatActiveOptimalRangeTargetHeightMult("fCombatActiveOptimalRangeTargetHeightMult", 2.0f);

// @f4 0x1429ed6c0  shared/formulas/CombatAIFormulas_Settings.cpp:499
// src: PC_PDB_2019 0x1429ed6c0: fCombatAdjustRangeAngleChanceMax. One definition, two functions: its dynamic initializer 0x1429ed6c0 and its atexit
// destructor 0x142b7bbd0.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleChanceMax("fCombatAdjustRangeAngleChanceMax", 0.75f);

// @f4 0x1429ed730  shared/formulas/CombatAIFormulas_Settings.cpp:498
// src: PC_PDB_2019 0x1429ed730: fCombatAdjustRangeAngleChanceMin. One definition, two functions: its dynamic initializer 0x1429ed730 and its atexit
// destructor 0x142b7bc10.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleChanceMin("fCombatAdjustRangeAngleChanceMin", 0.5f);

// @f4 0x1429ed7a0  shared/formulas/CombatAIFormulas_Settings.cpp:497
// src: PC_PDB_2019 0x1429ed7a0: fCombatAdjustRangeAngleMax. One definition, two functions: its dynamic initializer 0x1429ed7a0 and its atexit
// destructor 0x142b7bc50.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleMax("fCombatAdjustRangeAngleMax", 45.0f);

// @f4 0x1429ed810  shared/formulas/CombatAIFormulas_Settings.cpp:496
// src: PC_PDB_2019 0x1429ed810: fCombatAdjustRangeAngleMin. One definition, two functions: its dynamic initializer 0x1429ed810 and its atexit
// destructor 0x142b7bc90.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleMin("fCombatAdjustRangeAngleMin", 30.0f);

// @f4 0x1429ed880  shared/formulas/CombatAIFormulas_Settings.cpp:500
// src: PC_PDB_2019 0x1429ed880: fCombatAdjustRangeAngleTargetAimCone. One definition, two functions: its dynamic initializer 0x1429ed880 and its atexit
// destructor 0x142b7bcd0.
SettingT<GameSettingCollection> fCombatAdjustRangeAngleTargetAimCone("fCombatAdjustRangeAngleTargetAimCone", 2.5f);

// @f4 0x1429ed8f0  shared/formulas/CombatAIFormulas_Settings.cpp:490
// src: PC_PDB_2019 0x1429ed8f0: fCombatAdjustRangeBufferDistance. One definition, two functions: its dynamic initializer 0x1429ed8f0 and its atexit
// destructor 0x142b7bd10.
SettingT<GameSettingCollection> fCombatAdjustRangeBufferDistance("fCombatAdjustRangeBufferDistance", 64.0f);

// @f4 0x1429ed960  shared/formulas/CombatAIFormulas_Settings.cpp:487
// src: PC_PDB_2019 0x1429ed960: fCombatAdjustRangeChanceMax. One definition, two functions: its dynamic initializer 0x1429ed960 and its atexit
// destructor 0x142b7bd50.
SettingT<GameSettingCollection> fCombatAdjustRangeChanceMax("fCombatAdjustRangeChanceMax", 1.0f);

// @f4 0x1429ed9d0  shared/formulas/CombatAIFormulas_Settings.cpp:486
// src: PC_PDB_2019 0x1429ed9d0: fCombatAdjustRangeChanceMin. One definition, two functions: its dynamic initializer 0x1429ed9d0 and its atexit
// destructor 0x142b7bd90.
SettingT<GameSettingCollection> fCombatAdjustRangeChanceMin("fCombatAdjustRangeChanceMin", 0.0f);

// @f4 0x1429eda40  shared/formulas/CombatAIFormulas_Settings.cpp:501
// src: PC_PDB_2019 0x1429eda40: fCombatAdjustRangeCrouchChance. One definition, two functions: its dynamic initializer 0x1429eda40 and its atexit
// destructor 0x142b7bdd0.
SettingT<GameSettingCollection> fCombatAdjustRangeCrouchChance("fCombatAdjustRangeCrouchChance", 0.75f);

// @f4 0x1429edab0  shared/formulas/CombatAIFormulas_Settings.cpp:502
// src: PC_PDB_2019 0x1429edab0: fCombatAdjustRangeCrouchDistanceMax. One definition, two functions: its dynamic initializer 0x1429edab0 and its atexit
// destructor 0x142b7be10.
SettingT<GameSettingCollection> fCombatAdjustRangeCrouchDistanceMax("fCombatAdjustRangeCrouchDistanceMax", 192.0f);

// @f4 0x1429edb20  shared/formulas/CombatAIFormulas_Settings.cpp:504
// src: PC_PDB_2019 0x1429edb20: fCombatAdjustRangeDelayTimeMax. One definition, two functions: its dynamic initializer 0x1429edb20 and its atexit
// destructor 0x142b7be50.
SettingT<GameSettingCollection> fCombatAdjustRangeDelayTimeMax("fCombatAdjustRangeDelayTimeMax", 5.0f);

// @f4 0x1429edb90  shared/formulas/CombatAIFormulas_Settings.cpp:503
// src: PC_PDB_2019 0x1429edb90: fCombatAdjustRangeDelayTimeMin. One definition, two functions: its dynamic initializer 0x1429edb90 and its atexit
// destructor 0x142b7be90.
SettingT<GameSettingCollection> fCombatAdjustRangeDelayTimeMin("fCombatAdjustRangeDelayTimeMin", 0.5f);

// @f4 0x1429edc00  shared/formulas/CombatAIFormulas_Settings.cpp:495
// src: PC_PDB_2019 0x1429edc00: fCombatAdjustRangeDirectionChanceMax. One definition, two functions: its dynamic initializer 0x1429edc00 and its atexit
// destructor 0x142b7bed0.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionChanceMax("fCombatAdjustRangeDirectionChanceMax", 0.9f);

// @f4 0x1429edc70  shared/formulas/CombatAIFormulas_Settings.cpp:494
// src: PC_PDB_2019 0x1429edc70: fCombatAdjustRangeDirectionChanceMid. One definition, two functions: its dynamic initializer 0x1429edc70 and its atexit
// destructor 0x142b7bf10.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionChanceMid("fCombatAdjustRangeDirectionChanceMid", 0.5f);

// @f4 0x1429edce0  shared/formulas/CombatAIFormulas_Settings.cpp:493
// src: PC_PDB_2019 0x1429edce0: fCombatAdjustRangeDirectionChanceMin. One definition, two functions: its dynamic initializer 0x1429edce0 and its atexit
// destructor 0x142b7bf50.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionChanceMin("fCombatAdjustRangeDirectionChanceMin", 0.1f);

// @f4 0x1429edd50  shared/formulas/CombatAIFormulas_Settings.cpp:492
// src: PC_PDB_2019 0x1429edd50: fCombatAdjustRangeDirectionDistanceMultMax. One definition, two functions: its dynamic initializer 0x1429edd50 and its atexit
// destructor 0x142b7bf90.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionDistanceMultMax("fCombatAdjustRangeDirectionDistanceMultMax", 0.75f);

// @f4 0x1429eddc0  shared/formulas/CombatAIFormulas_Settings.cpp:491
// src: PC_PDB_2019 0x1429eddc0: fCombatAdjustRangeDirectionDistanceMultMin. One definition, two functions: its dynamic initializer 0x1429eddc0 and its atexit
// destructor 0x142b7bfd0.
SettingT<GameSettingCollection> fCombatAdjustRangeDirectionDistanceMultMin("fCombatAdjustRangeDirectionDistanceMultMin", 0.25f);

// @f4 0x1429ede30  shared/formulas/CombatAIFormulas_Settings.cpp:489
// src: PC_PDB_2019 0x1429ede30: fCombatAdjustRangeDistanceMultMax. One definition, two functions: its dynamic initializer 0x1429ede30 and its atexit
// destructor 0x142b7c010.
SettingT<GameSettingCollection> fCombatAdjustRangeDistanceMultMax("fCombatAdjustRangeDistanceMultMax", 8.0f);

// @f4 0x1429edea0  shared/formulas/CombatAIFormulas_Settings.cpp:488
// src: PC_PDB_2019 0x1429edea0: fCombatAdjustRangeDistanceMultMin. One definition, two functions: its dynamic initializer 0x1429edea0 and its atexit
// destructor 0x142b7c050.
SettingT<GameSettingCollection> fCombatAdjustRangeDistanceMultMin("fCombatAdjustRangeDistanceMultMin", 4.0f);

// @f4 0x1429edf10  shared/formulas/CombatAIFormulas_Settings.cpp:505
// src: PC_PDB_2019 0x1429edf10: fCombatAdjustRangeShuffleChance. One definition, two functions: its dynamic initializer 0x1429edf10 and its atexit
// destructor 0x142b7c090.
SettingT<GameSettingCollection> fCombatAdjustRangeShuffleChance("fCombatAdjustRangeShuffleChance", 1.0f);

// @f4 0x1429edf80  shared/formulas/CombatAIFormulas_Settings.cpp:507
// src: PC_PDB_2019 0x1429edf80: fCombatAdjustRangeShuffleDistanceMult. One definition, two functions: its dynamic initializer 0x1429edf80 and its atexit
// destructor 0x142b7c0d0.
SettingT<GameSettingCollection> fCombatAdjustRangeShuffleDistanceMult("fCombatAdjustRangeShuffleDistanceMult", 0.67f);

// @f4 0x1429edff0  shared/formulas/CombatAIFormulas_Settings.cpp:506
// src: PC_PDB_2019 0x1429edff0: fCombatAdjustRangeShuffleDistanceOffset. One definition, two functions: its dynamic initializer 0x1429edff0 and its atexit
// destructor 0x142b7c110.
SettingT<GameSettingCollection> fCombatAdjustRangeShuffleDistanceOffset("fCombatAdjustRangeShuffleDistanceOffset", 192.0f);

// @f4 0x1429ee060  shared/formulas/CombatAIFormulas_Settings.cpp:364
// src: PC_PDB_2019 0x1429ee060: fCombatAdvanceInnerRadiusMax. One definition, two functions: its dynamic initializer 0x1429ee060 and its atexit
// destructor 0x142b7c150.
SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMax("fCombatAdvanceInnerRadiusMax", 512.0f);

// @f4 0x1429ee0d0  shared/formulas/CombatAIFormulas_Settings.cpp:363
// src: PC_PDB_2019 0x1429ee0d0: fCombatAdvanceInnerRadiusMid. One definition, two functions: its dynamic initializer 0x1429ee0d0 and its atexit
// destructor 0x142b7c190.
SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMid("fCombatAdvanceInnerRadiusMid", 0.0f);

// @f4 0x1429ee140  shared/formulas/CombatAIFormulas_Settings.cpp:362
// src: PC_PDB_2019 0x1429ee140: fCombatAdvanceInnerRadiusMin. One definition, two functions: its dynamic initializer 0x1429ee140 and its atexit
// destructor 0x142b7c1d0.
SettingT<GameSettingCollection> fCombatAdvanceInnerRadiusMin("fCombatAdvanceInnerRadiusMin", 0.0f);

// @f4 0x1429ee1b0  shared/formulas/CombatAIFormulas_Settings.cpp:369
// src: PC_PDB_2019 0x1429ee1b0: fCombatAdvanceLastAttackedThreshold. One definition, two functions: its dynamic initializer 0x1429ee1b0 and its atexit
// destructor 0x142b7c210.
SettingT<GameSettingCollection> fCombatAdvanceLastAttackedThreshold("fCombatAdvanceLastAttackedThreshold", 10.0f);

// @f4 0x1429ee220  shared/formulas/CombatAIFormulas_Settings.cpp:367
// src: PC_PDB_2019 0x1429ee220: fCombatAdvanceOuterRadiusMax. One definition, two functions: its dynamic initializer 0x1429ee220 and its atexit
// destructor 0x142b7c250.
SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMax("fCombatAdvanceOuterRadiusMax", 1024.0f);

// @f4 0x1429ee290  shared/formulas/CombatAIFormulas_Settings.cpp:366
// src: PC_PDB_2019 0x1429ee290: fCombatAdvanceOuterRadiusMid. One definition, two functions: its dynamic initializer 0x1429ee290 and its atexit
// destructor 0x142b7c290.
SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMid("fCombatAdvanceOuterRadiusMid", 512.0f);

// @f4 0x1429ee300  shared/formulas/CombatAIFormulas_Settings.cpp:365
// src: PC_PDB_2019 0x1429ee300: fCombatAdvanceOuterRadiusMin. One definition, two functions: its dynamic initializer 0x1429ee300 and its atexit
// destructor 0x142b7c2d0.
SettingT<GameSettingCollection> fCombatAdvanceOuterRadiusMin("fCombatAdvanceOuterRadiusMin", 256.0f);

// @f4 0x1429ee370  shared/formulas/CombatAIFormulas_Settings.cpp:370
// src: PC_PDB_2019 0x1429ee370: fCombatAdvancePathRetryTime. One definition, two functions: its dynamic initializer 0x1429ee370 and its atexit
// destructor 0x142b7c310.
SettingT<GameSettingCollection> fCombatAdvancePathRetryTime("fCombatAdvancePathRetryTime", 1.0f);

// @f4 0x1429ee3e0  shared/formulas/CombatAIFormulas_Settings.cpp:368
// src: PC_PDB_2019 0x1429ee3e0: fCombatAdvanceRadiusStaggerMult. One definition, two functions: its dynamic initializer 0x1429ee3e0 and its atexit
// destructor 0x142b7c350.
SettingT<GameSettingCollection> fCombatAdvanceRadiusStaggerMult("fCombatAdvanceRadiusStaggerMult", 0.0f);

// @f4 0x1429ee450  shared/formulas/CombatAIFormulas_Settings.cpp:1113
// src: PC_PDB_2019 0x1429ee450: fCombatAimDeltaThreshold. One definition, two functions: its dynamic initializer 0x1429ee450 and its atexit
// destructor 0x142b7c390.
SettingT<GameSettingCollection> fCombatAimDeltaThreshold("fCombatAimDeltaThreshold", 0.033f);

// @f4 0x1429ee4c0  shared/formulas/CombatAIFormulas_Settings.cpp:1115
// src: PC_PDB_2019 0x1429ee4c0: fCombatAimLastAttackLocationTimeLimit. One definition, two functions: its dynamic initializer 0x1429ee4c0 and its atexit
// destructor 0x142b7c3d0.
SettingT<GameSettingCollection> fCombatAimLastAttackLocationTimeLimit("fCombatAimLastAttackLocationTimeLimit", 10.0f);

// @f4 0x1429ee530  shared/formulas/CombatAIFormulas_Settings.cpp:1116
// src: PC_PDB_2019 0x1429ee530: fCombatAimLastKnownLocationTimeLimit. One definition, two functions: its dynamic initializer 0x1429ee530 and its atexit
// destructor 0x142b7c410.
SettingT<GameSettingCollection> fCombatAimLastKnownLocationTimeLimit("fCombatAimLastKnownLocationTimeLimit", 10.0f);

// @f4 0x1429ee5a0  shared/formulas/CombatAIFormulas_Settings.cpp:1114
// src: PC_PDB_2019 0x1429ee5a0: fCombatAimLastSeenLocationTimeLimit. One definition, two functions: its dynamic initializer 0x1429ee5a0 and its atexit
// destructor 0x142b7c450.
SettingT<GameSettingCollection> fCombatAimLastSeenLocationTimeLimit("fCombatAimLastSeenLocationTimeLimit", 10.0f);

// @f4 0x1429ee610  shared/formulas/CombatAIFormulas_Settings.cpp:1142
// src: PC_PDB_2019 0x1429ee610: fCombatAimMatchTargetAimDistance. One definition, two functions: its dynamic initializer 0x1429ee610 and its atexit
// destructor 0x142b7c490.
SettingT<GameSettingCollection> fCombatAimMatchTargetAimDistance("fCombatAimMatchTargetAimDistance", 2048.0f);

// @f4 0x1429ee680  shared/formulas/CombatAIFormulas_Settings.cpp:1141
// src: PC_PDB_2019 0x1429ee680: fCombatAimMatchTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee680 and its atexit
// destructor 0x142b7c4d0.
SettingT<GameSettingCollection> fCombatAimMatchTargetUpdateTime("fCombatAimMatchTargetUpdateTime", 0.25f);

// @f4 0x1429ee6f0  shared/formulas/CombatAIFormulas_Settings.cpp:1121
// src: PC_PDB_2019 0x1429ee6f0: fCombatAimMeleeHighPriorityPlayerUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee6f0 and its atexit
// destructor 0x142b7c510.
SettingT<GameSettingCollection> fCombatAimMeleeHighPriorityPlayerUpdateTime("fCombatAimMeleeHighPriorityPlayerUpdateTime", 0.0f);

// @f4 0x1429ee760  shared/formulas/CombatAIFormulas_Settings.cpp:1120
// src: PC_PDB_2019 0x1429ee760: fCombatAimMeleeHighPriorityUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee760 and its atexit
// destructor 0x142b7c550.
SettingT<GameSettingCollection> fCombatAimMeleeHighPriorityUpdateTime("fCombatAimMeleeHighPriorityUpdateTime", 0.1f);

// @f4 0x1429ee7d0  shared/formulas/CombatAIFormulas_Settings.cpp:1119
// src: PC_PDB_2019 0x1429ee7d0: fCombatAimMeleeUpdateTime. One definition, two functions: its dynamic initializer 0x1429ee7d0 and its atexit
// destructor 0x142b7c590.
SettingT<GameSettingCollection> fCombatAimMeleeUpdateTime("fCombatAimMeleeUpdateTime", 0.25f);

// @f4 0x1429ee840  shared/formulas/CombatAIFormulas_Settings.cpp:1129
// src: PC_PDB_2019 0x1429ee840: fCombatAimProjectileAdjacentLocationDistance. One definition, two functions: its dynamic initializer 0x1429ee840 and its atexit
// destructor 0x142b7c5d0.
SettingT<GameSettingCollection> fCombatAimProjectileAdjacentLocationDistance("fCombatAimProjectileAdjacentLocationDistance", 384.0f);

// @f4 0x1429ee8b0  shared/formulas/CombatAIFormulas_Settings.cpp:1123
// src: PC_PDB_2019 0x1429ee8b0: fCombatAimProjectileBlockedPartialTime. One definition, two functions: its dynamic initializer 0x1429ee8b0 and its atexit
// destructor 0x142b7c610.
SettingT<GameSettingCollection> fCombatAimProjectileBlockedPartialTime("fCombatAimProjectileBlockedPartialTime", 0.75f);

// @f4 0x1429ee920  shared/formulas/CombatAIFormulas_Settings.cpp:1122
// src: PC_PDB_2019 0x1429ee920: fCombatAimProjectileBlockedTime. One definition, two functions: its dynamic initializer 0x1429ee920 and its atexit
// destructor 0x142b7c650.
SettingT<GameSettingCollection> fCombatAimProjectileBlockedTime("fCombatAimProjectileBlockedTime", 1.5f);

// @f4 0x1429ee990  shared/formulas/CombatAIFormulas_Settings.cpp:1135
// src: PC_PDB_2019 0x1429ee990: fCombatAimProjectileDestructibleExplosionMinDamage. One definition, two functions: its dynamic initializer 0x1429ee990 and its atexit
// destructor 0x142b7c690.
SettingT<GameSettingCollection> fCombatAimProjectileDestructibleExplosionMinDamage("fCombatAimProjectileDestructibleExplosionMinDamage", 30.0f);

// @f4 0x1429eea00  shared/formulas/CombatAIFormulas_Settings.cpp:1134
// src: PC_PDB_2019 0x1429eea00: fCombatAimProjectileDestructibleMaxDamage. One definition, two functions: its dynamic initializer 0x1429eea00 and its atexit
// destructor 0x142b7c6d0.
SettingT<GameSettingCollection> fCombatAimProjectileDestructibleMaxDamage("fCombatAimProjectileDestructibleMaxDamage", 500.0f);

// @f4 0x1429eea70  shared/formulas/CombatAIFormulas_Settings.cpp:1133
// src: PC_PDB_2019 0x1429eea70: fCombatAimProjectileDestructibleMinDistance. One definition, two functions: its dynamic initializer 0x1429eea70 and its atexit
// destructor 0x142b7c710.
SettingT<GameSettingCollection> fCombatAimProjectileDestructibleMinDistance("fCombatAimProjectileDestructibleMinDistance", 512.0f);

// @f4 0x1429eeae0  shared/formulas/CombatAIFormulas_Settings.cpp:1124
// src: PC_PDB_2019 0x1429eeae0: fCombatAimProjectileGroundMinRadius. One definition, two functions: its dynamic initializer 0x1429eeae0 and its atexit
// destructor 0x142b7c750.
SettingT<GameSettingCollection> fCombatAimProjectileGroundMinRadius("fCombatAimProjectileGroundMinRadius", 128.0f);

// @f4 0x1429eeb50  shared/formulas/CombatAIFormulas_Settings.cpp:1140
// src: PC_PDB_2019 0x1429eeb50: fCombatAimProjectileLOSCheckTime. One definition, two functions: its dynamic initializer 0x1429eeb50 and its atexit
// destructor 0x142b7c790.
SettingT<GameSettingCollection> fCombatAimProjectileLOSCheckTime("fCombatAimProjectileLOSCheckTime", 0.5f);

// @f4 0x1429eebc0  shared/formulas/CombatAIFormulas_Settings.cpp:1130
// src: PC_PDB_2019 0x1429eebc0: fCombatAimProjectileSuppressiveFireHitFraction. One definition, two functions: its dynamic initializer 0x1429eebc0 and its atexit
// destructor 0x142b7c7d0.
SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFireHitFraction("fCombatAimProjectileSuppressiveFireHitFraction", 0.5f);

// @f4 0x1429eec30  shared/formulas/CombatAIFormulas_Settings.cpp:1132
// src: PC_PDB_2019 0x1429eec30: fCombatAimProjectileSuppressiveFireLastVisibleHeightMult. One definition, two functions: its dynamic initializer 0x1429eec30 and its atexit
// destructor 0x142b7c810.
SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFireLastVisibleHeightMult("fCombatAimProjectileSuppressiveFireLastVisibleHeightMult", 0.5f);

// @f4 0x1429eeca0  shared/formulas/CombatAIFormulas_Settings.cpp:1131
// src: PC_PDB_2019 0x1429eeca0: fCombatAimProjectileSuppressiveFirePullbackDistance. One definition, two functions: its dynamic initializer 0x1429eeca0 and its atexit
// destructor 0x142b7c850.
SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFirePullbackDistance("fCombatAimProjectileSuppressiveFirePullbackDistance", 16.0f);

// @f4 0x1429eed10  shared/formulas/CombatAIFormulas_Settings.cpp:1137
// src: PC_PDB_2019 0x1429eed10: fCombatAimProjectileUpdateDistanceMax. One definition, two functions: its dynamic initializer 0x1429eed10 and its atexit
// destructor 0x142b7c890.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateDistanceMax("fCombatAimProjectileUpdateDistanceMax", 512.0f);

// @f4 0x1429eed80  shared/formulas/CombatAIFormulas_Settings.cpp:1136
// src: PC_PDB_2019 0x1429eed80: fCombatAimProjectileUpdateDistanceMin. One definition, two functions: its dynamic initializer 0x1429eed80 and its atexit
// destructor 0x142b7c8d0.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateDistanceMin("fCombatAimProjectileUpdateDistanceMin", 256.0f);

// @f4 0x1429eedf0  shared/formulas/CombatAIFormulas_Settings.cpp:1139
// src: PC_PDB_2019 0x1429eedf0: fCombatAimProjectileUpdateTimeMax. One definition, two functions: its dynamic initializer 0x1429eedf0 and its atexit
// destructor 0x142b7c910.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateTimeMax("fCombatAimProjectileUpdateTimeMax", 0.25f);

// @f4 0x1429eee60  shared/formulas/CombatAIFormulas_Settings.cpp:1138
// src: PC_PDB_2019 0x1429eee60: fCombatAimProjectileUpdateTimeMin. One definition, two functions: its dynamic initializer 0x1429eee60 and its atexit
// destructor 0x142b7c950.
SettingT<GameSettingCollection> fCombatAimProjectileUpdateTimeMin("fCombatAimProjectileUpdateTimeMin", 0.0f);

// @f4 0x1429eeed0  shared/formulas/CombatAIFormulas_Settings.cpp:1127
// src: PC_PDB_2019 0x1429eeed0: fCombatAimProjectileVarianceFeetMult. One definition, two functions: its dynamic initializer 0x1429eeed0 and its atexit
// destructor 0x142b7c990.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceFeetMult("fCombatAimProjectileVarianceFeetMult", 0.5f);

// @f4 0x1429eef40  shared/formulas/CombatAIFormulas_Settings.cpp:1125
// src: PC_PDB_2019 0x1429eef40: fCombatAimProjectileVarianceHeadMult. One definition, two functions: its dynamic initializer 0x1429eef40 and its atexit
// destructor 0x142b7c9d0.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceHeadMult("fCombatAimProjectileVarianceHeadMult", 0.33f);

// @f4 0x1429eefb0  shared/formulas/CombatAIFormulas_Settings.cpp:1128
// src: PC_PDB_2019 0x1429eefb0: fCombatAimProjectileVarianceLocationMult. One definition, two functions: its dynamic initializer 0x1429eefb0 and its atexit
// destructor 0x142b7ca10.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceLocationMult("fCombatAimProjectileVarianceLocationMult", 1.0f);

// @f4 0x1429ef020  shared/formulas/CombatAIFormulas_Settings.cpp:1126
// src: PC_PDB_2019 0x1429ef020: fCombatAimProjectileVarianceTorsoMult. One definition, two functions: its dynamic initializer 0x1429ef020 and its atexit
// destructor 0x142b7ca50.
SettingT<GameSettingCollection> fCombatAimProjectileVarianceTorsoMult("fCombatAimProjectileVarianceTorsoMult", 0.75f);

// @f4 0x1429ef090  shared/formulas/CombatAIFormulas_Settings.cpp:1118
// src: PC_PDB_2019 0x1429ef090: fCombatAimTrackTargetLastKnownThreshold. One definition, two functions: its dynamic initializer 0x1429ef090 and its atexit
// destructor 0x142b7ca90.
SettingT<GameSettingCollection> fCombatAimTrackTargetLastKnownThreshold("fCombatAimTrackTargetLastKnownThreshold", 1.0f);

// @f4 0x1429ef100  shared/formulas/CombatAIFormulas_Settings.cpp:1117
// src: PC_PDB_2019 0x1429ef100: fCombatAimTrackTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429ef100 and its atexit
// destructor 0x142b7cad0.
SettingT<GameSettingCollection> fCombatAimTrackTargetUpdateTime("fCombatAimTrackTargetUpdateTime", 0.33f);

// @f4 0x1429ef170  shared/formulas/CombatAIFormulas_Settings.cpp:1770
// src: PC_PDB_2019 0x1429ef170: fCombatAlternateTargetAttackTime. One definition, two functions: its dynamic initializer 0x1429ef170 and its atexit
// destructor 0x142b7cb10.
SettingT<GameSettingCollection> fCombatAlternateTargetAttackTime("fCombatAlternateTargetAttackTime", 3.0f);

// @f4 0x1429ef1e0  shared/formulas/CombatAIFormulas_Settings.cpp:1771
// src: PC_PDB_2019 0x1429ef1e0: fCombatAlternateTargetAttractionMaximumRange. One definition, two functions: its dynamic initializer 0x1429ef1e0 and its atexit
// destructor 0x142b7cb50.
SettingT<GameSettingCollection> fCombatAlternateTargetAttractionMaximumRange("fCombatAlternateTargetAttractionMaximumRange", 2048.0f);

// @f4 0x1429ef250  shared/formulas/CombatAIFormulas_Settings.cpp:1766
// src: PC_PDB_2019 0x1429ef250: fCombatAlternateTargetCheckBlockedTime. One definition, two functions: its dynamic initializer 0x1429ef250 and its atexit
// destructor 0x142b7cb90.
SettingT<GameSettingCollection> fCombatAlternateTargetCheckBlockedTime("fCombatAlternateTargetCheckBlockedTime", 0.5f);

// @f4 0x1429ef2c0  shared/formulas/CombatAIFormulas_Settings.cpp:1769
// src: PC_PDB_2019 0x1429ef2c0: fCombatAlternateTargetDPSMult. One definition, two functions: its dynamic initializer 0x1429ef2c0 and its atexit
// destructor 0x142b7cbd0.
SettingT<GameSettingCollection> fCombatAlternateTargetDPSMult("fCombatAlternateTargetDPSMult", 1.0f);

// @f4 0x1429ef330  shared/formulas/CombatAIFormulas_Settings.cpp:1765
// src: PC_PDB_2019 0x1429ef330: fCombatAlternateTargetMinimumRange. One definition, two functions: its dynamic initializer 0x1429ef330 and its atexit
// destructor 0x142b7cc10.
SettingT<GameSettingCollection> fCombatAlternateTargetMinimumRange("fCombatAlternateTargetMinimumRange", 512.0f);

// @f4 0x1429ef3a0  shared/formulas/CombatAIFormulas_Settings.cpp:1768
// src: PC_PDB_2019 0x1429ef3a0: fCombatAlternateTargetSearchBoundDistance. One definition, two functions: its dynamic initializer 0x1429ef3a0 and its atexit
// destructor 0x142b7cc50.
SettingT<GameSettingCollection> fCombatAlternateTargetSearchBoundDistance("fCombatAlternateTargetSearchBoundDistance", 256.0f);

// @f4 0x1429ef410  shared/formulas/CombatAIFormulas_Settings.cpp:1767
// src: PC_PDB_2019 0x1429ef410: fCombatAlternateTargetSearchDistance. One definition, two functions: its dynamic initializer 0x1429ef410 and its atexit
// destructor 0x142b7cc90.
SettingT<GameSettingCollection> fCombatAlternateTargetSearchDistance("fCombatAlternateTargetSearchDistance", 512.0f);

// @f4 0x1429ef480  shared/formulas/CombatAIFormulas_Settings.cpp:1764
// src: PC_PDB_2019 0x1429ef480: fCombatAlternateTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429ef480 and its atexit
// destructor 0x142b7ccd0.
SettingT<GameSettingCollection> fCombatAlternateTargetUpdateTime("fCombatAlternateTargetUpdateTime", 1.0f);

// @f4 0x1429ef4f0  shared/formulas/CombatAIFormulas_Settings.cpp:1578
// src: PC_PDB_2019 0x1429ef4f0: fCombatAnimationDirectionTweenSpeed. One definition, two functions: its dynamic initializer 0x1429ef4f0 and its atexit
// destructor 0x142b7cd10.
SettingT<GameSettingCollection> fCombatAnimationDirectionTweenSpeed("fCombatAnimationDirectionTweenSpeed", 180.0f);

// @f4 0x1429ef560  shared/formulas/CombatAIFormulas_Settings.cpp:69
// src: PC_PDB_2019 0x1429ef560: fCombatAnticipateAttackReachMult. One definition, two functions: its dynamic initializer 0x1429ef560 and its atexit
// destructor 0x142b7cd50.
SettingT<GameSettingCollection> fCombatAnticipateAttackReachMult("fCombatAnticipateAttackReachMult", 1.5f);

// @f4 0x1429ef5d0  shared/formulas/CombatAIFormulas_Settings.cpp:68
// src: PC_PDB_2019 0x1429ef5d0: fCombatAnticipateAttackStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429ef5d0 and its atexit
// destructor 0x142b7cd90.
SettingT<GameSettingCollection> fCombatAnticipateAttackStrikeAngleMult("fCombatAnticipateAttackStrikeAngleMult", 1.25f);

// @f4 0x1429ef640  shared/formulas/CombatAIFormulas_Settings.cpp:24
// src: PC_PDB_2019 0x1429ef640: fCombatAnticipateTime. One definition, two functions: its dynamic initializer 0x1429ef640 and its atexit
// destructor 0x142b7cdd0.
SettingT<GameSettingCollection> fCombatAnticipateTime("fCombatAnticipateTime", 0.5f);

// @f4 0x1429ef6b0  shared/formulas/CombatAIFormulas_Settings.cpp:54
// src: PC_PDB_2019 0x1429ef6b0: fCombatAnticipatedLocationCheckDistance. One definition, two functions: its dynamic initializer 0x1429ef6b0 and its atexit
// destructor 0x142b7ce10.
SettingT<GameSettingCollection> fCombatAnticipatedLocationCheckDistance("fCombatAnticipatedLocationCheckDistance", 32.0f);

// @f4 0x1429ef720  shared/formulas/CombatAIFormulas_Settings.cpp:53
// src: PC_PDB_2019 0x1429ef720: fCombatAnticipatedLocationMinTime. One definition, two functions: its dynamic initializer 0x1429ef720 and its atexit
// destructor 0x142b7ce50.
SettingT<GameSettingCollection> fCombatAnticipatedLocationMinTime("fCombatAnticipatedLocationMinTime", 0.0167f);

// @f4 0x1429ef790  shared/formulas/CombatAIFormulas_Settings.cpp:1551
// src: PC_PDB_2019 0x1429ef790: fCombatApproachTargetSlowdownDecelerationMult. One definition, two functions: its dynamic initializer 0x1429ef790 and its atexit
// destructor 0x142b7ce90.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownDecelerationMult("fCombatApproachTargetSlowdownDecelerationMult", 10.0f);

// @f4 0x1429ef800  shared/formulas/CombatAIFormulas_Settings.cpp:1547
// src: PC_PDB_2019 0x1429ef800: fCombatApproachTargetSlowdownDistance. One definition, two functions: its dynamic initializer 0x1429ef800 and its atexit
// destructor 0x142b7ced0.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownDistance("fCombatApproachTargetSlowdownDistance", 96.0f);

// @f4 0x1429ef870  shared/formulas/CombatAIFormulas_Settings.cpp:1549
// src: PC_PDB_2019 0x1429ef870: fCombatApproachTargetSlowdownUpdateTime. One definition, two functions: its dynamic initializer 0x1429ef870 and its atexit
// destructor 0x142b7cf10.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownUpdateTime("fCombatApproachTargetSlowdownUpdateTime", 0.05f);

// @f4 0x1429ef8e0  shared/formulas/CombatAIFormulas_Settings.cpp:1550
// src: PC_PDB_2019 0x1429ef8e0: fCombatApproachTargetSlowdownVelocityAngle. One definition, two functions: its dynamic initializer 0x1429ef8e0 and its atexit
// destructor 0x142b7cf50.
SettingT<GameSettingCollection> fCombatApproachTargetSlowdownVelocityAngle("fCombatApproachTargetSlowdownVelocityAngle", 45.0f);

// @f4 0x1429ef950  shared/formulas/CombatAIFormulas_Settings.cpp:1546
// src: PC_PDB_2019 0x1429ef950: fCombatApproachTargetSprintBufferDistance. One definition, two functions: its dynamic initializer 0x1429ef950 and its atexit
// destructor 0x142b7cf90.
SettingT<GameSettingCollection> fCombatApproachTargetSprintBufferDistance("fCombatApproachTargetSprintBufferDistance", 128.0f);

// @f4 0x1429ef9c0  shared/formulas/CombatAIFormulas_Settings.cpp:1545
// src: PC_PDB_2019 0x1429ef9c0: fCombatApproachTargetSprintStopMovingRange. One definition, two functions: its dynamic initializer 0x1429ef9c0 and its atexit
// destructor 0x142b7cfd0.
SettingT<GameSettingCollection> fCombatApproachTargetSprintStopMovingRange("fCombatApproachTargetSprintStopMovingRange", 0.0f);

// @f4 0x1429efa30  shared/formulas/CombatAIFormulas_Settings.cpp:1544
// src: PC_PDB_2019 0x1429efa30: fCombatApproachTargetSprintStopRange. One definition, two functions: its dynamic initializer 0x1429efa30 and its atexit
// destructor 0x142b7d010.
SettingT<GameSettingCollection> fCombatApproachTargetSprintStopRange("fCombatApproachTargetSprintStopRange", 768.0f);

// @f4 0x1429efaa0  shared/formulas/CombatAIFormulas_Settings.cpp:1548
// src: PC_PDB_2019 0x1429efaa0: fCombatApproachTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429efaa0 and its atexit
// destructor 0x142b7d050.
SettingT<GameSettingCollection> fCombatApproachTargetUpdateTime("fCombatApproachTargetUpdateTime", 0.25f);

// @f4 0x1429efb10  shared/formulas/CombatAIFormulas_Settings.cpp:1658
// src: PC_PDB_2019 0x1429efb10: fCombatAreaHoldPositionAttackRangeBufferDistance. One definition, two functions: its dynamic initializer 0x1429efb10 and its atexit
// destructor 0x142b7d090.
SettingT<GameSettingCollection> fCombatAreaHoldPositionAttackRangeBufferDistance("fCombatAreaHoldPositionAttackRangeBufferDistance", 128.0f);

// @f4 0x1429efb80  shared/formulas/CombatAIFormulas_Settings.cpp:1657
// src: PC_PDB_2019 0x1429efb80: fCombatAreaHoldPositionMinimumHeight. One definition, two functions: its dynamic initializer 0x1429efb80 and its atexit
// destructor 0x142b7d0d0.
SettingT<GameSettingCollection> fCombatAreaHoldPositionMinimumHeight("fCombatAreaHoldPositionMinimumHeight", 128.0f);

// @f4 0x1429efbf0  shared/formulas/CombatAIFormulas_Settings.cpp:1656
// src: PC_PDB_2019 0x1429efbf0: fCombatAreaHoldPositionMinimumRadius. One definition, two functions: its dynamic initializer 0x1429efbf0 and its atexit
// destructor 0x142b7d110.
SettingT<GameSettingCollection> fCombatAreaHoldPositionMinimumRadius("fCombatAreaHoldPositionMinimumRadius", 256.0f);

// @f4 0x1429efc60  shared/formulas/CombatAIFormulas_Settings.cpp:1655
// src: PC_PDB_2019 0x1429efc60: fCombatAreaHoldPositionUpdateTime. One definition, two functions: its dynamic initializer 0x1429efc60 and its atexit
// destructor 0x142b7d150.
SettingT<GameSettingCollection> fCombatAreaHoldPositionUpdateTime("fCombatAreaHoldPositionUpdateTime", 0.5f);

// @f4 0x1429efcd0  shared/formulas/CombatAIFormulas_Settings.cpp:1665
// src: PC_PDB_2019 0x1429efcd0: fCombatAreaHoldPreferredPositionInvalidateAttackRangeMax. One definition, two functions: its dynamic initializer 0x1429efcd0 and its atexit
// destructor 0x142b7d190.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateAttackRangeMax("fCombatAreaHoldPreferredPositionInvalidateAttackRangeMax", 30.0f);

// @f4 0x1429efd40  shared/formulas/CombatAIFormulas_Settings.cpp:1664
// src: PC_PDB_2019 0x1429efd40: fCombatAreaHoldPreferredPositionInvalidateAttackRangeMin. One definition, two functions: its dynamic initializer 0x1429efd40 and its atexit
// destructor 0x142b7d1d0.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateAttackRangeMin("fCombatAreaHoldPreferredPositionInvalidateAttackRangeMin", 5.0f);

// @f4 0x1429efdb0  shared/formulas/CombatAIFormulas_Settings.cpp:1667
// src: PC_PDB_2019 0x1429efdb0: fCombatAreaHoldPreferredPositionInvalidateBufferTime. One definition, two functions: its dynamic initializer 0x1429efdb0 and its atexit
// destructor 0x142b7d210.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateBufferTime("fCombatAreaHoldPreferredPositionInvalidateBufferTime", 3.0f);

// @f4 0x1429efe20  shared/formulas/CombatAIFormulas_Settings.cpp:1659
// src: PC_PDB_2019 0x1429efe20: fCombatAreaHoldPreferredPositionInvalidateHealthPercent. One definition, two functions: its dynamic initializer 0x1429efe20 and its atexit
// destructor 0x142b7d250.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateHealthPercent("fCombatAreaHoldPreferredPositionInvalidateHealthPercent", 0.75f);

// @f4 0x1429efe90  shared/formulas/CombatAIFormulas_Settings.cpp:1660
// src: PC_PDB_2019 0x1429efe90: fCombatAreaHoldPreferredPositionInvalidateHealthPercentTime. One definition, two functions: its dynamic initializer 0x1429efe90 and its atexit
// destructor 0x142b7d290.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateHealthPercentTime("fCombatAreaHoldPreferredPositionInvalidateHealthPercentTime", 5.0f);

// @f4 0x1429eff00  shared/formulas/CombatAIFormulas_Settings.cpp:1662
// src: PC_PDB_2019 0x1429eff00: fCombatAreaHoldPreferredPositionInvalidateSuspectedThreshold. One definition, two functions: its dynamic initializer 0x1429eff00 and its atexit
// destructor 0x142b7d2d0.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateSuspectedThreshold("fCombatAreaHoldPreferredPositionInvalidateSuspectedThreshold", 15.0f);

// @f4 0x1429eff70  shared/formulas/CombatAIFormulas_Settings.cpp:1663
// src: PC_PDB_2019 0x1429eff70: fCombatAreaHoldPreferredPositionInvalidateSuspectedTime. One definition, two functions: its dynamic initializer 0x1429eff70 and its atexit
// destructor 0x142b7d310.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateSuspectedTime("fCombatAreaHoldPreferredPositionInvalidateSuspectedTime", 60.0f);

// @f4 0x1429effe0  shared/formulas/CombatAIFormulas_Settings.cpp:1666
// src: PC_PDB_2019 0x1429effe0: fCombatAreaHoldPreferredPositionInvalidateTime. One definition, two functions: its dynamic initializer 0x1429effe0 and its atexit
// destructor 0x142b7d350.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateTime("fCombatAreaHoldPreferredPositionInvalidateTime", 120.0f);

// @f4 0x1429f0050  shared/formulas/CombatAIFormulas_Settings.cpp:1661
// src: PC_PDB_2019 0x1429f0050: fCombatAreaHoldPreferredPositionInvalidateUnobstructedTime. One definition, two functions: its dynamic initializer 0x1429f0050 and its atexit
// destructor 0x142b7d390.
SettingT<GameSettingCollection> fCombatAreaHoldPreferredPositionInvalidateUnobstructedTime("fCombatAreaHoldPreferredPositionInvalidateUnobstructedTime", 15.0f);

// @f4 0x1429f00c0  shared/formulas/CombatAIFormulas_Settings.cpp:1649
// src: PC_PDB_2019 0x1429f00c0: fCombatAreaStandardAttackedBufferDistance. One definition, two functions: its dynamic initializer 0x1429f00c0 and its atexit
// destructor 0x142b7d3d0.
SettingT<GameSettingCollection> fCombatAreaStandardAttackedBufferDistance("fCombatAreaStandardAttackedBufferDistance", 2048.0f);

// @f4 0x1429f0130  shared/formulas/CombatAIFormulas_Settings.cpp:1652
// src: PC_PDB_2019 0x1429f0130: fCombatAreaStandardAttackedTime. One definition, two functions: its dynamic initializer 0x1429f0130 and its atexit
// destructor 0x142b7d410.
SettingT<GameSettingCollection> fCombatAreaStandardAttackedTime("fCombatAreaStandardAttackedTime", 30.0f);

// @f4 0x1429f01a0  shared/formulas/CombatAIFormulas_Settings.cpp:1651
// src: PC_PDB_2019 0x1429f01a0: fCombatAreaStandardAttackedUpdateTime. One definition, two functions: its dynamic initializer 0x1429f01a0 and its atexit
// destructor 0x142b7d450.
SettingT<GameSettingCollection> fCombatAreaStandardAttackedUpdateTime("fCombatAreaStandardAttackedUpdateTime", 1.0f);

// @f4 0x1429f0210  shared/formulas/CombatAIFormulas_Settings.cpp:1648
// src: PC_PDB_2019 0x1429f0210: fCombatAreaStandardBufferDistance. One definition, two functions: its dynamic initializer 0x1429f0210 and its atexit
// destructor 0x142b7d490.
SettingT<GameSettingCollection> fCombatAreaStandardBufferDistance("fCombatAreaStandardBufferDistance", 512.0f);

// @f4 0x1429f0280  shared/formulas/CombatAIFormulas_Settings.cpp:1654
// src: PC_PDB_2019 0x1429f0280: fCombatAreaStandardCheckViewConeDistanceMax. One definition, two functions: its dynamic initializer 0x1429f0280 and its atexit
// destructor 0x142b7d4d0.
SettingT<GameSettingCollection> fCombatAreaStandardCheckViewConeDistanceMax("fCombatAreaStandardCheckViewConeDistanceMax", 4096.0f);

// @f4 0x1429f02f0  shared/formulas/CombatAIFormulas_Settings.cpp:1653
// src: PC_PDB_2019 0x1429f02f0: fCombatAreaStandardCheckViewConeDistanceMin. One definition, two functions: its dynamic initializer 0x1429f02f0 and its atexit
// destructor 0x142b7d510.
SettingT<GameSettingCollection> fCombatAreaStandardCheckViewConeDistanceMin("fCombatAreaStandardCheckViewConeDistanceMin", 1024.0f);

// @f4 0x1429f0360  shared/formulas/CombatAIFormulas_Settings.cpp:1650
// src: PC_PDB_2019 0x1429f0360: fCombatAreaStandardFlyingRadiusMult. One definition, two functions: its dynamic initializer 0x1429f0360 and its atexit
// destructor 0x142b7d550.
SettingT<GameSettingCollection> fCombatAreaStandardFlyingRadiusMult("fCombatAreaStandardFlyingRadiusMult", 2.0f);

// @f4 0x1429f03d0  shared/formulas/CombatAIFormulas_Settings.cpp:1647
// src: PC_PDB_2019 0x1429f03d0: fCombatAreaStandardMinimumRadius. One definition, two functions: its dynamic initializer 0x1429f03d0 and its atexit
// destructor 0x142b7d590.
SettingT<GameSettingCollection> fCombatAreaStandardMinimumRadius("fCombatAreaStandardMinimumRadius", 4096.0f);

// @f4 0x1429f0440  shared/formulas/CombatAIFormulas_Settings.cpp:1646
// src: PC_PDB_2019 0x1429f0440: fCombatAreaStandardUpdateTime. One definition, two functions: its dynamic initializer 0x1429f0440 and its atexit
// destructor 0x142b7d5d0.
SettingT<GameSettingCollection> fCombatAreaStandardUpdateTime("fCombatAreaStandardUpdateTime", 0.5f);

// @f4 0x1429f04b0  shared/formulas/CombatAIFormulas_Settings.cpp:122
// src: PC_PDB_2019 0x1429f04b0: fCombatAttackAllowedOverrunDistance. One definition, two functions: its dynamic initializer 0x1429f04b0 and its atexit
// destructor 0x142b7d610.
SettingT<GameSettingCollection> fCombatAttackAllowedOverrunDistance("fCombatAttackAllowedOverrunDistance", 128.0f);

// @f4 0x1429f0520  shared/formulas/CombatAIFormulas_Settings.cpp:137
// src: PC_PDB_2019 0x1429f0520: fCombatAttackAnimationDrivenDelayTime. One definition, two functions: its dynamic initializer 0x1429f0520 and its atexit
// destructor 0x142b7d650.
SettingT<GameSettingCollection> fCombatAttackAnimationDrivenDelayTime("fCombatAttackAnimationDrivenDelayTime", 1.5f);

// @f4 0x1429f0590  shared/formulas/CombatAIFormulas_Settings.cpp:121
// src: PC_PDB_2019 0x1429f0590: fCombatAttackAnticipatedDistanceMin. One definition, two functions: its dynamic initializer 0x1429f0590 and its atexit
// destructor 0x142b7d690.
SettingT<GameSettingCollection> fCombatAttackAnticipatedDistanceMin("fCombatAttackAnticipatedDistanceMin", -64.0f);

// @f4 0x1429f0600  shared/formulas/CombatAIFormulas_Settings.cpp:132
// src: PC_PDB_2019 0x1429f0600: fCombatAttackChanceBlockingMultMax. One definition, two functions: its dynamic initializer 0x1429f0600 and its atexit
// destructor 0x142b7d6d0.
SettingT<GameSettingCollection> fCombatAttackChanceBlockingMultMax("fCombatAttackChanceBlockingMultMax", 0.67f);

// @f4 0x1429f0670  shared/formulas/CombatAIFormulas_Settings.cpp:131
// src: PC_PDB_2019 0x1429f0670: fCombatAttackChanceBlockingMultMin. One definition, two functions: its dynamic initializer 0x1429f0670 and its atexit
// destructor 0x142b7d710.
SettingT<GameSettingCollection> fCombatAttackChanceBlockingMultMin("fCombatAttackChanceBlockingMultMin", 0.2f);

// @f4 0x1429f06e0  shared/formulas/CombatAIFormulas_Settings.cpp:133
// src: PC_PDB_2019 0x1429f06e0: fCombatAttackChanceBlockingSwingMult. One definition, two functions: its dynamic initializer 0x1429f06e0 and its atexit
// destructor 0x142b7d750.
SettingT<GameSettingCollection> fCombatAttackChanceBlockingSwingMult("fCombatAttackChanceBlockingSwingMult", 0.0f);

// @f4 0x1429f0750  shared/formulas/CombatAIFormulas_Settings.cpp:135
// src: PC_PDB_2019 0x1429f0750: fCombatAttackChanceCrippledMultipleMult. One definition, two functions: its dynamic initializer 0x1429f0750 and its atexit
// destructor 0x142b7d790.
SettingT<GameSettingCollection> fCombatAttackChanceCrippledMultipleMult("fCombatAttackChanceCrippledMultipleMult", 0.125f);

// @f4 0x1429f07c0  shared/formulas/CombatAIFormulas_Settings.cpp:134
// src: PC_PDB_2019 0x1429f07c0: fCombatAttackChanceCrippledSingleMult. One definition, two functions: its dynamic initializer 0x1429f07c0 and its atexit
// destructor 0x142b7d7d0.
SettingT<GameSettingCollection> fCombatAttackChanceCrippledSingleMult("fCombatAttackChanceCrippledSingleMult", 0.25f);

// @f4 0x1429f0830  shared/formulas/CombatAIFormulas_Settings.cpp:119
// src: PC_PDB_2019 0x1429f0830: fCombatAttackChanceLastAttackBonus. One definition, two functions: its dynamic initializer 0x1429f0830 and its atexit
// destructor 0x142b7d810.
SettingT<GameSettingCollection> fCombatAttackChanceLastAttackBonus("fCombatAttackChanceLastAttackBonus", 1.5f);

// @f4 0x1429f08a0  shared/formulas/CombatAIFormulas_Settings.cpp:120
// src: PC_PDB_2019 0x1429f08a0: fCombatAttackChanceLastAttackBonusTime. One definition, two functions: its dynamic initializer 0x1429f08a0 and its atexit
// destructor 0x142b7d850.
SettingT<GameSettingCollection> fCombatAttackChanceLastAttackBonusTime("fCombatAttackChanceLastAttackBonusTime", 5.0f);

// @f4 0x1429f0910  shared/formulas/CombatAIFormulas_Settings.cpp:113
// src: PC_PDB_2019 0x1429f0910: fCombatAttackChanceMax. One definition, two functions: its dynamic initializer 0x1429f0910 and its atexit
// destructor 0x142b7d890.
SettingT<GameSettingCollection> fCombatAttackChanceMax("fCombatAttackChanceMax", 1.0f);

// @f4 0x1429f0980  shared/formulas/CombatAIFormulas_Settings.cpp:112
// src: PC_PDB_2019 0x1429f0980: fCombatAttackChanceMin. One definition, two functions: its dynamic initializer 0x1429f0980 and its atexit
// destructor 0x142b7d8d0.
SettingT<GameSettingCollection> fCombatAttackChanceMin("fCombatAttackChanceMin", 0.025f);

// @f4 0x1429f09f0  shared/formulas/CombatAIFormulas_Settings.cpp:123
// src: PC_PDB_2019 0x1429f09f0: fCombatAttackCheckTargetRangeDistance. One definition, two functions: its dynamic initializer 0x1429f09f0 and its atexit
// destructor 0x142b7d910.
SettingT<GameSettingCollection> fCombatAttackCheckTargetRangeDistance("fCombatAttackCheckTargetRangeDistance", 512.0f);

// @f4 0x1429f0a60  shared/formulas/CombatAIFormulas_Settings.cpp:125
// src: PC_PDB_2019 0x1429f0a60: fCombatAttackDirectionalStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429f0a60 and its atexit
// destructor 0x142b7d950.
SettingT<GameSettingCollection> fCombatAttackDirectionalStrikeAngleMult("fCombatAttackDirectionalStrikeAngleMult", 0.75f);

// @f4 0x1429f0ad0  shared/formulas/CombatAIFormulas_Settings.cpp:127
// src: PC_PDB_2019 0x1429f0ad0: fCombatAttackMovingAttackDistance. One definition, two functions: its dynamic initializer 0x1429f0ad0 and its atexit
// destructor 0x142b7d990.
SettingT<GameSettingCollection> fCombatAttackMovingAttackDistance("fCombatAttackMovingAttackDistance", 32.0f);

// @f4 0x1429f0b40  shared/formulas/CombatAIFormulas_Settings.cpp:128
// src: PC_PDB_2019 0x1429f0b40: fCombatAttackMovingAttackReachMult. One definition, two functions: its dynamic initializer 0x1429f0b40 and its atexit
// destructor 0x142b7d9d0.
SettingT<GameSettingCollection> fCombatAttackMovingAttackReachMult("fCombatAttackMovingAttackReachMult", 0.9f);

// @f4 0x1429f0bb0  shared/formulas/CombatAIFormulas_Settings.cpp:126
// src: PC_PDB_2019 0x1429f0bb0: fCombatAttackMovingStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429f0bb0 and its atexit
// destructor 0x142b7da10.
SettingT<GameSettingCollection> fCombatAttackMovingStrikeAngleMult("fCombatAttackMovingStrikeAngleMult", 1.5f);

// @f4 0x1429f0c20  shared/formulas/CombatAIFormulas_Settings.cpp:130
// src: PC_PDB_2019 0x1429f0c20: fCombatAttackPlayerAnticipateMult. One definition, two functions: its dynamic initializer 0x1429f0c20 and its atexit
// destructor 0x142b7da50.
SettingT<GameSettingCollection> fCombatAttackPlayerAnticipateMult("fCombatAttackPlayerAnticipateMult", 0.5f);

// @f4 0x1429f0c90  shared/formulas/CombatAIFormulas_Settings.cpp:129
// src: PC_PDB_2019 0x1429f0c90: fCombatAttackStationaryAttackDistance. One definition, two functions: its dynamic initializer 0x1429f0c90 and its atexit
// destructor 0x142b7da90.
SettingT<GameSettingCollection> fCombatAttackStationaryAttackDistance("fCombatAttackStationaryAttackDistance", 5.0f);

// @f4 0x1429f0d00  shared/formulas/CombatAIFormulas_Settings.cpp:124
// src: PC_PDB_2019 0x1429f0d00: fCombatAttackStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429f0d00 and its atexit
// destructor 0x142b7dad0.
SettingT<GameSettingCollection> fCombatAttackStrikeAngleMult("fCombatAttackStrikeAngleMult", 0.67f);

// @f4 0x1429f0d70  shared/formulas/CombatAIFormulas_Settings.cpp:136
// src: PC_PDB_2019 0x1429f0d70: fCombatAttackWhenIncapacitatedTimeLimit. One definition, two functions: its dynamic initializer 0x1429f0d70 and its atexit
// destructor 0x142b7db10.
SettingT<GameSettingCollection> fCombatAttackWhenIncapacitatedTimeLimit("fCombatAttackWhenIncapacitatedTimeLimit", 1.0f);

// @f4 0x1429f0de0  shared/formulas/CombatAIFormulas_Settings.cpp:1258
// src: PC_PDB_2019 0x1429f0de0: fCombatAvoidThreatAccelerationMult. One definition, two functions: its dynamic initializer 0x1429f0de0 and its atexit
// destructor 0x142b7db50.
SettingT<GameSettingCollection> fCombatAvoidThreatAccelerationMult("fCombatAvoidThreatAccelerationMult", 5.0f);

// @f4 0x1429f0e50  shared/formulas/CombatAIFormulas_Settings.cpp:1265
// src: PC_PDB_2019 0x1429f0e50: fCombatAvoidThreatCalculateThreatScoreTime. One definition, two functions: its dynamic initializer 0x1429f0e50 and its atexit
// destructor 0x142b7db90.
SettingT<GameSettingCollection> fCombatAvoidThreatCalculateThreatScoreTime("fCombatAvoidThreatCalculateThreatScoreTime", 2.0f);

// @f4 0x1429f0ec0  shared/formulas/CombatAIFormulas_Settings.cpp:1257
// src: PC_PDB_2019 0x1429f0ec0: fCombatAvoidThreatChanceMax. One definition, two functions: its dynamic initializer 0x1429f0ec0 and its atexit
// destructor 0x142b7dbd0.
SettingT<GameSettingCollection> fCombatAvoidThreatChanceMax("fCombatAvoidThreatChanceMax", 1.0f);

// @f4 0x1429f0f30  shared/formulas/CombatAIFormulas_Settings.cpp:1256
// src: PC_PDB_2019 0x1429f0f30: fCombatAvoidThreatChanceMin. One definition, two functions: its dynamic initializer 0x1429f0f30 and its atexit
// destructor 0x142b7dc10.
SettingT<GameSettingCollection> fCombatAvoidThreatChanceMin("fCombatAvoidThreatChanceMin", 0.0f);

// @f4 0x1429f0fa0  shared/formulas/CombatAIFormulas_Settings.cpp:1266
// src: PC_PDB_2019 0x1429f0fa0: fCombatAvoidThreatCheckThreatInitialTime. One definition, two functions: its dynamic initializer 0x1429f0fa0 and its atexit
// destructor 0x142b7dc50.
SettingT<GameSettingCollection> fCombatAvoidThreatCheckThreatInitialTime("fCombatAvoidThreatCheckThreatInitialTime", 1.0f);

// @f4 0x1429f1010  shared/formulas/CombatAIFormulas_Settings.cpp:1267
// src: PC_PDB_2019 0x1429f1010: fCombatAvoidThreatCheckThreatTime. One definition, two functions: its dynamic initializer 0x1429f1010 and its atexit
// destructor 0x142b7dc90.
SettingT<GameSettingCollection> fCombatAvoidThreatCheckThreatTime("fCombatAvoidThreatCheckThreatTime", 0.25f);

// @f4 0x1429f1080  shared/formulas/CombatAIFormulas_Settings.cpp:1276
// src: PC_PDB_2019 0x1429f1080: fCombatAvoidThreatCoverHideWaitTime. One definition, two functions: its dynamic initializer 0x1429f1080 and its atexit
// destructor 0x142b7dcd0.
SettingT<GameSettingCollection> fCombatAvoidThreatCoverHideWaitTime("fCombatAvoidThreatCoverHideWaitTime", 2.0f);

// @f4 0x1429f10f0  shared/formulas/CombatAIFormulas_Settings.cpp:1275
// src: PC_PDB_2019 0x1429f10f0: fCombatAvoidThreatCoverWaitTime. One definition, two functions: its dynamic initializer 0x1429f10f0 and its atexit
// destructor 0x142b7dd10.
SettingT<GameSettingCollection> fCombatAvoidThreatCoverWaitTime("fCombatAvoidThreatCoverWaitTime", 1.0f);

// @f4 0x1429f1160  shared/formulas/CombatAIFormulas_Settings.cpp:1259
// src: PC_PDB_2019 0x1429f1160: fCombatAvoidThreatDecelerationMult. One definition, two functions: its dynamic initializer 0x1429f1160 and its atexit
// destructor 0x142b7dd50.
SettingT<GameSettingCollection> fCombatAvoidThreatDecelerationMult("fCombatAvoidThreatDecelerationMult", 5.0f);

// @f4 0x1429f11d0  shared/formulas/CombatAIFormulas_Settings.cpp:1274
// src: PC_PDB_2019 0x1429f11d0: fCombatAvoidThreatGlanceTime. One definition, two functions: its dynamic initializer 0x1429f11d0 and its atexit
// destructor 0x142b7dd90.
SettingT<GameSettingCollection> fCombatAvoidThreatGlanceTime("fCombatAvoidThreatGlanceTime", 0.5f);

// @f4 0x1429f1240  shared/formulas/CombatAIFormulas_Settings.cpp:1262
// src: PC_PDB_2019 0x1429f1240: fCombatAvoidThreatPathingAnticipateTime. One definition, two functions: its dynamic initializer 0x1429f1240 and its atexit
// destructor 0x142b7ddd0.
SettingT<GameSettingCollection> fCombatAvoidThreatPathingAnticipateTime("fCombatAvoidThreatPathingAnticipateTime", 2.5f);

// @f4 0x1429f12b0  shared/formulas/CombatAIFormulas_Settings.cpp:1261
// src: PC_PDB_2019 0x1429f12b0: fCombatAvoidThreatPathingTargetDistance. One definition, two functions: its dynamic initializer 0x1429f12b0 and its atexit
// destructor 0x142b7de10.
SettingT<GameSettingCollection> fCombatAvoidThreatPathingTargetDistance("fCombatAvoidThreatPathingTargetDistance", 256.0f);

// @f4 0x1429f1320  shared/formulas/CombatAIFormulas_Settings.cpp:1269
// src: PC_PDB_2019 0x1429f1320: fCombatAvoidThreatSearchDistance. One definition, two functions: its dynamic initializer 0x1429f1320 and its atexit
// destructor 0x142b7de50.
SettingT<GameSettingCollection> fCombatAvoidThreatSearchDistance("fCombatAvoidThreatSearchDistance", 1536.0f);

// @f4 0x1429f1390  shared/formulas/CombatAIFormulas_Settings.cpp:1273
// src: PC_PDB_2019 0x1429f1390: fCombatAvoidThreatSprintChance. One definition, two functions: its dynamic initializer 0x1429f1390 and its atexit
// destructor 0x142b7de90.
SettingT<GameSettingCollection> fCombatAvoidThreatSprintChance("fCombatAvoidThreatSprintChance", 0.75f);

// @f4 0x1429f1400  shared/formulas/CombatAIFormulas_Settings.cpp:1272
// src: PC_PDB_2019 0x1429f1400: fCombatAvoidThreatSprintHealthPercentage. One definition, two functions: its dynamic initializer 0x1429f1400 and its atexit
// destructor 0x142b7ded0.
SettingT<GameSettingCollection> fCombatAvoidThreatSprintHealthPercentage("fCombatAvoidThreatSprintHealthPercentage", 1.0f);

// @f4 0x1429f1470  shared/formulas/CombatAIFormulas_Settings.cpp:1270
// src: PC_PDB_2019 0x1429f1470: fCombatAvoidThreatSprintMinDistance. One definition, two functions: its dynamic initializer 0x1429f1470 and its atexit
// destructor 0x142b7df10.
SettingT<GameSettingCollection> fCombatAvoidThreatSprintMinDistance("fCombatAvoidThreatSprintMinDistance", 384.0f);

// @f4 0x1429f14e0  shared/formulas/CombatAIFormulas_Settings.cpp:1271
// src: PC_PDB_2019 0x1429f14e0: fCombatAvoidThreatSprintStopDistance. One definition, two functions: its dynamic initializer 0x1429f14e0 and its atexit
// destructor 0x142b7df50.
SettingT<GameSettingCollection> fCombatAvoidThreatSprintStopDistance("fCombatAvoidThreatSprintStopDistance", 256.0f);

// @f4 0x1429f1550  shared/formulas/CombatAIFormulas_Settings.cpp:1264
// src: PC_PDB_2019 0x1429f1550: fCombatAvoidThreatStraightPathBufferDistance. One definition, two functions: its dynamic initializer 0x1429f1550 and its atexit
// destructor 0x142b7df90.
SettingT<GameSettingCollection> fCombatAvoidThreatStraightPathBufferDistance("fCombatAvoidThreatStraightPathBufferDistance", 128.0f);

// @f4 0x1429f15c0  shared/formulas/CombatAIFormulas_Settings.cpp:1263
// src: PC_PDB_2019 0x1429f15c0: fCombatAvoidThreatStraightPathMinimumDistance. One definition, two functions: its dynamic initializer 0x1429f15c0 and its atexit
// destructor 0x142b7dfd0.
SettingT<GameSettingCollection> fCombatAvoidThreatStraightPathMinimumDistance("fCombatAvoidThreatStraightPathMinimumDistance", 32.0f);

// @f4 0x1429f1630  shared/formulas/CombatAIFormulas_Settings.cpp:1260
// src: PC_PDB_2019 0x1429f1630: fCombatAvoidThreatThreatScorePercentage. One definition, two functions: its dynamic initializer 0x1429f1630 and its atexit
// destructor 0x142b7e010.
SettingT<GameSettingCollection> fCombatAvoidThreatThreatScorePercentage("fCombatAvoidThreatThreatScorePercentage", 0.5f);

// @f4 0x1429f16a0  shared/formulas/CombatAIFormulas_Settings.cpp:1268
// src: PC_PDB_2019 0x1429f16a0: fCombatAvoidThreatWaitTime. One definition, two functions: its dynamic initializer 0x1429f16a0 and its atexit
// destructor 0x142b7e050.
SettingT<GameSettingCollection> fCombatAvoidThreatWaitTime("fCombatAvoidThreatWaitTime", 1.0f);

// @f4 0x1429f1710  shared/formulas/CombatAIFormulas_Settings.cpp:392
// src: PC_PDB_2019 0x1429f1710: fCombatBackoffChance. One definition, two functions: its dynamic initializer 0x1429f1710 and its atexit
// destructor 0x142b7e090.
SettingT<GameSettingCollection> fCombatBackoffChance("fCombatBackoffChance", 0.25f);

// @f4 0x1429f1780  shared/formulas/CombatAIFormulas_Settings.cpp:393
// src: PC_PDB_2019 0x1429f1780: fCombatBackoffMinDistanceMult. One definition, two functions: its dynamic initializer 0x1429f1780 and its atexit
// destructor 0x142b7e0d0.
SettingT<GameSettingCollection> fCombatBackoffMinDistanceMult("fCombatBackoffMinDistanceMult", 0.75f);

// @f4 0x1429f17f0  shared/formulas/CombatAIFormulas_Settings.cpp:115
// src: PC_PDB_2019 0x1429f17f0: fCombatBashChanceMax. One definition, two functions: its dynamic initializer 0x1429f17f0 and its atexit
// destructor 0x142b7e110.
SettingT<GameSettingCollection> fCombatBashChanceMax("fCombatBashChanceMax", 0.2f);

// @f4 0x1429f1860  shared/formulas/CombatAIFormulas_Settings.cpp:114
// src: PC_PDB_2019 0x1429f1860: fCombatBashChanceMin. One definition, two functions: its dynamic initializer 0x1429f1860 and its atexit
// destructor 0x142b7e150.
SettingT<GameSettingCollection> fCombatBashChanceMin("fCombatBashChanceMin", 0.025f);

// @f4 0x1429f18d0  shared/formulas/CombatAIFormulas_Settings.cpp:116
// src: PC_PDB_2019 0x1429f18d0: fCombatBashTargetBlockingMult. One definition, two functions: its dynamic initializer 0x1429f18d0 and its atexit
// destructor 0x142b7e190.
SettingT<GameSettingCollection> fCombatBashTargetBlockingMult("fCombatBashTargetBlockingMult", 0.0f);

// @f4 0x1429f1940  shared/formulas/CombatAIFormulas_Settings.cpp:157
// src: PC_PDB_2019 0x1429f1940: fCombatBlockAttackChanceMax. One definition, two functions: its dynamic initializer 0x1429f1940 and its atexit
// destructor 0x142b7e1d0.
SettingT<GameSettingCollection> fCombatBlockAttackChanceMax("fCombatBlockAttackChanceMax", 1.0f);

// @f4 0x1429f19b0  shared/formulas/CombatAIFormulas_Settings.cpp:156
// src: PC_PDB_2019 0x1429f19b0: fCombatBlockAttackChanceMin. One definition, two functions: its dynamic initializer 0x1429f19b0 and its atexit
// destructor 0x142b7e210.
SettingT<GameSettingCollection> fCombatBlockAttackChanceMin("fCombatBlockAttackChanceMin", 0.0f);

// @f4 0x1429f1a20  shared/formulas/CombatAIFormulas_Settings.cpp:164
// src: PC_PDB_2019 0x1429f1a20: fCombatBlockChanceMax. One definition, two functions: its dynamic initializer 0x1429f1a20 and its atexit
// destructor 0x142b7e250.
SettingT<GameSettingCollection> fCombatBlockChanceMax("fCombatBlockChanceMax", 0.0f);

// @f4 0x1429f1a90  shared/formulas/CombatAIFormulas_Settings.cpp:163
// src: PC_PDB_2019 0x1429f1a90: fCombatBlockChanceMin. One definition, two functions: its dynamic initializer 0x1429f1a90 and its atexit
// destructor 0x142b7e290.
SettingT<GameSettingCollection> fCombatBlockChanceMin("fCombatBlockChanceMin", 0.0f);

// @f4 0x1429f1b00  shared/formulas/CombatAIFormulas_Settings.cpp:165
// src: PC_PDB_2019 0x1429f1b00: fCombatBlockChanceWeaponMult. One definition, two functions: its dynamic initializer 0x1429f1b00 and its atexit
// destructor 0x142b7e2d0.
SettingT<GameSettingCollection> fCombatBlockChanceWeaponMult("fCombatBlockChanceWeaponMult", 0.25f);

// @f4 0x1429f1b70  shared/formulas/CombatAIFormulas_Settings.cpp:166
// src: PC_PDB_2019 0x1429f1b70: fCombatBlockMaxTargetRetreatVelocity. One definition, two functions: its dynamic initializer 0x1429f1b70 and its atexit
// destructor 0x142b7e310.
SettingT<GameSettingCollection> fCombatBlockMaxTargetRetreatVelocity("fCombatBlockMaxTargetRetreatVelocity", 128.0f);

// @f4 0x1429f1be0  shared/formulas/CombatAIFormulas_Settings.cpp:171
// src: PC_PDB_2019 0x1429f1be0: fCombatBlockStartDistanceMax. One definition, two functions: its dynamic initializer 0x1429f1be0 and its atexit
// destructor 0x142b7e350.
SettingT<GameSettingCollection> fCombatBlockStartDistanceMax("fCombatBlockStartDistanceMax", 192.0f);

// @f4 0x1429f1c50  shared/formulas/CombatAIFormulas_Settings.cpp:170
// src: PC_PDB_2019 0x1429f1c50: fCombatBlockStartDistanceMin. One definition, two functions: its dynamic initializer 0x1429f1c50 and its atexit
// destructor 0x142b7e390.
SettingT<GameSettingCollection> fCombatBlockStartDistanceMin("fCombatBlockStartDistanceMin", 32.0f);

// @f4 0x1429f1cc0  shared/formulas/CombatAIFormulas_Settings.cpp:173
// src: PC_PDB_2019 0x1429f1cc0: fCombatBlockStopDistanceMax. One definition, two functions: its dynamic initializer 0x1429f1cc0 and its atexit
// destructor 0x142b7e3d0.
SettingT<GameSettingCollection> fCombatBlockStopDistanceMax("fCombatBlockStopDistanceMax", 384.0f);

// @f4 0x1429f1d30  shared/formulas/CombatAIFormulas_Settings.cpp:172
// src: PC_PDB_2019 0x1429f1d30: fCombatBlockStopDistanceMin. One definition, two functions: its dynamic initializer 0x1429f1d30 and its atexit
// destructor 0x142b7e410.
SettingT<GameSettingCollection> fCombatBlockStopDistanceMin("fCombatBlockStopDistanceMin", 128.0f);

// @f4 0x1429f1da0  shared/formulas/CombatAIFormulas_Settings.cpp:174
// src: PC_PDB_2019 0x1429f1da0: fCombatBlockStrikeAngleMult. One definition, two functions: its dynamic initializer 0x1429f1da0 and its atexit
// destructor 0x142b7e450.
SettingT<GameSettingCollection> fCombatBlockStrikeAngleMult("fCombatBlockStrikeAngleMult", 0.9f);

// @f4 0x1429f1e10  shared/formulas/CombatAIFormulas_Settings.cpp:159
// src: PC_PDB_2019 0x1429f1e10: fCombatBlockThreatChanceMax. One definition, two functions: its dynamic initializer 0x1429f1e10 and its atexit
// destructor 0x142b7e490.
SettingT<GameSettingCollection> fCombatBlockThreatChanceMax("fCombatBlockThreatChanceMax", 1.0f);

// @f4 0x1429f1e80  shared/formulas/CombatAIFormulas_Settings.cpp:158
// src: PC_PDB_2019 0x1429f1e80: fCombatBlockThreatChanceMin. One definition, two functions: its dynamic initializer 0x1429f1e80 and its atexit
// destructor 0x142b7e4d0.
SettingT<GameSettingCollection> fCombatBlockThreatChanceMin("fCombatBlockThreatChanceMin", 0.0f);

// @f4 0x1429f1ef0  shared/formulas/CombatAIFormulas_Settings.cpp:162
// src: PC_PDB_2019 0x1429f1ef0: fCombatBlockThreatCooldownTimeMax. One definition, two functions: its dynamic initializer 0x1429f1ef0 and its atexit
// destructor 0x142b7e510.
SettingT<GameSettingCollection> fCombatBlockThreatCooldownTimeMax("fCombatBlockThreatCooldownTimeMax", 4.0f);

// @f4 0x1429f1f60  shared/formulas/CombatAIFormulas_Settings.cpp:161
// src: PC_PDB_2019 0x1429f1f60: fCombatBlockThreatCooldownTimeMin. One definition, two functions: its dynamic initializer 0x1429f1f60 and its atexit
// destructor 0x142b7e550.
SettingT<GameSettingCollection> fCombatBlockThreatCooldownTimeMin("fCombatBlockThreatCooldownTimeMin", 2.0f);

// @f4 0x1429f1fd0  shared/formulas/CombatAIFormulas_Settings.cpp:160
// src: PC_PDB_2019 0x1429f1fd0: fCombatBlockThreatUpdateTime. One definition, two functions: its dynamic initializer 0x1429f1fd0 and its atexit
// destructor 0x142b7e590.
SettingT<GameSettingCollection> fCombatBlockThreatUpdateTime("fCombatBlockThreatUpdateTime", 0.5f);

// @f4 0x1429f2040  shared/formulas/CombatAIFormulas_Settings.cpp:169
// src: PC_PDB_2019 0x1429f2040: fCombatBlockTimeMax. One definition, two functions: its dynamic initializer 0x1429f2040 and its atexit
// destructor 0x142b7e5d0.
SettingT<GameSettingCollection> fCombatBlockTimeMax("fCombatBlockTimeMax", 16.0f);

// @f4 0x1429f20b0  shared/formulas/CombatAIFormulas_Settings.cpp:168
// src: PC_PDB_2019 0x1429f20b0: fCombatBlockTimeMid. One definition, two functions: its dynamic initializer 0x1429f20b0 and its atexit
// destructor 0x142b7e610.
SettingT<GameSettingCollection> fCombatBlockTimeMid("fCombatBlockTimeMid", 8.0f);

// @f4 0x1429f2120  shared/formulas/CombatAIFormulas_Settings.cpp:167
// src: PC_PDB_2019 0x1429f2120: fCombatBlockTimeMin. One definition, two functions: its dynamic initializer 0x1429f2120 and its atexit
// destructor 0x142b7e650.
SettingT<GameSettingCollection> fCombatBlockTimeMin("fCombatBlockTimeMin", 4.0f);

// @f4 0x1429f2190  shared/formulas/CombatAIFormulas_Settings.cpp:175
// src: PC_PDB_2019 0x1429f2190: fCombatBlockWhenIncapacitatedTimeLimit. One definition, two functions: its dynamic initializer 0x1429f2190 and its atexit
// destructor 0x142b7e690.
SettingT<GameSettingCollection> fCombatBlockWhenIncapacitatedTimeLimit("fCombatBlockWhenIncapacitatedTimeLimit", 1.0f);

// @f4 0x1429f2200  shared/formulas/CombatAIFormulas_Settings.cpp:1028
// src: PC_PDB_2019 0x1429f2200: fCombatCastConcentrationOffensiveMagicCastTimeMax. One definition, two functions: its dynamic initializer 0x1429f2200 and its atexit
// destructor 0x142b7e6d0.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicCastTimeMax("fCombatCastConcentrationOffensiveMagicCastTimeMax", 10.0f);

// @f4 0x1429f2270  shared/formulas/CombatAIFormulas_Settings.cpp:1027
// src: PC_PDB_2019 0x1429f2270: fCombatCastConcentrationOffensiveMagicCastTimeMin. One definition, two functions: its dynamic initializer 0x1429f2270 and its atexit
// destructor 0x142b7e710.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicCastTimeMin("fCombatCastConcentrationOffensiveMagicCastTimeMin", 4.0f);

// @f4 0x1429f22e0  shared/formulas/CombatAIFormulas_Settings.cpp:1026
// src: PC_PDB_2019 0x1429f22e0: fCombatCastConcentrationOffensiveMagicChanceMax. One definition, two functions: its dynamic initializer 0x1429f22e0 and its atexit
// destructor 0x142b7e750.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicChanceMax("fCombatCastConcentrationOffensiveMagicChanceMax", 1.0f);

// @f4 0x1429f2350  shared/formulas/CombatAIFormulas_Settings.cpp:1025
// src: PC_PDB_2019 0x1429f2350: fCombatCastConcentrationOffensiveMagicChanceMin. One definition, two functions: its dynamic initializer 0x1429f2350 and its atexit
// destructor 0x142b7e790.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicChanceMin("fCombatCastConcentrationOffensiveMagicChanceMin", 0.25f);

// @f4 0x1429f23c0  shared/formulas/CombatAIFormulas_Settings.cpp:1030
// src: PC_PDB_2019 0x1429f23c0: fCombatCastConcentrationOffensiveMagicWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429f23c0 and its atexit
// destructor 0x142b7e7d0.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicWaitTimeMax("fCombatCastConcentrationOffensiveMagicWaitTimeMax", 2.5f);

// @f4 0x1429f2430  shared/formulas/CombatAIFormulas_Settings.cpp:1029
// src: PC_PDB_2019 0x1429f2430: fCombatCastConcentrationOffensiveMagicWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429f2430 and its atexit
// destructor 0x142b7e810.
SettingT<GameSettingCollection> fCombatCastConcentrationOffensiveMagicWaitTimeMin("fCombatCastConcentrationOffensiveMagicWaitTimeMin", 0.5f);

// @f4 0x1429f24a0  shared/formulas/CombatAIFormulas_Settings.cpp:1020
// src: PC_PDB_2019 0x1429f24a0: fCombatCastImmediateOffensiveMagicChanceMax. One definition, two functions: its dynamic initializer 0x1429f24a0 and its atexit
// destructor 0x142b7e850.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicChanceMax("fCombatCastImmediateOffensiveMagicChanceMax", 0.75f);

// @f4 0x1429f2510  shared/formulas/CombatAIFormulas_Settings.cpp:1019
// src: PC_PDB_2019 0x1429f2510: fCombatCastImmediateOffensiveMagicChanceMin. One definition, two functions: its dynamic initializer 0x1429f2510 and its atexit
// destructor 0x142b7e890.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicChanceMin("fCombatCastImmediateOffensiveMagicChanceMin", 0.05f);

// @f4 0x1429f2580  shared/formulas/CombatAIFormulas_Settings.cpp:1023
// src: PC_PDB_2019 0x1429f2580: fCombatCastImmediateOffensiveMagicHoldTimeAbsoluteMin. One definition, two functions: its dynamic initializer 0x1429f2580 and its atexit
// destructor 0x142b7e8d0.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicHoldTimeAbsoluteMin("fCombatCastImmediateOffensiveMagicHoldTimeAbsoluteMin", 0.1f);

// @f4 0x1429f25f0  shared/formulas/CombatAIFormulas_Settings.cpp:1022
// src: PC_PDB_2019 0x1429f25f0: fCombatCastImmediateOffensiveMagicHoldTimeMax. One definition, two functions: its dynamic initializer 0x1429f25f0 and its atexit
// destructor 0x142b7e910.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicHoldTimeMax("fCombatCastImmediateOffensiveMagicHoldTimeMax", 1.5f);

// @f4 0x1429f2660  shared/formulas/CombatAIFormulas_Settings.cpp:1021
// src: PC_PDB_2019 0x1429f2660: fCombatCastImmediateOffensiveMagicHoldTimeMin. One definition, two functions: its dynamic initializer 0x1429f2660 and its atexit
// destructor 0x142b7e950.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicHoldTimeMin("fCombatCastImmediateOffensiveMagicHoldTimeMin", 0.5f);

// @f4 0x1429f26d0  shared/formulas/CombatAIFormulas_Settings.cpp:1024
// src: PC_PDB_2019 0x1429f26d0: fCombatCastImmediateOffensiveMagicHoldTimeMinDistance. One definition, two functions: its dynamic initializer 0x1429f26d0 and its atexit
// destructor 0x142b7e990.
SettingT<GameSettingCollection> fCombatCastImmediateOffensiveMagicHoldTimeMinDistance("fCombatCastImmediateOffensiveMagicHoldTimeMinDistance", 256.0f);

// @f4 0x1429f2740  shared/formulas/CombatAIFormulas_Settings.cpp:62
// src: PC_PDB_2019 0x1429f2740: fCombatChangeProcessFaceTargetDistance. One definition, two functions: its dynamic initializer 0x1429f2740 and its atexit
// destructor 0x142b7e9d0.
SettingT<GameSettingCollection> fCombatChangeProcessFaceTargetDistance("fCombatChangeProcessFaceTargetDistance", 256.0f);

// @f4 0x1429f27b0  shared/formulas/CombatAIFormulas_Settings.cpp:139
// src: PC_PDB_2019 0x1429f27b0: fCombatChargeAttackInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f27b0 and its atexit
// destructor 0x142b7ea10.
SettingT<GameSettingCollection> fCombatChargeAttackInitialUpdateTime("fCombatChargeAttackInitialUpdateTime", 0.5f);

// @f4 0x1429f2820  shared/formulas/CombatAIFormulas_Settings.cpp:138
// src: PC_PDB_2019 0x1429f2820: fCombatChargeAttackMinDistance. One definition, two functions: its dynamic initializer 0x1429f2820 and its atexit
// destructor 0x142b7ea50.
SettingT<GameSettingCollection> fCombatChargeAttackMinDistance("fCombatChargeAttackMinDistance", 192.0f);

// @f4 0x1429f2890  shared/formulas/CombatAIFormulas_Settings.cpp:140
// src: PC_PDB_2019 0x1429f2890: fCombatChargeAttackUpdateTime. One definition, two functions: its dynamic initializer 0x1429f2890 and its atexit
// destructor 0x142b7ea90.
SettingT<GameSettingCollection> fCombatChargeAttackUpdateTime("fCombatChargeAttackUpdateTime", 0.1f);

// @f4 0x1429f2900  shared/formulas/CombatAIFormulas_Settings.cpp:607
// src: PC_PDB_2019 0x1429f2900: fCombatChargingAOEAttackCloseEnoughRatio. One definition, two functions: its dynamic initializer 0x1429f2900 and its atexit
// destructor 0x142b7ead0.
SettingT<GameSettingCollection> fCombatChargingAOEAttackCloseEnoughRatio("fCombatChargingAOEAttackCloseEnoughRatio", 0.75f);

// @f4 0x1429f2970  shared/formulas/CombatAIFormulas_Settings.cpp:605
// src: PC_PDB_2019 0x1429f2970: fCombatChargingAOEAttackRange. One definition, two functions: its dynamic initializer 0x1429f2970 and its atexit
// destructor 0x142b7eb10.
SettingT<GameSettingCollection> fCombatChargingAOEAttackRange("fCombatChargingAOEAttackRange", 300.0f);

// @f4 0x1429f29e0  shared/formulas/CombatAIFormulas_Settings.cpp:608
// src: PC_PDB_2019 0x1429f29e0: fCombatChargingAOEAttackRechargeTime. One definition, two functions: its dynamic initializer 0x1429f29e0 and its atexit
// destructor 0x142b7eb50.
SettingT<GameSettingCollection> fCombatChargingAOEAttackRechargeTime("fCombatChargingAOEAttackRechargeTime", 20.0f);

// @f4 0x1429f2a50  shared/formulas/CombatAIFormulas_Settings.cpp:606
// src: PC_PDB_2019 0x1429f2a50: fCombatChargingAOEAttackZRange. One definition, two functions: its dynamic initializer 0x1429f2a50 and its atexit
// destructor 0x142b7eb90.
SettingT<GameSettingCollection> fCombatChargingAOEAttackZRange("fCombatChargingAOEAttackZRange", 100.0f);

// @f4 0x1429f2ac0  shared/formulas/CombatAIFormulas_Settings.cpp:658
// src: PC_PDB_2019 0x1429f2ac0: fCombatChargingAllowDisengageDelay. One definition, two functions: its dynamic initializer 0x1429f2ac0 and its atexit
// destructor 0x142b7ebd0.
SettingT<GameSettingCollection> fCombatChargingAllowDisengageDelay("fCombatChargingAllowDisengageDelay", 5.0f);

// @f4 0x1429f2b30  shared/formulas/CombatAIFormulas_Settings.cpp:580
// src: PC_PDB_2019 0x1429f2b30: fCombatChargingAngleOffset. One definition, two functions: its dynamic initializer 0x1429f2b30 and its atexit
// destructor 0x142b7ec10.
SettingT<GameSettingCollection> fCombatChargingAngleOffset("fCombatChargingAngleOffset", 22.5f);

// @f4 0x1429f2ba0  shared/formulas/CombatAIFormulas_Settings.cpp:577
// src: PC_PDB_2019 0x1429f2ba0: fCombatChargingAngleOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429f2ba0 and its atexit
// destructor 0x142b7ec50.
SettingT<GameSettingCollection> fCombatChargingAngleOffsetCostMult("fCombatChargingAngleOffsetCostMult", 10.0f);

// @f4 0x1429f2c10  shared/formulas/CombatAIFormulas_Settings.cpp:581
// src: PC_PDB_2019 0x1429f2c10: fCombatChargingAngleOffsetMax. One definition, two functions: its dynamic initializer 0x1429f2c10 and its atexit
// destructor 0x142b7ec90.
SettingT<GameSettingCollection> fCombatChargingAngleOffsetMax("fCombatChargingAngleOffsetMax", 30.0f);

// @f4 0x1429f2c80  shared/formulas/CombatAIFormulas_Settings.cpp:609
// src: PC_PDB_2019 0x1429f2c80: fCombatChargingChargePastRoarChance. One definition, two functions: its dynamic initializer 0x1429f2c80 and its atexit
// destructor 0x142b7ecd0.
SettingT<GameSettingCollection> fCombatChargingChargePastRoarChance("fCombatChargingChargePastRoarChance", 0.25f);

// @f4 0x1429f2cf0  shared/formulas/CombatAIFormulas_Settings.cpp:610
// src: PC_PDB_2019 0x1429f2cf0: fCombatChargingChargePastRoarDelay. One definition, two functions: its dynamic initializer 0x1429f2cf0 and its atexit
// destructor 0x142b7ed10.
SettingT<GameSettingCollection> fCombatChargingChargePastRoarDelay("fCombatChargingChargePastRoarDelay", 15.0f);

// @f4 0x1429f2d60  shared/formulas/CombatAIFormulas_Settings.cpp:655
// src: PC_PDB_2019 0x1429f2d60: fCombatChargingChargePastRunRangeMult. One definition, two functions: its dynamic initializer 0x1429f2d60 and its atexit
// destructor 0x142b7ed50.
SettingT<GameSettingCollection> fCombatChargingChargePastRunRangeMult("fCombatChargingChargePastRunRangeMult", 2.0f);

// @f4 0x1429f2dd0  shared/formulas/CombatAIFormulas_Settings.cpp:656
// src: PC_PDB_2019 0x1429f2dd0: fCombatChargingChargePastSprintRangeMult. One definition, two functions: its dynamic initializer 0x1429f2dd0 and its atexit
// destructor 0x142b7ed90.
SettingT<GameSettingCollection> fCombatChargingChargePastSprintRangeMult("fCombatChargingChargePastSprintRangeMult", 3.0f);

// @f4 0x1429f2e40  shared/formulas/CombatAIFormulas_Settings.cpp:579
// src: PC_PDB_2019 0x1429f2e40: fCombatChargingDirectionDistanceMult. One definition, two functions: its dynamic initializer 0x1429f2e40 and its atexit
// destructor 0x142b7edd0.
SettingT<GameSettingCollection> fCombatChargingDirectionDistanceMult("fCombatChargingDirectionDistanceMult", 0.2f);

// @f4 0x1429f2eb0  shared/formulas/CombatAIFormulas_Settings.cpp:585
// src: PC_PDB_2019 0x1429f2eb0: fCombatChargingDirectionGoalAngleOffset. One definition, two functions: its dynamic initializer 0x1429f2eb0 and its atexit
// destructor 0x142b7ee10.
SettingT<GameSettingCollection> fCombatChargingDirectionGoalAngleOffset("fCombatChargingDirectionGoalAngleOffset", 15.0f);

// @f4 0x1429f2f20  shared/formulas/CombatAIFormulas_Settings.cpp:576
// src: PC_PDB_2019 0x1429f2f20: fCombatChargingDirectionOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429f2f20 and its atexit
// destructor 0x142b7ee50.
SettingT<GameSettingCollection> fCombatChargingDirectionOffsetCostMult("fCombatChargingDirectionOffsetCostMult", 5.0f);

// @f4 0x1429f2f90  shared/formulas/CombatAIFormulas_Settings.cpp:586
// src: PC_PDB_2019 0x1429f2f90: fCombatChargingDirectionRotateAngleOffset. One definition, two functions: its dynamic initializer 0x1429f2f90 and its atexit
// destructor 0x142b7ee90.
SettingT<GameSettingCollection> fCombatChargingDirectionRotateAngleOffset("fCombatChargingDirectionRotateAngleOffset", 15.0f);

// @f4 0x1429f3000  shared/formulas/CombatAIFormulas_Settings.cpp:575
// src: PC_PDB_2019 0x1429f3000: fCombatChargingDistanceMax. One definition, two functions: its dynamic initializer 0x1429f3000 and its atexit
// destructor 0x142b7eed0.
SettingT<GameSettingCollection> fCombatChargingDistanceMax("fCombatChargingDistanceMax", 1024.0f);

// @f4 0x1429f3070  shared/formulas/CombatAIFormulas_Settings.cpp:574
// src: PC_PDB_2019 0x1429f3070: fCombatChargingDistanceMin. One definition, two functions: its dynamic initializer 0x1429f3070 and its atexit
// destructor 0x142b7ef10.
SettingT<GameSettingCollection> fCombatChargingDistanceMin("fCombatChargingDistanceMin", 256.0f);

// @f4 0x1429f30e0  shared/formulas/CombatAIFormulas_Settings.cpp:635
// src: PC_PDB_2019 0x1429f30e0: fCombatChargingFlipThrowCheckRadius. One definition, two functions: its dynamic initializer 0x1429f30e0 and its atexit
// destructor 0x142b7ef50.
SettingT<GameSettingCollection> fCombatChargingFlipThrowCheckRadius("fCombatChargingFlipThrowCheckRadius", 5000.0f);

// @f4 0x1429f3150  shared/formulas/CombatAIFormulas_Settings.cpp:637
// src: PC_PDB_2019 0x1429f3150: fCombatChargingFlipThrowCheckTime. One definition, two functions: its dynamic initializer 0x1429f3150 and its atexit
// destructor 0x142b7ef90.
SettingT<GameSettingCollection> fCombatChargingFlipThrowCheckTime("fCombatChargingFlipThrowCheckTime", 0.5f);

// @f4 0x1429f31c0  shared/formulas/CombatAIFormulas_Settings.cpp:636
// src: PC_PDB_2019 0x1429f31c0: fCombatChargingFlipThrowCheckVeryNearRadius. One definition, two functions: its dynamic initializer 0x1429f31c0 and its atexit
// destructor 0x142b7efd0.
SettingT<GameSettingCollection> fCombatChargingFlipThrowCheckVeryNearRadius("fCombatChargingFlipThrowCheckVeryNearRadius", 700.0f);

// @f4 0x1429f3230  shared/formulas/CombatAIFormulas_Settings.cpp:646
// src: PC_PDB_2019 0x1429f3230: fCombatChargingFlipThrowDamageToThrownRef. One definition, two functions: its dynamic initializer 0x1429f3230 and its atexit
// destructor 0x142b7f010.
SettingT<GameSettingCollection> fCombatChargingFlipThrowDamageToThrownRef("fCombatChargingFlipThrowDamageToThrownRef", 1.0f);

// @f4 0x1429f32a0  shared/formulas/CombatAIFormulas_Settings.cpp:638
// src: PC_PDB_2019 0x1429f32a0: fCombatChargingFlipThrowMaxDegrees. One definition, two functions: its dynamic initializer 0x1429f32a0 and its atexit
// destructor 0x142b7f050.
SettingT<GameSettingCollection> fCombatChargingFlipThrowMaxDegrees("fCombatChargingFlipThrowMaxAngle", 90.0f);

// @f4 0x1429f3310  shared/formulas/CombatAIFormulas_Settings.cpp:639
// src: PC_PDB_2019 0x1429f3310: fCombatChargingFlipThrowMinUpSpeed. One definition, two functions: its dynamic initializer 0x1429f3310 and its atexit
// destructor 0x142b7f090.
SettingT<GameSettingCollection> fCombatChargingFlipThrowMinUpSpeed("fCombatChargingFlipThrowMinUpSpeed", 100.0f);

// @f4 0x1429f3460  shared/formulas/CombatAIFormulas_Settings.cpp:640
// src: PC_PDB_2019 0x1429f3460: fCombatChargingFlipThrowQuickRechargeTime. One definition, two functions: its dynamic initializer 0x1429f3460 and its atexit
// destructor 0x142b7f150.
SettingT<GameSettingCollection> fCombatChargingFlipThrowQuickRechargeTime("fCombatChargingFlipThrowQuickRechargeTime", 0.5f);

// @f4 0x1429f34d0  shared/formulas/CombatAIFormulas_Settings.cpp:641
// src: PC_PDB_2019 0x1429f34d0: fCombatChargingFlipThrowRadiusPadding. One definition, two functions: its dynamic initializer 0x1429f34d0 and its atexit
// destructor 0x142b7f190.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRadiusPadding("fCombatChargingFlipThrowRadiusPadding", 75.0f);

// @f4 0x1429f3540  shared/formulas/CombatAIFormulas_Settings.cpp:643
// src: PC_PDB_2019 0x1429f3540: fCombatChargingFlipThrowRechargeMaxTime. One definition, two functions: its dynamic initializer 0x1429f3540 and its atexit
// destructor 0x142b7f1d0.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRechargeMaxTime("fCombatChargingFlipThrowRechargeMaxTime", 60.0f);

// @f4 0x1429f35b0  shared/formulas/CombatAIFormulas_Settings.cpp:642
// src: PC_PDB_2019 0x1429f35b0: fCombatChargingFlipThrowRechargeMinTime. One definition, two functions: its dynamic initializer 0x1429f35b0 and its atexit
// destructor 0x142b7f210.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRechargeMinTime("fCombatChargingFlipThrowRechargeMinTime", 30.0f);

// @f4 0x1429f3690  shared/formulas/CombatAIFormulas_Settings.cpp:645
// src: PC_PDB_2019 0x1429f3690: fCombatChargingFlipThrowSpeed. One definition, two functions: its dynamic initializer 0x1429f3690 and its atexit
// destructor 0x142b7f290.
SettingT<GameSettingCollection> fCombatChargingFlipThrowSpeed("fCombatChargingFlipThrowSpeed", 750.0f);

// @f4 0x1429f3700  shared/formulas/CombatAIFormulas_Settings.cpp:625
// src: PC_PDB_2019 0x1429f3700: fCombatChargingGoCloseIfNotHittingDistance. One definition, two functions: its dynamic initializer 0x1429f3700 and its atexit
// destructor 0x142b7f2d0.
SettingT<GameSettingCollection> fCombatChargingGoCloseIfNotHittingDistance("fCombatChargingGoCloseIfNotHittingDistance", 400.0f);

// @f4 0x1429f3930  shared/formulas/CombatAIFormulas_Settings.cpp:589
// src: PC_PDB_2019 0x1429f3930: fCombatChargingGoalAngleFarMinDistance. One definition, two functions: its dynamic initializer 0x1429f3930 and its atexit
// destructor 0x142b7f410.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMinDistance("fCombatChargingGoalAngleFarMinDistance", 384.0f);

// @f4 0x1429f39a0  shared/formulas/CombatAIFormulas_Settings.cpp:591
// src: PC_PDB_2019 0x1429f39a0: fCombatChargingGoalAngleNear. One definition, two functions: its dynamic initializer 0x1429f39a0 and its atexit
// destructor 0x142b7f450.
SettingT<GameSettingCollection> fCombatChargingGoalAngleNear("fCombatChargingGoalAngleNear", 180.0f);

// @f4 0x1429f3a10  shared/formulas/CombatAIFormulas_Settings.cpp:598
// src: PC_PDB_2019 0x1429f3a10: fCombatChargingGoalCheckDistanceMax. One definition, two functions: its dynamic initializer 0x1429f3a10 and its atexit
// destructor 0x142b7f490.
SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMax("fCombatChargingGoalCheckDistanceMax", 512.0f);

// @f4 0x1429f3a80  shared/formulas/CombatAIFormulas_Settings.cpp:597
// src: PC_PDB_2019 0x1429f3a80: fCombatChargingGoalCheckDistanceMin. One definition, two functions: its dynamic initializer 0x1429f3a80 and its atexit
// destructor 0x142b7f4d0.
SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMin("fCombatChargingGoalCheckDistanceMin", 256.0f);

// @f4 0x1429f3b60  shared/formulas/CombatAIFormulas_Settings.cpp:651
// src: PC_PDB_2019 0x1429f3b60: fCombatChargingHealthLow. One definition, two functions: its dynamic initializer 0x1429f3b60 and its atexit
// destructor 0x142b7f550.
SettingT<GameSettingCollection> fCombatChargingHealthLow("fCombatChargingHealthLow", 0.5f);

// @f4 0x1429f3c40  shared/formulas/CombatAIFormulas_Settings.cpp:600
// src: PC_PDB_2019 0x1429f3c40: fCombatChargingMaxTurnAngle. One definition, two functions: its dynamic initializer 0x1429f3c40 and its atexit
// destructor 0x142b7f5d0.
SettingT<GameSettingCollection> fCombatChargingMaxTurnAngle("fCombatChargingMaxTurnAngle", 45.0f);

// @f4 0x1429f3cb0  shared/formulas/CombatAIFormulas_Settings.cpp:601
// src: PC_PDB_2019 0x1429f3cb0: fCombatChargingMaxTurnAngleGoal. One definition, two functions: its dynamic initializer 0x1429f3cb0 and its atexit
// destructor 0x142b7f610.
SettingT<GameSettingCollection> fCombatChargingMaxTurnAngleGoal("fCombatChargingMaxTurnAngleGoal", 75.0f);

// @f4 0x1429f3d20  shared/formulas/CombatAIFormulas_Settings.cpp:592
// src: PC_PDB_2019 0x1429f3d20: fCombatChargingNearDistance. One definition, two functions: its dynamic initializer 0x1429f3d20 and its atexit
// destructor 0x142b7f650.
SettingT<GameSettingCollection> fCombatChargingNearDistance("fCombatChargingNearDistance", 384.0f);

// @f4 0x1429f3e00  shared/formulas/CombatAIFormulas_Settings.cpp:622
// src: PC_PDB_2019 0x1429f3e00: fCombatChargingRelentDistancePadding. One definition, two functions: its dynamic initializer 0x1429f3e00 and its atexit
// destructor 0x142b7f6d0.
SettingT<GameSettingCollection> fCombatChargingRelentDistancePadding("fCombatChargingRelentDistancePadding", 50.0f);

// @f4 0x1429f3e70  shared/formulas/CombatAIFormulas_Settings.cpp:621
// src: PC_PDB_2019 0x1429f3e70: fCombatChargingRelentTime. One definition, two functions: its dynamic initializer 0x1429f3e70 and its atexit
// destructor 0x142b7f710.
SettingT<GameSettingCollection> fCombatChargingRelentTime("fCombatChargingRelentTime", 5.0f);

// @f4 0x1429f3ee0  shared/formulas/CombatAIFormulas_Settings.cpp:633
// src: PC_PDB_2019 0x1429f3ee0: fCombatChargingResolveContactMaxXYErrorPerSecond. One definition, two functions: its dynamic initializer 0x1429f3ee0 and its atexit
// destructor 0x142b7f750.
SettingT<GameSettingCollection> fCombatChargingResolveContactMaxXYErrorPerSecond("fCombatChargingResolveContactMaxXYErrorPerSecond", 25.0f);

// @f4 0x1429f3f50  shared/formulas/CombatAIFormulas_Settings.cpp:632
// src: PC_PDB_2019 0x1429f3f50: fCombatChargingResolveContactMinSampleTime. One definition, two functions: its dynamic initializer 0x1429f3f50 and its atexit
// destructor 0x142b7f790.
SettingT<GameSettingCollection> fCombatChargingResolveContactMinSampleTime("fCombatChargingResolveContactMinSampleTime", 0.25f);

// @f4 0x1429f3fc0  shared/formulas/CombatAIFormulas_Settings.cpp:599
// src: PC_PDB_2019 0x1429f3fc0: fCombatChargingRotateAngle. One definition, two functions: its dynamic initializer 0x1429f3fc0 and its atexit
// destructor 0x142b7f7d0.
SettingT<GameSettingCollection> fCombatChargingRotateAngle("fCombatChargingRotateAngle", 135.0f);

// @f4 0x1429f4260  shared/formulas/CombatAIFormulas_Settings.cpp:618
// src: PC_PDB_2019 0x1429f4260: fCombatChargingSprintAwayDistance. One definition, two functions: its dynamic initializer 0x1429f4260 and its atexit
// destructor 0x142b7f950.
SettingT<GameSettingCollection> fCombatChargingSprintAwayDistance("fCombatChargingSprintAwayDistance", 300.0f);

// @f4 0x1429f4340  shared/formulas/CombatAIFormulas_Settings.cpp:616
// src: PC_PDB_2019 0x1429f4340: fCombatChargingSprintSometimesRange. One definition, two functions: its dynamic initializer 0x1429f4340 and its atexit
// destructor 0x142b7f9d0.
SettingT<GameSettingCollection> fCombatChargingSprintSometimesRange("fCombatChargingSprintSometimesRange", 900.0f);

// @f4 0x1429f4490  shared/formulas/CombatAIFormulas_Settings.cpp:593
// src: PC_PDB_2019 0x1429f4490: fCombatChargingStepDistanceMult. One definition, two functions: its dynamic initializer 0x1429f4490 and its atexit
// destructor 0x142b7fa90.
SettingT<GameSettingCollection> fCombatChargingStepDistanceMult("fCombatChargingStepDistanceMult", 0.33f);

// @f4 0x1429f4570  shared/formulas/CombatAIFormulas_Settings.cpp:628
// src: PC_PDB_2019 0x1429f4570: fCombatChargingWithdrawMinDistance. One definition, two functions: its dynamic initializer 0x1429f4570 and its atexit
// destructor 0x142b7fb10.
SettingT<GameSettingCollection> fCombatChargingWithdrawMinDistance("fCombatChargingWithdrawMinDistance", 128.0f);

// @f4 0x1429f45e0  shared/formulas/CombatAIFormulas_Settings.cpp:630
// src: PC_PDB_2019 0x1429f45e0: fCombatChargingWithdrawTurnCostMult. One definition, two functions: its dynamic initializer 0x1429f45e0 and its atexit
// destructor 0x142b7fb50.
SettingT<GameSettingCollection> fCombatChargingWithdrawTurnCostMult("fCombatChargingWithdrawTurnCostMult", 4.0f);

// @f4 0x1429f4650  shared/formulas/CombatAIFormulas_Settings.cpp:629
// src: PC_PDB_2019 0x1429f4650: fCombatChargingWithdrawTurnTolerance. One definition, two functions: its dynamic initializer 0x1429f4650 and its atexit
// destructor 0x142b7fb90.
SettingT<GameSettingCollection> fCombatChargingWithdrawTurnTolerance("fCombatChargingWithdrawTurnTolerance", 30.0f);

// @f4 0x1429f4730  shared/formulas/CombatAIFormulas_Settings.cpp:453
// src: PC_PDB_2019 0x1429f4730: fCombatCheckRangedTargetLastSeenTime. One definition, two functions: its dynamic initializer 0x1429f4730 and its atexit
// destructor 0x142b7fc10.
SettingT<GameSettingCollection> fCombatCheckRangedTargetLastSeenTime("fCombatCheckRangedTargetLastSeenTime", 3.0f);

// @f4 0x1429f47a0  shared/formulas/CombatAIFormulas_Settings.cpp:454
// src: PC_PDB_2019 0x1429f47a0: fCombatCheckRangedTargetLostLOSDistance. One definition, two functions: its dynamic initializer 0x1429f47a0 and its atexit
// destructor 0x142b7fc50.
SettingT<GameSettingCollection> fCombatCheckRangedTargetLostLOSDistance("fCombatCheckRangedTargetLostLOSDistance", 512.0f);

// @f4 0x1429f4880  shared/formulas/CombatAIFormulas_Settings.cpp:382
// src: PC_PDB_2019 0x1429f4880: fCombatCircleAngleMax. One definition, two functions: its dynamic initializer 0x1429f4880 and its atexit
// destructor 0x142b7fcd0.
SettingT<GameSettingCollection> fCombatCircleAngleMax("fCombatCircleAngleMax", 90.0f);

// @f4 0x1429f49d0  shared/formulas/CombatAIFormulas_Settings.cpp:380
// src: PC_PDB_2019 0x1429f49d0: fCombatCircleChanceMax. One definition, two functions: its dynamic initializer 0x1429f49d0 and its atexit
// destructor 0x142b7fd90.
SettingT<GameSettingCollection> fCombatCircleChanceMax("fCombatCircleChanceMax", 0.75f);

// @f4 0x1429f4a40  shared/formulas/CombatAIFormulas_Settings.cpp:379
// src: PC_PDB_2019 0x1429f4a40: fCombatCircleChanceMin. One definition, two functions: its dynamic initializer 0x1429f4a40 and its atexit
// destructor 0x142b7fdd0.
SettingT<GameSettingCollection> fCombatCircleChanceMin("fCombatCircleChanceMin", 0.0f);

// @f4 0x1429f4ab0  shared/formulas/CombatAIFormulas_Settings.cpp:384
// src: PC_PDB_2019 0x1429f4ab0: fCombatCircleDistanceMax. One definition, two functions: its dynamic initializer 0x1429f4ab0 and its atexit
// destructor 0x142b7fe10.
SettingT<GameSettingCollection> fCombatCircleDistanceMax("fCombatCircleDistanceMax", 1024.0f);

// @f4 0x1429f4b20  shared/formulas/CombatAIFormulas_Settings.cpp:391
// src: PC_PDB_2019 0x1429f4b20: fCombatCircleDistantChanceMax. One definition, two functions: its dynamic initializer 0x1429f4b20 and its atexit
// destructor 0x142b7fe50.
SettingT<GameSettingCollection> fCombatCircleDistantChanceMax("fCombatCircleDistantChanceMax", 0.75f);

// @f4 0x1429f4b90  shared/formulas/CombatAIFormulas_Settings.cpp:390
// src: PC_PDB_2019 0x1429f4b90: fCombatCircleDistantChanceMin. One definition, two functions: its dynamic initializer 0x1429f4b90 and its atexit
// destructor 0x142b7fe90.
SettingT<GameSettingCollection> fCombatCircleDistantChanceMin("fCombatCircleDistantChanceMin", 0.25f);

// @f4 0x1429f4c00  shared/formulas/CombatAIFormulas_Settings.cpp:388
// src: PC_PDB_2019 0x1429f4c00: fCombatCircleMinDistance. One definition, two functions: its dynamic initializer 0x1429f4c00 and its atexit
// destructor 0x142b7fed0.
SettingT<GameSettingCollection> fCombatCircleMinDistance("fCombatCircleMinDistance", 64.0f);

// @f4 0x1429f4c70  shared/formulas/CombatAIFormulas_Settings.cpp:386
// src: PC_PDB_2019 0x1429f4c70: fCombatCircleMinDistanceMult. One definition, two functions: its dynamic initializer 0x1429f4c70 and its atexit
// destructor 0x142b7ff10.
SettingT<GameSettingCollection> fCombatCircleMinDistanceMult("fCombatCircleMinDistanceMult", 0.5f);

// @f4 0x1429f4ce0  shared/formulas/CombatAIFormulas_Settings.cpp:389
// src: PC_PDB_2019 0x1429f4ce0: fCombatCircleMinDistanceWidthMult. One definition, two functions: its dynamic initializer 0x1429f4ce0 and its atexit
// destructor 0x142b7ff50.
SettingT<GameSettingCollection> fCombatCircleMinDistanceWidthMult("fCombatCircleMinDistanceWidthMult", 1.0f);

// @f4 0x1429f4d50  shared/formulas/CombatAIFormulas_Settings.cpp:387
// src: PC_PDB_2019 0x1429f4d50: fCombatCircleMinMovementDistance. One definition, two functions: its dynamic initializer 0x1429f4d50 and its atexit
// destructor 0x142b7ff90.
SettingT<GameSettingCollection> fCombatCircleMinMovementDistance("fCombatCircleMinMovementDistance", 64.0f);

// @f4 0x1429f4dc0  shared/formulas/CombatAIFormulas_Settings.cpp:385
// src: PC_PDB_2019 0x1429f4dc0: fCombatCircleViewConeAngle. One definition, two functions: its dynamic initializer 0x1429f4dc0 and its atexit
// destructor 0x142b7ffd0.
SettingT<GameSettingCollection> fCombatCircleViewConeAngle("fCombatCircleViewConeAngle", 150.0f);

// @f4 0x1429f4e30  shared/formulas/CombatAIFormulas_Settings.cpp:394
// src: PC_PDB_2019 0x1429f4e30: fCombatCloseRangeTrackTargetDistance. One definition, two functions: its dynamic initializer 0x1429f4e30 and its atexit
// destructor 0x142b80010.
SettingT<GameSettingCollection> fCombatCloseRangeTrackTargetDistance("fCombatCloseRangeTrackTargetDistance", 768.0f);

// @f4 0x1429f4ea0  shared/formulas/CombatAIFormulas_Settings.cpp:102
// src: PC_PDB_2019 0x1429f4ea0: fCombatClusterBoundingBoxOffset. One definition, two functions: its dynamic initializer 0x1429f4ea0 and its atexit
// destructor 0x142b80050.
SettingT<GameSettingCollection> fCombatClusterBoundingBoxOffset("fCombatClusterBoundingBoxOffset", 96.0f);

// @f4 0x1429f4f80  shared/formulas/CombatAIFormulas_Settings.cpp:96
// src: PC_PDB_2019 0x1429f4f80: fCombatClusterDistanceMax. One definition, two functions: its dynamic initializer 0x1429f4f80 and its atexit
// destructor 0x142b800d0.
SettingT<GameSettingCollection> fCombatClusterDistanceMax("fCombatClusterDistanceMax", 768.0f);

// @f4 0x1429f4ff0  shared/formulas/CombatAIFormulas_Settings.cpp:95
// src: PC_PDB_2019 0x1429f4ff0: fCombatClusterDistanceMin. One definition, two functions: its dynamic initializer 0x1429f4ff0 and its atexit
// destructor 0x142b80110.
SettingT<GameSettingCollection> fCombatClusterDistanceMin("fCombatClusterDistanceMin", 384.0f);

// @f4 0x1429f5060  shared/formulas/CombatAIFormulas_Settings.cpp:100
// src: PC_PDB_2019 0x1429f5060: fCombatClusterDistanceMultDefault. One definition, two functions: its dynamic initializer 0x1429f5060 and its atexit
// destructor 0x142b80150.
SettingT<GameSettingCollection> fCombatClusterDistanceMultDefault("fCombatClusterDistanceMultDefault", 1.0f);

// @f4 0x1429f50d0  shared/formulas/CombatAIFormulas_Settings.cpp:98
// src: PC_PDB_2019 0x1429f50d0: fCombatClusterDistanceMultDoubleCluster. One definition, two functions: its dynamic initializer 0x1429f50d0 and its atexit
// destructor 0x142b80190.
SettingT<GameSettingCollection> fCombatClusterDistanceMultDoubleCluster("fCombatClusterDistanceMultDoubleCluster", 1.33f);

// @f4 0x1429f5140  shared/formulas/CombatAIFormulas_Settings.cpp:97
// src: PC_PDB_2019 0x1429f5140: fCombatClusterDistanceMultSharedCluster. One definition, two functions: its dynamic initializer 0x1429f5140 and its atexit
// destructor 0x142b801d0.
SettingT<GameSettingCollection> fCombatClusterDistanceMultSharedCluster("fCombatClusterDistanceMultSharedCluster", 0.5f);

// @f4 0x1429f5220  shared/formulas/CombatAIFormulas_Settings.cpp:101
// src: PC_PDB_2019 0x1429f5220: fCombatClusterHeadingLookAtTargetWeight. One definition, two functions: its dynamic initializer 0x1429f5220 and its atexit
// destructor 0x142b80250.
SettingT<GameSettingCollection> fCombatClusterHeadingLookAtTargetWeight("fCombatClusterHeadingLookAtTargetWeight", 4.0f);

// @f4 0x1429f5290  shared/formulas/CombatAIFormulas_Settings.cpp:104
// src: PC_PDB_2019 0x1429f5290: fCombatClusterPreferredAreaOffset. One definition, two functions: its dynamic initializer 0x1429f5290 and its atexit
// destructor 0x142b80290.
SettingT<GameSettingCollection> fCombatClusterPreferredAreaOffset("fCombatClusterPreferredAreaOffset", 64.0f);

// @f4 0x1429f5300  shared/formulas/CombatAIFormulas_Settings.cpp:64
// src: PC_PDB_2019 0x1429f5300: fCombatContinousDamageTime. One definition, two functions: its dynamic initializer 0x1429f5300 and its atexit
// destructor 0x142b802d0.
SettingT<GameSettingCollection> fCombatContinousDamageTime("fCombatContinousDamageTime", 1.0f);

// @f4 0x1429f5450  shared/formulas/CombatAIFormulas_Settings.cpp:143
// src: PC_PDB_2019 0x1429f5450: fCombatContinuousAttackUpdateTime. One definition, two functions: its dynamic initializer 0x1429f5450 and its atexit
// destructor 0x142b80390.
SettingT<GameSettingCollection> fCombatContinuousAttackUpdateTime("fCombatContinuousAttackUpdateTime", 1.0f);

// @f4 0x1429f54c0  shared/formulas/CombatAIFormulas_Settings.cpp:745
// src: PC_PDB_2019 0x1429f54c0: fCombatCoverActiveRangeMultMax. One definition, two functions: its dynamic initializer 0x1429f54c0 and its atexit
// destructor 0x142b803d0.
SettingT<GameSettingCollection> fCombatCoverActiveRangeMultMax("fCombatCoverActiveRangeMultMax", 1.0f);

// @f4 0x1429f5530  shared/formulas/CombatAIFormulas_Settings.cpp:744
// src: PC_PDB_2019 0x1429f5530: fCombatCoverActiveRangeMultMin. One definition, two functions: its dynamic initializer 0x1429f5530 and its atexit
// destructor 0x142b80410.
SettingT<GameSettingCollection> fCombatCoverActiveRangeMultMin("fCombatCoverActiveRangeMultMin", 0.75f);

// @f4 0x1429f55a0  shared/formulas/CombatAIFormulas_Settings.cpp:747
// src: PC_PDB_2019 0x1429f55a0: fCombatCoverActiveRangeOffsetMax. One definition, two functions: its dynamic initializer 0x1429f55a0 and its atexit
// destructor 0x142b80450.
SettingT<GameSettingCollection> fCombatCoverActiveRangeOffsetMax("fCombatCoverActiveRangeOffsetMax", 2048.0f);

// @f4 0x1429f5610  shared/formulas/CombatAIFormulas_Settings.cpp:746
// src: PC_PDB_2019 0x1429f5610: fCombatCoverActiveRangeOffsetMin. One definition, two functions: its dynamic initializer 0x1429f5610 and its atexit
// destructor 0x142b80490.
SettingT<GameSettingCollection> fCombatCoverActiveRangeOffsetMin("fCombatCoverActiveRangeOffsetMin", 0.0f);

// @f4 0x1429f56f0  shared/formulas/CombatAIFormulas_Settings.cpp:837
// src: PC_PDB_2019 0x1429f56f0: fCombatCoverAdvanceChanceMid. One definition, two functions: its dynamic initializer 0x1429f56f0 and its atexit
// destructor 0x142b80510.
SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMid("fCombatCoverAdvanceChanceMid", 0.5f);

// @f4 0x1429f5760  shared/formulas/CombatAIFormulas_Settings.cpp:836
// src: PC_PDB_2019 0x1429f5760: fCombatCoverAdvanceChanceMin. One definition, two functions: its dynamic initializer 0x1429f5760 and its atexit
// destructor 0x142b80550.
SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMin("fCombatCoverAdvanceChanceMin", 0.1f);

// @f4 0x1429f57d0  shared/formulas/CombatAIFormulas_Settings.cpp:843
// src: PC_PDB_2019 0x1429f57d0: fCombatCoverAdvanceInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f57d0 and its atexit
// destructor 0x142b80590.
SettingT<GameSettingCollection> fCombatCoverAdvanceInvalidAttackFailedBonus("fCombatCoverAdvanceInvalidAttackFailedBonus", 1.0f);

// @f4 0x1429f5840  shared/formulas/CombatAIFormulas_Settings.cpp:847
// src: PC_PDB_2019 0x1429f5840: fCombatCoverAdvanceMinAdvanceDistanceMax. One definition, two functions: its dynamic initializer 0x1429f5840 and its atexit
// destructor 0x142b805d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceMinAdvanceDistanceMax("fCombatCoverAdvanceMinAdvanceDistanceMax", 256.0f);

// @f4 0x1429f58b0  shared/formulas/CombatAIFormulas_Settings.cpp:846
// src: PC_PDB_2019 0x1429f58b0: fCombatCoverAdvanceMinAdvanceDistanceMin. One definition, two functions: its dynamic initializer 0x1429f58b0 and its atexit
// destructor 0x142b80610.
SettingT<GameSettingCollection> fCombatCoverAdvanceMinAdvanceDistanceMin("fCombatCoverAdvanceMinAdvanceDistanceMin", 128.0f);

// @f4 0x1429f5920  shared/formulas/CombatAIFormulas_Settings.cpp:842
// src: PC_PDB_2019 0x1429f5920: fCombatCoverAdvanceOptimalRangeChanceMax. One definition, two functions: its dynamic initializer 0x1429f5920 and its atexit
// destructor 0x142b80650.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeChanceMax("fCombatCoverAdvanceOptimalRangeChanceMax", 2.0f);

// @f4 0x1429f5a70  shared/formulas/CombatAIFormulas_Settings.cpp:840
// src: PC_PDB_2019 0x1429f5a70: fCombatCoverAdvanceOptimalRangeMultMax. One definition, two functions: its dynamic initializer 0x1429f5a70 and its atexit
// destructor 0x142b80710.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMultMax("fCombatCoverAdvanceOptimalRangeMultMax", 2.0f);

// @f4 0x1429f5ae0  shared/formulas/CombatAIFormulas_Settings.cpp:839
// src: PC_PDB_2019 0x1429f5ae0: fCombatCoverAdvanceOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x1429f5ae0 and its atexit
// destructor 0x142b80750.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMultMin("fCombatCoverAdvanceOptimalRangeMultMin", 1.0f);

// @f4 0x1429f5b50  shared/formulas/CombatAIFormulas_Settings.cpp:850
// src: PC_PDB_2019 0x1429f5b50: fCombatCoverAdvanceSearchCenterOffset. One definition, two functions: its dynamic initializer 0x1429f5b50 and its atexit
// destructor 0x142b80790.
SettingT<GameSettingCollection> fCombatCoverAdvanceSearchCenterOffset("fCombatCoverAdvanceSearchCenterOffset", 512.0f);

// @f4 0x1429f5bc0  shared/formulas/CombatAIFormulas_Settings.cpp:849
// src: PC_PDB_2019 0x1429f5bc0: fCombatCoverAdvanceSearchDistanceOffset. One definition, two functions: its dynamic initializer 0x1429f5bc0 and its atexit
// destructor 0x142b807d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceSearchDistanceOffset("fCombatCoverAdvanceSearchDistanceOffset", 1024.0f);

// @f4 0x1429f61e0  shared/formulas/CombatAIFormulas_Settings.cpp:785
// src: PC_PDB_2019 0x1429f61e0: fCombatCoverAttackStopAttackedTime. One definition, two functions: its dynamic initializer 0x1429f61e0 and its atexit
// destructor 0x142b80b50.
SettingT<GameSettingCollection> fCombatCoverAttackStopAttackedTime("fCombatCoverAttackStopAttackedTime", 0.5f);

// @f4 0x1429f6bf0  shared/formulas/CombatAIFormulas_Settings.cpp:796
// src: PC_PDB_2019 0x1429f6bf0: fCombatCoverBlindFireChanceMin. One definition, two functions: its dynamic initializer 0x1429f6bf0 and its atexit
// destructor 0x142b81110.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMin("fCombatCoverBlindFireChanceMin", 0.05f);

// @f4 0x1429f6cd0  shared/formulas/CombatAIFormulas_Settings.cpp:803
// src: PC_PDB_2019 0x1429f6cd0: fCombatCoverBlindFireMinRateOfFire. One definition, two functions: its dynamic initializer 0x1429f6cd0 and its atexit
// destructor 0x142b81190.
SettingT<GameSettingCollection> fCombatCoverBlindFireMinRateOfFire("fCombatCoverBlindFireMinRateOfFire", 1.0f);

// @f4 0x1429f6db0  shared/formulas/CombatAIFormulas_Settings.cpp:801
// src: PC_PDB_2019 0x1429f6db0: fCombatCoverBlindFireThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f6db0 and its atexit
// destructor 0x142b81210.
SettingT<GameSettingCollection> fCombatCoverBlindFireThreatenedBonus("fCombatCoverBlindFireThreatenedBonus", 0.5f);

// @f4 0x1429f6e90  shared/formulas/CombatAIFormulas_Settings.cpp:804
// src: PC_PDB_2019 0x1429f6e90: fCombatCoverBlindFireTimeMin. One definition, two functions: its dynamic initializer 0x1429f6e90 and its atexit
// destructor 0x142b81290.
SettingT<GameSettingCollection> fCombatCoverBlindFireTimeMin("fCombatCoverBlindFireTimeMin", 2.0f);

// @f4 0x1429f7d70  shared/formulas/CombatAIFormulas_Settings.cpp:718
// src: PC_PDB_2019 0x1429f7d70: fCombatCoverEdgeAimHeadingInnerAngleMid. One definition, two functions: its dynamic initializer 0x1429f7d70 and its atexit
// destructor 0x142b81b10.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingInnerAngleMid("fCombatCoverEdgeAimHeadingInnerAngleMid", 10.0f);

// @f4 0x1429f84e0  shared/formulas/CombatAIFormulas_Settings.cpp:868
// src: PC_PDB_2019 0x1429f84e0: fCombatCoverFlankRestrictionTime. One definition, two functions: its dynamic initializer 0x1429f84e0 and its atexit
// destructor 0x142b81f50.
SettingT<GameSettingCollection> fCombatCoverFlankRestrictionTime("fCombatCoverFlankRestrictionTime", 15.0f);

// @f4 0x1429f87f0  shared/formulas/CombatAIFormulas_Settings.cpp:862
// src: PC_PDB_2019 0x1429f87f0: fCombatCoverFlankThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f87f0 and its atexit
// destructor 0x142b82110.
SettingT<GameSettingCollection> fCombatCoverFlankThreatenedBonus("fCombatCoverFlankThreatenedBonus", 0.33f);

// @f4 0x1429f8860  shared/formulas/CombatAIFormulas_Settings.cpp:724
// src: PC_PDB_2019 0x1429f8860: fCombatCoverGoalHeuristicCoverRankMult. One definition, two functions: its dynamic initializer 0x1429f8860 and its atexit
// destructor 0x142b82150.
SettingT<GameSettingCollection> fCombatCoverGoalHeuristicCoverRankMult("fCombatCoverGoalHeuristicCoverRankMult", 32.0f);

// @f4 0x1429f90b0  shared/formulas/CombatAIFormulas_Settings.cpp:727
// src: PC_PDB_2019 0x1429f90b0: fCombatCoverMantleHeightDeltaAbove. One definition, two functions: its dynamic initializer 0x1429f90b0 and its atexit
// destructor 0x142b82610.
SettingT<GameSettingCollection> fCombatCoverMantleHeightDeltaAbove("fCombatCoverMantleHeightDeltaAbove", 64.0f);

// @f4 0x1429f93c0  shared/formulas/CombatAIFormulas_Settings.cpp:751
// src: PC_PDB_2019 0x1429f93c0: fCombatCoverMinimumRangeSize. One definition, two functions: its dynamic initializer 0x1429f93c0 and its atexit
// destructor 0x142b827d0.
SettingT<GameSettingCollection> fCombatCoverMinimumRangeSize("fCombatCoverMinimumRangeSize", 128.0f);

// @f4 0x1429f9660  shared/formulas/CombatAIFormulas_Settings.cpp:885
// src: PC_PDB_2019 0x1429f9660: fCombatCoverPairedRushDestinationRadius. One definition, two functions: its dynamic initializer 0x1429f9660 and its atexit
// destructor 0x142b82950.
SettingT<GameSettingCollection> fCombatCoverPairedRushDestinationRadius("fCombatCoverPairedRushDestinationRadius", 128.0f);

// @f4 0x1429fa310  shared/formulas/CombatAIFormulas_Settings.cpp:810
// src: PC_PDB_2019 0x1429fa310: fCombatCoverSearchTargetNearDelayChance. One definition, two functions: its dynamic initializer 0x1429fa310 and its atexit
// destructor 0x142b83090.
SettingT<GameSettingCollection> fCombatCoverSearchTargetNearDelayChance("fCombatCoverSearchTargetNearDelayChance", 0.5f);

// @f4 0x1429fa380  shared/formulas/CombatAIFormulas_Settings.cpp:811
// src: PC_PDB_2019 0x1429fa380: fCombatCoverSearchTargetNearDelayDistance. One definition, two functions: its dynamic initializer 0x1429fa380 and its atexit
// destructor 0x142b830d0.
SettingT<GameSettingCollection> fCombatCoverSearchTargetNearDelayDistance("fCombatCoverSearchTargetNearDelayDistance", 384.0f);

// @f4 0x1429fa4d0  shared/formulas/CombatAIFormulas_Settings.cpp:897
// src: PC_PDB_2019 0x1429fa4d0: fCombatCoverShuffleDistanceMax. One definition, two functions: its dynamic initializer 0x1429fa4d0 and its atexit
// destructor 0x142b83190.
SettingT<GameSettingCollection> fCombatCoverShuffleDistanceMax("fCombatCoverShuffleDistanceMax", 16.0f);

// @f4 0x1429fa5b0  shared/formulas/CombatAIFormulas_Settings.cpp:893
// src: PC_PDB_2019 0x1429fa5b0: fCombatCoverSuppressiveFireAttackTime. One definition, two functions: its dynamic initializer 0x1429fa5b0 and its atexit
// destructor 0x142b83210.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireAttackTime("fCombatCoverSuppressiveFireAttackTime", 1.0f);

// @f4 0x1429fa620  shared/formulas/CombatAIFormulas_Settings.cpp:889
// src: PC_PDB_2019 0x1429fa620: fCombatCoverSuppressiveFireMinTravelDistance. One definition, two functions: its dynamic initializer 0x1429fa620 and its atexit
// destructor 0x142b83250.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireMinTravelDistance("fCombatCoverSuppressiveFireMinTravelDistance", 192.0f);

// @f4 0x1429fa690  shared/formulas/CombatAIFormulas_Settings.cpp:892
// src: PC_PDB_2019 0x1429fa690: fCombatCoverSuppressiveFireSuppressingScoreMult. One definition, two functions: its dynamic initializer 0x1429fa690 and its atexit
// destructor 0x142b83290.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressingScoreMult("fCombatCoverSuppressiveFireSuppressingScoreMult", 0.25f);

// @f4 0x1429fa700  shared/formulas/CombatAIFormulas_Settings.cpp:891
// src: PC_PDB_2019 0x1429fa700: fCombatCoverSuppressiveFireSuppressorAngle. One definition, two functions: its dynamic initializer 0x1429fa700 and its atexit
// destructor 0x142b832d0.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorAngle("fCombatCoverSuppressiveFireSuppressorAngle", 30.0f);

// @f4 0x1429fa770  shared/formulas/CombatAIFormulas_Settings.cpp:890
// src: PC_PDB_2019 0x1429fa770: fCombatCoverSuppressiveFireSuppressorDistance. One definition, two functions: its dynamic initializer 0x1429fa770 and its atexit
// destructor 0x142b83310.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorDistance("fCombatCoverSuppressiveFireSuppressorDistance", 2560.0f);

// @f4 0x1429fa850  shared/formulas/CombatAIFormulas_Settings.cpp:894
// src: PC_PDB_2019 0x1429fa850: fCombatCoverSuppressiveFireSuppressorWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429fa850 and its atexit
// destructor 0x142b83390.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorWaitTimeMin("fCombatCoverSuppressiveFireSuppressorWaitTimeMin", 0.5f);

// @f4 0x1429fa8c0  shared/formulas/CombatAIFormulas_Settings.cpp:716
// src: PC_PDB_2019 0x1429fa8c0: fCombatCoverTypeSortDistance. One definition, two functions: its dynamic initializer 0x1429fa8c0 and its atexit
// destructor 0x142b833d0.
SettingT<GameSettingCollection> fCombatCoverTypeSortDistance("fCombatCoverTypeSortDistance", 32.0f);

// @f4 0x1429fa930  shared/formulas/CombatAIFormulas_Settings.cpp:898
// src: PC_PDB_2019 0x1429fa930: fCombatCoverUpdateTime. One definition, two functions: its dynamic initializer 0x1429fa930 and its atexit
// destructor 0x142b83410.
SettingT<GameSettingCollection> fCombatCoverUpdateTime("fCombatCoverUpdateTime", 0.5f);

// @f4 0x1429fa9a0  shared/formulas/CombatAIFormulas_Settings.cpp:774
// src: PC_PDB_2019 0x1429fa9a0: fCombatCoverWaitCheckLOSTime. One definition, two functions: its dynamic initializer 0x1429fa9a0 and its atexit
// destructor 0x142b83450.
SettingT<GameSettingCollection> fCombatCoverWaitCheckLOSTime("fCombatCoverWaitCheckLOSTime", 2.0f);

// @f4 0x1429faa10  shared/formulas/CombatAIFormulas_Settings.cpp:775
// src: PC_PDB_2019 0x1429faa10: fCombatCoverWaitLookOffsetDistance. One definition, two functions: its dynamic initializer 0x1429faa10 and its atexit
// destructor 0x142b83490.
SettingT<GameSettingCollection> fCombatCoverWaitLookOffsetDistance("fCombatCoverWaitLookOffsetDistance", 32.0f);

// @f4 0x1429faa80  shared/formulas/CombatAIFormulas_Settings.cpp:772
// src: PC_PDB_2019 0x1429faa80: fCombatCoverWaitReloadClipPercentage. One definition, two functions: its dynamic initializer 0x1429faa80 and its atexit
// destructor 0x142b834d0.
SettingT<GameSettingCollection> fCombatCoverWaitReloadClipPercentage("fCombatCoverWaitReloadClipPercentage", 0.75f);

// @f4 0x1429faaf0  shared/formulas/CombatAIFormulas_Settings.cpp:773
// src: PC_PDB_2019 0x1429faaf0: fCombatCoverWaitReloadTimeThreshold. One definition, two functions: its dynamic initializer 0x1429faaf0 and its atexit
// destructor 0x142b83510.
SettingT<GameSettingCollection> fCombatCoverWaitReloadTimeThreshold("fCombatCoverWaitReloadTimeThreshold", 2.5f);

// @f4 0x1429fab60  shared/formulas/CombatAIFormulas_Settings.cpp:769
// src: PC_PDB_2019 0x1429fab60: fCombatCoverWaitRetryTime. One definition, two functions: its dynamic initializer 0x1429fab60 and its atexit
// destructor 0x142b83550.
SettingT<GameSettingCollection> fCombatCoverWaitRetryTime("fCombatCoverWaitRetryTime", 0.25f);

// @f4 0x1429fac40  shared/formulas/CombatAIFormulas_Settings.cpp:767
// src: PC_PDB_2019 0x1429fac40: fCombatCoverWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429fac40 and its atexit
// destructor 0x142b835d0.
SettingT<GameSettingCollection> fCombatCoverWaitTimeMax("fCombatCoverWaitTimeMax", 6.0f);

// @f4 0x1429fad20  shared/formulas/CombatAIFormulas_Settings.cpp:765
// src: PC_PDB_2019 0x1429fad20: fCombatCoverWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429fad20 and its atexit
// destructor 0x142b83650.
SettingT<GameSettingCollection> fCombatCoverWaitTimeMin("fCombatCoverWaitTimeMin", 2.5f);

// @f4 0x1429fae00  shared/formulas/CombatAIFormulas_Settings.cpp:768
// src: PC_PDB_2019 0x1429fae00: fCombatCoverWaitTimeVariance. One definition, two functions: its dynamic initializer 0x1429fae00 and its atexit
// destructor 0x142b836d0.
SettingT<GameSettingCollection> fCombatCoverWaitTimeVariance("fCombatCoverWaitTimeVariance", 0.5f);

// @f4 0x1429fae70  shared/formulas/CombatAIFormulas_Settings.cpp:921
// src: PC_PDB_2019 0x1429fae70: fCombatCoveredPathAdvanceCheckDistance. One definition, two functions: its dynamic initializer 0x1429fae70 and its atexit
// destructor 0x142b83710.
SettingT<GameSettingCollection> fCombatCoveredPathAdvanceCheckDistance("fCombatCoveredPathAdvanceCheckDistance", 128.0f);

// @f4 0x1429faee0  shared/formulas/CombatAIFormulas_Settings.cpp:911
// src: PC_PDB_2019 0x1429faee0: fCombatCoveredPathAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429faee0 and its atexit
// destructor 0x142b83750.
SettingT<GameSettingCollection> fCombatCoveredPathAdvanceDistance("fCombatCoveredPathAdvanceDistance", 256.0f);

// @f4 0x1429faf50  shared/formulas/CombatAIFormulas_Settings.cpp:922
// src: PC_PDB_2019 0x1429faf50: fCombatCoveredPathAdvancePathCheckDistance. One definition, two functions: its dynamic initializer 0x1429faf50 and its atexit
// destructor 0x142b83790.
SettingT<GameSettingCollection> fCombatCoveredPathAdvancePathCheckDistance("fCombatCoveredPathAdvancePathCheckDistance", 32.0f);

// @f4 0x1429fafc0  shared/formulas/CombatAIFormulas_Settings.cpp:943
// src: PC_PDB_2019 0x1429fafc0: fCombatCoveredPathAimDistance. One definition, two functions: its dynamic initializer 0x1429fafc0 and its atexit
// destructor 0x142b837d0.
SettingT<GameSettingCollection> fCombatCoveredPathAimDistance("fCombatCoveredPathAimDistance", 384.0f);

// @f4 0x1429fb030  shared/formulas/CombatAIFormulas_Settings.cpp:927
// src: PC_PDB_2019 0x1429fb030: fCombatCoveredPathBacktrackAngle. One definition, two functions: its dynamic initializer 0x1429fb030 and its atexit
// destructor 0x142b83810.
SettingT<GameSettingCollection> fCombatCoveredPathBacktrackAngle("fCombatCoveredPathBacktrackAngle", 120.0f);

// @f4 0x1429fb0a0  shared/formulas/CombatAIFormulas_Settings.cpp:926
// src: PC_PDB_2019 0x1429fb0a0: fCombatCoveredPathBacktrackDistance. One definition, two functions: its dynamic initializer 0x1429fb0a0 and its atexit
// destructor 0x142b83850.
SettingT<GameSettingCollection> fCombatCoveredPathBacktrackDistance("fCombatCoveredPathBacktrackDistance", 64.0f);

// @f4 0x1429fc220  shared/formulas/CombatAIFormulas_Settings.cpp:447
// src: PC_PDB_2019 0x1429fc220: fCombatCrouchTimeMin. One definition, two functions: its dynamic initializer 0x1429fc220 and its atexit
// destructor 0x142b84250.
SettingT<GameSettingCollection> fCombatCrouchTimeMin("fCombatCrouchTimeMin", 3.0f);

// @f4 0x1429fc300  shared/formulas/CombatAIFormulas_Settings.cpp:1390
// src: PC_PDB_2019 0x1429fc300: fCombatDetectionAttackDuplicateTimeThreshold. One definition, two functions: its dynamic initializer 0x1429fc300 and its atexit
// destructor 0x142b842d0.
SettingT<GameSettingCollection> fCombatDetectionAttackDuplicateTimeThreshold("fCombatDetectionAttackDuplicateTimeThreshold", 1.0f);

// @f4 0x1429fd9c0  shared/formulas/CombatAIFormulas_Settings.cpp:1307
// src: PC_PDB_2019 0x1429fd9c0: fCombatEvadeMinDistanceMult. One definition, two functions: its dynamic initializer 0x1429fd9c0 and its atexit
// destructor 0x142b84fd0.
SettingT<GameSettingCollection> fCombatEvadeMinDistanceMult("fCombatEvadeMinDistanceMult", 0.5f);

// @f4 0x1429fdc60  shared/formulas/CombatAIFormulas_Settings.cpp:371
// src: PC_PDB_2019 0x1429fdc60: fCombatFallbackChanceMin. One definition, two functions: its dynamic initializer 0x1429fdc60 and its atexit
// destructor 0x142b85150.
SettingT<GameSettingCollection> fCombatFallbackChanceMin("fCombatFallbackChanceMin", 0.0f);

// @f4 0x1429fdf00  shared/formulas/CombatAIFormulas_Settings.cpp:377
// src: PC_PDB_2019 0x1429fdf00: fCombatFallbackWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429fdf00 and its atexit
// destructor 0x142b852d0.
SettingT<GameSettingCollection> fCombatFallbackWaitTimeMin("fCombatFallbackWaitTimeMin", 0.75f);

// @f4 0x1429fe830  shared/formulas/CombatAIFormulas_Settings.cpp:1779
// src: PC_PDB_2019 0x1429fe830: fCombatFindPartnerPathingScoreMult. One definition, two functions: its dynamic initializer 0x1429fe830 and its atexit
// destructor 0x142b85810.
SettingT<GameSettingCollection> fCombatFindPartnerPathingScoreMult("fCombatFindPartnerPathingScoreMult", 0.25f);

// @f4 0x1429ff0f0  shared/formulas/CombatAIFormulas_Settings.cpp:559
// src: PC_PDB_2019 0x1429ff0f0: fCombatFlankingDistractChanceMin. One definition, two functions: its dynamic initializer 0x1429ff0f0 and its atexit
// destructor 0x142b85d10.
SettingT<GameSettingCollection> fCombatFlankingDistractChanceMin("fCombatFlankingDistractChanceMin", 0.33f);

// @f4 0x1429ff160  shared/formulas/CombatAIFormulas_Settings.cpp:564
// src: PC_PDB_2019 0x1429ff160: fCombatFlankingDistractDistanceMax. One definition, two functions: its dynamic initializer 0x1429ff160 and its atexit
// destructor 0x142b85d50.
SettingT<GameSettingCollection> fCombatFlankingDistractDistanceMax("fCombatFlankingDistractDistanceMax", 512.0f);

// @f4 0x1429ffda0  shared/formulas/CombatAIFormulas_Settings.cpp:540
// src: PC_PDB_2019 0x1429ffda0: fCombatFlankingStepDistanceGoalMultMin. One definition, two functions: its dynamic initializer 0x1429ffda0 and its atexit
// destructor 0x142b86450.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceGoalMultMin("fCombatFlankingStepDistanceGoalMultMin", 0.1f);

// @f4 0x142a00190  shared/formulas/CombatAIFormulas_Settings.cpp:1235
// src: PC_PDB_2019 0x142a00190: fCombatFleeCoverDistanceMax. One definition, two functions: its dynamic initializer 0x142a00190 and its atexit
// destructor 0x142b86690.
SettingT<GameSettingCollection> fCombatFleeCoverDistanceMax("fCombatFleeCoverDistanceMax", 2048.0f);

// @f4 0x142a009e0  shared/formulas/CombatAIFormulas_Settings.cpp:997
// src: PC_PDB_2019 0x142a009e0: fCombatFlyingAttackTargetDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a009e0 and its atexit
// destructor 0x142b86b50.
SettingT<GameSettingCollection> fCombatFlyingAttackTargetDistanceThreshold("fCombatFlyingAttackTargetDistanceThreshold", 256.0f);

// @f4 0x142a00dd0  shared/formulas/CombatAIFormulas_Settings.cpp:1564
// src: PC_PDB_2019 0x142a00dd0: fCombatFollowTargetLeaderMatchSpeedTime. One definition, two functions: its dynamic initializer 0x142a00dd0 and its atexit
// destructor 0x142b86d90.
SettingT<GameSettingCollection> fCombatFollowTargetLeaderMatchSpeedTime("fCombatFollowTargetLeaderMatchSpeedTime", 1.0f);

// @f4 0x142a01620  shared/formulas/CombatAIFormulas_Settings.cpp:89
// src: PC_PDB_2019 0x142a01620: fCombatGroupMemberKilledGlanceTimeMax. One definition, two functions: its dynamic initializer 0x142a01620 and its atexit
// destructor 0x142b87250.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceTimeMax("fCombatGroupMemberKilledGlanceTimeMax", 0.67f);

// @f4 0x142a020a0  shared/formulas/CombatAIFormulas_Settings.cpp:981
// src: PC_PDB_2019 0x142a020a0: fCombatHoverStrafeMinHoverTime. One definition, two functions: its dynamic initializer 0x142a020a0 and its atexit
// destructor 0x142b87850.
SettingT<GameSettingCollection> fCombatHoverStrafeMinHoverTime("fCombatHoverStrafeMinHoverTime", 0.0f);

// @f4 0x142a02960  shared/formulas/CombatAIFormulas_Settings.cpp:1194
// src: PC_PDB_2019 0x142a02960: fCombatInventoryMinEquipTimeStaff. One definition, two functions: its dynamic initializer 0x142a02960 and its atexit
// destructor 0x142b87d50.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeStaff("fCombatInventoryMinEquipTimeStaff", 5.0f);

// @f4 0x142a02ff0  shared/formulas/CombatAIFormulas_Settings.cpp:1199
// src: PC_PDB_2019 0x142a02ff0: fCombatInventoryShieldEquipRange. One definition, two functions: its dynamic initializer 0x142a02ff0 and its atexit
// destructor 0x142b88110.
SettingT<GameSettingCollection> fCombatInventoryShieldEquipRange("fCombatInventoryShieldEquipRange", 256.0f);

// @f4 0x142a030d0  shared/formulas/CombatAIFormulas_Settings.cpp:1200
// src: PC_PDB_2019 0x142a030d0: fCombatInventoryTorchEquipRange. One definition, two functions: its dynamic initializer 0x142a030d0 and its atexit
// destructor 0x142b88190.
SettingT<GameSettingCollection> fCombatInventoryTorchEquipRange("fCombatInventoryTorchEquipRange", 256.0f);

// @f4 0x142a03140  shared/formulas/CombatAIFormulas_Settings.cpp:994
// src: PC_PDB_2019 0x142a03140: fCombatLandingAvoidActorRadius. One definition, two functions: its dynamic initializer 0x142a03140 and its atexit
// destructor 0x142b881d0.
SettingT<GameSettingCollection> fCombatLandingAvoidActorRadius("fCombatLandingAvoidActorRadius", 64.0f);

// @f4 0x142a03ae0  shared/formulas/CombatAIFormulas_Settings.cpp:1012
// src: PC_PDB_2019 0x142a03ae0: fCombatMagicDualCastChance. One definition, two functions: its dynamic initializer 0x142a03ae0 and its atexit
// destructor 0x142b88750.
SettingT<GameSettingCollection> fCombatMagicDualCastChance("fCombatMagicDualCastChance", 0.33f);

// @f4 0x142a03b50  shared/formulas/CombatAIFormulas_Settings.cpp:1011
// src: PC_PDB_2019 0x142a03b50: fCombatMagicDualCastInterruptTime. One definition, two functions: its dynamic initializer 0x142a03b50 and its atexit
// destructor 0x142b88790.
SettingT<GameSettingCollection> fCombatMagicDualCastInterruptTime("fCombatMagicDualCastInterruptTime", 2.5f);

// @f4 0x142a03bc0  shared/formulas/CombatAIFormulas_Settings.cpp:1014
// src: PC_PDB_2019 0x142a03bc0: fCombatMagicImmediateAimVariance. One definition, two functions: its dynamic initializer 0x142a03bc0 and its atexit
// destructor 0x142b887d0.
SettingT<GameSettingCollection> fCombatMagicImmediateAimVariance("fCombatMagicImmediateAimVariance", 0.5f);

// @f4 0x142a03c30  shared/formulas/CombatAIFormulas_Settings.cpp:1070
// src: PC_PDB_2019 0x142a03c30: fCombatMagicInvisibilityDistance. One definition, two functions: its dynamic initializer 0x142a03c30 and its atexit
// destructor 0x142b88810.
SettingT<GameSettingCollection> fCombatMagicInvisibilityDistance("fCombatMagicInvisibilityDistance", 1024.0f);

// @f4 0x142a04410  shared/formulas/CombatAIFormulas_Settings.cpp:1098
// src: PC_PDB_2019 0x142a04410: fCombatMagicUsePotionWaitTime. One definition, two functions: its dynamic initializer 0x142a04410 and its atexit
// destructor 0x142b88c90.
SettingT<GameSettingCollection> fCombatMagicUsePotionWaitTime("fCombatMagicUsePotionWaitTime", 3.0f);

// @f4 0x142a04480  shared/formulas/CombatAIFormulas_Settings.cpp:1038
// src: PC_PDB_2019 0x142a04480: fCombatMagicWardAttackRangeDistance. One definition, two functions: its dynamic initializer 0x142a04480 and its atexit
// destructor 0x142b88cd0.
SettingT<GameSettingCollection> fCombatMagicWardAttackRangeDistance("fCombatMagicWardAttackRangeDistance", 384.0f);

// @f4 0x142a05130  shared/formulas/CombatAIFormulas_Settings.cpp:473
// src: PC_PDB_2019 0x142a05130: fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle. One definition, two functions: its dynamic initializer 0x142a05130 and its atexit
// destructor 0x142b89410.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle("fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle", 1.0f);

// @f4 0x142a05280  shared/formulas/CombatAIFormulas_Settings.cpp:29
// src: PC_PDB_2019 0x142a05280: fCombatMaximumOptimalRangeMultMid. One definition, two functions: its dynamic initializer 0x142a05280 and its atexit
// destructor 0x142b894d0.
SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMid("fCombatMaximumOptimalRangeMultMid", 1.0f);

// @f4 0x142a052f0  shared/formulas/CombatAIFormulas_Settings.cpp:28
// src: PC_PDB_2019 0x142a052f0: fCombatMaximumOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x142a052f0 and its atexit
// destructor 0x142b89510.
SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMin("fCombatMaximumOptimalRangeMultMin", 0.67f);

// @f4 0x142a054b0  shared/formulas/CombatAIFormulas_Settings.cpp:152
// src: PC_PDB_2019 0x142a054b0: fCombatMeleeIdleTime. One definition, two functions: its dynamic initializer 0x142a054b0 and its atexit
// destructor 0x142b89610.
SettingT<GameSettingCollection> fCombatMeleeIdleTime("fCombatMeleeIdleTime", 0.25f);

// @f4 0x142a05600  shared/formulas/CombatAIFormulas_Settings.cpp:118
// src: PC_PDB_2019 0x142a05600: fCombatOffensiveBashChanceMax. One definition, two functions: its dynamic initializer 0x142a05600 and its atexit
// destructor 0x142b896d0.
SettingT<GameSettingCollection> fCombatOffensiveBashChanceMax("fCombatOffensiveBashChanceMax", 0.05f);

// @f4 0x142a05670  shared/formulas/CombatAIFormulas_Settings.cpp:117
// src: PC_PDB_2019 0x142a05670: fCombatOffensiveBashChanceMin. One definition, two functions: its dynamic initializer 0x142a05670 and its atexit
// destructor 0x142b89710.
SettingT<GameSettingCollection> fCombatOffensiveBashChanceMin("fCombatOffensiveBashChanceMin", 0.0f);

// @f4 0x142a057c0  shared/formulas/CombatAIFormulas_Settings.cpp:424
// src: PC_PDB_2019 0x142a057c0: fCombatOptimalActiveMinRangeMult. One definition, two functions: its dynamic initializer 0x142a057c0 and its atexit
// destructor 0x142b897d0.
SettingT<GameSettingCollection> fCombatOptimalActiveMinRangeMult("fCombatOptimalActiveMinRangeMult", 0.33f);

// @f4 0x142a05980  shared/formulas/CombatAIFormulas_Settings.cpp:418
// src: PC_PDB_2019 0x142a05980: fCombatOptimalActiveMinimumRangeMin. One definition, two functions: its dynamic initializer 0x142a05980 and its atexit
// destructor 0x142b898d0.
SettingT<GameSettingCollection> fCombatOptimalActiveMinimumRangeMin("fCombatOptimalActiveMinimumRangeMin", 384.0f);

// @f4 0x142a06be0  shared/formulas/CombatAIFormulas_Settings.cpp:1515
// src: PC_PDB_2019 0x142a06be0: fCombatPathingRefLocationUpdateTimeDistanceMax. One definition, two functions: its dynamic initializer 0x142a06be0 and its atexit
// destructor 0x142b8a350.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeDistanceMax("fCombatPathingRefLocationUpdateTimeDistanceMax", 4096.0f);

// @f4 0x142a06c50  shared/formulas/CombatAIFormulas_Settings.cpp:1514
// src: PC_PDB_2019 0x142a06c50: fCombatPathingRefLocationUpdateTimeDistanceMin. One definition, two functions: its dynamic initializer 0x142a06c50 and its atexit
// destructor 0x142b8a390.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeDistanceMin("fCombatPathingRefLocationUpdateTimeDistanceMin", 1024.0f);

// @f4 0x142a06d30  shared/formulas/CombatAIFormulas_Settings.cpp:1512
// src: PC_PDB_2019 0x142a06d30: fCombatPathingRefLocationUpdateTimeMin. One definition, two functions: its dynamic initializer 0x142a06d30 and its atexit
// destructor 0x142b8a410.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeMin("fCombatPathingRefLocationUpdateTimeMin", 0.25f);

// @f4 0x142a06e80  shared/formulas/CombatAIFormulas_Settings.cpp:1542
// src: PC_PDB_2019 0x142a06e80: fCombatPathingSpeedValueFastRun. One definition, two functions: its dynamic initializer 0x142a06e80 and its atexit
// destructor 0x142b8a4d0.
SettingT<GameSettingCollection> fCombatPathingSpeedValueFastRun("fCombatPathingSpeedValueFastRun", 2.25f);

// @f4 0x142a070b0  shared/formulas/CombatAIFormulas_Settings.cpp:1540
// src: PC_PDB_2019 0x142a070b0: fCombatPathingSpeedValueSlowRun. One definition, two functions: its dynamic initializer 0x142a070b0 and its atexit
// destructor 0x142b8a610.
SettingT<GameSettingCollection> fCombatPathingSpeedValueSlowRun("fCombatPathingSpeedValueSlowRun", 1.66f);

// @f4 0x142a07120  shared/formulas/CombatAIFormulas_Settings.cpp:1537
// src: PC_PDB_2019 0x142a07120: fCombatPathingSpeedValueWalk. One definition, two functions: its dynamic initializer 0x142a07120 and its atexit
// destructor 0x142b8a650.
SettingT<GameSettingCollection> fCombatPathingSpeedValueWalk("fCombatPathingSpeedValueWalk", 1.0f);

// @f4 0x142a07190  shared/formulas/CombatAIFormulas_Settings.cpp:1517
// src: PC_PDB_2019 0x142a07190: fCombatPathingStartRayCastPathDistance. One definition, two functions: its dynamic initializer 0x142a07190 and its atexit
// destructor 0x142b8a690.
SettingT<GameSettingCollection> fCombatPathingStartRayCastPathDistance("fCombatPathingStartRayCastPathDistance", 512.0f);

// @f4 0x142a07350  shared/formulas/CombatAIFormulas_Settings.cpp:1533
// src: PC_PDB_2019 0x142a07350: fCombatPathingStraightPathIntervalDistance. One definition, two functions: its dynamic initializer 0x142a07350 and its atexit
// destructor 0x142b8a790.
SettingT<GameSettingCollection> fCombatPathingStraightPathIntervalDistance("fCombatPathingStraightPathIntervalDistance", 32.0f);

// @f4 0x142a07eb0  shared/formulas/CombatAIFormulas_Settings.cpp:683
// src: PC_PDB_2019 0x142a07eb0: fCombatPositionAngleBuffer. One definition, two functions: its dynamic initializer 0x142a07eb0 and its atexit
// destructor 0x142b8ae10.
SettingT<GameSettingCollection> fCombatPositionAngleBuffer("fCombatPositionAngleBuffer", 0.25f);

// @f4 0x142a08230  shared/formulas/CombatAIFormulas_Settings.cpp:307
// src: PC_PDB_2019 0x142a08230: fCombatRangedBowAttackChanceLastAttackBonus. One definition, two functions: its dynamic initializer 0x142a08230 and its atexit
// destructor 0x142b8b010.
SettingT<GameSettingCollection> fCombatRangedBowAttackChanceLastAttackBonus("fCombatRangedBowAttackChanceLastAttackBonus", 0.5f);

// @f4 0x142a08540  shared/formulas/CombatAIFormulas_Settings.cpp:311
// src: PC_PDB_2019 0x142a08540: fCombatRangedBowAttackHoldTimeMinDistance. One definition, two functions: its dynamic initializer 0x142a08540 and its atexit
// destructor 0x142b8b1d0.
SettingT<GameSettingCollection> fCombatRangedBowAttackHoldTimeMinDistance("fCombatRangedBowAttackHoldTimeMinDistance", 256.0f);

// @f4 0x142a08700  shared/formulas/CombatAIFormulas_Settings.cpp:333
// src: PC_PDB_2019 0x142a08700: fCombatRangedGrenadeExplosionRadiusPower. One definition, two functions: its dynamic initializer 0x142a08700 and its atexit
// destructor 0x142b8b2d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeExplosionRadiusPower("fCombatRangedGrenadeExplosionRadiusPower", 0.25f);

// @f4 0x142a08f50  shared/formulas/CombatAIFormulas_Settings.cpp:339
// src: PC_PDB_2019 0x142a08f50: fCombatRangedGrenadeThrowChanceMultTimeMin. One definition, two functions: its dynamic initializer 0x142a08f50 and its atexit
// destructor 0x142b8b790.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultTimeMin("fCombatRangedGrenadeThrowChanceMultTimeMin", 7.5f);

// @f4 0x142a09030  shared/formulas/CombatAIFormulas_Settings.cpp:348
// src: PC_PDB_2019 0x142a09030: fCombatRangedGrenadeThrowGroupDelay. One definition, two functions: its dynamic initializer 0x142a09030 and its atexit
// destructor 0x142b8b810.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowGroupDelay("fCombatRangedGrenadeThrowGroupDelay", 5.0f);

// @f4 0x142a09110  shared/formulas/CombatAIFormulas_Settings.cpp:349
// src: PC_PDB_2019 0x142a09110: fCombatRangedGrenadeThrowUnreachableDelay. One definition, two functions: its dynamic initializer 0x142a09110 and its atexit
// destructor 0x142b8b890.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowUnreachableDelay("fCombatRangedGrenadeThrowUnreachableDelay", 2.5f);

// @f4 0x142a09ce0  shared/formulas/CombatAIFormulas_Settings.cpp:230
// src: PC_PDB_2019 0x142a09ce0: fCombatRangedGunBurstFireTimeMin. One definition, two functions: its dynamic initializer 0x142a09ce0 and its atexit
// destructor 0x142b8bf50.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMin("fCombatRangedGunBurstFireTimeMin", 0.67f);

// @f4 0x142a0a680  shared/formulas/CombatAIFormulas_Settings.cpp:219
// src: PC_PDB_2019 0x142a0a680: fCombatRangedGunFireWaitCrippledMultipleTimeMax. One definition, two functions: its dynamic initializer 0x142a0a680 and its atexit
// destructor 0x142b8c4d0.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitCrippledMultipleTimeMax("fCombatRangedGunFireWaitCrippledMultipleTimeMax", 2.0f);

// @f4 0x142a0a920  shared/formulas/CombatAIFormulas_Settings.cpp:221
// src: PC_PDB_2019 0x142a0a920: fCombatRangedGunFireWaitRecoilTimeMax. One definition, two functions: its dynamic initializer 0x142a0a920 and its atexit
// destructor 0x142b8c650.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMax("fCombatRangedGunFireWaitRecoilTimeMax", 1.5f);

// @f4 0x142a0a990  shared/formulas/CombatAIFormulas_Settings.cpp:220
// src: PC_PDB_2019 0x142a0a990: fCombatRangedGunFireWaitRecoilTimeMin. One definition, two functions: its dynamic initializer 0x142a0a990 and its atexit
// destructor 0x142b8c690.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMin("fCombatRangedGunFireWaitRecoilTimeMin", 0.0f);

// @f4 0x142a0aca0  shared/formulas/CombatAIFormulas_Settings.cpp:275
// src: PC_PDB_2019 0x142a0aca0: fCombatRangedGunReadyHeadingAngleMax. One definition, two functions: its dynamic initializer 0x142a0aca0 and its atexit
// destructor 0x142b8c850.
SettingT<GameSettingCollection> fCombatRangedGunReadyHeadingAngleMax("fCombatRangedGunReadyHeadingAngleMax", 45.0f);

// @f4 0x142a0b100  shared/formulas/CombatAIFormulas_Settings.cpp:280
// src: PC_PDB_2019 0x142a0b100: fCombatRangedGunReloadClipPercent. One definition, two functions: its dynamic initializer 0x142a0b100 and its atexit
// destructor 0x142b8cad0.
SettingT<GameSettingCollection> fCombatRangedGunReloadClipPercent("fCombatRangedGunReloadClipPercent", 0.67f);

// @f4 0x142a0b640  shared/formulas/CombatAIFormulas_Settings.cpp:245
// src: PC_PDB_2019 0x142a0b640: fCombatRangedGunSuppressionBurstFireTimeMid. One definition, two functions: its dynamic initializer 0x142a0b640 and its atexit
// destructor 0x142b8cdd0.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeMid("fCombatRangedGunSuppressionBurstFireTimeMid", 2.0f);

// @f4 0x142a0b800  shared/formulas/CombatAIFormulas_Settings.cpp:227
// src: PC_PDB_2019 0x142a0b800: fCombatRangedGunSuppressionFireWaitRecoilTimeMin. One definition, two functions: its dynamic initializer 0x142a0b800 and its atexit
// destructor 0x142b8ced0.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitRecoilTimeMin("fCombatRangedGunSuppressionFireWaitRecoilTimeMin", 0.0f);

// @f4 0x142a0be20  shared/formulas/CombatAIFormulas_Settings.cpp:409
// src: PC_PDB_2019 0x142a0be20: fCombatRangedMovementInitialDelayTime. One definition, two functions: its dynamic initializer 0x142a0be20 and its atexit
// destructor 0x142b8d250.
SettingT<GameSettingCollection> fCombatRangedMovementInitialDelayTime("fCombatRangedMovementInitialDelayTime", 0.01f);

// @f4 0x142a0c1a0  shared/formulas/CombatAIFormulas_Settings.cpp:320
// src: PC_PDB_2019 0x142a0c1a0: fCombatRangedThrowChanceMax. One definition, two functions: its dynamic initializer 0x142a0c1a0 and its atexit
// destructor 0x142b8d450.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMax("fCombatRangedThrowChanceMax", 0.1f);

// @f4 0x142a0cb40  shared/formulas/CombatAIFormulas_Settings.cpp:1425
// src: PC_PDB_2019 0x142a0cb40: fCombatSearchCheckDestinationDistanceMax. One definition, two functions: its dynamic initializer 0x142a0cb40 and its atexit
// destructor 0x142b8d9d0.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationDistanceMax("fCombatSearchCheckDestinationDistanceMax", 384.0f);

// @f4 0x142a0cbb0  shared/formulas/CombatAIFormulas_Settings.cpp:1424
// src: PC_PDB_2019 0x142a0cbb0: fCombatSearchCheckDestinationDistanceMid. One definition, two functions: its dynamic initializer 0x142a0cbb0 and its atexit
// destructor 0x142b8da10.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationDistanceMid("fCombatSearchCheckDestinationDistanceMid", 256.0f);

// @f4 0x142a0cc20  shared/formulas/CombatAIFormulas_Settings.cpp:1423
// src: PC_PDB_2019 0x142a0cc20: fCombatSearchCheckDestinationDistanceMin. One definition, two functions: its dynamic initializer 0x142a0cc20 and its atexit
// destructor 0x142b8da50.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationDistanceMin("fCombatSearchCheckDestinationDistanceMin", 128.0f);

// @f4 0x142a0cc90  shared/formulas/CombatAIFormulas_Settings.cpp:1427
// src: PC_PDB_2019 0x142a0cc90: fCombatSearchCheckDestinationTime. One definition, two functions: its dynamic initializer 0x142a0cc90 and its atexit
// destructor 0x142b8da90.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationTime("fCombatSearchCheckDestinationTime", 1.0f);

// @f4 0x142a0cde0  shared/formulas/CombatAIFormulas_Settings.cpp:1421
// src: PC_PDB_2019 0x142a0cde0: fCombatSearchCheckInterruptUpdateTime. One definition, two functions: its dynamic initializer 0x142a0cde0 and its atexit
// destructor 0x142b8db50.
SettingT<GameSettingCollection> fCombatSearchCheckInterruptUpdateTime("fCombatSearchCheckInterruptUpdateTime", 0.5f);

// @f4 0x142a0d0f0  shared/formulas/CombatAIFormulas_Settings.cpp:1429
// src: PC_PDB_2019 0x142a0d0f0: fCombatSearchFindPartnerDistance. One definition, two functions: its dynamic initializer 0x142a0d0f0 and its atexit
// destructor 0x142b8dd10.
SettingT<GameSettingCollection> fCombatSearchFindPartnerDistance("fCombatSearchFindPartnerDistance", 384.0f);

// @f4 0x142a0d400  shared/formulas/CombatAIFormulas_Settings.cpp:1445
// src: PC_PDB_2019 0x142a0d400: fCombatSearchLocationAttackHitRadius. One definition, two functions: its dynamic initializer 0x142a0d400 and its atexit
// destructor 0x142b8ded0.
SettingT<GameSettingCollection> fCombatSearchLocationAttackHitRadius("fCombatSearchLocationAttackHitRadius", 128.0f);

// @f4 0x142a0d550  shared/formulas/CombatAIFormulas_Settings.cpp:1459
// src: PC_PDB_2019 0x142a0d550: fCombatSearchLocationAttackLocationScore. One definition, two functions: its dynamic initializer 0x142a0d550 and its atexit
// destructor 0x142b8df90.
SettingT<GameSettingCollection> fCombatSearchLocationAttackLocationScore("fCombatSearchLocationAttackLocationScore", 60.0f);

// @f4 0x142a0dc50  shared/formulas/CombatAIFormulas_Settings.cpp:1442
// src: PC_PDB_2019 0x142a0dc50: fCombatSearchLocationInvestigateDistance. One definition, two functions: its dynamic initializer 0x142a0dc50 and its atexit
// destructor 0x142b8e390.
SettingT<GameSettingCollection> fCombatSearchLocationInvestigateDistance("fCombatSearchLocationInvestigateDistance", 256.0f);

// @f4 0x142a0dd30  shared/formulas/CombatAIFormulas_Settings.cpp:1438
// src: PC_PDB_2019 0x142a0dd30: fCombatSearchLocationLOSGoalHeuristic. One definition, two functions: its dynamic initializer 0x142a0dd30 and its atexit
// destructor 0x142b8e410.
SettingT<GameSettingCollection> fCombatSearchLocationLOSGoalHeuristic("fCombatSearchLocationLOSGoalHeuristic", 1536.0f);

// @f4 0x142a0dda0  shared/formulas/CombatAIFormulas_Settings.cpp:1457
// src: PC_PDB_2019 0x142a0dda0: fCombatSearchLocationLostTargetScore. One definition, two functions: its dynamic initializer 0x142a0dda0 and its atexit
// destructor 0x142b8e450.
SettingT<GameSettingCollection> fCombatSearchLocationLostTargetScore("fCombatSearchLocationLostTargetScore", 45.0f);

// @f4 0x142a0de80  shared/formulas/CombatAIFormulas_Settings.cpp:1467
// src: PC_PDB_2019 0x142a0de80: fCombatSearchLocationRemoveScoreThreshold. One definition, two functions: its dynamic initializer 0x142a0de80 and its atexit
// destructor 0x142b8e4d0.
SettingT<GameSettingCollection> fCombatSearchLocationRemoveScoreThreshold("fCombatSearchLocationRemoveScoreThreshold", -30.0f);

// @f4 0x142a0def0  shared/formulas/CombatAIFormulas_Settings.cpp:1465
// src: PC_PDB_2019 0x142a0def0: fCombatSearchLocationScoreMaxRadius. One definition, two functions: its dynamic initializer 0x142a0def0 and its atexit
// destructor 0x142b8e510.
SettingT<GameSettingCollection> fCombatSearchLocationScoreMaxRadius("fCombatSearchLocationScoreMaxRadius", 4096.0f);

// @f4 0x142a0df60  shared/formulas/CombatAIFormulas_Settings.cpp:1466
// src: PC_PDB_2019 0x142a0df60: fCombatSearchLocationScoreRadius. One definition, two functions: its dynamic initializer 0x142a0df60 and its atexit
// destructor 0x142b8e550.
SettingT<GameSettingCollection> fCombatSearchLocationScoreRadius("fCombatSearchLocationScoreRadius", 600.0f);

// @f4 0x142a0dfd0  shared/formulas/CombatAIFormulas_Settings.cpp:1460
// src: PC_PDB_2019 0x142a0dfd0: fCombatSearchLocationSearchCenterScore. One definition, two functions: its dynamic initializer 0x142a0dfd0 and its atexit
// destructor 0x142b8e590.
SettingT<GameSettingCollection> fCombatSearchLocationSearchCenterScore("fCombatSearchLocationSearchCenterScore", 20.0f);

// @f4 0x142a0e0b0  shared/formulas/CombatAIFormulas_Settings.cpp:1483
// src: PC_PDB_2019 0x142a0e0b0: fCombatSearchLookTime. One definition, two functions: its dynamic initializer 0x142a0e0b0 and its atexit
// destructor 0x142b8e610.
SettingT<GameSettingCollection> fCombatSearchLookTime("fCombatSearchLookTime", 1.0f);

// @f4 0x142a0e120  shared/formulas/CombatAIFormulas_Settings.cpp:1413
// src: PC_PDB_2019 0x142a0e120: fCombatSearchRadiusBufferDistance. One definition, two functions: its dynamic initializer 0x142a0e120 and its atexit
// destructor 0x142b8e650.
SettingT<GameSettingCollection> fCombatSearchRadiusBufferDistance("fCombatSearchRadiusBufferDistance", 256.0f);

// @f4 0x142a0e190  shared/formulas/CombatAIFormulas_Settings.cpp:1414
// src: PC_PDB_2019 0x142a0e190: fCombatSearchRadiusMemberDistance. One definition, two functions: its dynamic initializer 0x142a0e190 and its atexit
// destructor 0x142b8e690.
SettingT<GameSettingCollection> fCombatSearchRadiusMemberDistance("fCombatSearchRadiusMemberDistance", 4096.0f);

// @f4 0x142a0e350  shared/formulas/CombatAIFormulas_Settings.cpp:1477
// src: PC_PDB_2019 0x142a0e350: fCombatSearchStartKnownLocationTimeLimit. One definition, two functions: its dynamic initializer 0x142a0e350 and its atexit
// destructor 0x142b8e790.
SettingT<GameSettingCollection> fCombatSearchStartKnownLocationTimeLimit("fCombatSearchStartKnownLocationTimeLimit", 30.0f);

// @f4 0x142a0e3c0  shared/formulas/CombatAIFormulas_Settings.cpp:1417
// src: PC_PDB_2019 0x142a0e3c0: fCombatSearchStartWaitDistanceMax. One definition, two functions: its dynamic initializer 0x142a0e3c0 and its atexit
// destructor 0x142b8e7d0.
SettingT<GameSettingCollection> fCombatSearchStartWaitDistanceMax("fCombatSearchStartWaitDistanceMax", 1024.0f);

// @f4 0x142a0e430  shared/formulas/CombatAIFormulas_Settings.cpp:1416
// src: PC_PDB_2019 0x142a0e430: fCombatSearchStartWaitDistanceMin. One definition, two functions: its dynamic initializer 0x142a0e430 and its atexit
// destructor 0x142b8e810.
SettingT<GameSettingCollection> fCombatSearchStartWaitDistanceMin("fCombatSearchStartWaitDistanceMin", 256.0f);

// @f4 0x142a0e4a0  shared/formulas/CombatAIFormulas_Settings.cpp:1419
// src: PC_PDB_2019 0x142a0e4a0: fCombatSearchStartWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0e4a0 and its atexit
// destructor 0x142b8e850.
SettingT<GameSettingCollection> fCombatSearchStartWaitTimeMax("fCombatSearchStartWaitTimeMax", 1.0f);

// @f4 0x142a0e510  shared/formulas/CombatAIFormulas_Settings.cpp:1418
// src: PC_PDB_2019 0x142a0e510: fCombatSearchStartWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0e510 and its atexit
// destructor 0x142b8e890.
SettingT<GameSettingCollection> fCombatSearchStartWaitTimeMin("fCombatSearchStartWaitTimeMin", 0.25f);

// @f4 0x142a0e580  shared/formulas/CombatAIFormulas_Settings.cpp:1474
// src: PC_PDB_2019 0x142a0e580: fCombatSearchTakeCoverPeekTimeMax. One definition, two functions: its dynamic initializer 0x142a0e580 and its atexit
// destructor 0x142b8e8d0.
SettingT<GameSettingCollection> fCombatSearchTakeCoverPeekTimeMax("fCombatSearchTakeCoverPeekTimeMax", 3.0f);

// @f4 0x142a0e5f0  shared/formulas/CombatAIFormulas_Settings.cpp:1473
// src: PC_PDB_2019 0x142a0e5f0: fCombatSearchTakeCoverPeekTimeMin. One definition, two functions: its dynamic initializer 0x142a0e5f0 and its atexit
// destructor 0x142b8e910.
SettingT<GameSettingCollection> fCombatSearchTakeCoverPeekTimeMin("fCombatSearchTakeCoverPeekTimeMin", 2.0f);

// @f4 0x142a0e660  shared/formulas/CombatAIFormulas_Settings.cpp:1469
// src: PC_PDB_2019 0x142a0e660: fCombatSearchTakeCoverReactionTime. One definition, two functions: its dynamic initializer 0x142a0e660 and its atexit
// destructor 0x142b8e950.
SettingT<GameSettingCollection> fCombatSearchTakeCoverReactionTime("fCombatSearchTakeCoverReactionTime", 2.5f);

// @f4 0x142a0e6d0  shared/formulas/CombatAIFormulas_Settings.cpp:1470
// src: PC_PDB_2019 0x142a0e6d0: fCombatSearchTakeCoverSearchDistance. One definition, two functions: its dynamic initializer 0x142a0e6d0 and its atexit
// destructor 0x142b8e990.
SettingT<GameSettingCollection> fCombatSearchTakeCoverSearchDistance("fCombatSearchTakeCoverSearchDistance", 2048.0f);

// @f4 0x142a0e740  shared/formulas/CombatAIFormulas_Settings.cpp:1472
// src: PC_PDB_2019 0x142a0e740: fCombatSearchTakeCoverWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0e740 and its atexit
// destructor 0x142b8e9d0.
SettingT<GameSettingCollection> fCombatSearchTakeCoverWaitTimeMax("fCombatSearchTakeCoverWaitTimeMax", 3.0f);

// @f4 0x142a0e7b0  shared/formulas/CombatAIFormulas_Settings.cpp:1471
// src: PC_PDB_2019 0x142a0e7b0: fCombatSearchTakeCoverWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0e7b0 and its atexit
// destructor 0x142b8ea10.
SettingT<GameSettingCollection> fCombatSearchTakeCoverWaitTimeMin("fCombatSearchTakeCoverWaitTimeMin", 1.5f);

// @f4 0x142a0e820  shared/formulas/CombatAIFormulas_Settings.cpp:1405
// src: PC_PDB_2019 0x142a0e820: fCombatSearchUpdateTime. One definition, two functions: its dynamic initializer 0x142a0e820 and its atexit
// destructor 0x142b8ea50.
SettingT<GameSettingCollection> fCombatSearchUpdateTime("fCombatSearchUpdateTime", 1.0f);

// @f4 0x142a0e890  shared/formulas/CombatAIFormulas_Settings.cpp:1431
// src: PC_PDB_2019 0x142a0e890: fCombatSearchWanderDistance. One definition, two functions: its dynamic initializer 0x142a0e890 and its atexit
// destructor 0x142b8ea90.
SettingT<GameSettingCollection> fCombatSearchWanderDistance("fCombatSearchWanderDistance", 512.0f);

// @f4 0x142a0e900  shared/formulas/CombatAIFormulas_Settings.cpp:1432
// src: PC_PDB_2019 0x142a0e900: fCombatSearchWanderFindPartnerDistance. One definition, two functions: its dynamic initializer 0x142a0e900 and its atexit
// destructor 0x142b8ead0.
SettingT<GameSettingCollection> fCombatSearchWanderFindPartnerDistance("fCombatSearchWanderFindPartnerDistance", 384.0f);

// @f4 0x142a0e970  shared/formulas/CombatAIFormulas_Settings.cpp:955
// src: PC_PDB_2019 0x142a0e970: fCombatSharedPathMeetPartnerFollowPathMinimumLength. One definition, two functions: its dynamic initializer 0x142a0e970 and its atexit
// destructor 0x142b8eb10.
SettingT<GameSettingCollection> fCombatSharedPathMeetPartnerFollowPathMinimumLength("fCombatSharedPathMeetPartnerFollowPathMinimumLength", 256.0f);

// @f4 0x142a0e9e0  shared/formulas/CombatAIFormulas_Settings.cpp:956
// src: PC_PDB_2019 0x142a0e9e0: fCombatSharedPathMeetPartnerStartPathDistance. One definition, two functions: its dynamic initializer 0x142a0e9e0 and its atexit
// destructor 0x142b8eb50.
SettingT<GameSettingCollection> fCombatSharedPathMeetPartnerStartPathDistance("fCombatSharedPathMeetPartnerStartPathDistance", 96.0f);

// @f4 0x142a0ea50  shared/formulas/CombatAIFormulas_Settings.cpp:949
// src: PC_PDB_2019 0x142a0ea50: fCombatSharedPathPartnerFollowDistance. One definition, two functions: its dynamic initializer 0x142a0ea50 and its atexit
// destructor 0x142b8eb90.
SettingT<GameSettingCollection> fCombatSharedPathPartnerFollowDistance("fCombatSharedPathPartnerFollowDistance", 64.0f);

// @f4 0x142a0eac0  shared/formulas/CombatAIFormulas_Settings.cpp:950
// src: PC_PDB_2019 0x142a0eac0: fCombatSharedPathPartnerFollowSearchDistanceMult. One definition, two functions: its dynamic initializer 0x142a0eac0 and its atexit
// destructor 0x142b8ebd0.
SettingT<GameSettingCollection> fCombatSharedPathPartnerFollowSearchDistanceMult("fCombatSharedPathPartnerFollowSearchDistanceMult", 1.5f);

// @f4 0x142a0eb30  shared/formulas/CombatAIFormulas_Settings.cpp:951
// src: PC_PDB_2019 0x142a0eb30: fCombatSharedPathPartnerSearchDistanceMult. One definition, two functions: its dynamic initializer 0x142a0eb30 and its atexit
// destructor 0x142b8ec10.
SettingT<GameSettingCollection> fCombatSharedPathPartnerSearchDistanceMult("fCombatSharedPathPartnerSearchDistanceMult", 1.5f);

// @f4 0x142a0eba0  shared/formulas/CombatAIFormulas_Settings.cpp:952
// src: PC_PDB_2019 0x142a0eba0: fCombatSharedPathStartPartnerDistance. One definition, two functions: its dynamic initializer 0x142a0eba0 and its atexit
// destructor 0x142b8ec50.
SettingT<GameSettingCollection> fCombatSharedPathStartPartnerDistance("fCombatSharedPathStartPathPartnerDistance", 256.0f);

// @f4 0x142a0ec10  shared/formulas/CombatAIFormulas_Settings.cpp:953
// src: PC_PDB_2019 0x142a0ec10: fCombatSharedPathStartPartnerPathDistance. One definition, two functions: its dynamic initializer 0x142a0ec10 and its atexit
// destructor 0x142b8ec90.
SettingT<GameSettingCollection> fCombatSharedPathStartPartnerPathDistance("fCombatSharedPathStartPartnerPathDistance", 128.0f);

// @f4 0x142a0ec80  shared/formulas/CombatAIFormulas_Settings.cpp:954
// src: PC_PDB_2019 0x142a0ec80: fCombatSharedPathUpdatePartnerTime. One definition, two functions: its dynamic initializer 0x142a0ec80 and its atexit
// destructor 0x142b8ecd0.
SettingT<GameSettingCollection> fCombatSharedPathUpdatePartnerTime("fCombatSharedPathUpdatePartnerTime", 0.25f);

// @f4 0x142a0ecf0  shared/formulas/CombatAIFormulas_Settings.cpp:1102
// src: PC_PDB_2019 0x142a0ecf0: fCombatShoutHeadTrackingAngleMovingMult. One definition, two functions: its dynamic initializer 0x142a0ecf0 and its atexit
// destructor 0x142b8ed10.
SettingT<GameSettingCollection> fCombatShoutHeadTrackingAngleMovingMult("fCombatShoutHeadTrackingAngleMovingMult", 0.5f);

// @f4 0x142a0ed60  shared/formulas/CombatAIFormulas_Settings.cpp:1101
// src: PC_PDB_2019 0x142a0ed60: fCombatShoutHeadTrackingAngleMult. One definition, two functions: its dynamic initializer 0x142a0ed60 and its atexit
// destructor 0x142b8ed50.
SettingT<GameSettingCollection> fCombatShoutHeadTrackingAngleMult("fCombatShoutHeadTrackingAngleMult", 0.9f);

// @f4 0x142a0edd0  shared/formulas/CombatAIFormulas_Settings.cpp:1106
// src: PC_PDB_2019 0x142a0edd0: fCombatShoutLongRecoveryTime. One definition, two functions: its dynamic initializer 0x142a0edd0 and its atexit
// destructor 0x142b8ed90.
SettingT<GameSettingCollection> fCombatShoutLongRecoveryTime("fCombatShoutLongRecoveryTime", 60.0f);

// @f4 0x142a0ee40  shared/formulas/CombatAIFormulas_Settings.cpp:1103
// src: PC_PDB_2019 0x142a0ee40: fCombatShoutMaxHeadTrackingAngle. One definition, two functions: its dynamic initializer 0x142a0ee40 and its atexit
// destructor 0x142b8edd0.
SettingT<GameSettingCollection> fCombatShoutMaxHeadTrackingAngle("fCombatShoutMaxHeadTrackingAngle", 180.0f);

// @f4 0x142a0eeb0  shared/formulas/CombatAIFormulas_Settings.cpp:1104
// src: PC_PDB_2019 0x142a0eeb0: fCombatShoutReleaseTime. One definition, two functions: its dynamic initializer 0x142a0eeb0 and its atexit
// destructor 0x142b8ee10.
SettingT<GameSettingCollection> fCombatShoutReleaseTime("fCombatShoutReleaseTime", 0.5f);

// @f4 0x142a0ef20  shared/formulas/CombatAIFormulas_Settings.cpp:1105
// src: PC_PDB_2019 0x142a0ef20: fCombatShoutShortRecoveryTime. One definition, two functions: its dynamic initializer 0x142a0ef20 and its atexit
// destructor 0x142b8ee50.
SettingT<GameSettingCollection> fCombatShoutShortRecoveryTime("fCombatShoutShortRecoveryTime", 10.0f);

// @f4 0x142a0ef90  shared/formulas/CombatAIFormulas_Settings.cpp:148
// src: PC_PDB_2019 0x142a0ef90: fCombatSpecialAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a0ef90 and its atexit
// destructor 0x142b8ee90.
SettingT<GameSettingCollection> fCombatSpecialAttackChanceMax("fCombatSpecialAttackChanceMax", 1.0f);

// @f4 0x142a0f000  shared/formulas/CombatAIFormulas_Settings.cpp:147
// src: PC_PDB_2019 0x142a0f000: fCombatSpecialAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a0f000 and its atexit
// destructor 0x142b8eed0.
SettingT<GameSettingCollection> fCombatSpecialAttackChanceMin("fCombatSpecialAttackChanceMin", 0.0f);

// @f4 0x142a0f070  shared/formulas/CombatAIFormulas_Settings.cpp:149
// src: PC_PDB_2019 0x142a0f070: fCombatSpecialAttackDelayTime. One definition, two functions: its dynamic initializer 0x142a0f070 and its atexit
// destructor 0x142b8ef10.
SettingT<GameSettingCollection> fCombatSpecialAttackDelayTime("fCombatSpecialAttackDelayTime", 5.0f);

// @f4 0x142a0f0e0  shared/formulas/CombatAIFormulas_Settings.cpp:1358
// src: PC_PDB_2019 0x142a0f0e0: fCombatStealthPointAttackedMaxValue. One definition, two functions: its dynamic initializer 0x142a0f0e0 and its atexit
// destructor 0x142b8ef50.
SettingT<GameSettingCollection> fCombatStealthPointAttackedMaxValue("fCombatStealthPointAttackedMaxValue", 65.0f);

// @f4 0x142a0f150  shared/formulas/CombatAIFormulas_Settings.cpp:1360
// src: PC_PDB_2019 0x142a0f150: fCombatStealthPointDetectedEventMaxValue. One definition, two functions: its dynamic initializer 0x142a0f150 and its atexit
// destructor 0x142b8ef90.
SettingT<GameSettingCollection> fCombatStealthPointDetectedEventMaxValue("fCombatStealthPointDetectedEventMaxValue", 80.0f);

// @f4 0x142a0f1c0  shared/formulas/CombatAIFormulas_Settings.cpp:1357
// src: PC_PDB_2019 0x142a0f1c0: fCombatStealthPointDetectionSoundThresholdRadius. One definition, two functions: its dynamic initializer 0x142a0f1c0 and its atexit
// destructor 0x142b8efd0.
SettingT<GameSettingCollection> fCombatStealthPointDetectionSoundThresholdRadius("fCombatStealthPointDetectionSoundThresholdRadius", 512.0f);

// @f4 0x142a0f230  shared/formulas/CombatAIFormulas_Settings.cpp:1367
// src: PC_PDB_2019 0x142a0f230: fCombatStealthPointDrainSoundMult. One definition, two functions: its dynamic initializer 0x142a0f230 and its atexit
// destructor 0x142b8f010.
SettingT<GameSettingCollection> fCombatStealthPointDrainSoundMult("fCombatStealthPointDrainSoundMult", 1.5f);

// @f4 0x142a0f2a0  shared/formulas/CombatAIFormulas_Settings.cpp:1366
// src: PC_PDB_2019 0x142a0f2a0: fCombatStealthPointDrainVisualMult. One definition, two functions: its dynamic initializer 0x142a0f2a0 and its atexit
// destructor 0x142b8f050.
SettingT<GameSettingCollection> fCombatStealthPointDrainVisualMult("fCombatStealthPointDrainVisualMult", 3.0f);

// @f4 0x142a0f310  shared/formulas/CombatAIFormulas_Settings.cpp:1359
// src: PC_PDB_2019 0x142a0f310: fCombatStealthPointKilledMaxValue. One definition, two functions: its dynamic initializer 0x142a0f310 and its atexit
// destructor 0x142b8f090.
SettingT<GameSettingCollection> fCombatStealthPointKilledMaxValue("fCombatStealthPointKilledMaxValue", 50.0f);

// @f4 0x142a0f380  shared/formulas/CombatAIFormulas_Settings.cpp:1373
// src: PC_PDB_2019 0x142a0f380: fCombatStealthPointLOSSoundValueThreshold. One definition, two functions: its dynamic initializer 0x142a0f380 and its atexit
// destructor 0x142b8f0d0.
SettingT<GameSettingCollection> fCombatStealthPointLOSSoundValueThreshold("fCombatStealthPointLOSSoundValueThreshold", 50.0f);

// @f4 0x142a0f460  shared/formulas/CombatAIFormulas_Settings.cpp:1363
// src: PC_PDB_2019 0x142a0f460: fCombatStealthPointRegenAlertDelayTime. One definition, two functions: its dynamic initializer 0x142a0f460 and its atexit
// destructor 0x142b8f150.
SettingT<GameSettingCollection> fCombatStealthPointRegenAlertDelayTime("fCombatStealthPointRegenAlertDelayTime", 10.0f);

// @f4 0x142a0f4d0  shared/formulas/CombatAIFormulas_Settings.cpp:1368
// src: PC_PDB_2019 0x142a0f4d0: fCombatStealthPointRegenAlertMult. One definition, two functions: its dynamic initializer 0x142a0f4d0 and its atexit
// destructor 0x142b8f190.
SettingT<GameSettingCollection> fCombatStealthPointRegenAlertMult("fCombatStealthPointRegenAlertMult", 20.0f);

// @f4 0x142a0f540  shared/formulas/CombatAIFormulas_Settings.cpp:1361
// src: PC_PDB_2019 0x142a0f540: fCombatStealthPointRegenAttackedDelayTime. One definition, two functions: its dynamic initializer 0x142a0f540 and its atexit
// destructor 0x142b8f1d0.
SettingT<GameSettingCollection> fCombatStealthPointRegenAttackedDelayTime("fCombatStealthPointRegenAttackedDelayTime", 20.0f);

// @f4 0x142a0f5b0  shared/formulas/CombatAIFormulas_Settings.cpp:1362
// src: PC_PDB_2019 0x142a0f5b0: fCombatStealthPointRegenDetectedEventDelayTime. One definition, two functions: its dynamic initializer 0x142a0f5b0 and its atexit
// destructor 0x142b8f210.
SettingT<GameSettingCollection> fCombatStealthPointRegenDetectedEventDelayTime("fCombatStealthPointRegenDetectedEventDelayTime", 12.5f);

// @f4 0x142a0f620  shared/formulas/CombatAIFormulas_Settings.cpp:1369
// src: PC_PDB_2019 0x142a0f620: fCombatStealthPointRegenHostileMult. One definition, two functions: its dynamic initializer 0x142a0f620 and its atexit
// destructor 0x142b8f250.
SettingT<GameSettingCollection> fCombatStealthPointRegenHostileMult("fCombatStealthPointRegenHostileMult", 10.0f);

// @f4 0x142a0f690  shared/formulas/CombatAIFormulas_Settings.cpp:1364
// src: PC_PDB_2019 0x142a0f690: fCombatStealthPointRegenLostDelayTime. One definition, two functions: its dynamic initializer 0x142a0f690 and its atexit
// destructor 0x142b8f290.
SettingT<GameSettingCollection> fCombatStealthPointRegenLostDelayTime("fCombatStealthPointRegenLostDelayTime", 1.0f);

// @f4 0x142a0f700  shared/formulas/CombatAIFormulas_Settings.cpp:1370
// src: PC_PDB_2019 0x142a0f700: fCombatStealthPointRegenLostMult. One definition, two functions: its dynamic initializer 0x142a0f700 and its atexit
// destructor 0x142b8f2d0.
SettingT<GameSettingCollection> fCombatStealthPointRegenLostMult("fCombatStealthPointRegenLostMult", 10.0f);

// @f4 0x142a0f7e0  shared/formulas/CombatAIFormulas_Settings.cpp:1365
// src: PC_PDB_2019 0x142a0f7e0: fCombatStealthPointRegenSearchLocationDelayTime. One definition, two functions: its dynamic initializer 0x142a0f7e0 and its atexit
// destructor 0x142b8f350.
SettingT<GameSettingCollection> fCombatStealthPointRegenSearchLocationDelayTime("fCombatStealthPointRegenSearchLocationDelayTime", 30.0f);

// @f4 0x142a0f850  shared/formulas/CombatAIFormulas_Settings.cpp:1372
// src: PC_PDB_2019 0x142a0f850: fCombatStealthPointSoundThreshold. One definition, two functions: its dynamic initializer 0x142a0f850 and its atexit
// destructor 0x142b8f390.
SettingT<GameSettingCollection> fCombatStealthPointSoundThreshold("fCombatStealthPointSoundThreshold", 20.0f);

// @f4 0x142a0f8c0  shared/formulas/CombatAIFormulas_Settings.cpp:433
// src: PC_PDB_2019 0x142a0f8c0: fCombatStrafeChanceMax. One definition, two functions: its dynamic initializer 0x142a0f8c0 and its atexit
// destructor 0x142b8f3d0.
SettingT<GameSettingCollection> fCombatStrafeChanceMax("fCombatStrafeChanceMax", 1.0f);

// @f4 0x142a0f930  shared/formulas/CombatAIFormulas_Settings.cpp:432
// src: PC_PDB_2019 0x142a0f930: fCombatStrafeChanceMin. One definition, two functions: its dynamic initializer 0x142a0f930 and its atexit
// destructor 0x142b8f410.
SettingT<GameSettingCollection> fCombatStrafeChanceMin("fCombatStrafeChanceMin", 0.0f);

// @f4 0x142a0f9a0  shared/formulas/CombatAIFormulas_Settings.cpp:434
// src: PC_PDB_2019 0x142a0f9a0: fCombatStrafeChanceTargetAimBonus. One definition, two functions: its dynamic initializer 0x142a0f9a0 and its atexit
// destructor 0x142b8f450.
SettingT<GameSettingCollection> fCombatStrafeChanceTargetAimBonus("fCombatStrafeChanceTargetAimBonus", 0.25f);

// @f4 0x142a0fa10  shared/formulas/CombatAIFormulas_Settings.cpp:435
// src: PC_PDB_2019 0x142a0fa10: fCombatStrafeChanceTargetAimCone. One definition, two functions: its dynamic initializer 0x142a0fa10 and its atexit
// destructor 0x142b8f490.
SettingT<GameSettingCollection> fCombatStrafeChanceTargetAimCone("fCombatStrafeChanceTargetAimCone", 2.5f);

// @f4 0x142a0faf0  shared/formulas/CombatAIFormulas_Settings.cpp:437
// src: PC_PDB_2019 0x142a0faf0: fCombatStrafeCrouchDistanceMax. One definition, two functions: its dynamic initializer 0x142a0faf0 and its atexit
// destructor 0x142b8f510.
SettingT<GameSettingCollection> fCombatStrafeCrouchDistanceMax("fCombatStrafeCrouchDistanceMax", 192.0f);

// @f4 0x142a0fbd0  shared/formulas/CombatAIFormulas_Settings.cpp:439
// src: PC_PDB_2019 0x142a0fbd0: fCombatStrafeDelayTimeMin. One definition, two functions: its dynamic initializer 0x142a0fbd0 and its atexit
// destructor 0x142b8f590.
SettingT<GameSettingCollection> fCombatStrafeDelayTimeMin("fCombatStrafeDelayTimeMin", 0.5f);

// @f4 0x142a0fc40  shared/formulas/CombatAIFormulas_Settings.cpp:429
// src: PC_PDB_2019 0x142a0fc40: fCombatStrafeDistanceMax. One definition, two functions: its dynamic initializer 0x142a0fc40 and its atexit
// destructor 0x142b8f5d0.
SettingT<GameSettingCollection> fCombatStrafeDistanceMax("fCombatStrafeDistanceMax", 384.0f);

// @f4 0x142a0fcb0  shared/formulas/CombatAIFormulas_Settings.cpp:428
// src: PC_PDB_2019 0x142a0fcb0: fCombatStrafeDistanceMin. One definition, two functions: its dynamic initializer 0x142a0fcb0 and its atexit
// destructor 0x142b8f610.
SettingT<GameSettingCollection> fCombatStrafeDistanceMin("fCombatStrafeDistanceMin", 64.0f);

// @f4 0x142a0fd90  shared/formulas/CombatAIFormulas_Settings.cpp:438
// src: PC_PDB_2019 0x142a0fd90: fCombatStrafeMinDistanceRadiusMult. One definition, two functions: its dynamic initializer 0x142a0fd90 and its atexit
// destructor 0x142b8f690.
SettingT<GameSettingCollection> fCombatStrafeMinDistanceRadiusMult("fCombatStrafeMinDistanceRadiusMult", 3.0f);

// @f4 0x142a10030  shared/formulas/CombatAIFormulas_Settings.cpp:1758
// src: PC_PDB_2019 0x142a10030: fCombatSuppressiveFireFallbackDistance. One definition, two functions: its dynamic initializer 0x142a10030 and its atexit
// destructor 0x142b8f810.
SettingT<GameSettingCollection> fCombatSuppressiveFireFallbackDistance("fCombatSuppressiveFireFallbackDistance", 384.0f);

// @f4 0x142a102d0  shared/formulas/CombatAIFormulas_Settings.cpp:1752
// src: PC_PDB_2019 0x142a102d0: fCombatSuppressiveFireReloadImmediateScoreMult. One definition, two functions: its dynamic initializer 0x142a102d0 and its atexit
// destructor 0x142b8f990.
SettingT<GameSettingCollection> fCombatSuppressiveFireReloadImmediateScoreMult("fCombatSuppressiveFireReloadImmediateScoreMult", 0.1f);

// @f4 0x142a10340  shared/formulas/CombatAIFormulas_Settings.cpp:1751
// src: PC_PDB_2019 0x142a10340: fCombatSuppressiveFireReloadScoreMult. One definition, two functions: its dynamic initializer 0x142a10340 and its atexit
// destructor 0x142b8f9d0.
SettingT<GameSettingCollection> fCombatSuppressiveFireReloadScoreMult("fCombatSuppressiveFireReloadScoreMult", 0.5f);

// @f4 0x142a103b0  shared/formulas/CombatAIFormulas_Settings.cpp:1747
// src: PC_PDB_2019 0x142a103b0: fCombatSuppressiveFireScoreAngle. One definition, two functions: its dynamic initializer 0x142a103b0 and its atexit
// destructor 0x142b8fa10.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreAngle("fCombatSuppressiveFireScoreAngle", 30.0f);

// @f4 0x142a10490  shared/formulas/CombatAIFormulas_Settings.cpp:1745
// src: PC_PDB_2019 0x142a10490: fCombatSuppressiveFireScoreDistance. One definition, two functions: its dynamic initializer 0x142a10490 and its atexit
// destructor 0x142b8fa90.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreDistance("fCombatSuppressiveFireScoreDistance", 1024.0f);

// @f4 0x142a10500  shared/formulas/CombatAIFormulas_Settings.cpp:1746
// src: PC_PDB_2019 0x142a10500: fCombatSuppressiveFireScoreDistanceMax. One definition, two functions: its dynamic initializer 0x142a10500 and its atexit
// destructor 0x142b8fad0.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreDistanceMax("fCombatSuppressiveFireScoreDistanceMax", 16.0f);

// @f4 0x142a10570  shared/formulas/CombatAIFormulas_Settings.cpp:1753
// src: PC_PDB_2019 0x142a10570: fCombatSuppressiveFireScoreSelf. One definition, two functions: its dynamic initializer 0x142a10570 and its atexit
// destructor 0x142b8fb10.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreSelf("fCombatSuppressiveFireScoreSelf", 0.05f);

// @f4 0x142a105e0  shared/formulas/CombatAIFormulas_Settings.cpp:1744
// src: PC_PDB_2019 0x142a105e0: fCombatSuppressiveFireThreatDistance. One definition, two functions: its dynamic initializer 0x142a105e0 and its atexit
// destructor 0x142b8fb50.
SettingT<GameSettingCollection> fCombatSuppressiveFireThreatDistance("fCombatSuppressiveFireThreatDistance", 256.0f);

// @f4 0x142a10650  shared/formulas/CombatAIFormulas_Settings.cpp:396
// src: PC_PDB_2019 0x142a10650: fCombatSurroundDistanceMax. One definition, two functions: its dynamic initializer 0x142a10650 and its atexit
// destructor 0x142b8fb90.
SettingT<GameSettingCollection> fCombatSurroundDistanceMax("fCombatSurroundDistanceMax", 384.0f);

// @f4 0x142a106c0  shared/formulas/CombatAIFormulas_Settings.cpp:395
// src: PC_PDB_2019 0x142a106c0: fCombatSurroundDistanceMin. One definition, two functions: its dynamic initializer 0x142a106c0 and its atexit
// destructor 0x142b8fbd0.
SettingT<GameSettingCollection> fCombatSurroundDistanceMin("fCombatSurroundDistanceMin", 128.0f);

// @f4 0x142a107a0  shared/formulas/CombatAIFormulas_Settings.cpp:45
// src: PC_PDB_2019 0x142a107a0: fCombatTargetEngagedLastSeenTimeMax. One definition, two functions: its dynamic initializer 0x142a107a0 and its atexit
// destructor 0x142b8fc50.
SettingT<GameSettingCollection> fCombatTargetEngagedLastSeenTimeMax("fCombatTargetEngagedLastSeenTimeMax", 8.0f);

// @f4 0x142a108f0  shared/formulas/CombatAIFormulas_Settings.cpp:674
// src: PC_PDB_2019 0x142a108f0: fCombatTargetLocationCurrentReservationDistanceMult. One definition, two functions: its dynamic initializer 0x142a108f0 and its atexit
// destructor 0x142b8fd10.
SettingT<GameSettingCollection> fCombatTargetLocationCurrentReservationDistanceMult("fCombatTargetLocationCurrentReservationDistanceMult", 0.75f);

// @f4 0x142a10ce0  shared/formulas/CombatAIFormulas_Settings.cpp:47
// src: PC_PDB_2019 0x142a10ce0: fCombatTargetRecentlySeenTime. One definition, two functions: its dynamic initializer 0x142a10ce0 and its atexit
// destructor 0x142b8ff50.
SettingT<GameSettingCollection> fCombatTargetRecentlySeenTime("fCombatTargetRecentlySeenTime", 15.0f);

// @f4 0x142a10d50  shared/formulas/CombatAIFormulas_Settings.cpp:72
// src: PC_PDB_2019 0x142a10d50: fCombatTargetRefValidMinDistance. One definition, two functions: its dynamic initializer 0x142a10d50 and its atexit
// destructor 0x142b8ff90.
SettingT<GameSettingCollection> fCombatTargetRefValidMinDistance("fCombatTargetRefValidMinDistance", 256.0f);

// @f4 0x142a10ea0  shared/formulas/CombatAIFormulas_Settings.cpp:1696
// src: PC_PDB_2019 0x142a10ea0: fCombatTargetSelectorDistanceHeightMult. One definition, two functions: its dynamic initializer 0x142a10ea0 and its atexit
// destructor 0x142b90050.
SettingT<GameSettingCollection> fCombatTargetSelectorDistanceHeightMult("fCombatTargetSelectorDistanceHeightMult", 2.0f);

// @f4 0x142a10f10  shared/formulas/CombatAIFormulas_Settings.cpp:1695
// src: PC_PDB_2019 0x142a10f10: fCombatTargetSelectorDistanceMax. One definition, two functions: its dynamic initializer 0x142a10f10 and its atexit
// destructor 0x142b90090.
SettingT<GameSettingCollection> fCombatTargetSelectorDistanceMax("fCombatTargetSelectorDistanceMax", 4096.0f);

// @f4 0x142a10f80  shared/formulas/CombatAIFormulas_Settings.cpp:1728
// src: PC_PDB_2019 0x142a10f80: fCombatTargetSelectorFocusTargetDistance. One definition, two functions: its dynamic initializer 0x142a10f80 and its atexit
// destructor 0x142b900d0.
SettingT<GameSettingCollection> fCombatTargetSelectorFocusTargetDistance("fCombatTargetSelectorFocusTargetDistance", 512.0f);

// @f4 0x142a10ff0  shared/formulas/CombatAIFormulas_Settings.cpp:1727
// src: PC_PDB_2019 0x142a10ff0: fCombatTargetSelectorFocusTargetLastAttackTime. One definition, two functions: its dynamic initializer 0x142a10ff0 and its atexit
// destructor 0x142b90110.
SettingT<GameSettingCollection> fCombatTargetSelectorFocusTargetLastAttackTime("fCombatTargetSelectorFocusTargetLastAttackTime", 5.0f);

// @f4 0x142a11060  shared/formulas/CombatAIFormulas_Settings.cpp:1689
// src: PC_PDB_2019 0x142a11060: fCombatTargetSelectorLastAttackTimeLimit. One definition, two functions: its dynamic initializer 0x142a11060 and its atexit
// destructor 0x142b90150.
SettingT<GameSettingCollection> fCombatTargetSelectorLastAttackTimeLimit("fCombatTargetSelectorLastAttackTimeLimit", 5.0f);

// @f4 0x142a110d0  shared/formulas/CombatAIFormulas_Settings.cpp:1690
// src: PC_PDB_2019 0x142a110d0: fCombatTargetSelectorLastKnownTimeLimit. One definition, two functions: its dynamic initializer 0x142a110d0 and its atexit
// destructor 0x142b90190.
SettingT<GameSettingCollection> fCombatTargetSelectorLastKnownTimeLimit("fCombatTargetSelectorLastKnownTimeLimit", 1.0f);

// @f4 0x142a11140  shared/formulas/CombatAIFormulas_Settings.cpp:1691
// src: PC_PDB_2019 0x142a11140: fCombatTargetSelectorLastKnownTimeMax. One definition, two functions: its dynamic initializer 0x142a11140 and its atexit
// destructor 0x142b901d0.
SettingT<GameSettingCollection> fCombatTargetSelectorLastKnownTimeMax("fCombatTargetSelectorLastKnownTimeMax", 120.0f);

// @f4 0x142a111b0  shared/formulas/CombatAIFormulas_Settings.cpp:1688
// src: PC_PDB_2019 0x142a111b0: fCombatTargetSelectorLastSuspectedTimeLimit. One definition, two functions: its dynamic initializer 0x142a111b0 and its atexit
// destructor 0x142b90210.
SettingT<GameSettingCollection> fCombatTargetSelectorLastSuspectedTimeLimit("fCombatTargetSelectorLastSuspectedTimeLimit", 30.0f);

// @f4 0x142a11220  shared/formulas/CombatAIFormulas_Settings.cpp:1684
// src: PC_PDB_2019 0x142a11220: fCombatTargetSelectorOptimalRangeMult. One definition, two functions: its dynamic initializer 0x142a11220 and its atexit
// destructor 0x142b90250.
SettingT<GameSettingCollection> fCombatTargetSelectorOptimalRangeMult("fCombatTargetSelectorOptimalRangeMult", 0.5f);

// @f4 0x142a11290  shared/formulas/CombatAIFormulas_Settings.cpp:1685
// src: PC_PDB_2019 0x142a11290: fCombatTargetSelectorOptimalRangeOffset. One definition, two functions: its dynamic initializer 0x142a11290 and its atexit
// destructor 0x142b90290.
SettingT<GameSettingCollection> fCombatTargetSelectorOptimalRangeOffset("fCombatTargetSelectorOptimalRangeOffset", 384.0f);

// @f4 0x142a11300  shared/formulas/CombatAIFormulas_Settings.cpp:1687
// src: PC_PDB_2019 0x142a11300: fCombatTargetSelectorRecentLOSTimeLimit. One definition, two functions: its dynamic initializer 0x142a11300 and its atexit
// destructor 0x142b902d0.
SettingT<GameSettingCollection> fCombatTargetSelectorRecentLOSTimeLimit("fCombatTargetSelectorRecentLOSTimeLimit", 2.0f);

// @f4 0x142a11370  shared/formulas/CombatAIFormulas_Settings.cpp:1692
// src: PC_PDB_2019 0x142a11370: fCombatTargetSelectorScore360LOS. One definition, two functions: its dynamic initializer 0x142a11370 and its atexit
// destructor 0x142b90310.
SettingT<GameSettingCollection> fCombatTargetSelectorScore360LOS("fCombatTargetSelectorScore360LOS", 1000.0f);

// @f4 0x142a113e0  shared/formulas/CombatAIFormulas_Settings.cpp:1693
// src: PC_PDB_2019 0x142a113e0: fCombatTargetSelectorScoreCurrentTarget. One definition, two functions: its dynamic initializer 0x142a113e0 and its atexit
// destructor 0x142b90350.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreCurrentTarget("fCombatTargetSelectorScoreCurrentTarget", 100.0f);

// @f4 0x142a116f0  shared/formulas/CombatAIFormulas_Settings.cpp:1700
// src: PC_PDB_2019 0x142a116f0: fCombatTargetSelectorScoreTargetClose. One definition, two functions: its dynamic initializer 0x142a116f0 and its atexit
// destructor 0x142b90510.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetClose("fCombatTargetSelectorScoreTargetClose", 50.0f);

// @f4 0x142a117d0  shared/formulas/CombatAIFormulas_Settings.cpp:1733
// src: PC_PDB_2019 0x142a117d0: fCombatTargetSelectorScoreTargetDying. One definition, two functions: its dynamic initializer 0x142a117d0 and its atexit
// destructor 0x142b90590.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetDying("fCombatTargetSelectorScoreTargetDying", -500.0f);

// @f4 0x142a11ae0  shared/formulas/CombatAIFormulas_Settings.cpp:1730
// src: PC_PDB_2019 0x142a11ae0: fCombatTargetSelectorScoreTargetUnreachable. One definition, two functions: its dynamic initializer 0x142a11ae0 and its atexit
// destructor 0x142b90750.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetUnreachable("fCombatTargetSelectorScoreTargetUnreachable", -2000.0f);

// @f4 0x142a11b50  shared/formulas/CombatAIFormulas_Settings.cpp:1721
// src: PC_PDB_2019 0x142a11b50: fCombatTargetSelectorScoreThreatPercent1. One definition, two functions: its dynamic initializer 0x142a11b50 and its atexit
// destructor 0x142b90790.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent1("fCombatTargetSelectorScoreThreatPercent1", -500.0f);

// @f4 0x142a11bc0  shared/formulas/CombatAIFormulas_Settings.cpp:1722
// src: PC_PDB_2019 0x142a11bc0: fCombatTargetSelectorScoreThreatPercent2. One definition, two functions: its dynamic initializer 0x142a11bc0 and its atexit
// destructor 0x142b907d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent2("fCombatTargetSelectorScoreThreatPercent2", -250.0f);

// @f4 0x142a11c30  shared/formulas/CombatAIFormulas_Settings.cpp:1723
// src: PC_PDB_2019 0x142a11c30: fCombatTargetSelectorScoreThreatPercent3. One definition, two functions: its dynamic initializer 0x142a11c30 and its atexit
// destructor 0x142b90810.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent3("fCombatTargetSelectorScoreThreatPercent3", 0.0f);

// @f4 0x142a11ca0  shared/formulas/CombatAIFormulas_Settings.cpp:1724
// src: PC_PDB_2019 0x142a11ca0: fCombatTargetSelectorScoreThreatPercent4. One definition, two functions: its dynamic initializer 0x142a11ca0 and its atexit
// destructor 0x142b90850.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent4("fCombatTargetSelectorScoreThreatPercent4", 150.0f);

// @f4 0x142a11d10  shared/formulas/CombatAIFormulas_Settings.cpp:1725
// src: PC_PDB_2019 0x142a11d10: fCombatTargetSelectorScoreThreatPercent5. One definition, two functions: its dynamic initializer 0x142a11d10 and its atexit
// destructor 0x142b90890.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent5("fCombatTargetSelectorScoreThreatPercent5", 250.0f);

// @f4 0x142a11d80  shared/formulas/CombatAIFormulas_Settings.cpp:1736
// src: PC_PDB_2019 0x142a11d80: fCombatTargetSelectorScoreUndetected. One definition, two functions: its dynamic initializer 0x142a11d80 and its atexit
// destructor 0x142b908d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreUndetected("fCombatTargetSelectorScoreUndetected", -100000.0f);

// @f4 0x142a11df0  shared/formulas/CombatAIFormulas_Settings.cpp:1694
// src: PC_PDB_2019 0x142a11df0: fCombatTargetSelectorScoreWeaponType. One definition, two functions: its dynamic initializer 0x142a11df0 and its atexit
// destructor 0x142b90910.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreWeaponType("fCombatTargetSelectorScoreWeaponType", 100.0f);

// @f4 0x142a11e60  shared/formulas/CombatAIFormulas_Settings.cpp:1683
// src: PC_PDB_2019 0x142a11e60: fCombatTargetSelectorSwitchedUpdateTime. One definition, two functions: its dynamic initializer 0x142a11e60 and its atexit
// destructor 0x142b90950.
SettingT<GameSettingCollection> fCombatTargetSelectorSwitchedUpdateTime("fCombatTargetSelectorSwitchedUpdateTime", 3.0f);

// @f4 0x142a11ed0  shared/formulas/CombatAIFormulas_Settings.cpp:1707
// src: PC_PDB_2019 0x142a11ed0: fCombatTargetSelectorTargetBehindLastAttackTime. One definition, two functions: its dynamic initializer 0x142a11ed0 and its atexit
// destructor 0x142b90990.
SettingT<GameSettingCollection> fCombatTargetSelectorTargetBehindLastAttackTime("fCombatTargetSelectorTargetBehindLastAttackTime", 5.0f);

// @f4 0x142a11f40  shared/formulas/CombatAIFormulas_Settings.cpp:1699
// src: PC_PDB_2019 0x142a11f40: fCombatTargetSelectorTargetCloseDistance. One definition, two functions: its dynamic initializer 0x142a11f40 and its atexit
// destructor 0x142b909d0.
SettingT<GameSettingCollection> fCombatTargetSelectorTargetCloseDistance("fCombatTargetSelectorTargetCloseDistance", 256.0f);

// @f4 0x142a11fb0  shared/formulas/CombatAIFormulas_Settings.cpp:1702
// src: PC_PDB_2019 0x142a11fb0: fCombatTargetSelectorTargetDirectionCone. One definition, two functions: its dynamic initializer 0x142a11fb0 and its atexit
// destructor 0x142b90a10.
SettingT<GameSettingCollection> fCombatTargetSelectorTargetDirectionCone("fCombatTargetSelectorTargetDirectionCone", 120.0f);

// @f4 0x142a12020  shared/formulas/CombatAIFormulas_Settings.cpp:1713
// src: PC_PDB_2019 0x142a12020: fCombatTargetSelectorThreatDistanceMax. One definition, two functions: its dynamic initializer 0x142a12020 and its atexit
// destructor 0x142b90a50.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMax("fCombatTargetSelectorThreatDistanceMax", 3072.0f);

// @f4 0x142a12090  shared/formulas/CombatAIFormulas_Settings.cpp:1712
// src: PC_PDB_2019 0x142a12090: fCombatTargetSelectorThreatDistanceMin. One definition, two functions: its dynamic initializer 0x142a12090 and its atexit
// destructor 0x142b90a90.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMin("fCombatTargetSelectorThreatDistanceMin", 1536.0f);

// @f4 0x142a12100  shared/formulas/CombatAIFormulas_Settings.cpp:1715
// src: PC_PDB_2019 0x142a12100: fCombatTargetSelectorThreatDistanceMultMax. One definition, two functions: its dynamic initializer 0x142a12100 and its atexit
// destructor 0x142b90ad0.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMultMax("fCombatTargetSelectorThreatDistanceMultMax", 0.25f);

// @f4 0x142a12170  shared/formulas/CombatAIFormulas_Settings.cpp:1714
// src: PC_PDB_2019 0x142a12170: fCombatTargetSelectorThreatDistanceMultMin. One definition, two functions: its dynamic initializer 0x142a12170 and its atexit
// destructor 0x142b90b10.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMultMin("fCombatTargetSelectorThreatDistanceMultMin", 1.0f);

// @f4 0x142a121e0  shared/formulas/CombatAIFormulas_Settings.cpp:1711
// src: PC_PDB_2019 0x142a121e0: fCombatTargetSelectorThreatEngagedDistanceOffset. One definition, two functions: its dynamic initializer 0x142a121e0 and its atexit
// destructor 0x142b90b50.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatEngagedDistanceOffset("fCombatTargetSelectorThreatEngagedDistanceOffset", 768.0f);

// @f4 0x142a12250  shared/formulas/CombatAIFormulas_Settings.cpp:1716
// src: PC_PDB_2019 0x142a12250: fCombatTargetSelectorThreatPercent1. One definition, two functions: its dynamic initializer 0x142a12250 and its atexit
// destructor 0x142b90b90.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent1("fCombatTargetSelectorThreatPercent1", 0.01f);

// @f4 0x142a122c0  shared/formulas/CombatAIFormulas_Settings.cpp:1717
// src: PC_PDB_2019 0x142a122c0: fCombatTargetSelectorThreatPercent2. One definition, two functions: its dynamic initializer 0x142a122c0 and its atexit
// destructor 0x142b90bd0.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent2("fCombatTargetSelectorThreatPercent2", 0.05f);

// @f4 0x142a12330  shared/formulas/CombatAIFormulas_Settings.cpp:1718
// src: PC_PDB_2019 0x142a12330: fCombatTargetSelectorThreatPercent3. One definition, two functions: its dynamic initializer 0x142a12330 and its atexit
// destructor 0x142b90c10.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent3("fCombatTargetSelectorThreatPercent3", 0.1f);

// @f4 0x142a123a0  shared/formulas/CombatAIFormulas_Settings.cpp:1719
// src: PC_PDB_2019 0x142a123a0: fCombatTargetSelectorThreatPercent4. One definition, two functions: its dynamic initializer 0x142a123a0 and its atexit
// destructor 0x142b90c50.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent4("fCombatTargetSelectorThreatPercent4", 0.25f);

// @f4 0x142a12410  shared/formulas/CombatAIFormulas_Settings.cpp:1720
// src: PC_PDB_2019 0x142a12410: fCombatTargetSelectorThreatPercent5. One definition, two functions: its dynamic initializer 0x142a12410 and its atexit
// destructor 0x142b90c90.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent5("fCombatTargetSelectorThreatPercent5", 0.5f);

// @f4 0x142a12480  shared/formulas/CombatAIFormulas_Settings.cpp:1710
// src: PC_PDB_2019 0x142a12480: fCombatTargetSelectorThreatPercentMemberHealthMultMax. One definition, two functions: its dynamic initializer 0x142a12480 and its atexit
// destructor 0x142b90cd0.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercentMemberHealthMultMax("fCombatTargetSelectorThreatPercentMemberHealthMultMax", 0.33f);

// @f4 0x142a124f0  shared/formulas/CombatAIFormulas_Settings.cpp:1709
// src: PC_PDB_2019 0x142a124f0: fCombatTargetSelectorThreatPercentMemberHealthMultMin. One definition, two functions: its dynamic initializer 0x142a124f0 and its atexit
// destructor 0x142b90d10.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercentMemberHealthMultMin("fCombatTargetSelectorThreatPercentMemberHealthMultMin", 0.1f);

// @f4 0x142a12560  shared/formulas/CombatAIFormulas_Settings.cpp:1682
// src: PC_PDB_2019 0x142a12560: fCombatTargetSelectorUpdateTime. One definition, two functions: its dynamic initializer 0x142a12560 and its atexit
// destructor 0x142b90d50.
SettingT<GameSettingCollection> fCombatTargetSelectorUpdateTime("fCombatTargetSelectorUpdateTime", 1.0f);

// @f4 0x142a125d0  shared/formulas/CombatAIFormulas_Settings.cpp:49
// src: PC_PDB_2019 0x142a125d0: fCombatTargetThreatenedDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a125d0 and its atexit
// destructor 0x142b90d90.
SettingT<GameSettingCollection> fCombatTargetThreatenedDistanceThreshold("fCombatTargetThreatenedDistanceThreshold", 512.0f);

// @f4 0x142a12640  shared/formulas/CombatAIFormulas_Settings.cpp:48
// src: PC_PDB_2019 0x142a12640: fCombatTargetValidLastSeenTime. One definition, two functions: its dynamic initializer 0x142a12640 and its atexit
// destructor 0x142b90dd0.
SettingT<GameSettingCollection> fCombatTargetValidLastSeenTime("fCombatTargetValidLastSeenTime", 60.0f);

// @f4 0x142a126b0  shared/formulas/CombatAIFormulas_Settings.cpp:51
// src: PC_PDB_2019 0x142a126b0: fCombatTargetVisibilityDecayRate. One definition, two functions: its dynamic initializer 0x142a126b0 and its atexit
// destructor 0x142b90e10.
SettingT<GameSettingCollection> fCombatTargetVisibilityDecayRate("fCombatTargetVisibilityDecayRate", 0.1f);

// @f4 0x142a12720  shared/formulas/CombatAIFormulas_Settings.cpp:50
// src: PC_PDB_2019 0x142a12720: fCombatTargetVisibilityGrowthRate. One definition, two functions: its dynamic initializer 0x142a12720 and its atexit
// destructor 0x142b90e50.
SettingT<GameSettingCollection> fCombatTargetVisibilityGrowthRate("fCombatTargetVisibilityGrowthRate", 0.15f);

// @f4 0x142a12790  shared/formulas/CombatAIFormulas_Settings.cpp:1323
// src: PC_PDB_2019 0x142a12790: fCombatThreatAnticipateTime. One definition, two functions: its dynamic initializer 0x142a12790 and its atexit
// destructor 0x142b90e90.
SettingT<GameSettingCollection> fCombatThreatAnticipateTime("fCombatThreatAnticipateTime", 1.0f);

// @f4 0x142a12800  shared/formulas/CombatAIFormulas_Settings.cpp:1326
// src: PC_PDB_2019 0x142a12800: fCombatThreatBufferRadius. One definition, two functions: its dynamic initializer 0x142a12800 and its atexit
// destructor 0x142b90ed0.
SettingT<GameSettingCollection> fCombatThreatBufferRadius("fCombatThreatBufferRadius", 16.0f);

// @f4 0x142a12870  shared/formulas/CombatAIFormulas_Settings.cpp:1319
// src: PC_PDB_2019 0x142a12870: fCombatThreatCacheVelocityTime. One definition, two functions: its dynamic initializer 0x142a12870 and its atexit
// destructor 0x142b90f10.
SettingT<GameSettingCollection> fCombatThreatCacheVelocityTime("fCombatThreatCacheVelocityTime", 0.33f);

// @f4 0x142a128e0  shared/formulas/CombatAIFormulas_Settings.cpp:1328
// src: PC_PDB_2019 0x142a128e0: fCombatThreatCheckLocationTime. One definition, two functions: its dynamic initializer 0x142a128e0 and its atexit
// destructor 0x142b90f50.
SettingT<GameSettingCollection> fCombatThreatCheckLocationTime("fCombatThreatCheckLocationTime", 3.0f);

// @f4 0x142a12950  shared/formulas/CombatAIFormulas_Settings.cpp:1327
// src: PC_PDB_2019 0x142a12950: fCombatThreatCollisionMaximumMoveTime. One definition, two functions: its dynamic initializer 0x142a12950 and its atexit
// destructor 0x142b90f90.
SettingT<GameSettingCollection> fCombatThreatCollisionMaximumMoveTime("fCombatThreatCollisionMaximumMoveTime", 0.5f);

// @f4 0x142a129c0  shared/formulas/CombatAIFormulas_Settings.cpp:1335
// src: PC_PDB_2019 0x142a129c0: fCombatThreatDangerousObjectHealth. One definition, two functions: its dynamic initializer 0x142a129c0 and its atexit
// destructor 0x142b90fd0.
SettingT<GameSettingCollection> fCombatThreatDangerousObjectHealth("fCombatThreatDangerousObjectHealth", 30.0f);

// @f4 0x142a12a30  shared/formulas/CombatAIFormulas_Settings.cpp:1342
// src: PC_PDB_2019 0x142a12a30: fCombatThreatExplosionDetectionDistance. One definition, two functions: its dynamic initializer 0x142a12a30 and its atexit
// destructor 0x142b91010.
SettingT<GameSettingCollection> fCombatThreatExplosionDetectionDistance("fCombatThreatExplosionDetectionDistance", 384.0f);

// @f4 0x142a12aa0  shared/formulas/CombatAIFormulas_Settings.cpp:1339
// src: PC_PDB_2019 0x142a12aa0: fCombatThreatExplosionExpireTime. One definition, two functions: its dynamic initializer 0x142a12aa0 and its atexit
// destructor 0x142b91050.
SettingT<GameSettingCollection> fCombatThreatExplosionExpireTime("fCombatThreatExplosionExpireTime", 1.0f);

// @f4 0x142a12b10  shared/formulas/CombatAIFormulas_Settings.cpp:1340
// src: PC_PDB_2019 0x142a12b10: fCombatThreatExplosionMinimumDamage. One definition, two functions: its dynamic initializer 0x142a12b10 and its atexit
// destructor 0x142b91090.
SettingT<GameSettingCollection> fCombatThreatExplosionMinimumDamage("fCombatThreatExplosionMinimumDamage", 20.0f);

// @f4 0x142a12d40  shared/formulas/CombatAIFormulas_Settings.cpp:1344
// src: PC_PDB_2019 0x142a12d40: fCombatThreatLOFMaxLength. One definition, two functions: its dynamic initializer 0x142a12d40 and its atexit
// destructor 0x142b911d0.
SettingT<GameSettingCollection> fCombatThreatLOFMaxLength("fCombatThreatLOFMaxLength", 4096.0f);

// @f4 0x142a12f00  shared/formulas/CombatAIFormulas_Settings.cpp:1324
// src: PC_PDB_2019 0x142a12f00: fCombatThreatMissedThreatAnticipateTime. One definition, two functions: its dynamic initializer 0x142a12f00 and its atexit
// destructor 0x142b912d0.
SettingT<GameSettingCollection> fCombatThreatMissedThreatAnticipateTime("fCombatThreatMissedThreatAnticipateTime", 0.25f);

// @f4 0x142a12f70  shared/formulas/CombatAIFormulas_Settings.cpp:1325
// src: PC_PDB_2019 0x142a12f70: fCombatThreatMissedThreatRadius. One definition, two functions: its dynamic initializer 0x142a12f70 and its atexit
// destructor 0x142b91310.
SettingT<GameSettingCollection> fCombatThreatMissedThreatRadius("fCombatThreatMissedThreatRadius", 64.0f);

// @f4 0x142a13050  shared/formulas/CombatAIFormulas_Settings.cpp:1336
// src: PC_PDB_2019 0x142a13050: fCombatThreatProjectileMaxDistance. One definition, two functions: its dynamic initializer 0x142a13050 and its atexit
// destructor 0x142b91390.
SettingT<GameSettingCollection> fCombatThreatProjectileMaxDistance("fCombatThreatProjectileMaxDistance", 8192.0f);

// @f4 0x142a130c0  shared/formulas/CombatAIFormulas_Settings.cpp:1331
// src: PC_PDB_2019 0x142a130c0: fCombatThreatSetupPathAnticipateTime. One definition, two functions: its dynamic initializer 0x142a130c0 and its atexit
// destructor 0x142b913d0.
SettingT<GameSettingCollection> fCombatThreatSetupPathAnticipateTime("fCombatThreatSetupPathAnticipateTime", 0.5f);

// @f4 0x142a13130  shared/formulas/CombatAIFormulas_Settings.cpp:1332
// src: PC_PDB_2019 0x142a13130: fCombatThreatSetupPathAvoidNodeCost. One definition, two functions: its dynamic initializer 0x142a13130 and its atexit
// destructor 0x142b91410.
SettingT<GameSettingCollection> fCombatThreatSetupPathAvoidNodeCost("fCombatThreatSetupPathAvoidNodeCost", 1.5f);

// @f4 0x142a13210  shared/formulas/CombatAIFormulas_Settings.cpp:1329
// src: PC_PDB_2019 0x142a13210: fCombatThreatSetupPathStartTime. One definition, two functions: its dynamic initializer 0x142a13210 and its atexit
// destructor 0x142b91490.
SettingT<GameSettingCollection> fCombatThreatSetupPathStartTime("fCombatThreatSetupPathStartTime", 0.25f);

// @f4 0x142a13280  shared/formulas/CombatAIFormulas_Settings.cpp:1333
// src: PC_PDB_2019 0x142a13280: fCombatThreatTimedExplosionLength. One definition, two functions: its dynamic initializer 0x142a13280 and its atexit
// destructor 0x142b914d0.
SettingT<GameSettingCollection> fCombatThreatTimedExplosionLength("fCombatThreatTimedExplosionLength", 7.5f);

// @f4 0x142a132f0  shared/formulas/CombatAIFormulas_Settings.cpp:1322
// src: PC_PDB_2019 0x142a132f0: fCombatThreatUpdateTimeMax. One definition, two functions: its dynamic initializer 0x142a132f0 and its atexit
// destructor 0x142b91510.
SettingT<GameSettingCollection> fCombatThreatUpdateTimeMax("fCombatThreatUpdateTimeMax", 0.25f);

// @f4 0x142a13440  shared/formulas/CombatAIFormulas_Settings.cpp:1674
// src: PC_PDB_2019 0x142a13440: fCombatUnreachableTargetCheckTime. One definition, two functions: its dynamic initializer 0x142a13440 and its atexit
// destructor 0x142b915d0.
SettingT<GameSettingCollection> fCombatUnreachableTargetCheckTime("fCombatUnreachableTargetCheckTime", 1.0f);

// @f4 0x142a134b0  shared/formulas/CombatAIFormulas_Settings.cpp:1675
// src: PC_PDB_2019 0x142a134b0: fCombatUnreachableTargetCurrentScoreMult. One definition, two functions: its dynamic initializer 0x142a134b0 and its atexit
// destructor 0x142b91610.
SettingT<GameSettingCollection> fCombatUnreachableTargetCurrentScoreMult("fCombatUnreachableTargetCurrentScoreMult", 2.0f);

// @f4 0x142a13520  shared/formulas/CombatAIFormulas_Settings.cpp:1676
// src: PC_PDB_2019 0x142a13520: fCombatUnreachableTargetPlayerScoreMult. One definition, two functions: its dynamic initializer 0x142a13520 and its atexit
// destructor 0x142b91650.
SettingT<GameSettingCollection> fCombatUnreachableTargetPlayerScoreMult("fCombatUnreachableTargetPlayerScoreMult", 2.0f);

// @f4 0x142a13590  shared/formulas/CombatAIFormulas_Settings.cpp:1639
// src: PC_PDB_2019 0x142a13590: fCombatUseTurretInitialUpdateTime. One definition, two functions: its dynamic initializer 0x142a13590 and its atexit
// destructor 0x142b91690.
SettingT<GameSettingCollection> fCombatUseTurretInitialUpdateTime("fCombatUseTurretInitialUpdateTime", 2.0f);

// @f4 0x142a136e0  shared/formulas/CombatAIFormulas_Settings.cpp:1150
// src: PC_PDB_2019 0x142a136e0: fCombatViewAngleThresholdMax. One definition, two functions: its dynamic initializer 0x142a136e0 and its atexit
// destructor 0x142b91750.
SettingT<GameSettingCollection> fCombatViewAngleThresholdMax("fCombatViewAngleThresholdMax", 180.0f);

// @f4 0x142a13910  shared/formulas/CombatAIFormulas_Settings.cpp:1157
// src: PC_PDB_2019 0x142a13910: fCombatViewPathDistanceMax. One definition, two functions: its dynamic initializer 0x142a13910 and its atexit
// destructor 0x142b91890.
SettingT<GameSettingCollection> fCombatViewPathDistanceMax("fCombatViewPathDistanceMax", 256.0f);

// @f4 0x142a139f0  shared/formulas/CombatAIFormulas_Settings.cpp:1158
// src: PC_PDB_2019 0x142a139f0: fCombatViewPathLookAheadTime. One definition, two functions: its dynamic initializer 0x142a139f0 and its atexit
// destructor 0x142b91910.
SettingT<GameSettingCollection> fCombatViewPathLookAheadTime("fCombatViewPathLookAheadTime", 1.0f);

// @f4 0x142a13b40  shared/formulas/CombatAIFormulas_Settings.cpp:1154
// src: PC_PDB_2019 0x142a13b40: fCombatViewPathWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a13b40 and its atexit
// destructor 0x142b919d0.
SettingT<GameSettingCollection> fCombatViewPathWaitTimeMin("fCombatViewPathWaitTimeMin", 2.5f);

// @f4 0x142a13bb0  shared/formulas/CombatAIFormulas_Settings.cpp:1148
// src: PC_PDB_2019 0x142a13bb0: fCombatViewTargetLastSeenTimeLimit. One definition, two functions: its dynamic initializer 0x142a13bb0 and its atexit
// destructor 0x142b91a10.
SettingT<GameSettingCollection> fCombatViewTargetLastSeenTimeLimit("fCombatViewTargetLastSeenTimeLimit", 5.0f);

// @f4 0x142a13c20  shared/formulas/CombatAIFormulas_Settings.cpp:268
// src: PC_PDB_2019 0x142a13c20: fcombatRangedGunFireChargeUpdateTime. One definition, two functions: its dynamic initializer 0x142a13c20 and its atexit
// destructor 0x142b91a50.
SettingT<GameSettingCollection> fcombatRangedGunFireChargeUpdateTime("fcombatRangedGunFireChargeUpdateTime", 0.1f);
