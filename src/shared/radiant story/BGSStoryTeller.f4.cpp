// Functions of shared/radiant story/BGSStoryTeller in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include <string.h>
#include "BSSimpleList.h"
#include <intrin.h>
#include "shared/QUEST_DATA.h"
#include "BSTSingletonImplicit.h"
#include "shared/BSTArrayIterator.h"
#include "TESObjectREFR.h"
#include "TESFileContainer.h"
#include "shared/HandleManager.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/TESCondition.h"
#include "types/BGSStoryEvent.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/DialogueItem.h"
#include "types/TESConditionItem.h"

// @f4 0x1407f8d40  shared/radiant story/BGSStoryTeller.cpp:102
namespace ns_BGSStoryTeller_AddStoryEvent {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& arItem);
};


// How the story manager registered an event type.
class BGSRegisteredStoryEvent {
public:
    unsigned char unknown0[0x20];
    bool bImmediate;   // 0x20: handled right away rather than queued
};

class BGSStoryEventManager {
public:
    const BGSRegisteredStoryEvent* GetEventData(unsigned int auiIndex) const;
};


class BGSStoryTeller {
public:
    void AddStoryEvent(const BGSStoryEvent& aStoryEvent);

    unsigned char unknown0[0x10];
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> ImmediateEventsA;    // 0x10
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> StoryEventQueueA;    // 0x28
};

// src: PC_PDB_2019 0x1407f8d40
// Queues a story event, or files it with the immediate events when its type is handled immediately; allocations go
// under memory context 108.
void BGSStoryTeller::AddStoryEvent(const BGSStoryEvent& aStoryEvent)
{
    MemoryContextScope kContext(108);
    const unsigned int uiIndex = aStoryEvent.uiIndex;
    const BGSRegisteredStoryEvent* pEventData = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventData(uiIndex);
    if (pEventData && pEventData->bImmediate)
        ImmediateEventsA.Add(aStoryEvent);
    else
        StoryEventQueueA.Add(aStoryEvent);
}
}   // namespace ns_BGSStoryTeller_AddStoryEvent

// @f4 0x1407f9570  shared/radiant story/BGSStoryTeller.cpp:337
namespace ns_BGSStoryTeller_BeginShutDownQuest {
class TESQuest;

struct QuestArr : public BSTArrayHeapAllocator, public BSTArrayBase {
    TESQuest** Elements() const {
        return reinterpret_cast<TESQuest**>(data);
    }
    uint32_t Find(TESQuest* item) const {
        uint32_t found = 0xffffffffu;
        for (uint32_t i = 0; i < size && found == 0xffffffffu; ++i) {
            if (Elements()[i] == item) {
                found = i;
            }
        }
        return found;
    }
    void RemoveFast(uint32_t idx) {
        uint32_t rem = size - idx - 1;
        uint32_t n = (rem < 1) ? rem : 1;
        MoveItems(data, idx, size - n, n, sizeof(TESQuest*));
        --size;
    }
};

class BGSStoryTeller {
public:
    uint8_t unk00[0x40];
    QuestArr QueuedStartQuestsA;
    QuestArr RunningQuestsA;

    void BeginShutDownQuest(TESQuest* apQuest);
};

extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" BSSpinLock QuestArrayLock;
extern "C" void BGSStoryTeller_ShutDownQuestHelper(BGSStoryTeller* self, TESQuest* quest);
extern "C" void BSTArray_TESQuest_BSTArrayHeapAllocator_RemoveFast_uint(QuestArr* arr, uint32_t idx, uint32_t count);

struct AutoMemContext {
    explicit AutoMemContext(uint32_t id) : prev(etMemContextS) {
        etMemContextS = id;
    }
    ~AutoMemContext() {
        etMemContextS = prev;
    }
    uint32_t prev;
};

// src: PC_PDB_2019 0x1407f9570
void BGSStoryTeller::BeginShutDownQuest(TESQuest* apQuest) {
    AutoMemContext ctx(0x6c);
    if (apQuest) {
        QuestArrayLock.Lock();
        BGSStoryTeller_ShutDownQuestHelper(this, apQuest);
        uint32_t found = RunningQuestsA.Find(apQuest);
        if (found != 0xffffffffu) {
            RunningQuestsA.RemoveFast(found);
        } else {
            QuestArr* q = &QueuedStartQuestsA;
            uint32_t found2 = q->Find(apQuest);
            if (found2 != 0xffffffffu) {
                BSTArray_TESQuest_BSTArrayHeapAllocator_RemoveFast_uint(q, found2, 1);
            }
        }
        QuestArrayLock.Unlock();
    }
}
}   // namespace ns_BGSStoryTeller_BeginShutDownQuest

