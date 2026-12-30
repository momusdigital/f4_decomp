// Functions of game/misc/RadioManager in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <string.h>
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "shared/BSAudio.h"
#include "shared/BSAudioManager.h"
#include "shared/BSIMusicType.h"
#include "shared/BSISoundCategory.h"
#include "shared/BSISoundOutputModel.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "shared/ReferenceHandle.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "BSSoundHandle.h"
#include "types/BGSSoundOutput.h"
#include "types/BGSSoundCategory.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/ScrapHeap.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/RADIO_DATA.h"
#include "types/TeleportPath.h"
#include "shared/BSPathingLockData.h"

// @f4 0x140cc0bc0  game/misc/RadioManager.cpp:1895
namespace ns_RadioManager_Reset {
extern __declspec(thread) unsigned etMemContextS;
extern BSReadWriteLock RadioStateLock;

class BGSMusicType : public TESForm, public BSIMusicType {};

namespace BGSAudio {
BGSMusicType *QRadioMusicTypeOverride();
}

extern const char str_empty[];

struct BSMusicEvent {
  BSMusicEvent(BSIMusicType *apMusicType, unsigned int auiEventType)
      : pMusicType(apMusicType), uiEventType(auiEventType),
        pName(str_empty) {}
  BSIMusicType *pMusicType;
  unsigned int uiEventType;
  const char *pName;
  static void ProcessEvent(const BSMusicEvent &arEvt);
};

struct BSSoundHandle {
  unsigned id;
  unsigned char success, state;
  bool Release(bool);
};
unsigned BSSoundHandle_IsValid(const BSSoundHandle *);
struct TransmitterData;
struct RepeaterData;
struct ReceiverData {
  char receiverState[0x30];
  BSSoundHandle sound;
};
struct TransmitterCache;
struct ReceiverCache;
struct RepeaterCache;
extern TransmitterCache TransmitterDataCache;
extern ReceiverCache ReceiverDataCache;
extern RepeaterCache RepeaterDataCache;
void StaticObjectCache_TransmitterData_64_Release(TransmitterCache *, TransmitterData *);
void StaticObjectCache_ReceiverData_64_Release(ReceiverCache *, ReceiverData *);
void StaticObjectCache_RepeaterData_16_Release(RepeaterCache *, RepeaterData *);
void BSTScatterTableKernel_NoOpFunctor_float_int(const float &, const int &);
void BSTScatterTableKernel_NoOpFunctor_float_BSTSetKeyValuePolicy(const float &, const float &);
void InitPipboyReceiver();
extern bool bFirstUpdate;

template <class T> struct ObjectEntry {
  unsigned handle;
  T *value;
  ObjectEntry *next;
};
struct CountEntry {
  float frequency;
  int count;
  CountEntry *next;
};
struct FrequencyEntry {
  float frequency;
  FrequencyEntry *next;
};
inline void ReleaseEntry(ObjectEntry<TransmitterData> &e) {
  StaticObjectCache_TransmitterData_64_Release(&TransmitterDataCache, e.value);
}
inline void ReleaseEntry(ObjectEntry<ReceiverData> &e) {
  ReceiverData *receiver = e.value;
  if (static_cast<unsigned char>(BSSoundHandle_IsValid(&receiver->sound)))
    receiver->sound.Release(false);
  StaticObjectCache_ReceiverData_64_Release(&ReceiverDataCache, receiver);
}
inline void ReleaseEntry(ObjectEntry<RepeaterData> &e) {
  StaticObjectCache_RepeaterData_16_Release(&RepeaterDataCache, e.value);
}
inline void ReleaseEntry(CountEntry &e) { BSTScatterTableKernel_NoOpFunctor_float_int(e.frequency, e.count); }
inline void ReleaseEntry(FrequencyEntry &e) {
  BSTScatterTableKernel_NoOpFunctor_float_BSTSetKeyValuePolicy(e.frequency, e.frequency);
}
template <class Entry> struct RadioTable {
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  void Clear() {
    if (Entry *entry = entries) {
      for (unsigned remaining = capacity; remaining; ++entry) {
        --remaining;
        if (entry->next) {
          ReleaseEntry(*entry);
          entry->next = 0;
        }
      }
    } else
      capacity = 0;
    freeCount = capacity;
    lastFree = capacity;
  }
};
extern RadioTable<ObjectEntry<TransmitterData>> TransmitterMap_2;
extern RadioTable<ObjectEntry<ReceiverData>> ReceiverMap_2;
extern RadioTable<CountEntry> PlayerFreqsMap;
extern RadioTable<FrequencyEntry> DiscoveredFreqs;
extern RadioTable<ObjectEntry<RepeaterData>> RepeaterMap_2;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned n) : previous(etMemContextS) {
    etMemContextS = n;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
namespace RadioManager {
// src: PC_PDB_2019 0x140cc0bc0
void Reset(bool aShuttingDown) {
  MemoryContext context(47);
  RadioStateLock.LockForWrite();
  BGSMusicType *type = BGSAudio::QRadioMusicTypeOverride();
  BSMusicEvent event(type, 1);
  BSMusicEvent::ProcessEvent(event);
  TransmitterMap_2.Clear();
  {
    RadioTable<ObjectEntry<ReceiverData>> &table = ReceiverMap_2;
    if (ObjectEntry<ReceiverData> *entry = table.entries) {
      for (unsigned remaining = table.capacity; remaining; ++entry) {
        --remaining;
        if (entry->next) {
          ReleaseEntry(*entry);
          entry->next = 0;
        }
      }
    } else
      table.capacity = 0;
    table.freeCount = table.capacity;
    table.lastFree = table.capacity;
  }
  PlayerFreqsMap.Clear();
  DiscoveredFreqs.Clear();
  RepeaterMap_2.Clear();
  if (!aShuttingDown) {
    InitPipboyReceiver();
    bFirstUpdate = true;
  }
  RadioStateLock.UnlockWrite();
}
} // namespace RadioManager
}   // namespace ns_RadioManager_Reset

// @f4 0x140cc10d0  game/misc/RadioManager.cpp:1767
namespace ns_RadioManager_UnregisterRadioTransmitter {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned current) : previous(etMemContextS) {
    etMemContextS = current;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
extern BSReadWriteLock RadioStateLock;
void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
void BSCRC32_GenerateCRC_2(unsigned *, unsigned, unsigned);
class WriteGuard {
  BSReadWriteLock *lock;

public:
  explicit WriteGuard(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForWrite(lock); }
  ~WriteGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};
ReferenceHandle *TESObjectREFR_GetHandle(TESObjectREFR *, ReferenceHandle *);
template <class T> struct RadioMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    bool matches(const unsigned &value) const { return key == value; }
  };
  void *policy;
  struct Storage {
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
  } storage;
  static unsigned Hash(unsigned key) {
    unsigned hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
  }
  bool get(const unsigned &key, unsigned hash, T &out) const {
    Entry *found = 0;
    if (storage.entries) {
      Entry *e = &storage.entries[hash & (storage.capacity - 1)];
      if (e && e->next) {
        do {
          if (e->matches(key)) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != storage.sentinel);
      }
    }
    bool valid = found != 0;
    if (valid)
      out = found->value;
    return valid;
  }

  void erase(const unsigned &key, unsigned hash) {
    if (storage.entries) {
      Entry *cursor = storage.entries + (hash & (storage.capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == key) {

            Entry *next = cursor->next;
            if (next == storage.sentinel) {
              if (previous)
                previous->next = storage.sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }

            ++storage.freeCount;
            return;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != storage.sentinel);
      }
    }
  }
};

struct TransmitterData {
  char stationData[0x34];
  unsigned parentHandle;
  float frequency;
  unsigned short users;
  bool detected;
};
struct RadioState {
  char stationData[0x20];
  unsigned current;
  char playbackData[12];
  unsigned queued;
};
struct Station {
  RadioMap<unsigned> transmitters;
};
struct UnregisterChild {
  int operator()(const ReferenceHandle &) const;
};
template <class F> struct RemoveVisitor {
  const F &callback;
};
struct FrequencyVisitor {
  const float &frequency;
  FrequencyVisitor(const float &f) : frequency(f) {}
};
struct TransmitterCache;
struct FrequencyMap;
extern RadioMap<TransmitterData *> TransmitterMap_2;
extern RadioMap<Station *> RepeaterMap_2;
extern RadioMap<RadioState *> *pPipboyReceiver;
extern TransmitterCache TransmitterDataCache;
extern FrequencyMap ReceiverMap_at_8;
void BSTScatterTableBase_ForEachImpl_lambda_11b8970e(RadioMap<unsigned>::Storage *,
                   const RemoveVisitor<UnregisterChild> &);
template <class F> void ForEachChild(Station &station, const F &f) {
  RemoveVisitor<F> visit = {f};
  BSTScatterTableBase_ForEachImpl_lambda_11b8970e(&station.transmitters.storage, visit);
}
void RemoveDetectedTransmitter(const TransmitterData &);
void StaticObjectCache_TransmitterData_64_Release(TransmitterCache *, TransmitterData *);
void BSTScatterTableBase_ForEachImpl_lambda_57ffba7b(FrequencyMap *, const FrequencyVisitor &);
namespace RadioManager {
// src: PC_PDB_2019 0x140cc10d0
void UnregisterRadioTransmitter(TESObjectREFR &arTransmitterRef,
                                unsigned auiQuestID) {
  MemoryContext context(47);
  ReferenceHandle htransRef;
  TESObjectREFR_GetHandle(&arTransmitterRef, &htransRef);
  {
    WriteGuard guard(RadioStateLock);
    TransmitterData *data;
    if (TransmitterMap_2.get(htransRef.value,
                          RadioMap<unsigned>::Hash(htransRef.value), data) &&
        --data->users == 0) {
      float foldTransFreq = data->frequency;
      Station *station;
      if (RepeaterMap_2.get(htransRef.value,
                            RadioMap<unsigned>::Hash(htransRef.value),
                            station)) {
        ForEachChild(*station, UnregisterChild());
      } else if (data->parentHandle &&
                 RepeaterMap_2.get(data->parentHandle,
                                   RadioMap<unsigned>::Hash(data->parentHandle),
                                   station)) {
        RadioMap<unsigned> &table = station->transmitters;

        unsigned hash = RadioMap<unsigned>::Hash(htransRef.value);
        if (table.storage.entries) {
          RadioMap<unsigned>::Entry *cursor =
              table.storage.entries + (hash & (table.storage.capacity - 1));
          if (cursor->next) {
            RadioMap<unsigned>::Entry *previous = 0;
            do {
              if (cursor->key == htransRef.value) {

                RadioMap<unsigned>::Entry *next = cursor->next;
                if (next == table.storage.sentinel) {
                  if (previous)
                    previous->next = table.storage.sentinel;
                  cursor->next = 0;
                } else {
                  cursor->next = 0;
                  memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
                  next->next = 0;
                }

                ++table.storage.freeCount;
                break;
              }
              previous = cursor;
              cursor = cursor->next;
            } while (cursor != table.storage.sentinel);
          }
        }
        RadioState *state;
        RadioMap<RadioState *> *radio = pPipboyReceiver;
        if (radio &&
            radio->get(data->parentHandle,
                       RadioMap<unsigned>::Hash(data->parentHandle), state)) {
          state->queued = 0;
          state->current = 0;
        }
      }
      if (data->detected)
        RemoveDetectedTransmitter(*data);
      TransmitterMap_2.erase(htransRef.value,
                          RadioMap<unsigned>::Hash(htransRef.value));
      StaticObjectCache_TransmitterData_64_Release(&TransmitterDataCache, data);
      BSTScatterTableBase_ForEachImpl_lambda_57ffba7b(&ReceiverMap_at_8, FrequencyVisitor(foldTransFreq));
    }
  }
}
} // namespace RadioManager
}   // namespace ns_RadioManager_UnregisterRadioTransmitter

