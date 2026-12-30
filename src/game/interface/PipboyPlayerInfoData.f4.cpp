// Functions of game/interface/PipboyPlayerInfoData in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "ActorValue.h"
#include "BSReadWriteLock.h"
#include <new>
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "TESForm.h"
#include "shared/TESObjectWEAP.h"
#include "types/Calendar.h"
#include "types/PerkPointIncreaseEvent.h"
#include "shared/PipboyDataGroup.h"
#include "types/BGSInventoryItem.h"
#include "types/PipboyThrottleManager.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"

// @f4 0x140c3af30  game/interface/PipboyPlayerInfoData.cpp:124
namespace ns_PipboyPlayerInfoData_Populate {
class TBO_InstanceData;

// callees that are members of kit classes without a declaration there, or free functions (PC_PDB_2019 names)
extern void BSTEventSource_ActorValueEvents_ActorValueChangedEvent_RegisterSink(void *self, void *pSink);            // BSTEventSource<ActorValueEvents::ActorValueChangedEvent>::RegisterSink
extern void BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_RegisterSink(void *self, void *pSink);            // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>::RegisterSink
extern void BSTEventSource_PerkPointIncreaseEvent_RegisterSink(void *self, void *pSink);            // BSTEventSource<PerkPointIncreaseEvent>::RegisterSink
extern void BSTEventSource_ActorEquipManagerEvent_Event_RegisterSink(void *self, void *pSink);            // BSTEventSource<ActorEquipManagerEvent::Event>::RegisterSink
extern void TESObjectREFR_RegisterInventoryEventSink(TESObjectREFR *self, void *apSink);  // TESObjectREFR::RegisterInventoryEventSink
extern void LevelIncrease_RegisterSink(void *apSink);                       // LevelIncrease::UnregisterSink (PDB name)
extern void SPECIALMenuEvent_RegisterSink(void *apSink);                       // SPECIALMenuEvent::UnregisterSink (PDB name)
extern void HourPassed_RegisterSink(void *apSink);                       // HourPassed::UnregisterSink (PDB name)
extern void BGSInventoryItemEvent_RegisterSink(void *apSink);                       // BGSInventoryItemEvent::UnregisterSink (PDB name)
extern void PlayerActiveEffectChanged_RegisterSink(void *apSink);                       // PlayerActiveEffectChanged::UnregisterSink (PDB name)
extern void PlayerCharacterQuestEvent_RegisterSink(void *apSink);                       // PlayerCharacterQuestEvent::UnregisterSink (PDB name)
extern void PlayerDifficultySettingChanged_RegisterSink(void *apSink);                       // PlayerDifficultySettingChanged::UnregisterSink (PDB name)
extern unsigned int TESObjectREFR_GetGoldAmount(const TESObjectREFR *self);  // TESObjectREFR::GetGoldAmount
extern unsigned short Actor_GetLevel(const Actor *self);        // Actor::GetLevel
extern const char *TESObjectREFR_GetBaseFullName(const TESObjectREFR *self);   // TESObjectREFR::GetBaseFullName
extern int Calendar_GetMonth(const Calendar *self);                // Calendar::GetMonth
extern char Calendar_GetDay(const Calendar *self);               // Calendar day of month (the PDB name at this address is unproven)
extern unsigned int Calendar_GetYear(const Calendar *self);       // Calendar::GetYear
extern float Calendar_GetHour(const Calendar *self);              // Calendar::GetHour

extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();   // BSTSingletonImplicit<ActorValue>::QInstance

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;   // BSIntrusiveRefCounted, 0x8
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData *pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
            delete pData;
    }
    TESForm *pObject;                    // 0x0
    TBO_InstanceData *spInstanceData;    // 0x8 (BSTSmartPointer)
};

// Actor's virtual at vftable slot 300 (+0x960); the kit Actor.h has no virtual list to call it by name
inline void ActorVirtual300(Actor *apActor, BGSObjectInstance *apInstance) {
    typedef void (*Slot)(Actor *, BGSObjectInstance *);
    (*reinterpret_cast<Slot **>(apActor))[300](apActor, apInstance);
}

class PlayerCharacter : public Actor {
public:
    void GetInventoryEncumbrance(float &afCurrentEncumbrance, float &afMaxEncumbrance);
    float GetLevelProgressPct(float afProgress) const;

    char afterActor[0xcf1 - 0x490];
    unsigned char _PerkCount;          // 0xcf1
    char afterPerkCount[0xd80 - 0xcf2];
    TESObjectREFR *pWeaponAmmoRef;     // 0xd80
};
extern PlayerCharacter *pPlayer_2;   // PlayerCharacter singleton
// inline, our name: the argument is evaluated before the vftable load, as in the listing (a direct virtual call
// loads the vftable first)
inline float GetValueOf(Actor *apActor, const ActorValueInfo &arInfo) { return apActor->GetActorValue(arInfo); }
// The listing forms player+0x58 (the ActorValueOwner base of Actor) once, with no null test, before both QInstance
// calls of the second value of each pair. A C++ upcast of the pointer or of the dereferenced reference carries a null
// test with this compiler, and the kit ActorValueOwner has no non-virtual member to make the adjusted call through,
// so the base address is formed by offset here.
inline const ActorValueOwner *OwnerOf(const Actor *apActor) {
    return reinterpret_cast<const ActorValueOwner *>(reinterpret_cast<const char *>(apActor) + 0x58);
}
extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;          // Calendar singleton

namespace ActorEquipManagerEvent { struct Event; }
namespace LevelIncrease { struct Event; }
namespace HourPassed { struct Event; }
namespace SPECIALMenuEvent { struct NameChangedEvent; }
struct PlayerUpdateEvent;
namespace BGSInventoryItemEvent { struct Event; }
namespace PlayerActiveEffectChanged { struct Event; }
namespace PlayerCharacterQuestEvent { struct Event; }
namespace PlayerDifficultySettingChanged { struct Event; }

