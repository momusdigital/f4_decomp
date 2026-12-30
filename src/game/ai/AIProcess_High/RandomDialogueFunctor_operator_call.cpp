#include "f4_common.h"
#include <intrin.h>
#include "Actor.h"
#include "AIProcess.h"
#include "BSPointerHandle.h"
#include "types/BGSDialogueEvent.h"
#include "types/BGSScene.h"

class BGSLocation;
class IAIWorldLocation;

// src: reasoned (a container walk continues on 0 and stops on 1)
namespace BSContainer
{
    enum ForEachResult { kContinue = 0, kStop = 1 };
}

template <unsigned Bit>
inline bool TestFlag(unsigned int auiFlags)
{
    return ((auiFlags >> Bit) & 1) != 0;
}

// src: PDB 1.10.155 (the counted pointer the pointer handle manager hands back)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}

    T* m_pObject;   // 0x0
};

// src: reasoned (the dialogue target handle: built from the raw handle bits and copied by value)
class DialogueHandle : public BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >
{
public:
    DialogueHandle() {}
    DialogueHandle(unsigned int auiBits) { iBits = auiBits; }
    DialogueHandle(const BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >& ahSource) { iBits = ahSource.iBits; }
    DialogueHandle(const DialogueHandle& aOther) { iBits = aOther.iBits; }
    DialogueHandle& operator=(DialogueHandle aOther) { iBits = aOther.iBits; return *this; }
};

// src: PDB 1.10.155 (only the members the dialogue walk reads and writes)
struct HighProcessData
{
    unsigned char pad_0000[0x70];
    const IAIWorldLocation* pSandBoxLocation;   // 0x70
    unsigned char pad_0078[0x2f8];
    float fClearTalkToListTimer;   // 0x370
    unsigned char pad_0374[0x14];
    unsigned int uiRandomEventID;   // 0x388
    unsigned char pad_038c[0xb4];
    DialogueHandle hDialogTarget;   // 0x440
    unsigned char pad_0444[0x14d];
    bool bStartedDialogue;   // 0x591
};

// src: PDB 1.10.155 (only sCellFlags)
class TESObjectCELL
{
public:
    unsigned char pad_0000[0x40];
    unsigned short sCellFlags;   // 0x40
};

// src: PDB 1.10.155 (the Actor virtual table slot the walk calls)
struct ActorVTbl
{
    unsigned char pad_0000[0x2e0];
    BGSScene* (*GetCurrentScene)(Actor*);   // 0x2e0
};

// src: reasoned (the virtual table slot of IAIWorldLocation the walk calls)
struct IAIWorldLocationVTbl
{
    unsigned char pad_0000[0x28];
    bool (*Contains)(const IAIWorldLocation*, Actor*);   // 0x28
};

// src: reasoned (the virtual table pointer of a type Actor.h does not spell out)
struct ActorVtableHead
{
    ActorVTbl* vtable;   // 0x0
};

class IAIWorldLocation
{
public:
    IAIWorldLocationVTbl* vtable;   // 0x0
};


extern Actor* pPlayer_2;          // pPlayer.m_pObject
extern float fAISocialRadiusToTriggerConversation_uValue_str;           // fAISocialRadiusToTriggerConversation
extern float fAISocialRadiusToTriggerConversationInterior_uValue_str;           // fAISocialRadiusToTriggerConversationInterior
extern float fAItalktosameNPCtimer_uValue_str;           // fAItalktosameNPCtimer
extern float appTimer_fDelta;           // appTimer.fDelta
extern unsigned int BGSDialogueEvent_uiIndex;    // BGSDialogueEvent::uiIndex
extern unsigned char eventProcessor[]; // the event processor object
extern unsigned char eventProcessor_bRegistered;   // its registered flag

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >& ahActor, NiPointer<Actor>& aspObject);
bool AIProcess_ComputeCanInitiateDialogueWithNPC(AIProcess* apProcess, Actor* apActor, Actor* apOther, bool abCheckOnly);
float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR* apReference, TESObjectREFR* apOther, bool abA, bool abB, bool abC);
void AIProcess_ClearSpokenList(AIProcess* apProcess);
bool AIProcess_IsActorInSpokenList(AIProcess* apProcess, Actor* apActor);
BGSLocation* TESObjectREFR_GetCurrentLocation(TESObjectREFR* apReference);
void BGSDialogueEvent_ctor(BGSDialogueEvent* apEvent, BGSLocation* apLocation, TESObjectREFR* apActor1, TESObjectREFR* apActor2);
void TESObjectREFR_Events_RegisterForEventProcessed(void* apEventProcessor);
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
unsigned int BGSStoryEventManager_AddEvent(void* apManager, unsigned int auiEventIndex, const BGSDialogueEvent* apEvent);
BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* Actor_GetActorHandle(Actor* apActor, BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* apHandle);

// src: PC_PDB_2019 0x140e61b60  (Game/AI/AIProcess_High.cpp)
struct RandomDialogueFunctor
{
    Actor* pStartActor;   // 0x0

