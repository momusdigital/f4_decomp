// Functions of shared/tesforms/character/BGSQuestObjective in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/ArenaPage.h"
#include "shared/BSTArrayIterator.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/DispatchSink.h"
#include "shared/DispatchView.h"
#include "shared/Dispatcher.h"
#include "shared/EventSourceSpinLock.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/NodeQueue.h"
#include "shared/ObjectArena.h"
#include "shared/OwnerStandIn.h"
#include "shared/Page.h"
#include "shared/Position.h"
#include "shared/QueueNode.h"
#include "shared/ConditionCheckParams.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/TESCondition.h"
#include "types/BGSQuestObjective.h"
#include "types/TESQuestTarget.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/ScrapHeap.h"
#include "types/TESConditionItem.h"
#include "types/BGSKeyword.h"
#include "types/QuestTargetArray.h"
#include "enums/QUEST_OBJECTIVE_STATE.h"

// @f4 0x140577150  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSQuestObjective_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSQuestObjective_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSQuestObjective_lambda_3917b636_operator_call

// @f4 0x1405771a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSQuestObjective_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSQuestObjective_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSQuestObjective_lambda_4b841932_operator_call

// @f4 0x140577210  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int BGSQuestObjective_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140577270  bsmain/Setting.h:728
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int BGSQuestObjective_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}

// @f4 0x1405772b0  shared/tesforms/character/BGSQuestObjective.cpp:365
namespace ns_QuestTargetArray_ctor {
uint64_t BSTArray_TESQuestTarget_BSTArrayHeapAllocator_ctor();

extern uint32_t uQuestTargetRepathInterval_uValue_str;

uint64_t QuestTargetArray_ctor(QuestTargetArray* self)
{
    BSTArray_TESQuestTarget_BSTArrayHeapAllocator_ctor();
    const uint64_t callResult2 = GetTickCount64();
    const uint32_t value3 = uQuestTargetRepathInterval_uValue_str;
    self->uiNextRepath = (static_cast<uint64_t>((value3 * 0x3e8)) + callResult2);
    return reinterpret_cast<uint64_t>(self);
}
}   // namespace ns_QuestTargetArray_ctor

// @f4 0x1405772f0  shared/tesforms/character/BGSQuestObjective.cpp:372
namespace ns_QuestTargetArray_CheckRepath {
extern uint32_t uQuestTargetRepathInterval_uValue_str;

uint8_t QuestTargetArray_CheckRepath(QuestTargetArray* self)
{
    const uint64_t callResult1 = GetTickCount64();
    const uint64_t value2 = self->uiNextRepath;
    if (!(callResult1 < value2)) {
        const uint32_t value3 = uQuestTargetRepathInterval_uValue_str;
        self->uiNextRepath = (static_cast<uint64_t>((value3 * 0x3e8)) + callResult1);
        return 1;
    }
    return 0;
}
}   // namespace ns_QuestTargetArray_CheckRepath

// @f4 0x140577330  shared/tesforms/character/BGSQuestObjective.cpp:59
namespace ns_BGSQuestObjective_ctor {
// Constructors/helpers called by this initializer.
extern "C" {
void BGSLocalizedString_ctor(void* p);
void BGSLocalizedString_SetString(void* p, const char* name);
extern const char str_empty[];
}

// Stand-in layout for the object this initializer resets.
struct BGSQuestObjective {
    uint64_t strDisplayText;   // 0x00
    uint64_t pOwnerQuest;   // 0x08
    uint64_t pTargetsA;   // 0x10
    uint32_t uiNumTargets;   // 0x18
    uint16_t usIndex;   // 0x1c
    uint16_t unk1e;   // 0x1e
    uint32_t uiFlags;   // 0x20
};

BGSQuestObjective* BGSQuestObjective_ctor(BGSQuestObjective* self) {
    BGSLocalizedString_ctor(self);
    self->usIndex = 0;
    BGSLocalizedString_SetString(self, str_empty);
    self->unk1e = 0;
    self->pOwnerQuest = 0;
    self->uiFlags = 0;
    self->uiNumTargets = 0;
    self->pTargetsA = 0;
    return self;
}
}   // namespace ns_BGSQuestObjective_ctor

// @f4 0x140577380  shared/tesforms/character/BGSQuestObjective.cpp:64
void BGSQuestObjective_ClearTargetList(void*);
void BSFixedStringCS_dtor(void*);

void BGSQuestObjective_dtor(void* apArg1)
{
    BGSQuestObjective_ClearTargetList(apArg1);
    BSFixedStringCS_dtor(apArg1);
}

// @f4 0x1405773b0  shared/tesforms/character/BGSQuestObjective.cpp:69
namespace ns_BGSQuestObjective_InitializeData {
struct BGSQuestObjective;

struct BGSQuestObjective
{
	char pad00[0x8];
	unsigned __int64 pOwnerQuest;
	unsigned __int64 pTargetsA;
	unsigned int uiNumTargets;
	unsigned short usIndex;
	unsigned short u1e;
	unsigned int uiFlags;
    void InitializeData();
};

extern char str_empty[];
unsigned __int64 BGSLocalizedString_SetString(BGSQuestObjective*, void*);

void BGSQuestObjective::InitializeData()
{
	usIndex = 0;
	unsigned __int64 setString = BGSLocalizedString_SetString(this, str_empty);
	unsigned __int64 v0 = setString;
	u1e = 0;
	pOwnerQuest = 0;
	uiFlags = 0;
	uiNumTargets = 0;
	pTargetsA = 0;
}
}   // namespace ns_BGSQuestObjective_InitializeData

// @f4 0x140577410  shared/tesforms/character/BGSQuestObjective.cpp:86
namespace ns_BGSQuestObjective_InitItem {
class TESQuest;
struct BGSQuestObjective
{
    uint8_t unknown000[0x8];
    void* pOwnerQuest;
    void** pTargetsA;
    uint32_t uiNumTargets;
    uint8_t unknown01c[0x2];
    uint8_t bInitialized;
    void InitItem(TESQuest* value);
};

void TESQuestTarget_InitItem(void* item, void* value);

void BGSQuestObjective::InitItem(TESQuest* apUser)
{
    if (bInitialized == 0)
    {
        pOwnerQuest = apUser;
        for (uint32_t i = 0; i < uiNumTargets; ++i)
            TESQuestTarget_InitItem(pTargetsA[i], apUser);
        bInitialized = 1;
    }
}
}   // namespace ns_BGSQuestObjective_InitItem

// @f4 0x140577480  shared/tesforms/character/BGSQuestObjective.cpp:113
struct Reader {
    uint8_t unk00[0x2b8];
    uint32_t unk2b8;
};

