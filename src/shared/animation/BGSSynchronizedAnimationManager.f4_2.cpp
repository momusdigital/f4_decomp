// Functions of shared/animation/BGSSynchronizedAnimationManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSTEventSink.h"
#include "shared/SubgraphIdentifier.h"
#include "types/BGSSynchronizedAnimationInstance.h"
#include "types/SyncData.h"
#include "types/ScrapHeap.h"

// @f4 0x14080e450  shared/animation/BGSSynchronizedAnimationManager.cpp:1380
namespace ns_BGSSynchronizedAnimationInstance_GetAnimTransformForCharacter {

class NiMatrix3 {
public:
  float entry[3][4];
};
class NiQuaternion {
public:
  float w, x, y, z;
  void ToRotation(NiMatrix3 &rot) const throw();
};
class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  void MakeIdentity() throw();
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long uiRefCount;
};
class BSTEventSinkBase {
public:
  virtual ~BSTEventSinkBase();
  void *sinkData[2];
};

class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  volatile long refCount;
};
template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() throw() : ptr(0) {}
  ~BSTSmartPointer() throw() {
    T *object = ptr;
    if (object) {
      if (_InterlockedDecrement(&object->refCount) == 0)
        delete object;
    }
  }
  operator T *() const throw() { return ptr; }
  T *ptr;
};

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual void NotifyAnimationGraphImpl();
  virtual void EventSuccessfullyProcessed();
  virtual void ModifyInitialAnimationStateImpl();
  virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager> &arspGraphManager) const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkBase, public IAnimationGraphManagerHolder {};
class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
class ScrapHeap;
class BSScrapArrayAllocator {
public:
  ScrapHeap* heap;
  void *data;
  unsigned int capacity;
  BSScrapArrayAllocator() throw() : heap(0), data(0), capacity(0) {}
  void Deallocate() throw();
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() { BSTArrayBase_ctor(this); }
  ~BSScrapArray() throw() {
    T *items = static_cast<T *>(data);
    if (items) {
      unsigned int count = size;
      if (count != 0) {
        unsigned long long n = count;
        do {
          items->~T();
          ++items;
          --n;
        } while (n != 0);
      }
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned int i) throw() { return static_cast<T *>(data)[i]; }
};

namespace AnimationSystemUtils {
struct UtilsClipData {
  ~UtilsClipData() throw();
  char clipData[0x18];
  float fLocalTime;
  char pad1c[4];
};
template <class F> struct VisithkbGraphFunctor {
  F &functor;
};
bool SumAnimationDataToTime(const BSScrapArray<UtilsClipData> &arClipData, float afTime, NiPoint3 &arTranslate,
                            NiQuaternion &arRotation) throw();
} // namespace AnimationSystemUtils

namespace {
struct GetAnimTimeFunctor {
  const BSFixedString &animName;
  BSScrapArray<AnimationSystemUtils::UtilsClipData> &clipData;
};
} // namespace

extern void BSAnimationGraphManager_VisitActiveGraph_GetAnimTimeFunctor(const BSAnimationGraphManager *self,
                          const AnimationSystemUtils::VisithkbGraphFunctor<GetAnimTimeFunctor> &arFunctorC) throw();

struct CharacterData {
  char pad[0x108];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
  char pad10c[0x128 - 0x10c];
  BSFixedString strAnimName;
};

class BGSSynchronizedAnimationInstance {
public:
  bool GetAnimTransformForCharacter(CharacterData *apCharData, NiTransform &arAnimTransform, float &afAnimTime) const;
};

// src: PC_PDB_2019 0x14080e450
bool BGSSynchronizedAnimationInstance::GetAnimTransformForCharacter(CharacterData *apCharData,
                                                                     NiTransform &arAnimTransform,
                                                                     float &afAnimTime) const {
  bool bresult = false;
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(apCharData->hRef, spref);
  if (spref) {
    Actor *pactor = spref->cFormType == 0x41 ? static_cast<Actor *>(spref.m_pObject) : 0;
    if (pactor) {
      BSScrapArray<AnimationSystemUtils::UtilsClipData> allClipData;
      BSTSmartPointer<BSAnimationGraphManager> spgraphManager;
      pactor->GetAnimationGraphManagerImpl(spgraphManager);
      if (spgraphManager) {
        GetAnimTimeFunctor getTimeFunc = {apCharData->strAnimName, allClipData};
        AnimationSystemUtils::VisithkbGraphFunctor<GetAnimTimeFunctor> myhkbVisitor = {getTimeFunc};
        BSAnimationGraphManager_VisitActiveGraph_GetAnimTimeFunctor(spgraphManager, myhkbVisitor);
        if (allClipData.size == 1 && apCharData->strAnimName.QLength()) {
          NiQuaternion animTotalRotationQ;
          AnimationSystemUtils::SumAnimationDataToTime(allClipData, allClipData[0].fLocalTime,
                                                       arAnimTransform.m_Translate, animTotalRotationQ);
          animTotalRotationQ.ToRotation(arAnimTransform.m_Rotate);
          arAnimTransform.m_fScale = 1.0f;
          afAnimTime = allClipData[0].fLocalTime;
          bresult = true;
        } else {
          arAnimTransform.MakeIdentity();
        }
      }
    }
  }
  return bresult;
}
}   // namespace ns_BGSSynchronizedAnimationInstance_GetAnimTransformForCharacter

