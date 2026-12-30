// Functions of game/ai/combat/CombatTargetSelector in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <float.h>
#include <intrin.h>
#include "TESForm.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "types/BGSWorldLocation.h"
#include "types/CombatTargetSelectorData.h"

// @f4 0x1410a3360  game/ai/combat/CombatTargetSelector.cpp:326
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatTargetSelectorStandard_CalculateTargetScore {
#define NIPOINT3_SPECIAL_MEMBERS

class TESForm;
class DetectionState;
class CombatState;
class CombatGroup;
class CombatController;

extern float AITimer_fTimer;             // the current AI time

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    float GetElapsedTime() const { return AITimer_fTimer - fTimeStamp; }

    float fTimeStamp;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    // src: reasoned name (two handles name the same object)
    bool operator==(const BSPointerHandle& arHandle) const { return m_handle.m_handle == arHandle.m_handle.m_handle; }

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();         // 00

    TESFileArray* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040bcb0
    BGSWorldLocation GetWorldLocation() const;
};

// src: PC_PDB_2019 (DETECTION_PRIORITY)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_3 = 3    // src: reasoned name (its PDB name is not known)
};

// src: RTTI (Actor: its TESObjectREFR base is at 0); numbered stand-ins in front of IsDead in virtual slot 192
class Actor : public TESObjectREFR
{
public:
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual0a();
    virtual void Virtual0b();
    virtual void Virtual0c();
    virtual void Virtual0d();
    virtual void Virtual0e();
    virtual void Virtual0f();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual1a();
    virtual void Virtual1b();
    virtual void Virtual1c();
    virtual void Virtual1d();
    virtual void Virtual1e();
    virtual void Virtual1f();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
    virtual void Virtual27();
    virtual void Virtual28();
    virtual void Virtual29();
    virtual void Virtual2a();
    virtual void Virtual2b();
    virtual void Virtual2c();
    virtual void Virtual2d();
    virtual void Virtual2e();
    virtual void Virtual2f();
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void Virtual32();
    virtual void Virtual33();
    virtual void Virtual34();
    virtual void Virtual35();
    virtual void Virtual36();
    virtual void Virtual37();
    virtual void Virtual38();
    virtual void Virtual39();
    virtual void Virtual3a();
    virtual void Virtual3b();
    virtual void Virtual3c();
    virtual void Virtual3d();
    virtual void Virtual3e();
    virtual void Virtual3f();
    virtual void Virtual40();
    virtual void Virtual41();
    virtual void Virtual42();
    virtual void Virtual43();
    virtual void Virtual44();
    virtual void Virtual45();
    virtual void Virtual46();
    virtual void Virtual47();
    virtual void Virtual48();
    virtual void Virtual49();
    virtual void Virtual4a();
    virtual void Virtual4b();
    virtual void Virtual4c();
    virtual void Virtual4d();
    virtual void Virtual4e();
    virtual void Virtual4f();
    virtual void Virtual50();
    virtual void Virtual51();
    virtual void Virtual52();
    virtual void Virtual53();
    virtual void Virtual54();
    virtual void Virtual55();
    virtual void Virtual56();
    virtual void Virtual57();
    virtual void Virtual58();
    virtual void Virtual59();
    virtual void Virtual5a();
    virtual void Virtual5b();
    virtual void Virtual5c();
    virtual void Virtual5d();
    virtual void Virtual5e();
    virtual void Virtual5f();
    virtual void Virtual60();
    virtual void Virtual61();
    virtual void Virtual62();
    virtual void Virtual63();
    virtual void Virtual64();
    virtual void Virtual65();
    virtual void Virtual66();
    virtual void Virtual67();
    virtual void Virtual68();
    virtual void Virtual69();
    virtual void Virtual6a();
    virtual void Virtual6b();
    virtual void Virtual6c();
    virtual void Virtual6d();
    virtual void Virtual6e();
    virtual void Virtual6f();
    virtual void Virtual70();
    virtual void Virtual71();
    virtual void Virtual72();
    virtual void Virtual73();
    virtual void Virtual74();
    virtual void Virtual75();
    virtual void Virtual76();
    virtual void Virtual77();
    virtual void Virtual78();
    virtual void Virtual79();
    virtual void Virtual7a();
    virtual void Virtual7b();
    virtual void Virtual7c();
    virtual void Virtual7d();
    virtual void Virtual7e();
    virtual void Virtual7f();
    virtual void Virtual80();
    virtual void Virtual81();
    virtual void Virtual82();
    virtual void Virtual83();
    virtual void Virtual84();
    virtual void Virtual85();
    virtual void Virtual86();
    virtual void Virtual87();
    virtual void Virtual88();
    virtual void Virtual89();
    virtual void Virtual8a();
    virtual void Virtual8b();
    virtual void Virtual8c();
    virtual void Virtual8d();
    virtual void Virtual8e();
    virtual void Virtual8f();
    virtual void Virtual90();
    virtual void Virtual91();
    virtual void Virtual92();
    virtual void Virtual93();
    virtual void Virtual94();
    virtual void Virtual95();
    virtual void Virtual96();
    virtual void Virtual97();
    virtual void Virtual98();
    virtual void Virtual99();
    virtual void Virtual9a();
    virtual void Virtual9b();
    virtual void Virtual9c();
    virtual void Virtual9d();
    virtual void Virtual9e();
    virtual void Virtual9f();
    virtual void Virtuala0();
    virtual void Virtuala1();
    virtual void Virtuala2();
    virtual void Virtuala3();
    virtual void Virtuala4();
    virtual void Virtuala5();
    virtual void Virtuala6();
    virtual void Virtuala7();
    virtual void Virtuala8();
    virtual void Virtuala9();
    virtual void Virtualaa();
    virtual void Virtualab();
    virtual void Virtualac();
    virtual void Virtualad();
    virtual void Virtualae();
    virtual void Virtualaf();
    virtual void Virtualb0();
    virtual void Virtualb1();
    virtual void Virtualb2();
    virtual void Virtualb3();
    virtual void Virtualb4();
    virtual void Virtualb5();
    virtual void Virtualb6();
    virtual void Virtualb7();
    virtual void Virtualb8();
    virtual void Virtualb9();
    virtual void Virtualba();
    virtual void Virtualbb();
    virtual void Virtualbc();
    virtual void Virtualbd();
    virtual void Virtualbe();
    virtual void Virtualbf();
    virtual bool IsDead(bool abNotEssential) const;                 // 0x600  src: reasoned name