struct Target {
    uint8_t unk00[0x1c];
    uint16_t unk1c;
    uint32_t unk20;
};

uint32_t TESFile_GetTESChunk(Reader* reader);
void TESFile_GetChunkData_uint(Reader* reader, void* buffer, uint32_t size);
bool TESFile_NextChunk(Reader* reader);
void BGSLocalizedString_LoadChunk(Target* target, Reader* reader);

void BGSQuestObjective_Load(Target* target, Reader* reader)
{
    uint32_t tag = TESFile_GetTESChunk(reader);
    if (tag == 0)
        return;

    for (;;) {
        switch (tag) {
        case 0x4A424F51u:
            if (reader->unk2b8 == 4) {
                uint32_t buffer = 0;
                TESFile_GetChunkData_uint(reader, &buffer, 4);
                target->unk1c = (uint16_t)buffer;
            } else {
                TESFile_GetChunkData_uint(reader, &target->unk1c, 2);
            }
            break;
        case 0x4D414E46u:
            TESFile_GetChunkData_uint(reader, &target->unk20, 4);
            break;
        case 0x4D414E4Eu:
            BGSLocalizedString_LoadChunk(target, reader);
            return;
        }
        if (!TESFile_NextChunk(reader))
            return;
        tag = TESFile_GetTESChunk(reader);
        if (tag == 0)
            return;
    }
}

// @f4 0x140577650  shared/tesforms/character/BGSQuestObjective.cpp:174
namespace ns_BGSQuestObjective_RemoveTarget {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

struct TESQuestTarget {
    void TESQuestTarget_dtor();
};

class TESQuest;
struct BGSQuestObjective {
    void* strDisplayText;
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    uint32_t uiNumTargets;

    void BGSQuestObjective_RemoveTarget(TESQuestTarget* item);
};

// Removes the item from the list, destroys it, and frees the list storage once it is empty.
void BGSQuestObjective::BGSQuestObjective_RemoveTarget(TESQuestTarget* apTarget)
{
    if (uiNumTargets == 0)
        return;
    bool notFound = true;
    uint32_t i = 0;
    for (i = 0; i < uiNumTargets && notFound; ++i)
        notFound = apTarget != pTargetsA[i];
    if (!notFound) {
        for (; i < uiNumTargets; ++i)
            pTargetsA[i - 1] = pTargetsA[i];
        if (apTarget) {
            apTarget->TESQuestTarget_dtor();
            FreeMemory(apTarget);
        }
        if (--uiNumTargets == 0) {
            FreeMemory(pTargetsA);
            pTargetsA = 0;
        }
    }
}
}   // namespace ns_BGSQuestObjective_RemoveTarget

// @f4 0x140577760  shared/tesforms/character/BGSQuestObjective.cpp:161
namespace ns_BGSQuestObjective_ClearTargetList {

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void TESQuestTarget_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BGSQuestObjective_ClearTargetList(BGSQuestObjective* apThis)
{
    if (apThis->pTargetsA != 0)
    {
        unsigned int i = 0;
        if (i < apThis->uiNumTargets)
        {
            do
            {
                void* target = (apThis->pTargetsA)[i];
                if (target != 0)
                {
                    TESQuestTarget_dtor(target);
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, target, 0);
                }
                ++i;
            } while (i < apThis->uiNumTargets);
        }
        void* targets = apThis->pTargetsA;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, targets, 0);
        apThis->pTargetsA = 0;
        apThis->uiNumTargets = 0;
    }
}
}   // namespace ns_BGSQuestObjective_ClearTargetList

// @f4 0x140577840  shared/tesforms/character/BGSQuestObjective.cpp:275
namespace ns_BGSQuestObjective_SetState {
class TESQuest
{
public:
    virtual ~TESQuest();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V5();
    virtual void V6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(uint32_t flags);

    uint32_t GetID() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x50); }
    uint16_t GetFlags() const { return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const uint8_t*>(this) + 0xF4); }
    uint8_t GetKind() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xF7); }
    bool IsFlag0() const { return GetFlags() & 1; }
    bool IsFlag1() const { return (GetFlags() >> 1) & 1; }
    bool IsFlag7() const { return (GetFlags() >> 7) & 1; }
};

class BGSQuestObjective;

struct StateChangeEvent
{
    int32_t oldState;
    int32_t newState;
    BGSQuestObjective* owner;
};

class LocalBSTEventSource;
LocalBSTEventSource* GetEventSource();
void BSTEventSource_ObjectiveState_Event_Notify(LocalBSTEventSource* source, const StateChangeEvent* event);
void TESQuest_OnObjectiveDisplayed(TESQuest* target);
void PlayerCharacter_UpdateInstancedQuestObjective(void* manager, BGSQuestObjective* owner, uint32_t id);
extern void* pPlayer_2;

class BGSQuestObjective
{
public:
    void* strDisplayText;
    TESQuest* pOwnerQuest;
    void* pTargetsA;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1A;
    uint8_t unk1B;
    uint8_t unk1C;
    uint8_t unk1D;
    uint8_t bInitialized;
    int8_t cState;

    void BGSQuestObjective_SetState(uint32_t newState);
    void BGSQuestObjective_SetORedObjectiveStates(uint32_t newState);
    void SendHUDMessage_DisplayObjectiveStarted();
    void SendHUDMessage_DisplayObjectiveComplete();
    void SendHUDMessage_DisplayObjectiveFailed();
};

// Switches the owner to a new state, runs the per-state hooks and sends the change event.
void BGSQuestObjective::BGSQuestObjective_SetState(uint32_t aeNewState)
{
    TESQuest* current = pOwnerQuest;
    if (current && (current->IsFlag0() || current->IsFlag7()))
    {
        current->AddChange(0x20000000);
        if (aeNewState != QOS_DISPLAYED)
        {
            if (aeNewState - 2 <= 3)
                BGSQuestObjective_SetORedObjectiveStates(aeNewState);
        }
        else
        {
            TESQuest_OnObjectiveDisplayed(current);
            SendHUDMessage_DisplayObjectiveStarted();
        }
        if (cState == 1 && (!current->IsFlag1() || current->GetKind() == 6))
        {
            if (aeNewState == QOS_COMPLETED_DISPLAYED)
                SendHUDMessage_DisplayObjectiveComplete();
            else if (aeNewState == QOS_FAILED_DISPLAYED)
                SendHUDMessage_DisplayObjectiveFailed();
        }
        StateChangeEvent event = { cState, static_cast<int32_t>(aeNewState), this };
        BSTEventSource_ObjectiveState_Event_Notify(GetEventSource(), &event);
        cState = static_cast<int8_t>(aeNewState);
        PlayerCharacter_UpdateInstancedQuestObjective(pPlayer_2, this, current->GetID());
    }
}
}   // namespace ns_BGSQuestObjective_SetState

