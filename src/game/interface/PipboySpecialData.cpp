// Functions of game/interface/PipboySpecialData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stddef.h>
#include "MemoryManager.h"
#include <windows.h>
#include <atomic>
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/PipboyDataGroup.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "NiPointer.h"
#include "ActorValue.h"
#include "types/BSBinarySerializer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140c3f7f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboySpecialData_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboySpecialData_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboySpecialData_lambda_3917b636_operator_call

// @f4 0x140c3f840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboySpecialData_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboySpecialData_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PipboySpecialData_lambda_4b841932_operator_call

// @f4 0x140c3f890  game/interface/PipboySpecialData.cpp:98
namespace ns_PipboySpecialData_ctor {

struct ActorValueEvents { struct ActorValueChangedEvent; };

// src: RTTI (PipboySpecialData and its event sink vtable)
class PipboySpecialData : public PipboyDataGroup,
                          public BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
public:
    PipboySpecialData(PipboyDataGroupArg_PipboyDataGroup_ctor* manager, PipboyObject* parent);
    virtual ~PipboySpecialData();
    PipboyObject* specialObject;
};

PipboySpecialData::PipboySpecialData(PipboyDataGroupArg_PipboyDataGroup_ctor* arThrottleManager, PipboyObject* arSpecialsArray)
    : PipboyDataGroup(arThrottleManager, arSpecialsArray), specialObject(arSpecialsArray)
{
}
}   // namespace ns_PipboySpecialData_ctor

// @f4 0x140c3fc20  game/interface/PipboySpecialData.cpp:104
namespace ns_PipboySpecialData_DoClearData {
// PipboySpecialData_DoClearData: passes the call on to the object held at +0xA0.
// src: reasoned (name unknown)
struct PipboyArray {
    uint64_t unk00;  // 00

    void PipboyArray_Clear();
};

struct PipboySpecialData {
    uint64_t unk00;  // 00
    uint64_t mLock;  // 08
    uint64_t pSinksA_pBuffer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t pPendingRegistersA_pBuffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t pPendingUnregistersA_pBuffer;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t PipboyDataMutex_CriticalSection_DebugInfo;  // 60
    uint64_t unk68;  // 68
    uint64_t PipboyDataMutex_CriticalSection_OwningThread;  // 70
    uint64_t PipboyDataMutex_CriticalSection_LockSemaphore;  // 78
    uint64_t PipboyDataMutex_CriticalSection_SpinCount;  // 80
    uint64_t rThrottleManager;  // 88
    uint64_t rRootValue;  // 90
    uint64_t unk98;  // 98
    PipboyArray* inner;  // A0

    void PipboySpecialData_DoClearData();
};

void PipboySpecialData::PipboySpecialData_DoClearData()
{
    inner->PipboyArray_Clear();
}
}   // namespace ns_PipboySpecialData_DoClearData

// @f4 0x140c3fc40  game/interface/PipboySpecialData.cpp:112
namespace ns_PipboySpecialData_DoClearSink {
// src: PC_PDB_2019 0x140c3fc40 (declaration types; members are read and written at byte offsets)

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}


template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* sink);

    uint8_t unk00[0x58];
};

class PlayerCharacter {
public:
    uint8_t unk000[0x60];
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> actorValueChangedSource;  // 60
};


extern NiPointer<PlayerCharacter> pPlayer_2;  // the player


// src: RTTI
class PipboySpecialData : public PipboyDataGroup, public BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual void DoClearSink();
};

void PipboySpecialData::DoClearSink()
{
    if (pPlayer_2) {
        pPlayer_2->actorValueChangedSource.UnregisterSink(this);
    }
}
}   // namespace ns_PipboySpecialData_DoClearSink

// @f4 0x140c3fc80  game/interface/PipboySpecialData.cpp:155
namespace ns_PipboySpecialData_ProcessEvent {
struct BSFixedString {
  const char *text;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned *result, const char *key, unsigned seed);

template <class Value> struct PropertyIndex {
  struct Entry {
    BSFixedString key;
    Value value;
    Entry *next;
  };
  unsigned long long tableStorage;
  unsigned allocation;
  unsigned capacity;
  unsigned freeCount;
  unsigned freePosition;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  Entry *locate(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, key.text, 0);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key.text == key.text) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  bool find(const BSFixedString &key, Value &result) const {
    Entry *found = locate(key);
    bool present = found != 0;
    if (present)
      result = found->value;
    return present;
  }
};

