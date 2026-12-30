#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;   // the invalid handle
extern float fAISocialTimerForConversationsMax_uValue_str;
extern float fAISocialTimerForConversationsMin_uValue_str;

class CombatFormulas
{
public:
    static float GetRandomBetween(float afMin, float afMax);
};


// One slot of the global reference handle table (names are reasoned).
struct HandleEntry
{
    uint32_t uiBits;             // 0x0 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // 0x8
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // the handle table of HandleManager

enum
{
    HANDLE_INDEX_MASK = (1u << 21) - 1,
    HANDLE_AGE_MASK = ((1u << 5) - 1) << 21,
    HANDLE_IN_USE_BIT = 1u << 26
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of each form per type.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & HANDLE_INDEX_MASK;
            uint32_t uiAge = uiHandle & HANDLE_AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & HANDLE_IN_USE_BIT) || (rEntry.uiBits & HANDLE_AGE_MASK) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
                                NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & HANDLE_INDEX_MASK;
            uint32_t uiAge = uiHandle & HANDLE_AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & HANDLE_IN_USE_BIT) || (rEntry.uiBits & HANDLE_AGE_MASK) != uiAge
                || (aspObject->m_uiRefCount >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

// The high-process fields this visitor uses (names are reasoned).
struct HighProcessData
{
    unsigned char pad_0000[0x384];
    float fRandomDialogueTimer;            // 0x384
    ActorHandle hRandomDialogueTarget;     // 0x388
    unsigned char pad_038c[0xb4];
    ActorHandle hDialoguePartner;          // 0x440
    unsigned char pad_0444[0x14d];
    bool bInRandomDialogue;                // 0x591
};

class ProcessLists
{
public:
    unsigned char pad_0000[0x40];
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;   // 0x40

    template <class Visitor>
    void ForHighProcessArray(Visitor& aVisitor) const;
};

namespace
{
namespace RandomDialogueStoryEventProcessor
{
struct VisitHighProcesses
{
    ActorHandle hSpeaker;   // 0x0
    bool bStart;            // 0x4

    static uint32_t GetDialogueTarget(const AIProcess* apProcess)
    {
        return apProcess->pHigh ? apProcess->pHigh->hRandomDialogueTarget.iBits : 0xffffffff;
    }

    static const ActorHandle& GetDialoguePartner(const AIProcess* apProcess)
    {
        return apProcess->pHigh ? apProcess->pHigh->hDialoguePartner : BSUntypedPointerHandle_21_5_hNull;
    }

    bool operator()(ActorHandle ahActor)
    {
        bool bContinue = true;
        NiPointer<Actor> spActor;
        ActorHandleManager::GetSmartPointer(ahActor, spActor);
        if (spActor && spActor->pCurrentProcess)
        {
            AIProcess* pProcess = spActor->pCurrentProcess;
            if (GetDialogueTarget(pProcess)== hSpeaker.iBits)
            {
                const ActorHandle hPartner(GetDialoguePartner(pProcess));
                NiPointer<Actor> spPartner;
                ActorHandleManager::GetSmartPointer(hPartner, spPartner);
                if (spPartner && spPartner->pCurrentProcess)
                {
                    const ActorHandle hPartnerTarget(GetDialoguePartner(spPartner->pCurrentProcess));
                    NiPointer<Actor> spPartnerTarget;
                    ActorHandleManager::GetSmartPointer(hPartnerTarget, spPartnerTarget);
                    if (bStart)
                    {
                        if (GetDialogueTarget(spPartner->pCurrentProcess)== hSpeaker.iBits)
                        {
                            spPartner->uiFlags |= 0x10;
                            AIProcess* pPartnerProcess = spPartner->pCurrentProcess;
                            float fTimer = CombatFormulas::GetRandomBetween(fAISocialTimerForConversationsMin_uValue_str, fAISocialTimerForConversationsMax_uValue_str);
                            if (pPartnerProcess->pHigh)
                                pPartnerProcess->pHigh->fRandomDialogueTimer = fTimer;
                        }
                    }
                    else
                    {
                        if (GetDialogueTarget(spPartner->pCurrentProcess)== hSpeaker.iBits)
                        {
                            spPartner->uiFlags &= ~0x10;
                            if (spPartner->pCurrentProcess->pHigh)
                                spPartner->pCurrentProcess->pHigh->bInRandomDialogue = false;
                            const ActorHandle hOther(GetDialoguePartner(spPartner->pCurrentProcess));
                            NiPointer<Actor> spOther;
                            ActorHandleManager::GetSmartPointer(hOther, spOther);
                            if (spOther)
                            {
                                spOther->uiFlags &= ~0x10;
                                if (spOther->pCurrentProcess->pHigh)
                                    spOther->pCurrentProcess->pHigh->bInRandomDialogue = false;
                            }
                        }
                    }
                    if (spPartner->pCurrentProcess->pHigh)
                        spPartner->pCurrentProcess->pHigh->hRandomDialogueTarget.iBits = 0xffffffff;
                }
                if (pProcess->pHigh)
                    pProcess->pHigh->hRandomDialogueTarget.iBits = 0xffffffff;
                float fTimer = CombatFormulas::GetRandomBetween(fAISocialTimerForConversationsMin_uValue_str, fAISocialTimerForConversationsMax_uValue_str);
                if (pProcess->pHigh)
                    pProcess->pHigh->fRandomDialogueTimer = fTimer;
                bContinue = false;
            }
        }
        return bContinue;
    }
};
}   // namespace RandomDialogueStoryEventProcessor
}   // namespace

// src: PC_PDB_2019 0x140e67e10
template <>
void ProcessLists::ForHighProcessArray<RandomDialogueStoryEventProcessor::VisitHighProcesses>(
    RandomDialogueStoryEventProcessor::VisitHighProcesses& aVisitor) const
{
    bool bContinue = true;
    for (uint32_t i = 0; i < HighActorHandleArray.size && bContinue; ++i)
        bContinue = aVisitor(static_cast<const ActorHandle*>(HighActorHandleArray.data)[i]);
}
