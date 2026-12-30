#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "Actor.h"
#include "AIProcess.h"
#include "SEX.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
template<class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* object) {
        if (m_pObject != object) {
            T* old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned bits = aHandle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<TESObjectREFR*>(entry.spPointer.m_pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) ||
            (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
enum SIT_SLEEP_STATE { SS_SITTING = 3, SS_SLEEPING = 7 };

class TESObjectCELL {
public:
    char cellData[0x44];
    unsigned char cellState;
};

struct ReferenceMethods {
    void *inherited[140];
    void *(*Get3D)(TESObjectREFR *);
};
struct ActorMethods {
    void *inherited[145];
    TESRace *(*GetRace)(Actor *);
    void *actorMethods[59];
    void (*UseFurniture)(Actor *, TESObjectREFR *, unsigned);
};
struct StateMethods {
    void *inherited[35];
    void (*SetSitSleepState)(ActorState *, int);
};

extern bool Actor_IsPathing(const Actor *);
extern bool TESObjectREFR_IsFurniture(const TESObjectREFR *);
extern bool TESObjectREFR_Util_ExistInSameSpace(const TESObjectREFR *, const TESObjectREFR *, bool);
extern bool TESObjectREFR_IsAnOwner(const TESObjectREFR *, const Actor *, bool, bool);
extern unsigned AIProcess_GetFurnitureMarkerID(const AIProcess *);
extern bool TESObjectREFR_IsPerch(const TESObjectREFR *);
extern unsigned TESObjectREFR_SetFirstFreeMarkerUsed(TESObjectREFR *, Actor &, bool);
extern SEX Actor_GetSex(const Actor *);
extern bool TESObjectREFR_SetMarkerReserved(TESObjectREFR *, unsigned, Actor *, bool, bool);
extern void AIProcess_SetSitSleepState(AIProcess *, Actor *, SIT_SLEEP_STATE);

// The handle getters return the address of the caller's result object in the second argument.
extern ActorHandle *Actor_GetActorHandle(Actor *, ActorHandle *);
extern ActorHandle *TESObjectREFR_GetMarkerUser(const TESObjectREFR *, ActorHandle *, unsigned, bool);
// Both setters receive an address of a fresh handle copy in the third argument.
extern void AIProcess_SetFurniture(AIProcess *, Actor &, ObjectRefHandle *);
extern void AIProcess_SetTarget(AIProcess *, Actor *, ObjectRefHandle *);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    struct IteratorBase { ~IteratorBase() {} };
    struct Iterator : IteratorBase {
        T *p;
        Iterator(T *p) : p(p) {}
        Iterator &operator++() { ++p; return *this; }
        T &operator*() const { return *p; }
        bool operator!=(const Iterator &rhs) const { return p != rhs.p; }
    };
    Iterator begin() { return Iterator(!size ? 0 : static_cast<T *>(data)); }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(data) + size); }
    __forceinline BSScrapArray() {}
    __forceinline ~BSScrapArray() {
        if (data) {
            T *item = static_cast<T *>(data);
            unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                item[i].~T();
            Deallocate();
            size = 0;
        }
    }
};

namespace InteractionUtils {
struct MarkerData {
    unsigned uiIndex;
    BSScrapArray<unsigned> entries;
};
bool GetAllAvailableExitPoints(const TESObjectREFR &arInteractingObject, const TESRace &arInteractingRace, SEX aInteractingSex, bool abForPlayer, bool abCollideWithPlayer, TESObjectREFR &arInteractionObject, BSScrapArray<MarkerData> &arMarkerDataA);
}

// The current handle returns through a caller-owned slot in the second argument.
extern ObjectRefHandle *AIProcess_GetCurrentFurniture(const AIProcess *, ObjectRefHandle *);

class TESPackage;
struct AITargetContext {
    Actor *pActor;
    TESPackage *pPackage;
};

class IAITarget {
public:
    virtual ~IAITarget();
    virtual void vfp1(); virtual void vfp2(); virtual void vfp3();
    // The virtual getter writes its result to a handle before the context argument.
    virtual ObjectRefHandle *GetTargetHandle(ObjectRefHandle *, const AITargetContext &arContext) const;
    virtual void vfp5(); virtual void vfp6(); virtual void vfp7();
    virtual bool HasMoreTargets();
    virtual void NextTarget();
};

static inline bool IsDisabled(TESObjectREFR *ref) { return ((ref->iFormFlags >> 11) & 1) != 0; }

struct SleepExecState {
    virtual ~SleepExecState();
    IAITarget *pTarget;
    char targetState[16];
    bool bSleep;
};

struct BGSProcessParams {
    Actor *pActor;
    TESPackage *pPackage;
    char packageData[36];
    bool bLoadIntoFurniture;
};

class BGSProcessContext {
public:
    BGSProcessParams *pPackageContext;
    SleepExecState *pExecState;
    void SetNodeFailed();
};

