// Functions of Havok/behavior/behavior/node/hkbBindable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "fields/hkbBindable.h"
#include "fields/hkbVariableBindingSet.h"

// @f4 0x1418bab60  Havok/behavior/behavior/node/hkbBindable.cpp:19
struct TargetObject
{
    void** vtable;
};

void hkbBindable_collectBindables(void* arg, TargetObject* target)
{
    ((void (*)(TargetObject*, void*))target->vtable[0])(target, arg);
}

// @f4 0x1418bab80  Havok/behavior/behavior/node/hkbBindable.cpp:35
namespace ns_hkbBindable_copyVariablesToMembers {
class hkbBehaviorGraph;
class hkbBindable;
struct hkbSyncVariableSetup {
  char m_data[0x50];
};

class hkbVariableBindingSet : public hkReferencedObject {
public:
  struct Binding {
    char m_data[0x28];
  };
  __forceinline hkBool32 hasOutputBinding() { return m_hasOutputBinding; }
  __forceinline void initMemberOffsets(hkbBindable *bindable) {
    if (!m_initializedOffsets) {
      const int count = m_bindings.getSize();
      for (int i = 0; i < count; i++) {
        initMemberOffsetsInternal(m_bindings[i], bindable);
      }
      m_initializedOffsets = true;
    }
  }
  void copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup,
                              bool reverse, hkbBindable *bindable,
                              hkbBehaviorGraph *rootBehavior);

private:
  void initMemberOffsetsInternal(Binding &binding, hkbBindable *bindable);
public:
  hkArray<Binding> m_bindings;
  hkInt32 m_indexOfBindingToEnable;
  hkBool m_hasOutputBinding;
  hkBool m_initializedOffsets;
};

class hkbBindable : public hkReferencedObject {
public:
  virtual void collectBindables(void *collector);
  virtual hkBool32 copyVariablesToMembers(hkbSyncVariableSetup &setup,
                                          hkbBehaviorGraph &graph,
                                          bool reverse);
  virtual void copyVariableToEnable(hkbSyncVariableSetup &setup,
                                    hkbBehaviorGraph &graph);
private:
  void cacheBindables();
public:
  static __forceinline hkBool32
  copyVariablesToMembersInternal(hkbBindable *bindable,
                                 hkbSyncVariableSetup &syncVariableSetup,
                                 hkbVariableBindingSet &variableBindingSet,
                                 hkbBehaviorGraph &rootBehavior, bool reverse) {
    variableBindingSet.initMemberOffsets(bindable);
    hkBool32 hasOutputBindings = variableBindingSet.hasOutputBinding();
    if (!reverse || hasOutputBindings) {
      variableBindingSet.copyVariablesToMembers(syncVariableSetup, reverse,
                                                bindable, &rootBehavior);
    }
    return hasOutputBindings;
  }

  hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached;
  hkBool m_hasEnableChanged;
};


// src: PC_PDB_2019 0x1418bab80
hkBool32 hkbBindable::copyVariablesToMembers(hkbSyncVariableSetup &syncVariableSetup,
                                             hkbBehaviorGraph &rootBehavior,
                                             bool reverse) {
  if (!m_areBindablesCached) {
    cacheBindables();
  }
  hkBool32 hasOutputBindings = false;
  if (m_variableBindingSet) {
    hasOutputBindings = copyVariablesToMembersInternal(
        this, syncVariableSetup, *m_variableBindingSet, rootBehavior, reverse);
  }
  const int count = m_cachedBindables.getSize();
  for (int i = 0; i < count; i++) {
    hkbBindable *bindable = m_cachedBindables[i];
    hasOutputBindings |= copyVariablesToMembersInternal(
        bindable, syncVariableSetup, *bindable->m_variableBindingSet, rootBehavior, reverse);
  }
  return hasOutputBindings;
}
}   // namespace ns_hkbBindable_copyVariablesToMembers

// @f4 0x1418bad00  Havok/behavior/behavior/node/hkbBindable.cpp:63
namespace ns_hkbBindable_copyVariableToEnable {
class hkbBindable;
class hkbBehaviorGraph;
struct hkbSyncVariableSetup;

// src: PC_PDB_2019 (hkbVariableBindingSet, the members used here)
class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding
    {
        char m_data[0x28];
    };

    int getEnableIndex() const { return m_indexOfBindingToEnable; }

