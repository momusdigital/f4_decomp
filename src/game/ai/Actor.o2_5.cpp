// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "Setting.h"

// @f4 0x142aa4e40  bscore/bscoremath.h:58
namespace ns_init_DEG_360_Actor {
extern float DEG_1_Actor;
extern float real_43b40000;
extern float DEG_360_Actor;

void init_DEG_360_Actor()
{
	DEG_360_Actor = real_43b40000 * DEG_1_Actor;
}
}   // namespace ns_init_DEG_360_Actor

// @f4 0x142aa4e60  bscore/bscoremath.h:49
namespace ns_init_DEG_45_Actor {
extern float DEG_1_Actor;
extern float real_42340000;
extern float DEG_45_Actor;

void init_DEG_45_Actor()
{
	DEG_45_Actor = real_42340000 * DEG_1_Actor;
}
}   // namespace ns_init_DEG_45_Actor

// @f4 0x142aa4e80  bscore/bscoremath.h:45
namespace ns_init_DEG_5_Actor {
extern float DEG_1_Actor;
extern float real_40a00000;
extern float DEG_5_Actor;

void init_DEG_5_Actor()
{
	DEG_5_Actor = real_40a00000 * DEG_1_Actor;
}
}   // namespace ns_init_DEG_5_Actor

// @f4 0x142aa4ea0  bscore/bscoremath.h:52
namespace ns_init_DEG_90_Actor {
extern float DEG_1_Actor;
extern float real_42b40000;
extern float DEG_90_Actor;

void init_DEG_90_Actor()
{
	DEG_90_Actor = real_42b40000 * DEG_1_Actor;
}
}   // namespace ns_init_DEG_90_Actor

// @f4 0x142aa4ec0  game/ai/Actor.cpp:1506
namespace ns_init_DefaultMovementParametersS {
extern float DefaultRotationSpeedMultS_Actor;
extern float DefaultRotationSpeedMultS_y_Actor;
extern float DefaultRotationSpeedMultS_z_Actor;
extern float DefaultMovementParametersS_MaxRotationSpeedMult_x;
extern float DefaultMovementParametersS_MaxRotationSpeedMult_y;
extern float DefaultMovementParametersS_MaxRotationSpeedMult_z;

void atexit_atonexit(void (*callback)());
void atexit_DefaultMovementParametersS();

void init_DefaultMovementParametersS()
{
    DefaultMovementParametersS_MaxRotationSpeedMult_x = DefaultRotationSpeedMultS_Actor;
    DefaultMovementParametersS_MaxRotationSpeedMult_y = DefaultRotationSpeedMultS_y_Actor;
    DefaultMovementParametersS_MaxRotationSpeedMult_z = DefaultRotationSpeedMultS_z_Actor;
    atexit_atonexit(atexit_DefaultMovementParametersS);
}
}   // namespace ns_init_DefaultMovementParametersS

// @f4 0x142aa4f00  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Actor[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Actor()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Actor, 0);
}

// @f4 0x142aa4f10  game/ai/Actor.cpp:37540
namespace ns_init_FXPickBoneBaseName {
class BSFixedString;

extern BSFixedString FXPickBoneBaseName;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_FXPickBoneBaseName();

// src: The initializer's string literal supplies the name.
void InitializeFXPickNodeFixedString()
{
    BSFixedString_ctor_char(&FXPickBoneBaseName, "FXPickNode");
    atexit_atonexit(atexit_FXPickBoneBaseName);
}
}   // namespace ns_init_FXPickBoneBaseName

// @f4 0x142aa4f40  game/ai/Actor.cpp:37601
class BSFixedString;

extern BSFixedString FXPickBoneVariableName;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_FXPickBoneVariableName();

// src: The initializer's string literal supplies the name.
void InitializeFXPickNodeBlendFixedString()
{
    BSFixedString_ctor_char(&FXPickBoneVariableName, "FXPickNodeBlend");
    atexit_atonexit(atexit_FXPickBoneVariableName);
}

// @f4 0x142aa4f70  game/ai/Actor.cpp:37602
namespace ns_init_FXPickBoneVariableType {
class BSFixedString;

extern BSFixedString FXPickBoneVariableType;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_FXPickBoneVariableType();

// src: The initializer's string literal supplies the name.
void InitializeFXPickNodeBlendWaterFixedString()
{
    BSFixedString_ctor_char(&FXPickBoneVariableType, "FXPickNodeBlendWater");
    atexit_atonexit(atexit_FXPickBoneVariableType);
}
}   // namespace ns_init_FXPickBoneVariableType

// @f4 0x142aa4fa0  game/ai/Actor.cpp:37541
namespace ns_init_FXPickEndBaseName {
class BSFixedString;

extern BSFixedString FXPickEndBaseName;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_FXPickEndBaseName();

// src: The initializer's string literal supplies the name.
void InitializeFXPickEndNodeFixedString()
{
    BSFixedString_ctor_char(&FXPickEndBaseName, "FXPickEndNode");
    atexit_atonexit(atexit_FXPickEndBaseName);
}
}   // namespace ns_init_FXPickEndBaseName