class ActorEquipManager {
public:
    void *singletonBase;
    BSTEventSource<ActorEquipManagerEvent::Event> eventSource;   // 0x8
};
extern ActorEquipManager *BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

namespace BSTGlobalEvent {
    template <class T> class EventSource {
    public:
        EventSource(void *apKillSwitch);
        char singletonBase[0x10];
        BSTEventSource<T> eventSource;   // 0x10
    };
}
extern char *BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;                                               // BSTGlobalEvent singleton
extern BSTGlobalEvent::EventSource<PerkPointIncreaseEvent> *BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent;   // the event source singleton
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_PerkPointIncreaseEvent[];                                              // its storage

// inline registration with a global event source (our name)
inline void RegisterPerkPointIncreaseSink(BSTEventSink<PerkPointIncreaseEvent> *apSink) {
    if (!BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent)
        BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_PerkPointIncreaseEvent) BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    BSTEventSource_PerkPointIncreaseEvent_RegisterSink(&BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent->eventSource, apSink);
}

class BSFixedStringCS {
public:
    explicit BSFixedStringCS(const char *apString);
    ~BSFixedStringCS();
    BSStringPool::Entry *pData;
};

// Stand-in for the VS2012 std::function inside PipboyThrottleSettings (std::function itself is refused by the checker).
struct FuncImplBase {
    virtual FuncImplBase *Copy(void *);
    virtual FuncImplBase *Move(void *);
    virtual bool DoCall();
    virtual const void *TargetType();
    virtual void DeleteThis(bool abDeallocate);
};
struct ThrottleCompare {
    void *Space[3];
    FuncImplBase *pImpl;

    ThrottleCompare() { pImpl = 0; }
    // copy as the VS2012 std::function does: an empty source gives an empty copy, a source held in its own small
    // buffer is copied into this buffer, any other source onto the heap
    void CopyFrom(const ThrottleCompare &arOther) {
        if (arOther.pImpl == 0)
            pImpl = 0;
        else if (arOther.Local())
            pImpl = arOther.pImpl->Copy(&Space);
        else
            pImpl = arOther.pImpl->Copy(0);
    }
    ~ThrottleCompare() { Tidy(); }
    bool Local() const { return pImpl == (void *)&Space; }
    void Tidy() {
        if (pImpl != 0) {
            pImpl->DeleteThis(!Local());
            pImpl = 0;
        }
    }
};
// Our name. A named constant, not a literal at the two constructors: two literal 500.0f arguments merge into
// immediate stores, the listing loads the pool constant into xmm0 at each constructor.
const float fTHROTTLE_MILLISECONDS = 500.0f;
template <class T> struct PipboyThrottleSettings {
    explicit PipboyThrottleSettings(T aThreshold) : fThreshold(aThreshold) {}   // our constructor; the PDB has no record
    T fThreshold;
    ThrottleCompare Compare;
};

class PipboyValue {
public:
    PipboyValue(unsigned __int64 aParent);
    virtual ~PipboyValue();
    static void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }

    unsigned int uiId;
    bool bDirtyGame, bDirtyCompanion;
    PipboyValue *pParent;
};
template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue(T aInitial, PipboyValue *apParent) : PipboyValue(reinterpret_cast<unsigned __int64>(apParent)), Value(aInitial) {}
    T Value;
};
// Layout of PipboyPrimitiveThrottledValue<float> (PC_PDB_2019), as plain data for the constructor body below.
// The constructor is PipboyPrimitiveThrottledValue<float>::PipboyPrimitiveThrottledValue<float> in the PDB; it is
// written as the free function PipboyPrimitiveThrottledValue_float_ctor because the listing only keeps each settings' implementation pointer in
// a register (reloaded after the constructor call) when the compiler can see the constructor body.
extern unsigned __int64 BSPrecisionTimer_GetTimer();   // current timer value (name unproven)
extern float BSPrecisionTimer_fFrequencyMS;   // timer units per millisecond (a global in .data, not a pool constant)
// BSPrecisionTimer (PC_PDB_2019 type name; member and method names are ours). The two fields are zeroed through the
// timer's own method: with direct stores on the outer object the manager store is issued after the vftable stores,
// the listing issues it first.
struct BSPrecisionTimer {
    void Clear() {
        uiStart = 0;
        uiInterval = 0;
    }
    void Start(float afMilliseconds) {
        uiStart = BSPrecisionTimer_GetTimer();
        uiInterval = static_cast<__int64>(BSPrecisionTimer_fFrequencyMS * afMilliseconds);
    }
    unsigned __int64 uiStart;
    unsigned __int64 uiInterval;
};
struct PipboyThrottledFloat {
    void *pVtable;                              // 0x0, PipboyPrimitiveValue<float> part
    unsigned int uiId;
    bool bDirtyGame, bDirtyCompanion;
    PipboyValue *pParent;
    float Value;                                // 0x18
    void *pThrottledVtable;                     // 0x20, the throttled-value base
    PipboyThrottleManager *rManager;            // 0x28
    float LastCleanValue;                       // 0x30
    BSPrecisionTimer LastUpdateTimer;           // 0x38
    PipboyThrottleSettings<float> Settings;     // 0x48
};
extern void *PipboyPrimitiveThrottledValue_float_vftable_PipboyPrimitiveValue[];   // PipboyPrimitiveThrottledValue<float> vftable
extern void *PipboyPrimitiveThrottledValue_float_vftable_IPipboyThrottledValue[];   // its throttled-value base vftable
extern void *PipboyValue_ctor(void *self, PipboyValue *apParent);   // PipboyValue::PipboyValue
extern unsigned int PipboyValue_GetId(void *self);                     // PipboyValue id getter (name unproven)
extern void PipboyThrottleManager_Register(PipboyThrottleManager *self, void *apValue, unsigned int auiId);   // manager registration (name unproven)
// @f4-second-body 0x140c2c0d0
PipboyThrottledFloat *PipboyPrimitiveThrottledValue_float_ctor(PipboyThrottledFloat *self, PipboyThrottleManager &arManager, float aValue,
                                    PipboyValue *apParent, const PipboyThrottleSettings<float> &arSettings) {
    PipboyValue_ctor(self, apParent);
    self->Value = aValue;
    self->rManager = &arManager;
    self->LastCleanValue = aValue;
    self->pVtable = PipboyPrimitiveThrottledValue_float_vftable_PipboyPrimitiveValue;
    self->pThrottledVtable = PipboyPrimitiveThrottledValue_float_vftable_IPipboyThrottledValue;
    self->LastUpdateTimer.Clear();
    self->Settings.fThreshold = arSettings.fThreshold;
    self->Settings.Compare.CopyFrom(arSettings.Compare);
    PipboyThrottleManager_Register(self->rManager, &self->pThrottledVtable, PipboyValue_GetId(self));
    float fThreshold = self->Settings.fThreshold;
    if (fThreshold != -1.0f)
        self->LastUpdateTimer.Start(fThreshold);
    return self;
}
class PipboyArray : public PipboyValue {
public:
    PipboyArray(PipboyValue *apParent);
    char elements[0x80 - 0x18];
};
class PipboyObject : public PipboyValue {
public:
    template <class T> PipboyPrimitiveValue<T> &CreateMember(const BSFixedString &arName, const T &aValue) {
        PipboyPrimitiveValue<T> *pMember = new PipboyPrimitiveValue<T>(aValue, this);
        AddMember(arName, pMember);
        return *pMember;
    }
    // inline, our names: the throttled and the array forms of CreateMember
    template <class T>
    PipboyValue &CreateThrottledMember(const BSFixedString &arName, PipboyThrottleManager &arManager,
                                                            const T &aValue, const PipboyThrottleSettings<T> &arSettings) {
        void *pMemory = PipboyValue::operator new(sizeof(PipboyThrottledFloat));
        PipboyValue *pMember = pMemory ? reinterpret_cast<PipboyValue *>(PipboyPrimitiveThrottledValue_float_ctor(static_cast<PipboyThrottledFloat *>(pMemory), arManager, aValue, this, arSettings)) : 0;
        AddMember(arName, pMember);
        return *pMember;
    }
    PipboyArray &CreateArrayMember(const BSFixedString &arName) {
        PipboyArray *pMember = new PipboyArray(this);
        AddMember(arName, pMember);
        return *pMember;
    }

private:
    void AddMember(const BSFixedString &arName, PipboyValue *apMember);
};
template <> PipboyPrimitiveValue<BSFixedStringCS> &PipboyObject::CreateMember(const BSFixedString &, const BSFixedStringCS &);

