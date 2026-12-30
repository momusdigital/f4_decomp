// src/f4staging/f4blk_140c70000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x140c77730
namespace f4m_140c77730 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern BSSpinLock DAT_145a6ab30;

struct ScopedMemoryContext_140c77730
{
    explicit ScopedMemoryContext_140c77730(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140c77730() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct Source_140c77730;
struct Key_140c77730
{
    void* value;
};

Key_140c77730* FUN_140411410(Source_140c77730* source, Key_140c77730* out) throw();
void FUN_14021f080(void* table, Key_140c77730* key) throw();

struct Owner_140c77730
{
    void FUN_140c77730(Source_140c77730* source);

    void* vtable;       // 0x00
    char table[8];      // 0x08
};

void Owner_140c77730::FUN_140c77730(Source_140c77730* source)
{
    ScopedMemoryContext_140c77730 scope(0x5c);
    if (source)
    {
        DAT_145a6ab30.Lock();
        Key_140c77730 key;
        FUN_14021f080(table, FUN_140411410(source, &key));
        DAT_145a6ab30.Unlock();
    }
}
}   // namespace f4m_140c77730

// @f4 0x140c777e0
namespace f4m_140c777e0 {
class TESObjectREFR;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;   // src: reasoned (short name for the PDB handle type)

// the thread's memory-context word (.tls offset 0x9c0); the symbol map has no name for it
extern __declspec(thread) uint32_t DAT_146a8c9c0;
// the managers' lock; the symbol map has no name for it
extern BSSpinLock DAT_145a6ab30;

// TESObjectREFR::GetHandle, written as its address with this first and the returned handle's slot second
void* FUN_140411410(TESObjectREFR* ref, ObjectRefHandle* out);

// sets the thread's memory context for a scope and puts the old one back at exit
struct MemoryContextScope {   // src: reasoned (save/set/restore of the context word)
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 BSTSDMTraits / BSTSingletonSDMOpStaticBuffer / BSTSingletonSDMBase / BSTSingletonSDM (empty, size 1)
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Op> struct BSTSDMTraits {};
template <class Traits> struct BSTSingletonSDMBase;
template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : BSTSDMTraits<T, Op>, Op {};
template <class T, template <class> class Op>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > > {};

// an array walk position: an empty base with a user-declared destructor, so the position stays in memory
struct BSTArrayIteratorBase {   // src: reasoned (iterator base of the engine's array); Q14: the user-declared destructor keeps the position in memory
    ~BSTArrayIteratorBase() {}
};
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
        BSAutoLock<BSSpinLock> lock(DAT_145a6ab30);
        FUN_140411410(apCaster, &hcaster);
        BSTArrayIterator<ObjectRefHandle> it = ArrayBegin(listData);
        int notFound = 1;   // src: reasoned (still looking for the handle); Q14: a 32-bit flag, compared with 1
        for (; it != ArrayEnd(listData) && notFound == 1; ++it)
            notFound = (*it).iBits != hcaster.iBits;
    }
}
}   // namespace f4m_140c777e0

// @f4 0x140c77900
namespace f4m_140c77900 {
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

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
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
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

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
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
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

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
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

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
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

extern bool FUN_1403f4da0(const TESObjectREFR *self);
extern bool FUN_1403f4d70(const TESObjectREFR *self);
extern void FUN_140c77b50(void *apData);
extern TaskQueueInterface *DAT_145ac64f0;
extern float DAT_145b5b6d0;
extern BSSpinLock DAT_145a6ab30;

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
      if ((!spCaster->GetFlag(5) || FUN_1403f4da0(spCaster)) && FUN_1403f4d70(spCaster)) {
        if (rpJobList)
          rpJobList->AddJob(FUN_140c77b50, reinterpret_cast<void *>(static_cast<unsigned __int64>(aHandle.iBits)), 0);
        else
          DAT_145ac64f0->QueueNonActorMagicCasterUpdate(*spCaster, rfSecondsElapsed);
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
    rOut = aDelta > 0.0f ? aDelta : DAT_145b5b6d0;
    MemoryContext context(0x5c);
    BSAutoLock<BSSpinLock> locker(DAT_145a6ab30);
    CasterUpdater update(apJobList, secondsElapsed);
    bool bContinue = true;
    for (BSTArray<BSPointerHandle<TESObjectREFR> >::iterator it = listData.begin(); bContinue && it != listData.end(); ++it)
      update(*it);
  }
}
}   // namespace f4m_140c77900

