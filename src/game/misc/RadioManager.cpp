// Functions of game/misc/RadioManager in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"
#include <intrin.h>
#include <type_traits>
#include "MemoryManager.h"
#include <windows.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include <string.h>
#include "Setting.h"
#include <new>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <stddef.h>
#include <xmmintrin.h>
#include <float.h>
#include "BSSimpleList.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <cstdint>
#include "shared/ArrayCount.h"
#include "shared/BSTArrayIterator.h"
#include "shared/DispatchObject.h"
#include "shared/HandleOwner.h"
#include "shared/HashMapEntry.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/RefCounted.h"
#include "shared/RemovedEntry.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/TwoPointers.h"
#include "shared/Visitor.h"
#include "shared/ScatterEntry.h"
#include "shared/TargetStruct.h"
#include "BSSoundHandle.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSTArray_inst.h"
#include "shared/BSISoundOutputModel.h"
#include "shared/BSISoundCategory.h"
#include "types/TESLoadGameEvent.h"
#include "types/TESObjectCELL.h"
#include "types/ScrapHeap.h"
#include "types/BGSSoundOutput.h"
#include "types/BSAudioManager.h"
#include "types/RADIO_DATA.h"
#include "types/BSActorPathingMessageQueue.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140cc0a60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_RadioManager_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool RadioManager_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_RadioManager_lambda_3917b636_operator_call

// @f4 0x140cc0ab0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RadioManager_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool RadioManager_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_RadioManager_lambda_4b841932_operator_call

// @f4 0x140cc0b00  game/misc/RadioManager.cpp:1617
namespace ns_RadioManager_InitSDM {
// Thread-local state word used while the object registrations run.
extern __declspec(thread) int etMemContextS;

extern void MainStatus_RegisterForStageEvents(void* object);
extern void TESObjectREFR_Events_RegisterForLoadGame(void* object);

extern char TheInitialLoadListener[];
extern char TheLoadGameListener[];

// RadioManager_InitSDM: registers two static objects with thread-local bookkeeping
// while the thread-local state word is marked busy (0x2f).
void RadioManager_InitSDM()
{
    int saved = etMemContextS;
    etMemContextS = 0x2f;
    MainStatus_RegisterForStageEvents(TheInitialLoadListener);
    TESObjectREFR_Events_RegisterForLoadGame(TheLoadGameListener);
    etMemContextS = saved;
}
}   // namespace ns_RadioManager_InitSDM

// @f4 0x140cc0b60  game/misc/RadioManager.cpp:1624
namespace ns_RadioManager_KillSDM {
extern __declspec(thread) int etMemContextS;
extern unsigned char TheLoadGameListener[];
extern unsigned char TheWorkshopListener[];
void Workshop_UnregisterForItemDestroyed(void*);
void TESObjectREFR_Events_UnregisterForLoadGame(void*);
void RadioManager_Reset(unsigned char);

void RadioManager_KillSDM()
{
    int value = etMemContextS;
    etMemContextS = 0x2f;
    Workshop_UnregisterForItemDestroyed(TheWorkshopListener);
    TESObjectREFR_Events_UnregisterForLoadGame(TheLoadGameListener);
    RadioManager_Reset(1);
    etMemContextS = value;
}
}   // namespace ns_RadioManager_KillSDM

// @f4 0x140cc0e80  game/misc/RadioManager.cpp:1935
namespace ns_RadioManager_SaveGame {
struct Local18;
struct Local10;

struct Local18
{
	void* p0;
};

struct Local10
{
	void* p0;
};

extern unsigned int DiscoveredFreqs_uiSize;
extern unsigned int DiscoveredFreqs_uiFree;
extern char DiscoveredFreqs_at_8[];
void BGSSaveGameBuffer_SaveVariableSizedValue(unsigned __int64, unsigned int);
void BSTScatterTableBase_ForEachImpl_lambda_fccf3dca(void*, void*);

void RadioManager_SaveGame(unsigned __int64 apSaveGameBuffer)
{
	Local10 kLocal10;
	Local18 kLocal18;
	BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, DiscoveredFreqs_uiSize - DiscoveredFreqs_uiFree);
	kLocal10.p0 = &apSaveGameBuffer;
	kLocal18.p0 = &kLocal10;
	BSTScatterTableBase_ForEachImpl_lambda_fccf3dca(DiscoveredFreqs_at_8, &kLocal18);
}
}   // namespace ns_RadioManager_SaveGame

// @f4 0x140cc10b0  game/misc/RadioManager.cpp:1945
namespace ns_RadioManager_Revert {
void RadioManager_Reset(int value);

void RadioManager_Revert()
{
	RadioManager_Reset(0);
}
}   // namespace ns_RadioManager_Revert

// @f4 0x140cc10c0  game/misc/RadioManager.cpp:1759
namespace ns_RadioManager_RegisterRadioTransmitter {
class TESObjectREFR;
void RegisterRadioTransmitterImpl(void*, void*, void*, unsigned char);

void RadioManager_RegisterRadioTransmitter(void* arTransmitterRef, void* auiQuestID, TESObjectREFR* apTransmitterToRepeat)
{
    RegisterRadioTransmitterImpl(arTransmitterRef, auiQuestID, apTransmitterToRepeat, 1);
}
}   // namespace ns_RadioManager_RegisterRadioTransmitter

// @f4 0x140cc1860  game/misc/RadioManager.cpp:2545
namespace ns_RadioManager_QInvalidStation {
// Returns zero.
float RadioManager_QInvalidStation()
{
    return 0.0f;
}
}   // namespace ns_RadioManager_QInvalidStation

// @f4 0x140cc1870  game/misc/RadioManager.cpp:1952
namespace ns_RadioManager_EnumeratePlayerDiscoveredStations {
extern unsigned char DiscoveredFreqs[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern unsigned char RadioStateLock[];
void BSTScatterTableKernel_NoOpFunctor_float_BSTSetKeyValuePolicy(__int64, __int64);
void BSTSetBase_CopyTo_float(__int64, __int64);
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);
void BSReadWriteLock_LockForRead(__int64);
__int64 BSReadWriteLock_UnlockRead(__int64);

__int64 RadioManager_EnumeratePlayerDiscoveredStations(__int64 arStationsA)
{
    unsigned int count;
    __int64 value;
    __int64 cursor = *(__int64*)(arStationsA + 0x28);
    if (cursor != 0) {
        count = *(int*)(arStationsA + 0xc);
        if (count != 0) {
            do {
                --count;
                if (*(__int64*)(cursor + 8) != 0) {
                    BSTScatterTableKernel_NoOpFunctor_float_BSTSetKeyValuePolicy(cursor, cursor);
                    *(__int64*)(cursor + 8) = 0;
                }
                cursor += 16;
            } while (count != 0);
        }
        value = *(__int64*)(arStationsA + 0x28);
        if (*(int*)MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((__int64)MemoryManager_Instance_cbuffer, (__int64)MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate((__int64)MemoryManager_Instance_cbuffer, value, 0);
        *(int*)(arStationsA + 0xc) = 0;
        *(__int64*)(arStationsA + 0x28) = 0;
    } else {
        *(int*)(arStationsA + 0xc) = 0;
    }
    *(int*)(arStationsA + 0x10) = 0;
    *(int*)(arStationsA + 0x14) = 0;
    BSReadWriteLock_LockForRead((__int64)RadioStateLock);
    BSTSetBase_CopyTo_float((__int64)DiscoveredFreqs, arStationsA);
    return BSReadWriteLock_UnlockRead((__int64)RadioStateLock);
}
}   // namespace ns_RadioManager_EnumeratePlayerDiscoveredStations

// @f4 0x140cc1950  game/misc/RadioManager.cpp:2553
namespace ns_RadioManager_GetRadioStationName {
extern uint8_t RadioStateLock;
extern uint8_t TransmitterMap_at_8;

extern "C" void BSReadWriteLock_LockForRead(void* allocator);
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_a6ab018d(void* receiver, void** items);
extern "C" void BSReadWriteLock_UnlockRead(void* allocator);

struct FloatBox
{
    float value;
};

void* RadioManager_GetRadioStationName(float afFrequency)
{
    void* pretVal = 0;
    bool bfound = false;

    BSReadWriteLock_LockForRead(&RadioStateLock);
    void* items[3];
    items[0] = &afFrequency;
    items[1] = &bfound;
    items[2] = &pretVal;
    BSTScatterTableBase_ForEachImpl_lambda_a6ab018d(&TransmitterMap_at_8, items);
    void* captured = pretVal;
    BSReadWriteLock_UnlockRead(&RadioStateLock);
    return captured;
}
}   // namespace ns_RadioManager_GetRadioStationName

// @f4 0x140cc19d0  game/misc/RadioManager.cpp:1964
namespace ns_RadioManager_TunePlayerRadio {
struct StackObj60
{
    float m0; // +0x0
    unsigned char m4; // +0x4
};

extern __declspec(thread) int etMemContextS;
extern unsigned char PipboyRadioTuningEventSource[];
extern void* pPlayer_2;
void* TESObjectREFR_GetHandle(void*, void*);
void* RadioManager_SetReceiverFrequency(void*, float);
void* BSTEventSource_RadioManager_PipboyRadioTuningEvent_Notify(void*, void*);

void RadioManager_TunePlayerRadio(float afFreq, bool apArg2)
{
    int tmp;
    StackObj60 tmp2;
    int value = etMemContextS;
    etMemContextS = 0x2f;
    void* result = TESObjectREFR_GetHandle(pPlayer_2, &tmp);
    RadioManager_SetReceiverFrequency(result, afFreq);
    tmp2.m0 = afFreq;
    tmp2.m4 = apArg2;
    BSTEventSource_RadioManager_PipboyRadioTuningEvent_Notify(PipboyRadioTuningEventSource, &tmp2);
    etMemContextS = value;
}
}   // namespace ns_RadioManager_TunePlayerRadio

// @f4 0x140cc1a60  game/misc/RadioManager.cpp:2175
namespace ns_RadioManager_QCurrentPlayerFreq {
extern "C" void BSReadWriteLock_LockForRead(void* lock);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);
extern "C" void* pPipboyReceiver;
extern "C" uint8_t RadioStateLock;

extern "C" float RadioManager_QCurrentPlayerFreq()
{
    BSReadWriteLock_LockForRead(&RadioStateLock);
    void* p = pPipboyReceiver;
    float result;
    if (p != nullptr) {
        result = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p) + 0x4C);
    } else {
        result = 0.0f;
    }
    BSReadWriteLock_UnlockRead(&RadioStateLock);
    return result;
}
}   // namespace ns_RadioManager_QCurrentPlayerFreq

// @f4 0x140cc1ab0  game/misc/RadioManager.cpp:2184
namespace ns_RadioManager_IsPlayerInOuterRange {
extern char RadioStateLock;
extern void* pPipboyReceiver;
extern char TransmitterMap_at_8;

struct Query {
    float* value;
    bool* result;
};

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSTScatterTableBase_ForEachImpl_lambda_a8793249(void* table, Query* q);

bool RadioManager_IsPlayerInOuterRange(float afTestFreq)
{
    bool binRange = false;
    BSReadWriteLock_LockForRead(&RadioStateLock);
    if (pPipboyReceiver) {
        Query q;
        q.value = &afTestFreq;
        q.result = &binRange;
        BSTScatterTableBase_ForEachImpl_lambda_a8793249(&TransmitterMap_at_8, &q);
    }
    bool r = binRange;
    BSReadWriteLock_UnlockRead(&RadioStateLock);
    return r;
}
}   // namespace ns_RadioManager_IsPlayerInOuterRange

// @f4 0x140cc1cf0  game/misc/RadioManager.cpp:2222
namespace ns_RadioManager_QPlayerRadioEnabled {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSReadWriteLock_UnlockRead(void* self);
extern "C" void* RadioStateLock;
extern "C" void* pPipboyReceiver;

extern "C" bool RadioManager_QPlayerRadioEnabled()
{
    BSReadWriteLock_LockForRead(&RadioStateLock);
    void* p = pPipboyReceiver;
    bool result;
    if (p != nullptr && *(reinterpret_cast<uint8_t*>(p) + 0x5c) != 0) {
        result = true;
    } else {
        result = false;
    }
    BSReadWriteLock_UnlockRead(&RadioStateLock);
    return result;
}
}   // namespace ns_RadioManager_QPlayerRadioEnabled

// @f4 0x140cc2830  game/misc/RadioManager.cpp:2157
namespace ns_RadioManager_StopSceneSounds {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};


struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Capture
{
    int* value;
};

extern BSReadWriteLock RadioStateLock;
extern char TransmitterMap_at_8;
void BSTScatterTableBase_ForEachImpl_lambda_593b10fd(void* table, Capture* capture) throw();

void RadioManager_StopSceneSounds(int auiSceneID)
{
    ScopedMemoryContext memoryContext(0x2f);
    BSAutoWriteLock guard(&RadioStateLock);
    Capture capture = { &auiSceneID };
    BSTScatterTableBase_ForEachImpl_lambda_593b10fd(&TransmitterMap_at_8, &capture);
}
}   // namespace ns_RadioManager_StopSceneSounds

// @f4 0x140cc28b0  game/misc/RadioManager.cpp:2374
namespace ns_RadioManager_GetIsAnyoneListening {
struct TESObjectREFR; // src: PDB 1.10.155

// The radio manager's shared state lock ('anonymous namespace'::RadioStateLock) // src: PDB 1.10.155
extern unsigned char RadioStateLock[];

// BSReadWriteLock::LockForRead // src: PDB 1.10.155
void __fastcall BSReadWriteLock_LockForRead(void *aLock);

// BSReadWriteLock::UnlockRead // src: PDB 1.10.155
void __fastcall BSReadWriteLock_UnlockRead(void *aLock);

// TESObjectREFR::GetHandle: fills the handle slot and returns it // src: PDB 1.10.155
uint32_t *__fastcall TESObjectREFR_GetHandle(TESObjectREFR *arRef, uint32_t *auHandle);

// 'anonymous namespace'::GetFirstActiveReceiver: the first receiver listening to this transmitter handle // src: PDB 1.10.155
void *__fastcall GetFirstActiveReceiver(uint32_t *auHandle);

// RadioManager::GetIsAnyoneListening // src: PDB 1.10.155
bool __fastcall RadioManager_GetIsAnyoneListening(TESObjectREFR& arTransmitterRef)
{
    BSReadWriteLock_LockForRead(RadioStateLock);

    uint32_t uTransmitterHandle;
    bool bListening = GetFirstActiveReceiver(TESObjectREFR_GetHandle(&arTransmitterRef, &uTransmitterHandle)) != nullptr;

    BSReadWriteLock_UnlockRead(RadioStateLock);
    return bListening;
}
}   // namespace ns_RadioManager_GetIsAnyoneListening

// @f4 0x140cc2900  game/misc/RadioManager.cpp:2384
namespace ns_RadioManager_GetIsSceneSoundPlayingNow {

extern BSReadWriteLock RadioStateLock;
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
extern void BSCRC32_GenerateCRC_2(unsigned *, unsigned, unsigned);
struct Handle {
  unsigned value;
};
extern Handle *TESObjectREFR_GetHandle(TESObjectREFR *, Handle *);
struct BSSoundHandle {
  unsigned instance;
  bool assumeSuccess;
  unsigned char state;
  BSSoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
struct SoundPair {
  BSSoundHandle first, second;
};
extern bool BSSoundHandle_IsPlaying(const BSSoundHandle *);
extern bool BSSoundHandle_IsPaused(const BSSoundHandle *);
template <class T> struct SoundMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    bool matches(const unsigned &value) const { return key == value; }
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool get(const unsigned &key, T &out) const {
    unsigned hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(key)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }

