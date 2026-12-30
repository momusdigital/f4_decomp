// Functions of shared/formulas/CombatFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b99770
// src: PC_PDB_2019 0x142a219a0: fPhysicalMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a219a0 and its atexit
// destructor 0x142b99770.
SettingT<GameSettingCollection> fPhysicalMinDamageReduction("fPhysicalMinDamageReduction", 0.01f);

// @f4 0x142b997b0
// src: PC_PDB_2019 0x142a21a10: fPhysicsDamage1Damage. One definition, two functions: its dynamic initializer 0x142a21a10 and its atexit
// destructor 0x142b997b0.
SettingT<GameSettingCollection> fPhysicsDamage1Damage("fPhysicsDamage1Damage", 1.0f);

// @f4 0x142b997f0
// src: PC_PDB_2019 0x142a21a80: fPhysicsDamage1Mass. One definition, two functions: its dynamic initializer 0x142a21a80 and its atexit
// destructor 0x142b997f0.
SettingT<GameSettingCollection> fPhysicsDamage1Mass("fPhysicsDamage1Mass", 10.0f);

// @f4 0x142b99830
// src: PC_PDB_2019 0x142a21af0: fPhysicsDamage2Damage. One definition, two functions: its dynamic initializer 0x142a21af0 and its atexit
// destructor 0x142b99830.
SettingT<GameSettingCollection> fPhysicsDamage2Damage("fPhysicsDamage2Damage", 5.0f);

// @f4 0x142b99870
// src: PC_PDB_2019 0x142a21b60: fPhysicsDamage2Mass. One definition, two functions: its dynamic initializer 0x142a21b60 and its atexit
// destructor 0x142b99870.
SettingT<GameSettingCollection> fPhysicsDamage2Mass("fPhysicsDamage2Mass", 50.0f);

// @f4 0x142b998b0
// src: PC_PDB_2019 0x142a21bd0: fPhysicsDamage3Damage. One definition, two functions: its dynamic initializer 0x142a21bd0 and its atexit
// destructor 0x142b998b0.
SettingT<GameSettingCollection> fPhysicsDamage3Damage("fPhysicsDamage3Damage", 10.0f);

// @f4 0x142b998f0
// src: PC_PDB_2019 0x142a21c40: fPhysicsDamage3Mass. One definition, two functions: its dynamic initializer 0x142a21c40 and its atexit
// destructor 0x142b998f0.
SettingT<GameSettingCollection> fPhysicsDamage3Mass("fPhysicsDamage3Mass", 100.0f);

// @f4 0x142b99930
// src: PC_PDB_2019 0x142a21cb0: fPhysicsDamageSpeedBase. One definition, two functions: its dynamic initializer 0x142a21cb0 and its atexit
// destructor 0x142b99930.
SettingT<GameSettingCollection> fPhysicsDamageSpeedBase("fPhysicsDamageSpeedBase", 1.0f);

// @f4 0x142b99970
// src: PC_PDB_2019 0x142a21d20: fPhysicsDamageSpeedMin. One definition, two functions: its dynamic initializer 0x142a21d20 and its atexit
// destructor 0x142b99970.
SettingT<GameSettingCollection> fPhysicsDamageSpeedMin("fPhysicsDamageSpeedMin", 500.0f);

// @f4 0x142b999b0
// src: PC_PDB_2019 0x142a21d90: fPhysicsDamageSpeedMult. One definition, two functions: its dynamic initializer 0x142a21d90 and its atexit
// destructor 0x142b999b0.
SettingT<GameSettingCollection> fPhysicsDamageSpeedMult("fPhysicsDamageSpeedMult", 0.0001f);

// @f4 0x142b999f0
// src: PC_PDB_2019 0x142a21e00: fPickupItemDistanceFudge. One definition, two functions: its dynamic initializer 0x142a21e00 and its atexit
// destructor 0x142b999f0.
SettingT<GameSettingCollection> fPickupItemDistanceFudge("fPickupItemDistanceFudge", 32.0f);

// @f4 0x142b99a30
// src: PC_PDB_2019 0x142a21e70: fPickupWeaponDisarmedDistanceMult. One definition, two functions: its dynamic initializer 0x142a21e70 and its atexit
// destructor 0x142b99a30.
SettingT<GameSettingCollection> fPickupWeaponDisarmedDistanceMult("fDisarmedPickupWeaponDistanceMult", 2.0f);

// @f4 0x142b99a70
// src: PC_PDB_2019 0x142a21ee0: fPickupWeaponDistanceMinMaxDPSMult. One definition, two functions: its dynamic initializer 0x142a21ee0 and its atexit
// destructor 0x142b99a70.
SettingT<GameSettingCollection> fPickupWeaponDistanceMinMaxDPSMult("fPickupWeaponDistanceMinMaxDPSMult", 5.0f);

// @f4 0x142b99ab0
// src: PC_PDB_2019 0x142a21f50: fPickupWeaponMeleeDistanceMax. One definition, two functions: its dynamic initializer 0x142a21f50 and its atexit
// destructor 0x142b99ab0.
SettingT<GameSettingCollection> fPickupWeaponMeleeDistanceMax("fPickupWeaponMeleeDistanceMax", 1024.0f);

// @f4 0x142b99af0
// src: PC_PDB_2019 0x142a21fc0: fPickupWeaponMeleeDistanceMin. One definition, two functions: its dynamic initializer 0x142a21fc0 and its atexit
// destructor 0x142b99af0.
SettingT<GameSettingCollection> fPickupWeaponMeleeDistanceMin("fPickupWeaponMeleeDistanceMin", 256.0f);

// @f4 0x142b99b30
// src: PC_PDB_2019 0x142a22030: fPickupWeaponMeleeWeaponDPSMult. One definition, two functions: its dynamic initializer 0x142a22030 and its atexit
// destructor 0x142b99b30.
SettingT<GameSettingCollection> fPickupWeaponMeleeWeaponDPSMult("fPickupWeaponMeleeWeaponDPSMult", 0.5f);

// @f4 0x142b99b70
// src: PC_PDB_2019 0x142a220a0: fPickupWeaponMinDPSImprovementPercent. One definition, two functions: its dynamic initializer 0x142a220a0 and its atexit
// destructor 0x142b99b70.
SettingT<GameSettingCollection> fPickupWeaponMinDPSImprovementPercent("fPickupWeaponMinDPSImprovementPercent", 0.5f);

// @f4 0x142b99bb0
// src: PC_PDB_2019 0x142a22110: fPickupWeaponRangedDistanceMax. One definition, two functions: its dynamic initializer 0x142a22110 and its atexit
// destructor 0x142b99bb0.
SettingT<GameSettingCollection> fPickupWeaponRangedDistanceMax("fPickupWeaponRangedDistanceMax", 2048.0f);

// @f4 0x142b99bf0
// src: PC_PDB_2019 0x142a22180: fPickupWeaponRangedDistanceMin. One definition, two functions: its dynamic initializer 0x142a22180 and its atexit
// destructor 0x142b99bf0.
SettingT<GameSettingCollection> fPickupWeaponRangedDistanceMin("fPickupWeaponRangedDistanceMin", 512.0f);

// @f4 0x142b99c30
// src: PC_PDB_2019 0x142a221f0: fPickupWeaponRangedMeleeDPSRatioThreshold. One definition, two functions: its dynamic initializer 0x142a221f0 and its atexit
// destructor 0x142b99c30.
SettingT<GameSettingCollection> fPickupWeaponRangedMeleeDPSRatioThreshold("fPickupWeaponRangedMeleeDPSRatioThreshold", 0.5f);

// @f4 0x142b99c70
// src: PC_PDB_2019 0x142a22260: fPickupWeaponTargetUnreachableDistanceMult. One definition, two functions: its dynamic initializer 0x142a22260 and its atexit
// destructor 0x142b99c70.
SettingT<GameSettingCollection> fPickupWeaponTargetUnreachableDistanceMult("fPickupWeaponTargetUnreachableDistanceMult", 4.0f);

// @f4 0x142b99cb0
// src: PC_PDB_2019 0x142a222d0: fPickupWeaponUnarmedDistanceMax. One definition, two functions: its dynamic initializer 0x142a222d0 and its atexit
// destructor 0x142b99cb0.
SettingT<GameSettingCollection> fPickupWeaponUnarmedDistanceMax("fPickupWeaponUnarmedDistanceMax", 2048.0f);

// @f4 0x142b99cf0
// src: PC_PDB_2019 0x142a22340: fPickupWeaponUnarmedDistanceMin. One definition, two functions: its dynamic initializer 0x142a22340 and its atexit
// destructor 0x142b99cf0.
SettingT<GameSettingCollection> fPickupWeaponUnarmedDistanceMin("fPickupWeaponUnarmedDistanceMin", 256.0f);

// @f4 0x142b99d30
// src: PC_PDB_2019 0x142a223b0: fPlayerCoverGunBlockedDistance. One definition, two functions: its dynamic initializer 0x142a223b0 and its atexit
// destructor 0x142b99d30.
SettingT<GameSettingCollection> fPlayerCoverGunBlockedDistance("fPlayerCoverGunBlockedDistance", 96.0f);

// @f4 0x142b99d70
// src: PC_PDB_2019 0x142a22420: fPlayerCoverGunDownDelayTime. One definition, two functions: its dynamic initializer 0x142a22420 and its atexit
// destructor 0x142b99d70.
SettingT<GameSettingCollection> fPlayerCoverGunDownDelayTime("fPlayerCoverGunDownDelayTime", 0.25f);

// @f4 0x142b99db0
// src: PC_PDB_2019 0x142a22490: fPlayerCoverGunUpDelayTime. One definition, two functions: its dynamic initializer 0x142a22490 and its atexit
// destructor 0x142b99db0.
SettingT<GameSettingCollection> fPlayerCoverGunUpDelayTime("fPlayerCoverGunUpDelayTime", 0.1f);

// @f4 0x142b99df0
// src: PC_PDB_2019 0x142a22500: fPlayerCoverMoveHeightCheck. One definition, two functions: its dynamic initializer 0x142a22500 and its atexit
// destructor 0x142b99df0.
SettingT<GameSettingCollection> fPlayerCoverMoveHeightCheck("fPlayerCoverMoveHeightCheck", 32.0f);

// @f4 0x142b99e30
// src: PC_PDB_2019 0x142a22570: fPlayerCoverPeekBufferDistance. One definition, two functions: its dynamic initializer 0x142a22570 and its atexit
// destructor 0x142b99e30.
SettingT<GameSettingCollection> fPlayerCoverPeekBufferDistance("fPlayerCoverPeekBufferDistance", 4.0f);

// @f4 0x142b99e70
// src: PC_PDB_2019 0x142a225e0: fPlayerCoverPeekIntervalDistance. One definition, two functions: its dynamic initializer 0x142a225e0 and its atexit
// destructor 0x142b99e70.
SettingT<GameSettingCollection> fPlayerCoverPeekIntervalDistance("fPlayerCoverPeekIntervalDistance", 8.0f);

// @f4 0x142b99eb0
// src: PC_PDB_2019 0x142a22650: fPlayerCoverPeekLOFDistance. One definition, two functions: its dynamic initializer 0x142a22650 and its atexit
// destructor 0x142b99eb0.
SettingT<GameSettingCollection> fPlayerCoverPeekLOFDistance("fPlayerCoverPeekLOFDistance", 256.0f);

// @f4 0x142b99ef0
// src: PC_PDB_2019 0x142a226c0: fPlayerCoverPeekMaxMovementDistance. One definition, two functions: its dynamic initializer 0x142a226c0 and its atexit
// destructor 0x142b99ef0.
SettingT<GameSettingCollection> fPlayerCoverPeekMaxMovementDistance("fPlayerCoverPeekMaxMovementDistance", 16.0f);

// @f4 0x142b99f30
// src: PC_PDB_2019 0x142a22730: fPlayerCoverPeekTime. One definition, two functions: its dynamic initializer 0x142a22730 and its atexit
// destructor 0x142b99f30.
SettingT<GameSettingCollection> fPlayerCoverPeekTime("fPlayerCoverPeekTime", 0.25f);

// @f4 0x142b99f70
// src: PC_PDB_2019 0x142a227a0: fPlayerCoverUpdateGunBlockedTime. One definition, two functions: its dynamic initializer 0x142a227a0 and its atexit
// destructor 0x142b99f70.
SettingT<GameSettingCollection> fPlayerCoverUpdateGunBlockedTime("fPlayerCoverUpdateGunBlockedTime", 0.1f);

// @f4 0x142b99fb0
// src: PC_PDB_2019 0x142a22810: fPlayerDialogueGunDownAimConeAngle. One definition, two functions: its dynamic initializer 0x142a22810 and its atexit
// destructor 0x142b99fb0.
SettingT<GameSettingCollection> fPlayerDialogueGunDownAimConeAngle("fPlayerDialogueGunDownAimConeAngle", 90.0f);

// @f4 0x142b99ff0
// src: PC_PDB_2019 0x142a22880: fPlayerDialogueGunDownDistance. One definition, two functions: its dynamic initializer 0x142a22880 and its atexit
// destructor 0x142b99ff0.
SettingT<GameSettingCollection> fPlayerDialogueGunDownDistance("fPlayerDialogueGunDownDistance", 192.0f);