// @f4 0x140cc14c0  game/misc/RadioManager.cpp:1832
namespace ns_RadioManager_RegisterRadioReceiver {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};



namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed);
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

class TESObjectREFR;


// BSSoundHandle::GetSoundType (pdb name; the bool result is tested here).
bool BSSoundHandle_IsValid(BSSoundHandle* apHandle);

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

// Field names are guesses from their use; offsets are the real ones.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey) const
    {
        entry_type* pFound = 0;
        if (apTable)
        {
            entry_type* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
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

    // BSTScatterTableKernel<...>::SetAt<NoOpPreviousValueFunctor> (pdb name; the symbol map binds only its address).
    bool BSTScatterTableKernel_SetAt_RadioManager_2(entry_type* apTable, unsigned int auiHash, const key_type& aKey, const value_type& aValue,
                       NoOpPreviousValueFunctor& arFunctor);
    bool SetAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey, const value_type& aValue,
               NoOpPreviousValueFunctor& arFunctor)
    {
        return BSTScatterTableKernel_SetAt_RadioManager_2(apTable, auiHash, aKey, aValue, arFunctor);
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef BSTScatterTableKernel<Traits> kernel_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool GetAt(const key_type& aKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey.uiHandle, 0);
        entry_type* pEntry = kernel_type::GetAt(pTable, uiHash, aKey);
        if (pEntry)
        {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    entry_type* Find(const key_type& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey.uiHandle, 0);
        return kernel_type::GetAt(pTable, uiHash, aKey);
    }

    void SetAt(const key_type& aKey, value_type aValue)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey.uiHandle, 0);
        const unsigned int uiHash = uiCRC;
        typename kernel_type::NoOpPreviousValueFunctor kFunctor;

        while (!kernel_type::SetAt(pTable, uiHash, aKey, aValue, kFunctor))
            Rehash();
    }

    // BSTScatterTableBase<...>::Rehash (pdb name; the symbol map binds only its address).
    void BSTScatterTableBase_Rehash_ReceiverData();
    void Rehash() { BSTScatterTableBase_Rehash_ReceiverData(); }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};


class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class BGSOpenCloseForm
{
public:
    static bool SetOpenState(TESObjectREFR* apRef, bool abOpen, bool abUnknown);
};

namespace TESObjectACTIDefs
{
    // src: PC_PDB_2019 (struct TESObjectACTIDefs::RadioReceiverData, 24 bytes)
    struct RadioReceiverData
    {
        BGSSoundOutput* pOutputOverride;
        float fFrequency;
        float fVolume;
        bool bActive;
        bool NoStatic;
    };
}

namespace
{
    // Fields named uiUnknown are not used here; the other names are guesses from their use.
    struct ReceiverData
    {
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
        uint64_t uiUnknown18;  // meaning unknown
        uint64_t uiUnknown20;  // meaning unknown
        uint64_t uiUnknown28;  // meaning unknown
        BSSoundHandle staticSound;
        BSPointerHandle<TESObjectREFR> hReceiver;
        BGSSoundOutput* pOutput;
        uint64_t uiUnknown48;  // meaning unknown
        float fVolume;
        uint32_t uiUnknown54;  // meaning unknown
        uint32_t uiUnknown58;  // meaning unknown
        bool bActive;
        bool bNoStatic;
    };

    template <class T, unsigned int Count>
    struct StaticObjectCache
    {
        T* StaticObjectCache_ReceiverData_64_Acquire();
        T* Acquire() { return StaticObjectCache_ReceiverData_64_Acquire(); }
    };
}

// `anonymous namespace'::ReceiverData::SetTunedFreq
void ReceiverData_SetTunedFreq(ReceiverData* apReceiver, float afFreq);
// `anonymous namespace'::ReceiverData::SetCurrFreq
void ReceiverData_SetCurrFreq(ReceiverData* apReceiver, float afFreq);
// `anonymous namespace'::ReceiverData::RecalcTunedFreq
void ReceiverData_RecalcTunedFreq(ReceiverData* apReceiver);
// BGSAudio::QWorldRadioOutputModel
BGSSoundOutput* BGSAudio_QWorldRadioOutputModel();

typedef BSPointerHandle<TESObjectREFR> ReceiverHandle;

extern BSReadWriteLock RadioStateLock;   // RadioStateLock
// The receiver table of RadioManager.cpp (its real symbol name is unknown).
extern BSTDefaultScatterTable<ReceiverHandle, ReceiverData*> ReceiverMap_at_8;
extern StaticObjectCache<ReceiverData, 64> ReceiverDataCache;   // ReceiverDataCache

namespace RadioManager
{
    void RegisterRadioReceiver(TESObjectREFR& arReceiver, TESObjectACTIDefs::RadioReceiverData const& arReceiverData);
}

// src: PC_PDB_2019 0x140cc14c0
void RadioManager::RegisterRadioReceiver(TESObjectREFR& arReceiver, TESObjectACTIDefs::RadioReceiverData const& arReceiverData)
{
    AutoMemContext kContext(static_cast<MEM_CONTEXT>(47), false, 0, 0);
    ReceiverHandle hreceiver = arReceiver.GetHandle();
    bool bWasActive = false;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(RadioStateLock);

    ReceiverData* preceiverData = 0;
    BSTDefaultScatterTable<ReceiverHandle, ReceiverData*>::entry_type* pEntry = ReceiverMap_at_8.Find(hreceiver);
    if (pEntry)
        preceiverData = pEntry->value;
    if (pEntry && preceiverData)
    {

        bWasActive = preceiverData->bActive;
    }
    else
    {
        preceiverData = ReceiverDataCache.Acquire();
        preceiverData->hReceiver = hreceiver;
        ReceiverMap_at_8.SetAt(hreceiver, preceiverData);
    }

    ReceiverData_SetCurrFreq(preceiverData, arReceiverData.fFrequency);
    preceiverData->fVolume = arReceiverData.fVolume;
    preceiverData->bActive = arReceiverData.bActive;
    preceiverData->bNoStatic = arReceiverData.NoStatic;
    preceiverData->pOutput = arReceiverData.pOutputOverride ? arReceiverData.pOutputOverride : BGSAudio_QWorldRadioOutputModel();
    BGSOpenCloseForm::SetOpenState(&arReceiver, arReceiverData.bActive, true);

    if (arReceiverData.bActive)
    {
        ReceiverData_RecalcTunedFreq(preceiverData);
    }
    else if (bWasActive)
    {
        if (BSSoundHandle_IsValid(&preceiverData->staticSound))
            preceiverData->staticSound.Release(false);
        ReceiverData_SetTunedFreq(preceiverData, 0.0f);
    }
}
}   // namespace ns_RadioManager_RegisterRadioReceiver

// @f4 0x140cc1720  game/misc/RadioManager.cpp:1879
namespace ns_RadioManager_UnregisterRadioReceiver {
enum MEM_CONTEXT { kRadioContext = 47 };
extern "C" __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned QHandle() const { return value; }

private:
    unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

extern "C" BSReadWriteLock RadioStateLock;

struct ReceiverData;
class ReceiverPool;
extern "C" ReceiverPool ReceiverDataCache;
extern "C" void StopHandlesForReceiver(ReceiverData* receiver, bool releaseSound);
extern "C" void StaticObjectCache_ReceiverData_64_Release(ReceiverPool* pool, ReceiverData* receiver);

namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned value, unsigned seed);
}

struct ReceiverEntry {
    ObjectRefHandle key;
    ReceiverData* value;
    ReceiverEntry* next;
};

struct ReceiverTable {
    unsigned allocatorPadding;
    unsigned size;
    unsigned freeCount;
    unsigned lastFree;
    ReceiverEntry* terminator;
    void* allocator;
    ReceiverEntry* entries;

    bool Remove(const ObjectRefHandle& handle, ReceiverData*& value) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, handle.QHandle(), 0);
        if (!entries)
            return false;

        ReceiverEntry* entry = &entries[crc & (size - 1)];
        if (!entry->next)
            return false;

        ReceiverEntry* previous = nullptr;
        do {
            if (entry->key.QHandle() == handle.QHandle()) {
                value = entry->value;
                ReceiverEntry* next = entry->next;
                if (next == terminator) {
                    if (previous)
                        previous->next = terminator;
                    entry->next = nullptr;
                } else {
                    entry->next = nullptr;
                    memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                    next->next = nullptr;
                }
                ++freeCount;
                return true;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != terminator);
        return false;
    }
};
extern "C" ReceiverTable ReceiverMap_at_8;

