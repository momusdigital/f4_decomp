// Functions of bsanimation/AnimationFileManagerSingleton in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray_inst.h"
#include <string.h>
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSIntrusiveRefCounted.h"
#include <stddef.h>
#include "shared/BSTIteratorBase.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/BSAnimationDBData.h"
#include "shared/OwnedObject.h"
#include "shared/BSTScatterTableEntry.h"
#include "types/hkbAnimationBindingWithTriggers.h"
#include "types/LoadingIdleAnimData.h"
#include "types/BSAnimationGraphManager.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "types/BSAnimationGraphChannel.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/AnimVariableCacheInfo.h"
#include "types/BSAnimationGraphVariableCache.h"
#include "shared/hkbVariableValue.h"

// @f4 0x1416a6b70  bsanimation/AnimationFileManagerSingleton.cpp:687
namespace ns_AnimationFileManagerSingleton_LoadSavedIdle {

namespace BShkbHkxDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint64_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> HkxDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, HkxDB>::CArgs> HkxEntry;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryBucketQueue<HkxEntry, 32> ReleaseQueue;
        static EntryDB* GetSingleton();
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType() : pEntry(0) {}
        ~RHandleType() {
            T* pEntry = this->pEntry;
            if (pEntry) {
                DB* pDB = DB::GetSingleton();
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEntry))
                    pDB->ReleaseQueue.Push(pEntry);
            }
        }
    };
}

extern "C" HkxDB* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
inline HkxDB* HkxDB::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_BShkbHkxDB; }

typedef BSResource::RHandleType<HkxEntry, HkxDB> HkxHandle;

// File-local helpers of this unit (LoadIdle and AddLoadedIdle in an unnamed namespace).
bool LoadIdle(const BSFixedString& arAnimationFilename, HkxHandle& arHandle);
uint32_t AddLoadedIdle(const BSFixedString& arAnimationName, HkxHandle& arIdleHandle, uint64_t auiAnimGraph);

class AnimationFileManagerSingleton {
public:
    bool LoadSavedIdle(const BSFixedString& arAnimationFilename, uint64_t auiAnimationGraph) const;
};

// src: PC_PDB_2019 0x1416a6b70
bool AnimationFileManagerSingleton::LoadSavedIdle(const BSFixedString& arAnimationFilename, uint64_t auiAnimationGraph) const {
    bool bResult = false;
    HkxHandle tempHandle;
    if (LoadIdle(arAnimationFilename, tempHandle))
        bResult = AddLoadedIdle(arAnimationFilename, tempHandle, auiAnimationGraph) != (uint32_t)-1;
    return bResult;
}
}   // namespace ns_AnimationFileManagerSingleton_LoadSavedIdle

// @f4 0x1416a6c20  bsanimation/AnimationFileManagerSingleton.cpp:412
namespace ns_AnimationFileManagerSingleton_Update {
class hkbAnimationBindingWithTriggers;
struct LoadedIdleAnimData {
  BSFixedString AnimationFilename;
  void *IdleHandle;
  hkbAnimationBindingWithTriggers* spBindingWithTriggers;
  unsigned __int64 uiTemplate, uiAnimationGraph;
  ~LoadedIdleAnimData();
};
class BSAnimationGraphManager;
struct LoadingIdleAnimData {
  BSFixedString EventName;
  BSFixedString AnimationFilename;
  void *IdleHandle;
  unsigned __int64 spAnimGraph;
  BSAnimationGraphManager* spManager;
  ~LoadingIdleAnimData();
};

enum VisitAction { Stop, Continue };
struct IdleVisitor {
  VisitAction operator()(LoadedIdleAnimData &item, bool &remove) const {
    remove = item.uiTemplate == 0xffffffffu;
    return Continue;
  }
};
struct IterBase {
  ~IterBase() {}
};
template <class T> struct Iter : IterBase {
  T *ptr;
  Iter(T *p) : ptr(p) {}
  template <class A> Iter(A &a, unsigned i) {
    ptr = !a.size ? 0 : static_cast<T *>(a.data) + i;
  }
  Iter(const Iter &it) : ptr(it.ptr) {}
  Iter &operator=(const Iter &o) {
    if (this != &o)
      ptr = o.ptr;
    return *this;
  }
  ~Iter() {}
  bool operator!=(const Iter &other) const { return ptr != other.ptr; }
  Iter &operator++() {
    ++ptr;
    return *this;
  }
  T &operator*() const { return *ptr; }
  T *operator->() const { return ptr; }
};

template <class T> struct IdleArray : BSTArrayHeapAllocator, BSTArrayBase {
  Iter<T> begin() const { return !size ? 0 : static_cast<T *>(data); }
  Iter<T> end() const { return !size ? 0 : static_cast<T *>(data) + size; }
  void clear() {
    if (data) {
      T *p = static_cast<T *>(data);
      if (size)
        for (size_t count = size; count; --count) {
          p->~T();
          ++p;
        }
      size = 0;
    }
  }
};
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *);
extern void LoadingHandleQueue_AddLoadedIdles(void *, void *);
extern unsigned AddLoadedIdle(const BSFixedString &, void *, unsigned __int64);
extern __declspec(thread) unsigned etMemContextS;
extern IdleArray<LoadedIdleAnimData> LoadedHandleAndBindingA;
extern IdleArray<LoadingIdleAnimData> WaitingForEventSendAS;
extern BSReadWriteLock LoadedIdleLock;
extern char LoadingQueue;
struct Context {
  unsigned previous;
  Context() : previous(etMemContextS) { etMemContextS = 0x73; }
  ~Context() { etMemContextS = previous; }
};
class AnimationFileManagerSingleton {
public:
  void Update();
};
// src: PC_PDB_2019 0x1416a6c20
void AnimationFileManagerSingleton::Update() {
  Context context;
  BSReadWriteLock_LockForWrite(&LoadedIdleLock);
  VisitAction action = Continue;
  IdleVisitor visitor;
  Iter<LoadedIdleAnimData> it(LoadedHandleAndBindingA, 0);
  while (it != Iter<LoadedIdleAnimData>(LoadedHandleAndBindingA, LoadedHandleAndBindingA.size) &&
         action == Continue) {
    bool remove;
    action = visitor(*it, remove);
    if (remove) {
      unsigned index = static_cast<unsigned>(
          it.ptr - static_cast<LoadedIdleAnimData *>(LoadedHandleAndBindingA.data));
      unsigned tail = LoadedHandleAndBindingA.size - index - 1;
      unsigned moves = tail < 1 ? tail : 1;
      (static_cast<LoadedIdleAnimData *>(LoadedHandleAndBindingA.data) + index)
          ->~LoadedIdleAnimData();
      LoadedHandleAndBindingA.MoveItems(LoadedHandleAndBindingA.data, index,
                              LoadedHandleAndBindingA.size - moves, moves,
                              sizeof(LoadedIdleAnimData));
      --LoadedHandleAndBindingA.size;
      it = Iter<LoadedIdleAnimData>(LoadedHandleAndBindingA, index);
    } else
      ++it;
  }
  WaitingForEventSendAS.clear();
  LoadingHandleQueue_AddLoadedIdles(&LoadingQueue, &WaitingForEventSendAS);
  for (auto &item : WaitingForEventSendAS)
    AddLoadedIdle(item.AnimationFilename, &item.IdleHandle, item.spAnimGraph);
  BSReadWriteLock_UnlockWrite(&LoadedIdleLock);
}
}   // namespace ns_AnimationFileManagerSingleton_Update

