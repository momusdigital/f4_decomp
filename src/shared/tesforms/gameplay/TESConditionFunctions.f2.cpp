// Functions of shared/tesforms/gameplay/TESConditionFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "ActorValueOwner.h"
#include <math.h>
#include <string.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "TESForm.h"
#include <stdint.h>
#include <cmath>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/ConsoleLog.h"
#include "TESObjectREFR.h"
#include "shared/ConditionCheckParams.h"
#include "shared/Form.h"
#include "Actor.h"
#include "AIProcess.h"
#include "types/ExtraDataList.h"
#include "types/BGSScene.h"
#include "types/BGSEquipSlot.h"
#include "enums/BSContainer.h"
#include "enums/DETECTION_PRIORITY.h"

// @f4 0x1404c6dc0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5035
namespace ns_Script_IsInCritStageConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    int32_t GetCriticalStage() const { return m_criticalStage; }

    uint8_t pad20[0x378 - 0x20];
    int32_t m_criticalStage;            // 378
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

inline Actor* AsActor(TESObjectREFR* ref) { return ref ? ref->AsActor() : 0; }

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

extern const char* pCriticalStageNames[];                 // critical stage names
extern const char str_IS[];                  // "IS"

// src: string in the executable (console command table: IsInCriticalStage, condition function)
bool Cmd_IsInCriticalStage_Eval(ConditionCheckParams& arData, int32_t apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef->AsActor()) {
        if (arData.m_actionRef) {
            Actor* actor = arData.m_actionRef->AsActor();
            if (actor && actor->GetCriticalStage() == apParam1)
                afReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Actor %s in stage %s.", afReturnValue == 1.0f ? str_IS : "IS NOT",
            pCriticalStageNames[apParam1]);
    return true;
}
}   // namespace ns_Script_IsInCritStageConditionFunction

// @f4 0x1404c76c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:377
namespace ns_Script_GetWithinDistanceConditionFunction {
struct Reference;

struct ConditionCheckParams {
    Reference* pActionRef;
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

float TESObjectREFR_GetDistanceSqFromReference(Reference*, Reference*, bool, bool, bool);
void ConsoleLog_PrintLine(ConsoleLog*, const char*, ...);

bool Script_GetWithinDistanceConditionFunction(const ConditionCheckParams& arData, Reference* apParam1,
                   uint64_t apParam2, float* afReturnValue)
{
    const float radius = static_cast<float>(apParam2);
    const float outside = 0.0f;
    memcpy(afReturnValue, &outside, sizeof(outside));

    Reference* reference = arData.pActionRef;
    if (reference && apParam1 &&
        TESObjectREFR_GetDistanceSqFromReference(reference, apParam1, true, false, true) < radius * radius) {
        *afReturnValue = 1.0f;
    }

    if (Script_m_bSystemOutput) {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetWithinDistance >> %0.2f", *afReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetWithinDistanceConditionFunction

// @f4 0x1404c7770  shared/tesforms/gameplay/TESConditionFunctions.cpp:408
namespace ns_Script_GetWithinActivateDistanceConditionFunction {

float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR* from, TESObjectREFR* to, bool arg3, bool arg4, bool arg5);  // the squared distance between two references

extern float fActivatePickLength_G_uValue_str;             // the activate distance

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetWithinActivateDistance, condition function)
bool Cmd_GetWithinActivateDistance_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    TESObjectREFR* other = (TESObjectREFR*)apParam1;
    if (arData.m_actionRef && other) {
        const float activateDistance = fActivatePickLength_G_uValue_str;
        if (TESObjectREFR_GetDistanceSqFromReference(arData.m_actionRef, other, true, false, true) < activateDistance * activateDistance)
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetWithinActivateDistance >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetWithinActivateDistanceConditionFunction

// @f4 0x1404c7a10  shared/tesforms/gameplay/TESConditionFunctions.cpp:589
namespace ns_Script_GetRelativeAngleConditionFunction {
// stand-in: NiPoint3
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }

    float x;                            // 00
    float y;                            // 04
    float z;                            // 08
};

// stand-in: TESObjectREFR (only the rotation is used here)
class TESObjectREFR {
public:
    uint8_t pad00[0xc0];
    NiPoint3 m_angle;                   // c0 (radians)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread
extern float DEG_360_TESConditionFunctions;                         // 2 pi
extern float RAD_TO_DEG_TESConditionFunctions;                         // degrees per radian (180 / pi)

// src: reasoned name (wraps an angle in radians into [0, 2 pi))
inline float NormalizeAngle(float angle)
{
    angle = fmodf(angle, DEG_360_TESConditionFunctions);
    if (angle < 0.0f)
        angle += DEG_360_TESConditionFunctions;
    return angle;
}

// src: string in the executable (console command table: GetRelativeAngle, condition function)
bool Cmd_GetRelativeAngle_Eval(ConditionCheckParams& arData, TESObjectREFR* apParam1, char apParam2, float& arfReturnValue)
{
    TESObjectREFR* ref = arData.m_actionRef;
    if (ref && apParam1) {
        NiPoint3 angle = ref->m_angle - apParam1->m_angle;
        switch (apParam2) {
        case 'X':
            arfReturnValue = RAD_TO_DEG_TESConditionFunctions * NormalizeAngle(angle.x);
            break;
        case 'Y':
            arfReturnValue = RAD_TO_DEG_TESConditionFunctions * NormalizeAngle(angle.y);
            break;
        case 'Z':
            arfReturnValue = RAD_TO_DEG_TESConditionFunctions * NormalizeAngle(angle.z);
            break;
        }
        if (Script_m_bSystemOutput)
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetRelAng: %c >> %0.2f", apParam2, arfReturnValue);
    }
    return true;
}
}   // namespace ns_Script_GetRelativeAngleConditionFunction

// @f4 0x1404c82a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:964
namespace ns_Script_GetLOSConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    const char* GetBaseFullName();        // the display name

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool RequestLOS(Actor* target, int32_t mode);            // whether this actor can see another actor
    bool PlayerCharacter_HasLOSToTarget(TESObjectREFR* target, bool& result);    // the player's line of sight check
};

extern Actor* TESObjectREFR_pPlayerRefr;                        // the actor the player controls
extern Actor* pPlayer_2;                        // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLineOfSight, condition function)
bool Cmd_GetLineOfSight_Eval(ConditionCheckParams& params, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (!params.m_actionRef)
        return true;
    Actor* actor = params.m_actionRef->AsActor();
    TESObjectREFR* target = (TESObjectREFR*)apParam1;
    if (!actor || !target)
        return true;
    if (actor == TESObjectREFR_pPlayerRefr) {
        bool flag = false;
        afReturnValue = pPlayer_2->PlayerCharacter_HasLOSToTarget(target, flag) ? 1.0f : 0.0f;
    } else {
        Actor* targetActor = target->AsActor();
        if (targetActor)
            afReturnValue = actor->RequestLOS(targetActor, DETECTION_PRIORITY_NORMAL) ? 1.0f : 0.0f;
    }
    if (Script_m_bSystemOutput) {
        if (afReturnValue) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("%s sees %s", actor->GetBaseFullName(), target->GetBaseFullName());
        } else {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("%s can't see %s", actor->GetBaseFullName(), target->GetBaseFullName());
        }
    }
    return true;
}
}   // namespace ns_Script_GetLOSConditionFunction

// @f4 0x1404ca0b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:8805
namespace ns_Script_IsBleedingOutConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type, the base object and the display name are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    const char* TESObjectREFR_GetBaseFullName();        // the reference's display name

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xe0 - 0x1b];
    TESForm* m_baseObject;              // e0
};


// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    int32_t GetLifeState() const { return (m_actorFlags >> 17) & 0xf; }

    uint8_t pad0e8[0x130 - 0xe8];
    uint32_t m_actorFlags;              // 130
    uint8_t pad134[0x300 - 0x134];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsBleedingOut, condition function)
bool Cmd_IsBleedingOut_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    if (actor) {
        const int32_t lifeState = actor->GetLifeState();
        if (lifeState == 7 || lifeState == 8
                || (actor->m_currentProcess && actor->m_currentProcess->GetDyingFromBleedout()))
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput && actor) {
        const char* negation = afReturnValue == 1.0f ? "" : " NOT";
        ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        log->PrintLine("%s is%s bleeding out.", actor->TESObjectREFR_GetBaseFullName(), negation);
    }
    return true;
}
}   // namespace ns_Script_IsBleedingOutConditionFunction

// @f4 0x1404ca240  shared/tesforms/gameplay/TESConditionFunctions.cpp:11696
namespace ns_Script_GetAllowFlyingConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool CanFly();               // whether the actor may fly
};

const char* TESObjectREFR_GetBaseFullName(TESObjectREFR* ref);      // the display name of a reference

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsAllowedToFly, condition function)
bool Cmd_IsAllowedToFly_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    afReturnValue = (actor && actor->CanFly()) ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput && actor) {
        if (afReturnValue != 0.0f) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("%s is allowed to fly.", TESObjectREFR_GetBaseFullName(actor));
        } else {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("%s is not allowed to fly.", TESObjectREFR_GetBaseFullName(actor));
        }
    }
    return true;
}
}   // namespace ns_Script_GetAllowFlyingConditionFunction

// @f4 0x1404ca300  shared/tesforms/gameplay/TESConditionFunctions.cpp:12319
namespace ns_Script_GetCanFlyHereConditionFunction {

// stand-in: TESObjectREFR (only the form type and the display name are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    const char* TESObjectREFR_GetBaseFullName();        // the reference's display name

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: CanFlyHere, condition function)
bool Cmd_CanFlyHere_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    if (actor)
        afReturnValue = actor->CanFlyHere() ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput) {
        if (actor) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            if (afReturnValue != 0.0f)
                log->PrintLine("%s can fly here.", arData.m_actionRef->TESObjectREFR_GetBaseFullName());
            else
                log->PrintLine("%s cannot fly here.", arData.m_actionRef->TESObjectREFR_GetBaseFullName());
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("The reference does not exist or is not an actor.");
        }
    }
    return true;
}
}   // namespace ns_Script_GetCanFlyHereConditionFunction

// @f4 0x1404cb940  shared/tesforms/gameplay/TESConditionFunctions.cpp:3459
namespace ns_Script_GetHeadingAngleConditionFunction {
class Actor;

float NiPoint3_GetZAngleFromVector(const NiPoint3& direction);     // the heading of a direction vector (radians)

// stand-in: TESObjectREFR (virtuals up to the heading getter)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void vf028(); virtual void vf030(); virtual void InitializeData(); virtual void ClearData();
    virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm();
    virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame();
    virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim();
    virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous();
    virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap();
    virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete();
    virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem();
    virtual void IsWater(); virtual void vf190(); virtual void vf198(); virtual void GetRefCount();
    virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData();
    virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm();
    virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate();
    virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl();
    virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void vf260();
    virtual void vf268(); virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition();
    virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene();
    virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight();
    virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void vf380();
    virtual void vf388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster();
    virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok();
    virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D();
    virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void vf458(); virtual void vf460();
    virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad(); virtual void GetTESModel();
    virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin(); virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData(); virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData(); virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation(); virtual void CollectPickNodes();
    virtual void vf508(); virtual void vf510(); virtual void GetCurrentBiped(); virtual void SetBiped();
    virtual void AttachWeapon(); virtual void RemoveWeapon(); virtual void CreateInventoryList(); virtual void DestroyInventoryList();
    virtual void SetRunsInLow(); virtual void SetObjectReference(); virtual void MoveHavok(); virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta(); virtual void SetActionComplete(); virtual void SetMovementComplete(); virtual void Disable();
    virtual void ResetInventory(); virtual void GetCurrent3D(); virtual void vf598(); virtual void vf5A0();
    virtual void vf5A8(); virtual void vf5B0(); virtual void OnAddCellPerformQueueReference(); virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow(); virtual void TryChangeSkyCellActorsProcessLevel(); virtual void SetDisplayGeometry(); virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest(); virtual void GetSaveParentCell(); virtual void SetParentCell(); virtual void IsDead();
    virtual void ProcessInWater(); virtual void ApplyCurrent(); virtual void GetDecalGroup(); virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper(); virtual void PlayPickUpSound();
    virtual float GetHeading();         // 638

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xd0 - 0x1b];
    __m128 m_position;                  // d0 (x, y, z and padding)
};

class Actor : public TESObjectREFR {};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread
extern float DEG_180_TESConditionFunctions;             // pi
extern float DEG_360_TESConditionFunctions;             // 2 pi
extern float RAD_TO_DEG_TESConditionFunctions;             // degrees per radian

