// Functions of shared/facegen/BSFaceGenAnimationData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142a51b80  shared/facegen/BSFaceGenAnimationData.cpp:84
namespace ns_init_bBlendPCapEmotions {
// src: PC_PDB_2019 0x142a51b80: bBlendPCapEmotions. One definition, two functions: its dynamic initializer 0x142a51b80 and its atexit
// destructor 0x142bb6290.
SettingT<INISettingCollection> bBlendPCapEmotions("bBlendPCapEmotions:Dialogue", false);
}   // namespace ns_init_bBlendPCapEmotions

// @f4 0x142a52530  shared/facegen/BSFaceGenAnimationData.cpp:52
namespace ns_init_fEyeLeftRightMaximumAngleDegrees {
// src: PC_PDB_2019 0x142a52530: fEyeLeftRightMaximumAngleDegrees. One definition, two functions: its dynamic initializer 0x142a52530 and its atexit
// destructor 0x142bb6810.
SettingT<GameSettingCollection> fEyeLeftRightMaximumAngleDegrees("fEyeLeftRightMaximumAngleDegrees", 45.0f);
}   // namespace ns_init_fEyeLeftRightMaximumAngleDegrees

// @f4 0x142a52760  shared/facegen/BSFaceGenAnimationData.cpp:58
namespace ns_init_fEyeMaxTimeOnTargetBeforeSaccade {
// src: PC_PDB_2019 0x142a52760: fEyeMaxTimeOnTargetBeforeSaccade. One definition, two functions: its dynamic initializer 0x142a52760 and its atexit
// destructor 0x142bb6950.
SettingT<GameSettingCollection> fEyeMaxTimeOnTargetBeforeSaccade("fEyeMaxTimeOnTargetBeforeSaccade", 2.0f);
}   // namespace ns_init_fEyeMaxTimeOnTargetBeforeSaccade

// @f4 0x142a527d0  shared/facegen/BSFaceGenAnimationData.cpp:59
namespace ns_init_fEyeMinTimeOnSaccadeBeforeTransition {
// src: PC_PDB_2019 0x142a527d0: fEyeMinTimeOnSaccadeBeforeTransition. One definition, two functions: its dynamic initializer 0x142a527d0 and its atexit
// destructor 0x142bb6990.
SettingT<GameSettingCollection> fEyeMinTimeOnSaccadeBeforeTransition("fEyeMinTimeOnSaccadeBeforeTransition", 0.6f);
}   // namespace ns_init_fEyeMinTimeOnSaccadeBeforeTransition

// @f4 0x142a528b0  shared/facegen/BSFaceGenAnimationData.cpp:78
// src: PC_PDB_2019 0x142a528b0: fEyeProjectionDistance. One definition, two functions: its dynamic initializer 0x142a528b0 and its atexit
// destructor 0x142bb6a10.
SettingT<GameSettingCollection> fEyeProjectionDistance("fEyeProjectionDistance", 300.0f);

// @f4 0x142a52a70  shared/facegen/BSFaceGenAnimationData.cpp:51
namespace ns_init_fEyeUpDownOffsetAtNeutralTexCoords {
// src: PC_PDB_2019 0x142a52a70: fEyeUpDownOffsetAtNeutralTexCoords. One definition, two functions: its dynamic initializer 0x142a52a70 and its atexit
// destructor 0x142bb6b10.
SettingT<GameSettingCollection> fEyeUpDownOffsetAtNeutralTexCoords("fEyeUpDownOffsetAtNeutralTexCoords", 0.0f);
}   // namespace ns_init_fEyeUpDownOffsetAtNeutralTexCoords

// @f4 0x142a52ae0  shared/facegen/BSFaceGenAnimationData.cpp:49
namespace ns_init_fEyeUpMaximumAngleDegrees {
// src: PC_PDB_2019 0x142a52ae0: fEyeUpMaximumAngleDegrees. One definition, two functions: its dynamic initializer 0x142a52ae0 and its atexit
// destructor 0x142bb6b50.
SettingT<GameSettingCollection> fEyeUpMaximumAngleDegrees("fEyeUpMaximumAngleDegrees", 20.0f);
}   // namespace ns_init_fEyeUpMaximumAngleDegrees

