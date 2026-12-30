// Functions of game/interface/hud/HUDTargetHealthModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include <new>
#include <type_traits>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "types/HUDEnemyHealthDisplayEvent.h"

// @f4 0x140ad9b30  game/interface/hud/HUDTargetHealthModel.cpp:84
#pragma push_macro("DEFER")
namespace ns_HUDTargetHealthModel_UpdateHUDModel {
class HUDTargetHealthModel;

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

private:
    const char* text;
};

struct HUDEnemyHealthDisplayData {
    BSFixedString name;
    float healthPercent;
    float actualHealthPercent;
    bool hostile;
    bool legendary;
    bool highLevel;
};

template <class Event>
class BSTValueEventSource {
public:
    bool SetValueIfDifferent(const HUDEnemyHealthDisplayData&);
    void ClearValueIfHasValue();

private:
    void* sinkVtable;
};


class TESObjectREFR {
public:
    unsigned char form[0x20];
    BSHandleRefObject handleRef;
};

class Actor : public TESObjectREFR {};

namespace ActorUtils {
bool IsLegendaryNPC(const TESObjectREFR&);
}

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (pointer) {
            pointer->handleRef.DecRefCount();
        }
    }

    T* pointer;
};

struct EventSmartPointer;
extern EventSmartPointer* BSPointerHandleSmartPointer_scalar_deleting_dtor_TESObjectREFR(EventSmartPointer*, unsigned int);

struct EventSmartPointer {
    ~EventSmartPointer() { BSPointerHandleSmartPointer_scalar_deleting_dtor_TESObjectREFR(this, 0); }
    TESObjectREFR* pointer;
};

template <class T>
class DeferredValue {
public:
    DeferredValue() : present(false) {}
    ~DeferredValue() { Clear(); }

    T& Get() { return *reinterpret_cast<T*>(&storage); }

    void Set(const T& value)
    {
        if (present) {
            Get() = value;
        } else {
            new (&storage) T(value);
            present = true;
        }
    }

    void Clear()
    {
        if (present) {
            Get().~T();
            present = false;
        }
    }

    typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
    bool present;
};

template <class T, class Evaluate>
struct Deferred {
    typedef Evaluate Capture;

    explicit Deferred(const Evaluate& function) : evaluate(function) {}

    template <class A, class B>
    Deferred(const A& a, const B& b) : evaluate(a, b) {}

    DeferredValue<T> value;
    Evaluate evaluate;

    const T& Get()
    {
        if (!value.present) {
            value.Set(evaluate());
        }
        return value.Get();
    }
};

template <class T, class Evaluate>
struct OneShotQuery {
    typedef Evaluate Capture;
    explicit OneShotQuery(const Evaluate& function) : evaluated(false), evaluate(function) {}

    T result;
    bool evaluated;
    Evaluate evaluate;
};

typedef OneShotQuery<bool, struct ClearOldTargetCapture> OldTargetQuery;

struct RefHandle {
    uint32_t id;
};

template <class T>
struct EventData {
    DeferredValue<T> data;
    bool changed;
};

struct ModelCapture {
    HUDTargetHealthModel* model;
};

typedef Deferred<EventData<RefHandle>, ModelCapture> RefEvent;
typedef Deferred<EventData<float>, ModelCapture> HealthEvent;
typedef Deferred<bool, ModelCapture> ModelTest;

struct RefEventCapture { RefEvent* event; };
typedef Deferred<bool, RefEventCapture> RefEventTest;
typedef Deferred<RefHandle, RefEventCapture> EventHandle;

struct VATSReleasedCapture {
    HUDTargetHealthModel* model;
    RefEvent* vatsEvent;
};
typedef Deferred<bool, VATSReleasedCapture> VATSReleasedTest;

struct AutoAimClearedCapture {
    HUDTargetHealthModel* model;
    RefEventTest* autoAimChanged;
    RefEventTest* autoAimHasHandle;
};
typedef Deferred<bool, AutoAimClearedCapture> AutoAimClearedTest;

