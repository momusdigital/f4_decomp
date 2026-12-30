// Functions of Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "fields/hkbBlenderGenerator.h"

// @f4 0x1419b9f60  Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorInternalState.cpp:16
namespace ns_hkbBlenderGenerator_createInternalState {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;





class hkbBlenderGeneratorInternalState : public hkReferencedObject {
public:
    virtual ~hkbBlenderGeneratorInternalState();

    hkArray<unsigned char> m_childrenInternalStates;
    hkArray<short> m_sortedChildren;
    float m_endIntervalWeight;
    int m_numActiveChildren;
    short m_beginIntervalIndex;
    short m_endIntervalIndex;
    bool m_initSync;
    bool m_doSubtractiveBlend;
};

class hkbBlenderGenerator {
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x1419b9f60
hkReferencedObject* hkbBlenderGenerator::createInternalState() {
    return new hkbBlenderGeneratorInternalState;
}
}   // namespace ns_hkbBlenderGenerator_createInternalState

// @f4 0x1419b9fd0  Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorInternalState.cpp:21
typedef uint64_t code_t(...);


extern uint64_t PTR_PTR;

void hkbBlenderGenerator_getInternalState(int64_t self,int64_t internalStateOut)
{
  int i1;
  uint16_t *pu2;
  int64_t l3;
  uint64_t u4;
  int64_t l5;
  uint16_t *pu6;
  uint32_t u7;
  int h8 [2];

  u7 = *(uint32_t *)(internalStateOut + 0x1c) & 0x3fffffff;
  if ((int)u7 < ((fields::hkbBlenderGenerator *)self)->m_childrenInternalStates_m_size) {
    if ((int)*(uint32_t *)(internalStateOut + 0x1c) >= 0) {
      (**(code_t **)(PTR_PTR + 0x20)) (&PTR_PTR,*(uint64_t *)(internalStateOut + 0x10),u7 * 2);
    }
    h8[0] = ((fields::hkbBlenderGenerator *)self)->m_childrenInternalStates_m_size * 2;
    u4 = (**(code_t **)(PTR_PTR + 0x18))(&PTR_PTR,h8);
    *(uint64_t *)(internalStateOut + 0x10) = u4;
    *(int *)(internalStateOut + 0x1c) = h8[0] / 2;
  }
  i1 = ((fields::hkbBlenderGenerator *)self)->m_childrenInternalStates_m_size;
  l5 = (int64_t)i1;
  pu2 = *(uint16_t **)(internalStateOut + 0x10);
  *(int *)(internalStateOut + 0x18) = i1;
  l3 = *(int64_t *)&((fields::hkbBlenderGenerator *)self)->m_childrenInternalStates_m_data;
  if (i1 > 0) {
    pu6 = pu2;
    do {
      *pu6 = *(uint16_t *)((l3 - (int64_t)pu2) + (int64_t)pu6);
      l5 = l5 + -1;
      pu6 = pu6 + 1;
    } while (l5 != 0);
  }
  u7 = *(uint32_t *)(internalStateOut + 0x2c) & 0x3fffffff;
  if ((int)u7 < ((fields::hkbBlenderGenerator *)self)->m_sortedChildren_m_size) {
    if ((int)*(uint32_t *)(internalStateOut + 0x2c) >= 0) {
      (**(code_t **)(PTR_PTR + 0x20)) (&PTR_PTR,*(uint64_t *)(internalStateOut + 0x20),u7 * 2);
    }
    h8[0] = ((fields::hkbBlenderGenerator *)self)->m_sortedChildren_m_size * 2;
    u4 = (**(code_t **)(PTR_PTR + 0x18))(&PTR_PTR,h8);
    *(uint64_t *)(internalStateOut + 0x20) = u4;
    *(int *)(internalStateOut + 0x2c) = h8[0] / 2;
  }
  i1 = ((fields::hkbBlenderGenerator *)self)->m_sortedChildren_m_size;
  l5 = (int64_t)i1;
  pu2 = *(uint16_t **)(internalStateOut + 0x20);
  *(int *)(internalStateOut + 0x28) = i1;
  l3 = *(int64_t *)&((fields::hkbBlenderGenerator *)self)->m_sortedChildren_m_data;
  if (i1 > 0) {
    pu6 = pu2;
    do {
      *pu6 = *(uint16_t *)((l3 - (int64_t)pu2) + (int64_t)pu6);
      l5 = l5 + -1;
      pu6 = pu6 + 1;
    } while (l5 != 0);
  }
  *(uint32_t *)(internalStateOut + 0x30) = *(uint32_t *)&((fields::hkbBlenderGenerator *)self)->m_endIntervalWeight;
  *(uint32_t *)(internalStateOut + 0x34) = *(uint32_t *)&((fields::hkbBlenderGenerator *)self)->m_numActiveChildren;
  *(uint16_t *)(internalStateOut + 0x38) = *(uint16_t *)&((fields::hkbBlenderGenerator *)self)->m_beginIntervalIndex;
  *(uint16_t *)(internalStateOut + 0x3a) = *(uint16_t *)&((fields::hkbBlenderGenerator *)self)->m_endIntervalIndex;
  *(uint8_t *)(internalStateOut + 0x3c) = *(uint8_t *)&((fields::hkbBlenderGenerator *)self)->m_initSync_m_bool;
  *(uint8_t *)(internalStateOut + 0x3d) = *(uint8_t *)&((fields::hkbBlenderGenerator *)self)->m_doSubtractiveBlend_m_bool;
  return;
}

// @f4 0x1419ba170  Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorInternalState.cpp:35
class hkbGenerator : public hkReferencedObject
{
    hkUint8 m_generatorState[0x70];
};

class hkbBlenderGeneratorInternalState : public hkReferencedObject
{
public:
    hkArray<hkInt16> m_sortedChildren;
    hkArray<hkInt16> m_activeChildren;
    hkReal m_endIntervalWeight;
    int m_numActiveChildren;
    hkInt16 m_beginIntervalIndex;
    hkInt16 m_endIntervalIndex;
    hkBool m_initSync;
    hkBool m_doSubtractiveBlend;
};

class hkbBlenderGenerator : public hkbGenerator
{
public:
    virtual void setInternalState(const hkReferencedObject& state);

private:
    hkUint8 m_blenderConfiguration[0x30];
    hkArray<hkInt16> m_sortedChildren;
    hkArray<hkInt16> m_activeChildren;
    hkReal m_endIntervalWeight;
    int m_numActiveChildren;
    hkInt16 m_beginIntervalIndex;
    hkInt16 m_endIntervalIndex;
    hkBool m_initSync;
    hkBool m_doSubtractiveBlend;
};

// src: PDB 1.10.155
void hkbBlenderGenerator::setInternalState(const hkReferencedObject& state)
{
    const hkbBlenderGeneratorInternalState& blenderState = static_cast<const hkbBlenderGeneratorInternalState&>(state);
    m_sortedChildren = blenderState.m_sortedChildren;
    m_activeChildren = blenderState.m_activeChildren;
    m_endIntervalWeight = blenderState.m_endIntervalWeight;
    m_numActiveChildren = blenderState.m_numActiveChildren;
    m_beginIntervalIndex = blenderState.m_beginIntervalIndex;
    m_endIntervalIndex = blenderState.m_endIntervalIndex;
    m_initSync = blenderState.m_initSync;
    m_doSubtractiveBlend = blenderState.m_doSubtractiveBlend;
}

// @f4 0x1419ba310  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkbBlenderGenerator_ChildInternalState {

class hkbBlenderGenerator
{
public:
	struct ChildInternalState
	{
		hkBool m_isActive;
		hkBool m_syncNextFrame;
	};
};

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);

	template <class T>
	T* _bufAlloc(int& reqNumInOut);
};