// @f4 0x142b9a030
// src: PC_PDB_2019 0x142a228f0: fPlayerTargetCombatDistance. One definition, two functions: its dynamic initializer 0x142a228f0 and its atexit
// destructor 0x142b9a030.
SettingT<GameSettingCollection> fPlayerTargetCombatDistance("fPlayerTargetCombatDistance", 3000.0f);

// @f4 0x142b9a070
// src: PC_PDB_2019 0x142a22960: fPoisonArmorBase. One definition, two functions: its dynamic initializer 0x142a22960 and its atexit
// destructor 0x142b9a070.
SettingT<GameSettingCollection> fPoisonArmorBase("fPoisonArmorBase", 0.0f);

// @f4 0x142b9a0b0
// src: PC_PDB_2019 0x142a229d0: fPoisonArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a229d0 and its atexit
// destructor 0x142b9a0b0.
SettingT<GameSettingCollection> fPoisonArmorDmgReductionExp("fPoisonArmorDmgReductionExp", 0.5f);

// @f4 0x142b9a0f0
// src: PC_PDB_2019 0x142a22a40: fPoisonArmorFactor. One definition, two functions: its dynamic initializer 0x142a22a40 and its atexit
// destructor 0x142b9a0f0.
SettingT<GameSettingCollection> fPoisonArmorFactor("fPoisonArmorFactor", 1.0f);

// @f4 0x142b9a130
// src: PC_PDB_2019 0x142a22ab0: fPoisonDamageBase. One definition, two functions: its dynamic initializer 0x142a22ab0 and its atexit
// destructor 0x142b9a130.
SettingT<GameSettingCollection> fPoisonDamageBase("fPoisonDamageBase", 0.0f);

// @f4 0x142b9a170
// src: PC_PDB_2019 0x142a22b20: fPoisonDamageFactor. One definition, two functions: its dynamic initializer 0x142a22b20 and its atexit
// destructor 0x142b9a170.
SettingT<GameSettingCollection> fPoisonDamageFactor("fPoisonDamageFactor", 1.0f);

// @f4 0x142b9a1b0
// src: PC_PDB_2019 0x142a22b90: fPoisonMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a22b90 and its atexit
// destructor 0x142b9a1b0.
SettingT<GameSettingCollection> fPoisonMaxDamageReduction("fPoisonMaxDamageReduction", 0.85f);

// @f4 0x142b9a1f0
// src: PC_PDB_2019 0x142a22c00: fPoisonMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a22c00 and its atexit
// destructor 0x142b9a1f0.
SettingT<GameSettingCollection> fPoisonMinDamageReduction("fPoisonMinDamageReduction", 0.01f);

// @f4 0x142b9a230
// src: PC_PDB_2019 0x142a22c70: fPowerAttackActionPointsPenalty. One definition, two functions: its dynamic initializer 0x142a22c70 and its atexit
// destructor 0x142b9a230.
SettingT<GameSettingCollection> fPowerAttackActionPointsPenalty("fPowerAttackActionPointsPenalty", 5.0f);

// @f4 0x142b9a270
// src: PC_PDB_2019 0x142a22ce0: fPowerAttackCoolDownTime. One definition, two functions: its dynamic initializer 0x142a22ce0 and its atexit
// destructor 0x142b9a270.
SettingT<GameSettingCollection> fPowerAttackCoolDownTime("fPowerAttackCoolDownTime", 2.0f);

// @f4 0x142b9a2b0
// src: PC_PDB_2019 0x142a22d50: fPowerAttackDefaultBonus. One definition, two functions: its dynamic initializer 0x142a22d50 and its atexit
// destructor 0x142b9a2b0.
SettingT<GameSettingCollection> fPowerAttackDefaultBonus("fPowerAttackDefaultBonus", 3.0f);

// @f4 0x142b9a2f0
// src: PC_PDB_2019 0x142a22dc0: fProjectileCollisionImpulseScale. One definition, two functions: its dynamic initializer 0x142a22dc0 and its atexit
// destructor 0x142b9a2f0.
SettingT<GameSettingCollection> fProjectileCollisionImpulseScale("fProjectileCollisionImpulseScale", 1.0f);

// @f4 0x142b9a330
// src: PC_PDB_2019 0x142a22e30: fProjectileDeflectionTime. One definition, two functions: its dynamic initializer 0x142a22e30 and its atexit
// destructor 0x142b9a330.
SettingT<GameSettingCollection> fProjectileDeflectionTime("fProjectileDeflectionTime", 1.0f);

// @f4 0x142b9a370
// src: PC_PDB_2019 0x142a22ea0: fProjectileInventoryGrenadeFreakoutTime. One definition, two functions: its dynamic initializer 0x142a22ea0 and its atexit
// destructor 0x142b9a370.
SettingT<GameSettingCollection> fProjectileInventoryGrenadeFreakoutTime("fProjectileInventoryGrenadeFreakoutTime", 0.5f);

// @f4 0x142b9a3b0
// src: PC_PDB_2019 0x142a22f10: fProjectileInventoryGrenadeTimer. One definition, two functions: its dynamic initializer 0x142a22f10 and its atexit
// destructor 0x142b9a3b0.
SettingT<GameSettingCollection> fProjectileInventoryGrenadeTimer("fProjectileInventoryGrenadeTimer", 2.0f);

// @f4 0x142b9a3f0
// src: PC_PDB_2019 0x142a22f80: fProjectileKnockMinMass. One definition, two functions: its dynamic initializer 0x142a22f80 and its atexit
// destructor 0x142b9a3f0.
SettingT<GameSettingCollection> fProjectileKnockMinMass("fProjectileKnockMinMass", 5.0f);

// @f4 0x142b9a430
// src: PC_PDB_2019 0x142a22ff0: fProjectileKnockMultBiped. One definition, two functions: its dynamic initializer 0x142a22ff0 and its atexit
// destructor 0x142b9a430.
SettingT<GameSettingCollection> fProjectileKnockMultBiped("fProjectileKnockMultBiped", 1.75f);

// @f4 0x142b9a470
// src: PC_PDB_2019 0x142a23060: fProjectileKnockMultClutter. One definition, two functions: its dynamic initializer 0x142a23060 and its atexit
// destructor 0x142b9a470.
SettingT<GameSettingCollection> fProjectileKnockMultClutter("fProjectileKnockMultClutter", 0.15f);

// @f4 0x142b9a4b0
// src: PC_PDB_2019 0x142a230d0: fProjectileKnockMultProp. One definition, two functions: its dynamic initializer 0x142a230d0 and its atexit
// destructor 0x142b9a4b0.
SettingT<GameSettingCollection> fProjectileKnockMultProp("fProjectileKnockMultProp", 1.0f);

// @f4 0x142b9a4f0
// src: PC_PDB_2019 0x142a23140: fProjectileKnockMultTrap. One definition, two functions: its dynamic initializer 0x142a23140 and its atexit
// destructor 0x142b9a4f0.
SettingT<GameSettingCollection> fProjectileKnockMultTrap("fProjectileKnockMultTrap", 0.05f);

// @f4 0x142b9a530
// src: PC_PDB_2019 0x142a231b0: fProjectileLOSForceMult. One definition, two functions: its dynamic initializer 0x142a231b0 and its atexit
// destructor 0x142b9a530.
SettingT<GameSettingCollection> fProjectileLOSForceMult("fProjectileLOSForceMult", 0.75f);

// @f4 0x142b9a570
// src: PC_PDB_2019 0x142a23220: fProjectileMaxDistance. One definition, two functions: its dynamic initializer 0x142a23220 and its atexit
// destructor 0x142b9a570.
SettingT<GameSettingCollection> fProjectileMaxDistance("fProjectileMaxDistance", 32768.0f);

// @f4 0x142b9a5b0
// src: PC_PDB_2019 0x142a23290: fRadsArmorBase. One definition, two functions: its dynamic initializer 0x142a23290 and its atexit
// destructor 0x142b9a5b0.
SettingT<GameSettingCollection> fRadsArmorBase("fRadsArmorBase", 0.0f);

// @f4 0x142b9a5f0
// src: PC_PDB_2019 0x142a23300: fRadsArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a23300 and its atexit
// destructor 0x142b9a5f0.
SettingT<GameSettingCollection> fRadsArmorDmgReductionExp("fRadsArmorDmgReductionExp", 0.5f);

// @f4 0x142b9a630
// src: PC_PDB_2019 0x142a23370: fRadsArmorFactor. One definition, two functions: its dynamic initializer 0x142a23370 and its atexit
// destructor 0x142b9a630.
SettingT<GameSettingCollection> fRadsArmorFactor("fRadsArmorFactor", 1.0f);

// @f4 0x142b9a670
// src: PC_PDB_2019 0x142a233e0: fRadsDamageBase. One definition, two functions: its dynamic initializer 0x142a233e0 and its atexit
// destructor 0x142b9a670.
SettingT<GameSettingCollection> fRadsDamageBase("fRadsDamageBase", 0.0f);

// @f4 0x142b9a6b0
// src: PC_PDB_2019 0x142a23450: fRadsDamageFactor. One definition, two functions: its dynamic initializer 0x142a23450 and its atexit
// destructor 0x142b9a6b0.
SettingT<GameSettingCollection> fRadsDamageFactor("fRadsDamageFactor", 1.0f);

// @f4 0x142b9a6f0
// src: PC_PDB_2019 0x142a234c0: fRadsMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a234c0 and its atexit
// destructor 0x142b9a6f0.
SettingT<GameSettingCollection> fRadsMaxDamageReduction("fRadsMaxDamageReduction", 0.85f);

// @f4 0x142b9a730
// src: PC_PDB_2019 0x142a23530: fRadsMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a23530 and its atexit
// destructor 0x142b9a730.
SettingT<GameSettingCollection> fRadsMinDamageReduction("fRadsMinDamageReduction", 0.01f);

// @f4 0x142b9a770
// src: PC_PDB_2019 0x142a235a0: fRicochetMaxChanceMult. One definition, two functions: its dynamic initializer 0x142a235a0 and its atexit
// destructor 0x142b9a770.
SettingT<GameSettingCollection> fRicochetMaxChanceMult("fRicochetMaxChanceMult", 0.25f);

// @f4 0x142b9a7b0
// src: PC_PDB_2019 0x142a23610: fRockitDamageBonusWeightMin. One definition, two functions: its dynamic initializer 0x142a23610 and its atexit
// destructor 0x142b9a7b0.
SettingT<GameSettingCollection> fRockitDamageBonusWeightMin("fRockitDamageBonusWeightMin", 0.0f);

// @f4 0x142b9a7f0
// src: PC_PDB_2019 0x142a23680: fRockitDamageBonusWeightMult. One definition, two functions: its dynamic initializer 0x142a23680 and its atexit
// destructor 0x142b9a7f0.
SettingT<GameSettingCollection> fRockitDamageBonusWeightMult("fRockitDamageBonusWeightMult", 0.0f);

// @f4 0x142b9a830
// src: PC_PDB_2019 0x142a236f0: fScopeSteadyAPDrainPerSec. One definition, two functions: its dynamic initializer 0x142a236f0 and its atexit
// destructor 0x142b9a830.
SettingT<GameSettingCollection> fScopeSteadyAPDrainPerSec("fScopeSteadyAPDrainPerSec", 10.0f);

// @f4 0x142b9a870
// src: PC_PDB_2019 0x142a23760: fShieldBaseFactor. One definition, two functions: its dynamic initializer 0x142a23760 and its atexit
// destructor 0x142b9a870.
SettingT<GameSettingCollection> fShieldBaseFactor("fShieldBaseFactor", 0.08f);

// @f4 0x142b9a8b0
// src: PC_PDB_2019 0x142a237d0: fShieldBashMax. One definition, two functions: its dynamic initializer 0x142a237d0 and its atexit
// destructor 0x142b9a8b0.
SettingT<GameSettingCollection> fShieldBashMax("fShieldBashMax", 0.5f);

// @f4 0x142b9a8f0
// src: PC_PDB_2019 0x142a23840: fShieldBashMin. One definition, two functions: its dynamic initializer 0x142a23840 and its atexit
// destructor 0x142b9a8f0.
SettingT<GameSettingCollection> fShieldBashMin("fShieldBashMin", 0.1f);

// @f4 0x142b9a930
// src: PC_PDB_2019 0x142a238b0: fShieldBashPCMax. One definition, two functions: its dynamic initializer 0x142a238b0 and its atexit
// destructor 0x142b9a930.
SettingT<GameSettingCollection> fShieldBashPCMax("fShieldBashPCMax", 0.5f);

// @f4 0x142b9a970
// src: PC_PDB_2019 0x142a23920: fShieldBashPCMin. One definition, two functions: its dynamic initializer 0x142a23920 and its atexit
// destructor 0x142b9a970.
SettingT<GameSettingCollection> fShieldBashPCMin("fShieldBashPCMin", 0.1f);

// @f4 0x142b9a9b0
// src: PC_PDB_2019 0x142a23990: fShieldBashSkillUseBase. One definition, two functions: its dynamic initializer 0x142a23990 and its atexit
// destructor 0x142b9a9b0.
SettingT<GameSettingCollection> fShieldBashSkillUseBase("fShieldBashSkillUseBase", 5.0f);

