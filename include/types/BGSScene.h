// BGSScene: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "IKeywordFormBase.h"
#include "TESForm.h"
#include "shared/BGSSceneAction.h"
#include "shared/NiTFlags.h"
#include "shared/TESCondition.h"

class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveFormBuffer;
class BGSSceneActionStartScene;
class BGSScenePhase;
struct FORM;
struct FORM_GROUP;
class NiPoint3;
class TESFile;
class TESObjectREFR;
class TESQuest;

class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    virtual ~BGSScene();
    void SetBit(bool, unsigned int);
    bool GetBit(unsigned int) const;
    static void KillSDM();
    void AddActorAlias(unsigned int);
    void RemoveActorAlias(unsigned int);
    void AddPhase(BGSScenePhase *, unsigned int);
    void RemovePhase(BGSScenePhase *);
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    virtual void ClearData();
    virtual void CreateGroupData(FORM *, FORM_GROUP *);
    bool GetSceneActorFlagValue(unsigned int, int) const;
    void SetSceneActorFlagValue(unsigned int, int, bool);
    bool ComputeSceneActorFlagValue(const TESObjectREFR *, int) const;
    TESQuest *QParentQuest() const;
    BGSScene *QTemplateScene() const;
    void CopyInheritedPhasesAndActions();
    const BSTArray<unsigned int,BSTArrayHeapAllocator> &GetActors() const;
    unsigned int GetActorCount() const;
    bool QFlagIsSet(int) const;
    bool QPlayerDialogueScene() const;
    bool QAllowDialogueCamera() const;
    float GetMaxDialogueDistanceRaw();
    float GetMaxDialogueDistance();
    void SetMaxDialogueDistance(float);
    float GetMaxDialogueFOV(float &);
    void SetMaxDialogueFOV(float);
    void GetQuestStages(unsigned short &, unsigned short &) const;
    void SetQuestStages(unsigned short, unsigned short);
    void StartOrEndScene();
    void RunScene();
    bool CanActorsRunScene();
    bool AllowFaceTarget(TESObjectREFR *);
    void CompleteActionforRef(TESObjectREFR *);
    void EvaluateOutsideActorAction(const TESObjectREFR *, int, bool);
    void EvaluateProgressionFlag(int, bool, int);
    void SetSceneActive(bool);
    void ForceSceneStart();
    bool QScenePaused() const;
    void SetSceneRandomDialoguePack();
    void RestartActiveActionForAlias(unsigned int);
    bool GetSceneActionComplete(unsigned int) const;
    float GetSceneActionPercent(unsigned int) const;
    void SetLastSpeakerID(unsigned int);
    void SetLastTarget(TESObjectREFR *);
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void LoadGame(BGSLoadFormBuffer *);
    void SetPlayerWalkAway(bool);
    void StartWalkAway();
    void ResetSpeechChallengeInfos();
    void ResetAllSceneActions();
    void CompleteAllActions(unsigned int);
    bool GetOnlyStartSceneActionActiveInPhase(BGSSceneActionStartScene *);
    NiPoint3 FindSceneCenterPoint(bool);
    float CalcClosestActorDistSq() const;
    unsigned int GetReferencesSceneID(const TESObjectREFR *) const;
    bool DisplayPlayerSpeechChallenge();
    static void LoadGameStaticData(BGSLoadGameBuffer *);
    void SetInputActionsScene();
    void RestartAllCurrentPhaseActions();
    void UpdateCurrentPhaseActions();
    void StopAllActions();
    void AddorRemoveSceneOnActors(bool);

    NiTFlags<unsigned int,BGSScene> m_uFlags;   // 0x28
    BSTArray<BGSScenePhase *,BSTArrayHeapAllocator> PhasesA;   // 0x30
    BSTArray<unsigned int,BSTArrayHeapAllocator> ActorsA;   // 0x48
    BSTArray<unsigned int,BSTArrayHeapAllocator> ActorFlagsA;   // 0x60
    BSTArray<unsigned int,BSTArrayHeapAllocator> ActorProgressionFlagsA;   // 0x78
    BSTArray<BGSSceneAction *,BSTArrayHeapAllocator> ActionsA;   // 0x90
    TESQuest *pParentQuest;   // 0xa8
    BGSScene *pTemplateScene;   // 0xb0
    unsigned int uiFlags;   // 0xb8
    TESCondition RepeatConditions;   // 0xc0
    unsigned int iSpeakerID;   // 0xc8
    unsigned int iCurrentActivePhase;   // 0xcc
    unsigned int iStartPhase;   // 0xd0
    float fRandomSceneTimer;   // 0xd4
    float fMaxREFDistanceCenter;   // 0xd8
    __declspec(align(4)) uint8_t hTargetRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0xdc
    bool bShouldNotRotateToTrack;   // 0xe0
};   // 0xe8