namespace RadioManager {
// src: PC_PDB_2019 0x140cc1720
void UnregisterRadioReceiver(TESObjectREFR& arReceiver) {
    AutoMemContext memoryContext(kRadioContext);
    const ObjectRefHandle hrefToKill = arReceiver.GetHandle();
    RadioStateLock.LockForWrite();
    ReceiverData* receiver;
    if (ReceiverMap_at_8.Remove(hrefToKill, receiver)) {
        StopHandlesForReceiver(receiver, true);
        StaticObjectCache_ReceiverData_64_Release(&ReceiverDataCache, receiver);
    }
    RadioStateLock.UnlockWrite();
}
}
}   // namespace ns_RadioManager_UnregisterRadioReceiver

// @f4 0x140cc1b90  game/misc/RadioManager.cpp:1976
namespace ns_RadioManager_EnablePlayerRadio {
enum MEM_CONTEXT { kRadioContext = 47 };
extern "C" __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}

private:
    unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};




class BGSMusicType : public TESForm, public BSIMusicType {};

struct BSMusicEvent {
    enum Action { Add, Remove };

    BSMusicEvent(const BSIMusicType* type, const char* eventName) : musicType(type), name(eventName) {}
    void Send() const { ProcessEvent(*this); }

    const BSIMusicType* musicType;
    Action action;
    const char* name;

    static void ProcessEvent(const BSMusicEvent& event);
};

struct ReceiverData {
    char tuningState[0x5c];
    bool active;
};

namespace BGSAudio {
BGSMusicType* QRadioMusicTypeOverride();
}

namespace UIUtils {
void PlayMenuSound(const char* name);
}

template <class Event> class BSTEventSource {
public:
    void Notify(const Event& event);
};

namespace RadioManager {
struct PipboyRadioTuningEvent {
    float frequency;
    bool scanning;
};

bool SetReceiverActive(ObjectRefHandle receiver, bool active);
float QCurrentPlayerFreq();
void EnablePlayerRadio(bool enable, bool playMenuSound);
}

extern "C" BSReadWriteLock RadioStateLock;
extern "C" ReceiverData* pPipboyReceiver;
extern "C" bool LastDeactivateWasAuto;
extern "C" TESObjectREFR* pPlayer_2;
extern "C" BSTEventSource<RadioManager::PipboyRadioTuningEvent> PipboyRadioTuningEventSource;
extern "C" const char str_empty[];

// src: PC_PDB_2019 0x140cc1b90
void RadioManager::EnablePlayerRadio(bool abEnable, bool abPlayOnOffSound)
{
    AutoMemContext memoryContext(kRadioContext);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(RadioStateLock);
    if (pPipboyReceiver && pPipboyReceiver->active != abEnable) {
        SetReceiverActive(pPlayer_2->GetHandle(), abEnable);
        if (abPlayOnOffSound)
            UIUtils::PlayMenuSound(abEnable ? "UIPipboyRadioOn" : "UIPipboyRadioOff");

        BSMusicEvent musicEvent(BGSAudio::QRadioMusicTypeOverride(), str_empty);
        if (abEnable) {
            musicEvent.action = BSMusicEvent::Add;
            musicEvent.Send();
            const PipboyRadioTuningEvent tuningEvent = { QCurrentPlayerFreq(), false };
            PipboyRadioTuningEventSource.Notify(tuningEvent);
        } else {
            musicEvent.action = BSMusicEvent::Remove;
            musicEvent.Send();
            const PipboyRadioTuningEvent tuningEvent = { 0.0f, false };
            PipboyRadioTuningEventSource.Notify(tuningEvent);
            LastDeactivateWasAuto = false;
        }
    }
}
}   // namespace ns_RadioManager_EnablePlayerRadio

// @f4 0x140cc1d40  game/misc/RadioManager.cpp:2617
namespace ns_RadioManager_GetPlayerDistanceToTransmitter {

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : iBits(o.iBits) {}
};



namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int data, unsigned int start);
}

struct RangeInfo_140cc1d40
{
    char pad[0x34];
    float fRange;
};

struct RangeEntry_140cc1d40
{
    uint32_t key;
    RangeInfo_140cc1d40* value;
    RangeEntry_140cc1d40* next;
};

struct RangeMap_140cc1d40
{
    char pad0[0xc];
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    RangeEntry_140cc1d40* sentinel;
    void* alloc;
    RangeEntry_140cc1d40* entries;

