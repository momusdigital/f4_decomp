// Functions of shared/tesforms/character/TESQuest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "shared/QUEST_DATA.h"
#include "shared/IOTask.h"
#include "types/BGSStoryEvent.h"
#include "types/ScrapHeap.h"

// @f4 0x1405d4500  shared/tesforms/character/TESQuest.cpp:249
namespace ns_TESQuest_dtor {
class BSFixedString {
public:
  const char *text;
  ~BSFixedString();
};
class BSFixedStringCS {
public:
  const char *text;
  ~BSFixedStringCS();
};
class BaseFormComponent {
public:
  virtual ~BaseFormComponent() {}
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned formFlags;
  char formData[12];
  bool HasFlag(unsigned bit) const { return (formFlags >> bit) & 1; }
};
class TESFullName : public BaseFormComponent {
public:
  BSFixedStringCS cFullName;
};
class BGSStoryManagerTreeForm : public TESForm {
public:
  void *nodeData;
};
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
template <class T>
class QuestArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ~QuestArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired);
class EditorID {
public:
  char *text;
  unsigned short size, capacity;
  ~EditorID() {
    char *old = text;
    if (old) {
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), old,
                    false);
      text = 0;
    }
  }
};
class QueuedPromoteQuestTask {
public:
  virtual ~QueuedPromoteQuestTask();
  char taskData[0x28];
  long refCount;
};
class PromoteTaskPointer {
public:
  QueuedPromoteQuestTask *task;
  ~PromoteTaskPointer() {
    QueuedPromoteQuestTask *old = task;
    if (old) {
      unsigned newRefCount = _InterlockedDecrement(&old->refCount);
      if (newRefCount == 0)
        delete old;
    }
  }
};
class TESConditionItem;
class TESCondition {
public:
  TESConditionItem* head;
  ~TESCondition();
};
extern void BSTSmallIndexScatterTableUtil_DeleteTable(unsigned int *apTable);
struct StageIndex {
  void *source;
  unsigned *table;
  char hashState[16];
  ~StageIndex() { BSTSmallIndexScatterTableUtil_DeleteTable(table); }
};
struct LocationTable;
struct DialogueTable;
struct HandleArray;
extern void BSTScatterTableBase_dtor_uint_BGSLocation(LocationTable *);
extern void BSTScatterTableBase_dtor_BGSDialogueBranch(DialogueTable *);
extern void BSTArray_dtor_BSTSmallArray_1(HandleArray *);
struct LocationTable {
  char tableData[40];
  ~LocationTable() { BSTScatterTableBase_dtor_uint_BGSLocation(this); }
};
struct DialogueTable {
  char tableData[40];
  ~DialogueTable() { BSTScatterTableBase_dtor_BGSDialogueBranch(this); }
};
struct LocationMap {
  void *allocator;
  LocationTable table;
};
struct DialogueMap {
  void *allocator;
  DialogueTable table;
};
struct HandleArray {
  char data[24];
  ~HandleArray() { BSTArray_dtor_BSTSmallArray_1(this); }
};
class TESQuest;
struct EventEntry {
  TESQuest *quest;
  void *event;
  EventEntry *next;
};
extern EventEntry *PartialQuestDataFileMap_pTable, *PartialQuestDataFileMap_pTerminator;
extern unsigned PartialQuestDataFileMap_uiSize, PartialQuestDataFileMap_uiFree;
extern void TESQuest_ClearData(TESQuest *self);
extern void TESQuest_FreeAllChildData(TESQuest *self, bool abForce);
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
  QuestArray<class BGSQuestInstanceText *> InstanceDataA;
  unsigned uiCurrentInstanceID;
  QuestArray<struct FileOffset> FileOffsetA;
  QuestArray<class BGSBaseAlias *> pAliasesA;
  LocationMap pAliasedLocMap;
  HandleArray hAliasedHandlesA;
  unsigned long long AliasAccessLock;
  void *pNonDormantLocation, *pQuestCompleteXPGlobal;
  BSFixedString cSWFFile;
  char data[8];
  unsigned uiEventID;
  QuestArray<class TESQuestStage *> m_listStages;
  QuestArray<class BGSQuestObjective *> m_listObjectives;
  StageIndex StageTable, ObjectiveTable, AliasesTable;
  TESCondition objConditions, StoryManagerConditions;
  DialogueMap BranchedDialogueA[2];
  QuestArray<class TESTopic *> TopicsA[6];
  QuestArray<class BGSScene *> ScenesA;
  void *pTextGlobalA;
  unsigned uiTotalRefsAliased;
  unsigned short usCurrentStage;
  bool bAlreadyRun;
  EditorID cFormEditorID;
  BGSStoryEvent* pStartEventData;
  PromoteTaskPointer spPromoteTask;
  QuestArray<unsigned> PromotedRefsArray;
  virtual ~TESQuest();
};

