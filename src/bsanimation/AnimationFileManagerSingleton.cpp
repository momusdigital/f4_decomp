// Functions of bsanimation/AnimationFileManagerSingleton in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <string.h>
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/SharedObject.h"
#include "shared/BSAnimationDBData.h"
#include "shared/FixedString.h"
#include "shared/Resource.h"
#include "havok_base.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "types/BSAnimationGraphManager.h"
#include "types/LoadingIdleAnimData.h"
#include "types/hkbAnimationBindingWithTriggers.h"
#include "types/IAnimationClipLoaderSingleton.h"
#include "types/AnimationFileManagerSingleton.h"
#include "enums/BSContainer.h"

// @f4 0x1416a65b0  bsanimation/AnimationFileManagerSingleton.cpp:403
namespace ns_AnimationFileManagerSingleton_ctor {
// src: RTTI / symbols in the executable
extern "C" bool BSTArrayBase_SetAllocSize(void* self, const void* functor, uint32_t a, uint32_t b, uint32_t c);
extern uint8_t IAnimationClipLoaderSingleton_vftable[];
extern uint8_t AnimationFileManagerSingleton_vftable[];
extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern void*   BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;
extern uint8_t WaitingForEventSendAS_iSize[];
extern uint8_t WaitingForEventSendAS[];
extern uint32_t uiMaxExpectedLoadedIdlesSC;
extern uint32_t WaitingForEventSendAS_iAllocSize;

struct Functor
{
    void* vptr;
    void* data;
};
struct AnimationFileManagerSingleton
{
    void* vptr;
    char  pad[0x40];
};

AnimationFileManagerSingleton* AnimationFileManagerSingleton_ctor(AnimationFileManagerSingleton* self)
{
    self->vptr = IAnimationClipLoaderSingleton_vftable;
    char* p = (char*)self + 8;
    if (p)
        BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton = p - 8;
    else
        BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton = 0;
    self->vptr = AnimationFileManagerSingleton_vftable;
    Functor f;
    f.vptr = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    f.data = WaitingForEventSendAS;
    BSTArrayBase_SetAllocSize(WaitingForEventSendAS_iSize, &f, WaitingForEventSendAS_iAllocSize, uiMaxExpectedLoadedIdlesSC, 0x28);
    return self;
}
}   // namespace ns_AnimationFileManagerSingleton_ctor

// @f4 0x1416a6660  bsanimation/AnimationFileManagerSingleton.cpp:529
namespace ns_AnimationFileManagerSingleton_KillSDM {
// The global array block and its element count.  src: reasoned names
extern "C" uint8_t WaitingForEventSendAS[];
extern "C" uint32_t WaitingForEventSendAS_iSize;

// The other singletons cleared by the teardown.  src: reasoned names
extern "C" void* BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;
extern "C" uint64_t IAnimationClipLoaderSingleton_pInstance;

// Destroys one array element.  src: traced callee
extern "C" void LoadingIdleAnimData_dtor(void* element);

// Tears down the second singleton.  src: traced callee
extern "C" void ClearIdleArrays();

// One array element.  src: reasoned name
struct Element {
    uint8_t data[0x28];
};

// Destroys the element array, frees its block and clears the global singletons.
// src: reasoned name
void AnimationFileManagerSingleton_KillSDM()
{
    void* data = *(void**)WaitingForEventSendAS;
    if (data != NULL) {
        uint32_t count = WaitingForEventSendAS_iSize;
        if (count != 0) {
            Element* element = (Element*)data;
            uint64_t remaining = count;
            do {
                LoadingIdleAnimData_dtor(element);
                element = (Element*)((char*)element + sizeof(Element));
            } while (--remaining != 0);
        }
        ((BSTArrayHeapAllocator*)WaitingForEventSendAS)->Deallocate();
        WaitingForEventSendAS_iSize = 0;
    }

    ClearIdleArrays();

    IAnimationClipLoaderSingleton_pInstance = 0;
    if (BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton != NULL) {
        ((void (*)(void*, int32_t))(*(void***)BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton)[0])(
            BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton, 0);
        BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton = NULL;
    }
}
}   // namespace ns_AnimationFileManagerSingleton_KillSDM

// @f4 0x1416a66f0  bsanimation/AnimationFileManagerSingleton.cpp:561
namespace ns_AnimationFileManagerSingleton_RequestIdles {
class BSFixedString {
public:
  const char *data;
  BSFixedString(const BSFixedString &aRhs) throw();
};
class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
};
namespace BSResource {
struct EntryBase;
class EntryDBBaseUtil {
public:
  static bool ReleaseEntryAction(EntryBase *apEntry) throw();
};
}
struct IdleEntryQueue {
  char pad[0x18];
};
extern void BSResource_EntryQueue_Push_BSAnimationDBData(IdleEntryQueue *self, BSResource::EntryBase *apEntry) throw();
struct IdleEntryDB {
  char pad[0x22700];
  struct {
    IdleEntryQueue Buckets[32];
    volatile unsigned int uiStep;
    void Push(BSResource::EntryBase *apEntry, unsigned int auiStepDelay) throw() {
      auiStepDelay += uiStep;
      auiStepDelay &= 31;
      BSResource_EntryQueue_Push_BSAnimationDBData(&Buckets[auiStepDelay], apEntry);
    }
  } ReleaseQueueData;
};
extern IdleEntryDB *BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
struct IdleHandle {
  BSResource::EntryBase *pEntry;
  IdleHandle() throw() : pEntry(0) {}
  IdleHandle(IdleHandle &arRhs) throw() : pEntry(arRhs.Release()) {}
  BSResource::EntryBase *Release() throw() {
    BSResource::EntryBase *entry = pEntry;
    pEntry = 0;
    return entry;
  }
  ~IdleHandle() throw() {
    if (pEntry) {
      BSResource::EntryBase *entry = pEntry;
      IdleEntryDB *db = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
      if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry))
        db->ReleaseQueueData.Push(entry, 31);
    }
  }
};
extern bool LoadIdle(const BSFixedString &arAnimationFilename,
                          IdleHandle &arHandle) throw();
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(const BSTSmartPointer &o) throw() : ptr(o.ptr) {
    if (o.ptr)
      _InterlockedIncrement(&o.ptr->refCount);
  }
};
class BShkbAnimationGraph {
public:
  void *vtbl;
  volatile long refCount;
};
class BSAnimationGraphManager {
public:
  void *vtbl;
  volatile long refCount;
};
struct LoadingIdleAnimData {
  BSFixedString EventName;
  BSFixedString AnimationFilename;
  IdleHandle Handle;
  BSTSmartPointer<BShkbAnimationGraph> spAnimGraph;
  BSTSmartPointer<BSAnimationGraphManager> spManager;
  LoadingIdleAnimData(const BSFixedString &arEventName,
                      const BSFixedString &arAnimationFilename,
                      IdleHandle &arHandle,
                      const BSTSmartPointer<BShkbAnimationGraph> &aspGraph,
                      const BSTSmartPointer<BSAnimationGraphManager> &aspManager) throw()
      : EventName(arEventName), AnimationFilename(arAnimationFilename),
        Handle(arHandle), spAnimGraph(aspGraph), spManager(aspManager) {}
};
struct LoadingIdleArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase base;
};
struct IdleArrayFunctor {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};
extern unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase *self, IdleArrayFunctor *arFunctor,
                                  unsigned int auiAllocSize,
                                  unsigned int auiElemSize) throw();
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern __declspec(thread) unsigned etMemContextS;
extern BSReadWriteLock LoadedIdleLock;
extern LoadingIdleArray LoadingQueue;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) throw() : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() throw() { etMemContextS = previous; }
};
class AnimationFileManagerSingleton {
public:
  bool RequestIdles(const BSFixedString &arEventName,
                    const BSTSmartPointer<BShkbAnimationGraph> &aspAnimationGraph,
                    const BSFixedString &arAnimationFilename,
                    const BSTSmartPointer<BSAnimationGraphManager> &aspManager);
};
// src: PC_PDB_2019 0x1416a66f0
bool AnimationFileManagerSingleton::RequestIdles(
    const BSFixedString &arEventName,
    const BSTSmartPointer<BShkbAnimationGraph> &aspAnimationGraph,
    const BSFixedString &arAnimationFilename,
    const BSTSmartPointer<BSAnimationGraphManager> &aspManager) {
  bool result = false;
  IdleHandle tempHandle;
  if (LoadIdle(arAnimationFilename, tempHandle)) {
    {
    MemoryContext context(0x73);
    LoadedIdleLock.LockForWrite();
    IdleArrayFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &LoadingQueue.allocator;
    unsigned int index = BSTArrayBase_AddUninitialized(&LoadingQueue.base, &functor,
        LoadingQueue.allocator.capacity, sizeof(LoadingIdleAnimData));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff)
      new (static_cast<LoadingIdleAnimData *>(LoadingQueue.allocator.data) +
           index) LoadingIdleAnimData(arEventName, arAnimationFilename,
                                      tempHandle, aspAnimationGraph, aspManager);
    LoadedIdleLock.UnlockWrite();
    }
    result = true;
  }
  return result;
}
}   // namespace ns_AnimationFileManagerSingleton_RequestIdles

// @f4 0x1416a6890  bsanimation/AnimationFileManagerSingleton.cpp:480
namespace ns_AnimationFileManagerSingleton_CancelAllLoadingIdlesForGraphManager {
struct SmartPointer {
    void* p;
};


extern unsigned char LoadedIdleLock[];
extern unsigned char LoadingQueue[];
extern LoadingIdleAnimData* WaitingForEventSendAS;
extern uint32_t WaitingForEventSendAS_iSize;

void BSAnimationGraphManager_VisitActiveGraph_lambda_577a9ac9(void*, void**);
void LoadingHandleQueue_PopAllForManager(void*, const SmartPointer*);
void LoadingIdleAnimData_dtor(void*);
void BSReadWriteLock_LockForWrite(void*);
void BSTArrayBase_MoveItems(void*, void*, int, int, int, int);
void BSReadWriteLock_UnlockWrite(void*);

struct AnimationFileManagerSingleton {
    uint8_t pad0[0x10];
    void CancelAllLoadingIdlesForGraphManager(const SmartPointer& aspManagerC);
};

void AnimationFileManagerSingleton::CancelAllLoadingIdlesForGraphManager(const SmartPointer& aspManagerC)
{
    if (aspManagerC.p != 0)
    {
        void* pData;
        BSAnimationGraphManager_VisitActiveGraph_lambda_577a9ac9(aspManagerC.p, &pData);
    }

    BSReadWriteLock_LockForWrite(LoadedIdleLock);
    LoadingHandleQueue_PopAllForManager(LoadingQueue, &aspManagerC);

    uint32_t count = WaitingForEventSendAS_iSize;
    uint32_t found = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0)
    {
        void** field = (void**)((uint8_t*)WaitingForEventSendAS + 0x20);
        do
        {
            if (found != 0xFFFFFFFF)
                break;
            if (*field == aspManagerC.p)
                found = i;
            ++i;
            field = (void**)((uint8_t*)field + 0x28);
        } while (i < count);
    }

    if (found != 0xFFFFFFFF)
    {
        uint32_t remaining = count - found;
        uint32_t removeCount = 1;
        LoadingIdleAnimData* item = WaitingForEventSendAS + found;
        --remaining;
        if (remaining < removeCount)
            removeCount = remaining;
        else
            removeCount = removeCount;
        LoadingIdleAnimData_dtor(item);
        BSTArrayBase_MoveItems(&WaitingForEventSendAS_iSize, WaitingForEventSendAS, (int)found,
                      (int)(WaitingForEventSendAS_iSize - removeCount), (int)removeCount, 0x28);
        --WaitingForEventSendAS_iSize;
    }