// @f4 0x1416a6e50  bsanimation/AnimationFileManagerSingleton.cpp:439
namespace ns_AnimationFileManagerSingleton_UpdateForManager {
class BSAnimationGraphManager;
class BShkbAnimationGraph;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

namespace BShkbHkxDB {
    struct DBTraits;
}

namespace BSResource {
    template <class Traits> class EntryDB;
    template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template <class Data, class Args> class Entry;

    template <class EntryType, class DB>
    class RHandleType {
        mutable EntryType* entry;
    };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> IdleDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, IdleDB>::CArgs> IdleEntry;

struct LoadingIdleAnimData {
    BSFixedString animationName;
    BSFixedString eventName;
    BSResource::RHandleType<IdleEntry, IdleDB> resourceHandle;
    BSTSmartPointer<BShkbAnimationGraph> graph;
    BSTSmartPointer<BSAnimationGraphManager> manager;
};

struct LoadedIdleAnimData;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }
};

struct IdleRequestVisitor {
    const LoadingIdleAnimData& idle;
    bool& accepted;
};

extern BSTArray<LoadedIdleAnimData> LoadedHandleAndBindingA;
extern BSReadWriteLock LoadedIdleLock;
extern BSTArray<LoadingIdleAnimData> WaitingForEventSendAS;
extern "C" void BSAnimationGraphManager_VisitActiveGraph_lambda_24438e4e(BSAnimationGraphManager*, const IdleRequestVisitor&);
extern "C" void BSTArray_ConditionalRemove_lambda_4c0aa971(BSTArray<LoadedIdleAnimData>*, const LoadingIdleAnimData* const&, bool);

inline bool SendIdleRequest(const LoadingIdleAnimData& idle)
{
    bool accepted = false;
    const IdleRequestVisitor visitor = { idle, accepted };
    BSAnimationGraphManager_VisitActiveGraph_lambda_24438e4e(idle.manager.get(), visitor);
    return accepted;
}

enum MEM_CONTEXT { MC_ANIMATION = 0x73 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    MEM_CONTEXT previous;
};

class AnimationFileManagerSingleton {
public:
    void UpdateForManager(const BSTSmartPointer<BSAnimationGraphManager>& manager);
};

// src: PC_PDB_2019 0x1416a6e50
void AnimationFileManagerSingleton::UpdateForManager(const BSTSmartPointer<BSAnimationGraphManager>& aspManagerC)
{
    AutoMemContext context(MC_ANIMATION);
    LoadedIdleLock.LockForRead();
    const unsigned int notFound = static_cast<unsigned int>(-1);
    unsigned int index = notFound;
    for (unsigned int i = 0; i < WaitingForEventSendAS.GetSize(); ++i) {
        if (index != notFound)
            break;
        if (WaitingForEventSendAS[i].manager.get() == aspManagerC.get())
            index = i;
    }
    const bool requested = index != notFound && SendIdleRequest(WaitingForEventSendAS[index]);
    LoadedIdleLock.UnlockRead();
    if (index != notFound && !requested) {
        LoadedIdleLock.LockForWrite();
        const LoadingIdleAnimData* idle = &WaitingForEventSendAS[index];
        BSTArray_ConditionalRemove_lambda_4c0aa971(&LoadedHandleAndBindingA, idle, true);
        LoadedIdleLock.UnlockWrite();
    }
}
}   // namespace ns_AnimationFileManagerSingleton_UpdateForManager

// @f4 0x1416a7a30  bsanimation/AnimationFileManagerSingleton.cpp:229
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_AddLoadedIdle {
#define BSTARRAY_SPECIAL_MEMBERS

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};


class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);

    BSStringPool::Entry* pData;
};

namespace BSResource {
    // A loaded resource: the low 16 bits of the word at +8 count its handles; the word at +0xa is set while it is
    // tracked.
    class EntryBase {
    public:
        virtual void Vf00();
        virtual void Vf08();
        virtual void Vf10();
        virtual void OnLastHandleReleased();

        union {
            volatile long iCountAndFlags;
            struct {
                uint16_t usCount;
                uint16_t usTracked;
            };
        };
    };

    inline void AcquireHandle(EntryBase* apEntry)
    {
        if (apEntry && apEntry->usTracked) {
            long iOld;
            long iNew;
            do {
                iOld = apEntry->iCountAndFlags;
                iNew = (((iOld + 1) ^ iOld) & 0xffff) ^ iOld;
            } while (_InterlockedCompareExchange(&apEntry->iCountAndFlags, iNew, iOld) != iOld);
        }
    }

    inline void ReleaseHandle(EntryBase* apEntry)
    {
        if (apEntry && apEntry->usTracked) {
            long iOld;
            long iNew;
            do {
                iOld = apEntry->iCountAndFlags;
                iNew = (((iOld - 1) ^ iOld) & 0xffff) ^ iOld;
            } while (_InterlockedCompareExchange(&apEntry->iCountAndFlags, iNew, iOld) != iOld);
            if (!static_cast<uint16_t>(iNew))
                apEntry->OnLastHandleReleased();
        }
    }
}

struct IdleHandle {
    IdleHandle(IdleHandle& arOther) { void* p = arOther.pEntry; arOther.pEntry = 0; pEntry = p; }

    void* pEntry;
};

struct DataHandle {
    DataHandle() : pData(0) {}

    BSResource::EntryBase* pData;
};

struct LoadedIdle {
    LoadedIdle(const BSFixedString& arName, IdleHandle& arHandle, uint64_t auiAnimGraph)
        : kName(arName), kHandle(arHandle), uiIndex(0xffffffff), uiAnimGraph(auiAnimGraph)
    {
    }