// src: PC_PDB_2019 0x1405d4500
TESQuest::~TESQuest() {
  TESQuest_ClearData(this);
  if (!HasFlag(14))
    TESQuest_FreeAllChildData(this, true);
  if (PartialQuestDataFileMap_pTable) {
    unsigned hash = static_cast<unsigned>(reinterpret_cast<size_t>(this) >> 3);
    EventEntry *entry = PartialQuestDataFileMap_pTable + (hash & (PartialQuestDataFileMap_uiSize - 1));
    if (entry->next) {
      EventEntry *previous = 0;
      do {
        if (entry->quest == this) {
          EventEntry *next = entry->next;
          if (next == PartialQuestDataFileMap_pTerminator) {
            if (previous)
              previous->next = PartialQuestDataFileMap_pTerminator;
            entry->next = 0;
          } else {
            entry->next = 0;
            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
            next->next = 0;
          }
          ++PartialQuestDataFileMap_uiFree;
          break;
        }
        previous = entry;
        entry = entry->next;
      } while (entry != PartialQuestDataFileMap_pTerminator);
    }
  }
}
}   // namespace ns_TESQuest_dtor

// @f4 0x1405de200  shared/tesforms/character/TESQuest.cpp:6540
namespace ns_TESQuest_LoadAllChildData {
// src: PC_PDB_2019 0x1405de200
// Loads every child form of a quest from each file that touches it, initializes the
// loaded forms, then finishes the scenes and marks the quest's children as loaded.

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern __declspec(thread) bool TESDataHandler_bSaveLoad;

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray()
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    struct iterator
    {
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& ar) const { return p != ar.p; }
        T* p;
    };
    iterator begin() const { return iterator(!size ? 0 : (T*)pBuffer); }
    iterator end() const { return iterator(!size ? 0 : (T*)pBuffer + size); }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& ar) const { return p != ar.p; }
        T* p;
    };
    iterator begin() const { return iterator(!size ? 0 : (T*)data); }
    iterator end() const { return iterator(!size ? 0 : (T*)data + size); }
};

class TESFile;

struct TESFileArray
{
    TESFile** pFiles;
    uint32_t uiCount;
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    void InitItem();

    bool GetInitialized() const { return (uiFormFlags >> 3) & 1; }
    uint32_t GetFileCount() const { return pSourceFiles ? pSourceFiles->uiCount : 0; }

    TESFileArray* pSourceFiles;  // +0x08
    uint32_t uiFormFlags;        // +0x10
    uint32_t uiFormID;           // +0x14
    uint16_t usInGameFormFlags;  // +0x18
    uint8_t cFormType;           // +0x1a
};

class BGSScene : public TESForm
{
public:
    void CopyInheritedPhasesAndActions();
};

class IOManager
{
public:
    void Pause();
    void Resume();

    bool PauseIfOtherThread()
    {
        if (GetCurrentThreadId() != uiThreadID)
        {
            Pause();
            return true;
        }
        return false;
    }

    uint8_t unk0000[0x1420];
    uint32_t uiThreadID;  // +0x1420
};
extern IOManager* pIOManager_2;

class BGSSaveLoadGame
{
public:
    bool LoadForm(TESForm* apForm);
    void InitForms(bool abFull);

    bool GetLoading() const { return (uiFlags >> 1) & 1; }

    uint8_t unk000[0x360];
    uint32_t uiFlags;  // +0x360
};
extern BGSSaveLoadGame* pSaveLoadGame;


class TESQuest : public TESForm
{
public:
    void LoadAllChildData();
    void LoadAllChildDataFromFile(TESFile* apFile, BSScrapArray<TESForm*>& arLoadedForms);

    struct TopicInfoInit
    {
        char unused;
    };
    void ForEachTopicInfo(TopicInfoInit& arFunctor);

    bool GetChildDataLoaded() const { return (data.usFlags >> 15) & 1; }

