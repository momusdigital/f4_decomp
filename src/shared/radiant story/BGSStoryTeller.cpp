// Functions of shared/radiant story/BGSStoryTeller in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include <new>
#include "TESForm.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <atomic>
#include <stdint.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PointerEntry.h"
#include "shared/PolymorphicObject.h"
#include "shared/SavedContext.h"
#include "shared/ArrayEqualFunctor.h"
#include "ENUM_FORM_ID.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BGSChangeFlags.h"
#include "types/QueuedPromoteQuestTask.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSStoryEvent.h"
#include "types/PeriodicUpdateTimer.h"
#include "types/BGSSaveLoadGame.h"
#include "types/TESQuestStageItemDoneEvent.h"
#include "types/BGSStoryTeller.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x1407f88e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStoryTeller_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSStoryTeller_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSStoryTeller_lambda_3917b636_operator_call

// @f4 0x1407f8930  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryTeller_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSStoryTeller_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSStoryTeller_lambda_4b841932_operator_call

// @f4 0x1407f8980  shared/radiant story/BGSStoryTeller.cpp:76
namespace ns_BGSStoryTeller_ctor {
class BGSStoryTeller;

void BSTArrayHeapAllocator_ctor(void* allocator) throw();   // the heap allocator's constructor
void BSTArrayBase_ctor(uint32_t* size) throw();    // the array base's constructor
void TESObjectREFR_Events_RegisterForQuestStageItemDone(BGSStoryTeller* teller) throw();  // registers the story teller

extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;  // the story teller singleton
extern void* BSTScatterTableKernel_deadbeef_BSTArray_BSTTuple;            // the shared empty-chain sentinel of its map

// An array member as the story teller holds it: the heap block and the count.
struct S8980Array {
    void* data;           // 00
    uint32_t capacity;    // 08
    char unk0C[0x04];     // 0C
    uint32_t size;        // 10
    char unk14[0x04];     // 14

    S8980Array()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&size);
    }
};

// The story teller's map (0x30 bytes, at +0xD8).
struct S8980Map {
    char unk00[0x0C];      // 00
    uint32_t capacity;     // 0C
    uint32_t freeCount;    // 10
    uint32_t goodCount;    // 14
    void* sentinel;        // 18
    char unk20[0x08];      // 20
    void* entries;         // 28

    S8980Map() : capacity(0), freeCount(0), goodCount(0), sentinel(&BSTScatterTableKernel_deadbeef_BSTArray_BSTTuple), entries(NULL) {}
};

// src: RTTI .?AV?$BSTEventSink@UTESQuestStageItemDoneEvent@@@@
struct TESQuestStageItemDoneEvent;
template <class Event>
class __declspec(novtable) BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event* event, void* source) = 0;
};

// src: RTTI .?AU?$BSTSingletonSDM@VBGSStoryTeller@@UBSTSingletonSDMOpStaticBuffer@@@@ (simplified): publishes the
// object as the singleton when it is built.
template <class T>
struct S8980Singleton {
    char unk00;   // 00

    S8980Singleton();
};

// src: RTTI .?AVBGSStoryTeller@@
class BGSStoryTeller : public BSTEventSink<TESQuestStageItemDoneEvent>, public S8980Singleton<BGSStoryTeller> {
public:
    __forceinline BGSStoryTeller() : bStartUpQuestsInitted(false)
    {
        TESObjectREFR_Events_RegisterForQuestStageItemDone(this);
    }
    virtual ~BGSStoryTeller();
    virtual uint32_t ProcessEvent(const TESQuestStageItemDoneEvent* event, void* source);

    static void* operator new(size_t, void* where)
    {
        return where;
    }

    static void operator delete(void*, void*)
    {
    }

    S8980Array array10;        // 10
    S8980Array array28;        // 28
    S8980Array array40;        // 40
    S8980Array array58;        // 58
    S8980Array array70;        // 70
    S8980Array array88;        // 88
    S8980Array arrayA0;        // A0
    S8980Array arrayB8;        // B8
    bool bStartUpQuestsInitted;                // D0
    S8980Map map;              // D8
};

template <class T>
__forceinline S8980Singleton<T>::S8980Singleton()
{
    BSTSingletonSDMBase_pinstanceS_BGSStoryTeller = static_cast<T*>(this);
}

// src: RTTI .?AVBGSStoryTeller@@; its constructor.
BGSStoryTeller* BGSStoryTeller_ctor(BGSStoryTeller* teller)
{
    __assume(teller != NULL);
    return new (teller) BGSStoryTeller;
}
}   // namespace ns_BGSStoryTeller_ctor

// @f4 0x1407f8d10  shared/radiant story/BGSStoryTeller.cpp:93
namespace ns_BGSStoryTeller_ProcessEvent {
struct Object;


void BGSStoryTeller_RemoveWaitingStageForQuest(Object* object, uint32_t id, uint16_t index, uint8_t kind);

// Unpacks the key for the call; continues with 0.
int BGSStoryTeller_ProcessEvent(Object* object, const TESQuestStageItemDoneEvent* arEvt)
{
    BGSStoryTeller_RemoveWaitingStageForQuest(object, arEvt->uiQuestFormID, arEvt->usStageID, arEvt->ucItemID);
    return Continue;
}
}   // namespace ns_BGSStoryTeller_ProcessEvent

// @f4 0x1407f8de0  shared/radiant story/BGSStoryTeller.cpp:537


void BGSStoryTeller_FindQuestsForEvents(void*, void*);
void BGSStoryTeller_UpdateRunningQuests(void*, void*);

void BGSStoryTeller::FindQuestsForEventsAndUpdate(void* apArg2)
{
    BGSStoryTeller_FindQuestsForEvents(this, apArg2);
    BGSStoryTeller_UpdateRunningQuests(this, apArg2);
}


// @f4 0x1407f93c0  shared/radiant story/BGSStoryTeller.cpp:287
namespace ns_BGSStoryTeller_FindQuestsForAllEventsInQueue {
// The global manager queried before the deferred reset.  src: data reference
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSStoryManager;
// Toggles around the per-object reset callback.  src: data reference
extern "C" bool bUseTimedFind;

extern "C" void BGSStoryManager_Revert(void* manager);
extern "C" void TESQuest_ClearPartialQuestData();
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" void BGSStoryEventManager_ProcessEvents(void* value);
extern "C" void BGSStoryTeller_FindQuestsForEvents(void* self);

// Layout stand-in: only the fields the function reads are given real names.
struct BGSStoryTeller {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t ImmediateEventsA_pBuffer;
    uint64_t unk18;
    uint32_t ImmediateEventsA_iSize;
    uint32_t unk24;
    uint64_t StoryEventQueueA_pBuffer;
    uint64_t unk30;
    uint32_t StoryEventQueueA_iSize;
    uint32_t unk3c;
    void FindQuestsForAllEventsInQueue();
};

// BGSStoryTeller_FindQuestsForAllEventsInQueue: 79 bytes. Runs the deferred reset when the owner is marked.
void BGSStoryTeller::FindQuestsForAllEventsInQueue()
{
    if (ImmediateEventsA_iSize != 0 || StoryEventQueueA_iSize != 0)
    {
        BGSStoryManager_Revert(BSTSingletonSDMBase_pinstanceS_BGSStoryManager);
        TESQuest_ClearPartialQuestData();
        void* value = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
        BGSStoryEventManager_ProcessEvents(value);
        bUseTimedFind = false;
        BGSStoryTeller_FindQuestsForEvents(this);
        bUseTimedFind = true;
    }
}
}   // namespace ns_BGSStoryTeller_FindQuestsForAllEventsInQueue

// @f4 0x1407f9420  shared/radiant story/BGSStoryTeller.cpp:514
namespace ns_BGSStoryTeller_CompleteQuestSceneActionsforReference {
extern __declspec(thread) uint32_t etMemContextS;
struct ScopedStatePointerArgument {
  void *value;
};
extern void BSTArray_ForEach_BGSStoryTeller(void *component,
                          const ScopedStatePointerArgument *argument);
// src: reasoned — forwards a pointer under a temporary thread-local operation
// state.
void ForwardPointerInThreadState(void *owner, void *apRef) {
  uint32_t previous = etMemContextS;
  etMemContextS = 0x72;
  ScopedStatePointerArgument argument = {apRef};
  BSTArray_ForEach_BGSStoryTeller(static_cast<uint8_t *>(owner) + 0x58, &argument);
  etMemContextS = previous;
}
}   // namespace ns_BGSStoryTeller_CompleteQuestSceneActionsforReference

// @f4 0x1407f9d40  shared/radiant story/BGSStoryTeller.cpp:875
namespace ns_BGSStoryTeller_SaveGame {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void BGSSaveGameBuffer_SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize,
                     unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      BGSSaveGameBuffer_SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

struct SavedRecord {
  char state[0x38];
};
extern void BGSStoryEvent_SaveGame(SavedRecord *, BGSSaveFormBuffer *);
extern void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer *, TESForm *, bool);
extern void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer *, unsigned);
template <class T> struct SaveArray {
  T *data;
  unsigned capacity, allocatorState, count;
};
struct Entry {
  unsigned key;
  void *value;
  Entry *next;
};
struct SaveVisitor {
  BGSSaveFormBuffer **output;
  int BGSStoryTeller_lambda_c8d321f0_operator_call(const unsigned &, void *const &);
};
struct BGSStoryTeller;
struct Iterator {
  enum Position { First, End };
  Iterator(const BGSStoryTeller &table, Position position);
  Entry *entry;
  Entry *limit;
  ~Iterator() {}
  bool atOccupiedOrEnd() const { return entry >= limit || entry->next != 0; }
  void skip() {
    while (!atOccupiedOrEnd()) {
      ++entry;
    }
  }
  Iterator &operator++() {
    do {
      ++entry;
    } while (entry < limit && !entry->next);
    return *this;
  }
  Entry *operator->() const { return entry; }
  bool operator!=(const Iterator &other) const { return entry != other.entry; }
};

