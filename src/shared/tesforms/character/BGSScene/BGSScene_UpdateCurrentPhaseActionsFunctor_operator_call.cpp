#include "f4_common.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "shared/HandleManager.h"
#include "types/TESObjectCELL.h"

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSScene;
class BGSSceneAction;
class TESQuest;
class BGSBaseAlias;

enum SCENE_ACTOR_FLAG
{
    SAF_OPTIONAL = 0x1
};

enum SCENE_ACTION_TYPE
{
    SAT_PACKAGE = 0x1,
    SAT_START_SCENE = 0x4
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct HandleEntry
{
    unsigned int flags;                       // 0x0
    NiPointer<BSHandleRefObject> reference;   // 0x8
};

extern "C" HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer)
    {
        if (arHandle.iBits)
        {
            unsigned int uiIndex = arHandle.iBits & 0x1fffff;
            unsigned int uiAge = arHandle.iBits & 0x3e00000;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arPointer = static_cast<T*>(entry.reference.operator->());
            if ((entry.flags & 0x4000000) != 0 &&
                (entry.flags & 0x3e00000) == uiAge &&
                (arPointer->m_uiRefCount >> 11) == uiIndex)
                return true;
            arHandle.iBits = 0;
            arPointer = 0;
        }
        else
        {
            arPointer = 0;
        }
        return arPointer != 0;
    }
};


class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();                                        // 0x00
    virtual bool Load(TESFile* apFile);                               // 0x08
    virtual void InitItem(BGSScene* apScene);                         // 0x10
    virtual void OnDelete();                                         // 0x18
    virtual void ClearData();                                        // 0x20
    virtual void Copy(BGSSceneAction* apCopy);                       // 0x28
    virtual bool QIsLooping();                                       // 0x30
    virtual bool QFaceHeadTrackTarget(const BGSScene* apScene);      // 0x38
    virtual SCENE_ACTION_TYPE GetActionType();                       // 0x40
    virtual bool QActionCanEnd();                                    // 0x48
    virtual bool IsPackageActive(BGSScene* apScene, void* apPackage, Actor* apActor); // 0x50
    virtual void LoadGame();                                         // 0x58
    virtual void SaveGame();                                         // 0x60
    virtual void Revert();                                           // 0x68
    virtual void InitLoadGame();                                     // 0x70
    virtual void ResetActionData(BGSScene* apScene);                 // 0x78
    virtual void SetInput();                                         // 0x80
    virtual float GetActionPercentDone(const BGSScene* apScene);     // 0x88
    virtual void StartAction(BGSScene* apScene);                     // 0x90
    virtual void EndAction(BGSScene* apScene);                       // 0x98
    virtual void CleanUpActionActor(BGSScene* apScene);              // 0xa0
    virtual void UpdateAction(BGSScene* apScene);                    // 0xa8

    bool GetInPhaseRange(unsigned int auiPhase);

    unsigned int iActorID;        // 0x08
    unsigned short iStartPhase;   // 0x0c
    unsigned short iEndPhase;     // 0x0e
    unsigned int iFlags;          // 0x10
    bool bActive : 1;             // 0x14
    bool bActionComplete : 1;
    unsigned int iUniqueID : 30;
};

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    BSFixedString AliasName;    // 0x08
    TESQuest* pOwningQuest;     // 0x10
    unsigned int uiAliasID;     // 0x18
    unsigned int uiFlags;       // 0x1c
    unsigned short eFillType;   // 0x20
};

class TESQuest : public TESForm
{
public:
    BGSBaseAlias* GetAlias(unsigned int auiAliasID) const;
    ObjectRefHandle GetAliasedRef(unsigned int auiActorID) const;
};

class BGSScene : public TESForm
{
public:
    enum BOOL_BITS
    {
        BOOL_ACTIVE = 0x1,
        BOOL_PHASEACTIONDONE = 0x2,
        BOOL_PAUSE_SCENE = 0x4,
        BOOL_SCENE_SCRIPT_FINISHED = 0x8,
        BOOL_NEEDS_TO_END = 0x10,
        BOOL_RANDOM = 0x20,
        BOOL_COMBAT_PAUSE = 0x40,
        BOOL_DIALOGUE_PAUSE = 0x80,
        BOOL_OBSERVE_COMBAT_PAUSE = 0x100,
        BOOL_PLAYER_WALKED_AWAY = 0x200,
        BOOL_NO_UPDATE = 0x400,
        BOOL_INHERITED_PHASES = 0x800
    };

    class UpdateCurrentPhaseActionsFunctor
    {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction);

