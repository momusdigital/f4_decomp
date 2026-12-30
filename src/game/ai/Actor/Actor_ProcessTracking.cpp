#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "Actor.h"
#include "Setting.h"
#include "AIProcess.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "BSReadWriteLock.h"
#include "BSFaceGenAnimationData.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "types/ActorKnowledge.h"
#include "types/BGSScene.h"
#include "types/BGSStoryEventManager.h"
#include "types/BSPathingFaceTarget.h"
#include "types/PlayerCamera.h"
#include "types/UI.h"
#include "enums/DETECTION_PRIORITY.h"
#include "enums/FALLOUT_BEHAVIORS.h"

class bhkCharacterController;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

// Only the slots used in the tracking pass are named.
struct ActorVirtuals {
    void* slots000[0x4e];
    bool (*IsTalking)(const TESObjectREFR*); // slot 0x4e (+0x270)
    void* slots278[0xd];
    BGSScene* (*GetCurrentScene)(const TESObjectREFR*); // slot 0x5c (+0x2e0)
    void* slots2e8[0x1e];
    NiPoint3* (*GetLookingAtLocation)(const TESObjectREFR*,
                                      NiPoint3*); // slot 0x7b (+0x3d8), result through the hidden pointer
    void* slots3e0[0x10];
    NiAVObject* (*Get3D)(const TESObjectREFR*); // slot 0x8c (+0x460)
    void* slots468[0x33];
    bool (*IsDead)(const Actor*, bool); // slot 0xc0 (+0x600)
};
inline const ActorVirtuals* Virtuals(const TESObjectREFR* apRef) {
    return *reinterpret_cast<const ActorVirtuals* const*>(apRef);
}

struct IMovementStateVirtuals {
    void* slots00[0xd];
    float (*DoGetMovementLength)(const IMovementState*); // slot 0xd (+0x68)
};
struct AnimationGraphVirtuals {
    void* slots00[0x15];
    bool (*GetGraphVariableImplBool)(const IAnimationGraphManagerHolder*, const BSFixedString&,
                                     bool&); // slot 0x15 (+0xa8)
};
struct MovementControllerVirtuals {
    void* slots00[3];
    void* (*GetInterfaceByName)(MovementControllerNPC*, const BSFixedString&); // slot 3 (+0x18)
};
struct MovementInterfaceVirtuals {
    void* slots00[1];
    BSPathingFaceTarget* (*GetFaceTarget)(void*); // slot 1 (+0x8)
};

struct RACE_DATA {
    float fHeight[2];    // 0x0
    NiPoint3 kWeight[2]; // 0x8
    unsigned int iFlags; // 0x20 (the flag test uses a logical shift)
    float fAccelerate;   // 0x24
    float fDecelerate;   // 0x28
    int eRaceSize;       // 0x2c
};
class TESRace {
  public:
    bool AllowsHeadTracking() const { return (Data.iFlags >> 15) & 1; }
    char baseAndComponents[0x180];
    RACE_DATA Data; // 0x180
};
class TESPackage {
  public:
    char baseForm[0x20];
    unsigned int iPackFlags; // 0x20
    char cPackType;          // 0x24
};
class bhkCharacterController {
  public:
    char state[0x37c];
    float fLODDistance; // 0x37c
};
class DetectionState {
  public:
    char state[0x4c];
    short sLevel;     // 0x4c
    short sPrevLevel; // 0x4e
};
class PlayerCharacter : public Actor {
  public:
    char playerState[0xcf2 - sizeof(Actor)];
    unsigned char byCharGenFlag; // 0xcf2
};
class NiAVObjectView {
  public:
    char object[0xa0];
    NiPoint3 m_kWorldTranslate; // 0xa0 (m_kWorld.m_Translate)
};
struct BGSHelloEvent {
    char data[0x10];
};