  struct Iterator {
    Entry *current, *bound;
    bool ready() const { return current >= bound || current->next != 0; }
    void skip() {
      while (!ready())
        ++current;
    }
    Iterator(const SoundMap &map) : current(0), bound(0) {
      if (map.entries) {
        current = map.entries;
        bound = current + map.capacity;
        skip();
      }
    }
    bool get(T &out) const {
      if (current)
        out = current->value;
      return current != 0;
    }
  };
  unsigned size() const { return capacity - freeCount; }
  bool first(T &out) const {
    if (size() == 0)
      return false;
    Iterator it(*this);
    return it.get(out);
  }
};
struct SoundGroup : SoundMap<SoundPair> {
  unsigned current, result;
};
typedef SoundMap<SoundGroup *> SoundGroups;
extern SoundMap<SoundGroups *> TransmitterMap_2;
namespace RadioManager {
// src: PC_PDB_2019 0x140cc2900
bool GetIsSceneSoundPlayingNow(unsigned auiSceneID, TESObjectREFR &arTransmitterRef) {
  bool result = false;
  BSReadWriteLock_LockForRead(&RadioStateLock);
  Handle handle;
  SoundGroups *groups;
  SoundGroup *group;
  if (TransmitterMap_2.get(TESObjectREFR_GetHandle(&arTransmitterRef, &handle)->value, groups) &&
      groups->get(auiSceneID, group) && group->size() != 0) {
    SoundPair handles;
    unsigned hash;
    BSCRC32_GenerateCRC_2(&hash, group->current, 0);
    SoundGroup::Entry *found = 0;
    if (group->entries) {
      SoundGroup::Entry *e = &group->entries[hash & (group->capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(group->current)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != group->sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      handles = found->value;
    if (!valid)
      group->first(handles);
    result = BSSoundHandle_IsPlaying(&handles.second) || BSSoundHandle_IsPaused(&handles.second);
  }
  BSReadWriteLock_UnlockRead(&RadioStateLock);
  return result;
}
}
}   // namespace ns_RadioManager_GetIsSceneSoundPlayingNow

// @f4 0x140cc2b30  game/misc/RadioManager.cpp:2407
namespace ns_RadioManager_GetSceneSoundState {
class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};


class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

inline unsigned int HashKey(unsigned int key) { return key; }
inline unsigned int HashKey(const BSPointerHandle<TESObjectREFR>& key) { return key.handle; }

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, HashKey(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    uint32_t GetSize() const { return table.size - table.freeCount; }
    bool IsEmpty() const { return table.size == table.freeCount; }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSSoundHandle {
public:
    BSSoundHandle() : uiSoundID(0xffffffff), bAssumeSuccess(false), sState(0) {}
    bool IsPlaying() const;
    bool IsPaused() const;

    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t sState;
};

struct SceneHandles {
    BSSoundHandle First;
    BSSoundHandle Second;
};

class SceneChannel {
public:
    bool HasHandles() const { return Map.GetSize() != 0; }
    bool HasSound(bool& abPaused);

    void GetBestHandles(SceneHandles& handles); // GetBestHandles

    BSTHashMap<uint64_t, uint64_t, BSTDefaultScatterTable> Map;
    uint64_t unk30;
    uint32_t unk38;
    bool bForceSound;
};

inline bool SceneChannel::HasSound(bool& abPaused)
{
    SceneHandles handles;
    GetBestHandles(handles);
    bool bplaying = handles.Second.IsPlaying();
    bool bpaused = handles.Second.IsPaused();
    abPaused = bpaused;
    return bplaying || bpaused;
}

typedef BSTHashMap<unsigned int, SceneChannel*, BSTDefaultScatterTable> SceneChannelMap;

extern BSReadWriteLock RadioStateLock;
extern BSTHashMap<BSPointerHandle<TESObjectREFR>, SceneChannelMap*, BSTDefaultScatterTable> TransmitterMap_2;

namespace RadioManager {
// src: PC_PDB_2019 0x140cc2b30
void GetSceneSoundState(unsigned int auiSceneID, TESObjectREFR& arTransmitterRef, bool& arbHasSoundToPlay, bool& arbPaused)
{
    bool bpaused = false;
    RadioStateLock.LockForRead();
    SceneChannelMap* pchannels;
    SceneChannel* pchannel;
    arbHasSoundToPlay = TransmitterMap_2.GetAt(arTransmitterRef.GetHandle(), pchannels) && pchannels->GetAt(auiSceneID, pchannel) && (pchannel->bForceSound || (pchannel->HasHandles() && pchannel->HasSound(bpaused)));
    arbPaused = bpaused;
    RadioStateLock.UnlockRead();
}
}
}   // namespace ns_RadioManager_GetSceneSoundState

// @f4 0x140cc2ce0  game/misc/RadioManager.cpp:2434
namespace ns_RadioManager_GetSceneSoundID {
extern BSSpinLock RadioStateLock;
extern void BSReadWriteLock_LockForRead(BSSpinLock *);
extern void BSReadWriteLock_UnlockRead(BSSpinLock *);
extern void BSCRC32_GenerateCRC_2(unsigned *, unsigned, unsigned);
struct Reference;
struct Handle {
  unsigned value;
};
extern Handle *TESObjectREFR_GetHandle(Reference *, Handle *);
struct SoundHandle {
  unsigned instance;
  bool assumeSuccess;
  unsigned char state;
  SoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
struct SoundPair {
  SoundHandle first, second;
};
extern bool BSSoundHandle_IsValid(const SoundHandle *);
template <class T> struct SoundMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    bool matches(const unsigned &value) const { return key == value; }
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool get(const unsigned &key, T &out) const {
    unsigned hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(key)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }

  struct Iterator {
    Entry *current, *bound;
    bool ready() const { return current >= bound || current->next != 0; }
    void skip() {
      while (!ready())
        ++current;
    }
    Iterator(const SoundMap &map) : current(0), bound(0) {
      if (map.entries) {
        current = map.entries;
        bound = current + map.capacity;
        skip();
      }
    }
    bool get(T &out) const {
      if (current)
        out = current->value;
      return current != 0;
    }
  };
  unsigned size() const { return capacity - freeCount; }
  bool first(T &out) const {
    if (size() == 0)
      return false;
    Iterator it(*this);
    return it.get(out);
  }
};
struct SoundGroup : SoundMap<SoundPair> {
  unsigned current, result;
};
typedef SoundMap<SoundGroup *> SoundGroups;
extern SoundMap<SoundGroups *> TransmitterMap_2;
unsigned RadioManager_GetSceneSoundID(unsigned auiSceneID, Reference *arTransmitterRef) {
  unsigned result = ~0u;
  BSReadWriteLock_LockForRead(&RadioStateLock);
  Handle handle;
  SoundGroups *groups;
  SoundGroup *group;
  if (TransmitterMap_2.get(TESObjectREFR_GetHandle(arTransmitterRef, &handle)->value, groups) &&
      groups->get(auiSceneID, group) && group->size() != 0) {
    SoundPair handles;
    unsigned hash;
    BSCRC32_GenerateCRC_2(&hash, group->current, 0);
    SoundGroup::Entry *found = 0;
    if (group->entries) {
      SoundGroup::Entry *e = &group->entries[hash & (group->capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(group->current)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != group->sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      handles = found->value;
    if (!valid)
      group->first(handles);
    if (BSSoundHandle_IsValid(&handles.second))
      result = group->result;
  }
  BSReadWriteLock_UnlockRead(&RadioStateLock);
  return result;
}
}   // namespace ns_RadioManager_GetSceneSoundID

// @f4 0x140cc2f00  game/misc/RadioManager.cpp:2457
namespace ns_RadioManager_GetSceneSoundDuration {
extern BSSpinLock RadioStateLock;
extern void BSReadWriteLock_LockForRead(BSSpinLock *);
extern void BSReadWriteLock_UnlockRead(BSSpinLock *);
extern void BSCRC32_GenerateCRC_2(unsigned *, unsigned, unsigned);
struct Reference;
struct Handle {
  unsigned value;
};
extern Handle *TESObjectREFR_GetHandle(Reference *, Handle *);
struct SoundHandle {
  unsigned instance;
  bool assumeSuccess;
  unsigned char state;
  SoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
struct SoundPair {
  SoundHandle first, second;
};
extern void *BSSoundHandle_GetDuration(const SoundHandle *);
template <class T> struct SoundMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    bool matches(const unsigned &value) const { return key == value; }
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool get(const unsigned &key, T &out) const {
    unsigned hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(key)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }

  struct Iterator {
    Entry *current, *bound;
    bool ready() const { return current >= bound || current->next != 0; }
    void skip() {
      while (!ready())
        ++current;
    }
    Iterator(const SoundMap &map) : current(0), bound(0) {
      if (map.entries) {
        current = map.entries;
        bound = current + map.capacity;
        skip();
      }
    }
    bool get(T &out) const {
      if (current)
        out = current->value;
      return current != 0;
    }
  };
  unsigned size() const { return capacity - freeCount; }
  bool first(T &out) const {
    if (size() == 0)
      return false;
    Iterator it(*this);
    return it.get(out);
  }
};
struct SoundGroup : SoundMap<SoundPair> {
  unsigned current, result;
};
typedef SoundMap<SoundGroup *> SoundGroups;
extern SoundMap<SoundGroups *> TransmitterMap_2;
void *RadioManager_GetSceneSoundDuration(unsigned auiSceneID, Reference *arTransmitterRef) {
  void *result = 0;
  BSReadWriteLock_LockForRead(&RadioStateLock);
  Handle handle;
  SoundGroups *groups;
  SoundGroup *group;
  if (TransmitterMap_2.get(TESObjectREFR_GetHandle(arTransmitterRef, &handle)->value, groups) &&
      groups->get(auiSceneID, group) && group->size() != 0) {
    SoundPair handles;
    unsigned hash;
    BSCRC32_GenerateCRC_2(&hash, group->current, 0);
    SoundGroup::Entry *found = 0;
    if (group->entries) {
      SoundGroup::Entry *e = &group->entries[hash & (group->capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(group->current)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != group->sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      handles = found->value;
    if (!valid)
      group->first(handles);
    result = BSSoundHandle_GetDuration(&handles.second);
  }
  BSReadWriteLock_UnlockRead(&RadioStateLock);
  return result;
}
}   // namespace ns_RadioManager_GetSceneSoundDuration

// @f4 0x140cc3580  game/misc/RadioManager.cpp:2574
namespace ns_RadioManager_RegisterPipboyFrequencyDetectionSink {
// src: reasoned name

extern unsigned char PipboyFrequencyDetectionEventSource[];
void* BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_RegisterSink(void*, void*);

void* RadioManager_RegisterPipboyFrequencyDetectionSink(char* aSink)
{
    return BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_RegisterSink(PipboyFrequencyDetectionEventSource, aSink);
}
}   // namespace ns_RadioManager_RegisterPipboyFrequencyDetectionSink

// @f4 0x140cc35a0  game/misc/RadioManager.cpp:2581
namespace ns_RadioManager_UnregisterPipboyFrequencyDetectionSink {
// src: reasoned name

extern unsigned char PipboyFrequencyDetectionEventSource[];
void* BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_UnregisterSink(void*, void*);

void* RadioManager_UnregisterPipboyFrequencyDetectionSink(char* aSink)
{
    return BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_UnregisterSink(PipboyFrequencyDetectionEventSource, aSink);
}
}   // namespace ns_RadioManager_UnregisterPipboyFrequencyDetectionSink

// @f4 0x140cc35c0  game/misc/RadioManager.cpp:2588
namespace ns_RadioManager_RegisterPipboyTransmitterDetectionSink {
// src: reasoned name

extern unsigned char PipboyTransmitterDetectionEventSource[];
void* BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_RegisterSink(void*, void*);

void* RadioManager_RegisterPipboyTransmitterDetectionSink(char* apSink)
{
    return BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_RegisterSink(PipboyTransmitterDetectionEventSource, apSink);
}
}   // namespace ns_RadioManager_RegisterPipboyTransmitterDetectionSink

// @f4 0x140cc35e0  game/misc/RadioManager.cpp:2595
namespace ns_RadioManager_UnregisterPipboyTransmitterDetectionSink {
extern char PipboyTransmitterDetectionEventSource;
void BSTEventSource_UnregisterSink_RadioManager(void *global, void *object);

void RadioManager_UnregisterPipboyTransmitterDetectionSink(void *apSink) { BSTEventSource_UnregisterSink_RadioManager(&PipboyTransmitterDetectionEventSource, apSink); }
}   // namespace ns_RadioManager_UnregisterPipboyTransmitterDetectionSink

// @f4 0x140cc3600  game/misc/RadioManager.cpp:2602
namespace ns_RadioManager_RegisterPipboyRadioTuningSink {
// src: reasoned name

extern unsigned char PipboyRadioTuningEventSource[];
void* BSTEventSource_RadioManager_PipboyRadioTuningEvent_RegisterSink(void*, void*);

void* RadioManager_RegisterPipboyRadioTuningSink(char* aSink)
{
    return BSTEventSource_RadioManager_PipboyRadioTuningEvent_RegisterSink(PipboyRadioTuningEventSource, aSink);
}
}   // namespace ns_RadioManager_RegisterPipboyRadioTuningSink

// @f4 0x140cc3620  game/misc/RadioManager.cpp:2609
namespace ns_RadioManager_UnregisterPipboyRadioTuningSink {
// src: reasoned name

extern unsigned char PipboyRadioTuningEventSource[];
void* BSTEventSource_RadioManager_PipboyRadioTuningEvent_UnregisterSink(void*, void*);

void* RadioManager_UnregisterPipboyRadioTuningSink(char* aSink)
{
    return BSTEventSource_RadioManager_PipboyRadioTuningEvent_UnregisterSink(PipboyRadioTuningEventSource, aSink);
}
}   // namespace ns_RadioManager_UnregisterPipboyRadioTuningSink

// @f4 0x140cc3640  game/misc/RadioManager.cpp:1104
namespace ns_SceneChannel_Handles_Stop {
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" void BSSoundHandle_FadeOutAndRelease(void* self, uint32_t value);
extern "C" void BSSoundHandle_Release(void* self, uint32_t value);

struct Handles {
    uint8_t unk00[8];
};

extern "C" void SceneChannel_Handles_Stop(Handles* self, uint16_t ausFadeMS)
{
    if (BSSoundHandle_IsValid(&self->unk00[8])) {
        if (ausFadeMS != 0) {
            BSSoundHandle_FadeOutAndRelease(&self->unk00[8], ausFadeMS);
        } else {
            BSSoundHandle_Release(&self->unk00[8], 0);
        }
    }
    if (BSSoundHandle_IsValid(self)) {
        if (ausFadeMS != 0) {
            BSSoundHandle_FadeOutAndRelease(self, ausFadeMS);
            return;
        }
        BSSoundHandle_Release(self, 0);
    }
}
}   // namespace ns_SceneChannel_Handles_Stop

// @f4 0x140cc36d0  game/misc/RadioManager.cpp:1154
namespace ns_SceneChannel_dtor {
void BSTScatterTableBase_KillTable_lambda_90003d2a(void* list, void* out, bool flag);
void BSTScatterTableBase_dtor_Handles(void* list);
void FlushList(char* self) { char* list = self + 8; { char tmp[8]; BSTScatterTableBase_KillTable_lambda_90003d2a(list, tmp, true); } BSTScatterTableBase_dtor_Handles(list); }
}   // namespace ns_SceneChannel_dtor

// @f4 0x140cc3700  game/misc/RadioManager.cpp:1124
namespace ns_SceneChannel_UpdateMusicState {

namespace BSAudioUtil {
    unsigned int SecondsToMilliseconds(float);
}

class SceneChannel {
public:
    uint8_t pad0[0x38];
    float fTime;
    bool bFlag;

    void UpdateMusicState(BSSoundHandle& arhMusic);
};

void SceneChannel::UpdateMusicState(BSSoundHandle& arhMusic) {
    if (arhMusic.IsPlaying()) {
        bFlag = false;
        if (fTime > 0.0f) {
            unsigned __int64 ms = BSAudioUtil::SecondsToMilliseconds(fTime);
            __int64 pos = arhMusic.GetDuration() - ms;
            if (pos > 0) {
                arhMusic.Seek(pos);
            }
            fTime = 0.0f;
        }
    }
}
}   // namespace ns_SceneChannel_UpdateMusicState

// @f4 0x140cc3780  game/misc/RadioManager.cpp:1145
namespace ns_SceneChannel_GetBestHandles {
// addr: 0x140cc3780
// src: reasoned from PC_PDB_2019 0x140cc3780 (SceneChannel::GetBestHandles)

struct Handles { unsigned int h[4]; };

struct SceneEntry
{   static bool IsSlotUnused(const SceneEntry* cur, const SceneEntry* end) { return cur < end && cur->next == nullptr; }
    unsigned int key;                    // 0x00
    Handles value;        // 0x04
    char pad14[4];                       // 0x14
    SceneEntry* next;          // 0x18
};  // size 0x20

struct SceneMap
{
    unsigned int pad0;                   // 0x00
    unsigned int capacity;               // 0x04
    unsigned int free;                   // 0x08
    unsigned int pad0c;                  // 0x0c
    char pad10[0x10];                    // 0x10
    SceneEntry* entries;       // 0x20
};

struct SceneChannel
{
    char pad0[8];                        // 0x00
    SceneMap map;              // 0x08
    char pad30[8];                       // 0x30
    void GetBestHandles(Handles* arOutHandles);
};

bool BSTScatterTableBase_GetAtImpl_Handles(SceneMap* map, void* key, Handles* out);

void SceneChannel::GetBestHandles(Handles* arOutHandles)
{
    SceneMap* map = &this->map;
    if (BSTScatterTableBase_GetAtImpl_Handles(map, pad30, arOutHandles)) return;
    if (map->capacity == map->free) return;
    SceneEntry* it = map->entries;
    if (!it) return;
    SceneEntry* end = it + map->capacity;
    while (SceneEntry::IsSlotUnused(it, end))
        ++it;
    if (it) {
        arOutHandles->h[0] = it->value.h[0];
        arOutHandles->h[1] = it->value.h[1];
        arOutHandles->h[2] = it->value.h[2];
        arOutHandles->h[3] = it->value.h[3];
    }
}
}   // namespace ns_SceneChannel_GetBestHandles

// @f4 0x140cc3800  game/misc/RadioManager.cpp:1164
namespace ns_TransmitterData_dtor {
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

namespace
{
    struct SceneChannel;

    template <class T, unsigned Count>
    struct StaticObjectCache {};

    struct TransmitterData;
}

extern StaticObjectCache<SceneChannel, 32> SceneChannelCache_2; // SceneChannelCache
// StaticObjectCache<SceneChannel, 32>::Release
void StaticObjectCache_SceneChannel_32_Release(StaticObjectCache<SceneChannel, 32>* apCache, SceneChannel* apObject);

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Field names are guesses from their use here; offsets are the real ones.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typename Traits::entry_type* pTable;
};

typedef BSTScatterTableEntry<unsigned int, SceneChannel*, BSTScatterTableDefaultKVStorage> SceneChannelEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, SceneChannel*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<SceneChannelEntry>, 8> >
    SceneChannelTable;
void BSTScatterTableBase_dtor_uint_SceneChannel(SceneChannelTable* apTable);

namespace
{
    struct TransmitterData
    {
        ~TransmitterData();

        void* pUnknown00; // meaning unknown
        SceneChannelTable channels;
    };

    // src: PC_PDB_2019 0x140cc3800
    TransmitterData::~TransmitterData()
    {
        SceneChannelTable& table = channels;
        SceneChannelEntry* pEntry = table.pTable;
        if (pEntry)
        {
            for (unsigned int uiRemaining = table.uiSize; uiRemaining--; ++pEntry)
            {
                if (pEntry->pNext)
                {
                    StaticObjectCache_SceneChannel_32_Release(&SceneChannelCache_2, pEntry->value);
                    pEntry->pNext = 0;
                }
            }
            void* pMemory = table.pTable;
            MemoryManager::GetSingleton().Deallocate(pMemory, false);
            table.uiSize = 0;
            table.pTable = 0;
        }
        else
            table.uiSize = 0;
        table.uiFree = table.uiLastFree = 0;
        BSTScatterTableBase_dtor_uint_SceneChannel(&table);
    }
}
}   // namespace ns_TransmitterData_dtor

// @f4 0x140cc3a00  game/misc/RadioManager.cpp:1576
namespace ns_ReceiverData_RecalcTunedFreq {
struct Object;

struct Context
{
    Object* self;
    float* first;
    float* second;
};

extern float real_7f7fffff;
extern char TransmitterMap_at_8;

void BSTScatterTableBase_ForEachImpl_lambda_a8e809a9(void* target, Context* context);
void ReceiverData_SetTunedFreq(Object* self, float value);

float ReceiverData_RecalcTunedFreq(Object* self)
{
    float second = 0.0f;
    float fclosestFreqDist = real_7f7fffff;
    Context context;
    context.self = self;
    context.first = &fclosestFreqDist;
    context.second = &second;
    BSTScatterTableBase_ForEachImpl_lambda_a8e809a9(&TransmitterMap_at_8, &context);
    ReceiverData_SetTunedFreq(self, second);
    return second;
}
}   // namespace ns_ReceiverData_RecalcTunedFreq

// @f4 0x140cc3b20  game/misc/RadioManager.cpp:1208
namespace ns_ReceiverData_StopStatic {
uint8_t BSSoundHandle_IsValid(char*);
void BSSoundHandle_Release(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ReceiverData_StopStatic(char* self)
{
    uint8_t result1 = BSSoundHandle_IsValid((self + 0x30));
    if (result1 != 0) {
        BSSoundHandle_Release((self + 0x30), 0);
    }
}
}   // namespace ns_ReceiverData_StopStatic

// @f4 0x140cc4400  game/misc/RadioManager.cpp:1605
namespace ns_ReceiverData_ClearRangeMap {

// One chained hash-table slot.
struct HashEntry {
	void* key;                  // 00
	void* value;                // 08
	HashEntry* next;  // 10
};

// The table: bucket array at 0x28.
struct ReceiverData {
	uint8_t unk00[0xc];
	uint32_t count;     // 0c
	uint32_t limit;     // 10
	uint32_t unk14;     // 14
	void* end;          // 18
	uint64_t unk20;
	HashEntry* buckets; // 28
    void ClearRangeMap();
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t RangeInfoCache_2;

void StaticObjectCache_RangeInfo_256_Release(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table and frees its bucket array.
void ReceiverData::ClearRangeMap()
{
	HashEntry* entry = buckets;
	if (entry != 0) {
		uint32_t remaining = count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				StaticObjectCache_RangeInfo_256_Release(&RangeInfoCache_2, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		entry = buckets;
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
		count = 0;
		limit = 0;
		buckets = 0;
		unk14 = 0;
	} else {
		count = 0;
		limit = 0;
		unk14 = 0;
	}
}
}   // namespace ns_ReceiverData_ClearRangeMap

// @f4 0x140cc4800  game/misc/RadioManager.cpp:377
namespace ns_GetTransmitterData {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" bool TESObjectREFR_GetTransmitterData(void* self, void* arg);

extern "C" bool GetTransmitterData(void* ahTransRef, void* arData)
{
    void* sptransRef = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahTransRef, &sptransRef);
    void* ptr = sptransRef;
    if (ptr != nullptr) {
        bool r = TESObjectREFR_GetTransmitterData(ptr, arData);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return r;
    }
    return false;
}
}   // namespace ns_GetTransmitterData

// @f4 0x140cc4880  game/misc/RadioManager.cpp:394
namespace ns_SetSoundPositionFromReceiver {
// Resolves the source object and writes it to the out pointer.
// src: traced callee
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* arg, void** out);

// Assigns the resolved value to the owner.  src: traced callee
extern "C" void BSSoundHandle_SetObjectToFollow(void* self, void* value);

// Assigns the embedded value at obj+0xd0 to the owner.  src: traced callee
extern "C" void BSSoundHandle_SetPosition(void* self, void* value);

// The reference-counted interface that the payload begins with.  src: reasoned name
struct RefCounted {
    void** vtable;        // 0x00
    volatile long count;  // 0x08
};

// The payload reached through the looked-up object.  src: reasoned name
struct Payload;

// The virtual table of the payload: the slot at 0x460 returns the value.
// src: reasoned name
struct PayloadVtable {
    uint8_t pad00[0x460];
    void* (*getValue)(Payload* self);  // 0x460
};

// The payload reached through the looked-up object.  src: reasoned name
struct Payload {
    PayloadVtable* vtable;  // 0x000
    uint8_t pad08[0x18];    // 0x008
    RefCounted refcount;    // 0x020
    uint8_t pad30[0xa0];    // 0x030
    uint8_t embedded;       // 0x0d0
};

// The resolver's object.  src: reasoned name
struct ResolverObject {
    PayloadVtable* vtable;  // 0x00
};

// Looks up the object, hands its value to the owner and releases the lookup
// reference.  src: reasoned name
void SetSoundPositionFromReceiver(void* arHandle, void* ahReceiverRef)
{
    void* spreceiverRef = NULL;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahReceiverRef, &spreceiverRef);
    Payload* object = (Payload*)spreceiverRef;
    if (object == NULL)
        return;

    void* value = object->vtable->getValue(object);
    if (value != NULL)
        BSSoundHandle_SetObjectToFollow(arHandle, value);
    else
        BSSoundHandle_SetPosition(arHandle, &object->embedded);

    RefCounted* ref = &object->refcount;
    long old = _InterlockedExchangeAdd(&ref->count, -1);
    if (((old - 1) & 0x3ff) == 0)
        reinterpret_cast<TESObjectREFR*>(ref)->GetFormComponentType();
}
}   // namespace ns_SetSoundPositionFromReceiver

// @f4 0x140cc4910  game/misc/RadioManager.cpp:411
namespace ns_GetActiveReceivers {
void BSTScatterTableBase_ForEachImpl_lambda_4eb2a017(char*, void*);
extern char ReceiverMap_at_8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GetActiveReceivers(char* arTransData, char* arRcvrA)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arTransData;
    out1.f8 = arRcvrA;
    BSTScatterTableBase_ForEachImpl_lambda_4eb2a017(ReceiverMap_at_8, &out1);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arRcvrA + 0x18));
    bool value3 = value2 > 0;
    return value3;
}
}   // namespace ns_GetActiveReceivers

// @f4 0x140cc4970  game/misc/RadioManager.cpp:413
namespace ns_RadioManager_lambda_4eb2a017_operator_call {
// The predicate that decides whether a candidate object joins the collection.  src: reasoned name
extern "C" bool ReceiverData_ActivelyReceives(void* object, void* parameter);

// A scrap-array allocator together with the block it lends to a BSTArray: the scrap heap, the block, its
// capacity and the element count held in the trailing BSTArrayBase.  src: reasoned name
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;            // 0x00
    void* data;            // 0x08
    uint32_t capacity;     // 0x10
    uint32_t pad14;        // 0x14
    BSTArrayBase base;     // 0x18
};

// The context the collector runs against: the predicate's parameter and the collection to fill.  src: reasoned name
struct CollectorContext {
    void* parameter;                     // 0x00
    BSScrapArrayAllocator* collection;   // 0x08
};

// Adds the object to the collection when the predicate selects it, and keeps the visitor running either way.
// src: reasoned name
int CollectMatchingPointer(void* context, void* unused, void* apRcvrData)
{
    CollectorContext* collector = (CollectorContext*)context;
    if (ReceiverData_ActivelyReceives(apRcvrData, collector->parameter))
    {
        BSScrapArrayAllocator* collection = collector->collection;
        uint32_t capacity = collection->capacity;
        uint32_t index = collection->base.AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(collection), capacity, 8);
        if (index != (uint32_t)-1)
        {
            size_t offset = (size_t)index * 8;
            void** slot = (void**)((char*)collection->data + offset);
            if (slot)
                *slot = apRcvrData;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_4eb2a017_operator_call

// @f4 0x140cc4a00  game/misc/RadioManager.cpp:426
namespace ns_GetFirstActiveReceiver {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiVal, unsigned int auiStart);
}


template <uint32_t IndexBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return uiHandle == other.uiHandle; }

    uint32_t uiHandle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace {

struct ReceiverData;
struct TransmitterData;

struct TransmitterEntry {
    ObjectRefHandle key;
    uint32_t pad04;
    TransmitterData* value;
    TransmitterEntry* next;
};

struct TransmitterTable {
    uint64_t field00;
    uint32_t field08;
    uint32_t uiSize;
    uint64_t field10;
    TransmitterEntry* pSentinel;
    uint64_t field20;
    TransmitterEntry* pEntries;

    bool GetAt(const ObjectRefHandle& arKey, TransmitterData*& arOut) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.uiHandle, 0);

        TransmitterEntry* pFound = nullptr;
        if (pEntries) {
            TransmitterEntry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->next) {
                do {
                    if (pEntry->key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->next;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = (pFound != nullptr);
        if (bFound)
            arOut = pFound->value;
        return bFound;
    }
};

struct ActiveReceiverFunctor {
    ActiveReceiverFunctor(TransmitterData*& arTransData, ReceiverData*& arRetval)
        : pTransData(&arTransData), pRetval(&arRetval) {}

    TransmitterData** pTransData;
    ReceiverData** pRetval;
};

struct ReceiverTable {
    void BSTScatterTableBase_ForEachImpl_lambda_5d8f05d7(const ActiveReceiverFunctor& arFunctor);
    uint64_t field00;
};

}

extern "C" TransmitterTable TransmitterMap_2;
extern "C" ReceiverTable ReceiverMap_at_8;

namespace {

// src: PC_PDB_2019 0x140cc4a00
ReceiverData* GetFirstActiveReceiver(ObjectRefHandle ahTransRef)
{
    ReceiverData* pretval = nullptr;
    TransmitterData* ptransData = nullptr;
    if (TransmitterMap_2.GetAt(ahTransRef, ptransData)) {
        ReceiverMap_at_8.BSTScatterTableBase_ForEachImpl_lambda_5d8f05d7(ActiveReceiverFunctor(ptransData, pretval));
    }
    return pretval;
}

}
}   // namespace ns_GetFirstActiveReceiver

// @f4 0x140cc4af0  game/misc/RadioManager.cpp:432
namespace ns_RadioManager_lambda_5d8f05d7_operator_call {
uint64_t ReceiverData_ActivelyReceives(uint64_t, uint64_t);

bool RadioManager_lambda_5d8f05d7_operator_call(uint64_t *self,uint64_t argument2,uint64_t apRcvrData)

{
  char activelyReceives;

  activelyReceives = (char)(ReceiverData_ActivelyReceives((uint64_t)(apRcvrData),(uint64_t)(*(uint64_t *)*self)));
  if (activelyReceives != '\0') {
    *(uint64_t *)self[1] = apRcvrData;
  }
  return *(int64_t *)self[1] == 0;
}
}   // namespace ns_RadioManager_lambda_5d8f05d7_operator_call

// @f4 0x140cc4b40  game/misc/RadioManager.cpp:469
namespace ns_StopHandlesForReceiver {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class BSSoundHandle
{
public:
    unsigned char BSSoundHandle_IsValid() const;   // GetSoundType (its decorated name is not in the symbol map)
    bool Release(bool abImmediate);

    unsigned int uiSoundID;   // 0x00
    bool bAssumeSuccess;      // 0x04
    unsigned char ucState;    // 0x05
};

namespace
{
struct ReceiverData
{
    unsigned char ucData[0x30];  // 0x00
    BSSoundHandle kStaticSound;  // 0x30
};

struct RadioEntry;

// The radio handle table's key carries no data of its own.
struct RadioKey
{
};

// Radio handle table: scatter-table entries hold the key, the value and the chain link (null when the slot is free).
struct HandleTable
{
    struct Entry
    {
        unsigned __int64 uiKey;  // 0x00
        RadioEntry* pValue;      // 0x08
        Entry* pNext;            // 0x10
    };

    unsigned int uiUnk00;      // 0x00
    unsigned int uiUnk04;      // 0x04
    unsigned int uiUnk08;      // 0x08
    unsigned int uiCapacity;   // 0x0C
    unsigned int uiFree;       // 0x10
    unsigned int uiLastFree;   // 0x14
    Entry* pSentinel;          // 0x18
    unsigned __int64 uiUnk20;  // 0x20
    Entry* pEntries;           // 0x28
};

// The lambda in StopHandlesForReceiver: stops one handle that belongs to the receiver (compiled out of line).
struct StopReceiverHandle
{
    BSContainer::ForEachResult RadioManager_lambda_cfe156ac_operator_call(const RadioKey& arKey, RadioEntry* apEntry) const;   // the lambda's operator()

    ReceiverData* pRcvrData;
};
}

extern HandleTable TransmitterMap_2;

namespace
{
// src: PC_PDB_2019 0x140cc4b40
// Q14: the skip over free slots at the start computes its condition into a bool, which keeps the game's unrotated loop.
void StopHandlesForReceiver(ReceiverData& arRcvrData, bool abStaticToo)
{
    HandleTable::Entry* pEntries = TransmitterMap_2.pEntries;
    unsigned int uiCapacity = TransmitterMap_2.uiCapacity;
    StopReceiverHandle kFunctor = { &arRcvrData };

    HandleTable::Entry* pIter = 0;
    HandleTable::Entry* pLast = 0;
    if (pEntries)
    {
        pIter = pEntries;
        pLast = pEntries + uiCapacity;
        while (true)
        {
            bool bSkip = pIter < pLast && !pIter->pNext;
            if (!bSkip)
                break;
            ++pIter;
        }
    }

    HandleTable::Entry* pEnd = 0;
    if (pEntries)
        pEnd = pEntries + uiCapacity;

    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    while (pIter != pEnd && eResult == BSContainer::FER_CONTINUE)
    {
        RadioKey kKey;
        eResult = kFunctor.RadioManager_lambda_cfe156ac_operator_call(kKey, pIter->pValue);
        do
            ++pIter;
        while (pIter < pLast && !pIter->pNext);
    }

    if (abStaticToo && arRcvrData.kStaticSound.BSSoundHandle_IsValid())
        arRcvrData.kStaticSound.Release(false);
}
}

// Keeps the unit's copy alive for the check.
void (*const DAT_StopHandlesForReceiver)(ReceiverData&, bool) = StopHandlesForReceiver;
}   // namespace ns_StopHandlesForReceiver

// @f4 0x140cc4c30  game/misc/RadioManager.cpp:471
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_RadioManager_lambda_cfe156ac_operator_call {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PDB 1.10.155 (the lambda target, its parameter, and the class, base, member, method, parameter
// and enumerator names, the closures' members and layouts; untouched ranges are gaps named by their offset)


// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: its instance derives from HandleDetail::AsKeyStorage, which holds
// the key and the value with QKey and QValue; they are written in this struct)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    TLookupKey QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey.iBits, 0);
        return uiHash;
    }
};


// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    TLookup QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, the functor, ConditionalRemoveAt and the two GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (the extract-value functor: its member, its constructor taking the value store and its call operator)
    struct AlwaysMatchExtractValueFunctor
    {
        AlwaysMatchExtractValueFunctor(ValueType* apValueStore) : pValueStore(apValueStore) {}

        bool operator()(const KeyType&, const ValueType& arValue) const
        {
            *pValueStore = arValue;
            return true;
        }

        ValueType* pValueStore;
    };

    template <class TFunctor>
    bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, TFunctor& arFunctor)
    {
        bool bRemoved = false;
        if (apTable)
        {
            EntryType* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            EntryType* pPrevious = 0;
            if (pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey().iBits == arKey.iBits && arFunctor(pEntry->QKey(), pEntry->QValue()))
                    {
                        bRemoved = true;
                        EntryType* pNext = pEntry->pNext;
                        if (pNext == pTerminator)
                        {
                            if (pPrevious)
                                pPrevious->pNext = pTerminator;
                            pEntry->pNext = 0;
                        }
                        else
                        {
                            pEntry->pNext = 0;
                            memcpy_s(pEntry, sizeof(EntryType), pNext, sizeof(EntryType));
                            pNext->pNext = 0;
                        }
                        ++uiFree;
                        break;
                    }
                    pPrevious = pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return bRemoved;
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey().iBits == aKey.iBits)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

class lambda_d6be22a3b775f4dd5537def9b5f44290;

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, GetAtImpl, RemoveAtImpl and the member template ForEachImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (the const iterator: its constructors, the empty-slot test, the comparison and the increment)
    struct ConstIterator
    {
        // Q14: begin() is the only caller that reaches this constructor, so the arm for the end position is never run;
        // its shape (the end pointer stored first, then copied) still decides which registers the inlined loop gets.
        ConstIterator(const BSTScatterTableBase* apParent, bool abBegin) : pCurr(0), pEnd(0)
        {
            if (apParent->pTable)
            {
                pEnd = apParent->pTable + apParent->uiSize;
                if (abBegin)
                {
                    pCurr = apParent->pTable;
                    while (IsEmptySlot())
                        ++pCurr;
                }
                else
                {
                    pCurr = pEnd;
                }
            }
        }
        // Q14: pEnd is a plain pointer so that the parent constructor can copy it into pCurr.
        ConstIterator(EntryType* apCurr, EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}
        ConstIterator(const ConstIterator& aRhs) : pCurr(aRhs.pCurr), pEnd(aRhs.pEnd) {}
        bool IsEmptySlot() const { return pCurr < pEnd && pCurr->pNext == 0; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        const ConstIterator& operator++()
        {
            do
            {
                ++pCurr;
            } while (pCurr < pEnd && pCurr->pNext == 0);
            return *this;
        }

        EntryType* pCurr;
        EntryType* pEnd;
    };

    ConstIterator begin() const { return ConstIterator(this, true); }
    // Q14: the end position is built from the two-pointer constructor (the second pointer is never read) rather than
    // from the parent constructor above: the ternary keeps the null store after the non-null arm, where the game has it.
    ConstIterator end() const { return ConstIterator(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0); }

    template <class TFunctor>
    void ForEachImpl(const TFunctor& aFunctor) const
    {
        ConstIterator iter = begin();
        ConstIterator iterEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (iter != iterEnd)
        {
            if (eResult != BSContainer::Continue)
                break;
            eResult = aFunctor(iter.pCurr->QKey(), iter.pCurr->QValue());
            ++iter;
        }
    }

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

    bool RemoveAtImpl(const KeyType& aKey, ValueType& aValue)
    {
        typename BSTScatterTableKernel<TTraits>::AlwaysMatchExtractValueFunctor functor(&aValue);
        return this->ConditionalRemoveAt(pTable, this->Hash(aKey), aKey, functor);
    }

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt, RemoveAt and the member template ForEach)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }

    bool RemoveAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) { return this->RemoveAtImpl(aKey, aValue); }

    template <class TFunctor>
    void ForEach(const TFunctor& aFunctor) const
    {
        this->ForEachImpl(aFunctor);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PC_PDB_2019 0x141ac88c0 (Release); src: PDB 1.10.155 (class BSSoundHandle: the members and the default constructor; IsValid under its placeholder)
class BSSoundHandle
{
public:
    BSSoundHandle() : iSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}

    // BSSoundHandle::IsValid (src: PDB 1.10.155): the shared map has no name at this address.
    bool IsValid() const;

    bool Release(bool abImmediate);

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};


namespace
{
    // src: PDB 1.10.155 (struct RangeInfo: the synced member; the size, 0x40; untouched ranges are gaps named by their offset)
    struct RangeInfo
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint32_t unk38;
        uint8_t unk3c;
        bool IsSynced;  // 3d
        uint8_t unk3e;
        uint8_t unk3f;
    };

    struct ReceiverData;
    struct TransmitterData;

    // src: PDB 1.10.155 (struct SceneChannel: the nested handles, the members; the size, 0x40)
    struct SceneChannel
    {
        // src: PDB 1.10.155 (struct Handles: the members; the size, 0x10)
        struct Handles
        {
            BSSoundHandle hVoice;  // 00
            BSSoundHandle hMusic;  // 08
        };

        BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, Handles, BSTDefaultScatterTable> ReceiverMap;  // 00
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PrimaryReceiver;                                          // 30
        unsigned int uiSoundID;                                                                                                     // 34
        float fDesiredDuration;                                                                                                   // 38
        bool bSoundQueued;                                                                                                        // 3c
    };

    // src: PDB 1.10.155 (struct ReceiverData: the members; the size, 0x60)
    struct ReceiverData
    {
        BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, RangeInfo*, BSTDefaultScatterTable> RangeMap;  // 00
        BSSoundHandle hStatic;                                                                                                      // 30
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRcvrRef;                                                  // 38
        const BGSSoundOutput* pOutputModel;                                                                                         // 40
        float fTunedFreq;                                                                                                           // 48
        float fCurrFreq;                                                                                                            // 4c
        float fVolume;                                                                                                              // 50
        float fLastTotalStatic;                                                                                                     // 54
        float fFreqStatic;                                                                                                          // 58
        bool bEnabled;                                                                                                              // 5c
        bool NoStatic;                                                                                                              // 5d
    };

    // src: PDB 1.10.155 (struct TransmitterData: the members; the size, 0x40)
    struct TransmitterData
    {
        BSTHashMap<unsigned int, SceneChannel*, BSTDefaultScatterTable> SceneMap;  // 00
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;            // 30
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRepeaterSource; // 34
        float fFreq;                                                                     // 38
        unsigned short usRegCount;                                                       // 3c
        bool bPlayerDetected;                                                            // 3e
    };
}

// src: PDB 1.10.155 (the closure's member in its order and kind, its constructor and its call operator with its parameters): the lambda inside
// StopHandlesForReceiver's lambda, which removes the receiver from one scene channel's receiver map and releases the removed channel's sounds
class lambda_d6be22a3b775f4dd5537def9b5f44290
{
public:
    lambda_d6be22a3b775f4dd5537def9b5f44290(ReceiverData& aarRcvrData) : arRcvrData(aarRcvrData) {}

    BSContainer::ForEachResult operator()(unsigned int, SceneChannel* apChannel) const
    {
        SceneChannel::Handles handles;
        if (apChannel->ReceiverMap.RemoveAt(arRcvrData.hRcvrRef, handles))
        {
            if (handles.hMusic.IsValid())
                handles.hMusic.Release(false);
            if (handles.hVoice.IsValid())
                handles.hVoice.Release(false);
        }
        return BSContainer::Continue;
    }

    ReceiverData& arRcvrData;
};

// src: PDB 1.10.155 (the closure's member in its order and kind, its call operator with its parameters): StopHandlesForReceiver's lambda,
// which removes the receiver from every scene channel of a transmitter and clears the receiver's synced state for that transmitter
class lambda_cfe156acb178deb52b9705221a9fccdd
{
public:
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& __formal, TransmitterData* apTransData) const;

    ReceiverData& arRcvrData;
};

// src: PC_PDB_2019 0x140cc4c30 (the lambda's call operator)
BSContainer::ForEachResult lambda_cfe156acb178deb52b9705221a9fccdd::operator()(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& __formal, TransmitterData* apTransData) const
{
    apTransData->SceneMap.ForEach(lambda_d6be22a3b775f4dd5537def9b5f44290(arRcvrData));

    RangeInfo* pRangeInfo = 0;  // Q14: holds the range entry found in the receiver's range map, kept for the bytes (the PDB lists no such local)
    if (arRcvrData.RangeMap.GetAt(apTransData->hRef, pRangeInfo))
        pRangeInfo->IsSynced = false;
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_cfe156ac_operator_call
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140cc4e40  game/misc/RadioManager.cpp:473
namespace ns_RadioManager_lambda_d6be22a3_operator_call {
struct SoundData
{
    uint64_t unk00;
    uint64_t NodeName_pData;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t channelID;
};

struct Closure
{
    SoundData* data;
};

struct SoundChannel
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* source;
};

struct ChannelObject
{
    uint64_t unk00;
    SoundChannel channel;
};

struct SoundHandle
{
    uint32_t soundID;
    uint8_t status;
    uint8_t status_hi;
    uint16_t unk06;
};

void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t value, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_Handles(SoundChannel* channel, void* source, uint32_t crc, uint32_t* channelID, SoundHandle** handles);
bool BSSoundHandle_IsValid(SoundHandle* handle);
bool BSSoundHandle_Release(SoundHandle* handle, bool flag);

// src: PC_PDB_2019 0x140cc4e40
int RadioManager_lambda_d6be22a3_operator_call(Closure* closure, void*, ChannelObject* channelObject)
{
    SoundData* data = closure->data;
    SoundHandle handles[2];
    handles[0].soundID = 0xffffffff;
    handles[0].status = 0x0; handles[0].status_hi = 0x0;
    handles[1].soundID = 0xffffffff;
    handles[1].status = 0x0; handles[1].status_hi = 0x0;

    uint32_t crc;
    SoundChannel* channel = &channelObject->channel;
    BSCRC32_GenerateCRC_2(crc, data->channelID, 0);

    SoundHandle* handleList = &handles[0];
    if (BSTScatterTableKernel_ConditionalRemoveAt_Handles(channel, channel->source, crc, &data->channelID, &handleList))
    {
        if (BSSoundHandle_IsValid(&handles[1]))
            BSSoundHandle_Release(&handles[1], false);
        if (BSSoundHandle_IsValid(&handles[0]))
            BSSoundHandle_Release(&handles[0], false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_d6be22a3_operator_call

// @f4 0x140cc4f00  game/misc/RadioManager.cpp:500
namespace ns_SyncToTransmitter {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x0000
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


struct ReceiverSlot {
    uint8_t unk00[0x3d];
    bool synced;
};

namespace A0xa30a2e76 {
struct ReceiverData {
    BSTHashMap<uint32_t, ReceiverSlot*, BSTDefaultScatterTable> map;
};

struct TransmitterData {
    BSTHashMap<uint32_t, ReceiverSlot*, BSTDefaultScatterTable> map;
    uint32_t key;
};
}

extern "C" void BSTScatterTableBase_ForEachImpl_lambda_27f8f9c3(void* table, void* functor);

namespace {

// src: PC_PDB_2019 0x140cc4f00
bool SyncToTransmitter(A0xa30a2e76::ReceiverData& arNewRcvrData, A0xa30a2e76::TransmitterData& arTransData)
{
    bool bsynced = false;
    struct Functor {
        A0xa30a2e76::ReceiverData& rcvr;
        bool& synced;
        Functor(A0xa30a2e76::ReceiverData& r, bool& s) : rcvr(r), synced(s) {}
    } functor(arNewRcvrData, bsynced);
    BSTScatterTableBase_ForEachImpl_lambda_27f8f9c3(&arTransData.map.table, &functor);

    ReceiverSlot* slot;
    if (arNewRcvrData.map.GetAt(arTransData.key, slot))
        slot->synced = true;
    return bsynced;
}

}
}   // namespace ns_SyncToTransmitter

// @f4 0x140cc4fd0  game/misc/RadioManager.cpp:503
// Two values carried by the visitor.
struct VisitorPair {
    void* first;
    void* second;
};

struct VisitedEntry {
    void* key;
    char children[8];
};

// The pair plus the entry being visited, handed to the child walk.
struct VisitorFrame {
    VisitorPair pair;
    VisitedEntry** entry;
};

void BSTScatterTableBase_ForEachImpl_Handles(void* children, VisitorFrame* frame);

// src: reasoned name (forwards the visitor's pair and the current entry to the walk over the entry's children; always continues)
int VisitEntryChildren(const VisitorPair* pair, void* unused, VisitedEntry* entry)
{
    VisitorFrame frame;
    frame.pair.first = pair->first;
    frame.pair.second = pair->second;
    frame.entry = &entry;
    BSTScatterTableBase_ForEachImpl_Handles(entry->children, &frame);
    return 1;
}

// @f4 0x140cc5430  game/misc/RadioManager.cpp:516
namespace ns_RadioManager_lambda_5e42481a_operator_call {
// addr: 0x140cc5430
// src: PC_PDB_2019 0x140cc5430
// src: public symbols


class TESFileArray;
class BGSSoundOutput
{
public:
    void* vtbl;
    TESFileArray* SourceFiles_pArray;
    void* field10;
    void* field18;
    char  outputModel[8];                 // +0x20
};

class BGSSoundCategory
{
public:
    void* vtbl;
    TESFileArray* SourceFiles_pArray;
    void* field10;
    void* field18;
    void* field20;
    void* strFullName_StringData_pData;
    char  category[8];                    // +0x30
};

struct BSPointerHandle
{
    unsigned int value;
};

struct RadioTarget
{
    char pad[0x30];
    int  tunedId;                         // +0x30
};

struct RadioTargetRef
{
    RadioTarget* target;
};

struct RadioReceiver
{
    char pad[0x38];
    BSPointerHandle object;     // +0x38
    BGSSoundOutput* output;     // +0x40
};

struct RadioCategoryRef
{
    BGSSoundCategory* category;
};

struct SetupSoundClosure
{
    RadioTargetRef*   targetRef;
    int*                        tunedId;
    bool*                       pipboyVoice;
    RadioReceiver*    receiver;
    RadioCategoryRef* categoryRef;
};

struct SoundBase
{
    unsigned int id;
    unsigned char flag;
    unsigned char flag2;
};

struct ManagerBase
{
};


BSAudioManager* BSAudioManager_QInstance();
void  SetSoundPositionFromReceiver(BSSoundHandle& arhDestination, const BSPointerHandle& ahObject);
BGSSoundOutput* BGSAudio_QPipboyVoiceOutputModel();

void RadioManager_lambda_5e42481a_operator_call(SetupSoundClosure* apClosure, BSSoundHandle& arhSource,
                   BSSoundHandle& arhDestination, bool aIsVoice)
{
    unsigned int uiFlags = 0x8000;
    if (aIsVoice)
        uiFlags = 0;
    uiFlags |= 0x90;

    BSAudioManager_QInstance()->GetSyncedPlaybackSoundHandle(arhDestination, arhSource, uiFlags);

    apClosure->targetRef->target->tunedId = *apClosure->tunedId;

    if (!*apClosure->pipboyVoice)
    {
        BSPointerHandle hObject = apClosure->receiver->object;
        SetSoundPositionFromReceiver(arhDestination, hObject);
    }

    BGSSoundOutput* pOutput;
    if (*apClosure->pipboyVoice && aIsVoice)
        pOutput = BGSAudio_QPipboyVoiceOutputModel();
    else
        pOutput = apClosure->receiver->output;

    arhDestination.SetOutputModel(pOutput ? reinterpret_cast<const BSISoundOutputModel*>(pOutput->outputModel) : nullptr);

    BGSSoundCategory* pCategory = apClosure->categoryRef->category;
    arhDestination.SetSoundCategory(pCategory ? reinterpret_cast<const BSISoundCategory*>(pCategory->category) : nullptr, 0);

    if (arhSource.IsPlaying() || arhSource.IsPaused())
        arhDestination.Play();
}
}   // namespace ns_RadioManager_lambda_5e42481a_operator_call

// @f4 0x140cc5540  game/misc/RadioManager.cpp:558
namespace ns_TrySyncPlayback {
void BSTScatterTableBase_ForEachImpl_lambda_8f3db67f(char*, void*);
extern char TransmitterMap_at_8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t TrySyncPlayback(char* arNewRcvr)
{
    struct Local20 {
        char* f0;
        void* f8;
    };
    Local20 out1;
    uint8_t bsynced;
    out1.f0 = arNewRcvr;
    bsynced = 0x0;
    out1.f8 = &bsynced;
    BSTScatterTableBase_ForEachImpl_lambda_8f3db67f(TransmitterMap_at_8, &out1);
    uint8_t value2 = bsynced;
    return value2;
}
}   // namespace ns_TrySyncPlayback

// @f4 0x140cc55a0  game/misc/RadioManager.cpp:562
namespace ns_RadioManager_lambda_8f3db67f_operator_call {
extern bool ReceiverData_ActivelyReceives(void* receiver, void* apTransData);
extern bool SyncToTransmitter(void* receiver, void* apTransData);

struct RadioSyncCapture {
    void* receiver;
    bool* flag;
};

// src: PC_PDB_2019 0x140cc55a0
int RadioManager_lambda_8f3db67f_operator_call(RadioSyncCapture* self, void* __formal, void* apTransData) {
    if (ReceiverData_ActivelyReceives(self->receiver, apTransData)) {
        *self->flag = SyncToTransmitter(self->receiver, apTransData) || *self->flag;
    }
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_8f3db67f_operator_call

// @f4 0x140cc5600  game/misc/RadioManager.cpp:575
namespace ns_InitPipboyReceiver {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x38];
    int m38;
    uint8_t pad3c[0x4];
    void* m40;
};

struct Object2
{
    uint8_t pad0[0x38];
    int m38;
    uint8_t pad3c[0x4];
    uint64_t m40;
    int m48;
    uint8_t pad4c[0x4];
    uint64_t m50;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20;
};

extern Object* pPipboyReceiver;
extern unsigned char ReceiverMap_at_8[];
extern unsigned char RadioStateLock[];
extern unsigned char ReceiverDataCache[];
extern void* ReceiverMap_pTable;
extern void* pPlayer_2;
void TESObjectREFR_GetHandle(void*, void*);
void* BGSAudio_QPipboyMusicOutputModel(int);
unsigned char BSTScatterTableKernel_SetAt_RadioManager_2(void*, void*, int, void*, void*, void*);
void* StaticObjectCache_ReceiverData_64_Acquire(void*);
void BSTScatterTableBase_Rehash_ReceiverData(void*);
void BSCRC32_GenerateCRC_2(void*, int, int);
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

void InitPipboyReceiver()
{
    int hplayerRef;
    char tmp3;
    int tmp2;
    BSReadWriteLock_LockForWrite(RadioStateLock);
    pPipboyReceiver = (Object*)StaticObjectCache_ReceiverData_64_Acquire(ReceiverDataCache);
    TESObjectREFR_GetHandle(pPlayer_2, &hplayerRef);
    Object* receiver = pPipboyReceiver;
    int handleValue = hplayerRef;
    receiver->m38 = handleValue;
    void* result = BGSAudio_QPipboyMusicOutputModel(handleValue);
    pPipboyReceiver->m40 = result;
    BSCRC32_GenerateCRC_2(&tmp2, hplayerRef, 0);
    int value = tmp2;
    Object** receiverPtr = &pPipboyReceiver;
    if ((BSTScatterTableKernel_SetAt_RadioManager_2(ReceiverMap_at_8, ReceiverMap_pTable, tmp2, &hplayerRef, receiverPtr, &tmp3)) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_ReceiverData(ReceiverMap_at_8);
        } while ((BSTScatterTableKernel_SetAt_RadioManager_2(ReceiverMap_at_8, ReceiverMap_pTable, value, &hplayerRef, receiverPtr, &tmp3)) == 0);
    }
    BSReadWriteLock_UnlockWrite(RadioStateLock);
}
}   // namespace ns_InitPipboyReceiver

// @f4 0x140cc5700  game/misc/RadioManager.cpp:590
namespace ns_RadioPathSearch {
class TESObjectREFR;


class BSPathingLockData;

extern void* BSTSingletonSDMBase_pinstanceS_Pathing;

void Pathing_MakePathingLocation_TESObjectREFR(void* pathing, BSPathingLocation* location, const TESObjectREFR* refr);
float Pathing_ComputeTeleportDoorPathLength(void* pathing, const BSPathingLocation* start, const BSPathingLocation* end, float maxRange, BSPathingLockData* lockData, int disposition);
void BSPathingLocation_dtor(BSPathingLocation* location);

namespace
{

// src: PC_PDB_2019 0x140cc5700
float RadioPathSearch(TESObjectREFR& arTransmitter, TESObjectREFR& arReceiver, float aMaxRange)
{
    BSPathingLocation start;
    BSPathingLocation end;
    Pathing_MakePathingLocation_TESObjectREFR(BSTSingletonSDMBase_pinstanceS_Pathing, &start, &arTransmitter);
    Pathing_MakePathingLocation_TESObjectREFR(BSTSingletonSDMBase_pinstanceS_Pathing, &end, &arReceiver);
    float result = Pathing_ComputeTeleportDoorPathLength(BSTSingletonSDMBase_pinstanceS_Pathing, &start, &end, aMaxRange, nullptr, 3);
    BSPathingLocation_dtor(&end);
    BSPathingLocation_dtor(&start);
    return result;
}

}
}   // namespace ns_RadioPathSearch

// @f4 0x140cc5d60  game/misc/RadioManager.cpp:677
namespace ns_RadioManager_lambda_a048067f_helper_func_cdecl {
void RadioManager_lambda_a048067f_operator_call(uint32_t, uint32_t*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void RadioManager_lambda_a048067f_helper_func_cdecl(char* ahTransRef, void* apTransData)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(ahTransRef);
    out1 = value1;
    RadioManager_lambda_a048067f_operator_call(0, &out1, apTransData);
}
}   // namespace ns_RadioManager_lambda_a048067f_helper_func_cdecl

// @f4 0x140cc5e20  game/misc/RadioManager.cpp:984
namespace ns_PlayDetectionMessage {
extern "C" uint8_t bFirstUpdate;
extern "C" const char* sRadioStationDefaultName_uValue_str;
extern SettingT<GameSettingCollection> sRadioStationDiscovered;
extern SettingT<GameSettingCollection> sRadioSignalLost;

const char* TESObjectREFR_GetDisplayFullName(void* p);
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
void SendHUDMessage_ShowRadioMessage(const char* s);

void PlayDetectionMessage(bool abFound, void* apTransRef) {
    if (bFirstUpdate) {
        return;
    }
    Setting* s = abFound ? (Setting*)&sRadioStationDiscovered : (Setting*)&sRadioSignalLost;
    const char* name = apTransRef ? TESObjectREFR_GetDisplayFullName(apTransRef) : 0;
    if (!name || !*name) {
        name = sRadioStationDefaultName_uValue_str;
    }
    char message[1024];
    FormatTextBuffer(message, 1024, s->uValue.str, name);
    SendHUDMessage_ShowRadioMessage(message);
}
}   // namespace ns_PlayDetectionMessage

// @f4 0x140cc5ea0  game/misc/RadioManager.cpp:1002
namespace ns_IsAnyOtherDetected {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};


template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.handle, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace A0xa30a2e76 {
struct TransmitterData {
    uint8_t unk00[0x3e];
    bool bDetected;
};
}

struct DetectedVisitor {
    bool& botherDetected;
    const ObjectRefHandle& aQueryRepeater;
    A0xa30a2e76::TransmitterData*& potherTransData;
};

struct ConstShim {
    DetectedVisitor& functor;
};

namespace A0xa30a2e76 {
struct RepeaterData {
    uint64_t unk00;
    struct Set {
        void BSTScatterTableBase_ForEachImpl_lambda_16aee748(ConstShim& functor) const; // ForEachImpl<SetForEachConstShimFunctor<lambda>>
    } repeaters;
};
}

typedef BSTHashMap<ObjectRefHandle, A0xa30a2e76::TransmitterData*, BSTDefaultScatterTable> TransmitterMap;
typedef BSTHashMap<ObjectRefHandle, A0xa30a2e76::RepeaterData*, BSTDefaultScatterTable> RepeaterMap;

extern TransmitterMap TransmitterMap_2;
extern RepeaterMap RepeaterMap_2;

namespace {

// src: PC_PDB_2019 0x140cc5ea0
bool IsAnyOtherDetected(ObjectRefHandle aQueryRepeater, ObjectRefHandle aRepeaterSource)
{
    A0xa30a2e76::TransmitterData* potherTransData = 0;
    if (TransmitterMap_2.GetAt(aRepeaterSource, potherTransData) && potherTransData->bDetected)
        return true;

    bool otherDetected = false;
    A0xa30a2e76::RepeaterData* prepeaters;
    if (RepeaterMap_2.GetAt(aRepeaterSource, prepeaters)) {
        DetectedVisitor visitor = { otherDetected, aQueryRepeater, potherTransData };
        ConstShim shim = { visitor };
        prepeaters->repeaters.BSTScatterTableBase_ForEachImpl_lambda_16aee748(shim);
    }
    return otherDetected;
}

}
}   // namespace ns_IsAnyOtherDetected

// @f4 0x140cc6030  game/misc/RadioManager.cpp:1009
namespace ns_RadioManager_lambda_16aee748_operator_call {
struct HandleTable;

struct HandleEntry
{
    char pad00[0x3E];
    bool active;  // 3E
};

extern HandleTable TransmitterMap_at_8;

bool BSTScatterTableBase_GetAtImpl_TransmitterData(HandleTable* table, const uint32_t& handle, HandleEntry*& entry);

struct FindOtherActiveVisitor
{
    bool* found;                 // 00
    const uint32_t* skipHandle;  // 08
    HandleEntry** entry;         // 10
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

BSContainer::ForEachResult RadioManager_lambda_16aee748_operator_call(FindOtherActiveVisitor* visitor, const uint32_t& aRepeaterRef)
{
    *visitor->found = aRepeaterRef != *visitor->skipHandle && BSTScatterTableBase_GetAtImpl_TransmitterData(&TransmitterMap_at_8, aRepeaterRef, *visitor->entry) &&
                      (*visitor->entry)->active;
    return *visitor->found ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_RadioManager_lambda_16aee748_operator_call

// @f4 0x140cc63c0  game/misc/RadioManager.cpp:1156
namespace ns_RadioManager_lambda_90003d2a_operator_call {
uint8_t BSSoundHandle_IsValid(char*);
void BSSoundHandle_Release(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t RadioManager_lambda_90003d2a_operator_call(char* self, char* parameter0, char* arHandles)
{
    uint8_t result1 = BSSoundHandle_IsValid((arHandles + 0x8));
    if (result1 != 0) {
        BSSoundHandle_Release((arHandles + 0x8), 0);
    }
    uint8_t result4 = BSSoundHandle_IsValid(arHandles);
    if (result4 != 0) {
        BSSoundHandle_Release(arHandles, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_90003d2a_operator_call

// @f4 0x140cc6420  game/misc/RadioManager.cpp:1159
namespace ns_RadioManager_lambda_90003d2a_helper_func_cdecl {
struct Handle
{
    void* object;
};

bool BSSoundHandle_IsValid(Handle* handle);
void BSSoundHandle_Release(Handle* handle, void* arg);

struct HandlePair
{
    Handle first;
    Handle second;
};

struct Owner
{
    int RadioManager_lambda_90003d2a_helper_func_cdecl(const HandlePair* source);
};

int Owner::RadioManager_lambda_90003d2a_helper_func_cdecl(const HandlePair* arHandles)
{
    __declspec(align(16)) HandlePair pair = *arHandles;
    if (BSSoundHandle_IsValid(&pair.second))
        BSSoundHandle_Release(&pair.second, 0);
    if (BSSoundHandle_IsValid(&pair.first))
        BSSoundHandle_Release(&pair.first, 0);
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_90003d2a_helper_func_cdecl

// @f4 0x140cc6480  game/misc/RadioManager.cpp:1167
namespace ns_RadioManager_lambda_11de3acc_operator_call {
extern unsigned char SceneChannelCache_2[];
void StaticObjectCache_SceneChannel_32_Release(void*, void*, void*);

int RadioManager_lambda_11de3acc_operator_call(void* apArg1, void* apArg2, void* apChannel)
{
    StaticObjectCache_SceneChannel_32_Release(SceneChannelCache_2, apChannel, apChannel);
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_11de3acc_operator_call

// @f4 0x140cc64b0  game/misc/RadioManager.cpp:1170
namespace ns_RadioManager_lambda_11de3acc_helper_func_cdecl {
extern unsigned char SceneChannelCache_2[];
void StaticObjectCache_SceneChannel_32_Release(void*);

int RadioManager_lambda_11de3acc_helper_func_cdecl()
{
    StaticObjectCache_SceneChannel_32_Release(SceneChannelCache_2);
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_11de3acc_helper_func_cdecl

// @f4 0x140cc6ba0  game/misc/RadioManager.cpp:1406
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_RadioManager_lambda_e937ea77_operator_call {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// The range result a radio distance check fills in (RadioManager.cpp's RangeInfo; layout from its use, field names
// assumed).
struct RangeInfo
{
    NiPoint3 kReceiverPos;         // 0x00
    NiPoint3 kTransmitterPos;      // 0x0c
    char cData18[0x20 - 0x18];
    unsigned int uiReceiverData;   // 0x20
    unsigned int uiTransmitterData; // 0x24
    float fDistance;               // 0x28
    float fSignal;                 // 0x2c
    float fNextCheck;              // 0x30
    char cData34[0x3e - 0x34];
    bool bInRange;                 // 0x3e
};

extern float fRadioMinSignalLevel_uValue_str;   // the weakest signal inside the outer radius

// Limits a value to a range.
inline float Clamp(float afValue, float afMin, float afMax)
{
    if (afValue > afMin)
    {
        if (afValue >= afMax)
            return afMax;
    }
    else
    {
        afValue = afMin;
    }
    return afValue;
}

// The captures of the lambda in RadioManager.cpp (all by reference), in order.
struct RangeResultWriter
{
    void RadioManager_lambda_e937ea77_operator_call(float aDist, float aInnerRad, float aOuterRad, float aNextCheck) const;

    RangeInfo*& rpRangeInfo;                // 0x00
    const NiPoint3& rkReceiverPos;          // 0x08
    const NiPoint3& rkTransmitterPos;       // 0x10
    const unsigned int& ruiReceiverData;    // 0x18
    const unsigned int& ruiTransmitterData; // 0x20
    bool& rbFound;                          // 0x28
};

// Fills in the range result for a distance: the two positions, the distance, the signal (full inside the inner radius,
// fading to none at the outer one, and never below the minimum while inside the outer radius), when to check again, and
// whether the receiver is in range.
// src: PC_PDB_2019 0x140cc6ba0
void RangeResultWriter::RadioManager_lambda_e937ea77_operator_call(float aDist, float aInnerRad, float aOuterRad, float aNextCheck) const
{
    float fSignal = (aDist - aOuterRad) / (aInnerRad - aOuterRad);
    rpRangeInfo->kReceiverPos = rkReceiverPos;
    rpRangeInfo->kTransmitterPos = rkTransmitterPos;
    rpRangeInfo->uiReceiverData = ruiReceiverData;
    rpRangeInfo->uiTransmitterData = ruiTransmitterData;
    rpRangeInfo->fDistance = aDist;
    fSignal = Clamp(fSignal, 0.0f, 1.0f);
    if (!(aDist > aOuterRad) && !(fSignal >= fRadioMinSignalLevel_uValue_str))
        fSignal = fRadioMinSignalLevel_uValue_str;
    rpRangeInfo->fSignal = fSignal;
    rpRangeInfo->fNextCheck = aNextCheck;
    rpRangeInfo->bInRange = aOuterRad >= aDist;
    rbFound = true;
}
}   // namespace ns_RadioManager_lambda_e937ea77_operator_call
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140cc6c80  game/misc/RadioManager.cpp:1507
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* RadioManager_lambda_689284be_ctor(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}

// @f4 0x140cc6ca0  game/misc/RadioManager.cpp:1497
namespace ns_RadioManager_lambda_689284be_operator_call {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

inline unsigned int HashKey(unsigned int key) { return key; }
inline unsigned int HashKey(const BSPointerHandle<TESObjectREFR>& key) { return key.handle; }

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, HashKey(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    static void* operator new(size_t, void* memory) { return memory; }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};


typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace A0xa30a2e76 {
struct TransmitterData {
    uint8_t unk00[0x28];
    float fMinRange;
    float fMaxRange;
    uint8_t unk30[0x0e];
    bool bDetected;
};

struct RepeaterRange {
    uint8_t unk00[0x34];
    float fMinRange;
    float fMaxRange;
    bool bDetected;
};
}

typedef BSTHashMap<ObjectRefHandle, A0xa30a2e76::TransmitterData*, BSTDefaultScatterTable> TransmitterMap;

template <class T>
inline const T& Min(const T& a, const T& b) { return a < b ? a : b; }
template <class T>
inline const T& Max(const T& a, const T& b) { return a > b ? a : b; }

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace {

// the repeater visitor of RadioManager (a lambda capturing by reference)
struct RepeaterVisitor {
    const TransmitterMap& rtransmitters;
    A0xa30a2e76::RepeaterRange*& prange;
    BSScrapArray<A0xa30a2e76::TransmitterData*>& rsources;

    BSContainer::ForEachResult RadioManager_lambda_689284be_operator_call(const ObjectRefHandle& aRepeaterRef) const;
};

// src: PC_PDB_2019 0x140cc6ca0
BSContainer::ForEachResult RepeaterVisitor::RadioManager_lambda_689284be_operator_call(const ObjectRefHandle& aRepeaterRef) const
{
    A0xa30a2e76::TransmitterData* pdata;
    if (rtransmitters.GetAt(aRepeaterRef, pdata)) {
        prange->fMinRange = !(prange->fMinRange >= pdata->fMinRange) ? prange->fMinRange : pdata->fMinRange;
        prange->fMaxRange = prange->fMaxRange > pdata->fMaxRange ? prange->fMaxRange : pdata->fMaxRange;
        prange->bDetected = prange->bDetected || pdata->bDetected;
        rsources.Add(pdata);
    }
    return BSContainer::kContinue;
}

}
}   // namespace ns_RadioManager_lambda_689284be_operator_call

// @f4 0x140cc6fb0  game/misc/RadioManager.cpp:1607
namespace ns_RadioManager_lambda_4ff32c8f_operator_call {
extern unsigned char RangeInfoCache_2[];
void StaticObjectCache_RangeInfo_256_Release(void*, void*, void*);

int RadioManager_lambda_4ff32c8f_operator_call(void* apArg1, void* apArg2, void* apInfo)
{
    StaticObjectCache_RangeInfo_256_Release(RangeInfoCache_2, apInfo, apInfo);
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_4ff32c8f_operator_call

// @f4 0x140cc6fe0  game/misc/RadioManager.cpp:1610
namespace ns_RadioManager_lambda_4ff32c8f_helper_func_cdecl {
extern unsigned char RangeInfoCache_2[];
void StaticObjectCache_RangeInfo_256_Release(void*);

int RadioManager_lambda_4ff32c8f_helper_func_cdecl()
{
    StaticObjectCache_RangeInfo_256_Release(RangeInfoCache_2);
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_4ff32c8f_helper_func_cdecl

// @f4 0x140cc7900  game/misc/RadioManager.cpp:1713
namespace ns_RadioManager_lambda_5013f851_operator_call {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" void RegisterRadioTransmitterImpl(void* self, uint32_t a, void* b, uint32_t c);

extern "C" int RadioManager_lambda_5013f851_operator_call(void* self, void* aRepeaterHndl)
{
    void* sprepeaterRef = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(aRepeaterHndl, &sprepeaterRef);
    void* ptr = sprepeaterRef;
    if (ptr != nullptr) {
        void* r8 = *reinterpret_cast<void**>(self);
        RegisterRadioTransmitterImpl(ptr, 0, r8, 0);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_5013f851_operator_call

// @f4 0x140cc7a80  game/misc/RadioManager.cpp:1786
namespace ns_RadioManager_lambda_11b8970e_operator_call {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" void RadioManager_UnregisterRadioTransmitter(void* self, uint32_t flags);

extern "C" int RadioManager_lambda_11b8970e_operator_call(void* self, void* aRepeaterRef)
{
    void* sprepeaterRef = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(aRepeaterRef, &sprepeaterRef);
    void* ptr = sprepeaterRef;
    if (ptr != nullptr) {
        RadioManager_UnregisterRadioTransmitter(ptr, 0);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_11b8970e_operator_call

// @f4 0x140cc7ae0  game/misc/RadioManager.cpp:1793
namespace ns_RadioManager_lambda_11b8970e_helper_func_cdecl {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* a, void* b);
extern "C" void RadioManager_UnregisterRadioTransmitter(void* self, int flag);

extern "C" int RadioManager_lambda_11b8970e_helper_func_cdecl(void* self)
{
    uint32_t value = *static_cast<uint32_t*>(self);
    void* result = nullptr;
    uint32_t key = value;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&key, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        RadioManager_UnregisterRadioTransmitter(ptr, 0);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_11b8970e_helper_func_cdecl

// @f4 0x140cc7bb0  game/misc/RadioManager.cpp:1906
extern unsigned char TransmitterDataCache[];
void StaticObjectCache_TransmitterData_64_Release(void*, void*, void*);

int RadioManager_lambda_a6ccea12_operator_call(void* apArg1, void* apArg2, void* apArg3)
{
    StaticObjectCache_TransmitterData_64_Release(TransmitterDataCache, apArg3, apArg3);
    return 1;
}

// @f4 0x140cc7be0  game/misc/RadioManager.cpp:1909
namespace ns_RadioManager_lambda_a6ccea12_helper_func_cdecl {
extern unsigned char TransmitterDataCache[];
void StaticObjectCache_TransmitterData_64_Release(void*);

int RadioManager_lambda_a6ccea12_helper_func_cdecl()
{
    StaticObjectCache_TransmitterData_64_Release(TransmitterDataCache);
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_a6ccea12_helper_func_cdecl

// @f4 0x140cc7c10  game/misc/RadioManager.cpp:1912
namespace ns_RadioManager_lambda_7cda01f4_operator_call {
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" void BSSoundHandle_Release(void* self, uint32_t value);
extern "C" void StaticObjectCache_ReceiverData_64_Release(void* self, void* obj);
extern "C" void* ReceiverDataCache;

extern "C" int RadioManager_lambda_7cda01f4_operator_call(void* unused, void* unused2, void* apRcvrData)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(apRcvrData);
    if (BSSoundHandle_IsValid(p + 0x30)) {
        BSSoundHandle_Release(p + 0x30, 0);
    }
    StaticObjectCache_ReceiverData_64_Release(&ReceiverDataCache, apRcvrData);
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_7cda01f4_operator_call

// @f4 0x140cc7c60  game/misc/RadioManager.cpp:1916
namespace ns_RadioManager_lambda_7cda01f4_helper_func_cdecl {
uint8_t BSSoundHandle_IsValid(char*);
void BSSoundHandle_Release(char*, uint32_t);
void StaticObjectCache_ReceiverData_64_Release(char*, char*);
extern char ReceiverDataCache[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t RadioManager_lambda_7cda01f4_helper_func_cdecl(char* parameter0, char* apRcvrData)
{
    uint8_t result1 = BSSoundHandle_IsValid((apRcvrData + 0x30));
    if (result1 != 0) {
        BSSoundHandle_Release((apRcvrData + 0x30), 0);
    }
    StaticObjectCache_ReceiverData_64_Release(ReceiverDataCache, apRcvrData);
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_7cda01f4_helper_func_cdecl

// @f4 0x140cc7cc0  game/misc/RadioManager.cpp:1922
namespace ns_RadioManager_lambda_6e35c7d1_operator_call {
extern unsigned char RepeaterDataCache[];
void StaticObjectCache_RepeaterData_16_Release(void*, void*, void*);

int RadioManager_lambda_6e35c7d1_operator_call(void* apArg1, void* apArg2, void* apRepeaterData)
{
    StaticObjectCache_RepeaterData_16_Release(RepeaterDataCache, apRepeaterData, apRepeaterData);
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_6e35c7d1_operator_call

// @f4 0x140cc7cf0  game/misc/RadioManager.cpp:1925
namespace ns_RadioManager_lambda_6e35c7d1_helper_func_cdecl {
extern unsigned char RepeaterDataCache[];
void StaticObjectCache_RepeaterData_16_Release(void*);

int RadioManager_lambda_6e35c7d1_helper_func_cdecl()
{
    StaticObjectCache_RepeaterData_16_Release(RepeaterDataCache);
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_6e35c7d1_helper_func_cdecl

// @f4 0x140cc7d30  game/misc/RadioManager.cpp:1936
namespace ns_RadioManager_lambda_fccf3dca_operator_call {
// The growing byte buffer a save writes into: the block, its capacity and the
// number of bytes already used.  src: reasoned name
typedef struct
{
    uint8_t pad00[8];   // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
    uint32_t size;      // 0x14
} Writer;

// Makes room for the given total byte count in the buffer.
// src: reasoned name
extern "C" void BGSSaveGameBuffer_ExpandBuffer(Writer* writer, uint32_t size);

// The stream that owns the buffer.  src: reasoned name
typedef struct
{
    Writer* writer;     // 0x00
} Stream;

// The handle the writer is reached through.  src: reasoned name
typedef struct
{
    Stream* stream;     // 0x00
} Context;

// Appends one float to the buffer and reports success.
// src: reasoned name
int32_t WriteFloat(Context* self, float ffreq)
{
    Writer* w = self->stream->writer;
    uint32_t newSize = w->size + 4;
    if (newSize > w->capacity)
        BGSSaveGameBuffer_ExpandBuffer(w, newSize);
    *(float*)((char*)w->data + w->size) = ffreq;
    w->size = newSize;
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_fccf3dca_operator_call

// @f4 0x140cc7da0  game/misc/RadioManager.cpp:2163
namespace ns_RadioManager_lambda_593b10fd_operator_call {
extern "C" void BSCRC32_GenerateCRC_2(void* self, uint32_t a, uint32_t b);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_SceneChannel_AlwaysMatchExtractValueFunctor(void* self, void* a, void* b, void* c, void* d);
extern "C" void StaticObjectCache_SceneChannel_32_Release(void* a, void* b);
extern "C" void* SceneChannelCache_2;

extern "C" uint32_t RadioManager_lambda_593b10fd_operator_call(void** self, uint32_t a, uint8_t* r8)
{
    void* rbx = *self;
    void* local50 = nullptr;
    uint8_t* rdi = r8 + 8;
    uint32_t edx = *reinterpret_cast<uint32_t*>(rbx);
    uint32_t local40;
    BSCRC32_GenerateCRC_2(&local40, edx, 0);
    uint32_t r8d = local40;
    void* rdx = *reinterpret_cast<void**>(rdi + 0x20);
    void* rax = &local50;
    void* r9 = rbx;
    void* rcx = rdi;
    void* local58 = rax;
    void* local20 = &local58;
    bool al = BSTScatterTableKernel_ConditionalRemoveAt_SceneChannel_AlwaysMatchExtractValueFunctor(rcx, rdx, reinterpret_cast<void*>(static_cast<uintptr_t>(r8d)), r9, local20);
    if (al) {
        void* rdx2 = local50;
        StaticObjectCache_SceneChannel_32_Release(&SceneChannelCache_2, rdx2);
    }
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_593b10fd_operator_call

// @f4 0x140cc81e0  game/misc/RadioManager.cpp:2365
namespace ns_RadioManager_lambda_298336ac_helper_func_cdecl {
void RadioManager_lambda_298336ac_operator_call(uint32_t, uint32_t*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void RadioManager_lambda_298336ac_helper_func_cdecl(char* ahTransRef, void* apTransData)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(ahTransRef);
    out1 = value1;
    RadioManager_lambda_298336ac_operator_call(0, &out1, apTransData);
}
}   // namespace ns_RadioManager_lambda_298336ac_helper_func_cdecl

// @f4 0x140cc8270  game/misc/RadioManager.cpp:2252
namespace ns_RadioManager_lambda_0eebc84f_operator_call {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

inline unsigned int HashKey(unsigned int key) { return key; }
inline unsigned int HashKey(const BSPointerHandle<TESObjectREFR>& key) { return key.handle; }

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, HashKey(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator(E* apTable, uint32_t size) : entry(0), last(0)
    {
        if (apTable) {
            entry = apTable;
            last = apTable + size;
            Skip();
        }
    }
    explicit BSTScatterTableIterator(E* apEnd) : entry(apEnd), last(apEnd) {}

    bool IsValid() const { return entry >= last || !entry->IsEmpty(); }
    void Skip()
    {
        while (!IsValid())
            ++entry;
    }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }
    E* operator->() const { return entry; }

    E* entry;
    E* last;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

    typedef BSTScatterTableIterator<typename Kernel::Entry> iterator;

    iterator begin() const { return iterator(this->entries, this->size); }
    iterator end() const { return iterator(this->entries ? this->entries + this->size : 0); }

    template <class F>
    __forceinline void ForEach(F& functor) const
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (it != itEnd && result == BSContainer::kContinue) {
            result = functor(it->first, it->second);
            ++it;
        }
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    template <class F>
    __forceinline void ForEach(F& functor) const { table.ForEach(functor); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


namespace A0xa30a2e76 {
struct ReceiverSlot {
    uint8_t unk00[0x3d];
    bool synced;
};

struct RangeInfo {
    uint8_t unk00[0x38];
    float fStrength;
    bool bDetected;
};

struct ReceiverData {
    RangeInfo* UpdateRangeInfo(ObjectRefHandle ahTransRef, const RADIO_DATA& arRadioData, ObjectRefHandle ahSource, ReceiverSlot* apSlot); // UpdateRangeInfo

    BSTHashMap<ObjectRefHandle, ReceiverSlot*, BSTDefaultScatterTable> map;
};

struct TransmitterData {
    BSTHashMap<uint32_t, ReceiverSlot*, BSTDefaultScatterTable> map;
    uint32_t key;
    ObjectRefHandle hSource;
};
}

namespace {
bool SyncToTransmitter(A0xa30a2e76::ReceiverData& arNewRcvrData, A0xa30a2e76::TransmitterData& arTransData);

// the slot visitor of RadioManager (a lambda capturing by reference)
struct SlotVisitor {
    A0xa30a2e76::ReceiverData*& rpreceiver;

    BSContainer::ForEachResult RadioManager_lambda_626279af_operator_call(uint32_t auiKey, A0xa30a2e76::ReceiverSlot* apSlot) const;
    BSContainer::ForEachResult operator()(uint32_t auiKey, A0xa30a2e76::ReceiverSlot* apSlot) const { return RadioManager_lambda_626279af_operator_call(auiKey, apSlot); }
};

// the transmitter visitor of RadioManager (a lambda capturing by reference)
struct TransmitterVisitor {
    A0xa30a2e76::ReceiverData*& rpreceiver;
    float& rfMinStrength;

    BSContainer::ForEachResult RadioManager_lambda_0eebc84f_operator_call(ObjectRefHandle ahTransRef, A0xa30a2e76::TransmitterData* apTransData, const RADIO_DATA& arRadioData) const;
};

// src: PC_PDB_2019 0x140cc8270
BSContainer::ForEachResult TransmitterVisitor::RadioManager_lambda_0eebc84f_operator_call(ObjectRefHandle ahTransRef, A0xa30a2e76::TransmitterData* apTransData, const RADIO_DATA& arRadioData) const
{
    A0xa30a2e76::ReceiverSlot* pslot = 0;
    bool bsynced = rpreceiver->map.GetAt(ahTransRef, pslot) && pslot && pslot->synced;
    A0xa30a2e76::ReceiverData*& self = rpreceiver;
    A0xa30a2e76::RangeInfo* prange = self->UpdateRangeInfo(ObjectRefHandle(ahTransRef), arRadioData, apTransData->hSource, pslot);
    if (bsynced != prange->bDetected) {
        if (!bsynced) {
            SyncToTransmitter(*rpreceiver, *apTransData);
        } else {
            SlotVisitor visitor = { rpreceiver };
            apTransData->map.ForEach(visitor);
            pslot->synced = false;
        }
    }
    float fstrength = 1.0f - prange->fStrength;
    rfMinStrength = !(rfMinStrength >= fstrength) ? rfMinStrength : fstrength;
    return BSContainer::kContinue;
}

}
}   // namespace ns_RadioManager_lambda_0eebc84f_operator_call

// @f4 0x140cc8440  game/misc/RadioManager.cpp:2322
namespace ns_RadioManager_lambda_140beac6_operator_call {
// src: PC_PDB_2019 0x140cc8440 (declaration types; members are read and written at byte offsets)

extern uint8_t SceneChannelCache_2[];
void BSTScatterTableBase_ConditionalRemoveImpl_SceneChannel(uint8_t*, uint8_t*);
void StaticObjectCache_SceneChannel_32_Release(uint8_t*, uint8_t*);

uint32_t RadioManager_lambda_140beac6_operator_call(uint8_t* self, uint64_t a1, uint64_t apChannel, uint64_t arbRemoveChannel)
{
    uint8_t* a2_in = (uint8_t*)apChannel;
    uint64_t l28[4];
    uint8_t h8;
    uint64_t t0;
    apChannel = (uint64_t)a2_in;
    *(uint64_t*)(l28) = *(uint64_t*)(self);
    *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)(uint8_t*)&h8;
    h8 = (uint8_t)0x0;
    *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)(uint8_t*)&apChannel;
    BSTScatterTableBase_ConditionalRemoveImpl_SceneChannel((a2_in + 0x8), ((uint8_t*)l28));
    t0 = apChannel;
    if (*(uint32_t*)(t0 + 0xc) - *(uint32_t*)(t0 + 0x10) == 0) {
        *(uint8_t*)((uint8_t*)(uint8_t*)arbRemoveChannel) = (uint8_t)0x1;
        StaticObjectCache_SceneChannel_32_Release(SceneChannelCache_2, (uint8_t*)t0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_140beac6_operator_call

// @f4 0x140cc84c0  game/misc/RadioManager.cpp:2272
namespace ns_RadioManager_lambda_626279af_operator_call {

// The two handles a lookup can fill.  src: reasoned name
struct HandlePair
{
    BSSoundHandle m_auHandles[2];
};

// The header of the table the lookup reads.  src: reasoned name
struct LookupMap
{
    uint32_t m_uiPad00;
    uint32_t m_uiCount;   // +0x04
    uint64_t m_uiPad08;
    void*    m_pEnd;      // +0x10
    uint64_t m_uiPad18;
    void*    m_pBuckets;  // +0x20
};

// The lookup context, whose map starts at +0x08.  src: reasoned name
struct LookupSource
{
    uint8_t   m_auGap00[0x08];
    LookupMap m_map;         // +0x08
};

// An object that carries the lookup key at +0x38.  src: reasoned name
struct KeyedObject
{
    uint8_t  m_auGap00[0x38];
    uint32_t m_uiKey;        // +0x38
};

extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_Handles(LookupMap* pMap, void* pBuckets, uint32_t uiHash,
                              const uint32_t* pKey, HandlePair** ppHandles);
extern "C" uint16_t BGSAudio_QRadioStaticAttackTimeMS();
extern "C" bool BSSoundHandle_IsValid(BSSoundHandle* pHandle);
extern "C" bool BSSoundHandle_FadeOutAndRelease(BSSoundHandle* pHandle, uint16_t usKind);
extern "C" bool BSSoundHandle_Release(BSSoundHandle* pHandle, uint8_t ucFlags);
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* pOut, uint32_t uiKey, uint32_t uiSeed);

// Resolves the object's key and releases whatever handles the lookup returned.
// src: reasoned name
int RadioManager_lambda_626279af_operator_call(void** ppOuter, uint32_t uiUnused, LookupSource* pSource)
{
    void* pInner = *ppOuter;

    HandlePair handles = { { { -1, 0, 0 }, { -1, 0, 0 } } };

    KeyedObject* pObject = *(KeyedObject**)pInner;
    uint32_t uiKey = pObject->m_uiKey;

    LookupMap* pMap = &pSource->m_map;
    uint32_t uiHash;
    BSCRC32_GenerateCRC_2(&uiHash, uiKey, 0);

    const uint32_t* pKey = &pObject->m_uiKey;
    HandlePair* pHandles = &handles;
    if (!BSTScatterTableKernel_ConditionalRemoveAt_Handles(pMap, pMap->m_pBuckets, uiHash, pKey, &pHandles))
        return BSContainer::Continue;

    uint16_t usKind = BGSAudio_QRadioStaticAttackTimeMS();

    if (BSSoundHandle_IsValid(&handles.m_auHandles[1]))
    {
        if (usKind != 0)
            BSSoundHandle_FadeOutAndRelease(&handles.m_auHandles[1], usKind);
        else
            BSSoundHandle_Release(&handles.m_auHandles[1], 0);
    }

    if (BSSoundHandle_IsValid(&handles.m_auHandles[0]))
    {
        if (usKind != 0)
            BSSoundHandle_FadeOutAndRelease(&handles.m_auHandles[0], usKind);
        else
            BSSoundHandle_Release(&handles.m_auHandles[0], 0);
    }

    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_626279af_operator_call

// @f4 0x140cc85d0  game/misc/RadioManager.cpp:2325
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_RadioManager_lambda_b2753e73_operator_call {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140cc85d0 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

class BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class template BSPointerHandle: the handle base and the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template BSTSmartPointer: the stored pointer)
template <class T, class TPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};


// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};


namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int&, unsigned int, unsigned int);
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey.iBits, 0);
        return uiHash;
    }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey().iBits == aKey.iBits)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace
{
    // src: PDB 1.10.155 (struct RangeInfo: the members; the size, 0x40)
    struct RangeInfo
    {
        NiPoint3 LastTransLoc;  // 00
        NiPoint3 LastRcvrLoc;  // 0C
        BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spPathMessageQueue;  // 18
        unsigned int LastTransParent;  // 20
        unsigned int LastRcvrParent;  // 24
        float LastRange;  // 28
        float fSignalLevel;  // 2C
        float fNextCheckCountdown;  // 30
        float BestRange;  // 34
        float BestSignalLevel;  // 38
        bool BestInOuterRadius;  // 3C
        bool IsSynced;  // 3D
        bool bInOuterRadius;  // 3E
        bool CurrentInteriorCanReceive;  // 3F
    };

    // src: PDB 1.10.155 (struct ReceiverData: the members; the size, 0x60)
    struct ReceiverData
    {
        BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, RangeInfo*, BSTDefaultScatterTable> RangeMap;  // 00
        BSSoundHandle hStatic;  // 30
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRcvrRef;  // 38
        const BGSSoundOutput* pOutputModel;  // 40
        float fTunedFreq;  // 48
        float fCurrFreq;  // 4C
        float fVolume;  // 50
        float fLastTotalStatic;  // 54
        float fFreqStatic;  // 58
        bool bEnabled;  // 5C
        bool NoStatic;  // 5D
    };

    // src: PC_PDB_2019 0x140cc3700 (UpdateMusicState); src: PDB 1.10.155 (struct SceneChannel: the nested Handles, the members; the size, 0x40)
    struct SceneChannel
    {
        // src: PDB 1.10.155 (struct SceneChannel::Handles: the members; the size, 0x10)
        struct Handles
        {
            BSSoundHandle hVoice;  // 00
            BSSoundHandle hMusic;  // 08
        };

        // SceneChannel::UpdateMusicState (src: PDB 1.10.155): the shared map's name carries the game's anonymous-namespace hash, which this file cannot spell, so the call goes by its placeholder.
        void UpdateMusicState(BSSoundHandle&);

        BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, Handles, BSTDefaultScatterTable> ReceiverMap;  // 00
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PrimaryReceiver;  // 30
        unsigned int uiSoundID;  // 34
        float fDesiredDuration;  // 38
        bool bSoundQueued;  // 3C
    };

    extern BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, ReceiverData*, BSTDefaultScatterTable> ReceiverMap_2;
}

// The lambda of RadioManager::Update, written out as the closure the compiler generates (its captures and its call operator).
struct lambda_b2753e73f6e329d8bb95ec5f82725d9a
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahTransRef;
    bool& bfoundValidMusic;
    SceneChannel*& apChannel;

    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, SceneChannel::Handles, bool&) const;
};

BSContainer::ForEachResult lambda_b2753e73f6e329d8bb95ec5f82725d9a::operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahReceiver, SceneChannel::Handles arhHandles, bool& arbRemoveRec) const
{
    bool bMusicValid = arhHandles.hMusic.IsValid();
    bool bVoiceValid = arhHandles.hVoice.IsValid();
    if (bMusicValid || bVoiceValid)
    {
        ReceiverData* pReceiver = 0;
        if (ReceiverMap_2.GetAt(ahReceiver, pReceiver))
        {
            RangeInfo* pRangeInfo = 0;
            if (pReceiver->RangeMap.GetAt(ahTransRef, pRangeInfo))
            {
                float fVolume = pReceiver->fVolume * pRangeInfo->BestSignalLevel;
                if (bVoiceValid)
                    arhHandles.hVoice.SetVolume(fVolume);
                if (bMusicValid)
                {
                    arhHandles.hMusic.SetVolume(fVolume);
                    if (!bfoundValidMusic)
                    {
                        bfoundValidMusic = true;
                        apChannel->UpdateMusicState(arhHandles.hMusic);
                    }
                }
            }
        }
    }
    else
    {
        arbRemoveRec = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_b2753e73_operator_call
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140cc8870  bsmain/BSQueuedResourceCollection.h:216
namespace ns_RadioManager_lambda_cc24b6d2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool RadioManager_lambda_cc24b6d2_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_RadioManager_lambda_cc24b6d2_operator_call

// @f4 0x140cc88f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_RadioManager_lambda_5b38cf02_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool RadioManager_lambda_5b38cf02_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_RadioManager_lambda_5b38cf02_operator_call

// @f4 0x140cc8970  bsmain/BSQueuedResourceCollection.h:216
namespace ns_RadioManager_lambda_7b7881b3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool RadioManager_lambda_7b7881b3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_RadioManager_lambda_7b7881b3_operator_call

// @f4 0x140cc8a00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RadioManager_lambda_6c1e2d61_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool RadioManager_lambda_6c1e2d61_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_RadioManager_lambda_6c1e2d61_operator_call

// @f4 0x140cc8a20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RadioManager_lambda_6c1e2d61_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool RadioManager_lambda_6c1e2d61_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_RadioManager_lambda_6c1e2d61_helper_func_cdecl

// @f4 0x140cc8a70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RadioManager_lambda_9b75bac5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool RadioManager_lambda_9b75bac5_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_RadioManager_lambda_9b75bac5_operator_call

// @f4 0x140cc8ac0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RadioManager_lambda_9b75bac5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool RadioManager_lambda_9b75bac5_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_RadioManager_lambda_9b75bac5_helper_func_cdecl

// @f4 0x140cc8b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RadioManager_lambda_c50c0f65_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool RadioManager_lambda_c50c0f65_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_RadioManager_lambda_c50c0f65_operator_call

// @f4 0x140cc8b90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RadioManager_lambda_c50c0f65_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool RadioManager_lambda_c50c0f65_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_RadioManager_lambda_c50c0f65_helper_func_cdecl

// @f4 0x140cc8d40  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_float_RadioManager {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t BSCRC32_CRC_float_RadioManager(const uint32_t* aData, int aInitialValue)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *aData, aInitialValue);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_float_RadioManager

// @f4 0x140cc8d60  bscore/BSCRC32.h:88
namespace ns_BSCRC32_CRC_float_BSIntToType {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_float_BSIntToType(int* aData, int aInitialValue, void* apUnused)
{
	int uiCRC;
	BSCRC32_GenerateCRC_2(&uiCRC, *aData, aInitialValue);
	return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_float_BSIntToType

// @f4 0x140cc8e60  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_SceneChannel_AlwaysMatchExtractValueFunctor {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_SceneChannel_AlwaysMatchExtractValueFunctor

// @f4 0x140cc8f30  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ReceiverData {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ReceiverData

// @f4 0x140cc9000  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_Handles {
// One slot of the table's entry array; free slots have a null next.
struct Entry {
    uint32_t key;
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t unk14;
    Entry* next;
};

// The four-word value stored in a slot.
struct Value {
    uint32_t word0;
    uint32_t word1;
    uint32_t word2;
    uint32_t word3;
};

// A hash table over an array of entries.
struct Table {
    uint32_t unk00;
    uint32_t slotCount;
    uint32_t count;
    uint32_t unk0c;
    Entry* end;
};

// Removes the entry for the key from the slot array and reports its value.
bool BSTScatterTableKernel_ConditionalRemoveAt_Handles(Table* table, Entry* apTable, uint32_t auiHashValue, const uint32_t* arKey, Value** arFunctor)
{
    bool found = false;
    if (apTable)
    {
        uint64_t index = (table->slotCount - 1) & auiHashValue;
        Entry* entry = &apTable[index];
        if (entry->next)
        {
            uint32_t wanted = *arKey;
            Entry* prev = 0;
            do
            {
                if (entry->key == wanted)
                {
                    found = true;
                    Value* target = *arFunctor;
                    target->word0 = entry->value0;
                    target->word1 = entry->value1;
                    target->word2 = entry->value2;
                    target->word3 = entry->value3;
                    Entry* moved = entry->next;
                    if (moved == table->end)
                    {
                        if (prev)
                            prev->next = table->end;
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), moved, sizeof(Entry));
                        moved->next = 0;
                    }
                    ++table->count;
                }
                else
                {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!found && entry != table->end);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_Handles

// @f4 0x140cc91b0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TransmitterData {
struct HashBucketEntry {
    uint32_t key;
    uint32_t unk04;
    uint64_t unk08;
    HashBucketEntry* next;
};
struct HashBucketTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t itemCount;
    uint32_t unk0c;
    HashBucketEntry* end;
};
bool BSTScatterTableKernel_ConditionalRemoveAt_TransmitterData(HashBucketTable* table, HashBucketEntry* apTable,
                   uint32_t auiHashValue, const uint32_t* arKey)
{

    bool removed = false;
    if (apTable) {
        HashBucketEntry* entry = &apTable[auiHashValue & (table->bucketCount - 1)];
        if (entry->next) {
            uint32_t wanted = *arKey;
            HashBucketEntry* prev = nullptr;
            do {
                if (entry->key == wanted) goto found;
                prev = entry;
                entry = entry->next;
            } while (entry != table->end);
            goto notfound;
found:
            removed = true;

            if (entry->next == table->end) {
                if (prev) prev->next = table->end;
                entry->next = nullptr;
            } else {
                HashBucketEntry* next = entry->next;
                entry->next = nullptr;
                memcpy_s(entry, sizeof(HashBucketEntry), next, sizeof(HashBucketEntry));
                next->next = nullptr;
            }
            ++table->itemCount;
            goto done;
notfound:
done: ;

        }
    }
    return removed;

}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TransmitterData

// @f4 0x140cc9280  bscore/BSTScatterTable.h:1181
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_Handles {
struct Handles {
    uint32_t data[4];
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& outHash, uint32_t key, uint32_t seed);
}

extern "C" {
    int __fastcall RadioManager_lambda_b2753e73_operator_call(void* ctx, uint32_t* key, Handles* val, bool* removeFlag);
}

struct ScatterTableEntry {
    uint32_t key;
    Handles val;
    uint32_t pad;
    ScatterTableEntry* next;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterTableEntry* sentinel;
    uint64_t pad18;
    ScatterTableEntry* entries;

    // Iterates scatter-table entries with a visitor callback and erases flagged items.
    // src: PC_PDB_2019 0x140cc9280
    void ConditionalRemoveImpl(void* ctx);
};

void ScatterTable::ConditionalRemoveImpl(void* aFunctor) {
    ScatterTableEntry* cur = 0;
    ScatterTableEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    ScatterTableEntry* end2 = entries ? entries + capacity : 0;
    int cont = 1;
    __declspec(align(16)) Handles val;
    while (cur != end2 && cont == 1) {
        bool bshouldDelete = false;
        val = cur->val;
        uint32_t key = cur->key;
        cont = RadioManager_lambda_b2753e73_operator_call(aFunctor, &key, &val, &bshouldDelete);
        if (bshouldDelete) {
            ScatterTableEntry* next = cur->next;
            if (next) {
                ScatterTableEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32::GenerateCRC(h, cur->key, 0);
                    ScatterTableEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_Handles

// @f4 0x140cc9420  bscore/BSTScatterTable.h:1181
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_140beac6 {
struct SceneChannel {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
};

struct OuterCtx {
    void* arg0;
};

struct SubCtx {
    void* arg0;
    bool* flagPtr;
    SceneChannel** chanPtr;
};

extern "C" {
extern uint8_t SceneChannelCache_2;
void __fastcall BSTScatterTableBase_ConditionalRemoveImpl_SceneChannel(void* subTable, SubCtx* subCtx);
void __fastcall StaticObjectCache_SceneChannel_32_Release(void* cache, SceneChannel* chan);
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct IterEntry {
    uint32_t key;
    uint32_t pad04;
    SceneChannel* val;
    IterEntry* next;
};

struct IterScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;

    // Updates scene channels and releases and removes any that become empty.
    // src: PC_PDB_2019 0x140cc9420
    void PurgeEmptyChannels(OuterCtx* ctx);
};

void IterScatterTable::PurgeEmptyChannels(OuterCtx* aFunctor) {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        SceneChannel* chan = cur->val;
        bool flag = false;
        SubCtx sub = { aFunctor->arg0, &flag, &chan };
        BSTScatterTableBase_ConditionalRemoveImpl_SceneChannel(&chan->pad08, &sub);
        if (chan->capacity - chan->freeCount == 0) {
            StaticObjectCache_SceneChannel_32_Release(&SceneChannelCache_2, chan);
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_140beac6

// @f4 0x140cc96b0  bscore/bstset.h:107
namespace ns_BSTSetBase_CopyTo_float {
// 0x140742ec0: releases an array of small entries on "other" and then hands the
// repacked holder to a helper that works on the block at holder + 8.

struct Entry {
    void* first;
    void* second;
};

struct Holder {
    uint8_t pad00[0x08];
    uint32_t field08;
    uint32_t count;
    uint32_t field10;
    uint32_t field14;
    uint8_t pad18[0x10];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_float_BSTSetKeyValuePolicy(void* left, void* right);
void BSTScatterTableBase_ForEachImpl_float_CopyValues(void* target, void* context);

void BSTSetBase_CopyTo_float(Holder* holder, Holder* other)
{
    if (holder == other)
        return;

    Entry* entry = other->entries;
    if (entry != 0) {
        uint32_t remaining = other->count;
        while (remaining != 0) {
            --remaining;
            if (entry->second != 0) {
                BSTScatterTableKernel_NoOpFunctor_float_BSTSetKeyValuePolicy(entry, entry);
                entry->second = 0;
            }
            ++entry;
        }
    } else {
        other->count = 0;
    }

    uint32_t total = other->count;
    other->field10 = total;
    other->field14 = total;

    Holder* source = other;
    Holder** slot = &source;
    BSTScatterTableBase_ForEachImpl_float_CopyValues(&holder->field08, &slot);
}
}   // namespace ns_BSTSetBase_CopyTo_float

// @f4 0x140cc9750  bscore/bstarrayalg.h:197
namespace ns_Find_RadioManager_PipboyFrequencyDetectionEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_RadioManager_PipboyFrequencyDetectionEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_RadioManager_PipboyFrequencyDetectionEvent_ArrayEqualFunctor

// @f4 0x140cc97a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_RadioManager_PipboyFrequencyDetectionEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_RadioManager_PipboyFrequencyDetectionEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_RadioManager_PipboyFrequencyDetectionEvent

// @f4 0x140cc97f0  bscore/bstarrayalg.h:197
namespace ns_Find_RadioManager_PipboyRadioTuningEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_RadioManager_PipboyRadioTuningEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_RadioManager_PipboyRadioTuningEvent_ArrayEqualFunctor

// @f4 0x140cc9840  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_RadioManager_PipboyRadioTuningEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_RadioManager_PipboyRadioTuningEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_RadioManager_PipboyRadioTuningEvent

// @f4 0x140cc9890  bscore/bstarrayalg.h:197
namespace ns_Find_RadioManager_PipboyTransmitterDetectionEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_RadioManager_PipboyTransmitterDetectionEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_RadioManager_PipboyTransmitterDetectionEvent_ArrayEqualFunctor

// @f4 0x140cc98e0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_RadioManager_PipboyTransmitterDetectionEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_RadioManager_PipboyTransmitterDetectionEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_RadioManager_PipboyTransmitterDetectionEvent

// @f4 0x140cc9930  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_float_CopyValues {
void BSTScatterTableBase_ForEachImpl_float_CopyValues(void* self, void** value);

void BSTSetBase_ForEach_float_CopyValues(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_float_CopyValues((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_float_CopyValues

// @f4 0x140cc9950  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_11b8970e {
void BSTScatterTableBase_ForEachImpl_lambda_11b8970e(void* self, void** value);

void BSTSetBase_ForEach_lambda_11b8970e(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_11b8970e((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_11b8970e

// @f4 0x140cc99b0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_5013f851 {
void BSTScatterTableBase_ForEachImpl_lambda_5013f851(void* self, void** value);

void BSTSetBase_ForEach_lambda_5013f851(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_5013f851((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_5013f851

// @f4 0x140cc9a90  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_16aee748 {
void BSTScatterTableBase_ForEachImpl_lambda_16aee748(void* self, void** value);

void BSTSetBase_ForEach_lambda_16aee748(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_16aee748((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_16aee748

// @f4 0x140cc9b20  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_689284be {
void BSTScatterTableBase_ForEachImpl_lambda_689284be(void* self, void** value);

void BSTSetBase_ForEach_lambda_689284be(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_689284be((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_689284be

// @f4 0x140cc9b70  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_fccf3dca {
void BSTScatterTableBase_ForEachImpl_lambda_fccf3dca(void* self, void** value);

void BSTSetBase_ForEach_lambda_fccf3dca(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_fccf3dca((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_fccf3dca

// @f4 0x140cc9b90  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_626279af {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t pHeap;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

int RadioManager_lambda_626279af_operator_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_lambda_626279af(EntryTable* table, Visitor* aFunctor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = RadioManager_lambda_626279af_operator_call(aFunctor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_626279af

// @f4 0x140cc9c30  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_298336ac {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int RadioManager_lambda_298336ac_operator_call(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int BSTScatterTableBase_ForEachImpl_lambda_298336ac(Table* table, void* aFunctor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = RadioManager_lambda_298336ac_operator_call(aFunctor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_298336ac

// @f4 0x140cc9ce0  bscore/BSTScatterTable.h:1505
// Subtracts the current delta from the value of every used entry in the table.

struct SlotTarget
{
    void* f00; void* f08; void* f10; void* f18;
    void* f20; void* f28; float value;
};

struct SlotEntry
{
    void* key;              // 0x00
    SlotTarget* target;     // 0x08
    void* used;             // 0x10
};

struct SlotTable
{
    unsigned int capacity;  // 0x00
    unsigned int count;     // 0x04
    void* f08; void* f10; void* f18;
    SlotEntry* entries;     // 0x20
};

static bool IsFree(const SlotEntry* cur, const SlotEntry* end)
{
    return cur < end && cur->used == 0;
}

void BSTScatterTableBase_ForEachImpl_RangeInfo(SlotTable* table, const float* const* amount)
{
    SlotEntry* end = nullptr;
    SlotEntry* entry = nullptr;
    SlotEntry* limit = nullptr;

    if (table->entries)
    {
        limit = table->entries + table->count;
        entry = table->entries;
        while (IsFree(entry, limit))
            ++entry;
    }

    if (table->entries)
        end = table->entries + table->count;

    if (entry == end)
        return;

    const float* delta = *amount;
    do
    {
        entry->target->value -= *delta;
        do
        {
            ++entry;
        } while (entry < limit && entry->used == 0);
    } while (entry != end);
}

// @f4 0x140cc9d60  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_Handles {
extern "C" int RadioManager_lambda_4d1281f6_operator_call(void* argument, uint32_t* id, void* value);

#pragma pack(push, 4)
// The four-component payload.
// src: reasoned name
struct Vec4 {
    float x, y, z, w;
};

// One node: an id, a 16-byte value and the marker that ends a run.
// src: reasoned name
struct Node {
    uint32_t id;      // +0x00
    Vec4 value;       // +0x04
    uint32_t unknown; // +0x14
    void* endMark;    // +0x18
};

// The list: a 32-bit count at +0x04 and the node array at +0x20.
// src: reasoned name
struct NodeList {
    char pad0[4];
    uint32_t count;  // +0x04
    char pad8[0x18];
    Node* data;  // +0x20
};
#pragma pack(pop)

// Feeds every marked node to the callback until it stops accepting.
// src: reasoned name
void ProcessNodes(NodeList* list, void* aFunctor)
{
    Node* data = list->data;
    Node* node = NULL;
    Node* end = NULL;
    if (data != NULL) {
        end = data + list->count;
        node = data;
        for (;;) {
            bool stop = node >= end || node->endMark != NULL;
            if (stop)
                break;
            ++node;
        }
    }
    Node* limit = NULL;
    if (data != NULL)
        limit = data + list->count;

    int keepGoing = 1;
    if (node == limit)
        return;
    do {
        if (keepGoing != 1)
            break;
        __m128 value;
        memcpy(&value, &node->value, sizeof(value));
        uint32_t id = node->id;
        keepGoing = RadioManager_lambda_4d1281f6_operator_call(aFunctor, &id, &value);
        do {
            ++node;
            if (node >= end)
                break;
        } while (node->endMark == NULL);
    } while (node != limit);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_Handles

// @f4 0x140cc9fd0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_593b10fd {
extern "C" {
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, int seed);
    void StaticObjectCache_SceneChannel_32_Release(void* mgr, void* val);
    extern char SceneChannelCache_2[];
}

struct InnerEntry {
    uint32_t key;
    uint32_t pad04;
    void* val;
    InnerEntry* next;
};

struct InnerTable {
    uint8_t pad00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad14;
    InnerEntry* sentinel;
    uint64_t pad20;
    InnerEntry* entries;

    bool Remove(const uint32_t& key, void*& outVal) {
        uint32_t h;
        BSCRC32_GenerateCRC_2(&h, key, 0);
        InnerEntry* pEntries = entries;
        if (!pEntries) {
            return false;
        }
        InnerEntry* cur = &pEntries[(capacity - 1) & h];
        if (!cur->next) {
            return false;
        }
        uint32_t k = key;
        InnerEntry* prev = 0;
        do {
            if (cur->key == k) {
                InnerEntry* next = cur->next;
                InnerEntry* sent = sentinel;
                outVal = cur->val;
                if (next == sent) {
                    if (prev) {
                        prev->next = sent;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(InnerEntry), next, sizeof(InnerEntry));
                    next->next = 0;
                }
                ++freeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != sentinel);
        return false;
    }
};

struct OuterEntry {
    uint64_t key;
    InnerTable* val;
    OuterEntry* next;
};

struct KeyWrap {
    const uint32_t* pKey;
};

struct OuterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    OuterEntry* entries;

    void RemoveFromAllInner(KeyWrap* wrap);
};

// Iterates outer scatter-table entries, removes *wrap->pKey from each inner table, and releases removed values.
// src: reasoned name
void OuterTable::RemoveFromAllInner(KeyWrap* aFunctor) {
    OuterEntry* cur = NULL;
    OuterEntry* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    OuterEntry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        void* removed = NULL;
        if (cur->val->Remove(*aFunctor->pKey, removed)) {
            StaticObjectCache_SceneChannel_32_Release(SceneChannelCache_2, removed);
        }
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_593b10fd

// @f4 0x140cca120  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a8e809a9 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int RadioManager_lambda_a8e809a9_operator_call(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int BSTScatterTableBase_ForEachImpl_lambda_a8e809a9(Table* table, void* aFunctor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = RadioManager_lambda_a8e809a9_operator_call(aFunctor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a8e809a9

// @f4 0x140cca1d0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5df70e84 {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int RadioManager_lambda_5df70e84_operator_call(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int BSTScatterTableBase_ForEachImpl_lambda_5df70e84(VisitArray* list, void* aFunctor)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = RadioManager_lambda_5df70e84_operator_call(aFunctor, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5df70e84

// @f4 0x140cca270  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5d8f05d7 {
// src: PC_PDB_2019 0x140cca270

struct Entry {
    uint64_t key;
    void* val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Visitor {
    void** f00;
    void** out;
};

extern "C" bool __fastcall ReceiverData_ActivelyReceives(void* v, void* arg);

void BSTScatterTableBase_ForEachImpl_lambda_5d8f05d7(Table* table, Visitor* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        void* v = it.cur->val;
        if (ReceiverData_ActivelyReceives(v, *aFunctor->f00)) {
            *aFunctor->out = v;
        }
        cont = (*aFunctor->out == 0);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5d8f05d7

// @f4 0x140cca340  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_cfe156ac {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int RadioManager_lambda_cfe156ac_operator_call(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int BSTScatterTableBase_ForEachImpl_lambda_cfe156ac(VisitArray* list, void* aFunctor)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = RadioManager_lambda_cfe156ac_operator_call(aFunctor, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_cfe156ac

// @f4 0x140cca3e0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2b1b7881 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int RadioManager_lambda_2b1b7881_operator_call(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int BSTScatterTableBase_ForEachImpl_lambda_2b1b7881(Table* table, void* aFunctor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = RadioManager_lambda_2b1b7881_operator_call(aFunctor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2b1b7881

// @f4 0x140cca490  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d6be22a3 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t pHeap;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

int RadioManager_lambda_d6be22a3_operator_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_lambda_d6be22a3(EntryTable* table, Visitor* aFunctor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = RadioManager_lambda_d6be22a3_operator_call(aFunctor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d6be22a3

// @f4 0x140cca530  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8f3db67f {
struct TableValue;

struct ReceiverData
{
    bool ReceiverData_ActivelyReceives(TableValue* value);
    bool SyncToTransmitter(TableValue* value);
};

struct TableEntry
{
    uint64_t key;        // 00
    TableValue* value;   // 08
    TableEntry* next;    // 10
};

struct ChangeVisitor
{
    ReceiverData* owner;  // 00
    bool* changed;      // 08

    void operator()(TableValue* value) const
    {
        if (owner->ReceiverData_ActivelyReceives(value))
            *changed = owner->SyncToTransmitter(value) || *changed;
    }
};

struct ValueTable
{
    struct iterator
    {
        TableEntry* entry;
        TableEntry* last;

        iterator() : entry(0), last(0) {}
        // Advances to the first occupied entry.
        void SkipEmpty()
        {
            bool found = false;
            while (!found && entry < last)
            {
                if (entry->next)
                    found = true;
                else
                    ++entry;
            }
        }
        explicit iterator(TableEntry* end) : entry(end), last(end) {}
        iterator& operator++()
        {
            do
                ++entry;
            while (entry < last && !entry->next);
            return *this;
        }
        bool operator!=(const iterator& other) const { return entry != other.entry; }
        TableEntry& operator*() const { return *entry; }
    };

    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint8_t unk08[0x18];     // 08
    TableEntry* entries;     // 20

    iterator begin()
    {
        iterator it;
        if (entries)
        {
            it.entry = entries;
            it.last = entries + capacity;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() { return iterator(entries ? entries + capacity : 0); }

    void BSTScatterTableBase_ForEachImpl_lambda_8f3db67f(const ChangeVisitor& visitor);
};

// Runs the visitor on the value of every occupied entry.
void ValueTable::BSTScatterTableBase_ForEachImpl_lambda_8f3db67f(const ChangeVisitor& aFunctor)
{
    for (TableEntry& entry : *this)
        aFunctor(entry.value);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8f3db67f

// @f4 0x140cca610  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a6ab018d {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int RadioManager_lambda_a6ab018d_operator_call(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int BSTScatterTableBase_ForEachImpl_lambda_a6ab018d(Table* table, void* aFunctor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = RadioManager_lambda_a6ab018d_operator_call(aFunctor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a6ab018d

// @f4 0x140cca6c0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a8793249 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int RadioManager_lambda_a8793249_operator_call(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int BSTScatterTableBase_ForEachImpl_lambda_a8793249(Table* table, void* aFunctor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = RadioManager_lambda_a8793249_operator_call(aFunctor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a8793249

// @f4 0x140cca770  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4eb2a017 {
// addr: 0x140cca770
// src: reasoned from PC_PDB_2019 0x140cca770

class BSScrapArrayAllocator;

struct ReceiveEntry
{   static bool IsUnused(const ReceiveEntry* cur, const ReceiveEntry* last) { return cur < last && cur->link == nullptr; }
    void* reserved;
    void* receiver;
    void* link;
};

struct ReceiveQueue {
    uint8_t reserved0[4];
    uint32_t count;
    uint8_t reserved1[0x18];
    ReceiveEntry* entries;
};

struct ReceiverPtrArray {
    void* reserved;
    void* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;
};

struct ReceiveContext {
    void* query;
    ReceiverPtrArray* receivers;
};

extern char BSTArrayBase_IAllocatorFunctor_vftable[];

bool ReceiverData_ActivelyReceives(void* receiver, void* query);

void BSTScatterTableBase_ForEachImpl_lambda_4eb2a017(ReceiveQueue* queue, ReceiveContext* aFunctor)
{
    ReceiveEntry* begin = queue->entries;
    ReceiveEntry* end = nullptr;
    ReceiveEntry* it = nullptr;
    ReceiveEntry* scanEnd = nullptr;
    if (begin) {
        it = begin;
        scanEnd = begin + queue->count;
        while (ReceiveEntry::IsUnused(it, scanEnd))
            ++it;
    }
    if (queue->entries)
        end = queue->entries + queue->count;
    while (it != end) {
        void* receiver = it->receiver;
        if (ReceiverData_ActivelyReceives(receiver, aFunctor->query)) {
            ReceiverPtrArray* array = aFunctor->receivers;
            uint32_t cap = array->capacity;
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(array));
            uint32_t index = array->base.AddUninitialized(functor, cap, sizeof(void*));
            *reinterpret_cast<void**>(&functor) = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xFFFFFFFF) {
                void** slot = static_cast<void**>(array->data) + index;
                if (slot)
                    *slot = receiver;
            }
        }
        do {
            ++it;
        } while (it < scanEnd && it->link == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4eb2a017

// @f4 0x140cca880  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a048067f {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int RadioManager_lambda_a048067f_operator_call(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int BSTScatterTableBase_ForEachImpl_lambda_a048067f(Table* table, void* aFunctor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = RadioManager_lambda_a048067f_operator_call(aFunctor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a048067f

// @f4 0x140cca930  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d5b93287 {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int RadioManager_lambda_d5b93287_operator_call(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int BSTScatterTableBase_ForEachImpl_lambda_d5b93287(VisitArray* list, void* aFunctor)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = RadioManager_lambda_d5b93287_operator_call(aFunctor, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d5b93287

// @f4 0x140cca9d0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_27f8f9c3 {
struct EntryValue {
    float data[4];
};

struct InnerMap;

struct InnerEntry {
    int key;
    EntryValue value;
    InnerEntry* next;
};

struct OuterEntry {
    uint64_t key;
    InnerMap* value;
    OuterEntry* next;
};

template <class Entry>
static bool IsEmptySlot(const Entry* cur, const Entry* last)
{
    return cur < last && cur->next == 0;
}

template <class Entry>
class SlotIterator {
public:
    SlotIterator(Entry* cur, Entry* last) : m_cur(cur), m_last(last) {}
    bool operator!=(const SlotIterator& other) const { return m_cur != other.m_cur; }
    Entry& operator*() const { return *m_cur; }
    SlotIterator& operator++()
    {
        do {
            ++m_cur;
        } while (IsEmptySlot(m_cur, m_last));
        return *this;
    }
    Entry* m_cur;
    Entry* m_last;
};

template <class Entry>
struct HashMap {
    uint8_t pad00[4];
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;

    SlotIterator<Entry> begin()
    {
        Entry* first = 0;
        Entry* last = 0;
        if (entries) {
            first = entries;
            last = entries + capacity;
            while (IsEmptySlot(first, last))
                ++first;
        }
        return SlotIterator<Entry>(first, last);
    }
    SlotIterator<Entry> end()
    {
        Entry* last;
        if (entries)
            last = entries + capacity;
        else
            last = 0;
        return SlotIterator<Entry>(last, last);
    }
};

struct InnerMap {
    uint8_t pad00[8];
    HashMap<InnerEntry> map;
};

struct VisitorState {
    void* pFirst;
    void* pSecond;
};

struct InnerVisitor {
    void* pFirst;
    void* pSecond;
    InnerMap** ppInner;
};

int RadioManager_lambda_4d1281f6_operator_call(const InnerVisitor& aVisitor, int& arKey, __m128 aValue);

void BSTScatterTableBase_ForEachImpl_lambda_27f8f9c3(HashMap<OuterEntry>& arMap, const VisitorState& aFunctor)
{
    for (OuterEntry& rOuter : arMap) {
        InnerMap* pInner = rOuter.value;
        InnerVisitor visitor = { aFunctor.pFirst, aFunctor.pSecond, &pInner };
        SlotIterator<InnerEntry> it = pInner->map.begin();
        SlotIterator<InnerEntry> last = pInner->map.end();
        int eResult = 1;
        for (; it != last; ++it) {
            if (eResult != 1)
                break;
            int iKey = (*it).key;
            eResult = RadioManager_lambda_4d1281f6_operator_call(visitor, iKey, _mm_loadu_ps((*it).value.data));
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_27f8f9c3

// @f4 0x140ccab50  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_b575ef25 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int RadioManager_lambda_b575ef25_operator_call(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int BSTScatterTableBase_ForEachImpl_lambda_b575ef25(Table* table, void* aFunctor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = RadioManager_lambda_b575ef25_operator_call(aFunctor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_b575ef25

// @f4 0x140ccac00  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_float_CopyValues {
struct Entry {
    uint32_t key;
    uint32_t field_4;
    void* value;
};

struct Table {
    uint32_t field_0;
    uint32_t bucket_count;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

static bool IsEmpty(const Entry* entry, const Entry* scan_end) { return entry < scan_end && entry->value == nullptr; }

struct Sub {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct Node {
    uint64_t field_0;
    Sub sub;
};

struct Holder {
    Node* node;
};

void BSCRC32_GenerateCRC_2(int* result, uint32_t key, int flag);
bool BSTScatterTableKernel_SetAt_float_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(Sub* sub, uint64_t field, int index, Entry* entry, Entry* entry_copy, uint8_t* out);
void BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy(Sub* sub);

// Walks the occupied entries of a table and retries a step for each one until it succeeds.
void BSTScatterTableBase_ForEachImpl_float_CopyValues(Table* table, Holder* const& aFunctor) {
    Entry* entry = nullptr;
    Entry* scan_end = nullptr;
    if (table->entries != nullptr) {
        entry = table->entries;
        scan_end = table->entries + table->bucket_count;
        while (IsEmpty(entry, scan_end))
            ++entry;
    }
    Entry* end = nullptr;
    if (table->entries != nullptr) {
        end = table->entries + table->bucket_count;
    }
    while (entry != end) {
        Sub* sub = &aFunctor->node->sub;
        int slot;
        BSCRC32_GenerateCRC_2(&slot, entry->key, 0);
        int index = slot;
        uint8_t out;
        while (!BSTScatterTableKernel_SetAt_float_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(sub, sub->field_20, index, entry, entry, &out)) {
            BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy(sub);
        }
        do {
            ++entry;
        } while (entry < scan_end && entry->value == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_float_CopyValues

// @f4 0x140ccad10  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_11b8970e {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// src: RTTI

// A handle to a game object: an index and a use count in 32 bits.  src: modding community (CommonLibF4); layout src:
// reasoned
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of one type.  src: modding community (CommonLibF4)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    bool operator==(const BSPointerHandle& other) const { return untyped.handle == other.untyped.handle; }

    Handle untyped;
};


// A hash table: a set of reference handles.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ReferenceSet {
public:
    struct Entry {
        BSPointerHandle<TESObjectREFR> key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<2  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_11b8970e(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_11b8970e0ab5f4dae8c401eabbfe8380_: the work done on each reference (its type has no name in C++).
struct Work11b8970e {
    // _lambda_11b8970e0ab5f4dae8c401eabbfe8380_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult RadioManager_lambda_11b8970e_operator_call(BSPointerHandle<TESObjectREFR> handle) const;

    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> handle) const { return RadioManager_lambda_11b8970e_operator_call(handle); }
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> const& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ReferenceSet::BSTScatterTableBase_ForEachImpl_lambda_11b8970e<SetForEachConstShimFunctor<Work11b8970e>>(SetForEachConstShimFunctor<Work11b8970e>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_11b8970e

// @f4 0x140ccaeb0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_16aee748 {
// addr: 0x140ccaeb0
// src: reasoned from PC_PDB_2019 0x140ccaeb0 (BSTScatterTableBase ForEachImpl, RadioManager)
// Visits the used slots of a set of reference handles and applies a
// const shim functor that stops once a transmitter detects the player.


struct Handle
{
    unsigned int uiBits;
    bool operator==(const Handle& aRhs) const { return uiBits == aRhs.uiBits; }
};

struct HandleEntry
{
    static bool IsSlotUnused(const HandleEntry* apEntry, const HandleEntry* apEnd) { return apEntry < apEnd && apEntry->pNext == nullptr; }
    Handle hHandle;         // +0x00
    unsigned int uiPad04;             // +0x04
    HandleEntry* pNext;     // +0x08
};

struct TransmitterData
{
    unsigned char pad[0x3e];
    bool bPlayerDetected;             // +0x3E
};

struct TransmitterMap
{
    bool BSTScatterTableBase_GetAtImpl_TransmitterData(const Handle& aKey, TransmitterData*& arData) const;
};

extern TransmitterMap TransmitterMap_at_8;

struct Lambda
{
    bool& rDetected;
    const Handle& rQueryHandle;
    TransmitterData*& rpData;

    int operator()(const Handle& aHandle) const
    {
        Handle hKey = aHandle;
        rDetected = !(hKey == rQueryHandle)
            && TransmitterMap_at_8.BSTScatterTableBase_GetAtImpl_TransmitterData(hKey, rpData)
            && rpData->bPlayerDetected;
        return !rDetected;
    }
};

struct ShimFunctor
{
    Lambda* pLambda;

    int operator()(const HandleEntry& aEntry) const
    {
        return (*pLambda)(aEntry.hHandle);
    }
};

struct HandleTable
{
    unsigned int uiPad00;             // +0x00
    unsigned int uiSize;              // +0x04
    unsigned int uiFree;              // +0x08
    unsigned int uiGood;              // +0x0C
    void* pEOL;                       // +0x10
    void* pAllocPad;                  // +0x18
    const HandleEntry* pTable; // +0x20

    void BSTScatterTableBase_ForEachImpl_lambda_16aee748(ShimFunctor& aFunctor) const;
};

void HandleTable::BSTScatterTableBase_ForEachImpl_lambda_16aee748(ShimFunctor& aFunctor) const
{
    const HandleEntry* pEntry = nullptr;
    const HandleEntry* pEnd = nullptr;
    if (pTable)
    {
        pEntry = pTable;
        pEnd = pTable + uiSize;
        while (HandleEntry::IsSlotUnused(pEntry, pEnd))
            ++pEntry;
    }
    const HandleEntry* pLast = pTable ? pTable + uiSize : nullptr;
    int eResult = 1;
    while (pEntry != pLast && eResult == 1)
    {
        eResult = aFunctor(*pEntry);
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_16aee748

// @f4 0x140ccafa0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_689284be {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// src: RTTI

// A handle to a game object: an index and a use count in 32 bits.  src: modding community (CommonLibF4); layout src:
// reasoned
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of one type.  src: modding community (CommonLibF4)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    bool operator==(const BSPointerHandle& other) const { return untyped.handle == other.untyped.handle; }

    Handle untyped;
};


// A hash table: a set of reference handles.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ReferenceSet {
public:
    struct Entry {
        BSPointerHandle<TESObjectREFR> key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<2  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_689284be(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_689284be504bbd642c9dafbdc451cec8_: the work done on each reference (its type has no name in C++).
struct Work689284be {
    // _lambda_689284be504bbd642c9dafbdc451cec8_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult RadioManager_lambda_689284be_operator_call(BSPointerHandle<TESObjectREFR> handle) const;

    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> handle) const { return RadioManager_lambda_689284be_operator_call(handle); }
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> const& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ReferenceSet::BSTScatterTableBase_ForEachImpl_lambda_689284be<SetForEachConstShimFunctor<Work689284be>>(SetForEachConstShimFunctor<Work689284be>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_689284be

// @f4 0x140ccb050  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_fccf3dca {
struct BGSSaveGameBuffer
{
    char reserved0[8];
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiBufferPosition;
};

struct ScatterEntry
{
    float Item;
    float Value;
    ScatterEntry* pNext;
};

struct ScatterTable
{
    char reserved0[4];
    unsigned int uiSize;
    char reserved1[0x18];
    ScatterEntry* pTable;
};

struct SaveFunctor
{
    BGSSaveGameBuffer** ppSaveGameBuffer;
};

struct ForEachFunctor
{
    SaveFunctor* pFunctor;
};

extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, unsigned int newSize);

static bool IsEmpty(const ScatterEntry* cur, const ScatterEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

void BSTScatterTableBase_ForEachImpl_lambda_fccf3dca(ScatterTable* self, const ForEachFunctor* aFunctor)
{
    ScatterEntry* pTable = self->pTable;
    ScatterEntry* end = nullptr;
    ScatterEntry* entry = nullptr;
    ScatterEntry* last = nullptr;

    if (pTable != nullptr)
    {
        entry = pTable;
        last = pTable + self->uiSize;
        while (IsEmpty(entry, last))
            ++entry;
    }

    if (self->pTable != nullptr)
        end = pTable + self->uiSize;

    while (entry != end)
    {
        __m128 vItem = _mm_load_ss(&entry->Item);
        float item;
        _mm_store_ss(&item, vItem);
        BGSSaveGameBuffer* buffer = *aFunctor->pFunctor->ppSaveGameBuffer;
        unsigned int newPosition = buffer->uiBufferPosition + 4;
        if (newPosition > buffer->uiBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
        float finalItem = _mm_cvtss_f32(vItem);
        *reinterpret_cast<float*>(buffer->pBuffer + buffer->uiBufferPosition) = finalItem;
        buffer->uiBufferPosition = newPosition;

        do
            ++entry;
        while (entry < last && entry->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_fccf3dca

// @f4 0x140ccb130  game/misc/RadioManager.cpp:448
namespace ns_ForEachTransmitterOnFreq_lambda_0eebc84f {
// The registry.  src: reasoned name
extern "C" void* TransmitterMap_at_8;

// The registry iteration.  src: traced callee
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_b575ef25(void* a1, void* a2);

// The callback arguments.  src: reasoned name
struct CallbackArgs {
    void* m_pValue;    // +0x00
    void* m_pResult;   // +0x08
    void* m_pContext;  // +0x10
};

// Runs the registry once and returns the callback's result.  src: reasoned name
int ForEachTransmitterOnFreq_lambda_0eebc84f(float afFreq, void* context, void* unused)
{
    int result = 1;
    CallbackArgs args;
    args.m_pValue = &afFreq;
    args.m_pResult = &result;
    args.m_pContext = context;

    BSTScatterTableBase_ForEachImpl_lambda_b575ef25(&TransmitterMap_at_8, &args);
    return result;
}
}   // namespace ns_ForEachTransmitterOnFreq_lambda_0eebc84f

// @f4 0x140ccb1f0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_RadioManager {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_RadioManager(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager

// @f4 0x140ccb260  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_2 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_RadioManager_2(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_2

// @f4 0x140ccb2d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_3 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_RadioManager_3(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_3

// @f4 0x140ccb340  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_4 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_RadioManager_4(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_4

// @f4 0x140ccb3b0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_5 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_RadioManager_5(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_5

// @f4 0x140ccb490  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TransmitterData_NoOpPreviousValueFunctor {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_TransmitterData_NoOpPreviousValueFunctor(HashTable* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned int* aKey)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TransmitterData_NoOpPreviousValueFunctor

// @f4 0x140ccb4f0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_RadioManager_PipboyFrequencyDetectionEvent_ArrayEqualFunctor {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_PipboyFrequencyDetectionEvent(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_RadioManager_PipboyFrequencyDetectionEvent_ArrayEqualFunctor

// @f4 0x140ccb550  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_RadioManager_PipboyFrequencyDetectionEvent {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray& arArray, BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_RadioManager_PipboyFrequencyDetectionEvent

// @f4 0x140ccb5b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_RadioManager_PipboyRadioTuningEvent_ArrayEqualFunctor {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTEventSink<RadioManager::PipboyRadioTuningEvent>*>: tells whether two items are the same.
struct BSTEventSinkRadioManager_PipboyRadioTuningEventEqualFunctor {
    bool operator()(const BSTEventSinkRadioManager_PipboyRadioTuningEvent* a, const BSTEventSinkRadioManager_PipboyRadioTuningEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray& arArray, BSTEventSinkRadioManager_PipboyRadioTuningEvent*& arValue, BSTEventSinkRadioManager_PipboyRadioTuningEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkRadioManager_PipboyRadioTuningEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_RadioManager_PipboyRadioTuningEvent_ArrayEqualFunctor

// @f4 0x140ccb610  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_RadioManager_PipboyRadioTuningEvent {
// Private type for IsInArray_PipboyRadioTuningEvent (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_PipboyRadioTuningEvent(PointerArray* arArray, void* const* arValue)
{
    int found = -1;

    for (unsigned int i = 0; i < arArray->count; ++i) {
        if (found != -1) {
            break;
        }
        if (arArray->items[i] == *arValue) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_RadioManager_PipboyRadioTuningEvent

// @f4 0x140ccb670  bscore/bstarrayalg.h:305
namespace ns_IsInArray_RadioManager_PipboyTransmitterDetectionEvent_ArrayEqualFunctor {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*>: tells whether two items are the same.
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventEqualFunctor {
    bool operator()(const BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent* a, const BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray& arArray, BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent*& arValue, BSTEventSinkRadioManager_PipboyTransmitterDetectionEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_RadioManager_PipboyTransmitterDetectionEvent_ArrayEqualFunctor

// @f4 0x140ccb6d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_RadioManager_PipboyTransmitterDetectionEvent {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray& arArray, BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_RadioManager_PipboyTransmitterDetectionEvent

// @f4 0x140ccb730  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_SceneChannel {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_uint_SceneChannel(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_SceneChannel

// @f4 0x140ccb7f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_float_int {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable_float_int(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable_float_int(void (*aFunctor)(NodeStub *, unsigned int *), unsigned char abFreeMemory)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                aFunctor(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (abFreeMemory) {
            void *block = this->list;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_float_int

// @f4 0x140ccb8b0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_RangeInfo {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_BSPointerHandle_RangeInfo(Table* table, void (*aFunctor)(uint32_t* key, void* value), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    aFunctor(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_RangeInfo

// @f4 0x140ccb970  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_ReceiverData {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_BSPointerHandle_ReceiverData(Table* table, void (*aFunctor)(uint32_t* key, void* value), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    aFunctor(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_ReceiverData

// @f4 0x140ccba30  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_RepeaterData {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_BSPointerHandle_RepeaterData(Table* table, void (*aFunctor)(uint32_t* key, void* value), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    aFunctor(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_RepeaterData

// @f4 0x140ccbaf0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_TransmitterData {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_BSPointerHandle_TransmitterData(Table* table, void (*aFunctor)(uint32_t* key, void* value), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    aFunctor(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_TransmitterData

// @f4 0x140ccbbb0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SceneChannel_Handles {

// One chained hash-table slot.
struct HashEntry {
	uint32_t key;               // 00
	uint32_t value[5];          // 04
	HashEntry* next;  // 18
};

// The table: bucket array at 0x20.
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	HashEntry* buckets; // 20
};

typedef void (*ReleaseCallback)(uint32_t* key, uint32_t* value);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Hands every node to the callback, optionally frees the bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_SceneChannel_Handles(HashTable* table, ReleaseCallback aFunctor, bool abFreeMemory)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				uint32_t key = entry->key;
				aFunctor(&key, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SceneChannel_Handles

// @f4 0x140ccbc70  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_90003d2a {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern "C" unsigned char BSSoundHandle_IsValid(void*);
extern "C" void BSSoundHandle_Release(void*, unsigned char);
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, int);

int BSTScatterTableBase_KillTable_lambda_90003d2a(__int64 self, __int64 aFunctor, unsigned char abFreeMemory)
{
    __m128 lframe;
    __int64 v1007;
    __int64 v1008;
    unsigned char v1009;
    __int64 v1010;
    unsigned int v1011;
    __int64 v1012;
    __m128 v1013;
    __int64 v1014;
    unsigned char valid;
    __int64 v1028;
    unsigned int v1029;
    __int64 v1043;
    unsigned char valid2;
    __int64 v1057;
    unsigned int v1058;
    __int64 v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1089;
    unsigned int v1090;
    __int64 v1091;
    unsigned int v1105;
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 32));
    v1008 = (unsigned int)((unsigned int)0);
    v1009 = (unsigned int)((unsigned char)(abFreeMemory));
    (&v1010)[0] = (__int64)((__int64)(self));
    if (v1007 != (__int64)0) {
        v1011 = (unsigned int)(*(int*)((char*)((__int64)(self)) + 4));
        if (v1011 != (unsigned int)0) {
            v1012 = (__int64)(v1007 + (__int64)24);
            do {
                v1011 = (unsigned int)(v1011 - (unsigned int)1);
                if ((__int64)*(__int64*)((char*)(v1012)) != v1008) {
                    v1013 = _mm_loadu_ps((float*)((__int64)&*(float*)((char*)(v1012) - 20)));
                    v1014 = (__int64)((char*)&lframe + 8);
                    *(__m128*)(&lframe) = (__m128)(v1013);
                    valid = (unsigned char)BSSoundHandle_IsValid((void*)(v1014));
                    if (valid != (unsigned char)0) {
                        v1028 = (__int64)((char*)&lframe + 8);
                        v1029 = (unsigned int)((unsigned int)0);
                        BSSoundHandle_Release((void*)(v1028), (unsigned char)(v1029));
                    }
                    v1043 = (__int64)&lframe;
                    valid2 = (unsigned char)BSSoundHandle_IsValid((void*)(v1043));
                    if (valid2 != (unsigned char)0) {
                        v1057 = (__int64)&lframe;
                        v1058 = (unsigned int)((unsigned int)0);
                        BSSoundHandle_Release((void*)(v1057), (unsigned char)(v1058));
                    }
                    *(__int64*)((char*)(v1012)) = (__int64)(v1008);
                }
                v1012 = (__int64)(v1012 + (__int64)32);
            } while (v1011 != (unsigned int)0);
        }
        if ((unsigned char)(v1009) == (unsigned char)0) goto LocalL;
        v1073 = (__int64)(*(__int64*)((char*)(v1010) + 32));
        if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
            v1074 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
            v1075 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
            MemoryManager_UpdateInitState((void*)(v1075), (void*)(v1074));
        }
        v1089 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
        v1090 = (unsigned int)((unsigned int)0);
        v1091 = (__int64)(v1073);
        MemoryManager_Deallocate((void*)(v1089), (void*)(v1091), (int)(v1090));
        *(int*)((char*)(v1010) + 4) = (int)((unsigned int)(v1008));
        *(__int64*)((char*)(v1010) + 32) = (__int64)(v1008);
        goto LocalL;
    }
    *(int*)((char*)((__int64)(self)) + 4) = (int)((unsigned int)(v1008));
    LocalL:;
    v1105 = (unsigned int)(*(int*)((char*)(v1010) + 4));
    *(int*)((char*)(v1010) + 8) = (int)(v1105);
    *(int*)((char*)(v1010) + 12) = (int)(v1105);
    return (int)((int)(v1105));
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_90003d2a

// @f4 0x140ccbd70  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_4ff32c8f {

// One chained hash-table slot.
struct HashEntry {
	void* key;                  // 00
	void* value;                // 08
	HashEntry* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	HashEntry* buckets; // 20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t RangeInfoCache_2;

void StaticObjectCache_RangeInfo_256_Release(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_lambda_4ff32c8f(HashTable* table, void* aFunctor, bool abFreeMemory)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				StaticObjectCache_RangeInfo_256_Release(&RangeInfoCache_2, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_4ff32c8f

// @f4 0x140ccbe30  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_6e35c7d1 {

// One chained hash-table slot.
struct HashEntry {
	void* key;                  // 00
	void* value;                // 08
	HashEntry* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	HashEntry* buckets; // 20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t RepeaterDataCache;

void StaticObjectCache_RepeaterData_16_Release(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_lambda_6e35c7d1(HashTable* table, void* aFunctor, bool abFreeMemory)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				StaticObjectCache_RepeaterData_16_Release(&RepeaterDataCache, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_6e35c7d1

// @f4 0x140ccbef0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_7cda01f4 {

struct ReceiverData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct PoolEntry
{
    uint64_t unk00;
    ReceiverData* object;
    uint64_t unk10;
};

struct PoolTable
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry* entries;
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t ReceiverDataCache;

bool BSSoundHandle_IsValid(uint64_t* item);
void BSSoundHandle_Release(uint64_t* item, int arg);
void StaticObjectCache_ReceiverData_64_Release(void* global, ReceiverData* object);
void MemoryManager_UpdateInitState(uint64_t* allocator, int* lockState);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

int BSTScatterTableBase_KillTable_lambda_7cda01f4(PoolTable* self, void* aFunctor, bool abFreeMemory)
{
    PoolEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                ReceiverData* object = entry->object;
                if (BSSoundHandle_IsValid(&object->unk30))
                    BSSoundHandle_Release(&object->unk30, 0);
                StaticObjectCache_ReceiverData_64_Release(&ReceiverDataCache, object);
                entry->unk10 = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            PoolEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_7cda01f4

// @f4 0x140ccbfe0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_a6ccea12 {
extern "C" {
extern uint8_t TransmitterDataCache[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void StaticObjectCache_TransmitterData_64_Release(void* manager, void* owner);
void MemoryManager_UpdateInitState(void* queue, void* state);
void MemoryManager_Deallocate(void* queue, void* items, void* reserved);
}

struct ClearableElement {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct ClearableArray {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    ClearableElement* elements;
};

void BSTScatterTableBase_KillTable_lambda_a6ccea12(ClearableArray* self, void* aFunctor, bool abFreeMemory)
{
    (void)aFunctor;
    ClearableElement* element = self->elements;
    if (element) {
        uint32_t remaining = self->count;
        while (remaining--) {
            if (element->unk10) {
                StaticObjectCache_TransmitterData_64_Release(TransmitterDataCache, element->unk08);
                element->unk10 = nullptr;
            }
            ++element;
        }
        if (abFreeMemory) {
            void* storage = self->elements;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, 0);
            self->count = 0;
            self->elements = nullptr;
        }
    } else {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0C = self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_a6ccea12

// @f4 0x140ccc0a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_lambda_11de3acc {

// One chained hash-table slot.
struct HashEntry {
	void* key;                  // 00
	void* value;                // 08
	HashEntry* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	HashEntry* buckets; // 20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t SceneChannelCache_2;

void StaticObjectCache_SceneChannel_32_Release(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_lambda_11de3acc(HashTable* table, void* aFunctor, bool abFreeMemory)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				StaticObjectCache_SceneChannel_32_Release(&SceneChannelCache_2, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_11de3acc

// @f4 0x140ccc160  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_SceneChannel_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_uint_SceneChannel(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_SceneChannel_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_SceneChannel(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_SceneChannel_NoOpPreviousValueFunctor

// @f4 0x140ccc570  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_RadioManager {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry {
    uint32_t key;
    uint64_t value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry(const uint32_t& newKey, const uint64_t& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entries);

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager

// @f4 0x140ccc6e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_2 {
struct TableSlot {
    uint32_t key;
    uint64_t value;
    TableSlot* next;

    TableSlot(const uint32_t& newKey, const uint64_t& newValue, TableSlot* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct TableFreeList;
extern TableSlot* TakeFreeTableSlot(TableFreeList* table, TableSlot* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct TableFreeList {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    TableSlot* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(TableSlot* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool TableFreeList::InsertEntry(TableSlot* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        TableSlot* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) TableSlot(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            TableSlot* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                TableSlot* freeEntry = TakeFreeTableSlot(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    TableSlot* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) TableSlot(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(TableSlot), entry, sizeof(TableSlot));
                        home->next = freeEntry;
                        new (entry) TableSlot(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_2

// @f4 0x140ccc850  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_3 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry {
    uint32_t key;
    uint64_t value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry(const uint32_t& newKey, const uint64_t& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entries);

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_3

// @f4 0x140ccc9c0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_4 {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry {
    uint32_t key;
    uint64_t value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry(const uint32_t& newKey, const uint64_t& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entries);

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_4

// @f4 0x140cccb30  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_RadioManager_5 {
struct Handles { uint32_t a, b, c, d;  };

struct ScatterEntry {
    uint32_t key;
    Handles value;
    ScatterEntry* next;
    ScatterEntry(const uint32_t& newKey, const Handles& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_Handles(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const Handles* value);
};

// src: PC_PDB_2019 0x140cccb30
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const Handles* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Handles(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_RadioManager_5

// @f4 0x140ccce40  bscore/BSTScatterTable.h:1098
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_float_BSTSetKeyValuePolicy_BSTScatterTableKernel {
// BSTScatterTableBase_SetAtIfNotPresentImpl_float: inserts a_value under the 32-bit key *a_key, growing the table while the insert
// reports no room. Returns whether a new entry was created.

struct HashCode
{
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(HashCode* a_out, uint32_t a_key, int a_unk);

struct UIntKeyMap
{
    bool BSTScatterTableBase_SetAtIfNotPresentImpl_float(uint32_t* a_key, void* a_value, void* a_extra);
    int BSTScatterTableKernel_SetAtIfNotPresent_float(void* a_entries, uint32_t a_hash, uint32_t* a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy();

    unsigned char pad00[0x20];
    void* entries;
};

bool UIntKeyMap::BSTScatterTableBase_SetAtIfNotPresentImpl_float(uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    HashCode hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    uint32_t hashValue = hash.value;
    int result;
    while ((result = BSTScatterTableKernel_SetAtIfNotPresent_float(entries, hashValue, aKey, aValue, arPreviousValue)) == 0) {
        BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy();
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_float_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x140cccee0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_SceneChannel_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_SceneChannel_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_SceneChannel(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_SceneChannel_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_SceneChannel_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_SceneChannel(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_SceneChannel_BSTScatterTableKernel

// @f4 0x140cccf70  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_float_int_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_float_int_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_float_int(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_float_int_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_float_int_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_float_int(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_float_int_BSTScatterTableKernel

// @f4 0x140ccd000  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_float_BSTSetKeyValuePolicy_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_float_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_float_BSTSetKeyValuePolicy_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_float_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_float_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x140ccd090  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_RadioManager(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_RangeInfo(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_RadioManager(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_RadioManager(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_RangeInfo(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager

// @f4 0x140ccd120  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_2 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_RadioManager_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_ReceiverData(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_RadioManager_2(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_RadioManager_2(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_ReceiverData(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_2

// @f4 0x140ccd1b0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_3 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_RadioManager_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSPointerHandle_RepeaterData(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_RadioManager_3(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_RadioManager_3(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSPointerHandle_RepeaterData(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_3

// @f4 0x140ccd240  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_4 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_RadioManager_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_TransmitterData(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_RadioManager_4(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_RadioManager_4(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_TransmitterData(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_4

// @f4 0x140ccd2d0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_5 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_RadioManager_5(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_Handles(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_RadioManager_5(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_RadioManager_5(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_Handles(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_RadioManager_5

// @f4 0x140ccd3d0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_RangeInfo_ctor {
class Anonymous_namespace_RangeInfo;  // `anonymous_namespace'::RangeInfo
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<`anonymous_namespace'::RangeInfo*>: a BSTArray<`anonymous_namespace'::RangeInfo*, BSScrapArrayAllocator>.
class Anonymous_namespace_RangeInfoPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_RangeInfoPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_RangeInfoPtrScrapArray* Anonymous_namespace_RangeInfoPtrScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(Anonymous_namespace_RangeInfo*));
    return this;
}
}   // namespace ns_BSScrapArray_RangeInfo_ctor

// @f4 0x140ccd440  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_ReceiverData_ctor {
class Anonymous_namespace_ReceiverData;  // `anonymous_namespace'::ReceiverData
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<`anonymous_namespace'::ReceiverData*>: a BSTArray<`anonymous_namespace'::ReceiverData*, BSScrapArrayAllocator>.
class Anonymous_namespace_ReceiverDataPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_ReceiverDataPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_ReceiverDataPtrScrapArray* Anonymous_namespace_ReceiverDataPtrScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(Anonymous_namespace_ReceiverData*));
    return this;
}
}   // namespace ns_BSScrapArray_ReceiverData_ctor

// @f4 0x140ccd4b0  bscore/BSTArray.inl:56
namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_ctor {
class Anonymous_namespace_RangeInfo;  // `anonymous_namespace'::RangeInfo
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::RangeInfo*, BSScrapArrayAllocator>
class Anonymous_namespace_RangeInfoPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_RangeInfoPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_RangeInfoPtrScrapBSTArray* Anonymous_namespace_RangeInfoPtrScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(Anonymous_namespace_RangeInfo*));
    return this;
}
}   // namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_ctor

// @f4 0x140ccd520  bscore/BSTArray.inl:56
namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_ctor {
class Anonymous_namespace_ReceiverData;  // `anonymous_namespace'::ReceiverData
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::ReceiverData*, BSScrapArrayAllocator>
class Anonymous_namespace_ReceiverDataPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_ReceiverDataPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_ReceiverDataPtrScrapBSTArray* Anonymous_namespace_ReceiverDataPtrScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(Anonymous_namespace_ReceiverData*));
    return this;
}
}   // namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_ctor

// @f4 0x140ccd590  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PipboyFrequencyDetectionEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PipboyFrequencyDetectionEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PipboyFrequencyDetectionEvent

// @f4 0x140ccd5b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PipboyRadioTuningEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PipboyRadioTuningEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PipboyRadioTuningEvent

// @f4 0x140ccd5d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PipboyTransmitterDetectionEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_PipboyTransmitterDetectionEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_PipboyTransmitterDetectionEvent

// @f4 0x140ccd780  bscore/bstevent.h:126
namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140CCD780 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140CCD780();
};

// Starts unlocked with empty lists.
LockedLists140CCD780::LockedLists140CCD780() : flag(false)
{
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_ctor

// @f4 0x140ccd7f0  bscore/bstevent.h:126
namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140CCD7F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140CCD7F0();
};

// Starts unlocked with empty lists.
LockedLists140CCD7F0::LockedLists140CCD7F0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_ctor

// @f4 0x140ccd860  bscore/bstevent.h:126
namespace ns_BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140CCD860 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140CCD860();
};

// Starts unlocked with empty lists.
LockedLists140CCD860::LockedLists140CCD860() : flag(false)
{
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_ctor

// @f4 0x140ccdfb0  game/misc/RadioManager.cpp:110
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_StaticObjectCache_RangeInfo_256_ctor {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140ccdfb0
// src: PDB 1.10.155 (class and members)

// NiPoint3::ZERO (src: PDB 1.10.155), a static member the shared map does not name, read through its placeholder.
extern const NiPoint3 NiPoint3_ZERO;

// src: PDB 1.10.155 (class BSActorPathingMessageQueue)
class BSActorPathingMessageQueue;

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount, the reference-count policy)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (class template BSTSmartPointer: member pPtr and the default constructor)
template <class T, template <class> class TPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;  // 00
};

namespace
{
    // src: PDB 1.10.155 (struct RangeInfo: members and the default constructor)
    struct RangeInfo
    {
        RangeInfo()
            : LastTransLoc(NiPoint3_ZERO), LastRcvrLoc(NiPoint3_ZERO), spPathMessageQueue(), LastTransParent(0),
              LastRcvrParent(0), LastRange(FLT_MAX), fSignalLevel(0.0f), fNextCheckCountdown(0.0f), BestRange(FLT_MAX),
              BestSignalLevel(0.0f), BestInOuterRadius(false), IsSynced(false), bInOuterRadius(false),
              CurrentInteriorCanReceive(false)
        {
        }

        NiPoint3 LastTransLoc;    // 00
        NiPoint3 LastRcvrLoc;     // 0c
        BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spPathMessageQueue;  // 18
        unsigned int LastTransParent;    // 20
        unsigned int LastRcvrParent;     // 24
        float LastRange;                 // 28
        float fSignalLevel;              // 2c
        float fNextCheckCountdown;       // 30
        float BestRange;                 // 34
        float BestSignalLevel;           // 38
        bool BestInOuterRadius;          // 3c
        bool IsSynced;                   // 3d
        bool bInOuterRadius;             // 3e
        bool CurrentInteriorCanReceive;  // 3f
    };

    // src: PDB 1.10.155 (class template StaticObjectCache: members and the default constructor)
    template <class T, unsigned int Count>
    class StaticObjectCache
    {
    public:
        StaticObjectCache()
        {
            iOverflowCount = 0;
            memset(ObjectStatus, 0, sizeof(ObjectStatus));
        }

        static const unsigned int uiStatusBytesC;
        T ObjectCache[Count];                   // 00
        unsigned char ObjectStatus[Count / 8];  // 4000 for Count=256
        int iOverflowCount;                     // 4020 for Count=256
    };

    template <class T, unsigned int Count>
    const unsigned int StaticObjectCache<T, Count>::uiStatusBytesC = Count / 8;

    template class StaticObjectCache<RangeInfo, 256>;
}
}   // namespace ns_StaticObjectCache_RangeInfo_256_ctor
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140cce060  game/misc/RadioManager.cpp:110
namespace ns_StaticObjectCache_ReceiverData_64_ctor {
extern unsigned char BSTScatterTableKernel_deadbeef_RangeInfo[];
extern unsigned BSUntypedPointerHandle_21_5_hNull;

namespace
{
struct ReceiverMap
{
    unsigned char pad00[0x0C];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    const void* pTerminator;
    unsigned char pad20[8];
    void* pTable;
    unsigned int lastFreeEntry;
    unsigned short reserved34;
};

// src: PDB 1.10.155
struct ReceiverData
{
    ReceiverMap RangeMap;
    unsigned int handleBits;
    unsigned int reserved3C;
    uint64_t reserved40;
    float fTunedFreq;
    float fCurrFreq;
    float initialValueX;
    float initialValueY;
    float initialValueZ;
    bool bEnabled;
};

template <class T, unsigned int N>
struct StaticObjectCache;

template <>
struct StaticObjectCache<ReceiverData, 64>
{
    ReceiverData ObjectCache[64];
    unsigned char ObjectStatus[8];
    int iOverflowCount;

    StaticObjectCache();
};

// src: PC_PDB_2019 0x140cce060
StaticObjectCache<ReceiverData, 64>::StaticObjectCache()
{
    int i = 63;
    ReceiverData* receiver = ObjectCache;
    do
    {
        --i;
        receiver->RangeMap.uiSize = 0;
        receiver->RangeMap.uiFree = 0;
        receiver->RangeMap.uiLastFree = 0;
        receiver->RangeMap.pTerminator = BSTScatterTableKernel_deadbeef_RangeInfo;
        receiver->RangeMap.pTable = nullptr;
        receiver->RangeMap.lastFreeEntry = 0xFFFFFFFF;
        receiver->RangeMap.reserved34 = 0;
        ++receiver;
        receiver[-1].handleBits = BSUntypedPointerHandle_21_5_hNull;
        receiver[-1].reserved40 = 0;
        receiver[-1].fTunedFreq = 0.0f;
        receiver[-1].fCurrFreq = 0.0f;
        receiver[-1].initialValueX = 1.0f;
        receiver[-1].initialValueY = 1.0f;
        receiver[-1].initialValueZ = 1.0f;
        receiver[-1].bEnabled = false;
    } while (i >= 0);

    iOverflowCount = 0;
    memset(ObjectStatus, 0, sizeof(ObjectStatus));
}
}
}   // namespace ns_StaticObjectCache_ReceiverData_64_ctor

// @f4 0x140cce0f0  game/misc/RadioManager.cpp:110
namespace ns_StaticObjectCache_RepeaterData_16_ctor {
extern uint8_t BSTScatterTableKernel_deadbeef_5[];

struct RepeaterData {
    uint32_t unk00[3];
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    void* dataPtr;
    uint64_t unk20;
    uint64_t unk28;
};

struct StaticObjectCache {
    RepeaterData entries[16];
    uint8_t unk300[2];
    uint32_t count;
};

StaticObjectCache* StaticObjectCache_RepeaterData_16_ctor(StaticObjectCache* cache)
{
    RepeaterData* entry = cache->entries;
    for (int i = 15; i >= 0; --i) {
        entry->unk0C = 0;
        entry->unk10 = 0;
        entry->unk14 = 0;
        entry->dataPtr = BSTScatterTableKernel_deadbeef_5;
        entry->unk28 = 0;
        ++entry;
    }
    cache->count = 0;
    memset(cache->unk300, 0, sizeof(cache->unk300));
    return cache;
}
}   // namespace ns_StaticObjectCache_RepeaterData_16_ctor

// @f4 0x140cce140  game/misc/RadioManager.cpp:110
namespace ns_StaticObjectCache_SceneChannel_32_ctor {
// src: PDB 1.10.155
// BSTScatterTableKernel_deadbeef_Handles: BSTScatterTable sentinel terminator
extern const void* BSTScatterTableKernel_deadbeef_Handles[];
// BSUntypedPointerHandle_21_5_hNull: BSUntypedPointerHandle<21,5>::hNull
extern unsigned int BSUntypedPointerHandle_21_5_hNull;

// src: PDB 1.10.155
struct ReceiverMap_t
{
    char pad0[0x0C];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    const void* pTerminator;
    char pad20[8];
    void* pTable;
};

// src: PDB 1.10.155
struct BSPointerHandle
{
    unsigned int iBits;

    BSPointerHandle& operator=(unsigned int rhs)
    {
        iBits = rhs;
        return *this;
    }
};

// src: PDB 1.10.155
struct SceneChannel
{
    ReceiverMap_t ReceiverMap;
    BSPointerHandle PrimaryReceiver;
    unsigned int uiSoundID;
    float fDesiredDuration;
    bool bSoundQueued;
    char pad3D[3];
};

// src: PDB 1.10.155
struct StaticObjectCache_SceneChannel_32
{
    SceneChannel ObjectCache[32];
    unsigned char ObjectStatus[4];
    int iOverflowCount;
};

// src: PDB 1.10.155
// `anonymous namespace'::StaticObjectCache<`anonymous namespace'::SceneChannel,32>::StaticObjectCache<`anonymous namespace'::SceneChannel,32>
StaticObjectCache_SceneChannel_32* StaticObjectCache_SceneChannel_32_ctor(StaticObjectCache_SceneChannel_32* self)
{
    int i = 31;
    SceneChannel* channel = self->ObjectCache;
    do {
        --i;
        channel->ReceiverMap.uiSize = 0;
        channel->ReceiverMap.uiFree = 0;
        channel->ReceiverMap.uiLastFree = 0;
        channel->ReceiverMap.pTerminator = BSTScatterTableKernel_deadbeef_Handles;
        channel->ReceiverMap.pTable = nullptr;
        channel->PrimaryReceiver = BSUntypedPointerHandle_21_5_hNull;
        channel->uiSoundID = 0xFFFFFFFF;
        channel->fDesiredDuration = 0.0f;
        channel->bSoundQueued = false;
        ++channel;
    } while (i >= 0);
    *(uint64_t*)self->ObjectStatus = 0;
    return self;
}
}   // namespace ns_StaticObjectCache_SceneChannel_32_ctor

// @f4 0x140cce1a0  game/misc/RadioManager.cpp:110
namespace ns_StaticObjectCache_TransmitterData_64_ctor {
// addr: 0x140cce1a0
// src: public symbol name, PC_PDB_2019 0x140cce1a0

extern unsigned char BSTScatterTableKernel_deadbeef_uint_SceneChannel;   // shared empty-string storage
extern unsigned int BSUntypedPointerHandle_21_5_hNull;    // null handle value

// Object handle that starts out as the null handle.
struct Handle
{
    unsigned int uiHandle;            // 0000

    Handle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}
};

// String reference that starts out pointing at the empty string.
struct StringRef
{
    const unsigned char* pData;       // 0000

    StringRef() : pData(&BSTScatterTableKernel_deadbeef_uint_SceneChannel) {}
};

// Head of the free list.
struct ListHead
{
    void* pFirst;                     // 0000
};

// One slot of the cache; only the members the constructor writes are named.
struct TransmitterData
{
    unsigned int unk00;               // 0000
    unsigned int unk04;               // 0004
    unsigned int unk08;               // 0008
    float fX;                         // 000c
    float fY;                         // 0010
    float fZ;                         // 0014
    StringRef name;         // 0018
    unsigned int unk20;               // 0020
    unsigned int unk24;               // 0024
    void* pNext;                      // 0028
    Handle hFirst;          // 0030
    Handle hSecond;         // 0034
    unsigned int unk38;               // 0038
    unsigned short unk3c;             // 003c
    unsigned char unk3e;              // 003e
    unsigned char unk3f;              // 003f

    TransmitterData() : fX(0.0f), fY(0.0f), fZ(0.0f), pNext(0), unk38(0), unk3c(0), unk3e(0)
    {
    }
};

// Fixed-size cache of 64 transmitter records.
class StaticObjectCache
{
public:
    TransmitterData m_entries[64];   // 0000
    ListHead m_head;                 // 1000
    unsigned int m_uiCount;                    // 1008

    StaticObjectCache();
};

// StaticObjectCache_TransmitterData_64_ctor: builds every slot, then empties the free list.

StaticObjectCache::StaticObjectCache()
{
    m_uiCount = 0;
    m_head = ListHead();
}
}   // namespace ns_StaticObjectCache_TransmitterData_64_ctor

// @f4 0x140cce210  bscore/BSTScatterTable.h:135
void* BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_uint_SceneChannel(void** self, void* value) { *self = value; return self; }

// @f4 0x140cce220  bscore/BSTScatterTable.h:135
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_ReceiverData {
void* BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_ReceiverData(void** self, void* apValueStore) { *self = apValueStore; return self; }
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_ReceiverData

// @f4 0x140cce230  bscore/BSTScatterTable.h:135
void* BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_ctor_Handles(void** self, void* value) { *self = value; return self; }

// @f4 0x140cce240  bscore/BSTScatterTable.h:851
namespace ns_BSTScatterTableBase_ConstIterator_ctor_uint_SceneChannel_BSTScatterTableDefaultKVStorage_RadioManager {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_uint_SceneChannel_BSTScatterTableDefaultKVStorage_RadioManager(PairB220* self, void* apCurr, void* apEnd)
{
    self->first = apCurr;
    self->second = apEnd;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_uint_SceneChannel_BSTScatterTableDefaultKVStorage_RadioManager

// @f4 0x140cce250  bscore/BSTScatterTable.h:805
namespace ns_BSTScatterTableBase_ConstIterator_ctor_uint_SceneChannel_BSTScatterTableDefaultKVStorage_RadioManager_2 {

extern "C" TargetStruct* BSTScatterTableBase_ConstIterator_ctor_uint_SceneChannel_BSTScatterTableDefaultKVStorage_RadioManager_2(TargetStruct* self, TargetStruct* aRhs)
{
    self->unk00 = aRhs->unk00;
    self->unk08 = aRhs->unk08;

    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_uint_SceneChannel_BSTScatterTableDefaultKVStorage_RadioManager_2

// @f4 0x140cce270  bscore/BSTScatterTable.h:851
namespace ns_BSTScatterTableBase_ConstIterator_ctor_RangeInfo {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_RangeInfo(PairB220* self, void* apCurr, void* apEnd)
{
    self->first = apCurr;
    self->second = apEnd;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_RangeInfo

// @f4 0x140cce280  bscore/BSTScatterTable.h:851
namespace ns_BSTScatterTableBase_ConstIterator_ctor_ReceiverData {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_ReceiverData(PairB220* self, void* apCurr, void* apEnd)
{
    self->first = apCurr;
    self->second = apEnd;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_ReceiverData

// @f4 0x140cce290  bscore/BSTScatterTable.h:851
namespace ns_BSTScatterTableBase_ConstIterator_ctor_TransmitterData {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_TransmitterData(PairB220* self, void* apCurr, void* apEnd)
{
    self->first = apCurr;
    self->second = apEnd;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_TransmitterData

// @f4 0x140cce2a0  bscore/BSTScatterTable.h:851
namespace ns_BSTScatterTableBase_ConstIterator_ctor_RadioManager {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_RadioManager(PairB220* self, void* apCurr, void* apEnd)
{
    self->first = apCurr;
    self->second = apEnd;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_RadioManager

// @f4 0x140cce2b0  bscore/BSTScatterTable.h:805
// A pair of 8-byte values.
struct Pair {
    uint64_t first;
    uint64_t second;

    Pair* BSTScatterTableBase_ConstIterator_ctor_RadioManager_2(const Pair& other);
};

// Copy assignment.
Pair* Pair::BSTScatterTableBase_ConstIterator_ctor_RadioManager_2(const Pair& other)
{
    first = other.first;
    second = other.second;
    return this;
}

// @f4 0x140cce2d0
namespace ns_SceneChannel_Handles_ctor {
// Reasoned: a reference that starts unset.
struct SceneChannel_Handles_ctor_Ref
{
    SceneChannel_Handles_ctor_Ref() : id(0xffffffff), indexLow(0), indexHigh(0) {}
    uint32_t id;    // 0x00
    uint8_t  indexLow;  // 0x04
    uint8_t  indexHigh; // 0x05
};

// Reasoned: constructor; both references start unset.
struct SceneChannel_Handles_ctor_Pair
{
    SceneChannel_Handles_ctor_Pair();

    SceneChannel_Handles_ctor_Ref first;  // 0x00
    SceneChannel_Handles_ctor_Ref second; // 0x08
};

SceneChannel_Handles_ctor_Pair::SceneChannel_Handles_ctor_Pair()
{
}
}   // namespace ns_SceneChannel_Handles_ctor

// @f4 0x140cce2f0
extern const char InitialLoadListener_vftable[];

DispatchObject* InitialLoadListener_ctor(DispatchObject* self)
{
    self->dispatch = InitialLoadListener_vftable;
    return self;
}

// @f4 0x140cce300  bscore/BSTScatterTable.h:906
TwoPointers* BSTScatterTableBase_Iterator_ctor_uint_SceneChannel(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}

// @f4 0x140cce310  bscore/BSTScatterTable.h:906
TwoPointers* BSTScatterTableBase_Iterator_ctor_BSPointerHandle(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}

// @f4 0x140cce320
extern const char LoadGameListener_vftable[];

DispatchObject* LoadGameListener_ctor(DispatchObject* self)
{
    self->dispatch = LoadGameListener_vftable;
    return self;
}

// @f4 0x140cce330  game/misc/RadioManager.h:32
namespace ns_RadioManager_PipboyFrequencyDetectionEvent_ctor {
// A small record holding a scalar value at offset 0 and a byte flag at offset 4.
struct PipboyFrequencyDetectionEvent {
    float fFrequency;        // offset 0x0
    uint8_t bDetected;       // offset 0x4
};

// Stores the supplied scalar and flag into the record and returns the record.
// src: reasoned from the instruction sequence (12-byte leaf setter).
PipboyFrequencyDetectionEvent* RadioManager_PipboyFrequencyDetectionEvent_ctor(PipboyFrequencyDetectionEvent* record, float afFrequency, bool abDetected)
{
    record->fFrequency = afFrequency;
    record->bDetected = abDetected;
    return record;
}
}   // namespace ns_RadioManager_PipboyFrequencyDetectionEvent_ctor

// @f4 0x140cce340  game/misc/RadioManager.h:59
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* RadioManager_PipboyRadioTuningEvent_ctor(char* self, float afFrequency, uint8_t abTemporary)
{
    *reinterpret_cast<float*>(self) = afFrequency;
    *((self + 0x4)) = abTemporary;
    return self;
}

// @f4 0x140cce350  game/misc/RadioManager.h:44
namespace ns_RadioManager_PipboyTransmitterDetectionEvent_ctor {
// A pointer paired with a one-byte flag.
struct PipboyTransmitterDetectionEvent
{
	void* rTransmitter;       // 00
	bool Detected;           // 08

	PipboyTransmitterDetectionEvent* RadioManager_PipboyTransmitterDetectionEvent_ctor(void* a_pointer, bool a_flag);
};

// Sets both members and returns the object, as an initialiser does.
PipboyTransmitterDetectionEvent* PipboyTransmitterDetectionEvent::RadioManager_PipboyTransmitterDetectionEvent_ctor(void* arTransmitter, bool aDetected)
{
	rTransmitter = arTransmitter;
	Detected = aDetected;
	return this;
}
}   // namespace ns_RadioManager_PipboyTransmitterDetectionEvent_ctor

// @f4 0x140cce360
extern const char PlayerCellListener_vftable[];

DispatchObject* PlayerCellListener_ctor(DispatchObject* self)
{
    self->dispatch = PlayerCellListener_vftable;
    return self;
}

// @f4 0x140cce370  game/misc/RadioManager.cpp:253
namespace ns_RangeInfo_ctor {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// src: reasoned name -- initializes a six-component vector record with extent bounds
struct RangeInfo {
    float    LastTransLoc_x;      // 0x00
    float    LastTransLoc_y;      // 0x04
    float    LastTransLoc_z;      // 0x08
    float    LastRcvrLoc_x;      // 0x0c
    float    LastRcvrLoc_y;      // 0x10
    float    LastRcvrLoc_z;      // 0x14
    uint64_t spPathMessageQueue;     // 0x18
    uint64_t z20;     // 0x20
    float    LastRange; // 0x28
    uint32_t fSignalLevel;     // 0x2c
    uint32_t fNextCheckCountdown;     // 0x30
    float    BestRange; // 0x34
    uint32_t BestSignalLevel;     // 0x38
    uint32_t z3c;     // 0x3c
};

RangeInfo* RangeInfo_ctor(RangeInfo* self)
{
    self->LastTransLoc_x = NiPoint3_ZERO;
    self->LastTransLoc_y = NiPoint3_ZERO_y;
    self->LastTransLoc_z = NiPoint3_ZERO_z;
    self->LastRcvrLoc_x = NiPoint3_ZERO;
    self->LastRcvrLoc_y = NiPoint3_ZERO_y;
    float& rf = self->LastRcvrLoc_z;
    float t = NiPoint3_ZERO_z;
    self->spPathMessageQueue = 0;
    rf = t;
    self->z20 = 0;
    self->LastRange = 3.4028234663852886e+38f;
    self->fSignalLevel = 0;
    self->fNextCheckCountdown = 0;
    self->BestRange = 3.4028234663852886e+38f;
    self->BestSignalLevel = 0;
    self->z3c = 0;
    return self;
}
}   // namespace ns_RangeInfo_ctor

// @f4 0x140cce3f0  game/misc/RadioManager.cpp:300
namespace ns_ReceiverData_ctor {
extern uint8_t BSTScatterTableKernel_deadbeef_RangeInfo;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// An object of at least 0x5d bytes; only the fields its constructor sets are named.
struct Record {
    // A link to another object with its index and flags.
    struct Link {
        Link() : target(0), index(-1), flags(0) {}

        uint64_t target;
        int32_t index;
        uint16_t flags;
    };

    // The two ends of a list.
    struct List {
        List() : head(0), tail(0) {}

        uint64_t head;
        uint64_t tail;
    };

    Record();

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t first;
    uint32_t second;
    uint32_t third;
    void* table;
    uint64_t unknown20;
    Link link;
    uint32_t stamp;
    List list;
    float scaleX;
    float scaleY;
    float scaleZ;
    bool dirty;
};

// Sets every field to its default: no link, an empty list and a scale of one.
Record::Record() :
    first(0),
    second(0),
    third(0),
    table(&BSTScatterTableKernel_deadbeef_RangeInfo),
    stamp(BSUntypedPointerHandle_21_5_hNull),
    scaleX(1.0f),
    scaleY(1.0f),
    scaleZ(1.0f),
    dirty(false)
{
}
}   // namespace ns_ReceiverData_ctor

// @f4 0x140cce440  game/misc/RadioManager.cpp:331
namespace ns_RepeaterData_ctor {
extern char BSTScatterTableKernel_deadbeef_5;

void* RepeaterData_ctor(void* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    *(uint32_t*)((uint8_t*)rcx + 0x14) = 0;
    *(void**)((uint8_t*)rcx + 0x18) = (void*)&BSTScatterTableKernel_deadbeef_5;
    *(uint64_t*)((uint8_t*)rcx + 0x28) = 0;
    return rcx;
}
}   // namespace ns_RepeaterData_ctor

// @f4 0x140cce460  game/misc/RadioManager.cpp:190
namespace ns_SceneChannel_ctor {
extern "C" uint8_t BSTScatterTableKernel_deadbeef_Handles[];
extern "C" int BSUntypedPointerHandle_21_5_hNull;

#pragma pack(push, 1)
struct SceneChannel
{
    uint8_t  m_auGap00[0x0c];
    uint64_t m_uField0c;   // 0x0c
    uint32_t m_uField14;   // 0x14
    void*    m_pField18;   // 0x18
    uint8_t  m_auGap20[8];
    uint64_t m_uField28;   // 0x28
    uint32_t m_uField30;   // 0x30
    uint32_t m_uField34;   // 0x34
    uint32_t m_uField38;   // 0x38
    uint8_t  m_uField3c;   // 0x3c
};
#pragma pack(pop)

SceneChannel* SceneChannel_ctor(SceneChannel* self)
{
    self->m_pField18 = BSTScatterTableKernel_deadbeef_Handles;
    self->m_uField0c = 0;
    self->m_uField14 = 0;
    self->m_uField28 = 0;
    self->m_uField30 = BSUntypedPointerHandle_21_5_hNull;
    uint32_t* slot = &self->m_uField34;
    *slot = 0xffffffff;
    self->m_uField38 = 0;
    self->m_uField3c = 0;
    return self;
}
}   // namespace ns_SceneChannel_ctor

// @f4 0x140cce4a0  game/misc/RadioManager.cpp:214
namespace ns_TransmitterData_ctor {
extern uint8_t  BSTScatterTableKernel_deadbeef_uint_SceneChannel[];
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

#pragma pack(push, 4)
struct TransmitterData
{
    TransmitterData* TransmitterData_ctor(); // constructor

    uint8_t  unk00[0xc];
    uint64_t unk0C; // 0x0c
    uint32_t unk14; // 0x14
    void*    unk18; // 0x18
    uint8_t  unk20[8];
    uint64_t unk28; // 0x28
    uint32_t unk30; // 0x30
    uint32_t unk34; // 0x34
    struct
    {
        void Clear() { a = 0; b = 0; c = 0; }
        uint32_t a; // 0x38
        uint16_t b; // 0x3c
        uint8_t  c; // 0x3e
    } unk38;
};
#pragma pack(pop)

TransmitterData* TransmitterData::TransmitterData_ctor()
{
    unk18 = BSTScatterTableKernel_deadbeef_uint_SceneChannel;
    unk0C = 0;
    unk14 = 0;
    unk28 = 0;
    unk30 = BSUntypedPointerHandle_21_5_hNull;
    unk34 = BSUntypedPointerHandle_21_5_hNull;
    unk38.Clear();
    return this;
}
}   // namespace ns_TransmitterData_ctor

// @f4 0x140cce4e0
namespace ns_WorkshopListener_ctor {
extern const char WorkshopListener_vftable[];

DispatchObject* WorkshopListener_ctor(DispatchObject* self)
{
    self->dispatch = WorkshopListener_vftable;
    return self;
}
}   // namespace ns_WorkshopListener_ctor

// @f4 0x140cce4f0  shared/misc/handletypes.h:126
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_RangeInfo()
{
}

// @f4 0x140cce500  shared/misc/handletypes.h:126
namespace ns_HandleDetail_AsKeyStorage_dtor_ReceiverData {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_ReceiverData()
{
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_ReceiverData

// @f4 0x140cce510  shared/misc/handletypes.h:126
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_TESObjectREFR_RepeaterData()
{
}

// @f4 0x140cce520  shared/misc/handletypes.h:126
namespace ns_HandleDetail_AsKeyStorage_dtor_TransmitterData {
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_TransmitterData()
{
}
}   // namespace ns_HandleDetail_AsKeyStorage_dtor_TransmitterData

// @f4 0x140cce530  shared/misc/handletypes.h:126
// Does nothing (an empty override or callback).
void HandleDetail_AsKeyStorage_dtor_SceneChannel()
{
}

// @f4 0x140cce540
namespace ns_BSScrapArray_RangeInfo_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_RangeInfo_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_RangeInfo_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_RangeInfo_dtor

// @f4 0x140cce570
namespace ns_BSScrapArray_ReceiverData_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_ReceiverData_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_ReceiverData_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_ReceiverData_dtor

// @f4 0x140cce5a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_RangeInfo_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_RangeInfo_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_dtor

// @f4 0x140cce5d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_ReceiverData_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_ReceiverData_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_dtor

// @f4 0x140cce600  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PipboyFrequencyDetectionEvent {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PipboyFrequencyDetectionEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray::BSTArray_dtor_PipboyFrequencyDetectionEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PipboyFrequencyDetectionEvent

// @f4 0x140cce640  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PipboyRadioTuningEvent {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PipboyRadioTuningEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray::BSTArray_dtor_PipboyRadioTuningEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PipboyRadioTuningEvent

// @f4 0x140cce680  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PipboyTransmitterDetectionEvent {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PipboyTransmitterDetectionEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray::BSTArray_dtor_PipboyTransmitterDetectionEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PipboyTransmitterDetectionEvent

// @f4 0x140cce7e0
namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_dtor

// @f4 0x140cce880
namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_RadioManager_PipboyRadioTuningEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_dtor

// @f4 0x140cce920
namespace ns_BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_dtor

// @f4 0x140cceb10  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_SceneChannel {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_uint_SceneChannel(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint_SceneChannel(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_uint_SceneChannel(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_SceneChannel

// @f4 0x140ccebd0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_float_int {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_float_int(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_dtor_float_int(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_float_int(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_float_int

// @f4 0x140ccec90  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_RangeInfo {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_RangeInfo(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_RangeInfo(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_RangeInfo(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_RangeInfo

// @f4 0x140cced60  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ReceiverData {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_ReceiverData(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_ReceiverData(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_ReceiverData(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_ReceiverData

// @f4 0x140ccee30  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_RepeaterData {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* owned;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t field_10[0x10];
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_RepeaterData(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_RepeaterData(EntryTable* table)
{
    Entry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        while (remaining != 0) {
            --remaining;
            if (entries->owned) {
                uint32_t key = entries->key;
                BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_RepeaterData(&key, &entries->value);
                entries->owned = 0;
            }
            ++entries;
        }
        void* block = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
    } else {
        table->count = 0;
        table->field_08 = 0;
        table->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_RepeaterData

// @f4 0x140ccef00  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TransmitterData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

struct EntryValue
{
    void* resource;
};

struct Entry
{
    uint32_t key;
    EntryValue value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t allocationCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TransmitterData(const uint32_t* key, EntryValue* value);

void BSTScatterTableBase_dtor_TransmitterData(ScatterTable* table)
{
    Entry* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                const uint32_t key = entry->key;
                BSTScatterTableKernel_NoOpFunctor_TransmitterData(&key, &entry->value);
                entry->next = 0;
            }
        }
        FreeAllocation(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->freeSlotHint = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->freeSlotHint = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_TransmitterData

// @f4 0x140ccefd0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_Handles {
// One chained hash-table slot.
struct HashEntry {
	uint32_t key;               // 00
	uint32_t value[5];          // 04
	HashEntry* next;  // 18
};

// The table: bucket array at 0x20.
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	HashEntry* buckets; // 20
};


extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_Handles(uint32_t* key, uint32_t* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table and frees its bucket array.
void BSTScatterTableBase_dtor_Handles(HashTable* table)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				uint32_t key = entry->key;
				BSTScatterTableKernel_NoOpFunctor_Handles(&key, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		entry = table->buckets;
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
		table->count = 0;
		table->limit = 0;
		table->buckets = 0;
		table->unk0C = 0;
	} else {
		table->count = 0;
		table->limit = 0;
		table->unk0C = 0;
	}
}
}   // namespace ns_BSTScatterTableBase_dtor_Handles

// @f4 0x140ccf240  game/misc/RadioManager.cpp:118
namespace ns_StaticObjectCache_RangeInfo_256_dtor {
// src: PC_PDB_2019 0x140ccf240
// `anonymous namespace'::StaticObjectCache<RangeInfo,256>::~StaticObjectCache()

extern unsigned char MemoryManager_Instance_cbuffer[];  // src: PDB 1.10.155 (the memory manager's block buffer)
extern int MemoryManager_Instance_uiinitFence;              // src: PDB 1.10.155 (uiinitFence)

extern "C" void BSTArray_DestructItems_BSActorPathingMessage(void* items, uint32_t first, uint32_t count);
extern "C" void MemoryManager_Deallocate(void* heap, void* block, bool align);
extern "C" void MemoryManager_UpdateInitState(void* buffer, int* fence);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);

// src: PDB 1.10.155
struct RangeInfo;

// src: PDB 1.10.155: storage of a small array, a heap block or the buffer below
template <unsigned int InlineSize>
struct BSTSmallArrayHeapAllocator
{
    int32_t status;  // 0x00: negative while the items live in the buffer below
    union
    {
        void* data;  // 0x08: heap block, when status is not negative
        char buffer[InlineSize];
    };
};

// src: PDB 1.10.155: BSTArray<RangeInfo, BSTSmallArrayHeapAllocator<24>>
struct RangeInfoArray
{
    BSTSmallArrayHeapAllocator<24> allocator;  // 0x00
    BSTArrayBase base;                         // 0x20: element count
};

// The cached object: its reference count followed by its list of ranges.
struct CachedRangeInfo
{
    volatile long refCount;  // 0x00
    RangeInfoArray ranges;   // 0x08
};

// One slot of the cache's fixed table.
struct ObjectStatus
{
    CachedRangeInfo* object;  // 0x00
    uint8_t reserved[0x38];
};

template <class T, unsigned int N>
struct StaticObjectCache
{
    uint8_t reserved[0x18];
    ObjectStatus status[N];
};

void StaticObjectCache_RangeInfo_256_dtor(StaticObjectCache<RangeInfo, 256>* cache)
{
    int i = 255;
    ObjectStatus* slot = cache->status + 256;
    do
    {
        CachedRangeInfo* object = (--slot)->object;
        if (object != nullptr && _InterlockedDecrement(&object->refCount) == 0)
        {
            RangeInfoArray* ranges = &object->ranges;
            void* items = (ranges->allocator.status & 0x80000000) != 0
                              ? ranges->allocator.buffer
                              : ranges->allocator.data;
            if (items != nullptr)
            {
                BSTArray_DestructItems_BSActorPathingMessage(ranges, 0, ranges->base.size);
                BSTSmallArrayHeapAllocatorCore_Deallocate(ranges);
                ranges->base.size = 0;
            }
            BSTArrayBase_dtor(&ranges->base);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
        }
    } while (--i >= 0);
}
}   // namespace ns_StaticObjectCache_RangeInfo_256_dtor

// @f4 0x140ccf310  game/misc/RadioManager.cpp:118
namespace ns_StaticObjectCache_ReceiverData_64_dtor {
extern "C" void ReceiverData_ClearRangeMap(void* self);
extern "C" void BSTScatterTableBase_dtor_RangeInfo(void* self);

extern "C" void StaticObjectCache_ReceiverData_64_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x1800;
    for (int i = 0x3F; i >= 0; --i) {
        p -= 0x60;
        ReceiverData_ClearRangeMap(p);
        BSTScatterTableBase_dtor_RangeInfo(p + 8);
    }
}
}   // namespace ns_StaticObjectCache_ReceiverData_64_dtor

// @f4 0x140ccf360  game/misc/RadioManager.cpp:118
namespace ns_StaticObjectCache_RepeaterData_16_dtor {
extern "C" void BSTScatterTableBase_dtor_PipboyMapData(void* self);

extern "C" void StaticObjectCache_RepeaterData_16_dtor(void* self)
{
    int32_t count = 0xF;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x308;
    do {
        p -= 0x30;
        BSTScatterTableBase_dtor_PipboyMapData(p);
        --count;
    } while (count >= 0);
}
}   // namespace ns_StaticObjectCache_RepeaterData_16_dtor

// @f4 0x140ccf3a0  game/misc/RadioManager.cpp:118
namespace ns_StaticObjectCache_SceneChannel_32_dtor {

struct SoundPair {
    BSSoundHandle first;
    BSSoundHandle second;
};

struct SceneChannelEntry {
    uint32_t key;
    SoundPair handles;
    uint32_t reserved;
    void* channel;
};

struct SceneChannelTable {
    uint32_t count;
    uint32_t dataLo;
    uint32_t dataHi;
    uint8_t reserved1[0x10];
    uint8_t entryBytes[8];
    uint8_t reserved2[0x1c];
};

bool BSSoundHandle_IsValid(BSSoundHandle* handle);
bool BSSoundHandle_Release(BSSoundHandle* handle, bool b);
void MemoryManager_Deallocate(void* manager, void* p, bool b);
void MemoryManager_UpdateInitState(char* p, unsigned int* fence);
void BSTScatterTableBase_dtor_Handles(SceneChannelTable* table);

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

struct StaticObjectCache {
    uint8_t reserved[0xc];
    SceneChannelTable tables[32];

    ~StaticObjectCache();
};

// src: PC_PDB_2019 0x140ccf3a0
StaticObjectCache::~StaticObjectCache() {
        int i = 31;
        SceneChannelTable* p = tables + 32;
        for (; i >= 0; --i) {
            --p;
            SceneChannelEntry* e = *reinterpret_cast<SceneChannelEntry**>(p->entryBytes);
            if (e) {
                uint32_t n = p->count;
                while (n--) {
                    if (e->channel) {
                        __declspec(align(16)) BSSoundHandle sounds[2];
                        memcpy(sounds, &e->handles, sizeof(sounds));
                        if (BSSoundHandle_IsValid(&sounds[1]))
                            BSSoundHandle_Release(&sounds[1], false);
                        if (BSSoundHandle_IsValid(&sounds[0]))
                            BSSoundHandle_Release(&sounds[0], false);
                        e->channel = 0;
                    }
                    ++e;
                }
                void* storedEntries = *reinterpret_cast<void**>(p->entryBytes);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storedEntries, false);
                *reinterpret_cast<void**>(p->entryBytes) = 0;
            }
            p->count = 0;
            *reinterpret_cast<uint64_t*>(&p->dataLo) = 0;
            BSTScatterTableBase_dtor_Handles(reinterpret_cast<SceneChannelTable*>(reinterpret_cast<uint8_t*>(p) - 4));
        }
}
}   // namespace ns_StaticObjectCache_SceneChannel_32_dtor

// @f4 0x140ccf4b0  game/misc/RadioManager.cpp:118
namespace ns_StaticObjectCache_TransmitterData_64_dtor {
typedef uint8_t SlotStorage40[0x40];
extern void TransmitterData_dtor(SlotStorage40*);

// src: REASONED invokes the per-slot cleanup in reverse order over the fixed-stride storage.
void Destroy64SlotsInReverse(SlotStorage40* slots) {
    SlotStorage40* end = slots + 64;
    for (int remaining = 63; remaining >= 0; --remaining) {
        TransmitterData_dtor(--end);
    }
}
}   // namespace ns_StaticObjectCache_TransmitterData_64_dtor

// @f4 0x140ccf5b0  game/misc/RadioManager.cpp:304
namespace ns_ReceiverData_dtor {
extern "C" {
    void ReceiverData_ClearRangeMap(void* param);
    void BSTScatterTableBase_dtor_RangeInfo(void* param2);
}

void ReceiverData_dtor(void* param) {
    ReceiverData_ClearRangeMap(param);
    BSTScatterTableBase_dtor_RangeInfo((uint8_t*)param + 8);
}
}   // namespace ns_ReceiverData_dtor

// @f4 0x140ccf9b0  bscore/bstset.h:171
namespace ns_BSTSetBase_CopyValues_operator_call_float {
void BSTScatterTableBase_SetAtImpl_float_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(void* apThis, void* apA, void* apB);

int BSTSetBase_CopyValues_operator_call_float(char** apThis, void* aValue)
{
	BSTScatterTableBase_SetAtImpl_float_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(*apThis + 8, aValue, aValue);
	return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_CopyValues_operator_call_float

// @f4 0x140ccf9d0  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_operator_call_float {
struct Field
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Inner
{
    Field* unknown000;
};

struct Outer
{
    Inner* unknown000;
};

void BSTScatterTableBase_SetAtImpl_float_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(uint8_t* field, void* source, void* other);

int BSTSetBase_SetForEachConstShimFunctor_operator_call_float(Outer* object, void* akKey)
{
    Inner* inner = object->unknown000;
    BSTScatterTableBase_SetAtImpl_float_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(&inner->unknown000->unknown008, akKey, akKey);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_operator_call_float

// @f4 0x140ccf9f0  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_11b8970e_operator_call {
void RadioManager_lambda_11b8970e_operator_call(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTSetBase_SetForEachConstShimFunctor_lambda_11b8970e_operator_call(char* self, char* akKey)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(akKey);
    char* value2 = *reinterpret_cast<char**>(self);
    out1 = value1;
    RadioManager_lambda_11b8970e_operator_call(value2, &out1);
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_11b8970e_operator_call

// @f4 0x140ccfa10  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_5013f851_operator_call {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* a, void* b);
extern "C" void RegisterRadioTransmitterImpl(void* self, uint32_t a, void* b, uint32_t c);

struct Cls {
    void* unk00;
};

extern "C" int BSTSetBase_SetForEachConstShimFunctor_lambda_5013f851_operator_call(Cls* self, uint32_t* key)
{
    void* rdi = self->unk00;
    uint32_t eax = *key;
    uint32_t local30 = eax;
    void* local38 = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&local30, &local38);
    void* rbx = local38;
    if (rbx != nullptr) {
        void* r8 = *reinterpret_cast<void**>(rdi);
        RegisterRadioTransmitterImpl(rbx, 0, r8, 0);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_5013f851_operator_call

// @f4 0x140ccfa80  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_16aee748_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1
    };
}

struct BSPointerHandle
{
    unsigned int handle;
};

struct TransmitterData
{
    char pad00[0x3e];
    char isActive;
};

struct ShimContext
{
    unsigned char* found;
    unsigned int* currentKey;
    TransmitterData** data;
};

extern unsigned char TransmitterMap_at_8;

bool BSTScatterTableBase_GetAtImpl_TransmitterData(void* table, unsigned int* key, TransmitterData** data);

// src: PC_PDB_2019 0x140ccfa80
BSContainer::ForEachResult BSTSetBase_SetForEachConstShimFunctor_lambda_16aee748_operator_call(ShimContext* const* pContext, const BSPointerHandle& akKey, const BSPointerHandle&)
{
    BSPointerHandle key = akKey;
    ShimContext* context = *pContext;
    unsigned int* currentKey = context->currentKey;
    BSPointerHandle lookupKey = key;
    *context->found = key.handle != *currentKey &&
        BSTScatterTableBase_GetAtImpl_TransmitterData(&TransmitterMap_at_8, &lookupKey.handle, context->data) &&
        (*context->data)->isActive ? 1 : 0;

    return static_cast<BSContainer::ForEachResult>(*context->found == false);
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_16aee748_operator_call

// @f4 0x140ccfaf0  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_689284be_operator_call {
void RadioManager_lambda_689284be_operator_call(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTSetBase_SetForEachConstShimFunctor_lambda_689284be_operator_call(char* self, char* akKey)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(akKey);
    char* value2 = *reinterpret_cast<char**>(self);
    out1 = value1;
    RadioManager_lambda_689284be_operator_call(value2, &out1);
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_689284be_operator_call

// @f4 0x140ccfb10  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_fccf3dca_operator_call {
// src: PC_PDB_2019 0x140ccfb10 (callee: BGSSaveGameBuffer::ExpandBuffer(unsigned int); the buffer keeps its data
//      pointer at +08, capacity at +10 and write position at +14)

// src: RTTI
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t version);

    void SaveData(const float* data, uint32_t size, uint32_t version)
    {
        if (size == sizeof(float)) {
            float value = *data;
            uint32_t newSize = m_size + size;
            if (newSize > m_capacity) {
                ExpandBuffer(newSize);
            }
            *(float*)(m_data + m_size) = value;
            m_size = newSize;
        } else {
            SaveDataEndian(data, size, sizeof(float), version);
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

    uint8_t* m_data;      // 08
    uint32_t m_capacity;  // 10
    uint32_t m_size;      // 14
};

struct SaveStorage
{
    BGSSaveGameBuffer* buffer;
};

struct SaveContext
{
    SaveStorage* storage;
};

struct SaveWriter
{
    SaveContext* context;
};

uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_fccf3dca_operator_call(SaveWriter* writer, const float* akKey)
{
    float data = *akKey;
    writer->context->storage->buffer->SaveData(&data, sizeof(data), 0);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_fccf3dca_operator_call

// @f4 0x140ccfbd0
namespace ns_BSTEventSink_Workshop_ItemDestroyedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemDestroyedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemDestroyedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemDestroyedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::ItemDestroyedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::ItemDestroyedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::ItemDestroyedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_Workshop_ItemDestroyedEvent_scalar_deleting_dtor

// @f4 0x140ccfc20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SceneChannel_BSTScatterTableDefaultKVStorage {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_SceneChannel_BSTScatterTableDefaultKVStorage(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SceneChannel_BSTScatterTableDefaultKVStorage

// @f4 0x140ccfc70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_float_int {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_float_int(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_float_int

// @f4 0x140ccfcc0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RangeInfo {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_RangeInfo(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_RangeInfo(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RangeInfo

// @f4 0x140ccfd10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ReceiverData {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_ReceiverData(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ReceiverData

// @f4 0x140ccfd60
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_RepeaterData {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_RepeaterData(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_RepeaterData

// @f4 0x140ccfdb0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TransmitterData {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_TransmitterData(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_TransmitterData(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TransmitterData

// @f4 0x140ccfe00
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Handles {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_Handles(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apObject, 0);
    }
    return apObject;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_Handles

// @f4 0x140ccfe50
namespace ns_InitialLoadListener_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace MainStatus {
    struct StageEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UStageEvent@MainStatus@@@@)
template <>
class BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVInitialLoadListener@?A0x1850241f@@; in an anonymous namespace in the original)
class InitialLoadListener : public BSTEventSink<MainStatus::StageEvent> {
public:
    virtual ~InitialLoadListener() {}
};

// src: RTTI (slot 0 of InitialLoadListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InitialLoadListener* object, unsigned int flags)
{
    object->InitialLoadListener::~InitialLoadListener();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_InitialLoadListener_scalar_deleting_dtor

// @f4 0x140ccfea0
namespace ns_LoadGameListener_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESLoadGameEvent;

// src: RTTI (BSTEventSink<TESLoadGameEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* LoadGameListener_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESLoadGameEvent>::LoadGameListener_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_LoadGameListener_scalar_deleting_dtor

// @f4 0x140ccfef0
namespace ns_PlayerCellListener_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSActorCellEvent;

// src: RTTI (BSTEventSink<BGSActorCellEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* PlayerCellListener_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSActorCellEvent>::PlayerCellListener_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_PlayerCellListener_scalar_deleting_dtor

// @f4 0x140ccff40
namespace ns_RangeInfo_scalar_deleting_dtor {
struct RangeInfo;

struct RangeInfo
{
    uint8_t pad0[0x18];
    BSActorPathingMessageQueue* spPathMessageQueue; // +0x18
};



extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSActorPathingMessageQueue_scalar_deleting_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* RangeInfo_scalar_deleting_dtor(RangeInfo* apArg1, int apArg2)
{
    if (apArg1->spPathMessageQueue != 0)
    {
        void* value = apArg1->spPathMessageQueue;
        if (_InterlockedDecrement((long*)&apArg1->spPathMessageQueue->uiRefCount) == 0)
        {
            BSActorPathingMessageQueue_scalar_deleting_dtor(value, 1);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_RangeInfo_scalar_deleting_dtor

// @f4 0x140ccffb0
namespace ns_ReceiverData_scalar_deleting_dtor {
// Deletes an object that holds two small containers, the first at offset 0 and
// the second at 8; the deleting destructor destroys both and returns the block
// to the engine heap when the low flag bit is set.  src: reasoned name
struct Container { void* pad; };

struct ReceiverData
{
    Container first;   // 0x00
    Container second;  // 0x08
};

extern "C" void ReceiverData_ClearRangeMap(Container* container);
extern "C" void BSTScatterTableBase_dtor_RangeInfo(Container* container);
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

extern "C" void* ReceiverData_scalar_deleting_dtor(ReceiverData* self, unsigned int flags)
{
    ReceiverData_ClearRangeMap(&self->first);
    BSTScatterTableBase_dtor_RangeInfo(&self->second);
    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(self, false);
    }
    return self;
}
}   // namespace ns_ReceiverData_scalar_deleting_dtor

// @f4 0x140cd0010
namespace ns_RepeaterData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_PipboyMapData(void*, int);

void* RepeaterData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_PipboyMapData((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_RepeaterData_scalar_deleting_dtor

// @f4 0x140cd0070
namespace ns_SceneChannel_scalar_deleting_dtor {
struct SceneChannel;

struct SceneChannel
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_KillTable_lambda_90003d2a(void*, void*, unsigned char);
void* BSTScatterTableBase_dtor_Handles(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* SceneChannel_scalar_deleting_dtor(SceneChannel* apArg1, int apArg2)
{
    int tmp;
    BSTScatterTableBase_KillTable_lambda_90003d2a(&apArg1->m8, &tmp, 1);
    BSTScatterTableBase_dtor_Handles(&apArg1->m8);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_SceneChannel_scalar_deleting_dtor

// @f4 0x140cd00f0
namespace ns_TransmitterData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void TransmitterData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TransmitterData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    TransmitterData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_TransmitterData_scalar_deleting_dtor

// @f4 0x140cd0150
namespace ns_WorkshopListener_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemDestroyedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemDestroyedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemDestroyedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVWorkshopListener@?A0x1850241f@@; in an anonymous namespace in the original)
class WorkshopListener : public BSTEventSink<Workshop::ItemDestroyedEvent> {
public:
    virtual ~WorkshopListener() {}
};

// src: RTTI (slot 0 of WorkshopListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(WorkshopListener* object, unsigned int flags)
{
    object->WorkshopListener::~WorkshopListener();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_WorkshopListener_scalar_deleting_dtor

// @f4 0x140cd01a0  game/misc/RadioManager.cpp:129
namespace ns_StaticObjectCache_RangeInfo_256_Acquire {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct RangeInfo
{
    RangeInfo()
    {
        LastTransLoc.x = NiPoint3_ZERO;
        LastTransLoc.y = NiPoint3_ZERO_y;
        LastTransLoc.z = NiPoint3_ZERO_z;
        LastRcvrLoc.x = NiPoint3_ZERO;
        LastRcvrLoc.y = NiPoint3_ZERO_y;
        (&LastRcvrLoc.z)[0] = NiPoint3_ZERO_z;
        (&spPathMessageQueue)[0] = 0;
        LastTransParent = 0;
        LastRcvrParent = 0;
        LastRange = 3.402823466e+38f;
        fSignalLevel = 0.0f;
        fNextCheckCountdown = 0.0f;
        BestRange = 3.402823466e+38f;
        BestSignalLevel = 0.0f;
        BestInOuterRadius = false;
        IsSynced = false;
        bInOuterRadius = false;
        CurrentInteriorCanReceive = false;
    }

    NiPoint3 LastTransLoc;
    NiPoint3 LastRcvrLoc;
    void* spPathMessageQueue;
    unsigned int LastTransParent;
    unsigned int LastRcvrParent;
    float LastRange;
    float fSignalLevel;
    float fNextCheckCountdown;
    float BestRange;
    float BestSignalLevel;
    bool BestInOuterRadius;
    bool IsSynced;
    bool bInOuterRadius;
    bool CurrentInteriorCanReceive;
};

class StaticObjectCache
{
public:
    unsigned int FindFirstFree() const;
    RangeInfo* Acquire() const;

    mutable RangeInfo ObjectCache[256];
    mutable unsigned char ObjectStatus[32];
    mutable int iOverflowCount;
};

RangeInfo* StaticObjectCache::Acquire() const
{
    int index = FindFirstFree();
    if (index != -1)
    {
        RangeInfo* p = new (&ObjectCache[(unsigned int)index]) RangeInfo();
        unsigned char bit = index & 7;
        index = (unsigned int)index >> 3;
        ObjectStatus[index] |= (unsigned char)(1 << (7 - bit));
        return p;
    }
    RangeInfo* p = new (MemoryManager::Instance().Allocate(sizeof(RangeInfo), 0, false)) RangeInfo();
    iOverflowCount++;
    return p;
}
}   // namespace ns_StaticObjectCache_RangeInfo_256_Acquire

// @f4 0x140cd0320  game/misc/RadioManager.cpp:129
namespace ns_StaticObjectCache_ReceiverData_64_Acquire {
extern unsigned int BSTScatterTableKernel_deadbeef_Handles;      // scatter table end markers
extern unsigned int BSTScatterTableKernel_deadbeef_uint_SceneChannel;
extern unsigned int BSTScatterTableKernel_deadbeef_5;
extern unsigned int BSTScatterTableKernel_deadbeef_RangeInfo;

template <class Key, class Value> struct ScatterTableEndMarker { static void* Get() { return &BSTScatterTableKernel_deadbeef_uint_SceneChannel; } };


extern const unsigned int BSUntypedPointerHandle_21_5_hNull; // the empty handle value

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Kernel and allocator layouts follow the corresponding scatter table specializations.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<typename Traits::entry_type*>(ScatterTableEndMarker<typename Traits::key_type, typename Traits::mapped_type>::Get())) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

template <class Key, class Value, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {};

namespace
{
    struct SceneChannel;
    struct TransmitterData;
    struct RepeaterData;
    struct ReceiverData;
}
template <> struct ScatterTableEndMarker<unsigned, ReceiverData*> { static void* Get() { return &BSTScatterTableKernel_deadbeef_RangeInfo; } };
template <> struct ScatterTableEndMarker<unsigned, RepeaterData*> { static void* Get() { return &BSTScatterTableKernel_deadbeef_5; } };
template <> struct ScatterTableEndMarker<unsigned, TransmitterData*> { static void* Get() { return &BSTScatterTableKernel_deadbeef_Handles; } };
namespace
{
    struct TransmitterData;

    struct TransmitterData
    {
        TransmitterData() : frequency(0.0f), registrationCount(0), detected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from registration, unregistration and detection.
        BSTHashMap<unsigned, SceneChannel*> channels;
        BSPointerHandle<TESObjectREFR> transmitter;
        BSPointerHandle<TESObjectREFR> source;
        float frequency;
        uint16_t registrationCount;
        bool detected;
    };

    struct SceneChannel
    {
        SceneChannel() : uiChannelID(0xffffffff), fVolume(0.0f), bActive(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from the constructor's defaults.
        BSTHashMap<unsigned, TransmitterData*> transmitters;
        BSPointerHandle<TESObjectREFR> scene;
        unsigned int uiChannelID;
        float fVolume;
        bool bActive;
    };

    struct RepeaterData
    {
        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        BSTHashMap<unsigned, RepeaterData*> repeaters;
    };

    struct ReceiverData
    {
        ReceiverData() : uiChannelID(0xffffffff), usRegistrationCount(0), pChannel(0), pSound(0),
            fVolumeX(1.0f), fVolumeY(1.0f), fVolumeZ(1.0f), bDetected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from the constructor's defaults.
        BSTHashMap<unsigned, ReceiverData*> sources;
        unsigned int uiChannelID;
        uint16_t usRegistrationCount;
        BSPointerHandle<TESObjectREFR> receiver;
        void* pChannel;
        void* pSound;
        float fVolumeX;
        float fVolumeY;
        float fVolumeZ;
        bool bDetected;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* Acquire();
        void SetUsed(const unsigned int& auiIndexRef)
        {
            unsigned int auiIndex = auiIndexRef;
            const uint8_t bit = static_cast<uint8_t>(auiIndex % 8);
            auiIndex /= 8;
            used[auiIndex] |= static_cast<uint8_t>(1 << (7 - bit));
        }

        // Field names inferred from acquisition and free-slot lookup.
        T entries[Count];
        uint8_t used[(Count + 7) / 8]; // one occupancy bit per entry
        unsigned int overflowCount;
    };
}

// StaticObjectCache<ReceiverData, 64>::FindFirstFree
extern "C" unsigned int StaticObjectCache_ReceiverData_64_FindFirstFree(const StaticObjectCache<ReceiverData, 64>*);

// src: PC_PDB_2019 0x140cd0320
template <>
ReceiverData* StaticObjectCache<ReceiverData, 64>::Acquire()
{
    unsigned int index = StaticObjectCache_ReceiverData_64_FindFirstFree(this);
    if (index != ~0u) {
        ReceiverData* result = ::new (&entries[index]) ReceiverData();
        SetUsed(index);
        return result;
    }

    ReceiverData* result = new ReceiverData();
    ++overflowCount;
    return result;
}
}   // namespace ns_StaticObjectCache_ReceiverData_64_Acquire

// @f4 0x140cd0480  game/misc/RadioManager.cpp:129
namespace ns_StaticObjectCache_RepeaterData_16_Acquire {
extern unsigned int BSTScatterTableKernel_deadbeef_Handles;      // scatter table end markers
extern unsigned int BSTScatterTableKernel_deadbeef_uint_SceneChannel;
extern unsigned int BSTScatterTableKernel_deadbeef_5;

template <class Key, class Value> struct ScatterTableEndMarker { static void* Get() { return &BSTScatterTableKernel_deadbeef_uint_SceneChannel; } };


extern const unsigned int BSUntypedPointerHandle_21_5_hNull; // the empty handle value

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Kernel and allocator layouts follow the corresponding scatter table specializations.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<typename Traits::entry_type*>(ScatterTableEndMarker<typename Traits::key_type, typename Traits::mapped_type>::Get())) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

template <class Key, class Value, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {};

namespace
{
    struct SceneChannel;
    struct TransmitterData;
    struct RepeaterData;
}
template <> struct ScatterTableEndMarker<unsigned, RepeaterData*> { static void* Get() { return &BSTScatterTableKernel_deadbeef_5; } };
template <> struct ScatterTableEndMarker<unsigned, TransmitterData*> { static void* Get() { return &BSTScatterTableKernel_deadbeef_Handles; } };
namespace
{
    struct TransmitterData;

    struct TransmitterData
    {
        TransmitterData() : frequency(0.0f), registrationCount(0), detected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from registration, unregistration and detection.
        BSTHashMap<unsigned, SceneChannel*> channels;
        BSPointerHandle<TESObjectREFR> transmitter;
        BSPointerHandle<TESObjectREFR> source;
        float frequency;
        uint16_t registrationCount;
        bool detected;
    };

    struct SceneChannel
    {
        SceneChannel() : uiChannelID(0xffffffff), fVolume(0.0f), bActive(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from the constructor's defaults.
        BSTHashMap<unsigned, TransmitterData*> transmitters;
        BSPointerHandle<TESObjectREFR> scene;
        unsigned int uiChannelID;
        float fVolume;
        bool bActive;
    };

    struct RepeaterData
    {
        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        BSTHashMap<unsigned, RepeaterData*> repeaters;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* Acquire();
        void SetUsed(const unsigned int& auiIndexRef)
        {
            unsigned int auiIndex = auiIndexRef;
            const uint8_t bit = static_cast<uint8_t>(auiIndex % 8);
            auiIndex /= 8;
            used[auiIndex] |= static_cast<uint8_t>(1 << (7 - bit));
        }

        // Field names inferred from acquisition and free-slot lookup.
        T entries[Count];
        uint8_t used[(Count + 7) / 8]; // one occupancy bit per entry
        unsigned int overflowCount;
    };
}

// StaticObjectCache<RepeaterData, 16>::FindFirstFree
extern "C" unsigned int StaticObjectCache_RepeaterData_16_FindFirstFree(const StaticObjectCache<RepeaterData, 16>*);

// src: PC_PDB_2019 0x140cd0480
template <>
RepeaterData* StaticObjectCache<RepeaterData, 16>::Acquire()
{
    unsigned int index = StaticObjectCache_RepeaterData_16_FindFirstFree(this);
    if (index != ~0u) {
        RepeaterData* result = ::new (&entries[index]) RepeaterData();
        SetUsed(index);
        return result;
    }

    RepeaterData* result = new RepeaterData();
    ++overflowCount;
    return result;
}
}   // namespace ns_StaticObjectCache_RepeaterData_16_Acquire

// @f4 0x140cd0560  game/misc/RadioManager.cpp:129
namespace ns_StaticObjectCache_SceneChannel_32_Acquire {
extern unsigned int BSTScatterTableKernel_deadbeef_Handles;      // scatter table end markers
extern unsigned int BSTScatterTableKernel_deadbeef_uint_SceneChannel;

template <class Key, class Value> struct ScatterTableEndMarker { static void* Get() { return &BSTScatterTableKernel_deadbeef_uint_SceneChannel; } };


extern const unsigned int BSUntypedPointerHandle_21_5_hNull; // the empty handle value

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Key key_type;
    typedef Value mapped_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Kernel and allocator layouts follow the corresponding scatter table specializations.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<typename Traits::entry_type*>(ScatterTableEndMarker<typename Traits::key_type, typename Traits::mapped_type>::Get())) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

template <class Key, class Value, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {};

namespace
{
    struct SceneChannel;
    struct TransmitterData;
}
template <> struct ScatterTableEndMarker<unsigned, TransmitterData*> { static void* Get() { return &BSTScatterTableKernel_deadbeef_Handles; } };
namespace
{
    struct TransmitterData;

    struct TransmitterData
    {
        TransmitterData() : frequency(0.0f), registrationCount(0), detected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from registration, unregistration and detection.
        BSTHashMap<unsigned, SceneChannel*> channels;
        BSPointerHandle<TESObjectREFR> transmitter;
        BSPointerHandle<TESObjectREFR> source;
        float frequency;
        uint16_t registrationCount;
        bool detected;
    };

    struct SceneChannel
    {
        SceneChannel() : uiChannelID(0xffffffff), fVolume(0.0f), bActive(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from the constructor's defaults.
        BSTHashMap<unsigned, TransmitterData*> transmitters;
        BSPointerHandle<TESObjectREFR> scene;
        unsigned int uiChannelID;
        float fVolume;
        bool bActive;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* Acquire();
        void SetUsed(const unsigned int& auiIndexRef)
        {
            unsigned int auiIndex = auiIndexRef;
            const uint8_t bit = static_cast<uint8_t>(auiIndex % 8);
            auiIndex /= 8;
            used[auiIndex] |= static_cast<uint8_t>(1 << (7 - bit));
        }

        // Field names inferred from acquisition and free-slot lookup.
        T entries[Count];
        uint8_t used[(Count + 7) / 8]; // one occupancy bit per entry
        unsigned int overflowCount;
    };
}

// StaticObjectCache<SceneChannel, 32>::FindFirstFree
extern "C" unsigned int StaticObjectCache_SceneChannel_32_FindFirstFree(const StaticObjectCache<SceneChannel, 32>*);

// src: PC_PDB_2019 0x140cd0560
template <>
SceneChannel* StaticObjectCache<SceneChannel, 32>::Acquire()
{
    unsigned int index = StaticObjectCache_SceneChannel_32_FindFirstFree(this);
    if (index != ~0u) {
        SceneChannel* result = ::new (&entries[index]) SceneChannel();
        SetUsed(index);
        return result;
    }

    SceneChannel* result = new SceneChannel();
    ++overflowCount;
    return result;
}
}   // namespace ns_StaticObjectCache_SceneChannel_32_Acquire

// @f4 0x140cd0670  game/misc/RadioManager.cpp:129
namespace ns_StaticObjectCache_TransmitterData_64_Acquire {
extern unsigned int BSTScatterTableKernel_deadbeef_uint_SceneChannel;      // deadbeef: scatter table end marker


extern const unsigned int BSUntypedPointerHandle_21_5_hNull; // the empty handle value

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

// Kernel and allocator layouts follow the corresponding scatter table specializations.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<typename Traits::entry_type*>(&BSTScatterTableKernel_deadbeef_uint_SceneChannel)) {}

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    BSTScatterTableBase() : pTable(0) {}

    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable : BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

template <class Key, class Value, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > > {};

namespace
{
    struct SceneChannel;

    struct TransmitterData
    {
        TransmitterData() : frequency(0.0f), registrationCount(0), detected(false) {}

        static void* operator new(size_t size)
        {
            return MemoryManager::Instance().Allocate(size, 0, false);
        }

        // Member names inferred from registration, unregistration and detection.
        BSTHashMap<unsigned, SceneChannel*> channels;
        BSPointerHandle<TESObjectREFR> transmitter;
        BSPointerHandle<TESObjectREFR> source;
        float frequency;
        uint16_t registrationCount;
        bool detected;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* Acquire();
        void SetUsed(const unsigned int& auiIndexRef)
        {
            unsigned int auiIndex = auiIndexRef;
            const uint8_t bit = static_cast<uint8_t>(auiIndex % 8);
            auiIndex /= 8;
            used[auiIndex] |= static_cast<uint8_t>(1 << (7 - bit));
        }

        // Field names inferred from acquisition and free-slot lookup.
        T entries[Count];
        uint8_t used[(Count + 7) / 8]; // one occupancy bit per entry
        unsigned int overflowCount;
    };
}

// StaticObjectCache<TransmitterData, 64>::FindFirstFree
extern "C" unsigned int StaticObjectCache_TransmitterData_64_FindFirstFree(const StaticObjectCache<TransmitterData, 64>*);

// src: PC_PDB_2019 0x140cd0670
template <>
TransmitterData* StaticObjectCache<TransmitterData, 64>::Acquire()
{
    unsigned int index = StaticObjectCache_TransmitterData_64_FindFirstFree(this);
    if (index != ~0u) {
        TransmitterData* result = ::new (&entries[index]) TransmitterData();
        SetUsed(index);
        return result;
    }

    TransmitterData* result = new TransmitterData();
    ++overflowCount;
    return result;
}
}   // namespace ns_StaticObjectCache_TransmitterData_64_Acquire

// @f4 0x140cd0790  bscore/BSTArray.inl:584
namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_RangeInfo_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_Add

// @f4 0x140cd07f0  bscore/BSTArray.inl:584
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_ReceiverData_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}

// @f4 0x140cd0850  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PipboyFrequencyDetectionEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_PipboyFrequencyDetectionEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PipboyFrequencyDetectionEvent

// @f4 0x140cd08b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PipboyRadioTuningEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_PipboyRadioTuningEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PipboyRadioTuningEvent

// @f4 0x140cd0910  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PipboyTransmitterDetectionEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_PipboyTransmitterDetectionEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PipboyTransmitterDetectionEvent

// @f4 0x140cd0990  bscore/BSTArray.inl:731
namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_AddUninitialized {
struct Anonymous_namespace_RangeInfo;  // `anonymous_namespace'::RangeInfo
class ScrapHeap;

// BSTArray<`anonymous_namespace'::RangeInfo*, BSScrapArrayAllocator>
struct Anonymous_namespace_RangeInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_RangeInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_RangeInfo*));
}
}   // namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140cd09d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_AddUninitialized {
struct Anonymous_namespace_ReceiverData;  // `anonymous_namespace'::ReceiverData
class ScrapHeap;

// BSTArray<`anonymous_namespace'::ReceiverData*, BSScrapArrayAllocator>
struct Anonymous_namespace_ReceiverDataPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ReceiverDataPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Anonymous_namespace_ReceiverData*));
}
}   // namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140cd0a10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PipboyFrequencyDetectionEvent {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_PipboyFrequencyDetectionEvent

// @f4 0x140cd0a50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PipboyRadioTuningEvent {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRadioManager_PipboyRadioTuningEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_PipboyRadioTuningEvent

// @f4 0x140cd0a90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PipboyTransmitterDetectionEvent {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_PipboyTransmitterDetectionEvent

// @f4 0x140cd0ad0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_SceneChannel_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_SceneChannel_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_SceneChannel_BSTScatterTableDefaultKVStorage

// @f4 0x140cd0b20  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_float_int {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_float_int(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_float_int

// @f4 0x140cd0b70  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_float_BSTSetKeyValuePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_float_BSTSetKeyValuePolicy(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_float_BSTSetKeyValuePolicy

// @f4 0x140cd0bc0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_RangeInfo {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_RangeInfo(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_RangeInfo

// @f4 0x140cd0c10  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ReceiverData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_ReceiverData(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ReceiverData

// @f4 0x140cd0c60  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_RepeaterData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_RepeaterData(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_RepeaterData

// @f4 0x140cd0cb0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TransmitterData {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TransmitterData(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TransmitterData

// @f4 0x140cd0d00  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_Handles(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}

// @f4 0x140cd0f50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_RangeInfo_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_RangeInfo_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_Clear

// @f4 0x140cd0f80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_ReceiverData_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_ReceiverData_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_Clear

// @f4 0x140cd0fb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PipboyFrequencyDetectionEvent {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PipboyFrequencyDetectionEvent

// @f4 0x140cd0fe0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PipboyRadioTuningEvent {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PipboyRadioTuningEvent

// @f4 0x140cd1010  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PipboyTransmitterDetectionEvent {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PipboyTransmitterDetectionEvent

// @f4 0x140cd11a0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_SceneChannel {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_SceneChannel(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_SceneChannel

// @f4 0x140cd11e0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_float_int {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_float_int(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_float_int

// @f4 0x140cd1220  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_RangeInfo {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_RangeInfo(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_RangeInfo

// @f4 0x140cd1260  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ReceiverData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ReceiverData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ReceiverData

// @f4 0x140cd12a0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_RepeaterData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_RepeaterData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_RepeaterData

// @f4 0x140cd12e0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TransmitterData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TransmitterData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TransmitterData

// @f4 0x140cd1320  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_Handles {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_Handles(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_Handles

// @f4 0x140cd1570  game/misc/RadioManager.cpp:74
namespace ns_StaticObjectCache_RangeInfo_256_FindFirstFree {
int StaticObjectCache_RangeInfo_256_FindFirstFree(uint8_t* object)
{
    int index = -1;
    uint64_t offset = 0;
    uint32_t bit = 0;
    while (bit < 0x100)
    {
        uint8_t value = object[0x4000 + offset];
        if (value != 0xff)
        {
            int count = 0;
            if ((value & 0xf0) == 0xf0)
            {
                count = 4;
                value <<= 4;
            }
            if ((value & 0xc0) == 0xc0)
            {
                count += 2;
                value <<= 2;
            }
            if ((int8_t)value < 0)
                ++count;
            index = count + bit;
        }
        bit += 8;
        ++offset;
        if (index == -1)
            continue;
        break;
    }
    return index;
}
}   // namespace ns_StaticObjectCache_RangeInfo_256_FindFirstFree

// @f4 0x140cd15e0  game/misc/RadioManager.cpp:74
namespace ns_StaticObjectCache_ReceiverData_64_FindFirstFree {
struct SlotBitmap
{
    uint8_t unk0000[0x1800];
    uint8_t usedBits[8];  // 1800, most significant bit first

    int StaticObjectCache_ReceiverData_64_FindFirstFree() const;
};

// Returns the index of the first clear bit in the 64-bit usage map, or -1 when all are set.
int SlotBitmap::StaticObjectCache_ReceiverData_64_FindFirstFree() const
{
    int result = -1;
    size_t index = 0;
    for (uint32_t bit = 0; result == -1 && bit < 64; bit += 8, ++index)
    {
        uint8_t bits = usedBits[index];
        if (bits != 0xFF)
        {
            int count = 0;
            if ((bits & 0xF0) == 0xF0)
            {
                count = 4;
                bits <<= 4;
            }
            if ((bits & 0xC0) == 0xC0)
            {
                count += 2;
                bits <<= 2;
            }
            if (bits & 0x80)
                ++count;
            result = count + bit;
        }
    }
    return result;
}
}   // namespace ns_StaticObjectCache_ReceiverData_64_FindFirstFree

// @f4 0x140cd1650  game/misc/RadioManager.cpp:74
namespace ns_StaticObjectCache_RepeaterData_16_FindFirstFree {
struct BitMapObj {
    uint8_t unk00[0x300];
    uint8_t bits[2];
};

// src: reasoned from disassembly
int StaticObjectCache_RepeaterData_16_FindFirstFree(BitMapObj* obj) {
    int res = -1;
    uint64_t i = 0;
    uint32_t base = 0;
    do {
        if (base >= 16) {
            break;
        }
        uint8_t b = obj->bits[i];
        if (b != 0xff) {
            int pos = 0;
            if ((b & 0xf0) == 0xf0) {
                pos = 4;
                b <<= 4;
            }
            if ((b & 0xc0) == 0xc0) {
                pos += 2;
                b <<= 2;
            }
            if ((int8_t)b < 0) {
                pos += 1;
            }
            res = pos + base;
        }
        base += 8;
        ++i;
    } while (res == -1);
    return res;
}
}   // namespace ns_StaticObjectCache_RepeaterData_16_FindFirstFree

// @f4 0x140cd16c0  game/misc/RadioManager.cpp:74
namespace ns_StaticObjectCache_SceneChannel_32_FindFirstFree {
struct BitMapObj {
    uint8_t unk00[0x800];
    uint8_t bits[4];
};

// src: reasoned from disassembly
int StaticObjectCache_SceneChannel_32_FindFirstFree(BitMapObj* obj) {
    int res = -1;
    uint64_t i = 0;
    uint32_t base = 0;
    do {
        if (base >= 32) {
            break;
        }
        uint8_t b = obj->bits[i];
        if (b != 0xff) {
            int pos = 0;
            if ((b & 0xf0) == 0xf0) {
                pos = 4;
                b <<= 4;
            }
            if ((b & 0xc0) == 0xc0) {
                pos += 2;
                b <<= 2;
            }
            if ((int8_t)b < 0) {
                pos += 1;
            }
            res = pos + base;
        }
        base += 8;
        ++i;
    } while (res == -1);
    return res;
}
}   // namespace ns_StaticObjectCache_SceneChannel_32_FindFirstFree

// @f4 0x140cd1730  game/misc/RadioManager.cpp:74
namespace ns_StaticObjectCache_TransmitterData_64_FindFirstFree {
struct BitMapObj {
    uint8_t unk00[0x1000];
    uint8_t bits[8];
};

// src: reasoned from disassembly
int StaticObjectCache_TransmitterData_64_FindFirstFree(BitMapObj* obj) {
    int res = -1;
    uint64_t i = 0;
    uint32_t base = 0;
    do {
        if (base >= 64) {
            break;
        }
        uint8_t b = obj->bits[i];
        if (b != 0xff) {
            int pos = 0;
            if ((b & 0xf0) == 0xf0) {
                pos = 4;
                b <<= 4;
            }
            if ((b & 0xc0) == 0xc0) {
                pos += 2;
                b <<= 2;
            }
            if ((int8_t)b < 0) {
                pos += 1;
            }
            res = pos + base;
        }
        base += 8;
        ++i;
    } while (res == -1);
    return res;
}
}   // namespace ns_StaticObjectCache_TransmitterData_64_FindFirstFree

// @f4 0x140cd17a0  game/misc/RadioManager.cpp:269
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields30And20(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 48) = 0;
    *reinterpret_cast<uint32_t*>(fields + 32) = 0;
}

// @f4 0x140cd17b0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_uint_SceneChannel {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_uint_SceneChannel(void*);

void BSTHashMapBase_GetAt_uint_SceneChannel(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_uint_SceneChannel(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_uint_SceneChannel

// @f4 0x140cd17c0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_float_int {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_float_int(void*);

void BSTHashMapBase_GetAt_float_int(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_float_int(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_float_int

// @f4 0x140cd17d0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_RangeInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_RangeInfo(void*);

void BSTHashMapBase_GetAt_RangeInfo(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_RangeInfo(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_RangeInfo

// @f4 0x140cd17e0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_ReceiverData {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_ReceiverData(void*);

void BSTHashMapBase_GetAt_ReceiverData(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_ReceiverData(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_ReceiverData

// @f4 0x140cd17f0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_RepeaterData {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BSPointerHandle_RepeaterData(void*);

void BSTHashMapBase_GetAt_RepeaterData(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BSPointerHandle_RepeaterData(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_RepeaterData

// @f4 0x140cd1800  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_TransmitterData {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_TransmitterData(void*);

void BSTHashMapBase_GetAt_TransmitterData(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_TransmitterData(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_TransmitterData

// @f4 0x140cd1810  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_Handles {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_Handles(void*);

void BSTHashMapBase_GetAt_Handles(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_Handles(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_Handles

// @f4 0x140cd1820  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_6 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_RadioManager_6(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_RadioManager_6(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_6

// @f4 0x140cd18d0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_7 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_RadioManager_7(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_RadioManager_7(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_7

// @f4 0x140cd1930  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_8 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_RadioManager_8(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_RadioManager_8(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_8

// @f4 0x140cd1990  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_9 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_RadioManager_9(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_RadioManager_9(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_9

// @f4 0x140cd19f0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_10 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_RadioManager_10(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_RadioManager_10(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_10

// @f4 0x140cd1aa0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_uint_SceneChannel {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_uint_SceneChannel(const HashMap* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_SceneChannel

// @f4 0x140cd1bc0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_RangeInfo {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t m_next;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_RangeInfo(HashTable* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *aKey)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *aValue = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_RangeInfo

// @f4 0x140cd1c50  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ReceiverData {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_ReceiverData(const HashMap* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ReceiverData

// @f4 0x140cd1ce0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSPointerHandle_RepeaterData {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BSPointerHandle_RepeaterData(const HashMap* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSPointerHandle_RepeaterData

// @f4 0x140cd1d70  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_TransmitterData {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_TransmitterData(const HashMap* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TransmitterData

// @f4 0x140cd1e00  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_Handles {
struct Handles
{
    uint32_t v[4];
};

struct HashEntry
{
    uint32_t key;                     // 0x00
    Handles value;            // 0x04
    char pad14[4];
    HashEntry* next;        // 0x18: null when the slot is empty
};

struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    HashEntry* sentinel;    // 0x10
    char pad18[0x8];
    HashEntry* entries;     // 0x20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry* Find(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool BSTScatterTableBase_GetAtImpl_Handles(HashTable* table, const uint32_t* aKey, Handles* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* entry = Find(table, table->entries, hash, aKey);
    bool found = entry ? true : false;
    if (found)
        *aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_Handles

// @f4 0x140cd1ea0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_SceneChannel {
// BSTScatterTableEntry<uint, `anonymous_namespace'::SceneChannel*>: one slot of the hash table.
struct UintAnonymous_namespace_SceneChannelEntry {
    uint32_t key;
    void* value;
    UintAnonymous_namespace_SceneChannelEntry* next;
};

// BSTScatterTableKernel for keys uint and values `anonymous_namespace'::SceneChannel*: the counts of a hash table.
struct UintAnonymous_namespace_SceneChannelEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintAnonymous_namespace_SceneChannelEntry* GetNewEntry(UintAnonymous_namespace_SceneChannelEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintAnonymous_namespace_SceneChannelEntry* UintAnonymous_namespace_SceneChannelEntryKernel::GetNewEntry(UintAnonymous_namespace_SceneChannelEntry* apTable)
{
    UintAnonymous_namespace_SceneChannelEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_SceneChannel

// @f4 0x140cd1f00  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_float_int {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_float_int(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_float_int

// @f4 0x140cd1f50  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_float_BSTSetKeyValuePolicy {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_float_BSTSetKeyValuePolicy(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_float_BSTSetKeyValuePolicy

// @f4 0x140cd1fa0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_RangeInfo {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, `anonymous_namespace'::RangeInfo*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values `anonymous_namespace'::RangeInfo*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* apTable)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RangeInfoEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_RangeInfo

// @f4 0x140cd2000  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ReceiverData {
// An entry of the fixed-size table.  The pointer at +0x10 is null while the
// entry is unused.  src: reasoned name from the 0x18-byte stride and the test.
struct TableSlot {
    uint64_t data[2];
    void*    owner;
};

// The table descriptor: capacity is a power of two, freeCount counts the
// unused entries, and nextSlot is where the previous probe stopped.
// src: reasoned name from the field accesses in the probing loop.
struct TableFreeList {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextSlot;
};

// Take the first free table entry by walking backwards with a mask, or return
// null when the table is empty.  src: reasoned name from the probing loop.
TableSlot* TakeFreeTableSlot(TableFreeList* list, TableSlot* apTable)
{
    TableSlot* result = nullptr;
    if (list->freeCount != 0) {
        const uint32_t mask = list->capacity - 1;
        uint64_t index = list->nextSlot;
        for (;;) {
            uint32_t slot = uint32_t(index - 1) & mask;
            index = slot;
            list->nextSlot = uint32_t(index);
            TableSlot* candidate = &apTable[slot];
            if (candidate->owner == nullptr)
                result = candidate;
            if (result != nullptr)
                break;
        }
        list->freeCount = list->freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ReceiverData

// @f4 0x140cd2060  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSPointerHandle_RepeaterData {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, `anonymous_namespace'::RepeaterData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values `anonymous_namespace'::RepeaterData*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* apTable)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSPointerHandle_RepeaterData

// @f4 0x140cd20c0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TransmitterData {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, `anonymous_namespace'::TransmitterData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values `anonymous_namespace'::TransmitterData*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* apTable)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TransmitterData

// @f4 0x140cd2120  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_Handles {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry_Handles(Table* t, Entry* apTable) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &apTable[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_Handles

// @f4 0x140cd2170  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_uint_SceneChannel {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_uint_SceneChannel(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_uint_SceneChannel

// @f4 0x140cd2190  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_RangeInfo {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_RangeInfo(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_RangeInfo

// @f4 0x140cd21b0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_ReceiverData {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_ReceiverData(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_ReceiverData

// @f4 0x140cd21d0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_TransmitterData {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_TransmitterData(Node* apStart, Node* apEnd)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (Node*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_TransmitterData

// @f4 0x140cd21f0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_Handles {
// BSTScatterTableKernel_GetOccupied_Handles: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_Handles(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_Handles

// @f4 0x140cd2240  bscore/bsthashmap.h:394
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTHashMapBase_GetValue_SceneChannel(char* self, char* aWhere, char* aValue)
{
    char* value1 = *reinterpret_cast<char**>(aWhere);
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
        *reinterpret_cast<uint32_t*>(aValue) = value2;
        uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x8));
        *reinterpret_cast<uint32_t*>((aValue + 0x4)) = value3;
        uint32_t value4 = *reinterpret_cast<uint32_t*>((value1 + 0xC));
        *reinterpret_cast<uint32_t*>((aValue + 0x8)) = value4;
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value1 + 0x10));
        *reinterpret_cast<uint32_t*>((aValue + 0xC)) = value5;
    }
}

// @f4 0x140cd2270  bscore/BSTScatterTable.h:1369
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableBase_GetValueImpl_SceneChannel(char* self, char* aWhere, char* aValue)
{
    char* value1 = *reinterpret_cast<char**>(aWhere);
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
        *reinterpret_cast<uint32_t*>(aValue) = value2;
        uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x8));
        *reinterpret_cast<uint32_t*>((aValue + 0x4)) = value3;
        uint32_t value4 = *reinterpret_cast<uint32_t*>((value1 + 0xC));
        *reinterpret_cast<uint32_t*>((aValue + 0x8)) = value4;
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value1 + 0x10));
        *reinterpret_cast<uint32_t*>((aValue + 0xC)) = value5;
    }
}

// @f4 0x140cd22a0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_float_Hash {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_float_Hash(void* apThis, int* aKey)
{
	int iResult;
	BSCRC32_GenerateCRC_2(&iResult, *aKey, 0);
	return iResult;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_float_Hash

// @f4 0x140cd2520  bscore/BSTArray.inl:1486
namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_RangeInfo_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_RangeInfo_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_RangeInfo_BSScrapArrayAllocator_InitialReserve

// @f4 0x140cd2560  bscore/BSTArray.inl:1486
namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_ReceiverData_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_ReceiverData_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_ReceiverData_BSScrapArrayAllocator_InitialReserve

// @f4 0x140cd26a0  game/misc/RadioManager.cpp:386
namespace ns_IsPlayingOrPaused {
bool BSSoundHandle_IsPlaying(void* value);
bool BSSoundHandle_IsPaused(void* value);

// src: reasoned; true when either test (BSSoundHandle_IsPlaying, then BSSoundHandle_IsPaused) holds. Name unknown.
bool IsPlayingOrPaused(void* arHandle)
{
    return BSSoundHandle_IsPlaying(arHandle) || BSSoundHandle_IsPaused(arHandle);
}
}   // namespace ns_IsPlayingOrPaused

// @f4 0x140cd2730  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PipboyFrequencyDetectionEvent {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent*));
}
}   // namespace ns_BSTArray_MoveItems_PipboyFrequencyDetectionEvent

// @f4 0x140cd2760  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PipboyRadioTuningEvent {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkRadioManager_PipboyRadioTuningEvent*));
}
}   // namespace ns_BSTArray_MoveItems_PipboyRadioTuningEvent

// @f4 0x140cd2790  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PipboyTransmitterDetectionEvent {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent*));
}
}   // namespace ns_BSTArray_MoveItems_PipboyTransmitterDetectionEvent

// @f4 0x140cd27c0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_SceneChannel {
void BSTScatterTableKernel_NoOpFunctor_uint_SceneChannel(void* self)
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_SceneChannel

// @f4 0x140cd27d0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_float_int {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_float_int()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_float_int

// @f4 0x140cd27e0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_RangeInfo {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_RangeInfo()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_RangeInfo

// @f4 0x140cd27f0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ReceiverData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ReceiverData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ReceiverData

// @f4 0x140cd2800  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_RepeaterData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_RepeaterData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_RepeaterData

// @f4 0x140cd2810  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TransmitterData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TransmitterData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TransmitterData

// @f4 0x140cd2820  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_Handles {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Handles()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_Handles

// @f4 0x140cd2830  bscore/bstevent.h:207
namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_Notify

// @f4 0x140cd2b30  bscore/bstevent.h:207
namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_RadioManager_PipboyRadioTuningEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_RadioManager_PipboyRadioTuningEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_Notify

// @f4 0x140cd2e30  bscore/bstevent.h:207
namespace ns_BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_Notify

// @f4 0x140cd31a0  game/misc/RadioManager.cpp:666
namespace ns_LoadGameListener_ProcessEvent {
enum BSEventNotifyControl : int
{
    BSEventNotifyControl_Continue = 0
};


// The cell a reference is in; this accessor is inlined at its call.
inline TESObjectCELL* GetParentCell(const TESObjectREFR* a_ref)
{
    return a_ref->pParentCell;
}

// The player.
class PlayerCharacter : public Actor
{
};

template <class T, template <class> class P> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <> class BSTSmartPointer<PlayerCharacter, BSTSmartPointerIntrusiveRefCount>
{
public:
    operator bool() const { return pPtr != nullptr; }
    PlayerCharacter* GetPtr() const { return pPtr; }

    PlayerCharacter* pPtr;          // 0x00
};

extern BSTSmartPointer<PlayerCharacter, BSTSmartPointerIntrusiveRefCount> pPlayer_2;   // the player

extern BSReadWriteLock RadioStateLock;      // RadioStateLock

// The radio transmitters, keyed by their reference.
struct TransmitterTable
{
};

extern TransmitterTable TransmitterMap_at_8;

// One transmitter of the player's new cell.
struct LoadGameFunctor
{
    void operator()() const;
};

// src: PC_PDB_2019 0x141b109b0
void BSReadWriteLock_LockForWrite(BSReadWriteLock* a_lock);            // BSReadWriteLock::LockForWrite

// src: PC_PDB_2019 0x141b10c00
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* a_lock);            // BSReadWriteLock::UnlockWrite

// src: PC_PDB_2019 0x140cc57a0
void UpdateInteriorReception(TESObjectCELL* a_cell);              // UpdateInteriorReception

// src: PC_PDB_2019 0x140cca880
void BSTScatterTableBase_ForEachImpl_lambda_a048067f(const TransmitterTable& a_table, const LoadGameFunctor& a_functor);   // ForEachImpl

// A sink that reacts to a loaded game.
class LoadGameListener : public BSTEventSink<TESLoadGameEvent>
{
public:
    // src: PC_PDB_2019 0x140cd31a0
    virtual BSEventNotifyControl ProcessEvent(const TESLoadGameEvent& a_event, BSTEventSource<TESLoadGameEvent>* a_source);
};

// src: PC_PDB_2019 0x140cd31a0
BSEventNotifyControl LoadGameListener::ProcessEvent(const TESLoadGameEvent& a_event, BSTEventSource<TESLoadGameEvent>* a_source)
{
    BSReadWriteLock_LockForWrite(&RadioStateLock);
    TESObjectCELL* cell = pPlayer_2 ? GetParentCell(pPlayer_2.GetPtr()) : nullptr;
    if (cell)
    {
        UpdateInteriorReception(cell);
    }
    LoadGameFunctor functor;
    BSTScatterTableBase_ForEachImpl_lambda_a048067f(TransmitterMap_at_8, functor);
    BSReadWriteLock_UnlockWrite(&RadioStateLock);
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_LoadGameListener_ProcessEvent

// @f4 0x140cd3200  game/misc/RadioManager.cpp:645
namespace ns_PlayerCellListener_ProcessEvent {
// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

// src: PC_PDB_2019 (TESForm; only the form type is used here)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID) throw();

    uint8_t GetFormType() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x1a); }
};


// src: PC_PDB_2019 (BGSActorCellEvent)
struct BGSActorCellEvent
{
    enum CELL_EVENT_TYPE
    {
        kEnter = 0,
        kLeave = 1
    };

    unsigned int uiActorID;    // 00 (BGSActorEvent)
    unsigned int uiCellID;     // 04
    CELL_EVENT_TYPE eType;     // 08
};


namespace
{
    // The cell form type.
    const uint8_t kFormType_CELL = 0x3f;

    // Recomputes the radio reception for an interior cell.  src: PC_PDB_2019
    void UpdateInteriorReception(TESObjectCELL* apCell) throw();

    // src: PC_PDB_2019 (`anonymous namespace'::PlayerCellListener in RadioManager.cpp)
    class PlayerCellListener : public BSTEventSink<BGSActorCellEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const BGSActorCellEvent& akEvent, BSTEventSource<BGSActorCellEvent>* apSource);
    };

    // src: PC_PDB_2019 0x140cd3200
    BSEventNotifyControl PlayerCellListener::ProcessEvent(const BGSActorCellEvent& akEvent, BSTEventSource<BGSActorCellEvent>*)
    {
        MemoryContextScope scope(0x2f);
        if (akEvent.eType == BGSActorCellEvent::kEnter)
        {
            TESForm* pForm = TESForm::GetFormByNumericID(akEvent.uiCellID);
            if (pForm && pForm->GetFormType() == kFormType_CELL)
                UpdateInteriorReception(reinterpret_cast<TESObjectCELL*>(pForm));
        }
        return BSEventNotifyControl_Continue;
    }
}
}   // namespace ns_PlayerCellListener_ProcessEvent

// @f4 0x140cd3260  game/misc/RadioManager.cpp:707
namespace ns_WorkshopListener_ProcessEvent {
void TESObjectREFR_MakeTransmitterRepeater(char*, uint32_t, float, float, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t WorkshopListener_ProcessEvent(char* self, char* arEvt)
{
    char* value1 = *reinterpret_cast<char**>((arEvt + 0x8));
    TESObjectREFR_MakeTransmitterRepeater(value1, 0, 0.0f, 0.0f, 0x0);
    return Continue;
}
}   // namespace ns_WorkshopListener_ProcessEvent

// @f4 0x140cd32a0  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_TransmitterData {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey_TransmitterData(HashTable* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned int* aKey)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_TransmitterData

// @f4 0x140cd3300  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_TransmitterData {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl_TransmitterData(HashTable* table, const unsigned int* aKey)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_TransmitterData

// @f4 0x140cd3620  bscore/bstevent.h:131
namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_RegisterSink

// @f4 0x140cd37d0  bscore/bstevent.h:131
namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RadioManager_PipboyRadioTuningEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyRadioTuningEvent_RegisterSink

// @f4 0x140cd3980  bscore/bstevent.h:131
namespace ns_BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_RegisterSink

// @f4 0x140cd3b30  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint_SceneChannel {
class HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void* MemoryManager_Allocate(HeapManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);


struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterEntry* sentinel;
    void* allocatorPad;
    ScatterEntry* entries;

    bool BSTScatterTableKernel_SetAt_SceneChannel_BSTScatterTableHeapAllocator(ScatterEntry* table, uint32_t hash, ScatterEntry* entry);
    void BSTScatterTableBase_Rehash_uint_SceneChannel();
};

// Doubles the table (eight slots when empty) and re-inserts every used entry.
void ScatterTable::BSTScatterTableBase_Rehash_uint_SceneChannel()
{
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));

    capacity = newCapacity;
    free = newCapacity;
    entries = newEntries;
    good = newCapacity;

    if (newEntries && newCapacity) {
        ScatterEntry* entry = newEntries;
        uint32_t remaining = newCapacity;
        do {
            entry->next = 0;
            ++entry;
        } while (--remaining);
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_SceneChannel_BSTScatterTableHeapAllocator(entries, hash, entry);
            }
            ++entry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_SceneChannel

// @f4 0x140cd3c40  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_float_int {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_float_int
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_float_int* next;
};

struct Table_BSTScatterTableBase_Rehash_float_int
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_float_int* entries;
};

void BSTScatterTableKernel_SetAt_float_int_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_float_int* table, Entry_BSTScatterTableBase_Rehash_float_int* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_float_int* source);

void BSTScatterTableBase_Rehash_float_int(Table_BSTScatterTableBase_Rehash_float_int* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_float_int* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_float_int* entries = (Entry_BSTScatterTableBase_Rehash_float_int*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_float_int), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_float_int* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_float_int_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_float_int

// @f4 0x140cd3d50  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy* next;
};

struct Table_BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy* entries;
};

void BSTScatterTableKernel_SetAt_float_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy* table, Entry_BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy* source);

void BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy(Table_BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy* entries = (Entry_BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_float_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy

// @f4 0x140cd3e60  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_RangeInfo {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_RadioManager_6(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_RangeInfo();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_RangeInfo() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_RadioManager_6(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_RangeInfo

// @f4 0x140cd3f70  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ReceiverData {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_RadioManager_7(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_ReceiverData();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_ReceiverData() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_RadioManager_7(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ReceiverData

// @f4 0x140cd4080  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSPointerHandle_RepeaterData {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_RadioManager_8(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BSPointerHandle_RepeaterData();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BSPointerHandle_RepeaterData() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_RadioManager_8(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSPointerHandle_RepeaterData

// @f4 0x140cd4190  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_TransmitterData {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_RadioManager_9(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_TransmitterData();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_TransmitterData() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_RadioManager_9(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TransmitterData

// @f4 0x140cd42a0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_Handles {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_Handles
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    void* value2;
    Entry_BSTScatterTableBase_Rehash_Handles* next;
};

struct Table_BSTScatterTableBase_Rehash_Handles
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_Handles* entries;
};

void BSTScatterTableKernel_SetAt_RadioManager_10(Table_BSTScatterTableBase_Rehash_Handles* table, Entry_BSTScatterTableBase_Rehash_Handles* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_Handles* source);

void BSTScatterTableBase_Rehash_Handles(Table_BSTScatterTableBase_Rehash_Handles* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_Handles* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_Handles* entries = (Entry_BSTScatterTableBase_Rehash_Handles*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_Handles), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_Handles* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_RadioManager_10(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_Handles

// @f4 0x140cd43b0  game/misc/RadioManager.cpp:148
namespace ns_StaticObjectCache_RangeInfo_256_Release {
// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// A reference-counted object hanging off each pool slot.  src: reasoned name
struct RefCounted {
    long refs;  // +0x00
};

// Destroys a reference-counted object.  src: reasoned name
extern "C" void BSActorPathingMessageQueue_scalar_deleting_dtor(RefCounted* object, int flags);

// The arena pool: inline slots, the slot bitmap and the live count.
// src: reasoned name
struct Pool {
    char slots[0x3FC0];      // +0x0000
    char tail[0x40];         // +0x3FC0 (last slot / sentinel)
    uint8_t bitmap[0x20];    // +0x4000
    uint32_t used;           // +0x4020
};

// Frees one 64-byte slot of the arena pool.  src: reasoned name
void StaticObjectCache_RangeInfo_256_Release(Pool* pool, char* apObject)
{
    char* first = reinterpret_cast<char*>(pool);

    if (apObject >= first && apObject <= first + 0x3FC0)
    {
        RefCounted* ref = *reinterpret_cast<RefCounted**>(apObject + 0x18);
        if (ref != NULL && _InterlockedDecrement(&ref->refs) == 0)
            BSActorPathingMessageQueue_scalar_deleting_dtor(ref, 1);

        uint32_t index = static_cast<uint32_t>((apObject - first) >> 6);
        uint8_t bit = static_cast<uint8_t>(index & 7);
        index >>= 3;
        uint8_t mask = static_cast<uint8_t>(1u << (7 - static_cast<unsigned>(bit)));
        pool->bitmap[index] &= static_cast<uint8_t>(~mask);
    }
    else
    {
        if (apObject != NULL)
        {
            RefCounted* ref = *reinterpret_cast<RefCounted**>(apObject + 0x18);
            if (ref != NULL && _InterlockedDecrement(&ref->refs) == 0)
                BSActorPathingMessageQueue_scalar_deleting_dtor(ref, 1);

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(apObject, false);
        }

        --pool->used;
    }
}
}   // namespace ns_StaticObjectCache_RangeInfo_256_Release

// @f4 0x140cd4490  game/misc/RadioManager.cpp:148
namespace ns_StaticObjectCache_ReceiverData_64_Release {
struct ReceiverData {
    uint64_t pad00;
    uint8_t sub08[0x58];
};

extern "C" void ReceiverData_ClearRangeMap(ReceiverData* item);
extern "C" void BSTScatterTableBase_dtor_RangeInfo(void* sub);

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, uint32_t* state);
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void* ptr, bool aligned);
};

struct Pool96 {
    ReceiverData items[64];
    uint8_t bitmap[8];
    int32_t overflowCount;
};

void StaticObjectCache_ReceiverData_64_Release(Pool96* self, ReceiverData* apObject) {
    if (apObject >= &self->items[0] && apObject <= &self->items[63]) {
        ReceiverData_ClearRangeMap(apObject);
        BSTScatterTableBase_dtor_RangeInfo(apObject->sub08);
        uint32_t idx = static_cast<uint32_t>(apObject - &self->items[0]);
        uint8_t bit = static_cast<uint8_t>(idx) & 7;
        idx >>= 3;
        uint8_t mask = static_cast<uint8_t>(1 << (7 - bit));
        self->bitmap[idx] &= static_cast<uint8_t>(~mask);
        return;
    }
    if (apObject) {
        ReceiverData_ClearRangeMap(apObject);
        BSTScatterTableBase_dtor_RangeInfo(apObject->sub08);
        MemoryManager::GetSingleton()->Deallocate(apObject, false);
    }
    --self->overflowCount;
}
}   // namespace ns_StaticObjectCache_ReceiverData_64_Release

// @f4 0x140cd4570  game/misc/RadioManager.cpp:148
namespace ns_StaticObjectCache_RepeaterData_16_Release {
// A destruction helper for the small table embedded in each pool block.
extern "C" void BSTScatterTableBase_dtor_PipboyMapData(void* table);
extern "C" void MemoryManager_UpdateInitState(void* once, void* state);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;

// Small table embedded in every pool block, starting at offset 8.
struct BlockTable
{
    unsigned char m_bytes[0x28];
};

// One block of the pool.
struct RepeaterData
{
    unsigned char m_header[8];  // 0x00
    BlockTable m_table;         // 0x08
};

// A pool of fixed blocks: sixteen inline blocks plus a bitmap that records
// which inline slots are in use.
struct BlockPool
{
    RepeaterData m_blocks[16];    // 0x000
    unsigned char m_used[2];   // 0x300
    unsigned int m_heapCount;  // 0x304
};

// Releases a block back to the pool: inline blocks only clear their bit, heap
// blocks go back to the memory manager first.
void StaticObjectCache_RepeaterData_16_Release(BlockPool* self, RepeaterData* apObject)
{
    if (apObject >= self->m_blocks && apObject <= &self->m_blocks[15])
    {
        BSTScatterTableBase_dtor_PipboyMapData(&apObject->m_table);
        unsigned int index = (unsigned int)(((char*)apObject - (char*)self) / 0x30);
        unsigned char bit = (unsigned char)index;
        bit &= 7;
        index >>= 3;
        self->m_used[index] &= (unsigned char)~(1 << (7 - bit));
    }
    else
    {
        if (apObject)
        {
            BSTScatterTableBase_dtor_PipboyMapData(&apObject->m_table);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(apObject, false);
        }
        --self->m_heapCount;
    }
}
}   // namespace ns_StaticObjectCache_RepeaterData_16_Release

// @f4 0x140cd4640  game/misc/RadioManager.cpp:148
namespace ns_StaticObjectCache_SceneChannel_32_Release {
class MemoryManager {
    friend void FreeObject(void* p);
protected:
    static void UpdateInitState(char* manager, unsigned int* state);
public:
    void Deallocate(void* block, bool aligned);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

void BSTScatterTableBase_KillTable_lambda_90003d2a(void* member, void* result, bool flag);
void BSTScatterTableBase_dtor_Handles(void* member);

// The anonymous-namespace scene channel (0x40 bytes); its destructor tears down the member at +8.
struct SceneChannel {
    uint64_t unk00;
    struct Member {
        ~Member() { uint64_t result; BSTScatterTableBase_KillTable_lambda_90003d2a(this, &result, true); BSTScatterTableBase_dtor_Handles(this); }
        uint8_t data[0x38];
    } member;
};

__forceinline void FreeObject(void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(p, false);
}

struct StaticObjectCache_SceneChannel_32 {
    struct BitPos { uint32_t byteIndex; uint8_t bit; };
    void ClearBit(uint32_t index) {
        BitPos p; p.bit = (uint8_t)index & 7; p.byteIndex = index >> 3;
        used[p.byteIndex] &= ~(uint8_t)(1 << (7 - p.bit));
    }
    void Release(SceneChannel* apObject);

    SceneChannel objects[32];
    uint8_t used[4];
    int32_t count;
};

// src: PC_PDB_2019 0x140cd4640 (`anonymous namespace'::StaticObjectCache<SceneChannel,32>::Release; the namespace hash cannot be reproduced)
void StaticObjectCache_SceneChannel_32::Release(SceneChannel* apObject)
{
    if (apObject >= objects && apObject <= &objects[31]) {
        apObject->~SceneChannel();
        ClearBit((uint32_t)(apObject - objects));
    } else {
        if (apObject) {
            apObject->~SceneChannel();
            FreeObject(apObject);
        }
        --count;
    }
}
}   // namespace ns_StaticObjectCache_SceneChannel_32_Release

// @f4 0x140cd4720  game/misc/RadioManager.cpp:148
namespace ns_StaticObjectCache_TransmitterData_64_Release {
struct TransmitterData {
    uint8_t data[0x40];
};

extern "C" void TransmitterData_dtor(TransmitterData* item);

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* storage, uint32_t* state);
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void* ptr, bool aligned);
};

struct Pool64 {
    TransmitterData items[64];
    uint8_t bitmap[8];
    int32_t overflowCount;
};

void StaticObjectCache_TransmitterData_64_Release(Pool64* self, TransmitterData* apObject) {
    if (apObject >= &self->items[0] && apObject <= &self->items[63]) {
        TransmitterData_dtor(apObject);
        uint32_t idx = static_cast<uint32_t>(apObject - &self->items[0]);
        uint8_t bit = static_cast<uint8_t>(idx) & 7;
        idx >>= 3;
        uint8_t mask = static_cast<uint8_t>(1 << (7 - bit));
        self->bitmap[idx] &= static_cast<uint8_t>(~mask);
        return;
    }
    if (apObject) {
        TransmitterData_dtor(apObject);
        MemoryManager::GetSingleton()->Deallocate(apObject, false);
    }
    --self->overflowCount;
}
}   // namespace ns_StaticObjectCache_TransmitterData_64_Release

// @f4 0x140cd47d0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_float_int {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_float_int(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_float_int(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_float_int(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_float_int

// @f4 0x140cd4820  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TransmitterData {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_TransmitterData(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_TransmitterData(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_TransmitterData(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TransmitterData

// @f4 0x140cd4870  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_float_int {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_float_int(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_float_int(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_float_int(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_float_int

// @f4 0x140cd4890  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TransmitterData {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_TransmitterData(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_TransmitterData(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_TransmitterData(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TransmitterData

// @f4 0x140cd48b0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_uint_SceneChannel {
// BSTHashMapBase_RemoveAt_uint_SceneChannel: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_SceneChannel_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_uint_SceneChannel(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_uint_SceneChannel(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_SceneChannel_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint_SceneChannel

// @f4 0x140cd4910  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_ReceiverData {
// BSTHashMapBase_RemoveAt_ReceiverData: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_ReceiverData(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_ReceiverData(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_ReceiverData(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_ReceiverData(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_ReceiverData

// @f4 0x140cd4970  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_Handles {
// BSTHashMapBase_RemoveAt_Handles: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_Handles(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_Handles(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_Handles(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_Handles(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_Handles

// @f4 0x140cd49d0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_SceneChannel_BSTScatterTableHeapAllocator {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_SceneChannel_AlwaysMatchExtractValueFunctor(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_SceneChannel_BSTScatterTableHeapAllocator(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_SceneChannel_AlwaysMatchExtractValueFunctor(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_SceneChannel_BSTScatterTableHeapAllocator

// @f4 0x140cd4a00  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_ReceiverData {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_ReceiverData(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_ReceiverData(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_ReceiverData(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_ReceiverData

// @f4 0x140cd4a30  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_Handles {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_Handles(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_Handles(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_Handles(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_Handles

// @f4 0x140cd4a60  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_SceneChannel_Iterator {
struct HashEntry {
    uint32_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t field_0c;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

struct HashIterator {
    HashEntry* current;
    HashEntry* end;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, int flags);

static bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry at a position of a chained hash table and returns the next occupied position.
HashIterator* BSTScatterTableBase_RemoveAtImpl_SceneChannel_Iterator(HashTable* table, HashIterator* result, HashIterator* aWhere)
{
    HashEntry* entry = aWhere->current;
    if (entry) {
        HashEntry* link = entry->next;
        if (link) {
            if (link == table->sentinel) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                HashEntry* slot = &table->entries[(table->capacity - 1) & hash];
                if (slot != entry) {
                    while (slot->next != entry)
                        slot = slot->next;
                    slot->next = table->sentinel;
                }
                link = entry;
                ++entry;
            } else {
                entry->key = link->key;
                entry->value = link->value;
                entry->next = link->next;
                if (link < entry)
                    ++entry;
            }
            link->next = 0;
            ++table->freeCount;
        }
        while (IsEmpty(entry, aWhere->end))
            ++entry;
    }
    HashEntry* end = aWhere->end;
    result->current = entry;
    result->end = end;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_SceneChannel_Iterator

// @f4 0x140cd4b60  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_SceneChannel_BSTScatterTableHeapAllocator {
// BSTScatterTableBase_RemoveAtImpl_uint_SceneChannel: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_SceneChannel_AlwaysMatchExtractValueFunctor(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_uint_SceneChannel(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_uint_SceneChannel(const uint32_t& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_SceneChannel_AlwaysMatchExtractValueFunctor(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_SceneChannel_BSTScatterTableHeapAllocator

// @f4 0x140cd4bc0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_ReceiverData {
// BSTScatterTableBase_RemoveAtImpl_ReceiverData: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_ReceiverData(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_ReceiverData(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_ReceiverData(const uint32_t& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_ReceiverData(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_ReceiverData

// @f4 0x140cd4c20  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_RadioManager {
extern "C" {
    void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct Entry {
    uint32_t key;
    uint32_t v0;
    uint32_t v1;
    uint32_t v2;
    uint32_t v3;
    uint32_t pad14;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;
    __forceinline Iter(Entry* c, Entry* e) : cur(c), end(e) {}
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry* sentinel;
    uint64_t pad18;
    Entry* entries;

    // Removes the scatter-table entry at the given iterator and returns the next valid iterator.
    // src: PC_PDB_2019 0x140cd4c20
    Iter RemoveAtImpl(const Iter& it);
};

Iter Table::RemoveAtImpl(const Iter& aWhere) {
    Entry* cur = aWhere.cur;
    if (cur) {
        Entry* next = cur->next;
        if (next) {
            Entry* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                Entry* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    while (bucket->next != cur) {
                        bucket = bucket->next;
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                cur->key = next->key;
                cur->v0 = next->v0;
                cur->v1 = next->v1;
                cur->v2 = next->v2;
                cur->v3 = next->v3;
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = 0;
            ++freeCount;
        }
        Entry* end = aWhere.end;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    return Iter(cur, aWhere.end);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_RadioManager

// @f4 0x140cd4d30  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_RadioManager_2 {
// BSTScatterTableBase_RemoveAtImpl_Handles: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_Handles(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_Handles(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_Handles(const uint32_t& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_Handles(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_RadioManager_2

// @f4 0x140cd4d90  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_PipboyFrequencyDetectionEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140cd4df0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PipboyRadioTuningEvent {
void BSTArray_RemoveFast_PipboyRadioTuningEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PipboyRadioTuningEvent

// @f4 0x140cd4e50  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_PipboyTransmitterDetectionEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140cd4eb0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_float_int {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_float_int(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_float_int(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_float_int(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_float_int

// @f4 0x140cd4f00  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TransmitterData {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_TransmitterData(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_TransmitterData(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_TransmitterData(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TransmitterData

// @f4 0x140cd5000  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_SceneChannel_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_SceneChannel(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_SceneChannel_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_SceneChannel(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_SceneChannel_BSTScatterTableHeapAllocator

// @f4 0x140cd5150  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_float_int_BSTScatterTableHeapAllocator {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_float_int_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_float_int_BSTScatterTableHeapAllocator
