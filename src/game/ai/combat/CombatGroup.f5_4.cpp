// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "Actor.h"
#include "NiPointer.h"
#include "AITimer.h"
#include "Setting.h"
#include "shared/BSTArrayIteratorBase.h"
#include "types/CombatBlackboard.h"
#include "types/CombatGroupDetectionListener.h"

// @f4 0x14102e5f0  game/ai/combat/CombatGroup.cpp:3754
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#define BSSCRAPARRAY_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

static inline void SetActor(Actor *&slot, Actor *actor) {
    if (slot != actor) {
        Actor *old = slot;
        if (actor)
            actor->IncRefCount();
        slot = actor;
        if (old)
            old->DecRefCount();
    }
}

// The output is the first field of CombatHandlePtr. Use its owning Actor*
// slot directly because both copies increment the count before storing either
// field. The smart pointer copy constructor stores the pointer first.
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, Actor *&spSmartPointerOut) {
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        SetActor(spSmartPointerOut, static_cast<Actor *>(entry.pObject));
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != iAge ||
                (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            SetActor(spSmartPointerOut, 0);
        }
    } else {
        SetActor(spSmartPointerOut, 0);
    }
    return spSmartPointerOut != 0;
}

// The two actor member calls pass the actor first.
extern bool Actor_IsFleeing(Actor* self);
extern float Actor_GetDamagePerSecond(Actor* self, Actor* apTarget);

template <class T> class CombatHandlePtr {
public:
    T* reference;
    T* actor;
    explicit CombatHandlePtr(ActorHandle aHandle) : reference(0) {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(aHandle, reference);
        actor = reference;
    }
    CombatHandlePtr(const CombatHandlePtr& other) {
        if (other.reference)
            other.reference->IncRefCount();
        reference = other.reference;
        actor = other.actor;
    }
    ~CombatHandlePtr() {
        if (reference)
            reference->DecRefCount();
    }
    operator bool() const { return actor != 0; }
};

class CombatActor {
public:
    ActorHandle hActor;
    float fWeightedDPS;
    float fCombatStrength;
    unsigned uiFlags;
    void SetQueued(bool abQueued) {
        if (abQueued)
            uiFlags |= 1;
        else
            uiFlags &= ~1u;
    }
    bool IsQueued() const { return (uiFlags & 1) != 0; }
};
class CombatMember : public CombatActor {
public:
    NiPointer<class CombatCluster> spCluster;
};
class CombatTarget : public CombatActor {
public:
    char targetState[0xc0];
};

template <class T> class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    T *current;
    BSTArrayIterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    BSTArrayIterator &operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator &other) const { return current != other.current; }
};

template<class T, class A>
inline BSTArrayIterator<T> begin(const BSTArray<T, A> &array) {
    T *first = 0;
    if (array.size)
        first = static_cast<T *>(array.data);
    return BSTArrayIterator<T>(first);
}
template<class T, class A>
inline BSTArrayIterator<T> end(const BSTArray<T, A> &array) {
    T *last;
    if (!array.size)
        last = 0;
    else
        last = static_cast<T *>(array.data) + array.size;
    return BSTArrayIterator<T>(last);
}

// The array base is constructed and destroyed separately from the scrap allocation.
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned reserve) {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, reserve, sizeof(T));
    }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    BSTArrayIterator<T> begin() const {
        return BSTArrayIterator<T>(!size ? 0 : static_cast<T*>(data));
    }
    BSTArrayIterator<T> end() const {
        return BSTArrayIterator<T>(!size ? 0 : static_cast<T*>(data) + size);
    }
    T& operator[](unsigned i) const { return static_cast<T*>(data)[i]; }
};

struct CombatStrengthActorData {
    CombatActor* pCombatActor;
    Actor* pActor;
    float fHealth;
    bool UpdateCombatStrengthInline(const BSScrapArray<CombatStrengthActorData>& arTargetArray, float afTotalHealth,
                                    bool abQueueUpdate) const {
        pCombatActor->SetQueued(abQueueUpdate && pCombatActor->fWeightedDPS >= 0.0f);
        if (!pCombatActor->IsQueued()) {
            pCombatActor->fWeightedDPS = 0.0f;
            for (const CombatStrengthActorData& target : arTargetArray) {
                float fDPS = Actor_GetDamagePerSecond(pActor, target.pActor);
                pCombatActor->fWeightedDPS += fDPS * target.fHealth;
            }
            pCombatActor->fWeightedDPS /= afTotalHealth;
            pCombatActor->fCombatStrength = pCombatActor->fWeightedDPS * fHealth;
        }
        return pCombatActor->IsQueued();
    }
};
// The first pass calls the update out of line with the data record first.
// The other three passes perform the same calculation inside the loop.
extern bool CombatStrengthActorData_UpdateCombatStrength(const CombatStrengthActorData* self, const BSScrapArray<CombatStrengthActorData>& arTargetArray,
                          float afTotalHealth, bool abQueueUpdate);
// Both Add calls take the array first, followed by an element pointer
// and an owning copy of the resolved handle.
extern unsigned BSTArray_Add_CombatMember(BSScrapArray<CombatStrengthActorData>* self, CombatMember* aP0,
                              CombatHandlePtr<Actor> aP1);
extern unsigned BSTArray_Add_CombatTarget(BSScrapArray<CombatStrengthActorData>* self, CombatTarget* aP0,
                              CombatHandlePtr<Actor> aP1);