// @f4 0x140810500  shared/animation/BGSSynchronizedAnimationManager.cpp:1760
namespace ns_BGSSynchronizedAnimationManager_ctor {
class BGSSynchronizedAnimationManager;
extern BGSSynchronizedAnimationManager* BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
template<class T>class BSTSingletonSDMOpStaticBuffer {};
template<class T,class Buffer>class BSTSDMTraits {public:typedef T value_type;};
template<class Traits>class BSTSingletonSDMBase:public Traits,public BSTSingletonSDMOpStaticBuffer<typename Traits::value_type> {};
template<class T,template<class>class Op>class BSTSingletonSDM:public BSTSingletonSDMBase<BSTSDMTraits<T,Op<T> > > {
public:BSTSingletonSDM(){BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager=static_cast<T*>(this);}
};
struct AnimationDataSetupEvent;struct AnimationDataCleanupEvent;
template<class E>class BSTEventSource {
public:unsigned char eventSourceState[88];void RegisterSink(BSTEventSink<E>*);
};
class BSTGlobalEvent {
public:
    class KillSDMEventSource {};
    template<class E>class EventSource {
    public:EventSource(KillSDMEventSource*);unsigned char eventHeader[16];BSTEventSource<E> source;
    };
    unsigned char globalState[16];KillSDMEventSource killSource;
};
template<>class BSTGlobalEvent::EventSource<AnimationDataCleanupEvent> {
public:EventSource(void*);unsigned char eventHeader[16];BSTEventSource<AnimationDataCleanupEvent> source;
};
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
extern BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent[],BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent[];
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
template<class Allocator>class ArrayAllocatorInit:public Allocator {public:ArrayAllocatorInit(){BSTArrayHeapAllocator_ctor(this);}};
class ArrayCountInit:public BSTArrayBase {public:ArrayCountInit(){BSTArrayBase_ctor(this);}};
template<class T,class Allocator>class BSTArray:public ArrayAllocatorInit<Allocator>,public ArrayCountInit {};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;};
class BSReadWriteLock {public:unsigned int uiWriterThread;volatile unsigned int uiLock;BSReadWriteLock();};
class InitializedSpinLock:public BSSpinLock {public:InitializedSpinLock(){owningThread=0;lockCount=0;}};
class BGSSynchronizedAnimationManager:public BSTSingletonSDM<BGSSynchronizedAnimationManager,BSTSingletonSDMOpStaticBuffer>,public BSTEventSink<AnimationDataSetupEvent>,public BSTEventSink<AnimationDataCleanupEvent> {
public:
    virtual ~BGSSynchronizedAnimationManager();
    BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance>,BSTArrayHeapAllocator> CurrentSynchAnimA;
    BSReadWriteLock SynchAnimALock;int AtomicSyncLock;InitializedSpinLock InternalsLock;
    BGSSynchronizedAnimationManager();
};
// src: PC_PDB_2019 0x140810500
BGSSynchronizedAnimationManager::BGSSynchronizedAnimationManager() {
    BSTGlobalEvent::EventSource<AnimationDataSetupEvent>* setup=BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
    if(!setup) {
        setup=new(BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent)BSTGlobalEvent::EventSource<AnimationDataSetupEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->killSource);
        BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent=setup;
    }
    setup->source.RegisterSink(this);
    BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>* cleanup=BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
    if(!cleanup) {
        cleanup=new(BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent)BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->killSource);
        BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent=cleanup;
    }
    cleanup->source.RegisterSink(this);
}
}   // namespace ns_BGSSynchronizedAnimationManager_ctor