    BSReadWriteLock_UnlockWrite(LoadedIdleLock);
}
}   // namespace ns_AnimationFileManagerSingleton_CancelAllLoadingIdlesForGraphManager

// @f4 0x1416a6980  bsanimation/AnimationFileManagerSingleton.cpp:494
namespace ns_AnimationFileManagerSingleton_ClearAllLoadedIdlesForGraphManager {
uint64_t BSAnimationGraphManager_ForEachAnimationGraph_lambda_1638893e(uint64_t, uint64_t);

uint32_t AnimationFileManagerSingleton_ClearAllLoadedIdlesForGraphManager(uint64_t self, uint64_t arManagerC)
{
    uint8_t breturnVal;
    uint64_t outputValue2;
    outputValue2 = reinterpret_cast<uintptr_t>(&breturnVal);
    breturnVal = 0;
    BSAnimationGraphManager_ForEachAnimationGraph_lambda_1638893e(arManagerC, reinterpret_cast<uintptr_t>(&outputValue2));
    const uint8_t value4 = breturnVal;
    return static_cast<uint32_t>(value4);
}
}   // namespace ns_AnimationFileManagerSingleton_ClearAllLoadedIdlesForGraphManager

// @f4 0x1416a69c0  bsanimation/AnimationFileManagerSingleton.cpp:514
namespace ns_AnimationFileManagerSingleton_ClearAllUnclaimedLoadedIdlesForGraphManager {
extern __declspec(thread) uint32_t etMemContextS;

// The scoped memory context: allocations made in its scope are counted under this id.
struct AutoMemContext
{
    explicit AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer
{
public:
    T* pPtr;
};
class BSAnimationGraphManager;
typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> BSAnimationGraphManagerPtr;

// An idle animation that was loaded for one graph.
struct LoadedIdleAnimData
{
    ~LoadedIdleAnimData();

    const char* name;
    void* animationEntry;
    hkbAnimationBindingWithTriggers* animationBinding;
    uint64_t idleId;   // 0xffffffff: none
    const BSAnimationGraphManager* graph;
};

extern BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator> LoadedHandleAndBindingA;   // the loaded idles
extern BSReadWriteLock LoadedIdleLock;                                       // guards them

// Removes the loaded idles of the given graph that have no id.
struct lambda_577a9ac94a1d5a35b485a81cc94a044f
{
    void operator()(const BSAnimationGraphManagerPtr& graph) const
    {
        LoadedIdleLock.LockForWrite();
        uint32_t index = 0;
        while (index < LoadedHandleAndBindingA.size)
        {
            LoadedIdleAnimData* items = static_cast<LoadedIdleAnimData*>(LoadedHandleAndBindingA.data);
            if (items[index].graph == graph.pPtr && items[index].idleId == 0xffffffffu)
            {
                items[index].~LoadedIdleAnimData();
                LoadedHandleAndBindingA.MoveItems(items, index, index + 1, LoadedHandleAndBindingA.size - index - 1, sizeof(LoadedIdleAnimData));
                --LoadedHandleAndBindingA.size;
            }
            else
            {
                ++index;
            }
        }
        LoadedIdleLock.UnlockWrite();
    }
};

class BShkbAnimationGraph;
class BSAnimationGraphManager
{
public:
    const BSAnimationGraphManagerPtr* Graphs() const
    {
        return (graphCapacity & 0x80000000) ? reinterpret_cast<const BSAnimationGraphManagerPtr*>(&graphs) : graphs;
    }

    void* vtable;
    void* unk08;
    void* spBoundChannelA_pBuffer;
    void* unk18;
    void* unk20;
    void* spBumpedChannelA_pBuffer;
    void* unk30;
    void* unk38;
    uint32_t graphCapacity;   // the top bit: the only graph is stored in place of the pointer
    uint32_t pad44;
    BSAnimationGraphManagerPtr* graphs;
    uint32_t graphCount;
    uint32_t pad54;
    void* spSubManagersA_pBuffer;
    void* unk60;
    void* unk68;
    void* EventQueueA_pBuffer;
    void* unk78;
    void* unk80;
    void* VariableCache_VariableCacheA_pBuffer;
    void* unk90;
    void* unk98;
    void* VariableCache_VariableQuickLookupA_pBuffer;
    void* unkA8;
    void* unkB0;
    void* VariableCache_rLock;
    BShkbAnimationGraph* VariableCache_spGraphToCacheFor_pPtr;
    BSSpinLock updateLock;
    void* unkD0;
    uint32_t activeGraph;
};

// BSAnimationGraphManager::VisitActiveGraph for the visitor above, a template instance the game keeps as its own function.
void BSAnimationGraphManager_VisitActiveGraph_lambda_577a9ac9(const BSAnimationGraphManager* manager, const lambda_577a9ac94a1d5a35b485a81cc94a044f& visitor)
{
    AutoMemContext context(0x73);
    BSAutoLock<BSSpinLock> lock(const_cast<BSSpinLock&>(manager->updateLock));
    if (manager->activeGraph < manager->graphCount)
        visitor(manager->Graphs()[manager->activeGraph]);
}

// src: reasoned name (it removes the loaded idles without an id from the active graph)
void RemoveLoadedIdlesWithoutId(void*, const BSAnimationGraphManager* arManagerC)
{
    BSAnimationGraphManager_VisitActiveGraph_lambda_577a9ac9(arManagerC, lambda_577a9ac94a1d5a35b485a81cc94a044f());
}
}   // namespace ns_AnimationFileManagerSingleton_ClearAllUnclaimedLoadedIdlesForGraphManager

// @f4 0x1416a69e0  bsanimation/AnimationFileManagerSingleton.cpp:580
namespace ns_AnimationFileManagerSingleton_CancelIdle {

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct Entry {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x10];
    uint64_t unk20;
};

extern "C" BSReadWriteLock LoadedIdleLock;
extern "C" Entry* LoadingQueue;
extern "C" uint32_t LoadingQueue_LoadingHandleAndBindingQueue_iSize;
extern "C" void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove(Entry** arr, uint32_t idx, uint32_t count);

struct Target {
    bool Fn(const uint64_t* a, const uint64_t* b);
};

bool Target::Fn(const uint64_t* arAnimationFilename, const uint64_t* aspManager) {
    BSReadWriteLock_LockForWrite(&LoadedIdleLock);
    bool found = false;
    uint32_t i = 0;
    do {
        if (i >= LoadingQueue_LoadingHandleAndBindingQueue_iSize) {
            break;
        }
        Entry* e = &LoadingQueue[i];
        if (e->unk20 == *aspManager && e->unk08 == *arAnimationFilename) {
            BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove(&LoadingQueue, i, 1);
            found = true;
        }
        ++i;
    } while (!found);
    LoadedIdleLock.UnlockWrite();
    return found;
}
}   // namespace ns_AnimationFileManagerSingleton_CancelIdle

// @f4 0x1416a6a90  bsanimation/AnimationFileManagerSingleton.cpp:597
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_AnimationFileManagerSingleton_IsLoading {
#define BSTARRAYHEAP_SPECIAL_MEMBERS


// src: PC_PDB_2019 (layout)
template <class T, template <class> class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* apLock);                                              // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apLock);                                              // BSReadWriteLock::UnlockRead

// One queued or loading animation file (40 bytes); only what this function needs.
struct AnimationFileRequest {
    void* pUnknown00;                     // 0x00
    BSFixedString kFilename;              // 0x08
    void* pUnknown10;                     // 0x10
    void* pUnknown18;                     // 0x18
    BSAnimationGraphManager* pManager;    // 0x20
};

extern BSReadWriteLock LoadedIdleLock;                                                    // the queues' lock
extern BSTArray<AnimationFileRequest, BSTArrayHeapAllocator> LoadingQueue;               // the requests being loaded
extern BSTArray<AnimationFileRequest, BSTArrayHeapAllocator> WaitingForEventSendAS;               // the current request of each manager


// src: PC_PDB_2019 (class key and bases); only what this function needs
class AnimationFileManagerSingleton : public IAnimationClipLoaderSingleton {
public:
    bool IsLoading(const BSFixedString& arAnimationFilename,
                   const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspManager) const;
};

// Whether the manager's current request is for the file.
inline bool IsCurrentRequest(const BSFixedString& arFilename, BSAnimationGraphManager* apManager)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    for (unsigned int i = 0; i < WaitingForEventSendAS.size && uiIndex == 0xFFFFFFFF; ++i) {
        if (static_cast<AnimationFileRequest*>(WaitingForEventSendAS.QBuffer())[i].pManager == apManager)
            uiIndex = i;
    }
    return uiIndex != 0xFFFFFFFF && static_cast<AnimationFileRequest*>(WaitingForEventSendAS.QBuffer())[uiIndex].kFilename.pData == arFilename.pData;
}

// Whether a request for the file and manager is being loaded.
inline bool IsRequestLoading(const BSFixedString& arFilename, BSAnimationGraphManager* apManager)
{
    bool bFound = false;
    for (unsigned int i = 0; !bFound && i < LoadingQueue.size; ++i) {
        const AnimationFileRequest& rRequest = static_cast<AnimationFileRequest*>(LoadingQueue.QBuffer())[i];
        bFound = rRequest.pManager == apManager && rRequest.kFilename.pData == arFilename.pData;
    }
    return bFound;
}

// src: PC_PDB_2019 0x1416a6a90
bool AnimationFileManagerSingleton::IsLoading(const BSFixedString& arAnimationFilename,
                                              const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspManager) const
{
    BSReadWriteLock_LockForRead(&LoadedIdleLock);
    bool bLoading = IsCurrentRequest(arAnimationFilename, aspManager.pPtr) || IsRequestLoading(arAnimationFilename, aspManager.pPtr);
    BSReadWriteLock_UnlockRead(&LoadedIdleLock);
    return bLoading;
}
}   // namespace ns_AnimationFileManagerSingleton_IsLoading
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1416a6f90  bsanimation/AnimationFileManagerSingleton.cpp:470
namespace ns_AnimationFileManagerSingleton_GetBindingForClipGeneratorImpl {
struct Arg1;
struct Arg2;
struct Type2_10;

struct Arg1
{
	char pad00[0x10];
	Type2_10* p10;
};

struct Arg2
{
	char pad00[0x90];
	unsigned __int64 u90;
};

struct Type2_10
{
	char pad00[0x30];
	unsigned __int64 u30;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;
unsigned __int64 BShkbAnimationGraphHelpers_GetGraphFromContext(Arg1*);
unsigned int BSBehaviorGraphSwapSingleton_GetClipGeneratorBinding(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int AnimationFileManagerSingleton_GetBindingForClipGeneratorImpl(void*, Arg1* arContext, Arg2* arClipGen)
{
	unsigned __int64 graphFromContext = BShkbAnimationGraphHelpers_GetGraphFromContext(arContext);
	unsigned __int64 v0 = graphFromContext;
	if (v0)
	{
	Type2_10* p102 = arContext->p10;
	if (p102)
	{
	return BSBehaviorGraphSwapSingleton_GetClipGeneratorBinding(BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton, v0, arContext->p10->u30, arClipGen->u90 & 0xfffffffffffffffe);

	}
	}
	return 0;
}
}   // namespace ns_AnimationFileManagerSingleton_GetBindingForClipGeneratorImpl

// @f4 0x1416a7400  bsanimation/AnimationFileManagerSingleton.cpp:675
namespace ns_AnimationFileManagerSingleton_DeactivateDynamicClipImpl {
// AnimationFileManagerSingleton_DeactivateDynamicClipImpl - AnimationFileManagerSingleton::DeactivateDynamicClipImpl  // src: PDB 1.10.155

class hkbNode {};

class hkbBehaviorGraph {
public:
    hkbNode* getNodeTemplate(const hkbNode* node) const;
};

class hkbGenerator {
public:
    unsigned char unknownFields[0x80];
    hkbBehaviorGraph* behaviorGraph;
};

class hkbContext {
public:
    hkbGenerator* generator;
    hkbBehaviorGraph* behaviorGraph;
};

class BShkbAnimationGraph {};

namespace BShkbAnimationGraphHelpers {
    BShkbAnimationGraph* GetGraphFromContext(const hkbContext& context);
}

void MarkLoadedIdleForRemoval(BShkbAnimationGraph* graph, hkbNode* node);

extern "C" int LoadedHandleAndBindingA_iSize;

void AnimationFileManagerSingleton_DeactivateDynamicClipImpl(AnimationFileManagerSingleton* self, const hkbContext& arContext, const hkbNode* arClipGen)
{
    if (!LoadedHandleAndBindingA_iSize)
        return;

    BShkbAnimationGraph* graph = BShkbAnimationGraphHelpers::GetGraphFromContext(arContext);

    hkbBehaviorGraph* behaviorGraph;
    if (arContext.behaviorGraph)
        behaviorGraph = arContext.behaviorGraph;
    else
        behaviorGraph = arContext.generator->behaviorGraph;

    hkbNode* templateNode = behaviorGraph->getNodeTemplate(arClipGen);
    MarkLoadedIdleForRemoval(graph, templateNode);
}
}   // namespace ns_AnimationFileManagerSingleton_DeactivateDynamicClipImpl

// @f4 0x1416a7470  bsanimation/AnimationFileManagerSingleton.cpp:667
namespace ns_AnimationFileManagerSingleton_CheckLoadingClipImpl {
// src: reasoned layout: the 1-byte result the slot returns (a class, so it comes back through the caller's buffer)
struct AnimationFileReady {
    bool ready;