    BSFixedString kName;
    IdleHandle kHandle;
    DataHandle kData;
    uint64_t uiIndex;
    uint64_t uiAnimGraph;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(data); }
};

extern BSTArray<LoadedIdle> LoadedHandleAndBindingA;
extern BSReadWriteLock LoadedIdleLock;

// src: PC_PDB_2019 0x1416a7a30
unsigned int AddLoadedIdle(const BSFixedString& arAnimationName, const IdleHandle& arIdleHandle, unsigned __int64 auiAnimGraph)
{
    MemoryContextScope kContext(0x73);
    BSAutoWriteLock kLock(LoadedIdleLock);

    uint32_t uiFound = 0xffffffff;
    for (uint32_t i = 0; uiFound == 0xffffffff; ++i) {
        if (i >= LoadedHandleAndBindingA.size)
            break;
        LoadedIdle* pData = LoadedHandleAndBindingA.GetData();
        if (pData[i].kHandle.pEntry == arIdleHandle.pEntry && auiAnimGraph == pData[i].uiAnimGraph)
            uiFound = i;
    }

    uint32_t uiIndex;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&LoadedHandleAndBindingA);
        uiIndex = LoadedHandleAndBindingA.AddUninitialized(kFunctor, LoadedHandleAndBindingA.capacity, sizeof(LoadedIdle));
    }
    if (uiIndex != 0xffffffff) {
        LoadedIdle* pNew = &LoadedHandleAndBindingA.GetData()[uiIndex];
        if (pNew)
            new (pNew) LoadedIdle(arAnimationName, const_cast<IdleHandle&>(arIdleHandle), auiAnimGraph);
    }

    if (uiFound != 0xffffffff) {
        LoadedIdle& rSource = LoadedHandleAndBindingA.GetData()[uiFound];
        LoadedIdle& rDest = LoadedHandleAndBindingA.GetData()[uiIndex];
        BSResource::AcquireHandle(rSource.kData.pData);
        BSResource::ReleaseHandle(rDest.kData.pData);
        rDest.kData.pData = rSource.kData.pData;
    }
    return uiIndex;
}
}   // namespace ns_AddLoadedIdle
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1416a7d40  bsanimation/AnimationFileManagerSingleton.cpp:300
namespace ns_AddIdleWaitForLoad {

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" BSReadWriteLock LoadedIdleLock;
extern "C" uint8_t LoadingQueue[];
extern "C" void BSTArray_Add_LoadingIdleAnimData(void* table, void* self, void* a, void* b, void* c, void* d);

struct AutoMemContext {
    explicit AutoMemContext(uint32_t id) : prev(etMemContextS) {
        etMemContextS = id;
    }
    ~AutoMemContext() {
        etMemContextS = prev;
    }
    uint32_t prev;
};

struct Target {
    void Fn(void* a, void* b, void* c, void* d);
};

void Target::Fn(void* arAnimationFilename, void* arIdleHandle, void* aspAnimationGraph, void* aspManager) {
    AutoMemContext ctx(0x73);
    BSReadWriteLock_LockForWrite(&LoadedIdleLock);
    BSTArray_Add_LoadingIdleAnimData(LoadingQueue, this, arAnimationFilename, arIdleHandle, aspAnimationGraph, aspManager);
    LoadedIdleLock.UnlockWrite();
}
}   // namespace ns_AddIdleWaitForLoad

// @f4 0x1416a7f00  bsanimation/AnimationFileManagerSingleton.cpp:336
namespace ns_GetBindingWithTriggersAtIndex {

class hkbAnimationBindingWithTriggers : public hkReferencedObject {};
namespace BSStringPool { struct Entry; }
namespace BSResource { struct EntryBase; }

// Field names inferred from the constructor and destructor.
struct LoadedIdleAnimData
{
    BSFixedString name;
    BSResource::EntryBase* entry;
    hkRefPtr<hkbAnimationBindingWithTriggers> binding;
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
};

extern BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator> LoadedHandleAndBindingA; // LoadedHandleAndBindingA
extern BSReadWriteLock LoadedIdleLock; // LoadedIdleLock

namespace
{
// src: PC_PDB_2019 0x1416a7f00
void GetBindingWithTriggersAtIndex(unsigned int auiIndex,
    hkRefPtr<hkbAnimationBindingWithTriggers>& arOutBindingWithTrigger)
{
    LoadedIdleLock.LockForRead();
    arOutBindingWithTrigger = auiIndex < LoadedHandleAndBindingA.size
        ? LoadedHandleAndBindingA[auiIndex].binding
        : hkRefPtr<hkbAnimationBindingWithTriggers>();
    LoadedIdleLock.UnlockRead();
}
}
}   // namespace ns_GetBindingWithTriggersAtIndex

// @f4 0x1416a80e0  bsanimation/AnimationFileManagerSingleton.cpp:346
namespace ns_GetHandleAndNameAtIndex {
// src: PC_PDB_2019 0x1416a80e0

class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& other);
    void* pData;
};


class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& lock) : m_lock(lock) { m_lock.LockForRead(); }
    ~BSAutoReadLock() { m_lock.UnlockRead(); }
private:
    BSReadWriteLock& m_lock;
    BSAutoReadLock& operator=(const BSAutoReadLock&);
};

namespace BSResource {
struct RHandleTypeDummy {
    void* handle;
};
}

struct LoadedIdleAnimData {
    BSFixedString filename;
    BSResource::RHandleTypeDummy handle;
    uint64_t spBindingWithTriggers_m_pntr;
    uint64_t uiTemplate;
    uint64_t uiAnimationGraph;
};

struct LoadedIdleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    const LoadedIdleAnimData& operator[](unsigned int index) const {
        return static_cast<const LoadedIdleAnimData*>(data)[index];
    }
};

extern "C" LoadedIdleArray LoadedHandleAndBindingA;
extern "C" BSReadWriteLock LoadedIdleLock;
extern "C" BSResource::RHandleTypeDummy nullHandle;
extern "C" unsigned int S5_AnimationFileManagerSingleton;
extern "C" void atexit_anonymous_namespace_GetHandleAndNameAtIndex_nullHandle();
extern "C" int atexit(void (*func)(void));

