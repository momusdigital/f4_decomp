// Functions of game/ai/PlayerCharacter_Combat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aabfa0  game/ai/PlayerCharacter_Combat.cpp:1496
// src: PC_PDB_2019 0x142aabfa0: fDialogueMagnetismFalloffBorder. One definition, two functions: its dynamic initializer 0x142aabfa0 and its atexit
// destructor 0x142be3b80.
SettingT<INISettingCollection> fDialogueMagnetismFalloffBorder("fDialogueMagnetismFalloffBorder:Dialogue", 135.0f);

// @f4 0x142aac010  game/ai/PlayerCharacter_Combat.cpp:1494
// src: PC_PDB_2019 0x142aac010: fDialogueMagnetismInputMovementLimit. One definition, two functions: its dynamic initializer 0x142aac010 and its atexit
// destructor 0x142be3bc0.
SettingT<INISettingCollection> fDialogueMagnetismInputMovementLimit("fDialogueMagnetismInputMovementLimit:Dialogue", 0.5f);

// @f4 0x142aac080  game/ai/PlayerCharacter_Combat.cpp:1495
// src: PC_PDB_2019 0x142aac080: fDialogueMagnetismInputRotationLimit. One definition, two functions: its dynamic initializer 0x142aac080 and its atexit
// destructor 0x142be3c00.
SettingT<INISettingCollection> fDialogueMagnetismInputRotationLimit("fDialogueMagnetismInputRotationLimit:Dialogue", 0.5f);

// @f4 0x142aac0f0  game/ai/PlayerCharacter_Combat.cpp:80
// src: PC_PDB_2019 0x142aac0f0: fIronSightsZoomDefault. One definition, two functions: its dynamic initializer 0x142aac0f0 and its atexit
// destructor 0x142be3c40.
SettingT<INISettingCollection> fIronSightsZoomDefault("fIronSightsZoomDefault:Combat", 50.0f);

// @f4 0x142aac320  game/ai/PlayerCharacter_Combat.cpp:1457
// src: PC_PDB_2019 0x142aac320: fMagnetismFalloffBorderMinRange. One definition, two functions: its dynamic initializer 0x142aac320 and its atexit
// destructor 0x142be3d80.
SettingT<INISettingCollection> fMagnetismFalloffBorderMinRange("fMagnetismFalloffBorderMinRange:Combat", 0.01f);

// @f4 0x142aac390  game/ai/PlayerCharacter_Combat.cpp:1452
// src: PC_PDB_2019 0x142aac390: fMagnetismFalloffBorderWidth. One definition, two functions: its dynamic initializer 0x142aac390 and its atexit
// destructor 0x142be3dc0.
SettingT<INISettingCollection> fMagnetismFalloffBorderWidth("fMagnetismFalloffBorderWidth:Combat", 100.0f);

// @f4 0x142aac400  game/ai/PlayerCharacter_Combat.cpp:1463
// src: PC_PDB_2019 0x142aac400: fMagnetismFalloffExponent. One definition, two functions: its dynamic initializer 0x142aac400 and its atexit
// destructor 0x142be3e00.
SettingT<INISettingCollection> fMagnetismFalloffExponent("fMagnetismFalloffExponent:Combat", 0.7f);

// @f4 0x142aac470  game/ai/PlayerCharacter_Combat.cpp:1471
// src: PC_PDB_2019 0x142aac470: fMagnetismInputMovementLimit. One definition, two functions: its dynamic initializer 0x142aac470 and its atexit
// destructor 0x142be3e40.
SettingT<INISettingCollection> fMagnetismInputMovementLimit("fMagnetismInputMovementLimit:Combat", 0.45f);

// @f4 0x142aac4e0  game/ai/PlayerCharacter_Combat.cpp:1469
// src: PC_PDB_2019 0x142aac4e0: fMagnetismInputRotationPitchLimit. One definition, two functions: its dynamic initializer 0x142aac4e0 and its atexit
// destructor 0x142be3e80.
SettingT<INISettingCollection> fMagnetismInputRotationPitchLimit("fMagnetismInputRotationPitchLimit:Combat", 0.3f);

// @f4 0x142aac5c0  game/ai/PlayerCharacter_Combat.cpp:1486
// src: PC_PDB_2019 0x142aac5c0: fMagnetismInputRotationTargetMoveYawLimit. One definition, two functions: its dynamic initializer 0x142aac5c0 and its atexit
// destructor 0x142be3f00.
SettingT<INISettingCollection> fMagnetismInputRotationTargetMoveYawLimit("fMagnetismInputRotationTargetMoveYawLimit:Combat", 0.1f);