    AnimationFileReady(bool value) : ready(value) {}
};

// src: reasoned layout from this function: a loaded-file record, its load state in bits 28-30 of +0xC
struct AnimationFileRecord {
    uint8_t unk00[0xC];
    uint32_t flags;  // 0C load state in bits 28-30
};

// src: reasoned layout: one 0x28-byte slot of the animation-file table, its record at +8
struct AnimationFileSlot {
    void* unk00;
    AnimationFileRecord* record;  // 08
    void* unk10;
    void* unk18;
    void* unk20;
};

extern AnimationFileSlot* LoadedHandleAndBindingA;  // the animation-file table

// src: reasoned layout from this function: the requesting object, a tagged pointer at +0x90 (low bit is a flag)
struct hkbClipGenerator {
    uint8_t unk00[0x90];
    uintptr_t taggedOwner;  // 90
};

void* BShkbAnimationGraphHelpers_GetGraphFromContext(void* name);                          // the lookup key for a file name
unsigned int GetIndexForLoadedAnimGraph(void* key, uintptr_t owner);  // the file's table index, or ~0 when it has none

// src: RTTI (.?AVAnimationFileManagerSingleton@@); only this slot is used here
class AnimationFileManagerSingleton {
public:
    AnimationFileReady AnimationFileManagerSingleton_CheckLoadingClipImpl(void* name, hkbClipGenerator* requester);
};

// src: RTTI (slot 4 of AnimationFileManagerSingleton's vtable); the function's name is not known. Reports a file as
// ready when it has no table slot, or when its record's load state is 3 or 4.
AnimationFileReady AnimationFileManagerSingleton::AnimationFileManagerSingleton_CheckLoadingClipImpl(void* arContext, hkbClipGenerator* arClipGen)
{
    uintptr_t owner = arClipGen->taggedOwner & ~(uintptr_t)1;
    unsigned int index = GetIndexForLoadedAnimGraph(BShkbAnimationGraphHelpers_GetGraphFromContext(arContext), owner);
    bool ready = true;
    if (index != 0xFFFFFFFF) {
        AnimationFileRecord* record = LoadedHandleAndBindingA[index].record;
        uint32_t state;
        ready = record && ((state = record->flags & 0x70000000) == 0x30000000 || state == 0x40000000);
    }
    return AnimationFileReady(ready);
}
}   // namespace ns_AnimationFileManagerSingleton_CheckLoadingClipImpl

// @f4 0x1416a7500  bsanimation/AnimationFileManagerSingleton.cpp:541
namespace ns_RequestIdleFunctor_ctor {
void BSFixedString_ctor_2(void* dest, const void* source); // copies a name string

// src: modding community (NiRefObject: reference count at 0x08)
struct LocalNiRefObject
{
    void*         vtable;
    volatile long refCount; // 0x08
};

// src: reasoned
struct Entry
{
    Entry(const void* a, const void* b, LocalNiRefObject* const* object);

    uint8_t                nameA[8]; // 0x00
    uint8_t                nameB[8]; // 0x08
    LocalNiRefObject* object;   // 0x10
    bool                   done;     // 0x18
};

// Constructor.
Entry::Entry(const void* arEventName, const void* arAnimFilePath, LocalNiRefObject* const* aspManager)
{
    BSFixedString_ctor_2(nameA, arEventName);
    BSFixedString_ctor_2(nameB, arAnimFilePath);
    object = *aspManager;
    if (*aspManager)
        _InterlockedIncrement(&(*aspManager)->refCount);
    done = false;
}
}   // namespace ns_RequestIdleFunctor_ctor

// @f4 0x1416a7560  bsanimation/AnimationFileManagerSingleton.cpp:548
namespace ns_RequestIdleFunctor_operator_call {
uint64_t BSFixedString_QLength(uint64_t);
uint64_t AnimationFileManagerSingleton_RequestIdles(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;

uint32_t RequestIdleFunctor_operator_call(uint64_t arg1, uint64_t aspGraph)
{
    const uint64_t callResult1 = BSFixedString_QLength((arg1 + 8));
    if (static_cast<uint32_t>(callResult1) == 0) {
        return BSContainer::Stop;
    }
    const uint64_t callResult2 = BSFixedString_QLength(arg1);
    if (static_cast<uint32_t>(callResult2) == 0) {
        return BSContainer::Stop;
    }
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;
    const uint64_t callResult3 = AnimationFileManagerSingleton_RequestIdles(value3, arg1, aspGraph, arg1 + 0x8, arg1 + 0x10);
    *reinterpret_cast<uint8_t*>(arg1 + 0x18) = static_cast<uint8_t>(callResult3);
    return BSContainer::Stop;
}
}   // namespace ns_RequestIdleFunctor_operator_call

// @f4 0x1416a75d0  bsanimation/AnimationFileManagerSingleton.cpp:74
namespace ns_MarkLoadedIdleForRemoval {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Entry
{
    char pad00[0x18];
    uint64_t key;       // 0x18
    void* owner;        // 0x20
};

struct ReadWriteLock;

extern Entry* LoadedHandleAndBindingA;      // entries
extern uint32_t LoadedHandleAndBindingA_iSize;              // entry count
extern ReadWriteLock LoadedIdleLock;

void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();     // lock for write
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock) throw();     // unlock write

bool MarkLoadedIdleForRemoval(void* auiAnimationGraph, uint64_t auiTemplate)
{
    ScopedMemoryContext context(0x73);
    BSReadWriteLock_LockForRead(&LoadedIdleLock);
    bool found = false;
    for (uint32_t i = 0; !found && i < LoadedHandleAndBindingA_iSize; ++i)
    {
        Entry& entry = LoadedHandleAndBindingA[i];
        if (entry.owner == auiAnimationGraph && entry.key == auiTemplate)
        {
            entry.key = 0xffffffff;
            found = true;
        }
    }
    BSReadWriteLock_UnlockRead(&LoadedIdleLock);
    return found;
}
}   // namespace ns_MarkLoadedIdleForRemoval

// @f4 0x1416a7770  bsanimation/AnimationFileManagerSingleton.cpp:191
namespace ns_AnimationFileManagerSingleton_lambda_1cc7119b_operator_call {
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Key, class Value, class Policy>
struct BSTScatterTableEntry {
    Key key;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t uiPad00;
    Entry* pEntries;
};

template <class Key, class Value, class Policy, class Hash, class Allocator, unsigned int N>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef BSTScatterTableEntry<Key, Value, Policy> entry_type;
    typedef Hash hash_policy;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type Entry;

    bool Contains(const key_type& key) const
    {
        uint32_t hash = typename Traits::hash_policy()(key);
        Entry* entry = allocator.pEntries ? &allocator.pEntries[hash & (uiSize - 1)] : 0;
        if (!entry || !entry->next) {
            return false;
        }
        do {
            if (entry->key == key) {
                return true;
            }
            entry = entry->next;
            if (!entry) {
                return false;
            }
        } while (entry != pTerminator);
        return false;
    }

    __forceinline void Insert(const key_type& key)
    {
        uint32_t hash = typename Traits::hash_policy()(key);
        while (!allocator.pEntries || !SetAt(allocator.pEntries, hash, key)) {
            Rehash();
        }
    }

private:
    static void Construct(Entry* entry, const key_type& key, Entry* next)
    {
        entry->key = key;
        entry->next = next;
    }

    __forceinline bool SetAt(Entry* table, uint32_t hash, const key_type& key)
    {
        const uint32_t mask = uiSize - 1;
        Entry* entry = &table[hash & mask];
        if (!entry->next) {
            Construct(entry, key, pTerminator);
            --uiFree;
            return true;
        }
        Entry* current = entry;
        do {
            if (current->key == key) {
                return true;
            }
            current = current->next;
        } while (current != pTerminator);
        const uint32_t freeCount = uiFree;
        if (!freeCount) {
            return false;
        }
        Entry* freeEntry = 0;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            Entry* candidate = &table[uiLastFree];
            if (!candidate->next) {
                freeEntry = candidate;
            }
        } while (!freeEntry);
        uiFree = freeCount - 1;
        Entry* home = &table[typename Traits::hash_policy()(entry->key) & (uiSize - 1)];
        if (entry == home) {
            Construct(freeEntry, key, entry->next);
            entry->next = freeEntry;
        } else {
            Entry* previous = home;
            while (previous->next != entry) {
                previous = previous->next;
            }
            memcpy_s(freeEntry, sizeof(Entry), entry, sizeof(Entry));
            previous->next = freeEntry;
            entry->next = pTerminator;
            entry->key = key;
        }
        return true;
    }

    void Rehash();

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    typename Traits::allocator_type allocator;
};

typedef BSTScatterTableTraits<uint64_t, uint64_t, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<uint64_t>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint64_t, uint64_t, BSTSetKeyValuePolicy> >, 8>
    GraphSetTraits;

struct GraphSet {
    uint64_t uiPad00;
    BSTScatterTableBase<GraphSetTraits> kTable;
};

struct ResourceEntry {
    char pad00[0xc];
    uint32_t uiCtrl;

    uint32_t GetState() const { return uiCtrl & 0x70000000; }
    bool IsDone() const
    {
        switch (GetState()) {
        case 0x30000000:
        case 0x40000000:
            return true;
        default:
            return false;
        }
    }
};

struct LoadingIdleAnimData {
    const char* kIdle;
    const char* kGraphProject;
    ResourceEntry* pHandle;
    uint64_t pGraph;
    BSAnimationGraphManager* pManager;
};

uint32_t InsertHeapArrayValueOfSize28(unsigned char* array, const void* value);

// src: PC_PDB_2019 0x1416a7770

struct GraphBox { volatile uint64_t value; };

static bool IsEntryStateDone(uint32_t uiCtrl)
{
    switch (uiCtrl & 0x70000000) {
    case 0x30000000:
    case 0x40000000:
        return true;
    default:
        return false;
    }
}

struct LoadedIdleCollector {
    BSContainer::ForEachResult AnimationFileManagerSingleton_lambda_1cc7119b_operator_call(const LoadingIdleAnimData& it, bool& arRemove);