struct ClearOldTargetCapture {
    HUDTargetHealthModel* model;
    ModelTest* graceExpired;
    VATSReleasedTest* vatsReleased;
    bool operator()() const;
};

struct EventHandleCapture { EventHandle* handle; };
typedef Deferred<EventSmartPointer, EventHandleCapture> EventRef;
typedef Deferred<NiPointer<TESObjectREFR>, EventHandleCapture> ActivationRef;

struct EventRefCapture {
    RefEvent* event;
    EventRef* ref;
};
typedef Deferred<bool, EventRefCapture> EventRefTest;

struct PickRefCapture { ActivationRef* ref; };
typedef Deferred<Actor*, PickRefCapture> PickActor;

struct PickActorCapture { PickActor* actor; };
typedef Deferred<bool, PickActorCapture> PickActorTest;

struct CommandedActorCapture {};
typedef Deferred<Actor*, CommandedActorCapture> CommandedActor;

struct PickMatchesCommandCapture {
    PickActor* actor;
    CommandedActor* commandedActor;
};
typedef Deferred<bool, PickMatchesCommandCapture> PickMatchesCommandTest;

struct PickCommandAvailabilityCapture {
    PickMatchesCommandTest* matchesCommand;
    PickActorTest* actorIsCommandable;
    PickActorTest* actorCanDoFavor;
};
typedef Deferred<bool, PickCommandAvailabilityCapture> PickCommandAvailabilityTest;

struct PickCommandTargetCapture {
    PickCommandAvailabilityTest* commandAvailable;
    PickActorTest* actorIsOrderTarget;
};
typedef Deferred<bool, PickCommandTargetCapture> PickCommandTargetTest;

struct ActivationPickCapture {
    RefEvent* event;
    ActivationRef* ref;
    PickCommandTargetTest* commandTarget;
};
typedef Deferred<bool, ActivationPickCapture> ActivationPickTest;

enum TargetSource {
    kVATS,
    kAutoAim,
    kActivationPick,
    kNoTarget
};

struct CandidateSourceCapture {
    EventRefTest* validVATS;
    EventRefTest* validAutoAim;
    ActivationPickTest* validActivationPick;
    EventRef* autoAimRef;
    ActivationRef* activationRef;
    TargetSource operator()() const;
};

struct CandidateSourceEvaluator {
    const CandidateSourceCapture* source;
    TargetSource operator()() const { return (*source)(); }
};
typedef Deferred<TargetSource, CandidateSourceEvaluator> CandidateSource;

struct PreferCandidateCapture {
    CandidateSource* candidate;
    HUDTargetHealthModel* model;
    bool operator()() const;
};
typedef Deferred<bool, PreferCandidateCapture> PreferCandidateTest;

struct CandidateHandleCapture {
    CandidateSource* source;
    EventHandle* vats;
    EventHandle* autoAim;
    EventHandle* activation;
};

struct ReplaceTargetCapture {
    PreferCandidateTest* preferCandidate;
    HUDTargetHealthModel* model;
    CandidateHandleCapture* handle;
    bool operator()() const;
};
typedef Deferred<bool, ReplaceTargetCapture> ReplaceTargetTest;

typedef Deferred<NiPointer<TESObjectREFR>, ModelCapture> SelectedRef;
struct SelectedRefCapture {
    SelectedRef* ref;
    Actor* operator()() const;
};
typedef Deferred<Actor*, SelectedRefCapture> SelectedActor;

struct SelectedActorCapture { SelectedActor* actor; };
typedef Deferred<bool, SelectedActorCapture> SelectedActorTest;
typedef Deferred<BSFixedString, SelectedActorCapture> SelectedName;

struct SelectedAngleCapture {
    HUDTargetHealthModel* model;
    SelectedActor* actor;
};
typedef Deferred<int, SelectedAngleCapture> SelectedAngle;
struct AngleCapture { SelectedAngle* angle; };
typedef Deferred<bool, AngleCapture> AngleTest;

