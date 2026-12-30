// Functions of game/ai/detection/ActorKnowledge in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <new>
#include "shared/BSTIteratorBase.h"
#include "Actor.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "shared/RefObject.h"
#include "types/DetectionListener.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x140f5d220  game/ai/detection/ActorKnowledge.cpp:29
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ActorKnowledge_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

struct DetectionState;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&ms_uiObjects)); }
    virtual ~NiRefObject();
protected:
    virtual void DeleteThis();
public:
    static unsigned int ms_uiObjects;
    unsigned int m_uiRefCount;
    unsigned char pad_000c[4];
};

struct ActorHandle {
    unsigned int iBits;
    ActorHandle() : iBits(0) {}
};

template <class T>
struct NiPointer {
    T* ptr;
    NiPointer() : ptr(0) {}
};

struct BSSpinLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    BSSpinLock() : owningThread(0), lockCount(0) {}
};

enum FIGHT_REACTION {
    FIGHT_REACTION_NEUTRAL = 4
};

typedef float AITimeStamp;

class DetectionListenerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

class ActorKnowledge : public NiRefObject {
public:
    ActorKnowledge();
    virtual ~ActorKnowledge();

    ActorHandle hOwner;
    ActorHandle hTarget;
    FIGHT_REACTION eFactionFightReaction;
    AITimeStamp fShouldAttackTargetTimeStamp;
    float fDamagePerSecond;
    NiPointer<DetectionState> spDetectionState;
    DetectionListenerArray ListenerArray;
    int iFlags;
    AITimeStamp fDetectionQueuedTimeStamp;
    BSSpinLock Lock;
};

// src: PC_PDB_2019 0x140f5d220
ActorKnowledge::ActorKnowledge()
    : hOwner()
    , hTarget()
    , eFactionFightReaction(FIGHT_REACTION_NEUTRAL)
    , fShouldAttackTargetTimeStamp(-FLT_MAX)
    , fDamagePerSecond(-FLT_MAX)
    , spDetectionState()
    , ListenerArray()
    , iFlags(0)
    , fDetectionQueuedTimeStamp(-FLT_MAX)
    , Lock()
{
}
}   // namespace ns_ActorKnowledge_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f5d2b0  game/ai/detection/ActorKnowledge.cpp:33
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ActorKnowledge_ctor_Actor {
#define BSTARRAY_SPECIAL_MEMBERS

// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};


extern long NiRefObject_ms_uiObjects;   // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    long m_uiRefCount;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

class Actor;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }
    Handle kHandle;
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the null handle


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class Actor
{
public:
    char cUnk00[0x28];
    unsigned int uiRefCount;   // +0x28: BSHandleRefObject's count, the handle index above its low ten bits
};

// A handle for an object: the null handle for an object that is being destroyed (no references left).
inline BSPointerHandle<Actor> MakeActorHandle(Actor* apActor)
{
    if (apActor && !(apActor->uiRefCount & 0x3FF))
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

struct ActorKnowledgeEntry;

class DetectionState;
class ActorKnowledge : public NiRefObject
{
public:
    ActorKnowledge(Actor* apActor, Actor* apTarget);

    BSPointerHandle<Actor> hActor;          // +0x10
    BSPointerHandle<Actor> hTarget;         // +0x14
    unsigned int uiUnk18;
    float fUnk1C;
    float fUnk20;
    DetectionState* pUnk28;
    BSTArray<ActorKnowledgeEntry*, BSTArrayHeapAllocator> kEntries;   // +0x30
    unsigned int uiUnk48;
    float fUnk4C;
    InitializedSpinLock kLock;              // +0x50
};

// src: PC_PDB_2019 0x140f5d2b0
ActorKnowledge::ActorKnowledge(Actor* apOwner, Actor* apTarget) :
    uiUnk18(4),
    fUnk1C(-FLT_MAX),
    fUnk20(-FLT_MAX),
    pUnk28(0),
    uiUnk48(0),
    fUnk4C(-FLT_MAX)
{
    hActor = MakeActorHandle(apOwner);
    hTarget = MakeActorHandle(apTarget);
}
}   // namespace ns_ActorKnowledge_ctor_Actor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f5d3b0  game/ai/detection/ActorKnowledge.cpp:42
namespace ns_ActorKnowledge_AddDetectionListener {
class ActorKnowledge;

// The current AI time (bss, runtime-initialized)
extern float AITimer_fTimer;

// src: PC_PDB_2019 (class AITimeStamp, 4 bytes: fTimeStamp); a private copy for the constructor from a time and
// ElapsedTime, which the shared AITimeStamp.h does not declare yet
class AITimeStamp
{
public:
    AITimeStamp() {}
    AITimeStamp(float afTimeStamp) : fTimeStamp(afTimeStamp) {}
    float ElapsedTime() const { return AITimer_fTimer - fTimeStamp; }   // src: PC_PDB_2019 0x14002a890 (kept copy)