    __forceinline bool QDoneAndMissing(uint32_t uiCtrl, uint64_t uiGraph) const
    {
        return IsEntryStateDone(uiCtrl) && !pGraphs->kTable.Contains(uiGraph);
    }

    GraphSet* pGraphs;
    unsigned char* pIdles;
};

BSContainer::ForEachResult LoadedIdleCollector::AnimationFileManagerSingleton_lambda_1cc7119b_operator_call(const LoadingIdleAnimData& it, bool& arRemove)
{
    const ResourceEntry* pHandle = it.pHandle;
    uint64_t uianimGraph = it.pGraph;
    GraphBox kBox;
    kBox.value = uianimGraph;
    uint32_t uiState;
    arRemove = pHandle
        && (uiState = pHandle->uiCtrl, uianimGraph = kBox.value, QDoneAndMissing(uiState, uianimGraph));
    if (arRemove) {
        pGraphs->kTable.Insert(uianimGraph);
        InsertHeapArrayValueOfSize28(pIdles, &it);
        arRemove = true;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_AnimationFileManagerSingleton_lambda_1cc7119b_operator_call

// @f4 0x1416a7c40  bsanimation/AnimationFileManagerSingleton.cpp:254
struct LinkEntry {
    uint64_t unk00;
    uint64_t owner;
    uint64_t link;
    void* data;
    uint64_t unk20;
};

void AddLoadedIdle(uint64_t* owner, uint64_t* link, void* data);

// A forward iterator over an array.
template <class T>
class ArrayIterator {
public:
    explicit ArrayIterator(T* position) : position(position) {}
    bool operator!=(const ArrayIterator& other) const { return position != other.position; }
    ArrayIterator& operator++() { ++position; return *this; }
    T& operator*() const { return *position; }
    T* operator->() const { return position; }

    T* position;
};

struct LinkEntryArray {
    LinkEntry* entries;
    uint64_t unk08;
    uint32_t size;

    ArrayIterator<LinkEntry> begin() { return ArrayIterator<LinkEntry>(!size ? 0 : entries); }
    ArrayIterator<LinkEntry> end() { return ArrayIterator<LinkEntry>(!size ? 0 : entries + size); }
};

// Refreshes every entry's link.
void PrepareToSendEvents(LinkEntryArray* array) {
    for (ArrayIterator<LinkEntry> it = array->begin(), end = array->end(); it != end; ++it) {
        AddLoadedIdle(&it->owner, &it->link, it->data);
    }
}

// @f4 0x1416a7ca0  bsanimation/AnimationFileManagerSingleton.cpp:269
namespace ns_SendEventForLoadedIdles {
uint64_t BSAnimationGraphManager_VisitActiveGraph_lambda_24438e4e(uint64_t, uint64_t);

uint32_t SendEventForLoadedIdles(uint64_t arSendEventA)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint8_t bsent;
    localState1.value1 = arSendEventA;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arSendEventA + 0x20);
    bsent = 0;
    localState1.value2 = reinterpret_cast<uintptr_t>(&bsent);
    BSAnimationGraphManager_VisitActiveGraph_lambda_24438e4e(value2, reinterpret_cast<uintptr_t>(&localState1));
    const uint8_t value6 = bsent;
    return static_cast<uint32_t>(value6);
}
}   // namespace ns_SendEventForLoadedIdles

// @f4 0x1416a7d00  bsanimation/AnimationFileManagerSingleton.cpp:274
uint64_t BShkbAnimationGraph_ReceiveRequestImpl(uint64_t, uint64_t, uint32_t);

uint64_t AnimationFileManagerSingleton_lambda_24438e4e_operator_call(uint64_t self, uint64_t aspGraph)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(aspGraph);
    if (value3 != value2) {
        return value1;
    }
    const uint64_t callResult1 = BShkbAnimationGraph_ReceiveRequestImpl(value2, value1, 0);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint8_t*>(value5) = static_cast<uint8_t>(callResult1);
    return callResult1;
}

// @f4 0x1416a7df0  bsanimation/AnimationFileManagerSingleton.cpp:316
namespace ns_AttachBindingAndTemplate {
// src: PC_PDB_2019 (class names)
class hkbNode;


// An idle animation loaded for the behaviour graphs: its handle, binding and template node.  Reasoned layout.
struct LoadedIdleAnimData {
    void* pHandle;
    unsigned int uiRefCount;
    hkRefPtr<hkbAnimationBindingWithTriggers> spBindingWithTriggers;   // +0x10
    const hkbNode* pTemplate;                                          // +0x18
    unsigned int uiFlags;                                              // +0x20
};

// BSTArray<LoadedIdleAnimData> LoadedHandleAndBindingA
struct LoadedIdleAnimDataArray {
    LoadedIdleAnimData& operator[](unsigned int auiIndex) { return static_cast<LoadedIdleAnimData*>(allocator.data)[auiIndex]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern LoadedIdleAnimDataArray LoadedHandleAndBindingA;
extern BSReadWriteLock LoadedIdleLock;

// src: PC_PDB_2019 0x1416a7df0
bool AttachBindingAndTemplate(unsigned int auiIndex, const hkRefPtr<hkbAnimationBindingWithTriggers>& arspBindingWithTriggers,
                              const hkbNode& arTemplate)
{
    bool bAttached = false;
    LoadedIdleLock.LockForRead();
    if (auiIndex < LoadedHandleAndBindingA.base.size) {
        LoadedHandleAndBindingA[auiIndex].spBindingWithTriggers = arspBindingWithTriggers;
        LoadedHandleAndBindingA[auiIndex].pTemplate = &arTemplate;
        bAttached = true;
    }
    LoadedIdleLock.UnlockRead();
    return bAttached;
}
}   // namespace ns_AttachBindingAndTemplate

// @f4 0x1416a8190  bsanimation/AnimationFileManagerSingleton.cpp:358
namespace ns_ClearIdleArrays {
struct RWLock_8190 { void LockForWrite(); void UnlockWrite(); uint8_t pad0[0x10]; };
struct LoadingIdleAnimData_8190 { uint8_t pad0[0x28]; };
struct LoadedIdleAnimData_8190 { uint8_t pad0[0x28]; };
struct hkReferencedObject {
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    volatile long m_refs;
};
struct EntryQueue_8190 { uint8_t pad0[0x18]; };
struct EntryDB_8190 {
    uint8_t pad0[0x22700];
    EntryQueue_8190 m_queues[32];
    volatile uint32_t m_index;
};

extern "C" RWLock_8190 LoadedIdleLock;
extern "C" void* LoadingQueue;
extern "C" uint32_t LoadingQueue_LoadingHandleAndBindingQueue_iSize;
extern "C" void* LoadedHandleAndBindingA;
extern "C" uint32_t LoadedHandleAndBindingA_iSize;
extern "C" EntryDB_8190* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);
void BSTArrayBase_MoveItems(void*, void*, uint32_t, uint32_t, uint32_t, uint32_t);
void BSTArrayHeapAllocator_Deallocate(void*);
void LoadingIdleAnimData_dtor(void*);
void LoadedIdleAnimData_dtor(void*);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*);
void BSResource_EntryQueue_Push_BSAnimationDBData(void*, void*);

// src: PC_PDB_2019 0x1416a8190
void ClearIdleArrays()
{
    BSReadWriteLock_LockForWrite(&LoadedIdleLock);
    void* loading = LoadingQueue;
    uint32_t zero = 0;
    if (loading) {
        uint32_t count = LoadingQueue_LoadingHandleAndBindingQueue_iSize;
        if (count) {
            void* cur = loading;
            uint64_t n = count;
            do {
                LoadingIdleAnimData_dtor(cur);
                cur = (uint8_t*)cur + 0x28;
                --n;
            } while (n);
        }
        BSTArrayHeapAllocator_Deallocate(&LoadingQueue);
        LoadingQueue_LoadingHandleAndBindingQueue_iSize = zero;
    }
    while (LoadedHandleAndBindingA_iSize > zero) {
        void* arr = LoadedHandleAndBindingA;
        void* entry = *(void**)((uint8_t*)arr + 8);
        if (entry) {
            *(void**)((uint8_t*)arr + 8) = (void*)zero;
            EntryDB_8190* db = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
                uint32_t slot = db->m_index + 0x1f;
                slot &= 0x1f;
                BSResource_EntryQueue_Push_BSAnimationDBData(&db->m_queues[slot], entry);
            }
        }
        void* arr2 = LoadedHandleAndBindingA;
        hkReferencedObject* obj = *(hkReferencedObject**)((uint8_t*)arr2 + 0x10);
        if (obj && *(uint16_t*)((uint8_t*)obj + 0xa)) {
            long oldValue;
            long newValue;
            do {
                oldValue = obj->m_refs;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&obj->m_refs, newValue, oldValue) != oldValue);
            if (!(newValue & 0xffff))
                obj->deleteThisReferencedObject();
        }
        *(void**)((uint8_t*)arr2 + 0x10) = (void*)zero;
        uint32_t count = LoadedHandleAndBindingA_iSize;
        uint32_t moveCount = count;
        --moveCount;
        uint32_t n = 1;
        if (moveCount < n)
            n = moveCount;
        LoadedIdleAnimData_dtor(LoadedHandleAndBindingA);
        BSTArrayBase_MoveItems(&LoadedHandleAndBindingA_iSize, LoadedHandleAndBindingA, zero, LoadedHandleAndBindingA_iSize - n, n, 0x28);
        --LoadedHandleAndBindingA_iSize;
    }
    BSReadWriteLock_UnlockWrite(&LoadedIdleLock);
}
}   // namespace ns_ClearIdleArrays

// @f4 0x1416a8310  bsanimation/AnimationFileManagerSingleton.cpp:376
namespace ns_LoadIdle {
// src: PC_PDB_2019 0x1416a8310


template <class T, int N, class Policy>
class BSStringT {
public:
    T fixedBuffer[N];   // 0x0
    T* pData;           // 0x108
    uint32_t uiSize;    // 0x110

    explicit BSStringT(const T* apString) : pData(0), uiSize(0) { Set(apString, 0); }
    bool Set(const T* apString, uint64_t aSize);

    uint32_t Length() const {
        uint16_t size = (uint16_t)uiSize;
        if (size == 0xFFFF) {
            return (uint32_t)strlen(pData);
        }
        return size;
    }
    const T* c_str() const { return pData ? pData : ""; }
    void SetAt(uint64_t index, T c) {
        if (pData && index < Length())
            pData[index] = c;
    }
    void SetLast(T c) { SetAt(Length() - 1ULL, c); }
};

namespace BSResource { struct RequestHandle; }

struct ArgsType {
    void* pLoadedToken;
    BSFixedString dataName;
};

const char* BSFixedString_QString(const BSFixedString* s);
unsigned int BSFixedString_QLength(const BSFixedString* s);
const BSFixedString& BShkbHkxDBUtils_QhkxDBDataName();
void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString& src);
void BSFixedString_dtor(BSFixedString* s);
int BShkbHkxDB_Request(const char* path, BSResource::RequestHandle& handle, bool a, unsigned int b, const ArgsType& args);

bool LoadIdle(const BSFixedString& arAnimationFilename, BSResource::RequestHandle& arHandle)
{
    int result = 1;
    if (BSFixedString_QLength(&arAnimationFilename) != 0) {
        BSStringT<char, 260, FixedLengthMemoryManagementPol> animationFilename(BSFixedString_QString(&arAnimationFilename));
        animationFilename.SetLast('t');
        {
            ArgsType args;
            args.pLoadedToken = 0;
            BSFixedString_ctor_2(&args.dataName, BShkbHkxDBUtils_QhkxDBDataName());
            result = BShkbHkxDB_Request(animationFilename.c_str(), arHandle, false, 1, args);
            BSFixedString_dtor(&args.dataName);
        }
        if (result == 1) {
            animationFilename.SetLast('x');
            ArgsType args;
            args.pLoadedToken = 0;
            BSFixedString_ctor_2(&args.dataName, BShkbHkxDBUtils_QhkxDBDataName());
            result = BShkbHkxDB_Request(animationFilename.c_str(), arHandle, false, 1, args);
            BSFixedString_dtor(&args.dataName);
        }
    }
    return result != 1;
}
}   // namespace ns_LoadIdle