// src: string in the executable (console command table: GetHeadingAngle, condition function)
bool Cmd_GetHeadingAngle_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        TESObjectREFR* target = (TESObjectREFR*)apParam1;
        if (actor && target) {
            const __m128 d = _mm_sub_ps(target->m_position, actor->m_position);
            NiPoint3 headingToTarget;
            headingToTarget.x = _mm_cvtss_f32(d);
            headingToTarget.y = _mm_cvtss_f32(_mm_shuffle_ps(d, d, 0x55));
            headingToTarget.z = _mm_cvtss_f32(_mm_shuffle_ps(d, d, 0xaa));
            if (headingToTarget.x != 0.0f || headingToTarget.y != 0.0f) {
                const float angle = NiPoint3_GetZAngleFromVector(headingToTarget) - actor->GetHeading();
                const float pi = DEG_180_TESConditionFunctions;
                const float twoPi = DEG_360_TESConditionFunctions;
                afReturnValue = angle;
                while (!(afReturnValue >= -pi))
                    afReturnValue += twoPi;
                while (afReturnValue > pi)
                    afReturnValue -= twoPi;
                afReturnValue = RAD_TO_DEG_TESConditionFunctions * afReturnValue;
            }
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Heading Angle: %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetHeadingAngleConditionFunction

// @f4 0x1404cd880  shared/tesforms/gameplay/TESConditionFunctions.cpp:4648
namespace ns_Script_GetPCExpelledConditionFunction {
class TESObjectREFR;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(void* log, const char* format, ...);

// The faction's flag word (TESFaction, offset 0x58).
inline uint32_t FactionFlags(const void* faction)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(faction) + 0x58);
}

// Flag 2 of the faction's flag word.
inline bool FactionFlag2(const void* faction)
{
    return ((FactionFlags(faction) >> 2) & 1) != 0;
}

// Condition: 1 if the player is expelled from the faction in the first parameter, else 0.
// src: New Vegas twin (Script_GetPCExpelledConditionFunction, 0x005a20d0)
bool Script_GetPCExpelledConditionFunction(TESObjectREFR* arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    void* pFaction = apParam1;
    if (pFaction && FactionFlag2(pFaction))
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput) {
        if (afReturnValue != 0.0f)
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "PC is expelled.");
        else
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "PC is not expelled.");
    }
    return true;
}
}   // namespace ns_Script_GetPCExpelledConditionFunction

// @f4 0x1404cd8f0  shared/tesforms/gameplay/TESConditionFunctions.cpp:4671
class TESObjectREFR;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(void* log, const char* format, ...);

// The faction's flag word (TESFaction, offset 0x58).
inline uint32_t FactionFlags(const void* faction)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(faction) + 0x58);
}

// Flag 5 of the faction's flag word: the player murdered a member.
inline bool FactionFlag5(const void* faction)
{
    return ((FactionFlags(faction) >> 5) & 1) != 0;
}

// Condition: 1 if the player murdered a member of the faction in the first parameter, else 0.
// src: New Vegas twin (Script_GetPCFactionMurderConditionFunction, 0x005a2150)
bool Script_GetPCFactionMurderConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    void* pFaction = apParam1;
    if (pFaction && FactionFlag5(pFaction)) {
        afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput) {
        if (afReturnValue != 0.0f) {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "PC murdered a faction member.");
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "PC did not Murder a faction member.");
        }
    }
    return true;
}

// @f4 0x1404cd960  shared/tesforms/gameplay/TESConditionFunctions.cpp:4693
namespace ns_Script_GetPlayerEnemyofFactionConditionFunction {
class TESObjectREFR;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(void* log, const char* format, ...);
class TESFaction;

bool TESFaction_GetPCAnEnemy(TESFaction* faction);

// Condition: 1 if the player is an enemy of the faction in the first parameter, else 0.
// src: New Vegas twin (GetPCIsEnemyOfFaction, 0x005a21f0)
bool GetPCIsEnemyOfFaction(TESObjectREFR* arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    TESFaction* pFaction = static_cast<TESFaction*>(apParam1);
    if (pFaction && TESFaction_GetPCAnEnemy(pFaction)) {
        afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput) {
        if (afReturnValue != 0.0f) {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "PC Is an Enemy of the faction.");
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "PC is not an enemy of this faction.");
        }
    }
    return true;
}
}   // namespace ns_Script_GetPlayerEnemyofFactionConditionFunction

// @f4 0x1404cd9e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:4715
namespace ns_Script_GetPCFactionAttackConditionFunction {
struct FactionCrimeState
{
    uint8_t factionData[0x58];
    uint32_t crimeFlags;
};

struct ConditionLog;
extern ConditionLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
void ConsoleLog_PrintLine(ConditionLog* log, const char* format, ...);

bool Script_GetPCFactionAttackConditionFunction(const void* arData, const FactionCrimeState* apParam1,
                   const void* apParam2, float* afReturnValue)
{
    *afReturnValue = 0.0f;
    if (apParam1 && ((static_cast<uint8_t>(apParam1->crimeFlags >> 4) & 1) == 1))
    {
        *afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput)
    {
        ConditionLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
        if (0.0f != *afReturnValue)
        {
            ConsoleLog_PrintLine(log, "PC attacked a faction member.");
        }
        else
        {
            ConsoleLog_PrintLine(log, "PC did not attack a faction member.");
        }
    }
    return true;
}
}   // namespace ns_Script_GetPCFactionAttackConditionFunction

// @f4 0x1404ce4e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:3230
namespace ns_Script_GetUnconsciousConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: ActorState (movement and life state flags of an actor)
struct ActorState {
    uint8_t pad00[0x08];
    uint32_t m_flags1;                  // 08
    uint32_t m_flags2;                  // 0c
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x128 - 0x1b];
    ActorState m_actorState;            // 128
};

const char* TESObjectREFR_GetBaseFullName(TESObjectREFR* ref);      // the display name of a reference

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetUnconscious, condition function)
bool Cmd_GetUnconscious_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    if (actor) {
        if ((actor->m_actorState.m_flags1 & 0x1e0000) == 0x60000)
            afReturnValue = 1.0f;
        if (Script_m_bSystemOutput) {
            if (afReturnValue != 0.0f) {
                ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                log->ConsoleLog_PrintLine("%s is unconscious", TESObjectREFR_GetBaseFullName(actor));
            } else {
                ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                log->ConsoleLog_PrintLine("%s is not unconscious", TESObjectREFR_GetBaseFullName(actor));
            }
        }
    }
    return true;
}
}   // namespace ns_Script_GetUnconsciousConditionFunction

// @f4 0x1404ce590  shared/tesforms/gameplay/TESConditionFunctions.cpp:3259
namespace ns_Script_GetRestrainedConditionFunction {
// Thread-local flag tested before the result is printed to the console.
extern __declspec(thread) bool Script_m_bSystemOutput;

class TESObjectREFR {
public:
    uint8_t GetFormType() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x1a); }
};

class Actor : public TESObjectREFR {
public:
    uint32_t GetStateFlags() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x130); }
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

const char* TESObjectREFR_GetBaseFullName(Actor* actor);

struct ConditionValue {
    float value;
};

// Condition function: 1 when the subject actor is restrained.
bool GetRestrained(TESObjectREFR** arData, void* apParam1, void* apParam2, ConditionValue* afReturnValue)  // src: STRING "GetRestrained"
{
    ConditionValue cleared = { 0.0f };
    *afReturnValue = cleared;
    TESObjectREFR* ref = *arData;
    if (ref) {
        Actor* actor = ref->GetFormType() == 0x41 ? static_cast<Actor*>(ref) : 0;
        if (actor) {
            if ((actor->GetStateFlags() & 0x1e0000) == 0xc0000)
                afReturnValue->value = 1.0f;
            if (Script_m_bSystemOutput) {
                ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                if (afReturnValue->value != 0.0f)
                    log->ConsoleLog_PrintLine("%s is restrained", TESObjectREFR_GetBaseFullName(actor));
                else
                    log->ConsoleLog_PrintLine("%s is not restrained", TESObjectREFR_GetBaseFullName(actor));
            }
        }
    }
    return true;
}
}   // namespace ns_Script_GetRestrainedConditionFunction

// @f4 0x1404ce640  shared/tesforms/gameplay/TESConditionFunctions.cpp:5169
namespace ns_Script_GetOffersServiceConditionFunction {
class Actor;

// src: PC_PDB_2019 TESObjectREFR, f4decomp_symbols.json
class TESObjectREFR : public TESForm {
public:
    const char* GetBaseFullName() const;
    Actor* AsActor();
};

// src: PC_PDB_2019 Actor, f4decomp_symbols.json
class Actor : public TESObjectREFR {
public:
    bool CalculateOffersServices();
};

inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// src: PC_PDB_2019 ConditionCheckParams
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_ConsoleLog;
}

// Whether condition checks print their results to the console (per thread).
extern __declspec(thread) bool Script_m_bSystemOutput;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool GetOffersServiceConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404ce640
bool Script::GetOffersServiceConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    Actor* pActor = arData.pActionRef ? arData.pActionRef->AsActor() : nullptr;
    if (pActor) {
        if (pActor->CalculateOffersServices()) {
            afReturnValue = 1.0f;
        }
        if (Script_m_bSystemOutput) {
            if (afReturnValue != 0.0f) {
                ConsoleLog::GetSingleton()->PrintLine("%s  is offering services", pActor->GetBaseFullName());
            } else {
                ConsoleLog::GetSingleton()->PrintLine("%s is not offering services", pActor->GetBaseFullName());
            }
        }
    }
    return true;
}
}   // namespace ns_Script_GetOffersServiceConditionFunction

// @f4 0x1404ce6f0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5222
class TESObjectREFR;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(void* log, const char* format, ...);
class PlayerCharacter;

extern PlayerCharacter* pPlayer_2;

bool PlayerCharacter_IsSleepingorResting(PlayerCharacter* player);

// Condition: 1 while the player sleeps or waits (time passes fast), else unchanged; reports it when console output is on.
// src: New Vegas twin (Script_IsTimePassingConditionFunction, 0x005a2c70)
bool Script_IsTimePassingConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, float& afReturnValue)
{
    if (PlayerCharacter_IsSleepingorResting(pPlayer_2)) {
        afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput) {
        if (afReturnValue != 0.0f) {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Time is passing");
        } else {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "Time is not passing");
        }
    }
    return true;
}

// @f4 0x1404ce760  shared/tesforms/gameplay/TESConditionFunctions.cpp:5246
namespace ns_Script_GetOwnershipConditionFunction {
class ExtraDataList;

// stand-in: TESObjectREFR (only the base object, the extra data and the ownership query are used here)
class TESObjectREFR {
public:
    bool IsAnOwner(TESObjectREFR* actor, bool useFaction, bool requiresOwner);    // whether the actor owns this

    uint8_t pad00[0xe0];
    TESForm* m_baseObject;              // e0
    uint8_t pad0e8[0x100 - 0xe8];
    ExtraDataList* m_extraList;         // 100
};

TESForm* ExtraDataList_GetOwner(ExtraDataList* extra);       // the owner stored in the extra data
const char* TESFullName_GetFullName_TESForm(TESForm* form);           // the name of a form for console output

extern TESObjectREFR* pPlayer_2;    // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsOwner, condition function)
bool Cmd_IsOwner_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    TESForm* owner = (TESForm*)apParam1;
    if (!owner)
        owner = pPlayer_2->m_baseObject;
    if (arData.m_actionRef && owner) {
        if (owner == pPlayer_2->m_baseObject)
            afReturnValue = (float)arData.m_actionRef->IsAnOwner(pPlayer_2, true, false);
        else if (ExtraDataList_GetOwner(arData.m_actionRef->m_extraList) == owner)
            afReturnValue = 1.0f;
    }
    if (Script_m_bSystemOutput) {
        if (afReturnValue != 0.0f) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s is the owner", TESFullName_GetFullName_TESForm(owner));
        } else {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s is not the owner", TESFullName_GetFullName_TESForm(owner));
        }
    }
    return true;
}
}   // namespace ns_Script_GetOwnershipConditionFunction