namespace {

const BSResource::RHandleTypeDummy& GetHandleAndNameAtIndex(unsigned int auiIndex, BSFixedString& arAnimationFilename) {
    if ((S5_AnimationFileManagerSingleton & 1) == 0) {
        S5_AnimationFileManagerSingleton |= 1;
        nullHandle.handle = 0;
        atexit(atexit_anonymous_namespace_GetHandleAndNameAtIndex_nullHandle);
    }

    BSAutoReadLock lock(LoadedIdleLock);
    bool valid = auiIndex < LoadedHandleAndBindingA.size;
    if (valid) {
        arAnimationFilename = LoadedHandleAndBindingA[auiIndex].filename;
    }
    if (valid) return LoadedHandleAndBindingA[auiIndex].handle;
    return nullHandle;
}

}
}   // namespace ns_GetHandleAndNameAtIndex

// @f4 0x1416a8670  bsanimation/AnimationFileManagerSingleton.cpp:516
namespace ns_AnimationFileManagerSingleton_lambda_577a9ac9_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        const uint32_t uiTail = size - uiIndex - 1;
        const uint32_t uiMove = uiTail < 1 ? uiTail : 1;
        static_cast<T*>(Allocator::data)[uiIndex].~T();
        MoveItems(Allocator::data, uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSTArrayIterator<T> it = begin();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};


// A loaded idle animation (0x28 bytes; field names assumed).
struct LoadedIdleAnimData
{
public:
    ~LoadedIdleAnimData();

    BSFixedString sAnimFile;          // 0x00
    void* pHandle[2];                 // 0x08
    unsigned __int64 uiRequestID;     // 0x18
    const void* pOwner;               // 0x20
};


// Scoped write lock.  src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

extern BSTArray<LoadedIdleAnimData> LoadedHandleAndBindingA;   // the loaded idles
extern BSReadWriteLock LoadedIdleLock;                // guards the idle arrays

template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, Policy>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;   // 0x0
};

// The lambda in AnimationFileManagerSingleton.cpp that drops, under the idle lock, every loaded idle the animation
// graph manager still holds without a request.
class lambda_577a9ac94a1d5a35b485a81cc94a044f
{
public:
    void operator()(const BSTSmartPointer<BSAnimationGraphManager>& aspAnimationGraphC) const;
};

// src: PC_PDB_2019 0x1416a8670
void lambda_577a9ac94a1d5a35b485a81cc94a044f::operator()(const BSTSmartPointer<BSAnimationGraphManager>& aspAnimationGraphC) const
{
    BSAutoWriteLock lock(LoadedIdleLock);
    LoadedHandleAndBindingA.ConditionalRemove([&](LoadedIdleAnimData& arData, bool& rbRemove) -> BSContainer::ForEachResult
    {
        rbRemove = arData.pOwner == aspAnimationGraphC.pPtr && arData.uiRequestID == 0xffffffff;
        return BSContainer::Continue;
    }, true);
}
}   // namespace ns_AnimationFileManagerSingleton_lambda_577a9ac9_operator_call

// @f4 0x1416a8a60  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_LoadedIdleAnimData {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown_Entry;
class hkbAnimationBindingWithTriggers;

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& aRHS);

    const char* data;
};

// A handle to a loaded animation resource; copying it hands the entry over and empties the source.
// src: PC_PDB_2019 (BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*,...>,BSResource::EntryDB<BShkbHkxDB::DBTraits> >)
class Unknown_Handle {
public:
    Unknown_Handle(const Unknown_Handle& aRHS)
    {
        Unknown_Entry* pOther = aRHS.pEntry;
        aRHS.pEntry = nullptr;
        pEntry = pOther;
    }

    mutable Unknown_Entry* pEntry;
};

// A Havok reference-counted pointer.  src: PC_PDB_2019 hkRefPtr<hkbAnimationBindingWithTriggers>
class Unknown_BindingPtr {
public:
    Unknown_BindingPtr() : pObject(nullptr) {}

    hkbAnimationBindingWithTriggers* pObject;
};

// An idle animation loaded for a graph.  src: PC_PDB_2019 LoadedIdleAnimData
class LoadedIdleAnimData {
public:
    LoadedIdleAnimData(const BSFixedString& aFilename, const Unknown_Handle& aHandle, uint64_t auiAnimationGraph)
        : AnimationFilename(aFilename), IdleHandle(aHandle), uiTemplate(0xffffffff), uiAnimationGraph(auiAnimationGraph)
    {
    }

    BSFixedString AnimationFilename;
    Unknown_Handle IdleHandle;
    Unknown_BindingPtr spBindingWithTriggers;
    uint64_t uiTemplate;
    const uint64_t uiAnimationGraph;
};

static_assert(sizeof(LoadedIdleAnimData) == 40, "LoadedIdleAnimData");

// A BSTArray<LoadedIdleAnimData> on the heap allocator.
template <class T>
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Appends an item built from the arguments and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x1416a8a60 (BSTArray<LoadedIdleAnimData,BSTArrayHeapAllocator>::Add)
    template <class A0, class A1, class A2>
    uint32_t BSTArray_Add_LoadedIdleAnimData(A0 aP0, A1 aP1, A2 aP2)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(aP0, aP1, aP2);
        }
        return index;
    }
};

template uint32_t Unknown_Array<LoadedIdleAnimData>::BSTArray_Add_LoadedIdleAnimData<const BSFixedString&, const Unknown_Handle&, uint64_t>(
    const BSFixedString& aP0, const Unknown_Handle& aP1, uint64_t aP2);
}   // namespace ns_BSTArray_Add_LoadedIdleAnimData

// @f4 0x1416a8b20  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_2e4fee3c {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

namespace BSStringPool
{
    class Entry;
}


// src: PC_PDB_2019 (LoadedIdleAnimData, 40 bytes: its key at 0x20; names assumed)
struct LoadedIdleAnimData
{
    ~LoadedIdleAnimData();

    char cData00[0x20];
    const void* pAnimKey;   // 0x20
};

// The lambda in AnimationFileManagerSingleton.cpp that marks the loaded idles of one animation and records a hit.
class lambda_2e4fee3c7a8d6c3460eb9ae1b4abb4dc
{
public:
    BSContainer::ForEachResult operator()(const LoadedIdleAnimData& arData, bool& rbRemove) const
    {
        const bool bMatch = arData.pAnimKey == rpAnimKey;
        rbFound = rbFound || bMatch;
        rbRemove = bMatch;
        return BSContainer::Continue;
    }