    // src: PC_PDB_2019 0x140024370
    bool IsOnMount() const;
    // src: PC_PDB_2019 0x140d97220
    bool IsFleeing();
    // src: PC_PDB_2019 0x140daa310
    DetectionState* GetDetectionState(Actor* apTarget);
    // src: PC_PDB_2019 0x140daa4c0
    bool Request360LOS(Actor* apTarget, DETECTION_PRIORITY aePriority);
    // src: PC_PDB_2019 0x140dab700
    bool IsPointInAimCone(const NiPoint3& arPoint, float afConeAngle) const;
    // src: PC_PDB_2019 0x140dab9f0
    bool IsPointInHeadingCone(const NiPoint3& arPoint, float afLeftAngle, float afRightAngle) const;
    // src: PC_PDB_2019 0x140db76c0
    bool GetMaximumAimHeadingAngles(float& arfLeftAngle, float& arfRightAngle) const;
};


class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arHandle.m_handle.m_handle = 0;
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: the looked-up object at 00, a plain pointer to it at 08)
template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: reasoned layout (the detection state's time stamps read here)
class DetectionState
{
public:
    char pad00[0x40];
    AITimeStamp fLastLOSTimeStamp;          // 40  src: reasoned name (fCombatTargetSelectorRecentLOSTimeLimit)
    char pad44[4];
    AITimeStamp fLastDetectedTimeStamp;     // 48  src: reasoned name (fCombatTargetSelectorDetectionTimeLimit)

    // src: reasoned names (the time stamps, returned by value, as for CombatTarget)
    AITimeStamp GetLastLOSTimeStamp() const { return fLastLOSTimeStamp; }
    AITimeStamp GetLastDetectedTimeStamp() const { return fLastDetectedTimeStamp; }
};

// src: PC_PDB_2019 (CombatActor, 0x10 bytes)
class CombatActor
{
public:
    BSPointerHandle<Actor> hActor;      // 00
    float fThreatValue;                 // 04  src: reasoned name
    uint32_t uiUnk08;                   // 08
    uint32_t uiFlags;                   // 0c  src: reasoned name

    // src: reasoned names (flag bits 17 and 20)
    bool IsFlagSet17() const { return static_cast<bool>((uiFlags >> 17) & 1); }
    bool IsFlagSet20() const { return static_cast<bool>((uiFlags >> 20) & 1); }
};

// src: PC_PDB_2019 (CombatTarget: CombatActor at 0, 0xd0 bytes)
class CombatTarget : public CombatActor
{
public:
    short sDetectionLevel;                  // 10 DetectionLevels
    char pad12[2];
    float fStealthPoints;                   // 14
    BGSWorldLocation LastKnownLocation;     // 18
    BGSWorldLocation LastDetectedLocation;  // 30
    BGSWorldLocation LastSeenLocation;      // 48
    BGSWorldLocation LastVisibleLocation;   // 60
    BGSWorldLocation LastAttackLocation;    // 78
    BGSWorldLocation LastDetectedEventLocation;   // 90
    AITimeStamp fLastSeenTimeStamp;         // a8
    AITimeStamp fLastDetectedTimeStamp;     // ac
    AITimeStamp fLastKnownTimeStamp;        // b0
    AITimeStamp fLastAttackTimeStamp;       // b4
    AITimeStamp fLastDetectedEventTimeStamp;   // b8
    AITimeStamp fSuspectedTimeStamp;        // bc
    AITimeStamp fLostTimeStamp;             // c0
    BSPointerHandle<Actor> hDetectingMember;   // c4
    unsigned short usAttackerCount;         // c8

    // src: reasoned names (the time stamps, returned by value: the game copies each stamp to the stack before it
    // subtracts it from the current time)
    AITimeStamp GetLastKnownTimeStamp() const { return fLastKnownTimeStamp; }
    AITimeStamp GetLastAttackTimeStamp() const { return fLastAttackTimeStamp; }
};


// src: PC_PDB_2019 (CombatGroup, 0x128 bytes)
class CombatGroup
{
public:
    // src: PC_PDB_2019 0x14102e5f0
    void UpdateCombatStrength();
    // src: PC_PDB_2019 (CombatGroup::IsPointInMemberViewCone; no name in the map)
    bool IsPointInMemberAimCone(const NiPoint3& arPoint, float afConeAngle);

    // src: reasoned names (the totals are brought up to date before they are read)
    float GetMemberTotalHealth() { UpdateCombatStrength(); return fMemberTotalHealth; }
    float GetTargetWeightedDPS() { UpdateCombatStrength(); return fTargetWeightedDPS; }

    char pad00[0x80];
    float fMemberTotalHealth;       // 80
    float fMemberWeightedDPS;       // 84
    float fMemberCombatStrength;    // 88
    float fTargetTotalHealth;       // 8c
    float fTargetWeightedDPS;       // 90
};

// src: PC_PDB_2019 (CombatState)
class CombatState
{
public:
    // src: PC_PDB_2019 0x14108d8d0
    bool CheckTargetEngaged() const;
    // src: PC_PDB_2019 0x14108e920
    float GetUnreachableTargetDistance(Actor* apTarget) const;
};

// src: PC_PDB_2019 (CombatObject: NiRefObject at 0, three new virtual functions)
class CombatObject : public NiRefObject
{
};

// src: PC_PDB_2019 (CombatArea)
class CombatArea : public CombatObject
{
public:
    virtual unsigned int GetObjectType() const;   // 10  src: reasoned name (compared with GetClassType)
};

// src: PC_PDB_2019 (CombatAreaStandard)
class CombatAreaStandard : public CombatArea
{
public:
    // src: PC_PDB_2019 0x141001010
    static unsigned int GetClassType();
};

// src: PC_PDB_2019 (CombatController, 0x190 bytes)
class CombatController
{
public:
    // src: PC_PDB_2019 (CombatController::CheckMovement; no name in the map)
    bool CheckMovement(const BGSWorldLocation& arLocation, float afRadius);

    // src: reasoned name (the inline accessor, as in a verified CombatController match)
    CombatState* GetCombatState() const { return pCombatState; }

    char pad00[0x40];
    CombatGroup* pCombatGroup;          // 40
    CombatState* pCombatState;          // 48
    char pad50[0x6c - 0x50];
    BSPointerHandle<Actor> hTarget;     // 6c
    char pad70[0xf8 - 0x70];
    CombatArea* pActiveCombatArea;      // f8
};

// src: PC_PDB_2019 (CombatTargetSelector: CombatObject at 0)
class CombatTargetSelector : public CombatObject
{
public:
    // src: PC_PDB_2019 0x1410a2b30
    static bool IsValidTarget(Actor* apAttacker, Actor* apTarget);

    CombatController* pCombatController;   // 10
};

// src: PC_PDB_2019 (CombatTargetSelectorStandard, 0x30 bytes)
class CombatTargetSelectorStandard : public CombatTargetSelector
{
protected:
    virtual float CalculateTargetScore(Actor* apAttacker, const CombatTarget* apCombatTarget, const CombatTargetSelectorData& arData) const;
    // src: PC_PDB_2019 0x1410a3c20
    bool CheckAcquiringTargetDetection(Actor& arAttacker) const;
};

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410aea20
    static float GetAttackerTargetExtents(const Actor* apAttacker, const Actor* apTarget);
    // src: PC_PDB_2019 0x1410b1e70
    static bool IsActorUsingMelee(Actor* apActor);
    // src: PC_PDB_2019 0x1410b21b0
    static bool IsActorEngagingTarget(Actor* apActor, Actor* apTarget);
    // src: PC_PDB_2019 0x1410b23b0
    static bool CanActorExistInSpace(Actor* apActor, const BGSWorldLocation& arLocation);
    // src: PC_PDB_2019 0x1410b6b10
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arPoint);
};
// src: PC_PDB_2019 (CombatUtilities::CalculateAttackRange; no name in the map)
float CombatUtilities_CalculateAttackRange(Actor* apAttacker, Actor* apTarget);

