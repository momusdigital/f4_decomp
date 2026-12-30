#include "f4_common.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSReadWriteLock.h"
#include "shared/HandleManager.h"
#include "BSTSingletonSDM.h"
#include "shared/BSSemaphore.h"
#include "BSExtraData.h"
#include "types/BaseExtraList.h"
#include "types/PositionPlayerEvent.h"
#include "enums/DETECTION_PRIORITY.h"

// src: PC_PDB_2019 (NiPointer<Actor>, the one member); the special members are the engine's usual intrusive
// reference counting, written out here.
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

// One entry of the handle manager's table. src: reasoned from GetSmartPointer.
struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870 (name and parameters). Body reasoned from that function. It is defined here,
    // not only declared, because the caller below is compiled differently when the compiler can see what it
    // does with the two references it is handed.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.iBits;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
            {
                if ((static_cast<uint32_t>(arSmartPointer.m_pObject->m_uiRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSTArray<ActorHandle, BSScrapArrayAllocator> ActorHandleScrapArray;

extern ActorHandle BSUntypedPointerHandle_21_5_hNull; // the null handle

// src: PC_PDB_2019 0x141b10930 and 0x141b10bf0
void BSReadWriteLock_LockForRead(BSReadWriteLock* apLock);   // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apLock);   // BSReadWriteLock::UnlockRead

// Holds a read lock for a scope. src: reasoned from 0x140dda220, where it is inlined.
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock()
    {
        if (pLock)
        {
            BSReadWriteLock_UnlockRead(pLock);
        }
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (name); three pointers wide, members unresolved.

// src: PC_PDB_2019 0x140080710
bool BaseExtraList_HasExtra(const BaseExtraList* apList, unsigned char aucType);   // BaseExtraList::HasExtra

// src: PC_PDB_2019 (name); the list and its lock at the offsets 0x140dda220 uses.
class ExtraDataList
{
public:
    bool HasType(unsigned char aucType) const
    {
        BSAutoReadLock locker(Lock);
        return BaseExtraList_HasExtra(&ExtraData, aucType);
    }

    void* pRefCountBase;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x14054d9b0, 0x140daa580 and 0x140e77d60
unsigned int BSTArray_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_TESScriptFunctions_Console_2(ActorHandleScrapArray* apArray, const ActorHandle& arHandle);   // BSTArray<...>::Add
int Actor_RequestDetectionLevel(Actor* apActor, Actor* apTarget, int aePriority);   // Actor::RequestDetectionLevel
void AIProcess_GetCommandingActor(const AIProcess* apProcess, ActorHandle* apResult);   // AIProcess::GetCommandingActor

inline bool TestBit(unsigned int auiFlags, unsigned int auiBit)
{
    return (auiFlags >> auiBit) & 1;
}

// Virtual slot 192 of Actor: whether the actor is dead. src: reasoned from 0x140dda220.
inline bool IsDead(const Actor* apActor, bool abNotEssential)
{
    typedef bool (*IsDeadFunction)(const Actor*, bool);
    return (*reinterpret_cast<IsDeadFunction* const*>(apActor))[192](apActor, abNotEssential);
}

// The actor commanding this one, or the null handle without a process. src: reasoned from 0x140dda220.
inline ActorHandle GetCommandingActor(const Actor* apActor)
{
    ActorHandle hResult;
    if (apActor->pCurrentProcess)
    {
        AIProcess_GetCommandingActor(apActor->pCurrentProcess, &hResult);
    }
    else
    {
        hResult = BSUntypedPointerHandle_21_5_hNull;
    }
    return hResult;
}

// Form type 0x41 is an actor. src: reasoned from 0x140dda220.
inline Actor* AsActor(TESForm* apForm)
{
    return apForm->cFormType == 0x41 ? static_cast<Actor*>(apForm) : 0;
}

namespace
{
    // src: PC_PDB_2019 (name). Members and the call operator are reasoned from 0x140dda220, where it is inlined:
    // every living, enabled, uncommanded high-process actor other than the criminal is asked to detect the
    // criminal (and the victim, when that is an actor) and is added to the responders.
    struct FindActorsToRespondToCrimeinHighListVisitor
    {
        bool operator()(const ActorHandle& ahActor)
        {
            NiPointer<Actor> spActor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
            Actor* pActor = spActor;
            if (pActor
                && (!TestBit(pActor->uiFlags, 1) || !pActor->spExtraList.pPtr->HasType(0xa9))
                && pActor->nLifeState != 3
                && !TestBit(*reinterpret_cast<const unsigned int*>(pActor->m_uFlags), 31)
                && pActor != pCriminal
                && !IsDead(pActor, false)
                && !TestBit(pActor->iFormFlags, 11)
                && GetCommandingActor(pActor) == BSUntypedPointerHandle_21_5_hNull
                && !TestBit(*reinterpret_cast<const unsigned int*>(pActor->m_uFlags), 26))
            {
                Actor_RequestDetectionLevel(pActor, pCriminal, DETECTION_PRIORITY_CRITICAL);
                if (AsActor(pVictim))
                {
                    Actor_RequestDetectionLevel(pActor, AsActor(pVictim), DETECTION_PRIORITY_CRITICAL);
                }
                BSTArray_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_TESScriptFunctions_Console_2(pResponders, ahActor);
            }

            return true;
        }

        ActorHandleScrapArray* pResponders;
        Actor* pCriminal;
        TESForm* pVictim;
    };
}


// src: PC_PDB_2019 (bases and members up to the high-process array, at their offsets)
class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    template <class Visitor>
    void ForHighProcessArray(Visitor& aVisitor) const;

private:
    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    ActorHandle hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;
};

// src: PC_PDB_2019 0x140dda220
template <>
void ProcessLists::ForHighProcessArray<FindActorsToRespondToCrimeinHighListVisitor>(FindActorsToRespondToCrimeinHighListVisitor& aVisitor) const
{
    // Q14: the visitor's answer is kept in a continue flag and tested in the loop condition; this visitor always
    // answers true, so no test is left, but the flag is what gives the game's code (the same form matches the
    // instances of this template at 0x1413bc0c0, 0x140c5bce0 and 0x141156890).
    bool bContinue = true;
    for (uint32_t uiIndex = 0; uiIndex < HighActorHandleArray.size && bContinue; ++uiIndex)
    {
        bContinue = aVisitor(static_cast<const ActorHandle*>(HighActorHandleArray.data)[uiIndex]);
    }
}