    __forceinline void initMemberOffsets(hkbBindable* bindable)
    {
        if (!m_initializedOffsets)
        {
            const int numBindings = m_bindings.getSize();
            for (int i = 0; i < numBindings; i++)
            {
                initMemberOffsetsInternal(m_bindings[i], bindable);
            }
            m_initializedOffsets = true;
        }
    }

    void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBindable* bindable, hkbBehaviorGraph* rootBehavior);

private:
    void initMemberOffsetsInternal(Binding& binding, hkbBindable* bindable);

public:
    hkArray<Binding> m_bindings;        // 10
    int m_indexOfBindingToEnable;       // 20
    hkBool m_hasOutputBinding;          // 24
    hkBool m_initializedOffsets;        // 25
};

// src: PC_PDB_2019 (hkbBindable)
class hkbBindable : public hkReferencedObject
{
public:
    virtual void copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior);

private:
    void cacheBindables();

public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 10
    hkArray<hkbBindable*> m_cachedBindables;                // 18
    hkBool m_areBindablesCached;                            // 28
    hkBool m_hasEnableChanged;                              // 29
};

// src: PC_PDB_2019 0x1418bad00
void hkbBindable::copyVariableToEnable(hkbSyncVariableSetup& syncVariableSetup, hkbBehaviorGraph& rootBehavior)
{
    if (!m_areBindablesCached)
    {
        cacheBindables();
    }

    hkbVariableBindingSet* bindingSet = m_variableBindingSet;
    if (bindingSet != 0 && bindingSet->getEnableIndex() != -1)
    {
        bindingSet->initMemberOffsets(this);
        bindingSet->copyVariableToEnable(syncVariableSetup, this, &rootBehavior);
    }

    const int numCachedBindables = m_cachedBindables.getSize();
    for (int i = 0; i < numCachedBindables; i++)
    {
        hkbBindable* bindable = m_cachedBindables[i];
        hkbVariableBindingSet* bs = bindable->m_variableBindingSet;
        if (bs->getEnableIndex() != -1)
        {
            bs->initMemberOffsets(bindable);
            bs->copyVariableToEnable(syncVariableSetup, bindable, &rootBehavior);
        }
    }
}
}   // namespace ns_hkbBindable_copyVariableToEnable

// @f4 0x1418bae30  Havok/behavior/behavior/node/hkbBindable.cpp:85
namespace ns_hkbBindable_setVariableBindings {
class hkbVariableBindingSet : public hkReferencedObject {};
class hkbBindable {
public:
    void setVariableBindings(hkbVariableBindingSet* bindings);
    uint64_t unk00;
    uint64_t unk08;
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 10
};

// src: PC_PDB_2019 0x1418bae30
void hkbBindable::setVariableBindings(hkbVariableBindingSet* bindings) {
    m_variableBindingSet = bindings;
}
}   // namespace ns_hkbBindable_setVariableBindings

// @f4 0x1418baec0  Havok/behavior/behavior/node/hkbBindable.cpp:90
class hkbBindable;
class hkbVariableBindingSet;

class hkbBindableCollector
{
public:
    virtual void collectBindable(hkbBindable* bindable) = 0;
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(hkbBindableCollector& collector);

private:
    class CacheBindablesCollector : public hkbBindableCollector
    {
    public:
        virtual void collectBindable(hkbBindable* bindable);
        hkbBindable* m_bindable;
    };

