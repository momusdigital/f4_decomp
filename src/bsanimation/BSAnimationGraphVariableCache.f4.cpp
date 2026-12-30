// Functions of bsanimation/BSAnimationGraphVariableCache in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <utility>
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include <string.h>
#include "shared/hkbVariableValue.h"

// @f4 0x1417213f0  bsanimation/BSAnimationGraphVariableCache.cpp:90
namespace ns_BSAnimationGraphVariableCache_SetAnimationGraph {
class BSFixedString {
public:
    ~BSFixedString();

    bool operator==(const BSFixedString& other) const { return entry == other.entry; }

private:
    const char* entry;
};


class BShkbAnimationGraph {
public:
    virtual ~BShkbAnimationGraph();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    const BSFixedString& GetGraphTypeImpl() const;
    hkbVariableValue* GetVariableSlot(const BSFixedString& name) const;

private:
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* item) { item->IncRef(); }

    template <class T>
    static void Release(T* item) { item->DecRef(); }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* replacement = other.ptr;
        T* previous = ptr;
        if (replacement != previous) {
            if (replacement) {
                RefCount::Acquire(replacement);
            }
            ptr = replacement;
            if (previous) {
                RefCount::Release(previous);
            }
        }
        return *this;
    }

    T* get() const { return ptr; }

private:
    T* ptr;
};

// The graph must report the slot-lookup tag before either cache can use its slots.
extern const BSFixedString BShkbAnimationGraph_GraphTypeName;

// Names registered by BSAnimationGraphVariableCacheNS::InitSDM.
extern const BSFixedString* AnimationVariableIDNames;
extern uint32_t NumVarIds;

// The thread's active allocation context.
extern __declspec(thread) uint32_t etMemContextS;

class AutoMemoryContext {
public:
    explicit AutoMemoryContext(uint32_t context) : previous(etMemContextS) {
        etMemContextS = context;
    }

    ~AutoMemoryContext() { etMemContextS = previous; }

private:
    uint32_t previous;
};

// The shared array bases expose their storage but not these member declarations.
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* array);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t capacity, uint32_t itemSize);
extern void BSTArrayBase_dtor(BSTArrayBase* array);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    explicit BSTArray(uint32_t initialCapacity) {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        BSTArrayBase_InitialReserve(this, allocator, initialCapacity, sizeof(T));
    }

    ~BSTArray() {
        Clear(true);
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    bool SetSize(uint32_t newSize);

    template <class Name, class Value>
    uint32_t Add(Name name, Value value);

    uint32_t GetSize() const { return size; }
    uint32_t GetCapacity() const { return capacity; }
    T* GetData() const { return static_cast<T*>(data); }
    T& operator[](uint32_t index) { return GetData()[index]; }

    void Clear(bool releaseStorage) {
        T* items = static_cast<T*>(data);
        if (items) {
            const uint32_t itemCount = size;
            if (itemCount != 0) {
                size_t remaining = itemCount;
                do {
                    items->~T();
                    ++items;
                } while (--remaining != 0);
            }
            if (releaseStorage) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    void Swap(BSTArray& other) {
        std::swap(size, other.size);
        std::swap(capacity, other.capacity);
        std::swap(data, other.data);
    }
};

struct AnimVariableCacheInfo {
    BSFixedString name;
    hkbVariableValue* slot;
};

class BSAnimationGraphVariableCache {
public:
    void SetAnimationGraph(const BSTSmartPointer<BShkbAnimationGraph>& newGraph);

private:
    BSTArray<AnimVariableCacheInfo> cachedVariables;
    BSTArray<hkbVariableValue*> indexedSlots;
    BSSpinLock* updateLock;
    BSTSmartPointer<BShkbAnimationGraph> graph;
};

// src: shared 1.10.163 symbol map
void BSAnimationGraphVariableCache::SetAnimationGraph(const BSTSmartPointer<BShkbAnimationGraph>& aspGraphToCacheFor) {
    AutoMemoryContext memoryContext(0x73);
    BSAutoLock<BSSpinLock> lock(*updateLock);
    graph = aspGraphToCacheFor;
    indexedSlots.SetSize(NumVarIds);

    if (!graph.get()) {
        cachedVariables.Clear(false);
        for (uint32_t i = 0; i < NumVarIds; ++i) {
            indexedSlots[i] = nullptr;
        }
    } else {
        BSTArray<AnimVariableCacheInfo> oldCache(cachedVariables.GetCapacity());
        cachedVariables.Swap(oldCache);
        for (uint32_t i = 0; i < oldCache.GetSize(); ++i) {
            const AnimVariableCacheInfo* previousEntries = oldCache.GetData();
            BShkbAnimationGraph* activeGraph = graph.get();
            hkbVariableValue* slot = activeGraph->GetGraphTypeImpl() == BShkbAnimationGraph_GraphTypeName
                ? activeGraph->GetVariableSlot(previousEntries[i].name)
                : nullptr;
            cachedVariables.Add<const BSFixedString&, hkbVariableValue*>(oldCache[i].name, slot);
        }
        for (uint32_t i = 0; i < NumVarIds; ++i) {
            BShkbAnimationGraph* activeGraph = graph.get();
            const BSFixedString& name = AnimationVariableIDNames[i];
            indexedSlots[i] = activeGraph->GetGraphTypeImpl() == BShkbAnimationGraph_GraphTypeName
                ? activeGraph->GetVariableSlot(name)
                : nullptr;
        }
    }
}
}   // namespace ns_BSAnimationGraphVariableCache_SetAnimationGraph

// @f4 0x141721b10  bsanimation/BSAnimationGraphVariableCache.cpp:129
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_GetGraphVariableFromCacheHelper_int {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class BShkbAnimationGraph;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *pPtr;
};
struct AnimVariableCacheInfo {
  BSFixedString variableName;
  hkbVariableValue *variableSlot;
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) {
    return static_cast<T *>(this->QBuffer())[index];
  }
};
typedef BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator> VariableCache;
typedef BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>
    GraphPointer;