// @f4 0x142aa4fd0  game/ai/Actor.cpp:416
extern __m128 xmm_00000000bf8000000000000000000000;
extern __m128 GetUpDownwardVelocity;

// src: REASONED; Copies the static scalar value.
void init_GetUpDownwardVelocity() {
    GetUpDownwardVelocity = xmm_00000000bf8000000000000000000000;
}

// @f4 0x142aa4fe0  game/ai/Actor.cpp:37053
namespace ns_init_ManualGraphChange {
class BSFixedString;

extern BSFixedString ManualGraphChange;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_ManualGraphChange();

// src: The initializer's string literal supplies the name.
void InitializeBManualGraphChangeFixedString()
{
    BSFixedString_ctor_char(&ManualGraphChange, "bManualGraphChange");
    atexit_atonexit(atexit_ManualGraphChange);
}
}   // namespace ns_init_ManualGraphChange

// @f4 0x142aa5010  game/ai/Actor.cpp:956
extern __m128 xmm_000000003f0000000000000000000000;
extern __m128 MinDynamicMotionLinVel;

// src: REASONED; Copies the static scalar value.
void init_MinDynamicMotionLinVel() {
    MinDynamicMotionLinVel = xmm_000000003f0000000000000000000000;
}

// @f4 0x142aa5020  game/ai/Actor.cpp:362
namespace ns_init_bActorSelfShadowing {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bActorSelfShadowing;   // INISetting "bActorSelfShadowing:Display"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bActorSelfShadowing();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bActorSelfShadowing:Display": registers it with the INISettingCollection.
// src: STRING "bActorSelfShadowing:Display" (the key of the setting at bActorSelfShadowing)
void InitINISetting_bActorSelfShadowing_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bActorSelfShadowing);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bActorSelfShadowing);
}
}   // namespace ns_init_bActorSelfShadowing

// @f4 0x142aa5080  game/ai/Actor.cpp:914
namespace ns_init_bAllowGraphDrivenS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bAllowGraphDrivenS;   // INISetting "bAllowGraphDriven:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bAllowGraphDrivenS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAllowGraphDriven:Animation": registers it with the INISettingCollection.
// src: STRING "bAllowGraphDriven:Animation" (the key of the setting at bAllowGraphDrivenS)
void InitINISetting_bAllowGraphDriven_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bAllowGraphDrivenS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bAllowGraphDrivenS);
}
}   // namespace ns_init_bAllowGraphDrivenS

// @f4 0x142aa50e0  game/ai/Actor.cpp:911


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bAnimInterpEnableS;   // INISetting "bAnimInterpEnable:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bAnimInterpEnableS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAnimInterpEnable:Animation": registers it with the INISettingCollection.
// src: STRING "bAnimInterpEnable:Animation" (the key of the setting at bAnimInterpEnableS)
void InitINISetting_bAnimInterpEnable_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bAnimInterpEnableS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bAnimInterpEnableS);
}

// @f4 0x142aa5140  game/ai/Actor.cpp:961
namespace ns_init_bAssertOnBadMovementAngleFromGraph {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bAssertOnBadMovementAngleFromGraph;   // INISetting "bAssertOnBadMovementAngle:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bAssertOnBadMovementAngleFromGraph();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAssertOnBadMovementAngle:Animation": registers it with the INISettingCollection.
// src: STRING "bAssertOnBadMovementAngle:Animation" (the key of the setting at bAssertOnBadMovementAngleFromGraph)
void InitINISetting_bAssertOnBadMovementAngle_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bAssertOnBadMovementAngleFromGraph);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bAssertOnBadMovementAngleFromGraph);
}
}   // namespace ns_init_bAssertOnBadMovementAngleFromGraph

// @f4 0x142aa53e0  game/ai/Actor.cpp:873
namespace ns_init_bDismemberRedressLimb {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDismemberRedressLimb;   // INISetting "bDismemberRedressLimb:GamePlay"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDismemberRedressLimb();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDismemberRedressLimb:GamePlay": registers it with the INISettingCollection.
// src: STRING "bDismemberRedressLimb:GamePlay" (the key of the setting at bDismemberRedressLimb)
void InitINISetting_bDismemberRedressLimb_GamePlay()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDismemberRedressLimb);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bDismemberRedressLimb);
}
}   // namespace ns_init_bDismemberRedressLimb

// @f4 0x142aa5440  game/ai/Actor.cpp:912
namespace ns_init_bFeedbackToGraphFromCharacterControllerS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bFeedbackToGraphFromCharacterControllerS;   // INISetting "bFeedbackToGraphFromCharacterController:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bFeedbackToGraphFromCharacterControllerS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFeedbackToGraphFromCharacterController:Animation": registers it with the INISettingCollection.
// src: STRING "bFeedbackToGraphFromCharacterController:Animation" (the key of the setting at bFeedbackToGraphFromCharacterControllerS)
void InitINISetting_bFeedbackToGraphFromCharacterController_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bFeedbackToGraphFromCharacterControllerS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bFeedbackToGraphFromCharacterControllerS);
}
}   // namespace ns_init_bFeedbackToGraphFromCharacterControllerS