    uint8_t unk020[0xf0 - 0x20];
    QUEST_DATA data;                  // +0xf0
    uint8_t unk0f8[0x290 - 0xf8];
    BSTArray<BGSScene*> ScenesA;      // +0x290
};

void TESQuest::LoadAllChildData()
{
    if (GetChildDataLoaded())
        return;

    const bool bpaused = pIOManager_2->PauseIfOtherThread();

    const bool bold = TESDataHandler_bSaveLoad;
    TESDataHandler_bSaveLoad = true;

    BSScrapArray<TESForm*> loadedformsA;
    const uint32_t uiFiles = GetFileCount();
    for (uint32_t i = 0; i < uiFiles; ++i)
        LoadAllChildDataFromFile(GetFile(i), loadedformsA);

    for (TESForm* pform : loadedformsA)
    {
        if (pform && !pform->GetInitialized())
            pform->InitItem();
    }
    for (TESForm* pform : loadedformsA)
    {
        if (pform->cFormType == 0x7e)
            static_cast<BGSScene*>(pform)->CopyInheritedPhasesAndActions();
    }

    TopicInfoInit kinit = TopicInfoInit();
    ForEachTopicInfo(kinit);

    for (BGSScene* pscene : ScenesA)
    {
        pSaveLoadGame->LoadForm(pscene);
        pscene->uiFormFlags &= ~0x200000;
    }
    if (!pSaveLoadGame->GetLoading())
        pSaveLoadGame->InitForms(false);

    TESDataHandler_bSaveLoad = bold;
    data.usFlags |= 0x8000;
    if (bpaused)
        pIOManager_2->Resume();
}
}   // namespace ns_TESQuest_LoadAllChildData

// @f4 0x1405e3780  shared/tesforms/character/TESQuest.cpp:2612
#pragma push_macro("LocalMemoryManager")
namespace ns_AddConditionCache {
// addr: 0x1405e3780
// src: public symbol PC_PDB_2019 0x1405e3780 (anonymous namespace AddConditionCache)

#define LocalMemoryManager MemoryManager
class LocalMemoryManager
{
    friend void AddConditionCache(void* apConditions, const void* arLoadedRefArray, const void* arUnloadedRefArray);
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool fromEnd);
};

extern LocalMemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);
void BSTArray_CopyTo_BGSLocation(const void* source, void* destination);
void BSTArray_CopyTo_UNLOADED_NPC_DATA(const void* source, void* destination);

struct ConditionCacheArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
extern ConditionCacheArray ConditionCacheA;

struct RefArray
{
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    RefArray();
};

inline RefArray::RefArray()
{
    BSTArrayHeapAllocator_ctor(&alloc);
    BSTArrayBase_ctor(&base);
}

struct ConditionCache
{
    void* pConditions;
    RefArray loaded;
    RefArray unloaded;
};

void AddConditionCache(void* apConditions, const void* arLoadedRefArray, const void* arUnloadedRefArray)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        LocalMemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* mem = MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false);
    ConditionCache* cache = mem ? new (mem) ConditionCache : 0;

    cache->pConditions = apConditions;
    BSTArray_CopyTo_BGSLocation(arLoadedRefArray, &cache->loaded);
    BSTArray_CopyTo_UNLOADED_NPC_DATA(arUnloadedRefArray, &cache->unloaded);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&ConditionCacheA.allocator);
    uint32_t index = ConditionCacheA.base.AddUninitialized(functor, ConditionCacheA.allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1))
    {
        void** slot = static_cast<void**>(ConditionCacheA.allocator.data) + index;
        if (slot)
            *slot = cache;
    }
}
}   // namespace ns_AddConditionCache
#pragma pop_macro("LocalMemoryManager")

// @f4 0x1405ee570  shared/tesforms/character/TESQuest.cpp:819
namespace ns_QueuedPromoteQuestTask_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_HIGH,
    IO_TASK_PRIORITY_MID,
    IO_TASK_PRIORITY_LOW
};

class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abStart);
    virtual ~IOTask();

    char taskState[0x38];
};

class TESQuest;

class QueuedPromoteReferencesTask : public IOTask
{
public:
    QueuedPromoteReferencesTask(TESForm* apOwner) : IOTask(IO_TASK_PRIORITY_MID, true), pOwner(apOwner) {}
    virtual ~QueuedPromoteReferencesTask();

    BSTArray<TESObjectREFR*> PromotedRefsA;
    BSTArray<TESObjectREFR*> PendingRefsA;
    TESForm* pOwner;
};