    float fTimeStamp;
};

// src: PC_PDB_2019 (enum DETECTION_PRIORITY; 0 = no detection update, a reasoned name)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NONE = 0
};

// Per-priority detection timings (8-byte entries indexed by DETECTION_PRIORITY): the delay added to the queued request
// time, then the window within which a recent detection run is reused.  src: reasoned names (table at 0x14379b4b0)
struct DetectionPriorityTimes
{
    float fRequestDelay;    // 0x00
    float fUpdateWindow;    // 0x04
};
extern const DetectionPriorityTimes fPriorityThresholds[];


// src: PC_PDB_2019 (DetectionListener : NiRefObject, 16 bytes; vtable 0x142d42200)
class DetectionListener : public NiRefObject
{
public:
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge* apKnowledge) = 0;   // slot 2
    virtual void DetectionListenerAdded(ActorKnowledge* apKnowledge);               // slot 3, 0x140e6c500
    virtual void DetectionListenerRemoved(ActorKnowledge* apKnowledge);             // slot 4, 0x140c5bf30
};

// src: PC_PDB_2019 (DetectionState : NiRefObject, 88 bytes)
class DetectionState : public NiRefObject
{
public:
    NiPoint3 Last360LOSLocation;                // 0x10
    NiPoint3 LastVisibleLocation;               // 0x1c
    NiPoint3 LastDetectedLocation;              // 0x28
    NiPoint3 DetectedEventLocation;             // 0x34
    AITimeStamp fLast360LOSTimeStamp;           // 0x40
    AITimeStamp fLastDetectedTimeStamp;         // 0x44
    AITimeStamp fDetectionRunTimeStamp;         // 0x48
    int DetectionLevel;                         // 0x4c
    uint32_t nDetectionType : 2;                // 0x50
    uint32_t bLOS : 1;
    uint32_t b360LOS : 1;
    uint32_t nLOSLocation : 3;
};

// src: PC_PDB_2019 (DetectionManager, 80 bytes; members used here only)
class DetectionManager
{
    friend class ActorKnowledge;
protected:
    void QueueDetectionRequest(ActorKnowledge* apActorKnowledge, AITimeStamp afTimeStamp);   // 0x140f60810
};

// The DetectionManager singleton (set by DetectionManager::Create 0x140f5fa80; bss, runtime-initialized)
extern DetectionManager* pDetectionManager;

// BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator>::Add<DetectionListener*> (0x140f5e550)
uint32_t BSTArray_Add_DetectionListener(BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>* apArray, DetectionListener* apItem);

// The body of the game's kept copy Find<NiPointer<DetectionListener>,BSTArrayHeapAllocator,DetectionListener*> (0x140f5e850)
template <class T, class Allocator, class U>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const U& arValue)
{
    uint32_t uiIndex = static_cast<uint32_t>(-1);
    for (uint32_t ui = 0; ui < arArray.size && uiIndex == static_cast<uint32_t>(-1); ++ui)
    {
        if (static_cast<const T*>(arArray.data)[ui] == arValue)
            uiIndex = ui;
    }
    return uiIndex;
}