// @f4 0x140577940  shared/tesforms/character/BGSQuestObjective.cpp:246
namespace ns_BGSQuestObjective_UpdateCurrentTargetList_QuestTargetArray {
struct Scratch_BGSQuestObjective_UpdateCurrentTargetList {
    void* field0;
    void* field8;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    uint32_t field60;
    uint32_t field64;
};

uint8_t* ConditionCheckParams_ctor_TESCondition(uint8_t* buf);
void ConditionCheckParams_InitFromForm(uint8_t* buf, void* arg);

struct Job_BGSQuestObjective_UpdateCurrentTargetList {
    void* source;
    void* target;
    uint8_t* buffer;
    uint8_t flag;
};

class TESQuest;
struct BGSQuestObjective {
    void* strDisplayText;
    TESQuest* pOwnerQuest;
    void* pTargetsA;
    uint32_t uiNumTargets;
    uint16_t usIndex;
    uint8_t bInitialized;
    uint8_t cState;
    void BGSQuestObjective_UpdateCurrentTargetList(void* source, bool flag);
};

void BGSQuestObjective_VisitTargets_TargetListUpdater_TESQuestTarget(BGSQuestObjective* self, Job_BGSQuestObjective_UpdateCurrentTargetList* job);

void BGSQuestObjective::BGSQuestObjective_UpdateCurrentTargetList(void* arTargetArray, bool abPath)
{
    if (cState == 1) {
        Scratch_BGSQuestObjective_UpdateCurrentTargetList paramdata;
        uint8_t* buf = (uint8_t*)&paramdata;
        ConditionCheckParams_ctor_TESCondition(buf);
        ConditionCheckParams_InitFromForm(buf, pOwnerQuest);
        Job_BGSQuestObjective_UpdateCurrentTargetList updater;
        updater.source = arTargetArray;
        updater.target = pOwnerQuest;
        updater.buffer = buf;
        updater.flag = abPath;
        BGSQuestObjective_VisitTargets_TargetListUpdater_TESQuestTarget(this, &updater);
    }
}
}   // namespace ns_BGSQuestObjective_UpdateCurrentTargetList_QuestTargetArray

// @f4 0x1405779c0  shared/tesforms/character/BGSQuestObjective.cpp:261
namespace ns_BGSQuestObjective_UpdateCurrentTargetList_BSScrapArray {
struct TESQuest {};

template <class T>
struct BSScrapArray
{
    void* elems;
    unsigned int count;
    unsigned int capacity;
};


struct TargetListUpdater
{
    BSScrapArray<TESQuestTarget*>* ArrayToFill; // 0x00
    TESQuest* pOwnerQuest;                     // 0x08
    ConditionCheckParams* ParamData;           // 0x10
    bool bPath;                                // 0x18
};

extern "C" void ConditionCheckParams_ctor_TESCondition(ConditionCheckParams* params);
extern "C" void ConditionCheckParams_InitFromForm(ConditionCheckParams* params, TESQuest* quest);
extern "C" void BGSQuestObjective_VisitTargets_TargetListUpdater_BSScrapArrayAllocator(void* self, TargetListUpdater* updater);

struct BGSQuestObjective
{
    unsigned char strDisplayText[8]; // 0x00
    TESQuest* pOwnerQuest;           // 0x08
    TESQuestTarget** pTargetsA;      // 0x10
    unsigned int uiNumTargets;       // 0x18
    unsigned short usIndex;          // 0x1c
    bool bInitialized;               // 0x1e
    char cState;                     // 0x1f
    unsigned int uiFlags;            // 0x20

    void UpdateCurrentTargetList(BSScrapArray<TESQuestTarget*>& arTargetArray, bool abPath);
};

// src: PC_PDB_2019 0x1405779c0
void BGSQuestObjective::UpdateCurrentTargetList(BSScrapArray<TESQuestTarget*>& arTargetArray, bool abPath)
{
    if (cState == 1)
    {
        ConditionCheckParams paramdata;
        ConditionCheckParams_ctor_TESCondition(&paramdata);
        ConditionCheckParams_InitFromForm(&paramdata, pOwnerQuest);

        TargetListUpdater updater;
        updater.pOwnerQuest = pOwnerQuest;
        updater.ArrayToFill = &arTargetArray;
        updater.bPath = abPath;
        updater.ParamData = &paramdata;
        BGSQuestObjective_VisitTargets_TargetListUpdater_BSScrapArrayAllocator(this, &updater);
    }
}
}   // namespace ns_BGSQuestObjective_UpdateCurrentTargetList_BSScrapArray

// @f4 0x140577a40  shared/tesforms/character/BGSQuestObjective.cpp:338
namespace ns_BGSQuestObjective_SetORedObjectiveStates {

template <class T, class Alloc, unsigned N>
class BSTObjectArena : private Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *endPos;
  T *beginPos;
  unsigned size;
  BSTObjectArena()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  ~BSTObjectArena() throw();
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *value, Page *page) : value(value), page(page) {}
    void advance() {
      ++value;
      if (value >= page->entries + N) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    T *current = endPos;
    if (tail && current >= tail->entries + N && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
};

class BGSQuestObjective;
class TESQuest {
public:
  char pad0[0x50];
  unsigned int uiInstanceID;
  void GetObjectiveORBlock(
      BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32> &arArray,
      BGSQuestObjective *apObjective) throw();
};
class PlayerCharacter {
public:
  void UpdateInstancedQuestObjective(BGSQuestObjective *apObj,
                                     unsigned int auiInstanceID) throw();
};
extern PlayerCharacter *pPlayer_2;

enum QUEST_OBJECTIVE_STATE {
  QOS_DORMANT = 0,
  QOS_DISPLAYED = 1,
  QOS_COMPLETED = 2,
  QOS_COMPLETED_DISPLAYED = 3,
  QOS_FAILED = 4,
  QOS_FAILED_DISPLAYED = 5,
  QOS_DISPLAYED_ALL = 7
};

class BGSQuestObjective {
public:
  const char *strDisplayText;
  TESQuest *pOwnerQuest;
  void **pTargetsA;
  unsigned int uiNumTargets;
  unsigned short usIndex;
  bool bInitialized;
  char cState;
  unsigned int uiFlags;

  static bool IsDisplayed(QUEST_OBJECTIVE_STATE aeState) {
    return (aeState == QOS_DISPLAYED || aeState == QOS_COMPLETED_DISPLAYED ||
            aeState == QOS_FAILED_DISPLAYED);
  }
  bool IsStateDisplayed() const {
    return (cState == QOS_DISPLAYED || cState == QOS_COMPLETED_DISPLAYED ||
            cState == QOS_FAILED_DISPLAYED);
  }
  void SetORedObjectiveStates(QUEST_OBJECTIVE_STATE aeNewState);
};

// src: PC_PDB_2019 0x140577a40
void BGSQuestObjective::SetORedObjectiveStates(QUEST_OBJECTIVE_STATE aeNewState) {
  BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32> objectivesA;
  bool bDisplayed = IsDisplayed(aeNewState);
  pOwnerQuest->GetObjectiveORBlock(objectivesA, this);
  BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator it =
      objectivesA.begin();
  BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>::Iterator end =
      objectivesA.end();
  for (; it.value != end.value; it.advance()) {
    BGSQuestObjective *pObjective = *it.value;
    if (pObjective && pObjective != this &&
        pObjective->IsStateDisplayed() == bDisplayed) {
      pObjective->cState = (char)aeNewState;
      pPlayer_2->UpdateInstancedQuestObjective(
          pObjective, pObjective->pOwnerQuest->uiInstanceID);
    }
  }
}
}   // namespace ns_BGSQuestObjective_SetORedObjectiveStates