// @f4 0x140810600  shared/animation/BGSSynchronizedAnimationManager.cpp:1953
namespace ns_BGSSynchronizedAnimationManager_dtor {
struct AnimationDataSetupEvent;
struct AnimationDataCleanupEvent;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() {};
};
extern char *BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent, *BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
extern void BSTEventSource_AnimationDataSetupEvent_UnregisterSink(void *, void *), BSTEventSource_AnimationDataCleanupEvent_UnregisterSink(void *, void *);
extern void BSTArrayBase_dtor(BSTArrayBase *),
    BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
struct BGSSynchronizedAnimationInstance {
  virtual ~BGSSynchronizedAnimationInstance();
  volatile long refs;
  void Release() {
    if (!_InterlockedDecrement(&refs))
      delete this;
  }
};
struct InstancePtr {
  BGSSynchronizedAnimationInstance *ptr;
  void Reset() {
    BGSSynchronizedAnimationInstance *old = ptr;
    if (old) {
      ptr = 0;
      old->Release();
    }
  }
  ~InstancePtr() {
    BGSSynchronizedAnimationInstance *old = ptr;
    if (old)
      old->Release();
  }
};
struct IteratorBase {
  ~IteratorBase() {}
};
struct ArrayIterator : IteratorBase {
  InstancePtr *p;
  InstancePtr &operator*() const { return *p; }
  bool operator!=(const ArrayIterator &other) const { return p != other.p; }
  void operator++() { ++p; }
  explicit ArrayIterator(InstancePtr *q) : p(q) {}
};
struct Instances : BSTArrayHeapAllocator, BSTArrayBase {
  ArrayIterator begin() {
    InstancePtr *p = 0;
    if (size)
      p = static_cast<InstancePtr *>(data);
    return ArrayIterator(p);
  }
  ArrayIterator end() {
    return ArrayIterator(!size ? 0 : static_cast<InstancePtr *>(data) + size);
  }
  ~Instances() {
    Clear();
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  void Clear() {
    InstancePtr *p = static_cast<InstancePtr *>(data);
    if (p) {
      if (size) {
        size_t n = size;
        do {
          p->~InstancePtr();
          ++p;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
  }
};
extern Instances DeferredSceneRemovalA;
extern void BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData(const SubgraphIdentifier &, SyncData *const &);
struct SyncEntry {
  SubgraphIdentifier key;
  SyncData *value;
  SyncEntry *next;
};
struct Scene {
  char arena[0x40];
  char table[40];
};
extern void BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager(void *), BSTObjectArena_Clear_BSFixedString(void *, bool);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *),
    MemoryManager_Deallocate(void *, void *, bool);
inline void freeStorage(void *p) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
}
struct SceneEntry {
  unsigned __int64 key;
  Scene *value;
  SceneEntry *next;
};
extern unsigned SyncAnimData_uiSize, SyncAnimData_uiFree, SyncAnimData_uiLastFree, SyncDataA_uiSize;
struct FreeSlots {
  unsigned count, index;
};
extern FreeSlots SyncDataA_uiFree;
extern SyncEntry *SyncAnimData_pTable;
extern SceneEntry *SyncDataA_pTable;
class BGSSynchronizedAnimationManager;
extern BGSSynchronizedAnimationManager *BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
struct Singleton {
  ~Singleton() { BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager = 0; }
};
class BGSSynchronizedAnimationManager
    : public Singleton,
      public BSTEventSink<AnimationDataSetupEvent>,
      public BSTEventSink<AnimationDataCleanupEvent> {
public:
  void *singleton;
  Instances CurrentSynchAnimA;
  virtual ~BGSSynchronizedAnimationManager();
};
// src: PC_PDB_2019 0x140810600
BGSSynchronizedAnimationManager::~BGSSynchronizedAnimationManager() {
  if (BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent)
    BSTEventSource_AnimationDataSetupEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent + 16,
                  static_cast<BSTEventSink<AnimationDataSetupEvent> *>(this));
  if (BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent)
    BSTEventSource_AnimationDataCleanupEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent + 16,
                  static_cast<BSTEventSink<AnimationDataCleanupEvent> *>(this));
  for (auto &p : CurrentSynchAnimA)
    p.Reset();
  CurrentSynchAnimA.Clear();
  DeferredSceneRemovalA.Clear();
  SyncEntry *sync = SyncAnimData_pTable;
  if (sync) {
    for (unsigned n = SyncAnimData_uiSize; n; ++sync) {
      --n;
      if (sync->next) {
        BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData(sync->key, sync->value);
        sync->next = 0;
      }
    }
  } else
    SyncAnimData_uiSize = 0;
  SyncAnimData_uiFree = SyncAnimData_uiSize;
  SyncAnimData_uiLastFree = SyncAnimData_uiSize;
  SceneEntry *entry = SyncDataA_pTable;
  if (entry) {
    for (unsigned n = SyncDataA_uiSize; n; ++entry) {
      --n;
      if (entry->next) {
        Scene *scene = entry->value;
        if (scene) {
          BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager(scene->table);
          BSTObjectArena_Clear_BSFixedString(scene, true);
          freeStorage(scene);
        }
        entry->next = 0;
      }
    }
    freeStorage(SyncDataA_pTable);
    SyncDataA_pTable = 0;
  }
  SyncDataA_uiSize = 0;
  SyncDataA_uiFree.count = SyncDataA_uiFree.index = 0;
}
}   // namespace ns_BGSSynchronizedAnimationManager_dtor