struct JsonValue;
struct BinarySerializer;
struct PipboyValue {
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame() = 0;
  virtual void Serialize(JsonValue *) = 0;
  virtual void SerializeChanges(BinarySerializer *, bool) = 0;
  virtual unsigned char GetType() = 0;
  virtual void changed() = 0;
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};

template <class T> struct PipboyScalar : PipboyValue {
  T value;
  void set(T replacement) {
    if (value != replacement) {
      value = replacement;
      changed();
    }
  }
};

struct PipboyObject : PipboyValue {
  PropertyIndex<PipboyValue *> fields;
  template <class T> T *get(const BSFixedString &name) const {
    PipboyValue *property = 0;
    fields.find(name, property);
    return static_cast<T *>(property);
  }
};
struct PipboyArray : PipboyValue {
  PipboyObject **items;
};

struct Actor {
  virtual ~Actor();
  virtual float current(const ActorValue *);
  virtual float permanent(const ActorValue *);
  virtual float base(const ActorValue *);
  virtual void setBase(const ActorValue *, float);
  virtual void modify(const ActorValue *, float);
  virtual void restore(const ActorValue *, float);
  virtual float modifier(unsigned, const ActorValue *);
  float totalModifier(const ActorValue *attribute) {
    float total = modifier(1, attribute);
    total += modifier(0, attribute);
    total = modifier(2, attribute) + total;
    return total;
  }
};
struct PlayerValues {
  char actorState[0x58];
  Actor values;
};
struct PipboySpecialData {
  void *vtable;
  PipboyArray *mLock;
};
struct StatsGroup {
  char dataGroup[0x98];
  PipboySpecialData sink;
};
extern PlayerValues *pPlayer_2;
extern ActorValue *PipboySpecialData_SpecialStatTypesSC[7];
extern BSFixedString PipboySpecialData_SpecialValueKeySC, PipboySpecialData_SpecialModifierKeySC;
extern void PipboyDataGroup_LockDataGroup(StatsGroup *);
extern void PipboyDataGroup_UnlockDataGroup(StatsGroup *);

unsigned PipboySpecialData_ProcessEvent(PipboySpecialData *sink, ActorValue *const *evt,
                       void *source) {
  for (unsigned i = 0; i < 7; ++i) {
    if (*evt == PipboySpecialData_SpecialStatTypesSC[i]) {
      StatsGroup *group = reinterpret_cast<StatsGroup *>(
          reinterpret_cast<char *>(sink) - offsetof(StatsGroup, sink));
      PipboyDataGroup_LockDataGroup(group);
      PipboyObject *item = sink->mLock->items[i];
      ActorValue *attribute = *evt;
      float current = pPlayer_2->values.current(attribute);
      item->get<PipboyScalar<int>>(PipboySpecialData_SpecialValueKeySC)
          ->set(static_cast<int>(current));
      Actor &owner = pPlayer_2->values;
      float total = owner.totalModifier(attribute);
      item->get<PipboyScalar<int>>(PipboySpecialData_SpecialModifierKeySC)->set(static_cast<int>(total));
      PipboyDataGroup_UnlockDataGroup(group);
    }
  }
  return Continue;
}
}   // namespace ns_PipboySpecialData_ProcessEvent

// @f4 0x140c3fea0  game/interface/PipboySpecialData.cpp:146
namespace ns_PipboySpecialData_UpdateSpecial {
class ActorValueInfo;
enum ACTOR_VALUE_MODIFIER { kPermanent, kTemporary, kDamage };
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void ModBaseActorValue(const ActorValueInfo&, float);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float);
    virtual float GetActorValueModifier(ACTOR_VALUE_MODIFIER, const ActorValueInfo&) const;
};

class TESObjectREFRPrimary {
protected:
    virtual ~TESObjectREFRPrimary();
    unsigned char referenceState[0x50];
};
class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {};
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {};
extern "C" PlayerCharacter* pPlayer_2;

