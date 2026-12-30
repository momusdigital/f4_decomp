// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "BSSoundHandle.h"
#include <intrin.h>
#include "NiPointer.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <float.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "OBJ_REFR.h"
#include "ActorPackage.h"
#include "AITimer.h"
#include "BSSimpleList.h"
#include <math.h>
#include <new>
#include "TESForm.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/HandleManager.h"
#include "BSFixedString.h"
#include "shared/BSTArrayIterator.h"
#include "BSHandleRefObject.h"
#include "types/MiddleHighProcessData.h"
#include "types/TESAIForm.h"
#include "types/MiddleLowProcessData.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BGSListForm.h"
#include "types/CachedValues.h"
#include "BSTArray_inst.h"
#include "shared/BSPathingStreamRead.h"
#include "types/BSPathingStreamWrite.h"
#include "types/ExtraDataList.h"
#include "shared/ProcessLists.h"
#include "NiPoint3A.h"
#include "enums/PackageNS.h"

// @f4 0x140e4ac30  game/ai/AIProcess_High.cpp:12851
namespace ns_AIProcess_CheckForGreetingIdleChatter {
// Private stand-ins (Q5). Handle, smart pointer and GetSmartPointer body follow library claim L0582.

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
    uint32_t uiRefCount;
};

template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};


template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != nullptr;
}

class TESTopicInfo {
public:
    unsigned int GetGreetDistance() const;
};

class TESRace {
public:
    float GetChatterMinValue() const;
    float GetChatterMaxValue() const;
    bool TestDataFlag(unsigned int auiBit) const { return ((uiDataFlags >> auiBit) & 1) != 0; }
    bool TestDataFlag2(unsigned int auiBit) const { return ((uiDataFlags2 >> auiBit) & 1) != 0; }
    char pad000[0x1a0];
    unsigned int uiDataFlags;    // 0x1a0
    char pad1a4[0x1d8 - 0x1a4];
    unsigned int uiDataFlags2;   // 0x1d8
};

class TESNPC {
public:
    bool TestActorBaseFlag(unsigned int auiBit) const { return ((uiActorBaseFlags >> auiBit) & 1) != 0; }
    char pad000[0x70];
    unsigned int uiActorBaseFlags;   // 0x70
};

class TESPackage {
public:
    char pad000[0x24];
    unsigned char ePackageType;   // 0x24
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESTopicInfo* GetTopicInfoForPlayerGreeting();
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abIgnoreZ, bool abWorldCheck, bool abUseRoot) const;
};

class ActorState {
public:
    virtual ~ActorState();
    virtual void DoGetNumericID(); virtual void DoGetPathingLocation(); virtual void DoGetLocation(); virtual void DoGetEulerAngles(); virtual void DoGetMovementSpeed(); virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed(); virtual void DoGetRotationSpeed(); virtual void DoGetMovementRotation(); virtual void DoGetCurrentMaxSpeeds(); virtual void DoGetMovementRadius(); virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength(); virtual void DoGetMovementHeight(); virtual void DoGetMovementPitch(); virtual void DoGetLookingHeight(); virtual void DoGetPathingRadius(); virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters(); virtual void DoGetFlightAngleGain(); virtual void DoGetCharacterState(); virtual void DoGetUseVelocityObstacles(); virtual void DoGetCollisionFilter(); virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest(); virtual void DoGetFaceTargetSource(); virtual void DoGetFaceTargetAllowRoll(); virtual void DoShouldDecelerateToStop(); virtual void DoGetMaxAngles(); virtual void DoGetLookingLocation();
    virtual void DoGetSprinting(); virtual void DoIsHovering(); virtual void SetWeaponMagicDrawn(); virtual void SetWeaponState(); virtual void DoSetSitSleepState();
    virtual int GetSitSleepState() const;   // slot 36 (+0x120)
    bool GetMoveModeBits(unsigned short ausBits) const { return DoGetMoveModeBits(ausBits); }
    unsigned int nMoveMode : 14;   // 0x8
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int uiFlags2;   // 0xc
protected:
    bool DoGetMoveModeBits(unsigned short ausBits) const;
};

enum DETECTION_PRIORITY { DETECTION_PRIORITY_VERY_HIGH = 3 };
enum FALLOUT_BEHAVIORS { FALLOUT_BEHAVIOR_GREETING = 0, FALLOUT_BEHAVIOR_IDLE_CHATTER = 7 };

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class Actor : public TESObjectREFR {
public:
    void* GetVirtual460() { typedef void* (*Fn)(Actor*); return (*(Fn*)(*(char**)this + 0x460))(this); }
    bool GetVirtual270() { typedef bool (*Fn)(Actor*); return (*(Fn*)(*(char**)this + 0x270))(this); }
    bool IsInCombat() { typedef bool (*Fn)(Actor*); return (*(Fn*)(*(char**)this + 0x7f0))(this); }
    bool GetVirtual600(bool abArg) { typedef bool (*Fn)(Actor*, bool); return (*(Fn*)(*(char**)this + 0x600))(this, abArg); }

    ActorHandle GetActorHandle();
    TESNPC* GetNPC() const;
    bool IsFleeing();
    bool IsAlarmed();
    bool IsKnockedOut() const;
    bool IsInvisible() const;
    bool IsRunningRunOnce();
    int RequestDetectionLevel(Actor* apTarget, DETECTION_PRIORITY aePriority);
    bool Request360LOS(Actor* apTarget, DETECTION_PRIORITY aePriority);
    bool ShouldSkipFallOutBehavior(FALLOUT_BEHAVIORS aeBehavior);
    bool StartGreetingPlayer(TESTopicInfo* apInfo, bool abForce);
    void ResetGreetingTimer();
    bool TestActorFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    char pad030[0x128 - 0x30];
    ActorState kState;   // 0x128
    char pad138[0x418 - 0x138];
    TESRace* pRace;   // 0x418
    char pad420[0x43c - 0x420];
    unsigned int uiFlags;   // 0x43c
    char pad440[0x489 - 0x440];
    char cSoundCallBackSet;   // 0x489
    char pad48a[0x490 - 0x48a];
};

class PlayerCharacter : public Actor {
public:
    bool IsImportantConversationRunning();
    char pad490[0xdfd - 0x490];
    unsigned char ucFlagsDFD;   // 0xdfd
    char padDFE[2];
    unsigned char ucFlagsE00;   // 0xe00
    unsigned char ucFlagsE01;   // 0xe01
    unsigned char ucFlagsE02;   // 0xe02
};

class ProcessLists;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
class ProcessLists {
public:
    static ProcessLists* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ProcessLists; }
    bool IsInIdleChatterActorList(ActorHandle ahActor);
    void InsertIdleChatterActorList(ActorHandle ahActor);
};

class UI;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
class UI {
public:
    static UI* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }
    bool GetMenuOpen(const BSFixedString& arMenu);
};
namespace InterfaceStrings {
    const BSFixedString& QVATSMenu();
    const BSFixedString& QWorkshopMenu();
}

class MenuTopicManager;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
class MenuTopicManager {
public:
    static MenuTopicManager* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_MenuTopicManager; }
    char pad000[0x4c];
    bool bDialogueActive;   // 0x4c
};

