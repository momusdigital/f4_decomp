// Functions of game/interface/PipboyPlayerInfoData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <math.h>
#include "Actor.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPointer_NiTexture.h"
#include <new>
#include "BSTEventSource.h"
#include "shared/PipboyDataGroup.h"
#include "BSTEventSink.h"
#include "types/Calendar.h"
#include "types/PerkPointIncreaseEvent.h"
#include "types/BSBinarySerializer.h"
#include "types/PipboyThrottleManager.h"

// @f4 0x140c3beb0  game/interface/PipboyPlayerInfoData.cpp:211
namespace ns_PipboyPlayerInfoData_ProcessEvent_ActorValueEvents {
enum BSEventNotifyControl { kContinue, kStop };

template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class PipboyValue {
public:
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void ValueChanged();
  unsigned uiId;
  bool IsDirtyToGame, IsDirtyToCompanion;
  PipboyValue *pParentValue;
};
template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
  T value;
  void Set(T newValue) {
    if (value != newValue) {
      value = newValue;
      ValueChanged();
    }
  }
};
class PipboyObject : public PipboyValue {
public:
  template <class T> T *GetMember(const BSFixedString &);
  void SetFloat(const BSFixedString &name, float value) {
    GetMember<PipboyPrimitiveValue<float>>(name)->Set(value);
  }
};
extern void PipboyDataGroup_LockDataGroup(PipboyDataGroup *);
extern void PipboyDataGroup_UnlockDataGroup(PipboyDataGroup *);

class ActorValueInfo {
public:
  char formData[0x170];
  unsigned eAVType;
};
class ActorValue {
public:
  ActorValueInfo *firstValue;
  ActorValueInfo *pACTION_POINTS;
  ActorValueInfo *actionValues[7];
  ActorValueInfo *pATTACK_DAMAGE_MULT;
  ActorValueInfo *combatValues[6];
  ActorValueInfo *pCARRY_WEIGHT;
  ActorValueInfo *equipmentValues[9];
  ActorValueInfo *pEXPERIENCE;
  ActorValueInfo *pHEALTH;
  ActorValueInfo *otherValues[45];
  ActorValueInfo *pSTRENGTH;
};
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
  virtual float GetPermanentActorValue(const ActorValueInfo &) const;
  virtual float GetBaseActorValue(const ActorValueInfo &) const;
  virtual void SetBaseActorValue(const ActorValueInfo &, float);
  virtual void ModBaseActorValue(const ActorValueInfo &, float);
  virtual void ModActorValue(unsigned, const ActorValueInfo &, float);
  virtual float GetModifier(unsigned, const ActorValueInfo &) const;
};
extern const float real_bf800000;
class PlayerCharacter {
public:
  char actorData[0x58];
  ActorValueOwner values;
  float GetLevelProgressPct(float) const;
};
extern PlayerCharacter *pPlayer_2;
namespace ActorValueEvents {
struct ActorValueChangedEvent {
  ActorValueInfo *pActorValue;
  PlayerCharacter *pActor;
  bool Is(ActorValueInfo *info) const { return pActorValue == info; }
};
} // namespace ActorValueEvents
extern BSFixedString PipboyPlayerInfoData_CurrentHealthKeySC, PipboyPlayerInfoData_MaxHealthKeySC, PipboyPlayerInfoData_ActionPointKeySC, PipboyPlayerInfoData_MaxActionPointKeySC,
    PipboyPlayerInfoData_ExperiencePercentKeySC;
class PipboyPlayerInfoData
    : public PipboyDataGroup,
      public BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
  char otherEventSinks[0x60];
  PipboyObject &rPlayerInfoObject;
  void UpdateCarryWeightData();
  void FillArmorData();
  void FillWeaponData();