// src: PC_PDB_2019 (ActorKnowledge : NiRefObject, 88 bytes)
class ActorKnowledge : public NiRefObject
{
public:
    void AddDetectionListener(DetectionListener* apListener, DETECTION_PRIORITY aePriority);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwner;                 // 0x10
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;                // 0x14
    int eFactionFightReaction;                                                      // 0x18
    AITimeStamp fShouldAttackTargetTimeStamp;                                       // 0x1c
    float fDamagePerSecond;                                                         // 0x20
    NiPointer<DetectionState> spDetectionState;                                     // 0x28
    BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator> ListenerArray;    // 0x30
    int iFlags;                                                                     // 0x48
    AITimeStamp fDetectionQueuedTimeStamp;                                          // 0x4c
    BSSpinLock Lock;                                                                // 0x50
};

// src: PC_PDB_2019 0x140f5d3b0
void ActorKnowledge::AddDetectionListener(DetectionListener* apListener, DETECTION_PRIORITY aePriority)
{
    apListener->DetectionListenerAdded(this);
    bool bUpdated = false;
    if (aePriority != DETECTION_PRIORITY_NONE)
    {
        DetectionState* pState = spDetectionState;
        if (pState)
        {
            NiPointer<DetectionState> spState(pState);
            const AITimeStamp kRunTime = spState->fDetectionRunTimeStamp;
            if (!(kRunTime.ElapsedTime() >= fPriorityThresholds[aePriority].fUpdateWindow))
            {
                NiPointer<ActorKnowledge> spThis(this);
                aePriority = apListener->DetectionUpdated(spThis);
                bUpdated = true;
                if (aePriority == DETECTION_PRIORITY_NONE)
                {
                    apListener->DetectionListenerRemoved(this);
                    return;
                }
            }
        }
    }

    BSAutoLock<BSSpinLock> kLock(Lock);
    if (Find(ListenerArray, apListener) == static_cast<uint32_t>(-1))
        BSTArray_Add_DetectionListener(&ListenerArray, apListener);
    if (bUpdated)
        pDetectionManager->QueueDetectionRequest(this, AITimeStamp(AITimer_fTimer + fPriorityThresholds[aePriority].fRequestDelay));
    else
        pDetectionManager->QueueDetectionRequest(this, AITimer_fTimer);   // converted by AITimeStamp(float)
}
}   // namespace ns_ActorKnowledge_AddDetectionListener

// @f4 0x140f5d6a0  game/ai/detection/ActorKnowledge.cpp:294
namespace ns_ActorKnowledge_UpdateQueuedDetectionListeners {
class ActorKnowledge {
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    static void UpdateQueuedDetectionListeners();

protected:
    void UpdateDetectionListeners();

public:
    volatile long refCount;   // +0x08
};

struct KnowledgePtr {
    void Release()
    {
        ActorKnowledge* object = ptr;
        if (object) {
            const long count = _InterlockedDecrement(&object->refCount);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }

    ActorKnowledge* ptr;
};

struct KnowledgeArray {
    void Clear()
    {
        KnowledgePtr* items = data;
        if (items) {
            const uint32_t count = size;
            if (count) {
                size_t n = count;
                do {
                    items->Release();
                    ++items;
                } while (--n);
            }
            size = 0;
        }
    }