struct CrosshairCapture {};
typedef Deferred<RefHandle, CrosshairCapture> CrosshairHandle;
typedef Deferred<NiAVObject*, SelectedActorCapture> SelectedNode;

struct SelectedNodeTestCapture {
    CrosshairHandle* crosshairHandle;
    HUDTargetHealthModel* model;
    SelectedNode* node;
};
typedef Deferred<bool, SelectedNodeTestCapture> SelectedNodeTest;

struct VisibilityTarget {
    HUDTargetHealthModel* model;
    SelectedActor* actor;
    ModelTest* vatsSelected;
    SelectedActorTest* actorIsDead;
};

struct VisibilityPredicates {
    AngleTest* outsideAngle;
    SelectedNodeTest* interactionNode;
    SelectedActorTest* inCombat;
    ActivationPickTest* validActivationPick;
};

struct ShowTargetCapture {
    ShowTargetCapture(const VisibilityTarget& givenTarget, const VisibilityPredicates& givenPredicates)
        : target(givenTarget), predicates(givenPredicates)
    {}

    VisibilityTarget target;
    VisibilityPredicates predicates;

    bool operator()() const;
};
typedef Deferred<bool, ShowTargetCapture> ShowTargetTest;

struct RecomputeHostilityCapture {
    HUDTargetHealthModel* model;
    ReplaceTargetTest* targetChanged;
    PreferCandidateTest* preferCandidate;
    SelectedActorTest* actorIsDead;
};
typedef Deferred<bool, RecomputeHostilityCapture> RecomputeHostilityTest;

struct HostilityCapture {
    ModelTest* vatsSelected;
    SelectedActorTest* hostileToPlayer;
    SelectedActorTest* inCombat;
};
typedef Deferred<bool, HostilityCapture> Hostility;

struct DisplayHostilityCapture {
    RecomputeHostilityTest* recomputeHostility;
    Hostility* hostility;
    HUDTargetHealthModel* model;
    bool operator()() const;
};

struct ActorHealthCapture {
    SelectedActorTest* actorIsDead;
    SelectedActor* actor;
};
typedef Deferred<float, ActorHealthCapture> ActorHealth;
struct ScaledHealthCapture { ActorHealth* health; };
typedef Deferred<float, ScaledHealthCapture> ScaledHealth;

struct HealthEventCapture { HealthEvent* event; };
typedef Deferred<float, HealthEventCapture> ForcedHealth;
typedef Deferred<bool, HealthEventCapture> ForcedHealthPresent;

struct UseForcedHealthCapture {
    ModelTest* vatsSelected;
    ForcedHealthPresent* forcedHealthPresent;
};
typedef Deferred<bool, UseForcedHealthCapture> UseForcedHealthTest;

struct DisplayHealthCapture {
    UseForcedHealthTest* useForcedHealth;
    ForcedHealth* forcedHealth;
    ScaledHealth* scaledHealth;
    float operator()() const;
};

struct ActualHealthCapture {
    UseForcedHealthTest* useForcedHealth;
    ScaledHealth* scaledHealth;
    float operator()() const;
};

struct ClearGraceCapture {
    ShowTargetTest* showTarget;
    ModelTest* vatsSelected;
    HUDTargetHealthModel* model;
    EventRefTest* validAutoAim;
    RefEventTest* autoAimChanged;
    bool operator()() const;
};
typedef Deferred<bool, ClearGraceCapture> ClearGraceTest;

struct RestartGraceCapture {
    ClearGraceTest* clearGrace;
    PreferCandidateTest* preferCandidate;
    AutoAimClearedTest* autoAimCleared;
    bool operator()() const;
};