// @f4 0x140c77b50
namespace f4m_140c77b50 {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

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


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A BSTArray of event sinks on the heap allocator.
struct Unknown140c77b50SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    BSSpinLock lock;
    Unknown140c77b50SinkArray sinks;
    Unknown140c77b50SinkArray pendingRegisters;
    Unknown140c77b50SinkArray pendingUnregisters;
    int8_t notifying;
};

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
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
    bool FUN_1403f4d70() const;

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

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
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

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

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
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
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
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock, f4decomp_symbols.json
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// Locks a BSReadWriteLock for reading.  src: PC_PDB_2019 (BSAutoLockReadLockPolicy)
template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// A list of extra data.  src: PC_PDB_2019 BaseExtraList
class BaseExtraList {
public:
    // src: f4decomp_symbols.json (BaseExtraList::GetExtraData)
    BSExtraData* GetExtraData(unsigned char aeType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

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

// Something that casts spells.  src: PC_PDB_2019 MagicCaster (virtuals read from the vtable)
class MagicCaster {
public:
    virtual ~MagicCaster();
    // src: f4decomp_symbols.json (MagicCaster::Update)
    virtual void Update(float afDelta);
};

// A caster kept in a reference's extra data.  src: PC_PDB_2019 ExtraMagicCaster (bases)
class ExtraMagicCaster : public BSExtraData, public MagicCaster {
};

// The caster of a reference that is not an actor.  src: PC_PDB_2019 NonActorMagicCaster (bases)
class NonActorMagicCaster : public ExtraMagicCaster {
};

// The time step of the caster update.
extern float DAT_145b5b6d0;

// `anonymous namespace'::UpdateNonActorMagicCasterJob.  src: PC_PDB_2019 0x140c77b50
void FUN_140c77b50(void* apData);

// Updates the magic caster of the reference whose handle is the job's data, if the reference is loaded.
// src: PC_PDB_2019 0x140c77b50 (`anonymous namespace'::UpdateNonActorMagicCasterJob)
void FUN_140c77b50(void* apData)
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hcasterRef;
    hcasterRef.iBits = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(apData));
    NiPointer<TESObjectREFR> spcasterRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hcasterRef, spcasterRef);
    if (spcasterRef) {
        NonActorMagicCaster* pcaster = static_cast<NonActorMagicCaster*>(spcasterRef->spExtraList->GetByType(0x31));
        if (pcaster && spcasterRef->FUN_1403f4d70()) {
            pcaster->Update(DAT_145b5b6d0);
        }
    }
}
}   // namespace f4m_140c77b50

// @f4 0x140c77c70
namespace f4m_140c77c70 {
class HandleManager;

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};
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
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    void* SourceFiles;                // +08 TESFileContainer in the pdb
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

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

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
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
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

extern TaskQueueInterface* DAT_145ac64f0;
bool FUN_1403f4da0(TESObjectREFR*);  // TESObjectREFR::GetPersistFlagValue
bool FUN_1403f4d70(TESObjectREFR*);  // TESObjectREFR::IsCellAttached
void FUN_140c77b50(void*);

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
    if (ref && (!ref->IsDeleted() || FUN_1403f4da0(ref)) && FUN_1403f4d70(ref))
    {
        if (jobList)
            jobList->AddJob(FUN_140c77b50, reinterpret_cast<void*>(uintptr_t(arhItem.iHandle)), 0);
        else
            DAT_145ac64f0->QueueNonActorMagicCasterUpdate(*ref, deltaTime);
    }
    return BSContainer::Continue;
}
}   // namespace f4m_140c77c70