    const void* const& rpAnimKey;
    bool& rbFound;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x1416a8b20
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<LoadedIdleAnimData>::ConditionalRemove<lambda_2e4fee3c7a8d6c3460eb9ae1b4abb4dc>(
    const lambda_2e4fee3c7a8d6c3460eb9ae1b4abb4dc& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_2e4fee3c

// @f4 0x1416a8cc0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_4c0aa971 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        const uint32_t uiTail = size - uiIndex - 1;
        const uint32_t uiMove = uiTail < 1 ? uiTail : 1;
        static_cast<T*>(Allocator::data)[uiIndex].~T();
        MoveItems(Allocator::data, uiIndex, size - uiMove, uiMove, sizeof(T));
        --size;
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    void* pData;
};

// A loaded idle animation (0x28 bytes; field names assumed).
struct LoadedIdleAnimData
{
public:
    ~LoadedIdleAnimData();

    BSFixedString sAnimFile;          // 0x00
    void* pHandle[2];                 // 0x08
    unsigned __int64 uiRequestID;     // 0x18
    const void* pOwner;               // 0x20
};

// The idle request the lambda looks for (field names assumed).
struct IdleAnimRequest
{
    void* pVtbl;
    BSFixedString sAnimFile;          // 0x08
    void* pData10;
    const void* pOwner;               // 0x18
};

// The lambda in AnimationFileManagerSingleton.cpp that finds the first unrequested entry of an animation and owner
// and drops it.
class lambda_4c0aa971614721513b997af605a0fbb9
{
public:
    bool IsMatch(const LoadedIdleAnimData& arData) const
    {
        return arData.pOwner == rRequest.pOwner && arData.uiRequestID == 0xffffffff && arData.sAnimFile == rRequest.sAnimFile;
    }

    BSContainer::ForEachResult operator()(LoadedIdleAnimData& arData, bool& rbRemove) const
    {
        const bool bMatch = IsMatch(arData);
        rbRemove = bMatch;
        return bMatch ? BSContainer::Stop : BSContainer::Continue;
    }

    const IdleAnimRequest& rRequest;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x1416a8cc0
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<LoadedIdleAnimData>::ConditionalRemove<lambda_4c0aa971614721513b997af605a0fbb9>(
    const lambda_4c0aa971614721513b997af605a0fbb9& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_4c0aa971

// @f4 0x1416a9030  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_LoadingIdleAnimData {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

namespace BSStringPool
{
    class Entry;
}


// src: PC_PDB_2019 (LoadingIdleAnimData, 40 bytes)
struct LoadingIdleAnimData
{
    ~LoadingIdleAnimData();

    char cData00[0x28];
};

// The lambda (named by the pack's callee list) that handles each loading idle; its body is not inlined.
class lambda_1cc7119b1d08ea4692e995411f8301ce
{
public:
    BSContainer::ForEachResult operator()(const LoadingIdleAnimData& arData, bool& rbRemove) const { return AnimationFileManagerSingleton_lambda_1cc7119b_operator_call(arData, rbRemove); }

    // The lambda body (not inlined in the game).
    BSContainer::ForEachResult AnimationFileManagerSingleton_lambda_1cc7119b_operator_call(const LoadingIdleAnimData& arData, bool& rbRemove) const;

    char cCaptures[0x8];
};

// Removes the elements the functor marks, until the functor stops.
// src: reasoned 0x1416a9030 (the pack names its callee <lambda_1cc7119b1d08ea4692e995411f8301ce>::operator(): this is that lambda's ConditionalRemove)
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bshouldDelete = false;
        eResult = aFunctor(*it, bshouldDelete);
        if (bshouldDelete)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<LoadingIdleAnimData>::ConditionalRemove<lambda_1cc7119b1d08ea4692e995411f8301ce>(
    const lambda_1cc7119b1d08ea4692e995411f8301ce& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_LoadingIdleAnimData

// @f4 0x1416a91f0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_c6e46cb0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

namespace BSStringPool
{
    class Entry;
}


// src: PC_PDB_2019 (LoadedIdleAnimData, 40 bytes: its key at 0x20; names assumed)
struct LoadedIdleAnimData
{
    ~LoadedIdleAnimData();

    char cData00[0x18];
    unsigned __int64 uiRequestID;   // 0x18
    const void* pAnimKey;           // 0x20
};

// The lambda in AnimationFileManagerSingleton.cpp that marks the unrequested loaded idles of one animation.
class lambda_c6e46cb0d4792d75c187bf157593daf2
{
public:
    BSContainer::ForEachResult operator()(const LoadedIdleAnimData& arData, bool& rbRemove) const
    {
        if (arData.pAnimKey == rpAnimKey && arData.uiRequestID == 0xffffffff)
            rbRemove = true;
        return BSContainer::Continue;
    }

    const void* const& rpAnimKey;
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x1416a91f0
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSTArrayIterator<T> it = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<LoadedIdleAnimData>::ConditionalRemove<lambda_c6e46cb0d4792d75c187bf157593daf2>(
    const lambda_c6e46cb0d4792d75c187bf157593daf2& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_c6e46cb0

// @f4 0x1416a9390  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_LoadingIdleAnimData {
class BSFixedString { public: const char* text; BSFixedString(); BSFixedString& operator=(const BSFixedString&); };


struct Entry;
struct Queue;
extern void BSResource_EntryQueue_Push_BSAnimationDBData(Queue*,Entry*);
struct Queue { Entry* head; Entry* tail; uint64_t state; void Push(Entry* entry) { BSResource_EntryQueue_Push_BSAnimationDBData(this,entry); } };
struct Database { void Push(Entry* entry) { uint32_t s = writeBucket + 31U; Buckets[static_cast<size_t>(s) & 31U].Push(entry); }
 char streamer[0x22700]; Queue Buckets[32]; volatile unsigned writeBucket; };
extern Database* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry*);
extern void BSResource_EntryQueue_Push_BSAnimationDBData(Queue*,Entry*);
struct BSAnimationGraphManager { virtual ~BSAnimationGraphManager(); volatile long references; };
struct SmartPtr {
    SmartPtr() : pointer(0) {}
    BSAnimationGraphManager* pointer;
    void Assign(BSAnimationGraphManager* next) {
        BSAnimationGraphManager* old = pointer;
        if (next != old) {
            if (next) _InterlockedIncrement(&next->references);
            pointer = next;
            if (old && !_InterlockedDecrement(&old->references)) delete old;
        }
    }
};
struct LoadingIdleAnimData {
    BSFixedString eventName, filename;
    mutable Entry* idle;
    SmartPtr graph, manager;
    LoadingIdleAnimData(const LoadingIdleAnimData& other) : idle(0) {
        eventName = other.eventName;
        filename = other.filename;
        Entry* incoming = other.idle;
        Entry* old = idle;
        if (incoming != old) {
            other.idle = 0;
            idle = incoming;
            if (old) {
                Database* db = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
                if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(old)) {
                    db->Push(old);
                }
            }
        }
        graph.Assign(other.graph.pointer);
        manager.Assign(other.manager.pointer);
    }
};
struct IdleArray {
    LoadingIdleAnimData* data;
    void BSTArray_ConstructItems_LoadingIdleAnimData(unsigned start, unsigned count, const LoadingIdleAnimData& source);
};
// src: PC_PDB_2019 0x1416a9390
void IdleArray::BSTArray_ConstructItems_LoadingIdleAnimData(unsigned aiStartIndex, unsigned aiCount, const LoadingIdleAnimData& aP0) {
    LoadingIdleAnimData* current = data + aiStartIndex;
    for(unsigned i = 0; i < aiCount; ++i, ++current)
        new(current) LoadingIdleAnimData(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_LoadingIdleAnimData

// @f4 0x1416a94f0  bscore/BSTArray.inl:1408
namespace ns_BSTArray_ConstructItems_BSAnimationGraphManager {
// Constructs a run of idle animation load records in place, each from the same arguments.

// A pooled, reference-counted string.  src: PC_PDB_2019
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};


namespace BShkbHkxDB {
struct DBTraits;
}

namespace BSResource {

template <class Traits>
class EntryDB;

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs;
};

template <class Data, class Args>
class Entry;

// A handle to a resource entry; copying hands the entry over to the new handle.  src: PC_PDB_2019
template <class EntryType, class DB>
class RHandleType {
public:
    RHandleType(const RHandleType& other) : entry(other.Release()) {}

    EntryType* Release() const
    {
        EntryType* released = entry;
        entry = 0;
        return released;
    }

    mutable EntryType* entry;
};

}  // namespace BSResource

// The reference count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object)
    {
        _InterlockedIncrement(&object->refCount);
    }
};

// A counted reference to an object.  src: PC_PDB_2019
template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : object(other.object)
    {
        if (other.object) {
            RefCountPolicy::Acquire(other.object);
        }
    }

    T* object;
};

class BShkbAnimationGraph {
public:
    uint64_t unk00;
    long refCount;
};

class BSAnimationGraphManager {
public:
    uint64_t unk00;
    long refCount;
};

typedef BSResource::RHandleType<
    BSResource::Entry<BSAnimationDBData*,
                      BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BShkbHkxDB::DBTraits> >
    AnimationDBHandle;

// An idle animation whose behavior graph is still loading.  src: PC_PDB_2019
struct LoadingIdleAnimData {
    LoadingIdleAnimData(const BSFixedString& name, const BSFixedString& path, const AnimationDBHandle& handle,
                        const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph,
                        const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& manager)
        : name(name), path(path), handle(handle), graph(graph), manager(manager)
    {
    }

    BSFixedString name;
    BSFixedString path;
    AnimationDBHandle handle;
    BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> graph;
    BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> manager;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A1, class A2, class A3, class A4, class A5>
    void ConstructItems(uint32_t index, uint32_t count, A1&& a1, A2&& a2, A3&& a3, A4&& a4, A5&& a5);
};

// src: PC_PDB_2019 0x1416a94f0
template <class T, class Allocator>
template <class A1, class A2, class A3, class A4, class A5>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, A1&& aP0, A2&& aP1, A3&& aP2, A4&& aP3,
                                            A5&& aP4)
{
    T* item = static_cast<T*>(this->data) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++item) {
        new (item) T(aP0, aP1, aP2, aP3, aP4);
    }
}

template void BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::ConstructItems<
    const BSFixedString&, const BSFixedString&, const AnimationDBHandle&,
    const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&,
    const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&>(
    uint32_t, uint32_t, const BSFixedString&, const BSFixedString&, const AnimationDBHandle&,
    const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>&,
    const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>&);
}   // namespace ns_BSTArray_ConstructItems_BSAnimationGraphManager