// @f4 0x140577bd0  shared/tesforms/character/BGSQuestObjective.cpp:41
namespace ns_ObjectiveState_RegisterSink {
struct Object;
struct Owner;
Owner* ObjectiveState_QEventSource(Object* object);
void BSTEventSource_ObjectiveState_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ObjectiveState_RegisterSink(Object* apSink)
{
    BSTEventSource_ObjectiveState_Event_RegisterSink(ObjectiveState_QEventSource(apSink), apSink);
}
}   // namespace ns_ObjectiveState_RegisterSink

// @f4 0x140577c00  shared/tesforms/character/BGSQuestObjective.cpp:46
namespace ns_ObjectiveState_UnregisterSink {
struct Object;
struct Owner;
Owner* ObjectiveState_QEventSource(Object* object);
void BSTEventSource_ObjectiveState_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ObjectiveState_UnregisterSink(Object* apSink)
{
    BSTEventSource_ObjectiveState_Event_UnregisterSink(ObjectiveState_QEventSource(apSink), apSink);
}
}   // namespace ns_ObjectiveState_UnregisterSink

// @f4 0x140577c30  shared/tesforms/character/BGSQuestObjective.cpp:51
namespace ns_ObjectiveState_NotifyOfObjectiveState {
uint64_t ObjectiveState_QEventSource();
uint64_t BSTEventSource_ObjectiveState_Event_Notify(uint64_t, uint64_t);

void ObjectiveState_NotifyOfObjectiveState(uint64_t apObjective, uint64_t aePrevState, uint64_t aeNewState)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    if (apObjective == 0) {
        return;
    }
    localState1.value1 = static_cast<uint32_t>(aePrevState);
    localState1.value2 = static_cast<uint32_t>(aeNewState);
    localState1.value3 = apObjective;
    const uint64_t callResult1 = ObjectiveState_QEventSource();
    BSTEventSource_ObjectiveState_Event_Notify(callResult1, reinterpret_cast<uintptr_t>(&localState1));
    return;
}
}   // namespace ns_ObjectiveState_NotifyOfObjectiveState