protected:
  virtual BSEventNotifyControl
  ProcessEvent(const ActorValueEvents::ActorValueChangedEvent &,
               BSTEventSource<ActorValueEvents::ActorValueChangedEvent> *);
};
// src: PC_PDB_2019 0x140c3beb0
BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(
    const ActorValueEvents::ActorValueChangedEvent &arEvent,
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> *) {
  if (arEvent.pActor == pPlayer_2) {
    if (arEvent.pActorValue == BSTSingletonImplicit_ActorValue_QInstance().pHEALTH) {
      PipboyDataGroup_LockDataGroup(this);
      PlayerCharacter *player = pPlayer_2;
      const ActorValueInfo &first = *BSTSingletonImplicit_ActorValue_QInstance().pHEALTH;
      rPlayerInfoObject.SetFloat(PipboyPlayerInfoData_CurrentHealthKeySC,
                                 player->values.GetActorValue(first));
      ActorValueOwner &owner = pPlayer_2->values;
      const ActorValueInfo &value = *BSTSingletonImplicit_ActorValue_QInstance().pHEALTH;
      const ActorValueInfo &second = *BSTSingletonImplicit_ActorValue_QInstance().pHEALTH;
      float current = owner.GetActorValue(second);
      rPlayerInfoObject.SetFloat(PipboyPlayerInfoData_MaxHealthKeySC,
                                 current - owner.GetModifier(2, value));
      PipboyDataGroup_UnlockDataGroup(this);
    } else if (arEvent.pActorValue == BSTSingletonImplicit_ActorValue_QInstance().pACTION_POINTS) {
      PipboyDataGroup_LockDataGroup(this);
      PlayerCharacter *player = pPlayer_2;
      const ActorValueInfo &first = *BSTSingletonImplicit_ActorValue_QInstance().pACTION_POINTS;
      rPlayerInfoObject.SetFloat(PipboyPlayerInfoData_ActionPointKeySC,
                                 player->values.GetActorValue(first));
      ActorValueOwner &owner = pPlayer_2->values;
      const ActorValueInfo &value = *BSTSingletonImplicit_ActorValue_QInstance().pACTION_POINTS;
      const ActorValueInfo &second = *BSTSingletonImplicit_ActorValue_QInstance().pACTION_POINTS;
      float current = owner.GetActorValue(second);
      rPlayerInfoObject.SetFloat(PipboyPlayerInfoData_MaxActionPointKeySC,
                                 current - owner.GetModifier(2, value));
      PipboyDataGroup_UnlockDataGroup(this);
    }

    else if (arEvent.pActorValue == BSTSingletonImplicit_ActorValue_QInstance().pEXPERIENCE) {
      PipboyDataGroup_LockDataGroup(this);
      rPlayerInfoObject.SetFloat(
          PipboyPlayerInfoData_ExperiencePercentKeySC, pPlayer_2->GetLevelProgressPct(real_bf800000));
      PipboyDataGroup_UnlockDataGroup(this);
    } else if (arEvent.pActorValue == BSTSingletonImplicit_ActorValue_QInstance().pCARRY_WEIGHT) {
      UpdateCarryWeightData();
    } else if (arEvent.pActorValue == BSTSingletonImplicit_ActorValue_QInstance().pSTRENGTH ||
               arEvent.Is(BSTSingletonImplicit_ActorValue_QInstance().pATTACK_DAMAGE_MULT)) {
      FillWeaponData();
    } else if (arEvent.pActorValue->eAVType == 4) {
      FillArmorData();
    }
  }
  return kContinue;
}
}   // namespace ns_PipboyPlayerInfoData_ProcessEvent_ActorValueEvents