// These member calls pass the process or actor first. The enum arguments use 32-bit registers.
extern void AIProcess_DisableLookAt(AIProcess* self, Actor* apActor);
extern void AIProcess_ClearHeadTrackFaceTarget(AIProcess* self, Actor& arActor);
extern bhkCharacterController* AIProcess_GetCharController(AIProcess* self);
extern float AIProcess_GetHeadTrackChangeTimer(const AIProcess* self);
extern void AIProcess_SetHeadTrackChangeTimer(AIProcess* self, float afTime);
extern int AIProcess_GetCurrentHeadTrackType(const AIProcess* self);
// by-value handle results come back through the hidden pointer (the process pointer comes first)
extern ObjectRefHandle* AIProcess_GetCurrentHeadTrackTarget_HEAD_TRACK_TYPE(const AIProcess* self, ObjectRefHandle* apResult, int aType);
extern ObjectRefHandle* AIProcess_GetCurrentHeadTrackTarget_AIProcess_High(const AIProcess* self, ObjectRefHandle* apResult);
extern float AIProcess_GetSceneHeadTrackTimer(const AIProcess* self);
extern void AIProcess_SetSceneHeadTrackTimer(AIProcess* self, float afTime);
extern TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* self);
extern ActorKnowledge* AIProcess_CreateActorKnowledge(AIProcess* self, Actor* apOwner, Actor* apTarget);
extern DetectionState* ActorKnowledge_RequestDetectionState(ActorKnowledge* self, int aePriority);
extern bool AIProcess_QTalkingtoPC(const AIProcess* self);
extern bool AIProcess_GetGreetingFlag(const AIProcess* self);
extern void AIProcess_ClearDefaultHeadTrackTarget(AIProcess* self, Actor* apForActor);
extern NiAVObject* TESObjectREFR_Get3D(const TESObjectREFR* self);
extern BSFaceGenAnimationData* AIProcess_GetFaceAnimationData(AIProcess* self, Actor& arActor);
extern float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR* self, const TESObjectREFR* apRef, bool abDisabled,
                           bool abSameSpace, bool abDiffZHeight);
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

extern void AIProcess_RemoveHeadTrackTarget(AIProcess* self, Actor* apForActor, TESObjectREFR* apRef);
extern bool Actor_IsInActiveCombat(const Actor* self);
extern bool CombatController_GetViewLocation(const CombatController* self, NiPoint3& arViewLocation);
extern bool AIProcess_CanSetDefaultHeadTrackTarget(const AIProcess* self);
extern float BSRandom_Float(float aMin, float aMax);
extern bool Actor_GetMoving(const Actor* self);
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<Actor*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

