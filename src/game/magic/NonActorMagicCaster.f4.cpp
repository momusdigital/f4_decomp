// Functions of game/magic/NonActorMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "BSTSingletonSDM.h"
#include "shared/BSTArrayIteratorBase.h"
#include "TESForm.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/HandleManager.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "BSHandleRefObject.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BaseExtraList.h"
#include "types/MagicCaster.h"
#include "types/ExtraMagicCaster.h"
#include "types/NonActorMagicCaster.h"

// @f4 0x140c77730  game/magic/NonActorMagicCaster.cpp:83
namespace ns_NonActorMagicCaster_Manager_Add {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern BSSpinLock ListDataLock;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Source;
struct Key
{
    void* value;
};

Key* TESObjectREFR_GetHandle(Source* source, Key* out) throw();
void AddUnique_BSPointerHandle_TESObjectREFR(void* table, Key* key) throw();

struct Manager
{
    void NonActorMagicCaster_Manager_Add(Source* source);

    void* vtable;       // 0x00
    char table[8];      // 0x08
};

void Manager::NonActorMagicCaster_Manager_Add(Source* source)
{
    ScopedMemoryContext scope(0x5c);
    if (source)
    {
        ListDataLock.Lock();
        Key key;
        AddUnique_BSPointerHandle_TESObjectREFR(table, TESObjectREFR_GetHandle(source, &key));
        ListDataLock.Unlock();
    }
}
}   // namespace ns_NonActorMagicCaster_Manager_Add

// @f4 0x140c777e0  game/magic/NonActorMagicCaster.cpp:99
namespace ns_NonActorMagicCaster_Manager_Remove {

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;   // src: reasoned (short name for the PDB handle type)

// the thread's memory-context word (.tls offset 0x9c0); the symbol map has no name for it
extern __declspec(thread) uint32_t etMemContextS;
// the managers' lock; the symbol map has no name for it
extern BSSpinLock ListDataLock;

// TESObjectREFR::GetHandle, written as its address with this first and the returned handle's slot second
void* TESObjectREFR_GetHandle(TESObjectREFR* ref, ObjectRefHandle* out);

// sets the thread's memory context for a scope and puts the old one back at exit
struct MemoryContextScope {   // src: reasoned (save/set/restore of the context word)
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

template <class Traits> struct BSTSingletonSDMBase;
template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : BSTSDMTraits<T, Op>, Op {};

template <class T>
struct BSTArrayIterator : BSTArrayIteratorBase {   // src: reasoned (iterator of the engine's array)
    explicit BSTArrayIterator(T* p) : ptr(p) {}
    bool operator!=(const BSTArrayIterator& other) const { return ptr != other.ptr; }
    T& operator*() const { return *ptr; }
    BSTArrayIterator& operator++() { ++ptr; return *this; }
    T* ptr;
};
template <class T, class A>
inline BSTArrayIterator<T> ArrayBegin(BSTArray<T, A>& a)   // src: reasoned (the array's begin)
{
    T* first = 0;
    if (a.size) first = static_cast<T*>(a.data);
    return BSTArrayIterator<T>(first);
}
template <class T, class A>
inline BSTArrayIterator<T> ArrayEnd(BSTArray<T, A>& a)   // src: reasoned (the array's end)
{
    T* last;
    if (!a.size) last = 0; else last = static_cast<T*>(a.data) + a.size;
    return BSTArrayIterator<T>(last);
}
// src: PC_PDB_2019 NonActorMagicCaster (only the nested Manager is needed here)
class NonActorMagicCaster {
public:
    // src: PC_PDB_2019 NonActorMagicCaster::Manager (32 bytes: listData at 8)
    class Manager : public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer> {
    public:
        void Remove(TESObjectREFR* apCaster);

        BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> listData;
    };
};

void NonActorMagicCaster::Manager::Remove(TESObjectREFR* apCaster)
{
    MemoryContextScope context(0x5c);
    ObjectRefHandle hcaster;
    if (apCaster) {
        BSAutoLock<BSSpinLock> lock(ListDataLock);
        TESObjectREFR_GetHandle(apCaster, &hcaster);
        BSTArrayIterator<ObjectRefHandle> it = ArrayBegin(listData);
        int notFound = 1;   // src: reasoned (still looking for the handle); Q14: a 32-bit flag, compared with 1
        for (; it != ArrayEnd(listData) && notFound == 1; ++it)
            notFound = (*it).iBits != hcaster.iBits;
    }
}
}   // namespace ns_NonActorMagicCaster_Manager_Remove

// @f4 0x140c77900  game/magic/NonActorMagicCaster.cpp:125
namespace ns_NonActorMagicCaster_Manager_Update {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
};

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  char formState[8];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool GetFlag(unsigned int bit) const { return ((formFlags >> bit) & 1) != 0; }
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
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
  operator T *() const { return m_pObject; }
  bool operator!=(T *p) const { return m_pObject != p; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static inline bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                                     NiPointer<T> &spSmartPointerOut);
};

