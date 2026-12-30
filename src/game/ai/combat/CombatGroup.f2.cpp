// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "Setting.h"
#include <float.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <math.h>
#include <new>
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include "AITimeStamp.h"
#include "BSTArray_inst.h"
#include "shared/CombatMember.h"
#include "shared/CombatState.h"
#include "MemoryManager.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "shared/DetectionLevels.h"
#include "shared/HandleRefObject.h"
#include "shared/ActorHandle.h"
#include "types/CombatDialogueManager.h"
#include "types/BGSWorldLocation.h"
#include "types/ScrapHeap.h"

// @f4 0x141024ba0  game/ai/combat/CombatGroup.cpp:446
namespace ns_CombatSearchLocation_GetModifiedScore {
struct Entry { char pad[8]; float value; };

struct CombatSearchLocation
{
    char pad[0x1c];
    int index;
    float fTimeStamp;

    float CombatSearchLocation_GetModifiedScore(void* other);
};

extern float real_ff7fffff;
extern float real_7f7fffff;
extern float AITimer_fTimer;
extern float real_bf800000;
extern float fCombatSearchLocationScoreMaxRadius_uValue_str;
extern float fCombatSearchLocationScoreRadius_uValue_str;
extern Entry* pCombatSearchLocationScoreArray[];

float BGSWorldLocation_GetDistanceSquared(void* a, CombatSearchLocation* b);

float CombatSearchLocation::CombatSearchLocation_GetModifiedScore(void* arMemberWorldLoc)
{
    float a = fTimeStamp;
    float base;
    if (a > real_ff7fffff && a < real_7f7fffff)
        base = pCombatSearchLocationScoreArray[index]->value - (AITimer_fTimer - a);
    else
        base = real_bf800000;
    float d = BGSWorldLocation_GetDistanceSquared(arMemberWorldLoc, this);
    float m = fCombatSearchLocationScoreMaxRadius_uValue_str * fCombatSearchLocationScoreMaxRadius_uValue_str;
    if (d >= m)
        d = m;
    return base - d / (fCombatSearchLocationScoreRadius_uValue_str * fCombatSearchLocationScoreRadius_uValue_str);
}
}   // namespace ns_CombatSearchLocation_GetModifiedScore

// @f4 0x141027800  game/ai/combat/CombatGroup.cpp:1782
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatGroup_UpdateDetection {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class CombatTarget;
class Pathing;
class PlayerCharacter;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

enum DETECTION_PRIORITY {
    DETECTION_PRIORITY_NONE = 0,
    DETECTION_PRIORITY_VERY_LOW = 1,
    DETECTION_PRIORITY_LOW = 2,
    DETECTION_PRIORITY_NORMAL = 3,
    DETECTION_PRIORITY_HIGH = 4,
    DETECTION_PRIORITY_CRITICAL = 5
};

extern float AITimer_fTimer;                          // the AI timer's current time
extern PlayerCharacter* TESObjectREFR_pPlayerRefr;               // the player
extern CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;         // CombatDialogueManager singleton
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;                       // Pathing singleton

extern SettingT<GameSettingCollection> iCombatStealthPointDetectionVisualThreshold;
extern SettingT<GameSettingCollection> iCombatStealthPointSneakDetectionVisualThreshold;
extern SettingT<GameSettingCollection> fCombatStealthPointDetectionSoundThresholdRadius;
extern SettingT<GameSettingCollection> iCombatStealthPointDetectionSoundThreshold;
extern SettingT<GameSettingCollection> iCombatStealthPointSneakDetectionSoundThreshold;
extern SettingT<GameSettingCollection> fCombatDetectionKnownTimeLimit;
extern SettingT<GameSettingCollection> fCombatDetectionKnownDistanceLimit;
extern SettingT<GameSettingCollection> fCombatDetectionLostTimeLimit;
extern SettingT<GameSettingCollection> fCombatDetectionLostCheckKnownDistance;
extern SettingT<GameSettingCollection> fCombatDetectionAttackDuplicateTimeThreshold;
extern SettingT<GameSettingCollection> fCombatDetectionAttackDuplicateDistanceThreshold;
extern SettingT<GameSettingCollection> fCombatStealthPointAttackedMaxValue;
extern SettingT<GameSettingCollection> fCombatSearchLocationAttackSeenRadius;
extern SettingT<GameSettingCollection> fCombatSearchLocationAttackHeardRadius;
extern SettingT<GameSettingCollection> fCombatDetectionEventDuplicateTimeThreshold;
extern SettingT<GameSettingCollection> fCombatDetectionEventDuplicateDistanceThreshold;
extern SettingT<GameSettingCollection> fCombatStealthPointDetectedEventMaxValue;
extern SettingT<GameSettingCollection> fCombatSearchLocationEventSeenRadius;
extern SettingT<GameSettingCollection> fCombatSearchLocationEventHeardRadius;
extern SettingT<GameSettingCollection> fCombatDetectionSuspectedKnownTimeLimit;
extern SettingT<GameSettingCollection> fCombatDetectionSuspectedAttackTimeLimit;
extern SettingT<GameSettingCollection> fCombatDetectionConfirmedAttackTime;
extern SettingT<GameSettingCollection> fCombatDetectionLowPriorityDistance;
extern SettingT<GameSettingCollection> fCombatDetectionVeryLowPriorityDistance;

struct HandleEntry {
    unsigned int iHandleEntryBits;
    BSHandleRefObject* pObject;
    bool IsValid(unsigned int aiHandleBits) const {
        return (iHandleEntryBits & 0x4000000) != 0 && ((iHandleEntryBits ^ aiHandleBits) & 0x3e00000) == 0;
    }
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

static inline bool IsHandleValid(ActorHandle ahHandle) {
    const unsigned int iIndex = ahHandle.iBits & 0x1fffff;
    const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    if (!rEntry.IsValid(ahHandle.iBits))
        return false;
    return (rEntry.pObject->m_uiRefCount >> 11) == iIndex;
}

class BGSWorldLocation {
public:
    BGSWorldLocation() {}
    BGSWorldLocation(const NiPoint3& arPoint, TESForm* apSpace) : Point(arPoint), pSpace(apSpace) {}
    BGSWorldLocation& operator=(const BGSWorldLocation& arOther) {
        Point = arOther.Point;
        pSpace = arOther.pSpace;
        return *this;
    }
    NiPoint3 Point;
    TESForm* pSpace;
};

class DetectionLevels {
public:
    static short MaxLevel(short a, short b) { return a > b ? a : b; }
    short Highest() const { return MaxLevel(sVisualLevel, sSoundLevel); }
    void Clear() {
        sVisualLevel = -1000;
        sSoundLevel = -1000;
    }
    short sVisualLevel;
    short sSoundLevel;
};

class DetectionState : public NiRefObject {
public:
    NiPoint3 Last360LOSLocation;
    NiPoint3 LastVisibleLocation;
    NiPoint3 LastDetectedLocation;
    NiPoint3 DetectedEventLocation;
    AITimeStamp fLast360LOSTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fDetectionRunTimeStamp;
    DetectionLevels DetectionLevel;
    unsigned int nDetectionType : 2;
    unsigned int bLOS : 1;
    unsigned int b360LOS : 1;
    unsigned int nLOSLocation : 3;
    bool GetLOS() const { return bLOS; }
    bool Get360LOS() const { return b360LOS; }
};

// the kit Actor and TESObjectREFR declare no member functions; these give the two by-value getters their member shape
class ActorCalls {
public:
    ActorHandle Actor_GetActorHandle();                    // Actor::GetActorHandle
};
class RefCalls {
public:
    BGSWorldLocation TESObjectREFR_GetWorldLocation() const;         // TESObjectREFR::GetWorldLocation
};
inline ActorHandle GetActorHandle(Actor* apActor) { return ((ActorCalls*)apActor)->Actor_GetActorHandle(); }
inline BGSWorldLocation GetWorldLocation(const TESObjectREFR* apRef) { return ((const RefCalls*)apRef)->TESObjectREFR_GetWorldLocation(); }
extern bool DetectionLevels_Merge(DetectionLevels* self, DetectionLevels aDetectionLevel);             // DetectionLevels::Merge
extern bool Actor_IsSneaking(const Actor* self);                                                  // Actor::IsSneaking
extern bool Actor_IsInvisible(const Actor* self);                                                  // Actor::IsInvisible
extern bool Actor_IsInActiveCombat(const Actor* self);                                                  // Actor::IsInActiveCombat
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);          // CombatUtilities::CalculateDistanceSquared
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation(const TESObjectREFR* apRef, const BGSWorldLocation& arWorldLoc);    // CombatUtilities::CalculateDistanceSquared
extern float BGSWorldLocation_GetDistanceSquared(const BGSWorldLocation* self, const BGSWorldLocation& arWorldLocation);   // BGSWorldLocation::GetDistanceSquared
extern BSPathingLocation* Pathing_MakePathingLocation_Actor(Pathing* self, BSPathingLocation* apRet, const Actor* apActor);   // Pathing::MakePathingLocation
extern bool CombatUtilities_CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation);  // CombatUtilities::CheckNavmeshLineOfSight
extern void BSPathingLocation_dtor(BSPathingLocation* self);                                            // BSPathingLocation::~BSPathingLocation
extern NiPoint3 CalculateModifiedAttackLocation(const Actor* apObserver, const CombatTarget* apTarget, const NiPoint3& aEventLocation, bool abSeen);   // GetCombatDetectionAttackLocation
extern bool CombatDialogueManager_StartDialogue_Actor_TESObjectREFR(const CombatDialogueManager* self, Actor* apSpeaker, TESObjectREFR* apTarget, int aiDialogueType,
                          int aiDialogueTopic, bool abInterrupt, float afOverrideTimer);       // CombatDialogueManager::StartDialogue
extern void CombatState_UpdateDetection(CombatState* self, Actor* apTarget, const DetectionState* apDetectionState);   // CombatState::UpdateDetection
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* self);                                              // BSReadWriteLock::LockForRead
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* self);                                              // BSReadWriteLock::UnlockRead

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock() {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }
    BSReadWriteLock* pLock;
};

