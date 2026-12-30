// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "hkbContext.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "BSScrapArray.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/ScrapHeap.h"

// @f4 0x14161c1b0  bsanimation/BShkbAnimationGraph.cpp:1866
namespace ns_BShkbAnimationGraph_PushSpeedContour {
class hkbStateMachine;
struct ContourID;
extern void SubgraphIdentifier_ctor_BSSubGraphDataTypes(ContourID *) throw();
struct ContourID {
  unsigned __int64 value;
  ContourID() { SubgraphIdentifier_ctor_BSSubGraphDataTypes(this); }
};
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_ctor_2(BSFixedString *, const BSFixedString &) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
extern unsigned BSFixedString_QLength(const BSFixedString *) throw();
struct ContourName : BSFixedString {
  ContourName() { BSFixedString_ctor(this); }
  ContourName(const ContourName &rhs) { BSFixedString_ctor_2(this, rhs); }
  ~ContourName() { BSFixedString_dtor(this); }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
protected:
  unsigned capacity : 31;
  unsigned localBuffer : 1;
  union {
    void *heap;
    unsigned char local[N];
  };
  void *buffer() { return localBuffer ? local : heap; }
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *data() { return static_cast<T *>(this->buffer()); }
  T *begin() { return size ? data() : 0; }
  unsigned Add(const T &) throw();
  bool Insert(unsigned, const T &) throw();
  bool Insert(T *position, const T &value) {
    return Insert(static_cast<unsigned>(position - data()), value);
  }
  void Clear() {
    if (data()) {
      unsigned count = size;
      T *first = data();
      for (unsigned i = 0; i < count; ++i)
        first[i].~T();
      size = 0;
    }
  }
};
template <class E> class BSTEventSource {
public:
  void Notify(const E &) throw();
};
class BShkbAnimationGraph {
public:
  struct PushedSpeedContourInfo {
    ContourID stateMachine;
    ContourName name;
    bool active;
    bool operator!=(const PushedSpeedContourInfo &rhs) const {
      return stateMachine.value != rhs.stateMachine.value ||
             name.pData != rhs.name.pData;
    }
    PushedSpeedContourInfo() : active(true) {}
  };
  char graphBase[0xc0];
  BSTEventSource<BSMovementDataChangedEvent> movementEvents;
  char characterState[0x328 - 0xc1];
  BSTArray<PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24>>
      SpeedContourQueueA;
  char graphState[0x3c3 - 0x350];
  bool bIsInLoad;
  void PushSpeedContour(const hkbContext &arContextC,
                        const hkbStateMachine &arStateMachineC);

private:
  bool RemoveStateMachineFromContourQueue(const hkbContext &,
                                          const hkbStateMachine &,
                                          PushedSpeedContourInfo &) throw();
};

// src: PC_PDB_2019 0x14161c1b0
void BShkbAnimationGraph::PushSpeedContour(
    const hkbContext &arContextC, const hkbStateMachine &arStateMachineC) {
  PushedSpeedContourInfo currentContour(SpeedContourQueueA.size
                                            ? SpeedContourQueueA.data()[0]
                                            : PushedSpeedContourInfo());
  PushedSpeedContourInfo contourInfo;
  if (RemoveStateMachineFromContourQueue(arContextC, arStateMachineC,
                                         contourInfo)) {
    if (SpeedContourQueueA.size == 1 && !SpeedContourQueueA.data()[0].active)
      SpeedContourQueueA.Clear();
    if (!SpeedContourQueueA.size)
      SpeedContourQueueA.Add(contourInfo);
    else
      SpeedContourQueueA.Insert(SpeedContourQueueA.begin(), contourInfo);
    if (!currentContour.stateMachine.value ||
        !BSFixedString_QLength(&currentContour.name) ||
        currentContour != SpeedContourQueueA.data()[0]) {
      if (!bIsInLoad) {
        BSMovementDataChangedEvent event;
        movementEvents.Notify(event);
      }
    }
  }
}
}   // namespace ns_BShkbAnimationGraph_PushSpeedContour

// @f4 0x14162bbb0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SavedLookAtModifierData {
// src: reasoned name unknown; kept as the placeholder.