class BSFixedString {
public:
    const char* data() const { return pData; }
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

private:
    const char* pData;
};
extern "C" const BSFixedString PipboySpecialData_SpecialValueKeySC;
extern "C" const BSFixedString PipboySpecialData_SpecialModifierKeySC;
namespace BSCRC32 { void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed); }

namespace Json { class Value; }
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual bool IsContainer() const;
    virtual void MarkDirty();

private:
    unsigned int id;
    bool dirtyToGame;
    bool dirtyToCompanion;
    PipboyValue* parent;
};

template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(const T& newValue)
    {
        if (value != newValue) {
            value = newValue;
            MarkDirty();
        }
    }

private:
    T value;
};

class PipboyMemberTable {
    struct Entry {
        BSFixedString key;
        PipboyValue* value;
        Entry* next;
    };

    const Entry* Find(const BSFixedString& key) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.data()), 0);
        const Entry* result = nullptr;
        if (entries) {
            const Entry* entry = entries + (crc & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    unsigned char tableState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* sentinel;
    unsigned char allocatorState[8];
    Entry* entries;

public:
    template <class T> bool GetAt(const BSFixedString& key, T*& value) const
    {
        if (const Entry* entry = Find(key)) {
            value = static_cast<T*>(entry->value);
            return true;
        }
        return false;
    }
};

class PipboyObject : public PipboyValue {
public:
    template <class T> PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key)
    {
        PipboyPrimitiveValue<T>* value = nullptr;
        members.GetAt(key, value);
        return value;
    }

private:
    PipboyMemberTable members;
};

class PipboySpecialData {
    void UpdateSpecial(PipboyObject& entry, const ActorValueInfo& actorValue);
};

// src: PC_PDB_2019 0x140c3fea0
void PipboySpecialData::UpdateSpecial(PipboyObject& arSpecial, const ActorValueInfo& arValueinfo)
{
    const float current = pPlayer_2->GetActorValue(arValueinfo);
    PipboyPrimitiveValue<int>* currentEntry = arSpecial.GetPrimitiveMember<int>(PipboySpecialData_SpecialValueKeySC);
    currentEntry->SetValue(static_cast<int>(current));

    const PlayerCharacter* player = pPlayer_2;
    float modifier = player->GetActorValueModifier(kTemporary, arValueinfo);
    modifier += player->GetActorValueModifier(kPermanent, arValueinfo);
    float damage = player->GetActorValueModifier(kDamage, arValueinfo);
    damage += modifier;
    PipboyPrimitiveValue<int>* modifierEntry = arSpecial.GetPrimitiveMember<int>(PipboySpecialData_SpecialModifierKeySC);
    modifierEntry->SetValue(static_cast<int>(damage));
}
}   // namespace ns_PipboySpecialData_UpdateSpecial

// @f4 0x140c40040  game/interface/PipboySpecialData.cpp:47
namespace ns_InitSpecialActorValuePointers_PipboySpecialData {
extern void* PipboySpecialData_SpecialStatTypesSC;
extern void* PipboySpecialData_SpecialStatTypesSC_1;
extern void* PipboySpecialData_SpecialStatTypesSC_2;
extern void* PipboySpecialData_SpecialStatTypesSC_3;
extern void* PipboySpecialData_SpecialStatTypesSC_4;
extern void* PipboySpecialData_SpecialStatTypesSC_5;
extern void* PipboySpecialData_SpecialStatTypesSC_6;
void* BSTSingletonImplicit_ActorValue_QInstance();

void InitSpecialActorValuePointers_PipboySpecialData()
{
    void* ptr1 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC = *(void**)((uint8_t*)ptr1 + 0x248);
    void* ptr2 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_1 = *(void**)((uint8_t*)ptr2 + 0x170);
    void* ptr3 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_2 = *(void**)((uint8_t*)ptr3 + 0xc0);
    void* ptr4 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_3 = *(void**)((uint8_t*)ptr4 + 0x88);
    void* ptr5 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_4 = *(void**)((uint8_t*)ptr5 + 0x100);
    void* ptr6 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_5 = *(void**)((uint8_t*)ptr6 + 0x18);
    void* ptr7 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_6 = *(void**)((uint8_t*)ptr7 + 0x140);
}
}   // namespace ns_InitSpecialActorValuePointers_PipboySpecialData

