#include "Actor.h"
#include "AIProcess.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "types/PackageLocation.h"

class PackageTarget;
class DialoguePackage;

// A returned handle occupies caller storage and the resolver receives its address.
template <class T> class TargetHandle : public BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> {
  public:
    TargetHandle() {}
    TargetHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &other) {
        this->iBits = other.iBits;
    }
    TargetHandle(const TargetHandle &other) { this->iBits = other.iBits; }
};
typedef TargetHandle<Actor> ActorHandle;
typedef TargetHandle<TESObjectREFR> ObjectRefHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

// The resolver receives a handle by address and fills the owning pointer.
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != nullptr;
}

// The resolver receives a handle by address and fills the owning pointer.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != nullptr;
}

// The resolver receives a handle by address and fills the owning pointer.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != nullptr;
}

// The resolver receives a handle by address and fills the owning pointer.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != nullptr;
}

__forceinline NiPointer<TESObjectREFR>
GetDialogueTarget(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &aHandle) {
    NiPointer<TESObjectREFR> spResult;
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spResult = static_cast<TESObjectREFR *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spResult->m_uiRefCount >> 11) != iIndex) {
            spResult = nullptr;
        }
    }
    return spResult;
}

class ActorTarget : public NiPointer<Actor> {
  public:
    ActorTarget(const ActorHandle &aHandle) { BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(aHandle, *this); }
};
inline NiPointer<Actor> GetFollower(const ActorHandle &hActor) {
    NiPointer<Actor> spFollower;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(hActor, spFollower);
    return spFollower;
}
class RefTarget : public NiPointer<TESObjectREFR> {
  public:
    RefTarget(const ObjectRefHandle &aHandle) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(aHandle, *this); }
};

inline Actor *AsActor(TESObjectREFR *ref) { return ref->cFormType == 0x41 ? static_cast<Actor *>(ref) : 0; }
inline bool IsDeleted(const TESObjectREFR *ref) { return ((ref->iFormFlags >> 21) & 1) != 0; }
inline void StopInteractingQuick(Actor *actor) {
    typedef void (*Fn)(Actor *);
    (*reinterpret_cast<Fn **>(actor))[246](actor);
}

// Each getter takes the object first and returns the address of the handle written to its second argument.
extern ActorHandle *DialoguePackage_GetTargetOfConversation(DialoguePackage *, ActorHandle *);
// GetIdleTarget writes directly into the caller's idle handle.
extern ObjectRefHandle *AIProcess_GetTarget(AIProcess *, ObjectRefHandle *);
// GetCurrentPackageTarget returns the handle buffer passed after the actor.
extern ObjectRefHandle *Actor_GetCurrentPackageTarget(Actor *, ObjectRefHandle *);
// GetTargReference returns a handle in caller storage before the const lookup.
class PackageTarget {
  public:
    ObjectRefHandle GetTargReference() const;
};



template <class T> struct TargetArray : BSTArray<T, BSTArrayHeapAllocator> {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() { return Iterator(!size ? 0 : static_cast<T *>(data)); }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(data) + size); }
    T &operator[](unsigned int auiIndex) { return static_cast<T *>(data)[auiIndex]; }
};

class BSAutoReadLock {
  public:
    BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock *pLock;
};

struct FollowerInfo {
    ActorHandle hActor;
    float fFollowDistance;
};

class ExtraFollower {
  public:
    char extraData[0x18];
    TargetArray<FollowerInfo> Followers;
};

class ExtraDataList {
  public:
    char listStorage[0x20];
    BSReadWriteLock Lock;
    BSReadWriteLock *QLock() { return &Lock; }
};

extern ExtraFollower *ExtraDataList_GetFollowerExtra(ExtraDataList *self);

class TESPackage {
  public:
    char packageHeader[0x24];
    unsigned char ucPackType;
    char packageSettings[0x38 - 0x25];
    PackageLocation *pLocation;
    PackageTarget *pTarget;
};