    KnowledgePtr* data;   // +0x00
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;                  // +0x10
};

extern BSSpinLock ActorKnowledge_QueuedDetectionListenerLock;
extern KnowledgeArray ActorKnowledge_QueuedDetectionListenerArray;

// src: PC_PDB_2019 0x140f5d6a0
// Updates the detection listeners of every queued knowledge, then drops the queue, under the queue lock.
void ActorKnowledge::UpdateQueuedDetectionListeners()
{
    BSAutoLock<BSSpinLock> guard(ActorKnowledge_QueuedDetectionListenerLock);
    for (uint32_t i = 0; i < ActorKnowledge_QueuedDetectionListenerArray.size; ++i) {
        ActorKnowledge_QueuedDetectionListenerArray.data[i].ptr->UpdateDetectionListeners();
    }
    ActorKnowledge_QueuedDetectionListenerArray.Clear();
}
}   // namespace ns_ActorKnowledge_UpdateQueuedDetectionListeners

// @f4 0x140f5d8a0  game/ai/detection/ActorKnowledge.cpp:321
namespace ns_ActorKnowledge_SaveGame {

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  template <class T> void SaveData(const T *apData, unsigned auiSize, unsigned aiUnusuedMetaDataArg = 0) {
    if (auiSize == sizeof(T)) {
      T value = *apData;
      unsigned end = uiBufferPosition + sizeof(T);
      if (end > uiBufferSize)
        ExpandBuffer(end);
      *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = value;
      uiBufferPosition = end;
    } else {
      SaveDataEndian(apData, auiSize, sizeof(T), aiUnusuedMetaDataArg);
    }
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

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
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class AITimeStamp {
public:
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  float fTime;
};

class DetectionState {
public:
  void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
  void IncRefCount();
  void DecRefCount();
};

class ActorKnowledge : public NiRefObject {
public:
  void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwner;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
  char pad18[0x28 - 0x18];
  NiPointer<DetectionState> spDetectionState;
  char pad30[0x48 - 0x30];
  int iFlags;
  AITimeStamp fDetectionQueuedTimeStamp;
};

// src: PC_PDB_2019 0x140f5d8a0
void ActorKnowledge::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
  {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor = hOwner;
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
    apSaveGameBuffer->SaveFormID(spActor, 0);
  }
  {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor = hTarget;
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
    apSaveGameBuffer->SaveFormID(spActor, 0);
  }
  apSaveGameBuffer->SaveData(&iFlags, sizeof(iFlags));
  fDetectionQueuedTimeStamp.SaveGame(apSaveGameBuffer);
  bool bdetectionState = spDetectionState != 0;
  apSaveGameBuffer->SaveData(&bdetectionState, sizeof(bdetectionState));
  if (bdetectionState)
    spDetectionState->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_ActorKnowledge_SaveGame

// @f4 0x140f5db00  game/ai/detection/ActorKnowledge.cpp:84
namespace ns_ActorKnowledge_ForceAddDetectionListener {
// src: reasoned name unknown; kept as the placeholder.
// Appends a counted reference to the object's array while holding its spin lock.

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);   // BSSpinLock::Lock

// Holds a spin lock for its lifetime.
struct AutoLock
{
    AutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};


// A counted pointer: taking a copy adds a reference.
struct Ptr
{
    Ptr(RefObject* object) : object(object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }

    RefObject* object;
};

// A BSTArray of counted pointers.
struct Array
{
    void push_back(RefObject* object)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Ptr));
        if (index != (uint32_t)-1)
            new (&((Ptr*)allocator.data)[index]) Ptr(object);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ActorKnowledge
{
    uint8_t unk00[0x30];
    Array items;
    uint8_t unk48[0x50 - 0x48];
    BSSpinLock lock;

    void ActorKnowledge_ForceAddDetectionListener(RefObject* object);
};

void ActorKnowledge::ActorKnowledge_ForceAddDetectionListener(RefObject* apListener)
{
    AutoLock guard(&lock);
    items.push_back(apListener);
}
}   // namespace ns_ActorKnowledge_ForceAddDetectionListener

// @f4 0x140f5dbc0  game/ai/detection/ActorKnowledge.cpp:104
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ActorKnowledge_UpdateDetectionListeners {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140f5dbc0 (function name, the locals)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

class ActorKnowledge;
class DetectionListener;
class DetectionState;
class DetectionManager;

// src: PDB 1.10.155 (enumeration, the enumerators)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NONE = 0,
    DETECTION_PRIORITY_VERY_LOW = 1,
    DETECTION_PRIORITY_LOW = 2,
    DETECTION_PRIORITY_NORMAL = 3,
    DETECTION_PRIORITY_HIGH = 4,
    DETECTION_PRIORITY_CRITICAL = 5,
    DETECTION_PRIORITY_COUNT = 6
};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum FIGHT_REACTION
{
    FIGHT_REACTION_NEUTRAL = 0,
    FIGHT_REACTION_ENEMY = 1,
    FIGHT_REACTION_ALLY = 2,
    FIGHT_REACTION_FRIEND = 3,
    FIGHT_REACTION_COUNT = 4
};

// src: PDB 1.10.155 (member, the floating-point constructor): a private stand-in because the shared header
// declares the layout only, with no constructor (flag-only under Q5)
class AITimeStamp
{
public:
    AITimeStamp(float afValue) : fTimeStamp(afValue) {}