// @f4 0x142b9a9f0
// src: PC_PDB_2019 0x142a23a00: fShieldBashSkillUseMult. One definition, two functions: its dynamic initializer 0x142a23a00 and its atexit
// destructor 0x142b9a9f0.
SettingT<GameSettingCollection> fShieldBashSkillUseMult("fShieldBashSkillUseMult", 0.0f);

// @f4 0x142b9aa30
// src: PC_PDB_2019 0x142a23a70: fShieldScalingFactor. One definition, two functions: its dynamic initializer 0x142a23a70 and its atexit
// destructor 0x142b9aa30.
SettingT<GameSettingCollection> fShieldScalingFactor("fShieldScalingFactor", 0.25f);

// @f4 0x142b9aa70
// src: PC_PDB_2019 0x142a23ae0: fShockArmorBase. One definition, two functions: its dynamic initializer 0x142a23ae0 and its atexit
// destructor 0x142b9aa70.
SettingT<GameSettingCollection> fShockArmorBase("fShockArmorBase", 0.0f);

// @f4 0x142b9aab0
// src: PC_PDB_2019 0x142a23b50: fShockArmorDmgReductionExp. One definition, two functions: its dynamic initializer 0x142a23b50 and its atexit
// destructor 0x142b9aab0.
SettingT<GameSettingCollection> fShockArmorDmgReductionExp("fShockArmorDmgReductionExp", 0.5f);

// @f4 0x142b9aaf0
// src: PC_PDB_2019 0x142a23bc0: fShockArmorFactor. One definition, two functions: its dynamic initializer 0x142a23bc0 and its atexit
// destructor 0x142b9aaf0.
SettingT<GameSettingCollection> fShockArmorFactor("fShockArmorFactor", 1.0f);

// @f4 0x142b9ab30
// src: PC_PDB_2019 0x142a23c30: fShockDamageBase. One definition, two functions: its dynamic initializer 0x142a23c30 and its atexit
// destructor 0x142b9ab30.
SettingT<GameSettingCollection> fShockDamageBase("fShockDamageBase", 0.0f);

// @f4 0x142b9ab70
// src: PC_PDB_2019 0x142a23ca0: fShockDamageFactor. One definition, two functions: its dynamic initializer 0x142a23ca0 and its atexit
// destructor 0x142b9ab70.
SettingT<GameSettingCollection> fShockDamageFactor("fShockDamageFactor", 1.0f);

// @f4 0x142b9abb0
// src: PC_PDB_2019 0x142a23d10: fShockMaxDamageReduction. One definition, two functions: its dynamic initializer 0x142a23d10 and its atexit
// destructor 0x142b9abb0.
SettingT<GameSettingCollection> fShockMaxDamageReduction("fShockMaxDamageReduction", 0.85f);

// @f4 0x142b9abf0
// src: PC_PDB_2019 0x142a23d80: fShockMinDamageReduction. One definition, two functions: its dynamic initializer 0x142a23d80 and its atexit
// destructor 0x142b9abf0.
SettingT<GameSettingCollection> fShockMinDamageReduction("fShockMinDamageReduction", 0.01f);

// @f4 0x142b9ac30
// src: PC_PDB_2019 0x142a23e30: fSneakAttackSkillUsageMelee. One definition, two functions: its dynamic initializer 0x142a23e30 and its atexit
// destructor 0x142b9ac30.
SettingT<GameSettingCollection> fSneakAttackSkillUsageMelee("fSneakAttackSkillUsageMelee", 20.0f);

// @f4 0x142b9ac70
// src: PC_PDB_2019 0x142a23ea0: fSneakAttackSkillUsageRanged. One definition, two functions: its dynamic initializer 0x142a23ea0 and its atexit
// destructor 0x142b9ac70.
SettingT<GameSettingCollection> fSneakAttackSkillUsageRanged("fSneakAttackSkillUsageRanged", 2.5f);

// @f4 0x142b9acb0
// src: PC_PDB_2019 0x142a23f10: fStaggerMaxDuration. One definition, two functions: its dynamic initializer 0x142a23f10 and its atexit
// destructor 0x142b9acb0.
SettingT<GameSettingCollection> fStaggerMaxDuration("fStaggerMaxDuration", 3.0f);

// @f4 0x142b9acf0
// src: PC_PDB_2019 0x142a23f80: fTargetMovedCoveredMoveRepathLength. One definition, two functions: its dynamic initializer 0x142a23f80 and its atexit
// destructor 0x142b9acf0.
SettingT<GameSettingCollection> fTargetMovedCoveredMoveRepathLength("fTargetMovedCoveredMoveRepathLength", 256.0f);

// @f4 0x142b9ad30
// src: PC_PDB_2019 0x142a23ff0: fTargetMovedRepathLength. One definition, two functions: its dynamic initializer 0x142a23ff0 and its atexit
// destructor 0x142b9ad30.
SettingT<GameSettingCollection> fTargetMovedRepathLength("fTargetMovedRepathLength", 64.0f);

// @f4 0x142b9ad70
// src: PC_PDB_2019 0x142a24060: fTargetMovedRepathLengthLow. One definition, two functions: its dynamic initializer 0x142a24060 and its atexit
// destructor 0x142b9ad70.
SettingT<GameSettingCollection> fTargetMovedRepathLengthLow("fTargetMovedRepathLengthLow", 2048.0f);

// @f4 0x142b9adb0
// src: PC_PDB_2019 0x142a240d0: fVATSAutomaticMeleeDamageMult. One definition, two functions: its dynamic initializer 0x142a240d0 and its atexit
// destructor 0x142b9adb0.
SettingT<GameSettingCollection> fVATSAutomaticMeleeDamageMult("fVATSAutomaticMeleeDamageMult", 2.0f);

// @f4 0x142b9adf0
// src: PC_PDB_2019 0x142a24140: fVATSBoltActionAnimSpeedMult. One definition, two functions: its dynamic initializer 0x142a24140 and its atexit
// destructor 0x142b9adf0.
SettingT<GameSettingCollection> fVATSBoltActionAnimSpeedMult("fVATSBoltActionAnimSpeedMult", 1.3f);

// @f4 0x142b9ae30
// src: PC_PDB_2019 0x142a241b0: fVATSCamTransRBDownStart. One definition, two functions: its dynamic initializer 0x142a241b0 and its atexit
// destructor 0x142b9ae30.
SettingT<GameSettingCollection> fVATSCamTransRBDownStart("fVATSCamTransRBDownStart", 0.0f);

// @f4 0x142b9ae70
// src: PC_PDB_2019 0x142a24220: fVATSCamTransRBRampDown. One definition, two functions: its dynamic initializer 0x142a24220 and its atexit
// destructor 0x142b9ae70.
SettingT<GameSettingCollection> fVATSCamTransRBRampDown("fVATSCamTransRBRampDown", 0.0f);

// @f4 0x142b9aeb0
// src: PC_PDB_2019 0x142a24290: fVATSCamTransRBRampup. One definition, two functions: its dynamic initializer 0x142a24290 and its atexit
// destructor 0x142b9aeb0.
SettingT<GameSettingCollection> fVATSCamTransRBRampup("fVATSCamTransRBRampup", 2.0f);

// @f4 0x142b9aef0
// src: PC_PDB_2019 0x142a24300: fVATSCamTransRBStart. One definition, two functions: its dynamic initializer 0x142a24300 and its atexit
// destructor 0x142b9aef0.
SettingT<GameSettingCollection> fVATSCamTransRBStart("fVATSCamTransRBStart", 0.0f);

// @f4 0x142b9af30
// src: PC_PDB_2019 0x142a24370: fVATSCamTransRBStrengthCap. One definition, two functions: its dynamic initializer 0x142a24370 and its atexit
// destructor 0x142b9af30.
SettingT<GameSettingCollection> fVATSCamTransRBStrengthCap("fVATSCamTransRBStrengthCap", 0.5f);

// @f4 0x142b9af70
// src: PC_PDB_2019 0x142a243e0: fVATSCameraAutoMeleeHitTimeSec. One definition, two functions: its dynamic initializer 0x142a243e0 and its atexit
// destructor 0x142b9af70.
SettingT<GameSettingCollection> fVATSCameraAutoMeleeHitTimeSec("fVATSCameraAutoMeleeHitTimeSec", 1.0f);

// @f4 0x142b9afb0
// src: PC_PDB_2019 0x142a24450: fVATSCameraCutAwayDistance. One definition, two functions: its dynamic initializer 0x142a24450 and its atexit
// destructor 0x142b9afb0.
SettingT<GameSettingCollection> fVATSCameraCutAwayDistance("fVATSCameraCutAwayDistance", 30.0f);

// @f4 0x142b9aff0
// src: PC_PDB_2019 0x142a244c0: fVATSCameraDollyMin. One definition, two functions: its dynamic initializer 0x142a244c0 and its atexit
// destructor 0x142b9aff0.
SettingT<GameSettingCollection> fVATSCameraDollyMin("fVATSCameraDollyMin", 256.0f);

// @f4 0x142b9b030
// src: PC_PDB_2019 0x142a24530: fVATSCameraDollyTime. One definition, two functions: its dynamic initializer 0x142a24530 and its atexit
// destructor 0x142b9b030.
SettingT<GameSettingCollection> fVATSCameraDollyTime("fVATSCameraDollyTime", 1.0f);

// @f4 0x142b9b070
// src: PC_PDB_2019 0x142a245a0: fVATSCameraHitSec. One definition, two functions: its dynamic initializer 0x142a245a0 and its atexit
// destructor 0x142b9b070.
SettingT<GameSettingCollection> fVATSCameraHitSec("fVATSCameraHitSec", 2.0f);

// @f4 0x142b9b0b0
// src: PC_PDB_2019 0x142a24610: fVATSCameraIntroBoltModMaxSec. One definition, two functions: its dynamic initializer 0x142a24610 and its atexit
// destructor 0x142b9b0b0.
SettingT<GameSettingCollection> fVATSCameraIntroBoltModMaxSec("fVATSCameraIntroBoltModMaxSec", 3.0f);

// @f4 0x142b9b0f0
// src: PC_PDB_2019 0x142a24680: fVATSCameraIntroMeleeSec. One definition, two functions: its dynamic initializer 0x142a24680 and its atexit
// destructor 0x142b9b0f0.
SettingT<GameSettingCollection> fVATSCameraIntroMeleeSec("fVATSCameraIntroMeleeSec", 0.0f);

// @f4 0x142b9b130
// src: PC_PDB_2019 0x142a246f0: fVATSCameraIntroShootHitSec. One definition, two functions: its dynamic initializer 0x142a246f0 and its atexit
// destructor 0x142b9b130.
SettingT<GameSettingCollection> fVATSCameraIntroShootHitSec("fVATSCameraIntroShootHitSec", 1.5f);

// @f4 0x142b9b170
// src: PC_PDB_2019 0x142a24760: fVATSCameraIntroShootMissSec. One definition, two functions: its dynamic initializer 0x142a24760 and its atexit
// destructor 0x142b9b170.
SettingT<GameSettingCollection> fVATSCameraIntroShootMissSec("fVATSCameraIntroShootMissSec", 1.0f);

// @f4 0x142b9b1b0
// src: PC_PDB_2019 0x142a247d0: fVATSCameraMinTime. One definition, two functions: its dynamic initializer 0x142a247d0 and its atexit
// destructor 0x142b9b1b0.
SettingT<GameSettingCollection> fVATSCameraMinTime("fVATSCameraMinTime", 0.1f);

// @f4 0x142b9b1f0
// src: PC_PDB_2019 0x142a24840: fVATSCameraMissDist. One definition, two functions: its dynamic initializer 0x142a24840 and its atexit
// destructor 0x142b9b1f0.
SettingT<GameSettingCollection> fVATSCameraMissDist("fVATSCameraMissDist", 300.0f);

// @f4 0x142b9b230
// src: PC_PDB_2019 0x142a248b0: fVATSChanceArmConditionBase. One definition, two functions: its dynamic initializer 0x142a248b0 and its atexit
// destructor 0x142b9b230.
SettingT<GameSettingCollection> fVATSChanceArmConditionBase("fVATSChanceArmConditionBase", 0.2f);

// @f4 0x142b9b270
// src: PC_PDB_2019 0x142a24920: fVATSChanceArmConditionMult. One definition, two functions: its dynamic initializer 0x142a24920 and its atexit
// destructor 0x142b9b270.
SettingT<GameSettingCollection> fVATSChanceArmConditionMult("fVATSChanceArmConditionMult", 0.8f);

// @f4 0x142b9b2b0
// src: PC_PDB_2019 0x142a24990: fVATSChanceBodyPartMultiplier. One definition, two functions: its dynamic initializer 0x142a24990 and its atexit
// destructor 0x142b9b2b0.
SettingT<GameSettingCollection> fVATSChanceBodyPartMultiplier("fVATSChanceBodyPartMultiplier", 0.031f);

// @f4 0x142b9b2f0
// src: PC_PDB_2019 0x142a24a00: fVATSChanceBodyPartOffset. One definition, two functions: its dynamic initializer 0x142a24a00 and its atexit
// destructor 0x142b9b2f0.
SettingT<GameSettingCollection> fVATSChanceBodyPartOffset("fVATSChanceBodyPartOffset", 0.0f);