    __forceinline RangeEntry_140cc1d40* Find(const uint32_t& key)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        RangeEntry_140cc1d40* pResult = 0;
        if (entries)
        {
            RangeEntry_140cc1d40* e = &entries[crc & (capacity - 1)];
            if (e && e->next)
            {
                do
                {
                    if (e->key == key)
                    {
                        pResult = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return pResult;
    }
};

struct ReadGuard_140cc1d40
{
    BSReadWriteLock* lock;
    __forceinline ReadGuard_140cc1d40(BSReadWriteLock* l) : lock(l) { lock->LockForRead(); }
    __forceinline ~ReadGuard_140cc1d40() { lock->UnlockRead(); }
};

struct RangeIter_140cc1d40
{
    RangeEntry_140cc1d40* p;
    __forceinline RangeIter_140cc1d40(RangeEntry_140cc1d40* e) : p(e) {}
};

extern BSReadWriteLock RadioStateLock;
extern RangeMap_140cc1d40* pPipboyReceiver;
extern const float real_7f7fffff;

namespace RadioManager
{
    float GetPlayerDistanceToTransmitter(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aTransmitterRef);
}

// src: PC_PDB_2019 0x140cc1d40
float RadioManager::GetPlayerDistanceToTransmitter(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aTransmitterRef)
{
    ReadGuard_140cc1d40 guard(&RadioStateLock);
    RangeMap_140cc1d40* map = pPipboyReceiver;
    float fDistance = real_7f7fffff;
    if (map)
    {
        RangeIter_140cc1d40 it(map->Find(aTransmitterRef.iBits));
        bool bFound = it.p != 0;
        if (bFound)
            if (bFound) fDistance = it.p->value->fRange;
    }
    return fDistance;
}
}   // namespace ns_RadioManager_GetPlayerDistanceToTransmitter

// @f4 0x140cc1e00  game/misc/RadioManager.cpp:2084
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_RadioManager_RadioSound {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned current) : previous(etMemContextS) {
    etMemContextS = current;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
extern BSReadWriteLock RadioStateLock;
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}
class WriteGuard {
  BSReadWriteLock *lock;

public:
  explicit WriteGuard(BSReadWriteLock &l) : lock(&l) { lock->LockForWrite(); }
  ~WriteGuard() {
    if (lock)
      lock->UnlockWrite();
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
// The member writes its result through a second argument after the reference.
extern ReferenceHandle *TESObjectREFR_GetHandle(TESObjectREFR *self, ReferenceHandle *result);
template <class T> struct RadioMap {
  struct Entry {
    unsigned key;
    T value;
    Entry *next;
    void init(const unsigned &id, T const &data, Entry *chain) {
      key = id;
      value = data;
      next = chain;
    }
    bool matches(const unsigned &value) const { return key == value; }
  };
  char allocator[8];
  struct NoOpPreviousValueHandler {};
  struct Storage {
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    __forceinline Entry *find(const unsigned &key) const {
      unsigned hash;
      BSCRC32::GenerateCRC(hash, key, 0);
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
      return found;
    }
    __forceinline bool get(const unsigned &key, T &out) const {
      Entry *found = find(key);
      bool valid = found != 0;
      if (valid)
        out = found->value;
      return valid;
    }
  } storage;
  static unsigned Hash(const unsigned &key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
};

class BSISoundDescriptor {
public:
  struct ExtraResolutionData;
  void *vtable;
};
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};
class BSSoundHandle {
public:
  unsigned instance;
  bool assumeSuccess;
  unsigned char state;
  BSSoundHandle() : instance(~0u), assumeSuccess(false), state(0) {}
};
struct SoundPair {
  BSSoundHandle first, second;
};
class SceneChannel : public RadioMap<SoundPair> {
public:
  unsigned current, soundID;
  float remaining;
  bool active;
};
struct TransmitterData {
  RadioMap<SceneChannel *> channels;
};
struct CategoryForm : TESForm {
  char categoryData[0x10];
};
struct Receiver {
  char stationData[0x38];
  ReferenceHandle handle;
  BGSSoundOutput *output;
};
extern Receiver *pPipboyReceiver;
extern RadioMap<TransmitterData *> TransmitterMap_2;
extern RadioMap<Receiver *> ReceiverMap_2;
extern char SceneChannelCache_2[];
extern SceneChannel *StaticObjectCache_SceneChannel_32_Acquire(void *);
typedef RadioMap<SceneChannel *> ChannelMap;
typedef ChannelMap::Entry ChannelEntry;
extern ChannelEntry *BSTScatterTableKernel_GetNewEntry_uint_SceneChannel(ChannelMap::Storage *, ChannelEntry *);
// Both table operations receive the storage object in the first argument.
// @f4-second-body 0x140ccc160
bool BSTScatterTableKernel_SetAt_SceneChannel_NoOpPreviousValueFunctor(ChannelMap::Storage *self, ChannelEntry *apTable, unsigned auiHashValue,
                   const unsigned &aKey, SceneChannel *const &aValue,
                   ChannelMap::NoOpPreviousValueHandler &arPreviousValueHandler) {
  bool inserted = false;
  if (apTable) {
    ChannelEntry *slot = apTable + (size_t(auiHashValue) & (self->capacity - 1));
    if (!slot->next) {
      slot->init(aKey, aValue, self->sentinel);
      --self->freeCount;
      inserted = true;
    } else {
      ChannelEntry *e = slot;
      do {
        if (e->key == aKey) {
          e->value = aValue;
          inserted = true;
          break;
        }
        e = e->next;
      } while (e != self->sentinel);
      if (!inserted) {
        ChannelEntry *fresh = BSTScatterTableKernel_GetNewEntry_uint_SceneChannel(self, apTable);
        if (fresh) {
          unsigned hash = ChannelMap::Hash(slot->key);
          ChannelEntry *home = apTable + (size_t(hash) & (self->capacity - 1));
          if (slot == home) {
            fresh->init(aKey, aValue, slot->next);
            slot->next = fresh;
          } else {
            while (home->next != slot)
              home = home->next;
            memcpy_s(fresh, sizeof(*fresh), slot, sizeof(*slot));
            home->next = fresh;
            slot->init(aKey, aValue, self->sentinel);
          }
          inserted = true;
        }
      }
    }
  }
  return inserted;
}

extern void BSTScatterTableBase_Rehash_uint_SceneChannel(RadioMap<SceneChannel *>::Storage *);
extern bool BSTScatterTableKernel_SetAt_RadioManager_5(RadioMap<SoundPair>::Storage *,
                          RadioMap<SoundPair>::Entry *, unsigned,
                          const ReferenceHandle &, const SoundPair &,
                          RadioMap<SoundPair>::NoOpPreviousValueHandler &);
extern void BSTScatterTableBase_Rehash_Handles(RadioMap<SoundPair>::Storage *);
extern unsigned BSSoundHandle_IsValid(const BSSoundHandle *);
extern unsigned short BGSAudio_QRadioStaticAttackTimeMS();
extern bool BSSoundHandle_FadeOutAndRelease(BSSoundHandle *, unsigned short);
extern BSAudio &BSAudioManager_QInstance();
extern bool BSAudioManager_GetSoundHandle(BSAudioManager *, BSSoundHandle &,
                          const BSISoundDescriptor &, float, unsigned,
                          BSISoundDescriptor::ExtraResolutionData *);
extern void BSAudioManager_GetSyncedPlaybackSoundHandle(BSAudioManager *, BSSoundHandle &, BSSoundHandle &,
                          unsigned);
// The receiver argument is passed indirectly using a fresh handle copy.
extern void SetSoundPositionFromReceiver(BSSoundHandle &, const ReferenceHandle &);
extern BGSSoundCategory *BGSAudio_QPipboyRadioSoundCategory();
extern BGSSoundCategory *BGSAudio_QWorldRadioSoundCategory();
extern void BSSoundHandle_SetOutputModel(BSSoundHandle *, const BSISoundOutputModel *);
extern void BSSoundHandle_SetSoundCategory(BSSoundHandle *, const BSISoundCategory *,
                          unsigned short);
extern bool BSSoundHandle_Play(BSSoundHandle *);
struct ReceiverArray : BSScrapArrayAllocator, BSTArrayBase {
  explicit ReceiverArray(unsigned n) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    InitialReserve(functor, n, sizeof(Receiver *));
  }
  ~ReceiverArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  struct Iterator {
    Receiver **p;
    Iterator(Receiver **at) : p(at) {}
    Receiver *const &operator*() const { return *p; }
    Iterator &operator++() { ++p; return *this; }
    bool operator!=(const Iterator &other) const { return p != other.p; }
  };
  Receiver **buffer() const { return static_cast<Receiver **>(data); }
  Iterator begin() const {
    return Iterator(size == 0 ? nullptr : buffer());
  }
  Iterator end() const {
    return Iterator(size == 0 ? nullptr : buffer() + size);
  }
};
struct CollectReceivers {
  TransmitterData *transmitter;
  ReceiverArray &active;
};
extern void BSTScatterTableBase_ForEachImpl_lambda_4eb2a017(void *, const CollectReceivers &);

namespace RadioManager {
static __forceinline void Set(RadioMap<SoundPair>::Storage &table,
                       const ReferenceHandle &key, SoundPair const &value) {
  RadioMap<SoundPair>::NoOpPreviousValueHandler previous;
  unsigned hash = RadioMap<SoundPair>::Hash(key.iBits);
  while (!BSTScatterTableKernel_SetAt_RadioManager_5(&table, table.entries, hash, key, value, previous))
    BSTScatterTableBase_Rehash_Handles(&table);
}

static __forceinline void Set(RadioMap<SceneChannel *>::Storage &table,
                       const unsigned &key, SceneChannel *value) {
  RadioMap<SceneChannel *>::NoOpPreviousValueHandler previous;
  unsigned hash = RadioMap<SceneChannel *>::Hash(key);
  while (!BSTScatterTableKernel_SetAt_SceneChannel_NoOpPreviousValueFunctor(&table, table.entries, hash, key, value, previous))
    BSTScatterTableBase_Rehash_uint_SceneChannel(&table);
}

// src: PC_PDB_2019 0x140cc1e00
unsigned RadioSound(unsigned auiSceneID, TESObjectREFR &arTransmitterRef,
                    BGSSoundDescriptorForm &arSound, float afDurationRemaining) {
  unsigned result = ~0u;
  MemoryContext context(47);
  WriteGuard guard(RadioStateLock);
  ReceiverArray activeReceiversA(ReceiverMap_2.storage.capacity -
                                 ReceiverMap_2.storage.freeCount);
  ReferenceHandle htransRef;
  TESObjectREFR_GetHandle(&arTransmitterRef, &htransRef);
  TransmitterData *transmitter;
  if (!TransmitterMap_2.storage.get(htransRef.iBits, transmitter))
    return result;
  {
    CollectReceivers collect = {transmitter, activeReceiversA};
    BSTScatterTableBase_ForEachImpl_lambda_4eb2a017(&ReceiverMap_2.storage, collect);
  }
  if (activeReceiversA.size > 0u) {
    SceneChannel *pchannel;
    RadioMap<SceneChannel *>::Storage &channels = transmitter->channels.storage;
    bool present;
    {
      auto *entry = channels.find(auiSceneID);
      present = entry != 0;
      if (present)
        pchannel = entry->value;
    }
    if (!present) {
      pchannel = StaticObjectCache_SceneChannel_32_Acquire(SceneChannelCache_2);
      Set(channels, auiSceneID, pchannel);
    }
    BSSoundHandle hfirstOne;
    for (Receiver *const &receiver : activeReceiversA) {
      SoundPair receiverHandles;
      RadioMap<SoundPair>::Entry *entry =
          pchannel->storage.find(receiver->handle.iBits);
      if (entry)
        receiverHandles = entry->value;
      if (static_cast<unsigned char>(BSSoundHandle_IsValid(&receiverHandles.second)))
        BSSoundHandle_FadeOutAndRelease(&receiverHandles.second, BGSAudio_QRadioStaticAttackTimeMS());
      if (hfirstOne.instance == ~0u) {
        BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), receiverHandles.second, arSound,
                      0.0f, 0x8090, 0);
        hfirstOne = receiverHandles.second;
        pchannel->current = receiver->handle.iBits;
      } else
        BSAudioManager_GetSyncedPlaybackSoundHandle(&BSAudioManager_QInstance(), receiverHandles.second, hfirstOne,
                      0x8090);
      if (receiver != pPipboyReceiver)
        SetSoundPositionFromReceiver(receiverHandles.second, ReferenceHandle(receiver->handle));
      BSSoundHandle_SetOutputModel(&receiverHandles.second, receiver->output);
      BGSSoundCategory *category =
          receiver == pPipboyReceiver ? BGSAudio_QPipboyRadioSoundCategory() : BGSAudio_QWorldRadioSoundCategory();
      BSSoundHandle_SetSoundCategory(&receiverHandles.second, category, 0);
      BSSoundHandle_Play(&receiverHandles.second);
      Set(pchannel->storage, receiver->handle, receiverHandles);
    }
    pchannel->active = true;
    pchannel->remaining = afDurationRemaining > 0 ? afDurationRemaining : 0;
    pchannel->soundID = result = arSound.iFormID;
  }
  return result;
}
} // namespace RadioManager
}   // namespace ns_RadioManager_RadioSound
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140cc2340  game/misc/RadioManager.cpp:2014
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_RadioManager_RadioFile {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140cc2340

extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~AutoMemContext() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

class TESObjectREFR;

template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) { this->handle = arOther.handle; }
    bool operator==(const BSPointerHandle& arOther) const { return this->handle == arOther.handle; }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

namespace BSResource {
struct FileID {
    unsigned int uiFile;
    unsigned int uiExt;
};

struct ID : public FileID {
    unsigned int uiDir;
};
}

class BGSSoundOutputBase {
public:
    virtual ~BGSSoundOutputBase();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};


class BGSSoundCategoryBase {
public:
    virtual ~BGSSoundCategoryBase();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};


class BSSoundHandle {
public:
    BSSoundHandle() : iSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}
    void Clear() { iSoundID = 0xffffffff; bAssumeSuccess = false; eState = 0; }
    bool BSSoundHandle_IsValid() const;
    bool FadeOutAndRelease(unsigned short ausFadeTimeMS);
    void SetOutputModel(const BSISoundOutputModel* apOutputModel);
    void SetSoundCategory(const BSISoundCategory* apCategory, unsigned short ausFlags);
    bool Play();

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

class BSAudioManager {
public:
    void GetSoundHandleByFile(BSSoundHandle& arHandle, const BSResource::ID& arFile, unsigned int auiFlags, unsigned char aePriority, const char* apDebugName);
    void GetSyncedPlaybackSoundHandle(BSSoundHandle& arHandle, BSSoundHandle& arSyncHandle, unsigned int auiFlags);
};

BSAudioManager* BSAudioManager_QInstance();

namespace BGSAudio {
unsigned short QRadioStaticAttackTimeMS();
}

BGSSoundOutput* BGSAudio_QPipboyVoiceOutputModel();
BGSSoundCategory* BGSAudio_QPipboyRadioSoundCategory();
BGSSoundCategory* BGSAudio_QWorldRadioSoundCategory();

void SetSoundPositionFromReceiver(BSSoundHandle& arHandle, ObjectRefHandle ahReceiver);

namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiSeed);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(unsigned int auiCapacity)
    {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCapacity, sizeof(T));
    }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    unsigned int QSize() const { return size; }
    struct iterator {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        iterator(const iterator& o) : ptr(o.ptr) {}
        bool operator!=(const iterator& o) const { return ptr != o.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        T& operator*() const { return *ptr; }
    };
    iterator begin()
    {
        T* p = static_cast<T*>(this->data);
        if (!size)
            p = 0;
        return iterator(p);
    }
    iterator end()
    {
        T* p = 0;
        if (size)
            p = static_cast<T*>(this->data) + size;
        return iterator(p);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned int auiCapacity) : BSTArray<T, BSScrapArrayAllocator>(auiCapacity) {}
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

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

template <>
struct BSTScatterTableDefaultHashPolicy<ObjectRefHandle> {
    static bool Equal(const ObjectRefHandle& left, const ObjectRefHandle& right) { return left == right; }
    static unsigned int Hash(const ObjectRefHandle& key)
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

    bool BSTScatterTableKernel_SetAt_SceneChannel_NoOpPreviousValueFunctor(Entry* table, unsigned int hash, const Key& key, const Value& value, NoOpPreviousValueFunctor& functor);
    bool BSTScatterTableKernel_SetAt_RadioManager_5(Entry* table, unsigned int hash, const Key& key, const Value& value, NoOpPreviousValueFunctor& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140ccc160
template <class Traits>
bool BSTScatterTableKernel<Traits>::BSTScatterTableKernel_SetAt_SceneChannel_NoOpPreviousValueFunctor(Entry* table, unsigned int hash, const Key& key, const Value& value, NoOpPreviousValueFunctor& functor)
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

// @f4-second-body 0x140cccb30
template <class Traits>
bool BSTScatterTableKernel<Traits>::BSTScatterTableKernel_SetAt_RadioManager_5(Entry* table, unsigned int hash, const Key& key, const Value& value, NoOpPreviousValueFunctor& functor)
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

    __forceinline void SetAtCh(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::BSTScatterTableKernel_SetAt_SceneChannel_NoOpPreviousValueFunctor(this->entries, hash, key, value, functor))
            BSTScatterTableBase_Rehash_uint_SceneChannel();
    }

    __forceinline void SetAtHd(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::BSTScatterTableKernel_SetAt_RadioManager_5(this->entries, hash, key, value, functor))
            BSTScatterTableBase_Rehash_Handles();
    }

    void BSTScatterTableBase_Rehash_uint_SceneChannel();
    void BSTScatterTableBase_Rehash_Handles();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> Traits;

    uint32_t GetSize() const { return table.size - table.freeCount; }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<Traits> table;
};

struct ReceiverData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    ObjectRefHandle hReceiver;
    uint32_t unk3c;
    BGSSoundOutput* pOutputModel;
};

struct SceneChannel {
    struct Handles {
        BSSoundHandle First;
        BSSoundHandle Second;
    };

    typedef BSTHashMap<ObjectRefHandle, Handles, BSTDefaultScatterTable> HandlesMap;

    HandlesMap handlesMap;
    ObjectRefHandle hPrimaryReceiver;
};

struct TransmitterData {
    typedef BSTHashMap<unsigned int, SceneChannel*, BSTDefaultScatterTable> ChannelMap;

    ChannelMap channels;
};

struct CollectActiveReceivers {
    CollectActiveReceivers(TransmitterData* apTransmitter, BSScrapArray<ReceiverData*>& arActive)
        : pTransmitter(apTransmitter), activeReceiversA(arActive) {}

    TransmitterData* pTransmitter;
    BSScrapArray<ReceiverData*>& activeReceiversA;
};

struct ActiveReceiverTable {
    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;

    uint32_t GetSize() const { return size - freeCount; }

    void BSTScatterTableBase_ForEachImpl_lambda_4eb2a017(const CollectActiveReceivers& arFunctor) const;
};

struct SceneChannelCache {
    SceneChannel* StaticObjectCache_SceneChannel_32_Acquire();
};

extern BSReadWriteLock RadioStateLock;
extern BSTHashMap<ObjectRefHandle, TransmitterData*, BSTDefaultScatterTable> TransmitterMap_2;
extern ActiveReceiverTable ReceiverMap_at_8;
extern SceneChannelCache SceneChannelCache_2;
extern ReceiverData* pPipboyReceiver;

namespace RadioManager {

// src: PC_PDB_2019 0x140cc2340
void RadioFile(unsigned int auiSceneID, TESObjectREFR& arTransmitterRef, BSSoundHandle& ahOutHandle, const BSResource::ID& arFile, const char* apDebugName)
{
    AutoMemContext memContext(47);
    ahOutHandle.Clear();
    BSAutoWriteLock lock(RadioStateLock);

    BSScrapArray<ReceiverData*> activeReceiversA(ReceiverMap_at_8.GetSize());
    ObjectRefHandle htransRef = arTransmitterRef.GetHandle();

    TransmitterData* ptransmitter = 0;
    TransmitterMap_2.GetAt(htransRef, ptransmitter);
    if (ptransmitter) {
        ReceiverMap_at_8.BSTScatterTableBase_ForEachImpl_lambda_4eb2a017(CollectActiveReceivers(ptransmitter, activeReceiversA));

        if (activeReceiversA.QSize() > 0) {
            SceneChannel* pchannel = 0;
            if (!ptransmitter->channels.GetAt(auiSceneID, pchannel)) {
                pchannel = SceneChannelCache_2.StaticObjectCache_SceneChannel_32_Acquire();
                ptransmitter->channels.table.SetAtCh(auiSceneID, pchannel);
            }

            for (BSScrapArray<ReceiverData*>::iterator it = activeReceiversA.begin(), end = activeReceiversA.end(); it != end; ++it) {
                SceneChannel::Handles receiverHandles;
                pchannel->handlesMap.GetAt((*it)->hReceiver, receiverHandles);

                if (receiverHandles.First.BSSoundHandle_IsValid())
                    receiverHandles.First.FadeOutAndRelease(BGSAudio::QRadioStaticAttackTimeMS());

                if (ahOutHandle.iSoundID == 0xffffffff) {
                    BSAudioManager_QInstance()->GetSoundHandleByFile(receiverHandles.First, arFile, 0x90, 0x80, apDebugName);
                    ahOutHandle = receiverHandles.First;
                    pchannel->hPrimaryReceiver = (*it)->hReceiver;
                } else {
                    BSAudioManager_QInstance()->GetSyncedPlaybackSoundHandle(receiverHandles.First, ahOutHandle, 0x90);
                }

                bool bpipboy = (*it == pPipboyReceiver);
                BGSSoundOutput* poutputModel;
                if (!bpipboy) {
                    ObjectRefHandle hrec = (*it)->hReceiver;
                    SetSoundPositionFromReceiver(receiverHandles.First, hrec);
                    poutputModel = (*it)->pOutputModel;
                } else {
                    poutputModel = BGSAudio_QPipboyVoiceOutputModel();
                }
                receiverHandles.First.SetOutputModel(poutputModel);

                BGSSoundCategory* pcategory = bpipboy ? BGSAudio_QPipboyRadioSoundCategory() : BGSAudio_QWorldRadioSoundCategory();
                receiverHandles.First.SetSoundCategory(pcategory, 0);
                receiverHandles.First.Play();

                pchannel->handlesMap.table.SetAtHd((*it)->hReceiver, receiverHandles);
            }
        }
    }
}

}
}   // namespace ns_RadioManager_RadioFile
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140cc3120  game/misc/RadioManager.cpp:2478
namespace ns_RadioManager_SetReceiverActive {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};



namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiSeed);
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return uiHandle == arHandle.uiHandle; }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};



// BSSoundHandle::GetSoundType (pdb name; the bool result is tested here).
bool BSSoundHandle_IsValid(BSSoundHandle* apHandle);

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

// Field names are guesses from their use; offsets are the real ones.
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    entry_type* GetAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey) const
    {
        entry_type* pFound = 0;
        if (apTable)
        {
            entry_type* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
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

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool GetAt(const key_type& aKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey.uiHandle, 0);
        entry_type* pEntry = BSTScatterTableKernel<Traits>::GetAt(pTable, uiHash, aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

namespace
{
    // Fields named uiUnknown are not used here; the other names are guesses from their use.
    struct ReceiverData
    {
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
        uint64_t uiUnknown18;  // meaning unknown
        uint64_t uiUnknown20;  // meaning unknown
        uint64_t uiUnknown28;  // meaning unknown
        BSSoundHandle staticSound;
        uint64_t uiUnknown38;  // meaning unknown
        uint64_t uiUnknown40;  // meaning unknown
        uint64_t uiUnknown48;  // meaning unknown
        uint64_t uiUnknown50;  // meaning unknown
        uint32_t uiUnknown58;  // meaning unknown
        bool bActive;
    };
}

// `anonymous namespace'::ReceiverData::SetTunedFreq
void ReceiverData_SetTunedFreq(ReceiverData* apReceiver, float afFreq);
// `anonymous namespace'::ReceiverData::RecalcTunedFreq
void ReceiverData_RecalcTunedFreq(ReceiverData* apReceiver);

typedef BSPointerHandle<TESObjectREFR> ReceiverHandle;

extern BSReadWriteLock RadioStateLock;   // RadioStateLock
// The receiver table of RadioManager.cpp (its real symbol name is unknown).
extern BSTDefaultScatterTable<ReceiverHandle, ReceiverData*> ReceiverMap_at_8;

namespace RadioManager
{
    bool SetReceiverActive(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahReceiverRef, bool abActive);
}

// src: PC_PDB_2019 0x140cc3120
bool RadioManager::SetReceiverActive(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahReceiverRef, bool abActive)
{
    AutoMemContext kContext(static_cast<MEM_CONTEXT>(47), false, 0, 0);
    ReceiverData* pReceiver = 0;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(RadioStateLock);

    if (ReceiverMap_at_8.GetAt(ahReceiverRef, pReceiver) && abActive != pReceiver->bActive)
    {
        pReceiver->bActive = abActive;
        if (abActive)
            ReceiverData_RecalcTunedFreq(pReceiver);
        else
        {
            if (BSSoundHandle_IsValid(&pReceiver->staticSound))
                pReceiver->staticSound.Release(false);
            ReceiverData_SetTunedFreq(pReceiver, 0.0f);
        }
    }
    return pReceiver != 0;
}
}   // namespace ns_RadioManager_SetReceiverActive

// @f4 0x140cc3260  game/misc/RadioManager.cpp:2506
namespace ns_RadioManager_SetReceiverVolume {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}



template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }

	uint32_t iHandle;
};


template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey.iHandle, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

// The per-receiver radio state: only the volume (+0x50) is known.
struct RadioReceiverData
{
	char pad00[0x50];
	float fVolume;   // 0x50
};

typedef BSPointerHandle<TESObjectREFR> ReceiverHandle;
typedef BSTScatterTableEntry<ReceiverHandle, RadioReceiverData*, BSTScatterTableDefaultKVStorage> ReceiverEntry;
typedef BSTScatterTableKernel<BSTScatterTableTraits<ReceiverHandle, RadioReceiverData*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<ReceiverHandle>, BSTScatterTableHeapAllocator<ReceiverEntry>, 8> > ReceiverKernel;

struct ReceiverMap
{
	unsigned __int64 uiPad00;
	ReceiverKernel kMap;   // 08
};

extern ReceiverMap ReceiverMap_2;
extern BSReadWriteLock RadioStateLock;   // RadioStateLock
extern const float real_3f800000;       // 1.0f