extern bool HUDTargetHealthModel_lambda_165293f3_operator_call(const ClearOldTargetCapture*);
extern TargetSource HUDTargetHealthModel_lambda_80ecd673_operator_call(const CandidateSourceCapture*);
extern bool HUDTargetHealthModel_lambda_fc4892b8_operator_call(const ReplaceTargetCapture*);
extern bool HUDTargetHealthModel_lambda_52100ce3_operator_call(const RestartGraceCapture*);
extern bool HUDTargetHealthModel_lambda_ede42fd1_operator_call(const ClearGraceCapture*);
extern bool HUDTargetHealthModel_lambda_5dbb9043_operator_call(const ShowTargetCapture*);
extern const BSFixedString& BSTCachedCalculation_lambda_db3130bb_operator_call(SelectedName*);
extern float HUDTargetHealthModel_lambda_d21961f4_operator_call(const DisplayHealthCapture*);
extern float HUDTargetHealthModel_lambda_3d413924_operator_call(const ActualHealthCapture*);
extern bool HUDTargetHealthModel_lambda_f736af1e_operator_call(const DisplayHostilityCapture*);
extern const NiPointer<TESObjectREFR>& BSTCachedCalculation_lambda_bf069a7c_operator_call(SelectedRef*);
extern Actor* GetAsActor_TESForm(TESObjectREFR*);
extern bool HUDTargetHealthModel_lambda_c802a36f_operator_call(const SelectedActorCapture*);
extern uint64_t appTimer_uiLastTime;
extern SettingT<GameSettingCollection> iEnemyHealthDisplayTime;

inline bool ClearOldTargetCapture::operator()() const { return HUDTargetHealthModel_lambda_165293f3_operator_call(this); }
inline TargetSource CandidateSourceCapture::operator()() const { return HUDTargetHealthModel_lambda_80ecd673_operator_call(this); }
inline bool ReplaceTargetCapture::operator()() const { return HUDTargetHealthModel_lambda_fc4892b8_operator_call(this); }
inline Actor* SelectedRefCapture::operator()() const { return GetAsActor_TESForm(BSTCachedCalculation_lambda_bf069a7c_operator_call(ref).pointer); }
inline bool ShowTargetCapture::operator()() const { return HUDTargetHealthModel_lambda_5dbb9043_operator_call(this); }
inline bool DisplayHostilityCapture::operator()() const { return HUDTargetHealthModel_lambda_f736af1e_operator_call(this); }
inline float DisplayHealthCapture::operator()() const { return HUDTargetHealthModel_lambda_d21961f4_operator_call(this); }
inline float ActualHealthCapture::operator()() const { return HUDTargetHealthModel_lambda_3d413924_operator_call(this); }
inline bool ClearGraceCapture::operator()() const { return HUDTargetHealthModel_lambda_ede42fd1_operator_call(this); }
inline bool RestartGraceCapture::operator()() const { return HUDTargetHealthModel_lambda_52100ce3_operator_call(this); }

class HUDTargetHealthModel {
public:
    void UpdateHUDModel();

private:
    friend struct PreferCandidateCapture;
    unsigned char targetEventSinks[0x80];
    uint64_t graceStart;
    uint64_t graceEnd;
    bool graceActive;
    unsigned char gracePadding[7];
    DeferredValue<RefHandle> target;
    TargetSource targetSource;
    BSTValueEventSource<HUDEnemyHealthDisplayEvent> displayEvent;
};

inline bool PreferCandidateCapture::operator()() const { return candidate->Get() <= model->targetSource; }

#define DEFER(Type, name, ...) const Type::Capture name##Capture = { __VA_ARGS__ }; Type name(name##Capture)