// @f4 0x142aa54a0  game/ai/Actor.cpp:671
namespace ns_init_bForceJumpingFromGraph {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bForceJumpingFromGraph;   // INISetting "bForceJumpingFromGraph:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bForceJumpingFromGraph();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForceJumpingFromGraph:HAVOK": registers it with the INISettingCollection.
// src: STRING "bForceJumpingFromGraph:HAVOK" (the key of the setting at bForceJumpingFromGraph)
void InitINISetting_bForceJumpingFromGraph_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bForceJumpingFromGraph);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bForceJumpingFromGraph);
}
}   // namespace ns_init_bForceJumpingFromGraph

// @f4 0x142aa5500  game/ai/Actor.cpp:913
namespace ns_init_bHumanoidFootIKEnableS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bHumanoidFootIKEnableS;   // INISetting "bHumanoidFootIKEnable:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bHumanoidFootIKEnableS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bHumanoidFootIKEnable:Animation": registers it with the INISettingCollection.
// src: STRING "bHumanoidFootIKEnable:Animation" (the key of the setting at bHumanoidFootIKEnableS)
void InitINISetting_bHumanoidFootIKEnable_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bHumanoidFootIKEnableS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bHumanoidFootIKEnableS);
}
}   // namespace ns_init_bHumanoidFootIKEnableS

// @f4 0x142aa56e0  game/ai/Actor.cpp:962
namespace ns_init_bUseAnimationBoneLOD {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUseAnimationBoneLOD;   // INISetting "bUseAnimationBoneLOD:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseAnimationBoneLOD();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseAnimationBoneLOD:Animation": registers it with the INISettingCollection.
// src: STRING "bUseAnimationBoneLOD:Animation" (the key of the setting at bUseAnimationBoneLOD)
void InitINISetting_bUseAnimationBoneLOD_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseAnimationBoneLOD);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bUseAnimationBoneLOD);
}
}   // namespace ns_init_bUseAnimationBoneLOD

// @f4 0x142aa5860  game/ai/Actor.cpp:16704
namespace ns_init_NavMeshMovement_bUseNavMeshForMovement {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting NavMeshMovement_bUseNavMeshForMovement;   // INISetting "bUseNavMeshForMovement:Actor"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_NavMeshMovement_bUseNavMeshForMovement();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseNavMeshForMovement:Actor": registers it with the INISettingCollection.
// src: STRING "bUseNavMeshForMovement:Actor" (the key of the setting at NavMeshMovement_bUseNavMeshForMovement)
void InitINISetting_bUseNavMeshForMovement_Actor()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&NavMeshMovement_bUseNavMeshForMovement);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_NavMeshMovement_bUseNavMeshForMovement);
}
}   // namespace ns_init_NavMeshMovement_bUseNavMeshForMovement

// @f4 0x142aa59e0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_Actor;
extern float fBS2HkScaleSC_Actor;

float init_bhkConvert_fBS2HkScaleSC_Actor()
{
    fBS2HkScaleSC_Actor = 1.0f / fHk2BSScaleSC_Actor;
    return 1.0f / fHk2BSScaleSC_Actor;
}

// @f4 0x142aa5a70  game/ai/Actor.cpp:987
namespace ns_init_fDirectionToAngleSC {
extern float DEG_90_Actor;
extern float DEG_180_Actor;
extern float fDirectionToAngleSC;
extern float fDirectionToAngleSC_1;
extern float fDirectionToAngleSC_3;

void init_fDirectionToAngleSC()
{
    fDirectionToAngleSC = DEG_90_Actor;
    fDirectionToAngleSC_1 = -DEG_90_Actor;
    fDirectionToAngleSC_3 = DEG_180_Actor;
}
}   // namespace ns_init_fDirectionToAngleSC

// @f4 0x142aa5f00  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor {
extern float DEG_15_Actor;
extern float fMaxAngleToConsiderForwardC_Actor;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor()
{
    fMaxAngleToConsiderForwardC_Actor = DEG_15_Actor;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Actor

// @f4 0x142aa5f20  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor {
extern float DEG_15_Actor;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor = DEG_15_Actor;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Actor

// @f4 0x142aa6480  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_Actor {
extern float DEG_1_Actor;
extern float fSmallAngleS_Actor;

void init_Movement_Constants_fSmallAngleS_Actor()
{
    fSmallAngleS_Actor = DEG_1_Actor;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Actor

// @f4 0x142aa64a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Actor {
extern float DEG_1_Actor;
extern float fSmallAngleSpeedS_Actor;

void init_Movement_Constants_fSmallAngleSpeedS_Actor()
{
    fSmallAngleSpeedS_Actor = DEG_1_Actor;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Actor

// @f4 0x142aa66d0  game/ai/Actor.cpp:879
namespace ns_init_iMaxHiPerfCombatCount {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iMaxHiPerfCombatCount;   // INISetting "iMaxHiPerfCombatCount:Combat"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iMaxHiPerfCombatCount();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxHiPerfCombatCount:Combat": registers it with the INISettingCollection.
// src: STRING "iMaxHiPerfCombatCount:Combat" (the key of the setting at iMaxHiPerfCombatCount)
void InitINISetting_iMaxHiPerfCombatCount_Combat()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iMaxHiPerfCombatCount);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iMaxHiPerfCombatCount);
}
}   // namespace ns_init_iMaxHiPerfCombatCount