// src: PC_PDB_2019 (CombatAIFormulas)
class CombatAIFormulas
{
public:
    // src: PC_PDB_2019 0x14123ba50
    static float Interpolate(float afValue, float afMin, float afMax, float afResultMin, float afResultMax);
    // src: PC_PDB_2019 0x14123bad0
    static float Interpolate(float afValue, float afMin, float afMid, float afMax, float afResultMin, float afResultMid, float afResultMax);
};

extern const float DEG_1_CombatTargetSelector;       // DEG_1
extern const float DEG_45_CombatTargetSelector;       // DEG_45
extern const float DEG_90_CombatTargetSelector;       // DEG_90

extern SettingT<GameSettingCollection> fCombatRangedDistance;
extern SettingT<GameSettingCollection> fCombatTargetSelectorDetectionTimeLimit;
extern SettingT<GameSettingCollection> fCombatTargetSelectorRecentLOSTimeLimit;
extern SettingT<GameSettingCollection> fCombatTargetSelectorLastSuspectedTimeLimit;
extern SettingT<GameSettingCollection> fCombatTargetSelectorLastAttackTimeLimit;
extern SettingT<GameSettingCollection> fCombatTargetSelectorLastKnownTimeLimit;
extern SettingT<GameSettingCollection> fCombatTargetSelectorLastKnownTimeMax;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScore360LOS;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreCurrentTarget;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreWeaponType;
extern SettingT<GameSettingCollection> fCombatTargetSelectorDistanceMax;
extern SettingT<GameSettingCollection> fCombatTargetSelectorDistanceHeightMult;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreDistanceMin;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreDistanceMax;
extern SettingT<GameSettingCollection> fCombatTargetSelectorTargetCloseDistance;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetClose;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetEngaged;
extern SettingT<GameSettingCollection> fCombatTargetSelectorTargetDirectionCone;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetDirection;
extern SettingT<GameSettingCollection> iCombatTargetSelectorTargetSharedPenaltyThreshold;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetSharedBonus;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetSharedPenalty;
extern SettingT<GameSettingCollection> fCombatTargetSelectorTargetBehindLastAttackTime;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetBehind;
extern SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercentMemberHealthMultMin;
extern SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercentMemberHealthMultMax;
extern SettingT<GameSettingCollection> fCombatTargetSelectorThreatEngagedDistanceOffset;
extern SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMin;
extern SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMax;
extern SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMultMin;
extern SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMultMax;
extern SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent1;
extern SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent2;
extern SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent3;
extern SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent4;
extern SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent5;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent1;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent2;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent3;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent4;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent5;
extern SettingT<GameSettingCollection> fCombatTargetSelectorFocusTargetLastAttackTime;
extern SettingT<GameSettingCollection> fCombatTargetSelectorFocusTargetDistance;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreFocusTarget;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetUnreachable;
extern SettingT<GameSettingCollection> fCombatTargetSelectorAimConeOffset;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetSpaceInvalid;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetDying;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetFleeing;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetMountedMelee;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreUndetected;
extern SettingT<GameSettingCollection> fCombatTargetSelectorScoreLastKnownTime;