// @f4 0x142aac630  game/ai/PlayerCharacter_Combat.cpp:1470
// src: PC_PDB_2019 0x142aac630: fMagnetismInputRotationYawLimit. One definition, two functions: its dynamic initializer 0x142aac630 and its atexit
// destructor 0x142be3f40.
SettingT<INISettingCollection> fMagnetismInputRotationYawLimit("fMagnetismInputRotationYawLimit:Combat", 0.6f);

// @f4 0x142aac6a0  game/ai/PlayerCharacter_Combat.cpp:1446
// src: PC_PDB_2019 0x142aac6a0: fMagnetismMaxActorDistance. One definition, two functions: its dynamic initializer 0x142aac6a0 and its atexit
// destructor 0x142be3f80.
SettingT<INISettingCollection> fMagnetismMaxActorDistance("fMagnetismMaxActorDistance:Combat", 6000.0f);

// @f4 0x142aac710  game/ai/PlayerCharacter_Combat.cpp:1479
// src: PC_PDB_2019 0x142aac710: fMagnetismMeleeMovementLimit. One definition, two functions: its dynamic initializer 0x142aac710 and its atexit
// destructor 0x142be3fc0.
SettingT<INISettingCollection> fMagnetismMeleeMovementLimit("fMagnetismMeleeMovementLimit:Combat", 0.45f);

// @f4 0x142aac780  game/ai/PlayerCharacter_Combat.cpp:1477
// src: PC_PDB_2019 0x142aac780: fMagnetismMeleeRotationPitchLimit. One definition, two functions: its dynamic initializer 0x142aac780 and its atexit
// destructor 0x142be4000.
SettingT<INISettingCollection> fMagnetismMeleeRotationPitchLimit("fMagnetismMeleeRotationPitchLimit:Combat", 0.3f);

// @f4 0x142aac7f0  game/ai/PlayerCharacter_Combat.cpp:1478
// src: PC_PDB_2019 0x142aac7f0: fMagnetismMeleeRotationYawLimit. One definition, two functions: its dynamic initializer 0x142aac7f0 and its atexit
// destructor 0x142be4040.
SettingT<INISettingCollection> fMagnetismMeleeRotationYawLimit("fMagnetismMeleeRotationYawLimit:Combat", 0.6f);

// @f4 0x142aac860  game/ai/PlayerCharacter_Combat.cpp:1443
// src: PC_PDB_2019 0x142aac860: fMagnetismMinActorWidth. One definition, two functions: its dynamic initializer 0x142aac860 and its atexit
// destructor 0x142be4080.
SettingT<INISettingCollection> fMagnetismMinActorWidth("fMagnetismMinActorWidth:Combat", 60.0f);

// @f4 0x142aac8d0  game/ai/PlayerCharacter_Combat.cpp:1492
// src: PC_PDB_2019 0x142aac8d0: fMagnetismObjHeadingMult. One definition, two functions: its dynamic initializer 0x142aac8d0 and its atexit
// destructor 0x142be40c0.
SettingT<INISettingCollection> fMagnetismObjHeadingMult("fMagnetismObjHeadingMult:Combat", 0.3f);

// @f4 0x142aac940  game/ai/PlayerCharacter_Combat.cpp:1491
// src: PC_PDB_2019 0x142aac940: fMagnetismObjLookingMult. One definition, two functions: its dynamic initializer 0x142aac940 and its atexit
// destructor 0x142be4100.
SettingT<INISettingCollection> fMagnetismObjLookingMult("fMagnetismObjLookingMult:Combat", 0.0f);

// @f4 0x142aac9b0  game/ai/PlayerCharacter_Combat.cpp:1453
// src: PC_PDB_2019 0x142aac9b0: fMagnetismSightsFalloffBorderWidth. One definition, two functions: its dynamic initializer 0x142aac9b0 and its atexit
// destructor 0x142be4140.
SettingT<INISettingCollection> fMagnetismSightsFalloffBorderWidth("fMagnetismSightsFalloffBorderWidth:Combat", 100.0f);