    BSContainer::ForEachResult operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >& ahActor);
};

BSContainer::ForEachResult RandomDialogueFunctor::operator()(const BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >& ahActor)
{
    BGSDialogueEvent actordialogueevent;
    DialogueHandle hDialogTarget;
    NiPointer<Actor> sptalkactor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahActor, sptalkactor);

    Actor* pTalkActor = sptalkactor.m_pObject;
    Actor* pStartActor = this->pStartActor;
    BSContainer::ForEachResult result = BSContainer::kStop;
    if (pTalkActor == nullptr)
        return result;
    if (pStartActor != nullptr)
    {
        AIProcess* pStartProcess = pStartActor->pCurrentProcess;
        AIProcess* pTalkProcess = pTalkActor->pCurrentProcess;
        if (((ActorVtableHead*)pTalkActor)->vtable->GetCurrentScene(pTalkActor) == nullptr)
        {
            HighProcessData* pTalkData = pTalkProcess->pHigh;
            if (pTalkData == nullptr || pTalkData->uiRandomEventID == 0xffffffffu)
            {
                unsigned int iFormFlags = pTalkActor->iFormFlags;
                if (!TestFlag<11>(iFormFlags) && !TestFlag<5>(iFormFlags) &&
                    pTalkActor != pStartActor && pTalkActor != pPlayer_2 &&
                    AIProcess_ComputeCanInitiateDialogueWithNPC(pTalkProcess, pTalkActor, pStartActor, false) &&
                    AIProcess_ComputeCanInitiateDialogueWithNPC(pStartProcess, pStartActor, pTalkActor, false))
                {
                    const IAIWorldLocation* pSandBox =
                        pStartProcess->pHigh != nullptr ? pStartProcess->pHigh->pSandBoxLocation : nullptr;
                    float fRadius = fAISocialRadiusToTriggerConversation_uValue_str;
                    if ((pStartActor->pParentCell->sCellFlags & 1) != 0)
                        fRadius = fAISocialRadiusToTriggerConversationInterior_uValue_str;
                    if (pSandBox != nullptr)
                    {
                        if (!pSandBox->vtable->Contains(pSandBox, pTalkActor))
                            goto Done;
                    }
                    else if (TESObjectREFR_GetDistanceSqFromReference(pTalkActor, pStartActor, false, false, true) > fRadius * fRadius)
                    {
                        goto Done;
                    }
                    if (pStartProcess->pHigh != nullptr && pStartProcess->pHigh->fClearTalkToListTimer > 0.0f)
                    {
                        pStartProcess->pHigh->fClearTalkToListTimer =
                            pStartProcess->pHigh->fClearTalkToListTimer - appTimer_fDelta;
                    }
                    else
                    {
                        AIProcess_ClearSpokenList(pStartProcess);
                        if (pStartProcess->pHigh != nullptr)
                            pStartProcess->pHigh->fClearTalkToListTimer = fAItalktosameNPCtimer_uValue_str;
                    }
                    if (!AIProcess_IsActorInSpokenList(pStartProcess, pTalkActor))
                    {
                        BGSLocation* pLocation = TESObjectREFR_GetCurrentLocation(pStartActor);
                        BGSDialogueEvent_ctor(&actordialogueevent, pLocation, pStartActor, pTalkActor);
                        if (eventProcessor_bRegistered == 0)
                        {
                            TESObjectREFR_Events_RegisterForEventProcessed(eventProcessor);
                            eventProcessor_bRegistered = 1;
                        }
                        void* pManager = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
                        unsigned int uiEventID = BGSStoryEventManager_AddEvent(pManager, BGSDialogueEvent_uiIndex, &actordialogueevent);
                        if (pTalkProcess->pHigh != nullptr)
                            pTalkProcess->pHigh->uiRandomEventID = uiEventID;
                        if (pStartProcess->pHigh != nullptr)
                            pStartProcess->pHigh->uiRandomEventID = uiEventID;
                        pStartActor->uiFlags |= 0x10;
                        if (pStartProcess->pHigh != nullptr)
                            pStartProcess->pHigh->bStartedDialogue = true;
                        pTalkActor->uiFlags |= 0x10;
                        if (pTalkProcess->pHigh != nullptr)
                            pTalkProcess->pHigh->bStartedDialogue = false;
                        hDialogTarget = ahActor;
                        if (pStartProcess->pHigh != nullptr)
                            pStartProcess->pHigh->hDialogTarget = hDialogTarget;
                        BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hStartHandle;
                        BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* pActorHandle =
                            Actor_GetActorHandle(this->pStartActor, &hStartHandle);
                        if (pTalkProcess->pHigh != nullptr)
                            pTalkProcess->pHigh->hDialogTarget.iBits = pActorHandle->iBits;
                        result = BSContainer::kContinue;
                    }
                }
            }
        }
    }
Done:
    pTalkActor->DecRefCount();
    return result;
}