// src: reasoned names (the larger and the smaller of two values)
static inline float MaxFloat(float a, float b) { return (a > b) ? a : b; }
static inline float MinFloat(float a, float b) { return (a < b) ? a : b; }

// src: PC_PDB_2019 0x1410a3360
float CombatTargetSelectorStandard::CalculateTargetScore(Actor* apAttacker, const CombatTarget* apCombatTarget, const CombatTargetSelectorData& arData) const
{
    float fScore = 0.0f;
    CombatHandlePtr<Actor> sptarget(apCombatTarget->hActor);
    Actor* pTarget = sptarget;

    if (CombatTargetSelector::IsValidTarget(apAttacker, pTarget)) {
        int iDetectionLevel;
        if (apCombatTarget->sDetectionLevel > 0 && (apCombatTarget->fStealthPoints > 0.0f || apCombatTarget->IsFlagSet17())) {
            iDetectionLevel = 0;
        } else {
            iDetectionLevel = apCombatTarget->sDetectionLevel;
        }

        bool bCurrentTarget = (apCombatTarget->hActor == pCombatController->hTarget);
        bool bCurrentFocusedTarget = bCurrentTarget && arData.bAttackerFocused;

        bool bAcquiring = bCurrentTarget
            && AITimer_fTimer - MaxFloat(apCombatTarget->fLastKnownTimeStamp.fTimeStamp, apCombatTarget->fLastAttackTimeStamp.fTimeStamp) < fCombatTargetSelectorLastSuspectedTimeLimit.uValue.f
            && CheckAcquiringTargetDetection(*apAttacker);

        if (iDetectionLevel > 0
            || (bCurrentTarget && apCombatTarget->IsFlagSet20())
            || bAcquiring
            || (apCombatTarget->IsFlagSet20() && apCombatTarget->GetLastAttackTimeStamp().GetElapsedTime() < fCombatTargetSelectorLastAttackTimeLimit.uValue.f)
            || (apCombatTarget->GetLastKnownTimeStamp().GetElapsedTime() < fCombatTargetSelectorLastKnownTimeLimit.uValue.f && apAttacker->Request360LOS(pTarget, DETECTION_PRIORITY_3)))
        {
            DetectionState* pDetectionState = apAttacker->GetDetectionState(pTarget);
            bool bLOS = false;
            if (pDetectionState && pDetectionState->GetLastDetectedTimeStamp().GetElapsedTime() <= fCombatTargetSelectorDetectionTimeLimit.uValue.f) {
                bLOS = bAcquiring
                    || pDetectionState->GetLastLOSTimeStamp().GetElapsedTime() < fCombatTargetSelectorRecentLOSTimeLimit.uValue.f
                    || (bCurrentTarget && pCombatController->GetCombatState()->CheckTargetEngaged());
                fScore = bLOS ? fCombatTargetSelectorScore360LOS.uValue.f : 0.0f;
            }

            fScore += bCurrentTarget ? fCombatTargetSelectorScoreCurrentTarget.uValue.f : 0.0f;

            bool bTargetUsingMelee = CombatUtilities::IsActorUsingMelee(pTarget);
            fScore += (arData.bAttackerUsingMelee == bTargetUsingMelee) ? fCombatTargetSelectorScoreWeaponType.uValue.f : 0.0f;

            BGSWorldLocation targetWorldLoc = pTarget->GetWorldLocation();
            bool bOtherSpace = (targetWorldLoc.pSpace != arData.AttackerWorldLocation.pSpace);

            float fDistance;
            if (bOtherSpace) {
                fDistance = bCurrentTarget ? 0.0f : fCombatTargetSelectorDistanceMax.uValue.f;
            } else {
                fDistance = arData.AttackerWorldLocation.GetModifiedDistance(targetWorldLoc, NiPoint3(1.0f, 1.0f, fCombatTargetSelectorDistanceHeightMult.uValue.f));
            }

            bool bClose = (fDistance < fCombatTargetSelectorTargetCloseDistance.uValue.f);
            fScore += CombatAIFormulas::Interpolate(fDistance, 0.0f, arData.fOptimalRange, fCombatTargetSelectorDistanceMax.uValue.f,
                fCombatTargetSelectorScoreDistanceMin.uValue.f, fCombatTargetSelectorScoreDistanceMax.uValue.f, 0.0f);
            fScore += bClose ? fCombatTargetSelectorScoreTargetClose.uValue.f : 0.0f;

            bool bEngaged = (apCombatTarget->fLastAttackTimeStamp.fTimeStamp != -FLT_MAX) && CombatUtilities::IsActorEngagingTarget(pTarget, apAttacker);
            fScore += bEngaged ? fCombatTargetSelectorScoreTargetEngaged.uValue.f : 0.0f;

            bool bCloseAndEngaged = bEngaged && bClose;
            bool bFacing = bLOS
                && (bCloseAndEngaged || apAttacker->IsPointInAimCone(targetWorldLoc.Point, DEG_1_CombatTargetSelector * fCombatTargetSelectorTargetDirectionCone.uValue.f));
            fScore += bFacing ? fCombatTargetSelectorScoreTargetDirection.uValue.f : 0.0f;

            fScore += ((unsigned int)apCombatTarget->usAttackerCount > (bCurrentTarget ? 1u : 0u)) ? fCombatTargetSelectorScoreTargetSharedBonus.uValue.f : 0.0f;
            fScore += (!bCloseAndEngaged && !bCurrentFocusedTarget && apCombatTarget->usAttackerCount > iCombatTargetSelectorTargetSharedPenaltyThreshold.uValue.u)
                ? (float)(unsigned int)(apCombatTarget->usAttackerCount - iCombatTargetSelectorTargetSharedPenaltyThreshold.uValue.u) * fCombatTargetSelectorScoreTargetSharedPenalty.uValue.f
                : 0.0f;

            CombatGroup* pCombatGroup = pCombatController->pCombatGroup;
            if (!bTargetUsingMelee
                && bLOS
                && apCombatTarget->usAttackerCount == 0
                && arData.uiCurrentTargetAttackerCount > 1u
                && apCombatTarget->GetLastAttackTimeStamp().GetElapsedTime() < fCombatTargetSelectorTargetBehindLastAttackTime.uValue.f
                && pTarget->IsPointInAimCone(arData.AttackerWorldLocation.Point, DEG_45_CombatTargetSelector)
                && !pCombatGroup->IsPointInMemberAimCone(targetWorldLoc.Point, DEG_90_CombatTargetSelector))
            {
                fScore += fCombatTargetSelectorScoreTargetBehind.uValue.f;
            }

            float fMemberHealth = pCombatGroup->GetMemberTotalHealth();
            float fMultMax = fCombatTargetSelectorThreatPercentMemberHealthMultMax.uValue.f;
            float fMultMin = fCombatTargetSelectorThreatPercentMemberHealthMultMin.uValue.f;
            float fTargetDPS = pCombatGroup->GetTargetWeightedDPS();
            float fMax = fMultMax * fMemberHealth;
            float fMin = fMultMin * fMemberHealth;
            float fThreatBase = (fTargetDPS > fMax) ? fMax : ((fTargetDPS < fMin) ? fMin : fTargetDPS);

            float fThreatDistance;
            if (bCurrentFocusedTarget) {
                fThreatDistance = 0.0f;
            } else {
                float fEngagedOffset = bEngaged ? fCombatTargetSelectorThreatEngagedDistanceOffset.uValue.f : 0.0f;
                fThreatDistance = fDistance - CombatUtilities_CalculateAttackRange(pTarget, apAttacker) - fEngagedOffset;
            }

            // Q14: the ratio is declared (with a zero) ahead of the distance multiplier only for the bytes: VS2012 orders the
            // product's registers by declaration, and declared at its first assignment the two values trade registers
            float fThreatRatio = 0.0f;
            float fDistanceMult = CombatAIFormulas::Interpolate(fThreatDistance, fCombatTargetSelectorThreatDistanceMin.uValue.f, fCombatTargetSelectorThreatDistanceMax.uValue.f,
                fCombatTargetSelectorThreatDistanceMultMin.uValue.f, fCombatTargetSelectorThreatDistanceMultMax.uValue.f);
            fThreatRatio = MinFloat(apCombatTarget->fThreatValue / fThreatBase, fCombatTargetSelectorThreatPercent5.uValue.f);
            float fThreat = fDistanceMult * fThreatRatio;
            if (fThreat < fCombatTargetSelectorThreatPercent3.uValue.f) {
                fScore += CombatAIFormulas::Interpolate(fThreat, fCombatTargetSelectorThreatPercent1.uValue.f, fCombatTargetSelectorThreatPercent2.uValue.f, fCombatTargetSelectorThreatPercent3.uValue.f,
                    fCombatTargetSelectorScoreThreatPercent1.uValue.f, fCombatTargetSelectorScoreThreatPercent2.uValue.f, fCombatTargetSelectorScoreThreatPercent3.uValue.f);
            } else {
                fScore += CombatAIFormulas::Interpolate(fThreat, fCombatTargetSelectorThreatPercent3.uValue.f, fCombatTargetSelectorThreatPercent4.uValue.f, fCombatTargetSelectorThreatPercent5.uValue.f,
                    fCombatTargetSelectorScoreThreatPercent3.uValue.f, fCombatTargetSelectorScoreThreatPercent4.uValue.f, fCombatTargetSelectorScoreThreatPercent5.uValue.f);
            }

            if (arData.bAttackerFocused && !bCurrentTarget && apCombatTarget->GetLastAttackTimeStamp().GetElapsedTime() > fCombatTargetSelectorFocusTargetLastAttackTime.uValue.f) {
                if (!apAttacker->IsPointInAimCone(targetWorldLoc.Point, DEG_45_CombatTargetSelector)) {
                    fScore += fCombatTargetSelectorScoreFocusTarget.uValue.f;
                } else {
                    float fFocusDistance = fCombatTargetSelectorFocusTargetDistance.uValue.f;
                    if (CombatUtilities::CalculateDistanceSquared(apAttacker, targetWorldLoc.Point) > fFocusDistance * fFocusDistance) {
                        fScore += fCombatTargetSelectorScoreFocusTarget.uValue.f;
                    }
                }
            }

            if (arData.fAttackerMaximumOffensiveRange < fCombatRangedDistance.uValue.f || bOtherSpace) {
                float fExtents = CombatUtilities::GetAttackerTargetExtents(apAttacker, pTarget);
                CombatArea* pCombatArea = pCombatController->pActiveCombatArea;
                if ((pCombatArea && pCombatArea->GetObjectType() != CombatAreaStandard::GetClassType()
                        && !pCombatController->CheckMovement(targetWorldLoc, fExtents + arData.fAttackerMaximumOffensiveRange))
                    || pCombatController->GetCombatState()->GetUnreachableTargetDistance(pTarget) >= fExtents + arData.fAttackerOptimalOffensiveRange)
                {
                    fScore += fCombatTargetSelectorScoreTargetUnreachable.uValue.f;
                }
            }

            if (!arData.bAttackerCanMove) {
                float fleftAngle = 0.0f;
                float frightAngle = 0.0f;
                apAttacker->GetMaximumAimHeadingAngles(fleftAngle, frightAngle);
                float fOffset = fCombatTargetSelectorAimConeOffset.uValue.f * DEG_1_CombatTargetSelector;
                if (!apAttacker->IsPointInHeadingCone(targetWorldLoc.Point, fleftAngle + fOffset, frightAngle + fOffset)) {
                    fScore += fCombatTargetSelectorScoreTargetUnreachable.uValue.f;
                }
            }

            if (bOtherSpace && !CombatUtilities::CanActorExistInSpace(apAttacker, targetWorldLoc)) {
                fScore += fCombatTargetSelectorScoreTargetSpaceInvalid.uValue.f;
            }

            fScore += pTarget->IsDead(false) ? fCombatTargetSelectorScoreTargetDying.uValue.f : 0.0f;
            fScore += pTarget->IsFleeing() ? fCombatTargetSelectorScoreTargetFleeing.uValue.f : 0.0f;
            fScore += (arData.bAttackerUsingMelee && pTarget->IsOnMount()) ? fCombatTargetSelectorScoreTargetMountedMelee.uValue.f : 0.0f;
        } else {
            fScore = fCombatTargetSelectorScoreUndetected.uValue.f;
            float fElapsed = MinFloat(apCombatTarget->GetLastKnownTimeStamp().GetElapsedTime(), fCombatTargetSelectorLastKnownTimeMax.uValue.f);
            fScore += fElapsed * fCombatTargetSelectorScoreLastKnownTime.uValue.f;
        }
    } else {
        fScore = -FLT_MAX;
    }

    return fScore;
}
}   // namespace ns_CombatTargetSelectorStandard_CalculateTargetScore
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1410a41b0  game/ai/combat/CombatTargetSelector.cpp:668
namespace ns_CombatTargetSelectorRandom_SelectTarget {

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    unsigned int uiRefCount;  // +08 (name is a guess)
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// The other bases of TESObjectREFR are not used here.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};


template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : uiHandle(ahHandle.uiHandle) {}