class CombatActor {
public:
    enum {
        kKnown = 0x10000,
        kLost = 0x20000,
        kLOS = 0x40000,
        k360LOS = 0x80000,
        kSuspected = 0x100000,
        kConfirmed = 0x200000,
        kSearching = 0x400000
    };
    bool QFlag(unsigned int aiBit) const { return ((Flags >> aiBit) & 1) != 0; }
    void SetFlag(unsigned int aiFlag, bool abValue) {
        if (abValue)
            Flags |= aiFlag;
        else
            Flags &= ~aiFlag;
    }
    ActorHandle hActor;
    float fWeightedDPS;
    float fCombatStrength;
    unsigned int Flags;
};

inline AITimeStamp AITimeNow() {
    AITimeStamp stamp;
    stamp.fTimeStamp = AITimer_fTimer;
    return stamp;
}
inline AITimeStamp AITimeNever() {
    AITimeStamp stamp;
    stamp.fTimeStamp = -FLT_MAX;
    return stamp;
}

class CombatTarget : public CombatActor {
public:
    bool IsKnown() const { return QFlag(16); }
    bool IsLost() const { return QFlag(17); }
    bool IsSuspected() const { return QFlag(20); }
    bool IsConfirmed() const { return QFlag(21); }
    void SetSuspected(bool abValue);
    void SetConfirmed(bool abValue) {
        const unsigned int uiFlags = Flags;
        if (abValue)
            Flags = uiFlags | kConfirmed;
        else
            Flags = uiFlags & ~kConfirmed;
    }
    void SetLost(bool abLost) {
        if (IsLost() != abLost) {
            SetFlag(kLost, abLost);
            fLostTimeStamp = abLost ? AITimeNow() : AITimeNever();
            SetFlag(kKnown, abLost ? false : IsKnown());
        }
    }
    void SetLastSeen(const BGSWorldLocation& arSeen, const BGSWorldLocation& arVisible) {
        fLastSeenTimeStamp.fTimeStamp = AITimer_fTimer;
        LastSeenLocation = arSeen;
        LastVisibleLocation = arVisible;
    }
    void SetLastAttack(const BGSWorldLocation& arLocation) {
        fLastAttackTimeStamp.fTimeStamp = AITimer_fTimer;
        LastAttackLocation = arLocation;
        SetFlag(kSearching, false);
    }
    void SetLastDetectedEvent(const BGSWorldLocation& arLocation) {
        fLastDetectedEventTimeStamp.fTimeStamp = AITimer_fTimer;
        LastDetectedEventLocation = arLocation;
    }
    void SetLastKnown(const BGSWorldLocation& arLocation) {
        fLastKnownTimeStamp.fTimeStamp = AITimer_fTimer;
        LastKnownLocation = arLocation;
        SetFlag(kSearching, false);
    }
    void SetDetectingMember(const ActorHandle& ahMember, const bool& abLOS, const bool& ab360LOS) {
        hDetectingMember = ahMember;
        SetFlag(kLOS, abLOS);
        SetFlag(k360LOS, ab360LOS);
    }

    DetectionLevels DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    ActorHandle hDetectingMember;
    unsigned short usAttackerCount;
};

class CombatController {
public:
    char pad_0000[0x48];
    CombatState* pCombatState;
    char pad_0050[0x1c];
    ActorHandle hTarget;
};

class CombatSearchLocation {
public:
    enum TYPE { TYPE_0, TYPE_1, TYPE_EVENT, TYPE_ATTACK };
};

template <class T> inline T NiMin(const T& a, const T& b) { return a < b ? a : b; }