// @f4 0x140577c70  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSQuestObjective_lambda_76a9ebff_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x140577ca0  shared/tesforms/character/BGSBaseAlias.h:166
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
int BGSQuestObjective_lambda_76a9ebff_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140577cd0  shared/tesforms/character/BGSQuestObjective.cpp:34
namespace ns_ObjectiveState_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S2_BGSQuestObjective;
extern LocalBSTEventSource evtSource_BGSQuestObjective;
void atexit_ObjectiveState_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
LocalBSTEventSource* GetEventSource()
{
    if (!(S2_BGSQuestObjective & 1)) {
        S2_BGSQuestObjective |= 1;
        evtSource_BGSQuestObjective.LocalBSTEventSource::LocalBSTEventSource();
        atexit_atonexit(atexit_ObjectiveState_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_BGSQuestObjective;
}
}   // namespace ns_ObjectiveState_QEventSource

// @f4 0x140577d80  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSQuestObjective_lambda_d30750f9_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140577e00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSQuestObjective_lambda_b6841fac_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSQuestObjective_lambda_b6841fac_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSQuestObjective_lambda_b6841fac_operator_call

// @f4 0x140577e90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSQuestObjective_lambda_ef926fef_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSQuestObjective_lambda_ef926fef_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSQuestObjective_lambda_ef926fef_operator_call

// @f4 0x140577ee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSQuestObjective_lambda_ef926fef_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSQuestObjective_lambda_ef926fef_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSQuestObjective_lambda_ef926fef_helper_func_cdecl

// @f4 0x140577f60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSQuestObjective_lambda_1415c2d6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSQuestObjective_lambda_1415c2d6_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSQuestObjective_lambda_1415c2d6_operator_call

// @f4 0x140577f80  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSQuestObjective_lambda_1415c2d6_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x140577fb0  bscore/BSTArray.inl:121
namespace ns_BSTArray_TESQuestTarget_BSTArrayHeapAllocator_ctor {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
class TESQuestTarget;

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<TESQuestTarget*, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x140577fb0
class Unknown_Source {
public:
    TESQuestTarget* const* begin() const
    {
        TESQuestTarget* const* first = nullptr;
        if (base.size) {
            first = static_cast<TESQuestTarget* const*>(allocator.data);
        }
        return first;
    }
    TESQuestTarget* const* end() const
    {
        TESQuestTarget* const* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESQuestTarget* const*>(allocator.data) + base.size;
        }
        return last;
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray<TESQuestTarget*> on the heap allocator.  src: PC_PDB_2019 0x140577fb0
class Unknown {
public:
    // The copy constructor from a scrap array.  src: PC_PDB_2019 0x140577fb0
    Unknown* BSTArray_TESQuestTarget_BSTArrayHeapAllocator_ctor(const Unknown_Source& aCopy);

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(TESQuestTarget*));
    }

    void Add(TESQuestTarget* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(TESQuestTarget*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<TESQuestTarget**>(allocator.data) + index) TESQuestTarget*(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown* Unknown::BSTArray_TESQuestTarget_BSTArrayHeapAllocator_ctor(const Unknown_Source& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    TESQuestTarget* const* item = aCopy.begin();
    TESQuestTarget* const* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_TESQuestTarget_BSTArrayHeapAllocator_ctor

// @f4 0x140578130  bscore/bstarrayalg.h:197
struct ReferenceArray
{
    void** entries;
    uint32_t capacity;
    uint32_t allocator;
    uint32_t size;
};

uint32_t Find_ObjectiveState_Event_ArrayEqualFunctor(const ReferenceArray* references, void* const& target, uint32_t first)
{
    const uint32_t missing = uint32_t(-1);
    uint32_t result = missing;
    const uint32_t count = references->size;
    for (uint32_t index = first; index < count && result == missing; ++index)
    {
        if (references->entries[index] == target)
        {
            result = index;
        }
    }
    return result;
}

// @f4 0x140578180  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ObjectiveState_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ObjectiveState_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ObjectiveState_Event

// @f4 0x1405781d0  bscore/bstarrayalg.h:197
int32_t Find_TESQuestTarget_BSScrapArrayAllocator(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x140578220  bscore/bstarrayalg.h:197
namespace ns_Find_TESQuestTarget_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_TESQuestTarget_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESQuestTarget_ArrayEqualFunctor

// @f4 0x140578270  bscore/bstarrayalg.h:215
int32_t Find_TESQuestTarget_BSScrapArrayAllocator_TESQuestTarget_uint(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x1405782c0  bscore/bstarrayalg.h:215
namespace ns_Find_TESQuestTarget_BSTArrayHeapAllocator_TESQuestTarget_uint {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_TESQuestTarget_BSTArrayHeapAllocator_TESQuestTarget_uint(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESQuestTarget_BSTArrayHeapAllocator_TESQuestTarget_uint

// @f4 0x140578310  bscore/bstarrayalg.h:305
struct Arr
{
    void** elems;             // 0x00
    unsigned long long pad;   // 0x08
    unsigned int count;       // 0x10
};

// src: PDB 1.10.155
bool IsInArray_ObjectiveState_Event_ArrayEqualFunctor(Arr* self, void** item)
{
    unsigned int count = self->count;
    int found = -1;
    for (unsigned int i = 0; i < count && found == -1; ++i)
    {
        if (self->elems[i] == *item)
            found = (int)i;
    }
    return found != -1;
}

// @f4 0x140578370  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ObjectiveState_Event {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_ObjectiveState_Event(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_ObjectiveState_Event

// @f4 0x1405783d0  shared/tesforms/character/BGSQuestObjective.h:77
namespace ns_BGSQuestObjective_VisitTargets_TargetListUpdater_BSScrapArrayAllocator {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

class TESQuest;
class TESQuestTarget;

// A BSTArray of quest targets.  src: PC_PDB_2019 (BSTArray<TESQuestTarget*, BSScrapArrayAllocator>)
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(TESQuestTarget* const& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<TESQuestTarget**>(pBuffer)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(TESQuestTarget* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(TESQuestTarget*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (static_cast<TESQuestTarget**>(pBuffer) + index) TESQuestTarget*(item);
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(pBuffer, index, size - moved, moved, sizeof(TESQuestTarget*));
        --size;
    }
};

// A target of a quest objective.  src: PC_PDB_2019 (layout)
class TESQuestTarget {
public:
    void UpdateTargetArray(const TESQuest& arQuest, ConditionCheckParams* apParams, bool abForce);

    uint8_t cFlags;
    TESConditionItem* objConditions;
    uint32_t uiTargetAlias;
    BGSKeyword* pKeyword;
    BSTArrayHeapAllocator TargetAllocator;
    BSTArrayBase TargetA;
};

// Keeps a list of the targets that currently have references (TargetListUpdater, a functor in the game's code).
struct Unknown_Updater {
    void operator()(TESQuestTarget* apTarget) const
    {
        uint32_t index = pList->GetItemIndex(apTarget);
        apTarget->UpdateTargetArray(*pQuest, pParams, bForce);
        if (apTarget->TargetA.size) {
            if (index == (uint32_t)-1) {
                pList->Add(apTarget);
            }
        } else if (index != (uint32_t)-1) {
            pList->RemoveFast(index);
        }
    }

    Unknown_Array* pList;
    const TESQuest* pQuest;
    ConditionCheckParams* pParams;
    bool bForce;
};

// An objective of a quest.  src: PC_PDB_2019 (layout)
class BGSQuestObjective {
public:
    // BGSQuestObjective::VisitTargets<TargetListUpdater<TESQuestTarget*, BSScrapArrayAllocator>>.  src: PC_PDB_2019 0x1405783d0
    void VisitTargets(Unknown_Updater& arFunc);

    const char* strDisplayText;
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    uint32_t uiNumTargets;
    uint16_t usIndex;
    bool bInitialized;
    int8_t cState;
    uint32_t uiFlags;
};

// Calls the functor on every target of the objective.
void BGSQuestObjective::VisitTargets(Unknown_Updater& arFunc)
{
    for (uint32_t i = 0; i < uiNumTargets; ++i) {
        arFunc(pTargetsA[i]);
    }
}
}   // namespace ns_BGSQuestObjective_VisitTargets_TargetListUpdater_BSScrapArrayAllocator

// @f4 0x140578520  shared/tesforms/character/BGSQuestObjective.h:77
namespace ns_BGSQuestObjective_VisitTargets_TargetListUpdater_TESQuestTarget {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESQuest;
class TESQuestTarget;

// A BSTArray of quest targets.  src: PC_PDB_2019 (BSTArray<TESQuestTarget*, BSTArrayHeapAllocator>)
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(TESQuestTarget* const& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<TESQuestTarget**>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(TESQuestTarget* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESQuestTarget*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (static_cast<TESQuestTarget**>(data) + index) TESQuestTarget*(item);
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(TESQuestTarget*));
        --size;
    }
};

// A target of a quest objective.  src: PC_PDB_2019 (layout)
class TESQuestTarget {
public:
    void UpdateTargetArray(const TESQuest& arQuest, ConditionCheckParams* apParams, bool abForce);

    uint8_t cFlags;
    TESConditionItem* objConditions;
    uint32_t uiTargetAlias;
    BGSKeyword* pKeyword;
    BSTArrayHeapAllocator TargetAllocator;
    BSTArrayBase TargetA;
};

// Keeps a list of the targets that currently have references (TargetListUpdater, a functor in the game's code).
struct Unknown_Updater {
    void operator()(TESQuestTarget* apTarget) const
    {
        uint32_t index = pList->GetItemIndex(apTarget);
        apTarget->UpdateTargetArray(*pQuest, pParams, bForce);
        if (apTarget->TargetA.size) {
            if (index == (uint32_t)-1) {
                pList->Add(apTarget);
            }
        } else if (index != (uint32_t)-1) {
            pList->RemoveFast(index);
        }
    }

    Unknown_Array* pList;
    const TESQuest* pQuest;
    ConditionCheckParams* pParams;
    bool bForce;
};

// An objective of a quest.  src: PC_PDB_2019 (layout)
class BGSQuestObjective {
public:
    // BGSQuestObjective::VisitTargets<TargetListUpdater<TESQuestTarget*, BSTArrayHeapAllocator>>.  src: PC_PDB_2019 0x140578520
    void VisitTargets(Unknown_Updater& arFunc);

    const char* strDisplayText;
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    uint32_t uiNumTargets;
    uint16_t usIndex;
    bool bInitialized;
    int8_t cState;
    uint32_t uiFlags;
};

// Calls the functor on every target of the objective.
void BGSQuestObjective::VisitTargets(Unknown_Updater& arFunc)
{
    for (uint32_t i = 0; i < uiNumTargets; ++i) {
        arFunc(pTargetsA[i]);
    }
}
}   // namespace ns_BGSQuestObjective_VisitTargets_TargetListUpdater_TESQuestTarget

// @f4 0x140578670  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ObjectiveState_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ObjectiveState_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ObjectiveState_Event_BSTArrayHeapAllocator_ctor

// @f4 0x1405786b0  bscore/bstevent.h:126
namespace ns_BSTEventSource_ObjectiveState_Event_ctor {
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
struct LockedLists1405786B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1405786B0();
};

// Starts unlocked with empty lists.
LockedLists1405786B0::LockedLists1405786B0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ObjectiveState_Event_ctor

// @f4 0x140578720  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1405787e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ObjectiveState_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkObjectiveState_Event;  // BSTEventSink<ObjectiveState::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ObjectiveState::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectiveState_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ObjectiveState_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkObjectiveState_EventPtrArray::BSTArray_BSTEventSink_ObjectiveState_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ObjectiveState_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140578820  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESQuestTarget_BSTArrayHeapAllocator_dtor {
struct TESQuestTarget;  // TESQuestTarget
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESQuestTarget*, BSTArrayHeapAllocator>
struct TESQuestTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESQuestTarget_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESQuestTargetPtrArray::BSTArray_TESQuestTarget_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESQuestTarget_BSTArrayHeapAllocator_dtor

// @f4 0x140578880
namespace ns_BSTEventSource_ObjectiveState_Event_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_ObjectiveState_Event_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_ObjectiveState_Event_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_ObjectiveState_Event_dtor

// @f4 0x140578920  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_dtor {
void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140578b40  shared/tesforms/character/BGSQuestObjective.cpp:212
namespace ns_TargetListUpdater_TESQuestTarget_BSScrapArrayAllocator_operator_call {
class TESQuest {};
struct REF_DATA {};

namespace BSContainer {
enum ForEachResult {
    kContinue = 1,
    kStop = 0
};
}

class BSScrapArrayAllocator {};

class TESQuestTarget {
public:
    void UpdateTargetArray(const TESQuest& aQuest, ConditionCheckParams* apParams, bool aBool);

    unsigned char cFlags;
    unsigned char pad0[7];
    TESCondition objConditions;
    unsigned int uiTargetAlias;
    unsigned char pad1[4];
    BGSKeyword* pKeyword;
    unsigned char pad2[16];
    unsigned int refDataCount;
};

// A BSTArray with the scrap allocator: the allocator object leads, then the
// element buffer, its capacity, and the shared array base.
struct TargetArray {
    BSScrapArrayAllocator allocator;
    TESQuestTarget** data;
    uint32_t capacity;
    uint32_t reserved;
    BSTArrayBase base;
};

namespace {
template <class T, class Allocator>
struct TargetListUpdater {
    TargetArray* targets;
    const TESQuest& quest;
    ConditionCheckParams* params;
    bool flag;
    BSContainer::ForEachResult operator()(TESQuestTarget* apTarget);
};
BSContainer::ForEachResult TargetListUpdater<TESQuestTarget*, BSScrapArrayAllocator>::operator()(
    TESQuestTarget* apTarget)  // src: PC_PDB_2019 0x140578b40
{

    uint32_t index = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < this->targets->base.size && index == 0xFFFFFFFFu; ++i) {
        if (this->targets->data[i] == apTarget)
            index = i;
    }

    apTarget->UpdateTargetArray(this->quest, this->params, this->flag);

    if (apTarget->refDataCount != 0) {
        if (index != 0xFFFFFFFFu)
            return BSContainer::kContinue;
        TargetArray* arr = this->targets;
        uint32_t newIndex = arr->base.AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arr->allocator), arr->capacity, 8u);
        if (newIndex != 0xFFFFFFFFu) {
            TESQuestTarget** slot = arr->data + newIndex;
            if (slot) {
                *slot = apTarget;
                return BSContainer::kContinue;
            }
            return BSContainer::kContinue;
        }
        return BSContainer::kContinue;
    }
    if (index != 0xFFFFFFFFu) {
        TargetArray* arr = this->targets;
        uint32_t backCount = 1u;
        uint32_t remaining = arr->base.size - index - 1u;
        if (remaining < backCount)
            backCount = remaining;
        arr->base.MoveItems(arr->data, index, arr->base.size - backCount, backCount, 8u);
        --arr->base.size;
    }
    return BSContainer::kContinue;
}
}  // namespace
}   // namespace ns_TargetListUpdater_TESQuestTarget_BSScrapArrayAllocator_operator_call

// @f4 0x140578c60  shared/tesforms/character/BGSQuestObjective.cpp:212
// An item the visitor sorts: its count at +0x30.
struct C8C60Item {
    char unk00[0x30];   // 00
    uint32_t count;     // 30
};

// The list of items with a count.
struct C8C60List {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase items;                // 10
};

// What the visitor captures.
struct C8C60Capture {
    C8C60List* list;    // 00
    void* unk08;        // 08
    void* unk10;        // 10
    bool unk18;         // 18
};

void TESQuestTarget_UpdateTargetArray(C8C60Item* item, void* unk1, void* unk2, bool unk3);  // updates the item

// src: reasoned name (a visitor keeping a list of counted items; the real name is not known yet).
// Updates the item, then keeps the list in step: an item with a count is added when missing, one without is
// removed (the last item takes its place). Always returns 1.
uint32_t TargetListUpdater_TESQuestTarget_BSTArrayHeapAllocator_operator_call(C8C60Capture* capture, C8C60Item* item)
{
    C8C60List* list = capture->list;
    const uint32_t size = list->items.size;
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<C8C60Item**>(list->allocator.data)[i] == item) {
            index = i;
        }
    }
    TESQuestTarget_UpdateTargetArray(item, capture->unk08, capture->unk10, capture->unk18);
    if (item->count) {
        if (index == 0xFFFFFFFF) {
            C8C60List* target = capture->list;
            const uint32_t slot = target->items.AddUninitialized(
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&target->allocator), target->allocator.capacity,
                sizeof(C8C60Item*));
            if (slot != 0xFFFFFFFF) {
                new (&static_cast<C8C60Item**>(target->allocator.data)[slot]) C8C60Item*(item);
            }
        }
    } else if (index != 0xFFFFFFFF) {
        C8C60List* target = capture->list;
        const uint32_t last = target->items.size;
        const uint32_t after = last - index - 1;
        const uint32_t moved = after < 1 ? after : 1;
        target->items.MoveItems(target->allocator.data, index, last - moved, moved, sizeof(C8C60Item*));
        --target->items.size;
    }
    return 1;
}

// @f4 0x140578d80
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESQuestTarget_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESQuestTarget_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESQuestTarget_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x140578de0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ObjectiveState_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ObjectiveState_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_ObjectiveState_Event_BSTArrayHeapAllocator_Add

// @f4 0x140578e40  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_Add {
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
uint32_t BSTArray_TESQuestTarget_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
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
}   // namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_Add

// @f4 0x140578ea0  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESQuestTarget_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_TESQuestTarget_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_TESQuestTarget_BSTArrayHeapAllocator_Add

// @f4 0x140578f00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ObjectiveState {
struct BSTEventSinkObjectiveState_Event;  // BSTEventSink<ObjectiveState::Event>

// BSTArray<BSTEventSink<ObjectiveState::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectiveState_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkObjectiveState_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkObjectiveState_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_ObjectiveState

// @f4 0x140578f40  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_AddUninitialized {
struct TESQuestTarget;  // TESQuestTarget
class ScrapHeap;

// BSTArray<TESQuestTarget*, BSScrapArrayAllocator>
struct TESQuestTargetPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestTargetPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuestTarget*));
}
}   // namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140578f80  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESQuestTarget_BSTArrayHeapAllocator_AddUninitialized {
struct TESQuestTarget;  // TESQuestTarget