// @f4 0x142b9b330
// src: PC_PDB_2019 0x142a24a70: fVATSChanceConeDistanceBonus. One definition, two functions: its dynamic initializer 0x142a24a70 and its atexit
// destructor 0x142b9b330.
SettingT<GameSettingCollection> fVATSChanceConeDistanceBonus("fVATSChanceConeDistanceBonus", 0.8f);

// @f4 0x142b9b370
// src: PC_PDB_2019 0x142a24ae0: fVATSChanceConeDistanceMaxDegrees. One definition, two functions: its dynamic initializer 0x142a24ae0 and its atexit
// destructor 0x142b9b370.
SettingT<GameSettingCollection> fVATSChanceConeDistanceMaxDegrees("fVATSChanceConeDistanceMaxDegrees", 20.0f);

// @f4 0x142b9b3b0
// src: PC_PDB_2019 0x142a24b50: fVATSChanceConeDistanceMult. One definition, two functions: its dynamic initializer 0x142a24b50 and its atexit
// destructor 0x142b9b3b0.
SettingT<GameSettingCollection> fVATSChanceConeDistanceMult("fVATSChanceConeDistanceMult", 400.0f);

// @f4 0x142b9b3f0
// src: PC_PDB_2019 0x142a24bc0: fVATSChanceConeDistanceOffset. One definition, two functions: its dynamic initializer 0x142a24bc0 and its atexit
// destructor 0x142b9b3f0.
SettingT<GameSettingCollection> fVATSChanceConeDistanceOffset("fVATSChanceConeDistanceOffset", 300.0f);

// @f4 0x142b9b430
// src: PC_PDB_2019 0x142a24c30: fVATSChanceDistanceMultiplier. One definition, two functions: its dynamic initializer 0x142a24c30 and its atexit
// destructor 0x142b9b430.
SettingT<GameSettingCollection> fVATSChanceDistanceMultiplier("fVATSChanceDistanceMultiplier", 1.0f);

// @f4 0x142b9b470
// src: PC_PDB_2019 0x142a24ca0: fVATSChanceDistanceOffset. One definition, two functions: its dynamic initializer 0x142a24ca0 and its atexit
// destructor 0x142b9b470.
SettingT<GameSettingCollection> fVATSChanceDistanceOffset("fVATSChanceDistanceOffset", 0.001f);

// @f4 0x142b9b4b0
// src: PC_PDB_2019 0x142a24d10: fVATSChanceDistanceTermMin. One definition, two functions: its dynamic initializer 0x142a24d10 and its atexit
// destructor 0x142b9b4b0.
SettingT<GameSettingCollection> fVATSChanceDistanceTermMin("fVATSChanceDistanceTermMin", 0.01f);

// @f4 0x142b9b4f0
// src: PC_PDB_2019 0x142a24d80: fVATSChanceNonActorBodyTerm. One definition, two functions: its dynamic initializer 0x142a24d80 and its atexit
// destructor 0x142b9b4f0.
SettingT<GameSettingCollection> fVATSChanceNonActorBodyTerm("fVATSChanceNonActorBodyTerm", 100.0f);

// @f4 0x142b9b530
// src: PC_PDB_2019 0x142a24df0: fVATSChanceOffset. One definition, two functions: its dynamic initializer 0x142a24df0 and its atexit
// destructor 0x142b9b530.
SettingT<GameSettingCollection> fVATSChanceOffset("fVATSChanceOffset", 0.0f);

// @f4 0x142b9b570
// src: PC_PDB_2019 0x142a24e60: fVATSChancePartVisibilityMax. One definition, two functions: its dynamic initializer 0x142a24e60 and its atexit
// destructor 0x142b9b570.
SettingT<GameSettingCollection> fVATSChancePartVisibilityMax("fVATSChancePartVisibilityMax", 0.8f);

// @f4 0x142b9b5b0
// src: PC_PDB_2019 0x142a24ed0: fVATSChancePerceptionMultiplier. One definition, two functions: its dynamic initializer 0x142a24ed0 and its atexit
// destructor 0x142b9b5b0.
SettingT<GameSettingCollection> fVATSChancePerceptionMultiplier("fVATSChancePerceptionMultiplier", 0.035f);

// @f4 0x142b9b5f0
// src: PC_PDB_2019 0x142a24f40: fVATSChanceVisibilityMultiplier. One definition, two functions: its dynamic initializer 0x142a24f40 and its atexit
// destructor 0x142b9b5f0.
SettingT<GameSettingCollection> fVATSChanceVisibilityMultiplier("fVATSChanceVisibilityMultiplier", 1.0f);

// @f4 0x142b9b630
// src: PC_PDB_2019 0x142a24fb0: fVATSChanceWeaponBaseMultiplier. One definition, two functions: its dynamic initializer 0x142a24fb0 and its atexit
// destructor 0x142b9b630.
SettingT<GameSettingCollection> fVATSChanceWeaponBaseMultiplier("fVATSChanceWeaponBaseMultiplier", 0.007f);

// @f4 0x142b9b670
// src: PC_PDB_2019 0x142a25020: fVATSChanceWeaponDistanceMultiplier. One definition, two functions: its dynamic initializer 0x142a25020 and its atexit
// destructor 0x142b9b670.
SettingT<GameSettingCollection> fVATSChanceWeaponDistanceMultiplier("fVATSChanceWeaponDistanceMultiplier", 1.0f);

// @f4 0x142b9b6b0
// src: PC_PDB_2019 0x142a25090: fVATSChanceWeaponPerceptionOffset. One definition, two functions: its dynamic initializer 0x142a25090 and its atexit
// destructor 0x142b9b6b0.
SettingT<GameSettingCollection> fVATSChanceWeaponPerceptionOffset("fVATSChanceWeaponPerceptionOffset", 0.0f);

// @f4 0x142b9b6f0
// src: PC_PDB_2019 0x142a25100: fVATSCommandIntroTime. One definition, two functions: its dynamic initializer 0x142a25100 and its atexit
// destructor 0x142b9b6f0.
SettingT<GameSettingCollection> fVATSCommandIntroTime("fVATSCommandIntroTime", 0.1f);

// @f4 0x142b9b730
// src: PC_PDB_2019 0x142a25170: fVATSConeOfFireMult. One definition, two functions: its dynamic initializer 0x142a25170 and its atexit
// destructor 0x142b9b730.
SettingT<GameSettingCollection> fVATSConeOfFireMult("fVATSConeOfFireMult", 0.2f);

// @f4 0x142b9b770
// src: PC_PDB_2019 0x142a251e0: fVATSConeOfFireMultShotgun. One definition, two functions: its dynamic initializer 0x142a251e0 and its atexit
// destructor 0x142b9b770.
SettingT<GameSettingCollection> fVATSConeOfFireMultShotgun("fVATSConeOfFireMultShotgun", 0.8f);

// @f4 0x142b9b7b0
// src: PC_PDB_2019 0x142a25250: fVATSDOFRange. One definition, two functions: its dynamic initializer 0x142a25250 and its atexit
// destructor 0x142b9b7b0.
SettingT<GameSettingCollection> fVATSDOFRange("fVATSDOFRange", 300.0f);

// @f4 0x142b9b7f0
// src: PC_PDB_2019 0x142a252c0: fVATSDestructibleMult. One definition, two functions: its dynamic initializer 0x142a252c0 and its atexit
// destructor 0x142b9b7f0.
SettingT<GameSettingCollection> fVATSDestructibleMult("fVATSDestructibleMult", 1.25f);

// @f4 0x142b9b830
// src: PC_PDB_2019 0x142a25330: fVATSDistanceFactor. One definition, two functions: its dynamic initializer 0x142a25330 and its atexit
// destructor 0x142b9b830.
SettingT<GameSettingCollection> fVATSDistanceFactor("fVATSDistanceFactor", 2.0f);

// @f4 0x142b9b870
// src: PC_PDB_2019 0x142a253a0: fVATSH2HWarpDistanceMult. One definition, two functions: its dynamic initializer 0x142a253a0 and its atexit
// destructor 0x142b9b870.
SettingT<GameSettingCollection> fVATSH2HWarpDistanceMult("fVATSH2HWarpDistanceMult", 0.5f);

// @f4 0x142b9b8b0
// src: PC_PDB_2019 0x142a25410: fVATSHitChanceMult. One definition, two functions: its dynamic initializer 0x142a25410 and its atexit
// destructor 0x142b9b8b0.
SettingT<GameSettingCollection> fVATSHitChanceMult("fVATSHitChanceMult", 1.0f);

// @f4 0x142b9b8f0
// src: PC_PDB_2019 0x142a25480: fVATSImageSpaceTransitionTime. One definition, two functions: its dynamic initializer 0x142a25480 and its atexit
// destructor 0x142b9b8f0.
SettingT<GameSettingCollection> fVATSImageSpaceTransitionTime("fVATSImageSpaceTransitionTime", 0.15f);

// @f4 0x142b9b930
// src: PC_PDB_2019 0x142a254f0: fVATSMaxChance. One definition, two functions: its dynamic initializer 0x142a254f0 and its atexit
// destructor 0x142b9b930.
SettingT<GameSettingCollection> fVATSMaxChance("fVATSMaxChance", 95.0f);

// @f4 0x142b9b970
// src: PC_PDB_2019 0x142a25560: fVATSMeleeArmConditionBase. One definition, two functions: its dynamic initializer 0x142a25560 and its atexit
// destructor 0x142b9b970.
SettingT<GameSettingCollection> fVATSMeleeArmConditionBase("fVATSMeleeArmConditionBase", 0.2f);

// @f4 0x142b9b9b0
// src: PC_PDB_2019 0x142a255d0: fVATSMeleeArmConditionMult. One definition, two functions: its dynamic initializer 0x142a255d0 and its atexit
// destructor 0x142b9b9b0.
SettingT<GameSettingCollection> fVATSMeleeArmConditionMult("fVATSMeleeArmConditionMult", 0.8f);

// @f4 0x142b9b9f0
// src: PC_PDB_2019 0x142a25640: fVATSMeleeChanceMult. One definition, two functions: its dynamic initializer 0x142a25640 and its atexit
// destructor 0x142b9b9f0.
SettingT<GameSettingCollection> fVATSMeleeChanceMult("fVATSMeleeChanceMult", 1.0f);

// @f4 0x142b9ba30
// src: PC_PDB_2019 0x142a256b0: fVATSMeleeChanceToHit. One definition, two functions: its dynamic initializer 0x142a256b0 and its atexit
// destructor 0x142b9ba30.
SettingT<GameSettingCollection> fVATSMeleeChanceToHit("fVATSMeleeChanceToHit", 1.0f);

// @f4 0x142b9ba70
// src: PC_PDB_2019 0x142a25720: fVATSMeleeChanceToSyncKill. One definition, two functions: its dynamic initializer 0x142a25720 and its atexit
// destructor 0x142b9ba70.
SettingT<GameSettingCollection> fVATSMeleeChanceToSyncKill("fVATSMeleeChanceToSyncKill", 0.2f);

// @f4 0x142b9bab0
// src: PC_PDB_2019 0x142a25790: fVATSMeleeMaxDistance. One definition, two functions: its dynamic initializer 0x142a25790 and its atexit
// destructor 0x142b9bab0.
SettingT<GameSettingCollection> fVATSMeleeMaxDistance("fVATSMeleeMaxDistance", 400.0f);

// @f4 0x142b9baf0
// src: PC_PDB_2019 0x142a25800: fVATSMeleeMaxDistancePathMult. One definition, two functions: its dynamic initializer 0x142a25800 and its atexit
// destructor 0x142b9baf0.
SettingT<GameSettingCollection> fVATSMeleeMaxDistancePathMult("fVATSMeleeMaxDistancePathMult", 1.5f);

// @f4 0x142b9bb30
// src: PC_PDB_2019 0x142a25870: fVATSMeleeReachMult. One definition, two functions: its dynamic initializer 0x142a25870 and its atexit
// destructor 0x142b9bb30.
SettingT<GameSettingCollection> fVATSMeleeReachMult("fVATSMeleeReachMult", 2.0f);

// @f4 0x142b9bb70
// src: PC_PDB_2019 0x142a258e0: fVATSMeleeValidDistExtension. One definition, two functions: its dynamic initializer 0x142a258e0 and its atexit
// destructor 0x142b9bb70.
SettingT<GameSettingCollection> fVATSMeleeValidDistExtension("fVATSMeleeValidDistExtension", 200.0f);

// @f4 0x142b9bbb0
// src: PC_PDB_2019 0x142a25950: fVATSMeleeWarpDistanceMult. One definition, two functions: its dynamic initializer 0x142a25950 and its atexit
// destructor 0x142b9bbb0.
SettingT<GameSettingCollection> fVATSMeleeWarpDistanceMult("fVATSMeleeWarpDistanceMult", 0.5f);

// @f4 0x142b9bbf0
// src: PC_PDB_2019 0x142a259c0: fVATSPlayerDamageMult. One definition, two functions: its dynamic initializer 0x142a259c0 and its atexit
// destructor 0x142b9bbf0.
SettingT<GameSettingCollection> fVATSPlayerDamageMult("fVATSPlayerDamageMult", 0.1f);