// @f4 0x1416a85b0  bsanimation/AnimationFileManagerSingleton.cpp:497
namespace ns_AnimationFileManagerSingleton_lambda_1638893e_operator_call {
extern "C" void BSReadWriteLock_LockForWrite(void* self);
extern "C" void BSReadWriteLock_UnlockWrite(void* self);
extern "C" void BSTArray_ConditionalRemove_lambda_2e4fee3c(void* self, void* a, bool flag);
extern "C" char LoadedIdleLock;
extern "C" char LoadedHandleAndBindingA;

extern "C" uint32_t AnimationFileManagerSingleton_lambda_1638893e_operator_call(void* self, void* aspAnimationGraphC)
{
    BSReadWriteLock_LockForWrite(&LoadedIdleLock);
    void* v = *reinterpret_cast<void**>(self);
    struct {
        void* a;
        void* b;
    } pair;
    pair.a = aspAnimationGraphC;
    pair.b = v;
    BSTArray_ConditionalRemove_lambda_2e4fee3c(&LoadedHandleAndBindingA, &pair, true);
    BSReadWriteLock_UnlockWrite(&LoadedIdleLock);
    return BSContainer::Continue;
}
}   // namespace ns_AnimationFileManagerSingleton_lambda_1638893e_operator_call

// @f4 0x1416a8870  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AnimationFileManagerSingleton_lambda_87262e31_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool AnimationFileManagerSingleton_lambda_87262e31_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_AnimationFileManagerSingleton_lambda_87262e31_operator_call

// @f4 0x1416a8900  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationFileManagerSingleton_lambda_b351af72_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationFileManagerSingleton_lambda_b351af72_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AnimationFileManagerSingleton_lambda_b351af72_operator_call

// @f4 0x1416a8950  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationFileManagerSingleton_lambda_b351af72_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1416a89b0  bscore/BSTArray.inl:677
namespace ns_BSTArray_Add_LoadingIdleAnimData {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct StackObj40
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void* BSTArray_ConstructItems_BSAnimationGraphManager(void*, int, int, void*, void*, void*, void*, void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_Add_LoadingIdleAnimData(Object* apArg1, void* aP0, void* aP1, void* aP2, void* aP3, void* aP4)
{
    StackObj40 tmp;
    int value = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    int result = BSTArrayBase_AddUninitialized(&apArg1->m10, &tmp, value, 0x28);
    if (result != -1)
    {
        BSTArray_ConstructItems_BSAnimationGraphManager(apArg1, result, 1, aP0, aP1, aP2, aP3, aP4);
    }
    return result;
}
}   // namespace ns_BSTArray_Add_LoadingIdleAnimData

// @f4 0x1416a8ea0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_669773bc {
// src: PC_PDB_2019 0x1416aa090
// Field names are inferred from the animation data and the invalid-handle test.
struct LoadedIdleAnimData
{
    const char* animationFilename;
    void* animationBinding;
    hkbAnimationBindingWithTriggers* animationGraph;
    uint64_t idleHandle;
    void* animationTriggers;

    ~LoadedIdleAnimData();
};

// src: PC_PDB_2019 0x1416a8ea0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Remove(uint32_t index, uint32_t count);
};

// src: reasoned name for the array's element iterator
class IdleAnimIterator
{
public:
    IdleAnimIterator(LoadedIdleAnimData* item = nullptr) : item(item) {}
    ~IdleAnimIterator() {}

    IdleAnimIterator& SetEnd(const BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>& array)
    {
        item = array.size == 0 ? nullptr : static_cast<LoadedIdleAnimData*>(array.data) + array.size;
        return *this;
    }

    LoadedIdleAnimData* item;
};

// src: PC_PDB_2019 0x1416a8ea0
void BSTArray_ConditionalRemove_lambda_669773bc(BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>* array,
                  const void* aFunctor, bool abRemoveFast)
{
    typedef LoadedIdleAnimData Item;
    IdleAnimIterator current(array->size == 0 ? nullptr : static_cast<Item*>(array->data));
    // Q14: Keep the end iterator temporary alive through the loop comparison.
    while (current.item != (array != nullptr ? IdleAnimIterator().SetEnd(*array).item : nullptr))
    {
        if (current.item->idleHandle == UINT32_MAX)
        {
            if (abRemoveFast)
            {
                uint32_t index = static_cast<uint32_t>(current.item - static_cast<Item*>(array->data));
                uint32_t remaining = array->size - index - 1;
                uint32_t count = remaining < 1 ? remaining : 1;
                static_cast<Item*>(array->data)[index].~Item();
                array->MoveItems(array->data, index, array->size - count, count, sizeof(Item));
                --array->size;
                current = IdleAnimIterator(array->size == 0 ? nullptr : static_cast<Item*>(array->data) + index);
            }
            else
            {
                uint32_t index = static_cast<uint32_t>(current.item - static_cast<Item*>(array->data));
                array->Remove(index, 1);
                current = IdleAnimIterator(array->size == 0 ? nullptr : static_cast<Item*>(array->data) + index);
            }
        }
        else
        {
            ++current.item;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_669773bc

// @f4 0x1416a9680  bscore/bstarrayalg.h:197
namespace ns_Find_LoadingIdleAnimData {
uint32_t Find_LoadingIdleAnimData(uint8_t* arArray, const uint64_t* arValue, uint32_t aiStartIndex)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arArray + 16);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = aiStartIndex; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(arArray + 0) + i * 40ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 32) == *arValue) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace ns_Find_LoadingIdleAnimData

// @f4 0x1416a9a50  bsanimation/BSAnimationGraphManager.h:183
namespace ns_BSAnimationGraphManager_VisitActiveGraph_lambda_24438e4e {
extern unsigned tls_index;                     // _tls_index
extern "C" __declspec(thread) int etMemContextS;   // thread-local load marker

extern "C" void BSSpinLock_Lock(BSSpinLock* apLock, const void* apName);   // BSSpinLock::Lock  // src: PDB 1.10.155
extern "C" bool BShkbAnimationGraph_ReceiveRequestImpl(void* apGraph, const void* apEvent, void* apUnused); // BShkbAnimationGraph::ReceiveRequestImpl  // src: PDB 1.10.155

class BShkbAnimationGraph;
struct LoadingIdleAnimData {
    uint8_t pad0[0x18];
    BShkbAnimationGraph* spAnimGraph;
};

struct SendEventFunctor {
    LoadingIdleAnimData* arSendEvent;
    bool* bSent;
};

struct GraphArray {
    uint32_t flags;      // 0x00
    uint32_t pad;        // 0x04
    union {
        void** pExternal;   // 0x08
        void* internal[1];  // 0x08
    } buffer;
    uint32_t size;       // 0x10
};

struct BSAnimationGraphManager {       // src: PDB 1.10.155
    uint8_t pad0[0x40];
    GraphArray spGraphA;               // 0x40
    uint8_t pad1[0x70];                // 0x58 .. 0xc8
    BSSpinLock slUpdateLock;           // 0xc8
    BSSpinLock slDependentManagerLock; // 0xd0
    uint32_t uiActiveGraph;            // 0xd8
};

// Saves the thread-local marker on entry.
struct MarkerGuard {
    int saved;
    MarkerGuard() : saved(etMemContextS) { etMemContextS = 0x73; }
};

// Holds the manager's update lock.
struct LockHolder {
    BSSpinLock* lock;
    LockHolder(BSAnimationGraphManager* manager) : lock(&manager->slUpdateLock) {}
};

// Visits the active graph under the manager's update lock.
// BSAnimationGraphManager::VisitActiveGraph<SendEventForLoadedIdles lambda>  // src: PDB 1.10.155
void BSAnimationGraphManager_VisitActiveGraph_lambda_24438e4e(BSAnimationGraphManager* apManager, const SendEventFunctor* arFunctorC)
{
    MarkerGuard guard;
    LockHolder holder(apManager);
    BSSpinLock_Lock(holder.lock, nullptr);

    uint32_t uiActiveGraph = apManager->uiActiveGraph;
    if (uiActiveGraph < apManager->spGraphA.size)
    {
        void** graphs = (apManager->spGraphA.flags & 0x80000000u)
            ? (void**)((uint8_t*)apManager + 0x48)
            : apManager->spGraphA.buffer.pExternal;
        void* pGraph = arFunctorC->arSendEvent->spAnimGraph;
        if (graphs[uiActiveGraph] == pGraph)
            *arFunctorC->bSent = BShkbAnimationGraph_ReceiveRequestImpl(pGraph, arFunctorC->arSendEvent, nullptr);
    }

    if (holder.lock != nullptr)
    {
        unsigned int uiLockCount = holder.lock->lockCount;
        unsigned int uiDecremented = uiLockCount - 1;
        if (uiDecremented == 0)
        {
            holder.lock->owningThread = uiDecremented;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&holder.lock->lockCount, uiDecremented, uiLockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&holder.lock->lockCount);
        }
    }

    etMemContextS = guard.saved;
}
}   // namespace ns_BSAnimationGraphManager_VisitActiveGraph_lambda_24438e4e

// @f4 0x1416a9b20  bscore/BSTArray.inl:43
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_ctor

// @f4 0x1416a9b40  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1416a9d00  bsanimation/AnimationFileManagerSingleton.cpp:28
namespace ns_LoadedIdleAnimData_ctor {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString&);
    ~BSFixedString();

private:
    const char* data;
};

namespace BShkbHkxDB
{
struct DBTraits;
}

namespace BSResource
{
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class Data, class Args> class Entry;

template <class EntryType, class DB>
class RHandleType
{
public:
    RHandleType(const RHandleType& source) : entry(source.release()) {}
    ~RHandleType();

private:
    EntryType* release() const
    {
        EntryType* ownedEntry = entry;
        entry = nullptr;
        return ownedEntry;
    }

    mutable EntryType* entry;
};
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> IdleDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, IdleDB>::CArgs> IdleEntry;
typedef BSResource::RHandleType<IdleEntry, IdleDB> IdleHandle;

class LoadedIdleAnimData
{
public:
    LoadedIdleAnimData(const BSFixedString&, const IdleHandle&, unsigned __int64);
    ~LoadedIdleAnimData();

private:
    BSFixedString animationName;
    IdleHandle resource;
    hkRefPtr<hkReferencedObject> animation;
    unsigned __int64 animationIndex;
    unsigned __int64 animationID;
};

// src: PDB 1.10.155
LoadedIdleAnimData::LoadedIdleAnimData(const BSFixedString& arAnimationFilename, const IdleHandle& arIdleHandle, unsigned __int64 auiAnimationGraph)
    : animationName(arAnimationFilename), resource(arIdleHandle), animation(), animationIndex(0xffffffffU), animationID(auiAnimationGraph)
{}
}   // namespace ns_LoadedIdleAnimData_ctor

// @f4 0x1416a9d50
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// LoadingHandleQueue_ctor: construct the array allocator and base, then return it.
void* LoadingHandleQueue_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1416a9d70  bsanimation/AnimationFileManagerSingleton.cpp:51
namespace ns_LoadingIdleAnimData_ctor_AnimationFileManagerSingleton {
struct BSFixedString
{
    const char* pData;

    BSFixedString();
};

void BSFixedString_ctor(BSFixedString* string);
void BSFixedString_operator_assign(BSFixedString* destination, const BSFixedString* source);

inline BSFixedString::BSFixedString()
{
    BSFixedString_ctor(this);
}

struct ResourceNames
{
    BSFixedString name;
    BSFixedString path;
};

struct OwnedResource;
struct ResourceOwner
{
    OwnedResource* resource;