    float fTimeStamp;
};


// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayConstIterator(const BSTArrayConstIterator& arOther) : pCurrent(arOther.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template, base, the assignment, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    // BSTArray::begin and end build the protected pointer constructor (src: PDB 1.10.155)
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayIterator() : BSTArrayConstIterator<T>(0) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : BSTArrayConstIterator<T>(arOther) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin, end, GetIndex with its
// parameter, RemoveAt with its parameter, RemoveFast, Remove and the member template ConditionalRemove with
// its parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

private:
    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(aWhere.pCurrent - static_cast<T*>(this->QBuffer()));
    }

public:
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere)
    {
        const unsigned int uiIndex = GetIndex(aWhere);
        Remove(uiIndex, 1);
        if (size == 0)
            return BSTArrayIterator<T>(0);
        return BSTArrayIterator<T>(static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    void RemoveFast(unsigned int, unsigned int);
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T>);
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);

    template <class TFunctor>
    void ConditionalRemove(const TFunctor& aFunctor, bool abRemoveFast)
    {
        BSTArrayIterator<T> curr = begin();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        while (curr != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*curr, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    curr = RemoveFast(curr);
                else
                    curr = RemoveAt(curr);
            }
            else
            {
                ++curr;
            }
        }
    }
};

// src: PDB 1.10.155 (base, the destructor, virtual slots 2 to 4)
class DetectionListener : public NiRefObject
{
public:
    virtual ~DetectionListener();
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge* apKnowledge) = 0;
    virtual void DetectionListenerAdded(ActorKnowledge* apKnowledge);
    virtual void DetectionListenerRemoved(ActorKnowledge* apKnowledge);
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call
// operator), because the checker binds only placeholders.
// ListenerArray.ConditionalRemove([&](const NiPointer<DetectionListener>& splistener, bool& abRemove) {
// The function is ActorKnowledge::UpdateDetectionListeners.
class lambda_9a28fc3d2bfe9d49e552d8df59f24232
{
public:
    NiPointer<ActorKnowledge>& spthis;
    bool& binvalid;
    ActorKnowledge* __this;
    DETECTION_PRIORITY& ehighestPriority;

    lambda_9a28fc3d2bfe9d49e552d8df59f24232(NiPointer<ActorKnowledge>& aspthis, bool& abinvalid, ActorKnowledge* athis,
                                            DETECTION_PRIORITY& aehighestPriority)
        : spthis(aspthis), binvalid(abinvalid), __this(athis), ehighestPriority(aehighestPriority)
    {
    }