// @f4 0x140c3c330  game/interface/PipboyPlayerInfoData.cpp:374
namespace ns_PipboyPlayerInfoData_ProcessEvent_HourPassed {
enum BSEventNotifyControl { kContinue, kStop };
namespace HourPassed { struct Event; }
template<class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T&, BSTEventSource<T>*) = 0;
};
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void CleanDirtyToGame();
    virtual void Serialize(void*);
    virtual void SerializeChanges(void*, bool);
    virtual unsigned char GetType();
    virtual void ValueChanged();
    unsigned uiId;
    bool IsDirtyToGame, IsDirtyToCompanion;
    PipboyValue* pParentValue;
};
template<class T> class PipboyPrimitiveValue : public PipboyValue {
public:
    T value;
    void Set(T newValue) {
        if (value != newValue) {
            value = newValue;
            ValueChanged();
        }
    }
};
extern const float real_426fffff;
namespace BSCRC32 { void GenerateCRC(unsigned&, uint64_t, unsigned); }
struct MemberEntry {
    BSFixedString key;
    PipboyValue* value;
    MemberEntry* next;
};
struct MemberTable {
    void* tableState;
    unsigned flags, capacity, freeCount, freeIndex;
    MemberEntry* sentinel;
    void* allocator;
    MemberEntry* entries;
    MemberEntry* Find(const BSFixedString& key) const {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
        MemberEntry* match = 0;
        if (entries) {
            MemberEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return match;
    }
};
class PipboyObject : public PipboyValue {
public:
    MemberTable MemberMap;
    template<class T> T* GetMember(const BSFixedString&);
    PipboyPrimitiveValue<float>* FindHour(const BSFixedString& name) {
        PipboyValue* member = 0;
        MemberEntry* entry = MemberMap.Find(name);
        if (entry)
            member = entry->value;
        return static_cast<PipboyPrimitiveValue<float>*>(member);
    }
};
enum CALENDAR_MONTH : int;
extern float Calendar_GetHour(const Calendar*);
extern char Calendar_GetDay(const Calendar*);
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern BSFixedString PipboyPlayerInfoData_DateMonthKeySC, PipboyPlayerInfoData_DateDayKeySC, PipboyPlayerInfoData_DateYearKeySC, PipboyPlayerInfoData_TimeHourKeySC;
extern void PipboyDataGroup_LockDataGroup(PipboyDataGroup*);
extern void PipboyDataGroup_UnlockDataGroup(PipboyDataGroup*);
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace ActorEquipManagerEvent { struct Event; }
namespace LevelIncrease { struct Event; }
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
class PipboyPlayerInfoData : public PipboyDataGroup,
    public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public BSTEventSink<ActorEquipManagerEvent::Event>,
    public BSTEventSink<LevelIncrease::Event>,
    public BSTEventSink<PerkPointIncreaseEvent>,
    public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSink<HourPassed::Event> {
    char otherEventSinks[0x30];
    PipboyObject& rPlayerInfoObject;
protected:
    virtual BSEventNotifyControl ProcessEvent(const HourPassed::Event&, BSTEventSource<HourPassed::Event>*);
};
static inline int MinuteOfHour(float hour) {
    float minutes = (hour - floorf(hour)) * real_426fffff;
    float truncated = static_cast<float>(static_cast<int>(minutes));
    return static_cast<int>(minutes - truncated >= 0.0f ? truncated : truncated - 1.0f);
}

// src: PC_PDB_2019 0x140c3c330
BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const HourPassed::Event&, BSTEventSource<HourPassed::Event>*)
{
    PipboyDataGroup_LockDataGroup(this);
    float hour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
    float storedHour = rPlayerInfoObject.FindHour(PipboyPlayerInfoData_TimeHourKeySC)->value;
    int minute = MinuteOfHour(hour);
    int previousMinute = MinuteOfHour(storedHour);
    if (minute != previousMinute) {
        unsigned month = BSTSingletonSDMBase_pinstanceS_Calendar->GetMonth();
        rPlayerInfoObject.GetMember<PipboyPrimitiveValue<unsigned> >(PipboyPlayerInfoData_DateMonthKeySC)->Set(month);
        char day = Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar);
        rPlayerInfoObject.GetMember<PipboyPrimitiveValue<char> >(PipboyPlayerInfoData_DateDayKeySC)->Set(day);
        unsigned year = BSTSingletonSDMBase_pinstanceS_Calendar->GetYear();
        rPlayerInfoObject.GetMember<PipboyPrimitiveValue<unsigned> >(PipboyPlayerInfoData_DateYearKeySC)->Set(year);
        rPlayerInfoObject.GetMember<PipboyPrimitiveValue<float> >(PipboyPlayerInfoData_TimeHourKeySC)->Set(hour);
    }
    PipboyDataGroup_UnlockDataGroup(this);
    return kContinue;
}
}   // namespace ns_PipboyPlayerInfoData_ProcessEvent_HourPassed