// @f4 0x142aaca20  game/ai/PlayerCharacter_Combat.cpp:1483
// src: PC_PDB_2019 0x142aaca20: fMagnetismSightsInputRotationTargetMoveYaw. One definition, two functions: its dynamic initializer 0x142aaca20 and its atexit
// destructor 0x142be4180.
SettingT<INISettingCollection> fMagnetismSightsInputRotationTargetMoveYaw("fMagnetismSightsInputRotationTargetMoveYaw:Combat", 0.4f);

// @f4 0x142aaca90  game/ai/PlayerCharacter_Combat.cpp:1475
// src: PC_PDB_2019 0x142aaca90: fMagnetismSightsMovementLimit. One definition, two functions: its dynamic initializer 0x142aaca90 and its atexit
// destructor 0x142be41c0.
SettingT<INISettingCollection> fMagnetismSightsMovementLimit("fMagnetismSightsMovementLimit:Combat", 0.45f);

// @f4 0x142aacb00  game/ai/PlayerCharacter_Combat.cpp:1473
// src: PC_PDB_2019 0x142aacb00: fMagnetismSightsRotationPitchLimit. One definition, two functions: its dynamic initializer 0x142aacb00 and its atexit
// destructor 0x142be4200.
SettingT<INISettingCollection> fMagnetismSightsRotationPitchLimit("fMagnetismSightsRotationPitchLimit:Combat", 0.45f);

// @f4 0x142aacb70  game/ai/PlayerCharacter_Combat.cpp:1474
// src: PC_PDB_2019 0x142aacb70: fMagnetismSightsRotationYawLimit. One definition, two functions: its dynamic initializer 0x142aacb70 and its atexit
// destructor 0x142be4240.
SettingT<INISettingCollection> fMagnetismSightsRotationYawLimit("fMagnetismSightsRotationYawLimit:Combat", 0.6f);

// @f4 0x142aacbe0  game/ai/PlayerCharacter_Combat.cpp:1489
// src: PC_PDB_2019 0x142aacbe0: fMagnetismStrafeMinDistance. One definition, two functions: its dynamic initializer 0x142aacbe0 and its atexit
// destructor 0x142be4280.
SettingT<INISettingCollection> fMagnetismStrafeMinDistance("fMagnetismStrafeMinDistance:Combat", 200.0f);

// @f4 0x142aacc50  game/ai/PlayerCharacter_Combat.cpp:1449
// src: PC_PDB_2019 0x142aacc50: fMagnetismTargetScoreAngleWeight. One definition, two functions: its dynamic initializer 0x142aacc50 and its atexit
// destructor 0x142be42c0.
SettingT<INISettingCollection> fMagnetismTargetScoreAngleWeight("fMagnetismTargetScoreAngleWeight:Combat", 6000.0f);

// @f4 0x142aaccc0  game/ai/PlayerCharacter_Combat.cpp:1466
// src: PC_PDB_2019 0x142aaccc0: fMagnetismTargetSpeedMax. One definition, two functions: its dynamic initializer 0x142aaccc0 and its atexit
// destructor 0x142be4300.
SettingT<INISettingCollection> fMagnetismTargetSpeedMax("fMagnetismTargetSpeedMax:Combat", 300.0f);

// @f4 0x142aacd30  game/ai/PlayerCharacter_Combat.cpp:1440
// src: PC_PDB_2019 0x142aacd30: fMagnetismZeroInputFalloffSec. One definition, two functions: its dynamic initializer 0x142aacd30 and its atexit
// destructor 0x142be4340.
SettingT<INISettingCollection> fMagnetismZeroInputFalloffSec("fMagnetismZeroInputFalloffSec:Combat", 0.33f);

// @f4 0x142aacde0  game/ai/PlayerCharacter_Combat.cpp:82
// src: PC_PDB_2019 0x142aacde0: fPlayerBulletAutoAimControllerOffset. One definition, two functions: its dynamic initializer 0x142aacde0 and its atexit
// destructor 0x142be4380.
SettingT<INISettingCollection> fPlayerBulletAutoAimControllerOffset("fPlayerBulletAutoAimControllerOffset:General", 200.0f);

// @f4 0x142aace90  game/ai/PlayerCharacter_Combat.cpp:83
// src: PC_PDB_2019 0x142aace90: fTeammateAutoAimScreenMult. One definition, two functions: its dynamic initializer 0x142aace90 and its atexit
// destructor 0x142be43c0.
SettingT<INISettingCollection> fTeammateAutoAimScreenMult("fTeammateAutoAimScreenMult:Combat", 4.0f);