// src: PC_PDB_2019 0x140ad9b30
void HUDTargetHealthModel::UpdateHUDModel()
{
    DEFER(ModelTest, currentHealthTargetExpired, this);
    DEFER(RefEvent, copyVatsEvent, this);
    DEFER(VATSReleasedTest, vatsTargetCleared, this, &copyVatsEvent);
    DEFER(RefEvent, copyAutoAimEvent, this);
    DEFER(RefEventTest, receivedAutoAimEvent, &copyAutoAimEvent);
    DEFER(RefEventTest, haveAutoAimHandle, &copyAutoAimEvent);
    DEFER(AutoAimClearedTest, autoAimTargetCleared, this, &receivedAutoAimEvent, &haveAutoAimHandle);
    DEFER(OldTargetQuery, clearCurrentHealthTarget, this, &currentHealthTargetExpired, &vatsTargetCleared);
    if (clearCurrentHealthTarget.evaluate()) {
        target.Clear();
        targetSource = kNoTarget;
        graceActive = false;
    }

    DEFER(RefEvent, copyActivateEvent, this);
    DEFER(EventHandle, hVatsTarget, &copyVatsEvent);
    DEFER(EventHandle, hAutoAimTarget, &copyAutoAimEvent);
    DEFER(EventHandle, hActivateTarget, &copyActivateEvent);
    DEFER(EventRef, spVatsTarget, &hVatsTarget);
    DEFER(EventRef, spAutoAimTarget, &hAutoAimTarget);
    DEFER(ActivationRef, spActivateTarget, &hActivateTarget);
    DEFER(EventRefTest, hasVatsTarget, &copyVatsEvent, &spVatsTarget);
    DEFER(EventRefTest, hasAutoAimTarget, &copyAutoAimEvent, &spAutoAimTarget);
    DEFER(PickActor, pickRefActor, &spActivateTarget);
    DEFER(PickActorTest, pickRefActorIsTeammate, &pickRefActor);
    DEFER(CommandedActor, actorDoingPlayerCommand);
    DEFER(PickMatchesCommandTest, targetIsActorDoingPlayerCommand, &pickRefActor, &actorDoingPlayerCommand);
    DEFER(PickActorTest, targetActorCanDoFavor, &pickRefActor);
    DEFER(PickActorTest, targetIsEssentialDown, &pickRefActor);
    DEFER(PickCommandAvailabilityTest, validPickRefActor, &targetIsActorDoingPlayerCommand, &pickRefActorIsTeammate,
          &targetActorCanDoFavor);
    DEFER(PickCommandTargetTest, allowPickRefTarget, &validPickRefActor, &targetIsEssentialDown);
    DEFER(ActivationPickTest, hasActivateTarget, &copyActivateEvent, &spActivateTarget, &allowPickRefTarget);

    const CandidateSourceCapture nextTargetTypeCandidate = {
        &hasVatsTarget, &hasAutoAimTarget, &hasActivateTarget, &spAutoAimTarget, &spActivateTarget
    };
    DEFER(CandidateSource, nextPossibleType, &nextTargetTypeCandidate);
    DEFER(PreferCandidateTest, updateHealthTarget, &nextPossibleType, this);
    CandidateHandleCapture getNextHealthTarget = { &nextPossibleType, &hVatsTarget, &hAutoAimTarget, &hActivateTarget };
    if (updateHealthTarget.Get()) {
        targetSource = nextPossibleType.Get();
    }

    DEFER(ReplaceTargetTest, healthTargetChanged, &updateHealthTarget, this, &getNextHealthTarget);
    healthTargetChanged.Get();

    DEFER(SelectedRef, spCurrentHealthTarget, this);
    DEFER(SelectedActor, pactor, &spCurrentHealthTarget);
    DEFER(SelectedActorTest, inCombat, &pactor);
    DEFER(SelectedActorTest, isHostileToPlayer, &pactor);
    DEFER(SelectedActorTest, isDead, &pactor);
    DEFER(SelectedAngle, angleToPlayer_Degrees, this, &pactor);
    DEFER(AngleTest, playerTurnedAway, &angleToPlayer_Degrees);
    DEFER(CrosshairHandle, currentSpeaker);
    DEFER(SelectedNode, currentScene, &pactor);
    DEFER(SelectedNodeTest, isSpeechTarget, &currentSpeaker, this, &currentScene);
    DEFER(ModelTest, isVatsTarget, this);
    const VisibilityTarget visibilityTarget = { this, &pactor, &isVatsTarget, &isDead };
    const VisibilityPredicates visibilityPredicates = { &playerTurnedAway, &isSpeechTarget, &inCombat, &hasActivateTarget };
    ShowTargetTest enableWidget(visibilityTarget, visibilityPredicates);
    DEFER(SelectedName, nextTargetName, &pactor);
    DEFER(RecomputeHostilityTest, evaluateColor, this, &healthTargetChanged, &updateHealthTarget, &isDead);
    DEFER(Hostility, calculateColor, &isVatsTarget, &isHostileToPlayer, &inCombat);
    typedef OneShotQuery<bool, DisplayHostilityCapture> HostilityQuery;
    DEFER(HostilityQuery, nextColor, &evaluateColor, &calculateColor, this);
    DEFER(ActorHealth, healthActorValuePercentage, &isDead, &pactor);
    DEFER(ScaledHealth, calculatedEnemyHealth, &healthActorValuePercentage);
    DEFER(HealthEvent, copyForcedHealthEvent, this);
    DEFER(ForcedHealth, forcedHealthPercent, &copyForcedHealthEvent);
    DEFER(ForcedHealthPresent, hasForcedHealthPercent, &copyForcedHealthEvent);
    DEFER(UseForcedHealthTest, useForcedHealth, &isVatsTarget, &hasForcedHealthPercent);
    typedef OneShotQuery<float, DisplayHealthCapture> DisplayHealthQuery;
    typedef OneShotQuery<float, ActualHealthCapture> ActualHealthQuery;
    DEFER(DisplayHealthQuery, nextEnemyHealth, &useForcedHealth, &forcedHealthPercent, &calculatedEnemyHealth);
    DEFER(ActualHealthQuery, nextBackgroundHealth, &useForcedHealth, &calculatedEnemyHealth);

    DEFER(ClearGraceTest, deactivateTimer, &enableWidget, &isVatsTarget, this, &hasAutoAimTarget, &receivedAutoAimEvent);
    typedef OneShotQuery<bool, RestartGraceCapture> RestartGraceQuery;
    DEFER(RestartGraceQuery, refreshTimer, &deactivateTimer, &updateHealthTarget, &autoAimTargetCleared);
    if (refreshTimer.evaluate()) {
        const uint64_t start = appTimer_uiLastTime;
        const uint32_t duration = static_cast<uint32_t>(iEnemyHealthDisplayTime.uValue.i);
        graceStart = start;
        graceEnd = appTimer_uiLastTime + duration;
        graceActive = true;
    } else if (graceActive && deactivateTimer.Get()) {
        graceActive = false;
    }

    typedef OneShotQuery<bool, SelectedActorCapture> HighLevelQuery;
    DEFER(HighLevelQuery, showSkullIcon, &pactor);
    if (enableWidget.Get()) {
        HUDEnemyHealthDisplayData nextHealthData;
        nextHealthData.name = BSTCachedCalculation_lambda_db3130bb_operator_call(&nextTargetName);
        nextHealthData.healthPercent = nextEnemyHealth.evaluate();
        nextHealthData.actualHealthPercent = nextBackgroundHealth.evaluate();
        nextHealthData.hostile = nextColor.evaluate();
        nextHealthData.legendary = ActorUtils::IsLegendaryNPC(*pactor.Get());
        nextHealthData.highLevel = HUDTargetHealthModel_lambda_c802a36f_operator_call(&showSkullIcon.evaluate);
        displayEvent.SetValueIfDifferent(nextHealthData);
    } else {
        target.Clear();
        targetSource = kNoTarget;
        displayEvent.ClearValueIfHasValue();
    }
}