// @f4 0x140c3d520  game/interface/PipboyPlayerInfoData.cpp:201
namespace ns_PipboyPlayerInfoData_UpdateHPGain {
namespace UIUtils
{
    float GetPlayerHPGain(); // src: PC_PDB_2019 0x1412c1680
}

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed); // src: PC_PDB_2019 0x141b10830
}

extern const char* PipboyPlayerInfoData_CurrentHPGainKeySC;
extern const float real_38d1b717;

namespace Json { class Value; }

// src: RTTI and PC_PDB_2019 member symbols. Field names describe their roles.
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Serialize(Json::Value& value) const;
    virtual void SerializeChanges(BSBinarySerializer& serializer, bool fullUpdate);
    virtual void ClearDirtyToGame();
    virtual void ClearDirtyToCompanion();

protected:
    PipboyValue* parent;
    uint32_t id;
    uint32_t dirtyFlags;
};

// src: RTTI. The primitive value follows the base.
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T value;

protected:
    // src: PC_PDB_2019 0x140c1ac20 (float specialization)
    virtual void OnValueChanged();

    friend class PipboyPlayerInfoData;
};

// src: reasoned names for the chained member lookup.
struct PipboyMemberEntry
{
    const char* key;
    PipboyValue* value;
    PipboyMemberEntry* next;
};

// src: RTTI. Member table fields are named for their use in lookup.
class PipboyObject : public PipboyValue
{
public:
    // Unidentified fields preceding the table capacity.
    uint64_t : 64;
    uint32_t : 32;
    uint32_t memberCapacity;
    uint32_t freeMemberCount;
    uint32_t nextFreeMember;
    PipboyMemberEntry* memberEnd;
    uint64_t : 64;
    PipboyMemberEntry* memberEntries;
};


// src: PC_PDB_2019 event-sink base types and vtable symbols.
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace ActorEquipManagerEvent { struct Event; }
namespace LevelIncrease { struct Event; }
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
namespace HourPassed { struct Event; }
namespace SPECIALMenuEvent { struct NameChangedEvent; }
struct PlayerUpdateEvent;
namespace BGSInventoryItemEvent { struct Event; }
namespace PlayerActiveEffectChanged { struct Event; }
namespace PlayerCharacterQuestEvent { struct Event; }
namespace PlayerDifficultySettingChanged { struct Event; }

enum class BSEventNotifyControl;

// src: PC_PDB_2019 0x140c3d520
class PipboyPlayerInfoData :
    public PipboyDataGroup,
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
    public BSTEventSink<PlayerDifficultySettingChanged::Event>
{
    PipboyObject& rPlayerInfoObject;

    bool UpdateHPGain();
};

static_assert(sizeof(PipboyDataGroup) == 152, "Pipboy data group base size");
static_assert(sizeof(PipboyPlayerInfoData) == 264, "Pipboy player info size");

// src: PC_PDB_2019 0x140c3d520
bool PipboyPlayerInfoData::UpdateHPGain()
{
    const float gain = UIUtils::GetPlayerHPGain();
    // Q14: Read the hash key before taking the object reference.
    const uint64_t keyForHash = reinterpret_cast<uint64_t>(PipboyPlayerInfoData_CurrentHPGainKeySC);
    PipboyObject& playerInfo = rPlayerInfoObject;
    PipboyPrimitiveValue<float>* gainMember = nullptr;
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, keyForHash, 0);

    PipboyMemberEntry* found = nullptr;
    if (playerInfo.memberEntries != nullptr)
    {
        PipboyMemberEntry* entry = &playerInfo.memberEntries[hash & (playerInfo.memberCapacity - 1)];
        if (entry != nullptr && entry->next != nullptr)
        {
            do
            {
                if (entry->key == PipboyPlayerInfoData_CurrentHPGainKeySC)
                    goto foundMember; // Q14: Share the result handling with a miss.
                entry = entry->next;
            } while (entry != nullptr && entry != playerInfo.memberEnd);
            entry = nullptr;

        foundMember:
            found = entry;
        }
    }
    if (found != nullptr)
        gainMember = static_cast<PipboyPrimitiveValue<float>*>(found->value);

    const float oldGain = gainMember->value;
    if (gain == oldGain || gain != gain || oldGain != oldGain)
        return (gain >= 0.0f ? gain : -gain) > real_38d1b717;

    gainMember->value = gain;
    gainMember->OnValueChanged();

    return (gain >= 0.0f ? gain : -gain) > real_38d1b717;
}
}   // namespace ns_PipboyPlayerInfoData_UpdateHPGain