struct HighProcessData {
    char pad000[0x24d];
    unsigned char ucHeadTrackTypes[5];   // 0x24d
    char pad252[0x36c - 0x252];
    float fIdleChatterTimer;   // 0x36c
    char pad370[0x3cc - 0x370];
    BSSoundHandle kGreetSound;   // 0x3cc
    char pad3d4[0x3dc - 0x3d4];
    float fGreetTimer;   // 0x3dc
    char pad3e0[0x408 - 0x3e0];
    TESTopicInfo* pGreetTopic;   // 0x408
    char pad410[0x570 - 0x410];
    bool b570;   // 0x570
    char pad571[3];
    bool b574;   // 0x574
    bool b575;   // 0x575
};

namespace AIProcessUtils {
    bool UpdateCanDoGreetingIdleChatter(HighProcessData* apHigh);
}

extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> fAIMinGreetingDistance;
extern SettingT<GameSettingCollection> fAIIdleChatterDistance;
extern int Main_iSceneIsComplex;
extern float appTimer_fDelta;
extern BSSoundHandle BSSoundHandle_NullHandle;

float CalcRandomIdleChatterTime(Actor* apActor);
bool BSSoundHandle_IsValid(const BSSoundHandle* apHandle);

class AIProcess {
public:
    void CheckForGreetingIdleChatter(Actor* apActor);
    bool CanSetActionHeadTrackTarget() const;

    TESTopicInfo* GetGreetTopic() const { return pHigh ? pHigh->pGreetTopic : nullptr; }
    void SetGreetTopic(TESTopicInfo* apInfo) { if (pHigh) pHigh->pGreetTopic = apInfo; }
    const BSSoundHandle& GetGreetSound() const { return pHigh ? pHigh->kGreetSound : BSSoundHandle_NullHandle; }
    float GetGreetTimer() const { return pHigh ? pHigh->fGreetTimer : 0.0f; }
    bool Get570() const { return pHigh ? pHigh->b570 : false; }
    bool Get574() const { return pHigh ? pHigh->b574 : false; }
    bool Get575() const { return pHigh ? pHigh->b575 : false; }

    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh;   // 0x8
    HighProcessData* pHigh;   // 0x10
    void* PackageLock;   // 0x18
    TESPackage* pPackage;   // 0x20
    char pad028[0xbc - 0x28];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;   // 0xbc
    char pad0c0[0xe8 - 0xc0];
};

TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* apProcess);

bool AIProcess::CanSetActionHeadTrackTarget() const
{
    if (!pHigh) {
        return false;
    }
    bool bSet = false;
    for (__int64 i = 4; i >= 0; --i) {
        if (bSet) {
            break;
        }
        bSet = pHigh->ucHeadTrackTypes[i] != 0;
    }
    return !bSet;
}

// src: PC_PDB_2019 0x140e4ac30
void AIProcess::CheckForGreetingIdleChatter(Actor* apActor)
{
    if (!apActor) {
        return;
    }
    bool bNoChatter = false;
    bool bNoGreeting = false;
    bool bInCombat = false;
    const bool bInChatterList = ProcessLists::GetSingleton()->IsInIdleChatterActorList(apActor->GetActorHandle());
    if (apActor->pRace) {
        bNoGreeting = !apActor->pRace->TestDataFlag(21);
        if (apActor->pRace->GetChatterMinValue() == 0.0f && apActor->pRace->GetChatterMaxValue() == 0.0f) {
            bNoChatter = true;
        }
        if (bNoGreeting && bNoChatter) {
            return;
        }
    }
    if (!apActor->GetVirtual460()) {
        return;
    }
    if (pHigh->fIdleChatterTimer == 3.402823466e+38f && !bInChatterList) {
        if (!(pPlayer->ucFlagsE02 & 1) || (!apActor->GetVirtual270() && apActor->cSoundCallBackSet != 3)) {
            pHigh->fIdleChatterTimer = CalcRandomIdleChatterTime(apActor);
        }
    }
    if (pPackage && (pPackage->ePackageType == 0x22 || pPackage->ePackageType == 0x23)) {
        return;
    }
    bInCombat = !apActor->pRace->TestDataFlag2(8) && (pPlayer->IsInCombat() || apActor->IsInCombat() || apActor->IsFleeing());
    if (UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QVATSMenu())) {
        return;
    }
    if (UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QWorkshopMenu())) {
        return;
    }
    if (apActor->GetNPC()->TestActorBaseFlag(23)) {
        return;
    }
    if (MenuTopicManager::GetSingleton()->bDialogueActive) {
        return;
    }
    if (pPlayer->ucFlagsE00 & 0x40) {
        return;
    }
    if (apActor->GetVirtual600(false)) {
        return;
    }
    if (apActor->kState.GetMoveModeBits(0x400)) {
        return;
    }
    if (Get575() || pPlayer->IsImportantConversationRunning() || Get574() || (pPlayer->ucFlagsDFD & 0x10) || bInCombat
        || apActor->IsAlarmed() || apActor->kState.nLifeState == 3 || apActor->IsKnockedOut()
        || BSSoundHandle_IsValid(&GetGreetSound()) || Get570() || (pPlayer->ucFlagsDFD & 0x10)) {
        return;
    }
    const int iDetectionLevel = apActor->RequestDetectionLevel(pPlayer, DETECTION_PRIORITY_VERY_HIGH);
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
    if (!bNoGreeting && !GetGreetTopic()) {
        AIProcessUtils::UpdateCanDoGreetingIdleChatter(pHigh);
    }
    float fGreetDistance;
    if (GetGreetTopic() && (float)GetGreetTopic()->GetGreetDistance() > 0.0f) {
        fGreetDistance = (float)GetGreetTopic()->GetGreetDistance();
    } else {
        fGreetDistance = fAIMinGreetingDistance.Float();
    }
    const bool bInGreetRange = pPlayer->GetDistanceSqFromReference(apActor, false, false, true) <= fGreetDistance * fGreetDistance;
    const float fChatterDistance = fAIIdleChatterDistance.Float();
    const bool bInChatterRange = pPlayer->GetDistanceSqFromReference(apActor, false, false, true) <= fChatterDistance * fChatterDistance;
    if (!bNoGreeting && bInGreetRange && !pPlayer->IsInvisible() && iDetectionLevel > 0
        && apActor->Request360LOS(pPlayer, DETECTION_PRIORITY_VERY_HIGH) && apActor->kState.GetSitSleepState() != 7
        && !pPlayer->TestActorFlag(12) && (sptarget != pPlayer || apActor->IsRunningRunOnce()) && CanSetActionHeadTrackTarget()) {
        if (!apActor->ShouldSkipFallOutBehavior(FALLOUT_BEHAVIOR_GREETING) && sptarget != pPlayer && !(GetGreetTimer() > 0.0f)
            && !(pPlayer->ucFlagsDFD & 0x10)) {
            SetGreetTopic(apActor->GetTopicInfoForPlayerGreeting());
            if (!apActor->StartGreetingPlayer(nullptr, false)) {
                apActor->ResetGreetingTimer();
            }
        }
    } else {
        if (!bNoChatter && !bInChatterList && !(pPlayer->ucFlagsE02 & 1) && bInChatterRange && !Main_iSceneIsComplex
            && !apActor->ShouldSkipFallOutBehavior(FALLOUT_BEHAVIOR_IDLE_CHATTER) && pHigh->fIdleChatterTimer <= 0.0f
            && !AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this) && !apActor->IsAlarmed() && (!pPackage || pPackage->ePackageType == 0x12)) {
            ProcessLists::GetSingleton()->InsertIdleChatterActorList(apActor->GetActorHandle());
            pHigh->fIdleChatterTimer = 3.402823466e+38f;
        }
        pHigh->fIdleChatterTimer -= appTimer_fDelta;
    }
}
}   // namespace ns_AIProcess_CheckForGreetingIdleChatter