// @f4 0x142aa6730  game/ai/Actor.cpp:960
namespace ns_init_iMinBonesForForceMinimalBoneUpdateS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iMinBonesForForceMinimalBoneUpdateS;   // INISetting "iMinBonesForForceMinimalBoneUpdate:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iMinBonesForForceMinimalBoneUpdateS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMinBonesForForceMinimalBoneUpdate:Animation": registers it with the INISettingCollection.
// src: STRING "iMinBonesForForceMinimalBoneUpdate:Animation" (the key of the setting at iMinBonesForForceMinimalBoneUpdateS)
void InitINISetting_iMinBonesForForceMinimalBoneUpdate_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iMinBonesForForceMinimalBoneUpdateS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iMinBonesForForceMinimalBoneUpdateS);
}
}   // namespace ns_init_iMinBonesForForceMinimalBoneUpdateS

// @f4 0x142aa6790  game/ai/Actor.cpp:959


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iMinBonesToGenerateWhileSittingS;   // INISetting "iMinBonesToGenerateWhileSitting:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iMinBonesToGenerateWhileSittingS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMinBonesToGenerateWhileSitting:Animation": registers it with the INISettingCollection.
// src: STRING "iMinBonesToGenerateWhileSitting:Animation" (the key of the setting at iMinBonesToGenerateWhileSittingS)
void InitINISetting_iMinBonesToGenerateWhileSitting_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iMinBonesToGenerateWhileSittingS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iMinBonesToGenerateWhileSittingS);
}

// @f4 0x142aa6970  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_Actor {
extern float fBS2HkScaleSC_Actor;
extern float vBS2HkScaleSC_Actor;
extern float vBS2HkScaleSC_m128_f32_1_Actor;
extern float vBS2HkScaleSC_m128_f32_2_Actor;

void init_bhkConvert_vBS2HkScaleSC_Actor()
{
	vBS2HkScaleSC_Actor = fBS2HkScaleSC_Actor;
	vBS2HkScaleSC_m128_f32_1_Actor = fBS2HkScaleSC_Actor;
	vBS2HkScaleSC_m128_f32_2_Actor = fBS2HkScaleSC_Actor;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Actor

// @f4 0x142aa69a0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_Actor {
extern float fHk2BSScaleSC_Actor;
extern float vHk2BSScaleSC_Actor;
extern float vHk2BSScaleSC_m128_f32_1_Actor;
extern float vHk2BSScaleSC_m128_f32_2_Actor;

void init_bhkConvert_vHk2BSScaleSC_Actor()
{
	vHk2BSScaleSC_Actor = fHk2BSScaleSC_Actor;
	vHk2BSScaleSC_m128_f32_1_Actor = fHk2BSScaleSC_Actor;
	vHk2BSScaleSC_m128_f32_2_Actor = fHk2BSScaleSC_Actor;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Actor

// @f4 0x142bdcfb0
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142bdd010
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor()
{
}

// @f4 0x142bdd020
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor()
{
}

// @f4 0x142bdd030
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor()
{
}

// @f4 0x142bdd040
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Actor()
{
}

// @f4 0x142bdd050
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor()
{
}

// @f4 0x142bdd060
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor()
{
}

// @f4 0x142bdd070
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Actor()
{
}

// @f4 0x142bdd080
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Actor()
{
}

// @f4 0x142bdd090
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor

// @f4 0x142bdd0a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_Actor;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_Actor() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_Actor); }

// @f4 0x142bdd0b0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachReference_BGSAttachReferenceEventSource;
void BSTEventSource_AttachReference_Event_dtor(void *object);

void atexit_AttachReference_BGSAttachReferenceEventSource() { BSTEventSource_AttachReference_Event_dtor(&AttachReference_BGSAttachReferenceEventSource); }

// @f4 0x142bdd0c0
namespace ns_atexit_DefaultMovementParametersS {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IMovementParameters_vftable[];
extern unsigned char DefaultMovementParametersS_uiRefCount[];
extern void* DefaultMovementParametersS;
void BSIntrusiveRefCounted_dtor(void*);

void atexit_DefaultMovementParametersS()
{
    DefaultMovementParametersS = IMovementParameters_vftable;
    BSIntrusiveRefCounted_dtor(DefaultMovementParametersS_uiRefCount);
}
}   // namespace ns_atexit_DefaultMovementParametersS

// @f4 0x142bdd0e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FXPickBoneBaseName;
void BSFixedString_dtor(void *object);

void atexit_FXPickBoneBaseName() { BSFixedString_dtor(&FXPickBoneBaseName); }

// @f4 0x142bdd0f0
namespace ns_atexit_FXPickBoneVariableName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FXPickBoneVariableName;
void BSFixedString_dtor(void *object);

void atexit_FXPickBoneVariableName() { BSFixedString_dtor(&FXPickBoneVariableName); }
}   // namespace ns_atexit_FXPickBoneVariableName

// @f4 0x142bdd100
namespace ns_atexit_FXPickBoneVariableType {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FXPickBoneVariableType;
void BSFixedString_dtor(void *object);

void atexit_FXPickBoneVariableType() { BSFixedString_dtor(&FXPickBoneVariableType); }
}   // namespace ns_atexit_FXPickBoneVariableType

// @f4 0x142bdd110
namespace ns_atexit_FXPickEndBaseName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FXPickEndBaseName;
void BSFixedString_dtor(void *object);

void atexit_FXPickEndBaseName() { BSFixedString_dtor(&FXPickEndBaseName); }
}   // namespace ns_atexit_FXPickEndBaseName