extern float AITimer_fTimer;
static inline bool IsFinished(const AITimer &timer) { return AITimer_fTimer - timer.fStartTime >= timer.fTargetTime; }
static inline bool IsStarted(const AITimer &timer) { return timer.fTargetTime > -3.402823466e+38F; }
static inline void Start(AITimer &timer, float duration) {
    timer.fStartTime = AITimer_fTimer;
    timer.fTargetTime = duration;
}
extern Setting fCombatGroupCombatStrengthUpdateTimeLimit;
extern Setting fCombatGroupCombatStrengthUpdateTime;
extern float BSPrecisionTimer_fFrequencyMS;
extern int64_t BSPrecisionTimer_GetTimer();

class CombatGroup {
public:
    unsigned uiGroupID;
    unsigned uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    NiPointer<CombatGroupDetectionListener> spDetectionListener;
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;
    AITimer CombatStrengthTimer;
    AITimer UpdateTimer;
    AITimer CombatMusicUpdateTimer;
    AITimer StealthPointUpdateTimer;
    CombatBlackboard* pCombatBlackboard;
    float fMemberTotalHealth;
    float fMemberWeightedDPS;
    float fMemberCombatStrength;
    float fTargetTotalHealth;
    float fTargetWeightedDPS;
    float fTargetCombatStrength;
    void UpdateCombatStrength();
};

// src: PC_PDB_2019 0x14102e5f0
void CombatGroup::UpdateCombatStrength() {
    if (!IsFinished(CombatStrengthTimer))
        return;
    fMemberTotalHealth = 0.0f;
    fMemberWeightedDPS = 0.0f;
    fMemberCombatStrength = 0.0f;
    fTargetTotalHealth = 0.0f;
    fTargetWeightedDPS = 0.0f;
    fTargetCombatStrength = 0.0f;
    BSScrapArray<CombatStrengthActorData> memberDataArray(MemberArray.size);
    BSScrapArray<CombatStrengthActorData> targetDataArray(TargetArray.size);
    for (CombatMember& member : MemberArray) {
        CombatHandlePtr<Actor> pActor(member.hActor);
        if (pActor && !Actor_IsFleeing(pActor.actor)) {
            unsigned uiIndex = BSTArray_Add_CombatMember(&memberDataArray, &member, pActor);
            fMemberTotalHealth += memberDataArray[uiIndex].fHealth;
        }
    }
    for (CombatTarget& target : TargetArray) {
        CombatHandlePtr<Actor> pActor(target.hActor);
        if (pActor && !Actor_IsFleeing(pActor.actor)) {
            unsigned uiIndex = BSTArray_Add_CombatTarget(&targetDataArray, &target, pActor);
            fTargetTotalHealth += targetDataArray[uiIndex].fHealth;
        }
    }
    if (fTargetTotalHealth > 0.0f) {
        float fTimeLimit = fCombatGroupCombatStrengthUpdateTimeLimit.uValue.f;
        int64_t iStart = BSPrecisionTimer_GetTimer();
        int64_t iLimit = static_cast<int64_t>(BSPrecisionTimer_fFrequencyMS * fTimeLimit);
        unsigned uiQueued = 0;
        if (IsStarted(CombatStrengthTimer)) {
            for (CombatStrengthActorData& data : memberDataArray)
                uiQueued += CombatStrengthActorData_UpdateCombatStrength(&data, targetDataArray, fTargetTotalHealth, true);
            for (CombatStrengthActorData& data : targetDataArray)
                uiQueued += data.UpdateCombatStrengthInline(memberDataArray, fMemberTotalHealth, true);
            Start(CombatStrengthTimer, uiQueued ? -3.402823466e+38F : fCombatGroupCombatStrengthUpdateTime.uValue.f);
        }
        if (!IsStarted(CombatStrengthTimer)) {
            if (!uiQueued || BSPrecisionTimer_GetTimer() - iStart <= iLimit) {
                bool bTimeUp = false;
                for (unsigned i = 0; i < memberDataArray.size && !bTimeUp; ++i) {
                    if (memberDataArray[i].pCombatActor->IsQueued()) {
                        memberDataArray[i].UpdateCombatStrengthInline(targetDataArray, fTargetTotalHealth, false);
                        bTimeUp = BSPrecisionTimer_GetTimer() - iStart > iLimit;
                    }
                }
                for (unsigned i = 0; i < targetDataArray.size && !bTimeUp; ++i) {
                    if (targetDataArray[i].pCombatActor->IsQueued()) {
                        targetDataArray[i].UpdateCombatStrengthInline(memberDataArray, fMemberTotalHealth, false);
                        bTimeUp = BSPrecisionTimer_GetTimer() - iStart > iLimit;
                    }
                }
                Start(CombatStrengthTimer, bTimeUp ? -3.402823466e+38F : fCombatGroupCombatStrengthUpdateTime.uValue.f);
            }
        }
    } else {
        Start(CombatStrengthTimer, fCombatGroupCombatStrengthUpdateTime.uValue.f);
    }
    fMemberWeightedDPS = 0.0f;
    fMemberCombatStrength = 0.0f;
    for (CombatMember& member : MemberArray) {
        CombatHandlePtr<Actor> pActor(member.hActor);
        if (pActor && !Actor_IsFleeing(pActor.actor)) {
            fMemberWeightedDPS += member.fWeightedDPS;
            fMemberCombatStrength += member.fCombatStrength;
        }
    }
    fTargetWeightedDPS = 0.0f;
    fTargetCombatStrength = 0.0f;
    for (CombatTarget& target : TargetArray) {
        CombatHandlePtr<Actor> pActor(target.hActor);
        if (pActor && !Actor_IsFleeing(pActor.actor)) {
            fTargetWeightedDPS += target.fWeightedDPS;
            fTargetCombatStrength += target.fCombatStrength;
        }
    }
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