// @f4 0x1404ce840  shared/tesforms/gameplay/TESConditionFunctions.cpp:5278
namespace ns_Script_GetCellOwnershipConditionFunction {
class TESObjectREFR;
class TESForm;
class TESObjectCELL;

struct ConditionValue
{
    float value;
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

TESForm* TESObjectCELL_GetOwner(TESObjectCELL* cell);
const char* TESFullName_GetFullName_TESForm(TESForm* form);

bool IsCellOwner(TESObjectREFR** arData, TESObjectCELL* apParam1, TESForm* apParam2, ConditionValue* afReturnValue)  // src: STRING "IsCellOwner"
{
    if (TESObjectCELL_GetOwner(apParam1) == apParam2)
        afReturnValue->value = 1.0f;
    if (Script_m_bSystemOutput)
    {
        if (afReturnValue->value != 0.0f)
        {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s is the owner", TESFullName_GetFullName_TESForm(apParam2));
        }
        else
        {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s is not the owner", TESFullName_GetFullName_TESForm(apParam2));
        }
    }
    return true;
}
}   // namespace ns_Script_GetCellOwnershipConditionFunction

// @f4 0x1404ce8d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5305
namespace ns_Script_GetActorRefOwnerConditionFunction {


// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0x100];
    ExtraDataList* m_extraList;         // 100
};

extern Actor* pPlayer_2;                        // the player

const char* TESFullName_GetFullName_TESForm(Actor* actor);            // the name of an actor for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsActorRefOwner, condition function)
bool Cmd_IsActorRefOwner_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    TESObjectREFR* ref = arData.m_actionRef;
    Actor* actor = (Actor*)apParam1;
    if (!actor)
        actor = pPlayer_2;
    if (ref && actor && ref->m_extraList->GetOwnerAsRef() == actor)
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput) {
        if (afReturnValue != 0.0f) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s is the owner", TESFullName_GetFullName_TESForm(actor));
        } else {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s is not the owner", TESFullName_GetFullName_TESForm(actor));
        }
    }
    return true;
}
}   // namespace ns_Script_GetActorRefOwnerConditionFunction

// @f4 0x1404ce980  shared/tesforms/gameplay/TESConditionFunctions.cpp:5334
namespace ns_Script_HasActorRefOwnerConditionFunction {


// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0x100];
    ExtraDataList* m_extraList;         // 100
};

extern Actor* pPlayer_2;                        // the player

const char* TESFullName_GetFullName_TESForm(Actor* actor);            // the name of an actor for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasActorRefOwner, condition function)
bool Cmd_HasActorRefOwner_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    TESObjectREFR* ref = arData.m_actionRef;
    Actor* actor = (Actor*)apParam1;
    if (!actor)
        actor = pPlayer_2;
    if (ref && actor && ref->m_extraList->HasOwnerRef())
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput) {
        if (afReturnValue != 0.0f) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s is the owner", TESFullName_GetFullName_TESForm(actor));
        } else {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s is not the owner", TESFullName_GetFullName_TESForm(actor));
        }
    }
    return true;
}
}   // namespace ns_Script_HasActorRefOwnerConditionFunction

// @f4 0x1404ceec0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5374
namespace ns_Script_IsSneakingConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: ActorState (movement and life state flags of an actor)
struct ActorState {
    bool DoGetMoveModeBits(uint32_t flag);  // whether a flag of the movement state is set

    uint8_t pad00[0x0c];
    uint32_t m_flags2;                  // 0c
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool PowerArmor_QActorInPowerArmor();               // whether the actor may sneak while running
    bool IsOnMount();               // whether the actor is on a mount

    uint8_t pad1b[0x128 - 0x1b];
    ActorState m_actorState;            // 128
};

const char* TESFullName_GetFullName_TESForm(TESForm* form);           // the name of a form for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsSneaking, condition function)
bool Cmd_IsSneaking_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    if (actor && (actor->m_actorState.m_flags2 & 0x3800) == 0x800
            && (!actor->m_actorState.DoGetMoveModeBits(0x400) || actor->PowerArmor_QActorInPowerArmor()) && !actor->IsOnMount())
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput) {
        if (afReturnValue != 0.0f) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s is sneaking", TESFullName_GetFullName_TESForm((TESForm*)actor));
        } else {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s is not sneaking", TESFullName_GetFullName_TESForm((TESForm*)actor));
        }
    }
    return true;
}
}   // namespace ns_Script_IsSneakingConditionFunction

// @f4 0x1404cefa0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5401
namespace ns_Script_IsRunningConditionFunction {

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


const char* TESFullName_GetFullName_TESForm(Actor* actor);            // the name of an actor for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsRunning, condition function)
bool Cmd_IsRunning_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = 0;
    if (arData.m_actionRef)
        actor = arData.m_actionRef->AsActor();
    if (actor && actor->IsRunning())
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput) {
        if (afReturnValue != 0.0f) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s is running", TESFullName_GetFullName_TESForm(actor));
        } else {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s is not running", TESFullName_GetFullName_TESForm(actor));
        }
    }
    return true;
}
}   // namespace ns_Script_IsRunningConditionFunction

// @f4 0x1404cf050  shared/tesforms/gameplay/TESConditionFunctions.cpp:5428
namespace ns_Script_IsSprintingConditionFunction {
// stand-in: ActorState (the movement state of an actor)
class ActorState {
public:
    virtual void vf000();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual bool DoGetSprinting();               // f8 whether the actor is sprinting
};

class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x128 - 0x1b];
    ActorState m_actorState;            // 128
};

const char* TESFullName_GetFullName_TESForm(Actor* actor);            // the name of an actor for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsSprinting, condition function)
bool Cmd_IsSprinting_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = 0;
    if (arData.m_actionRef)
        actor = arData.m_actionRef->AsActor();
    if (actor && actor->m_actorState.DoGetSprinting())
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput) {
        if (afReturnValue != 0.0f) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("%s is sprinting", TESFullName_GetFullName_TESForm(actor));
        } else {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("%s is not sprinting", TESFullName_GetFullName_TESForm(actor));
        }
    }
    return true;
}
}   // namespace ns_Script_IsSprintingConditionFunction

// @f4 0x1404cf100  shared/tesforms/gameplay/TESConditionFunctions.cpp:5455
namespace ns_Script_GetWantBlockingConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool GetBlocking();               // whether the actor is blocking
    bool WantsToBlock() const { return (m_actorFlags >> 4) & 1; }

    uint8_t pad1b[0x134 - 0x1b];
    uint32_t m_actorFlags;              // 134
};

const char* TESFullName_GetFullName_TESForm(TESObjectREFR* ref);     // the name of a reference for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetWantBlocking, condition function)
bool Cmd_GetWantBlocking_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    if (actor) {
        if (actor->WantsToBlock())
            afReturnValue = 1.0f;
        if (Script_m_bSystemOutput) {
            const char* wants = afReturnValue != 0.0f ? "wants" : "doesn't want";
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("%s (%s to block) is %sblocking", TESFullName_GetFullName_TESForm(actor), wants,
                actor->GetBlocking() ? "" : "not ");
        }
    }
    return true;
}
}   // namespace ns_Script_GetWantBlockingConditionFunction

// @f4 0x1404cf1f0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5473
namespace ns_Script_IsBlockingConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool GetBlocking();               // whether the actor is blocking
    bool WantsToBlock() const { return (m_actorFlags >> 4) & 1; }

    uint8_t pad1b[0x134 - 0x1b];
    uint32_t m_actorFlags;              // 134
};

const char* TESFullName_GetFullName_TESForm(TESObjectREFR* ref);     // the name of a reference for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsBlocking, condition function)
bool Cmd_IsBlocking_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    if (actor) {
        if (actor->GetBlocking())
            afReturnValue = 1.0f;
        if (Script_m_bSystemOutput) {
            const char* blocking = afReturnValue != 0.0f ? "" : "not ";
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("%s (%s to block) is %sblocking", TESFullName_GetFullName_TESForm(actor),
                actor->WantsToBlock() ? "wants" : "doesn't want", blocking);
        }
    }
    return true;
}
}   // namespace ns_Script_IsBlockingConditionFunction

// @f4 0x1404cf3b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5511
namespace ns_Script_IsInCombatConditionFunction {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vf028(); virtual void vf030(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void vf190(); virtual void vf198();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void vf260(); virtual void vf268(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void vf380(); virtual void vf388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void vf458();
    virtual void vf460(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel(); virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin();
    virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation();
    virtual void CollectPickNodes(); virtual void vf508(); virtual void vf510(); virtual void GetCurrentBiped();
    virtual void SetBiped(); virtual void AttachWeapon(); virtual void RemoveWeapon(); virtual void CreateInventoryList();
    virtual void DestroyInventoryList(); virtual void SetRunsInLow(); virtual void SetObjectReference(); virtual void MoveHavok();
    virtual void GetLinearVelocity(); virtual void ApplyMovementDelta(); virtual void SetActionComplete(); virtual void SetMovementComplete();
    virtual void Disable(); virtual void ResetInventory(); virtual void GetCurrent3D(); virtual void vf598();
    virtual void vf5A0(); virtual void vf5A8(); virtual void vf5B0(); virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh(); virtual void TryMoveToMiddleLow(); virtual void TryChangeSkyCellActorsProcessLevel(); virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime(); virtual void SaveGameTest(); virtual void GetSaveParentCell(); virtual void SetParentCell();
    virtual void IsDead(); virtual void ProcessInWater(); virtual void ApplyCurrent(); virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl(); virtual void HasKeywordHelper(); virtual void PlayPickUpSound(); virtual void GetHeading();
    virtual void SetAvoidanceDisabled(); virtual void DrawWeaponMagicHands(); virtual void SetPosition(); virtual void KillDying();
    virtual void Resurrect(); virtual void PutActorInChairBedQuick(); virtual void PutActorOnMountQuick(); virtual void Update();
    virtual void UpdateNoAI(); virtual void UpdateMotionDrivenState(); virtual void UpdateCharacterControllerSimulationSettings(); virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe(); virtual void ShouldHandleEquipNow(); virtual void SetCrimeGoldValue(); virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue(); virtual void GetCrimeGoldValue(); virtual void GoToPrison(); virtual void ServePrisonTime();
    virtual void PayFine(); virtual void GetCurrentEyeLevel(); virtual void SetInDialoguewithPlayer(); virtual void GetCannibal();
    virtual void SetCannibal(); virtual void GetVampireFeed(); virtual void SetVampireFeed(); virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage(); virtual void GetEyeHeading(); virtual void GetEyeAngles(); virtual void GetEyeVector();
    virtual void SetRefraction(); virtual void GetAcrobatics(); virtual void Get3DUpdateFlag(); virtual void DropObject();
    virtual void PickUpObject(); virtual void AttachArrow(); virtual void DetachArrow(); virtual void ReloadWeapon();
    virtual void UseAmmo(); virtual void CalculateCachedOwnerIsInCombatantFaction(); virtual void GetCombatGroup(); virtual void SetCombatGroup();
    virtual void CheckValidTarget(); virtual void InitiateDialogue(); virtual void EndDialogue(); virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee(); virtual void InitiateGetUpPackage(); virtual void PutCreatedPackage(); virtual void UpdateAlpha();
    virtual void SetAlpha(); virtual void GetAlpha();
    virtual bool IsInCombat();

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    const char* GetDisplayFullName();        // the reference's name for console output

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool IsIgnoringCombat();               // whether the actor is only searching for its target
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsInCombat, condition function)
bool Cmd_IsInCombat_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    if (actor) {
        if (actor->IsInCombat() && (!apParam1 || !actor->IsIgnoringCombat()))
            afReturnValue = 1.0f;
        if (Script_m_bSystemOutput) {
            if (afReturnValue != 0.0f) {
                ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                log->PrintLine("%s is in combat", actor->GetDisplayFullName());
            } else {
                ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                log->PrintLine("%s is not in combat", actor->GetDisplayFullName());
            }
        }
    }
    return true;
}
}   // namespace ns_Script_IsInCombatConditionFunction

// @f4 0x1404cf480  shared/tesforms/gameplay/TESConditionFunctions.cpp:5537
namespace ns_Script_IsInInteriorConditionFunction {
// stand-in: TESObjectCELL (only the cell flags are used here)
class TESObjectCELL {
public:
    bool IsInterior() const { return (m_cellFlags & 1) != 0; }

    uint8_t pad00[0x40];
    uint8_t m_cellFlags;                // 40
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0xb8];
    TESObjectCELL* m_parentCell;        // b8
};

const char* TESFullName_GetFullName_TESForm(TESObjectREFR* ref);     // the name of a reference for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsInInterior, condition function)
bool Cmd_IsInInterior_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef && arData.m_actionRef->m_parentCell && arData.m_actionRef->m_parentCell->IsInterior())
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput) {
        if (afReturnValue != 0.0f) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("%s is in an Interior", TESFullName_GetFullName_TESForm(arData.m_actionRef));
        } else {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("%s is not an Interior", TESFullName_GetFullName_TESForm(arData.m_actionRef));
        }
    }
    return true;
}
}   // namespace ns_Script_IsInInteriorConditionFunction

// @f4 0x1404cf6f0  shared/tesforms/gameplay/TESConditionFunctions.cpp:5602
namespace ns_Script_IsActorVictimConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type, the base object and the display name are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    const char* GetBaseFullName();        // the reference's display name

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xe0 - 0x1b];
    TESForm* m_baseObject;              // e0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
};