class DialoguePackage : public TESPackage {};
extern Actor *pPlayer_2;
// The process level is compared as a signed integer.
extern int Actor_GetProcessLevel(const Actor *self);
extern void AIProcess_RemoveAvoidPathingNode(AIProcess *self, const TESObjectREFR *apRef);
extern void AIProcess_RemoveSpokenToActor(AIProcess *self, Actor *apActor);
extern TESPackage *AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess *self);
extern ActorPackage *AIProcess_GetActorPackageThatIsRunning(AIProcess *self);
extern void Actor_EndInterruptPackage(Actor *self, bool bNotRunOnceDialogue);
extern TESPackage *Actor_GetCurrentPackage(const Actor *self);
extern TESObjectREFR *PackageLocation_GetLocReference(const PackageLocation *self);
extern void PackageLocation_SetLocReference(PackageLocation *self, TESObjectREFR *apRef);
extern void CombatController_RemoveTarget(CombatController *self, Actor *apActor);
extern bool Actor_IsinDialogue(Actor *self);
extern bool TESPackage_GetIsCreated(TESPackage *self);
extern void AIProcess_ClearCurrentPackage(AIProcess *self, Actor &arActor);
extern void AIProcess_ClearRunOncePackage(AIProcess *self, Actor &arActor);
extern void AIProcess_SetGreetingFlag(AIProcess *self, bool abFlag);
extern void AIProcess_ClearMovementStopped(AIProcess *self);
extern void AIProcess_ClearObjectFromAcquireList_TESObjectREFR(AIProcess *self, TESObjectREFR *apRef);

inline void ClearPackageLocation(TESPackage *apPackage, TESObjectREFR *apRef) {
    if (apPackage && apPackage->pLocation && PackageLocation_GetLocReference(apPackage->pLocation) == apRef)
        PackageLocation_SetLocReference(apPackage->pLocation, 0);
}

inline void EndTargetedPackage(Actor *apActor, AIProcess *apProcess) {
    if (Actor_IsinDialogue(apActor)) {
        StopInteractingQuick(apActor);
    } else if (TESPackage_GetIsCreated(Actor_GetCurrentPackage(apActor))) {
        Actor_EndInterruptPackage(apActor, false);
    } else {
        AIProcess_ClearCurrentPackage(apProcess, *apActor);
        AIProcess_ClearRunOncePackage(apProcess, *apActor);
    }
}

class ProcessLists {
  public:
    void NullOutTargetRef(TESObjectREFR *apRef, bool abDeleted);

    char processState[0xa0];
    TargetArray<ActorHandle> *AllProcessArrays[4];
    char actorLists[0x168 - 0xc0];
    TargetArray<ObjectRefHandle> TempShouldMoveArray;
};