// @f4 0x140e4b750  game/ai/AIProcess_High.cpp:12998
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_AIProcess_ComputeIsAggroRadiusViolated {
#define NIPOINT3OPS_SPECIAL_MEMBERS

class Actor;
class TESActorBase {
public:
  char actorBaseComponents[0xf8];
  TESAIForm ai;
};
struct DetectionEvent {
  unsigned soundLevel;
  NiPoint3 location;
  float timeStamp;
};
struct HighProcessData {
  char processState[0x4b8];
  DetectionEvent *detectionEvent;
};
class AIProcess {
public:
  MiddleLowProcessData* pMiddleLow;
  MiddleHighProcessData* pMiddleHigh;
  HighProcessData *pHigh;
  void StartCombatFleePackage(Actor *, Actor *);
  bool EnterCombat(Actor *, Actor *, Actor *);

private:
  void ComputeIsAggroRadiusViolated(Actor *apActor);
};
enum DETECTION_TYPE { kAggroEvent = 2 };
enum ACTOR_CONFIDENCE { kCowardly };
class Actor {
public:
  char referenceState[0xd0];
  NiPoint3 position;
  char actorState[0x300 - 0xdc];
  AIProcess *pCurrentProcess;
  TESActorBase *GetActorBase() const;
  bool IsInCombatWithActor(Actor *) const;
  bool GetShouldAttackActor(Actor *, char);
  void ForceDetectEvent(Actor &, DETECTION_TYPE, NiPoint3 &);
  ACTOR_CONFIDENCE GetActorConfidence();
};
extern int Actor_GetActorAggression(Actor *);
struct ProjectileHandle {
  void *ptr;
};


template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef BSTArrayIterator<T> Iterator;
  Iterator begin() {
    T *first = 0;
    if (size)
      first = static_cast<T *>(data);
    return Iterator(first);
  }
  Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(data) + size); }
};

struct ProjectileManager {
  void *singletonState;
  BSTArray<ProjectileHandle> UnlimitedA, LimitedA, PendingA;
  BSSpinLock ProjectileLock;
};
struct AggroCheck {
  Actor *&actor;
  float &distance;
  bool &violated;
};
extern bool Projectile_Manager_IsProjectileCellAttached(ProjectileHandle const &);
extern int AIProcess_High_lambda_53ba5a99_operator_call(AggroCheck const &, ProjectileHandle const &);
extern Actor *pPlayer_2;
extern ProjectileManager *BSTSingletonSDMBase_pinstanceS_Projectile;
extern SettingT<GameSettingCollection> fAggroRadiusViolatedAttackRadiusMult;
extern SettingT<GameSettingCollection> fAggroRadiusViolatedWarnAttackRadiusMult;
extern SettingT<GameSettingCollection>
    fAggroRadiusViolatedCheckProjectileDistance;
extern float AITimer_fTimer;

// src: PC_PDB_2019 0x140e4b750
void AIProcess::ComputeIsAggroRadiusViolated(Actor *apActor) {
  if (!apActor->GetActorBase()->ai.HasAnAggroRadius() ||
      apActor->IsInCombatWithActor(pPlayer_2) ||
      !apActor->GetShouldAttackActor(pPlayer_2, 1))
    return;
  float radius;
  if (static_cast<float>(apActor->GetActorBase()->ai.GetAggroRadius(2)) >
      0.0f) {
    float scale = fAggroRadiusViolatedAttackRadiusMult.uValue.f;
    radius = apActor->GetActorBase()->ai.GetAggroRadius(2) * scale;
  } else {
    float scale = fAggroRadiusViolatedWarnAttackRadiusMult.uValue.f;
    radius = apActor->GetActorBase()->ai.GetAggroRadius(1) * scale;
  }
  if (radius > 0.0f) {
    bool bviolated = false;
    HighProcessData *high = pPlayer_2->pCurrentProcess->pHigh;
    DetectionEvent *event = high ? high->detectionEvent : 0;
    if (event && AITimer_fTimer - event->timeStamp < 0.1f) {
      NiPoint3 offset = event->location - apActor->position;
      if (offset.x * offset.x + offset.y * offset.y + offset.z * offset.z <
          radius * radius) {
        apActor->ForceDetectEvent(*pPlayer_2, kAggroEvent, event->location);
        bviolated = true;
      }
    }
    if (!bviolated) {
      float fdistance =
          radius < fAggroRadiusViolatedCheckProjectileDistance.uValue.f
              ? radius
              : fAggroRadiusViolatedCheckProjectileDistance.uValue.f;
      AggroCheck check = {apActor, fdistance, bviolated};
      ProjectileManager *manager = BSTSingletonSDMBase_pinstanceS_Projectile;
      BSAutoLock<BSSpinLock> guard(manager->ProjectileLock);
      for (const ProjectileHandle &handle : manager->UnlimitedA) {
        if (Projectile_Manager_IsProjectileCellAttached(handle) && AIProcess_High_lambda_53ba5a99_operator_call(check, handle) != 1)
          break;
      }
    }
    if (bviolated) {
      if (!Actor_GetActorAggression(apActor) && apActor->GetActorConfidence() == kCowardly)
        StartCombatFleePackage(apActor, pPlayer_2);
      else
        EnterCombat(apActor, pPlayer_2, 0);
    }
  }
}
}   // namespace ns_AIProcess_ComputeIsAggroRadiusViolated
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x140e5a200  game/ai/AIProcess_High.cpp:13359
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_AIProcess_ProcessDialogueActivate_High {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140e5a200 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T, TObject, TManager, TUntyped, Manager,
// TElement, TAllocator) are ours; bytes no member names are gaps named by their offset)

class Actor;
class BGSScene;
class PackageLocation;
class PackageTarget;
class TESPackage;
class DialoguePackage;
class Pathing;
class BSPathingAvoidNodeArray;
class TESObjectCELL;
class TESBoundObject;
class BSPathingRequest;
class BSPathingLocation;
struct LOADED_REF_DATA;
class BGSInventoryList;
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct ObjectstoAcquire;

// src: PDB 1.10.155 (enumeration ACHR_ID)
enum ENUM_FORM_ID
{
    ACHR_ID = 0x41
};

// src: PDB 1.10.155 (enumeration PTYPE)
enum PTYPE : int
{
    PTYPE_NONE = -1,
    PTYPE_EXPLORE = 0,
    PTYPE_FOLLOW = 1,
    PTYPE_ESCORT = 2,
    PTYPE_EAT = 3,
    PTYPE_SLEEP = 4,
    PTYPE_WANDER = 5,
    PTYPE_TRAVEL = 6,
    PTYPE_ACCOMPANY = 7,
    PTYPE_USEITEMAT = 8,
    PTYPE_AMBUSH = 9,
    PTYPE_FLEE_NON_COMBAT = 10,
    PTYPE_CAST_MAGIC = 11,
    PTYPE_SANDBOX = 12,
    PTYPE_PATROL = 13,
    PTYPE_GUARD = 14,
    PTYPE_DIALOGUE = 15,
    PTYPE_USEWEAPON = 0x10,
    PTYPE_FIND = 0x11,
    PTYPE_CUSTOM = 0x12,
    PTYPE_TEMPLATE = 0x13,
    PTYPE_ACTIVATE = 0x14,
    PTYPE_ALARM = 0x15,
    PTYPE_FLEE = 0x16,
    PTYPE_TRESPASS = 0x17,
    PTYPE_SPECTATOR = 0x18,
    PTYPE_GREET = 0x19,
    PTYPE_GET_UP = 0x1a,
    PTYPE_DO_NOTHING = 0x1b,
    PTYPE_IN_GAME_DIALOGUE = 0x1c,
    PTYPE_SURFACE = 0x1d,
    PTYPE_SEARCH_FOR_ATTACKER = 0x1e,
    PTYPE_AVOID_REFERENCE = 0x1f,
    PTYPE_BUMP_REACTION = 0x20,
    PTYPE_GRENDADE_MINE_REACTION = 0x21,
    PTYPE_STEAL_WARNING = 0x22,
    PTYPE_PICKPOCKET_WARNING = 0x23,
    PTYPE_MOVEMENT_BLOCKED = 0x24,
    PTYPE_VAMPIRE_FEED = 0x25,
    PTYPE_CANNIBAL = 0x26,
    PTYPE_LAND = 0x27,
    PTYPE_UNUSED01 = 0x28,
    PTYPE_MOUNT_ACTOR = 0x29,
    PTYPE_DISMOUNT_ACTOR = 0x2a,
    PTYPE_CLEAR_MOUNT_POSITION = 0x2b,
    PTYPE_CLEAR_POWER_ARMOR_EXIT = 0x2c,
    PTYPE_COUNT = 0x2d
};

// src: PDB 1.10.155 (enumeration SIT_SLEEP_STATE, the enumerator the code compares against)
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_NORMAL = 0,
    SIT_SLEEP_WANT_TO_SIT = 1,
    SIT_SLEEP_WAITING_FOR_SIT_ANIM = 2,
    SIT_SLEEP_IS_SITTING = 3,
    SIT_SLEEP_WANT_TO_STAND = 4,
    SIT_SLEEP_WANT_TO_SLEEP = 5,
    SIT_SLEEP_WAITING_FOR_SLEEP_ANIM = 6,
    SIT_SLEEP_IS_SLEEPING = 7,
    SIT_SLEEP_WANT_TO_WAKE = 8,
    SIT_SLEEP_COUNT = 9
};


// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the conversion,
// operator->, operator* and getPtr, Acquire and Release with their parameters)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject& operator*() const { return *m_pObject; }
    TObject* getPtr() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the constructors, the destructor, GetPtr and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};


// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the
// bodies as the game's own copies of the 21 / 5 instance have them
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the bodies of the game's own copies of this instance (0x14000ab60 and 0x14000ac90): the handle's
// entry gives the object, kept only while the entry is in use, of the handle's age, and still names that entry; the
// non-const overload also clears a stale handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructors from a handle and their parameter)
template <class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TManagerInterface::ObjectType>
{
public:
    typedef typename TManagerInterface::ObjectType ObjectType;
    typedef typename TManagerInterface::H H;

    BSPointerHandleSmartPointer(H& ahHandle) { TManagerInterface::GetSmartPointer(ahHandle, *this); }
    BSPointerHandleSmartPointer(const H& ahHandle) { TManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (the virtual destructor, members; the size, 0x20); its other slots by their offset
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unknown190();
    virtual void unknown198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();

    Actor* IsActor();

    uint8_t DoGetNumericID[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    uint8_t unknown01b[0x5];
};


// src: PDB 1.10.155 (the destructor in slot 0, DoGetSitSleepState in slot 36, GetSitSleepState, the bit-field
// members; the size, 0x10); the other slots by their offset
class ActorState
{
public:
    virtual ~ActorState();
        virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void DoSetSitSleepState();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const = 0;

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

    unsigned int nMoveMode : 14;   // 0x8
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;   // 0xc
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

// src: PDB 1.10.155 (the class template, from its instance NiTFlags<unsigned int, BGSScene>: SetBit and its
// parameters, the member; the size, 0x4)
template <class TFlagValue, class TOwner>
class NiTFlags
{
public:
    void SetBit(bool abTF, unsigned int aMask)
    {
        if (abTF)
            Flags |= aMask;
        else
            Flags &= ~aMask;
    }

    unsigned int Flags;
};

// src: PDB 1.10.155 (bases, GetCurrentScene in slot 92, IsDead in slot 192, GetDistanceSqFromReference and
// InitDefaultWorn with their parameters, the members at their offsets; the size, 0x110); its other slots by
// their offset
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight) const;
    void InitDefaultWorn(bool abInitialWorn, bool abIdentical);

        virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual BGSScene* GetCurrentScene() const;
        virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual bool IsDead(bool) const;
        virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();

    uint8_t unknown030[0x88];
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
    LOADED_REF_DATA* pLoadedData; // 0xf0
    BGSInventoryList* pInventoryList; // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    unsigned short usRefScale;    // 0x108
    unsigned char eModelState;    // 0x10a
    bool bPredestroyed;           // 0x10b
    uint8_t unknown10c[0x4];
};

// src: PDB 1.10.155 (bases, InitiateDialogue in slot 245, EndDialogue in slot 246 and InitiateGetUpPackage in
// slot 249, the non-virtual methods with their parameters; the size, 0x490); its other slots in the primary
// vtable by their offset, the other bytes gaps named by their offset
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    TESPackage* GetPackageSetAsPcurrent();
    const NiPoint3& GetLocationOnActor() const;
    // Actor::IsPathing (src: PDB 1.10.155): the shared map has no name at this address.
    bool IsPathing() const;
    // Actor::DidPathingFail (src: PDB 1.10.155): the shared map has no name at this address.
    bool DidPathingFail() const;
    // Actor::GetCurrentPathfindingGoal (src: PDB 1.10.155): the shared map has no name at this address.
    bool GetCurrentPathfindingGoal(NiPoint3& arRetLocation);
    void BuildRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest, BSPathingLocation& arLocation, float afSpeed, BSPathingAvoidNodeArray* apAvoidNodes, bool abWalkingExitsOnly);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest);
    bool RequestRotate(NiPoint3 aLocation, float afSpeed);

        virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6A0();
    virtual void unknown6A8();
    virtual void unknown6B0();
    virtual void unknown6B8();
    virtual void unknown6C0();
    virtual void unknown6C8();
    virtual void unknown6D0();
    virtual void unknown6D8();
    virtual void unknown6E0();
    virtual void unknown6E8();
    virtual void unknown6F0();
    virtual void unknown6F8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7A0();
    virtual bool InitiateDialogue(Actor* apTalker, PackageLocation* apLocation, PackageLocation* apSecondLocation);
    virtual void EndDialogue();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void InitiateGetUpPackage();

    uint8_t GetIgnoredBySandbox[0x490 - 0x138];
};