// @f4 0x1407f96d0  shared/radiant story/BGSStoryTeller.cpp:553
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSStoryTeller_UpdateRunningQuests {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSJobs {
class JobList;
}
class QueuedPromoteQuestTask;

class TESQuest : public TESForm {
public:
  char questState[0xf0 - sizeof(TESForm)];
  QUEST_DATA data;
  char stageData[0x2d0 - 0xf8];
  // Only the pointer inside the task reference is tested here.
  QueuedPromoteQuestTask *spPromoteTask;
  void AddQuestUpdateJob(BSJobs::JobList &);
  void UpdateQuest();
  bool IsSafeToFreeInfos();
  void FreeAllChildData(bool);
  void ClearAliases();
  void RunStartUpStage();
  void StartEnabledScenes();
  bool HasFlag(unsigned bit) const { return (data.usFlags >> bit) & 1; }
  bool IsRunning() const { return HasFlag(0); }
};
extern bool TESQuest_HasHellos(TESQuest *);
extern bool TESQuest_HasGreetings(TESQuest *);
extern void TESObjectREFR_Events_SendQuestInit(unsigned);
extern void TESObjectREFR_Events_SendQuestStartStop(unsigned, bool, bool);
extern BSSpinLock QuestArrayLock;
extern __declspec(thread) unsigned etMemContextS;
struct QuestMemoryScope {
  unsigned previous;
  QuestMemoryScope() : previous(etMemContextS) { etMemContextS = 0x6c; }
  ~QuestMemoryScope() { etMemContextS = previous; }
};
enum VisitAction { Stop, Continue };
struct QuestArray : BSTArrayHeapAllocator, BSTArrayBase {
  TESQuest **items() const { return static_cast<TESQuest **>(data); }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  class Iterator : public IteratorBase {
  public:
    TESQuest **current;
    Iterator(const QuestArray &array, unsigned index) {
      if (!array.size)
        current = 0;
      else
        current = array.items() + index;
    }
    Iterator(TESQuest **p) : current(p) {}
    Iterator(const Iterator &it) : current(it.current) {}

    Iterator &operator++() {
      ++current;
      return *this;
    }
    TESQuest *&operator*() const { return *current; }
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
  };
  Iterator begin() const {
    TESQuest **first;
    if (!size)
      first = 0;
    else
      first = items();
    return Iterator(first);
  }
  Iterator end() const { return Iterator(!size ? 0 : items() + size); }
  __forceinline Iterator erase(Iterator where) {
    unsigned index = static_cast<unsigned>(where.current - items());
    unsigned remaining = size - index - 1;
    unsigned count = remaining < 1 ? remaining : 1;
    MoveItems(data, index, size - count, count, sizeof(TESQuest *));
    --size;
    return Iterator(*this, index);
  }
  __forceinline void push(TESQuest *const &value) {
    unsigned index;
    {
      const unsigned allocSize = capacity;
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      index = AddUninitialized(functor, allocSize, sizeof(value));
    }
    if (index != ~0u) {
      TESQuest **out = items() + index;
      if (out)
        *out = value;
    }
  }
  template <class Visitor>
  __forceinline void ConditionalRemove(const Visitor &visit) {
    VisitAction action = Continue;
    Iterator it = begin();
    while (it != end() && action == Continue) {
      bool remove = false;
      action = visit(*it, remove);
      if (remove)
        it = erase(it);
      else
        ++it;
    }
  }
  void clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
struct StoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {};
class BGSStoryTeller {
public:
  void *eventSink, *singleton;
  StoryEventArray ImmediateEventsA, StoryEventQueueA;
  QuestArray QueuedStartQuestsA, RunningQuestsA, QueuedStopQuestsA,
      InfoClearQuestsA, HelloTopicQuestsA, GreetingTopicQuestsA;
  void UpdateRunningQuests(BSJobs::JobList *apJobList);

  struct StartQueued {
    BGSStoryTeller *owner;
    bool &bqueststatechange;
    __forceinline VisitAction operator()(TESQuest *&quest, bool &remove) const {
      remove = !quest->IsRunning();
      if (remove) {
        owner->ShutDownQuestHelper(*quest);
      } else {
        if (!quest->HasFlag(7) && !quest->spPromoteTask) {
          TESObjectREFR_Events_SendQuestInit(quest->GetFormID());
          quest->data.usFlags |= 0x80;
          quest->RunStartUpStage();
        }
        if (quest->HasFlag(7) && !owner->IsQuestWaitingOnStage(*quest)) {
          remove = bqueststatechange = true;
          quest->data.usFlags &= ~0x80;
          quest->StartEnabledScenes();
          owner->RunningQuestsA.push(quest);
          TESObjectREFR_Events_SendQuestStartStop(quest->GetFormID(), true, false);
        }
      }
      return Continue;
    }
  };

protected:
  void ShutDownQuestHelper(TESQuest &);
  bool IsQuestWaitingOnStage(const TESQuest &) const;
};
// The stop visitor receives a single capture, the owning story teller.
struct StopQuestVisitor {
  BGSStoryTeller *owner;
};
extern void BSTArray_ConditionalRemove_lambda_b6de64c6(QuestArray &, const StopQuestVisitor &, bool);
typedef int QuestComparison(TESQuest *const &, TESQuest *const &);
extern int TESQuest_SortOnQuestPriority(TESQuest *const &, TESQuest *const &);
extern void ArrayBuildHeap_TESQuest(QuestArray &, unsigned, unsigned, QuestComparison &);

static __forceinline void SortQuests(QuestArray &quests) {
  if (quests.size > 1) {
    for (int i = static_cast<int>(quests.size / 2) - 1; i >= 0; --i)
      ArrayBuildHeap_TESQuest(quests, i, quests.size, TESQuest_SortOnQuestPriority);
    for (int i = static_cast<int>(quests.size) - 1; i > 0; --i) {
      TESQuest *&front = quests.items()[0];
      TESQuest *&back = quests.items()[i];
      TESQuest *value = front;
      front = back;
      back = value;
      ArrayBuildHeap_TESQuest(quests, 0, i, TESQuest_SortOnQuestPriority);
    }
  }
}

// src: PC_PDB_2019 0x1407f96d0
void BGSStoryTeller::UpdateRunningQuests(BSJobs::JobList *apJobList) {
  QuestMemoryScope context;
  BSAutoLock<BSSpinLock> lock(QuestArrayLock);
  bool bqueststatechange = false;
  RunningQuestsA.ConditionalRemove(
      [this, &bqueststatechange](TESQuest *&quest,
                                 bool &remove) -> VisitAction {
        remove = !quest->IsRunning();
        if (remove) {
          ShutDownQuestHelper(*quest);
          bqueststatechange = true;
        }
        return Continue;
      });
  for (TESQuest *&quest : RunningQuestsA) {
    if (quest->IsRunning() && quest->HasFlag(15)) {
      if (apJobList)
        quest->AddQuestUpdateJob(*apJobList);
      else
        quest->UpdateQuest();
    }
  }
  InfoClearQuestsA.ConditionalRemove(
      [](TESQuest *&quest, bool &remove) -> VisitAction {
        if (quest->IsSafeToFreeInfos()) {
          quest->FreeAllChildData(false);
          if (!quest->IsRunning())
            quest->ClearAliases();
          remove = true;
        } else {
          remove = quest->IsRunning() && !quest->HasFlag(14);
        }
        return Continue;
      });
  {
    StopQuestVisitor visit = {this};
    BSTArray_ConditionalRemove_lambda_b6de64c6(QueuedStopQuestsA, visit, true);
  }
  StartQueued visitStartQueued = {this, bqueststatechange};
  QueuedStartQuestsA.ConditionalRemove(visitStartQueued);
  if (bqueststatechange) {
    SortQuests(RunningQuestsA);
    HelloTopicQuestsA.clear();
    GreetingTopicQuestsA.clear();
    for (TESQuest *&quest : RunningQuestsA) {
      if (TESQuest_HasHellos(quest))
        HelloTopicQuestsA.push(quest);
      if (TESQuest_HasGreetings(quest))
        GreetingTopicQuestsA.push(quest);
    }
  }
}
}   // namespace ns_BGSStoryTeller_UpdateRunningQuests
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407fa000  shared/radiant story/BGSStoryTeller.cpp:941
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSStoryTeller_LoadGame {
#define BSTARRAY_SPECIAL_MEMBERS
class TESQuest;
extern bool TESQuest_HasHellos(TESQuest *);
extern bool TESQuest_HasGreetings(TESQuest *);

extern __declspec(thread) unsigned etMemContextS;
struct QuestArray : BSTArrayHeapAllocator, BSTArrayBase {
  TESQuest **items() const { return static_cast<TESQuest **>(data); }
  class Iterator {
  public:
    TESQuest **current;
    Iterator(TESQuest **p) : current(p) {}
    Iterator(const Iterator &it) : current(it.current) {}

    Iterator &operator++() {
      ++current;
      return *this;
    }
    TESQuest *&operator*() const { return *current; }
    bool operator!=(const Iterator &other) const {
      return current != other.current;
    }
  };
  bool empty() const { return size == 0; }
  Iterator begin() const { return Iterator(empty() ? 0 : items()); }
  Iterator end() const { return Iterator(empty() ? 0 : items() + size); }
  __forceinline void push(TESQuest *const &value) {
    unsigned index;
    {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      index = AddUninitialized(functor, capacity, sizeof(value));
    }
    if (index != ~0u) {
      TESQuest **out = items() + index;
      if (out)
        *out = value;
    }
  }
};
class BGSStoryEventArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  bool SetSize(unsigned);
};
struct StageItem {
  unsigned stage, item;
};
struct StageArray : BSTArrayHeapAllocator, BSTArrayBase {
  void clear() {
    if (data)
      size = 0;
  }
  void resize(unsigned count) {
    if (!count)
      clear();
    else if (count != size && count > capacity) {
      bool success;
      if (!capacity)
        success = Allocate(count, sizeof(StageItem));
      else
        success = Reallocate(count, size, 0, 0, sizeof(StageItem));
      if (!success)
        return;
    }
    size = count;
  }
};
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);
extern void BSTScatterTableBase_Rehash_BSTArray_BSTTuple(void *);
struct StageTable {
  struct Entry {
    unsigned key;
    StageArray *value;
    Entry *next;
    void init(const unsigned &id, StageArray *stages, Entry *link) {
      key = id;
      value = stages;
      next = link;
    }
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned hash(unsigned key) {
    unsigned result;
    BSCRC32_GenerateCRC_2(result, key, 0);
    return result;
  }
  size_t bucket(unsigned hashValue) const {
    return (capacity - 1) & size_t(hashValue);
  }
  __forceinline Entry *lookup(unsigned h, const unsigned &key) const {
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + bucket(h);
      if (e && e->next)
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
    }
    return found;
  }
  bool find(const unsigned &key, StageArray *&stages) const {
    Entry *found = lookup(hash(key), key);
    bool ok = found != 0;
    if (ok)
      stages = found->value;
    return ok;
  }
  __forceinline bool setAt(Entry *storage, unsigned h, const unsigned &key,
                           StageArray *value) {
    if (storage) {
      unsigned mask = capacity - 1;
      Entry *slot = storage + (size_t(h) & mask);
      if (!slot->next) {
        slot->init(key, value, sentinel);
        --freeCount;
        return true;
      }
      Entry *match = slot;
      do {
        if (match->key == key) {
          match->value = value;
          return true;
        }
        match = match->next;
      } while (match != sentinel);
      Entry *empty = 0;
      const unsigned remaining = freeCount;
      if (remaining) {
        do {
          lastFree = (lastFree - 1) & mask;
          Entry *candidate = storage + lastFree;
          if (!candidate->next)
            empty = candidate;
        } while (!empty);
        freeCount = remaining - 1;
        Entry *home = storage + bucket(hash(slot->key));
        if (slot == home) {
          empty->init(key, value, slot->next);
          slot->next = empty;
        } else {
          while (home->next != slot)
            home = home->next;
          memcpy_s(empty, sizeof(Entry), slot, sizeof(Entry));
          home->next = empty;
          slot->init(key, value, sentinel);
        }
        return true;
      }
    }
    return false;
  }
  __forceinline void set(unsigned const &key, StageArray *value) {
    unsigned h = hash(key);
    while (!setAt(entries, h, key, value))
      BSTScatterTableBase_Rehash_BSTArray_BSTTuple(this);
  }
};
struct ScopedMemoryContext {
  unsigned saved;
  ScopedMemoryContext(unsigned tag) : saved(etMemContextS) {
    etMemContextS = tag;
  }
  ~ScopedMemoryContext() { etMemContextS = saved; }
};