// @f4 0x142a52bc0  shared/facegen/BSFaceGenAnimationData.cpp:46
namespace ns_init_fEyeUpMaximumTexCoordOffset {
// src: PC_PDB_2019 0x142a52bc0: fEyeUpMaximumTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52bc0 and its atexit
// destructor 0x142bb6bd0.
SettingT<GameSettingCollection> fEyeUpMaximumTexCoordOffset("fEyeUpMaximumTexCoordOffset", 0.08f);
}   // namespace ns_init_fEyeUpMaximumTexCoordOffset

// @f4 0x142bb6290
// src: PC_PDB_2019 0x142a51b80: bBlendPCapEmotions. One definition, two functions: its dynamic initializer 0x142a51b80 and its atexit
// destructor 0x142bb6290.
SettingT<INISettingCollection> bBlendPCapEmotions("bBlendPCapEmotions:Dialogue", false);

// @f4 0x142bb6590
// src: PC_PDB_2019 0x142a520d0: fEyeAnimDownMaxTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a520d0 and its atexit
// destructor 0x142bb6590.
SettingT<GameSettingCollection> fEyeAnimDownMaxTexCoordOffset("fEyeAnimDownMaxTexCoordOffset", -0.1f);

// @f4 0x142bb65d0
// src: PC_PDB_2019 0x142a52140: fEyeAnimLeftRightMaxTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52140 and its atexit
// destructor 0x142bb65d0.
SettingT<GameSettingCollection> fEyeAnimLeftRightMaxTexCoordOffset("fEyeAnimLeftRightMaxTexCoordOffset", 0.2f);

// @f4 0x142bb6610
// src: PC_PDB_2019 0x142a521b0: fEyeAnimUpMaxTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a521b0 and its atexit
// destructor 0x142bb6610.
SettingT<GameSettingCollection> fEyeAnimUpMaxTexCoordOffset("fEyeAnimUpMaxTexCoordOffset", 0.1f);

// @f4 0x142bb6650
// src: PC_PDB_2019 0x142a52220: fEyeDownMaximumAngleDegrees. One definition, two functions: its dynamic initializer 0x142a52220 and its atexit
// destructor 0x142bb6650.
SettingT<GameSettingCollection> fEyeDownMaximumAngleDegrees("fEyeDownMaximumAngleDegrees", -24.0f);

// @f4 0x142bb6690
// src: PC_PDB_2019 0x142a52290: fEyeDownMaximumSaccadeCoordOffset. One definition, two functions: its dynamic initializer 0x142a52290 and its atexit
// destructor 0x142bb6690.
SettingT<GameSettingCollection> fEyeDownMaximumSaccadeCoordOffset("fEyeDownMaximumSaccadeCoordOffset", -0.03f);

// @f4 0x142bb66d0
// src: PC_PDB_2019 0x142a52300: fEyeDownMaximumTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52300 and its atexit
// destructor 0x142bb66d0.
SettingT<GameSettingCollection> fEyeDownMaximumTexCoordOffset("fEyeDownMaximumTexCoordOffset", -0.1f);

// @f4 0x142bb6710
// src: PC_PDB_2019 0x142a52370: fEyeDownReleaseOnExtents. One definition, two functions: its dynamic initializer 0x142a52370 and its atexit
// destructor 0x142bb6710.
SettingT<GameSettingCollection> fEyeDownReleaseOnExtents("fEyeDownReleaseOnExtents", -0.08f);

// @f4 0x142bb6750
// src: PC_PDB_2019 0x142a523e0: fEyeForceBlinkMaxTime. One definition, two functions: its dynamic initializer 0x142a523e0 and its atexit
// destructor 0x142bb6750.
SettingT<GameSettingCollection> fEyeForceBlinkMaxTime("fEyeForceBlinkMaxTime", 6.0f);

// @f4 0x142bb6790
// src: PC_PDB_2019 0x142a52450: fEyeForceBlinkMinTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52450 and its atexit
// destructor 0x142bb6790.
SettingT<GameSettingCollection> fEyeForceBlinkMinTexCoordOffset("fEyeForceBlinkMinTexCoordOffset", 0.04f);

// @f4 0x142bb67d0
// src: PC_PDB_2019 0x142a524c0: fEyeHoldTimeDuringSpeaking. One definition, two functions: its dynamic initializer 0x142a524c0 and its atexit
// destructor 0x142bb67d0.
SettingT<GameSettingCollection> fEyeHoldTimeDuringSpeaking("fEyeHoldTimeDuringSpeaking", 3.5f);