extern __declspec(thread) TESForm* Script_pCrimeVictim;  // the victim of the crime being evaluated

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsActorAVictim, condition function)
bool Cmd_IsActorAVictim_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    afReturnValue = 0;
    if (actor) {
        if (actor->m_baseObject && actor->m_baseObject == Script_pCrimeVictim)
            afReturnValue = 1.0f;
        if (Script_m_bSystemOutput && afReturnValue != 0.0f) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("%s  crime victim ", actor->GetBaseFullName());
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("%s  is not a crime victim ", actor->GetBaseFullName());
        }
    }
    return true;
}
}   // namespace ns_Script_IsActorVictimConditionFunction

// @f4 0x1404d03d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:6248
namespace ns_Script_GetIsTurningConditionFunction {
// src: RTTI for the class names. These declarations describe the layout used by this condition.
enum FormType : uint8_t {
    kActorReference = 0x41,  // src: modding community
};

class TESFileArray;
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;

private:
    // Reference members outside the form header are unmodeled here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};


class MagicTarget {
public:
    virtual ~MagicTarget();

private:
    uint64_t : 64;
};

// src: reasoned name for the vector populated by the movement query.
struct TurnVelocity {
    float x;
    float y;
    float z;
};

class ActorState {
public:
    virtual ~ActorState();
    virtual void MovementSlot1();
    virtual void MovementSlot2();
    virtual void MovementSlot3();
    virtual void MovementSlot4();
    virtual void MovementSlot5();
    virtual void MovementSlot6();
    virtual void MovementSlot7();
    virtual void GetTurnVelocity(TurnVelocity& velocity) const;  // src: reasoned name
};

class Actor : public TESObjectREFR, public ActorValueOwner, public MagicTarget, public ActorState {
};

struct ConditionCheckParams {  // src: RTTI symbol names
    TESObjectREFR* reference;
};

extern const float fSmallAngleSpeedS_TESConditionFunctions;

// src: reasoned name from the signed turn velocity and the IsTurning script command.
bool EvaluateIsTurning(const ConditionCheckParams& arData, const void*, const void*, float& afReturnValue)
{
    memset(&afReturnValue, 0, sizeof(afReturnValue));
    TESObjectREFR* reference = arData.reference;
    if (reference != nullptr) {
        Actor* actor = reference->formType == kActorReference ? static_cast<Actor*>(reference) : nullptr;
        if (actor != nullptr) {
            TurnVelocity currentRotationSpeed;
            static_cast<Actor*>(reference)->GetTurnVelocity(currentRotationSpeed);
            if (std::abs(currentRotationSpeed.z) > fSmallAngleSpeedS_TESConditionFunctions) {
                if (currentRotationSpeed.z > 0.0f) {
                    afReturnValue = 2.0f;
                } else {
                    afReturnValue = 1.0f;
                }
            }
        }
    }
    return true;
}
}   // namespace ns_Script_GetIsTurningConditionFunction

// @f4 0x1404d0900  shared/tesforms/gameplay/TESConditionFunctions.cpp:6509
namespace ns_Script_GetActorCrimePlayerEnemyConditionFunction {
// stand-in: the crime enemy data an actor's extra data keeps
struct CrimeEnemyData {
    void* m_first;                      // 00
    void* m_second;                     // 08
};

// stand-in: ExtraDataList (the extra data of a reference)
class ExtraDataList {
public:
    CrimeEnemyData* GetPlayerCrimeList();    // the player crime enemy data
};

class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0x100 - 0x1b];
    ExtraDataList* m_extraList;         // 100
};

class Actor : public TESObjectREFR {};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetActorCrimePlayerEnemy, condition function)
bool Cmd_GetActorCrimePlayerEnemy_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            CrimeEnemyData* data = actor->m_extraList->GetPlayerCrimeList();
            if (data && (data->m_second || data->m_first))
                afReturnValue = 1.0f;
            if (Script_m_bSystemOutput) {
                ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                if (afReturnValue != 0.0f)
                    log->PrintLine("This actor is an enemy of player because of crime");
                else
                    log->PrintLine("This actor is not an enemy of player because of crime");
            }
        }
    }
    return true;
}
}   // namespace ns_Script_GetActorCrimePlayerEnemyConditionFunction

// @f4 0x1404d09a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:6649
namespace ns_Script_GetAggroRadiusViolatedConditionFunction {
class Actor;

// stand-in: TESPackage (only the package type is used here)
struct TESPackage {
    uint8_t pad00[0x24];
    uint8_t m_type;                     // 24
};

// stand-in: AIProcess
class AIProcess {
public:
    TESPackage* GetRunOncePackage();        // the package the actor runs now
};

// stand-in: TESObjectREFR (only the form type and the display name are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    const char* GetBaseFullName();        // the reference's display name

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetActorAggroRadiusViolated, condition function)
bool Cmd_GetActorAggroRadiusViolated_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef && arData.m_actionRef->AsActor()) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess && actor->m_currentProcess->GetRunOncePackage()
                && actor->m_currentProcess->GetRunOncePackage()->m_type == 0xe)
            afReturnValue = 1.0f;
        if (Script_m_bSystemOutput) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            if (afReturnValue > 0.0f)
                log->PrintLine("%s has his aggro radius violated ", arData.m_actionRef->GetBaseFullName());
            else
                log->PrintLine("%s does not have his aggro radius violated ", arData.m_actionRef->GetBaseFullName());
        }
    }
    return true;
}
}   // namespace ns_Script_GetAggroRadiusViolatedConditionFunction

// @f4 0x1404d0a90  shared/tesforms/gameplay/TESConditionFunctions.cpp:6677
namespace ns_Script_IsCarryableConditionFunction {
// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    const char* GetBaseFullName();        // the display name

    uint8_t pad00[0xe0];
    TESForm* m_baseForm;                // e0
};

bool TESContainer_ContainerCanHoldType(uint8_t formType);   // whether objects of a form type can be carried

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsCarryable, condition function)
bool Cmd_IsCarryable_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        if (TESContainer_ContainerCanHoldType(arData.m_actionRef->m_baseForm->m_formType))
            afReturnValue = 1.0f;
        if (Script_m_bSystemOutput) {
            if (afReturnValue > 0.0f) {
                ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                log->PrintLine("%s is carryable", arData.m_actionRef->GetBaseFullName());
            } else {
                ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                log->PrintLine("%s is not carryable ", arData.m_actionRef->GetBaseFullName());
            }
        }
    }
    return true;
}
}   // namespace ns_Script_IsCarryableConditionFunction

// @f4 0x1404d3210  shared/tesforms/gameplay/TESConditionFunctions.cpp:8893
namespace ns_Script_GetSceneActiveConditionFunction {

// stand-in: TESForm
class TESForm {
public:
    virtual void vf000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vf028(); virtual void vf030(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void vf190(); virtual void vf198();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: BGSScene
class BGSScene : public TESForm {
public:
    uint8_t pad20[0x28 - 0x20];
    uint32_t m_flags;                   // 28 (bit 0: playing)
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);    // looks a form up by its ID



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsScenePlaying, condition function)
bool Cmd_IsScenePlaying_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    TESForm* form = TESForm_GetFormByNumericID((uint32_t)(uintptr_t)apParam1);
    BGSScene* scene = (form && form->m_formType == 0x7e) ? (BGSScene*)form : 0;
    afReturnValue = 0;
    if (scene) {
        if (scene->m_flags & 1)
            afReturnValue = 1.0f;
        if (Script_m_bSystemOutput && afReturnValue != 0.0f) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s  is playing  ", scene->GetFormEditorID());
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s  is not playing ", scene->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace ns_Script_GetSceneActiveConditionFunction

// @f4 0x1404d32e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:8921
namespace ns_Script_GetSceneActionCompletedConditionFunction {

// stand-in: TESForm
class TESForm {
public:
    virtual void vf000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vf028(); virtual void vf030(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void vf190(); virtual void vf198();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};


TESForm* TESForm_GetFormByNumericID(uint32_t formID);    // looks a form up by its ID



extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsSceneActionComplete, condition function)
bool Cmd_IsSceneActionComplete_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    const uint32_t actionID = (uint32_t)(uintptr_t)apParam2;
    TESForm* form = TESForm_GetFormByNumericID((uint32_t)(uintptr_t)apParam1);
    BGSScene* scene = (form && form->m_formType == 0x7e) ? (BGSScene*)form : 0;
    afReturnValue = 0;
    if (scene) {
        if (scene->GetSceneActionComplete(actionID))
            afReturnValue = 1.0f;
        if (Script_m_bSystemOutput && afReturnValue != 0.0f) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("Action %08x in scene %s is complete.", actionID, scene->GetFormEditorID());
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("Action %08x in scene %s is not complete.", actionID, scene->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace ns_Script_GetSceneActionCompletedConditionFunction

// @f4 0x1404d3fd0  shared/tesforms/gameplay/TESConditionFunctions.cpp:9436
namespace ns_Script_GetIsFlyingConditionFunction {

struct ConditionCheckParams
{
    Form* pActionRef;
};

struct Actor : Form
{
    uint32_t MovementFlags() const
    {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x130);
    }
};
struct ConditionLog;

extern __declspec(thread) bool Script_m_bSystemOutput;
extern ConditionLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
const char* TESObjectREFR_GetBaseFullName(Actor* actor);
void ConsoleLog_PrintLine(ConditionLog* log, const char* format, ...);

bool Script_GetIsFlyingConditionFunction(ConditionCheckParams& arData, const void* apParam1,
                   const void* apParam2, void* afReturnValue)
{
    const float grounded = 0.0f;
    memcpy(afReturnValue, &grounded, sizeof(grounded));
    Form* form = arData.pActionRef;
    if (form)
    {
        Actor* actor = form->formType == 0x41 ? static_cast<Actor*>(form) : 0;
        if (actor)
        {
            const uint32_t flightState = (actor->MovementFlags() >> 14) & 7;
            if (flightState != 0 && flightState != 5)
            {
                const float flying = 1.0f;
                memcpy(afReturnValue, &flying, sizeof(flying));
            }
            if (Script_m_bSystemOutput)
            {
                ConditionLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                if (grounded != *static_cast<const float*>(afReturnValue))
                    ConsoleLog_PrintLine(log, "%s is flying", TESObjectREFR_GetBaseFullName(actor));
                else
                    ConsoleLog_PrintLine(log, "%s is not flying", TESObjectREFR_GetBaseFullName(actor));
            }
        }
    }
    return true;
}
}   // namespace ns_Script_GetIsFlyingConditionFunction

// @f4 0x1404d41c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:9512
namespace ns_Script_GetIsInjuredConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool GetInjured();               // whether the actor is injured
    const char* TESObjectREFR_GetBaseFullName();        // the display name
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsInjured, condition function)
bool Cmd_GetIsInjured_Eval(ConditionCheckParams& arData, void* param1, void* param2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            if (actor->GetInjured())
                afReturnValue = 1.0f;
            if (Script_m_bSystemOutput) {
                if (afReturnValue != 0.0f) {
                    ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                    log->ConsoleLog_PrintLine("%s is injured", actor->TESObjectREFR_GetBaseFullName());
                } else {
                    ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                    log->ConsoleLog_PrintLine("%s is not injured", actor->TESObjectREFR_GetBaseFullName());
                }
            }
        }
    }
    return true;
}
}   // namespace ns_Script_GetIsInjuredConditionFunction

// @f4 0x1404d4270  shared/tesforms/gameplay/TESConditionFunctions.cpp:9545
namespace ns_Script_GetIsCrashLandRequestConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    int32_t GetFlightLandingRequestType();            // the flying land request state (1: hasty, 2: crash)
    const char* TESObjectREFR_GetBaseFullName();        // the display name
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsCrashLandRequest, condition function)
bool Cmd_GetIsCrashLandRequest_Eval(ConditionCheckParams& arData, void* param1, void* param2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            if (actor->GetFlightLandingRequestType() == 2)
                afReturnValue = 1.0f;
            if (Script_m_bSystemOutput) {
                if (afReturnValue != 0.0f) {
                    ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                    log->ConsoleLog_PrintLine("%s is acting on a crash land request", actor->TESObjectREFR_GetBaseFullName());
                } else {
                    ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                    log->ConsoleLog_PrintLine("%s is not acting on a crash land request", actor->TESObjectREFR_GetBaseFullName());
                }
            }
        }
    }
    return true;
}
}   // namespace ns_Script_GetIsCrashLandRequestConditionFunction

// @f4 0x1404d4320  shared/tesforms/gameplay/TESConditionFunctions.cpp:9579
namespace ns_Script_GetIsHastyLandRequestConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    int32_t GetFlightLandingRequestType();            // the flying land request state (1: hasty, 2: crash)
    const char* TESObjectREFR_GetBaseFullName();        // the display name
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsHastyLandRequest, condition function)
bool Cmd_GetIsHastyLandRequest_Eval(ConditionCheckParams& arData, void* param1, void* param2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            if (actor->GetFlightLandingRequestType() == 1)
                afReturnValue = 1.0f;
            if (Script_m_bSystemOutput) {
                if (afReturnValue != 0.0f) {
                    ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                    log->ConsoleLog_PrintLine("%s is acting on a hasty land request", actor->TESObjectREFR_GetBaseFullName());
                } else {
                    ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                    log->ConsoleLog_PrintLine("%s is not acting on a hasty land request", actor->TESObjectREFR_GetBaseFullName());
                }
            }
        }
    }
    return true;
}
}   // namespace ns_Script_GetIsHastyLandRequestConditionFunction