// @f4 0x1416a95d0  bscore/BSTArray.inl:1380
namespace ns_BSTArray_ConstructItems_LoadedIdleAnimData {
class BSFixedString  // src: RTTI
{
public:
	BSFixedString(const BSFixedString& a_rhs);

	const char* data;  // 00
};


struct OwnedPointer
{
	OwnedPointer(OwnedPointer&& a_rhs)
	{
		OwnedObject* moved = a_rhs.ptr;
		a_rhs.ptr = 0;
		ptr = moved;
	}

	OwnedObject* ptr;
};

struct NamedEntry
{
	NamedEntry(const BSFixedString& a_name, OwnedPointer&& a_object, uint64_t a_value) :
		name(a_name), object(static_cast<OwnedPointer&&>(a_object)), unk10(0), index(0xFFFFFFFF), value(a_value)
	{}

	BSFixedString name;    // 00
	OwnedPointer  object;  // 08
	uint64_t      unk10;   // 10
	uint64_t      index;   // 18
	uint64_t      value;   // 20
};

struct NamedEntryArray
{
	void BSTArray_ConstructItems_LoadedIdleAnimData(uint32_t a_start, uint32_t a_count, const BSFixedString& a_name, OwnedPointer&& a_object, uint64_t a_value);

	NamedEntry* data;  // 00
};

void NamedEntryArray::BSTArray_ConstructItems_LoadedIdleAnimData(uint32_t aiStartIndex, uint32_t aiCount, const BSFixedString& aP0, OwnedPointer&& aP1, uint64_t aP2)
{
	NamedEntry* entry = data + aiStartIndex;
	for (uint32_t i = 0; i < aiCount; ++i, ++entry)
		new (entry) NamedEntry(aP0, static_cast<OwnedPointer&&>(aP1), aP2);
}
}   // namespace ns_BSTArray_ConstructItems_LoadedIdleAnimData