class BSFixedString {
public:
    ~BSFixedString();
    void* pString;
};


// The heap block of a scrap-heap array.
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pHeap;
    void* pBuffer;
    uint32_t uiCapacity;
};

void BSTArrayBase_dtor(BSTArrayBase* apArray);

// A scrap-heap array: frees its block when destroyed.
template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~ScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// Saved look-at modifier state: two arrays of saved values.
struct SavedLookAtModifierData {
    uint8_t unk00[0x10];
    ScrapArray<uint32_t> First;
    ScrapArray<uint32_t> Second;
};

// One slot: key, value and the chain link (null when the slot is empty).
struct Entry {
    BSFixedString key;
    SavedLookAtModifierData value;
    Entry* pNext;
};

typedef void Visitor(const BSFixedString&, const SavedLookAtModifierData&);

// A scatter table of saved look-at data on the scrap heap.
struct Table {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    ScrapHeap* pHeap;
    Entry* pEntries;

    void BSTScatterTableBase_KillTable_SavedLookAtModifierData(Visitor& arFunctor, bool abFreeMemory);
};

// Calls the functor on every entry and destroys it; optionally frees the entry block. The table ends up empty.
void Table::BSTScatterTableBase_KillTable_SavedLookAtModifierData(Visitor& aFunctor, bool abFreeMemory)
{
    Entry* pEntry = pEntries;
    if (pEntry) {
        uint32_t uiCount = uiSize;
        while (uiCount) {
            --uiCount;
            if (pEntry->pNext) {
                aFunctor(pEntry->key, pEntry->value);
                pEntry->pNext = 0;
                pEntry->~Entry();
            }
            ++pEntry;
        }
        if (abFreeMemory) {
            pHeap->Deallocate(pEntries);
            uiSize = 0;
            pEntries = 0;
        }
    } else {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SavedLookAtModifierData

// @f4 0x141635cf0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_SavedLookAtModifierData {
// src: PC_PDB_2019 0x141635cf0

extern "C" void BSTArrayBase_dtor(BSTArrayBase* self);

class BSFixedString {
public:
    void* data;
    ~BSFixedString();
};

class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pData;
    uint32_t uiCap;
    void Deallocate();
};

struct BSTArrayBaseWithDtor : public BSTArrayBase {
    __forceinline ~BSTArrayBaseWithDtor() {
        BSTArrayBase_dtor(this);
    }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBaseWithDtor {
public:
    __forceinline ~BSScrapArray() {
        if (pData) {
            Deallocate();
            size = 0;
        }
    }
};

namespace BShkbUtils {
struct SavedLookAtModifierBoneData;
struct SavedLookAtModifierData {
    bool bPrevLookAtTarget;
    bool bTargetOutsideLimitsPrev;
    bool bUseCustomRefPose;
    float fRefPoseGain;
    bool bSnapToTarget;
    BSScrapArray<SavedLookAtModifierBoneData> bonesA;
    BSScrapArray<SavedLookAtModifierBoneData> eyeBonesA;
};
}

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class ScrapHeap {
public:
    void* Allocate(size_t size, size_t align);
    void Deallocate(void* p);
};

class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
    ~BSTObjectArenaScrapAllocBase();
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void* Allocate(uint32_t auiSize) const;
    void Deallocate(void* apMemory) const;
};

template <uint32_t Align>
struct BSTObjectArenaScrapAlignAlloc : public BSTObjectArenaScrapAllocBase {
    __forceinline void Deallocate(void* apMemory) const {
        pScrapHeap->Deallocate(apMemory);
    }
};


template <class T, class AllocT, uint32_t PageCount>
class BSTObjectArena : public AllocT {
public:
    static const size_t BufferSizeC = PageCount * sizeof(T);

    struct Page {
        char cBuffer[BufferSizeC];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    __forceinline void FreeHeadPage(bool abFreeMemory) {
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (abFreeMemory) {
            this->Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    __forceinline void PopFront(bool abFreeMemory = false) {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        char* endBuf = pHead->cBuffer + BufferSizeC;
        if (pCurrHeadPos >= endBuf) {
            FreeHeadPage(abFreeMemory);
        }
        --Size;
    }

    __forceinline void ClearImpl(bool abFreeMemory) {
        while (Size != 0) {
            PopFront(abFreeMemory);
        }
        while (pHead != 0) {
            FreeHeadPage(abFreeMemory);
        }
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        if (abFreeMemory) {
            while (pAvail != 0) {
                Page* next = pAvail->pNext;
                this->Deallocate(pAvail);
                pAvail = next;
            }
        }
    }

    void Clear(bool abFreeMemory = false);

    __forceinline char* ObtainAddPosition() {
        if (!pCurr || pCurrAddPos == pCurr->cBuffer + BufferSizeC) {
            Page* page = pAvail;
            if (page) {
                pAvail = page->pNext;
            } else {
                page = (this->Allocate(sizeof(Page)));
            }
            if (page) {
                page->pNext = 0;
                *ppTail = page;
                ppTail = &page->pNext;
            } else {
                page = 0;
            }
            pCurr = page;
            pCurrAddPos = page;
            if (!pCurrHeadPos) {
                pCurrHeadPos = page;
            }
        }
        char* pos = pCurrAddPos;
        ++Size;
        pCurrAddPos = pos + sizeof(T);
        return pos;
    }

    __forceinline void AddInline(const T& arItem) {
        char* pos = ObtainAddPosition();
        if (pos) {
            ::new (pos) T(arItem);
        }
    }

    ~BSTObjectArena();
};

typedef BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData> LookAtTuple;

template <>
BSTObjectArena<LookAtTuple, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena() {
    ClearImpl(true);
}
}   // namespace ns_BSTObjectArena_dtor_SavedLookAtModifierData

// @f4 0x141637550  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_SavedLookAtModifierData {
void BSTArrayBase_dtor(BSTArrayBase* base);

// BSTArrayBase with its out-of-line destructor (not declared in the shared header yet).
struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { BSTArrayBase_dtor(this); }
};



template <class T>
class BSScrapArray
{
public:
    ~BSScrapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBaseOwner base;
};

class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

template <class Key, class Value>
struct BSTTuple
{
    Key first;
    Value second;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    BSTTuple<Key, Value> Value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    BSTScatterTableEntry* pNext;
};

namespace BShkbUtils {

struct SavedLookAtModifierData
{
    unsigned __int64 uiModifierKey;
    unsigned __int64 uiTargetKey;
    BSScrapArray<float> TargetGainsA;
    BSScrapArray<float> BoneGainsA;
};

}

// src: PC_PDB_2019 0x141637550
template struct BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedLookAtModifierData, BSTScatterTableDefaultKVStorage>;
}   // namespace ns_BSTScatterTableEntry_dtor_SavedLookAtModifierData

// @f4 0x141638540
namespace ns_GraphPhysicsStepListener_dtor {

// Tears down a world-step listener that keeps a fixed table of animation-graph references and two arrays.

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Reference-count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (object) {
            RefCountPolicy::Release(object);
        }
    }

    T* object;
};

// A Havok behavior graph wrapper.  src: PC_PDB_2019
class BShkbAnimationGraph {
public:
    virtual void DeleteThis(uint32_t flags);

    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();
};

template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = this->size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        this->Deallocate();
        this->size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

// Notified by the physics world on every step.  src: RTTI
class bhkIWorldStepListener {
public:
    virtual ~bhkIWorldStepListener() {}
};

// src: reasoned name (an animation-graph step listener; the class is not identified yet)
class Unknown {
public:
    ~Unknown();

    bhkIWorldStepListener listener;
    uint64_t unk08;
    uint64_t unk10;
    BSTSmartPointer<BShkbAnimationGraph> graphs[30];
    BSTArray<BSTSmartPointer<BShkbAnimationGraph>, BSTArrayHeapAllocator> graphArray;
    uint64_t unk120;
    BSTArray<uint32_t, BSTArrayHeapAllocator> values;
};

Unknown::~Unknown()
{
}
}   // namespace ns_GraphPhysicsStepListener_dtor