extern float Actor_ComputeTargetDesirability(Actor*, TESObjectREFR*);
extern bool Actor_CanHeadTrack(Actor* self, const TESObjectREFR& arRef, bool abCheckLineOfSight);
struct ProcessLists {
    char processState[0x40];
    ActorHandle* handles;
    size_t capacity;
    unsigned count;
};
struct TargetVisitor {
    Actor* query;
    float* score;
    NiPointer<TESObjectREFR>* best;
    unsigned Actor_lambda_f5c7c855_operator_call(unsigned, unsigned*);
};
struct TargetEntry {
    unsigned key, value;
    TargetEntry* next;
};
struct TargetIterator {
    static bool empty(TargetEntry* it, TargetEntry* end) { return it < end && !it->next; }
};
struct ReadGuard {
    BSReadWriteLock* held;
    ReadGuard(BSReadWriteLock& l) : held(&l) { held->LockForRead(); }
    void release() {
        if (held) {
            held->UnlockRead();
            held = 0;
        }
    }
};
struct EntryMap {
    char flags[12];
    unsigned capacity;
    char allocator[0x18];
    TargetEntry* entries;
};
struct TargetTable {
    BSReadWriteLock lock;
    EntryMap map;
};
struct TargetManager {
    char state[0x230];
    TargetTable table;
};
extern PlayerCharacter* pPlayer_2;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern TargetManager* pLoadedReferenceCollection;
// The member receives the querying actor before the output reference.
// @f4-second-body 0x140dc2180
void Actor_GetBestDefaultHeadTrackTarget(Actor* self, NiPointer<TESObjectREFR>& aspCurrentBestTarget) {
    float fcurrentHighestTrackingScore = -1.0f;
    NiPointer<TESObjectREFR> spbest;
    if (pPlayer_2 && Actor_CanHeadTrack(self, *pPlayer_2, true)) {
        float weight = Actor_ComputeTargetDesirability(self, pPlayer_2);
        if (weight > fcurrentHighestTrackingScore) {
            fcurrentHighestTrackingScore = weight;
            Actor* player = pPlayer_2;
            spbest = player;
        }
    }
    for (unsigned i = 0; i < BSTSingletonSDMBase_pinstanceS_ProcessLists->count; ++i) {
        const ActorHandle& id = BSTSingletonSDMBase_pinstanceS_ProcessLists->handles[i];
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(id, spactor);
        Actor* resolved = spactor;
        if (resolved) {
            if (Actor_CanHeadTrack(self, *resolved, true)) {
                float weight = Actor_ComputeTargetDesirability(self, resolved);
                if (weight > fcurrentHighestTrackingScore) {
                    fcurrentHighestTrackingScore = weight;
                    spbest = spactor;
                }
            }
        }
    }
    TargetVisitor visit = {self, &fcurrentHighestTrackingScore, &spbest};
    TargetTable* table = &pLoadedReferenceCollection->table;
    ReadGuard guard(table->lock);
    EntryMap& map = table->map;
    TargetEntry *it = 0, *limit = 0;
    if (map.entries) {
        it = map.entries;
        limit = it + map.capacity;
        while (TargetIterator::empty(it, limit))
            ++it;
    }
    TargetEntry* end = map.entries ? map.entries + map.capacity : 0;
    unsigned action = 1;
    while (it != end && action == 1) {
        unsigned key = it->key;
        unsigned value = it->value;
        action = visit.Actor_lambda_f5c7c855_operator_call(key, &value);
        do {
            ++it;
        } while (it < limit && !it->next);
    }
    guard.release();
    if (spbest)
        aspCurrentBestTarget = spbest;
}

extern ActorMover* Actor_GetCurrentActorMover(const Actor* self);
extern bool ActorMover_IsPathing(const ActorMover* self);
extern bool Actor_ShouldSkipFallOutBehavior(Actor* self, int aeFalloutType);
extern BGSLocation* TESObjectREFR_GetCurrentLocation(const TESObjectREFR* self);
extern BGSHelloEvent* BGSHelloEvent_ctor(BGSHelloEvent* self, BGSLocation* apLocation, TESObjectREFR* apActor1,
                                    TESObjectREFR* apActor2);
extern BGSStoryEventManager& BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern unsigned int BGSStoryEventManager_AddEvent(BGSStoryEventManager* self, unsigned int auiIndex, const void* apEvent);
extern void AIProcess_SetDefaultHeadTrackTarget(AIProcess* self, Actor* apForActor, TESObjectREFR* apRef);
// The node is read through its world translation at offset 0xa0.
extern NiAVObjectView* TESObjectREFR_GetLookAtNode(const TESObjectREFR* self);
extern bool Actor_ComputePathLookAtPoint(const Actor* self, float afMinDist, float afMaxDist, float afTimeAhead,
                          NiPoint3A& arOutLookAtPoint);
extern const BSFixedString& InterfaceStrings_QLooksMenu();
extern bool UI_GetMenuOpen_BSFixedString(UI* self, const BSFixedString& aMenuName);
extern bool PlayerCamera_QCameraEquals(const PlayerCamera* self, unsigned int auiState);
extern bool AIProcess_GetLookAt(const AIProcess* self);
extern bool AIProcess_IsHeadTrackPathingToFaceTarget(const AIProcess* self);
extern bool BSPathingFaceTarget_IsWithinTolerance(const BSPathingFaceTarget* self, const IMovementState& arState);
extern bool Actor_CanRotate(Actor* self);
extern void AIProcess_SetHeadTrackPathingFaceTarget(AIProcess* self, Actor& arActor, const NiPoint3& arTarget);
extern bool Actor_RequestRotate_NiPoint3(Actor* self, NiPoint3 aTargetPoint, float afAngleTolerance);
extern void AIProcess_SetLookAt(AIProcess* self, Actor* apActor, const NiPoint3& arTarget);