struct BGSStoryTeller {
  char header[0x10];
  SaveArray<SavedRecord> records, previousRecords;
  SaveArray<TESForm *> forms, added, removed;
  char details[0xd0 - 0x88];
  unsigned char bStartUpQuestsInitted;
  char mapState[0xe4 - 0xd1];
  unsigned capacity, freeCount;
  char allocator[0x100 - 0xec];
  Entry *QuestStageWaitMap_pTable;
    void SaveGame(BGSSaveFormBuffer *output);
};
inline Iterator::Iterator(const BGSStoryTeller &t, Position position)
    : entry(0), limit(0) {
  if (position == First) {
    if (t.QuestStageWaitMap_pTable) {
      limit = t.QuestStageWaitMap_pTable + t.capacity;
      entry = t.QuestStageWaitMap_pTable;
      skip();
    }
  } else {
    entry = t.QuestStageWaitMap_pTable ? t.QuestStageWaitMap_pTable + t.capacity : 0;
    limit = entry;
  }
}

void BGSStoryTeller::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
  unsigned uicount = this->records.count;
  apSaveGameBuffer->SaveData(&uicount, sizeof(uicount));
  for (unsigned i = 0; i < uicount; ++i)
    BGSStoryEvent_SaveGame(&this->records.data[i], apSaveGameBuffer);
  uicount = previousRecords.count;
  apSaveGameBuffer->SaveData(&uicount, sizeof(uicount));
  for (unsigned i = 0; i < uicount; ++i)
    BGSStoryEvent_SaveGame(&previousRecords.data[i], apSaveGameBuffer);
  uicount = forms.count;
  apSaveGameBuffer->SaveData(&uicount, sizeof(uicount));
  for (unsigned i = 0; i < uicount; ++i)
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, forms.data[i], false);
  uicount = added.count;
  apSaveGameBuffer->SaveData(&uicount, sizeof(uicount));
  for (unsigned i = 0; i < uicount; ++i)
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, added.data[i], false);
  uicount = removed.count;
  apSaveGameBuffer->SaveData(&uicount, sizeof(uicount));
  for (unsigned i = 0; i < uicount; ++i)
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, removed.data[i], false);
  BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, capacity - freeCount);
  SaveVisitor visitor = {&apSaveGameBuffer};
  Iterator it(*this, Iterator::First);
  Iterator last(*this, Iterator::End);
  int action = 1;
  while (it != last && action == 1) {
    action = visitor.BGSStoryTeller_lambda_c8d321f0_operator_call(it->key, it->value);
    ++it;
  }
  apSaveGameBuffer->SaveData(&bStartUpQuestsInitted, sizeof(bStartUpQuestsInitted));
}
}   // namespace ns_BGSStoryTeller_SaveGame

// @f4 0x1407fa5a0  shared/radiant story/BGSStoryTeller.cpp:1005
namespace ns_BGSStoryTeller_Revert {
class BGSLoadGameBuffer;
struct OwnedObject;
struct UnkEventQueue;

extern __declspec(thread) int32_t etMemContextS;
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern UnkEventQueue* BSTSingletonSDMBase_pinstanceS_BGSStoryManager;
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BGSStoryManager_Revert(void* storyManager);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct Object
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

static inline void ClearArray(Object* array)
{
    if (array->allocator.data != 0)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}

struct Object2
{
    uint64_t unk00;
    Object* object;
    uint64_t unk10;
};

struct BGSStoryTeller
{
    uint8_t unk00[0x10];
    Object ImmediateEventsA;
    Object StoryEventQueueA;
    Object QueuedStartQuestsA;
    Object RunningQuestsA;
    Object QueuedStopQuestsA;
    Object InfoClearQuestsA;
    Object HelloTopicQuestsA;
    Object GreetingTopicQuestsA;
    uint8_t bStartUpQuestsInitted;
    uint8_t unkD1[0x13];
    uint32_t QuestStageWaitMap_uiSize;
    uint32_t QuestStageWaitMap_uiFree;
    uint32_t QuestStageWaitMap_uiLastFree;
    uint8_t unkF0[0x10];
    Object2* QuestStageWaitMap_pTable;
    void Revert(BGSLoadGameBuffer* buffer);
};

void BGSStoryTeller::Revert(BGSLoadGameBuffer* buffer)
{
    AllocationContextScope scope;
    scope.Enter(0x6c);

    ClearArray(&ImmediateEventsA);
    ClearArray(&StoryEventQueueA);
    ClearArray(&QueuedStartQuestsA);
    ClearArray(&RunningQuestsA);
    ClearArray(&QueuedStopQuestsA);
    ClearArray(&InfoClearQuestsA);

    if (QuestStageWaitMap_pTable != 0)
    {
        uint32_t remaining = QuestStageWaitMap_uiSize;
        if (remaining != 0)
        {
            Object2* entry = QuestStageWaitMap_pTable;
            while (remaining--)
            {
                if (entry->unk10 != 0)
                {
                    Object* object = entry->object;
                    if (object != 0)
                    {
                        ClearArray(object);
                        BSTArrayBase_dtor((void*)&object->base);
                        BSTArrayHeapAllocator_dtor((void*)&object->allocator);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState((uint64_t*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate((uint64_t*)&MemoryManager_Instance_cbuffer, (OwnedObject*)object, 0);
                    }
                    entry->unk10 = 0;
                }
                ++entry;
            }
        }
    }
    else
    {
        QuestStageWaitMap_uiSize = 0;
    }

    uint32_t finalCount = QuestStageWaitMap_uiSize;
    QuestStageWaitMap_uiFree = finalCount;
    QuestStageWaitMap_uiLastFree = finalCount;
    bStartUpQuestsInitted = 0;

    ClearArray(&HelloTopicQuestsA);
    ClearArray(&GreetingTopicQuestsA);

    BGSStoryManager_Revert((*&BSTSingletonSDMBase_pinstanceS_BGSStoryManager));
    scope.Leave();
}
}   // namespace ns_BGSStoryTeller_Revert

// @f4 0x1407fa810  shared/radiant story/BGSStoryTeller.cpp:863
namespace ns_BGSStoryTeller_MakeSureStartUpQuestsRunning {
struct BGSStoryTeller;
struct Local8;

struct BGSStoryTeller
{
	char pad00[0xd0];
	unsigned char bStartUpQuestsInitted;
    void MakeSureStartUpQuestsRunning();
};

struct Local8
{
	char pad00[0x8];
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_ForEachFormOfType_StartUpStartUpQuestsFunctor(unsigned __int64, unsigned int, void*);

void BGSStoryTeller::MakeSureStartUpQuestsRunning()
{
	Local8 func;
	bStartUpQuestsInitted = 0;
	TESDataHandler_ForEachFormOfType_StartUpStartUpQuestsFunctor(BSTSingletonSDMBase_pinstanceS_TESDataHandler, QUST_ID, &func);
	bStartUpQuestsInitted = 1;
}
}   // namespace ns_BGSStoryTeller_MakeSureStartUpQuestsRunning

// @f4 0x1407fa850  shared/radiant story/BGSStoryTeller.cpp:733
namespace ns_BGSStoryTeller_HandleGoDormant {
class TESQuest;

bool TESQuest_IsSafeToFreeInfos(TESQuest* arQuest);
void TESQuest_FreeAllChildData(TESQuest* arQuest, bool abFlag);

struct QuestArray : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

class BGSStoryTeller {
public:
    void HandleGoDormant(TESQuest& arQuest);

    uint8_t immediateEventsA[0x88];
    QuestArray infoClearQuestsA;
};

void BGSStoryTeller::HandleGoDormant(TESQuest& arQuest)
{
    if (TESQuest_IsSafeToFreeInfos(&arQuest)) {
        TESQuest_FreeAllChildData(&arQuest, false);
        return;
    }

    QuestArray* arr = &infoClearQuestsA;
    uint64_t index = arr->base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(arr), arr->capacity, 8);
    TESQuest** slot = (TESQuest**)arr->data + index;
    if (slot) {
        *slot = &arQuest;
    }
}
}   // namespace ns_BGSStoryTeller_HandleGoDormant

// @f4 0x1407fad00  shared/radiant story/BGSStoryTeller.cpp:720
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BGSStoryTeller_AddQuestToTopicArrays {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BGSStoryEvent;
class BGSStoryTeller;
struct TESQuestStageItemDoneEvent;

class TESQuest
{
public:
    bool HasHellos();   // TESQuest::HasHellos
    bool HasGreetings();   // TESQuest::HasGreetings
};


template <class T, class TEqual, class TAllocator, class TSought>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TSought& arValue, unsigned int aiStartIndex, const TEqual& arFunctor)
{
    unsigned int uiFoundIndex = 0xFFFFFFFF;
    for (unsigned int uiIndex = aiStartIndex; uiIndex < arArray.size && uiFoundIndex == 0xFFFFFFFF; ++uiIndex)
    {
        if (arFunctor(static_cast<const T*>(arArray.QBuffer())[uiIndex], arValue))
            uiFoundIndex = uiIndex;
    }
    return uiFoundIndex;
}

template <class T, class TAllocator, class TSought>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TSought& arValue)
{
    return Find(arArray, arValue, 0, ArrayEqualFunctor<T, TSought>());
}

template <class T, class TAllocator, class TEqual>
unsigned int AddUnique(BSTArray<T, TAllocator>& arArray, const T& arValue, const TEqual& arEqual)
{
    unsigned int uiIndex = Find(arArray, arValue, 0, arEqual);
    if (uiIndex == 0xFFFFFFFF)
    {
        BSTArrayAllocatorFunctor<TAllocator> kFunctor(&arArray);
        uiIndex = arArray.AddUninitialized(kFunctor, arArray.QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (&static_cast<T*>(arArray.QBuffer())[uiIndex]) T(arValue);
    }
    return uiIndex;
}

template <class T, class TAllocator>
unsigned int AddUnique(BSTArray<T, TAllocator>& arArray, const T& arValue)
{
    return AddUnique(arArray, arValue, ArrayEqualFunctor<T, T>());
}

class BGSStoryTeller : public BSTSingletonSDM<BGSStoryTeller, BSTSingletonSDMOpStaticBuffer>, private BSTEventSink<TESQuestStageItemDoneEvent>
{
public:
    void AddQuestToTopicArrays(TESQuest& arQuest);

private:
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> ImmediateEventsA;        // 0x10
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> StoryEventQueueA;        // 0x28
    BSTArray<TESQuest*, BSTArrayHeapAllocator> QueuedStartQuestsA;          // 0x40
    BSTArray<TESQuest*, BSTArrayHeapAllocator> RunningQuestsA;              // 0x58
    BSTArray<TESQuest*, BSTArrayHeapAllocator> QueuedStopQuestsA;           // 0x70
    BSTArray<TESQuest*, BSTArrayHeapAllocator> InfoClearQuestsA;            // 0x88
    BSTArray<TESQuest*, BSTArrayHeapAllocator> HelloTopicQuestsA;           // 0xa0
    BSTArray<TESQuest*, BSTArrayHeapAllocator> GreetingTopicQuestsA;        // 0xb8
    bool bStartUpQuestsInitted;                                             // 0xd0
};

// src: PC_PDB_2019 0x1407fad00
void BGSStoryTeller::AddQuestToTopicArrays(TESQuest& arQuest)
{
    if (Find(RunningQuestsA, &arQuest) != 0xFFFFFFFF)
    {
        if (arQuest.HasHellos())
            AddUnique(HelloTopicQuestsA, &arQuest);
        if (arQuest.HasGreetings())
            AddUnique(GreetingTopicQuestsA, &arQuest);
    }
}
}   // namespace ns_BGSStoryTeller_AddQuestToTopicArrays
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1407fada0  shared/radiant story/BGSStoryTeller.cpp:366
namespace ns_BGSStoryTeller_ShutDownQuestHelper {
// src: PC_PDB_2019 0x1407fada0
struct TESQuest
{
    uint8_t pad0[0xf4];
    uint16_t usFlags;
};

struct QuestArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    __forceinline void Add(TESQuest* quest)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&heap);
        uint32_t index = base.AddUninitialized(functor, heap.capacity, sizeof(TESQuest*));
        TESQuest** slot = (TESQuest**)heap.data + index;
        if (slot)
            *slot = quest;
    }
};