    unsigned int uiHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps out-of-line copies of both forms.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & Handle::INDEX_MASK;
            unsigned int uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }

    // This form also clears the handle when the object is gone.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & Handle::INDEX_MASK;
            unsigned int uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy() : pPointer(0) {}
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.uiHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spPointer);
        pPointer = spPointer;
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

// Only the members this function needs.
class CombatController
{
public:
    uint64_t uiUnknown00;  // CombatEventSource base, not used here
    uint64_t uiUnknown08;  // not used here
    uint64_t uiUnknown10;  // not used here
    uint64_t uiUnknown18;  // not used here
    uint64_t uiUnknown20;  // not used here
    uint64_t uiUnknown28;  // not used here
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // pCombatGroup, not used here
    uint64_t uiUnknown48;  // pCombatState, not used here
    uint64_t uiUnknown50;  // pCombatInventory, not used here
    uint64_t uiUnknown58;  // pCombatBlackboard, not used here
    uint64_t uiUnknown60;  // pBehaviorController, not used here
    BSPointerHandle<Actor> hAttacker;  // +0x68
    BSPointerHandle<Actor> hTarget;    // +0x6C
    uint64_t uiUnknown70;  // not used here
    uint64_t uiUnknown78;  // not used here
    uint64_t uiUnknown80;  // not used here
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    uint64_t uiUnknown158;  // not used here
    uint64_t uiUnknown160;  // not used here
    uint64_t uiUnknown168;  // not used here
    unsigned int uiCacheCount;           // +0x170
    NiPointer<Actor> spCachedAttacker;   // +0x178
    NiPointer<Actor> spCachedTarget;     // +0x180
};