// src: PDB 1.10.155 (IsActor, at its game copies 0x1400439a0 and 0x140024320)
inline Actor* TESForm::IsActor()
{
    return cFormType == ACHR_ID ? static_cast<Actor*>(this) : 0;
}

// src: PDB 1.10.155 (class, GetTargValue; the size, 0x18)
class PackageTarget
{
public:
    int GetTargValue() const;

    unsigned char eTargType;
    uint8_t unknown001[0x7];
    uint8_t DoGetNumericID[0x8];
    int iValue; // 0x10
    uint8_t unknown014[0x4];
};

// src: PDB 1.10.155 (struct, the members; the size, 0xc)
struct PACKAGE_DATA
{
    unsigned int iPackFlags;
    char cPackType;
    char cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags;
    unsigned short iPackageSpecificFlags;
};

class TESPackageData;

// src: PDB 1.10.155 (enumeration PACKAGE_PROCEDURE_TYPE)
enum PACKAGE_PROCEDURE_TYPE
{
    PACKAGE_PROCEDURE_NONE = -1,
    PACKAGE_PROCEDURE_EXPLORE_TRAVEL = 0,
    PACKAGE_PROCEDURE_EXPLORE_WANDER = 1,
    PACKAGE_PROCEDURE_EXPLORE_ACTIVATE = 2,
    PACKAGE_PROCEDURE_EXPLORE_ACQUIRE = 3,
    PACKAGE_PROCEDURE_SLEEP = 4,
    PACKAGE_PROCEDURE_EAT = 5,
    PACKAGE_PROCEDURE_FOLLOW_WITH_ESCORT = 6,
    PACKAGE_PROCEDURE_AMBUSH_FOLLOW = 7,
    PACKAGE_PROCEDURE_ESCORT_ACTOR = 8,
    PACKAGE_PROCEDURE_ESCORT_OBJECT = 9,
    PACKAGE_PROCEDURE_DIALOGUE = 10,
    PACKAGE_PROCEDURE_ALARM = 11,
    PACKAGE_PROCEDURE_ACTIVATE = 12,
    PACKAGE_PROCEDURE_GREET = 13,
    PACKAGE_PROCEDURE_OBSERVE_COMBAT = 14,
    PACKAGE_PROCEDURE_OBSERVE_DIALOGUE = 15,
    PACKAGE_PROCEDURE_TALK_TO_DEAD = 0x10,
    PACKAGE_PROCEDURE_FLEE = 0x11,
    PACKAGE_PROCEDURE_TRESPASS = 0x12,
    PACKAGE_PROCEDURE_GET_UP = 0x13,
    PACKAGE_PROCEDURE_EXPLORE_NPC = 0x14,
    PACKAGE_PROCEDURE_MOUNT = 0x15,
    PACKAGE_PROCEDURE_DISMOUNT = 0x16,
    PACKAGE_PROCEDURE_DO_NOTHING = 0x17,
    PACKAGE_PROCEDURE_EXPLORE_ACQUIRE_GENERIC = 0x18,
    PACKAGE_PROCEDURE_ACCOMPANY = 0x19,
    PACKAGE_PROCEDURE_USEITEMAT = 0x1a,
    PACKAGE_PROCEDURE_VAMPIRE_FEED = 0x1b,
    PACKAGE_PROCEDURE_AMBUSH = 0x1c,
    PACKAGE_PROCEDURE_SURFACE = 0x1d,
    PACKAGE_PROCEDURE_FLEE_NON_COMBAT = 0x1e,
    PACKAGE_PROCEDURE_SEARCH = 0x1f,
    PACKAGE_PROCEDURE_CLEAR_MOUNT_POSITION = 0x20,
    PACKAGE_PROCEDURE_WAIT_FOR_DIALOGUE = 0x21,
    PACKAGE_PROCEDURE_AVOID_REFERENCE = 0x22,
    PACKAGE_PROCEDURE_SANDBOX = 0x23,
    PACKAGE_PROCEDURE_PATROL = 0x24,
    PACKAGE_PROCEDURE_BUMP_REACTION = 0x25,
    PACKAGE_PROCEDURE_GRENADE_MINE_REACTION = 0x26,
    PACKAGE_PROCEDURE_GUARD = 0x27,
    PACKAGE_PROCEDURE_STEAL_WARN = 0x28,
    PACKAGE_PROCEDURE_PICKPOCKET_WARN = 0x29,
    PACKAGE_PROCEDURE_USEWEAPON = 0x2a,
    PACKAGE_PROCEDURE_FOLLOW_WITHOUT_ESCORT = 0x2b,
    PACKAGE_PROCEDURE_MOVEMENT_BLOCKED = 0x2c,
    PACKAGE_PROCEDURE_CANNIBAL = 0x2d,
    PACKAGE_PROCEDURE_CUSTOM = 0x2e,
    PACKAGE_PROCEDURE_LANDING = 0x2f,
    PACKAGE_PROCEDURE_KEEP_AN_EYE_ON = 0x30,
    PACKAGE_PROCEDURE_WARN_TO_LEAVE = 0x31,
    PACKAGE_PROCEDURE_CUSTOM_FLEE = 0x32,
    PACKAGE_PROCEDURE_CLEAR_POWER_ARMOR_EXIT = 0x33,
    PACKAGE_PROCEDURE_COUNT = 0x34
};

// src: PDB 1.10.155 (base, GetPackType, GetPackageTarget and SetNeverRun with their parameters, the members at
// their offsets; the size, 0xc8)
class TESPackage : public TESForm
{
public:
    PTYPE GetPackType() const { return static_cast<PTYPE>(PackData.cPackType); }
    PackageTarget* GetPackageTarget() { return pPackTarg; }
    void SetNeverRun(TESObjectREFR* apRef, bool abNeverRun);

    PACKAGE_DATA PackData;       // 0x20
    uint8_t unknown02c[0x4];
    TESPackageData* pPackData;   // 0x30
    PackageLocation* pPackLoc;   // 0x38
    PackageTarget* pPackTarg;    // 0x40
    uint8_t unknown048[0xc0 - 0x48];
    PACKAGE_PROCEDURE_TYPE ePROCEDURE_TYPE; // 0xc0
    unsigned int uiRefCount;     // 0xc4
};