struct BGSStoryTeller
{
    uint8_t pad0[0x70];
    QuestArray queuedStopQuests;
    uint8_t pad88[0x18];
    QuestArray helloTopicQuests;
    QuestArray greetingTopicQuests;

    void ShutDownQuestHelper(TESQuest& arQuest);
};

void TESQuest_RunShutDownStage(TESQuest* quest);

void BGSStoryTeller::ShutDownQuestHelper(TESQuest& arQuest)
{
    arQuest.usFlags |= 0x80u;
    TESQuest_RunShutDownStage(&arQuest);

    queuedStopQuests.Add(&arQuest);

    uint32_t index = 0;
    uint32_t auiCount;
    {
        QuestArray& list = greetingTopicQuests;
        uint32_t count = list.base.size;
        uint32_t found = 0xFFFFFFFFu;
        uint32_t i = index;
        auiCount = index + 1;
        for (; i < count && found == 0xFFFFFFFFu; ++i)
        {
            if (static_cast<TESQuest**>(list.heap.data)[i] == &arQuest)
                found = i;
        }
        if (found != 0xFFFFFFFFu)
        {
            uint32_t moveCount = auiCount;
            uint32_t tail = count - found - 1;
            if (tail < moveCount)
                moveCount = tail;
            list.base.MoveItems(list.heap.data, found, count - moveCount, moveCount, sizeof(TESQuest*));
            --list.base.size;
        }
    }
    {
        QuestArray& list = helloTopicQuests;
        uint32_t count = list.base.size;
        uint32_t found = 0xFFFFFFFFu;
        for (; index < count && found == 0xFFFFFFFFu; ++index)
        {
            if (static_cast<TESQuest**>(list.heap.data)[index] == &arQuest)
                found = index;
        }
        if (found != 0xFFFFFFFFu)
        {
            uint32_t tail = count - found - 1;
            if (tail < auiCount)
                auiCount = tail;
            list.base.MoveItems(list.heap.data, found, count - auiCount, auiCount, sizeof(TESQuest*));
            --list.base.size;
        }
    }
}
}   // namespace ns_BGSStoryTeller_ShutDownQuestHelper