extern float AITimer_fTimer;  // current AI time

// AI timer: start time and duration (field names inferred).
class AITimer
{
public:
    float fStartTime;  // name inferred
    float fDuration;   // name inferred

    bool IsExpired() const { return AITimer_fTimer - fStartTime >= fDuration; }

    void Start(float afDuration)
    {
        fStartTime = AITimer_fTimer;
        fDuration = afDuration;
    }
};

namespace BSRandom
{
    float Float0To1();
}

// Only the members this function needs.
class CombatTargetSelector : public NiRefObject
{
public:
    static bool IsValidTarget(Actor* apAttacker, Actor* apTarget);  // parameter names are guesses

    CombatController* pCombatController;  // +0x10
    BSPointerHandle<Actor> hTarget;       // +0x18 the selected target (name is a guess)
    unsigned int uiUnknown1C;             // +0x1C meaning unknown
    unsigned int uiUnknown20;             // meaning unknown
};

class CombatTargetSelectorRandom : public CombatTargetSelector
{
public:
    virtual BSPointerHandle<Actor> SelectTarget();

private:
    BSPointerHandle<Actor> PickRandomTarget() const;

public:
    AITimer UpdateTimer;  // +0x28
    float Chance;         // +0x30
    float Interval;       // +0x34
};

// src: PC_PDB_2019 0x1410a41b0
BSPointerHandle<Actor> CombatTargetSelectorRandom::SelectTarget()
{
    if (!hTarget.uiHandle || UpdateTimer.IsExpired())
    {
        CombatHandlePtr<Actor> spattacker(
            CombatHandlePtrProxy<Actor>(pCombatController->spCachedAttacker, pCombatController->hAttacker));
        CombatHandlePtr<Actor> sptarget(hTarget);
        if (!IsValidTarget(spattacker.pPointer, sptarget.pPointer) || BSRandom::Float0To1() < Chance)
            hTarget = PickRandomTarget();
        UpdateTimer.Start(Interval);
    }
    return hTarget;
}
}   // namespace ns_CombatTargetSelectorRandom_SelectTarget