template <class T, class M>
inline bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.m_pObject->uiRefCount) >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}

  T &operator*() const { return *current; }
  T *operator->() const { return current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const { return current != other.current; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> iterator;
  bool empty() const { return size == 0; }
  iterator begin() {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(data);
    return iterator(first);
  }
  iterator end() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(data) + size;
    return iterator(last);
  }
};

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};

namespace BSJobs {
class JobList {
public:
  void AddJob(void (*aFunction)(void *), void *apData, const char *apName);
};
} // namespace BSJobs

class TaskQueueInterface {
public:
  void QueueNonActorMagicCasterUpdate(TESObjectREFR &arCaster, float aDelta);
};

extern bool TESObjectREFR_GetRefPersists(const TESObjectREFR *self);
extern bool TESObjectREFR_IsCellAttached(const TESObjectREFR *self);
extern void UpdateNonActorMagicCasterJob(void *apData);
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern float appTimer_fDelta;
extern BSSpinLock ListDataLock;

template <class T, class S> class BSTSingletonSDM { bool bInit; };
class BSTSingletonSDMOpStaticBuffer;

class NonActorMagicCaster {
public:
  class Manager : public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer> {
  public:
    void Update(float aDelta, BSJobs::JobList *apJobList);
    BSTArray<BSPointerHandle<TESObjectREFR> > listData;
  };
};

struct CasterUpdater {
  BSJobs::JobList *&rpJobList;
  float &rfSecondsElapsed;
  __forceinline CasterUpdater(BSJobs::JobList *&apJobList, float &afSecondsElapsed)
      : rpJobList(apJobList), rfSecondsElapsed(afSecondsElapsed) {}
  __forceinline void operator()(BSPointerHandle<TESObjectREFR> &aHandle) {
    NiPointer<TESObjectREFR> spCaster;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aHandle, spCaster);
    if (spCaster != 0) {
      if ((!spCaster->GetFlag(5) || TESObjectREFR_GetRefPersists(spCaster)) && TESObjectREFR_IsCellAttached(spCaster)) {
        if (rpJobList)
          rpJobList->AddJob(UpdateNonActorMagicCasterJob, reinterpret_cast<void *>(static_cast<unsigned __int64>(aHandle.iBits)), 0);
        else
          TaskQueueInterface_pInstance->QueueNonActorMagicCasterUpdate(*spCaster, rfSecondsElapsed);
      }
    }
  }
};

// src: PC_PDB_2019 0x140c77900
void NonActorMagicCaster::Manager::Update(float aDelta, BSJobs::JobList *apJobList) {
  float secondsElapsed = 0.0f;
  if (!listData.empty()) {
    // Q14: the store through a reference keeps the clamped value a single store into secondsElapsed's slot
    float &rOut = secondsElapsed;
    rOut = aDelta > 0.0f ? aDelta : appTimer_fDelta;
    MemoryContext context(0x5c);
    BSAutoLock<BSSpinLock> locker(ListDataLock);
    CasterUpdater update(apJobList, secondsElapsed);
    bool bContinue = true;
    for (BSTArray<BSPointerHandle<TESObjectREFR> >::iterator it = listData.begin(); bContinue && it != listData.end(); ++it)
      update(*it);
  }
}
}   // namespace ns_NonActorMagicCaster_Manager_Update

// @f4 0x140c77b50  game/magic/NonActorMagicCaster.cpp:52
namespace ns_UpdateNonActorMagicCasterJob {

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};



// A BSTArray of event sinks on the heap allocator.
struct Unknown_SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};



class TESBoundObject;


struct BSActiveGraphIfInactiveEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class BGSInventoryList;
class ExtraDataList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};




// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    // TESObjectREFR::IsCellAttached.  src: PC_PDB_2019 0x1403f4d70
    bool TESObjectREFR_IsCellAttached() const;

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}






// Extra data attached to a reference.  src: PC_PDB_2019 ExtraDataList
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    // src: PC_PDB_2019 0x1400436a0 (ExtraDataList::GetByType)
    BSExtraData* GetByType(unsigned char aeType)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(ExtraRWLock);
        return ExtraData.GetExtraData(aeType);
    }

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};




// The time step of the caster update.
extern float appTimer_fDelta;