// @f4 0x142b9bc30
// src: PC_PDB_2019 0x142a25a30: fVATSPlayerMagicTimeSlowdownMult. One definition, two functions: its dynamic initializer 0x142a25a30 and its atexit
// destructor 0x142b9bc30.
SettingT<GameSettingCollection> fVATSPlayerMagicTimeSlowdownMult("fVATSPlayerMagicTimeSlowdownMult", 0.8f);

// @f4 0x142b9bc70
// src: PC_PDB_2019 0x142a25aa0: fVATSPlayerMenuDamageMult. One definition, two functions: its dynamic initializer 0x142a25aa0 and its atexit
// destructor 0x142b9bc70.
SettingT<GameSettingCollection> fVATSPlayerMenuDamageMult("fVATSPlayerMenuDamageMult", 1.0f);

// @f4 0x142b9bcb0
// src: PC_PDB_2019 0x142a25b10: fVATSRangeSpreadMax. One definition, two functions: its dynamic initializer 0x142a25b10 and its atexit
// destructor 0x142b9bcb0.
SettingT<GameSettingCollection> fVATSRangeSpreadMax("fVATSRangeSpreadMax", 2.0f);

// @f4 0x142b9bcf0
// src: PC_PDB_2019 0x142a25b80: fVATSRangeSpreadUncertainty. One definition, two functions: its dynamic initializer 0x142a25b80 and its atexit
// destructor 0x142b9bcf0.
SettingT<GameSettingCollection> fVATSRangeSpreadUncertainty("fVATSRangeSpreadUncertainty", 0.2f);

// @f4 0x142b9bd30
// src: PC_PDB_2019 0x142a25bf0: fVATSSafetyMaxAttackTime. One definition, two functions: its dynamic initializer 0x142a25bf0 and its atexit
// destructor 0x142b9bd30.
SettingT<GameSettingCollection> fVATSSafetyMaxAttackTime("fVATSSafetyMaxAttackTime", 8.0f);

// @f4 0x142b9bd70
// src: PC_PDB_2019 0x142a25c60: fVATSSafetyMaxReloadTime. One definition, two functions: its dynamic initializer 0x142a25c60 and its atexit
// destructor 0x142b9bd70.
SettingT<GameSettingCollection> fVATSSafetyMaxReloadTime("fVATSSafetyMaxReloadTime", 4.0f);

// @f4 0x142b9bdb0
// src: PC_PDB_2019 0x142a25cd0: fVATSSafetyMaxSyncAttackTime. One definition, two functions: its dynamic initializer 0x142a25cd0 and its atexit
// destructor 0x142b9bdb0.
SettingT<GameSettingCollection> fVATSSafetyMaxSyncAttackTime("fVATSSafetyMaxSyncAttackTime", 20.0f);

// @f4 0x142b9bdf0
// src: PC_PDB_2019 0x142a25d40: fVATSSafetyMaxTime. One definition, two functions: its dynamic initializer 0x142a25d40 and its atexit
// destructor 0x142b9bdf0.
SettingT<GameSettingCollection> fVATSSafetyMaxTime("fVATSSafetyMaxTime", 20.0f);

// @f4 0x142b9be30
// src: PC_PDB_2019 0x142a25db0: fVATSSafetyMaxTimeRanged. One definition, two functions: its dynamic initializer 0x142a25db0 and its atexit
// destructor 0x142b9be30.
SettingT<GameSettingCollection> fVATSSafetyMaxTimeRanged("fVATSSafetyMaxTimeRanged", 6.0f);

// @f4 0x142b9be70
// src: PC_PDB_2019 0x142a25e20: fVATSScreenPercentFactor. One definition, two functions: its dynamic initializer 0x142a25e20 and its atexit
// destructor 0x142b9be70.
SettingT<GameSettingCollection> fVATSScreenPercentFactor("fVATSScreenPercentFactor", 1.0f);

// @f4 0x142b9beb0
// src: PC_PDB_2019 0x142a25e90: fVATSSkillFactor. One definition, two functions: its dynamic initializer 0x142a25e90 and its atexit
// destructor 0x142b9beb0.
SettingT<GameSettingCollection> fVATSSkillFactor("fVATSSkillFactor", 1.0f);

// @f4 0x142b9bef0
// src: PC_PDB_2019 0x142a25f00: fVATSSpreadMult. One definition, two functions: its dynamic initializer 0x142a25f00 and its atexit
// destructor 0x142b9bef0.
SettingT<GameSettingCollection> fVATSSpreadMult("fVATSSpreadMult", 1.0f);

// @f4 0x142b9bf30
// src: PC_PDB_2019 0x142a25f70: fVATSStealthMult. One definition, two functions: its dynamic initializer 0x142a25f70 and its atexit
// destructor 0x142b9bf30.
SettingT<GameSettingCollection> fVATSStealthMult("fVATSStealthMult", 0.5f);

// @f4 0x142b9bf70
// src: PC_PDB_2019 0x142a25fe0: fVATSStrangerDistance. One definition, two functions: its dynamic initializer 0x142a25fe0 and its atexit
// destructor 0x142b9bf70.
SettingT<GameSettingCollection> fVATSStrangerDistance("fVATSStrangerDistance", 256.0f);

// @f4 0x142b9bfb0
// src: PC_PDB_2019 0x142a26050: fVATSStrangerMaxDistance. One definition, two functions: its dynamic initializer 0x142a26050 and its atexit
// destructor 0x142b9bfb0.
SettingT<GameSettingCollection> fVATSStrangerMaxDistance("fVATSStrangerMaxDistance", 1000.0f);

// @f4 0x142b9bff0
// src: PC_PDB_2019 0x142a260c0: fVATSStrangerMaxHPPerc. One definition, two functions: its dynamic initializer 0x142a260c0 and its atexit
// destructor 0x142b9bff0.
SettingT<GameSettingCollection> fVATSStrangerMaxHPPerc("fVATSStrangerMaxHPPerc", 0.0f);

// @f4 0x142b9c030
// src: PC_PDB_2019 0x142a26130: fVATSTargetMaxNavmeshZOffsetAbove. One definition, two functions: its dynamic initializer 0x142a26130 and its atexit
// destructor 0x142b9c030.
SettingT<GameSettingCollection> fVATSTargetMaxNavmeshZOffsetAbove("fVATSTargetMaxNavmeshZOffsetAbove", 200.0f);

// @f4 0x142b9c070
// src: PC_PDB_2019 0x142a261a0: fVATSTargetMaxNavmeshZOffsetBelow. One definition, two functions: its dynamic initializer 0x142a261a0 and its atexit
// destructor 0x142b9c070.
SettingT<GameSettingCollection> fVATSTargetMaxNavmeshZOffsetBelow("fVATSTargetMaxNavmeshZOffsetBelow", 30.0f);

// @f4 0x142b9c0b0
// src: PC_PDB_2019 0x142a26210: fVATSThrownWeaponRangeMult. One definition, two functions: its dynamic initializer 0x142a26210 and its atexit
// destructor 0x142b9c0b0.
SettingT<GameSettingCollection> fVATSThrownWeaponRangeMult("fVATSThrownWeaponRangeMult", 2.0f);

// @f4 0x142b9c0f0
// src: PC_PDB_2019 0x142a26280: fWeaponAccuracyConeOfFireNormalizationMax. One definition, two functions: its dynamic initializer 0x142a26280 and its atexit
// destructor 0x142b9c0f0.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireNormalizationMax("fWeaponAccuracyConeOfFireNormalizationMax", 20.0f);

// @f4 0x142b9c130
// src: PC_PDB_2019 0x142a262f0: fWeaponAccuracyConeOfFireNormalizationMin. One definition, two functions: its dynamic initializer 0x142a262f0 and its atexit
// destructor 0x142b9c130.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireNormalizationMin("fWeaponAccuracyConeOfFireNormalizationMin", 0.0f);

// @f4 0x142b9c170
// src: PC_PDB_2019 0x142a26360: fWeaponAccuracyConeOfFireWeight. One definition, two functions: its dynamic initializer 0x142a26360 and its atexit
// destructor 0x142b9c170.
SettingT<GameSettingCollection> fWeaponAccuracyConeOfFireWeight("fWeaponAccuracyConeOfFireWeight", 0.6f);

// @f4 0x142b9c1b0
// src: PC_PDB_2019 0x142a263d0: fWeaponAccuracyFOVNormalizationMax. One definition, two functions: its dynamic initializer 0x142a263d0 and its atexit
// destructor 0x142b9c1b0.
SettingT<GameSettingCollection> fWeaponAccuracyFOVNormalizationMax("fWeaponAccuracyFOVNormalizationMax", 12.0f);

// @f4 0x142b9c1f0
// src: PC_PDB_2019 0x142a26440: fWeaponAccuracyFOVNormalizationMin. One definition, two functions: its dynamic initializer 0x142a26440 and its atexit
// destructor 0x142b9c1f0.
SettingT<GameSettingCollection> fWeaponAccuracyFOVNormalizationMin("fWeaponAccuracyFOVNormalizationMin", 0.0f);

// @f4 0x142b9c230
// src: PC_PDB_2019 0x142a264b0: fWeaponAccuracyFOVWeight. One definition, two functions: its dynamic initializer 0x142a264b0 and its atexit
// destructor 0x142b9c230.
SettingT<GameSettingCollection> fWeaponAccuracyFOVWeight("fWeaponAccuracyFOVWeight", 0.4f);

// @f4 0x142b9c270
// src: PC_PDB_2019 0x142a26520: fWeaponAccuracyRecoilNormalizationMax. One definition, two functions: its dynamic initializer 0x142a26520 and its atexit
// destructor 0x142b9c270.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilNormalizationMax("fWeaponAccuracyRecoilNormalizationMax", 30.0f);

// @f4 0x142b9c2b0
// src: PC_PDB_2019 0x142a26590: fWeaponAccuracyRecoilNormalizationMin. One definition, two functions: its dynamic initializer 0x142a26590 and its atexit
// destructor 0x142b9c2b0.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilNormalizationMin("fWeaponAccuracyRecoilNormalizationMin", 0.0f);

// @f4 0x142b9c2f0
// src: PC_PDB_2019 0x142a26600: fWeaponAccuracyRecoilWeight. One definition, two functions: its dynamic initializer 0x142a26600 and its atexit
// destructor 0x142b9c2f0.
SettingT<GameSettingCollection> fWeaponAccuracyRecoilWeight("fWeaponAccuracyRecoilWeight", 0.2f);

// @f4 0x142b9c330
// src: PC_PDB_2019 0x142a26670: fWeaponBashMax. One definition, two functions: its dynamic initializer 0x142a26670 and its atexit
// destructor 0x142b9c330.
SettingT<GameSettingCollection> fWeaponBashMax("fWeaponBashMax", 0.5f);

// @f4 0x142b9c370
// src: PC_PDB_2019 0x142a266e0: fWeaponBashMin. One definition, two functions: its dynamic initializer 0x142a266e0 and its atexit
// destructor 0x142b9c370.
SettingT<GameSettingCollection> fWeaponBashMin("fWeaponBashMin", 0.1f);

// @f4 0x142b9c3b0
// src: PC_PDB_2019 0x142a26750: fWeaponBashPCMax. One definition, two functions: its dynamic initializer 0x142a26750 and its atexit
// destructor 0x142b9c3b0.
SettingT<GameSettingCollection> fWeaponBashPCMax("fWeaponBashPCMax", 0.5f);

// @f4 0x142b9c3f0
// src: PC_PDB_2019 0x142a267c0: fWeaponBashPCMin. One definition, two functions: its dynamic initializer 0x142a267c0 and its atexit
// destructor 0x142b9c3f0.
SettingT<GameSettingCollection> fWeaponBashPCMin("fWeaponBashPCMin", 0.1f);

// @f4 0x142b9c430
// src: PC_PDB_2019 0x142a26830: fWeaponBashSkillUseBase. One definition, two functions: its dynamic initializer 0x142a26830 and its atexit
// destructor 0x142b9c430.
SettingT<GameSettingCollection> fWeaponBashSkillUseBase("fWeaponBashSkillUseBase", 1.0f);

// @f4 0x142b9c470
// src: PC_PDB_2019 0x142a268a0: fWeaponBashSkillUseMult. One definition, two functions: its dynamic initializer 0x142a268a0 and its atexit
// destructor 0x142b9c470.
SettingT<GameSettingCollection> fWeaponBashSkillUseMult("fWeaponBashSkillUseMult", 0.0f);

// @f4 0x142b9c4b0
// src: PC_PDB_2019 0x142a26910: fWeaponBlockSkillUseBase. One definition, two functions: its dynamic initializer 0x142a26910 and its atexit
// destructor 0x142b9c4b0.
SettingT<GameSettingCollection> fWeaponBlockSkillUseBase("fWeaponBlockSkillUseBase", 0.0f);

// @f4 0x142b9c4f0
// src: PC_PDB_2019 0x142a26980: fWeaponBlockSkillUseMult. One definition, two functions: its dynamic initializer 0x142a26980 and its atexit
// destructor 0x142b9c4f0.
SettingT<GameSettingCollection> fWeaponBlockSkillUseMult("fWeaponBlockSkillUseMult", 1.0f);