// @f4 0x140c400f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboySpecialData_lambda_00d55c77_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool PipboySpecialData_lambda_00d55c77_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_PipboySpecialData_lambda_00d55c77_operator_call

// @f4 0x140c40170  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboySpecialData_lambda_46a24a3f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboySpecialData_lambda_46a24a3f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboySpecialData_lambda_46a24a3f_operator_call

// @f4 0x140c40200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboySpecialData_lambda_114518cd_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboySpecialData_lambda_114518cd_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboySpecialData_lambda_114518cd_operator_call

// @f4 0x140c40220  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboySpecialData_lambda_114518cd_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboySpecialData_lambda_114518cd_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboySpecialData_lambda_114518cd_helper_func_cdecl

// @f4 0x140c40270  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboySpecialData_lambda_4b061c22_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboySpecialData_lambda_4b061c22_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_PipboySpecialData_lambda_4b061c22_operator_call

// @f4 0x140c402c0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboySpecialData_lambda_4b061c22_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140c40320  game/interface/PipboySpecialData.cpp:60
namespace ns_MainStatusHandler_ctor_PipboySpecialData {
extern void* MainStatusHandler_vftable_2[];
void MainStatus_RegisterForStageEvents(void* apThis);

void** MainStatusHandler_ctor_PipboySpecialData(void** apThis)
{
	*apThis = MainStatusHandler_vftable_2;
	MainStatus_RegisterForStageEvents(apThis);
	return apThis;
}
}   // namespace ns_MainStatusHandler_ctor_PipboySpecialData