// @f4 0x1416a96d0  bsanimation/BSAnimationGraphManager.h:170
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_1638893e {
// The names of the allocation contexts are unknown.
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

// src: symbol map (BSAutoLockWriteLockPolicy<BSReadWriteLock>::Lock / Unlock)

template <>
struct BSAutoLockWriteLockPolicy<BSReadWriteLock> {
    static void Lock(BSReadWriteLock& arLock) { arLock.LockForWrite(); }
    static void Unlock(BSReadWriteLock& arLock) { arLock.UnlockWrite(); }
};

namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

namespace Private
{
template <class T, class Allocator>
class RemovalArray : public ::BSTArray<T, Allocator> {
public:
    // Q14: The end iterator is rebuilt after each visit. After a fast removal,
    // the item moved into the vacated slot must be visited before advancing.
    class iterator {
    public:
        iterator(RemovalArray* array, uint32_t index) : ptr(array->size == 0 ? 0 : static_cast<T*>(array->data) + index) {}
        ~iterator() {}
        iterator& operator=(const iterator& other)
        {
            if (this != &other)
                ptr = other.ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        T* ptr;
    };

    void DestructItems(uint32_t index, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i)
            (static_cast<T*>(this->data) + index + i)->~T();
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t moveCount = count;
        if (size - index - count < count)
            moveCount = size - index - count;
        DestructItems(index, count);
        MoveItems(this->data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }

    void RemoveAt(uint32_t index, uint32_t count)
    {
        DestructItems(index, count);
        if (size == count) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it(this, 0);
        BSContainer::ForEachResult result = BSContainer::Continue;
        while (it != iterator(this, size) && result == BSContainer::Continue) {
            bool bShouldDelete = false;
            result = aFunctor(*it.ptr, bShouldDelete);
            if (bShouldDelete) {
                uint32_t index;
                if (abRemoveFast) {
                    index = (uint32_t)(it.ptr - static_cast<T*>(this->data));
                    RemoveFast(index, 1);
                    it = iterator(this, index);
                } else {
                    index = (uint32_t)(it.ptr - static_cast<T*>(this->data));
                    RemoveAt(index, 1);
                    it = iterator(this, index);
                }
            } else {
                it.ptr++;
            }
        }
    }
};
}

class BShkbAnimationGraph;

// src: PC_PDB_2019 BSAnimationGraphManager and bssystem/bstsmartpointer.h
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;
template<class T>
class BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> {
public:
    T* pPtr;
};

// src: PC_PDB_2019 LoadedIdleAnimData (40 bytes)
struct LoadedIdleAnimData {
    ~LoadedIdleAnimData();

    BSFixedString AnimationFilename;       // +0x00
    void* IdleHandle;                      // +0x08 BSResource::RHandleType<...>
    hkbAnimationBindingWithTriggers* spBindingWithTriggers;           // +0x10 hkRefPtr<hkbAnimationBindingWithTriggers>
    uint64_t uiTemplate;                   // +0x18
    const uint64_t uiAnimationGraph;       // +0x20
};

// src: symbol map (AnimationFileManagerSingleton::LoadedHandleAndBindingA, AnimationFileManagerSingleton::LoadedIdleLock)
extern Private::RemovalArray<LoadedIdleAnimData, BSTArrayHeapAllocator> LoadedHandleAndBindingA;
extern BSReadWriteLock LoadedIdleLock;

// The closure of the lambda that removes the loaded idles bound to a graph; captures by reference.
struct lambda_1638893e1e4f2f9c8b80aa8bb41e5b6b {
    bool& rbRemoved;

    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph>& arGraph) const;
};

struct LoadedIdleGraphMatch {
    bool& rbFound;
    const BSTSmartPointer<BShkbAnimationGraph>& rGraph;
    BSContainer::ForEachResult operator()(LoadedIdleAnimData& arData, bool& abDelete) const
    {
        abDelete = arData.uiAnimationGraph == reinterpret_cast<uint64_t>(rGraph.pPtr);
        rbFound = rbFound || abDelete;
        return BSContainer::Continue;
    }
};

__forceinline BSContainer::ForEachResult lambda_1638893e1e4f2f9c8b80aa8bb41e5b6b::operator()(const BSTSmartPointer<BShkbAnimationGraph>& arGraph) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(LoadedIdleLock);
    bool& rbFound = rbRemoved;
    LoadedIdleGraphMatch kMatch = { rbFound, arGraph };
    LoadedHandleAndBindingA.ConditionalRemove(kMatch, true);
    return BSContainer::Continue;
}

typedef BSTSmartPointer<BShkbAnimationGraph> GraphPointer;
// src: PC_PDB_2019 BSAnimationGraphManager::spGraphA, bscore/bstsmallarray.h
template<class T, int N> class BSTSmallArray;
template<> class BSTSmallArray<GraphPointer, 1> : public BSTArray<GraphPointer, BSTSmallArrayHeapAllocator<8> >
{
};
typedef BSTSmallArray<GraphPointer, 1> GraphArray;

// BSTSmallArrayHeapAllocator<8>::ExtendedBuffer has no named record in the PDB.
// The capacity high bit selects the inline slot in the second word.
struct GraphStorage {
    uint32_t capacity;
    union { const GraphPointer* external; unsigned char local[8]; } buffer;
};
static inline const GraphPointer* GraphData(const GraphArray& graphs)
{
    const GraphStorage* s = reinterpret_cast<const GraphStorage*>(graphs.ExtendedBuffer);
    return (s->capacity & 0x80000000u)
        ? reinterpret_cast<const GraphPointer*>(&graphs.ExtendedBuffer[offsetof(GraphStorage, buffer)])
        : s->buffer.external;
}


// src: PC_PDB_2019 BSAnimationGraphManager (224 bytes)
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    struct DependentManagerSmartPtr;
    struct EventPair;   // BSTTuple<BSFixedString, BSFixedString>

    template<class F> void ForEachAnimationGraph(const F& arFunctorC) const;

    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator> spBoundChannelA;  // +0x10
    BSTArray<BSTSmartPointer<BSAnimationGraphChannel>, BSTArrayHeapAllocator> spBumpedChannelA;  // +0x28
    GraphArray spGraphA;  // +0x40
    BSTArray<DependentManagerSmartPtr, BSTArrayHeapAllocator> spSubManagersA;  // +0x58
    BSTArray<EventPair, BSTArrayHeapAllocator> EventQueueA;  // +0x70
    BSAnimationGraphVariableCache VariableCache;  // +0x88
    mutable BSSpinLock slUpdateLock;  // +0xc8
    mutable BSSpinLock slDependentManagerLock;  // +0xd0
    uint32_t uiActiveGraph;  // +0xd8
    uint32_t uiGenerateDepth;  // +0xdc
};

static_assert(sizeof(LoadedIdleAnimData) == 40, "idle array stride");
static_assert(offsetof(LoadedIdleAnimData, uiAnimationGraph) == 0x20, "graph identity");
static_assert(offsetof(GraphStorage, buffer) == 8, "local slot");
static_assert(sizeof(GraphStorage) == sizeof(BSTSmallArrayHeapAllocator<8>), "small array storage");
static_assert(sizeof(GraphArray) == 0x18, "graph array");
static_assert(offsetof(BSAnimationGraphManager, spGraphA) == 0x40, "graphs");
static_assert(offsetof(BSAnimationGraphManager, slUpdateLock) == 0xc8, "update lock");
static_assert(sizeof(BSAnimationGraphManager) == 0xe0, "manager size");