// @f4 0x1404d43d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:9641
namespace ns_Script_HasAssociationTypeIdConditionFunction {
class Actor;
class BGSAssociationType;

// stand-in: BGSRelationship (only the association type is used here)
class BGSRelationship {
public:
    static BGSRelationship* BGSRelationship_GetRelationship(TESForm* npc1, TESForm* npc2);   // the relationship between two NPCs

    uint8_t pad00[0x30];
    BGSAssociationType* m_associationType;  // 30
};

// stand-in: TESObjectREFR (only the form type and the base object are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1B[0xe0 - 0x1b];
    TESForm* m_baseObject;              // e0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    const char* TESObjectREFR_GetBaseFullName();        // the display name
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasAssociationType, condition function)
bool Cmd_HasAssociationType_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (!arData.m_actionRef)
        return true;
    Actor* actor = arData.m_actionRef->AsActor();
    Actor* other = (Actor*)apParam1;
    BGSAssociationType* type = (BGSAssociationType*)apParam2;
    if (!actor || !other || !type)
        return true;
    BGSRelationship* relationship = BGSRelationship::BGSRelationship_GetRelationship(actor->m_baseObject, other->m_baseObject);
    if (relationship && type == relationship->m_associationType)
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput) {
        if (afReturnValue) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s has the assocation to %s", actor->TESObjectREFR_GetBaseFullName(), other->TESObjectREFR_GetBaseFullName());
        } else {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s does not have the assocation to %s", actor->TESObjectREFR_GetBaseFullName(), other->TESObjectREFR_GetBaseFullName());
        }
    }
    return true;
}
}   // namespace ns_Script_HasAssociationTypeIdConditionFunction

// @f4 0x1404d44d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:9680
namespace ns_Script_HasFamilyRelationshipConditionFunction {
class Actor;

// stand-in: BGSRelationship (only the association type is used here)
class BGSRelationship {
public:
    static BGSRelationship* BGSRelationship_GetRelationship(TESForm* npc1, TESForm* npc2);   // the relationship between two NPCs

    bool GetFamilyRelationship();               // whether the relationship is a family one
};

// stand-in: TESObjectREFR (only the form type and the base object are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1B[0xe0 - 0x1b];
    TESForm* m_baseObject;              // e0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    const char* TESObjectREFR_GetBaseFullName();        // the display name
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasFamilyRelationship, condition function)
bool Cmd_HasFamilyRelationship_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (!arData.m_actionRef)
        return true;
    Actor* actor = arData.m_actionRef->AsActor();
    Actor* other = (Actor*)apParam1;
    if (!actor || !other)
        return true;
    BGSRelationship* relationship = BGSRelationship::BGSRelationship_GetRelationship(actor->m_baseObject, other->m_baseObject);
    if (relationship && relationship->GetFamilyRelationship())
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput) {
        if (afReturnValue) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s is a family member of %s", actor->TESObjectREFR_GetBaseFullName(), other->TESObjectREFR_GetBaseFullName());
        } else {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s is not a family member of %s", actor->TESObjectREFR_GetBaseFullName(), other->TESObjectREFR_GetBaseFullName());
        }
    }
    return true;
}
}   // namespace ns_Script_HasFamilyRelationshipConditionFunction

// @f4 0x1404d45d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:9718
namespace ns_Script_HasParentRelationshipConditionFunction {
struct RelationshipParticipant;
struct DiagnosticOutput;

struct RelationshipForm {
    uint8_t field_00[0x1a];
    uint8_t formType;
    uint8_t field_1b[0xe0 - 0x1b];
    RelationshipParticipant* participant;
};

struct Relationship {
    uint8_t field_00[0x20];
    RelationshipParticipant* parent;
};

struct ConditionContext {
    RelationshipForm* subject;
};

extern Relationship* BGSRelationship_GetRelationship(RelationshipParticipant*, RelationshipParticipant*);
extern const char* TESObjectREFR_GetBaseFullName(RelationshipForm*);
extern void ConsoleLog_PrintLine(DiagnosticOutput*, const char*, ...);
extern DiagnosticOutput* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

inline RelationshipForm* AsParticipantForm(RelationshipForm* form)
{
    return form->formType == 0x41 ? form : 0;
}

bool Script_HasParentRelationshipConditionFunction(ConditionContext* arData, RelationshipForm* apParam1, void*, float* afReturnValue)
{
    *afReturnValue = 0.0f;

    if (!arData->subject)
        return true;

    RelationshipForm* first = AsParticipantForm(arData->subject);
    if (first && apParam1) {
        RelationshipParticipant* participant = first->participant;
        Relationship* relationship = BGSRelationship_GetRelationship(participant, apParam1->participant);
        if (relationship && relationship->parent == participant)
            *afReturnValue = 1.0f;

        if (Script_m_bSystemOutput) {
            if (*afReturnValue != 0.0f) {
                DiagnosticOutput* output = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                ConsoleLog_PrintLine(output, "%s is the parent  of %s", TESObjectREFR_GetBaseFullName(first), TESObjectREFR_GetBaseFullName(apParam1));
            } else if (relationship) {
                DiagnosticOutput* output = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                ConsoleLog_PrintLine(output, "%s is the child of %s", TESObjectREFR_GetBaseFullName(first), TESObjectREFR_GetBaseFullName(apParam1));
            } else {
                DiagnosticOutput* output = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                ConsoleLog_PrintLine(output, "%s has no relationship to %s", TESObjectREFR_GetBaseFullName(first), TESObjectREFR_GetBaseFullName(apParam1));
            }
        }
    }
    return true;
}
}   // namespace ns_Script_HasParentRelationshipConditionFunction

// @f4 0x1404d4ea0  shared/tesforms/gameplay/TESConditionFunctions.cpp:10074
namespace ns_Script_GetPlayerRadioFrequencyConditionFunction {
// stand-in: what a condition function is evaluated on

// stand-in: the player's radio state
struct PlayerRadio {
    uint8_t pad00[0x1ac];
    float m_frequency;                  // 1ac
};

extern PlayerRadio* BSTSingletonSDMBase_pinstanceS_PipboyManager;      // the player's radio
float RadioManager_QCurrentPlayerFreq();                  // the frequency of the radio station that is playing


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetPlayerRadioFrequency, condition function)
bool Cmd_GetPlayerRadioFrequency_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = BSTSingletonSDMBase_pinstanceS_PipboyManager->m_frequency;
    if (afReturnValue == 3.402823466e+38f)
        afReturnValue = RadioManager_QCurrentPlayerFreq();
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetPlayerRadioFrequency >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_GetPlayerRadioFrequencyConditionFunction

// @f4 0x1404d52d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:10271
namespace ns_Script_GetPathingTargetSpeedConditionFunction {
// src: PC_PDB_2019 0x1404d52d0

class Actor;

class AIProcess {
public:
    const NiPoint3& AIProcess_QPathingDesiredMovementSpeed();
};

class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;
};

class Actor : public TESObjectREFR {
public:
    int32_t Actor_GetProcessLevel();

    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;
};

struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;
};

class ConsoleLog {
public:
    void PrintLine(const char* format, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const char str_GetPathingTargetSpeed_0_2f[];
extern const char str_GetPathingTargetSpeed_actor_is_not_in_Hi[];
extern const char str_GetPathingTargetSpeed_Reference_is_not_a[];
extern const char str_GetPathingTargetSpeed_No_reference_passe[];

struct TlsFlagBlock {
    uint8_t logFlag;
};
extern __declspec(thread) TlsFlagBlock Script_m_bSystemOutput;

class Script {
public:
    static bool GetPathingTargetSpeedConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

bool Script::GetPathingTargetSpeedConditionFunction(ConditionCheckParams& arData, void*, void*, float& afReturnValue)
{
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            AIProcess* process = actor->m_currentProcess;
            if (actor->Actor_GetProcessLevel() == 0) {
                const NiPoint3& nv = process->AIProcess_QPathingDesiredMovementSpeed();
                afReturnValue = sqrtf(nv.x*nv.x + nv.y*nv.y + nv.z*nv.z);
                if (Script_m_bSystemOutput.logFlag)
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_GetPathingTargetSpeed_0_2f, afReturnValue);
            } else {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_GetPathingTargetSpeed_actor_is_not_in_Hi);
            }
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_GetPathingTargetSpeed_Reference_is_not_a);
        }
    } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine(str_GetPathingTargetSpeed_No_reference_passe);
    }
    return true;
}
}   // namespace ns_Script_GetPathingTargetSpeedConditionFunction

// @f4 0x1404d53e0  shared/tesforms/gameplay/TESConditionFunctions.cpp:10318
namespace ns_Script_GetPathingTargetSpeedAngleConditionFunction {
// src: strings in the executable ("GetPathingTargetSpeedAngle: ...")

struct PathPoint2
{
	float x;
	float y;
};

struct PathPoint3
{
	float x;
	float y;
	float z;
};

struct PathingForm
{
	char unk000[0x1A];
	uint8_t formType;
	char unk01B[0x300 - 0x1B];
	void* middleProcess;
};

extern __declspec(thread) bool Script_m_bSystemOutput;
extern void* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern const float RAD_TO_DEG_TESConditionFunctions;

void ConsoleLog_PrintLine(void* log, const char* format, ...);
int Actor_GetProcessLevel(PathingForm* actor);
const PathPoint2* AIProcess_QPathingCurrentMovementSpeed(void* process);
const PathPoint3* AIProcess_QPathingDesiredMovementSpeed(void* process);
float NiPoint3_GetZAngleFromVector(const PathPoint2* point);

extern const float real_bf800000;
extern const float real_3f800000;
extern const float real_40490fdb;
extern const char str_GetPathingTargetSpeedAngle_No_reference[];
extern const char str_GetPathingTargetSpeedAngle_Reference_is[];
extern const char str_GetPathingTargetSpeedAngle_actor_is_not[];
extern const char str_GetPathingTargetSpeedAngle_Wrong_axis_va[];
extern const char str_GetPathingTargetSpeedAngle_c_0_2f[];
extern const float real_43b40000;

static float SafeAcos(float value)
{
	if (value > real_bf800000)
	{
		if (value < real_3f800000)
			return acosf(value);
		return 0.0f;
	}
	return real_40490fdb;
}
bool Script_GetPathingTargetSpeedAngleConditionFunction(PathingForm** arData, size_t apParam1, void* apParam2, float* afReturnValue)
{
	PathingForm* form = *arData;
	if (form)
	{
		PathingForm* actor = form->formType == 0x41 ? form : 0;
		if (actor)
		{
		if (Actor_GetProcessLevel(actor) == 0)
		{
		void* process = actor->middleProcess;
		float value;
		switch ((int)apParam1)
		{
		case 'X':
			{
				const PathPoint3* v = AIProcess_QPathingDesiredMovementSpeed(process);
				float z = v->z;
				float flat = v->x * v->x + v->y * v->y;
				float angle = SafeAcos(sqrtf(flat) / sqrtf(z * z + flat));
				if (z > 0.0f)
					angle = -angle;
				value = RAD_TO_DEG_TESConditionFunctions * angle;
			}
			break;
		case 'Z':
			{
				const PathPoint2* v = AIProcess_QPathingCurrentMovementSpeed(process);
				if (v->x == 0.0f && v->y == 0.0f)
				{
					value = 0.0f;
					goto store;
				}
				value = NiPoint3_GetZAngleFromVector(AIProcess_QPathingCurrentMovementSpeed(process)) * RAD_TO_DEG_TESConditionFunctions;
			}
			break;
		default:
			ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_GetPathingTargetSpeedAngle_Wrong_axis_va);
		case 'Y':
			value = 0.0f;
			goto store;
		}
		if (value > real_43b40000)
			value = fmodf(value, real_43b40000);
		else if (value < 0.0f)
			value = fmodf(value, real_43b40000) + real_43b40000;
	store:
		*afReturnValue = value;
		if (Script_m_bSystemOutput)
			ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_GetPathingTargetSpeedAngle_c_0_2f, (int)apParam1, (double)value);
		return true;
		}
		ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_GetPathingTargetSpeedAngle_actor_is_not);
		return true;
		}
		ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_GetPathingTargetSpeedAngle_Reference_is);
		return true;
	}
	ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, str_GetPathingTargetSpeedAngle_No_reference);
	return true;
}
}   // namespace ns_Script_GetPathingTargetSpeedAngleConditionFunction