// @f4 0x142bdd120
namespace ns_atexit_ManualGraphChange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ManualGraphChange;
void BSFixedString_dtor(void *object);

void atexit_ManualGraphChange() { BSFixedString_dtor(&ManualGraphChange); }
}   // namespace ns_atexit_ManualGraphChange

// @f4 0x142bdd130
namespace ns_atexit_bActorSelfShadowing {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bActorSelfShadowing:Display".
extern SettingT<INISettingCollection> bActorSelfShadowing;

// Exit-time destructor of the INI setting "bActorSelfShadowing:Display".  src: STRING "bActorSelfShadowing:Display" (the setting's key)
void DestroyINISetting_bActorSelfShadowing_Display()
{
    bActorSelfShadowing.~SettingT();
}
}   // namespace ns_atexit_bActorSelfShadowing

// @f4 0x142bdd170
namespace ns_atexit_bAllowGraphDrivenS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bAllowGraphDriven:Animation".
extern SettingT<INISettingCollection> bAllowGraphDrivenS;

// Exit-time destructor of the INI setting "bAllowGraphDriven:Animation".  src: STRING "bAllowGraphDriven:Animation" (the setting's key)
void DestroyINISetting_bAllowGraphDriven_Animation()
{
    bAllowGraphDrivenS.~SettingT();
}
}   // namespace ns_atexit_bAllowGraphDrivenS

// @f4 0x142bdd1b0
namespace ns_atexit_bAnimInterpEnableS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bAnimInterpEnable:Animation".
extern SettingT<INISettingCollection> bAnimInterpEnableS;

// Exit-time destructor of the INI setting "bAnimInterpEnable:Animation".  src: STRING "bAnimInterpEnable:Animation" (the setting's key)
void DestroyINISetting_bAnimInterpEnable_Animation()
{
    bAnimInterpEnableS.~SettingT();
}
}   // namespace ns_atexit_bAnimInterpEnableS

// @f4 0x142bdd1f0
namespace ns_atexit_bAssertOnBadMovementAngleFromGraph {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bAssertOnBadMovementAngle:Animation".
extern SettingT<INISettingCollection> bAssertOnBadMovementAngleFromGraph;

// Exit-time destructor of the INI setting "bAssertOnBadMovementAngle:Animation".  src: STRING "bAssertOnBadMovementAngle:Animation" (the setting's key)
void DestroyINISetting_bAssertOnBadMovementAngle_Animation()
{
    bAssertOnBadMovementAngleFromGraph.~SettingT();
}
}   // namespace ns_atexit_bAssertOnBadMovementAngleFromGraph

// @f4 0x142bdd3b0
namespace ns_atexit_bDismemberRedressLimb {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDismemberRedressLimb:GamePlay".
extern SettingT<INISettingCollection> bDismemberRedressLimb;

// Exit-time destructor of the INI setting "bDismemberRedressLimb:GamePlay".  src: STRING "bDismemberRedressLimb:GamePlay" (the setting's key)
void DestroyINISetting_bDismemberRedressLimb_GamePlay()
{
    bDismemberRedressLimb.~SettingT();
}
}   // namespace ns_atexit_bDismemberRedressLimb

// @f4 0x142bdd3f0
namespace ns_atexit_bFeedbackToGraphFromCharacterControllerS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bFeedbackToGraphFromCharacterController:Animation".
extern SettingT<INISettingCollection> bFeedbackToGraphFromCharacterControllerS;

// Exit-time destructor of the INI setting "bFeedbackToGraphFromCharacterController:Animation".  src: STRING "bFeedbackToGraphFromCharacterController:Animation" (the setting's key)
void DestroyINISetting_bFeedbackToGraphFromCharacterController_Animation()
{
    bFeedbackToGraphFromCharacterControllerS.~SettingT();
}
}   // namespace ns_atexit_bFeedbackToGraphFromCharacterControllerS

// @f4 0x142bdd430
namespace ns_atexit_bForceJumpingFromGraph {
extern const void* SettingT_INISettingCollection_vftable[];

struct Setting
{
    const void* dispatch;
};

struct INISettingCollection
{
    virtual void Load();
    virtual void Save();
    virtual void Remove(Setting* setting);
};

extern Setting bForceJumpingFromGraph;
extern INISettingCollection* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

void atexit_bForceJumpingFromGraph()
{
    bForceJumpingFromGraph.dispatch = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&bForceJumpingFromGraph);
    Setting_dtor(&bForceJumpingFromGraph);
}
}   // namespace ns_atexit_bForceJumpingFromGraph