extern BSFixedString PipboyPlayerInfoData_CurrentHealthKeySC, PipboyPlayerInfoData_MaxHealthKeySC, PipboyPlayerInfoData_InventoryEncumbranceKeySC, PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC, PipboyPlayerInfoData_GoldKeySC, PipboyPlayerInfoData_PerkPointsKeySC, PipboyPlayerInfoData_ActionPointKeySC,
    PipboyPlayerInfoData_MaxActionPointKeySC, PipboyPlayerInfoData_LevelKeySC, PipboyPlayerInfoData_ExperiencePercentKeySC, PipboyPlayerInfoData_PlayerNameKeySC, PipboyPlayerInfoData_DateMonthKeySC, PipboyPlayerInfoData_DateDayKeySC, PipboyPlayerInfoData_DateYearKeySC, PipboyPlayerInfoData_TimeHourKeySC,
    PipboyPlayerInfoData_TotalDamageKeySC, PipboyPlayerInfoData_TotalResistKeySC, PipboyPlayerInfoData_SlotResistKeySC, PipboyPlayerInfoData_CurrentHPGainKeySC;

class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();
    char groupState[0x80];
    PipboyThrottleManager &rThrottleManager;   // 0x88
    char groupTail[8];
};

class PipboyPlayerInfoData : public PipboyDataGroup,
                             public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                             public BSTEventSink<BGSInventoryListEvent::Event>,
                             public BSTEventSink<ActorEquipManagerEvent::Event>,
                             public BSTEventSink<LevelIncrease::Event>,
                             public BSTEventSink<PerkPointIncreaseEvent>,
                             public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                             public BSTEventSink<HourPassed::Event>,
                             public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,
                             public BSTEventSink<PlayerUpdateEvent>,
                             public BSTEventSink<BGSInventoryItemEvent::Event>,
                             public BSTEventSink<PlayerActiveEffectChanged::Event>,
                             public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                             public BSTEventSink<PlayerDifficultySettingChanged::Event> {
public:
    virtual void Populate(bool);

    PipboyObject &rPlayerInfoObject;   // 0x100

private:
    bool UpdateHPGain();
    void FillWeaponData();
    void FillArmorData();
};