// src: PC_PDB_2019 0x1419ba310
template <>
hkbBlenderGenerator::ChildInternalState* hkMemoryAllocator::_bufAlloc<hkbBlenderGenerator::ChildInternalState>(int& reqNumInOut)
{
	const int elementSize = static_cast<int>(sizeof(hkbBlenderGenerator::ChildInternalState));
	int n = reqNumInOut * elementSize;
	void* p = bufAlloc(n);
	reqNumInOut = n / elementSize;
	return static_cast<hkbBlenderGenerator::ChildInternalState*>(p);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkbBlenderGenerator_ChildInternalState

// @f4 0x1419ba3a0
namespace ns_hkbBlenderGeneratorInternalState_dtor {
extern char hkContainerHeapAllocator_s_alloc[];
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) {}
    hkBaseObject() {}
};
struct hkArrayRaw { void* data; int size; int capAndFlags; };
struct hkbBlenderGeneratorInternalState {
    void* vt; int ref; int pad;
    hkArrayRaw m_childrenInternalStates;
    hkArrayRaw m_sortedChildren;
};
static void hkArrayClear(hkArrayRaw& a, int elemSize)
{
    a.size = 0;
    if (a.capAndFlags >= 0)
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(a.data, (a.capAndFlags & 0x3fffffff) * elemSize);
    a.data = 0;
    a.capAndFlags = 0x80000000;
}
void hkbBlenderGeneratorInternalState_dtor(hkbBlenderGeneratorInternalState* self)
{
    hkArrayClear(self->m_sortedChildren, 2);
    hkArrayClear(self->m_childrenInternalStates, 2);
    new (self) hkBaseObject();
}
}   // namespace ns_hkbBlenderGeneratorInternalState_dtor