// src: PC_PDB_2019 0x140f07230
void ProcessLists::NullOutTargetRef(TESObjectREFR *apRef, bool abDeleted) {
    for (TargetArray<ActorHandle> *pArray : AllProcessArrays) {
        if (!pArray)
            continue;
        for (ActorHandle hactor : *pArray) {
            NiPointer<Actor> spactor;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hactor, spactor);
            if (spactor && !IsDeleted(spactor)) {
                TargetArray<FollowerInfo> *pFollowers = 0;
                BSAutoReadLock lock(pPlayer_2->spExtraList.pPtr->QLock());
                unsigned int uiFollower = 0;
                ExtraFollower *pExtra = ExtraDataList_GetFollowerExtra(spactor->spExtraList.pPtr);
                if (pExtra)
                    pFollowers = &pExtra->Followers;
                while (spactor) {
                    AIProcess *pProcess = spactor->pCurrentProcess;
                    if (!pProcess) {
                        spactor = nullptr;
                        continue;
                    }
                    if (Actor_GetProcessLevel(spactor) < 2) {
                        AIProcess_RemoveAvoidPathingNode(pProcess, apRef);
                        if (AsActor(apRef))
                            AIProcess_RemoveSpokenToActor(pProcess, static_cast<Actor *>(apRef));
                        TESPackage *pRunOnce = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(pProcess);
                        if (pRunOnce) {
                            ActorPackage *pRunning = AIProcess_GetActorPackageThatIsRunning(pProcess);
                            if (pRunning) {
                                RefTarget sppactarget(pRunning->hTarget);
                                if (sppactarget == apRef)
                                    Actor_EndInterruptPackage(spactor, false);
                            } else if (pRunOnce->ucPackType == 0x1c) {
                                ActorHandle hDialogue;
                                ActorTarget sptargetactor(
                                    *DialoguePackage_GetTargetOfConversation(static_cast<DialoguePackage *>(pRunOnce), &hDialogue));
                                if (sptargetactor == apRef)
                                    StopInteractingQuick(spactor);
                            }
                        }
                    }
                    if (abDeleted) {
                        ClearPackageLocation(Actor_GetCurrentPackage(spactor), apRef);
                        ClearPackageLocation(pProcess->CurrentPackage.pPackage, apRef);
                    }
                    if (spactor->pCombatController)
                        CombatController_RemoveTarget(spactor->pCombatController, static_cast<Actor *>(apRef));
                    ObjectRefHandle hIdle;
                    RefTarget spidletarget(*AIProcess_GetTarget(pProcess, &hIdle));
                    TESPackage *pRunOnce = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(pProcess);
                    ObjectRefHandle hCurrent;
                    RefTarget sptarget(*Actor_GetCurrentPackageTarget(spactor, &hCurrent));
                    bool bTargeted =
                        sptarget == apRef || (pRunOnce && pRunOnce->pTarget &&
                                              RefTarget(pRunOnce->pTarget->GetTargReference()) == apRef);
                    if (bTargeted)
                        EndTargetedPackage(spactor, pProcess);
                    if (pFollowers && uiFollower < pFollowers->size) {
                        spactor = GetFollower((*pFollowers)[uiFollower].hActor);
                        ++uiFollower;
                    } else {
                        spactor = nullptr;
                    }
                }
            }
        }
    }
    for (ObjectRefHandle href : TempShouldMoveArray) {
        unsigned int uiFollower = 0;
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(href, spref);
        if (spref && !IsDeleted(spref)) {
            Actor *pActor = AsActor(spref);
            if (pActor) {
                BSAutoReadLock lock(pActor->spExtraList.pPtr->QLock());
                ExtraFollower *pExtra = ExtraDataList_GetFollowerExtra(pActor->spExtraList.pPtr);
                TargetArray<FollowerInfo> *pFollowers = pExtra ? &pExtra->Followers : 0;
                do {
                    AIProcess *pProcess = pActor->pCurrentProcess;
                    if (GetDialogueTarget(pActor->hDialogueItemTarget) == apRef) {
                        pActor->hDialogueItemTarget = BSUntypedPointerHandle_21_5_hNull;
                        if (pProcess) {
                            AIProcess_SetGreetingFlag(pProcess, false);
                            AIProcess_ClearMovementStopped(pProcess);
                        }
                    }
                    if (!pProcess)
                        break;
                    AIProcess_ClearObjectFromAcquireList_TESObjectREFR(pProcess, apRef);
                    ClearPackageLocation(Actor_GetCurrentPackage(pActor), apRef);
                    ClearPackageLocation(pProcess->CurrentPackage.pPackage, apRef);
                    if (pActor->pCombatController)
                        CombatController_RemoveTarget(pActor->pCombatController, static_cast<Actor *>(apRef));
                    TESPackage *pRunOnce = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(pProcess);
                    ObjectRefHandle hCurrent;
                    bool bTargeted = RefTarget(*Actor_GetCurrentPackageTarget(pActor, &hCurrent)) == apRef ||
                                     (pRunOnce && pRunOnce->pTarget &&
                                      RefTarget(pRunOnce->pTarget->GetTargReference()) == apRef);
                    if (bTargeted)
                        EndTargetedPackage(pActor, pProcess);
                    if (!pFollowers || uiFollower >= pFollowers->size)
                        break;
                    pActor = GetFollower((*pFollowers)[uiFollower].hActor);
                    ++uiFollower;
                } while (pActor);
            }
        }
    }
}