extern Actor* TESObjectREFR_pPlayerRefr;
extern ObjectRefHandle hPlayer_2;
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern float appTimer_fDelta;
extern unsigned int iHeadTrackingActorUpdateCount;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern const BSFixedString FixedStrings_strLookAtOutOfRange;
extern const BSFixedString IMovementQueryState_TypeString;
extern unsigned int BGSHelloEvent_uiIndex;
extern float fAIMaxLargeCreatureHeadTrackDistance_uValue_str;
extern float fAIMaxHeadTrackDistanceFromPC_uValue_str;
extern float fAIRevertToScriptTracking_uValue_str;
extern float fAIStayonScriptHeadtrack_uValue_str;
extern float fUpdateDelaySecondsMin_uValue_str;
extern float fUpdateDelaySecondsMax_uValue_str;
extern float fAIHoldDefaultHeadTrackTimer_uValue_str;
extern bool bDisableHeadTracking_uValue_str;
extern SettingT<INISettingCollection> fPathLookAtPointTimeSC;
extern SettingT<INISettingCollection> fMaxPathLookAtPointDistSC;
extern SettingT<INISettingCollection> fMinPathLookAtPointDistSC;

inline bool GetHeadTracking(const Actor* apActor) {
    return apActor->bHeadTracking;
}
inline TESRace* GetRace(const Actor* apActor) {
    return apActor->pRace;
}
inline void ClearLookAt(Actor* apActor) {
    if (GetRace(apActor)->AllowsHeadTracking())
        AIProcess_DisableLookAt(apActor->pCurrentProcess, apActor);
}
inline float GetHeadTrackDistance(const Actor* apActor) {
    return GetRace(apActor)->Data.eRaceSize == 3 ? fAIMaxLargeCreatureHeadTrackDistance_uValue_str : fAIMaxHeadTrackDistanceFromPC_uValue_str;
}
inline unsigned int& Flags(Actor* apActor) {
    return *reinterpret_cast<unsigned int*>(apActor->m_uFlags);
}
inline bool IsFlagSet(unsigned flags, unsigned bit) {
    return (flags >> bit) & 1;
}
inline Actor* AsActor(TESObjectREFR* apRef) {
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

inline NiAVObject* Get3D(Actor* actor, NiAVObject*& object) {
    return object ? object : (object = TESObjectREFR_Get3D(actor));
}

// The shared Actor declaration omits this method. Its first argument is the actor.
// src: PC_PDB_2019 0x140dc15f0
void ProcessTracking(Actor* self, float afDelta, NiAVObject* ap3d) {
    if (!GetHeadTracking(self)) {
        ClearLookAt(self);
        AIProcess_ClearHeadTrackFaceTarget(self->pCurrentProcess, *self);
        return;
    }
    bool bFaceTargetSet = false;
    const float fMaxDistance = GetHeadTrackDistance(self);
    bhkCharacterController* pController = self->pCurrentProcess ? AIProcess_GetCharController(self->pCurrentProcess) : 0;
    if (self != TESObjectREFR_pPlayerRefr && pController &&
        (pController->fLODDistance < 0.0f || pController->fLODDistance > fMaxDistance)) {
        ClearLookAt(self);
        AIProcess_ClearHeadTrackFaceTarget(self->pCurrentProcess, *self);
        return;
    }
    self->fUpdateTargetTimer -= afDelta;
    AIProcess_SetHeadTrackChangeTimer(self->pCurrentProcess, AIProcess_GetHeadTrackChangeTimer(self->pCurrentProcess) - afDelta);

    ObjectRefHandle htTarget = BSUntypedPointerHandle_21_5_hNull;
    BGSScene* pScene = Virtuals(self)->GetCurrentScene(self);
    if (!(pPlayer_2->byCharGenFlag & 4) && pScene) {
        const int eType = AIProcess_GetCurrentHeadTrackType(self->pCurrentProcess);
        if (eType == 4) {
            ObjectRefHandle htScript;
            AIProcess_GetCurrentHeadTrackTarget_HEAD_TRACK_TYPE(self->pCurrentProcess, &htScript, eType);
            if (htScript.iBits != BSUntypedPointerHandle_21_5_hNull.iBits && !Virtuals(self)->IsTalking(self) &&
                !IsFlagSet(self->uiMoreFlags, 3)) {
                htTarget = htScript;
                float fTimer = AIProcess_GetSceneHeadTrackTimer(self->pCurrentProcess);
                if (fTimer < 0.0f) {
                    ObjectRefHandle htdefault;
                    AIProcess_GetCurrentHeadTrackTarget_HEAD_TRACK_TYPE(self->pCurrentProcess, &htdefault, 0);
                    if (htdefault.iBits != BSUntypedPointerHandle_21_5_hNull.iBits)
                        htTarget = htdefault;
                    if (fTimer < fAIRevertToScriptTracking_uValue_str) {
                        AIProcess_SetSceneHeadTrackTimer(self->pCurrentProcess, fAIStayonScriptHeadtrack_uValue_str);
                        fTimer = fAIStayonScriptHeadtrack_uValue_str;
                    }
                }
                fTimer -= appTimer_fDelta;
                AIProcess_SetSceneHeadTrackTimer(self->pCurrentProcess, fTimer);
            } else {
                ObjectRefHandle htCurrent;
                htTarget = *AIProcess_GetCurrentHeadTrackTarget_AIProcess_High(self->pCurrentProcess, &htCurrent);
            }
        }
    }
    if (htTarget.iBits == BSUntypedPointerHandle_21_5_hNull.iBits) {
        ObjectRefHandle htCurrent;
        htTarget = *AIProcess_GetCurrentHeadTrackTarget_AIProcess_High(self->pCurrentProcess, &htCurrent);
    }

    const bool bInDialogue =
        AIProcess_GetPackageThatIsRunning_2(self->pCurrentProcess) && AIProcess_GetPackageThatIsRunning_2(self->pCurrentProcess)->cPackType == 2;
    if (htTarget.iBits == hPlayer_2.iBits && pPlayer_2 && self->pCurrentProcess &&
        self->pCurrentProcess->ucProcessLevel == 0) {
        ActorKnowledge* pKnowledge = AIProcess_CreateActorKnowledge(self->pCurrentProcess, self, pPlayer_2);
        if (pKnowledge) {
            DetectionState* pDetection = ActorKnowledge_RequestDetectionState(pKnowledge, DETECTION_PRIORITY_NORMAL);
            if (pDetection) {
                short sLevel = pDetection->sPrevLevel;
                if (pDetection->sLevel > sLevel)
                    sLevel = pDetection->sLevel;
                if (sLevel <= 0 && !AIProcess_QTalkingtoPC(self->pCurrentProcess) && !bInDialogue &&
                    !AIProcess_GetGreetingFlag(self->pCurrentProcess)) {
                    AIProcess_ClearDefaultHeadTrackTarget(self->pCurrentProcess, self);
                    ObjectRefHandle htCurrent;
                    htTarget = *AIProcess_GetCurrentHeadTrackTarget_AIProcess_High(self->pCurrentProcess, &htCurrent);
                }
            }
        }
    }

    if (Get3D(self, ap3d)) {
        if (!IsFlagSet(Flags(self), 21))
            Flags(self) |= 1 << 21;
        if ((self->nVisFlags & 7) != 7)
            Flags(self) &= ~(1 << 21);
        BSFaceGenAnimationData* pFaceData = AIProcess_GetFaceAnimationData(self->pCurrentProcess, *self);
        const float fDistance = GetHeadTrackDistance(self);
        if (pFaceData && TESObjectREFR_GetDistanceSqFromReference(pPlayer_2, self, false, false, true) > fDistance * fDistance) {
            ClearLookAt(self);
        } else {
            NiPointer<TESObjectREFR> sphtTarget;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(htTarget, sphtTarget);
            Actor* pTargetActor = sphtTarget ? AsActor(sphtTarget) : 0;
            if (pTargetActor && Virtuals(pTargetActor)->IsDead(pTargetActor, true) &&
                !Virtuals(pTargetActor)->Get3D(pTargetActor)) {
                AIProcess_RemoveHeadTrackTarget(self->pCurrentProcess, self, pTargetActor);
                sphtTarget = 0;
            }
            // The aligned point starts at a 16-byte boundary in the frame.
            __declspec(align(16)) NiPoint3A htTargetLoc(NiPoint3::ZERO);
            bool bHasTarget = false;
            if (self->pCombatController && Actor_IsInActiveCombat(self)) {
                bHasTarget = CombatController_GetViewLocation(self->pCombatController, htTargetLoc);
                sphtTarget = 0;
            } else {
                if (self != TESObjectREFR_pPlayerRefr && self->fUpdateTargetTimer <= 0.0f) {
                    ++iHeadTrackingActorUpdateCount;
                    if (AIProcess_CanSetDefaultHeadTrackTarget(self->pCurrentProcess)) {
                        self->fUpdateTargetTimer = BSRandom_Float(fUpdateDelaySecondsMin_uValue_str, fUpdateDelaySecondsMax_uValue_str);
                        NiPointer<TESObjectREFR> spcurrentBestTarget;
                        if (Actor_GetMoving(self) && sphtTarget) {
                            AIProcess_ClearDefaultHeadTrackTarget(self->pCurrentProcess, self);
                            AIProcess_SetHeadTrackChangeTimer(self->pCurrentProcess, fAIHoldDefaultHeadTrackTimer_uValue_str);
                            sphtTarget = 0;
                        } else {
                            Actor_GetBestDefaultHeadTrackTarget(self, spcurrentBestTarget);
                            if (!Virtuals(self)->GetCurrentScene(self) && spcurrentBestTarget != sphtTarget &&
                                ActorMover_IsPathing(Actor_GetCurrentActorMover(self)) && !Actor_ShouldSkipFallOutBehavior(self, FALLOUT_BEHAVIORS_RANDOM_CONVERSATIONS) &&
                                spcurrentBestTarget && spcurrentBestTarget != TESObjectREFR_pPlayerRefr &&
                                AsActor(spcurrentBestTarget) &&
                                !Virtuals(spcurrentBestTarget)->GetCurrentScene(spcurrentBestTarget)) {
                                BGSHelloEvent actorhelloevent;
                                BGSHelloEvent_ctor(&actorhelloevent, TESObjectREFR_GetCurrentLocation(self), self, spcurrentBestTarget);
                                BGSStoryEventManager_AddEvent(&BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSHelloEvent_uiIndex, &actorhelloevent);
                            }
                            if (spcurrentBestTarget) {
                                sphtTarget = spcurrentBestTarget;
                                AIProcess_SetDefaultHeadTrackTarget(self->pCurrentProcess, self, spcurrentBestTarget);
                                AIProcess_SetHeadTrackChangeTimer(self->pCurrentProcess, fAIHoldDefaultHeadTrackTimer_uValue_str);
                            } else if (sphtTarget && !Actor_CanHeadTrack(self, *sphtTarget, true)) {
                                AIProcess_ClearDefaultHeadTrackTarget(self->pCurrentProcess, self);
                                AIProcess_SetHeadTrackChangeTimer(self->pCurrentProcess, fAIHoldDefaultHeadTrackTimer_uValue_str);
                                sphtTarget = 0;
                            }
                        }
                    }
                }
                htTargetLoc = sphtTarget ? sphtTarget->data.Location : NiPoint3::ZERO;
                const unsigned int uiLifeState = self->nLifeState;
                bool bDead = false;
                if (uiLifeState - 1 <= 4 || uiLifeState >= 8)
                    bDead = true;
                const bool bSkipTarget = bDisableHeadTracking_uValue_str ? true : bDead;
                TESBoundObject* pBaseObject = sphtTarget ? sphtTarget->data.pObjectReference : 0;
                if (!bSkipTarget && sphtTarget && sphtTarget != self &&
                    !(pBaseObject && reinterpret_cast<TESForm*>(pBaseObject)->cFormType == 0x20)) {
                    if (pTargetActor) {
                        NiPoint3 lookingAt;
                        htTargetLoc = *Virtuals(pTargetActor)->GetLookingAtLocation(pTargetActor, &lookingAt);
                    } else {
                        NiAVObjectView* pLookAtNode = TESObjectREFR_GetLookAtNode(sphtTarget);
                        if (pLookAtNode)
                            htTargetLoc = pLookAtNode->m_kWorldTranslate;
                    }
                    bHasTarget = GetRace(self)->AllowsHeadTracking();
                }
            }
            if (!bHasTarget) {
                const float timeAhead = fPathLookAtPointTimeSC.Float();
                const float maxDistance = fMaxPathLookAtPointDistSC.Float();
                IMovementState* pMovementState = self;
                const float movement = (*reinterpret_cast<const IMovementStateVirtuals* const*>(pMovementState))
                                           ->DoGetMovementLength(pMovementState);
                bHasTarget = Actor_ComputePathLookAtPoint(self, fMinPathLookAtPointDistSC.Float() + movement, maxDistance,
                                           timeAhead, htTargetLoc);
            }
            UI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
            const bool bLooksMenu = UI_GetMenuOpen_BSFixedString(ui, InterfaceStrings_QLooksMenu());
            if (bHasTarget && (self != TESObjectREFR_pPlayerRefr || PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12) ||
                               Virtuals(self)->GetCurrentScene(self) || bLooksMenu)) {
                if (IsFlagSet(Flags(self), 22)) {
                    bool boutOfRange = false;
                    if (GetRace(self)->AllowsHeadTracking()) {
                        if (AIProcess_GetLookAt(self->pCurrentProcess)) {
                            if (AIProcess_IsHeadTrackPathingToFaceTarget(self->pCurrentProcess) && self->spMovementController.pPtr) {
                                MovementControllerNPC* pMovementController = self->spMovementController.pPtr;
                                void* pInterface = (*reinterpret_cast<const MovementControllerVirtuals* const*>(
                                                        pMovementController))
                                                       ->GetInterfaceByName(pMovementController, IMovementQueryState_TypeString);
                                if (pInterface) {
                                    BSPathingFaceTarget* pFaceTarget =
                                        (*reinterpret_cast<const MovementInterfaceVirtuals* const*>(pInterface))
                                            ->GetFaceTarget(pInterface);
                                    boutOfRange = !BSPathingFaceTarget_IsWithinTolerance(pFaceTarget, *self);
                                }
                            }
                            if (!boutOfRange) {
                                IAnimationGraphManagerHolder* pHolder = self;
                                (*reinterpret_cast<const AnimationGraphVirtuals* const*>(pHolder))
                                    ->GetGraphVariableImplBool(pHolder, FixedStrings_strLookAtOutOfRange, boutOfRange);
                            }
                        }
                        if (boutOfRange && Actor_CanRotate(self)) {
                            if (sphtTarget && !ActorMover_IsPathing(Actor_GetCurrentActorMover(self))) {
                                AIProcess_SetHeadTrackPathingFaceTarget(self->pCurrentProcess, *self, htTargetLoc);
                                bFaceTargetSet = true;
                            } else {
                                Actor_RequestRotate_NiPoint3(self, htTargetLoc, 1.17549435e-38f);
                            }
                        }
                    }
                }
                if (GetRace(self)->AllowsHeadTracking())
                    AIProcess_SetLookAt(self->pCurrentProcess, self, htTargetLoc);
            } else {
                ClearLookAt(self);
            }
        }
    }
    if (!bFaceTargetSet)
        AIProcess_ClearHeadTrackFaceTarget(self->pCurrentProcess, *self);
}