// @f4 0x1419ba430  Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorInternalState.h:24
namespace ns_hkbBlenderGeneratorInternalState_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbBlenderGeneratorInternalState_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbBlenderGeneratorInternalState_operator_new

// @f4 0x1419ba460  Havok/behavior/behavior/generator/blender/hkbBlenderGeneratorInternalState.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbBlenderGeneratorInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419ba4b0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_hkbBlenderGenerator {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkbBlenderGenerator
{
    struct ChildInternalState
    {
        uint16_t m_state;
    };
};


template <class T, class A>
struct hkArray : hkArrayBase<T>
{
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1419ba4b0
template <>
hkArray<hkbBlenderGenerator::ChildInternalState, hkContainerHeapAllocator>&
hkArray<hkbBlenderGenerator::ChildInternalState, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    typedef hkbBlenderGenerator::ChildInternalState T;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < a.m_size)
    {
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator::get().bufFree(m_data, capacity * (int)sizeof(T));
        int numBytes = a.m_size * (int)sizeof(T);
        m_data = (T*)hkContainerHeapAllocator::get().bufAlloc(numBytes);
        m_capacityAndFlags = numBytes / (int)sizeof(T);
    }
    int n = a.m_size;
    m_size = n;
    T* dst = m_data;
    const T* src = a.m_data;
    for (int i = 0; i < n; ++i)
        dst[i] = src[i];
    return *this;
}
}   // namespace ns_hkArray_operator_assign_hkbBlenderGenerator

// @f4 0x1419ba560
namespace ns_hkbBlenderGeneratorInternalState_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbBlenderGeneratorInternalState_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbBlenderGeneratorInternalState_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbBlenderGeneratorInternalState_scalar_deleting_dtor

// @f4 0x1419ba5f0  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_hkbBlenderGenerator_ChildInternalState_copyFromArray {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkbBlenderGenerator
{
public:
    struct ChildInternalState
    {
    public:
        short unk00;
    };
};

// src: PC_PDB_2019 0x1419ba5f0
template <>
hkArrayBase<hkbBlenderGenerator::ChildInternalState>& hkArrayBase<hkbBlenderGenerator::ChildInternalState>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
{
    if (getCapacity() < a.m_size)
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<hkbBlenderGenerator::ChildInternalState>(m_data, getCapacity());
        int n = a.m_size;
        m_data = alloc._bufAlloc<hkbBlenderGenerator::ChildInternalState>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.m_size;
    hkArrayUtil::copy<hkbBlenderGenerator::ChildInternalState>(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace ns_hkArrayBase_hkbBlenderGenerator_ChildInternalState_copyFromArray