inline bool IsWithinDistance(const BGSWorldLocation& arA, const BGSWorldLocation& arB, float afDistance) {
    return BGSWorldLocation_GetDistanceSquared(&arA, arB) < afDistance * afDistance;
}
inline float DistanceSquared(const NiPoint3& arA, const NiPoint3& arB) {
    const NiPoint3 d = arA - arB;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

class CombatGroup {
public:
    DETECTION_PRIORITY UpdateDetection(Actor* apMember, Actor* apTarget, const DetectionState* apDetectionState);
    CombatTarget* GetCombatTargetForActor(const ActorHandle& ahActor);   // CombatGroup::GetCombatTargetForActor
    void AddSearchLocation(Actor* apActor, const BGSWorldLocation& arLocation, CombatSearchLocation::TYPE aeType,
                           float afRadius, float afTime);

private:
    // Q14: throw() drops the read-lock guard's unwind frame so the accepted /EHsc /fp:fast set builds the game's frameless shape (L0499)
    const CombatMember* GetCombatMemberForActor(Actor* apActor) const throw();
    void CalculateDetectionLevel(CombatTarget* apCombatTarget) const;

    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    char TargetArray[24];
    char MemberArrayData[16];
    unsigned int uiMemberCount;
    char pad_0034[0x64];
    unsigned int uiSearchCount;
    char pad_009c[0x84];
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141027800
DETECTION_PRIORITY CombatGroup::UpdateDetection(Actor* apMember, Actor* apTarget, const DetectionState* apDetectionState) {
    DETECTION_PRIORITY ePriority = DETECTION_PRIORITY_NONE;
    if (apTarget) {
        CombatTarget* pTarget = GetCombatTargetForActor(((ActorCalls*)apTarget)->Actor_GetActorHandle());
        if (pTarget) {
            bool bMember;
            {
                BSAutoReadLock lock(Lock);
                bMember = GetCombatMemberForActor(apMember) != 0;
            }
            if (bMember) {
                BGSWorldLocation targetWorldLoc = GetWorldLocation(apTarget);
                const bool bPreviouslyDetected = pTarget->fLastDetectedTimeStamp.fTimeStamp != -FLT_MAX ||
                                                 pTarget->fLastAttackTimeStamp.fTimeStamp != -FLT_MAX;
                ActorHandle hmember = ((ActorCalls*)apMember)->Actor_GetActorHandle();

                if (DetectionLevels_Merge(&pTarget->DetectionLevel, apDetectionState->DetectionLevel)) {
                    pTarget->SetDetectingMember(hmember, apDetectionState->GetLOS(), apDetectionState->Get360LOS());
                } else if (hmember.iBits == pTarget->hDetectingMember.iBits || !IsHandleValid(pTarget->hDetectingMember)) {
                    if (uiMemberCount > 1) {
                        CalculateDetectionLevel(pTarget);
                    } else {
                        pTarget->DetectionLevel = apDetectionState->DetectionLevel;
                        pTarget->SetDetectingMember(hmember, apDetectionState->GetLOS(), apDetectionState->Get360LOS());
                    }
                }

                DetectionLevels newDetectionLevel = pTarget->DetectionLevel;
                if (newDetectionLevel.Highest() > 0 && pTarget->fStealthPoints > 0.0f) {
                    const bool bSneaking = Actor_IsSneaking(apTarget);
                    const int iVisualThreshold = bSneaking ? iCombatStealthPointSneakDetectionVisualThreshold.uValue.i
                                                           : iCombatStealthPointDetectionVisualThreshold.uValue.i;
                    const float fSoundRadius = fCombatStealthPointDetectionSoundThresholdRadius.uValue.f;
                    int iSoundThreshold;
                    if (CombatUtilities_CalculateDistanceSquared_TESObjectREFR(apMember, apTarget) > fSoundRadius * fSoundRadius)
                        iSoundThreshold = 0x7fffffff;
                    else
                        iSoundThreshold = bSneaking ? iCombatStealthPointSneakDetectionSoundThreshold.uValue.i
                                                    : iCombatStealthPointDetectionSoundThreshold.uValue.i;
                    if (newDetectionLevel.sVisualLevel > iVisualThreshold ||
                        newDetectionLevel.sSoundLevel > iSoundThreshold)
                        pTarget->fStealthPoints = 0.0f;
                    else
                        newDetectionLevel.Clear();
                }

                if (newDetectionLevel.Highest() > 0) {
                    pTarget->fLastDetectedTimeStamp.fTimeStamp = AITimer_fTimer;
                    pTarget->LastDetectedLocation = targetWorldLoc;
                    pTarget->SetFlag(CombatActor::kKnown, true);
                    pTarget->SetFlag(CombatActor::kConfirmed, true);
                    if (apDetectionState->Get360LOS()) {
                        pTarget->SetLastSeen(targetWorldLoc, BGSWorldLocation(apDetectionState->LastVisibleLocation,
                                                                              targetWorldLoc.pSpace));
                    }
                }

                if (pTarget->IsKnown()) {
                    if (AITimer_fTimer - pTarget->fLastDetectedTimeStamp.fTimeStamp <
                            fCombatDetectionKnownTimeLimit.uValue.f &&
                        IsWithinDistance(targetWorldLoc, pTarget->LastDetectedLocation,
                                         fCombatDetectionKnownDistanceLimit.uValue.f)) {
                        pTarget->SetLastKnown(targetWorldLoc);
                    } else {
                        if (targetWorldLoc.pSpace != pTarget->LastKnownLocation.pSpace) {
                            pTarget->SetLastKnown(targetWorldLoc);
                            pTarget->SetFlag(CombatActor::kKnown, false);
                        } else {
                            pTarget->SetFlag(CombatActor::kKnown, false);
                        }
                    }
                }

                if (pTarget->DetectionLevel.sVisualLevel > 0 && newDetectionLevel.sVisualLevel <= 0) {
                    pTarget->SetLastKnown(targetWorldLoc);
                    pTarget->SetLost(true);
                }

                const bool bWasLost = pTarget->IsLost();
                if (!pTarget->IsLost() &&
                    AITimer_fTimer - pTarget->fLastKnownTimeStamp.fTimeStamp > fCombatDetectionLostTimeLimit.uValue.f)
                    pTarget->SetLost(true);
                else if (pTarget->IsKnown())
                    pTarget->SetLost(false);

                if (newDetectionLevel.Highest() < 0 && !pTarget->IsLost()) {
                    if (apDetectionState->GetLOS() && (!pTarget->IsKnown() || Actor_IsInvisible(apTarget))) {
                        pTarget->SetLost(true);
                    } else if (!pTarget->IsKnown()) {
                        const float fCheckDistance = fCombatDetectionLostCheckKnownDistance.uValue.f;
                        if (CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation(apMember, pTarget->LastKnownLocation) < fCheckDistance * fCheckDistance) {
                            BSPathingLocation memberPathingLocation;
                            Pathing_MakePathingLocation_Actor(BSTSingletonSDMBase_pinstanceS_Pathing, &memberPathingLocation, apMember);
                            if (CombatUtilities_CheckNavmeshLineOfSight(memberPathingLocation, pTarget->LastKnownLocation.Point))
                                pTarget->SetLost(true);
                            BSPathingLocation_dtor(&memberPathingLocation);
                        }
                    }
                }

                if (apDetectionState->DetectionLevel.Highest() == 0) {
                    if (apDetectionState->nDetectionType == 1) {
                        if (AITimer_fTimer - pTarget->fLastAttackTimeStamp.fTimeStamp >
                                fCombatDetectionAttackDuplicateTimeThreshold.uValue.f ||
                            DistanceSquared(pTarget->LastAttackLocation.Point, apDetectionState->DetectedEventLocation) >
                                fCombatDetectionAttackDuplicateDistanceThreshold.uValue.f *
                                    fCombatDetectionAttackDuplicateDistanceThreshold.uValue.f) {
                            pTarget->SetLastAttack(BGSWorldLocation(
                                CalculateModifiedAttackLocation(apMember, pTarget, NiPoint3(apDetectionState->DetectedEventLocation),
                                              apDetectionState->DetectionLevel.sVisualLevel >= 0),
                                targetWorldLoc.pSpace));
                            pTarget->fStealthPoints =
                                NiMin(pTarget->fStealthPoints, fCombatStealthPointAttackedMaxValue.uValue.f);
                            if (uiSearchCount > 0)
                                AddSearchLocation(apTarget, pTarget->LastAttackLocation,
                                                  CombatSearchLocation::TYPE_ATTACK,
                                                  apDetectionState->DetectionLevel.sVisualLevel >= 0
                                                      ? fCombatSearchLocationAttackSeenRadius.uValue.f
                                                      : fCombatSearchLocationAttackHeardRadius.uValue.f,
                                                  -FLT_MAX);
                        }
                    } else {
                        if (AITimer_fTimer - pTarget->fLastDetectedEventTimeStamp.fTimeStamp >
                                fCombatDetectionEventDuplicateTimeThreshold.uValue.f ||
                            DistanceSquared(pTarget->LastDetectedEventLocation.Point,
                                            apDetectionState->DetectedEventLocation) >
                                fCombatDetectionEventDuplicateDistanceThreshold.uValue.f *
                                    fCombatDetectionEventDuplicateDistanceThreshold.uValue.f) {
                            pTarget->SetLastDetectedEvent(
                                BGSWorldLocation(apDetectionState->DetectedEventLocation, targetWorldLoc.pSpace));
                            pTarget->fStealthPoints =
                                NiMin(pTarget->fStealthPoints, fCombatStealthPointDetectedEventMaxValue.uValue.f);
                            if (uiSearchCount > 0)
                                AddSearchLocation(apTarget, pTarget->LastDetectedEventLocation,
                                                  CombatSearchLocation::TYPE_EVENT,
                                                  apDetectionState->DetectionLevel.sVisualLevel >= 0
                                                      ? fCombatSearchLocationEventSeenRadius.uValue.f
                                                      : fCombatSearchLocationEventHeardRadius.uValue.f,
                                                  -FLT_MAX);
                        }
                    }
                }

                pTarget->SetSuspected(AITimer_fTimer - pTarget->fLastKnownTimeStamp.fTimeStamp <
                                          fCombatDetectionSuspectedKnownTimeLimit.uValue.f ||
                                      AITimer_fTimer - pTarget->fLastAttackTimeStamp.fTimeStamp <
                                          fCombatDetectionSuspectedAttackTimeLimit.uValue.f);
                pTarget->SetConfirmed(pTarget->IsConfirmed() || pTarget->fLastDetectedTimeStamp.fTimeStamp != -FLT_MAX ||
                                     (pTarget->IsSuspected() &&
                                      pTarget->fLastAttackTimeStamp.fTimeStamp - pTarget->fSuspectedTimeStamp.fTimeStamp >
                                          fCombatDetectionConfirmedAttackTime.uValue.f));

                if (uiSearchCount > 0 && bWasLost && !pTarget->IsLost() && apMember != (Actor*)TESObjectREFR_pPlayerRefr &&
                    Actor_IsInActiveCombat(apMember))
                    CombatDialogueManager_StartDialogue_Actor_TESObjectREFR(BSTSingletonSDMBase_pinstanceS_CombatDialogueManager, apMember, apTarget, 5, bPreviouslyDetected ? 0x49 : 0x45, true, -1.0f);

                ePriority = DETECTION_PRIORITY_NORMAL;
                CombatController* pCombatController = (CombatController*)apMember->pCombatController;
                if (pCombatController && pCombatController->hTarget.iBits == pTarget->hActor.iBits) {
                    CombatState_UpdateDetection(pCombatController->pCombatState, apTarget, apDetectionState);
                    ePriority = apTarget == (Actor*)TESObjectREFR_pPlayerRefr ? DETECTION_PRIORITY_CRITICAL : DETECTION_PRIORITY_HIGH;
                } else if (apTarget != (Actor*)TESObjectREFR_pPlayerRefr && hmember.iBits != pTarget->hDetectingMember.iBits) {
                    const float fDistanceSquared = CombatUtilities_CalculateDistanceSquared_TESObjectREFR(apMember, apTarget);
                    if (fDistanceSquared >
                        fCombatDetectionLowPriorityDistance.uValue.f * fCombatDetectionLowPriorityDistance.uValue.f)
                        ePriority = DETECTION_PRIORITY_LOW;
                    else if (fDistanceSquared > fCombatDetectionVeryLowPriorityDistance.uValue.f *
                                                    fCombatDetectionVeryLowPriorityDistance.uValue.f)
                        ePriority = DETECTION_PRIORITY_VERY_LOW;
                }
            }
        }
    }
    return (DETECTION_PRIORITY)ePriority;
}
}   // namespace ns_CombatGroup_UpdateDetection
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x141028210  game/ai/combat/CombatGroup.cpp:2011
namespace ns_CombatGroup_GetTargetDetectionLevel {
struct Local10;
struct Result1;

struct Local10
{
	char pad00[0x8];
};

struct Result1
{
	char pad00[0xc];
	unsigned int uc;
	unsigned short u10;
	char pad12[0x2];
	float f14;
};

unsigned __int64 Actor_GetActorHandle(unsigned __int64, void*);
Result1* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(unsigned __int64, unsigned __int64);

unsigned int CombatGroup_GetTargetDetectionLevel(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Local10 kLocal10;
	if (auiArg1)
	{
	unsigned __int64 actorHandle = Actor_GetActorHandle(auiArg1, &kLocal10);
	Result1* bSUntypedPointerHandle = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(auiArg0, actorHandle);
	if (bSUntypedPointerHandle)
	{
	if ((short)((unsigned short)bSUntypedPointerHandle->u10) > 0)
	{
	unsigned int v0 = bSUntypedPointerHandle->uc >> 0x11;
	if (0.0f < bSUntypedPointerHandle->f14 || ((unsigned char)(v0) & 1))
	{
	return 0;
	}
	}
	return (short)((unsigned short)bSUntypedPointerHandle->u10);
	}
	}
	return 0xfffffc18;
}
}   // namespace ns_CombatGroup_GetTargetDetectionLevel

// @f4 0x141028280  game/ai/combat/CombatGroup.cpp:2029
namespace ns_CombatGroup_GetTargetDetectionData {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() { this->handle = 0; }
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

class Actor
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};


class CombatTarget
{
public:
    bool IsLost() const
    {
        return (static_cast<uint8_t>(flags >> 17) & 1) != 0;
    }

    int GetDetectionLevel() const
    {
        if (detectionLevel > 0 && (fStealthPoints > 0.0f || IsLost()))
        {
            return 0;
        }
        return detectionLevel;
    }

    uint32_t hActor_iBits;
    uint32_t fWeightedDPS;
    uint32_t fCombatStrength;
    uint32_t flags;             // 0x0c
    int16_t detectionLevel;     // 0x10
    uint16_t pad12;
    float fStealthPoints;                // 0x14
    uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30;
    uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50;
    uint64_t LastSeenLocation_pSpace; uint64_t unk60; uint64_t unk68; uint64_t unk70;
    uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90;
    uint64_t unk98; uint64_t unkA0; uint32_t unkA8;
    AITimeStamp lastDetectedTimeStamp; // 0xac
};

class CombatGroup
{
public:
    const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> handle) const;
    bool GetTargetDetectionData(Actor* apTarget, int& ariDetectionLevel, AITimeStamp& arfLastDetectedTimeStamp,
        bool& arbKnown, bool& arbLost, bool& arbSuspected, bool& arbInvestigated, bool& arbConfirmed) const;
};

// src: PC_PDB_2019 0x141028280
bool CombatGroup::GetTargetDetectionData(Actor* apTarget, int& ariDetectionLevel, AITimeStamp& arfLastDetectedTimeStamp,
    bool& arbKnown, bool& arbLost, bool& arbSuspected, bool& arbInvestigated, bool& arbConfirmed) const
{
    const CombatTarget* target = apTarget ? GetCombatTargetForActor(apTarget->GetActorHandle()) : 0;
    if (target)
    {
        ariDetectionLevel = target->GetDetectionLevel();
        arfLastDetectedTimeStamp = target->lastDetectedTimeStamp;
        arbKnown = (target->flags & 0x10000) != 0;
        arbLost = (target->flags & 0x20000) != 0;
        arbSuspected = (target->flags & 0x100000) != 0;
        arbInvestigated = (target->flags & 0x400000) != 0;
        arbConfirmed = (target->flags & 0x200000) != 0;
    }
    else
    {
        ariDetectionLevel = -1000;
        arfLastDetectedTimeStamp.fTimeStamp = -FLT_MAX;
        arbKnown = false;
        arbLost = false;
        arbSuspected = false;
        arbInvestigated = false;
        arbConfirmed = false;
    }
    return target != 0;
}
}   // namespace ns_CombatGroup_GetTargetDetectionData