// src: PDB 1.10.155 (base, QSceneGenerated, SetSceneGenerated and its parameter, the getters the code calls, the
// members at their offsets; the size, 0xe8)
class DialoguePackage : public TESPackage
{
public:
    bool QSceneGenerated() const { return bSceneGenerated; }
    void SetSceneGenerated(bool abGenerated);
    // DialoguePackage::GetTargetOfConversation (src: PDB 1.10.155): the shared map has no name at this address.
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetOfConversation();
    // DialoguePackage::GetActorStartedConversation (src: PDB 1.10.155): the shared map has no name at this address.
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorStartedConversation();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTalkingActor;        // 0xc8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericSecondLoc; // 0xcc
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;               // 0xd0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTargetActor;         // 0xd4
    bool bActorHeadTrack;   // 0xd8
    bool bCreatedPack;      // 0xd9
    uint8_t unknown0da[0x2];
    float fEventWaitTimer;  // 0xdc
    float fListenTimer;     // 0xe0
    bool bSceneGenerated;   // 0xe4
    uint8_t unknown0e5[0x3];
};

// src: PDB 1.10.155 (base, the member at its offset, the nested enumeration Flag; the size, 0xe8)
class BGSScene : public TESForm
{
public:
    enum Flag
    {
        BeginOnQuestStart = 0,
        StopQuestOnEnd = 1,
        ShowAllTextInEditor = 2,
        Repeats = 3,
        Interruptible = 4,
        PlayerDialogue = 5,
        NoPlayerExitDialogue = 6,
        PlayerRadioStation = 7,
        BroadCastScene = 8,
        PauseActorsCurrentSceneinDialogue = 9,
        LookAhead = 10,
        AllowDialogueCamera = 11,
        NoFollowerIdleChatter = 12
    };

    uint8_t unknown020[0x8];
    NiTFlags<unsigned int, BGSScene> m_uFlags; // 0x28
    uint8_t unknown02c[0xb8 - 0x2c];
    unsigned int uiFlags; // 0xb8
    uint8_t unknown0bc[0xe8 - 0xbc];
};

class IDebugText;

// src: PDB 1.10.155 (class, members, the constructor, the destructor, SetClientByteMasked and its parameters;
// the size, 0x30)
class BSPathingLocation
{
public:
    // src: PC_PDB_2019 0x142488de0
    BSPathingLocation(const BSPathingLocation& arLocation);
    // src: PC_PDB_2019 0x1424891c0
    ~BSPathingLocation();

    void SetClientByteMasked(unsigned char aiB, unsigned char aucMask)
    {
        uiClientData = (uiClientData & ~aucMask) | aiB;
    }

    NiPoint3 Location;
    uint8_t unknown00c[0x4];
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
    uint8_t unknown02c[0x4];
};

// src: PDB 1.10.155 (class, members, the nested enumeration GOAL_RADIUS_TYPE, SetRadiusType and its parameter,
// the size, 0x50)
class BSPathingGoal
{
public:
    enum GOAL_RADIUS_TYPE
    {
        GOAL_RADIUS_NONE = 0,
        GOAL_RADIUS_SOFT = 1,
        GOAL_RADIUS_HARD = 2,
        GOAL_RADIUS_MASK = 3
    };

    void SetRadiusType(GOAL_RADIUS_TYPE aeType)
    {
        Location.uiClientData = (Location.uiClientData & ~GOAL_RADIUS_MASK) | aeType;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 1 to 7, SetActorAvoidanceParametersIgnoreOneActor and
// its parameter, the size, 0x140, gaps named by their offset)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* apDest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText* apDebugText) const;
    virtual bool UpdateRequest();

    void SetActorAvoidanceParametersIgnoreOneActor(unsigned int auiActorID);

    uint8_t unknown00c[0x3c];
    BSPathingGoal Goal;
    uint8_t unknown098[0x140 - 0x98];
};

// src: PDB 1.10.155 (base, the constructor, the destructor; the size, 0x140)
class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();

    virtual ~PathingRequest();
};

// src: PDB 1.10.155 (class, MakePathingLocation and its parameter)
class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

// src: PDB 1.10.155 (class, methods with their parameters, the members at their offsets; the size, 0xe8)
class AIProcess
{
public:
    // AIProcess::GetPackageThatIsRunning (src: PDB 1.10.155): the shared map has no name at this address.
    TESPackage* GetPackageThatIsRunning();
    bool SetTargetForPackage(Actor* apActor);
    void AddToProcedureIndexRunning(Actor* apActor, int aiProcedureIndex);

private:
    bool ProcessDialogueActivate_High(Actor* apActor);

public:

    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh; // 0x8
    HighProcessData* pHigh;             // 0x10
    ActorPackage CurrentPackage;        // 0x18
    float fHourLastProcessed;           // 0x48
    float fTimeAdjustmentsMade;         // 0x4c
    unsigned int iDateLastProcessed;    // 0x50
    CachedValues* pCachedValues;        // 0x58
    int iNumberItemsActivate;           // 0x60
    BSSimpleList<ObjectstoAcquire*> ObjectList;   // 0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 0x78
    ObjectstoAcquire* pAcquireObject;   // 0x88
    ObjectstoAcquire* pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;          // 0x98
    float fDeathTime;                   // 0x9c
    float fTrackedDamage;               // 0xa0
    TESBoundObject* pItemBeingUsed;     // 0xa8
    AITimer fCombatDelayTimer;          // 0xb0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFollowTarget;   // 0xb8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;         // 0xbc
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericLocation; // 0xc0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericSecondLocation; // 0xc4
    BGSListForm* pTargetFormList;       // 0xc8
    unsigned int CurrentSpeakingTopicID; // 0xd0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPatrolLocation; // 0xd4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hIdleTarget;     // 0xd8
    short sFormListNumb;                // 0xdc
    unsigned char ucLowProcessFlags;    // 0xde
    unsigned char ucProcessLevel;       // 0xdf
    bool bSkippedTimeStampForPathing;   // 0xe0
    bool bIgnoringCombat;               // 0xe1
    bool bEndAlarmOnActor;              // 0xe2
    bool bEscortingPlayer;              // 0xe3
    bool bUpdateEditorDeadModel;        // 0xe4
    bool bEditorDeadActive;             // 0xe5
    bool InitializingPosition;          // 0xe6
    uint8_t unknown0e7;
};

// fAIDialogueDistance (src: PDB 1.10.155), the game setting object that the dialogue distance is read from
extern SettingT<GameSettingCollection> fAIDialogueDistance;
// NiPoint3::INFINITY_POINT3 (src: PDB 1.10.155): a .rdata NiPoint3 with no name in the shared map, read through its placeholder
extern const NiPoint3 NiPoint3_INFINITY_POINT3;
// the pathing singleton's instance pointer, read through its placeholder (src: PDB 1.10.155)
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