extern Actor *TESObjectREFR_pPlayerRefr;

class BGSProcedureSleep {
public:
    virtual ~BGSProcedureSleep();
    virtual void vfq1();
    virtual void vfq2();
    virtual void vfq3();
    virtual void vfq4();
    virtual void vfq5();
    virtual void vfq6();
    virtual void vfq7();
    virtual void vfq8();
    virtual void InitExecState(BGSProcessContext &arContext) const;
    virtual void InitActorAnimPose(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406ff710
void BGSProcedureSleep::InitActorAnimPose(BGSProcessContext &arContext) const {
    SleepExecState *pExecState = arContext.pExecState;
    if (!arContext.pPackageContext->bLoadIntoFurniture)
        return;
    if (!pExecState->pTarget)
        InitExecState(arContext);
    IAITarget *pTarget = pExecState->pTarget;
    Actor *pActor = arContext.pPackageContext->pActor;
    AIProcess *pProcess = pActor->pCurrentProcess;
    if (!pTarget || Actor_IsPathing(pActor) || !pProcess)
        return;
    TESPackage *pPackage = arContext.pPackageContext->pPackage;
    AITargetContext targContext = { pActor, pPackage };
    ObjectRefHandle hfurniture;
    pExecState->pTarget->GetTargetHandle(&hfurniture, targContext);
    NiPointer<TESObjectREFR> spfurniture;
    for (;;) {
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hfurniture, spfurniture);
        bool bMore = pExecState->pTarget->HasMoreTargets();
        TESObjectREFR *pFurniture = spfurniture.m_pObject;
        if (pFurniture && TESObjectREFR_IsFurniture(pFurniture) && !IsDisabled(pFurniture) &&
            TESObjectREFR_Util_ExistInSameSpace(pFurniture, pActor, false) && TESObjectREFR_IsAnOwner(pFurniture, pActor, true, false)) {
            TESObjectCELL *pCell = pFurniture->pParentCell;
            unsigned iMarker = (unsigned)-1;
            bool bOccupied = false;
            if ((*reinterpret_cast<ReferenceMethods **>(pFurniture))->Get3D(pFurniture) || (pCell && pCell->cellState >= 2)) {
                bOccupied = true;
                ObjectRefHandle hCurrent;
                ActorHandle actorHandle, user;
                if (*AIProcess_GetCurrentFurniture(pProcess, &hCurrent) == hfurniture &&
                    *TESObjectREFR_GetMarkerUser(pFurniture, &user, AIProcess_GetFurnitureMarkerID(pProcess), false) == *Actor_GetActorHandle(pActor, &actorHandle)) {
                    iMarker = AIProcess_GetFurnitureMarkerID(pProcess);
                    if (iMarker != (unsigned)-1)
                        goto found; // An occupied marker skips the reservation search.
                }
            }
            if (TESObjectREFR_IsPerch(pFurniture) == true) {
                Actor &actor = *arContext.pPackageContext->pActor;
                iMarker = TESObjectREFR_SetFirstFreeMarkerUsed(pFurniture, actor, true);
            } else {
                BSScrapArray<InteractionUtils::MarkerData> markerDataA;
                TESRace *pRace = (*reinterpret_cast<ActorMethods **>(pActor))->GetRace(pActor);
                if (pRace && InteractionUtils::GetAllAvailableExitPoints(
                        *pActor, *pRace, Actor_GetSex(pActor), pActor == TESObjectREFR_pPlayerRefr,
                        false, *pFurniture, markerDataA)) {
                    for (InteractionUtils::MarkerData &markerData : markerDataA) {
                        if (TESObjectREFR_SetMarkerReserved(pFurniture, markerData.uiIndex, pActor, true, false)) {
                            iMarker = markerData.uiIndex;
                            break;
                        }
                    }
                }
            }
            if (iMarker != (unsigned)-1) {
            found:
                if (bOccupied)
                    (*reinterpret_cast<StateMethods **>(static_cast<ActorState *>(pActor)))->SetSitSleepState(pActor, 0);
                ObjectRefHandle furniture = hfurniture;
                AIProcess_SetFurniture(pProcess, *pActor, &furniture);
                ObjectRefHandle target = hfurniture;
                AIProcess_SetTarget(pProcess, pActor, &target);
                if (bOccupied)
                    (*reinterpret_cast<ActorMethods **>(pActor))->UseFurniture(pActor, pFurniture, iMarker);
                else
                    AIProcess_SetSitSleepState(pActor->pCurrentProcess, pActor, pExecState->bSleep ? SS_SLEEPING : SS_SITTING);
                return;
            }
        }
        if (!bMore) {
            arContext.SetNodeFailed();
            return;
        }
        pExecState->pTarget->NextTarget();
        ObjectRefHandle next;
        hfurniture = *pExecState->pTarget->GetTargetHandle(&next, targContext);
    }
}