// BSTArray<TESQuestTarget*, BSTArrayHeapAllocator>
struct TESQuestTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestTargetPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuestTarget*));
}
}   // namespace ns_BSTArray_TESQuestTarget_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140578fc0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x140579030  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_ObjectiveState_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkObjectiveState_Event;  // BSTEventSink<ObjectiveState::Event>

// BSTArray<BSTEventSink<ObjectiveState::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectiveState_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkObjectiveState_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ObjectiveState_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140579060  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESQuestTarget_BSTArrayHeapAllocator_Clear {
struct TESQuestTarget;  // TESQuestTarget

// BSTArray<TESQuestTarget*, BSTArrayHeapAllocator>
struct TESQuestTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESQuestTargetPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESQuestTarget_BSTArrayHeapAllocator_Clear

// @f4 0x140579090  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Clear {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Clear(BlockList* list, bool abFreeMemory)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, abFreeMemory);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, abFreeMemory);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (abFreeMemory) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x1405791e0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_ClearFront(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x140579270  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ObjectiveState {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_ObjectiveState()
{
}
}   // namespace ns_BSTArray_DestructItems_ObjectiveState

// @f4 0x140579280  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_TESQuestTarget_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x140579290  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_TESQuestTarget_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1405792a0  bscore/BSTObjectArena.h:535
struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_End() const;
};

