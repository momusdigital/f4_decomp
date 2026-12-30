#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "ScriptLocals.h"
#include "SCRIPT_PARAMETER.h"

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
// GetActorHandle takes the actor followed by the address of its return object.
extern ActorHandle* Actor_GetActorHandle(Actor*, ActorHandle*);
#include "NiPointer.h"
class QueuedFile {
public:
    virtual ~QueuedFile();
    unsigned __int64 iKey;
    QueuedFile* pLeft;
    QueuedFile* pRight;
    QueuedFile** ppRoot;
    unsigned __int64 uiParentAndBlack;
    volatile long iRefCount;
    void QueueMe();
};
class QueuedReference : public QueuedFile {
public:
    char queueState[0x318 - sizeof(QueuedFile)];
    Actor* reference;
};
struct IteratorBase { ~IteratorBase() {} };
template <class T> struct ArrayIterator : IteratorBase {
    T* ptr;
    ArrayIterator(T* p) : ptr(p) {}
    ArrayIterator& operator++() { ++ptr; return *this; }
    T& operator*() const { return *ptr; }
    bool operator!=(const ArrayIterator& rhs) const { return ptr != rhs.ptr; }
};

template<class T, class Allocator> class ActorArray : public BSTArray<T, Allocator> {
public:
    T* items() const { return static_cast<T*>(this->data); }
    T& operator[](unsigned i) { return items()[i]; }
    ArrayIterator<T> begin() const {
        T* first = 0;
        if (this->size) first = items();
        return first;
    }
    template<class F> void ForEach(F f) const {
        for (T& item : *this) {
            if (!f(item)) break;
        }
    }
    ArrayIterator<T> end() const {
        T* last;
        if (!this->size) last = 0;
        else last = items() + this->size;
        return ArrayIterator<T>(last);
    }
};
template<class T> class BSScrapArray : public ActorArray<T, BSScrapArrayAllocator> {
public:
    template<class F> void ForEach(F f) const {
        T* first = this->items();
        if (!this->size) first = 0;
        ArrayIterator<T> it(first);
        T* limit = 0;
        if (this->size) limit = this->items() + this->size;
        ArrayIterator<T> last(limit);
        for (; it != last; ++it) {
            if (!f(*it)) break;
        }
    }
    explicit BSScrapArray(unsigned reserve) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        this->InitialReserve(allocator, reserve, sizeof(T));
    }
    void Add(const T& value) {
        unsigned count = this->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        unsigned i = this->AddUninitialized(allocator, count, sizeof(T));
        new (this->items() + i) T(value);
    }
    ~BSScrapArray() {
        if (this->data) {
            T* item = this->items();
            unsigned count = this->size;
            if (count) {
                size_t remaining = count;
                do { item->~T(); ++item; } while (--remaining);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
};
class ProcessLists {
public:
    char actorLists[0xa0];
    ActorArray<ActorHandle, BSTArrayHeapAllocator>* processActors[2];
};
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern unsigned uiMaxExpectedLoadedActorSC;
extern Actor* pPlayer_2;
extern unsigned AddUnique_Actor(BSTArray<ActorHandle, BSScrapArrayAllocator>&, const ActorHandle&);
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    void* Buffer;
    unsigned iBufferSize, iBufferPosition;
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveFormBuffer();
    unsigned iFormID, uiDataSize, uiUncompressedSize, iChangeFlags;
    TESForm* pForm;
};
class BGSLoadGameBuffer {
public:
    BGSLoadGameBuffer();
    virtual ~BGSLoadGameBuffer();
    struct ScrapBuffer {
        char* pBuffer;
        ScrapHeap* pScrapHeap;
        unsigned uiSize;
    } Buffer;

    unsigned iBufferSize, iBufferPosition;
};
class BGSLoadFormData {
public:
    BGSLoadFormData();
    unsigned iFormID, uiDataSize, uiUncompressedSize;
    TESForm* pForm;
    unsigned iChangeFlags, iOldChangeFlags;
    unsigned short usFlags;
    unsigned char FormInfo, cVersion;
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {};
class BGSLoadGameSubBuffer {
public:
    void CreateLoadFormData(BGSLoadFormBuffer&, TESForm*);
};
class ExtraDataList {
public:
    BGSLoadGameSubBuffer* GetSavedAnimation() const;
};
// The holder is a base of the live reference. The call adjusts it without a null test.
struct AnimationBases : TESForm, BSHandleRefObject, BSTEventSink<BSActiveGraphIfInactiveEvent>,
    BSTEventSink<BSAnimationGraphEvent>, BSTEventSink<BGSInventoryListEvent::Event> {
    IAnimationGraphManagerHolder holder;
};
class AnimationStreamLoadGame;
extern unsigned char AnimationStreamLoadGame_dtor(const AnimationStreamLoadGame*);
extern const void* AnimationStreamLoadGame_vftable[];
class IAnimationStreamRead {
public:
    const void* const* vtable;
    explicit IAnimationStreamRead(const void* const* table) : vtable(table) {}
};
class AnimationStreamLoadGame : public IAnimationStreamRead {
public:
    BGSLoadGameBuffer* apLoadGameBuffer;
    AnimationStreamLoadGame(BGSLoadGameBuffer& b) : IAnimationStreamRead(AnimationStreamLoadGame_vftable), apLoadGameBuffer(&b) {}
    ~AnimationStreamLoadGame() { AnimationStreamLoadGame_dtor(this); }
};
extern bool IAnimationGraphManagerHolder_LoadAnimationGraphManager(IAnimationGraphManagerHolder*, IAnimationStreamRead&);
extern bool ExtraDataList_RemoveSavedAnimation(ExtraDataList*);
extern bool BGSAnimationSystemUtils_InitializeActorInstant(Actor&, bool);
struct SaveGraphs {
    BGSSaveFormBuffer& buffer;
    BSScrapArray<QueuedReference*>& tasks;
    BSScrapArray<NiPointer<Actor> >& actors;
};
extern int TESScriptFunctions_Console_lambda_b72aea2c_operator_call(SaveGraphs*, const ActorHandle&);
struct AnimationDatabase {
    char header[0x100];
    struct Cache { char entries[0x22600]; char lock; } cache;
};
extern AnimationDatabase* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern void BSResource_EntryBucketQueue_Process_lambda_cd91042c(void*, AnimationDatabase::Cache*&);
extern void BSSystemFileStreamer_UncacheAll(bool);
namespace BSResource { class Location; }
extern void BSResource_RegisterPrefix(const char*, const char*, BSResource::Location*);
class IOManager;
extern IOManager* pIOManager_2;
enum IO_TASK_PRIORITY { queuedAnimationPriority = 5 };
extern void IOManager_LoadQueuedPriority(IOManager*, IO_TASK_PRIORITY);
class Script {
public:
    static bool ReloadAnimationGraphs(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, unsigned&);
};

// src: PC_PDB_2019 0x14052f0a0
bool Script::ReloadAnimationGraphs(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, unsigned&)
{
    BSScrapArray<ActorHandle> loadedActorA(uiMaxExpectedLoadedActorSC);
    ActorHandle playerHandle;
    loadedActorA.Add(*Actor_GetActorHandle(pPlayer_2, &playerHandle));
    {
        const ActorArray<ActorHandle, BSTArrayHeapAllocator>& list = *BSTSingletonSDMBase_pinstanceS_ProcessLists->processActors[0];
        list.ForEach([&](const ActorHandle& h) { AddUnique_Actor(loadedActorA, h); return true; });
    }
    {
        const ActorArray<ActorHandle, BSTArrayHeapAllocator>& list = *BSTSingletonSDMBase_pinstanceS_ProcessLists->processActors[1];
        list.ForEach([&](const ActorHandle& h) { AddUnique_Actor(loadedActorA, h); return true; });
    }
    BGSSaveFormBuffer saveFormBuffer;
    BSScrapArray<QueuedReference*> loadingTaskA(loadedActorA.size);
    BSScrapArray<NiPointer<Actor> > actorsToEnsureStayA(loadedActorA.size);
    SaveGraphs visitor = {saveFormBuffer, loadingTaskA, actorsToEnsureStayA};
    {
        loadedActorA.ForEach([&](const ActorHandle& h) { return TESScriptFunctions_Console_lambda_b72aea2c_operator_call(&visitor, h) == 1; });
    }
    AnimationDatabase* database = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    AnimationDatabase::Cache& cache = database->cache;
    AnimationDatabase::Cache* entry = &cache;
    for (unsigned i=0; i<32; ++i) BSResource_EntryBucketQueue_Process_lambda_cd91042c(&cache.lock, entry);
    BSSystemFileStreamer_UncacheAll(true);
    BSResource_RegisterPrefix("data\\", "data\\", 0);
    for (unsigned i=0; i<loadingTaskA.size; ++i) {
        QueuedReference* task = loadingTaskA[i];
        if (task) task->QueueMe();
    }
    IOManager_LoadQueuedPriority(pIOManager_2, queuedAnimationPriority);
    for (unsigned i=0; i<loadingTaskA.size; ++i) {
        if (!loadingTaskA[i]) continue;
        ExtraDataList* extraList = loadingTaskA[i]->reference->spExtraList.pPtr;
        BGSLoadGameSubBuffer* saved = extraList->GetSavedAnimation();
        if (saved) {
            BGSLoadFormBuffer loadFormBuffer;
            saved->CreateLoadFormData(loadFormBuffer, loadingTaskA[i]->reference);
            AnimationStreamLoadGame loadStream(loadFormBuffer);
            IAnimationGraphManagerHolder_LoadAnimationGraphManager(&reinterpret_cast<AnimationBases*>(loadingTaskA[i]->reference)->holder, loadStream);
            ExtraDataList_RemoveSavedAnimation(extraList);
        } else {
            BGSAnimationSystemUtils_InitializeActorInstant(*loadingTaskA[i]->reference, true);
        }
        QueuedReference* task = loadingTaskA[i];
        long refs = _InterlockedDecrement(&task->iRefCount);
        if (refs == 0) delete task;
    }
    return true;
}