// src: PC_PDB_2019 0x140e5a200
bool AIProcess::ProcessDialogueActivate_High(Actor* apActor)
{
    TESPackage* pPackage = GetPackageThatIsRunning();
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(hTarget);
    if (!sptarget)
    {
        SetTargetForPackage(apActor);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
        if (!sptarget)
        {
            apActor->EndDialogue();
            return true;
        }
    }

    if (sptarget->IsDead(false))
    {
        if (TESPackage* pCurrentPackage = apActor->GetPackageSetAsPcurrent())
        {
            apActor->EndDialogue();
            pCurrentPackage->SetNeverRun(sptarget, true);
            return false;
        }
    }

    if (pPackage->GetPackType() != PTYPE_IN_GAME_DIALOGUE)
    {
        apActor->InitiateDialogue(sptarget->IsActor(), 0, 0);
        return true;
    }

    DialoguePackage* pDialoguePackage = static_cast<DialoguePackage*>(GetPackageThatIsRunning());
    if (apActor->GetCurrentScene())
    {
        if (!pDialoguePackage->QSceneGenerated())
            pDialoguePackage->SetSceneGenerated(true);

        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > sptargettalker(pDialoguePackage->GetTargetOfConversation());
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spstartedconversation(pDialoguePackage->GetActorStartedConversation());

        if (apActor == spstartedconversation.getPtr())
        {
            float fDialogueDistance;
            if (pPackage->GetPackageTarget())
            {
                fDialogueDistance = static_cast<float>(pPackage->GetPackageTarget()->GetTargValue());
                if (!(fDialogueDistance > 0.0f))
                    fDialogueDistance = fAIDialogueDistance.uValue.f;
            }
            else
                fDialogueDistance = fAIDialogueDistance.uValue.f;
            // Q14: the talker's height read before the actor's, kept for the bytes (the PDB lists no such local; inline, or with the operands swapped, the target DIFFERS)
            float fTalkerZ = sptargettalker->GetLocationOnActor().z;
            if (fabsf(apActor->GetLocationOnActor().z - fTalkerZ) > 20.0f)
                fDialogueDistance += 20.0f;

            bool bTooFar;
            if (apActor->IsPathing() && !apActor->DidPathingFail())
            {
                NiPoint3 delta = NiPoint3_INFINITY_POINT3;
                apActor->GetCurrentPathfindingGoal(delta);
                delta -= sptargettalker->data.Location;
                bTooFar = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z > 10000.0f;
            }
            else
            {
                bTooFar = apActor->GetDistanceSqFromReference(sptargettalker, false, false, true) > fDialogueDistance * fDialogueDistance;
            }

            if (bTooFar)
            {
                if (apActor->GetSitSleepState() != SIT_SLEEP_NORMAL)
                {
                    apActor->InitiateGetUpPackage();
                }
                else
                {
                    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest(new PathingRequest);
                    BSPathingLocation targetLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(sptargettalker);
                    apActor->BuildRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>(spRequest), targetLoc, fDialogueDistance, 0, false);
                    spRequest->Goal.SetRadiusType(BSPathingGoal::GOAL_RADIUS_HARD);
                    spRequest->SetActorAvoidanceParametersIgnoreOneActor(sptargettalker->iFormID);
                    apActor->SetPathfindingGoal(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>(spRequest));
                }
            }
            else if (apActor->GetDistanceSqFromReference(sptargettalker, false, false, true) < fDialogueDistance * fDialogueDistance)
            {
                if (sptargettalker.getPtr())
                {
                    if (spstartedconversation.getPtr())
                    {
                        // Q14: the talker's sit state read before the rotate speed, kept for the bytes (the PDB lists no such local; inline, or read after the speed, the target DIFFERS)
                        SIT_SLEEP_STATE eTalkerSitSleepState = sptargettalker->GetSitSleepState();
                        float fRotateSpeed = FLT_MIN;
                        if (eTalkerSitSleepState == SIT_SLEEP_NORMAL && sptargettalker.getPtr() != apActor)
                            sptargettalker->RequestRotate(spstartedconversation->data.Location, fRotateSpeed);
                        if (spstartedconversation->GetSitSleepState() == SIT_SLEEP_NORMAL && spstartedconversation.getPtr() != sptargettalker.getPtr())
                            spstartedconversation->RequestRotate(sptargettalker->data.Location, fRotateSpeed);
                        if (apActor->GetCurrentScene())
                            apActor->GetCurrentScene()->m_uFlags.SetBit(false, 1 << BGSScene::ShowAllTextInEditor);
                        AddToProcedureIndexRunning(apActor, 1);
                    }
                }
            }
        }
        return true;
    }

    apActor->EndDialogue();
    return false;
}
}   // namespace ns_AIProcess_ProcessDialogueActivate_High
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x140e5e190  game/ai/AIProcess_High.cpp:15320
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_AIProcess_ProcessTakeBackItem_High {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class TESObjectREFR;
class Actor;
namespace RE {
__forceinline void free(void *memory) {
  MemoryManager::Instance().Deallocate(memory, false);
}
} // namespace RE
class Crime;
class AIProcess;
struct IMovementState {
  struct Methods {
    void *movementMethods[34];
    void (*SetWeaponState)(IMovementState *, unsigned);
  } *methods;
};
struct TESFaction {
  char factionData[0xd0];
  TESObjectREFR *pMerchantContainer;
};
template <unsigned, unsigned> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  explicit BSPointerHandle(unsigned v) { value = v; }
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &other) { value = other.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class BSHandleRefObject : public NiRefObject {
public:
  void ReleaseHandleRef() {
    unsigned count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  ObjectHandle GetHandle();
  char eventState[0xc0 - 0x30];
  OBJ_REFR data;
  char inventory[0x100 - 0xf0];
  ExtraDataList *spExtraList;
};
class Actor : public TESObjectREFR {
public:
  bool RequestRotate(NiPoint3, float);
  ActorHandle GetActorHandle();
  struct Methods {
    void *actorMethods[249];
    void (*GetUp)(Actor *);
  };
  char magicTarget[0x128 - 0x110];
  IMovementState movement;
  char movementData[0x2d0 - 0x130];
  unsigned m_uFlags;
  char actorProcesses[0x330 - 0x2d4];
  TESFaction *pVendorFaction;
  char dialogueData[0x37c - 0x338];
  unsigned hDialogueItemTarget;
  void GetUp() { (*reinterpret_cast<Methods **>(this))->GetUp(this); }
};
class TESPackage : public TESForm {
public:
  struct Methods {
    void *packageMethods[76];
    bool (*InLocation)(TESPackage *, Actor *, bool);
  };
  unsigned packageFlags;
  unsigned char type;
  bool InLocation(Actor *actor) {
    return (*reinterpret_cast<Methods **>(this))
        ->InLocation(this, actor, false);
  }
};
class Crime {
public:
  unsigned id, ecrime;
  char details[0x74 - 8];
  bool bProcessed;
  ~Crime();
  void AddtoActorKnowList(ActorHandle);
  static void operator delete(void *p) { RE::free(p); }
};
typedef BSSimpleList<Crime *> CrimeList;

extern void BSSimpleList_Crime_dtor(CrimeList *);
struct HighProcessData {
  char packages[0x2cc];
  float fTakeBackTimer;
  char movement[0x344 - 0x2d0];
  float fDistanceSqFromPlayer;
  char proximity[0x3dc - 0x348];
  float idleTimer;
  char idleData[0x578 - 0x3e0];
  bool dialogueIdle;
};
class AIProcess {
  MiddleLowProcessData* pMiddleLow;
  MiddleHighProcessData* pMiddleHigh;
  HighProcessData *pHigh;
  char targetData[0xbc - 0x18];
  ObjectHandle hTarget;

public:
  void SetTarget(Actor *, ObjectHandle);

private:
  void ProcessTakeBackItem_High(Actor *apActor);
};
template <class T> class NiPointer {
public:
  T *ptr;
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->ReleaseHandleRef();
    }
  }
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->ReleaseHandleRef();
  }
};
extern Actor *pPlayer_2;
extern unsigned hPlayer_2, BSUntypedPointerHandle_21_5_hNull;
extern float appTimer_fDelta;
extern float fTakeBackTimerSetting_uValue_str, fAIForceGreetingTimer_uValue_str;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *);
extern bool Actor_IsInSittingSleepingState(Actor *, bool);