// @f4 0x1407faf20  shared/radiant story/BGSStoryTeller.cpp:1024
namespace ns_BGSStoryTeller_IsQuestWaitingOnStage {
struct TESQuest;
struct BGSStoryTeller;
struct Value2;

void BSCRC32_GenerateCRC_2(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	Value2* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_2(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, Value2*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct TESQuest
{
	char pad00[0x14];
	unsigned int iFormID;
};

#pragma pack(push, 1)
struct BGSStoryTeller
{
	char pad00[0xd8];
	HashTable0 QuestStageWaitMap;
    unsigned char IsQuestWaitingOnStage(const TESQuest& apArg1);
};
#pragma pack(pop)

struct Value2
{
	char pad00[0x10];
	unsigned int u10;
};

unsigned char BGSStoryTeller::IsQuestWaitingOnStage(const TESQuest& aQuest)
{
	unsigned int u142 = aQuest.iFormID;
	Value2* hv0;
	bool r0 = Get(QuestStageWaitMap, u142, hv0);
	if (r0)
	{
	if (hv0)
	{
	if (hv0->u10)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_BGSStoryTeller_IsQuestWaitingOnStage

// @f4 0x1407fafd0  shared/radiant story/BGSStoryTeller.cpp:1054
namespace ns_BGSStoryTeller_RemoveWaitingStageForQuest {
extern void BSCRC32_GenerateCRC_2(unsigned &aiCRC, unsigned auiData,
                          unsigned aInitialValue);

template <class T1, class T2> struct BSTTuple {
  T1 first;
  T2 second;
};

template <class T> class BSTArray {
public:
  BSTArrayHeapAllocator alloc;
  BSTArrayBase base;
  unsigned size() const { return base.size; }
  T &operator[](unsigned i) { return static_cast<T *>(alloc.data)[i]; }
};
typedef BSTArray<BSTTuple<unsigned, unsigned> > WaitArray;
extern void BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_Remove(WaitArray *self, unsigned aiIndex,
                          unsigned aiHowMany);
extern void *BSTArray_scalar_deleting_dtor_BSTTuple(WaitArray *self, unsigned arg0);

template <class Key, class Value> struct BSTHashMap {
  struct Entry {
    Key key;
    Value value;
    Entry *next;
  };
  void *allocatorState;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};
class BGSStoryTeller {
  void *vtable;
  void *singleton;
  char questArrays[0xd8 - 0x10];
  BSTHashMap<unsigned, WaitArray *> QuestStageWaitMap;

protected:
  void RemoveWaitingStageForQuest(unsigned auiQuestID, unsigned auiStageID, unsigned auiStageItemID);
};

// src: PC_PDB_2019 0x1407fafd0
void BGSStoryTeller::RemoveWaitingStageForQuest(unsigned auiQuestID, unsigned auiStageID, unsigned auiStageItemID) {
  typedef BSTHashMap<unsigned, WaitArray *>::Entry Entry;
  unsigned hash;
  BSCRC32_GenerateCRC_2(hash, auiQuestID, 0);
  Entry *found = 0;
  if (QuestStageWaitMap.entries) {
    Entry *cursor = QuestStageWaitMap.entries + ((QuestStageWaitMap.capacity - 1) & size_t(hash));
    if (cursor && cursor->next) {
      do {
        if (cursor->key == auiQuestID) {
          found = cursor;
          break;
        }
        cursor = cursor->next;
      } while (cursor && cursor != QuestStageWaitMap.sentinel);
    }
  }
  bool hit = found != 0;
  WaitArray *pArray;
  if (hit)
    pArray = found->value;
  if (hit && pArray) {
    unsigned uiIndex = (unsigned)-1;
    for (unsigned i = 0; i < pArray->size() && uiIndex == (unsigned)-1; ++i) {
      if ((*pArray)[i].first == auiStageID && (*pArray)[i].second == auiStageItemID)
        uiIndex = i;
    }
    if (uiIndex != (unsigned)-1) {
      BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_Remove(pArray, uiIndex, 1);
      if (pArray->size() == 0) {
        unsigned eraseHash;
        BSCRC32_GenerateCRC_2(eraseHash, auiQuestID, 0);
        if (QuestStageWaitMap.entries) {
          Entry *entry = QuestStageWaitMap.entries + ((QuestStageWaitMap.capacity - 1) & size_t(eraseHash));
          if (entry->next) {
            Entry *previous = 0;
            do {
              if (entry->key == auiQuestID) {
                Entry *next = entry->next;
                if (next == QuestStageWaitMap.sentinel) {
                  if (previous)
                    previous->next = QuestStageWaitMap.sentinel;
                  entry->next = 0;
                } else {
                  entry->next = 0;
                  memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                  next->next = 0;
                }
                ++QuestStageWaitMap.freeCount;
                break;
              }
              previous = entry;
              entry = entry->next;
            } while (entry != QuestStageWaitMap.sentinel);
          }
        }
        BSTArray_scalar_deleting_dtor_BSTTuple(pArray, 1);
      }
    }
  }
}
}   // namespace ns_BGSStoryTeller_RemoveWaitingStageForQuest

// @f4 0x1407fb190  shared/radiant story/BGSStoryTeller.cpp:526
namespace ns_BGSStoryTeller_CompleteQuestSceneActionsforReferenceFunctor_operator_call {
extern __declspec(thread) uint32_t etMemContextS;

struct VisitedObject
{
    uint8_t unk000[0xf4];
    uint16_t flags;

    bool IsFlagged() const { return (flags >> 15) & 1; }
    void TESQuest_CompleteREFSceneAction(void* target);
};

struct ObjectVisitor
{
    void* target;

    int BGSStoryTeller_CompleteQuestSceneActionsforReferenceFunctor_operator_call(VisitedObject* object);
};

int ObjectVisitor::BGSStoryTeller_CompleteQuestSceneActionsforReferenceFunctor_operator_call(VisitedObject* apQuest)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x72;
    if (apQuest && apQuest->IsFlagged())
        apQuest->TESQuest_CompleteREFSceneAction(target);
    etMemContextS = saved.value;
    return BSContainer::Continue;
}
}   // namespace ns_BGSStoryTeller_CompleteQuestSceneActionsforReferenceFunctor_operator_call

// @f4 0x1407fb200  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// BGSStoryTeller_lambda_fbd88443_operator_call: notify the optional object, then report success.
int BGSStoryTeller_lambda_fbd88443_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x1407fb230  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSStoryTeller_lambda_fbd88443_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1407fb280  shared/radiant story/BGSStoryTeller.cpp:567
namespace ns_BGSStoryTeller_lambda_76fa7e9d_operator_call {
extern "C" void BGSStoryTeller_ShutDownQuestHelper(void* a, void* b);

extern "C" int BGSStoryTeller_lambda_76fa7e9d_operator_call(void** self, void** apQuest, uint8_t* abRemove)
{
    uint8_t* obj = static_cast<uint8_t*>(*apQuest);
    uint8_t flag = static_cast<uint8_t>((~obj[0xF4]) & 1);
    *abRemove = flag;
    if (flag != 0) {
        BGSStoryTeller_ShutDownQuestHelper(*self, *apQuest);
        uint8_t* p = static_cast<uint8_t*>(self[1]);
        *p = 1;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSStoryTeller_lambda_76fa7e9d_operator_call

// @f4 0x1407fb2d0  shared/radiant story/BGSStoryTeller.cpp:603
namespace ns_BGSStoryTeller_lambda_a33c8ffa_operator_call {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class TESQuest
{
public:
    bool IsSafeToFreeInfos();
    void FreeAllChildData(bool abForce);
    void ClearAliases();

    uint64_t unk00[0x1e];
    uint32_t data_fQuestDelayTime;
    uint16_t usFlags;

    bool IsRunning() const { return (usFlags & 1) != 0; }
    bool IsStopping() const { return ((static_cast<uint16_t>(usFlags >> 14)) & 1) != 0; }
};

struct FreeQuestInfosFunctor
{
    BSContainer::ForEachResult operator()(TESQuest* const& apQuest, bool& abRemove) const;
};

// src: PC_PDB_2019 0x1407fb2d0
BSContainer::ForEachResult FreeQuestInfosFunctor::operator()(TESQuest* const& apQuest, bool& abRemove) const
{
    abRemove = apQuest->IsSafeToFreeInfos();
    if (abRemove)
    {
        apQuest->FreeAllChildData(false);
        if (!apQuest->IsRunning())
        {
            apQuest->ClearAliases();
        }
    }
    else
    {
        abRemove = apQuest->IsRunning() && !apQuest->IsStopping();
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_BGSStoryTeller_lambda_a33c8ffa_operator_call

// @f4 0x1407fb3a0  shared/radiant story/BGSStoryTeller.cpp:624
namespace ns_BGSStoryTeller_lambda_b6de64c6_operator_call {
struct Actor {
    uint8_t unk00[0xf4];
    uint16_t actorFlags;
};

void TESQuest_ShutDown(Actor* actor);
bool TESQuest_IsSafeToFreeInfos(Actor* actor);
void TESQuest_FreeAllChildData(Actor* actor, bool flag);
void TESQuest_ClearAliases(Actor* actor);

struct ActorQueue;
void BSTArray_TESQuest_BSTArrayHeapAllocator_Add_BGSStoryManagerQuestNode_2(ActorQueue* queue, Actor** actor);

struct ActorManager {
    bool BGSStoryTeller_IsQuestWaitingOnStage(Actor* actor);

    uint8_t unk00[0x88];
    ActorQueue* queue;
};

struct ActorReleaseVisitor {
    uint32_t BGSStoryTeller_lambda_b6de64c6_operator_call(Actor** actor, bool* released);

    ActorManager* manager;
};

// Releases an actor the manager no longer tracks.
uint32_t ActorReleaseVisitor::BGSStoryTeller_lambda_b6de64c6_operator_call(Actor** pstopquest, bool* abRemove) {
    *abRemove = !manager->BGSStoryTeller_IsQuestWaitingOnStage(*pstopquest);
    if (*abRemove) {
        (*pstopquest)->actorFlags &= 0xff7f;
        TESQuest_ShutDown(*pstopquest);
        if (TESQuest_IsSafeToFreeInfos(*pstopquest)) {
            TESQuest_FreeAllChildData(*pstopquest, false);
            TESQuest_ClearAliases(*pstopquest);
        } else {
            BSTArray_TESQuest_BSTArrayHeapAllocator_Add_BGSStoryManagerQuestNode_2(reinterpret_cast<ActorQueue*>(reinterpret_cast<uint8_t*>(manager) + 0x88), pstopquest);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSStoryTeller_lambda_b6de64c6_operator_call

// @f4 0x1407fb460  shared/radiant story/BGSStoryTeller.cpp:651
namespace ns_BGSStoryTeller_lambda_a8a72435_operator_call {
struct TESQuest
{
    uint8_t pad00[0x14];
    uint32_t formID;
    uint8_t pad18[0xDC];
    uint16_t flags;
    uint8_t padF6[0x1DA];
    QueuedPromoteQuestTask* ptr2d0;
};

struct BGSStoryTeller
{
    uint8_t pad00[0x58];
    uint64_t questArray;
};

struct Lambda
{
    BGSStoryTeller* storyTeller;
    uint8_t* flag;
};

void BGSStoryTeller_ShutDownQuestHelper(BGSStoryTeller* storyTeller, TESQuest* quest);
void TESObjectREFR_Events_SendQuestInit(uint32_t id);
void TESQuest_RunStartUpStage(TESQuest* quest);
bool BGSStoryTeller_IsQuestWaitingOnStage(BGSStoryTeller* storyTeller, const TESQuest& quest);
void TESQuest_StartEnabledScenes(TESQuest* quest);
void BSTArray_TESQuest_BSTArrayHeapAllocator_Add_BGSStoryManagerQuestNode_2(uint64_t* array, TESQuest** quest);
void TESObjectREFR_Events_SendQuestStartStop(uint32_t id, bool start, bool value);

// src: PC_PDB_2019 0x1407fb460
int32_t BGSStoryTeller_lambda_a8a72435_operator_call(Lambda* lambda, TESQuest** pquest, uint8_t* abRemove)
{
    TESQuest* quest = *pquest;
    uint8_t remove = (uint8_t)~quest->flags & 1;
    *abRemove = remove;
    if (remove != 0)
    {
        BGSStoryTeller_ShutDownQuestHelper(lambda->storyTeller, *pquest);
    }
    else
    {
        TESQuest* current = *pquest;
        uint8_t started = (uint8_t)(current->flags >> 7) & 1;
        if (started == 0 && current->ptr2d0 == 0)
        {
            TESObjectREFR_Events_SendQuestInit(current->formID);
            (*pquest)->flags |= 0x80;
            TESQuest_RunStartUpStage(*pquest);
        }
        TESQuest* check = *pquest;
        uint8_t started2 = (uint8_t)(check->flags >> 7) & 1;
        uint32_t waiting;
        if (started2 != 0 && !BGSStoryTeller_IsQuestWaitingOnStage(lambda->storyTeller, **pquest))
        {
            waiting = 1;
        }
        else
        {
            waiting = 0;
        }
        uint8_t waitingByte = (uint8_t)waiting;
        *abRemove = waitingByte;
        if (waitingByte != 0)
        {
            (*pquest)->flags &= 0xff7f;
            *lambda->flag = 1;
            TESQuest_StartEnabledScenes(*pquest);
            BSTArray_TESQuest_BSTArrayHeapAllocator_Add_BGSStoryManagerQuestNode_2(&lambda->storyTeller->questArray, pquest);
            TESObjectREFR_Events_SendQuestStartStop((*pquest)->formID, true, false);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSStoryTeller_lambda_a8a72435_operator_call

// @f4 0x1407fb570  shared/radiant story/BGSStoryTeller.cpp:912
namespace ns_BGSStoryTeller_lambda_c8d321f0_operator_call {
struct SaveBuffer
{
    uint8_t pad0[0x8];
    uint8_t* data;
    uint32_t capacity;
    volatile uint32_t position;
};

struct BufferHolder
{
    SaveBuffer* buffer;
};

struct FormId
{
    uint32_t formId;
};

struct ItemData
{
    uint8_t* values;
    uint8_t pad8[0x8];
    uint32_t count;
};

struct ItemList
{
    ItemData* items;
};

struct Lambda
{
    BufferHolder* holder;
    int BGSStoryTeller_lambda_c8d321f0_operator_call(FormId* formId, ItemList* itemList);
};

void BGSSaveGameBuffer_SaveFormID(void*, uint32_t, uint32_t);
extern "C" void BGSSaveGameBuffer_SaveVariableSizedValue(void*, uint32_t);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void*, uint32_t);

int Lambda::BGSStoryTeller_lambda_c8d321f0_operator_call(FormId* uiquestID, ItemList* itemarray)
{
    BGSSaveGameBuffer_SaveFormID(this->holder->buffer, uiquestID->formId, 0);
    ItemData* itemData = itemarray->items;
    uint32_t count = itemData ? itemData->count : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(this->holder->buffer, count);
    if (count != 0)
    {
        uint64_t remaining = count;
        uint64_t offset = 0;
        do
        {
            SaveBuffer* secondBuffer;
            ItemData* source = itemarray->items;
            uint8_t* values = source->values;
            SaveBuffer* buffer = this->holder->buffer;
            uint32_t first = *(uint32_t*)(values + offset);
            uint32_t newPosition = buffer->position + 4;
            if (newPosition > buffer->capacity)
                BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
            *(uint32_t*)(buffer->data + buffer->position) = first;
            buffer->position = newPosition;
            secondBuffer = this->holder->buffer;
            uint32_t second = *(uint32_t*)(values + offset + 4);
            uint32_t newPosition2 = secondBuffer->position + 4;
            if (newPosition2 > secondBuffer->capacity)
                BGSSaveGameBuffer_ExpandBuffer(secondBuffer, newPosition2);
            offset += 8;
            *(uint32_t*)(secondBuffer->data + secondBuffer->position) = second;
            secondBuffer->position = newPosition2;
            --remaining;
        } while (remaining != 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSStoryTeller_lambda_c8d321f0_operator_call

// @f4 0x1407fb670  shared/radiant story/BGSStoryTeller.cpp:922
namespace ns_LoadQuestArrayHelper {

// The base of every form.  src: RTTI, f4decomp_symbols.json (TESForm::GetFormByNumericID)
class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

// A quest.  src: RTTI
class TESQuest : public TESForm {
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray<TESQuest*> on the heap allocator.
struct Unknown_Array {
    void Add(TESQuest* apQuest)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<TESQuest**>(allocator.data) + index) TESQuest*(apQuest);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Reads a count and that many quest ids, and adds the quests that exist to arTarget.  src: PC_PDB_2019 0x1407fb670
void LoadQuestArrayHelper(BGSLoadGameBuffer* apLoadGameBuffer, Unknown_Array& arTarget)
{
    uint32_t uicount = 0;
    apLoadGameBuffer->LoadDataEndian(&uicount, 4, 4);
    if (uicount) {
        if (arTarget.base.size + uicount > arTarget.allocator.capacity) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arTarget.allocator;
            BSTArrayBase_SetAllocSize(&arTarget.base, functor, arTarget.allocator.capacity, arTarget.base.size + uicount, 8);
        }
        for (uint32_t i = 0; i < uicount; ++i) {
            uint32_t uiformID = 0;
            apLoadGameBuffer->LoadFormID(uiformID);
            TESQuest* quest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(uiformID));
            if (quest) {
                arTarget.Add(quest);
            }
        }
    }
}
}   // namespace ns_LoadQuestArrayHelper

// @f4 0x1407fb7f0  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSStoryTeller_lambda_dd829772_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x1407fb870  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSStoryTeller_lambda_e99c2b63_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSStoryTeller_lambda_e99c2b63_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSStoryTeller_lambda_e99c2b63_operator_call

// @f4 0x1407fb900  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryTeller_lambda_5c0267dd_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSStoryTeller_lambda_5c0267dd_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BGSStoryTeller_lambda_5c0267dd_operator_call

// @f4 0x1407fb950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryTeller_lambda_5c0267dd_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStoryTeller_lambda_5c0267dd_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSStoryTeller_lambda_5c0267dd_helper_func_cdecl

// @f4 0x1407fb9d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSStoryTeller_lambda_e09f45ef_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSStoryTeller_lambda_e09f45ef_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSStoryTeller_lambda_e09f45ef_operator_call

// @f4 0x1407fb9f0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSStoryTeller_lambda_e09f45ef_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1407fba40  bscore/bstarrayalg.h:351
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_TESQuest_BSTArrayHeapAllocator(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}

// @f4 0x1407fbaf0  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_TESQuest_BSTArrayHeapAllocator {
struct TESQuest;  // TESQuest
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<TESQuest*, BSTArrayHeapAllocator>
struct TESQuestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {

};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(TESQuestPtrArray& arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray.size + auiNumToAdd;
    if (needed > arArray.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&arArray);
        BSTArrayBase_SetAllocSize(arArray, allocator, arArray.capacity, needed, sizeof(TESQuest*));
    }
}
}   // namespace ns_AllocateSufficient_TESQuest_BSTArrayHeapAllocator

// @f4 0x1407fbb30  bscore/bstarrayalg.inl:118
namespace ns_ArrayBuildHeap_TESQuest {
struct HeapItem;
typedef int (*Compare)(HeapItem** left, HeapItem** right);

struct HeapArray
{
    HeapItem** data;      // 0x00
};

void ArrayBuildHeap_TESQuest(HeapArray* self, uint32_t auiStart, uint32_t auiEnd, Compare arFunctor)
{
    HeapItem* value = self->data[auiStart];
    uint32_t child = auiStart * 2 + 1;
    while (child < auiEnd)
    {
        uint32_t right = child + 1;
        if (right < auiEnd && arFunctor(&self->data[child], &self->data[right]) < 0)
            child = right;
        if (arFunctor(&self->data[child], &value) < 0)
            break;
        self->data[auiStart] = self->data[child];
        auiStart = child;
        child = auiStart * 2 + 1;
    }
    self->data[auiStart] = value;
}
}   // namespace ns_ArrayBuildHeap_TESQuest

// @f4 0x1407fbbf0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_76fa7e9d {
extern "C" {
void __fastcall BGSStoryTeller_ShutDownQuestHelper(void* teller, void* quest);
}

struct CtxPair {
    void* p00;
    void* p08;
};
struct RemovableArr : public BSTArrayHeapAllocator, public BSTArrayBase {
    __forceinline uint64_t* Data() const { return static_cast<uint64_t*>(data); }
    __forceinline uint64_t* RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) { count = remain; }
        MoveItems(data, idx, size - count, count, sizeof(uint64_t));
        if (--size == 0) { return 0; }
        return Data() + idx;
    }
    __forceinline uint64_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) { size = 0; return 0; }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint64_t));
            --size;
        }
        if (size == 0) { return 0; }
        return Data() + idx;
    }
    // src: PC_PDB_2019 0x1407fbbf0
    void ForEachRemovable(CtxPair* ctx, bool fastRemove);
};

struct LocalEndIter {
    uint64_t* ptr;
    __forceinline LocalEndIter(const RemovableArr* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    __forceinline ~LocalEndIter() {}
};

void RemovableArr::ForEachRemovable(CtxPair* aFunctor, bool abRemoveFast) {
    uint64_t* it;
    if (size == 0) { it = 0; } else { it = Data(); }
    int result = 1;
    while (it != LocalEndIter(this).ptr && result == 1) {
        uint8_t* q = reinterpret_cast<uint8_t*>(*it);
        bool bshouldDelete = ((q[0xf4] & 1) == 0);
        if (bshouldDelete) {
            BGSStoryTeller_ShutDownQuestHelper(aFunctor->p00, q);
            *static_cast<uint8_t*>(aFunctor->p08) = 1;
        }
        if (bshouldDelete) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_76fa7e9d

// @f4 0x1407fbd50  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_a33c8ffa {
struct TESQuestData
{
    char pad[0xF4];
    union
    {
        unsigned char bFlags;
        unsigned short usFlags;  // src: PDB 1.10.155
    };
};

struct TESQuest
{
    TESQuestData data;

    bool IsSafeToFreeInfos();              // src: PDB 1.10.155
    void FreeAllChildData(bool aUnused);   // src: PDB 1.10.155
    void ClearAliases();                   // src: PDB 1.10.155
};

struct QuestArray
{
    BSTArrayHeapAllocator allocator;
    bool empty() const { return base.size == 0; }
    TESQuest** data() const { return (TESQuest**)allocator.data; }
    BSTArrayBase base;
};

struct IterState
{
    volatile unsigned int marker;
};

// BSTArray<TESQuest*,BSTArrayHeapAllocator>::ConditionalRemove<lambda_a33c8ffa58ff54e33633b4a41d50f124>  // src: PC_PDB_2019 0x1407fbd50
void BSTArray_ConditionalRemove_lambda_a33c8ffa(QuestArray* apArray, const void* aFunctor, bool abRemoveFast)
{
    unsigned int iterFlags = 0;
    IterState state;
    state.marker = 0;
    TESQuest** pCursor;
    if (apArray->base.size == 0)
        pCursor = nullptr;
    else
        pCursor = (TESQuest**)apArray->allocator.data;

    for (;;)
    {
        iterFlags |= 1u;
        unsigned int n = apArray->base.size;
        TESQuest** pEnd = n == 0 ? nullptr : (TESQuest**)apArray->allocator.data + n;
        bool bNotAtEnd = pCursor != pEnd;
        if ((iterFlags & 1u) != 0)
            iterFlags &= ~1u;
        if (!bNotAtEnd)
            break;

        if (pCursor[0]->IsSafeToFreeInfos())
        {
            pCursor[0]->FreeAllChildData(false);
            if ((pCursor[0]->data.bFlags & 1) != 0)
                goto erase;
            pCursor[0]->ClearAliases();
        }
        else
        {
            if ((pCursor[0]->data.bFlags & 1) == 0)
                goto next;
            if (((unsigned char)(pCursor[0]->data.usFlags >> 14) & 1) != 0)
                goto next;
        }

    erase:
        {
            unsigned int index = (unsigned int)(pCursor - (TESQuest**)apArray->allocator.data);
            bool bSetCursor;
            if (abRemoveFast)
            {
                unsigned int size = apArray->base.size;
                unsigned int toRemove = 1;
                unsigned int remaining = size - index - 1;
                if (remaining < toRemove)
                    toRemove = remaining;
                apArray->base.MoveItems(apArray->allocator.data, index, size - toRemove, toRemove, 8);
                bSetCursor = (--apArray->base.size != 0);
                if (!bSetCursor)
                {
                    pCursor = nullptr;
                    continue;
                }
            }
            else
            {
                unsigned int size = apArray->base.size;
                if (size == 1)
                {
                    if (apArray->allocator.data != nullptr)
                    {
                        apArray->base.size = 0;
                        pCursor = nullptr;
                        continue;
                    }
                }
                else
                {
                    apArray->base.MoveItems(apArray->allocator.data, index, index + 1, size - index - 1, 8);
                    --apArray->base.size;
                }
                bSetCursor = (apArray->base.size != 0);
                if (!bSetCursor)
                {
                    pCursor = nullptr;
                    continue;
                }
            }
            pCursor = (TESQuest**)apArray->allocator.data + index;
            continue;
        }

    next:
        ++pCursor;
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_a33c8ffa

// @f4 0x1407fbee0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_a8a72435 {
extern "C" int BGSStoryTeller_lambda_a8a72435_operator_call(void* ctx, uint64_t* item, bool* removeFlag);

struct UInt64Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint64_t* Data() const { return static_cast<uint64_t*>(data); }

    uint64_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint64_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint64_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint64_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt64EndIter {
    uint64_t* ptr;
    UInt64EndIter(const UInt64Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt64EndIter() {}
};

// Iterates 64-bit array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt64Array::ForEachRemovable(void* aFunctor, bool abRemoveFast) {
    bool bshouldDelete = false;
    uint64_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt64EndIter(this).ptr && result == 1) {
        bshouldDelete = false;
        result = BGSStoryTeller_lambda_a8a72435_operator_call(aFunctor, it, &bshouldDelete);
        if (bshouldDelete) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_a8a72435

// @f4 0x1407fc290  bscore/bstarrayalg.h:197
namespace ns_Find_BSTTuple_ArrayEqualFunctor {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    Entry* entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t first;
    uint32_t second;
};

int Find_BSTTuple_ArrayEqualFunctor(SearchArray* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int found = -1;
    for (uint64_t index = aiStartIndex; aiStartIndex < count; ++aiStartIndex, ++index)
    {
        if (found != -1)
            break;
        Entry* entry = &arArray->entries[index];
        if (entry->first == arValue->first && entry->second == arValue->second)
            found = (int)aiStartIndex;
    }
    return found;
}
}   // namespace ns_Find_BSTTuple_ArrayEqualFunctor

// @f4 0x1407fc2f0  bscore/bstarrayalg.h:220
struct PairKey {
    uint32_t first;
    uint32_t second;
};

struct PairArray {
    PairKey* items;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

int Find_BSTTuple_uint(PairArray* array, const PairKey* key)
{
    int found = -1;
    for (uint32_t index = 0; index < array->size && found == -1; ++index)
    {
        if (array->items[index].first == key->first && array->items[index].second == key->second)
            found = (int)index;
    }
    return found;
}

// @f4 0x1407fc410  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_GetRunningQuestTopicInfoFunctor {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct TESQuest {
    class GetAllMatchingInfosFunctor {};  // src: PDB 1.10.155
    uint8_t pad00[0xf4];
    uint16_t flags;  // src: PDB 1.10.155 (data.usFlags)
    bool GetAllMatchingInfos(GetAllMatchingInfosFunctor& matcher);  // src: PC_PDB_2019
};

struct GetRunningQuestTopicInfoFunctor {  // src: PDB 1.10.155
    uint8_t pad00[0x20];
    TESQuest::GetAllMatchingInfosFunctor Matcher;
};

struct QuestArray : BSTArrayHeapAllocator, BSTArrayBase {
    TESQuest** begin() const
    {
        return size == 0 ? nullptr : static_cast<TESQuest**>(data);
    }
    TESQuest** end() const
    {
        return size == 0 ? nullptr : static_cast<TESQuest**>(data) + size;
    }

    BSContainer::ForEachResult BSTArray_ForEach_GetRunningQuestTopicInfoFunctor(GetRunningQuestTopicInfoFunctor& functor) const;
};

// src: PC_PDB_2019 0x1407fc410
BSContainer::ForEachResult QuestArray::BSTArray_ForEach_GetRunningQuestTopicInfoFunctor(GetRunningQuestTopicInfoFunctor& functor) const
{
    TESQuest** pBuffer = begin();
    TESQuest** last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (pBuffer != last) {
        do {
            uint16_t flags = (*pBuffer)->flags;
            bool matched;
            if (((unsigned char)(flags >> 15) & 1) != 0 && ((unsigned char)(flags >> 14) & 1) == 0)
                matched = (*pBuffer)->GetAllMatchingInfos(functor.Matcher);
            else
                matched = false;
            result = static_cast<BSContainer::ForEachResult>(!matched);
            if (result != BSContainer::kContinue)
                break;
            ++pBuffer;
        } while (pBuffer != last);
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetRunningQuestTopicInfoFunctor

// @f4 0x1407fc4c0  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_RunQuestsFunctor {

class BGSStoryEvent;
class PeriodicUpdateTimer;
class BGSStoryTeller;
class TESObjectList;

struct QUEST_DATA
{
    float fQuestDelay;
    unsigned short sFlags;
    bool IsFlagSet(unsigned short ausFlag) const { return (sFlags & ausFlag) != 0; }
};

class TESQuest
{
public:
    bool FillAliases(const BGSStoryEvent* apEvent, PeriodicUpdateTimer* apTimer, bool* apbNeedsWait);
    void SetEnabled(bool abEnabled);

    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    uint64_t uiUnknown60; // meaning unknown
    uint64_t uiUnknown68; // meaning unknown
    uint64_t uiUnknown70; // meaning unknown
    uint64_t uiUnknown78; // meaning unknown
    uint64_t uiUnknown80; // meaning unknown
    uint64_t uiUnknown88; // meaning unknown
    uint64_t uiUnknown90; // meaning unknown
    uint64_t uiUnknown98; // meaning unknown
    uint64_t uiUnknownA0; // meaning unknown
    uint64_t uiUnknownA8; // meaning unknown
    uint64_t uiUnknownB0; // meaning unknown
    uint64_t uiUnknownB8; // meaning unknown
    uint64_t uiUnknownC0; // meaning unknown
    uint64_t uiUnknownC8; // meaning unknown
    uint64_t uiUnknownD0; // meaning unknown
    uint64_t uiUnknownD8; // meaning unknown
    uint64_t uiUnknownE0; // meaning unknown
    uint64_t uiUnknownE8; // meaning unknown
    QUEST_DATA data;
};

class BGSStoryTeller
{
public:
    void BeginStartUpQuest(TESQuest* apQuest);
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

namespace
{
    struct RunQuestsFunctor
    {
        BGSStoryTeller* pStoryTeller;

        void operator()(TESForm* apForm)
        {
            TESQuest* pQuest = reinterpret_cast<TESQuest*>(apForm);
            if (!pQuest || !pQuest->data.IsFlagSet(0x10))   // 0x10: meaning guessed (start-up quest)
                return;
            BGSStoryTeller* pTeller = pStoryTeller;
            if (!pQuest->FillAliases(0, 0, 0))
                pQuest->SetEnabled(false);
            else
                pTeller->BeginStartUpQuest(pQuest);
        }
    };
}

class TESDataHandler
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc);

    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    TESObjectList* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x1407fc4c0
template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc)
{
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it)
        arFunc(*it);
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, RunQuestsFunctor&);
}   // namespace ns_TESDataHandler_ForEachFormOfType_RunQuestsFunctor

// @f4 0x1407fc570  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_StartUpStartUpQuestsFunctor {


struct TESQuestData
{
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint32_t unkF0;
    uint16_t usFlags;
};

class TESQuest : public TESForm
{
public:
    TESQuestData kQuestData;

    bool IsStartGameEnabled() const { return (static_cast<uint8_t>(kQuestData.usFlags >> 4) & 1) != 0; }
    bool FillAliases(const BGSStoryEvent* apEvent, PeriodicUpdateTimer* apTimer, bool* apbAliasesFilled);
    void SetEnabled(bool abEnabled);
};


class BGSStoryTeller
{
public:
    bool GetIsQuestStarted(TESQuest* apQuest) const;
    void BeginStartUpQuest(TESQuest* apQuest);
};

extern BGSSaveLoadGame* pSaveLoadGame;
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        explicit iterator(T* apCur) : pCur(apCur) {}
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
        iterator& operator++() { ++pCur; return *this; }
        T& operator*() const { return *pCur; }

        T* pCur;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

struct TESDataHandlerHeader
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* pObjectList;
};

struct StartUpStartUpQuestsFunctor;

class TESDataHandler
{
public:
    void ForEachFormOfType(ENUM_FORM_ID aeType, StartUpStartUpQuestsFunctor& arFunc);

    TESDataHandlerHeader kHeader;
    BSTArray<TESForm*> pFormArrayA[159];
};

struct StartUpStartUpQuestsFunctor
{
    bool operator()(TESForm* apForm)
    {
        TESQuest* pQuest = static_cast<TESQuest*>(apForm);
        if (pQuest && pQuest->IsStartGameEnabled())
        {
            BGSChangeFlags kFlags = { 2 };
            if (!pSaveLoadGame->GetChange(pQuest, kFlags))
            {
                BGSStoryTeller* pStoryTeller = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
                if (!pStoryTeller->GetIsQuestStarted(pQuest))
                {
                    if (!pQuest->FillAliases(0, 0, 0))
                    {
                        pQuest->SetEnabled(false);
                    }
                    else
                    {
                        pStoryTeller->BeginStartUpQuest(pQuest);
                    }
                }
            }
        }
        return true;
    }
};

// src: PC_PDB_2019 0x1407fc570
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, StartUpStartUpQuestsFunctor& arFunc)
{
    BSTArray<TESForm*>& rArray = pFormArrayA[static_cast<int32_t>(aeType)];
    BSTArray<TESForm*>::iterator it = rArray.begin();
    BSTArray<TESForm*>::iterator itEnd = rArray.end();
    for (; it != itEnd; ++it)
    {
        if (!arFunc(*it))
            break;
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_StartUpStartUpQuestsFunctor

// @f4 0x1407fc640  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c8d321f0 {
int BGSStoryTeller_lambda_c8d321f0_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_lambda_c8d321f0(Table* table, void* aFunctor)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = BGSStoryTeller_lambda_c8d321f0_operator_call(aFunctor, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c8d321f0

// @f4 0x1407fc6e0  bscore/bstarrayalg.inl:148
namespace ns_HeapSort_TESQuest_int_cdecl_TESQuest_TESQuest_BSTArrayHeapAllocator {
template <class T>
inline void Exchange(T& first, T& second)
{
    T temp = first;
    first = second;
    second = temp;
}

struct HeapSort_TESQuest_int_cdecl_TESQuest_TESQuest_BSTArrayHeapAllocator_Heap {
    void** items;
    char unknown8[8];
    uint32_t count;

    void HeapSort_TESQuest_int_cdecl_TESQuest_TESQuest_BSTArrayHeapAllocator(void* compare);
};

void ArrayBuildHeap_TESQuest(HeapSort_TESQuest_int_cdecl_TESQuest_TESQuest_BSTArrayHeapAllocator_Heap* heap, uint32_t index, uint32_t size, void* compare);

// Sorts the array in place: builds a heap, then repeatedly moves the root to the end and sifts down.
void HeapSort_TESQuest_int_cdecl_TESQuest_TESQuest_BSTArrayHeapAllocator_Heap::HeapSort_TESQuest_int_cdecl_TESQuest_TESQuest_BSTArrayHeapAllocator(void* arFunctor)
{
    if (count > 1) {
        for (int index = (int)(count >> 1) - 1; index >= 0; index--) {
            ArrayBuildHeap_TESQuest(this, index, count, arFunctor);
        }
        for (int last = (int)count - 1; last > 0; last--) {
            Exchange(items[0], items[last]);
            ArrayBuildHeap_TESQuest(this, 0, last, arFunctor);
        }
    }
}
}   // namespace ns_HeapSort_TESQuest_int_cdecl_TESQuest_TESQuest_BSTArrayHeapAllocator

// @f4 0x1407fc780  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESQuest_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_TESQuest_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESQuest_ArrayEqualFunctor

// @f4 0x1407fc7e0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_TESQuest_BSTArrayHeapAllocator_TESQuest {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_TESQuest_BSTArrayHeapAllocator_TESQuest(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESQuest_BSTArrayHeapAllocator_TESQuest

// @f4 0x1407fc840  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_TESQuest_ctor_uint {
class TESQuest;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<TESQuest*>: a BSTArray<TESQuest*, BSScrapArrayAllocator>.
class TESQuestPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    TESQuestPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
TESQuestPtrScrapArray* TESQuestPtrScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(TESQuest*));
    return this;
}
}   // namespace ns_BSScrapArray_TESQuest_ctor_uint

// @f4 0x1407fc8b0  bscore/BSTArray.inl:56
namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_ctor_uint {
class TESQuest;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<TESQuest*, BSScrapArrayAllocator>
class TESQuestPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    TESQuestPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
TESQuestPtrScrapBSTArray* TESQuestPtrScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(TESQuest*));
    return this;
}
}   // namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_ctor_uint

// @f4 0x1407fc920  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESTopicInfo_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESTopicInfo_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESTopicInfo_BSTArrayHeapAllocator_ctor

// @f4 0x1407fc940  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_ctor_BGSStoryTeller {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_ctor_BGSStoryTeller(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_unsigned_int_BSTArrayHeapAllocator_ctor_BGSStoryTeller

// @f4 0x1407fca50  shared/radiant story/BGSStoryTeller.cpp:397
namespace ns_GetRunningQuestTopicInfoFunctor_ctor {
struct GetRunningQuestTopicInfoFunctor;

struct GetRunningQuestTopicInfoFunctor
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* pTopicInfo; // +0x18
    void* Matcher_pDialogueTopicInfoArray; // +0x20
    int Matcher_hActor; // +0x28
    int Matcher_hTarget; // +0x2c
    unsigned char Matcher_bIsConversation; // +0x30
    uint8_t pad31[0x7];
    void* Matcher_pPrevTopic; // +0x38
    void* Matcher_pInfo; // +0x40
    unsigned char Matcher_bDipFailure; // +0x48
    uint8_t pad49[0x3];
    int Matcher_eType; // +0x4c
    int Matcher_eSubtype; // +0x50
    uint8_t pad54[0x4];
    void* Matcher_pBranch; // +0x58
    void* Matcher_pKeyword; // +0x60
    unsigned char Matcher_bDone; // +0x68
};

extern int BSUntypedPointerHandle_21_5_hNull;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* GetRunningQuestTopicInfoFunctor_ctor(GetRunningQuestTopicInfoFunctor* apArg1)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor(&apArg1->m10);
    apArg1->pTopicInfo = 0;
    (&apArg1->Matcher_pDialogueTopicInfoArray)[0] = 0;
    apArg1->Matcher_hActor = BSUntypedPointerHandle_21_5_hNull;
    apArg1->Matcher_hTarget = BSUntypedPointerHandle_21_5_hNull;
    (&apArg1->Matcher_bIsConversation)[0] = 0;
    apArg1->Matcher_pPrevTopic = 0;
    apArg1->Matcher_pInfo = 0;
    apArg1->Matcher_bDipFailure = 0;
    apArg1->Matcher_eType = 8;
    apArg1->Matcher_eSubtype = 0x7d;
    apArg1->Matcher_pBranch = 0;
    apArg1->Matcher_pKeyword = 0;
    apArg1->Matcher_bDone = 0;
    (&apArg1->Matcher_pDialogueTopicInfoArray)[0] = apArg1;
    return apArg1;
}
}   // namespace ns_GetRunningQuestTopicInfoFunctor_ctor

// @f4 0x1407fcaf0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESTopicInfo_BSTArrayHeapAllocator_dtor {
struct TESTopicInfo;  // TESTopicInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>
struct TESTopicInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESTopicInfo_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESTopicInfoPtrArray::BSTArray_TESTopicInfo_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESTopicInfo_BSTArrayHeapAllocator_dtor

// @f4 0x1407fcb70
namespace ns_GetRunningQuestTopicInfoFunctor_dtor {
struct GetRunningQuestTopicInfoFunctor : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(GetRunningQuestTopicInfoFunctor* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void GetRunningQuestTopicInfoFunctor_dtor(GetRunningQuestTopicInfoFunctor* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_GetRunningQuestTopicInfoFunctor_dtor

// @f4 0x1407fcbe0  shared/radiant story/BGSStoryTeller.cpp:403
extern bool TESQuest_GetAllMatchingInfos(void *object, void *context);
inline bool HasObjectWordFlag(uint16_t flags, uint32_t bit) {
  return (flags >> bit) & 1;
}
inline bool ObjectMatchesEmbeddedContext(void *owner, void *object) {
  uint16_t flags = *reinterpret_cast<const uint16_t *>(
      static_cast<const uint8_t *>(object) + 0xF4);
  if (HasObjectWordFlag(flags, 15) && !HasObjectWordFlag(flags, 14))
    return TESQuest_GetAllMatchingInfos(object, static_cast<uint8_t *>(owner) + 0x20);
  return false;
}
// src: reasoned — inverts the guarded object/context matching query.
uint32_t IsObjectOutsideEmbeddedContext(void *owner, void *object) {
  return !ObjectMatchesEmbeddedContext(owner, object);
}

// @f4 0x1407fcc30  shared/radiant story/BGSStoryTeller.cpp:792
namespace ns_RunQuestsFunctor_operator_call {
// src: PC_PDB_2019 0x1407fcc30 (declaration types; members are read and written at byte offsets)

struct TESQuest
{
    uint8_t pad0[0xf4];
    uint16_t flags;

    bool StartsEnabled() const { return ((flags >> 4) & 1) != 0; }
};

bool TESQuest_FillAliases(TESQuest*, void*, void*, bool*);
void TESQuest_SetEnabled(TESQuest*, bool);
void BGSStoryTeller_BeginStartUpQuest(void*, TESQuest*);

struct Functor
{
    void* storyTeller;

    uint32_t RunQuestsFunctor_operator_call(TESQuest* quest);
};

uint32_t Functor::RunQuestsFunctor_operator_call(TESQuest* apForm)
{
    if (apForm && apForm->StartsEnabled()) {
        void* teller = storyTeller;
        if (!TESQuest_FillAliases(apForm, 0, 0, 0)) {
            TESQuest_SetEnabled(apForm, false);
        } else {
            BGSStoryTeller_BeginStartUpQuest(teller, apForm);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_RunQuestsFunctor_operator_call

// @f4 0x1407fcca0  shared/radiant story/BGSStoryTeller.cpp:850
namespace ns_StartUpStartUpQuestsFunctor_operator_call {
struct QUEST_DATA {
 float fQuestDelayTime;unsigned short usFlags;unsigned char ucPriority,ucQuestType;
 bool TestFlag(unsigned int bit)const {unsigned char shifted=static_cast<unsigned char>(usFlags>>bit);return (shifted&1)!=0;}
};
class TESQuest:public TESForm {public:const QUEST_DATA& Data()const{return *reinterpret_cast<const QUEST_DATA*>(reinterpret_cast<const char*>(this)+240);}};
struct BGSChangeFlags {unsigned int flags;BGSChangeFlags(unsigned int value):flags(value){}};
class BGSSaveLoadGame {public:bool GetChange(TESForm*,BGSChangeFlags);};
class BGSStoryTeller {public:bool GetIsQuestStarted(TESQuest*)const;};
extern BGSSaveLoadGame* pSaveLoadGame;
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern void BeginStartUpQuest_bool_BGSStoryTeller(bool,BGSStoryTeller*,TESQuest*);
namespace BSContainer {enum ForEachResult {STOP,CONTINUE};}
namespace {
struct StartUpStartUpQuestsFunctor {BSContainer::ForEachResult operator()(TESForm*);};
// src: PC_PDB_2019 0x1407fcca0
BSContainer::ForEachResult StartUpStartUpQuestsFunctor::operator()(TESForm* apForm) {
 TESQuest* quest=static_cast<TESQuest*>(apForm);
 if(quest && quest->Data().TestFlag(4) && !pSaveLoadGame->GetChange(apForm,BGSChangeFlags(2)) && !BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->GetIsQuestStarted(quest))BeginStartUpQuest_bool_BGSStoryTeller(false,BSTSingletonSDMBase_pinstanceS_BGSStoryTeller,quest);
 return BSContainer::CONTINUE;
}
}
}   // namespace ns_StartUpStartUpQuestsFunctor_operator_call

// @f4 0x1407fcd10
namespace ns_BSTEventSink_TESQuestStageItemDoneEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_TESQuestStageItemDoneEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_TESQuestStageItemDoneEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_TESQuestStageItemDoneEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_TESQuestStageItemDoneEvent_scalar_deleting_dtor

// @f4 0x1407fcd60
namespace ns_BGSStoryTeller_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSStoryTeller_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSStoryTeller_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSStoryTeller_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSStoryTeller_scalar_deleting_dtor

// @f4 0x1407fce80  shared/radiant story/BGSStoryTeller.cpp:745
void TESQuest_SetEnabled(void*, int);
uint8_t TESQuest_FillAliases(void*, int, int, int);
void BGSStoryTeller_BeginStartUpQuest(void*, void*);

void BeginStartUpQuest_bool_BGSStoryTeller(void*, void* object, void* object2)
{
    if (TESQuest_FillAliases(object2, 0, 0, 0) == 0) {
        TESQuest_SetEnabled(object2, 0);
        return;
    }
    BGSStoryTeller_BeginStartUpQuest(object, object2);
}

// @f4 0x1407fced0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESTopicInfo_BSTArrayHeapAllocator_Clear {
struct TESTopicInfo;  // TESTopicInfo

// BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>
struct TESTopicInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESTopicInfoPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESTopicInfo_BSTArrayHeapAllocator_Clear

// @f4 0x1407fcf60  bscore/BSTArray.inl:1486
namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_TESQuest_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_TESQuest_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_InitialReserve

// @f4 0x1407fcfa0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BGSStoryTeller {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BGSStoryTeller(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BGSStoryTeller(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_BGSStoryTeller

// @f4 0x1407fcfe0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_TESTopicInfo_BSTArrayHeapAllocator_MoveItems {
struct TESTopicInfo;  // TESTopicInfo

// BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>
struct TESTopicInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESTopicInfoPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(TESTopicInfo*));
}
}   // namespace ns_BSTArray_TESTopicInfo_BSTArrayHeapAllocator_MoveItems

// @f4 0x1407fd010  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_MoveItems {
struct BGSStoryEvent;  // BGSStoryEvent

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSStoryEventArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 56  /* sizeof(BGSStoryEvent) */);
}
}   // namespace ns_BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x1407fd210  bscore/BSTArray.inl:1040
void BSTArray_TESTopicInfo_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x1407fd270  bscore/BSTArray.inl:1040
void BSTArray_BGSStoryEvent_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 56);
        array->elements.size -= count;
    }
}

// @f4 0x1407fd2d0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_TESQuest_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_TESQuest_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1407fd370  bscore/BSTArray.inl:1121
namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_TESQuest_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_TESQuest_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1407fd400  bscore/BSTArray.inl:1146
void BSTArray_TESQuest_BSTArrayHeapAllocator_RemoveFast_uint(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x1407fd460  bscore/BSPrecisionTimer.h:89
// src: reasoned name - builds a sized handle from a scale factor.
extern float BSPrecisionTimer_fFrequencyMS;
extern void* BSPrecisionTimer_GetTimer(void*, float);

struct SizedHandle
{
    void*   handle;  // 0x00
    int64_t size;    // 0x08
    int32_t field10; // 0x10
    bool    field14; // 0x14
};

void BuildSizedHandle(SizedHandle* self, float b)
{
    self->field10 = 0;
    self->field14 = false;
    self->handle = BSPrecisionTimer_GetTimer(self, b);
    self->size = static_cast<int64_t>(BSPrecisionTimer_fFrequencyMS * b);
}

// @f4 0x1407fd4b0  bscore/BSTArray.inl:451
namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_TESQuest_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_TESQuest_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_TESQuest_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x142a6b4a0  bscore/bscoremath.h:47
extern float DEG_1_BGSStoryTeller;
extern float DEG_15_BGSStoryTeller;

// Derives one global setting from another at startup.
void init_DEG_15_BGSStoryTeller()
{
    DEG_15_BGSStoryTeller = DEG_1_BGSStoryTeller * 15.0f;
}

// @f4 0x142a6b4c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSStoryTeller {
extern float DEG_TO_RAD_BGSStoryTeller;
extern float DEG_1_BGSStoryTeller;

void init_DEG_1_BGSStoryTeller()
{
    DEG_1_BGSStoryTeller = DEG_TO_RAD_BGSStoryTeller;
}
}   // namespace ns_init_DEG_1_BGSStoryTeller

// @f4 0x142a6b4e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSStoryTeller[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSStoryTeller()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSStoryTeller, 0);
}

// @f4 0x142a6b4f0  shared/radiant story/BGSStoryTeller.cpp:62
extern uint32_t FindQuestLock_uiLockCount;

void init_FindQuestLock()
{
    FindQuestLock_uiLockCount = 0;
}

// @f4 0x142a6b500  shared/radiant story/BGSStoryTeller.cpp:60
extern uint32_t QuestArrayLock_uiLockCount;

void init_QuestArrayLock()
{
    QuestArrayLock_uiLockCount = 0;
}

// @f4 0x142a6b510  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSStoryTeller {
extern float fHk2BSScaleSC_BGSStoryTeller;
extern float fBS2HkScaleSC_BGSStoryTeller;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSStoryTeller()
{
    fBS2HkScaleSC_BGSStoryTeller = 1.0f / fHk2BSScaleSC_BGSStoryTeller;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSStoryTeller

// @f4 0x142a6b530  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSStoryTeller {
extern float DEG_15_BGSStoryTeller;
extern float fMaxAngleToConsiderForwardC_BGSStoryTeller;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSStoryTeller()
{
    fMaxAngleToConsiderForwardC_BGSStoryTeller = DEG_15_BGSStoryTeller;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSStoryTeller

// @f4 0x142a6b550  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSStoryTeller {
extern float DEG_1_BGSStoryTeller;
extern float fSmallAngleS_BGSStoryTeller;

void init_Movement_Constants_fSmallAngleS_BGSStoryTeller()
{
    fSmallAngleS_BGSStoryTeller = DEG_1_BGSStoryTeller;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSStoryTeller

// @f4 0x142a6b570  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSStoryTeller;
extern float fSmallAngleSpeedS_BGSStoryTeller;

void init_Movement_Constants_fSmallAngleSpeedS_BGSStoryTeller()
{
    fSmallAngleSpeedS_BGSStoryTeller = DEG_1_BGSStoryTeller;
}

// @f4 0x142a6b600  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSStoryTeller {
extern float fBS2HkScaleSC_BGSStoryTeller;
extern float vBS2HkScaleSC_BGSStoryTeller;
extern float vBS2HkScaleSC_m128_f32_1_BGSStoryTeller;
extern float vBS2HkScaleSC_m128_f32_2_BGSStoryTeller;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSStoryTeller()
{
    vBS2HkScaleSC_BGSStoryTeller = fBS2HkScaleSC_BGSStoryTeller;
    vBS2HkScaleSC_m128_f32_1_BGSStoryTeller = fBS2HkScaleSC_BGSStoryTeller;
    vBS2HkScaleSC_m128_f32_2_BGSStoryTeller = fBS2HkScaleSC_BGSStoryTeller;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSStoryTeller

// @f4 0x142a6b630  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSStoryTeller {
extern float fHk2BSScaleSC_BGSStoryTeller;
extern float vHk2BSScaleSC_BGSStoryTeller;
extern float vHk2BSScaleSC_m128_f32_1_BGSStoryTeller;
extern float vHk2BSScaleSC_m128_f32_2_BGSStoryTeller;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSStoryTeller()
{
    vHk2BSScaleSC_BGSStoryTeller = fHk2BSScaleSC_BGSStoryTeller;
    vHk2BSScaleSC_m128_f32_1_BGSStoryTeller = fHk2BSScaleSC_BGSStoryTeller;
    vHk2BSScaleSC_m128_f32_2_BGSStoryTeller = fHk2BSScaleSC_BGSStoryTeller;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSStoryTeller

// @f4 0x142bc2180
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bc2210
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fStoryTellerQuestFindTime:General".
extern SettingT<INISettingCollection> fStoryTellerQuestFindTime;

// Exit-time destructor of the INI setting "fStoryTellerQuestFindTime:General".  src: STRING "fStoryTellerQuestFindTime:General" (the setting's key)
void DestroyINISetting_fStoryTellerQuestFindTime_General()
{
    fStoryTellerQuestFindTime.~SettingT();
}