    BSContainer::ForEachResult operator()(const NiPointer<DetectionListener>& splistener, bool& abRemove) const
    {
        DETECTION_PRIORITY ePriority = splistener->DetectionUpdated(spthis);
        if (ePriority == DETECTION_PRIORITY_NONE || binvalid)
        {
            splistener->DetectionListenerRemoved(spthis);
            abRemove = true;
        }
        else if (ePriority > ehighestPriority)
        {
            ehighestPriority = ePriority;
        }
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (class, base, QFlag with its parameter, the nested enumeration FLAGS and its enumerators,
// the members, the size, 0x58)
class ActorKnowledge : public NiRefObject
{
public:
    enum FLAGS
    {
        INVALID = 1,
        STANDARD_LISTENER = 2,
        SHOULD_ATTACK_TARGET = 4
    };

    bool QFlag(FLAGS aeFlag) const { return (iFlags & aeFlag) != 0; }

protected:
    void UpdateDetectionListeners();

public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwner;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    FIGHT_REACTION eFactionFightReaction;
    AITimeStamp fShouldAttackTargetTimeStamp;
    float fDamagePerSecond;
    uint8_t unknown024[0x4];
    NiPointer<DetectionState> spDetectionState;  // 28
    BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator> ListenerArray;  // 30
    int iFlags;  // 48
    AITimeStamp fDetectionQueuedTimeStamp;
    BSSpinLock Lock;  // 50
};

// src: PDB 1.10.155 (class, QueueDetectionRequest with its parameters)
class DetectionManager
{
public:
    friend class ActorKnowledge;

protected:
    void QueueDetectionRequest(ActorKnowledge* apActorKnowledge, AITimeStamp afTimeStamp);
};

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator set here)
enum MEM_CONTEXT
{
    MC_AI_PROCESS = 0x70
};

// etMemContextS (src: PDB 1.10.155): the thread-local memory context at TLS offset 0x9c0, which the shared
// map does not name here
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (AutoMemContext: saving and restoring the thread's memory context, with their parameters)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
        : iOldMemContext(etMemContextS)
    {
        etMemContextS = memContext;
    }

    ~AutoMemContext()
    {
        etMemContextS = iOldMemContext;
    }

    MEM_CONTEXT iOldMemContext;
};

extern float AITimer_fTimer;

// The per-priority threshold pair read at the priority's index: a global with no name in the shared map, its
// extent the priority count
struct PriorityThresholds
{
    float fMinThreshold;
    float fMaxThreshold;
};

extern PriorityThresholds fPriorityThresholds[DETECTION_PRIORITY_COUNT];
extern DetectionManager* pDetectionManager;

// src: PC_PDB_2019 0x140f5dbc0
void ActorKnowledge::UpdateDetectionListeners()
{
    bool binvalid = false;

    if (ListenerArray.size == 0) return;

    AutoMemContext memContext(MC_AI_PROCESS, false, __FILE__, __LINE__);
    DETECTION_PRIORITY ehighestPriority = DETECTION_PRIORITY_NONE;
    NiPointer<ActorKnowledge> spthis(this);
    binvalid = QFlag(INVALID);
    BSAutoLock<BSSpinLock> lock(Lock);
    ListenerArray.ConditionalRemove(lambda_9a28fc3d2bfe9d49e552d8df59f24232(spthis, binvalid, this, ehighestPriority), false);

    if (ehighestPriority != DETECTION_PRIORITY_NONE)
    {
        pDetectionManager->QueueDetectionRequest(this, AITimeStamp(AITimer_fTimer + fPriorityThresholds[ehighestPriority].fMinThreshold));
    }
}
}   // namespace ns_ActorKnowledge_UpdateDetectionListeners
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140f5de90  game/ai/detection/ActorKnowledge.cpp:265
namespace ns_ActorKnowledge_CalculateFightReaction {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};



class Actor;

enum FIGHT_REACTION
{
    FIGHT_REACTION_NEUTRAL = 0,
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20)
class Actor
{
public:
    FIGHT_REACTION CalculateFactionFightReaction(Actor* apTarget, bool abIgnoreCache) throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (ActorKnowledge, 88 bytes: hOwner at 0x10, hTarget at 0x14, eFactionFightReaction at 0x18)
class ActorKnowledge
{
protected:
    FIGHT_REACTION CalculateFightReaction();

public:
    char cKnowledgeData[0x10];
    BSPointerHandle<Actor> hOwner;          // 0x10
    BSPointerHandle<Actor> hTarget;         // 0x14
    FIGHT_REACTION eFactionFightReaction;   // 0x18
};

// Works out and keeps how the owner reacts to the target in a fight.
// src: PC_PDB_2019 0x140f5de90
FIGHT_REACTION ActorKnowledge::CalculateFightReaction()
{
    NiPointer<Actor> spowner;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hOwner, spowner);
    NiPointer<Actor> sptarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTarget, sptarget);
    eFactionFightReaction = (spowner && sptarget) ? spowner->CalculateFactionFightReaction(sptarget, false) : FIGHT_REACTION_NEUTRAL;
    return eFactionFightReaction;
}
}   // namespace ns_ActorKnowledge_CalculateFightReaction