extern CrimeList *ExtraDataList_GetPlayerCrimeList(ExtraDataList *);

extern bool Actor_StartCombat(Actor *, Actor *, Actor *);
extern void AIProcess_ProcessTravel(AIProcess *, Actor *, bool, bool, int, bool);
extern bool AIProcess_GetCurrentActionComplete(const AIProcess *);
extern bool Actor_CalculateIsFacingActor(const Actor *, TESObjectREFR *);

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T *);
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->m_uiRefCount) >> 11) !=
              index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};
extern bool AIProcess_StopCurrentIdle(AIProcess *, Actor &, bool, bool);
extern bool IMovementState_RequestedMoving(const IMovementState *);
extern void AIProcess_SetCurrentActionComplete(AIProcess *, bool);
extern bool AIProcess_FindSpecialIdletoPlay(AIProcess *, Actor &, int, TESBoundObject *,
                          TESObjectREFR *);
extern void TESObjectREFR_RemoveStolenItems(TESObjectREFR *, TESObjectREFR *);
extern void ProcessLists_RemoveCrimeGlobalCrimeList(ProcessLists *, Crime *);
extern TESPackage *ExtraDataList_GetPackageExtra(const ExtraDataList *);
extern void AIProcess_ProcessFollow(AIProcess *, Actor *, bool, int, bool);
extern void AIProcess_AddToProcedureIndexRunning(AIProcess *, Actor *, int);

inline ActorHandle GetDialogueHandle(Actor *player) {
  if (player && !(player->m_uiRefCount & 0x3ff))
    return ActorHandle(BSUntypedPointerHandle_21_5_hNull);
  return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(
      player);
}
// src: PC_PDB_2019 0x140e5e190
void AIProcess::ProcessTakeBackItem_High(Actor *apActor) {
  TESPackage *package = AIProcess_GetPackageThatIsRunning_2(this);
  if (Actor_IsInSittingSleepingState(apActor, true))
    apActor->GetUp();
  NiPointer<TESObjectREFR> sptarget;
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(hTarget,
                                                                  sptarget);
  Actor *target = 0;
  if (sptarget.ptr) {
    target = sptarget.ptr->cFormType == 0x41
                 ? static_cast<Actor *>(sptarget.ptr)
                 : 0;
  } else {
    SetTarget(apActor, ObjectHandle(hPlayer_2));
    BSPointerHandleManagerInterface<TESObjectREFR,
                                    HandleManager>::GetSmartPointer(hTarget,
                                                                    sptarget);
  }
  if (!target)
    target = pPlayer_2;
  if (pHigh->fTakeBackTimer == -1.0f)
    pHigh->fTakeBackTimer = fTakeBackTimerSetting_uValue_str;
  else
    pHigh->fTakeBackTimer -= appTimer_fDelta;
  if (pHigh->fTakeBackTimer <= 0) {
    for (CrimeList *list = ExtraDataList_GetPlayerCrimeList(apActor->spExtraList);
         list && list->m_item; list = list->m_pkNext) {
      Crime *crime = list->m_item;
      if (crime->ecrime <= PackageNS::CRIME_TYPE_PICKPOCKET) {
        crime->AddtoActorKnowList(apActor->GetActorHandle());
        crime->bProcessed = true;
        Actor_StartCombat(apActor, target, 0);
        break;
      }
    }
  } else if (package && !package->InLocation(apActor)) {
    if (pHigh->fDistanceSqFromPlayer > 250000.0f)
      AIProcess_ProcessTravel(this, apActor, false, false, 0x81, false);
    else
      AIProcess_ProcessTravel(this, apActor, false, false, 0x41, false);
  } else if (!AIProcess_GetCurrentActionComplete(this) && !Actor_CalculateIsFacingActor(apActor, pPlayer_2)) {
    apActor->RequestRotate(pPlayer_2->data.Location, FLT_MIN);
  } else if (!AIProcess_GetCurrentActionComplete(this)) {
    apActor->movement.methods->SetWeaponState(&apActor->movement, 4);
    Actor *player = pPlayer_2;
    ActorHandle handle = GetDialogueHandle(player);
    apActor->hDialogueItemTarget = handle.value;
    pHigh->dialogueIdle = true;
    AIProcess_StopCurrentIdle(this, *apActor, false, true);
    if (!IMovementState_RequestedMoving(&apActor->movement)) {
      AIProcess_SetCurrentActionComplete(this, true);
      AIProcess_FindSpecialIdletoPlay(this, *apActor, 43, pPlayer_2->data.pObjectReference,
                    pPlayer_2);
      CrimeList *list = ExtraDataList_GetPlayerCrimeList(apActor->spExtraList);
      while (list && list->m_item) {
        Crime *crime = list->m_item;
        if (crime->ecrime <= PackageNS::CRIME_TYPE_PICKPOCKET) {
          TESObjectREFR *container =
              apActor->pVendorFaction
                  ? apActor->pVendorFaction->pMerchantContainer
                  : apActor;
          if (!container)
            container = apActor;
          TESObjectREFR_RemoveStolenItems(target, container);
          if (pHigh)
            pHigh->idleTimer = fAIForceGreetingTimer_uValue_str;
          if (list->m_pkNext || list->m_item) {
            CrimeList *current = list;
            CrimeList *previous = current;
            while (current) {
              if (current->m_item == crime) {
                if (current == list) {
                  if (list->m_pkNext) {
                    CrimeList *next = list->m_pkNext;
                    list->m_pkNext = next->m_pkNext;
                    list->m_item = next->m_item;

                    next->m_pkNext = 0;
                    BSSimpleList_Crime_dtor(next);
                    RE::free(next);

                  } else
                    list->m_item = 0;
                } else {
                  previous->m_pkNext = current->m_pkNext;

                  current->m_pkNext = 0;
                  BSSimpleList_Crime_dtor(current);
                  RE::free(current);
                }
                break;
              }
              previous = current;
              current = current->m_pkNext;
            }
          }
          ProcessLists_RemoveCrimeGlobalCrimeList(BSTSingletonSDMBase_pinstanceS_ProcessLists, crime);
          delete crime;
          list = ExtraDataList_GetPlayerCrimeList(apActor->spExtraList);
        } else
          list = list->m_pkNext;
      }
      apActor->m_uFlags &= ~0x8000u;
    }
  } else {
    TESPackage *extra = ExtraDataList_GetPackageExtra(apActor->spExtraList);
    if (extra && extra->type == 4) {
      SetTarget(apActor, target->GetHandle());
      AIProcess_ProcessFollow(this, apActor, false, -1, false);
    } else
      AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
  }
}
}   // namespace ns_AIProcess_ProcessTakeBackItem_High
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