// @f4 0x140c40350  game/interface/PipboySpecialData.cpp:66
namespace ns_MainStatusHandler_dtor_PipboySpecialData {
extern void* MainStatusHandler_vftable_2[];
extern void* BSTEventSink_MainStatus_StageEvent_vftable[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void MainStatusHandler_dtor_PipboySpecialData(void** apThis)
{
	*apThis = MainStatusHandler_vftable_2;
	MainStatus_UnregisterForStageEvents(apThis);
	*apThis = BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_MainStatusHandler_dtor_PipboySpecialData

// @f4 0x140c40390
namespace ns_MainStatusHandler_scalar_deleting_dtor_PipboySpecialData {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char MainStatusHandler_vftable_2[];
    extern char BSTEventSink_MainStatus_StageEvent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void MainStatus_UnregisterForStageEvents(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct MainStatusHandler_scalar_deleting_dtor_PipboySpecialData {
    void* vptr;

    MainStatusHandler_scalar_deleting_dtor_PipboySpecialData(int flag);
};

MainStatusHandler_scalar_deleting_dtor_PipboySpecialData::MainStatusHandler_scalar_deleting_dtor_PipboySpecialData(int flag)
{
    vptr = MainStatusHandler_vftable_2;
    MainStatus_UnregisterForStageEvents(this);
    vptr = BSTEventSink_MainStatus_StageEvent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_MainStatusHandler_scalar_deleting_dtor_PipboySpecialData

// @f4 0x140c40400
namespace ns_PipboySpecialData_scalar_deleting_dtor {
extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char PipboyDataGroup_vftable[];
    extern char BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable[];
    void MemoryManager_UpdateInitState(char*, unsigned int*);
}

struct PipboyValueChangedEvent;

template <class T>
class BSTEventSource {
public:
    ~BSTEventSource() throw();
};

// src: PC_PDB_2019 0x140c40400
extern "C" void* PipboySpecialData_scalar_deleting_dtor(void* p, unsigned int flags)
{
    char* self = (char*)p;
    unsigned int f = flags;
    *(void**)(self + 0x98) = BSTEventSink_ActorValueEvents_ActorValueChangedEvent_vftable;
    *(void**)self = PipboyDataGroup_vftable;
    DeleteCriticalSection((CRITICAL_SECTION*)(self + 0x60));
    ((BSTEventSource<PipboyValueChangedEvent>*)(self + 8))->~BSTEventSource();
    if (f & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
    return p;
}
}   // namespace ns_PipboySpecialData_scalar_deleting_dtor

// @f4 0x140c40480  game/interface/PipboySpecialData.cpp:75
namespace ns_MainStatusHandler_ProcessEvent_PipboySpecialData {
void InitSpecialActorValuePointers_PipboySpecialData(void* object, const uint32_t& value);

int MainStatusHandler_ProcessEvent_PipboySpecialData(void* object, const uint32_t& arEvt)
{
    if (arEvt == 2)
        InitSpecialActorValuePointers_PipboySpecialData(object, arEvt);
    return Continue;
}
}   // namespace ns_MainStatusHandler_ProcessEvent_PipboySpecialData

// @f4 0x142a92da0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySpecialData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySpecialData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySpecialData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySpecialData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySpecialData

// @f4 0x142a92dd0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboySpecialData()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a92de0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySpecialData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySpecialData();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySpecialData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySpecialData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySpecialData

// @f4 0x142a92df0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySpecialData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySpecialData();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySpecialData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySpecialData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySpecialData

// @f4 0x142a92e00  bsresource/bsresourcestreamer.h:162
// Registers the static singleton at atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySpecialData with its constructor routine.
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySpecialData;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySpecialData()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySpecialData);
}

// @f4 0x142a92e10  game/interface/PipboySpecialData.cpp:89
namespace ns_init_PipboySpecialData_SpecialDescriptionKeySC {
class BSFixedString;

extern BSFixedString PipboySpecialData_SpecialDescriptionKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboySpecialData_SpecialDescriptionKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboySpecialData_SpecialDescriptionKeySC()
{
    BSFixedString_ctor_char(&PipboySpecialData_SpecialDescriptionKeySC, "Description");
    atexit_atonexit(atexit_PipboySpecialData_SpecialDescriptionKeySC);
}
}   // namespace ns_init_PipboySpecialData_SpecialDescriptionKeySC

// @f4 0x142a92e40  game/interface/PipboySpecialData.cpp:88
namespace ns_init_PipboySpecialData_SpecialModifierKeySC {
class BSFixedString;

extern BSFixedString PipboySpecialData_SpecialModifierKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboySpecialData_SpecialModifierKeySC();

// src: The initializer's string literal supplies the name.
void InitializeModifierFixedString()
{
    BSFixedString_ctor_char(&PipboySpecialData_SpecialModifierKeySC, "Modifier");
    atexit_atonexit(atexit_PipboySpecialData_SpecialModifierKeySC);
}
}   // namespace ns_init_PipboySpecialData_SpecialModifierKeySC

// @f4 0x142a92e70  game/interface/PipboySpecialData.cpp:86
namespace ns_init_PipboySpecialData_SpecialNameKeySC {
class BSFixedString;

extern BSFixedString PipboySpecialData_SpecialNameKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboySpecialData_SpecialNameKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboySpecialData_SpecialNameKeySC()
{
    BSFixedString_ctor_char(&PipboySpecialData_SpecialNameKeySC, "Name");
    atexit_atonexit(atexit_PipboySpecialData_SpecialNameKeySC);
}
}   // namespace ns_init_PipboySpecialData_SpecialNameKeySC

// @f4 0x142a92ea0  game/interface/PipboySpecialData.cpp:34
namespace ns_init_PipboySpecialData_SpecialStatTypesSC {
extern void* PipboySpecialData_SpecialStatTypesSC;
extern void* PipboySpecialData_SpecialStatTypesSC_1;
extern void* PipboySpecialData_SpecialStatTypesSC_2;
extern void* PipboySpecialData_SpecialStatTypesSC_3;
extern void* PipboySpecialData_SpecialStatTypesSC_4;
extern void* PipboySpecialData_SpecialStatTypesSC_5;
extern void* PipboySpecialData_SpecialStatTypesSC_6;
void* BSTSingletonImplicit_ActorValue_QInstance();

void init_PipboySpecialData_SpecialStatTypesSC()
{
    void* ptr1 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC = *(void**)((uint8_t*)ptr1 + 0x248);
    void* ptr2 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_1 = *(void**)((uint8_t*)ptr2 + 0x170);
    void* ptr3 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_2 = *(void**)((uint8_t*)ptr3 + 0xc0);
    void* ptr4 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_3 = *(void**)((uint8_t*)ptr4 + 0x88);
    void* ptr5 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_4 = *(void**)((uint8_t*)ptr5 + 0x100);
    void* ptr6 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_5 = *(void**)((uint8_t*)ptr6 + 0x18);
    void* ptr7 = BSTSingletonImplicit_ActorValue_QInstance();
    PipboySpecialData_SpecialStatTypesSC_6 = *(void**)((uint8_t*)ptr7 + 0x140);
}
}   // namespace ns_init_PipboySpecialData_SpecialStatTypesSC

// @f4 0x142a92f30  game/interface/PipboySpecialData.cpp:87
namespace ns_init_PipboySpecialData_SpecialValueKeySC {
class BSFixedString;

extern BSFixedString PipboySpecialData_SpecialValueKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboySpecialData_SpecialValueKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboySpecialData_SpecialValueKeySC()
{
    BSFixedString_ctor_char(&PipboySpecialData_SpecialValueKeySC, "Value");
    atexit_atonexit(atexit_PipboySpecialData_SpecialValueKeySC);
}
}   // namespace ns_init_PipboySpecialData_SpecialValueKeySC

// @f4 0x142a92f60  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboySpecialData {
extern float DEG_1_PipboySpecialData;
extern float real_41700000;
extern float DEG_15_PipboySpecialData;

void init_DEG_15_PipboySpecialData()
{
	DEG_15_PipboySpecialData = real_41700000 * DEG_1_PipboySpecialData;
}
}   // namespace ns_init_DEG_15_PipboySpecialData

// @f4 0x142a92f80  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboySpecialData {
extern float DEG_TO_RAD_PipboySpecialData;
extern float DEG_1_PipboySpecialData;

void init_DEG_1_PipboySpecialData()
{
    DEG_1_PipboySpecialData = DEG_TO_RAD_PipboySpecialData;
}
}   // namespace ns_init_DEG_1_PipboySpecialData

// @f4 0x142a92fa0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboySpecialData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboySpecialData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboySpecialData, 0);
}

// @f4 0x142a92fb0  game/interface/PipboySpecialData.cpp:83
namespace ns_init_StatusHandler_PipboySpecialData {
extern unsigned char StatusHandler_2[];
void MainStatus_RegisterForStageEvents(void*);
void atexit_atonexit(void (*)());
void atexit_StatusHandler_PipboySpecialData();

void init_StatusHandler_PipboySpecialData()
{
    MainStatus_RegisterForStageEvents(StatusHandler_2);
    atexit_atonexit(atexit_StatusHandler_PipboySpecialData);
}
}   // namespace ns_init_StatusHandler_PipboySpecialData

// @f4 0x142a92fd0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboySpecialData {
extern float fHk2BSScaleSC_PipboySpecialData;
extern float fBS2HkScaleSC_PipboySpecialData;

float init_bhkConvert_fBS2HkScaleSC_PipboySpecialData()
{
    fBS2HkScaleSC_PipboySpecialData = 1.0f / fHk2BSScaleSC_PipboySpecialData;
    return 1.0f / fHk2BSScaleSC_PipboySpecialData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboySpecialData

// @f4 0x142a92ff0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboySpecialData {
extern float DEG_15_PipboySpecialData;
extern float fMaxAngleToConsiderForwardC_PipboySpecialData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboySpecialData()
{
    fMaxAngleToConsiderForwardC_PipboySpecialData = DEG_15_PipboySpecialData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboySpecialData

// @f4 0x142a93010  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboySpecialData {
extern float DEG_1_PipboySpecialData;
extern float fSmallAngleS_PipboySpecialData;

void init_Movement_Constants_fSmallAngleS_PipboySpecialData()
{
    fSmallAngleS_PipboySpecialData = DEG_1_PipboySpecialData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboySpecialData

// @f4 0x142a93030  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboySpecialData {
extern float DEG_1_PipboySpecialData;
extern float fSmallAngleSpeedS_PipboySpecialData;

void init_Movement_Constants_fSmallAngleSpeedS_PipboySpecialData()
{
    fSmallAngleSpeedS_PipboySpecialData = DEG_1_PipboySpecialData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboySpecialData

// @f4 0x142a93050  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboySpecialData {
extern float fBS2HkScaleSC_PipboySpecialData;
extern float vBS2HkScaleSC_PipboySpecialData;
extern float vBS2HkScaleSC_m128_f32_1_PipboySpecialData;
extern float vBS2HkScaleSC_m128_f32_2_PipboySpecialData;

void init_bhkConvert_vBS2HkScaleSC_PipboySpecialData()
{
	vBS2HkScaleSC_PipboySpecialData = fBS2HkScaleSC_PipboySpecialData;
	vBS2HkScaleSC_m128_f32_1_PipboySpecialData = fBS2HkScaleSC_PipboySpecialData;
	vBS2HkScaleSC_m128_f32_2_PipboySpecialData = fBS2HkScaleSC_PipboySpecialData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboySpecialData

// @f4 0x142a93080  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboySpecialData {
extern float fHk2BSScaleSC_PipboySpecialData;
extern float vHk2BSScaleSC_PipboySpecialData;
extern float vHk2BSScaleSC_m128_f32_1_PipboySpecialData;
extern float vHk2BSScaleSC_m128_f32_2_PipboySpecialData;

void init_bhkConvert_vHk2BSScaleSC_PipboySpecialData()
{
	vHk2BSScaleSC_PipboySpecialData = fHk2BSScaleSC_PipboySpecialData;
	vHk2BSScaleSC_m128_f32_1_PipboySpecialData = fHk2BSScaleSC_PipboySpecialData;
	vHk2BSScaleSC_m128_f32_2_PipboySpecialData = fHk2BSScaleSC_PipboySpecialData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboySpecialData

// @f4 0x142bd40a0
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboySpecialData()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142bd4100
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySpecialData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySpecialData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboySpecialData

// @f4 0x142bd4110
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySpecialData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySpecialData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboySpecialData

// @f4 0x142bd4120
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySpecialData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySpecialData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboySpecialData

// @f4 0x142bd4130
namespace ns_atexit_PipboySpecialData_SpecialDescriptionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboySpecialData_SpecialDescriptionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboySpecialData_SpecialDescriptionKeySC() { BSFixedString_dtor(&PipboySpecialData_SpecialDescriptionKeySC); }
}   // namespace ns_atexit_PipboySpecialData_SpecialDescriptionKeySC

// @f4 0x142bd4140
namespace ns_atexit_PipboySpecialData_SpecialModifierKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboySpecialData_SpecialModifierKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboySpecialData_SpecialModifierKeySC() { BSFixedString_dtor(&PipboySpecialData_SpecialModifierKeySC); }
}   // namespace ns_atexit_PipboySpecialData_SpecialModifierKeySC

// @f4 0x142bd4150
namespace ns_atexit_PipboySpecialData_SpecialNameKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboySpecialData_SpecialNameKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboySpecialData_SpecialNameKeySC() { BSFixedString_dtor(&PipboySpecialData_SpecialNameKeySC); }
}   // namespace ns_atexit_PipboySpecialData_SpecialNameKeySC

// @f4 0x142bd4160
namespace ns_atexit_PipboySpecialData_SpecialValueKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboySpecialData_SpecialValueKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboySpecialData_SpecialValueKeySC() { BSFixedString_dtor(&PipboySpecialData_SpecialValueKeySC); }
}   // namespace ns_atexit_PipboySpecialData_SpecialValueKeySC

// @f4 0x142bd4170
extern void* StatusHandler_2;
extern void* MainStatusHandler_vftable_2[];
extern void* BSTEventSink_MainStatus_StageEvent_vftable[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void atexit_StatusHandler_PipboySpecialData()
{
	StatusHandler_2 = MainStatusHandler_vftable_2;
	MainStatus_UnregisterForStageEvents(&StatusHandler_2);
	StatusHandler_2 = BSTEventSink_MainStatus_StageEvent_vftable;
}