class BGSStoryTeller {
  void *eventSink, *singleton;
  BGSStoryEventArray ImmediateEventsA, StoryEventQueueA;
  QuestArray QueuedStartQuestsA, RunningQuestsA, QueuedStopQuestsA,
      InfoClearQuestsA, HelloTopicQuestsA, GreetingTopicQuestsA;
  bool bStartUpQuestsInitted;
  struct {
    void *traits;
    StageTable table;
  } QuestStageWaitMap;

public:
  void LoadGame(BGSLoadGameBuffer *);
};
extern void LoadQuestArrayHelper(BGSLoadGameBuffer *, QuestArray &);
extern void TESQuest_LoadAllChildDataForAllQuests();
typedef int QuestComparison(TESQuest *const &, TESQuest *const &);
extern int TESQuest_SortOnQuestPriority(TESQuest *const &, TESQuest *const &);
extern void ArrayBuildHeap_TESQuest(QuestArray &, unsigned, unsigned, QuestComparison &);

static __forceinline void SortQuests(QuestArray &quests) {
  if (quests.size > 1) {
    for (int i = static_cast<int>(quests.size / 2) - 1; i >= 0; --i)
      ArrayBuildHeap_TESQuest(quests, i, quests.size, TESQuest_SortOnQuestPriority);
    for (int i = static_cast<int>(quests.size) - 1; i > 0; --i) {
      TESQuest *&front = quests.items()[0];
      TESQuest *&back = quests.items()[i];
      TESQuest *value = front;
      front = back;
      back = value;
      ArrayBuildHeap_TESQuest(quests, 0, i, TESQuest_SortOnQuestPriority);
    }
  }
}