Position PagedBuffer::BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_End() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}

// @f4 0x1405792e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_TESQuestTarget_BSTArrayHeapAllocator_InitialReserve {
extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_TESQuestTarget_BSTArrayHeapAllocator_InitialReserve(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_TESQuestTarget_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140579330  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ObjectiveState {
struct BSTEventSinkObjectiveState_Event;  // BSTEventSink<ObjectiveState::Event>

// BSTArray<BSTEventSink<ObjectiveState::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectiveState_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkObjectiveState_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkObjectiveState_Event*));
}
}   // namespace ns_BSTArray_MoveItems_ObjectiveState

// @f4 0x140579360  bscore/BSTArray.inl:1478
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}

void BSTArray_TESQuestTarget_BSScrapArrayAllocator_MoveItems(BSTArrayBase* self, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* param_rax = self;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);

    uint32_t stack_28 = 8;
    uint32_t stack_20 = aiCount;
    uint32_t arg_r8 = aiSrcIndex;
    uint32_t arg_rdx = aiDestIndex;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)self + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}

// @f4 0x140579390  bscore/BSTArray.inl:1478
namespace ns_BSTArray_TESQuestTarget_BSTArrayHeapAllocator_MoveItems {
struct TESQuestTarget;  // TESQuestTarget

// BSTArray<TESQuestTarget*, BSTArrayHeapAllocator>
struct TESQuestTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESQuestTargetPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(TESQuestTarget*));
}
}   // namespace ns_BSTArray_TESQuestTarget_BSTArrayHeapAllocator_MoveItems

// @f4 0x1405793c0  bscore/bstevent.h:207
namespace ns_BSTEventSource_ObjectiveState_Event_Notify {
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