// @f4 0x142bb6810
namespace ns_atexit_fEyeLeftRightMaximumAngleDegrees {
// src: PC_PDB_2019 0x142a52530: fEyeLeftRightMaximumAngleDegrees. One definition, two functions: its dynamic initializer 0x142a52530 and its atexit
// destructor 0x142bb6810.
SettingT<GameSettingCollection> fEyeLeftRightMaximumAngleDegrees("fEyeLeftRightMaximumAngleDegrees", 45.0f);
}   // namespace ns_atexit_fEyeLeftRightMaximumAngleDegrees

// @f4 0x142bb6850
// src: PC_PDB_2019 0x142a525a0: fEyeLeftRightMaximumSaccadeCoordOffset. One definition, two functions: its dynamic initializer 0x142a525a0 and its atexit
// destructor 0x142bb6850.
SettingT<GameSettingCollection> fEyeLeftRightMaximumSaccadeCoordOffset("fEyeLeftRightMaximumSaccadeCoordOffset", 0.07f);

// @f4 0x142bb6890
// src: PC_PDB_2019 0x142a52610: fEyeLeftRightMaximumTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52610 and its atexit
// destructor 0x142bb6890.
SettingT<GameSettingCollection> fEyeLeftRightMaximumTexCoordOffset("fEyeLeftRightMaximumTexCoordOffset", 0.2f);

// @f4 0x142bb68d0
// src: PC_PDB_2019 0x142a52680: fEyeLeftRightReleaseOnExtents. One definition, two functions: its dynamic initializer 0x142a52680 and its atexit
// destructor 0x142bb68d0.
SettingT<GameSettingCollection> fEyeLeftRightReleaseOnExtents("fEyeLeftRightReleaseOnExtents", 0.16f);

// @f4 0x142bb6910
// src: PC_PDB_2019 0x142a526f0: fEyeMaxTimeOnSaccadeBeforeTransition. One definition, two functions: its dynamic initializer 0x142a526f0 and its atexit
// destructor 0x142bb6910.
SettingT<GameSettingCollection> fEyeMaxTimeOnSaccadeBeforeTransition("fEyeMaxTimeOnSaccadeBeforeTransition", 0.9f);

// @f4 0x142bb6950
// src: PC_PDB_2019 0x142a52760: fEyeMaxTimeOnTargetBeforeSaccade. One definition, two functions: its dynamic initializer 0x142a52760 and its atexit
// destructor 0x142bb6950.
SettingT<GameSettingCollection> fEyeMaxTimeOnTargetBeforeSaccade("fEyeMaxTimeOnTargetBeforeSaccade", 2.0f);

// @f4 0x142bb6990
namespace ns_atexit_fEyeMinTimeOnSaccadeBeforeTransition {
// src: PC_PDB_2019 0x142a527d0: fEyeMinTimeOnSaccadeBeforeTransition. One definition, two functions: its dynamic initializer 0x142a527d0 and its atexit
// destructor 0x142bb6990.
SettingT<GameSettingCollection> fEyeMinTimeOnSaccadeBeforeTransition("fEyeMinTimeOnSaccadeBeforeTransition", 0.6f);
}   // namespace ns_atexit_fEyeMinTimeOnSaccadeBeforeTransition

// @f4 0x142bb69d0
// src: PC_PDB_2019 0x142a52840: fEyeMinTimeOnTargetBeforeSaccade. One definition, two functions: its dynamic initializer 0x142a52840 and its atexit
// destructor 0x142bb69d0.
SettingT<GameSettingCollection> fEyeMinTimeOnTargetBeforeSaccade("fEyeMinTimeOnTargetBeforeSaccade", 1.2f);

// @f4 0x142bb6a10
namespace ns_atexit_fEyeProjectionDistance {
// src: PC_PDB_2019 0x142a528b0: fEyeProjectionDistance. One definition, two functions: its dynamic initializer 0x142a528b0 and its atexit
// destructor 0x142bb6a10.
SettingT<GameSettingCollection> fEyeProjectionDistance("fEyeProjectionDistance", 300.0f);
}   // namespace ns_atexit_fEyeProjectionDistance