// src: PC_PDB_2019 0x1407fa000
void BGSStoryTeller::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  ScopedMemoryContext context(0x6c);
  unsigned uicount = 0;
  apLoadGameBuffer->LoadDataEndian(&uicount, 4, 4);
  if (uicount) {
    ImmediateEventsA.SetSize(uicount);
    for (unsigned i = 0; i < uicount; ++i)
      static_cast<BGSStoryEvent *>(ImmediateEventsA.data)[i].LoadGame(
          apLoadGameBuffer);
  }
  apLoadGameBuffer->LoadDataEndian(&uicount, 4, 4);
  if (uicount) {
    StoryEventQueueA.SetSize(uicount);
    for (unsigned i = 0; i < uicount; ++i)
      static_cast<BGSStoryEvent *>(StoryEventQueueA.data)[i].LoadGame(
          apLoadGameBuffer);
  }
  LoadQuestArrayHelper(apLoadGameBuffer, QueuedStartQuestsA);
  LoadQuestArrayHelper(apLoadGameBuffer, RunningQuestsA);
  LoadQuestArrayHelper(apLoadGameBuffer, QueuedStopQuestsA);
  unsigned quests = apLoadGameBuffer->LoadVariableSizedValue();
  for (unsigned i = 0; i < quests; ++i) {
    unsigned uiquestID;
    apLoadGameBuffer->LoadFormID(uiquestID);
    StageArray *stages;
    if (QuestStageWaitMap.table.find(uiquestID, stages)) {
      stages->clear();
    } else {
      void *storage =
          MemoryManager::Instance().Allocate(sizeof(StageArray), 0, false);
      stages = new (storage) StageArray;
    }
    const unsigned count = apLoadGameBuffer->LoadVariableSizedValue();
    stages->resize(count);
    for (unsigned j = 0; j < count; ++j) {
      StageItem &item = static_cast<StageItem *>(stages->data)[j];
      apLoadGameBuffer->LoadDataEndian(&item.stage, 4, 4);
      apLoadGameBuffer->LoadDataEndian(&item.item, 4, 4);
    }
    QuestStageWaitMap.table.set(uiquestID, stages);
  }
  apLoadGameBuffer->LoadDataEndian(&bStartUpQuestsInitted, 1, 1);
  TESQuest_LoadAllChildDataForAllQuests();
  SortQuests(RunningQuestsA);
  for (QuestArray::Iterator it = RunningQuestsA.begin(),
                            last = RunningQuestsA.end();
       it != last; ++it) {
    if (TESQuest_HasHellos(*it))
      HelloTopicQuestsA.push(*it);
    if (TESQuest_HasGreetings(*it))
      GreetingTopicQuestsA.push(*it);
  }
}
}   // namespace ns_BGSStoryTeller_LoadGame
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407faac0  shared/radiant story/BGSStoryTeller.cpp:1035
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSStoryTeller_AddWaitingStageForQuest {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(uint32_t initialCapacity)
    {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), initialCapacity, sizeof(T));
    }

    static void* operator new(size_t, void* memory) { return memory; }
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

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

