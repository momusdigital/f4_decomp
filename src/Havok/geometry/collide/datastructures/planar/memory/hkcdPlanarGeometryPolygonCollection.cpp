// Functions of Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPolygonCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "fields/hkcdPlanarGeometryPolygonCollection.h"

// @f4 0x141f2a7e0  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPolygonCollection.cpp:16
extern uint8_t hkcdPlanarGeometryPolygonCollection_vftable[];
extern void hkcdPlanarGeometryPrimitives_Collection_28_clear(void);

uint64_t * hkcdPlanarGeometryPolygonCollection_ctor(uint64_t *self)
{
  *(uint32_t *)(self + 1) = 0xffff0001;
  *(uint32_t *)&((fields::hkcdPlanarGeometryPolygonCollection *)self)->m_storage_m_capacityAndFlags = 0x80000000;
  self[2] = 0;
  *(uint32_t *)(self + 3) = 0;
  *self = reinterpret_cast<uint64_t>(hkcdPlanarGeometryPolygonCollection_vftable);
  hkcdPlanarGeometryPrimitives_Collection_28_clear();
  return self;
}

// @f4 0x141f2a820  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPolygonCollection.cpp:25
extern uint8_t hkcdPlanarGeometryPolygonCollection_vftable[];
extern void hkcdPlanarGeometryPrimitives_Collection_28_copy(void);

uint64_t * hkcdPlanarGeometryPolygonCollection_ctor_2(uint64_t *self)
{
  *(uint32_t *)(self + 1) = 0xffff0001;
  *(uint32_t *)&((fields::hkcdPlanarGeometryPolygonCollection *)self)->m_storage_m_capacityAndFlags = 0x80000000;
  self[2] = 0;
  *(uint32_t *)(self + 3) = 0;
  *self = reinterpret_cast<uint64_t>(hkcdPlanarGeometryPolygonCollection_vftable);
  hkcdPlanarGeometryPrimitives_Collection_28_copy();
  return self;
}

// @f4 0x141f2a860  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPolygonCollection.cpp:32
namespace ns_hkcdPlanarGeometryPolygonCollection_ctor_hkFinishLoadedObjectFlag {
struct hkcdPlanarGeometryPolygonCollection;

struct hkcdPlanarGeometryPolygonCollection
{
    void* m0; // +0x0
};

extern unsigned char hkcdPlanarGeometryPolygonCollection_vftable[];

hkcdPlanarGeometryPolygonCollection* hkcdPlanarGeometryPolygonCollection_ctor_hkFinishLoadedObjectFlag(hkcdPlanarGeometryPolygonCollection* apArg1)
{
    apArg1->m0 = hkcdPlanarGeometryPolygonCollection_vftable;
    return apArg1;
}
}   // namespace ns_hkcdPlanarGeometryPolygonCollection_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f2acd0
namespace ns_hkcdPlanarGeometryPolygonCollection_dtor {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct hkcdPlanarGeometryPolygonCollection {
    const void* const* vtable;
    uint64_t unk08;
    void* m_storage_m_data;
    uint32_t m_storage_m_size;
    int32_t m_storage_m_capacityAndFlags;
};

void hkcdPlanarGeometryPolygonCollection_dtor(hkcdPlanarGeometryPolygonCollection* buffer)
{
    int32_t count = buffer->m_storage_m_capacityAndFlags;
    buffer->m_storage_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_storage_m_data, bytes);
    }
    buffer->m_storage_m_data = 0;
    buffer->m_storage_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkcdPlanarGeometryPolygonCollection_dtor

// @f4 0x141f2ad30  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPolygonCollection.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkcdPlanarGeometryPolygonCollection_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f2ad80
namespace ns_hkcdPlanarGeometryPolygonCollection_scalar_deleting_dtor {
// src: placeholder name hkcdPlanarGeometryPolygonCollection_scalar_deleting_dtor (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
struct hkMemoryAllocator { virtual void v0(); virtual void blockAlloc(); virtual void blockFree(void *p, int numBytes); };
struct hkRouterStub { char pad[0x58]; hkMemoryAllocator *heap; };
class hkBaseObject { public: virtual ~hkBaseObject() {} };
struct hkcdPlanarGeometryPolygonCollection {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_storage_m_data; int m_size; int m_capacityAndFlags;
};
void *hkcdPlanarGeometryPolygonCollection_scalar_deleting_dtor(hkcdPlanarGeometryPolygonCollection *self, unsigned int flags)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(self->m_storage_m_data, (self->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(int));
    ::new (self) hkBaseObject();
    self->m_storage_m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    if (flags & 1) {
        int size = self->memSizeAndFlags == 0xffff ? 0xd90 : self->memSizeAndFlags;
        ((hkRouterStub *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hkcdPlanarGeometryPolygonCollection_scalar_deleting_dtor

// @f4 0x141f2ae20  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_int_expandBy {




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

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x141f2ae20
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


template int* hkArrayBase<int>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_int_expandBy

// @f4 0x141f2ae90  Havok/common/base/container/array/hkarray.inl:192
namespace ns_hkArrayBase_int_optimizeCapacity {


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
    // src: PC_PDB_2019 0x141f2ae90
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


template void hkArrayBase<int>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact);
}   // namespace ns_hkArrayBase_int_optimizeCapacity

// @f4 0x141f2af00  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_int_hkContainerHeapAllocator_expandBy {
// src: placeholder name hkArray_int_hkContainerHeapAllocator_expandBy (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub { char bytes[4]; };
struct hkArrayStub {
    hkElemStub *data; int size; int capacityAndFlags;
    hkElemStub *hkArray_int_hkContainerHeapAllocator_expandBy(int n);
};
hkElemStub *hkArrayStub::hkArray_int_hkContainerHeapAllocator_expandBy(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 4);
    }
    hkElemStub *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_expandBy

// @f4 0x141f2af90  Havok/common/base/container/array/hkarray.h:344
namespace ns_hkArray_int_hkContainerHeapAllocator_optimizeCapacity {
extern void* hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* array, uint32_t itemSize, uint32_t unused, uint32_t minCount);

struct GrowableArray
{
    void* data;
    uint32_t size;
    uint32_t capacityBits;
};

void hkArray_int_hkContainerHeapAllocator_optimizeCapacity(GrowableArray* array, uint32_t numFreeElemsLeft, uint32_t shrinkExact)
{
    uint32_t required;
    if (shrinkExact != 0)
    {
        required = numFreeElemsLeft + array->size;
    }
    else
    {
        uint32_t v = numFreeElemsLeft - 1 + array->size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        required = v + 1;
    }

    uint32_t capacity = array->capacityBits & 0x3fffffff;
    if ((int32_t)required < (int32_t)capacity)
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, array, 4, 0, required);
    }
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_optimizeCapacity