// @f4 0x142b9c530
// src: PC_PDB_2019 0x142a269f0: fWeaponClutterKnockBipedScale. One definition, two functions: its dynamic initializer 0x142a269f0 and its atexit
// destructor 0x142b9c530.
SettingT<GameSettingCollection> fWeaponClutterKnockBipedScale("fWeaponClutterKnockBipedScale", 5.0f);

// @f4 0x142b9c570
// src: PC_PDB_2019 0x142a26a60: fWeaponClutterKnockMaxWeaponMass. One definition, two functions: its dynamic initializer 0x142a26a60 and its atexit
// destructor 0x142b9c570.
SettingT<GameSettingCollection> fWeaponClutterKnockMaxWeaponMass("fWeaponClutterKnockMaxWeaponMass", 5.0f);

// @f4 0x142b9c5b0
// src: PC_PDB_2019 0x142a26ad0: fWeaponClutterKnockMinClutterMass. One definition, two functions: its dynamic initializer 0x142a26ad0 and its atexit
// destructor 0x142b9c5b0.
SettingT<GameSettingCollection> fWeaponClutterKnockMinClutterMass("fWeaponClutterKnockMinClutterMass", 15.0f);

// @f4 0x142b9c5f0
// src: PC_PDB_2019 0x142a26b40: fWeaponClutterKnockMult. One definition, two functions: its dynamic initializer 0x142a26b40 and its atexit
// destructor 0x142b9c5f0.
SettingT<GameSettingCollection> fWeaponClutterKnockMult("fWeaponClutterKnockMult", 750.0f);

// @f4 0x142b9c630
// src: PC_PDB_2019 0x142a26bb0: fWeaponConditionJam10. One definition, two functions: its dynamic initializer 0x142a26bb0 and its atexit
// destructor 0x142b9c630.
SettingT<GameSettingCollection> fWeaponConditionJam10("fWeaponConditionJam10", 0.0f);

// @f4 0x142b9c670
// src: PC_PDB_2019 0x142a26c20: fWeaponConditionJam1. One definition, two functions: its dynamic initializer 0x142a26c20 and its atexit
// destructor 0x142b9c670.
SettingT<GameSettingCollection> fWeaponConditionJam1("fWeaponConditionJam1", 0.4f);

// @f4 0x142b9c6b0
// src: PC_PDB_2019 0x142a26c90: fWeaponConditionJam2. One definition, two functions: its dynamic initializer 0x142a26c90 and its atexit
// destructor 0x142b9c6b0.
SettingT<GameSettingCollection> fWeaponConditionJam2("fWeaponConditionJam2", 0.2f);

// @f4 0x142b9c6f0
// src: PC_PDB_2019 0x142a26d00: fWeaponConditionJam3. One definition, two functions: its dynamic initializer 0x142a26d00 and its atexit
// destructor 0x142b9c6f0.
SettingT<GameSettingCollection> fWeaponConditionJam3("fWeaponConditionJam3", 0.1f);

// @f4 0x142b9c730
// src: PC_PDB_2019 0x142a26d70: fWeaponConditionJam4. One definition, two functions: its dynamic initializer 0x142a26d70 and its atexit
// destructor 0x142b9c730.
SettingT<GameSettingCollection> fWeaponConditionJam4("fWeaponConditionJam4", 0.05f);

// @f4 0x142b9c770
// src: PC_PDB_2019 0x142a26de0: fWeaponConditionJam5. One definition, two functions: its dynamic initializer 0x142a26de0 and its atexit
// destructor 0x142b9c770.
SettingT<GameSettingCollection> fWeaponConditionJam5("fWeaponConditionJam5", 0.0f);

// @f4 0x142b9c7b0
// src: PC_PDB_2019 0x142a26e50: fWeaponConditionJam6. One definition, two functions: its dynamic initializer 0x142a26e50 and its atexit
// destructor 0x142b9c7b0.
SettingT<GameSettingCollection> fWeaponConditionJam6("fWeaponConditionJam6", 0.0f);

// @f4 0x142b9c7f0
// src: PC_PDB_2019 0x142a26ec0: fWeaponConditionJam7. One definition, two functions: its dynamic initializer 0x142a26ec0 and its atexit
// destructor 0x142b9c7f0.
SettingT<GameSettingCollection> fWeaponConditionJam7("fWeaponConditionJam7", 0.0f);

// @f4 0x142b9c830
// src: PC_PDB_2019 0x142a26f30: fWeaponConditionJam8. One definition, two functions: its dynamic initializer 0x142a26f30 and its atexit
// destructor 0x142b9c830.
SettingT<GameSettingCollection> fWeaponConditionJam8("fWeaponConditionJam8", 0.0f);

// @f4 0x142b9c870
// src: PC_PDB_2019 0x142a26fa0: fWeaponConditionJam9. One definition, two functions: its dynamic initializer 0x142a26fa0 and its atexit
// destructor 0x142b9c870.
SettingT<GameSettingCollection> fWeaponConditionJam9("fWeaponConditionJam9", 0.0f);

// @f4 0x142b9c8b0
// src: PC_PDB_2019 0x142a27010: fWeaponConditionRateOfFire10. One definition, two functions: its dynamic initializer 0x142a27010 and its atexit
// destructor 0x142b9c8b0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire10("fWeaponConditionRateOfFire10", 1.0f);

// @f4 0x142b9c8f0
// src: PC_PDB_2019 0x142a27080: fWeaponConditionRateOfFire1. One definition, two functions: its dynamic initializer 0x142a27080 and its atexit
// destructor 0x142b9c8f0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire1("fWeaponConditionRateOfFire1", 0.5f);

// @f4 0x142b9c930
// src: PC_PDB_2019 0x142a270f0: fWeaponConditionRateOfFire2. One definition, two functions: its dynamic initializer 0x142a270f0 and its atexit
// destructor 0x142b9c930.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire2("fWeaponConditionRateOfFire2", 0.55f);

// @f4 0x142b9c970
// src: PC_PDB_2019 0x142a27160: fWeaponConditionRateOfFire3. One definition, two functions: its dynamic initializer 0x142a27160 and its atexit
// destructor 0x142b9c970.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire3("fWeaponConditionRateOfFire3", 0.6f);

// @f4 0x142b9c9b0
// src: PC_PDB_2019 0x142a271d0: fWeaponConditionRateOfFire4. One definition, two functions: its dynamic initializer 0x142a271d0 and its atexit
// destructor 0x142b9c9b0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire4("fWeaponConditionRateOfFire4", 0.65f);

// @f4 0x142b9c9f0
// src: PC_PDB_2019 0x142a27240: fWeaponConditionRateOfFire5. One definition, two functions: its dynamic initializer 0x142a27240 and its atexit
// destructor 0x142b9c9f0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire5("fWeaponConditionRateOfFire5", 0.7f);

// @f4 0x142b9ca30
// src: PC_PDB_2019 0x142a272b0: fWeaponConditionRateOfFire6. One definition, two functions: its dynamic initializer 0x142a272b0 and its atexit
// destructor 0x142b9ca30.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire6("fWeaponConditionRateOfFire6", 0.75f);

// @f4 0x142b9ca70
// src: PC_PDB_2019 0x142a27320: fWeaponConditionRateOfFire7. One definition, two functions: its dynamic initializer 0x142a27320 and its atexit
// destructor 0x142b9ca70.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire7("fWeaponConditionRateOfFire7", 0.8f);

// @f4 0x142b9cab0
// src: PC_PDB_2019 0x142a27390: fWeaponConditionRateOfFire8. One definition, two functions: its dynamic initializer 0x142a27390 and its atexit
// destructor 0x142b9cab0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire8("fWeaponConditionRateOfFire8", 0.85f);

// @f4 0x142b9caf0
// src: PC_PDB_2019 0x142a27400: fWeaponConditionRateOfFire9. One definition, two functions: its dynamic initializer 0x142a27400 and its atexit
// destructor 0x142b9caf0.
SettingT<GameSettingCollection> fWeaponConditionRateOfFire9("fWeaponConditionRateOfFire9", 0.9f);

// @f4 0x142b9cb30
// src: PC_PDB_2019 0x142a27470: fWeaponConditionReloadJam10. One definition, two functions: its dynamic initializer 0x142a27470 and its atexit
// destructor 0x142b9cb30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam10("fWeaponConditionReloadJam10", 0.0f);

// @f4 0x142b9cb70
// src: PC_PDB_2019 0x142a274e0: fWeaponConditionReloadJam1. One definition, two functions: its dynamic initializer 0x142a274e0 and its atexit
// destructor 0x142b9cb70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam1("fWeaponConditionReloadJam1", 1.0f);

// @f4 0x142b9cbb0
// src: PC_PDB_2019 0x142a27550: fWeaponConditionReloadJam2. One definition, two functions: its dynamic initializer 0x142a27550 and its atexit
// destructor 0x142b9cbb0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam2("fWeaponConditionReloadJam2", 0.75f);

// @f4 0x142b9cbf0
// src: PC_PDB_2019 0x142a275c0: fWeaponConditionReloadJam3. One definition, two functions: its dynamic initializer 0x142a275c0 and its atexit
// destructor 0x142b9cbf0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam3("fWeaponConditionReloadJam3", 0.5f);

// @f4 0x142b9cc30
// src: PC_PDB_2019 0x142a27630: fWeaponConditionReloadJam4. One definition, two functions: its dynamic initializer 0x142a27630 and its atexit
// destructor 0x142b9cc30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam4("fWeaponConditionReloadJam4", 0.25f);

// @f4 0x142b9cc70
// src: PC_PDB_2019 0x142a276a0: fWeaponConditionReloadJam5. One definition, two functions: its dynamic initializer 0x142a276a0 and its atexit
// destructor 0x142b9cc70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam5("fWeaponConditionReloadJam5", 0.1f);

// @f4 0x142b9ccb0
// src: PC_PDB_2019 0x142a27710: fWeaponConditionReloadJam6. One definition, two functions: its dynamic initializer 0x142a27710 and its atexit
// destructor 0x142b9ccb0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam6("fWeaponConditionReloadJam6", 0.0f);

// @f4 0x142b9ccf0
// src: PC_PDB_2019 0x142a27780: fWeaponConditionReloadJam7. One definition, two functions: its dynamic initializer 0x142a27780 and its atexit
// destructor 0x142b9ccf0.
SettingT<GameSettingCollection> fWeaponConditionReloadJam7("fWeaponConditionReloadJam7", 0.0f);

// @f4 0x142b9cd30
// src: PC_PDB_2019 0x142a277f0: fWeaponConditionReloadJam8. One definition, two functions: its dynamic initializer 0x142a277f0 and its atexit
// destructor 0x142b9cd30.
SettingT<GameSettingCollection> fWeaponConditionReloadJam8("fWeaponConditionReloadJam8", 0.0f);

// @f4 0x142b9cd70
// src: PC_PDB_2019 0x142a27860: fWeaponConditionReloadJam9. One definition, two functions: its dynamic initializer 0x142a27860 and its atexit
// destructor 0x142b9cd70.
SettingT<GameSettingCollection> fWeaponConditionReloadJam9("fWeaponConditionReloadJam9", 0.0f);

// @f4 0x142b9cdb0
// src: PC_PDB_2019 0x142a278d0: fWeaponConditionSpread10. One definition, two functions: its dynamic initializer 0x142a278d0 and its atexit
// destructor 0x142b9cdb0.
SettingT<GameSettingCollection> fWeaponConditionSpread10("fWeaponConditionSpread10", 0.0f);

// @f4 0x142b9cdf0
// src: PC_PDB_2019 0x142a27940: fWeaponConditionSpread1. One definition, two functions: its dynamic initializer 0x142a27940 and its atexit
// destructor 0x142b9cdf0.
SettingT<GameSettingCollection> fWeaponConditionSpread1("fWeaponConditionSpread1", 1.0f);

// @f4 0x142b9ce30
// src: PC_PDB_2019 0x142a279b0: fWeaponConditionSpread2. One definition, two functions: its dynamic initializer 0x142a279b0 and its atexit
// destructor 0x142b9ce30.
SettingT<GameSettingCollection> fWeaponConditionSpread2("fWeaponConditionSpread2", 0.8f);

// @f4 0x142b9ce70
// src: PC_PDB_2019 0x142a27a20: fWeaponConditionSpread3. One definition, two functions: its dynamic initializer 0x142a27a20 and its atexit
// destructor 0x142b9ce70.
SettingT<GameSettingCollection> fWeaponConditionSpread3("fWeaponConditionSpread3", 0.7f);

// @f4 0x142b9ceb0
// src: PC_PDB_2019 0x142a27a90: fWeaponConditionSpread4. One definition, two functions: its dynamic initializer 0x142a27a90 and its atexit
// destructor 0x142b9ceb0.
SettingT<GameSettingCollection> fWeaponConditionSpread4("fWeaponConditionSpread4", 0.6f);

// @f4 0x142b9cef0
// src: PC_PDB_2019 0x142a27b00: fWeaponConditionSpread5. One definition, two functions: its dynamic initializer 0x142a27b00 and its atexit
// destructor 0x142b9cef0.
SettingT<GameSettingCollection> fWeaponConditionSpread5("fWeaponConditionSpread5", 0.5f);