// @f4-second-body 0x140386720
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
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class First, class Second>
struct BSTTuple {
    BSTTuple(const First& firstValue, const Second& secondValue) : first(firstValue), second(secondValue) {}
    BSTTuple(const BSTTuple& o) : first(o.first), second(o.second) {}

    First first;
    Second second;
};

class BGSStoryTeller {
public:
    typedef BSTArray<BSTTuple<unsigned int, unsigned int>, BSTArrayHeapAllocator> StageItemArray;

    void AddWaitingStageForQuest(unsigned int auiQuestID, unsigned int auiStageID, unsigned int auiStageItemID);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t ImmediateEventsA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t StoryEventQueueA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t QueuedStartQuestsA_pBuffer;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t RunningQuestsA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t QueuedStopQuestsA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t InfoClearQuestsA_pBuffer;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t HelloTopicQuestsA_pBuffer;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t GreetingTopicQuestsA_pBuffer;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    BSTHashMap<unsigned int, StageItemArray*, BSTDefaultScatterTable> QuestStageWaitMap;
};

// src: PC_PDB_2019 0x1407faac0
void BGSStoryTeller::AddWaitingStageForQuest(unsigned int auiQuestID, unsigned int auiStageID, unsigned int auiStageItemID)
{
    StageItemArray* pitemarray = 0;
    bool found = QuestStageWaitMap.GetAt(auiQuestID, pitemarray) && pitemarray;
    if (!pitemarray)
        pitemarray = new StageItemArray(1);
    pitemarray->Add(BSTTuple<unsigned int, unsigned int>(auiStageID, auiStageItemID));
    if (!found)
        QuestStageWaitMap.SetAt(auiQuestID, pitemarray);
}
}   // namespace ns_BGSStoryTeller_AddWaitingStageForQuest
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407fc240  bscore/BSTArray.inl:1352
struct PackedRecord;
void BGSStoryEvent_ctor_2(PackedRecord* record, const PackedRecord* other);

