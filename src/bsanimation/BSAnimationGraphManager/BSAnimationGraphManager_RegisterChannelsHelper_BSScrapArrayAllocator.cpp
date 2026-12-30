#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BShkbAnimationGraph.h"
#include "types/BSAnimationGraphEvent.h"

template <class T, class Alloc, unsigned N> class BSTObjectArena : private Alloc {
  struct Page {
    T values[N];
    Page *next;
  };
  Page *head, **next, *tail, *free;
  T *endValue, *firstValue;
  unsigned size;

public:
  ~BSTObjectArena();
  BSTObjectArena() : head(0), next(&head), tail(0), free(0), endValue(0), firstValue(0), size(0) {}
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *v, Page *p) : value(v), page(p) {}
    Iterator(const Iterator &it) : value(it.value), page(it.page) {}
    void advance() {
      ++value;
      if (value >= page->values + N) {
        page = page->next;
        if (page)
          value = page->values;
      }
    }
  };
  Iterator end() const {
    Page *page = tail;
    T *v = endValue;
    if (page && v >= page->values + N) {
      page = page->next;
      if (page)
        v = page->values;
    }
    return Iterator(v, 0);
  }
  Iterator begin() const {
    return firstValue == endValue ? end() : Iterator(head ? firstValue : 0, head);
  }
  __forceinline unsigned Find(const T &name) const {
    unsigned i = 0;
    Iterator it = begin(), last = end();
    for (; it.value != last.value; ++i, it.advance())
      if (it.value->pData == name.pData)
        return i;
    return ~0u;
  }
};
class BSAnimationGraphChannel {
public:
  virtual ~BSAnimationGraphChannel();
  long count;
  BSFixedString name;
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  explicit BSTSmartPointer(T *value) : pPtr(value) {
    if (value)
      _InterlockedIncrement(&value->count);
  }
  BSTSmartPointer(const BSTSmartPointer &rhs) : pPtr(rhs.pPtr) {
    if (rhs.pPtr)
      _InterlockedIncrement(&rhs.pPtr->count);
  }
  ~BSTSmartPointer() {
    T *value = pPtr;
    if (value && !_InterlockedDecrement(&value->count))
      delete value;
  }
};
typedef BSTSmartPointer<BSAnimationGraphChannel> ChannelPtr;
extern bool ChannelFindFunctor(ChannelPtr, const BSFixedString &);
typedef BSTArray<ChannelPtr, BSTArrayHeapAllocator> Channels;

template <class A>
static __forceinline ChannelPtr &At(const BSTArray<ChannelPtr, A> &channels, unsigned i) {
  return static_cast<ChannelPtr *>(channels.data)[i];
}

extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[], BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
struct ArrayFunctor {
  const void *vtable;
  void *allocator;
};

static __forceinline void Add(Channels &channels, const ChannelPtr &channel) {
  unsigned cap = channels.capacity;
  ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, &channels};
  unsigned idx = channels.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
                                           cap, sizeof(ChannelPtr));
  f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
  if (idx != ~0u)
    new (&At(channels, idx)) ChannelPtr(channel);
}

static __forceinline void Remove(Channels &channels, unsigned i) {
  unsigned tail = channels.size - i - 1;
  unsigned n = tail < 1 ? tail : 1;
  At(channels, i).~ChannelPtr();
  channels.MoveItems(channels.data, i, channels.size - n, n, sizeof(ChannelPtr));
  --channels.size;
}

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> Names;
extern void BShkbAnimationGraph_PublishChannelsImpl(BShkbAnimationGraph *, Names &);
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  __forceinline BSScrapArray(unsigned n, unsigned reserve) {
    size = 0;
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    bool ok = InitialReserve(reinterpret_cast<const IAllocatorFunctor &>(f),
                             n > reserve ? n : reserve, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (ok && n) {
      T *item = static_cast<T *>(data);
      for (unsigned i = 0; i < n; ++i, ++item)
        new (item) T;
      size = n;
    }
  }
  __forceinline ~BSScrapArray() {
    if (data) {
      T *item = static_cast<T *>(data);
      unsigned count = size;
      for (unsigned i = 0; i < count; ++i, ++item)
        item->~T();
      Deallocate();
      size = 0;
    }
  }
};

static __forceinline unsigned FindChannel(const Channels &spBoundChannelA,
                                          const BSAnimationGraphChannel *channel) {
  unsigned index = ~0u;
  unsigned count = spBoundChannelA.size;
  for (unsigned j = 0; j < count && index == ~0u; ++j)
    if (ChannelFindFunctor(At(spBoundChannelA, j), channel->name))
      index = j;
  return index;
}

struct GraphArray {
  unsigned capacity;
  union {
    BShkbAnimationGraph *one;
    BShkbAnimationGraph **many;
  };
  unsigned size;
  BShkbAnimationGraph *&operator[](unsigned i) { return ((capacity >> 31) ? &one : many)[i]; }
};

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>,
                                public BSIntrusiveRefCounted {
  Channels spBoundChannelA, spBumpedChannelA;
  GraphArray spGraphA;
  template <class A>
  bool RegisterChannelsHelper(const BSTArray<ChannelPtr, A> &aspGraphChanA,
                              Channels *apBumpedChannelA);
};

// src: PC_PDB_2019 0x14160a6a0
template <>
bool BSAnimationGraphManager::RegisterChannelsHelper<BSScrapArrayAllocator>(
    const BSTArray<ChannelPtr, BSScrapArrayAllocator> &aspGraphChanA, Channels *apBumpedChannelA) {
  bool success = true;
  BSScrapArray<Names> graphChanNameA(spGraphA.size, spGraphA.size);
  for (unsigned i = 0; i < spGraphA.size; ++i) {
    const unsigned graphIndex = i;
    if (spGraphA[graphIndex])
      BShkbAnimationGraph_PublishChannelsImpl(spGraphA[graphIndex], graphChanNameA[i]);
  }
  for (unsigned i = 0; i < aspGraphChanA.size; ++i) {
    unsigned index;
    if (At(aspGraphChanA, i).pPtr) {
      index = FindChannel(spBoundChannelA, At(aspGraphChanA, i).pPtr);
    } else {
      index = ~0u;
    }

    if (At(aspGraphChanA, i).pPtr && index == ~0u) {
      bool found = false;
      for (unsigned j = 0; j < spGraphA.size; ++j) {
        unsigned match = graphChanNameA[j].Find(At(aspGraphChanA, i).pPtr->name);
        found = found || match != ~0u;
      }
      if (found)
        Add(spBoundChannelA, At(aspGraphChanA, i));
    } else if (At(aspGraphChanA, i).pPtr && apBumpedChannelA && index != ~0u) {
      ChannelPtr previous(At(spBoundChannelA, index).pPtr);
      Remove(spBoundChannelA, index);
      Add(*apBumpedChannelA, previous);
      Add(spBoundChannelA, At(aspGraphChanA, i));
    } else
      success = false;
  }
  return success;
}