// `anonymous namespace'::UpdateNonActorMagicCasterJob.  src: PC_PDB_2019 0x140c77b50
void UpdateNonActorMagicCasterJob(void* apData);

// Updates the magic caster of the reference whose handle is the job's data, if the reference is loaded.
// src: PC_PDB_2019 0x140c77b50 (`anonymous namespace'::UpdateNonActorMagicCasterJob)
void UpdateNonActorMagicCasterJob(void* apData)
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hcasterRef;
    hcasterRef.iBits = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(apData));
    NiPointer<TESObjectREFR> spcasterRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hcasterRef, spcasterRef);
    if (spcasterRef) {
        NonActorMagicCaster* pcaster = static_cast<NonActorMagicCaster*>(spcasterRef->spExtraList->GetByType(0x31));
        if (pcaster && spcasterRef->TESObjectREFR_IsCellAttached()) {
            pcaster->Update(appTimer_fDelta);
        }
    }
}
}   // namespace ns_UpdateNonActorMagicCasterJob

// @f4 0x140c77c70  game/magic/NonActorMagicCaster.cpp:133
namespace ns_NonActorMagicCaster_lambda_ada12217_operator_call {

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class TESFileArray;
class TESForm : public BaseFormComponent
{
public:
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    TESFileArray* SourceFiles;                // +08 TESFileContainer in the pdb
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it (0x14000ab60).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

namespace BSJobs
{
    class JobList
    {
    public:
        void AddJob(void (*)(void*), void*, const char*);
    };
}

class TaskQueueInterface
{
public:
    void QueueNonActorMagicCasterUpdate(TESObjectREFR&, float);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;
bool TESObjectREFR_GetRefPersists(TESObjectREFR*);  // TESObjectREFR::GetPersistFlagValue
bool TESObjectREFR_IsCellAttached(TESObjectREFR*);  // TESObjectREFR::IsCellAttached
void UpdateNonActorMagicCasterJob(void*);

namespace BSContainer
{
    enum ForEachResult { Stop, Continue };
}

// Capture names inferred from NonActorMagicCaster::Manager::Update.
struct lambda_ada1221760370fee7fc2d726353515a2
{
    BSJobs::JobList*& jobList;
    float& deltaTime;
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR>& arhItem, bool& aRemove) const;
};

// src: PC_PDB_2019 0x140c77c70
BSContainer::ForEachResult lambda_ada1221760370fee7fc2d726353515a2::operator()(
    BSPointerHandle<TESObjectREFR>& arhItem, bool& aRemove) const
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arhItem, spref);
    TESObjectREFR* ref = spref.m_pObject;
    if (ref && (!ref->IsDeleted() || TESObjectREFR_GetRefPersists(ref)) && TESObjectREFR_IsCellAttached(ref))
    {
        if (jobList)
            jobList->AddJob(UpdateNonActorMagicCasterJob, reinterpret_cast<void*>(uintptr_t(arhItem.iHandle)), 0);
        else
            TaskQueueInterface_pInstance->QueueNonActorMagicCasterUpdate(*ref, deltaTime);
    }
    return BSContainer::Continue;
}
}   // namespace ns_NonActorMagicCaster_lambda_ada12217_operator_call

// @f4 0x140c780d0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_78559810 {

// src: PC_PDB_2019 0x140c780d0
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;  // src: reasoned name for the packed handle value
};


// src: PC_PDB_2019 0x140c780d0
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

// src: reasoned name for the callback's traversal result
enum RemoveResult {
    Stop,
    Keep
};

// src: reasoned name for the callback that stops at a matching reference
struct StopAtReference {
    const ReferenceHandle& target;

    RemoveResult operator()(const ReferenceHandle& handle) const
    {
        return handle.value == target.value ? Stop : Keep;
    }
};

// src: PC_PDB_2019 0x140c780d0
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item = nullptr) : item(item) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    T* item;  // src: reasoned name for the current element
};

// src: PC_PDB_2019 0x140c780d0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        BSTArrayIterator<T> first(size == 0 ? nullptr : static_cast<T*>(this->data));
        return first;
    }

    BSTArrayIterator<T> end()
    {
        BSTArrayIterator<T> last(size == 0 ? nullptr : static_cast<T*>(this->data) + size);
        return last;
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x140c780d0
template <>
template <>
void BSTArray<ReferenceHandle, BSTArrayHeapAllocator>::ConditionalRemove(
    const StopAtReference& aFunctor, bool /* abRemoveFast */)
{
    auto it = begin();
    RemoveResult result = Keep;
    for (; it != end() && result == Keep; ++it) {
        result = aFunctor(*it);
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_78559810