    void cacheBindables();

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

// src: PC_PDB_2019 0x1418baec0
void hkbBindable::cacheBindables()
{
    CacheBindablesCollector collector;
    collector.m_bindable = this;
    collectBindables(collector);
    m_cachedBindables.optimizeCapacity(0, true);
    m_areBindablesCached = true;
}

// @f4 0x1418baf20  Havok/behavior/behavior/node/hkbBindable.cpp:24
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

void hkbBindable_CacheBindablesCollector_collectBindable(int64_t self,int64_t bindable)
{
  int64_t value1;

  value1 = *(int64_t *)(self + 8);
  if ((bindable != value1) && (*(int64_t *)&((fields::hkbBindable *)bindable)->m_variableBindingSet_m_pntr != 0)) {
    if (*(uint32_t *)(value1 + 0x20) == (*(uint32_t *)(value1 + 0x24) & 0x3fffffff)) {
      hkArrayUtil_reserveMore((uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(value1 + 0x18), (uint64_t)(8));
    }
    *(int64_t *)(*(int64_t *)(value1 + 0x18) + (int64_t)*(int *)(value1 + 0x20) * 8) = bindable;
    *(int *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1;
  }
  return;
}

// @f4 0x1418baff0  Havok/behavior/behavior/node/hkbBindable.h:108
namespace ns_hkbBindable_CacheBindablesCollector_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkbBindable_CacheBindablesCollector_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkbBindable_CacheBindablesCollector_operator_delete

// @f4 0x1418bb030  Havok/behavior/behavior/node/hkbBindable.h:22
namespace ns_hkbBindableCollector_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbBindableCollector_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkbBindableCollector_operator_delete

// @f4 0x1418bb070  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkbVariableBindingSet_operator_assign_hkbBindable {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1418bb070
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbVariableBindingSet_operator_assign_hkbBindable

// @f4 0x1418bb120
namespace ns_hkbBindable_CacheBindablesCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkbBindableCollector_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkbBindable_CacheBindablesCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkbBindableCollector_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hkbBindable_CacheBindablesCollector_scalar_deleting_dtor

// @f4 0x1418bb160
namespace ns_hkbBindableCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkbBindableCollector_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkbBindableCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkbBindableCollector_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkbBindableCollector_scalar_deleting_dtor

// @f4 0x1418bb1a0  Havok/common/base/container/array/hkarray.inl:192
namespace ns_hkArrayBase_hkbBindable_optimizeCapacity {


typedef unsigned int hkBool32;
typedef unsigned int hkUint32;

inline hkUint32 hkNextPowerOf2(hkUint32 in)
{
    in -= 1;
    in |= in >> 16;
    in |= in >> 8;
    in |= in >> 4;
    in |= in >> 2;
    in |= in >> 1;
    return in + 1;
}



template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Shrinks the buffer to the size plus numFreeElemsLeft (rounded up to a power of two unless shrinkExact).
    // src: PC_PDB_2019 0x1418bb1a0
    void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact)
    {
        int totalSize;
        if (shrinkExact)
        {
            totalSize = numFreeElemsLeft + m_size;
        }
        else
        {
            totalSize = hkNextPowerOf2(numFreeElemsLeft + m_size);
        }
        if (totalSize < getCapacity())
        {
            hkArrayUtil::_reduce(alloc, this, sizeof(T), 0, totalSize);
        }
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbBindable;

template void hkArrayBase<hkbBindable*>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact);
}   // namespace ns_hkArrayBase_hkbBindable_optimizeCapacity

// @f4 0x1418bb210  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkbBindable_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbBindable;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1418bb210
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkbBindable*>::_pushBack(hkMemoryAllocator& alloc, hkbBindable* const& t);
}   // namespace ns_hkArrayBase_hkbBindable_pushBack

// @f4 0x1418bb260  Havok/behavior/behavior/node/hkbBindable.inl:74
extern void hkbVariableBindingSet_copyVariableToEnable(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbVariableBindingSet_initMemberOffsetsInternal(uint64_t, uint64_t, uint64_t);

void hkbBindable_copyVariableToEnableInternal(uint64_t bindable,uint64_t syncVariableSetup,int64_t variableBindingSet,uint64_t rootBehavior)
{
  uint64_t value1;
  int64_t index;

  if (*(int *)(variableBindingSet + 0x20) != -1) {
    if (*(char *)(variableBindingSet + 0x25) == '\0') {
      if (0 < (int)*(uint32_t *)(variableBindingSet + 0x18)) {
        index = 0;
        value1 = (uint64_t)*(uint32_t *)(variableBindingSet + 0x18);
        do {
          hkbVariableBindingSet_initMemberOffsetsInternal((uint64_t)(variableBindingSet), (uint64_t)(*(int64_t *)(variableBindingSet + 0x10) + index), (uint64_t)(bindable));
          index = index + 0x28;
          value1 = value1 - 1;
        } while (value1 != 0);
      }
      *(uint8_t *)(variableBindingSet + 0x25) = 1;
    }
    hkbVariableBindingSet_copyVariableToEnable((uint64_t)(variableBindingSet), (uint64_t)(syncVariableSetup), (uint64_t)(bindable), (uint64_t)(rootBehavior));
  }
  return;
}

// @f4 0x1418bb2f0  Havok/behavior/behavior/node/hkbBindable.inl:56
namespace ns_hkbBindable_copyVariablesToMembersInternal {
struct hkbSyncVariableSetup;
class hkbBehaviorGraph;
class hkbBindable;


template <class T> struct hkArray { T* m_data; int m_size; int m_capacityAndFlags; };

class hkbVariableBindingSet
{
public:
	struct Binding { uint8_t raw[0x28]; };
	void copyVariablesToMembers(hkbSyncVariableSetup& syncVariableSetup, bool reverse, hkbBindable* rootBindable, hkbBehaviorGraph* rootBehavior);
private:
	void initMemberOffsetsInternal(Binding& binding, hkbBindable* bindable);
public:
	uint8_t unk00[0x10];
	hkArray<Binding> m_bindings;      // 10
	int m_indexOfBindingToEnable;     // 20
	hkBool m_hasOutputBinding;        // 24
	hkBool m_initializedOffsets;      // 25
	friend class hkbBindable;
};

class hkbBindable
{
public:
	static unsigned int copyVariablesToMembersInternal(hkbBindable* bindable, hkbSyncVariableSetup& syncVariableSetup, hkbVariableBindingSet& variableBindingSet, hkbBehaviorGraph& rootBehavior, bool reverse);
};

// src: PC_PDB_2019 0x1418bb2f0
unsigned int hkbBindable::copyVariablesToMembersInternal(hkbBindable* bindable, hkbSyncVariableSetup& syncVariableSetup, hkbVariableBindingSet& variableBindingSet, hkbBehaviorGraph& rootBehavior, bool reverse)
{
	unsigned int hasOutputBinding = 0;
	if (!variableBindingSet.m_initializedOffsets) {
		const int numBindings = variableBindingSet.m_bindings.m_size;
		for (int i = 0; i < numBindings; i++)
			variableBindingSet.initMemberOffsetsInternal(variableBindingSet.m_bindings.m_data[i], bindable);
		variableBindingSet.m_initializedOffsets = true;
	}
	hasOutputBinding = variableBindingSet.m_hasOutputBinding;
	if (!reverse || hasOutputBinding)
		variableBindingSet.copyVariablesToMembers(syncVariableSetup, reverse, bindable, &rootBehavior);
	return hasOutputBinding;
}
}   // namespace ns_hkbBindable_copyVariablesToMembersInternal

// @f4 0x1418bb3e0  Havok/behavior/behavior/variables/hkbVariableBindingSet.inl:85
extern void hkbVariableBindingSet_initMemberOffsetsInternal(uint64_t, uint64_t, uint64_t);

void hkbVariableBindingSet_initMemberOffsets(int64_t self,uint64_t bindable)
{
  uint64_t value1;
  int64_t index;

  if (((fields::hkbVariableBindingSet *)self)->m_initializedOffsets_m_bool == '\0') {
    if (0 < (int)*(uint32_t *)&((fields::hkbVariableBindingSet *)self)->m_bindings_m_size) {
      index = 0;
      value1 = (uint64_t)*(uint32_t *)&((fields::hkbVariableBindingSet *)self)->m_bindings_m_size;
      do {
        hkbVariableBindingSet_initMemberOffsetsInternal((uint64_t)(self), (uint64_t)(*(int64_t *)&((fields::hkbVariableBindingSet *)self)->m_bindings_m_data + index), (uint64_t)(bindable));
        index = index + 0x28;
        value1 = value1 - 1;
      } while (value1 != 0);
    }
    *(uint8_t *)&((fields::hkbVariableBindingSet *)self)->m_initializedOffsets_m_bool = 1;
  }
  return;
}

// @f4 0x1418bb450  Havok/common/base/container/array/hkarray.h:344
namespace ns_hkArray_hkbBindable_hkContainerHeapAllocator_optimizeCapacity {
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* owner, uint32_t itemSize, uint32_t unused, uint32_t newCapacity);

struct HashTable
{
    void* entries;
    uint32_t count;
    uint32_t capacityBits;
};

void hkArray_hkbBindable_hkContainerHeapAllocator_optimizeCapacity(HashTable* table, uint32_t numFreeElemsLeft, uint32_t shrinkExact)
{
    uint32_t newCapacity;
    if (shrinkExact)
    {
        newCapacity = numFreeElemsLeft + table->count;
    }
    else
    {
        uint32_t v = numFreeElemsLeft - 1 + table->count;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        newCapacity = v + 1;
    }

    if ((int32_t)newCapacity < (int32_t)(table->capacityBits & 0x3fffffff))
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, table, 8, 0, newCapacity);
    }
}
}   // namespace ns_hkArray_hkbBindable_hkContainerHeapAllocator_optimizeCapacity

// @f4 0x1418bb4c0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkbBindable_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkbBindable_hkContainerHeapAllocator_pushBack