// src: PC_PDB_2019 0x140c3af30
void PipboyPlayerInfoData::Populate(bool) {
    // the kit BSTEventSource.h does not declare RegisterSink: the source is passed as the address of its first member
    // (a member access adjusts the pointer without the null test of a pointer cast, as the game's member call does)
    BSTEventSource_ActorValueEvents_ActorValueChangedEvent_RegisterSink(&pPlayer_2->BSTEventSource<ActorValueEvents::ActorValueChangedEvent>::mLock,
                  static_cast<BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *>(this));
    BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_RegisterSink(&pPlayer_2->BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>::mLock,
                  static_cast<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> *>(this));
    TESObjectREFR_RegisterInventoryEventSink(pPlayer_2, static_cast<BSTEventSink<BGSInventoryListEvent::Event> *>(this));
    if (pPlayer_2->pWeaponAmmoRef)
        TESObjectREFR_RegisterInventoryEventSink(pPlayer_2->pWeaponAmmoRef, static_cast<BSTEventSink<BGSInventoryListEvent::Event> *>(this));
    LevelIncrease_RegisterSink(static_cast<BSTEventSink<LevelIncrease::Event> *>(this));
    RegisterPerkPointIncreaseSink(this);
    SPECIALMenuEvent_RegisterSink(static_cast<BSTEventSink<SPECIALMenuEvent::NameChangedEvent> *>(this));
    BSTEventSource_ActorEquipManagerEvent_Event_RegisterSink(&BSTSingletonSDMBase_pinstanceS_ActorEquipManager->eventSource, static_cast<BSTEventSink<ActorEquipManagerEvent::Event> *>(this));
    HourPassed_RegisterSink(static_cast<BSTEventSink<HourPassed::Event> *>(this));
    BGSInventoryItemEvent_RegisterSink(static_cast<BSTEventSink<BGSInventoryItemEvent::Event> *>(this));
    PlayerActiveEffectChanged_RegisterSink(static_cast<BSTEventSink<PlayerActiveEffectChanged::Event> *>(this));
    PlayerCharacterQuestEvent_RegisterSink(static_cast<BSTEventSink<PlayerCharacterQuestEvent::Event> *>(this));
    PlayerDifficultySettingChanged_RegisterSink(static_cast<BSTEventSink<PlayerDifficultySettingChanged::Event> *>(this));
    {
        BGSObjectInstance emptyInstance(0, 0);
        ActorVirtual300(pPlayer_2, &emptyInstance);
    }

    PipboyThrottleSettings<float> healthThrottleSettings(fTHROTTLE_MILLISECONDS);
    {
        PlayerCharacter *pPlayer = pPlayer_2;   // not a PDB local: the listing loads the player before QInstance
        rPlayerInfoObject.CreateThrottledMember(PipboyPlayerInfoData_CurrentHealthKeySC, rThrottleManager, GetValueOf(pPlayer, *BSTSingletonImplicit_ActorValue_QInstance().pHEALTH), healthThrottleSettings);
    }

    {
        // pOwner, rDamage, rValue are not PDB locals: the listing's order is owner, damage info, value info, calls
        const ActorValueOwner *pOwner = OwnerOf(pPlayer_2);
        const ActorValueInfo &rDamage = *BSTSingletonImplicit_ActorValue_QInstance().pHEALTH;
        const ActorValueInfo &rValue = *BSTSingletonImplicit_ActorValue_QInstance().pHEALTH;
        rPlayerInfoObject.CreateThrottledMember(PipboyPlayerInfoData_MaxHealthKeySC, rThrottleManager, pOwner->GetActorValue(rValue) - pOwner->GetModifier(AVM_DAMAGE, rDamage), healthThrottleSettings);
    }

    float fcurrenc;
    float fmaxenc;
    pPlayer_2->GetInventoryEncumbrance(fcurrenc, fmaxenc);
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_InventoryEncumbranceKeySC, fcurrenc);
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC, fmaxenc);
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_GoldKeySC, static_cast<int>(TESObjectREFR_GetGoldAmount(pPlayer_2)));
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_PerkPointsKeySC, static_cast<unsigned int>(pPlayer_2->_PerkCount));

    PipboyThrottleSettings<float> actionPointsThrottleSettings(fTHROTTLE_MILLISECONDS);
    {
        PlayerCharacter *pPlayer = pPlayer_2;   // not a PDB local: the listing loads the player before QInstance
        rPlayerInfoObject.CreateThrottledMember(PipboyPlayerInfoData_ActionPointKeySC, rThrottleManager, GetValueOf(pPlayer, *BSTSingletonImplicit_ActorValue_QInstance().pACTION_POINTS), actionPointsThrottleSettings);
    }

    {
        // pOwner, rDamage, rValue are not PDB locals: the listing's order is owner, damage info, value info, calls
        const ActorValueOwner *pOwner = OwnerOf(pPlayer_2);
        const ActorValueInfo &rDamage = *BSTSingletonImplicit_ActorValue_QInstance().pACTION_POINTS;
        const ActorValueInfo &rValue = *BSTSingletonImplicit_ActorValue_QInstance().pACTION_POINTS;
        rPlayerInfoObject.CreateThrottledMember(PipboyPlayerInfoData_MaxActionPointKeySC, rThrottleManager, pOwner->GetActorValue(rValue) - pOwner->GetModifier(AVM_DAMAGE, rDamage), actionPointsThrottleSettings);
    }

    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_LevelKeySC, static_cast<int>(Actor_GetLevel(pPlayer_2)));
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_ExperiencePercentKeySC, pPlayer_2->GetLevelProgressPct(-1.0f));
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_PlayerNameKeySC, BSFixedStringCS(TESObjectREFR_GetBaseFullName(pPlayer_2)));
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_DateMonthKeySC, static_cast<unsigned int>(Calendar_GetMonth(BSTSingletonSDMBase_pinstanceS_Calendar)));
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_DateDayKeySC, Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar));
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_DateYearKeySC, Calendar_GetYear(BSTSingletonSDMBase_pinstanceS_Calendar));
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_TimeHourKeySC, Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar));
    rPlayerInfoObject.CreateMember(PipboyPlayerInfoData_CurrentHPGainKeySC, 0.0f);
    UpdateHPGain();
    rPlayerInfoObject.CreateArrayMember(PipboyPlayerInfoData_TotalDamageKeySC);
    FillWeaponData();
    rPlayerInfoObject.CreateArrayMember(PipboyPlayerInfoData_TotalResistKeySC);
    rPlayerInfoObject.CreateArrayMember(PipboyPlayerInfoData_SlotResistKeySC);
    FillArmorData();
}
}   // namespace ns_PipboyPlayerInfoData_Populate

// @f4 0x140c3c740  game/interface/PipboyPlayerInfoData.cpp:419
namespace ns_PipboyPlayerInfoData_ProcessEvent_PlayerActiveEffectChanged {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// An event source; only its lock and sink array are modelled.  src: RTTI (BSTEventSource)
template <class T>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* apSink);
    void UnregisterSink(BSTEventSink<T>* apSink);

    BSSpinLock SourceLock;
    BSTArrayHeapAllocator SinksAllocator;
    BSTArrayBase Sinks;
};

