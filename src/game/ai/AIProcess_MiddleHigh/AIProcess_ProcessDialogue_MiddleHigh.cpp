#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include "ActorPackage.h"
#include "BSPointerHandle.h"
#include "types/MenuTopicManager.h"
#include "types/TESTopicInfo.h"
#include "types/TESPackage.h"
#include "types/PACKAGE_DATA.h"

// AIProcess::ProcessDialogue_MiddleHigh (AIProcess_MiddleHigh.obj)  // src: PC_PDB_2019 0x140e83100
// One middle-high dialogue step: when the actor's dialogue target is another actor, it resolves both
// talkers of the running dialogue package, keeps the scene flagged while they are close enough, and
// ends the dialogue otherwise; when the target is the player it either turns the actor toward the
// player or drops the dialogue.

class BGSScene;
class DialoguePackage;

extern unsigned int hPlayer_2;   // hPlayer.iBits
extern const float real_00800000;    // the rotation speed the player-facing turn uses  // src: reasoned
extern float fSandBoxExtraDialogueRange_uValue_str;          // fSandBoxExtraDialogueRange

extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;


class DialoguePackage : public TESPackage
{
};

// src: PDB 1.10.155 (only the flags this dialogue step sets and clears)
class BGSScene
{
public:
    unsigned char pad_0000[0x28];
    unsigned int uiFlags;   // 0x28
};

// src: PDB 1.10.155 (the counted pointer the handle manager fills in; it holds one handle reference)
template <class T>
struct BSPointerHandleSmartPointer
{
    T* m_pObject;   // 0x0
};

// src: PDB 1.10.155 (the Actor virtual table slots this dialogue step calls; the shared header emits no virtual list for Actor)
struct ActorVtbl
{
    void* reserved[0x290 / 8];
    bool (*SetDialoguewithPlayer)(Actor* apActor, bool abFlag, bool abForceGreet, TESTopicInfo* apTopicInfo);   // slot 82 (+0x290)
    void* reserved2[(0x2e0 - 0x290) / 8 - 1];
    BGSScene* (*GetCurrentScene)(Actor* apActor);                                                              // slot 92 (+0x2e0)
    void* reserved3[(0x7b0 - 0x2e0) / 8 - 1];
    void (*EndDialogue)(Actor* apActor);                                                                       // slot 246 (+0x7b0)
};

// src: reasoned (a single flag bit, read the way the game's flag templates read them)
template <unsigned Bit>
inline bool TestFlag(unsigned int auiFlags)
{
    return ((auiFlags >> Bit) & 1) != 0;
}

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >* ahHandle, BSPointerHandleSmartPointer<TESObjectREFR>* aspResult);   // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* ahHandle, BSPointerHandleSmartPointer<Actor>* aspResult);                    // BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR* apReference, const TESObjectREFR* apOther, bool abA, bool abB, bool abC);                                      // TESObjectREFR::GetDistanceSqFromReference  // src: PDB 1.10.155
float TESPackage_GetPackageRadiusActorToRefTarget(TESPackage* apPackage, Actor* apActor, bool abA);                                                                                  // TESPackage::GetPackageRadiusActorToRefTarget  // src: PDB 1.10.155
bool Actor_CanRotate(Actor* apActor);                                                                                                                    // Actor::CanRotate  // src: PDB 1.10.155
bool Actor_RequestRotate_NiPoint3(Actor* apActor, NiPoint3 aTargetPoint, float afRotateSpeed);                                                                         // Actor::RequestRotate  // src: PDB 1.10.155
bool Actor_DidPathingFail(Actor* apActor);                                                                                                                    // Actor::DidPathingFail  // src: PDB 1.10.155
TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* apProcess);                                                                                                       // AIProcess::GetPackageThatIsRunning  // src: PDB 1.10.155
BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* DialoguePackage_GetActorStartedConversation(DialoguePackage* apPackage, BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* ahStarted);    // DialoguePackage::GetActorStartedConversation  // src: PDB 1.10.155
BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* DialoguePackage_GetTargetOfConversation(DialoguePackage* apPackage, BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* ahTarget);     // DialoguePackage::GetTargetOfConversation  // src: PDB 1.10.155