// src: PC_PDB_2019 0x1416a96d0
template<> void BSAnimationGraphManager::ForEachAnimationGraph<lambda_1638893e1e4f2f9c8b80aa8bb41e5b6b>(const lambda_1638893e1e4f2f9c8b80aa8bb41e5b6b& arFunctorC) const
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x73), false, 0, 0);
    BSAutoLock<BSSpinLock> kLock(slUpdateLock);
    BSContainer::ForEachResult result = BSContainer::Continue;
    uint32_t i = 0;
    while (i < spGraphA.size && result == BSContainer::Continue)
    {
        const GraphPointer& graph = GraphData(spGraphA)[i];
        result = arFunctorC(graph);
        ++i;
    }
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_lambda_1638893e

// @f4 0x1416a9990  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_lambda_577a9ac9 {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
void AnimationFileManagerSingleton_lambda_577a9ac9_operator_call(void* target, uint64_t* entry);

struct BSAnimationGraphManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spBoundChannelA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t spBumpedChannelA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t capacityAndFlags;
    uint32_t unk44;
    union {
        uint64_t* spGraphA_ExtendedBuffer_Core_Buffer;
        uint64_t localEntries[1];
    };
    uint32_t spGraphA_iSize;
    uint32_t unk54;
    uint64_t spSubManagersA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t EventQueueA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t VariableCache_VariableCacheA_pBuffer;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t VariableCache_VariableQuickLookupA_pBuffer;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t VariableCache_rLock;
    uint64_t VariableCache_spGraphToCacheFor;
    BSSpinLock lock;
    uint64_t slDependentManagerLock;
    uint32_t uiActiveGraph;
    void VisitActiveGraph(void* target);
};

struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

struct Locker {
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSAnimationGraphManager::VisitActiveGraph(void* arFunctorC)
{
    ContextScope context(0x73);
    Locker locker(&lock);
    uint32_t index = uiActiveGraph;
    if (index < spGraphA_iSize) {
        uint64_t* entries = (capacityAndFlags & 0x80000000) ? localEntries : spGraphA_ExtendedBuffer_Core_Buffer;
        AnimationFileManagerSingleton_lambda_577a9ac9_operator_call(arFunctorC, &entries[index]);
    }
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_lambda_577a9ac9

// @f4 0x1416aa090
namespace ns_LoadedIdleAnimData_dtor {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};


namespace BShkbHkxDB { struct DBTraits {}; }

namespace BSResource {
    struct EntryBase;
    template <class T, class A> class Entry {};
    template <class D> class EntryDB;
    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };
    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> AnimEntry;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<AnimEntry> aQueues[32];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

class LoadedIdleAnimData {
public:
    ~LoadedIdleAnimData();
    BSFixedString AnimationFilename;
    BSResource::RHandleType<AnimEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> > IdleHandle;
    hkRefPtr<hkbAnimationBindingWithTriggers> spBindingWithTriggers;
    uint64_t uiTemplate;
    const uint64_t uiAnimationGraph;
};

namespace BSResource {
    template <class T, class DB> inline RHandleType<T, DB>::~RHandleType() {
        T* pEnt = pEntry;
        if (pEnt) {
            DB* pDB = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
            if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEnt)) {
                // The ring slot before the current one; kept as add/and like the shipped code.
                const uint32_t& ruiPrev = pDB->uiQueueIndex + 31;
                pDB->aQueues[ruiPrev & 31].Push(pEnt);
            }
        }
    }
}

// src: PC_PDB_2019 0x1416aa090
LoadedIdleAnimData::~LoadedIdleAnimData() {
}
}   // namespace ns_LoadedIdleAnimData_dtor

// @f4 0x1416aa7c0  bsanimation/AnimationFileManagerSingleton.cpp:188
namespace ns_LoadingHandleQueue_AddLoadedIdles {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }
};


template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

// The end marker every empty scatter table points at.
extern char BSTScatterTableKernel_deadbeef_uint64_BSTSetKeyValuePolicy[];

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType Entry;

    BSTScatterTableBase()
        : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(reinterpret_cast<Entry*>(BSTScatterTableKernel_deadbeef_uint64_BSTSetKeyValuePolicy)), pEntries(0)
    {
    }

protected:
    ~BSTScatterTableBase();

public:
    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
    void* pAllocatorPad;        // 0x18
    Entry* pEntries;            // 0x20
};

template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits>
{
};

// src: PC_PDB_2019 (BSTSet<K>: 8 bytes, then the scatter table)
template <class Key>
class BSTSet
{
public:
    void* pPad00;
    BSTScatterTable<BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >, 8> > kTable;   // 0x08
};

// The functor AddLoadedIdles hands to ConditionalRemove (body out of line).  src: PC_PDB_2019 (<lambda_1cc7119b1d08ea4692e995411f8301ce>)
struct lambda_1cc7119b1d08ea4692e995411f8301ce
{
    BSTSet<unsigned __int64>& loadedButNotBound;
    BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>& arCopyTo;

    BSContainer::ForEachResult operator()(LoadingIdleAnimData& arData, bool& abShouldDelete) const
    {
        return AnimationFileManagerSingleton_lambda_1cc7119b_operator_call(arData, abShouldDelete);
    }

    BSContainer::ForEachResult AnimationFileManagerSingleton_lambda_1cc7119b_operator_call(LoadingIdleAnimData& arData, bool& abShouldDelete) const;
};

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::LoadingHandleQueue)
class LoadingHandleQueue
{
public:
    void AddLoadedIdles(BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>& arCopyTo);

    BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator> kQueue;   // 0x00
};

// src: PC_PDB_2019 0x1416aa7c0
void LoadingHandleQueue::AddLoadedIdles(BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>& arCopyTo)
{
    BSTSet<unsigned __int64> loadedButNotBound;
    lambda_1cc7119b1d08ea4692e995411f8301ce kFunctor = { loadedButNotBound, arCopyTo };
    // Hand every queued idle to the functor, dropping the ones it marks, until it says stop.
    BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::iterator it = kQueue.begin();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (it != kQueue.end() && eResult == BSContainer::kContinue)
    {
        bool bshouldDelete = false;
        eResult = kFunctor(*it, bshouldDelete);
        if (bshouldDelete)
            it = kQueue.RemoveAt(it);
        else
            ++it;
    }
}
}
}   // namespace ns_LoadingHandleQueue_AddLoadedIdles