// @f4 0x1410286f0  game/ai/combat/CombatGroup.cpp:2132
namespace ns_CombatGroup_GetTargetIdentified {
extern const float real_ff7fffff;

struct Entry
{
    char pad00[0xAC];
    float value;   // 0xac
};

struct Source;
void* Actor_GetActorHandle(Source* source, uint32_t* out);

class CombatGroup
{
public:
    Entry* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(void* key);
    bool CombatGroup_GetTargetIdentified(Source* source);
};

bool CombatGroup::CombatGroup_GetTargetIdentified(Source* source)
{
    if (source)
    {
        uint32_t tmp;
        Entry* entry = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(Actor_GetActorHandle(source, &tmp));
        if (entry && real_ff7fffff != entry->value)
            return true;
    }
    return false;
}
}   // namespace ns_CombatGroup_GetTargetIdentified

// @f4 0x141028750  game/ai/combat/CombatGroup.cpp:2141
extern "C" void* Actor_GetActorHandle(void* self, void* out);
extern "C" void* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(void* self, void* arg);
extern "C" float real_ff7fffff;

extern "C" bool CombatGroup_GetTargetHostile(void* self, void* arg)
{
    if (arg == nullptr) {
        goto fail;
    }
    {
        void* out;
        void* r = Actor_GetActorHandle(arg, &out);
        void* p = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(self, r);
        if (p == nullptr) {
            goto fail;
        }
        if (real_ff7fffff == *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p) + 0xB4)) {
            goto fail;
        }
    }
    return true;
fail:
    return false;
}

// @f4 0x1410287b0  game/ai/combat/CombatGroup.cpp:2150
namespace ns_CombatGroup_GetTargetObserved {
// addr: 0x1410287b0
// src: PC_PDB_2019 0x1410287b0
// src: public symbol name, PC_PDB_2019 0x1410287b0

class BSReadWriteLock;
class LocalActor;
class CombatTarget;
class CombatGroup;

struct BSPointerHandle {
    uint32_t m_uiHandle;
};

// BSReadWriteLock::LockForRead, UnlockRead, Actor::GetActorHandle, CombatGroup::GetCombatTargetForActor
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* self) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* self) throw();
extern BSPointerHandle* Actor_GetActorHandle(LocalActor* self, BSPointerHandle* result) throw();
extern const CombatTarget* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(const CombatGroup* self, BSPointerHandle* ahActor) throw();

class BSReadWriteLock {
public:
    void LockForRead() { BSReadWriteLock_LockForRead(this); }
    void UnlockRead() { BSReadWriteLock_UnlockRead(this); }

    uint32_t uiWriterThread;
    int32_t uiLock;
};

// Holds a read lock for the lifetime of the scope.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

private:
    BSReadWriteLock* pLock;
};

// A combat group's record of one target; the two floats hold -FLT_MAX until set.
class CombatTarget {
public:
    uint8_t ucUnknown00[0xAC];
    float fUnknownAC;
    uint32_t uiUnknownB0;
    float fUnknownB4;
};

class CombatGroup {
public:
    bool CombatGroup_GetTargetObserved(LocalActor* apTarget) const;

    uint8_t ucUnknown000[0x120];
    mutable BSReadWriteLock Lock;
};

// CombatGroup::GetTargetObserved
bool CombatGroup::CombatGroup_GetTargetObserved(LocalActor* apTarget) const {
    BSAutoReadLock lock(&Lock);
    if (apTarget) {
        BSPointerHandle hTarget;
        const CombatTarget* pTarget = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(this, Actor_GetActorHandle(apTarget, &hTarget));
        if (pTarget && (-FLT_MAX != pTarget->fUnknownAC || -FLT_MAX != pTarget->fUnknownB4)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatGroup_GetTargetObserved

// @f4 0x1410289f0  game/ai/combat/CombatGroup.cpp:2204
namespace ns_CombatGroup_GetTargetLastSeenLocation {
// CombatGroup_GetTargetLastSeenLocation: fetches the last known position record for a_ref if it is younger than a_maxAge,
// copying it to a_out. Returns whether a fresh record was found.

struct RefHandle
{
    RefHandle() {}

    uint32_t value;
};

struct TESObjectREFR
{
    RefHandle Actor_GetActorHandle();
};

struct KnownPosition
{
    unsigned char pad00[0x48];
    float x;
    float y;
    float z;
    uint32_t pad54;
    void* cell;
    unsigned char pad60[0x48];
    float timestamp;
};

struct BGSWorldLocation
{
    float Point_x;
    float Point_y;
    float Point_z;
    uint32_t pad0c;
    void* pSpace;
};

extern float AITimer_fTimer;

struct CombatGroup
{
    bool CombatGroup_GetTargetLastSeenLocation(TESObjectREFR* a_ref, BGSWorldLocation& a_out, float a_maxAge);
    KnownPosition* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(const RefHandle& a_handle);
};

bool CombatGroup::CombatGroup_GetTargetLastSeenLocation(TESObjectREFR* apTarget, BGSWorldLocation& arLastSeenLocation, float afMaxTime)
{
    KnownPosition* known;
    if (apTarget && (known = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(apTarget->Actor_GetActorHandle())) != 0 &&
        AITimer_fTimer - known->timestamp < afMaxTime) {
        arLastSeenLocation.Point_x = known->x;
        arLastSeenLocation.Point_y = known->y;
        arLastSeenLocation.Point_z = known->z;
        arLastSeenLocation.pSpace = known->cell;
    } else {
        known = 0;
    }
    return known != 0;
}
}   // namespace ns_CombatGroup_GetTargetLastSeenLocation

// @f4 0x141028c40  game/ai/combat/CombatGroup.cpp:2268
namespace ns_CombatGroup_GetTargetLastSuspectedLocation {



template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle.Handle) {}

	HANDLE Handle;
};

class Actor
{
public:
	BSPointerHandle<Actor> GetActorHandle();
};

// The combat system's current time (no symbol yet).
extern float AITimer_fTimer_global;

class CombatTarget
{
public:
	unsigned char pad00[0x18];
	BGSWorldLocation LastDetectedLocation;
	unsigned char pad30[0x78 - 0x30];
	BGSWorldLocation LastSeenLocation;
	unsigned char pad90[0xb0 - 0x90];
	float fLastDetectedTime;
	float fLastSeenTime;
};

class CombatGroup
{
public:
	const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> ahActor) const;
	bool GetTargetLastSuspectedLocation(Actor* apTarget, BGSWorldLocation& arLastSuspectedLocation, float afMaxTime) const;
};

// A target this group has seen or detected within the given time, or null.
inline const CombatTarget* FindRecentTarget(const CombatGroup* apGroup, Actor* apTarget, float afMaxTime)
{
	if (apTarget)
	{
		const CombatTarget* pTarget = apGroup->GetCombatTargetForActor(apTarget->GetActorHandle());
		if (pTarget)
		{
			const float currentTime = AITimer_fTimer_global;
			if (currentTime - pTarget->fLastSeenTime < afMaxTime || currentTime - pTarget->fLastDetectedTime < afMaxTime)
			{
				return pTarget;
			}
		}
	}
	return 0;
}

// src: PC_PDB_2019 0x141028c40
bool CombatGroup::GetTargetLastSuspectedLocation(Actor* apTarget, BGSWorldLocation& arLastSuspectedLocation, float afMaxTime) const
{
	const CombatTarget* pTarget = FindRecentTarget(this, apTarget, afMaxTime);
	if (pTarget)
	{
		arLastSuspectedLocation = pTarget->fLastSeenTime > pTarget->fLastDetectedTime ? pTarget->LastSeenLocation : pTarget->LastDetectedLocation;
	}
	return pTarget != 0;
}
}   // namespace ns_CombatGroup_GetTargetLastSuspectedLocation

// @f4 0x141029010  game/ai/combat/CombatGroup.cpp:2333
namespace ns_CombatGroup_GetMaxTargetDetectionLevel {
struct DetectionLevels {
    short sVisualLevel;
    short sSoundLevel;
};
struct CombatFlagsT {
    int value;
    bool IsSet(int bit) const { return ((unsigned)value >> bit) & 1; }
};
struct CombatActor {
    unsigned hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT Flags;
};
struct CombatTarget : CombatActor {
    DetectionLevels DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    float fLastSeenTimeStamp;
    float fLastDetectedTimeStamp;
    float fLastKnownTimeStamp;
    float fLastAttackTimeStamp;
    float fLastDetectedEventTimeStamp;
    float fSuspectedTimeStamp;
    float fLostTimeStamp;
    unsigned hDetectingMember;
    unsigned short usAttackerCount;
};

struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    const CombatTarget& operator[](unsigned i) const { return ((const CombatTarget*)data)[i]; }
};

class CombatGroup {
public:
    unsigned uiGroupID;
    unsigned uiGroupNum;
    CombatTargetArray TargetArray;

    int GetMaxTargetDetectionLevel() const;
};

// src: PC_PDB_2019 0x141029010
int CombatGroup::GetMaxTargetDetectionLevel() const
{
    int best = -1000;
    for (unsigned i = 0; i < TargetArray.size; i++) {
        const CombatTarget& t = TargetArray[i];
        int level = (t.DetectionLevel.sVisualLevel > 0 && (0.0f < t.fStealthPoints || t.Flags.IsSet(17))) ? 0 : t.DetectionLevel.sVisualLevel;
        best = (best > level) ? best : level;
    }
    return best;
}
}   // namespace ns_CombatGroup_GetMaxTargetDetectionLevel