namespace RadioManager
{
	bool SetReceiverVolume(BSPointerHandle<TESObjectREFR> ahReceiverRef, float afVolume);
}

// src: PC_PDB_2019 0x140cc3260
bool RadioManager::SetReceiverVolume(BSPointerHandle<TESObjectREFR> ahReceiverRef, float afVolume)
{
	if (afVolume > real_3f800000)
		afVolume = real_3f800000;
	else if (!(afVolume >= 0.0f))
		afVolume = 0.0f;

	RadioReceiverData* pReceiver = 0;
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLocker(RadioStateLock);
	if (ReceiverMap_2.kMap.GetAt(ahReceiverRef, pReceiver))
		pReceiver->fVolume = afVolume;
	return pReceiver != 0;
}
}   // namespace ns_RadioManager_SetReceiverVolume

// @f4 0x140cc3340  game/misc/RadioManager.cpp:2524
namespace ns_RadioManager_SetReceiverFrequency {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}



template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }

	uint32_t iHandle;
};


template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey.iHandle, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

// src: PC_PDB_2019 (`anonymous namespace'::ReceiverData). The anonymous namespace's mangled
// name is unit-specific, so the two callees go by their placeholder names.
class ReceiverData
{
public:
	void SetCurrFreq(float afFrequency);   // SetCurrFreq
	void ReceiverData_RecalcTunedFreq();                    // RecalcTunedFreq

	char pad00[0x5c];
	bool bTuned;   // 5c
};

extern __declspec(thread) int etMemContextS;

struct AutoMemContext
{
	AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
	~AutoMemContext() { etMemContextS = iOld; }
	int iOld;
};

typedef BSPointerHandle<TESObjectREFR> ReceiverHandle;
typedef BSTScatterTableEntry<ReceiverHandle, ReceiverData*, BSTScatterTableDefaultKVStorage> ReceiverEntry;
typedef BSTScatterTableKernel<BSTScatterTableTraits<ReceiverHandle, ReceiverData*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<ReceiverHandle>, BSTScatterTableHeapAllocator<ReceiverEntry>, 8> > ReceiverKernel;

struct ReceiverMap
{
	unsigned __int64 uiPad00;
	ReceiverKernel kMap;   // 08
};

extern ReceiverMap ReceiverMap_2;
extern BSReadWriteLock RadioStateLock;   // RadioStateLock

namespace RadioManager
{
	bool SetReceiverFrequency(BSPointerHandle<TESObjectREFR> ahReceiverRef, float afFrequency);
}

// src: PC_PDB_2019 0x140cc3340
bool RadioManager::SetReceiverFrequency(BSPointerHandle<TESObjectREFR> ahReceiverRef, float afFrequency)
{
	AutoMemContext kMemContext(0x2f);
	ReceiverData* pReceiver = 0;
	BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLocker(RadioStateLock);
	if (ReceiverMap_2.kMap.GetAt(ahReceiverRef, pReceiver))
	{
		pReceiver->SetCurrFreq(afFrequency);
		if (pReceiver->bTuned)
			pReceiver->ReceiverData_RecalcTunedFreq();
	}
	return pReceiver != 0;
}
}   // namespace ns_RadioManager_SetReceiverFrequency

// @f4 0x140cc3450  game/misc/RadioManager.cpp:2229
namespace ns_RadioManager_Update {
enum MEM_CONTEXT { kAudioContext = 47 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};



namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

struct ReceiverData;
struct ReceiverEntry {
    uint32_t handle;
    ReceiverData* value;
    ReceiverEntry* next;
};

struct ReceiverTable {
    class const_iterator {
    public:
        const_iterator(const ReceiverEntry* entries, unsigned capacity, bool atEnd)
            : current(nullptr), limit(nullptr)
        {
            if (entries) {
                limit = entries + capacity;
                if (atEnd) {
                    current = limit;
                } else {
                    current = entries;
                    const ReceiverEntry* link = nullptr;
                    while (!link && current < limit) {
                        link = current->next;
                        if (!link)
                            ++current;
                    }
                }
            }
        }

        bool operator!=(const const_iterator& rhs) const { return current != rhs.current; }
        const ReceiverEntry* operator->() const { return current; }
        const_iterator& operator++()
        {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }

    private:
        const ReceiverEntry* current;
        const ReceiverEntry* limit;
    };

    const_iterator begin() const { return const_iterator(entries, size, false); }
    const_iterator end() const { return const_iterator(entries, size, true); }

    unsigned allocatorPadding;
    unsigned size;
    unsigned freeCount;
    unsigned lastFree;
    const ReceiverEntry* terminator;
    void* allocator;
    ReceiverEntry* entries;
};

struct TransmitterUpdate {};

struct ReceiverUpdate {
    const float& elapsed;

    BSContainer::ForEachResult RadioManager_lambda_d5b93287_operator_call(const TransmitterUpdate&, ReceiverData* receiver) const;
};

struct TransmitterTable {
    BSContainer::ForEachResult BSTScatterTableBase_ForEachImpl_lambda_298336ac(const TransmitterUpdate& update);
};

extern "C" BSReadWriteLock RadioStateLock;
extern "C" float appTimer_fDelta;
extern "C" uint32_t uiPathSearchesThisFrame;
extern "C" ReceiverTable ReceiverMap_at_8;
extern "C" TransmitterTable TransmitterMap_at_8;
extern "C" bool bFirstUpdate;

namespace RadioManager {
// src: PC_PDB_2019 0x140cc3450
void Update()
{
    AutoMemContext memoryContext(kAudioContext);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(RadioStateLock);
    const float fdelta = appTimer_fDelta;
    uiPathSearchesThisFrame = 0;
    const ReceiverUpdate receiverUpdate = {fdelta};
    const TransmitterUpdate transmitterUpdate;

    ReceiverTable::const_iterator entry = ReceiverMap_at_8.begin();
    const ReceiverTable::const_iterator end = ReceiverMap_at_8.end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; entry != end && result == BSContainer::kContinue; ++entry)
        result = receiverUpdate.RadioManager_lambda_d5b93287_operator_call(transmitterUpdate, entry->value);

    TransmitterMap_at_8.BSTScatterTableBase_ForEachImpl_lambda_298336ac(transmitterUpdate);
    bFirstUpdate = false;
}
}
}   // namespace ns_RadioManager_Update

// @f4 0x140cc57a0  game/misc/RadioManager.cpp:600
namespace ns_UpdateInteriorReception {




template <class T, class Alloc, int N>
class BSTObjectArena : public BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArena()
        : pHead(0)
        , ppTail(&pHead)
        , unk18(0)
        , unk20(0)
        , unk28(0)
        , unk30(0)
        , uiCount(0)
    {}
    ~BSTObjectArena();

    void* pHead;
    void** ppTail;
    void* unk18;
    long long unk20;
    long long unk28;
    void* unk30;
    unsigned int uiCount;
};

class TESObjectCELL {
public:
    char unk00[0x40];
    unsigned char flags40;

    void BuildTeleportDoorList(BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& list);
};

struct ArenaWrapper {
    BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>* list;
};

extern void* pPipboyReceiver;
extern BSReadWriteLock RadioStateLock;
extern char TransmitterMap_at_8;
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_2b1b7881(void* target, ArenaWrapper* wrapper);

void UpdateInteriorReception(TESObjectCELL* cell) {
    if ((cell->flags40 & 1) == 0 || !pPipboyReceiver) {
        return;
    }

    BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> doorRefs;
    cell->BuildTeleportDoorList(doorRefs);
    RadioStateLock.LockForWrite();
    ArenaWrapper wrapper;
    wrapper.list = &doorRefs;
    BSTScatterTableBase_ForEachImpl_lambda_2b1b7881(&TransmitterMap_at_8, &wrapper);
    RadioStateLock.UnlockWrite();
}
}   // namespace ns_UpdateInteriorReception

// @f4 0x140cc5860  game/misc/RadioManager.cpp:607
namespace ns_RadioManager_lambda_2b1b7881_operator_call {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

struct RADIO_DATA {
    RADIO_DATA() : fFrequency(0), fUnk04(0), fRange(0), bIgnoreDistanceCheck(false) {}

    float fFrequency;
    float fUnk04;
    float fRange;
    bool bIgnoreDistanceCheck;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetTransmitterData(RADIO_DATA& arData) const;
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
};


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


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index)
            smartPointer = 0;
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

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

// @f4-second-body 0x140ccc570
template <class Traits>
template <class F>
inline bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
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
    void Rehash(); // Rehash
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};


typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace BGSAudio {
float QPipboyRadioMinFrequency(); // QPipboyRadioMinFrequency
float QPipboyRadioMaxFrequency(); // QPipboyRadioMaxFrequency
}

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}


template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    class const_iterator {
    public:
        const_iterator(const T* apElement, const Page* apPage) : pElement(apElement), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pElement != arOther.pElement; }
        const T& operator*() const { return *pElement; }
        const_iterator& operator++()
        {
            ++pElement;
            if (reinterpret_cast<const char*>(pElement) >= pPage->data + sizeof(pPage->data)) {
                pPage = pPage->pNext;
                if (pPage)
                    pElement = reinterpret_cast<const T*>(pPage->data);
            }
            return *this;
        }

        const T* pElement;
        const Page* pPage;
    };

    const T* EndPos() const
    {
        const char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->data + sizeof(pCurr->data)) {
            Page* pNext = pCurr->pNext;
            if (pNext)
                pPos = pNext->data;
        }
        return reinterpret_cast<const T*>(pPos);
    }
    const_iterator end() const { return const_iterator(EndPos(), 0); }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int uiSize;
};

typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> ReceiverArena;

float RadioPathSearch(TESObjectREFR& arTransmitter, TESObjectREFR& arReceiver, float afRange); // RadioPathSearch

namespace {
struct RangeInfo {
    uint8_t unk00[0x3f];
    bool bInRange;
};
}

namespace A0xa30a2e76 {
struct TransmitterData;

struct ReceiverData {
    BSTHashMap<ObjectRefHandle, RangeInfo*, BSTDefaultScatterTable> map;
};

struct RangeInfoCache {
    RangeInfo* StaticObjectCache_RangeInfo_256_Acquire(); // Acquire
};
}

extern A0xa30a2e76::ReceiverData* pPipboyReceiver; // pPipboyReceiver
extern A0xa30a2e76::RangeInfoCache RangeInfoCache_2; // RangeInfoCache