void AIProcess::ProcessDialogue_MiddleHigh(Actor* apActor)
{
    BSPointerHandleSmartPointer<TESObjectREFR> ptarg;
    ptarg.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&hTarget, &ptarg);

    if (hTarget.iBits == hPlayer_2)
    {
        // the dialogue target is the player: with the topic menu closed the dialogue is dropped,
        // with it open the actor turns toward the player
        if (!BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen)
        {
            (*reinterpret_cast<const ActorVtbl* const*>(apActor))->EndDialogue(apActor);
            (*reinterpret_cast<const ActorVtbl* const*>(apActor))->SetDialoguewithPlayer(apActor, true, true, nullptr);
        }
        else if (Actor_CanRotate(apActor))
        {
            if (ptarg.m_pObject == nullptr)
                return;

            Actor_RequestRotate_NiPoint3(apActor, ptarg.m_pObject->data.Location, real_00800000);
        }
    }
    else
    {
        DialoguePackage* pPackage = static_cast<DialoguePackage*>(AIProcess_GetPackageThatIsRunning_2(this));
        if (pPackage != nullptr)
        {
            BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hTargetOfConversation;
            BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* pTargetOfConversation =
                DialoguePackage_GetTargetOfConversation(pPackage, &hTargetOfConversation);

            BSPointerHandleSmartPointer<Actor> sptargettalker;
            sptargettalker.m_pObject = nullptr;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(pTargetOfConversation, &sptargettalker);

            BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hStartedConversation;
            BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> >* pStartedConversation =
                DialoguePackage_GetActorStartedConversation(pPackage, &hStartedConversation);

            BSPointerHandleSmartPointer<Actor> spstartedconversation;
            spstartedconversation.m_pObject = nullptr;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(pStartedConversation, &spstartedconversation);

            Actor* pStarted = spstartedconversation.m_pObject;
            Actor* pTalker = sptargettalker.m_pObject;
            if (pStarted != nullptr && pTalker != nullptr)
            {
                float fRadius = TESPackage_GetPackageRadiusActorToRefTarget(pPackage, pStarted, false);
                BGSScene* pScene = (*reinterpret_cast<const ActorVtbl* const*>(apActor))->GetCurrentScene(apActor);
                AIProcess* pStartedProcess = pStarted->pCurrentProcess;
                if (pStartedProcess != nullptr)
                {
                    AIProcess* pTalkerProcess = pTalker->pCurrentProcess;
                    if (pTalkerProcess != nullptr)
                    {
                        // a talk package keeps the scene going; any other running package ends the dialogue
                        TESPackage* pCurrentPackage;
                        if (pStarted != apActor)
                            pCurrentPackage = pStartedProcess->CurrentPackage.pPackage;
                        else
                            pCurrentPackage = pTalkerProcess->CurrentPackage.pPackage;

                        if (pCurrentPackage != nullptr && pCurrentPackage->PackData.cPackType != 28)
                        {
                            if (pScene != nullptr)
                            {
                                unsigned int uiFlags = pScene->uiFlags;
                                if (TestFlag<5>(uiFlags) && TestFlag<2>(uiFlags))
                                    pScene->uiFlags = uiFlags | 0x100000;
                            }
                            (*reinterpret_cast<const ActorVtbl* const*>(apActor))->EndDialogue(apActor);
                        }
                        else if (pScene != nullptr && TestFlag<2>(pScene->uiFlags))
                        {
                            float fSandboxRange = fSandBoxExtraDialogueRange_uValue_str;
                            if (!(TESObjectREFR_GetDistanceSqFromReference(pStarted, pTalker, false, false, true) > fRadius * fRadius + fSandboxRange))
                            {
                                pScene->uiFlags &= ~4;
                            }
                            else if (Actor_DidPathingFail(pStarted))
                            {
                                pScene->uiFlags |= 0x100000;
                                (*reinterpret_cast<const ActorVtbl* const*>(apActor))->EndDialogue(apActor);
                            }
                        }
                    }
                }
            }
            else
            {
                (*reinterpret_cast<const ActorVtbl* const*>(apActor))->EndDialogue(apActor);
            }

            if (spstartedconversation.m_pObject != nullptr)
                spstartedconversation.m_pObject->DecRefCount();
            if (sptargettalker.m_pObject != nullptr)
                sptargettalker.m_pObject->DecRefCount();
        }
        else
        {
            (*reinterpret_cast<const ActorVtbl* const*>(apActor))->EndDialogue(apActor);
        }
    }

    if (ptarg.m_pObject != nullptr)
        ptarg.m_pObject->DecRefCount();
}