    void BSTEventSource_ObjectiveState_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ObjectiveState_Event_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_ObjectiveState_Event_Notify

// @f4 0x140579720  bscore/bstevent.h:131
namespace ns_BSTEventSource_ObjectiveState_Event_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_ObjectiveState_Event_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_ObjectiveState_Event_RegisterSink

// @f4 0x1405798d0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ObjectiveState {
void BSTArray_RemoveFast_ObjectiveState(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_ObjectiveState

// @f4 0x140579930  bscore/BSTArray.inl:1146
namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_RemoveFast {
struct ScrapHeap;
struct ArrayEntry;

struct ScrapPointerArray
{
    ScrapHeap* heap;
    ArrayEntry** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    void BSTArray_TESQuestTarget_BSScrapArrayAllocator_RemoveFast(uint32_t first, uint32_t removed);
};

void BSTArrayBase_MoveItems(uint32_t* size, ArrayEntry** entries, uint32_t destination,
    uint32_t source, uint32_t moveCount, uint32_t elementSize);

void ScrapPointerArray::BSTArray_TESQuestTarget_BSScrapArrayAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    const uint32_t trailingCount = count - aiIndex - aiHowMany;
    const uint32_t moveCount = trailingCount < aiHowMany ? trailingCount : aiHowMany;
    BSTArrayBase_MoveItems(&count, entries, aiIndex, count - moveCount, moveCount, sizeof(ArrayEntry*));
    count -= aiHowMany;
}
}   // namespace ns_BSTArray_TESQuestTarget_BSScrapArrayAllocator_RemoveFast

// @f4 0x140579990  bscore/BSTArray.inl:1146
void BSTArray_TESQuestTarget_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x1405799f0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BGSQuestObjective {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BGSQuestObjective(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSQuestObjective

// @f4 0x140579a80  bscore/bstevent.h:166
namespace ns_BSTEventSource_ObjectiveState_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_ObjectiveState(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_ObjectiveState_Event_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_ObjectiveState(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_ObjectiveState_Event_UnregisterSink

// @f4 0x140579c60  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x1429d44a0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSQuestObjective {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSQuestObjective();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSQuestObjective() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSQuestObjective);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSQuestObjective

// @f4 0x1429d44d0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSQuestObjective(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d44e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSQuestObjective {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSQuestObjective;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSQuestObjective(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSQuestObjective);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSQuestObjective

// @f4 0x1429d44f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSQuestObjective {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSQuestObjective;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSQuestObjective(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSQuestObjective);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSQuestObjective

// @f4 0x1429d4500  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSQuestObjective {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSQuestObjective;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSQuestObjective(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSQuestObjective);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSQuestObjective

// @f4 0x1429d4510  bscore/bscoremath.h:47
extern float DEG_1_BGSQuestObjective;
extern float real_41700000;
extern float DEG_15_BGSQuestObjective;

void init_DEG_15_BGSQuestObjective()
{
	DEG_15_BGSQuestObjective = real_41700000 * DEG_1_BGSQuestObjective;
}

// @f4 0x1429d4530  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSQuestObjective {
extern float DEG_TO_RAD_BGSQuestObjective;
extern float DEG_1_BGSQuestObjective;

void init_DEG_1_BGSQuestObjective()
{
    DEG_1_BGSQuestObjective = DEG_TO_RAD_BGSQuestObjective;
}
}   // namespace ns_init_DEG_1_BGSQuestObjective

// @f4 0x1429d4550  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSQuestObjective[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSQuestObjective()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSQuestObjective, 0);
}

// @f4 0x1429d4560  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSQuestObjective {
extern float fHk2BSScaleSC_BGSQuestObjective;
extern float fBS2HkScaleSC_BGSQuestObjective;

float init_bhkConvert_fBS2HkScaleSC_BGSQuestObjective()
{
    fBS2HkScaleSC_BGSQuestObjective = 1.0f / fHk2BSScaleSC_BGSQuestObjective;
    return 1.0f / fHk2BSScaleSC_BGSQuestObjective;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSQuestObjective

// @f4 0x1429d4580  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSQuestObjective;
extern float fMaxAngleToConsiderForwardC_BGSQuestObjective;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSQuestObjective()
{
    fMaxAngleToConsiderForwardC_BGSQuestObjective = DEG_15_BGSQuestObjective;
}

// @f4 0x1429d45a0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSQuestObjective {
extern float DEG_1_BGSQuestObjective;
extern float fSmallAngleS_BGSQuestObjective;

void init_Movement_Constants_fSmallAngleS_BGSQuestObjective()
{
    fSmallAngleS_BGSQuestObjective = DEG_1_BGSQuestObjective;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSQuestObjective

// @f4 0x1429d45c0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSQuestObjective {
extern float DEG_1_BGSQuestObjective;
extern float fSmallAngleSpeedS_BGSQuestObjective;

void init_Movement_Constants_fSmallAngleSpeedS_BGSQuestObjective()
{
    fSmallAngleSpeedS_BGSQuestObjective = DEG_1_BGSQuestObjective;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSQuestObjective

// @f4 0x1429d4640  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSQuestObjective {
extern float fBS2HkScaleSC_BGSQuestObjective;
extern float vBS2HkScaleSC_BGSQuestObjective;
extern float vBS2HkScaleSC_m128_f32_1_BGSQuestObjective;
extern float vBS2HkScaleSC_m128_f32_2_BGSQuestObjective;

void init_bhkConvert_vBS2HkScaleSC_BGSQuestObjective()
{
	vBS2HkScaleSC_BGSQuestObjective = fBS2HkScaleSC_BGSQuestObjective;
	vBS2HkScaleSC_m128_f32_1_BGSQuestObjective = fBS2HkScaleSC_BGSQuestObjective;
	vBS2HkScaleSC_m128_f32_2_BGSQuestObjective = fBS2HkScaleSC_BGSQuestObjective;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSQuestObjective

// @f4 0x1429d4670  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_BGSQuestObjective;
extern float vHk2BSScaleSC_BGSQuestObjective;
extern float vHk2BSScaleSC_m128_f32_1_BGSQuestObjective;
extern float vHk2BSScaleSC_m128_f32_2_BGSQuestObjective;

void init_bhkConvert_vHk2BSScaleSC_BGSQuestObjective()
{
	vHk2BSScaleSC_BGSQuestObjective = fHk2BSScaleSC_BGSQuestObjective;
	vHk2BSScaleSC_m128_f32_1_BGSQuestObjective = fHk2BSScaleSC_BGSQuestObjective;
	vHk2BSScaleSC_m128_f32_2_BGSQuestObjective = fHk2BSScaleSC_BGSQuestObjective;
}

// @f4 0x142b6d8a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSQuestObjective {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSQuestObjective()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSQuestObjective

// @f4 0x142b6d900
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSQuestObjective {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSQuestObjective()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSQuestObjective

// @f4 0x142b6d910
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSQuestObjective {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSQuestObjective()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSQuestObjective

// @f4 0x142b6d920
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSQuestObjective()
{
}

// @f4 0x142b6d930
namespace ns_atexit_ObjectiveState_anonymous_namespace_QEventSource_evtSource {
// A BSTArray laid out as its heap block followed by the array base.
struct StaticArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern StaticArray evtSource_pSinksA_pBuffer_BGSQuestObjective;
extern StaticArray evtSource_pPendingRegistersA_pBuffer_BGSQuestObjective;
extern StaticArray evtSource_pPendingUnregistersA_pBuffer_BGSQuestObjective;

void BSTArray_DestructItems_ObjectiveState(BSTArrayHeapAllocator* allocator, uint32_t start, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

inline void DestroyArray(StaticArray& array)
{
    if (array.allocator.data) {
        BSTArray_DestructItems_ObjectiveState(&array.allocator, 0, array.base.size);
        array.allocator.Deallocate();
        array.base.size = 0;
    }
    BSTArrayBase_dtor(&array.base);
    BSTArrayHeapAllocator_dtor(&array.allocator);
}

// Exit-time cleanup of the three static arrays, last one first.
void atexit_ObjectiveState_anonymous_namespace_QEventSource_evtSource()
{
    DestroyArray(evtSource_pPendingUnregistersA_pBuffer_BGSQuestObjective);
    DestroyArray(evtSource_pPendingRegistersA_pBuffer_BGSQuestObjective);
    DestroyArray(evtSource_pSinksA_pBuffer_BGSQuestObjective);
}
}   // namespace ns_atexit_ObjectiveState_anonymous_namespace_QEventSource_evtSource