#undef DEFER
}   // namespace ns_HUDTargetHealthModel_UpdateHUDModel
#pragma pop_macro("DEFER")

// @f4 0x140adac60  game/interface/hud/HUDTargetHealthModel.cpp:129
namespace ns_HUDTargetHealthModel_lambda_ba986178_operator_call {
template <uint32_t A, uint32_t B> class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandleValue;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    H m_Handle;
};



template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class T> class BSTOptional
{
public:
    bool HasValue() const { return bHasValue; }
    T& GetValue() { return Value; }
    BSTOptional& operator=(const T& arValue)
    {
        if (bHasValue)
            Value = arValue;
        else
        {
            new (&Value) T(arValue);
            bHasValue = true;
        }
        return *this;
    }

    T Value;
    bool bHasValue;
};

// BSTCachedCalculation<<lambda_c5b5acc74751226b440a3634d1a93d8b> > (lambda type, not bindable)
class CachedTarget
{
public:
    const ObjectRefHandle& BSTCachedCalculation_lambda_c5b5acc7_operator_call();
};

// the cached calculation's lambda: captures the other cached calculation by reference
struct HandleCalc
{
    CachedTarget& rTarget;
    ObjectRefHandle operator()() const { return rTarget.BSTCachedCalculation_lambda_c5b5acc7_operator_call(); }
};