// @f4 0x1404d5600  shared/tesforms/gameplay/TESConditionFunctions.cpp:10397
namespace ns_Script_GetPathingCurrentSpeedConditionFunction {
struct ConsoleLog;

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);

extern __declspec(thread) bool Script_m_bSystemOutput; // set while console functions should echo their results

struct Point
{
    float x, y, z;
};

struct LocalProcess
{
    const Point* AIProcess_QPathingCurrentMovementSpeed(); // the pathing velocity
};

struct LocalReference
{
    uint32_t Actor_GetProcessLevel(); // nonzero when the actor is not in high process

    uint8_t            unk00[0x1A];
    uint8_t            formType; // 0x1A
    uint8_t            unk1B[0x2E5];
    LocalProcess* process;  // 0x300
};

struct ConditionCheckParams
{
    LocalReference* pActionRef; // 0x00
};

// Console function GetPathingCurrentSpeed: the length of the actor's pathing velocity.
bool Script_GetPathingCurrentSpeedConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float* afReturnValue)
{
    LocalReference* reference = arData.pActionRef;
    if (reference)
    {
        LocalReference* actor = reference->formType == 0x41 ? reference : NULL;
        if (actor)
        {
            if (!actor->Actor_GetProcessLevel())
            {
                const Point* velocity = actor->process->AIProcess_QPathingCurrentMovementSpeed();
                *afReturnValue = sqrtf(velocity->x * velocity->x + velocity->y * velocity->y + velocity->z * velocity->z);
                if (Script_m_bSystemOutput)
                {
                    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetPathingCurrentSpeed >> %0.2f", *afReturnValue);
                }
            }
            else
            {
                ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetPathingCurrentSpeed: actor is not in High Process");
            }
        }
        else
        {
            ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetPathingCurrentSpeed: Reference is not an actor");
        }
    }
    else
    {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog, "GetPathingCurrentSpeed: No reference passed in");
    }
    return true;
}
}   // namespace ns_Script_GetPathingCurrentSpeedConditionFunction

// @f4 0x1404d5700  shared/tesforms/gameplay/TESConditionFunctions.cpp:10444
namespace ns_Script_GetPathingCurrentSpeedAngleConditionFunction {
struct Velocity {
  float x, y, z;
  float NiPoint3_GetZAngleFromVector() const;
};
struct Actor {
  char formHeader[0x1a];
  unsigned char formType;
  char referenceData[0x2e5];
  AIProcess *currentProcess;
  bool isActor() const { return formType == 0x41; }
  Actor *asActor() { return isActor() ? this : 0; }
};
struct ConditionContext {
  Actor *reference;
};
struct Console;
extern Console *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern const float RAD_TO_DEG_TESConditionFunctions;
extern void ConsoleLog_PrintLine(Console *, const char *, ...);
extern int Actor_GetProcessLevel(Actor *);
extern const Velocity &AIProcess_QPathingCurrentMovementSpeed(AIProcess *);
// src: console command name and axis diagnostics
bool GetPathingCurrentSpeedAngle_Condition(ConditionContext *arData,
                                           uintptr_t apParam1, void *,
                                           float &afReturnValue) {
  if (arData->reference) {
    Actor *actor = arData->reference->asActor();
    if (actor) {
      if (Actor_GetProcessLevel(actor) == 0) {
        AIProcess *process = actor->currentProcess;
        float degrees = 0.0f;
        switch (static_cast<int>(apParam1)) {
        case 'X': {
          const Velocity &v = AIProcess_QPathingCurrentMovementSpeed(process);
          float horizontal = v.x * v.x + v.y * v.y;
          float cosine = sqrtf(horizontal) / sqrtf(horizontal + v.z * v.z);
          float angle = cosine > -1.0f ? (cosine < 1.0f ? acosf(cosine) : 0.0f)
                                       : 3.14159265f;
          if (v.z > 0.0f)
            angle = -angle;
          degrees = RAD_TO_DEG_TESConditionFunctions * angle;
          break;
        }
        case 'Y':
          degrees = 0.0f;
          break;
        case 'Z': {
          const Velocity &velocity = AIProcess_QPathingCurrentMovementSpeed(process);
          if (velocity.x != 0.0f || velocity.y != 0.0f)
            degrees = AIProcess_QPathingCurrentMovementSpeed(process).NiPoint3_GetZAngleFromVector() * RAD_TO_DEG_TESConditionFunctions;
          break;
        }
        default:
          ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog,
                        "GetPathingCurrentSpeedAngle: Wrong axis value");
          degrees = 0.0f;
          break;
        }
        if (degrees > 360.0f)
          degrees = fmodf(degrees, 360.0f);
        else if (degrees < 0.0f)
          degrees = fmodf(degrees, 360.0f) + 360.0f;
        afReturnValue = degrees;
        if (Script_m_bSystemOutput)
          ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog,
                        "GetPathingCurrentSpeedAngle: %c >> %0.2f",
                        static_cast<int>(apParam1), degrees);
      } else
        ConsoleLog_PrintLine(
            BSTSingletonSDMBase_pinstanceS_ConsoleLog,
            "GetPathingCurrentSpeedAngle: actor is not in High Process");
    } else
      ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog,
                    "GetPathingCurrentSpeedAngle: Reference is not an actor");
  } else
    ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_ConsoleLog,
                  "GetPathingCurrentSpeedAngle: No reference passed in");
  return true;
}
}   // namespace ns_Script_GetPathingCurrentSpeedAngleConditionFunction

// @f4 0x1404d5d90  shared/tesforms/gameplay/TESConditionFunctions.cpp:10694
namespace ns_Script_GetLastBumpDirectionConditionFunction {
class Actor;


// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;        // 300
};

extern float RAD_TO_DEG_TESConditionFunctions;                         // degrees per radian (180 / pi)

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLastBumpDirection, condition function)
bool Cmd_GetLastBumpDirection_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            if (actor->m_currentProcess) {
                float direction = actor->m_currentProcess->GetLastBumpDirection() * RAD_TO_DEG_TESConditionFunctions;
                if (direction > 360.0f)
                    direction = fmodf(direction, 360.0f);
                else if (direction < 0)
                    direction = fmodf(direction, 360.0f) + 360.0f;
                afReturnValue = direction;
                if (Script_m_bSystemOutput)
                    BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetLastBumpDirection >> %0.2f", direction);
            } else {
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetLastBumpDirection: actor does not have a process");
            }
        } else {
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetLastBumpDirection: Reference is not an actor");
        }
    } else {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->ConsoleLog_PrintLine("GetLastBumpDirection: No reference passed in");
    }
    return true;
}
}   // namespace ns_Script_GetLastBumpDirectionConditionFunction

// @f4 0x1404d6180  shared/tesforms/gameplay/TESConditionFunctions.cpp:10877
namespace ns_Script_GetBribeSuccessConditionFunction {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct Actor : Form {};
struct VATSLogger;

extern VATSLogger* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern __declspec(thread) bool Script_m_bSystemOutput;

bool Actor_CalculateBribeSuccess(Actor* actor);
const char* TESFullName_GetFullName_TESForm(const Actor* actor);
void ConsoleLog_PrintLine(VATSLogger* logger, const char* format, ...);

bool Script_GetBribeSuccessConditionFunction(Form* const* arData, const void*, const void*, float* afReturnValue)
{
    const uint32_t zero = 0;
    memcpy(afReturnValue, &zero, sizeof(zero));

    Form* form = *arData;
    if (form)
    {
        Actor* actor = form->type == 0x41 ? static_cast<Actor*>(form) : nullptr;
        if (actor && Actor_CalculateBribeSuccess(actor))
        {
            *afReturnValue = 1.0f;
        }

        if (Script_m_bSystemOutput)
        {
            const char* outcome = *afReturnValue != 0.0f ? "Success" : "Fail";
            VATSLogger* logger = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            ConsoleLog_PrintLine(logger, "%s player bribe try: %s", TESFullName_GetFullName_TESForm(actor), outcome);
        }
    }
    return true;
}
}   // namespace ns_Script_GetBribeSuccessConditionFunction

// @f4 0x1404d6240  shared/tesforms/gameplay/TESConditionFunctions.cpp:10902
namespace ns_Script_GetIntimidateSuccessConditionFunction {

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


const char* TESFullName_GetFullName_TESForm(TESForm* form);           // the name of a form for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIntimidateSuccess, condition function)
bool Cmd_GetIntimidateSuccess_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->CalculateIntimidateSuccess())
            afReturnValue = 1.0f;
        if (Script_m_bSystemOutput) {
            const char* state = afReturnValue != 0.0f ? "Success" : "Fail";
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s player intimidate try: %s", TESFullName_GetFullName_TESForm(actor), state);
        }
    }
    return true;
}
}   // namespace ns_Script_GetIntimidateSuccessConditionFunction

// @f4 0x1404d6300  shared/tesforms/gameplay/TESConditionFunctions.cpp:10927
namespace ns_Script_GetArrestedStateConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

const char* TESFullName_GetFullName_TESForm(TESForm* form);           // the name of a form for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetArrestedState, condition function)
bool Cmd_GetArrestedState_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess && actor->m_currentProcess->GetArrested())
            afReturnValue = 1.0f;
        if (Script_m_bSystemOutput) {
            const char* state = afReturnValue != 0.0f ? "True" : "False";
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s arrested state: %s", TESFullName_GetFullName_TESForm((TESForm*)actor), state);
        }
    }
    return true;
}
}   // namespace ns_Script_GetArrestedStateConditionFunction

// @f4 0x1404d63c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:10952
namespace ns_Script_GetArrestingActorConditionFunction {

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};


const char* TESFullName_GetFullName_TESForm(TESForm* form);           // the name of a form for console output

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetArrestingActor, condition function)
bool Cmd_GetArrestingActor_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->IsArrestingActor())
            afReturnValue = 1.0f;
        if (Script_m_bSystemOutput) {
            const char* state = afReturnValue != 0.0f ? "True" : "False";
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->ConsoleLog_PrintLine("%s arresting an actor: %s", TESFullName_GetFullName_TESForm(actor), state);
        }
    }
    return true;
}
}   // namespace ns_Script_GetArrestingActorConditionFunction

// @f4 0x1404d6b80  shared/tesforms/gameplay/TESConditionFunctions.cpp:11390
namespace ns_Script_EPIsDamageTypeConditionFunction {
// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESForm* AsDamageType() { return m_formType == 0xc ? this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: what a perk entry point condition is evaluated on
struct ConditionCheckParams {
    uint8_t pad00[0x38];
    TESForm* m_damageTypes[5];          // 38
};


// src: string in the executable (console command table: EPIsDamageType, condition function)
bool Cmd_EPIsDamageType_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (apParam1) {
        int32_t searching = 1;
        for (uint32_t i = 0; i < 5 && searching == 1; ++i) {
            TESForm* form = arData.m_damageTypes[i];
            if (form) {
                if (form->m_formType == 0xc && apParam1 == form)
                    afReturnValue = 1.0f;
                searching = afReturnValue == 0.0f;
            }
        }
    }
    return true;
}
}   // namespace ns_Script_EPIsDamageTypeConditionFunction

// @f4 0x1404d7140  shared/tesforms/gameplay/TESConditionFunctions.cpp:11672
namespace ns_Script_PlayerKnowsConditionFunction {



// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: PlayerKnows, condition function)
bool Cmd_PlayerKnows_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    TESForm* form = (TESForm*)apParam1;
    afReturnValue = 0;
    if (form) {
        afReturnValue = (float)form->GetKnown();
        if (Script_m_bSystemOutput) {
            const char* knows = afReturnValue != 0.0f ? "Knows" : "Doesn't Know";
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("Player %s %s", knows, form->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace ns_Script_PlayerKnowsConditionFunction

// @f4 0x1404d7200  shared/tesforms/gameplay/TESConditionFunctions.cpp:11728
namespace ns_Script_IsScenePackageRunningConditionFunction {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x43c - 0x1b];
    uint8_t m_scenePackageFlags;        // 43c (bit 0: running a scene package)
};

const char* TESObjectREFR_GetBaseFullName(TESObjectREFR* ref);      // the display name of a reference

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsScenePackageRunning, condition function)
bool Cmd_IsScenePackageRunning_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    afReturnValue = (actor && (actor->m_scenePackageFlags & 1)) ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput && actor) {
        if (afReturnValue != 0.0f) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("%s is running scene package.", TESObjectREFR_GetBaseFullName(actor));
        } else {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("%s is not running scene package.", TESObjectREFR_GetBaseFullName(actor));
        }
    }
    return true;
}
}   // namespace ns_Script_IsScenePackageRunningConditionFunction