extern bool bUseVariableCacheS_uValue_str;
extern bool AnimVariableCacheInfoFindFunctor(const AnimVariableCacheInfo &entry, const char *name);
extern hkbVariableValue *GetVariableSlotFromGraph(const BSFixedString &name,
                                       BShkbAnimationGraph &graph);
extern unsigned BSTArray_Add_AnimVariableCacheInfo(VariableCache *cache, const BSFixedString &name,
                              hkbVariableValue *slot);
extern bool BShkbAnimationGraph_GetVariableImpl_int(BShkbAnimationGraph *graph, const BSFixedString &name,
                          int &value);

static __forceinline AnimVariableCacheInfo *
findCachedVariable(VariableCache &cache, const char *name) {
  unsigned found = ~0u;
  unsigned count = cache.size;
  for (unsigned i = 0; i < count && found == ~0u; ++i) {
    if (AnimVariableCacheInfoFindFunctor(cache[i], name))
      found = i;
  }
  return found == ~0u ? 0 : &cache[found];
}

template <class T>
bool GetGraphVariableFromCacheHelper(const BSFixedString &, T &,
                                     VariableCache &, const GraphPointer &,
                                     BSSpinLock &);

// src: shared symbol map 0x141721b10
template <>
bool GetGraphVariableFromCacheHelper<int>(const BSFixedString &name, int &value,
                                          VariableCache &cache,
                                          const GraphPointer &graph,
                                          BSSpinLock &lock) {
  bool result = false;
  if (graph.pPtr) {
    bool queryGraph = !bUseVariableCacheS_uValue_str;
    if (cache.QAllocSize() > 0 && !queryGraph) {
      const char *key = name.QString();
      AnimVariableCacheInfo *entry = findCachedVariable(cache, key);
      if (!entry && cache.size < cache.QAllocSize()) {
        BSAutoLock<BSSpinLock> guard(lock);
        entry = findCachedVariable(cache, key);
        if (!entry && cache.size < cache.QAllocSize()) {
          hkbVariableValue *slot = GetVariableSlotFromGraph(name, *graph.pPtr);
          entry = &cache[BSTArray_Add_AnimVariableCacheInfo(&cache, name, slot)];
        }
      }
      queryGraph = !entry;
      if (entry && entry->variableSlot) {
        value = entry->variableSlot->m_value;
        result = true;
      }
    }
    if (!result && queryGraph)
      result = BShkbAnimationGraph_GetVariableImpl_int(graph.pPtr, name, value);
  }
  return result;
}
}   // namespace ns_GetGraphVariableFromCacheHelper_int
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x141721ce0  bsanimation/BSAnimationGraphVariableCache.cpp:129
namespace ns_GetGraphVariableFromCacheHelper_float {
struct AnimVariableCacheInfo {
    BSFixedString VariableName;
    hkbVariableValue* pVariable;
};
class BShkbAnimationGraph;
// The final tail call passes the graph as its object and writes the float by reference.
extern bool BShkbAnimationGraph_GetVariableImpl_float(const BShkbAnimationGraph*, const BSFixedString&, float&);
template<> class BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> {
public:
    BShkbAnimationGraph* pPtr;
};
typedef BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator> VariableCache;
extern bool bUseVariableCacheS_uValue_str;
extern bool AnimVariableCacheInfoFindFunctor(const AnimVariableCacheInfo&, const char*);
extern hkbVariableValue* GetVariableSlotFromGraph(const BSFixedString&, BShkbAnimationGraph&);
extern unsigned BSTArray_Add_AnimVariableCacheInfo(VariableCache*, const BSFixedString&, hkbVariableValue*);

static __forceinline AnimVariableCacheInfo* FindEntry(VariableCache& cache, const char* name) {
    unsigned found = ~0u;
    const unsigned count = cache.size;
    for (unsigned i = 0; i < count && found == ~0u; ++i) {
        if (AnimVariableCacheInfoFindFunctor(static_cast<AnimVariableCacheInfo*>(cache.data)[i], name))
            found = i;
    }
    return found == ~0u ? 0 : &static_cast<AnimVariableCacheInfo*>(cache.data)[found];
}

template<class T> bool GetGraphVariableFromCacheHelper(const BSFixedString& name, T& result,
    VariableCache& cache, const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph, BSSpinLock& lock);

// src: shared symbol map 0x141721ce0
template<> bool GetGraphVariableFromCacheHelper<float>(const BSFixedString& name, float& result,
    VariableCache& cache, const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph, BSSpinLock& lock) {
    bool foundValue = false;
    if (graph.pPtr) {
        bool queryGraph = !bUseVariableCacheS_uValue_str;
        if (cache.capacity > 0 && !queryGraph) {
            const char* key = name.QString();
            AnimVariableCacheInfo* entry = FindEntry(cache, key);
            if (!entry && cache.size < cache.capacity) {
                BSAutoLock<BSSpinLock> guard(lock);
                entry = FindEntry(cache, key);
                if (!entry && cache.size < cache.capacity) {
                    hkbVariableValue* slot = GetVariableSlotFromGraph(name, *graph.pPtr);
                    unsigned index = BSTArray_Add_AnimVariableCacheInfo(&cache, name, slot);
                    entry = &static_cast<AnimVariableCacheInfo*>(cache.data)[index];
                }
            }
            queryGraph = !entry;
            if (entry && entry->pVariable) {
                memcpy(&result, &entry->pVariable->m_value, sizeof(result));
                foundValue = true;
            }
        }
        if (!foundValue && queryGraph)
            foundValue = BShkbAnimationGraph_GetVariableImpl_float(graph.pPtr, name, result);
    }
    return foundValue;
}
}   // namespace ns_GetGraphVariableFromCacheHelper_float