// @f4 0x141029a80  game/ai/combat/CombatGroup.cpp:2448
namespace ns_CombatGroup_CreateFlankingAvoidNodeArray {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() throw() {}
  NiPoint3(float a, float b, float c) throw() : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) throw() : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator+(const NiPoint3 &p) const throw() {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator-(const NiPoint3 &p) const throw() {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator*(float f) const throw() {
    return NiPoint3(x * f, y * f, z * f);
  }
  float SqrLength() const throw() { return x * x + y * y + z * z; }
};
extern float fMovementTargetAvoidCost_uValue_str;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();

class BSPathingAvoidNode {
public:
  NiPoint3 Point1, Point2;
  float fRadius, fCost;
  int eType;
  BSPathingAvoidNode(const NiPoint3 &p, float r, float c) throw()
      : Point1(p), fRadius(r), fCost(c), eType(0) {}
};
template <class T, class Allocator> struct BSTArray {
  Allocator allocator;
  BSTArrayBase array;
};
template <class T, class Allocator>
struct BSTArrayRefCounted : public BSTArray<T, Allocator> {
  unsigned m_uiRefCount;
};
class BSPathingAvoidNodeArray
    : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> {
public:
  BSPathingAvoidNodeArray() throw() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&array);
    m_uiRefCount = 0;
  }
  void push_back(const BSPathingAvoidNode &n) throw() {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f(&allocator);
    unsigned index = array.AddUninitialized(f, allocator.capacity, sizeof(n));
    new (static_cast<BSPathingAvoidNode *>(allocator.data) + index)
        BSPathingAvoidNode(n);
  }
};
class CombatGroup {
public:
  BSPathingAvoidNodeArray *
  CreateFlankingAvoidNodeArray(Actor *, const NiPoint3 &, float,
                               BSPathingAvoidNodeArray *) const;
  void ComputeTargetBoundingBox(NiPoint3 *apCorners,
                                bool abAlreadyInitialized) const throw();
};
// src: PC_PDB_2019 0x141029a80
BSPathingAvoidNodeArray *CombatGroup::CreateFlankingAvoidNodeArray(
    Actor *, const NiPoint3 &, float,
    BSPathingAvoidNodeArray *apExistingAvoidNodeArray) const {
  float fRadius = 1024.0f;
  NiPoint3 corners[8];
  ComputeTargetBoundingBox(corners, false);
  NiPoint3 center = (corners[0] + corners[7]) * 0.5f;
  float fLengthSq = (corners[0] - corners[7]).SqrLength();
  if (fLengthSq > 1048576.0f)
    fRadius = sqrtf(fLengthSq);
  BSPathingAvoidNodeArray *result = apExistingAvoidNodeArray;
  if (!result) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void *storage = MemoryManager_Allocate(
        reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), 32, 0, false);
    result = new (storage) BSPathingAvoidNodeArray;
  }
  result->push_back(BSPathingAvoidNode(center, fRadius, fMovementTargetAvoidCost_uValue_str * 4.0f));
  return result;
}
}   // namespace ns_CombatGroup_CreateFlankingAvoidNodeArray

// @f4 0x14102a0c0  game/ai/combat/CombatGroup.cpp:2591
namespace ns_CombatGroup_FindClosestMemberToLocation {
// src: PC_PDB_2019 0x14102a0c0

class Actor;

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};


template <class T>
class NiPointer {
public:
    T* m_pObject;
    T* m_pSecond;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

template <class T, class H>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut) throw();
};


struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

class TESObjectREFR {
public:
    unsigned char pad00[0x20];
    BSHandleRefObject m_refObject;

    BGSWorldLocation GetWorldLocation() const throw();
};

class Actor : public TESObjectREFR {
public:
    bool IsInActiveCombat() const throw();
};

struct CombatMember {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    unsigned char pad04[0x14];
};

struct CombatMemberArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

class CombatGroup {
public:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    unsigned char pad08[0x18];
    CombatMemberArray MemberArray;

    Actor* FindClosestMemberToLocation(BGSWorldLocation const& arWorldLoc, Actor* apIgnoreMember, float afMaxDistance) const;
};

extern float real_7f7fffff;
extern Actor* pPlayer_2;

static inline void ReleaseActor(Actor* apActor) throw()
{
    BSHandleRefObject* pRef = &apActor->m_refObject;
    long iRemaining = _InterlockedExchangeAdd(&pRef->m_refCount, -1) - 1;
    if ((iRemaining & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))pRef->m_vtable[1])(pRef);
}

// src: PC_PDB_2019 0x14102a0c0
Actor* CombatGroup::FindClosestMemberToLocation(BGSWorldLocation const& arWorldLoc, Actor* apIgnoreMember, float afMaxDistance) const
{
    float fMaxDistanceSquared;
    if (afMaxDistance == real_7f7fffff)
        fMaxDistanceSquared = real_7f7fffff;
    else
        fMaxDistanceSquared = afMaxDistance * afMaxDistance;

    Actor* pClosest = 0;
    unsigned int uiCount = MemberArray.size;
    for (unsigned int i = 0; i < uiCount; ++i) {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMember = ((CombatMember*)MemberArray.data)[i].hActor;
        {
            NiPointer<Actor> spmember;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hMember, spmember);
            spmember.m_pSecond = spmember.m_pObject;
            Actor* pMember = spmember.m_pObject;
            if (pMember) {
            if (pMember != apIgnoreMember && pMember != pPlayer_2 && pMember->IsInActiveCombat()) {
                BGSWorldLocation memberWorldLoc = pMember->GetWorldLocation();
                float fDistance = arWorldLoc.GetDistanceSquared(memberWorldLoc);
                if (fDistance < fMaxDistanceSquared) {
                    fMaxDistanceSquared = fDistance;
                    pClosest = pMember;
                }
                ReleaseActor(pMember);
            } else {
                ReleaseActor(pMember);
            }
            }
        }
    }
    return pClosest;
}
}   // namespace ns_CombatGroup_FindClosestMemberToLocation

// @f4 0x14102bf90  game/ai/combat/CombatGroup.cpp:3527
namespace ns_CombatGroup_UpdateSearchLocations {
// src: PC_PDB_2019 0x14102bf90  CombatGroup::UpdateSearchLocations

// src: PC_PDB_2019 0x14102bf90 (name, declaration, CombatGroup layout); setting names from the symbol map

extern SettingT<GameSettingCollection> fCombatSearchLocationRemoveScoreThreshold;
extern SettingT<GameSettingCollection>* pCombatSearchLocationScoreArray[];  // base score setting per search-location type
extern float AITimer_fTimer;                                // current AI timer time
extern float real_7f7fffff;                                // validity upper bound

class AITimeStamp
{
public:
    bool IsValid() const { return fTime > -FLT_MAX && fTime < real_7f7fffff; }
    float GetAge() const { return AITimer_fTimer - fTime; }

    float fTime;
};

class CombatSearchLocation
{
public:
    enum FLAGS
    {
        kFlag_Assigned = 1
    };

    float GetScore() const { return pCombatSearchLocationScoreArray[iType]->uValue.f - TimeStamp.GetAge(); }
    void SetAssigned(bool abSet)
    {
        if (abSet)
            uiFlags |= kFlag_Assigned;
        else
            uiFlags &= ~kFlag_Assigned;
    }

    char _pad0[0x1c];
    int iType;                // 1c
    AITimeStamp TimeStamp;    // 20
    unsigned int _pad24;
    unsigned int uiFlags;     // 28
    unsigned int _pad2c;
};

template <class T>
class BSTSearchLocationArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    void RemoveFast(uint32_t index)
    {
        uint32_t n = (size - index - 1 < 1) ? size - index - 1 : 1;
        MoveItems(data, index, size - n, n, sizeof(T));
        --size;
    }
};

class CombatGroup
{
public:
    struct SearchLocationAssignedFunctor
    {
        CombatSearchLocation& rLocation;
    };

    int ForEachActiveMemberT(const SearchLocationAssignedFunctor& afunctor, bool abArg) throw();
    void UpdateSearchLocations();

    char _pad0[0xe0];
    BSTSearchLocationArray<CombatSearchLocation> SearchLocations;  // e0
};

void CombatGroup::UpdateSearchLocations()
{
    for (uint32_t i = 0; i < SearchLocations.size; ++i)
    {
        CombatSearchLocation& rLocation = SearchLocations[i];
        if (rLocation.TimeStamp.IsValid() && rLocation.GetScore() >= fCombatSearchLocationRemoveScoreThreshold.uValue.f)
        {
            SearchLocationAssignedFunctor functor = { rLocation };
            bool bAssigned = ForEachActiveMemberT(functor, false) != 0;
            SearchLocations[i].SetAssigned(bAssigned);
        }
        else
        {
            SearchLocations.RemoveFast(i);
            --i;
        }
    }
}
}   // namespace ns_CombatGroup_UpdateSearchLocations

// @f4 0x14102cf50  game/ai/combat/CombatGroup.cpp:3234
namespace ns_CombatGroup_UpdateSearchArea {
struct CombatGroup
{
    uint8_t pad0[0xc0];
    float SearchCenter_Point_x;
    float SearchCenter_Point_y;
    float SearchCenter_Point_z;
    uint8_t padcc[0x4];
    TESForm* SearchCenter_pSpace;
    float fSearchRadius;
    bool UpdateSearchArea();
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
    uint8_t padc[0x4];
    void* m10;
};

extern float real_43000000;
extern float real_45800000;

void CombatGroup_UpdateSearchLocations(CombatGroup*);
void CombatGroup_ComputeSearchArea(CombatGroup*);
float BGSWorldLocation_GetDistanceSquared(StackObj20*, CombatGroup*, float);
void CombatGroup_BuildSearchTeleportDoorArray(CombatGroup*);

bool CombatGroup::UpdateSearchArea()
{
    StackObj20 oldCenter;
    CombatGroup_UpdateSearchLocations(this);
    float value2 = SearchCenter_Point_x;
    void* value3 = SearchCenter_pSpace;
    float value4 = SearchCenter_Point_z;
    oldCenter.m10 = value3;
    float value5 = fSearchRadius;
    oldCenter.m0 = value2;
    float value6 = SearchCenter_Point_y;
    oldCenter.m4 = value6;
    oldCenter.m8 = value4;
    CombatGroup_ComputeSearchArea(this);
    if (value5 > fSearchRadius + real_43000000 ||
        value5 < fSearchRadius - real_43000000 ||
        BGSWorldLocation_GetDistanceSquared(&oldCenter, (CombatGroup*)(&SearchCenter_Point_x), real_43000000) > real_45800000)
    {
        CombatGroup_BuildSearchTeleportDoorArray(this);
        return true;
    }
    return false;
}
}   // namespace ns_CombatGroup_UpdateSearchArea