// The empty singleton base.  src: PC_PDB_2019 (BSTSingletonSDM)
template <class T, class Storage>
struct BSTSingletonSDM {
    uint8_t unk00;
};
struct BSTSingletonSDMOpStaticBuffer;

// Sent when the player is updated.  src: RTTI (PlayerUpdateEvent)
struct PlayerUpdateEvent;

// The owner of the global event sources.  src: PC_PDB_2019 (BSTGlobalEvent)
class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent, BSTSingletonSDMOpStaticBuffer> {
public:
    // Sent to the global event sources when they are to be destroyed.  src: PC_PDB_2019 (BSTGlobalEvent::KillSDMEvent)
    struct KillSDMEvent;

    // The source of the kill events.  src: PC_PDB_2019 (BSTGlobalEvent::KillSDMEventSource)
    class KillSDMEventSource {
    public:
        uint64_t unk00;
    };

    // A global source of one event type.  src: PC_PDB_2019 (BSTGlobalEvent::EventSource<PlayerUpdateEvent>)
    template <class T>
    class EventSource : public BSTEventSink<KillSDMEvent>, public BSTSingletonSDM<EventSource<T>, BSTSingletonSDMOpStaticBuffer> {
    public:
        EventSource(KillSDMEventSource* apKillSource);

        virtual BSEventNotifyControl ProcessEvent(const KillSDMEvent& arEvent, BSTEventSource<KillSDMEvent>* source);

        BSTEventSource<T> Source;
    };

    virtual ~BSTGlobalEvent();

    KillSDMEventSource EventSourceSDMKiller;
};

// The global event owner.
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

// The global PlayerUpdateEvent source, once it is made, and the static buffer it is made in.
extern BSTGlobalEvent::EventSource<PlayerUpdateEvent>* BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_PlayerUpdateEvent[];

// The global PlayerUpdateEvent source, made on first use.
inline BSTGlobalEvent::EventSource<PlayerUpdateEvent>* Unknown_GetPlayerUpdateSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_PlayerUpdateEvent) BSTGlobalEvent::EventSource<PlayerUpdateEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->EventSourceSDMKiller);
    }
    return BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent;
}

// Adds a sink to the global PlayerUpdateEvent source, making the source first if needed.
inline void Unknown_RegisterSink(BSTEventSink<PlayerUpdateEvent>* apSink)
{
    Unknown_GetPlayerUpdateSource()->Source.RegisterSink(apSink);
}

// Removes a sink from the global PlayerUpdateEvent source, if the source exists.
inline void Unknown_UnregisterSink(BSTEventSink<PlayerUpdateEvent>* apSink)
{
    if (BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent->Source.UnregisterSink(apSink);
    }
}

namespace ActorValueEvents {
struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorEquipManagerEvent {
struct Event;
}
namespace LevelIncrease {
struct Event;
}
namespace PerkValueEvents {
struct PerkEntryUpdatedEvent;
}
namespace HourPassed {
struct Event;
}
namespace SPECIALMenuEvent {
struct NameChangedEvent;
}
namespace BGSInventoryItemEvent {
struct Event;
}
namespace PlayerActiveEffectChanged {
struct Event;
}


// The pip-boy's player info data.  src: PC_PDB_2019 (PipboyPlayerInfoData); only the sinks up to this one are modelled
class PipboyPlayerInfoData : public PipboyDataGroup,
                             public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                             public BSTEventSink<BGSInventoryListEvent::Event>,
                             public BSTEventSink<ActorEquipManagerEvent::Event>,
                             public BSTEventSink<LevelIncrease::Event>,
                             public BSTEventSink<PerkPointIncreaseEvent>,
                             public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                             public BSTEventSink<HourPassed::Event>,
                             public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,
                             public BSTEventSink<PlayerUpdateEvent>,
                             public BSTEventSink<BGSInventoryItemEvent::Event>,
                             public BSTEventSink<PlayerActiveEffectChanged::Event> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event&, BSTEventSource<PlayerActiveEffectChanged::Event>*);

private:
    bool UpdateHPGain();
};

// Updates the health gain; while the player gains health the data group listens to the player updates.
// src: PC_PDB_2019 0x140c3c740
BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const PlayerActiveEffectChanged::Event&, BSTEventSource<PlayerActiveEffectChanged::Event>*)
{
    LockDataGroup();
    if (UpdateHPGain()) {
        Unknown_RegisterSink(this);
    } else {
        Unknown_UnregisterSink(this);
    }
    UnlockDataGroup();
    return BSEventNotify_Continue;
}
}   // namespace ns_PipboyPlayerInfoData_ProcessEvent_PlayerActiveEffectChanged

// @f4 0x140c3ca20  game/interface/PipboyPlayerInfoData.cpp:528
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PipboyPlayerInfoData_FillWeaponData {
// PipboyPlayerInfoData::FillWeaponData (0x140c3ca20): rebuilds the Pip-Boy's weapon damage array from the damage
// types of the player's equipped weapons (the unarmed weapon's damage when nothing is equipped).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }
        const T* pItem;
    };

    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class A, class B>
    void emplace_back(A aFirst, B aSecond)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        const unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != (unsigned int)-1)
        {
            T* pItem = static_cast<T*>(data) + uiIndex;
            if (pItem)
            {
                pItem->first = aFirst;
                pItem->second = aSecond;
            }
        }
    }
};


class TESAmmo;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long lRefCount;     // 08
};

template <class T>
class BGSObjectInstanceT
{
public:
    ~BGSObjectInstanceT()
    {
        TBO_InstanceData* p = pInstanceData;
        if (p && !_InterlockedDecrement(&p->lRefCount))
            delete p;
    }

    T* pObject;
    TBO_InstanceData* pInstanceData;
};

class CombatFormulas
{
public:
    static float GetWeaponDisplayDamage(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, const TESAmmo* apAmmo, float afScale);
};

class BGSInventoryItem
{
public:
    class Stack;