// @f4 0x142b9cf30
// src: PC_PDB_2019 0x142a27b70: fWeaponConditionSpread6. One definition, two functions: its dynamic initializer 0x142a27b70 and its atexit
// destructor 0x142b9cf30.
SettingT<GameSettingCollection> fWeaponConditionSpread6("fWeaponConditionSpread6", 0.4f);

// @f4 0x142b9cf70
// src: PC_PDB_2019 0x142a27be0: fWeaponConditionSpread7. One definition, two functions: its dynamic initializer 0x142a27be0 and its atexit
// destructor 0x142b9cf70.
SettingT<GameSettingCollection> fWeaponConditionSpread7("fWeaponConditionSpread7", 0.3f);

// @f4 0x142b9cfb0
// src: PC_PDB_2019 0x142a27c50: fWeaponConditionSpread8. One definition, two functions: its dynamic initializer 0x142a27c50 and its atexit
// destructor 0x142b9cfb0.
SettingT<GameSettingCollection> fWeaponConditionSpread8("fWeaponConditionSpread8", 0.2f);

// @f4 0x142b9cff0
// src: PC_PDB_2019 0x142a27cc0: fWeaponConditionSpread9. One definition, two functions: its dynamic initializer 0x142a27cc0 and its atexit
// destructor 0x142b9cff0.
SettingT<GameSettingCollection> fWeaponConditionSpread9("fWeaponConditionSpread9", 0.1f);

// @f4 0x142b9d030
// src: PC_PDB_2019 0x142a27d30: fWeaponTwoHandedAnimationSpeedMult. One definition, two functions: its dynamic initializer 0x142a27d30 and its atexit
// destructor 0x142b9d030.
SettingT<GameSettingCollection> fWeaponTwoHandedAnimationSpeedMult("fWeaponTwoHandedAnimationSpeedMult", 1.5f);

// @f4 0x142b9d070
// src: PC_PDB_2019 0x142a27da0: iAICombatMaxAllySummonCount. One definition, two functions: its dynamic initializer 0x142a27da0 and its atexit
// destructor 0x142b9d070.
SettingT<GameSettingCollection> iAICombatMaxAllySummonCount("iAICombatMaxAllySummonCount", 3);

// @f4 0x142b9d0b0
// src: PC_PDB_2019 0x142a27e00: iAICombatMinDetection. One definition, two functions: its dynamic initializer 0x142a27e00 and its atexit
// destructor 0x142b9d0b0.
SettingT<GameSettingCollection> iAICombatMinDetection("iAICombatMinDetection", -50);

// @f4 0x142b9d0f0
// src: PC_PDB_2019 0x142a27e60: iAICombatRestoreHealthPercentage. One definition, two functions: its dynamic initializer 0x142a27e60 and its atexit
// destructor 0x142b9d0f0.
SettingT<GameSettingCollection> iAICombatRestoreHealthPercentage("iAICombatRestoreHealthPercentage", 30);

// @f4 0x142b9d130
// src: PC_PDB_2019 0x142a27ec0: iAICombatRestoreMagickaPercentage. One definition, two functions: its dynamic initializer 0x142a27ec0 and its atexit
// destructor 0x142b9d130.
SettingT<GameSettingCollection> iAICombatRestoreMagickaPercentage("iAICombatRestoreMagickaPercentage", 30);

// @f4 0x142b9d170
// src: PC_PDB_2019 0x142a27f20: iAIFleeMaxHitCount. One definition, two functions: its dynamic initializer 0x142a27f20 and its atexit
// destructor 0x142b9d170.
SettingT<GameSettingCollection> iAIFleeMaxHitCount("iAIFleeMaxHitCount", 3);

// @f4 0x142b9d1b0
// src: PC_PDB_2019 0x142a27f80: iAINPCRacePowerChance. One definition, two functions: its dynamic initializer 0x142a27f80 and its atexit
// destructor 0x142b9d1b0.
SettingT<GameSettingCollection> iAINPCRacePowerChance("iAINPCRacePowerChance", 5);

// @f4 0x142b9d1f0
// src: PC_PDB_2019 0x142a27fe0: iAimingNumIterations. One definition, two functions: its dynamic initializer 0x142a27fe0 and its atexit
// destructor 0x142b9d1f0.
SettingT<GameSettingCollection> iAimingNumIterations("iAimingNumIterations", 10);

// @f4 0x142b9d230
// src: PC_PDB_2019 0x142a28040: iArmorDamageBootsChance. One definition, two functions: its dynamic initializer 0x142a28040 and its atexit
// destructor 0x142b9d230.
SettingT<GameSettingCollection> iArmorDamageBootsChance("iArmorDamageBootsChance", 10);

// @f4 0x142b9d270
// src: PC_PDB_2019 0x142a280a0: iArmorDamageCuirassChance. One definition, two functions: its dynamic initializer 0x142a280a0 and its atexit
// destructor 0x142b9d270.
SettingT<GameSettingCollection> iArmorDamageCuirassChance("iArmorDamageCuirassChance", 25);

// @f4 0x142b9d2b0
// src: PC_PDB_2019 0x142a28100: iArmorDamageGauntletsChance. One definition, two functions: its dynamic initializer 0x142a28100 and its atexit
// destructor 0x142b9d2b0.
SettingT<GameSettingCollection> iArmorDamageGauntletsChance("iArmorDamageGauntletsChance", 10);

// @f4 0x142b9d2f0
// src: PC_PDB_2019 0x142a28160: iArmorDamageGreavesChance. One definition, two functions: its dynamic initializer 0x142a28160 and its atexit
// destructor 0x142b9d2f0.
SettingT<GameSettingCollection> iArmorDamageGreavesChance("iArmorDamageGreavesChance", 15);

// @f4 0x142b9d330
// src: PC_PDB_2019 0x142a281c0: iArmorDamageHelmChance. One definition, two functions: its dynamic initializer 0x142a281c0 and its atexit
// destructor 0x142b9d330.
SettingT<GameSettingCollection> iArmorDamageHelmChance("iArmorDamageHelmChance", 10);

// @f4 0x142b9d370
// src: PC_PDB_2019 0x142a28220: iArmorDamageShieldChance. One definition, two functions: its dynamic initializer 0x142a28220 and its atexit
// destructor 0x142b9d370.
SettingT<GameSettingCollection> iArmorDamageShieldChance("iArmorDamageShieldChance", 30);

// @f4 0x142b9d3b0
// src: PC_PDB_2019 0x142a28280: iArrowInventoryChance. One definition, two functions: its dynamic initializer 0x142a28280 and its atexit
// destructor 0x142b9d3b0.
SettingT<GameSettingCollection> iArrowInventoryChance("iArrowInventoryChance", 50);

// @f4 0x142b9d3f0
// src: PC_PDB_2019 0x142a282e0: iArrowMaxCount. One definition, two functions: its dynamic initializer 0x142a282e0 and its atexit
// destructor 0x142b9d3f0.
SettingT<GameSettingCollection> iArrowMaxCount("iArrowMaxCount", 32);

// @f4 0x142b9d430
// src: PC_PDB_2019 0x142a28340: iAvoidHurtingNonTargetsResponsibility. One definition, two functions: its dynamic initializer 0x142a28340 and its atexit
// destructor 0x142b9d430.
SettingT<GameSettingCollection> iAvoidHurtingNonTargetsResponsibility("iAvoidHurtingNonTargetsResponsibility", 50);

// @f4 0x142b9d470
// src: PC_PDB_2019 0x142a283a0: iBallisticProjectilePathPickSegments. One definition, two functions: its dynamic initializer 0x142a283a0 and its atexit
// destructor 0x142b9d470.
SettingT<GameSettingCollection> iBallisticProjectilePathPickSegments("iBallisticProjectilePathPickSegments", 4);

// @f4 0x142b9d4b0
// src: PC_PDB_2019 0x142a28400: iBallisticProjectilePathPickSegmentsPlayer. One definition, two functions: its dynamic initializer 0x142a28400 and its atexit
// destructor 0x142b9d4b0.
SettingT<GameSettingCollection> iBallisticProjectilePathPickSegmentsPlayer("iBallisticProjectilePathPickSegmentsPlayer", 32);

// @f4 0x142b9d4f0
// src: PC_PDB_2019 0x142a28460: iBloodSplatterMaxCount. One definition, two functions: its dynamic initializer 0x142a28460 and its atexit
// destructor 0x142b9d4f0.
SettingT<GameSettingCollection> iBloodSplatterMaxCount("iBloodSplatterMaxCount", 10);

// @f4 0x142b9d530
// src: PC_PDB_2019 0x142a284c0: iCombatCastDrainMinimumValue. One definition, two functions: its dynamic initializer 0x142a284c0 and its atexit
// destructor 0x142b9d530.
SettingT<GameSettingCollection> iCombatCastDrainMinimumValue("iCombatCastDrainMinimumValue", 1);

// @f4 0x142b9d570
// src: PC_PDB_2019 0x142a28520: iCombatDismemberPartChance. One definition, two functions: its dynamic initializer 0x142a28520 and its atexit
// destructor 0x142b9d570.
SettingT<GameSettingCollection> iCombatDismemberPartChance("iCombatDismemberPartChance", 25);

// @f4 0x142b9d5b0
// src: PC_PDB_2019 0x142a28580: iCombatExplodePartChance. One definition, two functions: its dynamic initializer 0x142a28580 and its atexit
// destructor 0x142b9d5b0.
SettingT<GameSettingCollection> iCombatExplodePartChance("iCombatExplodePartChance", 5);

// @f4 0x142b9d5f0
// src: PC_PDB_2019 0x142a285e0: iCombatHighPriorityModifier. One definition, two functions: its dynamic initializer 0x142a285e0 and its atexit
// destructor 0x142b9d5f0.
SettingT<GameSettingCollection> iCombatHighPriorityModifier("iCombatHighPriorityModifier", 100);

// @f4 0x142b9d630
// src: PC_PDB_2019 0x142a28640: iCombatTargetPlayerSoftCap. One definition, two functions: its dynamic initializer 0x142a28640 and its atexit
// destructor 0x142b9d630.
SettingT<GameSettingCollection> iCombatTargetPlayerSoftCap("iCombatTargetPlayerSoftCap", 15);

// @f4 0x142b9d670
// src: PC_PDB_2019 0x142a286a0: iDebrisMaxCount. One definition, two functions: its dynamic initializer 0x142a286a0 and its atexit
// destructor 0x142b9d670.
SettingT<GameSettingCollection> iDebrisMaxCount("iDebrisMaxCount", 25);

// @f4 0x142b9d6b0
// src: PC_PDB_2019 0x142a28700: iDismemberBloodDecalCount. One definition, two functions: its dynamic initializer 0x142a28700 and its atexit
// destructor 0x142b9d6b0.
SettingT<GameSettingCollection> iDismemberBloodDecalCount("iDismemberBloodDecalCount", 10);

// @f4 0x142b9d6f0
// src: PC_PDB_2019 0x142a28760: iIronSightsDOFMode. One definition, two functions: its dynamic initializer 0x142a28760 and its atexit
// destructor 0x142b9d6f0.
SettingT<GameSettingCollection> iIronSightsDOFMode("iIronSightsDOFMode", 1);

// @f4 0x142b9d730
// src: PC_PDB_2019 0x142a287c0: iKillCamLevelOffset. One definition, two functions: its dynamic initializer 0x142a287c0 and its atexit
// destructor 0x142b9d730.
SettingT<GameSettingCollection> iKillCamLevelOffset("iKillCamLevelOffset", 4);

// @f4 0x142b9d770
// src: PC_PDB_2019 0x142a28820: iLargeProjectilePickCount. One definition, two functions: its dynamic initializer 0x142a28820 and its atexit
// destructor 0x142b9d770.
SettingT<GameSettingCollection> iLargeProjectilePickCount("iLargeProjectilePickCount", 4);

// @f4 0x142b9d7b0
// src: PC_PDB_2019 0x142a28880: iMessCrippledLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a28880 and its atexit
// destructor 0x142b9d7b0.
SettingT<GameSettingCollection> iMessCrippledLimbExplodeBonus("iMessCrippledLimbExplodeBonus", 50);

// @f4 0x142b9d7f0
// src: PC_PDB_2019 0x142a288e0: iMessIntactLimbDismemberChance. One definition, two functions: its dynamic initializer 0x142a288e0 and its atexit
// destructor 0x142b9d7f0.
SettingT<GameSettingCollection> iMessIntactLimbDismemberChance("iMessIntactLimbDismemberChance", 75);

// @f4 0x142b9d830
// src: PC_PDB_2019 0x142a28940: iMessIntactLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a28940 and its atexit
// destructor 0x142b9d830.
SettingT<GameSettingCollection> iMessIntactLimbExplodeBonus("iMessIntactLimbExplodeBonus", 50);

// @f4 0x142b9d870
// src: PC_PDB_2019 0x142a289a0: iMessTargetedLimbExplodeBonus. One definition, two functions: its dynamic initializer 0x142a289a0 and its atexit
// destructor 0x142b9d870.
SettingT<GameSettingCollection> iMessTargetedLimbExplodeBonus("iMessTargetedLimbExplodeBonus", 50);