// @f4 0x142bdd470
namespace ns_atexit_bHumanoidFootIKEnableS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bHumanoidFootIKEnable:Animation".
extern SettingT<INISettingCollection> bHumanoidFootIKEnableS;

// Exit-time destructor of the INI setting "bHumanoidFootIKEnable:Animation".  src: STRING "bHumanoidFootIKEnable:Animation" (the setting's key)
void DestroyINISetting_bHumanoidFootIKEnable_Animation()
{
    bHumanoidFootIKEnableS.~SettingT();
}
}   // namespace ns_atexit_bHumanoidFootIKEnableS

// @f4 0x142bdd5b0
namespace ns_atexit_bUseAnimationBoneLOD {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseAnimationBoneLOD:Animation".
extern SettingT<INISettingCollection> bUseAnimationBoneLOD;

// Exit-time destructor of the INI setting "bUseAnimationBoneLOD:Animation".  src: STRING "bUseAnimationBoneLOD:Animation" (the setting's key)
void DestroyINISetting_bUseAnimationBoneLOD_Animation()
{
    bUseAnimationBoneLOD.~SettingT();
}
}   // namespace ns_atexit_bUseAnimationBoneLOD

// @f4 0x142bdd6b0
namespace ns_atexit_NavMeshMovement_bUseNavMeshForMovement {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseNavMeshForMovement:Actor".
extern SettingT<INISettingCollection> NavMeshMovement_bUseNavMeshForMovement;

// Exit-time destructor of the INI setting "bUseNavMeshForMovement:Actor".  src: STRING "bUseNavMeshForMovement:Actor" (the setting's key)
void DestroyINISetting_bUseNavMeshForMovement_Actor()
{
    NavMeshMovement_bUseNavMeshForMovement.~SettingT();
}
}   // namespace ns_atexit_NavMeshMovement_bUseNavMeshForMovement

// @f4 0x142bdd7b0
namespace ns_atexit_Actor_OnFreezeDirection_blendEventSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char blendEventSC;
void BSFixedString_dtor(void *object);

void atexit_Actor_OnFreezeDirection_blendEventSC() { BSFixedString_dtor(&blendEventSC); }
}   // namespace ns_atexit_Actor_OnFreezeDirection_blendEventSC

// @f4 0x142bdd7c0
namespace ns_atexit_anonymous_namespace_IsBow_bowName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char bowName;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_IsBow_bowName() { BSFixedString_dtor(&bowName); }
}   // namespace ns_atexit_anonymous_namespace_IsBow_bowName

// @f4 0x142bdd7d0
namespace ns_atexit_Actor_Load3D_cam {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char cam;
void BSFixedString_dtor(void *object);

void atexit_Actor_Load3D_cam() { BSFixedString_dtor(&cam); }
}   // namespace ns_atexit_Actor_Load3D_cam

// @f4 0x142bdd7e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char cc_Actor;
void BSFixedString_dtor(void *object);

void atexit_Actor_Load3D_cc() { BSFixedString_dtor(&cc_Actor); }

// @f4 0x142bdd7f0
namespace ns_atexit_Actor_Load3D_ctp {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ctp;
void BSFixedString_dtor(void *object);

void atexit_Actor_Load3D_ctp() { BSFixedString_dtor(&ctp); }
}   // namespace ns_atexit_Actor_Load3D_ctp