// @f4 0x140811540  shared/animation/BGSSynchronizedAnimationManager.cpp:2222
namespace ns_BGSSynchronizedAnimationManager_IsSynchronizedEvent {
class BSFixedString
{
public:
    ~BSFixedString();

private:
    const char* value;
};


struct BGSBehaviorRootData
{
    BSFixedString behavior;
    BSFixedString root;
    SubgraphIdentifier identifier;
    bool hasDependencies;
};

class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

// The common array header leaves the out-of-line base lifecycle and reserve undeclared.
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);
extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
    unsigned int count, unsigned int elementSize);

template <class T> class BSScrapArray : private BSScrapArrayAllocator, private BSTArrayBase
{
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }

    ~BSScrapArray()
    {
        if (data) {
            if (size) {
                T* items = static_cast<T*>(data);
                size_t count = size;
                do {
                    items->~T();
                    ++items;
                } while (--count);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    bool InitialReserve(unsigned int count)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        return BSTArrayBase_InitialReserve(this, allocator, count, sizeof(T));
    }

    unsigned int GetSize() const { return size; }
    const T* GetData() const { return static_cast<const T*>(data); }
};

static_assert(sizeof(BGSBehaviorRootData) == 0x20, "Behavior root layout");
static_assert(sizeof(BSScrapArray<BGSBehaviorRootData>) == 0x20, "Scrap array layout");

class TESObjectREFR
{
public:
    bool GetBehaviorRootData(bool firstPerson, BSScrapArray<BGSBehaviorRootData>& roots) const
    {
        return vtable->getBehaviorRootData(this, firstPerson, roots);
    }

private:
    struct PrimaryVTable
    {
        void (*otherMethods[0x4b8 / sizeof(void*)])();
        bool (*getBehaviorRootData)(const TESObjectREFR*, bool, BSScrapArray<BGSBehaviorRootData>&);
    };
    const PrimaryVTable* vtable;
};

extern "C" __declspec(thread) unsigned int etMemContextS;

enum MemoryContext { kSynchronizedAnimationContext = 0x73 };

class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(unsigned int context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS = previous;
    }

private:
    unsigned int previous;
};

bool IsSyncEvent(const SubgraphIdentifier& identifier, const BSFixedString& event);

class BGSSynchronizedAnimationManager
{
public:
    bool IsSynchronizedEvent(TESObjectREFR* reference, const BSFixedString& event);
};

// src: PC_PDB_2019 0x140811540
bool BGSSynchronizedAnimationManager::IsSynchronizedEvent(TESObjectREFR* apRef, const BSFixedString& arEventName)
{
    ScopedMemoryContext context(kSynchronizedAnimationContext);
    bool synchronized = false;
    if (apRef) {
        BSScrapArray<BGSBehaviorRootData> behaviorRootA;
        behaviorRootA.InitialReserve(5);
        apRef->GetBehaviorRootData(false, behaviorRootA);
        for (unsigned int i = 0; i < behaviorRootA.GetSize() && !synchronized; ++i) {
            const BGSBehaviorRootData* data = behaviorRootA.GetData();
            const SubgraphIdentifier BGSBehaviorRootData::* member = &BGSBehaviorRootData::identifier;
            synchronized = IsSyncEvent(data[i].*member, arEventName);
        }
    }
    return synchronized;
}
}   // namespace ns_BGSSynchronizedAnimationManager_IsSynchronizedEvent