// @f4 0x1404d72b0  shared/tesforms/gameplay/TESConditionFunctions.cpp:11786
namespace ns_Script_IsCloserToAThanBConditionFunction {
// stand-in: TESObjectREFR (only the distance query is used here)
class TESObjectREFR {
public:
    float GetDistanceSqFromReference(TESObjectREFR* other, bool arg2, bool arg3, bool arg4);  // the distance to another reference
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsCloserToAThanB, condition function)
bool Cmd_IsCloserToAThanB_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    TESObjectREFR* a = (TESObjectREFR*)apParam1;
    TESObjectREFR* b = (TESObjectREFR*)apParam2;
    afReturnValue = 0;
    if (arData.m_actionRef && a && b) {
        const float distanceA = a->GetDistanceSqFromReference(arData.m_actionRef, false, false, true);
        const float distanceB = b->GetDistanceSqFromReference(arData.m_actionRef, false, false, true);
        afReturnValue = distanceA < distanceB ? 1.0f : 0.0f;
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsCloserToAThanBFunction >> %0.2f", afReturnValue);
    return true;
}
}   // namespace ns_Script_IsCloserToAThanBConditionFunction

// @f4 0x1404d75c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:11938
namespace ns_Script_HasBoundWeaponEquippedConditionFunction {
class Actor;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESObjectWEAP (only the weapon flags are used here)
class TESObjectWEAP : public TESForm {
public:
    bool IsBoundWeapon() const { return (m_weaponFlags >> 13) & 1; }

    uint8_t pad20[0x2a8 - 0x20];
    uint32_t m_weaponFlags;             // 2a8 (bit 13: bound weapon)
};

// stand-in: TBO_InstanceData (reference counted)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long m_refCount;           // 08
};

// stand-in: BSTSmartPointer<TBO_InstanceData>
struct InstanceDataPointer {
    ~InstanceDataPointer()
    {
        TBO_InstanceData* ptr = m_ptr;
        if (ptr && _InterlockedDecrement(&ptr->m_refCount) == 0)
            delete ptr;
    }

    TBO_InstanceData* m_ptr;
};

// stand-in: BGSObjectInstance (an object and its instance data)
struct BGSObjectInstance {
    TESForm* m_object;                  // 00
    InstanceDataPointer m_instanceData; // 08
};

// stand-in: AIProcess (only the equipped item query is used here)
class AIProcess {
public:
    BGSObjectInstance GetEquippedItem(BGSEquipSlot* slot);  // the item equipped in a slot
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    BGSEquipSlot* GetMagicEquipSlot(uint32_t hand);     // the equip slot of a hand

    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasBoundWeaponEquipped, condition function)
bool Cmd_HasBoundWeaponEquipped_Eval(ConditionCheckParams& arData, void* apParam1, void* param2, float& arReturnValue)
{
    const uint32_t hand = (uint32_t)(uintptr_t)apParam1;
    arReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess) {
            TESForm* item = actor->m_currentProcess->GetEquippedItem(actor->GetMagicEquipSlot(hand)).m_object;
            if (item && item->m_formType == 0x2b && ((TESObjectWEAP*)item)->IsBoundWeapon())
                arReturnValue = 1.0f;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Bound weapon %sequipped in %s hand.", arReturnValue == 0 ? "not " : "",
            hand == 0 ? "left" : "right");
    return true;
}
}   // namespace ns_Script_HasBoundWeaponEquippedConditionFunction

// @f4 0x1404d76d0  shared/tesforms/gameplay/TESConditionFunctions.cpp:11969
namespace ns_Script_HasScopeWeaponEquippedConditionFunction {
// stand-in: TESObjectWEAP::InstanceData (the weapon data an instance can override)
class WeaponInstanceData {
public:
    virtual ~WeaponInstanceData();

    bool HasScope() const { return (m_flags >> 21) & 1; }

    volatile long m_refCount;           // 08
    uint8_t pad0c[0x110 - 0x0c];
    uint32_t m_flags;                   // 110
};

// stand-in: TESObjectWEAP
class TESObjectWEAP {
public:
    uint8_t pad00[0x198];
    WeaponInstanceData m_weaponData;    // 198
};

// stand-in: BGSObjectInstance (an object with its instance data)
struct BGSObjectInstance {
    TESObjectWEAP* m_object;            // 00
    WeaponInstanceData* m_instanceData; // 08
};

extern uint32_t BGSEquipIndex_DEFAULT;          // the equip slot of the right hand weapon

class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    BGSObjectInstance GetCurrentWeapon(uint32_t slot);     // the weapon equipped in a slot
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasScopeWeaponEquipped, condition function)
bool Cmd_HasScopeWeaponEquipped_Eval(ConditionCheckParams& arData, void* apParam1, void* param2, float& arReturnValue)
{
    arReturnValue = 0;
    if (arData.m_actionRef) {
        Actor* actor = arData.m_actionRef->AsActor();
        if (actor) {
            BGSObjectInstance weapon = actor->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
            if (weapon.m_object) {
                if (weapon.m_instanceData ? weapon.m_instanceData->HasScope() : weapon.m_object->m_weaponData.HasScope())
                    arReturnValue = 1.0f;
            }
            WeaponInstanceData* instanceData = weapon.m_instanceData;
            if (instanceData && _InterlockedDecrement(&instanceData->m_refCount) == 0)
                delete instanceData;
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Equipped weapon does %shave a scope.", arReturnValue == 0.0f ? "not " : "");
    return true;
}
}   // namespace ns_Script_HasScopeWeaponEquippedConditionFunction

// @f4 0x1404d7c20  shared/tesforms/gameplay/TESConditionFunctions.cpp:12176
namespace ns_Script_IsPlayerInRegionConditionFunction {
class TESRegion;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a (0x3d: region)
};

class TESRegion : public TESForm {};

// stand-in: the regions a cell belongs to (a BSSimpleList<TESRegion*> after the vtable)
struct TESRegionList {
    struct Node {
        TESRegion* m_item;              // 00
        Node* m_next;                   // 08
    };

    void* m_vtable;                     // 00
    Node m_head;                        // 08
};

// stand-in: TESObjectCELL
class TESObjectCELL {
public:
    TESRegionList* GetRegionList(bool create);  // the cell's region list
};

// stand-in: the player character (only the fields used here)
struct PlayerCharacter {
    bool IsInChargen() const { return (m_flagsDFF & 0x10) != 0; }
    bool IsTeleporting() const { return (m_flagsDFC & 8) != 0; }

    uint8_t pad00[0xb8];
    TESObjectCELL* m_parentCell;        // b8
    uint8_t padC0[0xdfc - 0xc0];
    uint8_t m_flagsDFC;                 // dfc
    uint8_t m_flagsDFD;                 // dfd
    uint8_t m_flagsDFE;                 // dfe
    uint8_t m_flagsDFF;                 // dff
};

extern PlayerCharacter* pPlayer_2;              // the player


// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsPlayerInRegion, condition function)
bool Cmd_IsPlayerInRegion_Eval(ConditionCheckParams& arData, TESForm* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    if (apParam1 && apParam1->m_formType == 0x3d) {
        PlayerCharacter* player = pPlayer_2;
        if (player && player->m_parentCell && !player->IsInChargen() && !player->IsTeleporting()) {
            TESRegionList* regions = player->m_parentCell->GetRegionList(false);
            if (regions) {
                for (TESRegionList::Node* node = &regions->m_head; node; node = node->m_next) {
                    if (node->m_item == apParam1) {
                        afReturnValue = 1.0f;
                        break;
                    }
                }
            }
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Player is%s in region.", afReturnValue == 0.0f ? " not" : "");
    return true;
}
}   // namespace ns_Script_IsPlayerInRegionConditionFunction

// @f4 0x1404d86c0  shared/tesforms/gameplay/TESConditionFunctions.cpp:12741
namespace ns_Script_GetLastCrippledActorValueConditionFunction {
class Actor;


// stand-in: ActorValueInfo
class ActorValueInfo : public TESForm {
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: AIProcess
struct AIProcess {
    ActorValueInfo* GetLastCrippledValue();    // the actor value of the body part crippled last
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: LastCrippledCondition, condition function)
bool Cmd_LastCrippledCondition_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0;
    Actor* actor = arData.m_actionRef ? arData.m_actionRef->AsActor() : 0;
    ActorValueInfo* actorValue = (ActorValueInfo*)apParam1;
    if (actorValue && actor && actor->m_currentProcess && actor->m_currentProcess->GetLastCrippledValue() == actorValue)
        afReturnValue = 1.0f;
    if (Script_m_bSystemOutput && actorValue) {
        if (afReturnValue != 0.0f) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine(" %s is last crippled actor value ", actorValue->GetFormEditorID());
        } else {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine(" %s is not last crippled actor value ", actorValue->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace ns_Script_GetLastCrippledActorValueConditionFunction

// @f4 0x1404d8f10  shared/tesforms/gameplay/TESConditionFunctions.cpp:13210
namespace ns_Script_GetSceneActionPercentConditionFunction {

// stand-in: TESForm
class TESForm {
public:
    virtual void vf000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vf028(); virtual void vf030(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void vf190(); virtual void vf198();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};



TESForm* TESForm_GetFormByNumericID(uint32_t formID);    // looks a form up by its ID


// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread
// src: string in the executable (console command table: GetSceneActionPercent, condition function)
bool Cmd_GetSceneActionPercent_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    const uint32_t actionID = (uint32_t)(uintptr_t)apParam2;
    TESForm* form = TESForm_GetFormByNumericID((uint32_t)(uintptr_t)apParam1);
    BGSScene* scene = (form && form->m_formType == 0x7e) ? (BGSScene*)form : 0;
    afReturnValue = 0;
    if (scene) {
        afReturnValue = scene->GetSceneActionPercent(actionID);
        if (Script_m_bSystemOutput && afReturnValue != 0.0f) {
            ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            log->PrintLine("Action %08x in scene %s is %0.f done .", actionID, scene->GetFormEditorID(), afReturnValue);
        }
    }
    return true;
}
}   // namespace ns_Script_GetSceneActionPercentConditionFunction

// @f4 0x1404d8fe0  shared/tesforms/gameplay/TESConditionFunctions.cpp:13237
namespace ns_Script_HasSharedPowerGridConditionFunction {
// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    bool Workshop_HaveSharedPowerGrid(TESObjectREFR* other);   // whether two references are on the same workshop power grid
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasSharedPowerGrid, condition function)
bool Cmd_HasSharedPowerGrid_Eval(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    const float one = 1.0f;
    if (arData.m_actionRef && apParam1)
        afReturnValue = arData.m_actionRef->Workshop_HaveSharedPowerGrid((TESObjectREFR*)apParam1) ? one : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("The references %s on the same Power Grid.", afReturnValue == one ? "ARE" : "ARE NOT");
    return true;
}
}   // namespace ns_Script_HasSharedPowerGridConditionFunction

// @f4 0x1404da1a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:13911
namespace ns_Script_HasKeyConditionFunction {
class Actor;
class TESForm;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: REFR_LOCK (only the key is used here)
struct REFR_LOCK {
    uint8_t pad00[0x08];
    TESForm* m_key;                     // 08
};

// stand-in: TESObjectREFR (only the form type and the base object are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    REFR_LOCK* GetLock();         // the lock data, if the reference has any

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1B[0xe0 - 0x1b];
    TESForm* m_baseObject;              // e0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool HasObjects(TESForm* item, void* extra, uint32_t a3, uint32_t a4, int32_t* count);   // looks for an item in the inventory
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: HasKey, condition function)
bool Cmd_HasKey_Eval(ConditionCheckParams& params, void* apParam1, void* param2, float& afReturnValue)
{
    afReturnValue = 0;
    if (!params.m_actionRef)
        return true;
    Actor* actor = params.m_actionRef->AsActor();
    TESObjectREFR* ref = (TESObjectREFR*)apParam1;
    if (actor && ref) {
        const uint8_t type = ref->m_baseObject->m_formType;
        if (type == 0x1f || type == 0x20 || type == 0x37) {
            REFR_LOCK* lock = ref->GetLock();
            if (lock) {
                int32_t count = 0;
                if (lock->m_key && actor->HasObjects(lock->m_key, 0, 1, 0, &count))
                    afReturnValue = 1.0f;
            }
        }
    }
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("HasKey: %s", afReturnValue == 0 ? "false" : "true");
    return true;
}
}   // namespace ns_Script_HasKeyConditionFunction

// @f4 0x1404da2a0  shared/tesforms/gameplay/TESConditionFunctions.cpp:13953
namespace ns_Script_IsPlayerListeningConditionFunction {

bool RadioManager_IsPlayerListening(float radius);       // whether the player is listening within a radius


// stand-in: the console log
class ConsoleLog {
public:
    void PrintLine(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;                   // the console log singleton
extern __declspec(thread) bool Script_m_bSystemOutput;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsPlayerListening, condition function)
bool Cmd_IsPlayerListening_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    float radius = 0;
    void* value = param1;
    memcpy_s(&radius, sizeof(radius), &value, sizeof(radius));
    result = RadioManager_IsPlayerListening(radius) ? 1.0f : 0.0f;
    if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("IsPlayerListening(%0.1f): %s", radius, result == 0.0f ? "false" : "true");
    return true;
}
}   // namespace ns_Script_IsPlayerListeningConditionFunction

// @f4 0x1404daf60  shared/tesforms/gameplay/TESConditionFunctions.cpp:7301
namespace ns_TESConditionFunctions_lambda_b0a38f99_operator_call {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern float real_3f800000;

uint64_t TESConditionFunctions_lambda_b0a38f99_operator_call(uint64_t *self,int64_t *arItem)
{
  char value1;
  int64_t *value2;

  if (*(char *)(*arItem + 0x1a) == '\x1d') {
    value2 = (int64_t *)(*arItem + 0x1e0);
    value1 = (char)(((Callback2R)(*(uint64_t *)(*value2 + 0x38)))((uint64_t)(value2), (uint64_t)(*(uint32_t *)*self)));
    if (value1 != '\0') {
      *(uint32_t *)self[1] = 0x3f800000;
    }
  }
  if (real_3f800000 == *(float *)self[1]) {
    return BSContainer::Stop;
  }
  return BSContainer::Continue;
}
}   // namespace ns_TESConditionFunctions_lambda_b0a38f99_operator_call

// @f4 0x1404dafe0  shared/tesforms/gameplay/TESConditionFunctions.cpp:7432
namespace ns_TESConditionFunctions_lambda_9c3f4dc8_operator_call {
struct Item
{
    char pad[0x1a];
    uint8_t type;
};

bool TESObjectREFR_WornHasKeyword(void* p);
extern float real_3f800000;

class Functor
{
public:
    int TESConditionFunctions_lambda_9c3f4dc8_operator_call(Item* item);

    void** owner;
    float* value;
};

int Functor::TESConditionFunctions_lambda_9c3f4dc8_operator_call(Item* apForm)
{
    if (apForm->type == 4 && TESObjectREFR_WornHasKeyword(*owner))
        *value = 1.0f;
    if (*value == real_3f800000)
        return BSContainer::Stop;
    return BSContainer::Continue;
}
}   // namespace ns_TESConditionFunctions_lambda_9c3f4dc8_operator_call

// @f4 0x1404db9b0  shared/tesforms/world/TESObjectREFR.h:1072
namespace ns_TESConditionFunctions_lambda_d6a1dcb5_operator_call {
struct BGSBipedObjectForm
{
    virtual void v0(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void v5(); virtual void v6();
    virtual bool Check(uint32_t id);
};

struct Actor
{
    char pad00[0x1a];
    uint8_t type;                       // 0x1a
    char pad1b[0x1e0 - 0x1b];
    BGSBipedObjectForm sub;                  // 0x1e0
};

struct Ref
{
    Actor* actor;
};

struct Values
{
    uint32_t* id;
    float* value;
};

extern const float real_3f800000;
bool BGSInventoryItem_IsEquipped_uint(Ref* ref, void* arg) throw();

struct Cond
{
    Values* values;

    int TESConditionFunctions_lambda_d6a1dcb5_operator_call(Ref* ref);
};

int Cond::TESConditionFunctions_lambda_d6a1dcb5_operator_call(Ref* arItem)
{
    if (!BGSInventoryItem_IsEquipped_uint(arItem, 0))
        return BSContainer::Continue;
    Values* v = values;
    Actor* actor = arItem->actor;
    if (actor->type == 0x1d)
    {
        if (actor->sub.Check(*v->id))
            *v->value = 1.0f;
    }
    if (real_3f800000 == *v->value)
        return BSContainer::Stop;
    return BSContainer::Continue;
}
}   // namespace ns_TESConditionFunctions_lambda_d6a1dcb5_operator_call

// @f4 0x1404dbb50  game/ai/AIProcess.h:1441
namespace ns_TESConditionFunctions_lambda_b85d3c7a_operator_call {
// src: PC_PDB_2019 0x1404dbb50 (declaration types; members are read and written at byte offsets)

extern float real_3f800000;
int32_t BGSListForm_GetItemIndex(uint8_t*, uint8_t*);

uint32_t TESConditionFunctions_lambda_b85d3c7a_operator_call(uint8_t* self, uint8_t* arEquippedItem)
{
    float v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    int32_t itemIndex;
    t0 = *(uint64_t*)(arEquippedItem);
    if ((*(uint8_t*)((uint8_t*)(uint8_t*)t0 + 0x1a) == (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self)))) {
        t1 = *(uint64_t*)(self + 0x8);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1);
        t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x8);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        itemIndex = BGSListForm_GetItemIndex((uint8_t*)t4, (uint8_t*)t0);
        if (((int32_t)itemIndex >= 0)) {
            v0 = real_3f800000;
        } else {
            v0 = 0.0f;
        }
        *(float*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2)) = v0;
        return (uint32_t)(v0 <= 0.0f);
    } else {
        return BSContainer::Continue;
    }
}
}   // namespace ns_TESConditionFunctions_lambda_b85d3c7a_operator_call

// @f4 0x1404dc0c0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b85d3c7a {
class TESForm
{
public:
    char pad[0x1a];
    uint8_t formType;               // 0x1a
};

class BGSListForm
{
public:
    int GetItemIndex(const TESForm* form) const throw();
};

struct EquippedItem
{
    TESForm* item;                  // 0x00
    char pad[0x20];
};

struct ItemArray
{
    EquippedItem* data;             // 0x00
    char pad08[8];
    uint32_t size;                  // 0x10
};

struct ConditionResult
{
    float* result;                  // 0x00
    BGSListForm** list;             // 0x08
};

struct Functor
{
    const uint8_t* type;            // 0x00
    ConditionResult** captured;     // 0x08
};

struct Visitor
{
    const uint8_t* type;
    ConditionResult** captured;

    int operator()(const EquippedItem* it) const
    {
        if (it->item->formType == *type)
        {
            ConditionResult* c = *captured;
            BGSListForm* list = *c->list;
            int index = list->GetItemIndex(it->item);
            float value = index >= 0 ? 1.0f : 0.0f;
            *c->result = value;
            return value <= 0.0f;
        }
        return 1;
    }
};

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b85d3c7a(const ItemArray* array, const Visitor* functor)
{
    const EquippedItem* it = array->size == 0 ? 0 : array->data;
    const EquippedItem* last = array->size == 0 ? 0 : array->data + array->size;
    int result = 1;
    for (; it != last; ++it)
    {
        result = (*functor)(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_b85d3c7a

// @f4 0x1404dc1b0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESForm;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    bool IsEquipped(unsigned int auiStackID) const;   // BGSInventoryItem::IsEquipped

    TESForm* pObject;
    void* pStackData;
};

// src: PC_PDB_2019 (BGSBipedObjectForm) + modding community (TestBodyPartByIndex in vtable slot 7)
class BGSBipedObjectForm
{
public:
    virtual ~BGSBipedObjectForm();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual bool TestBodyPartByIndex(unsigned int auiIndex) const;   // slot 7 (+0x38)
};

// src: PC_PDB_2019 (TESForm: form type at 0x1a)
class TESForm
{
public:
    char cData[0x1a];
    unsigned char cFormType;
};

// src: PC_PDB_2019 (TESObjectARMO: its BGSBipedObjectForm at 0x1e0)
class TESObjectARMO : public TESForm
{
public:
    char cData2[0x1e0 - 0x1b];
    BGSBipedObjectForm BipedObjectForm;
};

// The user lambda of the condition function: marks the result once an equipped armor covers the body part.
struct ArmorCoversBodyPartLambda
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        TESForm* pObject = arItem.pObject;
        if (pObject->cFormType == 0x1d && static_cast<TESObjectARMO*>(pObject)->BipedObjectForm.TestBodyPartByIndex(ruiBodyPart))
            rfResult = 1.0F;
        return rfResult == 1.0F ? BSContainer::Stop : BSContainer::Continue;
    }

    const unsigned int& ruiBodyPart;
    float& rfResult;
};

// The lambda that hands the equipped items to the user lambda.
struct EquippedItemLambda
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.IsEquipped(0))
            return rFunctor(arItem);
        return BSContainer::Continue;
    }

    const ArmorCoversBodyPartLambda& rFunctor;
};