// @f4 0x142bdd800
namespace ns_atexit_ActorItemEquipped_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_ActorItemEquipped(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor;
extern ElementArray evtSource_pSinksA_pBuffer_Actor;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_ActorItemEquipped(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_ActorItemEquipped_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor);
}
}   // namespace ns_atexit_ActorItemEquipped_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bdd8f0
namespace ns_atexit_ActorKill_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_ActorKill(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor_2;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor_2;
extern ElementArray evtSource_pSinksA_pBuffer_Actor_2;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_ActorKill(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_ActorKill_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor_2);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor_2);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor_2);
}
}   // namespace ns_atexit_ActorKill_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bdd9e0
namespace ns_atexit_AssaultCrime_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_AssaultCrime(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor_5;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor_5;
extern ElementArray evtSource_pSinksA_pBuffer_Actor_5;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_AssaultCrime(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_AssaultCrime_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor_5);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor_5);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor_5);
}
}   // namespace ns_atexit_AssaultCrime_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bddad0
namespace ns_atexit_DisarmedEvent_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_DisarmedEvent(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor_3;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor_3;
extern ElementArray evtSource_pSinksA_pBuffer_Actor_3;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_DisarmedEvent(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_DisarmedEvent_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor_3);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor_3);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor_3);
}
}   // namespace ns_atexit_DisarmedEvent_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bddbc0
namespace ns_atexit_FactionRankChange_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_FactionRankChange(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor_4;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor_4;
extern ElementArray evtSource_pSinksA_pBuffer_Actor_4;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_FactionRankChange(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_FactionRankChange_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor_4);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor_4);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor_4);
}
}   // namespace ns_atexit_FactionRankChange_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bddcb0
namespace ns_atexit_GrandTheftHorse_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_GrandTheftHorse(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor_7;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor_7;
extern ElementArray evtSource_pSinksA_pBuffer_Actor_7;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_GrandTheftHorse(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_GrandTheftHorse_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor_7);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor_7);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor_7);
}
}   // namespace ns_atexit_GrandTheftHorse_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bddda0
namespace ns_atexit_MurderCrime_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_MurderCrime(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor_6;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor_6;
extern ElementArray evtSource_pSinksA_pBuffer_Actor_6;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_MurderCrime(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_MurderCrime_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor_6);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor_6);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor_6);
}
}   // namespace ns_atexit_MurderCrime_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bdde90
namespace ns_atexit_fDecapInitialSpeed {
// vftable of SettingT<INISettingCollection>.  src: RTTI
extern const void* const SettingT_INISettingCollection_vftable[];

// A setting registered with INISettingCollection.
struct LocalSetting {
    const void* const* vftable;
};

// The INISettingCollection singleton; slot 2 removes a setting.
struct SettingCollection {
    virtual void Slot0();
    virtual void Add();
    virtual void RemoveSetting(LocalSetting* setting);
};

extern LocalSetting fDecapInitialSpeed;
extern SettingCollection* SettingT_INISettingCollection_pCollection;
// Makes sure the collection singleton exists.
void SettingT_INISettingCollection_InitCollection();
// Setting::~Setting
void Setting_dtor(LocalSetting* setting);

// At exit: destroy the global SettingT<INISettingCollection> at fDecapInitialSpeed, unregistering it first.
void atexit_fDecapInitialSpeed()
{
    fDecapInitialSpeed.vftable = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->RemoveSetting(&fDecapInitialSpeed);
    Setting_dtor(&fDecapInitialSpeed);
}
}   // namespace ns_atexit_fDecapInitialSpeed

// @f4 0x142bddf10
namespace ns_atexit_fFXPickMaxDistance {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fFXPickMaxDistance:Display".
extern SettingT<INISettingCollection> fFXPickMaxDistance;

// Exit-time destructor of the INI setting "fFXPickMaxDistance:Display".  src: STRING "fFXPickMaxDistance:Display" (the setting's key)
void DestroyINISetting_fFXPickMaxDistance_Display()
{
    fFXPickMaxDistance.~SettingT();
}
}   // namespace ns_atexit_fFXPickMaxDistance

// @f4 0x142bddf50
namespace ns_atexit_fFollowerTeleportOffsetFudgeSC {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fFollowerTeleportOffsetFudge:Pathfinding".
extern SettingT<INISettingCollection> fFollowerTeleportOffsetFudgeSC;

// Exit-time destructor of the INI setting "fFollowerTeleportOffsetFudge:Pathfinding".  src: STRING "fFollowerTeleportOffsetFudge:Pathfinding" (the setting's key)
void DestroyINISetting_fFollowerTeleportOffsetFudge_Pathfinding()
{
    fFollowerTeleportOffsetFudgeSC.~SettingT();
}
}   // namespace ns_atexit_fFollowerTeleportOffsetFudgeSC

// @f4 0x142bde290
namespace ns_atexit_NavMeshMovement_fNotVisibleNavmeshMoveDist {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fNotVisibleNavmeshMoveDist:Actor".
extern SettingT<INISettingCollection> NavMeshMovement_fNotVisibleNavmeshMoveDist;

// Exit-time destructor of the INI setting "fNotVisibleNavmeshMoveDist:Actor".  src: STRING "fNotVisibleNavmeshMoveDist:Actor" (the setting's key)
void DestroyINISetting_fNotVisibleNavmeshMoveDist_Actor()
{
    NavMeshMovement_fNotVisibleNavmeshMoveDist.~SettingT();
}
}   // namespace ns_atexit_NavMeshMovement_fNotVisibleNavmeshMoveDist

// @f4 0x142bde490
namespace ns_atexit_fUpdateDelaySecondsMin {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fUpdateDelaySecondsMin:HeadTracking".
extern SettingT<INISettingCollection> fUpdateDelaySecondsMin;

// Exit-time destructor of the INI setting "fUpdateDelaySecondsMin:HeadTracking".  src: STRING "fUpdateDelaySecondsMin:HeadTracking" (the setting's key)
void DestroyINISetting_fUpdateDelaySecondsMin_HeadTracking()
{
    fUpdateDelaySecondsMin.~SettingT();
}
}   // namespace ns_atexit_fUpdateDelaySecondsMin