template <class F> class BSTCachedCalculation
{
public:
    ObjectRefHandle& operator()()
    {
        if (!cachedValue.HasValue())
            cachedValue = calculate();
        return cachedValue.GetValue();
    }

    BSTOptional<ObjectRefHandle> cachedValue;
    F calculate;
};

struct Closure
{
    NiPointer<TESObjectREFR> HUDTargetHealthModel_lambda_ba986178_operator_call() const;
    BSTCachedCalculation<HandleCalc>& rCachedHandle;
};

// <lambda_ba98617837fa1a780a8bad2ae1e3d4b8>::operator() (HUDTargetHealthModel.cpp; lambda closure stand-in)
NiPointer<TESObjectREFR> Closure::HUDTargetHealthModel_lambda_ba986178_operator_call() const
{
    ObjectRefHandle& hRef = rCachedHandle();
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
    return spRef;
}
}   // namespace ns_HUDTargetHealthModel_lambda_ba986178_operator_call

// @f4 0x140ade770  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_ab606b13_operator_call {
// src: PC_PDB_2019 0x140ade770

template <class T>
struct BSTOptional {
    BSTOptional() : m_hasValue(false) {}
    BSTOptional(const BSTOptional& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional& operator=(const BSTOptional& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData {
    EventData(const BSTOptional<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional<uint32_t> m_opt;
    bool m_dirty;
};

struct EventSource {
    uint64_t m_unk00;
    BSTOptional<uint32_t> m_opt;
    bool m_dirty;
    char m_pad11[3];
    BSSpinLock m_lock;

    EventData ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData out(m_opt);
        out.m_dirty = m_dirty;
        m_dirty = false;
        return out;
    }
};

class EventSink {
public:
    const BSTOptional<EventData>& GetEventData();

    BSTOptional<EventData> m_data;
    EventSource* m_source;
};

const BSTOptional<EventData>& EventSink::GetEventData() {
    if (!m_data.m_hasValue) {
        EventData tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace ns_BSTCachedCalculation_lambda_ab606b13_operator_call

// @f4 0x140ade860  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_b43d9181_operator_call {
// src: PC_PDB_2019 0x140ade860

template <class T>
struct BSTOptional {
    BSTOptional() : m_hasValue(false) {}
    BSTOptional(const BSTOptional& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional& operator=(const BSTOptional& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData {
    EventData(const BSTOptional<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional<uint32_t> m_opt;
    bool m_dirty;
};

struct EventSource {
    char m_unk00[0x28];
    BSTOptional<uint32_t> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData out(m_opt);
        out.m_dirty = m_dirty;
        m_dirty = false;
        return out;
    }
};

class EventSink {
public:
    const BSTOptional<EventData>& GetEventData();

    BSTOptional<EventData> m_data;
    EventSource* m_source;
};

const BSTOptional<EventData>& EventSink::GetEventData() {
    if (!m_data.m_hasValue) {
        EventData tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace ns_BSTCachedCalculation_lambda_b43d9181_operator_call

// @f4 0x140aded30  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_c5b5acc7_operator_call {
// src: PC_PDB_2019 0x140aded30

template <class T>
struct BSTOptional {
    BSTOptional() : m_hasValue(false) {}
    BSTOptional(const BSTOptional& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional& operator=(const BSTOptional& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData {
    EventData(const BSTOptional<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional<uint32_t> m_opt;
    bool m_dirty;
};

struct EventSource {
    char m_unk00[0x48];
    BSTOptional<uint32_t> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData out(m_opt);
        out.m_dirty = m_dirty;
        m_dirty = false;
        return out;
    }
};

class EventSink {
public:
    const BSTOptional<EventData>& GetEventData();

    BSTOptional<EventData> m_data;
    EventSource* m_source;
};

const BSTOptional<EventData>& EventSink::GetEventData() {
    if (!m_data.m_hasValue) {
        EventData tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace ns_BSTCachedCalculation_lambda_c5b5acc7_operator_call

// @f4 0x140adeec0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_d2ce6ae4_operator_call {
// src: PC_PDB_2019 0x140adeec0

template <class T>
struct BSTOptional {
    BSTOptional() : m_hasValue(false) {}
    BSTOptional(const BSTOptional& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional& operator=(const BSTOptional& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData {
    EventData(const BSTOptional<float>& opt)
        : m_opt(opt) {}

    BSTOptional<float> m_opt;
    bool m_dirty;
};

struct EventSource {
    char m_unk00[0x68];
    BSTOptional<float> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData out(m_opt);
        out.m_dirty = m_dirty;

        return out;
    }
};

class EventSink {
public:
    const BSTOptional<EventData>& GetEventData();

    BSTOptional<EventData> m_data;
    EventSource* m_source;
};

const BSTOptional<EventData>& EventSink::GetEventData() {
    if (!m_data.m_hasValue) {
        EventData tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace ns_BSTCachedCalculation_lambda_d2ce6ae4_operator_call

// @f4 0x142a81c20  game/interface/hud/HUDTargetHealthModel.cpp:36
namespace ns_init_iEnemyHealthDisplayAngle {
// src: PC_PDB_2019 0x142a81c20: iEnemyHealthDisplayAngle. One definition, two functions: its dynamic initializer 0x142a81c20 and its atexit
// destructor 0x142bcb3c0.
SettingT<GameSettingCollection> iEnemyHealthDisplayAngle("iEnemyHealthDisplayAngle:Interface", 90);
}   // namespace ns_init_iEnemyHealthDisplayAngle

// @f4 0x142a81c80  game/interface/hud/HUDTargetHealthModel.cpp:37
namespace ns_init_iEnemyHealthDisplayTime {
// src: PC_PDB_2019 0x142a81c80: iEnemyHealthDisplayTime. One definition, two functions: its dynamic initializer 0x142a81c80 and its atexit
// destructor 0x142bcb400.
SettingT<GameSettingCollection> iEnemyHealthDisplayTime("iEnemyHealthDisplayTime:Interface", 2000);
}   // namespace ns_init_iEnemyHealthDisplayTime

// @f4 0x142bcb3c0
namespace ns_atexit_iEnemyHealthDisplayAngle {
// src: PC_PDB_2019 0x142a81c20: iEnemyHealthDisplayAngle. One definition, two functions: its dynamic initializer 0x142a81c20 and its atexit
// destructor 0x142bcb3c0.
SettingT<GameSettingCollection> iEnemyHealthDisplayAngle("iEnemyHealthDisplayAngle:Interface", 90);
}   // namespace ns_atexit_iEnemyHealthDisplayAngle

// @f4 0x142bcb400
// src: PC_PDB_2019 0x142a81c80: iEnemyHealthDisplayTime. One definition, two functions: its dynamic initializer 0x142a81c80 and its atexit
// destructor 0x142bcb400.
SettingT<GameSettingCollection> iEnemyHealthDisplayTime("iEnemyHealthDisplayTime:Interface", 2000);