// @f4 0x14102dac0  game/ai/combat/CombatGroup.cpp:3548
namespace ns_CombatGroup_FindSearchDoor {
class TESObjectREFR;
class Actor;
template <int Bits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
  BSUntypedPointerHandle(unsigned n) : handle(n) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned n) : H(n) {}
  BSPointerHandle(const BSPointerHandle &other) : H(other.handle) {}
  template <class U>
  BSPointerHandle(const BSPointerHandle<U, H> &other) : H(other.id()) {}
  unsigned id() const { return this->handle; }
};
typedef BSPointerHandle<TESObjectREFR> ObjectHandle;

extern const NiPoint3 NiPoint3_ZERO;
class BGSWorldLocation {
public:
  NiPoint3 Point;
  TESForm *pSpace;
  BGSWorldLocation() throw() : pSpace(0) {
    Point.x = NiPoint3_ZERO.x;
    Point.y = NiPoint3_ZERO.y;
    Point.z = NiPoint3_ZERO.z;
  }
  float GetDistanceSquared(const BGSWorldLocation &) const throw();
};
class DoorTeleportData {
public:
  void GetTeleportWorldLocation(BGSWorldLocation &) throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  DoorTeleportData *GetTeleport() const throw();
  BGSWorldLocation GetWorldLocation() const throw();
};
class CombatState {
public:
  bool CheckMovement(const BGSWorldLocation &) throw();
};
class CombatController {
public:
  char combatData[0x48];
  CombatState *pCombatState;
};
class TESRace {
public:
  char components[0x1a0];
  unsigned flags;
  bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class Actor : public TESObjectREFR {
public:
  char runtimeData[0x328 - 0x30];
  CombatController *pCombatController;
  char actorData[0x418 - 0x330];
  TESRace *pRace;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *obj) {
    T *old = ptr;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      ptr = obj;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() { Release(); }
  T *operator->() const { return ptr; }
  void reset() {
    if (ptr) {
      NiPointer<T> previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Release() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.handle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.ptr != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefHandles;
extern int Actor_GetProcessLevel(const Actor *) throw();
class CombatUtilities {
public:
  static bool CanActorExistInSpace(Actor *, const BGSWorldLocation &) throw();
};
struct CombatSearchDoor {
  ObjectHandle hDoor, hLinkedDoor;
  unsigned char ucFailedAttempts;
  bool bInvestigated, bReserved;
};
extern unsigned iCombatSearchDoorFailureMax_uValue_str;
class CombatGroup {
public:
  char groupData[0xf8];
  struct DoorArray : BSTArrayHeapAllocator, BSTArrayBase {
    const CombatSearchDoor &operator[](unsigned i) const {
      return static_cast<const CombatSearchDoor *>(data)[i];
    }
  } SearchTeleportDoors;
  TESObjectREFR *FindSearchDoor(Actor *, float) const;
};
// src: PC_PDB_2019 0x14102dac0
TESObjectREFR *CombatGroup::FindSearchDoor(Actor *apMember,
                                           float afMaxDistance) const {
  if (apMember->pRace->TestFlag(20))
    return 0;
  CombatController *controller = apMember->pCombatController;
  BGSWorldLocation memberWorldLoc = apMember->GetWorldLocation();
  float closest = afMaxDistance * afMaxDistance;
  TESObjectREFR *result = 0;
  bool highProcess = Actor_GetProcessLevel(apMember) == 0;
  for (unsigned i = 0; i < SearchTeleportDoors.size; ++i) {
    const CombatSearchDoor &door = SearchTeleportDoors[i];
    NiPointer<TESObjectREFR> spdoor;
    RefHandles::GetSmartPointer(door.hDoor, spdoor);
    NiPointer<TESObjectREFR> splinkedDoor;
    RefHandles::GetSmartPointer(door.hLinkedDoor, splinkedDoor);
    bool haveDoors = spdoor.ptr && splinkedDoor.ptr;
    if (!haveDoors)
      continue;
    if (door.ucFailedAttempts <= iCombatSearchDoorFailureMax_uValue_str && !door.bReserved &&
        !door.bInvestigated) {
      DoorTeleportData *teleport = spdoor->GetTeleport();
      if (teleport) {
        bool canSearch = highProcess;
        if (!canSearch) {
          BGSWorldLocation teleportWorldLoc;
          teleport->GetTeleportWorldLocation(teleportWorldLoc);
          canSearch =
              CombatUtilities::CanActorExistInSpace(apMember, teleportWorldLoc);
        }
        if (canSearch) {
          BGSWorldLocation doorWorldLoc = spdoor->GetWorldLocation();
          bool reachable =
              !controller ||
              controller->pCombatState->CheckMovement(doorWorldLoc);
          if (reachable) {
            float distance = memberWorldLoc.GetDistanceSquared(doorWorldLoc);
            if (distance < closest) {
              result = spdoor.ptr;
              closest = distance;
            } else {
              continue;
            }
          }
        }
      }
    }
  }
  return result;
}
}   // namespace ns_CombatGroup_FindSearchDoor

// @f4 0x141030020  game/ai/combat/CombatGroup.cpp:1945
namespace ns_CombatGroup_CalculateDetectionLevel {

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* Get() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};



// Turns handles into objects.  src: PC_PDB_2019
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};


class Actor;

// src: PC_PDB_2019 (DetectionLevels)
class DetectionLevels
{
public:
    DetectionLevels() : sVisualLevel(-1000), sSoundLevel(-1000) {}
    DetectionLevels(short asVisualLevel, short asSoundLevel) : sVisualLevel(asVisualLevel), sSoundLevel(asSoundLevel) {}
    bool Merge(DetectionLevels aLevels);
    void Reset()
    {
        sVisualLevel = -1000;
        sSoundLevel = -1000;
    }

    short sVisualLevel;
    short sSoundLevel;
};

// src: PC_PDB_2019 (DETECTION_PRIORITY)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_COMBAT = 3
};

// src: PC_PDB_2019 (DetectionState)
class DetectionState
{
public:
    char pad000[0x4c];
    DetectionLevels DetectionLevel;
    unsigned int nDetectionType : 2;
    unsigned int bLOS : 1;
    unsigned int b360LOS : 1;
    unsigned int nLOSLocation : 3;
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    DetectionState* RequestDetectionState(Actor* asptarget, DETECTION_PRIORITY aePriority);
};

// Actor::GetProcessLevel.  src: PC_PDB_2019
int Actor_GetProcessLevel(const Actor* apActor);

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apA, const TESObjectREFR* apB);
};

// src: PC_PDB_2019 (CombatFlagsT<int>)
template <class T> struct CombatFlagsT
{
    void SetFlag(T aFlag, bool abSet)
    {
        if (abSet) Flags |= aFlag;
        else Flags &= ~aFlag;
    }
    void ClearFlag(T aFlag) { Flags &= ~aFlag; }

    T Flags;
};

// src: PC_PDB_2019 (CombatActor)
struct CombatActor
{
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 (CombatTarget)
class CombatTarget : public CombatActor
{
public:
    DetectionLevels DetectionLevel;
    char pad014[0xb0];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hDetectingMember;
};

// src: PC_PDB_2019 (CombatMember)
class CombatCluster;
struct CombatMember : public CombatActor
{
    CombatCluster* spCluster;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

// The range at which grouped low-process members share detection.
extern const float fCombatDetectionLowDetectionDistance_uValue_str;
static inline bool IsWithinShareRange(const Actor* apMember, const Actor* asptarget)
{
    const float fShareRange = fCombatDetectionLowDetectionDistance_uValue_str;
    return !(CombatUtilities::CalculateDistanceSquared(apMember, asptarget) >= fShareRange * fShareRange);
}

template <class T> struct CombatHandlePtr
{
    NiPointer<T> sp;
    T* pPtr;
};

// The null actor handle.
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatGroup)
class CombatGroup
{
public:
    void CalculateDetectionLevel(CombatTarget* apCombatTarget) const;

    unsigned int uiGroupID;
    char pad004[0x1c];
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
};

// src: PC_PDB_2019 0x141030020
void CombatGroup::CalculateDetectionLevel(CombatTarget* apCombatTarget) const
{
    apCombatTarget->DetectionLevel.Reset();
    apCombatTarget->hDetectingMember = BSUntypedPointerHandle_21_5_hNull;
    apCombatTarget->Flags.ClearFlag(0xc0000);
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget = apCombatTarget->hActor;
    CombatHandlePtr<Actor> spt;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTarget, spt.sp);
    spt.pPtr = spt.sp.Get();
    NiPointer<Actor>& sptarget = spt.sp;
    if (sptarget)
    {
        for (unsigned int i = 0; i < MemberArray.size; ++i)
        {
            const CombatMember& rMember = this->MemberArray[i];
            BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMember = rMember.hActor;
            CombatHandlePtr<Actor> spmember;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hMember, spmember.sp);
            spmember.pPtr = spmember.sp.Get();
            Actor* const pMember = spmember.pPtr;
            if (pMember)
            {
                if (Actor_GetProcessLevel(pMember) == 0)
                {
                    DetectionState* pState = pMember->RequestDetectionState(sptarget, DETECTION_PRIORITY_COMBAT);
                    if (apCombatTarget->DetectionLevel.Merge(pState ? pState->DetectionLevel : DetectionLevels()))
                    {
                        bool b360LOS = pState ? pState->b360LOS : false;
                        bool bLOS = pState ? pState->bLOS : false;
                        apCombatTarget->hDetectingMember = rMember.hActor;
                        apCombatTarget->Flags.SetFlag(0x40000, bLOS);
                        apCombatTarget->Flags.SetFlag(0x80000, b360LOS);
                    }
                }
                else
                {
                    DetectionLevels levels = (Actor_GetProcessLevel(sptarget) != 0 && IsWithinShareRange(pMember, sptarget))
                                                 ? DetectionLevels(100, 100)
                                                 : DetectionLevels();
                    if (apCombatTarget->DetectionLevel.Merge(levels))
                    {
                        apCombatTarget->hDetectingMember = rMember.hActor;
                        apCombatTarget->Flags.SetFlag(0x40000, levels.sVisualLevel > 0);
                        apCombatTarget->Flags.SetFlag(0x80000, levels.sVisualLevel > 0);
                    }
                }
                pMember->DecRefCount();
            }
        }
        sptarget->DecRefCount();
    }
}
}   // namespace ns_CombatGroup_CalculateDetectionLevel