// @f4 0x142bde4d0
namespace ns_atexit_NavMeshMovement_fVisibleNavmeshMoveDist {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fVisibleNavmeshMoveDist:Actor".
extern SettingT<INISettingCollection> NavMeshMovement_fVisibleNavmeshMoveDist;

// Exit-time destructor of the INI setting "fVisibleNavmeshMoveDist:Actor".  src: STRING "fVisibleNavmeshMoveDist:Actor" (the setting's key)
void DestroyINISetting_fVisibleNavmeshMoveDist_Actor()
{
    NavMeshMovement_fVisibleNavmeshMoveDist.~SettingT();
}
}   // namespace ns_atexit_NavMeshMovement_fVisibleNavmeshMoveDist

// @f4 0x142bde510
namespace ns_atexit_Actor_OnFreezeDirection_freezeEventSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char freezeEventSC;
void BSFixedString_dtor(void *object);

void atexit_Actor_OnFreezeDirection_freezeEventSC() { BSFixedString_dtor(&freezeEventSC); }
}   // namespace ns_atexit_Actor_OnFreezeDirection_freezeEventSC

// @f4 0x142bde520
namespace ns_atexit_Actor_InitiateDismountPackage_fsjumpStateSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fsjumpStateSC;
void BSFixedString_dtor(void *object);

void atexit_Actor_InitiateDismountPackage_fsjumpStateSC() { BSFixedString_dtor(&fsjumpStateSC); }
}   // namespace ns_atexit_Actor_InitiateDismountPackage_fsjumpStateSC

// @f4 0x142bde5b0
namespace ns_atexit_iMaxHiPerfCombatCount {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iMaxHiPerfCombatCount:Combat".
extern SettingT<INISettingCollection> iMaxHiPerfCombatCount;

// Exit-time destructor of the INI setting "iMaxHiPerfCombatCount:Combat".  src: STRING "iMaxHiPerfCombatCount:Combat" (the setting's key)
void DestroyINISetting_iMaxHiPerfCombatCount_Combat()
{
    iMaxHiPerfCombatCount.~SettingT();
}
}   // namespace ns_atexit_iMaxHiPerfCombatCount

// @f4 0x142bde5f0
namespace ns_atexit_iMinBonesForForceMinimalBoneUpdateS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iMinBonesForForceMinimalBoneUpdate:Animation".
extern SettingT<INISettingCollection> iMinBonesForForceMinimalBoneUpdateS;

// Exit-time destructor of the INI setting "iMinBonesForForceMinimalBoneUpdate:Animation".  src: STRING "iMinBonesForForceMinimalBoneUpdate:Animation" (the setting's key)
void DestroyINISetting_iMinBonesForForceMinimalBoneUpdate_Animation()
{
    iMinBonesForForceMinimalBoneUpdateS.~SettingT();
}
}   // namespace ns_atexit_iMinBonesForForceMinimalBoneUpdateS

// @f4 0x142bde630
namespace ns_atexit_iMinBonesToGenerateWhileSittingS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iMinBonesToGenerateWhileSitting:Animation".
extern SettingT<INISettingCollection> iMinBonesToGenerateWhileSittingS;

// Exit-time destructor of the INI setting "iMinBonesToGenerateWhileSitting:Animation".  src: STRING "iMinBonesToGenerateWhileSitting:Animation" (the setting's key)
void DestroyINISetting_iMinBonesToGenerateWhileSitting_Animation()
{
    iMinBonesToGenerateWhileSittingS.~SettingT();
}
}   // namespace ns_atexit_iMinBonesToGenerateWhileSittingS

// @f4 0x142bde6f0
namespace ns_atexit_Actor_SetWantCasting_strbWantCastLeft {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strbWantCastLeft;
void BSFixedString_dtor(void *object);

void atexit_Actor_SetWantCasting_strbWantCastLeft() { BSFixedString_dtor(&strbWantCastLeft); }
}   // namespace ns_atexit_Actor_SetWantCasting_strbWantCastLeft

// @f4 0x142bde700
namespace ns_atexit_Actor_SetWantCasting_strbWantCastRight {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strbWantCastRight;
void BSFixedString_dtor(void *object);

void atexit_Actor_SetWantCasting_strbWantCastRight() { BSFixedString_dtor(&strbWantCastRight); }
}   // namespace ns_atexit_Actor_SetWantCasting_strbWantCastRight

// @f4 0x142bde710
namespace ns_atexit_Actor_SetWantCasting_strbWantCastVoice {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strbWantCastVoice;
void BSFixedString_dtor(void *object);

void atexit_Actor_SetWantCasting_strbWantCastVoice() { BSFixedString_dtor(&strbWantCastVoice); }
}   // namespace ns_atexit_Actor_SetWantCasting_strbWantCastVoice

// @f4 0x142bde720
namespace ns_atexit_Actor_OnFreezeDirection_syncBlendDirection {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char syncBlendDirection;
void BSFixedString_dtor(void *object);

void atexit_Actor_OnFreezeDirection_syncBlendDirection() { BSFixedString_dtor(&syncBlendDirection); }
}   // namespace ns_atexit_Actor_OnFreezeDirection_syncBlendDirection

// @f4 0x142bde730
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char syncFreezeDirection;
void BSFixedString_dtor(void *object);

void atexit_Actor_OnFreezeDirection_syncFreezeDirection() { BSFixedString_dtor(&syncFreezeDirection); }