    unsigned int GetEquippedStackID() const;
    const Stack* GetStackAt(unsigned int auiIndex) const;

    TESForm* pObject;       // 00
    Stack* pStackData;      // 08
};

bool HasIndexedStackActivity(const void* apItem, unsigned int auiIndex);

class PipboyInventoryData
{
public:
    enum ITEM_ICON_ID
    {
        ITEM_ICON_ID_NONE = 0
    };
    static ITEM_ICON_ID GetItemIconID(TESForm* apObject, const BGSInventoryItem::Stack* apStack);
};

namespace PipboyInventoryUtils
{
    void FillDamageTypeInfo(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack, BSScrapArray<BSTTuple<unsigned int, float> >& arInfo);
}


class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// The visitor ForEach wraps the caller's functor in.
template <class F>
struct InventoryItemVisitor
{
    explicit InventoryItemVisitor(F& arFunctor) : rFunctor(arFunctor) {}
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        rFunctor(arItem);
        return BSContainer::kContinue;
    }
    F& rFunctor;
};

struct CollectDamageInfo;

template <class T>
class BSTInventoryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // ForEach, instantiated for FillWeaponData's functor
    BSContainer::ForEachResult BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b416b61a(InventoryItemVisitor<CollectDamageInfo>& arFunctor) const;
};

class BGSInventoryList
{
public:
    template <class F>
    void ForEachItem(F& arFunctor) const
    {
        InventoryItemVisitor<F> kVisit(arFunctor);
        BSAutoReadLock kLock(const_cast<BSReadWriteLock*>(&kRWLock));
        Items.BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b416b61a(kVisit);
    }

    char cPad00[0x58];
    BSTInventoryArray<BGSInventoryItem> Items;  // 58
    char cPad70[0x78 - 0x70];
    BSReadWriteLock kRWLock;                    // 78
};

class Actor
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;

    char cPad00[0xf8];
    BGSInventoryList* pInventoryList;   // f8
};

class PlayerCharacter : public Actor
{
};
extern PlayerCharacter* pPlayer_2;

extern const float real_3f800000;

class PipboyValue
{
public:
    static void* operator new(unsigned __int64 auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem);

    PipboyValue(PipboyValue* apParent);
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();

    unsigned int uiID;
    bool bDirtyToGame;
    PipboyValue* pParent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(T aValue, PipboyValue* apParent) : PipboyValue(apParent), Value(aValue) {}
    virtual ~PipboyPrimitiveValue();
    virtual void ClearDirtyToGame();

    T Value;    // 18
};

class PipboyPlayerInfoData;

class PipboyArray : public PipboyValue
{
    friend class PipboyPlayerInfoData;

public:
    void Clear();

private:
    void AddElement(PipboyValue* apElement);
};

class PipboyObject : public PipboyValue
{
    friend class PipboyPlayerInfoData;

public:
    PipboyObject(PipboyValue* apParent);

    template <class T>
    T* GetMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetValue(arName, pValue);
        return static_cast<T*>(pValue);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
    char cPad48[0x98 - 0x48];   // the added-member set and the rest

private:
    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
};

class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
    void LockDataGroup();     // LockDataGroup
    void UnlockDataGroup();     // UnlockDataGroup
};

extern BSFixedString PipboyPlayerInfoData_TotalDamageKeySC;     // the weapon damage array
extern BSFixedString PipboyPlayerInfoData_TypeKeySC;     // the damage type
extern BSFixedString PipboyPlayerInfoData_ValueKeySC;     // the damage value

class PipboyPlayerInfoData : public PipboyDataGroup
{
public:
    void FillWeaponData();

    char cPad008[0x100 - 0x08];
    PipboyObject* pPlayerInfoObject;    // 100
};

// Collects the damage types of each equipped weapon.
struct CollectDamageInfo
{
    explicit CollectDamageInfo(BSScrapArray<BSTTuple<unsigned int, float> >& arInfo) : rInfo(arInfo) {}
    void operator()(const BGSInventoryItem& arItem) const
    {
        if (HasIndexedStackActivity(&arItem, 0))
        {
            const BGSInventoryItem::Stack* pStack = arItem.GetStackAt(arItem.GetEquippedStackID());
            const PipboyInventoryData::ITEM_ICON_ID eIcon = PipboyInventoryData::GetItemIconID(arItem.pObject, pStack);
            if ((unsigned int)(eIcon - 0x1e) > 0xa && arItem.pObject->cFormType == 0x2b)
                PipboyInventoryUtils::FillDamageTypeInfo(arItem, pStack, rInfo);
        }
    }
    BSScrapArray<BSTTuple<unsigned int, float> >& rInfo;
};

// src: PC_PDB_2019 0x140c3ca20
void PipboyPlayerInfoData::FillWeaponData()
{
    BSScrapArray<BSTTuple<unsigned int, float> > DamageValuesPerType;
    CollectDamageInfo kCollect(DamageValuesPerType);
    BGSInventoryList* pInventory = pPlayer_2->pInventoryList;
    if (pInventory)
        pInventory->ForEachItem(kCollect);
    if (DamageValuesPerType.size == 0)
    {
        DamageValuesPerType.emplace_back(1u, CombatFormulas::GetWeaponDisplayDamage(pPlayer_2->GetUnarmedWeapon(), 0, real_3f800000));
    }

    LockDataGroup();
    PipboyArray* pArray = pPlayerInfoObject->GetMember<PipboyArray>(PipboyPlayerInfoData_TotalDamageKeySC);
    pArray->Clear();
    for (BSScrapArray<BSTTuple<unsigned int, float> >::const_iterator it = DamageValuesPerType.begin(), itEnd = DamageValuesPerType.end(); it != itEnd; ++it)
    {
        const unsigned int uiType = it->first;
        const float fValue = it->second;
        PipboyObject* pEntry = new PipboyObject(pArray);
        pArray->AddElement(pEntry);
        pEntry->AddMember(PipboyPlayerInfoData_TypeKeySC, new PipboyPrimitiveValue<unsigned int>(uiType, pEntry));
        pEntry->AddMember(PipboyPlayerInfoData_ValueKeySC, new PipboyPrimitiveValue<float>(fValue, pEntry));
    }
    UnlockDataGroup();
}
}   // namespace ns_PipboyPlayerInfoData_FillWeaponData
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140c3cda0  game/interface/PipboyPlayerInfoData.cpp:455
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PipboyPlayerInfoData_FillArmorData {
// PipboyPlayerInfoData::FillArmorData (0x140c3cda0): rebuilds the Pip-Boy armor resistance arrays: the player's total
// value of each damage resistance, and the resistances each body slot's equipped armor gives.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }
        const T* pItem;
    };

    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class A, class B>
    void emplace_back(A aFirst, B aSecond)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        const unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != (unsigned int)-1)
        {
            T* pItem = data + uiIndex;
            if (pItem)
            {
                pItem->first = aFirst;
                pItem->second = aSecond;
            }
        }
    }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};