    ResourceOwner() : resource(0) {}
};

void BSResource_RHandleType_operator_assign_AnimationFileManagerSingleton(ResourceOwner* destination, ResourceOwner* source);

struct SharedResource;
struct SharedResourceDispatch
{
    void (*destroy)(SharedResource* resource, uint32_t flags);
};

struct SharedResource
{
    const SharedResourceDispatch* dispatch;
    volatile long references;
};

struct SharedResourcePtr
{
    SharedResource* resource;

    SharedResourcePtr() : resource(0) {}

    void Assign(SharedResource* replacement)
    {
        SharedResource* previous = resource;
        if (replacement != previous)
        {
            if (replacement)
            {
                _InterlockedIncrement(&replacement->references);
            }
            resource = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
            {
                previous->dispatch->destroy(previous, 1);
            }
        }
    }
};

struct ResourceBinding
{
    ResourceNames names;
    ResourceOwner owner;
    SharedResourcePtr resource;
    SharedResourcePtr dependency;

    ResourceBinding() {}

    ResourceBinding* LoadingIdleAnimData_ctor_AnimationFileManagerSingleton(ResourceBinding&& source);
};

ResourceBinding* ResourceBinding::LoadingIdleAnimData_ctor_AnimationFileManagerSingleton(ResourceBinding&& arCopyFrom)
{
    this->ResourceBinding::ResourceBinding();
    BSFixedString_operator_assign(&names.name, &arCopyFrom.names.name);
    BSFixedString_operator_assign(&names.path, &arCopyFrom.names.path);
    BSResource_RHandleType_operator_assign_AnimationFileManagerSingleton(&owner, &arCopyFrom.owner);
    resource.Assign(arCopyFrom.resource.resource);
    dependency.Assign(arCopyFrom.dependency.resource);
    return this;
}
}   // namespace ns_LoadingIdleAnimData_ctor_AnimationFileManagerSingleton

// @f4 0x1416a9e50  bsanimation/AnimationFileManagerSingleton.cpp:48
namespace ns_LoadingIdleAnimData_ctor_BSFixedString {
struct LoadingIdleAnimData;
struct Object2;
struct Object3;
struct BShkbAnimationGraph;
struct Object5;

struct LoadingIdleAnimData
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* IdleHandle; // +0x10
    BShkbAnimationGraph* spAnimGraph; // +0x18
    BSAnimationGraphManager* spManager; // +0x20
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    BShkbAnimationGraph* m0; // +0x0
};

struct BShkbAnimationGraph
{
    uint8_t pad0[0x8];
    int uiRefCount; // +0x8
};

struct Object5
{
    BSAnimationGraphManager* m0; // +0x0
};



void BSFixedString_ctor_2(void*, void*);

void* LoadingIdleAnimData_ctor_BSFixedString(LoadingIdleAnimData* apArg1, void* arEventName, void* arAnimationFilename, Object2* arIdleHandle, Object3* aspAnimationGraph, Object5* aspManager)
{
    BSFixedString_ctor_2(apArg1, arEventName);
    BSFixedString_ctor_2(&apArg1->m8, arAnimationFilename);
    void* value = arIdleHandle->m0;
    arIdleHandle->m0 = 0;
    apArg1->IdleHandle = value;
    apArg1->spAnimGraph = aspAnimationGraph->m0;
    if (aspAnimationGraph->m0 != 0)
    {
        _InterlockedIncrement((long*)&aspAnimationGraph->m0->uiRefCount);
    }
    apArg1->spManager = aspManager->m0;
    if (aspManager->m0 != 0)
    {
        _InterlockedIncrement((long*)&aspManager->m0->uiRefCount);
    }
    return apArg1;
}
}   // namespace ns_LoadingIdleAnimData_ctor_BSFixedString

// @f4 0x1416a9ed0  bscore/BSTArray.inl:155
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_dtor {
extern void LoadedIdleAnimData_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                LoadedIdleAnimData_dtor(data);
                data += 0x28;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_dtor

// @f4 0x1416a9f40  bscore/BSTArray.inl:155
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_dtor {
extern void LoadingIdleAnimData_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                LoadingIdleAnimData_dtor(data);
                data += 0x28;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_dtor

// @f4 0x1416aa020  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbAnimationBindingWithTriggers_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbAnimationBindingWithTriggers_dtor

// @f4 0x1416aa140
extern void LoadingIdleAnimData_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void LoadingHandleQueue_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                LoadingIdleAnimData_dtor(data);
                data += 0x28;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}

// @f4 0x1416aa1b0
namespace ns_LoadingIdleAnimData_dtor {
struct RefCounted
{
    virtual void Delete(uint32_t flags);
    long count;
};


struct DeferredQueue
{
    uint32_t lock;
    Resource* head;
    Resource** tail;
};

struct DeferredRelease
{
    char state[0x22700];
    DeferredQueue queues[32];
    volatile uint32_t currentQueue;
};

extern DeferredRelease* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Resource* resource);
void BSResource_EntryQueue_Push_BSAnimationDBData(DeferredQueue* queue, Resource* resource);
void BSFixedString_dtor(FixedString* string);

struct LoadingIdleAnimData
{
    FixedString name;
    FixedString path;
    Resource* IdleHandle;
    RefCounted* spAnimGraph;
    RefCounted* spManager;

    void LoadingIdleAnimData_dtor();
};

inline void Release(RefCounted* object)
{
    if (object && !_InterlockedDecrement(&object->count))
        object->Delete(1);
}

void LoadingIdleAnimData::LoadingIdleAnimData_dtor()
{
    Release(spManager);
    Release(spAnimGraph);

    Resource* pending = IdleHandle;
    if (pending)
    {
        DeferredRelease* release = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pending))
        {
            uint32_t previous = release->currentQueue + 31;
            previous &= 31;
            BSResource_EntryQueue_Push_BSAnimationDBData(&release->queues[previous], pending);
        }
    }

    BSFixedString_dtor(&path);
    return BSFixedString_dtor(&name);
}
}   // namespace ns_LoadingIdleAnimData_dtor

// @f4 0x1416aa260  Havok/behavior/behavior/character/hkbAnimationBindingSet.h:27
namespace ns_hkbAnimationBindingWithTriggers_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbAnimationBindingWithTriggers_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbAnimationBindingWithTriggers_operator_new

// @f4 0x1416aa2b0  bsresource/BSResourceEntryDB.h:363
namespace ns_BSResource_RHandleType_operator_assign_AnimationFileManagerSingleton {
class BSAnimationDBData;

namespace BShkbHkxDB
{
struct DBTraits;
}

namespace BSResource
{

struct EntryBase
{
};

struct EntryDBBaseUtil
{
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class TArgs>
class Entry : public EntryBase
{
};

template <class TTraits>
class EntryDB;

template <class TTraits, class TDB>
class EntryDBTraits
{
public:
    struct CArgs;
};

template <class TEntry>
struct EntryQueue
{
    uint64_t aPad00[3];
    void Push(TEntry* apEntry);
};

typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> AnimEntry;

template <>
class EntryDB<BShkbHkxDB::DBTraits>
{
public:
    uint8_t aPad00[0x22700];
    EntryQueue<AnimEntry> aQueues[32];
    uint32_t uiCurQueue;
};

template <class TEntry, class TDB>
class RHandleType
{
public:
    mutable TEntry* pEntry;

    RHandleType& operator=(const RHandleType& arRhs);
};

}

extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

// src: PC_PDB_2019 0x1416aa2b0
template <>
BSResource::RHandleType<BSResource::AnimEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >&
BSResource::RHandleType<BSResource::AnimEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::operator=(
    const BSResource::RHandleType<BSResource::AnimEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >& arRhs)
{
    AnimEntry* pNew = arRhs.pEntry;
    AnimEntry* pOld = pEntry;
    if (pNew != pOld)
    {
        arRhs.pEntry = nullptr;
        pEntry = pNew;
        if (pOld)
        {
            EntryDB<BShkbHkxDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
            if (EntryDBBaseUtil::ReleaseEntryAction(pOld))
            {
                uint32_t uiIdx = pDB->uiCurQueue + 31u;
                const uint32_t* pIdx = &uiIdx;
                pDB->aQueues[*pIdx & 31u].Push(pOld);
            }
        }
    }
    return *this;
}
}   // namespace ns_BSResource_RHandleType_operator_assign_AnimationFileManagerSingleton

// @f4 0x1416aa340  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hkaAnimationBinding_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x1416aa3d0  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkbAnimationBindingWithTriggers_operator_assign_AnimationFileManagerSingleton {
struct hkReferencedObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void getClassType();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t flags;
};

static inline void IncRef(hkReferencedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
}

static inline uint16_t DecRef(hkReferencedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    return (uint16_t)newValue;
}

struct RefPtr {
    hkReferencedObject* object;
};

void hkRefPtr_hkbAnimationBindingWithTriggers_operator_assign_AnimationFileManagerSingleton(RefPtr* self, RefPtr* rp)
{
    hkReferencedObject* incoming = rp->object;
    if (incoming && incoming->flags) {
        IncRef(incoming);
    }
    hkReferencedObject* old = self->object;
    if (old && old->flags) {
        if (DecRef(old) == 0) {
            old->DeleteThis();
        }
    }
    self->object = rp->object;
}
}   // namespace ns_hkRefPtr_hkbAnimationBindingWithTriggers_operator_assign_AnimationFileManagerSingleton

// @f4 0x1416aa470  Havok/common/base/types/hkrefptr.inl:109
void hkRefPtr_hkbAnimationBindingWithTriggers_operator_assign_AnimationFileManagerSingleton_2(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}

// @f4 0x1416aa5e0
namespace ns_AnimationFileManagerSingleton_scalar_deleting_dtor {
class AnimationFileManagerSingleton;
extern AnimationFileManagerSingleton* BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class IAnimationClipLoaderSingleton {
public:
    virtual ~IAnimationClipLoaderSingleton() throw() {}
};

class AnimationFileManagerSingleton : public IAnimationClipLoaderSingleton {
public:
    ~AnimationFileManagerSingleton() throw()
    {
        BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton = 0;
    }

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* AnimationFileManagerSingleton_scalar_deleting_dtor(uint32_t flags);
};

void* AnimationFileManagerSingleton::AnimationFileManagerSingleton_scalar_deleting_dtor(uint32_t flags)
{
    this->AnimationFileManagerSingleton::~AnimationFileManagerSingleton();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace ns_AnimationFileManagerSingleton_scalar_deleting_dtor

// @f4 0x1416aa640
namespace ns_IAnimationClipLoaderSingleton_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IAnimationClipLoaderSingleton, vtable slot 0 is its scalar deleting destructor)
class IAnimationClipLoaderSingleton
{
public:
	virtual ~IAnimationClipLoaderSingleton() {}