namespace {

// the receiver range visitor of RadioManager (a lambda capturing the receivers)
struct RangeVisitor {
    BSContainer::ForEachResult RadioManager_lambda_2b1b7881_operator_call(ObjectRefHandle& ahTransRef, A0xa30a2e76::TransmitterData* __formal) const;

    ReceiverArena& rReceivers;
};

// src: PC_PDB_2019 0x140cc5860
BSContainer::ForEachResult RangeVisitor::RadioManager_lambda_2b1b7881_operator_call(ObjectRefHandle& ahTransRef, A0xa30a2e76::TransmitterData* __formal) const
{
    NiPointer<TESObjectREFR> sptrans;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahTransRef, sptrans);
    RADIO_DATA radioData;
    if (sptrans) {
        bool bhasData = false;
        {
            NiPointer<TESObjectREFR> sptransRef;
            ObjectRefHandle htransRef(ahTransRef);
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htransRef, sptransRef);
            if (sptransRef)
                bhasData = sptransRef->GetTransmitterData(radioData);
        }
        if (bhasData && !radioData.bIgnoreDistanceCheck) {
            float ffrequency = radioData.fFrequency;
            if (ffrequency >= BGSAudio::QPipboyRadioMinFrequency() && !(ffrequency > BGSAudio::QPipboyRadioMaxFrequency())) {
                bool binRange = false;
                for (TESObjectREFR* preceiver : rReceivers) {
                    if (!preceiver->IsDisabled() && !(RadioPathSearch(*sptrans, *preceiver, radioData.fRange) > radioData.fRange)) {
                        binRange = true;
                        break;
                    }
                }
                RangeInfo* prangeInfo;
                if (!pPipboyReceiver->map.GetAt(ahTransRef, prangeInfo)) {
                    prangeInfo = RangeInfoCache_2.StaticObjectCache_RangeInfo_256_Acquire();
                    pPipboyReceiver->map.SetAt(ahTransRef, prangeInfo);
                }
                prangeInfo->bInRange = binRange;
            }
        }
    }
    return BSContainer::kContinue;
}

}
}   // namespace ns_RadioManager_lambda_2b1b7881_operator_call

// @f4 0x140cc5ba0  game/misc/RadioManager.cpp:677
namespace ns_RadioManager_lambda_a048067f_operator_call {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

struct RADIO_DATA {
    RADIO_DATA() : fFrequency(0), fUnk04(0), fMaxWeakSignalRange(0), bIgnoreDistanceCheck(false) {}

    float fFrequency;
    float fUnk04;
    uint32_t fMaxWeakSignalRange;
    bool bIgnoreDistanceCheck;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetTransmitterData(RADIO_DATA& arData) const;
};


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


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index)
            smartPointer = 0;
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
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

namespace BGSAudio {
float QPipboyRadioMinFrequency(); // QPipboyRadioMinFrequency
float QPipboyRadioMaxFrequency(); // QPipboyRadioMaxFrequency
}

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace A0xa30a2e76 {
struct TransmitterData {
    uint8_t unk00[0x34];
    ObjectRefHandle unk34;
    uint8_t unk38[0x06];
    bool bDetected;
};

struct RangeInfo {
    uint8_t unk00[0x3c];
    bool bDetected;
};

struct ReceiverSlot {
    uint8_t unk00[0x20];
    uint32_t unk20;
    uint8_t unk24[0x0c];
    uint32_t unk30;
};

struct ReceiverData {
    RangeInfo* UpdateRangeInfo(ObjectRefHandle ahTransRef, const RADIO_DATA& arRadioData, ObjectRefHandle ahSource, ReceiverSlot* apSlot); // UpdateRangeInfo

    BSTHashMap<ObjectRefHandle, ReceiverSlot*, BSTDefaultScatterTable> map;
};

void AddDetectedTransmitter(TransmitterData* apTransData); // AddDetectedTransmitter
}

extern uint32_t uiPathSearchesThisFrame; // uiPathSearchesThisFrame
extern A0xa30a2e76::ReceiverData* pPipboyReceiver; // pPipboyReceiver

namespace {

// the transmitter visitor of RadioManager (a lambda without captures)
struct TransmitterVisitor {
    BSContainer::ForEachResult RadioManager_lambda_a048067f_operator_call(const ObjectRefHandle& ahTransRef, A0xa30a2e76::TransmitterData* apTransData) const;
};

// src: PC_PDB_2019 0x140cc5ba0
BSContainer::ForEachResult TransmitterVisitor::RadioManager_lambda_a048067f_operator_call(const ObjectRefHandle& ahTransRef, A0xa30a2e76::TransmitterData* apTransData) const
{
    uiPathSearchesThisFrame = 0;
    RADIO_DATA radioData;
    bool bhasData = false;
    {
        NiPointer<TESObjectREFR> sptransRef;
        ObjectRefHandle htransRef(ahTransRef);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htransRef, sptransRef);
        if (sptransRef)
            bhasData = sptransRef->GetTransmitterData(radioData);
    }
    if (bhasData) {
        float ffrequency = radioData.fFrequency;
        if (ffrequency >= BGSAudio::QPipboyRadioMinFrequency() && !(ffrequency > BGSAudio::QPipboyRadioMaxFrequency())) {
            A0xa30a2e76::ReceiverData* preceiver = pPipboyReceiver;
            A0xa30a2e76::ReceiverSlot* pslot = 0;
            if (preceiver->map.GetAt(ahTransRef, pslot)) {
                pslot->unk30 = 0;
                pslot->unk20 = 0;
            }
            if (pPipboyReceiver->UpdateRangeInfo(ahTransRef, radioData, apTransData->unk34, pslot)->bDetected) {
                apTransData->bDetected = true;
                A0xa30a2e76::AddDetectedTransmitter(apTransData);
            }
        }
    }
    return BSContainer::kContinue;
}

}
}   // namespace ns_RadioManager_lambda_a048067f_operator_call

// @f4 0x140cc6560  game/misc/RadioManager.cpp:1240
#pragma push_macro("BSSPINLOCK_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_RequestDeferredTeleportDoorDistance {
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS


// src: PC_PDB_2019 (reference counting kept in the object itself)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static __forceinline void Acquire(T* object) { object->IncRef(); }
    static __forceinline void Release(T* object) { if (object->DecRef() == 0) object->DeleteThis(); }
};

// src: PC_PDB_2019 (8 bytes: pPtr)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    explicit BSTSmartPointer(T* object) : pPtr(object) { if (pPtr) RefManager<T>::Acquire(pPtr); }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefManager>& other) : pPtr(other.pPtr) { if (pPtr) RefManager<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { T* object = pPtr; if (object) RefManager<T>::Release(object); }
    __forceinline BSTSmartPointer& operator=(T* object)
    {
        T* old = pPtr;
        if (object != old)
        {
            if (object)
                RefManager<T>::Acquire(object);
            pPtr = object;
            if (old)
                RefManager<T>::Release(old);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (4 bytes)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0) {}
    __forceinline long IncRef() { return _InterlockedIncrement(&refCount); }
    __forceinline long DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// src: PC_PDB_2019 (0x30 bytes)
class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& other);             // 0x142488de0
    ~BSPathingLocation();                                          // 0x1424891c0
    BSPathingLocation& operator=(const BSPathingLocation& other);  // 0x1424891f0

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const TESObjectREFR* refr);  // 0x140768620
};


// src: PDB 1.10.155
struct BSPathingStart
{
    __forceinline void SetLocation(const BSPathingLocation& location)
    {
        const unsigned char clientData = Location.uiClientData;
        Location = location;
        Location.uiClientData = clientData;
    }

    BSPathingLocation Location;
    float Tangent;
};

// src: PDB 1.10.155
struct BSPathingGoal
{
    __forceinline void SetLocation(const BSPathingLocation& location)
    {
        const unsigned char clientData = Location.uiClientData;
        Location = location;
        Location.uiClientData = clientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// src: PDB 1.10.155
struct BSPathingActorAttributes
{
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSPathingLockData* spLockData;
    __forceinline void ClearFlags(unsigned int mask) { uiData &= ~mask; }
    __forceinline void SetFlags(unsigned int mask) { uiData |= mask; }
    unsigned int uiData;
    unsigned char ucTraversalFlags;
};

// src: PDB 1.10.155
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    __forceinline long IncRef() { return _InterlockedIncrement(&refCount); }
    __forceinline long DecRef() { return _InterlockedDecrement(&refCount); }
    __forceinline void DeleteThis() { delete this; }
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    long refCount;
    BSPathingStart Start;
    BSPathingGoal Goal;
    unsigned char pad98[0x28];
    BSPathingActorAttributes ActorAttributes;
};

// src: PDB 1.10.155 (0x190 bytes)
class QuestPathingRequest : public BSPathingRequest
{
public:
    QuestPathingRequest();                                                                             // 0x140288920
    virtual ~QuestPathingRequest();
    void SetFallbackStartAndEnd(BSPathingLocation& start, BSPathingLocation& end);          // 0x140288a60

    unsigned char padE0[0xb0];
};

// src: PDB 1.10.155 (heap allocator with inline elements)
struct PathingMessageAllocator
{
    PathingMessageAllocator() : capacity(0x80000000) {}

    unsigned int capacity;
    void* local[3];
};

// src: PDB 1.10.155
struct PathingMessageArray : public PathingMessageAllocator, public BSTArrayBase
{
};

class BSActorPathingMessageQueue;
void BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue* queue, int flags);

// src: PDB 1.10.155 (0x38 bytes)
class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    __forceinline BSActorPathingMessageQueue() {}
    __forceinline void DeleteThis() { BSActorPathingMessageQueue_scalar_deleting_dtor(this, 1); }  // the scalar deleting destructor
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    PathingMessageArray messages;
    BSSpinLock messagesLock;
};

class BSPathManager
{
public:
    BSPathManager();                                                                                    // 0x1424a4830
    bool BuildPath(const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSActorPathingMessageQueue>& queue, bool background);  // 0x1424a4ab0
};