// BSTArray<BGSInventoryItem>::ForEach<lambda> of TESConditionFunctions.cpp: visits the items until the functor stops.
// src: PC_PDB_2019 0x1404dc1b0
BSContainer::ForEachResult BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5(const BSTArray<BGSInventoryItem>& arItems, const EquippedItemLambda& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BSTArray<BGSInventoryItem>::const_iterator it = arItems.begin(), itEnd = arItems.end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6a1dcb5

// @f4 0x1404dca80  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_9c3f4dc8 {
class BGSKeyword;

class TESObjectREFR : public TESForm {
public:
    bool WornHasKeyword(BGSKeyword* keyword) const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T const* begin() const {
        T const* first = 0;
        if (size)
            first = static_cast<T const*>(data);
        return first;
    }

    T const* end() const {
        T const* last = 0;
        if (size)
            last = static_cast<T const*>(data) + size;
        return last;
    }
};

struct WornKeywordVisitor {
    TESObjectREFR*& actor;
    float& result;

    bool operator()(TESForm* form) const {
        if (form->cFormType == 4 && actor->WornHasKeyword(static_cast<BGSKeyword*>(static_cast<void*>(form))))
            result = 1.0f;
        return 1.0f != result;
    }
};

class BGSListForm : public TESForm {
public:
    template <class Visitor>
    void ForEachInList(const Visitor& visit);

private:
    BSTArray<TESForm*> ArrayOfForms;
    BSTArray<uint32_t>* pScriptAddedTempFormA;
    uint32_t iScriptAddedFormCount;
};

// src: PC_PDB_2019 0x1404dca80
template <>
void BGSListForm::ForEachInList(const WornKeywordVisitor& arFunc)
{
    TESForm* const* current = ArrayOfForms.begin();
    TESForm* const* last = ArrayOfForms.end();
    for (; current != last; ++current) {
        if (!arFunc(*current))
            break;
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_9c3f4dc8

// @f4 0x1404de550  shared/sky/Sky.h:681
namespace ns_Sky_IsRaining {
extern const float real_3b808081;
extern const float real_3f7fbe77;
extern const float real_3a83126f;

struct Node {
    uint8_t pad0[0xa72];
    uint8_t b72;
    uint8_t b73;
    uint8_t pada74[0x3];
    uint8_t flags;
};

struct Owner {
    uint8_t pad0[0x48];
    Node* first;
    Node* second;
    uint8_t pad58[0x308];
    float value;

    bool Check();
};

bool Owner::Check()
{
    if (first && (first->flags & 4)) {
        float a = (float)first->b72 * real_3b808081 * real_3f7fbe77;
        if (a < value)
            goto yes;
    }
    if (second && (second->flags & 4)) {
        float b = (float)second->b73 * real_3b808081 * real_3f7fbe77 + real_3a83126f;
        if (b > value)
            goto yes;
    }
    return false;
yes:
    return true;
}
}   // namespace ns_Sky_IsRaining

// @f4 0x1404de670  shared/sky/Sky.h:693
extern const float real_3b808081;
extern const float real_3f7fbe77;
extern const float real_3a83126f;

// Source of the two byte values checked below.
struct TESWeather
{
    uint8_t unk000[0xa72];
    uint8_t nearValue;  // 0xa72
    uint8_t farValue;   // 0xa73
    uint8_t unka74[3];
    uint8_t flags;      // 0xa77
};

struct Sky
{
    uint8_t unk000[0x48];
    TESWeather* pCurrentWeather;  // 0x48
    TESWeather* pLastWeather;   // 0x50
    uint8_t unk058[0x308];
    float fCurrentWeatherPct;           // 0x360
    bool IsSnowing();
};

// Returns whether the distance is beyond the near source's scaled value or within the far source's.
bool Sky::IsSnowing()
{
    TESWeather* nearSource = pCurrentWeather;
    return (nearSource && (nearSource->flags & 8) &&
            nearSource->nearValue * real_3b808081 * real_3f7fbe77 < fCurrentWeatherPct) ||
           (pLastWeather && (pLastWeather->flags & 8) &&
            pLastWeather->farValue * real_3b808081 * real_3f7fbe77 + real_3a83126f > fCurrentWeatherPct);
}

// @f4 0x1404de750  gamebryo/corelibs/nimain/win32/NiMath.inl:25
extern const float real_bf800000;
extern const float real_3f800000;
extern const float real_40490fdb;
float acosf_2(float x);

// Reasoned: piecewise: a constant up to the lower limit, the curve below the upper limit, 0 above.
float NiACos(float x)
{
    if (x > real_bf800000)
    {
        if (x < real_3f800000)
            return acosf_2(x);
        return 0.0f;
    }
    return real_40490fdb;
}