	void* IAnimationClipLoaderSingleton_scalar_deleting_dtor(unsigned int flags);
};

void* IAnimationClipLoaderSingleton::IAnimationClipLoaderSingleton_scalar_deleting_dtor(unsigned int flags)
{
	this->IAnimationClipLoaderSingleton::~IAnimationClipLoaderSingleton();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IAnimationClipLoaderSingleton_scalar_deleting_dtor

// @f4 0x1416aa690
namespace ns_LoadedIdleAnimData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void LoadedIdleAnimData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* LoadedIdleAnimData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    LoadedIdleAnimData_dtor(apArg1, apArg2);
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
}   // namespace ns_LoadedIdleAnimData_scalar_deleting_dtor

// @f4 0x1416aa6f0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void LoadingIdleAnimData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* LoadingIdleAnimData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    LoadingIdleAnimData_dtor(apArg1, apArg2);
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

// @f4 0x1416aa750  bscore/BSTArray.inl:584
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Add {
extern void BSTArray_ConstructItems_LoadingIdleAnimData(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize28(uint8_t* fields, const void* aValue) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x28);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_LoadingIdleAnimData(fields, index, 1, aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Add

// @f4 0x1416aa910  bscore/BSTArray.inl:731
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_AddUninitialized {
struct LoadedIdleAnimData;  // LoadedIdleAnimData

// BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>
struct LoadedIdleAnimDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t LoadedIdleAnimDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(LoadedIdleAnimData) */);
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1416aa950  bscore/BSTArray.inl:731
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_AddUninitialized {
struct LoadingIdleAnimData;  // LoadingIdleAnimData

// BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>
struct LoadingIdleAnimDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t LoadingIdleAnimDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(LoadingIdleAnimData) */);
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1416aa990  bscore/BSTArray.inl:1188
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Clear {
extern "C" void LoadedIdleAnimData_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                LoadedIdleAnimData_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Clear

// @f4 0x1416aaa00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Clear {
extern "C" void LoadingIdleAnimData_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                LoadingIdleAnimData_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Clear

// @f4 0x1416aaa70  bsanimation/AnimationFileManagerSingleton.cpp:182
namespace ns_LoadingHandleQueue_Clear {
void LoadingIdleAnimData_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void LoadingHandleQueue_Clear(int64_t *self)

{

  int64_t value1;

  uint64_t value2;

  value1 = *self;

  if (value1 != 0) {

    if (*(uint32_t *)(self + 2) != 0) {

      value2 = (uint64_t)*(uint32_t *)(self + 2);

      do {

        LoadingIdleAnimData_dtor((uint64_t)(value1));

        value1 = value1 + 0x28;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    BSTArrayHeapAllocator_Deallocate((uint64_t)(self));

    *(uint32_t *)(self + 2) = 0;

  }

  return;

}
}   // namespace ns_LoadingHandleQueue_Clear

// @f4 0x1416aaae0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_DestructItems {
struct LoadingIdleAnimData;
extern void LoadedIdleAnimData_dtor(LoadingIdleAnimData* item);

struct LoadingIdleAnimData {
    unsigned char animationData[40];
    ~LoadingIdleAnimData() { LoadedIdleAnimData_dtor(this); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x1416aaae0
void BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    LoadingIdleAnimData* first = static_cast<LoadingIdleAnimData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~LoadingIdleAnimData();
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_DestructItems

// @f4 0x1416aab20  bscore/BSTArray.inl:1452
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_DestructItems {
struct LoadingIdleAnimData;
extern void LoadingIdleAnimData_dtor(LoadingIdleAnimData* item);

struct LoadingIdleAnimData {
    unsigned char animationData[40];
    ~LoadingIdleAnimData() { LoadingIdleAnimData_dtor(this); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x1416aab20
void BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    LoadingIdleAnimData* first = static_cast<LoadingIdleAnimData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~LoadingIdleAnimData();
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_DestructItems

// @f4 0x1416aabc0  bsanimation/AnimationFileManagerSingleton.cpp:145
namespace ns_LoadingHandleQueue_IsLoading {
// src: PC_PDB_2019 0x1416aabc0
// LoadingHandleQueue::IsLoading: reports whether a load for this animation file and graph manager is queued.

struct BSAnimationGraphManager;

struct BSTSmartPointerAnimationGraphManager {
    BSAnimationGraphManager* pObject;
};

struct LoadingHandle {
    uint64_t handle;
    BSFixedString animationFilename;
    uint64_t requestData;
    uint64_t reserved;
    BSTSmartPointerAnimationGraphManager spManager;
};

struct LoadingHandleQueue {
    LoadingHandle* pEntries;
    uint32_t capacity;
    uint32_t padding;
    uint32_t count;

    bool IsLoading(const BSFixedString& arAnimationFilename,
                       const BSTSmartPointerAnimationGraphManager& aspManager) const;
};

bool LoadingHandleQueue::IsLoading(const BSFixedString& arAnimationFilename,
                                       const BSTSmartPointerAnimationGraphManager& aspManager) const
{
    bool found = false;
    for (uint32_t index = 0; !found && index < count; ++index) {
        const LoadingHandle& entry = pEntries[index];
        found = entry.spManager.pObject == aspManager.pObject &&
                entry.animationFilename.pData == arAnimationFilename.pData;
    }
    return found;
}
}   // namespace ns_LoadingHandleQueue_IsLoading

// @f4 0x1416aac10  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_AnimationFileManagerSingleton {

extern AnimationFileManagerSingleton* BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer>
struct AnimationFileManagerSingletonSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AnimationFileManagerSingletonSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton_global) {
        BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton_global->~AnimationFileManagerSingleton();
        BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_AnimationFileManagerSingleton

// @f4 0x1416aac40  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_AnimationFileManagerSingleton {

extern AnimationFileManagerSingleton* BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>
struct AnimationFileManagerSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AnimationFileManagerSingletonSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton_global) {
        BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton_global->~AnimationFileManagerSingleton();
        BSTSingletonSDMBase_pinstanceS_AnimationFileManagerSingleton_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_AnimationFileManagerSingleton

// @f4 0x1416aac70  bscore/BSTArray.inl:1478
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_MoveItems {
struct LoadedIdleAnimData;  // LoadedIdleAnimData

// BSTArray<LoadedIdleAnimData, BSTArrayHeapAllocator>
struct LoadedIdleAnimDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void LoadedIdleAnimDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 40  /* sizeof(LoadedIdleAnimData) */);
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_MoveItems

// @f4 0x1416aaca0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_MoveItems {
struct LoadingIdleAnimData;  // LoadingIdleAnimData

// BSTArray<LoadingIdleAnimData, BSTArrayHeapAllocator>
struct LoadingIdleAnimDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void LoadingIdleAnimDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 40  /* sizeof(LoadingIdleAnimData) */);
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_MoveItems

// @f4 0x1416aacd0  bsanimation/AnimationFileManagerSingleton.cpp:171
namespace ns_LoadingHandleQueue_PopAllForManager {
struct Elem
{
    char pad00[0x20];
    uint64_t key;               // 0x20
};

void LoadingIdleAnimData_dtor(Elem* elem) throw();
struct LoadingHandleQueue
{
    Elem* LoadingHandleAndBindingQueue_pBuffer;       // 0x00
    uint32_t LoadingHandleAndBindingQueue_iAllocSize;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10
    void PopAllForManager(const uint64_t* key);
};

void LoadingHandleQueue::PopAllForManager(const uint64_t* aspManager)
{
    uint32_t i = 0;
    while (i < base.size)
    {
        Elem* e = &LoadingHandleAndBindingQueue_pBuffer[i];
        if (e->key == *aspManager)
        {
            if (base.size == 1)
            {
                if (LoadingHandleAndBindingQueue_pBuffer)
                {
                    Elem* p = LoadingHandleAndBindingQueue_pBuffer;
                    for (uint32_t n = base.size; n >= 1; --n)
                    {
                        LoadingIdleAnimData_dtor(p);
                        ++p;
                    }
                    base.size = 0;
                }
            }
            else
            {
                LoadingIdleAnimData_dtor(e);
                BSTArrayBase* b = &base;
                b->MoveItems(LoadingHandleAndBindingQueue_pBuffer, i, i + 1, b->size - i - 1, sizeof(Elem));
                --b->size;
            }
        }
        else
        {
            ++i;
        }
    }
}
}   // namespace ns_LoadingHandleQueue_PopAllForManager

// @f4 0x1416aadf0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Remove {
class Element_LoadedIdleAnimData_dtor {
public:
    ~Element_LoadedIdleAnimData_dtor() throw();
    char data[0x28];
};

class ElementArray {
public:
    Element_LoadedIdleAnimData_dtor* data;    // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10

    void BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count);
};

void ElementArray::BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == base.size)
    {
        Element_LoadedIdleAnimData_dtor* it = data;
        if (it)
        {
            if (base.size)
            {
                uint64_t i = base.size;
                do
                {
                    it->~Element_LoadedIdleAnimData_dtor();
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    Element_LoadedIdleAnimData_dtor* e = &data[aiIndex];
    if (aiHowMany)
    {
        uint64_t i = aiHowMany;
        do
        {
            e->~Element_LoadedIdleAnimData_dtor();
            ++e;
            --i;
        } while (i != 0);
    }
    base.MoveItems(data, aiIndex, aiIndex + aiHowMany, base.size - aiIndex - aiHowMany, 0x28);
    base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Remove

// @f4 0x1416aaeb0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove {
struct Elem {
    uint8_t unk00[0x28];
};

struct Arr {
    Elem* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

extern void LoadingIdleAnimData_dtor(Elem* elem);

void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove(Arr* arr, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t size = arr->base.size;
    if (aiHowMany == size) {
        Elem* p = arr->data;
        if (p) {
            if (size) {
                size_t i = size;
                do {
                    LoadingIdleAnimData_dtor(p);
                    ++p;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
    } else {
        Elem* p = arr->data + aiIndex;
        if (aiHowMany) {
            size_t i = aiHowMany;
            do {
                LoadingIdleAnimData_dtor(p);
                ++p;
                --i;
            } while (i);
        }
        arr->base.MoveItems(arr->data, aiIndex, aiIndex + aiHowMany, arr->base.size - aiIndex - aiHowMany, sizeof(Elem));
        arr->base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove

// @f4 0x1416aaf70  bscore/BSTArray.inl:1076
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveAt {
extern void BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Remove(void* self, uint32_t index, uint32_t count);

uint8_t** BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveAt(uint8_t** self, uint8_t** outIt, uint8_t* const* aWhere)
{
    ptrdiff_t idx = (*aWhere - *self) / 40;
    BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_Remove(self, static_cast<uint32_t>(idx), 1);
    if (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + 0x10) == 0) {
        *outIt = nullptr;
    } else {
        *outIt = *self + static_cast<uint32_t>(idx) * 40ULL;
    }
    return outIt;
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1416ab000  bscore/BSTArray.inl:1076
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveAt {
struct BindingEntry
{
    void* sourceOwner;
    const void* source;
    void* binding;
    void* targetOwner;
    const void* target;
};

struct BindingIterator
{
    BindingEntry* entry;

    BindingIterator(BindingEntry* position) : entry(position) {}
};

struct BindingArray
{
    BindingEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    BindingIterator BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveAt(const BindingIterator& position);
};

void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove(BindingArray* array, uint32_t index, uint32_t count);

BindingIterator BindingArray::BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveAt(const BindingIterator& aWhere)
{
    const ptrdiff_t index = aWhere.entry - entries;
    BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove(this, static_cast<uint32_t>(index), 1);

    if (count == 0)
        return BindingIterator(0);

    return BindingIterator(entries + static_cast<uint32_t>(index));
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1416ab090  bscore/BSTArray.inl:1121
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
extern void BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveFast_uint(void* self, uint32_t index, uint32_t count);

uint8_t** BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(uint8_t** self, uint8_t** outIt, uint8_t* const* aWhere)
{
    ptrdiff_t idx = (*aWhere - *self) / 40;
    BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveFast_uint(self, static_cast<uint32_t>(idx), 1);
    if (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(self) + 0x10) == 0) {
        *outIt = nullptr;
    } else {
        *outIt = *self + static_cast<uint32_t>(idx) * 40ULL;
    }
    return outIt;
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1416ab120  bscore/BSTArray.inl:1146
namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveFast_uint {
// The element destructor, called for each element that is removed.
void LoadedIdleAnimData_dtor(void* element);

// One 0x28-byte element of the array.
struct Element {
    uint8_t bytes[0x28];
};

// The array object: the heap allocator followed by the shared base that holds the element count.
struct ArrayObject {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

// Removes count elements starting at index, moving the last moveCount of them into the freed
// slots and shrinking the array.
void BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveFast_uint(ArrayObject* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t tail = self->base.size - aiIndex - aiHowMany;
    uint32_t moveCount = tail < aiHowMany ? tail : aiHowMany;

    Element* item = static_cast<Element*>(self->alloc.data) + aiIndex;
    for (uint32_t i = 0; i < aiHowMany; ++i) {
        LoadedIdleAnimData_dtor(item);
        ++item;
    }

    self->base.MoveItems(self->alloc.data, aiIndex, self->base.size - moveCount, moveCount, sizeof(Element));
    self->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_LoadedIdleAnimData_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1416ab1d0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
// An element of 40 bytes.
struct Entry28
{
	uint64_t m_value00;
	uint64_t m_value08;
	uint64_t m_value10;
	uint64_t m_value18;
	uint64_t m_value20;
};

// An iterator over the array: a pointer to the element.
struct EntryIterator
{
	EntryIterator(Entry28* a_entry) : m_entry(a_entry) {}

	Entry28* m_entry;
};

// A BSTArray of 40-byte elements.
struct EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{

	void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t a_index, uint32_t a_count);
	EntryIterator BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(const EntryIterator& a_where);
};

// Removes the element the iterator points at and returns an iterator to the element that took its place.
EntryIterator EntryArray::BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(const EntryIterator& aWhere)
{
	uint32_t index = (uint32_t)(aWhere.m_entry - (Entry28*)data);
	BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_uint(index, 1);
	if (size == 0)
		return EntryIterator(0);
	return EntryIterator((Entry28*)data + index);
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1416ab260  bscore/BSTArray.inl:1146
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_uint {
// The element destructor, called for each element that is removed.
void LoadingIdleAnimData_dtor(void* element);

// One 0x28-byte element of the array.
struct Element {
    uint8_t bytes[0x28];
};

// The array object: the heap allocator followed by the shared base that holds the element count.
struct ArrayObject {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

// Removes count elements starting at index, moving the last moveCount of them into the freed
// slots and shrinking the array.
void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_uint(ArrayObject* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t tail = self->base.size - aiIndex - aiHowMany;
    uint32_t moveCount = tail < aiHowMany ? tail : aiHowMany;

    Element* item = static_cast<Element*>(self->alloc.data) + aiIndex;
    for (uint32_t i = 0; i < aiHowMany; ++i) {
        LoadingIdleAnimData_dtor(item);
        ++item;
    }

    self->base.MoveItems(self->alloc.data, aiIndex, self->base.size - moveCount, moveCount, sizeof(Element));
    self->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1416ab310  bsanimation/AnimationFileManagerSingleton.cpp:158
namespace ns_LoadingHandleQueue_RemoveLoadingIdle {
struct BindingEntry
{
    void* sourceOwner;
    const void* source;
    void* binding;
    void* targetOwner;
    const void* target;
};

struct LoadingHandleQueue
{
    BindingEntry* LoadingHandleAndBindingQueue_pBuffer;
    uint32_t LoadingHandleAndBindingQueue_iAllocSize;
    uint32_t allocatorState;
    uint32_t LoadingHandleAndBindingQueue_iSize;

    bool LoadingHandleQueue_RemoveLoadingIdle(const void* const& source, const void* const& target);
};

void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove(LoadingHandleQueue* array, uint32_t index, uint32_t count);

bool LoadingHandleQueue::LoadingHandleQueue_RemoveLoadingIdle(const void* const& arAnimationFilename, const void* const& aspManager)
{
    bool removed = false;
    for (uint32_t index = 0; !removed && index < LoadingHandleAndBindingQueue_iSize; ++index)
    {
        BindingEntry& entry = LoadingHandleAndBindingQueue_pBuffer[index];
        if (entry.target == aspManager && entry.source == arAnimationFilename)
        {
            BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_Remove(this, index, 1);
            removed = true;
        }
    }
    return removed;
}
}   // namespace ns_LoadingHandleQueue_RemoveLoadingIdle

// @f4 0x1416ab390  bscore/BSTArray.inl:451
namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 40);
}
}   // namespace ns_BSTArray_LoadingIdleAnimData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1416ab4c0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkbAnimationBindingWithTriggers_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hkbAnimationBindingWithTriggers
{
public:
    virtual ~hkbAnimationBindingWithTriggers();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbAnimationBindingWithTriggers_setAndDontIncrementRefCount(hkbAnimationBindingWithTriggers** slot, hkbAnimationBindingWithTriggers* e)
{
    hkbAnimationBindingWithTriggers* old = *slot;
    if (old && old != e && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = e;
}
}   // namespace ns_hkRefPtr_hkbAnimationBindingWithTriggers_setAndDontIncrementRefCount

// @f4 0x142ae09a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationFileManagerSingleton {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileManagerSingleton();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AnimationFileManagerSingleton()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileManagerSingleton);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationFileManagerSingleton

// @f4 0x142ae09b0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AnimationFileManagerSingleton[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationFileManagerSingleton()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AnimationFileManagerSingleton, 0);
}

// @f4 0x142ae09c0  bsanimation/AnimationFileManagerSingleton.cpp:66
namespace ns_init_LoadedHandleAndBindingA {
extern unsigned char LoadedHandleAndBindingA[];
extern unsigned char LoadedHandleAndBindingA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_LoadedHandleAndBindingA();

void init_LoadedHandleAndBindingA()
{
    BSTArrayHeapAllocator_ctor(LoadedHandleAndBindingA);
    BSTArrayBase_ctor(LoadedHandleAndBindingA_iSize);
    atexit_atonexit(atexit_LoadedHandleAndBindingA);
}
}   // namespace ns_init_LoadedHandleAndBindingA

// @f4 0x142ae09f0  bsanimation/AnimationFileManagerSingleton.cpp:67
namespace ns_init_LoadedIdleLock {
extern unsigned char LoadedIdleLock[];
void BSReadWriteLock_ctor(void*);

void init_LoadedIdleLock()
{
    BSReadWriteLock_ctor(LoadedIdleLock);
}
}   // namespace ns_init_LoadedIdleLock

// @f4 0x142ae0a00  bsanimation/AnimationFileManagerSingleton.cpp:208
namespace ns_init_LoadingQueue {
extern unsigned char LoadingQueue[];
extern unsigned char LoadingQueue_LoadingHandleAndBindingQueue_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_LoadingQueue();

void init_LoadingQueue()
{
    BSTArrayHeapAllocator_ctor(LoadingQueue);
    BSTArrayBase_ctor(LoadingQueue_LoadingHandleAndBindingQueue_iSize);
    atexit_atonexit(atexit_LoadingQueue);
}
}   // namespace ns_init_LoadingQueue

// @f4 0x142ae0a30  bsanimation/AnimationFileManagerSingleton.cpp:209
extern unsigned char WaitingForEventSendAS[];
extern unsigned char WaitingForEventSendAS_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_WaitingForEventSendAS();

void init_WaitingForEventSendAS()
{
    BSTArrayHeapAllocator_ctor(WaitingForEventSendAS);
    BSTArrayBase_ctor(WaitingForEventSendAS_iSize);
    atexit_atonexit(atexit_WaitingForEventSendAS);
}

// @f4 0x142bfc4b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileManagerSingleton {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileManagerSingleton()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileManagerSingleton

// @f4 0x142bfc4c0
namespace ns_atexit_LoadedHandleAndBindingA {
extern BSTArrayHeapAllocator LoadedHandleAndBindingA;
extern BSTArrayBase LoadedHandleAndBindingA_iSize;
void LoadedIdleAnimData_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145b02f38: its items (LoadedIdleAnimData_dtor), its block, then the base and allocator.
void atexit_LoadedHandleAndBindingA()
{
    char* item = static_cast<char*>(LoadedHandleAndBindingA.data);
    if (item) {
        uint32_t count = LoadedHandleAndBindingA_iSize.size;
        if (count) {
            size_t n = count;
            do {
                LoadedIdleAnimData_dtor(item);
                item += 0x28;
            } while (--n);
        }
        LoadedHandleAndBindingA.Deallocate();
        LoadedHandleAndBindingA_iSize.size = 0;
    }
    BSTArrayBase_dtor(&LoadedHandleAndBindingA_iSize);
    BSTArrayHeapAllocator_dtor(&LoadedHandleAndBindingA);
}
}   // namespace ns_atexit_LoadedHandleAndBindingA

// @f4 0x142bfc530
namespace ns_atexit_LoadingQueue {
extern BSTArrayHeapAllocator LoadingQueue;
extern BSTArrayBase LoadingQueue_LoadingHandleAndBindingQueue_iSize;
void LoadingIdleAnimData_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145b02f58: its items (LoadingIdleAnimData_dtor), its block, then the base and allocator.
void atexit_LoadingQueue()
{
    char* item = static_cast<char*>(LoadingQueue.data);
    if (item) {
        uint32_t count = LoadingQueue_LoadingHandleAndBindingQueue_iSize.size;
        if (count) {
            size_t n = count;
            do {
                LoadingIdleAnimData_dtor(item);
                item += 0x28;
            } while (--n);
        }
        LoadingQueue.Deallocate();
        LoadingQueue_LoadingHandleAndBindingQueue_iSize.size = 0;
    }
    BSTArrayBase_dtor(&LoadingQueue_LoadingHandleAndBindingQueue_iSize);
    BSTArrayHeapAllocator_dtor(&LoadingQueue);
}
}   // namespace ns_atexit_LoadingQueue

// @f4 0x142bfc5a0
namespace ns_atexit_WaitingForEventSendAS {
struct atexit_WaitingForEventSendAS_Element {
    uint8_t data[0x28];
};

void LoadingIdleAnimData_dtor(atexit_WaitingForEventSendAS_Element* element);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern BSTArrayHeapAllocator WaitingForEventSendAS;
extern uint32_t WaitingForEventSendAS_iSize;

// Exit-time destructor of a global array: destroys each element, frees the storage and tears the array down.
void atexit_WaitingForEventSendAS()
{
    atexit_WaitingForEventSendAS_Element* element = (atexit_WaitingForEventSendAS_Element*)WaitingForEventSendAS.data;
    if (element) {
        uint32_t count = WaitingForEventSendAS_iSize;
        if (count) {
            uint64_t remaining = count;
            do {
                LoadingIdleAnimData_dtor(element);
                ++element;
                --remaining;
            } while (remaining);
        }
        WaitingForEventSendAS.Deallocate();
        WaitingForEventSendAS_iSize = 0;
    }
    BSTArrayBase_dtor(&WaitingForEventSendAS_iSize);
    BSTArrayHeapAllocator_dtor(&WaitingForEventSendAS);
}
}   // namespace ns_atexit_WaitingForEventSendAS

// @f4 0x142bfc610
namespace ns_atexit_anonymous_namespace_GetHandleAndNameAtIndex_nullHandle {
struct EntryQueue {
    void BSResource_EntryQueue_Push_BSAnimationDBData(void* apEntry);
};

struct EntryDB {
    uint8_t pad0[0x22a00];
    uint32_t uiQueueIndex;
};

extern EntryDB* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern void* nullHandle;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* apEntry);

void atexit_anonymous_namespace_GetHandleAndNameAtIndex_nullHandle()
{
    void* pEntry = nullHandle;
    if (pEntry) {
        EntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
            uint32_t uiPrev = pDB->uiQueueIndex + 31;
            uint64_t uiSlot = uiPrev ^ (uiPrev & ~31u);
            ((EntryQueue*)&((void**)pDB)[uiSlot + uiSlot * 2 + 17632])[0].BSResource_EntryQueue_Push_BSAnimationDBData(pEntry);
        }
    }
}
}   // namespace ns_atexit_anonymous_namespace_GetHandleAndNameAtIndex_nullHandle