bool HasIndexedStackActivity(const void* apItem, unsigned int auiIndex);

class ActorValueInfo
{
public:
    char cPad000[0x16c];
    unsigned int uiFlags;       // 16c
    unsigned int eType;         // 170
};

// The actor values that are damage resistances.
struct IsDamageResistance
{
    IsDamageResistance() {}
    bool operator()(const ActorValueInfo* apInfo) const { return apInfo->eType == 4; }
};

// The actor values the interface hides.
struct IsHiddenValue
{
    IsHiddenValue() {}
    bool operator()(const ActorValueInfo* apInfo) const { return ((apInfo->uiFlags >> 1) & 1) != 0; }
};

class TESDataHandler
{
public:
    char cPad000[0x998];
    BSTArray<ActorValueInfo*> ActorValues;   // 998
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;


class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BGSInventoryList
{
public:
    // Visits the items with an active stack until the functor stops.
    template <class F>
    __forceinline void ForEachActiveItem(F& arFunctor) const
    {
        BSAutoReadLock kLock(const_cast<BSReadWriteLock*>(&kRWLock));
        for (BSTArray<BGSInventoryItem>::const_iterator it = Items.begin(), itEnd = Items.end(); it != itEnd; ++it)
        {
            if (HasIndexedStackActivity(&*it, 0))
            {
                if (arFunctor(*it) != BSContainer::kContinue)
                    break;
            }
        }
    }

    char cPad00[0x58];
    BSTArray<BGSInventoryItem> Items;   // 58
    char cPad70[0x78 - 0x70];
    BSReadWriteLock kRWLock;            // 78
};

class Actor
{
public:
    char cPad00[0xf8];
    BGSInventoryList* pInventoryList;   // f8
};

class PlayerCharacter : public Actor
{
};
extern PlayerCharacter* pPlayer_2;

class PipboyValue
{
public:
    static void* operator new(unsigned __int64 auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem);

    PipboyValue(PipboyValue* apParent);
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();

    unsigned int uiID;
    bool bDirtyToGame;
    PipboyValue* pParent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(T aValue, PipboyValue* apParent) : PipboyValue(apParent), Value(aValue) {}
    virtual ~PipboyPrimitiveValue();
    virtual void ClearDirtyToGame();

    T Value;    // 18
};

class PipboyPlayerInfoData;

class PipboyArray : public PipboyValue
{
    friend class PipboyPlayerInfoData;

public:
    PipboyArray(PipboyValue* apParent);
    void Clear();

    char cPad18[0x80 - 0x18];

private:
    void AddElement(PipboyValue* apElement);
};

class PipboyObject : public PipboyValue
{
    friend class PipboyPlayerInfoData;

public:
    PipboyObject(PipboyValue* apParent);

    template <class T>
    T* GetMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetValue(arName, pValue);
        return static_cast<T*>(pValue);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
    char cPad48[0x98 - 0x48];   // the added-member set and the rest

private:
    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
};

class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
    void LockDataGroup();     // LockDataGroup
    void UnlockDataGroup();     // UnlockDataGroup
};

extern BSFixedString PipboyPlayerInfoData_TotalResistKeySC;     // the total resistances array
extern BSFixedString PipboyPlayerInfoData_SlotResistKeySC;     // the per-slot resistances array
extern BSFixedString PipboyPlayerInfoData_TypeKeySC;     // the damage type
extern BSFixedString PipboyPlayerInfoData_ValueKeySC;     // the damage value

typedef BSScrapArray<BSTTuple<unsigned int, float> > ResistInfoArray;

// The guard of FillArmorData's two function-local filters (the statics have no state, so only the guard bits remain).
extern unsigned int S3_PipboyPlayerInfoData;

class PipboyPlayerInfoData : public PipboyDataGroup
{
private:
    void FillArmorData();

public:
    char cPad008[0x100 - 0x08];
    PipboyObject* pPlayerInfoObject;    // 100
};

// Spreads each equipped armor's resistances over the body slots it covers.
struct CollectSlotResistances
{
    explicit CollectSlotResistances(ResistInfoArray (&arSlots)[9]) : rSlots(arSlots) {}
    __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const { return PipboyPlayerInfoData_lambda_f660576b_operator_call(arItem); }
    BSContainer::ForEachResult PipboyPlayerInfoData_lambda_f660576b_operator_call(const BGSInventoryItem& arItem) const;

    ResistInfoArray (&rSlots)[9];
};

// Adds the player's value of each damage resistance to the totals.
struct CollectTotalResistances
{
    explicit CollectTotalResistances(ResistInfoArray& arTotals) : rTotals(arTotals) {}
    __forceinline BSContainer::ForEachResult operator()(const ActorValueInfo* apInfo) const { return PipboyPlayerInfoData_lambda_bb1b755a_operator_call(apInfo); }
    BSContainer::ForEachResult PipboyPlayerInfoData_lambda_bb1b755a_operator_call(const ActorValueInfo* apInfo) const;

    ResistInfoArray& rTotals;
};