// @f4 0x140f5df50  game/ai/detection/ActorKnowledge.cpp:275
namespace ns_ActorKnowledge_CalculateDamagePerSecond {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};



class Actor;

enum FIGHT_REACTION
{
    FIGHT_REACTION_NEUTRAL = 0,
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20)
class Actor
{
public:
    FIGHT_REACTION CalculateFactionFightReaction(Actor* apTarget, bool abIgnoreCache) throw();
    float CalculateDamagePerSecond(Actor* apTarget) throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// src: PC_PDB_2019 (ActorKnowledge, 88 bytes: hOwner at 0x10, hTarget at 0x14, eFactionFightReaction at 0x18)
class ActorKnowledge
{
protected:
    FIGHT_REACTION CalculateFightReaction();
    float CalculateDamagePerSecond();

public:
    char cKnowledgeData[0x10];
    BSPointerHandle<Actor> hOwner;          // 0x10
    BSPointerHandle<Actor> hTarget;         // 0x14
    FIGHT_REACTION eFactionFightReaction;   // 0x18
    float fShouldAttackTargetTimeStamp;     // 0x1c AITimeStamp
    float fDamagePerSecond;                 // 0x20
};

// Works out and keeps the owner's damage per second against the target (the lowest float without both actors).
// src: PC_PDB_2019 0x140f5df50
float ActorKnowledge::CalculateDamagePerSecond()
{
    NiPointer<Actor> spowner;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hOwner, spowner);
    NiPointer<Actor> sptarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTarget, sptarget);
    const float fDamage = (spowner && sptarget) ? spowner->CalculateDamagePerSecond(sptarget) : -FLT_MAX;
    fDamagePerSecond = fDamage;
    return fDamage;
}
}   // namespace ns_ActorKnowledge_CalculateDamagePerSecond

// @f4 0x140f5e5c0  bscore/BSTArray.h:614
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_DetectionListener {
#define BSTARRAY_SPECIAL_MEMBERS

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

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        DestructItems(auiIndex, auiCount);
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator curr = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*curr, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    curr = RemoveFast(curr);
                else
                    curr = RemoveAt(curr);
            }
            else
            {
                ++curr;
            }
        }
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
    }
};

class ActorKnowledge;

// src: PC_PDB_2019 (DETECTION_PRIORITY)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NONE = 0
};

// src: PC_PDB_2019 (DetectionListener; vtable 0x142d42200, reference counted)
class DetectionListener : public NiRefObject
{
public:
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge* apKnowledge);   // slot 2
    virtual void DetectionListenerAdded();                                                   // slot 3 (not called here)
    virtual void DetectionListenerRemoved(ActorKnowledge* apKnowledge);         // slot 4
};


// The closure of the lambda in ActorKnowledge::UpdateDetectionListeners (0x140f5dbc0): it asks each listener for its
// priority, keeps the highest, and removes the listeners that are done (or all of them when bclearAll is set).
// src: PC_PDB_2019 (<lambda_9a28fc3d2bfe9d49e552d8df59f24232>; captures in order of use)
struct lambda_9a28fc3d2bfe9d49e552d8df59f24232
{
    BSContainer::ForEachResult operator()(NiPointer<DetectionListener>& aspListener, bool& abShouldDelete) const
    {
        const DETECTION_PRIORITY ePriority = aspListener->DetectionUpdated(spthis);
        if (ePriority == DETECTION_PRIORITY_NONE || bclearAll)
        {
            aspListener->DetectionListenerRemoved(pthis);
            abShouldDelete = true;
        }
        else if (ePriority > eHighestPriority)
        {
            eHighestPriority = ePriority;
        }
        return BSContainer::kContinue;
    }

    NiPointer<ActorKnowledge>& spthis;
    bool& bclearAll;
    ActorKnowledge* const pthis;
    DETECTION_PRIORITY& eHighestPriority;
};

// src: PC_PDB_2019 0x140f5e5c0
template void BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::ConditionalRemove<lambda_9a28fc3d2bfe9d49e552d8df59f24232>(
    const lambda_9a28fc3d2bfe9d49e552d8df59f24232& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_DetectionListener
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