// @f4 0x141030c90  game/ai/combat/CombatGroup.cpp:3883
namespace ns_CombatGroup_UpdateTargets {
// src: PDB 1.10.155
class TESForm;


// src: PDB 1.10.155
struct BSPointerHandle {
    uint32_t iBits;
};



// src: PDB 1.10.155
struct Actor {
    char pad00[0x20];
    HandleRefObject handleRef;          // 0x20
};

// src: PDB 1.10.155
struct CombatActor {
    BSPointerHandle hActor;             // 0x00
    float fWeightedDPS;                 // 0x04
    float fCombatStrength;              // 0x08
    int Flags;                          // 0x0c
};

// src: PDB 1.10.155
struct CombatTarget : CombatActor {
    DetectionLevels DetectionLevel;             // 0x10
    float fStealthPoints;                       // 0x14
    BGSWorldLocation LastKnownLocation;         // 0x18
    BGSWorldLocation LastDetectedLocation;      // 0x30
    BGSWorldLocation LastSeenLocation;          // 0x48
    BGSWorldLocation LastVisibleLocation;       // 0x60
    BGSWorldLocation LastAttackLocation;        // 0x78
    BGSWorldLocation LastDetectedEventLocation; // 0x90
    AITimeStamp fLastSeenTimeStamp;             // 0xa8
    AITimeStamp fLastDetectedTimeStamp;         // 0xac
    AITimeStamp fLastKnownTimeStamp;            // 0xb0
    AITimeStamp fLastAttackTimeStamp;           // 0xb4
    AITimeStamp fLastDetectedEventTimeStamp;    // 0xb8
    AITimeStamp fSuspectedTimeStamp;            // 0xbc
    AITimeStamp fLostTimeStamp;                 // 0xc0
    BSPointerHandle hDetectingMember;           // 0xc4
    uint16_t usAttackerCount;                   // 0xc8
};

// src: PDB 1.10.155
struct NiPointerActor {
    Actor* m_pObject;                   // 0x00
};

// src: PDB 1.10.155
struct CombatHandlePtr {
    NiPointerActor spObject;            // 0x00
    Actor* pObject;                     // 0x08
};

// The element array of a combat group (BSTArray, data and count).  src: PDB 1.10.155
struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Only the two leading members and the target array are read here.  src: PDB 1.10.155
class CombatGroup {
public:
    uint32_t uiGroupID;                 // 0x00
    uint32_t uiGroupNum;                // 0x04
    CombatTargetArray TargetArray;      // 0x08

private:
    void UpdateTargets();
};

// src: PDB 1.10.155 (pPlayer.m_pObject and CombatDialogueManager's singleton instance pointer)
struct CombatDialogueManager;
extern Actor* pPlayer_2;
extern CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* apHandle, NiPointerActor* apOut);
BGSWorldLocation* TESObjectREFR_GetWorldLocation(Actor* apRef, BGSWorldLocation* apLocation);
void CombatDialogueManager_StartDialogue_Actor_TESObjectREFR(CombatDialogueManager* apManager, Actor* apSpeaker, Actor* apTarget, int aiPriority,
                   int aiDialogueTopic, bool abUnknown, float afDuration);
Actor* CombatGroup_FindClosestMemberToLocation(CombatGroup* apGroup, const BGSWorldLocation* apLocation, Actor* apSkip, float afMaxDistance);
void CombatGroup_RemoveTarget_uint(CombatGroup* apGroup, uint32_t aiIndex);
bool CombatGroup_CheckRemoveCombatTarget(CombatGroup* apGroup, const CombatTarget* apTarget);

// src: PC_PDB_2019 0x141030c90
void CombatGroup::UpdateTargets()
{
    uint32_t iSize = TargetArray.size;
    for (uint32_t i = 0; i < iSize; ++i) {
        CombatTarget* target = static_cast<CombatTarget*>(TargetArray.data) + i;
        if (CombatGroup_CheckRemoveCombatTarget(this, target)) {
            if (iSize == 1) {
                CombatHandlePtr sptarget;
                BGSWorldLocation result;
                BGSWorldLocation targetLocation;
                sptarget.spObject.m_pObject = nullptr;
                uint32_t handle = target->hActor.iBits;
                BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &sptarget.spObject);
                Actor* member = sptarget.spObject.m_pObject;
                sptarget.pObject = member;

                Actor* closest;
                if ((member != nullptr
                     && (closest = CombatGroup_FindClosestMemberToLocation(this, TESObjectREFR_GetWorldLocation(member, &result), nullptr, 1000000.0f)) != nullptr)
                    || (closest = CombatGroup_FindClosestMemberToLocation(this, TESObjectREFR_GetWorldLocation(pPlayer_2, &targetLocation), nullptr,
                                                1000000.0f)) != nullptr) {
                    // A target detected or attacked at least once gets the engaged dialogue topic.
                    int nEngaged = -FLT_MAX != target->fLastDetectedTimeStamp.fTimeStamp
                                || -FLT_MAX != target->fLastAttackTimeStamp.fTimeStamp;
                    char bEngaged = nEngaged;
                    int aiDialogueTopic = bEngaged ? 72 : 68;
                    CombatDialogueManager_StartDialogue_Actor_TESObjectREFR(BSTSingletonSDMBase_pinstanceS_CombatDialogueManager, closest, member, 5, aiDialogueTopic, true, -1.0f);
                }
                if (member != nullptr) {
                    HandleRefObject* ref = &member->handleRef;
                    long newRefCount = _InterlockedDecrement(&ref->refCount);
                    if ((newRefCount & 0x3ff) == 0)
                        ref->DeleteThis();
                }
            }
            CombatGroup_RemoveTarget_uint(this, i--);
            --iSize;
        }
    }
}
}   // namespace ns_CombatGroup_UpdateTargets

// @f4 0x141031060  game/ai/combat/CombatGroup.cpp:3938
namespace ns_CombatGroup_UpdateStealthPoints {

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    long remaining = _InterlockedDecrement(&references);
    if ((remaining & 0x3ff) == 0)
      DeleteThis();
  }
};
class TESObjectREFR {
public:
  BGSWorldLocation GetWorldLocation() const throw();
  char form[0x20];
  BSHandleRefObject handleRef;
};
class Actor : public TESObjectREFR {};
struct SingleActor {
  Actor *ptr;
};
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &, Actor *&) throw();
struct CombatActorPtr {
  Actor *actor;
  explicit CombatActorPtr(Actor *value) : actor(value) {}
  ~CombatActorPtr() {
    if (actor)
      actor->handleRef.release();
  }
};
struct ResolvedActor {
  Actor *reference;
  Actor *actor;
  ResolvedActor(ActorHandle h) : reference(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(h, reference);
    actor = reference;
  }
};
class DetectionLevels {
public:
  short sVisualLevel, sSoundLevel;
  static short MaxLevel(short a, short b) { return a > b ? a : b; }
  short Highest() const { return MaxLevel(sVisualLevel, sSoundLevel); }
  DetectionLevels &operator=(const DetectionLevels &rhs) {
    sVisualLevel = rhs.sVisualLevel;
    sSoundLevel = rhs.sSoundLevel;
    return *this;
  }
  DetectionLevels(short level = -1000)
      : sVisualLevel(level), sSoundLevel(level) {}
};
struct CombatFlags {
  unsigned bits;
  bool has(unsigned bit) const { return (bits >> bit) & 1; }
  void clear(unsigned f) { bits &= ~f; }
  void set(unsigned f) { bits |= f; }
};
struct CombatActor {
  ActorHandle hActor;
  float fWeightedDPS, fCombatStrength;
  CombatFlags Flags;
  void setFlag(unsigned flag, bool on) {
    if (on)
      Flags.set(flag);
    else
      Flags.clear(flag);
  }
};

class CombatTarget : public CombatActor {
public:
  DetectionLevels DetectionLevel;
  float fStealthPoints;
  BGSWorldLocation LastKnownLocation, LastDetectedLocation, LastSeenLocation,
      LastVisibleLocation, LastAttackLocation, LastDetectedEventLocation;
  float fLastSeenTimeStamp, fLastDetectedTimeStamp, fLastKnownTimeStamp,
      fLastAttackTimeStamp, fLastDetectedEventTimeStamp, fSuspectedTimeStamp,
      fLostTimeStamp;
  ActorHandle hDetectingMember;
  unsigned short usAttackerCount;
};
template <class T> struct CombatArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
extern float AITimer_fTimer;
struct AITimer {
  float start, duration;
  float Elapsed() const { return AITimer_fTimer - start; }
  bool IsExpired() const { return Elapsed() >= duration; }
  bool IsSet() const { return duration > -FLT_MAX; }
};
class CombatGroup {
  unsigned uiGroupID, uiGroupNum;
  CombatArray<CombatTarget> TargetArray;
  char membersAndTimers[80];
  AITimer StealthPointUpdateTimer;
  char searchState[104];
  CombatArray<class CombatSearchLocation> SearchLocations;

public:
  Actor *FindClosestMemberToLocation(const BGSWorldLocation &, Actor *,
                                     float) const throw();
private:
  void UpdateStealthPoints();
};
extern float AITimer_fTimer;
extern float AiFormulas_CalculateDetectionDistanceAttenuation(Actor *, Actor *) throw();
extern __declspec(noalias) unsigned Find_CombatSearchLocation_lambda_9bc4a40e_BSTArrayHeapAllocator_int(void *, unsigned &, unsigned,
                              CombatTarget ***) throw();