struct PackedRecord {
    PackedRecord(const PackedRecord& other) { BGSStoryEvent_ctor_2(this, &other); }

    uint8_t unk00[0x38];
};

struct PackedRecordArray {
    PackedRecord* data;
};

// Copy-constructs count records from value starting at index.
void BSTArray_ConstructItems_BGSStoryTeller(PackedRecordArray* array, uint32_t index, uint32_t count, const PackedRecord* value) {
    PackedRecord* record = &array->data[index];
    for (uint32_t i = 0; i < count; ++i, ++record) {
        if (record) {
            new (record) PackedRecord(*value);
        }
    }
}

// @f4 0x1407fc350  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BGSStoryTeller {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};


// src: PC_PDB_2019 (class and member names).  Reasoned field: the running flag.
class TESQuest {
public:
    bool IsRunning() const { return ((usFlags >> 15) & 1) != 0; }
    void CompleteREFSceneAction(TESObjectREFR* apRef);

    uint8_t unk000[0xf4];
    uint16_t usFlags;
};

// src: PC_PDB_2019 (class and field names)
class BGSStoryTeller {
public:
    class CompleteQuestSceneActionsforReferenceFunctor {
    public:
        BSContainer::ForEachResult operator()(TESQuest* apQuest)
        {
            ScopedMemoryContext context(114);
            if (apQuest && apQuest->IsRunning()) {
                apQuest->CompleteREFSceneAction(pRef);
            }
            return BSContainer::Continue;
        }