class QueuedPromoteQuestTask : public QueuedPromoteReferencesTask
{
public:
    QueuedPromoteQuestTask(TESQuest* apQuest);
    virtual ~QueuedPromoteQuestTask();

    TESQuest* pQuest;
    BSTArray<TESObjectREFR*> LocationReferencesArray;
};

// src: PC_PDB_2019 0x1405ee570
QueuedPromoteQuestTask::QueuedPromoteQuestTask(TESQuest* apQuest)
    : QueuedPromoteReferencesTask(reinterpret_cast<TESForm*>(apQuest)), pQuest(apQuest)
{
}
}   // namespace ns_QueuedPromoteQuestTask_ctor

// @f4 0x1405ef5c0
namespace ns_SharedConditionCache_dtor {

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ~HeapArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct ArrayPair {
    uint64_t unk00;
    HeapArray first;
    HeapArray second;

    ~ArrayPair();
};

// src: reasoned name (destructor of an unidentified class that holds two heap arrays)
ArrayPair::~ArrayPair()
{
}
}   // namespace ns_SharedConditionCache_dtor

// @f4 0x1405f1b00  shared/tesforms/character/TESQuest.cpp:833
namespace ns_QueuedPromoteQuestTask_AddReference {

extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

class BGSLocation;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

struct Unknown_IdArray;

// BSTArrayHeapAllocator and BSTArrayBase constructors and destructors, and the copy constructor of a
// BSTArray<unsigned int>.  src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_BGSCombinedCellGeometryDB(Unknown_IdArray* array, const Unknown_IdArray& other);

// A BSTArray<unsigned int> on the heap allocator.
struct Unknown_IdArray {
    Unknown_IdArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    Unknown_IdArray(const Unknown_IdArray& other) { BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_BGSCombinedCellGeometryDB(this, other); }
    ~Unknown_IdArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    void Add(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The references of one location.  src: PC_PDB_2019 BGSLocationReferenceIDArray
struct BGSLocationReferenceIDArray {
    BGSLocation* pLocation;
    Unknown_IdArray ReferenceIDArray;
};

// A BSTArray<BGSLocationReferenceIDArray> on the heap allocator.
struct Unknown_LocationArray {
    uint32_t Add(const BGSLocationReferenceIDArray& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BGSLocationReferenceIDArray));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BGSLocationReferenceIDArray*>(allocator.data) + index) BGSLocationReferenceIDArray(item);
        }
        return index;
    }

    BGSLocationReferenceIDArray* Data() const { return static_cast<BGSLocationReferenceIDArray*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESQuest;


// A BSTArray on the heap allocator whose items this function does not touch.
struct Unknown_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A task that promotes references.  src: PC_PDB_2019 QueuedPromoteReferencesTask
class QueuedPromoteReferencesTask : public IOTask {
public:
    Unknown_Array RefDataArray;
    Unknown_Array PromotedRefsArray;
    TESForm* pOwner;
};

// A task that promotes the references of a quest's locations.  src: PC_PDB_2019 QueuedPromoteQuestTask
class QueuedPromoteQuestTask : public QueuedPromoteReferencesTask {
public:
    void AddReference(uint32_t aiFormID, BGSLocation* apLocation);

    TESQuest* pQuest;
    Unknown_LocationArray LocationReferencesArray;
};

// Adds a reference to the list of its location, starting a list for a location not seen yet.
// src: PC_PDB_2019 0x1405f1b00
void QueuedPromoteQuestTask::AddReference(uint32_t aiFormID, BGSLocation* apLocation)
{
    Unknown_ContextScope scope(100);
    BGSLocationReferenceIDArray* refIDArray = nullptr;
    for (uint32_t i = 0; i < LocationReferencesArray.base.size; ++i) {
        if (LocationReferencesArray.Data()[i].pLocation == apLocation) {
            refIDArray = &LocationReferencesArray.Data()[i];
            break;
        }
    }
    if (!refIDArray) {
        BGSLocationReferenceIDArray newArray;
        newArray.pLocation = apLocation;
        uint32_t index = LocationReferencesArray.Add(newArray);
        refIDArray = &LocationReferencesArray.Data()[index];
    }
    refIDArray->ReferenceIDArray.Add(aiFormID);
}
}   // namespace ns_QueuedPromoteQuestTask_AddReference