template <class T> static inline T Max(T a, T b) { return a > b ? a : b; }
template <class T> static inline T Min(T a, T b) { return a < b ? a : b; }
extern SettingT<GameSettingCollection> fCombatStealthPointMax;
extern SettingT<GameSettingCollection>
    fCombatStealthPointRegenAttackedDelayTime;
extern SettingT<GameSettingCollection>
    fCombatStealthPointRegenDetectedEventDelayTime;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenAlertDelayTime;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenLostDelayTime;
extern SettingT<GameSettingCollection>
    fCombatStealthPointRegenSearchLocationDelayTime;
extern SettingT<GameSettingCollection> fCombatStealthPointDrainVisualMult;
extern SettingT<GameSettingCollection> fCombatStealthPointDrainSoundMult;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenAlertMult;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenHostileMult;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenLostMult;
extern SettingT<GameSettingCollection> fCombatStealthPointRegenMin;
extern SettingT<GameSettingCollection> fCombatStealthPointSoundThreshold;
extern SettingT<GameSettingCollection>
    fCombatStealthPointLOSSoundValueThreshold;
// src: PC_PDB_2019 0x141031060
void CombatGroup::UpdateStealthPoints() {
  if (!StealthPointUpdateTimer.IsExpired())
    return;
  float elapsed = StealthPointUpdateTimer.IsSet()
                      ? StealthPointUpdateTimer.Elapsed()
                      : 0.1f;
  unsigned count = TargetArray.size;
  for (unsigned i = 0; i < count; ++i) {
    CombatTarget *pcombatTarget = &TargetArray[i];
    if (pcombatTarget->DetectionLevel.Highest() >= 0 &&
        pcombatTarget->fStealthPoints > 0) {
      const short visual = pcombatTarget->DetectionLevel.sVisualLevel;
      float floor =
          visual > 0 || (pcombatTarget->Flags.has(19) &&
                         pcombatTarget->DetectionLevel.sSoundLevel >=
                             fCombatStealthPointLOSSoundValueThreshold.uValue.f)
              ? 0.0f
              : fCombatStealthPointSoundThreshold.uValue.f;
      float drain = Max(visual * fCombatStealthPointDrainVisualMult.uValue.f,
                        pcombatTarget->DetectionLevel.sSoundLevel *
                            fCombatStealthPointDrainSoundMult.uValue.f);
      floor = Min(floor, pcombatTarget->fStealthPoints);
      pcombatTarget->fStealthPoints =
          Max(pcombatTarget->fStealthPoints - drain * elapsed, floor);
    } else if (pcombatTarget->Flags.has(17) &&
               pcombatTarget->fStealthPoints <
                   fCombatStealthPointMax.uValue.f) {
      CombatActorPtr sptarget(ResolvedActor(pcombatTarget->hActor).actor);
      Actor *targetActor = sptarget.actor;
      Actor *member = targetActor
                          ? FindClosestMemberToLocation(
                                targetActor->GetWorldLocation(), 0, 1000000.0f)
                          : 0;
      float attenuation = member ? AiFormulas_CalculateDetectionDistanceAttenuation(targetActor, member) : 0.0f;
      CombatTarget &target = *pcombatTarget;
      const float detected = target.fLastDetectedTimeStamp;
      float factor = detected != -FLT_MAX
                         ? fCombatStealthPointRegenLostMult.uValue.f
                     : target.fLastAttackTimeStamp != -FLT_MAX
                         ? fCombatStealthPointRegenHostileMult.uValue.f
                         : fCombatStealthPointRegenAlertMult.uValue.f;
      float rate = Max((1.0f - attenuation) * factor,
                       fCombatStealthPointRegenMin.uValue.f);
      float maximum = fCombatStealthPointMax.uValue.f;
      float current = target.fStealthPoints;
      float deficit = maximum - current;
      float regenTime = maximum / rate;
      unsigned index = 0;
      CombatTarget **targetLocation = &pcombatTarget;
      bool searching =
          Find_CombatSearchLocation_lambda_9bc4a40e_BSTArrayHeapAllocator_int(&SearchLocations, index, 0, &targetLocation) != ~0u;
      float delay = detected != -FLT_MAX
                        ? fCombatStealthPointRegenLostDelayTime.uValue.f
                        : fCombatStealthPointRegenAlertDelayTime.uValue.f;
      float known = delay - Min(AITimer_fTimer - target.fLostTimeStamp,
                                AITimer_fTimer - target.fLastKnownTimeStamp);
      float attack = fCombatStealthPointRegenAttackedDelayTime.uValue.f -
                     (AITimer_fTimer - target.fLastAttackTimeStamp);
      float event = fCombatStealthPointRegenDetectedEventDelayTime.uValue.f -
                    (AITimer_fTimer - target.fLastDetectedEventTimeStamp);
      if (!(known > attack && known > event))
        delay = event > attack
                    ? fCombatStealthPointRegenDetectedEventDelayTime.uValue.f
                    : fCombatStealthPointRegenAttackedDelayTime.uValue.f;
      float age = delay - Max(Max(known, attack), event);
      float totalDelay =
          (searching ? fCombatStealthPointRegenSearchLocationDelayTime.uValue.f
                     : 0.0f) +
          delay;
      if (age < totalDelay + regenTime) {
        float b = (totalDelay - age) * rate + deficit;
        rate =
            Max((sqrtf(4.0f * age * rate * deficit + b * b) - b) / (age * 2.0f),
                0.0f);
      }
      target.fStealthPoints = Min(current + rate * elapsed, maximum);
    }
  }
  StealthPointUpdateTimer.start = AITimer_fTimer;
  StealthPointUpdateTimer.duration = 0.1f;
}
}   // namespace ns_CombatGroup_UpdateStealthPoints

// @f4 0x1410334c0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_BGSWorldLocation {


template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};

namespace TupleUtils {
    template <class K, class V>
    struct FirstObjectSortingFunctor {
        bool operator()(const BSTTuple<K, V>& value, const BSTTuple<K, V>& pivot) const {
            return value.first > pivot.first;
        }
    };
}

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef BSTTuple<float, BGSWorldLocation> LocationEntry;
typedef TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation> LocationOrder;

template <>
// src: PC_PDB_2019 0x1410334c0
unsigned ArrayPartitionRecursive(BSTArray<LocationEntry, BSScrapArrayAllocator>& arArray,
                                 const LocationOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const LocationEntry& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(LocationEntry)];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], temporary, sizeof(temporary));
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_BGSWorldLocation

// @f4 0x1410336a0  game/ai/combat/CombatUtilities.h:139
class SquaredLengthSource;

// src: reasoned layout from this function: the owner (the source first)
struct SquaredLengthOwner {
    SquaredLengthSource* source;   // 00
};

float CombatUtilities_CalculateDistanceSquared_NiPoint3(SquaredLengthSource* source);   // a squared length

// src: the function's name is not known. Returns the square root of CombatUtilities_CalculateDistanceSquared_NiPoint3 for the owner's source.
float CombatUtilities_CalculateDistance_Actor_NiPoint3(SquaredLengthOwner* owner)
{
    return sqrtf(CombatUtilities_CalculateDistanceSquared_NiPoint3(owner->source));
}

// @f4 0x141034950  bscore/bstarrayalg.h:197
namespace ns_Find_CombatSearchLocation_lambda_9bc4a40e_BSTArrayHeapAllocator_int {
extern const float real_7f7fffff;
extern float AITimer_fTimer;
extern SettingT<GameSettingCollection>* pCombatSearchLocationScoreArray[16];
extern SettingT<GameSettingCollection>* pCombatSearchLocationPriorityScoreArray[4];

struct CombatSearchLocation
{
    uint8_t pad00[0x18];
    uint32_t actorHandle;
    int32_t typeIndex;
    AITimeStamp timestamp;
    uint8_t pad24[0x04];
    uint8_t flags;
    uint8_t pad29[0x07];
};

struct CombatTarget
{
    uint32_t hActor;
};

static inline int GetLocationPriority(float afScore)
{
    for (int i = 3; i > 0; --i)
    {
        if (afScore >= pCombatSearchLocationPriorityScoreArray[i]->uValue.f)
            return i;
    }
    return 0;
}

struct CombatSearchLocationFunctor
{
    CombatTarget** ppTarget;

    bool operator()(const CombatSearchLocation& arLocation, const int&) const
    {
        if (arLocation.actorHandle != (*ppTarget)->hActor)
            return false;

        float fScore = pCombatSearchLocationScoreArray[arLocation.typeIndex]->uValue.f;
        if (GetLocationPriority(fScore) >= 2 && (arLocation.flags & 1) == 0)
        {
            float fTimestamp = arLocation.timestamp.fTimeStamp;
            float fRemaining = 0.0f;
            if (fTimestamp > -FLT_MAX && fTimestamp < real_7f7fffff)
                fRemaining = fScore - (AITimer_fTimer - fTimestamp);
            if (fRemaining > 0.0f)
                return true;
        }
        return false;
    }
};

// src: PC_PDB_2019 0x141034950
unsigned int Find_CombatSearchLocation_lambda_9bc4a40e_BSTArrayHeapAllocator_int(const BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>& arArray,
                           const int& arValue,
                           unsigned int aiStartIndex,
                           const CombatSearchLocationFunctor& arFunctor)
{
    unsigned int uiResult = 0xffffffffu;
    for (unsigned int i = aiStartIndex; i < arArray.BSTArrayBase::size && uiResult == 0xffffffffu; ++i)
    {
        const CombatSearchLocation* pData = static_cast<const CombatSearchLocation*>(arArray.BSTArrayHeapAllocator::data);
        if (arFunctor(pData[i], arValue))
            uiResult = i;
    }
    return uiResult;
}
}   // namespace ns_Find_CombatSearchLocation_lambda_9bc4a40e_BSTArrayHeapAllocator_int
