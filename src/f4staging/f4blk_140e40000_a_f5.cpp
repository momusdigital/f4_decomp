// src/f4staging/f4blk_140e40000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <intrin.h>
#include "NiPointer.h"
#include "Setting.h"

// @f4 0x140e4ac30
namespace f4m_140e4ac30 {
// Private stand-ins (Q5). Handle, smart pointer and GetSmartPointer body follow library claim L0582.

class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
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

template <class T, class Handle>
class BSPointerHandle : public Handle {
};

template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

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
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return static_cast<T*>(spSmartPointerOut) != nullptr;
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
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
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
extern ProcessLists* DAT_1458cee98;
class ProcessLists {
public:
    static ProcessLists* GetSingleton() { return DAT_1458cee98; }
    bool IsInIdleChatterActorList(ActorHandle ahActor);
    void InsertIdleChatterActorList(ActorHandle ahActor);
};

class BSFixedString;
class UI;
extern UI* DAT_1458d0898;
class UI {
public:
    static UI* GetSingleton() { return DAT_1458d0898; }
    bool GetMenuOpen(const BSFixedString& arMenu);
};
namespace InterfaceStrings {
    const BSFixedString& QVATSMenu();
    const BSFixedString& QWorkshopMenu();
}

class MenuTopicManager;
extern MenuTopicManager* DAT_1458ceb30;
class MenuTopicManager {
public:
    static MenuTopicManager* GetSingleton() { return DAT_1458ceb30; }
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
extern int DAT_145aa4258;
extern float DAT_145b5b6d0;
extern BSSoundHandle DAT_143841aa8;

float FUN_140e626f0(Actor* apActor);
bool FUN_141ac81f0(const BSSoundHandle* apHandle);

class AIProcess {
public:
    void CheckForGreetingIdleChatter(Actor* apActor);
    bool CanSetActionHeadTrackTarget() const;

    TESTopicInfo* GetGreetTopic() const { return pHigh ? pHigh->pGreetTopic : nullptr; }
    void SetGreetTopic(TESTopicInfo* apInfo) { if (pHigh) pHigh->pGreetTopic = apInfo; }
    const BSSoundHandle& GetGreetSound() const { return pHigh ? pHigh->kGreetSound : DAT_143841aa8; }
    float GetGreetTimer() const { return pHigh ? pHigh->fGreetTimer : 0.0f; }
    bool Get570() const { return pHigh ? pHigh->b570 : false; }
    bool Get574() const { return pHigh ? pHigh->b574 : false; }
    bool Get575() const { return pHigh ? pHigh->b575 : false; }

    void* pMiddleLow;   // 0x0
    void* pMiddleHigh;   // 0x8
    HighProcessData* pHigh;   // 0x10
    void* PackageLock;   // 0x18
    TESPackage* pPackage;   // 0x20
    char pad028[0xbc - 0x28];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;   // 0xbc
    char pad0c0[0xe8 - 0xc0];
};

TESPackage* FUN_140e72bb0(AIProcess* apProcess);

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
            pHigh->fIdleChatterTimer = FUN_140e626f0(apActor);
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
        || FUN_141ac81f0(&GetGreetSound()) || Get570() || (pPlayer->ucFlagsDFD & 0x10)) {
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
        if (!bNoChatter && !bInChatterList && !(pPlayer->ucFlagsE02 & 1) && bInChatterRange && !DAT_145aa4258
            && !apActor->ShouldSkipFallOutBehavior(FALLOUT_BEHAVIOR_IDLE_CHATTER) && pHigh->fIdleChatterTimer <= 0.0f
            && !FUN_140e72bb0(this) && !apActor->IsAlarmed() && (!pPackage || pPackage->ePackageType == 0x12)) {
            ProcessLists::GetSingleton()->InsertIdleChatterActorList(apActor->GetActorHandle());
            pHigh->fIdleChatterTimer = 3.402823466e+38f;
        }
        pHigh->fIdleChatterTimer -= DAT_145b5b6d0;
    }
}
}   // namespace f4m_140e4ac30