// @f4 0x140c3d700  game/interface/PipboyPlayerInfoData.cpp:484
namespace ns_PipboyPlayerInfoData_lambda_bb1b755a_operator_call {
// src: RTTI and the ActorValueOwner base used by the callback.
class PlayerCharacter : public Actor {};

template <>
class NiPointer<PlayerCharacter> {
public:
    PlayerCharacter* m_pObject;  // src: shared NiPointer layout.

    PlayerCharacter* operator->() const { return m_pObject; }
};

extern NiPointer<PlayerCharacter> pPlayer;  // src: PC_PDB_2019 0x145aa4388

namespace InventoryUserUIUtils {
unsigned int GetDamageTypePosition(const ActorValueInfo& arInfo);  // src: PC_PDB_2019 0x140af15e0
}

namespace BSContainer {
// src: reasoned names for the traversal result.
enum ForEachResult : int {
    Continue = 1,
};
}

// src: PC_PDB_2019 0x140bb1d40
template <>
struct BSTTuple<unsigned int, float> {
    unsigned int first;
    float second;

    BSTTuple(unsigned int damageType, float damageAmount) : first(damageType), second(damageAmount) {}

};

typedef BSTTuple<unsigned int, float> DamageValue;
// src: PC_PDB_2019 0x140c0ac70; BSScrapArray<T> is BSTArray<T, BSScrapArrayAllocator>
typedef BSTArray<DamageValue, BSScrapArrayAllocator> DamageValues;

// src: PC_PDB_2019 0x140c3d700
struct lambda_bb1b755a867d9392595fdaf7942e5cdd {
    DamageValues* damageValues;

    BSContainer::ForEachResult operator()(const ActorValueInfo& arInfo) const;
};

// src: PC_PDB_2019 0x140c3d700
BSContainer::ForEachResult lambda_bb1b755a867d9392595fdaf7942e5cdd::operator()(const ActorValueInfo& arInfo) const {
    const float value = pPlayer->GetActorValue(arInfo);
    if (value != 0.0f) {
        const unsigned int type = InventoryUserUIUtils::GetDamageTypePosition(arInfo);
        DamageValues* const totals = damageValues;
        const unsigned int count = totals->size;
        unsigned int existing = UINT32_MAX;
        for (unsigned int index = 0; index < count && existing == UINT32_MAX; ++index) {
            if (type == static_cast<const DamageValue*>(totals->data)[index].first) {
                existing = index;
            }
        }

        if (existing == UINT32_MAX) {
            int insertion = -1;
            int lower = 0;
            int upper = static_cast<int>(damageValues->size);
            if (upper == 0) {
                insertion = lower;
            } else {
                --upper;
                while (lower <= upper && insertion == -1) {
                    const unsigned int middle = static_cast<unsigned int>(lower + ((upper - lower) >> 1));
                    const unsigned int middlePosition = static_cast<const DamageValue*>(totals->data)[middle].first;
                    if (type <= middlePosition) {
                        if (middlePosition > type) {
                            upper = middle - 1;
                        } else {
                            insertion = middle;
                        }
                    } else {
                        lower = middle + 1;
                    }
                }
                if (insertion == -1) {
                    insertion = lower;
                }
            }

            if (insertion != -1 &&
                totals->InsertUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(totals), totals->data,
                                            totals->capacity, static_cast<unsigned int>(insertion), sizeof(DamageValue))) {
                new (static_cast<DamageValue*>(totals->data) + static_cast<unsigned int>(insertion)) DamageValue(type, value);
            }
        } else {
            static_cast<DamageValue*>(totals->data)[existing].second += value;
        }
    }

    return BSContainer::Continue;
}
}   // namespace ns_PipboyPlayerInfoData_lambda_bb1b755a_operator_call