// @f4 0x141721eb0  bsanimation/BSAnimationGraphVariableCache.cpp:129
namespace ns_GetGraphVariableFromCacheHelper_bool {
struct AnimVariableCacheInfo {
    BSFixedString VariableName;
    hkbVariableValue* pVariable;
};
class BShkbAnimationGraph;
// The final tail call passes the graph as its object and writes the bool by reference.
extern bool BShkbAnimationGraph_GetVariableImpl_bool(const BShkbAnimationGraph*, const BSFixedString&, bool&);
template<> class BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> {
public:
    BShkbAnimationGraph* pPtr;
};
typedef BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator> VariableCache;
extern bool bUseVariableCacheS_uValue_str;
extern bool AnimVariableCacheInfoFindFunctor(const AnimVariableCacheInfo&, const char*);
extern hkbVariableValue* GetVariableSlotFromGraph(const BSFixedString&, BShkbAnimationGraph&);
extern unsigned BSTArray_Add_AnimVariableCacheInfo(VariableCache*, const BSFixedString&, hkbVariableValue*);

static __forceinline AnimVariableCacheInfo* FindEntry(VariableCache& cache, const char* name) {
    unsigned found = ~0u;
    const unsigned count = cache.size;
    for (unsigned i = 0; i < count && found == ~0u; ++i) {
        if (AnimVariableCacheInfoFindFunctor(static_cast<AnimVariableCacheInfo*>(cache.data)[i], name))
            found = i;
    }
    return found == ~0u ? 0 : &static_cast<AnimVariableCacheInfo*>(cache.data)[found];
}

template<class T> bool GetGraphVariableFromCacheHelper(const BSFixedString& name, T& result,
    VariableCache& cache, const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph, BSSpinLock& lock);

// src: shared symbol map 0x141721eb0
template<> bool GetGraphVariableFromCacheHelper<bool>(const BSFixedString& name, bool& result,
    VariableCache& cache, const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>& graph, BSSpinLock& lock) {
    bool foundValue = false;
    if (graph.pPtr) {
        bool queryGraph = !bUseVariableCacheS_uValue_str;
        if (cache.capacity > 0 && !queryGraph) {
            const char* key = name.QString();
            AnimVariableCacheInfo* entry = FindEntry(cache, key);
            if (!entry && cache.size < cache.capacity) {
                BSAutoLock<BSSpinLock> guard(lock);
                entry = FindEntry(cache, key);
                if (!entry && cache.size < cache.capacity) {
                    hkbVariableValue* slot = GetVariableSlotFromGraph(name, *graph.pPtr);
                    unsigned index = BSTArray_Add_AnimVariableCacheInfo(&cache, name, slot);
                    entry = &static_cast<AnimVariableCacheInfo*>(cache.data)[index];
                }
            }
            queryGraph = !entry;
            if (entry && entry->pVariable) {
                result = entry->pVariable->m_value != 0;
                foundValue = true;
            }
        }
        if (!foundValue && queryGraph)
            foundValue = BShkbAnimationGraph_GetVariableImpl_bool(graph.pPtr, name, result);
    }
    return foundValue;
}
}   // namespace ns_GetGraphVariableFromCacheHelper_bool