// Walks the actor values the first filter accepts and the second rejects, until the functor stops.
template <class Filter1, class Filter2, class F>
__forceinline void ForEachActorValue(const Filter1& arFilter1, const Filter2& arFilter2, F& arFunctor)
{
    const BSTArray<ActorValueInfo*>& rValues = BSTSingletonSDMBase_pinstanceS_TESDataHandler->ActorValues;
    for (BSTArray<ActorValueInfo*>::const_iterator it = rValues.begin(), itEnd = rValues.end(); it != itEnd; ++it)
    {
        const ActorValueInfo* pInfo = *it;
        if (pInfo && arFilter1(pInfo) && !arFilter2(pInfo))
        {
            if (arFunctor(pInfo) == BSContainer::kStop)
                break;
        }
    }
}

// src: PC_PDB_2019 0x140c3cda0
void PipboyPlayerInfoData::FillArmorData()
{
    ResistInfoArray ResistanceValuesPerType;
    ResistInfoArray SlotResistanceValues[9];
    {
        CollectSlotResistances kCollectSlots(SlotResistanceValues);
        BGSInventoryList* pInventory = pPlayer_2->pInventoryList;
        if (pInventory)
            pInventory->ForEachActiveItem(kCollectSlots);
    }
    {
        if (!(S3_PipboyPlayerInfoData & 1))
            S3_PipboyPlayerInfoData |= 1;     // static const IsDamageResistance
        if (!(S3_PipboyPlayerInfoData & 2))
            S3_PipboyPlayerInfoData |= 2;     // static const IsHiddenValue
        const IsDamageResistance kIsResistance;
        const IsHiddenValue kIsHidden;
        CollectTotalResistances kCollectTotals(ResistanceValuesPerType);
        ForEachActorValue(kIsResistance, kIsHidden, kCollectTotals);
    }

    LockDataGroup();
    PipboyArray* pTotalArray = pPlayerInfoObject->GetMember<PipboyArray>(PipboyPlayerInfoData_TotalResistKeySC);
    PipboyArray* pSlotArray = pPlayerInfoObject->GetMember<PipboyArray>(PipboyPlayerInfoData_SlotResistKeySC);
    pTotalArray->Clear();
    pSlotArray->Clear();
    for (ResistInfoArray::const_iterator it = ResistanceValuesPerType.begin(), itEnd = ResistanceValuesPerType.end(); it != itEnd; ++it)
    {
        const unsigned int uiType = it->first;
        const float fValue = it->second;
        PipboyObject* pEntry = new PipboyObject(pTotalArray);
        pTotalArray->AddElement(pEntry);
        pEntry->AddMember(PipboyPlayerInfoData_TypeKeySC, new PipboyPrimitiveValue<unsigned int>(uiType, pEntry));
        pEntry->AddMember(PipboyPlayerInfoData_ValueKeySC, new PipboyPrimitiveValue<float>(fValue, pEntry));
    }
    for (unsigned int i = 0; i < 9; ++i)
    {
        PipboyArray* pSlot = new PipboyArray(pSlotArray);
        pSlotArray->AddElement(pSlot);
        for (ResistInfoArray::const_iterator it = SlotResistanceValues[i].begin(), itEnd = SlotResistanceValues[i].end(); it != itEnd; ++it)
        {
            PipboyObject* pEntry = new PipboyObject(pSlot);
            pSlot->AddElement(pEntry);
            pEntry->AddMember(PipboyPlayerInfoData_TypeKeySC, new PipboyPrimitiveValue<unsigned int>(it->first, pEntry));
            pEntry->AddMember(PipboyPlayerInfoData_ValueKeySC, new PipboyPrimitiveValue<float>(it->second, pEntry));
        }
    }
    UnlockDataGroup();
}
}   // namespace ns_PipboyPlayerInfoData_FillArmorData
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140c3e1d0  shared/tesforms/world/TESObjectREFR.h:1068
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_5cbc311f {
// Under the lock of the object held at +0xF8, the item is handed to that object's list at +0x58.
struct Item;
struct ItemList;

void BSReadWriteLock_LockForRead(BSSpinLock* a_lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* a_lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b416b61a(ItemList* a_list, Item** a_item);

struct ScopedLock
{
	BSSpinLock* m_lock;

	explicit ScopedLock(BSSpinLock* a_lock) : m_lock(a_lock) { BSReadWriteLock_LockForRead(m_lock); }
	~ScopedLock()
	{
		if (m_lock)
			BSReadWriteLock_UnlockRead(m_lock);
	}
};

struct ItemList
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
};

struct BGSInventoryList
{
	void* mLock;
	void* pSinksA_pBuffer;
	void* unk10;
	void* unk18;
	void* pPendingRegistersA_pBuffer;
	void* unk28;
	void* unk30;
	void* pPendingUnregistersA_pBuffer;
	void* unk40;
	void* unk48;
	void* unk50;
	ItemList DataA;
	BSSpinLock lock;
};

class TESFileArray;
class TESBoundObject;
struct TESObjectREFR
{
	void* unk00;
	TESFileArray* SourceFiles;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* mLock;
	void* pSinksA_pBuffer;
	void* unk70;
	void* unk78;
	void* pPendingRegistersA_pBuffer;
	void* unk88;
	void* unk90;
	void* pPendingUnregistersA_pBuffer;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	TESObjectCELL* pParentCell;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	TESBoundObject* data_pObjectReference;
	void* unkE8;
	LOADED_REF_DATA* pLoadedData;
	BGSInventoryList* pInventoryList;

	void TESObjectREFR_ForEachEquippedItem_lambda_5cbc311f(Item* a_item);
};

void TESObjectREFR::TESObjectREFR_ForEachEquippedItem_lambda_5cbc311f(Item* arFunctor)
{
	BGSInventoryList* held = pInventoryList;
	if (held)
	{
		Item* item = arFunctor;
		ScopedLock guard(&held->lock);
		BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b416b61a(&held->DataA, &item);
	}
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_5cbc311f