// @f4 0x142b9d8b0
// src: PC_PDB_2019 0x142a28a00: iMessTorsoExplodeChance. One definition, two functions: its dynamic initializer 0x142a28a00 and its atexit
// destructor 0x142b9d8b0.
SettingT<GameSettingCollection> iMessTorsoExplodeChance("iMessTorsoExplodeChance", 50);

// @f4 0x142b9d8f0
// src: PC_PDB_2019 0x142a28a60: iMineDisarmExperience. One definition, two functions: its dynamic initializer 0x142a28a60 and its atexit
// destructor 0x142b9d8f0.
SettingT<GameSettingCollection> iMineDisarmExperience("iMineDisarmExperience", 0);

// @f4 0x142b9d930
// src: PC_PDB_2019 0x142a28ac0: iPartialCrippleAV. One definition, two functions: its dynamic initializer 0x142a28ac0 and its atexit
// destructor 0x142b9d930.
SettingT<GameSettingCollection> iPartialCrippleAV("iPartialCrippleAV", 30);

// @f4 0x142b9d970
// src: PC_PDB_2019 0x142a28b20: iPerkAttackDisarmChance. One definition, two functions: its dynamic initializer 0x142a28b20 and its atexit
// destructor 0x142b9d970.
SettingT<GameSettingCollection> iPerkAttackDisarmChance("iPerkAttackDisarmChance", 5);

// @f4 0x142b9d9b0
// src: PC_PDB_2019 0x142a28b80: iPerkBlockDisarmChance. One definition, two functions: its dynamic initializer 0x142a28b80 and its atexit
// destructor 0x142b9d9b0.
SettingT<GameSettingCollection> iPerkBlockDisarmChance("iPerkBlockDisarmChance", 5);

// @f4 0x142b9d9f0
// src: PC_PDB_2019 0x142a28be0: iPerkBlockStaggerChance. One definition, two functions: its dynamic initializer 0x142a28be0 and its atexit
// destructor 0x142b9d9f0.
SettingT<GameSettingCollection> iPerkBlockStaggerChance("iPerkBlockStaggerChance", 5);

// @f4 0x142b9da30
// src: PC_PDB_2019 0x142a28c40: iPerkGrenadeTrajectorySplineColor. One definition, two functions: its dynamic initializer 0x142a28c40 and its atexit
// destructor 0x142b9da30.
SettingT<GameSettingCollection> iPerkGrenadeTrajectorySplineColor("iPerkGrenadeTrajectorySplineColor", 7076989);

// @f4 0x142b9da70
// src: PC_PDB_2019 0x142a28ca0: iPerkGrenadeTrajectorySplineSliceCount. One definition, two functions: its dynamic initializer 0x142a28ca0 and its atexit
// destructor 0x142b9da70.
SettingT<GameSettingCollection> iPerkGrenadeTrajectorySplineSliceCount("iPerkGrenadeTrajectorySplineSliceCount", 12);

// @f4 0x142b9dab0
// src: PC_PDB_2019 0x142a28d00: iPerkGrenadeTrajectoryStartSegmentCount. One definition, two functions: its dynamic initializer 0x142a28d00 and its atexit
// destructor 0x142b9dab0.
SettingT<GameSettingCollection> iPerkGrenadeTrajectoryStartSegmentCount("iPerkGrenadeTrajectoryStartSegmentCount", 10);

// @f4 0x142b9daf0
// src: PC_PDB_2019 0x142a28d60: iPerkHandToHandBlockRecoilChance. One definition, two functions: its dynamic initializer 0x142a28d60 and its atexit
// destructor 0x142b9daf0.
SettingT<GameSettingCollection> iPerkHandToHandBlockRecoilChance("iPerkHandToHandBlockRecoilChance", 25);

// @f4 0x142b9db30
// src: PC_PDB_2019 0x142a28dc0: iPerkLightArmorMasterMinSum. One definition, two functions: its dynamic initializer 0x142a28dc0 and its atexit
// destructor 0x142b9db30.
SettingT<GameSettingCollection> iPerkLightArmorMasterMinSum("iPerkLightArmorMasterMinSum", 5);

// @f4 0x142b9db70
// src: PC_PDB_2019 0x142a28e20: iPerkMarksmanKnockdownChance. One definition, two functions: its dynamic initializer 0x142a28e20 and its atexit
// destructor 0x142b9db70.
SettingT<GameSettingCollection> iPerkMarksmanKnockdownChance("iPerkMarksmanKnockdownChance", 5);

// @f4 0x142b9dbb0
// src: PC_PDB_2019 0x142a28e80: iPerkMarksmanParalyzeChance. One definition, two functions: its dynamic initializer 0x142a28e80 and its atexit
// destructor 0x142b9dbb0.
SettingT<GameSettingCollection> iPerkMarksmanParalyzeChance("iPerkMarksmanParalyzeChance", 5);

// @f4 0x142b9dbf0
// src: PC_PDB_2019 0x142a28ee0: iPlayerCoverPeekIntervalCount. One definition, two functions: its dynamic initializer 0x142a28ee0 and its atexit
// destructor 0x142b9dbf0.
SettingT<GameSettingCollection> iPlayerCoverPeekIntervalCount("iPlayerCoverPeekIntervalCount", 8);

// @f4 0x142b9dc30
// src: PC_PDB_2019 0x142a28f40: iPlayerCoverPeekOverIntervalCount. One definition, two functions: its dynamic initializer 0x142a28f40 and its atexit
// destructor 0x142b9dc30.
SettingT<GameSettingCollection> iPlayerCoverPeekOverIntervalCount("iPlayerCoverPeekOverIntervalCount", 2);

// @f4 0x142b9dc70
// src: PC_PDB_2019 0x142a28fa0: iProjectileMaxRefCount. One definition, two functions: its dynamic initializer 0x142a28fa0 and its atexit
// destructor 0x142b9dc70.
SettingT<GameSettingCollection> iProjectileMaxRefCount("iProjectileMaxRefCount", 15);

// @f4 0x142b9dcb0
// src: PC_PDB_2019 0x142a29000: iProjectileMineShooterCanTrigger. One definition, two functions: its dynamic initializer 0x142a29000 and its atexit
// destructor 0x142b9dcb0.
SettingT<GameSettingCollection> iProjectileMineShooterCanTrigger("iProjectileMineShooterCanTrigger", 0);

// @f4 0x142b9dcf0
// src: PC_PDB_2019 0x142a29060: iStaggerAttackChance. One definition, two functions: its dynamic initializer 0x142a29060 and its atexit
// destructor 0x142b9dcf0.
SettingT<GameSettingCollection> iStaggerAttackChance("iStaggerAttackChance", 100);

// @f4 0x142b9dd30
// src: PC_PDB_2019 0x142a290c0: iStaggerBlockOffset. One definition, two functions: its dynamic initializer 0x142a290c0 and its atexit
// destructor 0x142b9dd30.
SettingT<GameSettingCollection> iStaggerBlockOffset("iStaggerBlockOffset", 1);

// @f4 0x142b9dd70
// src: PC_PDB_2019 0x142a29120: iVATSCameraHitDist. One definition, two functions: its dynamic initializer 0x142a29120 and its atexit
// destructor 0x142b9dd70.
SettingT<GameSettingCollection> iVATSCameraHitDist("iVATSCameraHitDist", 100);

// @f4 0x142b9ddb0
// src: PC_PDB_2019 0x142a29180: iVATSStrangerMaxHP. One definition, two functions: its dynamic initializer 0x142a29180 and its atexit
// destructor 0x142b9ddb0.
SettingT<GameSettingCollection> iVATSStrangerMaxHP("iVATSStrangerMaxHP", 50);

// @f4 0x142b9ddf0
// src: PC_PDB_2019 0x142a291e0: iWeaponCriticalHitDropChance. One definition, two functions: its dynamic initializer 0x142a291e0 and its atexit
// destructor 0x142b9ddf0.
SettingT<GameSettingCollection> iWeaponCriticalHitDropChance("iWeaponCriticalHitDropChance", 100);

// @f4 0x142b9de30
// src: PC_PDB_2019 0x142a29240: sActivateCreatureCalmed. One definition, two functions: its dynamic initializer 0x142a29240 and its atexit
// destructor 0x142b9de30.
SettingT<GameSettingCollection> sActivateCreatureCalmed("sActivateCreatureCalmed", "The creature is calmed and cannot respond.");

// @f4 0x142b9de70
// src: PC_PDB_2019 0x142a292a0: sActivateNPCCalmed. One definition, two functions: its dynamic initializer 0x142a292a0 and its atexit
// destructor 0x142b9de70.
SettingT<GameSettingCollection> sActivateNPCCalmed("sActivateNPCCalmed", "is calmed and cannot respond.");

// @f4 0x142b9deb0
// src: PC_PDB_2019 0x142a29300: sBloodParticleDefault. One definition, two functions: its dynamic initializer 0x142a29300 and its atexit
// destructor 0x142b9deb0.
SettingT<GameSettingCollection> sBloodParticleDefault("sBloodParticleDefault", "Effects\\BloodSpray.nif");

// @f4 0x142b9def0
// src: PC_PDB_2019 0x142a29360: sBloodParticleMeleeDefault. One definition, two functions: its dynamic initializer 0x142a29360 and its atexit
// destructor 0x142b9def0.
SettingT<GameSettingCollection> sBloodParticleMeleeDefault("sBloodParticleMeleeDefault", "Effects\\ImpactMeleeBloodSpray01.nif");

// @f4 0x142b9df30
// src: PC_PDB_2019 0x142a293c0: sBloodSplatterAlpha01OPTFilename. One definition, two functions: its dynamic initializer 0x142a293c0 and its atexit
// destructor 0x142b9df30.
SettingT<GameSettingCollection> sBloodSplatterAlpha01OPTFilename("sBloodSplatterAlpha01OPTFilename", "Textures\\Gore\\ScreenBloodAlpha01OPT.dds");

// @f4 0x142b9df70
// src: PC_PDB_2019 0x142a29420: sBloodSplatterColor01OPTFilename. One definition, two functions: its dynamic initializer 0x142a29420 and its atexit
// destructor 0x142b9df70.
SettingT<GameSettingCollection> sBloodSplatterColor01OPTFilename("sBloodSplatterColor01OPTFilename", "Textures\\Gore\\ScreenBloodColor01OPT.dds");

// @f4 0x142b9dfb0
// src: PC_PDB_2019 0x142a29480: sBloodSplatterFlare01Filename. One definition, two functions: its dynamic initializer 0x142a29480 and its atexit
// destructor 0x142b9dfb0.
SettingT<GameSettingCollection> sBloodSplatterFlare01Filename("sBloodSplatterFlare01Filename", "Textures\\Effects\\FXBloodFlare.dds");

// @f4 0x142b9dff0
// src: PC_PDB_2019 0x142a294e0: sBloodTextureDefault. One definition, two functions: its dynamic initializer 0x142a294e0 and its atexit
// destructor 0x142b9dff0.
SettingT<GameSettingCollection> sBloodTextureDefault("sBloodTextureDefault", "Effects\\blooddecal.dds");

// @f4 0x142b9e030
// src: PC_PDB_2019 0x142a29540: sDismemberParticleDefault. One definition, two functions: its dynamic initializer 0x142a29540 and its atexit
// destructor 0x142b9e030.
SettingT<GameSettingCollection> sDismemberParticleDefault("sDismemberParticleDefault", "Gore\\BloodSprayLimb01.nif");

// @f4 0x142b9e070
// src: PC_PDB_2019 0x142a295a0: sDismemberRobotParticleDefault. One definition, two functions: its dynamic initializer 0x142a295a0 and its atexit
// destructor 0x142b9e070.
SettingT<GameSettingCollection> sDismemberRobotParticleDefault("sDismemberRobotParticleDefault", "Gore\\RobotLimbSpray01.nif");

// @f4 0x142b9e0b0
// src: PC_PDB_2019 0x142a29600: sImpactParticleConcreteDefault. One definition, two functions: its dynamic initializer 0x142a29600 and its atexit
// destructor 0x142b9e0b0.
SettingT<GameSettingCollection> sImpactParticleConcreteDefault("sImpactParticleConcreteDefault", "Effects\\ImpactBallisticConcrete01.nif");

// @f4 0x142b9e0f0
// src: PC_PDB_2019 0x142a29660: sImpactParticleMetalDefault. One definition, two functions: its dynamic initializer 0x142a29660 and its atexit
// destructor 0x142b9e0f0.
SettingT<GameSettingCollection> sImpactParticleMetalDefault("sImpactParticleMetalDefault", "Effects\\ImpactBallisticMetal01.nif");

// @f4 0x142b9e130
// src: PC_PDB_2019 0x142a296c0: sImpactParticleWoodDefault. One definition, two functions: its dynamic initializer 0x142a296c0 and its atexit
// destructor 0x142b9e130.
SettingT<GameSettingCollection> sImpactParticleWoodDefault("sImpactParticleWoodDefault", "Effects\\ImpactBallisticWood01.nif");

// @f4 0x142b9e170
// src: PC_PDB_2019 0x142a29720: sNormalWeaponsResisted. One definition, two functions: its dynamic initializer 0x142a29720 and its atexit
// destructor 0x142b9e170.
SettingT<GameSettingCollection> sNormalWeaponsResisted("sNormalWeaponsResisted", "Your attack has no effect.");