        BGSScene* pParentScene;   // 0x00
        unsigned int iphase;      // 0x08
        bool bActionsDone;        // 0x0c
    };

    unsigned int GetReferencesSceneID(const TESObjectREFR* apRef) const;
    bool GetSceneActorFlagValue(unsigned int auiAliasID, SCENE_ACTOR_FLAG aeFlag) const;
    void SetPlayerWalkAway(bool abValue);
    void StartWalkAway();

    unsigned __int64 unk20;
    unsigned int m_uFlags;       // 0x28 (NiTFlags<unsigned int,BGSScene>::Flags)
    unsigned int unk2C;
    unsigned __int64 PhasesA_pBuffer;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 ActorsA_pBuffer;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 ActorFlagsA_pBuffer;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 ActorProgressionFlagsA_pBuffer;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 ActionsA_pBuffer;
    unsigned __int64 unk98;
    unsigned __int64 unkA0;
    TESQuest* pParentQuest;      // 0xa8
    BGSScene* pTemplateScene;    // 0xb0
    unsigned int uiFlags;        // 0xb8
};

extern "C" TESObjectREFR* TESObjectREFR_pPlayerRefr;   // TESObjectREFR::pPlayerRefr

bool BGSScene_QPlayerDialogueScene(BGSScene* apScene);

// TESObjectREFR slot 92 queries the reference's current scene.
static BGSScene* GetCurrentScene(TESObjectREFR* ref)
{
    typedef BGSScene* (*SceneQuery)(TESObjectREFR*);
    return (*reinterpret_cast<SceneQuery**>(ref))[92](ref);
}

static bool IsActorUnavailable(const Actor* actor)
{
    return actor && (((uint8_t)(actor->iFormFlags >> 11) & 1) != 0 ||
                     ((uint8_t)(actor->uiMoreFlags >> 10) & 1) != 0);
}

// src: PC_PDB_2019 0x140590500
BSContainer::ForEachResult BGSScene::UpdateCurrentPhaseActionsFunctor::operator()(BGSSceneAction* apAction)
{
    if (apAction && !((uint8_t)(pParentScene->m_uFlags >> 10) & 1))
    {
        ObjectRefHandle href = pParentScene->pParentQuest->GetAliasedRef(apAction->iActorID);
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
        TESObjectREFR* ref = spref;
        Actor* pActor = nullptr;
        if (ref != nullptr && ref->cFormType == 0x41)
            pActor = static_cast<Actor*>(ref);

        if (apAction->bActive && !apAction->GetInPhaseRange(iphase))
        {
            apAction->EndAction(pParentScene);
            apAction->CleanUpActionActor(pParentScene);
        }
        else if (!apAction->bActive && apAction->GetInPhaseRange(iphase) && !apAction->bActionComplete)
        {
            if ((ref != nullptr && ref != TESObjectREFR_pPlayerRefr &&
                 ((IsActorUnavailable(pActor)) ||
                  (GetCurrentScene(ref) != nullptr && GetCurrentScene(ref) != pParentScene))))
            {
                apAction->EndAction(pParentScene);
            }
            else
            {
                apAction->StartAction(pParentScene);
                if (apAction->GetActionType() == SAT_START_SCENE)
                    bActionsDone = false;
            }
        }
        if (apAction->bActive)
        {
            if (IsActorUnavailable(pActor))
            {
                apAction->EndAction(pParentScene);
            }
            else
            {
                BGSScene* pScene = pParentScene;
                bool bWalkAway = false;
                bool bDialogue;
                if (pScene->pTemplateScene != nullptr)
                    bDialogue = BGSScene_QPlayerDialogueScene(pScene->pTemplateScene);
                else
                    bDialogue = ((uint8_t)(pScene->uiFlags >> 5) & 1) != 0;
                if (bDialogue && ((uint8_t)(pScene->m_uFlags >> 9) & 1) == 0)
                {
                    bool skipWalkAwayCheck = pScene->pTemplateScene != nullptr
                        ? (pScene->pTemplateScene->uiFlags >> 6) & 1
                        : (pScene->uiFlags >> 6) & 1;
                    if (!skipWalkAwayCheck && ref != nullptr)
                    {
                        unsigned int uiSceneID = pScene->GetReferencesSceneID(ref);
                        BGSBaseAlias* pAlias = pScene->pParentQuest->GetAlias(uiSceneID);
                        bool bQuestObject = false;
                        if (pAlias != nullptr)
                            bQuestObject = (pAlias->uiFlags & 0x01000000) != 0;
                        if (!bQuestObject &&
                            !pScene->GetSceneActorFlagValue(uiSceneID, SAF_OPTIONAL))
                        {
                            TESObjectCELL* pCell = ref->pParentCell;
                            if (pCell == nullptr || pCell->cCellState != 8)
                                bWalkAway = true;
                        }
                    }
                }
                if (bWalkAway)
                {
                    pParentScene->SetPlayerWalkAway(true);
                    pParentScene->StartWalkAway();
                }
                else if (!apAction->bActionComplete)
                {
                    if (!apAction->QActionCanEnd() &&
                        !apAction->GetInPhaseRange(iphase + 1) &&
                        !apAction->QIsLooping())
                    {
                        bActionsDone = false;
                    }
                    apAction->UpdateAction(pParentScene);
                    if (((uint8_t)(pParentScene->m_uFlags >> 4) & 1) != 0)
                        return BSContainer::kStop;
                }
                else if (apAction->GetActionType() == SAT_PACKAGE)
                {
                    apAction->UpdateAction(pParentScene);
                }
            }
        }
    }
    return BSContainer::kContinue;
}