        TESObjectREFR* pRef;
    };
};

// src: PC_PDB_2019 0x1407fc350
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<TESQuest*, BSTArrayHeapAllocator>::ForEach(BGSStoryTeller::CompleteQuestSceneActionsforReferenceFunctor&);
}   // namespace ns_BSTArray_ForEach_BGSStoryTeller

// @f4 0x1407fcdc0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_Add {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& value);
};

// src: PC_PDB_2019
class BGSStoryEvent {
public:
    // src: PC_PDB_2019
    BGSStoryEvent(const BGSStoryEvent& other);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

// src: PC_PDB_2019 0x1407fcdc0
template <>
uint32_t BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>::Add(const BGSStoryEvent& aValue)
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSStoryEvent));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BGSStoryEvent*>(data) + index) BGSStoryEvent(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_Add

// @f4 0x1407fd040  shared/radiant story/BGSStoryTeller.cpp:410
namespace ns_GetRunningQuestTopicInfoFunctor_PickRandomTopic {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};




// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class TESTopic;
class TESGlobal;

// Partial layout. Private member names describe their observed uses.
class TESTopicInfo : public TESForm {
public:
    bool IsInfoGroup() const { return (iFormFlags & (1 << 6)) != 0; }
    bool CanResetGroup() const { return (infoFlags & (1 << 11)) == 0; }
    void ClearChildInfoSaidData();

    TESTopic* parentTopic;
    TESGlobal* resetGlobal;
    TESTopicInfo* sharedInfo;
    TESCondition conditions;
    uint16_t infoIndex;
    uint8_t uiUnknown42;  // meaning unknown
    uint16_t infoFlags;
};

class TESTopic {
public:
    TESTopicInfo* GetMatchingInfo(bool&, TESObjectREFR*, TESObjectREFR*, bool, TESTopic*,
        BSSimpleList<DialogueItem*>*, TESTopicInfo*) const;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
    void Remove(unsigned int index, unsigned int count);
};

class TESQuest {
public:
    class GetAllMatchingInfosFunctor {
    public:
        BSTArray<TESTopicInfo*>* candidates;
        BSPointerHandle<TESObjectREFR> actor;
        BSPointerHandle<TESObjectREFR> target;
        bool checkSaid;
        TESTopic* topic;
        uint64_t uiUnknown20;  // meaning unknown
        bool matched;
    };
};

namespace BSRandom {
    unsigned int UnsignedInt(unsigned int minimum, unsigned int maximum);
}

namespace {
class GetRunningQuestTopicInfoFunctor {
public:
    void PickRandomTopic();
    BSTArray<TESTopicInfo*> candidates;
    TESTopicInfo* selectedInfo;
    TESQuest::GetAllMatchingInfosFunctor query;
};

// src: PC_PDB_2019 0x1407fd040
void GetRunningQuestTopicInfoFunctor::PickRandomTopic()
{
    if (!candidates.size)
        return;

    const unsigned int index = BSRandom::UnsignedInt(0, candidates.size);
    TESTopicInfo* group = candidates[index];
    selectedInfo = group;
    if (!group || !group->IsInfoGroup())
        return;

    TESTopic* topic = group->parentTopic;
    typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> HandleInterface;
    NiPointer<TESObjectREFR> spactor;
    HandleInterface::GetSmartPointer(query.actor, spactor);
    NiPointer<TESObjectREFR> sptarget;
    HandleInterface::GetSmartPointer(query.target, sptarget);
    selectedInfo = topic->GetMatchingInfo(query.matched, spactor, sptarget, query.checkSaid,
        0, 0, group);
    if (!selectedInfo) {
        if (group->CanResetGroup()) {
            group->ClearChildInfoSaidData();
            selectedInfo = topic->GetMatchingInfo(query.matched, spactor, sptarget, query.checkSaid,
                0, 0, group);
        }
        if (!selectedInfo) {
            candidates.Remove(index, 1);
            PickRandomTopic();
        }
    }
}
}
}   // namespace ns_GetRunningQuestTopicInfoFunctor_PickRandomTopic
