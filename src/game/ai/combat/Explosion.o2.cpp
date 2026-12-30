// Functions of game/ai/combat/Explosion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include <new>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <float.h>
#include <atomic>
#include <string.h>
#include <stdint.h>
#include "types/ActorCause.h"
#include "types/BGSLoadFormBuffer.h"

// @f4 0x140facda0  game/ai/combat/Explosion.cpp:2394
namespace ns_Explosion_Revert {
extern __declspec(thread) uint32_t etMemContextS;
struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
  ~ScopedMemoryContext() throw() { etMemContextS = saved; }
  uint32_t saved;
};

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  void operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
};
extern NiPoint3 NiPoint3_ZERO;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, uint32_t *apuiInitFence) throw();
inline void MemoryFree(void *apMem) throw() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
  MemoryManager_Instance_cbuffer.Deallocate(apMem, false);
}

extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self) throw();
extern void BSSimpleList_Explosion_ExplosionTarget_RemoveAll(void *self, void *apDeallocateFn, void *apArg) throw();

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ~BSTArray() throw() {
    if (data) {
      BSTArrayHeapAllocator::Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};


template <class T> class BSTSmartPointer {
public:
  T *ptr;
  void reset() throw() {
    if (ptr) {
      T *old = ptr;
      ptr = 0;
      old->DecRefCount();
    }
  }
};


class TESObjectREFR {
public:
  virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer) throw();
  char refData[0x110 - 8];
};

class Explosion : public TESObjectREFR {
public:
  class ExplodedLimb;
  class ExplosionTarget {
  public:
    uint32_t hRef;
    uint32_t uiFlags;
    float fHitFromExplosionSqrLen;
    BSTArray<ExplodedLimb> LimbArray;
    static void operator delete(void *apMem) throw() { MemoryFree(apMem); }
  };

  virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);

  char explosionData[0x544 - 0x110];
  float fDamageMult;
  BSSimpleList<ExplosionTarget *> TargetList;
  char sounds[0x5a0 - 0x558];
  BSTSmartPointer<ActorCause> spActorCause;
  char sourceData[0x5d0 - 0x5a8];
  NiPoint3A ClosestPoint;
  NiPoint3A ClosestPointNormal;
  float fCalculatedDamage;
  float fScale;
  uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140facda0
void Explosion::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
  ScopedMemoryContext context(0x5d);
  TESObjectREFR::Revert(apLoadGameBuffer);
  uiFlags = 0;
  spActorCause.reset();
  fDamageMult = 1.0f;
  ClosestPoint = NiPoint3_ZERO;
  ClosestPointNormal = NiPoint3_ZERO;
  while (TargetList.m_pkNext || TargetList.m_item) {
    delete TargetList.m_item;
    BSSimpleList<ExplosionTarget *> *pNext = TargetList.m_pkNext;
    if (pNext) {
      TargetList.m_pkNext = pNext->m_pkNext;
      TargetList.m_item = pNext->m_item;
      pNext->m_pkNext = 0;
      BSSimpleList_Explosion_ExplosionTarget_RemoveAll(pNext, 0, 0);
      MemoryFree(pNext);
    } else {
      TargetList.m_item = 0;
    }
  }
}
}   // namespace ns_Explosion_Revert

// @f4 0x140fb3b10  bscore/BSTArray.inl:641
// twin propagate: copied from matched 0x140ec9fb0 (byte-identical normalised body), references renamed positionally

// BSTArray_Add_Manager: appends a pair of a 32-bit value and a float to a BSTArray.
struct PointerHandle {
    PointerHandle() : value(0) {}
    PointerHandle(const PointerHandle& rhs) : value(rhs.value) {}
    PointerHandle& operator=(const PointerHandle& rhs)
    {
        value = rhs.value;
        return *this;
    }

    uint32_t value;
};

struct ArrayElement {
    ArrayElement(const PointerHandle& a_first, float a_second)
        : first(a_first)
        , second(a_second)
    {
    }

    PointerHandle first;
    float second;
};

class ElementArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

static inline void ConstructElement(ArrayElement* element, PointerHandle a_first, float a_second)
{
    if (element) {
        element->first = a_first;
        element->second = a_second;
    }
}

uint32_t BSTArray_Add_Manager(ElementArray* array, const PointerHandle& value, float f)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(ArrayElement));
    if (index != 0xFFFFFFFF) {
        ConstructElement(static_cast<ArrayElement*>(array->allocator.data) + index, value, f);
    }
    return index;
}

// @f4 0x140fb58a0  bscore/BSTArray.inl:584
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_Add_BSPointerHandle_Explosion(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}

// @f4 0x140fb5900  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_Add {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<32> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 4 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x28
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_Add(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_Add

// @f4 0x140fb5a30  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_Manager {
struct Explosion_Manager_TransientRefData;  // Explosion::Manager::TransientRefData

// BSTArray<Explosion::Manager::TransientRefData, BSTArrayHeapAllocator>
struct Explosion_Manager_TransientRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Explosion_Manager_TransientRefDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(Explosion::Manager::TransientRefData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_Manager

// @f4 0x140fb5a70  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSPointerHandle_Explosion {
struct BSPointerHandleExplosionBSUntypedPointerHandle215;  // BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>

// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleExplosionBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleExplosionBSUntypedPointerHandle215Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSPointerHandle_Explosion

// @f4 0x140fb5ab0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x20>, public BSTArrayBase {
public:
    uint32_t BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x20> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_AddUninitialized

// @f4 0x140fb6150  bscore/BSTArray.inl:745
namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_Insert {
// A BSTArray of 24-byte items laid out as the engine's arrays are.
struct Item24Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A 24-byte item of three words.
struct ExplodedLimb {
    uint64_t word0;
    uint64_t pLimbCondition;
    uint64_t word2;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

bool BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_Insert(Item24Array* array, uint32_t aiIndex, const ExplodedLimb* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex,
                                  sizeof(ExplodedLimb));
    if (inserted) {
        ExplodedLimb* slot = &static_cast<ExplodedLimb*>(array->allocator.data)[aiIndex];
        if (slot) {
            *slot = *aValue;
        }
    }
    return inserted;
}
}   // namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_Insert

// @f4 0x140fb61e0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_Explosion {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_Explosion(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_Explosion(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 24);
}
}   // namespace ns_BSTArray_InsertUninitialized_Explosion