// @f4 0x142bb6a50
// src: PC_PDB_2019 0x142a52920: fEyeProjectionMult. One definition, two functions: its dynamic initializer 0x142a52920 and its atexit
// destructor 0x142bb6a50.
SettingT<GameSettingCollection> fEyeProjectionMult("fEyeProjectionMult", 0.25f);

// @f4 0x142bb6a90
// src: PC_PDB_2019 0x142a52990: fEyeTrackTimeToDiscomfort. One definition, two functions: its dynamic initializer 0x142a52990 and its atexit
// destructor 0x142bb6a90.
SettingT<GameSettingCollection> fEyeTrackTimeToDiscomfort("fEyeTrackTimeToDiscomfort", 0.25f);

// @f4 0x142bb6ad0
// src: PC_PDB_2019 0x142a52a00: fEyeTrackTimeToRestAfterDiscomfort. One definition, two functions: its dynamic initializer 0x142a52a00 and its atexit
// destructor 0x142bb6ad0.
SettingT<GameSettingCollection> fEyeTrackTimeToRestAfterDiscomfort("fEyeTrackTimeToRestAfterDiscomfort", 0.5f);

// @f4 0x142bb6b10
namespace ns_atexit_fEyeUpDownOffsetAtNeutralTexCoords {
// src: PC_PDB_2019 0x142a52a70: fEyeUpDownOffsetAtNeutralTexCoords. One definition, two functions: its dynamic initializer 0x142a52a70 and its atexit
// destructor 0x142bb6b10.
SettingT<GameSettingCollection> fEyeUpDownOffsetAtNeutralTexCoords("fEyeUpDownOffsetAtNeutralTexCoords", 0.0f);
}   // namespace ns_atexit_fEyeUpDownOffsetAtNeutralTexCoords

// @f4 0x142bb6b50
// src: PC_PDB_2019 0x142a52ae0: fEyeUpMaximumAngleDegrees. One definition, two functions: its dynamic initializer 0x142a52ae0 and its atexit
// destructor 0x142bb6b50.
SettingT<GameSettingCollection> fEyeUpMaximumAngleDegrees("fEyeUpMaximumAngleDegrees", 20.0f);

// @f4 0x142bb6b90
// src: PC_PDB_2019 0x142a52b50: fEyeUpMaximumSaccadeCoordOffset. One definition, two functions: its dynamic initializer 0x142a52b50 and its atexit
// destructor 0x142bb6b90.
SettingT<GameSettingCollection> fEyeUpMaximumSaccadeCoordOffset("fEyeUpMaximumSaccadeCoordOffset", 0.0f);

// @f4 0x142bb6bd0
namespace ns_atexit_fEyeUpMaximumTexCoordOffset {
// src: PC_PDB_2019 0x142a52bc0: fEyeUpMaximumTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52bc0 and its atexit
// destructor 0x142bb6bd0.
SettingT<GameSettingCollection> fEyeUpMaximumTexCoordOffset("fEyeUpMaximumTexCoordOffset", 0.08f);
}   // namespace ns_atexit_fEyeUpMaximumTexCoordOffset

// @f4 0x142bb6c10
// src: PC_PDB_2019 0x142a52c30: fEyeUpReleaseOnExtents. One definition, two functions: its dynamic initializer 0x142a52c30 and its atexit
// destructor 0x142bb6c10.
SettingT<GameSettingCollection> fEyeUpReleaseOnExtents("fEyeUpReleaseOnExtents", 0.07f);

// @f4 0x142bb6cd0
// src: PC_PDB_2019 0x142a52dc0: fMaxEyeSaccadePerSecondTexCoords. One definition, two functions: its dynamic initializer 0x142a52dc0 and its atexit
// destructor 0x142bb6cd0.
SettingT<GameSettingCollection> fMaxEyeSaccadePerSecondTexCoords("fMaxEyeSaccadePerSecondTexCoords", 1.6f);

// @f4 0x142bb6d10
// src: PC_PDB_2019 0x142a52e30: fMaxLeftRightEyeMovementPerSecondTexCoords. One definition, two functions: its dynamic initializer 0x142a52e30 and its atexit
// destructor 0x142bb6d10.
SettingT<GameSettingCollection> fMaxLeftRightEyeMovementPerSecondTexCoords("fMaxLeftRightEyeMovementPerSecondTexCoords", 2.0f);
