// Script: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"
#include "TESForm.h"
#include "types/SCRIPT_HEADER.h"

struct ConditionCheckParams;
struct SCRIPT_LOCAL;
struct SCRIPT_PARAMETER;
struct SCRIPT_REFERENCED_OBJECT;
class ScriptCompiler;
class ScriptLocals;
struct ScriptVariable;
class TESFile;
class TESForm;
class TESObjectREFR;
class TESQuest;

class Script : public TESForm
{
public:
    virtual ~Script();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *);
    void SetText(const char *);
    ScriptLocals *CloneLocals();
    BSSimpleList<SCRIPT_LOCAL *> *CreateLocalList();
    bool Run(TESObjectREFR *, ScriptLocals *, TESObjectREFR *, bool);
    bool CompileAndRun(ScriptCompiler *, int, TESObjectREFR *);
    bool CompilePartialScript(ScriptCompiler *, int, TESObjectREFR *);
    bool RunPartialScript(int, TESObjectREFR *, ScriptLocals *);
    char FindVariable(const char *, unsigned int *) const;
    static void CopyVariableList(BSSimpleList<ScriptVariable *> *, BSSimpleList<ScriptVariable *> *, Script *);
    void InitItem(TESForm *);
    bool GetIsCompiled();
    SCRIPT_REFERENCED_OBJECT *GetReferencedObject(unsigned int, ScriptLocals *);
    static bool ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned int &, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, ...);
    static bool GetValue(float &, const char *, unsigned int &, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, bool);
    static void PutNumericIDInFloat(const unsigned int &, float &);
    static bool BuildMessageBoxStringFromParameters(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &, const char *, char *, unsigned __int64);
    static bool MessageFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool AddItemFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool RemoveItemFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool RemoveMeFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool DropMeFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool OnDestructionStageChangeFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool RumbleManager(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ToggleMapMarkersFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ToggleBordersFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ToggleSkyFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ToggleWireframeFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ToggleLODLandFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool TriggerPipboyEffect(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ShowLightBounds(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool VatsTarget(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ToggleSAO(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool HelpFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool PickRefByIDFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool PickNextRefFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool PickNextActorFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool PickClosestActorFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool GetSelectedRefFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool IsLastRefFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetClipDistFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool AddDecal(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ToggleAiDetection(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ToggleAI(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ShowHeadTrackTarget(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ToggleHighProcess(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SpeakSoundFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ToggleGrassFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool RefreshINIFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool OutputMemStats(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ToggleDetectionStats(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetVelFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetTargetRefractionFire(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ToggleTestLight(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool AddOcclusionPlane(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetInputLerpGraph(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool FindForm(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool DamageActorValueFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetINISettingFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool KillAllActorsFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool KillAllHostileFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ShowVarsFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ShowGlobalVarsFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ShowQuestVarsFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ShowQuestsFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetPapyrusVariable(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetPapyrusQuestVariable(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetQuestAliasesFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetAtStartFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static void SetAngleBase(TESObjectREFR *, char, float);
    static bool PlayGroupFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool AddSpellFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool CalcLowPathToPointFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool EnableFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool DisableFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool PlaceThereFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool PlaceFurnTestFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SpawnFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool DumpTexturePalette(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool DumpModelMap(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool PerformActionFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetStageFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool UpdateQuestInstanceGlobalFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool RenderTestHereFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SayFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SayToFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetTintParamFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool OnHitWithFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool PickIdleFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool PlayVATSCamerasFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ShowQuestLogFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static void MoveToFunctionBase(TESObjectREFR *, TESObjectREFR *, float, float, float);
    static bool EquipSpellFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool AddToContainerFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool StopWaitingFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool EquipItemFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetInChargenFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool StartAllQuests(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool DebugCombatFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ToggleCombatDebugFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ShowInventoryFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ShowInventoryVarsFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetObjectiveFailedFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool PlaceLeveledActorAtMeFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool FireWeaponFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool AttachAshPileFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool RemoveFromAllFactionsFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ShowQuestStagesFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ModifyFaceGen(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SendAnimEvent(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetAnimGraphVariable(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetRelationshipRankFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ForceRefIntoAliasFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ForceLocIntoAliasFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ApplyHavokImpulse(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetConsoleScopeQuestConsoleFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool GetDistanceFromActorsPath(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool CameraShakeFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool AttachPapyrusScript(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool CallPapyrusFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool CallQuestPapyrusFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool CallGlobalPapyrusFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetNPCWeight(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ForceOutOfMemory(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool PlayReferenceEffect(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ShouldAttackKillFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool GetGraphVariableIntFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool GetGraphVariableFloatFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool PlayImpactEffectFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool KnockAreaEffectFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ChangeAnimationArchetype(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ChangeAnimationFlavor(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ForceRepathFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ForcePathFailureFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool TraceAnimationEventsFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ResetContainer(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool PreloadExterior(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SetHarvestedFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool PauseSceneFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool SpawnDupeFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool GetIsAlignmentConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetVelocityConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetVampireFeedConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool SameFactionConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetItemCountConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool CurrentFurnitureHasKeywordConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetSpecificVMScriptVariableConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetIsSexConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsTorchOutConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsShieldOutConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetWeaponAnimTypeConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsWeaponSkillTypeConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetCrimeConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetVATSTargetHeightConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetPersuasionNumberConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetTotalPersuasionNumberConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetCannibalConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetOffersServiceConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsHorseStolenConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsActorUsingATorchConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetPCMiscStatConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetIsMovingConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsGreetingPlayerConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetVATSRightAreaFreeConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetInCurrentLocFormListConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsPlayerInConversationConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetFlyingStateConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetMovementSpeedConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetPathingTargetSpeedConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsLastHostileActorConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool ShouldAttackKillConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetGraphVariableIntConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetGraphVariableFloatConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetIsWeaponOutConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetCombatTargetHasKeywordConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsPoisonConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool GetWeaponEquipIndexConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool LocationHasPlayerOwnedWorkshopConditionFunction(ConditionCheckParams &, void *, void *, float &);
    static bool IsImageSpaceActiveFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool GetAliasedRefFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ToggleMotionDriven(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool StopPapyrusScriptProfile(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool StartPapyrusStackRootProfile(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool StopPapyrusStackRootProfile(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool GenerateBendableSpline(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool TestAimFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool ReloadAnimationGraphs(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool UpdateGodraySettings(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static bool UpdateHBAOSettings(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *, TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned int &);
    static void AddPendingDisabledReference(TESObjectREFR *);
    static bool AddPendingEnabledReference(TESObjectREFR *);
    static bool IsPendingDisabledReference(TESObjectREFR *);
    static void IsPendingFadeDisabledReference(TESObjectREFR *);
    static void RemoveDelayedScriptActionReference();
    static void RunDelayedScriptActionsOnReferences(bool);
    static void GetProcessScripts();
    static void ClearAllProfilerTimers();
    static void ClearCachedValues(TESForm *);
    void ClearAllReferenceObjects();
    Script &ClearVariableList(const Script &);

    SCRIPT_HEADER m_header;   // 0x20
    char *m_text;   // 0x38
    char *m_data;   // 0x40
    float fProfilerTimer;   // 0x48
    float fQuestScriptDelay;   // 0x4c
    float fQuestScriptGetSecondsBuffer;   // 0x50
    TESQuest *pParentQuest;   // 0x58
    BSSimpleList<SCRIPT_REFERENCED_OBJECT *> listRefObjects;   // 0x60
    BSSimpleList<ScriptVariable *> listVariables;   // 0x70
};   // 0x80