// src: PDB 1.10.155
struct RangeInfo
{
    NiPoint3 LastTransLoc;
    NiPoint3 LastRcvrLoc;
    BSTSmartPointer<BSActorPathingMessageQueue> spPathMessageQueue;
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern unsigned char BSPathManager_QInstance_instance[];
extern unsigned int BSPathManager_QInstance_local_static_guard;
void BSPathManager_ctor(void* instance);
void atexit_BSPathManager_QInstance_instance();
int atexit_atonexit(void (*fn)());

// Q14: the first-use guard is written out; the function static, its guard and its exit destructor have no names in the shared map.
static __forceinline BSPathManager& PathManager()
{
    if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard |= 1;
        BSPathManager_ctor(BSPathManager_QInstance_instance);
        atexit_atonexit(&atexit_BSPathManager_QInstance_instance);
    }
    return *reinterpret_cast<BSPathManager*>(BSPathManager_QInstance_instance);
}

// src: PC_PDB_2019 0x140cc6560
void RequestDeferredTeleportDoorDistance(const TESObjectREFR& arTransmitter, const TESObjectREFR& arReceiver, RangeInfo* apCurrRange)
{
    if (apCurrRange && !apCurrRange->spPathMessageQueue.pPtr)
    {
        BSPathingLocation transmitterPathingLoc(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(&arTransmitter));
        BSPathingLocation receiverPathingLoc(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(&arReceiver));

        apCurrRange->spPathMessageQueue = new BSActorPathingMessageQueue;

        BSTSmartPointer<QuestPathingRequest> spRequest(new QuestPathingRequest);
        spRequest->ActorAttributes.ClearFlags(8);
        spRequest->ActorAttributes.SetFlags(4);
        spRequest->Start.SetLocation(transmitterPathingLoc);
        spRequest->Goal.SetLocation(receiverPathingLoc);

        const TESObjectREFR* pReceiverMarker = arReceiver.GetWorldLocationMarkerRef();
        const TESObjectREFR* pTransmitterMarker = arTransmitter.GetWorldLocationMarkerRef();
        if (pReceiverMarker || pTransmitterMarker)
        {
            BSPathingLocation altReceiverPathingLoc(pReceiverMarker ? BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pReceiverMarker) : receiverPathingLoc);
            BSPathingLocation altTransmitterPathingLoc(pTransmitterMarker ? BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pTransmitterMarker) : transmitterPathingLoc);
            spRequest->SetFallbackStartAndEnd(altTransmitterPathingLoc, altReceiverPathingLoc);
        }

        PathManager().BuildPath(spRequest, apCurrRange->spPathMessageQueue, true);
    }
}
}   // namespace ns_RequestDeferredTeleportDoorDistance
#pragma pop_macro("BSSPINLOCK_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140cc68b0  game/misc/RadioManager.cpp:1289
namespace ns_CheckForDeferredTeleportDoorDistanceResults {

struct ReceiverData;

struct PipboyRadioFlagHolder
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint8_t uiFlags;
};

struct PipboyRadioManager
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0;
    PipboyRadioFlagHolder* pHolder;
};

class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
public:
    void Deallocate(void* apMemory, bool abAligned);
    friend inline void FreeGameMemory(void* apMemory);
};

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern float fRadioPathSearchInterval_uValue_str;
extern float fRadioPathSearchFailTimeMult_uValue_str;
extern float real_3f800000;
extern ReceiverData* pPipboyReceiver;
extern PipboyRadioManager* pPlayer_2;

inline void FreeGameMemory(void* apMemory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Deallocate(apMemory, false);
}


class BSPathingRequest
{
public:
    virtual void DeleteThis(unsigned int flags);

    volatile long uiRefCount;
    uint32_t pad0c;
    uint64_t unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    TeleportPath Path;

    inline void IncRef()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    inline void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }
};

class BSPathingSolution
{
public:
    volatile long uiRefCount;

    ~BSPathingSolution();

    inline void IncRef()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    inline void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
        {
            this->~BSPathingSolution();
            FreeGameMemory(this);
        }
    }
};

class BSActorPathingMessageQueue;
void* BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue* apQueue, unsigned int auiFlags);

class BSActorPathingMessage;

class BSActorPathingMessageQueue
{
public:
    volatile long uiRefCount;

    bool TryPop(BSActorPathingMessage& arMessage);

    inline void IncRef()
    {
        _InterlockedIncrement(&uiRefCount);
    }

    inline void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            BSActorPathingMessageQueue_scalar_deleting_dtor(this, 1);
    }
};

template <class T>
class BSTSmartPointer
{
public:
    T* pObject;

    inline BSTSmartPointer() : pObject(0) {}
    inline BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    inline BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    inline ~BSTSmartPointer()
    {
        if (pObject)
            pObject->DecRef();
    }

    inline BSTSmartPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            T* pOld = pObject;
            if (apObject)
                apObject->IncRef();
            pObject = apObject;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }

    inline T* operator->() const { return pObject; }
    inline operator T*() const { return pObject; }
};

class BSActorPathingMessage
{
public:
    uint32_t eType;
    uint32_t pad04;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;

    BSActorPathingMessage();
    inline ~BSActorPathingMessage() {}
};

struct RangeInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSTSmartPointer<BSActorPathingMessageQueue> spQueue;
    uint64_t unk20;
    float fDistance;
    float fSignalLevel;
    float fTimer;
    uint32_t BestRange;
    uint32_t BestSignalLevel;
    uint16_t unk3c;
    bool bInRange;
    bool bPrevInRange;
};

float CalcSignalLevel(float afDistance, float afMinRange, float afMaxRange);

// src: PC_PDB_2019 0x140cc68b0
bool CheckForDeferredTeleportDoorDistanceResults(const ReceiverData* const apReceiverDataC, const RADIO_DATA& arRadioData, RangeInfo* apCurrRange)
{
    bool bResult = false;
    if (apCurrRange && apCurrRange->spQueue)
    {
        BSActorPathingMessage resultMsg;
        if (apCurrRange->spQueue->TryPop(resultMsg))
        {
            apCurrRange->fTimer = fRadioPathSearchInterval_uValue_str;
            BSTSmartPointer<BSPathingRequest> spRequest(resultMsg.spRequest);
            if (resultMsg.eType == 0 && spRequest)
            {
                float fDist = spRequest->Path.ComputeLength();
                if (apReceiverDataC == pPipboyReceiver)
                {
                    PipboyRadioManager* pMgr = pPlayer_2;
                    if (pMgr && pMgr->pHolder && (pMgr->pHolder->uiFlags & 1))
                    {
                        if (apCurrRange->bPrevInRange && fDist > arRadioData.fMaxWeakSignalRange)
                        {
                            fDist = arRadioData.fMaxWeakSignalRange - real_3f800000;
                        }
                        else if (!apCurrRange->bPrevInRange && !(fDist > arRadioData.fMaxWeakSignalRange))
                        {
                            fDist = arRadioData.fMaxWeakSignalRange + real_3f800000;
                        }
                    }
                }
                apCurrRange->fDistance = fDist;
                apCurrRange->fSignalLevel = CalcSignalLevel(fDist, arRadioData.fMinWeakSignalRange, arRadioData.fMaxWeakSignalRange);
                bResult = true;
                apCurrRange->bInRange = !(fDist > arRadioData.fMaxWeakSignalRange);
            }
            else
            {
                apCurrRange->fTimer *= fRadioPathSearchFailTimeMult_uValue_str;
            }

            spRequest = 0;
            resultMsg.spRequest = 0;
            resultMsg.spSolution = 0;
            apCurrRange->spQueue = 0;
        }
    }
    return bResult;
}
}   // namespace ns_CheckForDeferredTeleportDoorDistanceResults

// @f4 0x140ccadc0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5013f851 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCountAndHandle)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int uiRefCountAndHandle;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCountAndHandle)); }
    void DecRefCount() { BSHandleRefObject::DecRefCount(); }
};


template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};
struct BSHandleEntry
{
    unsigned int uiFlags;
    BSHandleRefObject* pObject;
};
// The handle manager's entry table.
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiHandle = arHandle.kHandle.uiHandle;
        if (uiHandle)
        {
            const unsigned int uiIndex = uiHandle & 0x1fffff;
            const unsigned int uiAge = uiHandle & 0x3e00000;
            BSHandleEntry& kEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = kEntry.pObject ? static_cast<T*>(kEntry.pObject) : 0;
            if (!((kEntry.uiFlags >> 26) & 1) || (kEntry.uiFlags & 0x3e00000) != uiAge ||
                (arSmartPointer->uiRefCountAndHandle >> 11) != uiIndex)
            {
                arHandle.kHandle.uiHandle = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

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
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    Key kKey;
    BSTScatterTableEntry* pNext;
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

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey);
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

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>, Allocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> table_traits;
};

// The scatter table sits at +8 (two empty bases before it).
template <class Traits>
class BSTSetBase : public BSTScatterTableDefaultHashPolicy<typename Traits::key_type>, public BSTSetKeyValuePolicy,
                   public BSTScatterTableBase<typename Traits::table_traits>
{
public:
    typedef BSTScatterTableBase<typename Traits::table_traits> table_type;

    // Adapts a key-only functor for ForEachImpl.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        BSContainer::ForEachResult operator()(const typename Traits::key_type& arKey) const { return (*pFunctor)(arKey); }
        const F* pFunctor;
    };

    template <class F>
    __forceinline void ForEach(const F& arFunctor) const
    {
        SetForEachConstShimFunctor<F> kShim = {&arFunctor};
        this->ForEachImpl(kShim);
    }
};

void RegisterRadioTransmitterImpl(TESObjectREFR& arRef, unsigned int auiFrequency, TESObjectREFR* apRadio, bool abForce);

// The lambda passed to ForEach (captures the radio): register every transmitter that still exists.
struct RegisterTransmitterFunctor
{
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& arhRef) const
    {
        BSPointerHandle<TESObjectREFR> hRef = arhRef;
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
        if (spRef)
            RegisterRadioTransmitterImpl(*spRef, 0, pRadio, false);
        return BSContainer::kContinue;
    }
    TESObjectREFR* pRadio;
};

typedef BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR>, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > TransmitterSet;

// BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<...>::SetForEachConstShimFunctor<lambda> >; a lambda type cannot be
// named in a matching symbol, so the instantiation is written out here.
// src: PC_PDB_2019 0x140ccadc0
void BSTScatterTableBase_ForEachImpl_lambda_5013f851(const TransmitterSet::table_type* apTable, const TransmitterSet::SetForEachConstShimFunctor<RegisterTransmitterFunctor>& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5013f851
