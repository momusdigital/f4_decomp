// Functions of Umbra/Array in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <string.h>
#include <new>
#include <float.h>
#include <stddef.h>
#include <intrin.h>
#include <cstring>
#include <stdint.h>
#include "shared/BufferAllocator.h"

// @f4 0x1428e4cb0
void* Umbra_getAllocator();

void* Umbra_Array_int_ctor(void* apArg1, void* apArg2)
{
    *(void**)apArg1 = apArg2;
    if (!apArg2) {
        apArg2 = Umbra_getAllocator();
        *(void**)apArg1 = apArg2;
    }
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0x10) = nullptr;
    return apArg1;
}

// @f4 0x1428e4ce0
namespace ns_Umbra_Array_unsigned_int_ctor {
struct Object {
    void* allocator;  // 00
    void* a;          // 08
    void* b;          // 10
};
void* Umbra_getAllocator();
void Umbra_Array_unsigned_int_reset(Object* object, uint32_t size);

// Constructs the object over the allocator (Umbra_getAllocator's when none), then sizes it (Umbra_Array_unsigned_int_reset).
Object* Umbra_Array_unsigned_int_ctor(Object* object, uint32_t size, void* allocator)
{
    object->allocator = allocator;
    if (!allocator) {
        object->allocator = Umbra_getAllocator();
    }
    object->a = 0;
    object->b = 0;
    Umbra_Array_unsigned_int_reset(object, size);
    return object;
}
}   // namespace ns_Umbra_Array_unsigned_int_ctor

// @f4 0x1428e4d30
void* Umbra_getAllocator();

void* Umbra_Array_unsigned_int_ctor_2(void* apArg1, void* apArg2)
{
    *(void**)apArg1 = apArg2;
    if (!apArg2) {
        apArg2 = Umbra_getAllocator();
        *(void**)apArg1 = apArg2;
    }
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0x10) = nullptr;
    return apArg1;
}

// @f4 0x1428e4d60
void* Umbra_getAllocator();

void* Umbra_Array_int_ctor_2(void* apArg1, void* apArg2)
{
    *(void**)apArg1 = apArg2;
    if (!apArg2) {
        apArg2 = Umbra_getAllocator();
        *(void**)apArg1 = apArg2;
    }
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0x10) = nullptr;
    return apArg1;
}

// @f4 0x1428e4d90
void* Umbra_getAllocator();

void* Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_ctor(void* apArg1, void* apArg2)
{
    *(void**)apArg1 = apArg2;
    if (!apArg2) {
        apArg2 = Umbra_getAllocator();
        *(void**)apArg1 = apArg2;
    }
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0x10) = nullptr;
    return apArg1;
}

// @f4 0x1428e4dc0
void* Umbra_getAllocator();

void* Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_ctor(void* apArg1, void* apArg2)
{
    *(void**)apArg1 = apArg2;
    if (!apArg2) {
        apArg2 = Umbra_getAllocator();
        *(void**)apArg1 = apArg2;
    }
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0x10) = nullptr;
    return apArg1;
}

// @f4 0x1428e4df0
void* Umbra_getAllocator();

void* Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_ctor(void* apArg1, void* apArg2)
{
    *(void**)apArg1 = apArg2;
    if (!apArg2) {
        apArg2 = Umbra_getAllocator();
        *(void**)apArg1 = apArg2;
    }
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0x10) = nullptr;
    return apArg1;
}

// @f4 0x1428e4e20
void* Umbra_getAllocator();

void* Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_ctor(void* apArg1, void* apArg2)
{
    *(void**)apArg1 = apArg2;
    if (!apArg2) {
        apArg2 = Umbra_getAllocator();
        *(void**)apArg1 = apArg2;
    }
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0x10) = nullptr;
    return apArg1;
}

// @f4 0x1428e4e50
void* Umbra_getAllocator();

void* Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_KDSplit_ctor(void* apArg1, void* apArg2)
{
    *(void**)apArg1 = apArg2;
    if (!apArg2) {
        apArg2 = Umbra_getAllocator();
        *(void**)apArg1 = apArg2;
    }
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0x10) = nullptr;
    return apArg1;
}

// @f4 0x1428e4e80
void* Umbra_getAllocator();

void* Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_ctor(void* apArg1, void* apArg2)
{
    *(void**)apArg1 = apArg2;
    if (!apArg2) {
        apArg2 = Umbra_getAllocator();
        *(void**)apArg1 = apArg2;
    }
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0x10) = nullptr;
    return apArg1;
}

// @f4 0x1428e4eb0
void* Umbra_getAllocator();

void* Umbra_Array_Umbra_DataPtr_ctor(void* apArg1, void* apArg2)
{
    *(void**)apArg1 = apArg2;
    if (!apArg2) {
        apArg2 = Umbra_getAllocator();
        *(void**)apArg1 = apArg2;
    }
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    *(void**)((uint8_t*)apArg1 + 0x10) = nullptr;
    return apArg1;
}

// @f4 0x1428e4ee0
namespace ns_Umbra_Array_Umbra_Portal_ctor {
struct Object {
    void* allocator;  // 00
    void* a;          // 08
    void* b;          // 10
};
void* Umbra_getAllocator();
void Umbra_Array_Umbra_Portal_reset(Object* object, uint32_t size);

// Constructs the object over the allocator (Umbra_getAllocator's when none), then sizes it (Umbra_Array_Umbra_Portal_reset).
Object* Umbra_Array_Umbra_Portal_ctor(Object* object, uint32_t size, void* allocator)
{
    object->allocator = allocator;
    if (!allocator) {
        object->allocator = Umbra_getAllocator();
    }
    object->a = 0;
    object->b = 0;
    Umbra_Array_Umbra_Portal_reset(object, size);
    return object;
}
}   // namespace ns_Umbra_Array_Umbra_Portal_ctor

// @f4 0x1428e5f80
namespace ns_Umbra_Array_int_dtor {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_int_dtor

// @f4 0x1428e5fb0
namespace ns_Umbra_Array_unsigned_int_dtor {
class Allocator { public: virtual void Unk00() = 0; virtual void Unk01() = 0; virtual void Free(void* block) = 0; };
struct Buffer { Allocator* allocator; char* data; char* end; };
char* Umbra_Array_unsigned_int_dtor(Buffer* self)
{
    if (self->data) self->allocator->Free(self->data - 0x10);
    self->data = 0;
    self->end = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_unsigned_int_dtor

// @f4 0x1428e5fe0
namespace ns_Umbra_Array_int_dtor_2 {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_int_dtor_2

// @f4 0x1428e6010
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_dtor {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_dtor

// @f4 0x1428e6040
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_dtor {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_dtor

// @f4 0x1428e6070
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_dtor {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_dtor

// @f4 0x1428e60a0
namespace ns_Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_dtor {
// Vtable layout of the heap-block allocator: the release routine is the third
// entry (offset 0x10).  src: reasoned from allocator vtable slot 2.
struct BlockReleaseOps {
    void* reserved0;
    void* reserved1;
    void (*release)(void* allocator, void* block);
};

// An owning heap block: allocator object, data pointer just past the 0x10-byte
// allocation header, and the accompanying size/count word.
struct HeapBlock {
    void** allocator;
    void* data;
    void* count;
};

// Destroying the block releases its allocation and clears the owner's fields.
// src: reasoned — allocator vtable slot 2 (Deallocate), header 0x10, clears data/count.
void ReleaseHeapBlock(HeapBlock* block)
{
    void* data = block->data;
    if (data) {
        void** allocator = block->allocator;
        ((BlockReleaseOps*)*allocator)->release(allocator, static_cast<char*>(data) - 0x10);
    }
    memset(&block->data, 0, 2 * sizeof(void*));
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_dtor

// @f4 0x1428e60d0
namespace ns_Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_KDSplit_dtor {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_KDSplit_dtor

// @f4 0x1428e6100
namespace ns_Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_dtor {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_dtor

// @f4 0x1428e6130
namespace ns_Umbra_Array_Umbra_DataPtr_dtor {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_DataPtr_dtor

// @f4 0x1428e6160
namespace ns_Umbra_Array_Umbra_Portal_dtor {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_Portal_dtor

// @f4 0x1428e9150
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_copyElements {
struct Item
{
    struct Head
    {
        uint32_t a;
        uint32_t b;
        uint32_t c;
    } head;                 // +0x00
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
};

void Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_copyElements(Item* dest, Item* src, int count)
{
    int64_t remaining = count;
    if (count <= 0)
        return;
    int i = 0;
    do
    {
        dest[i].head = src[i].head;
        dest[i].unk0c = src[i].unk0c;
        dest[i].unk10 = src[i].unk10;
        dest[i].unk14 = src[i].unk14;
        dest[i].unk18 = src[i].unk18;
        dest[i].unk1c = src[i].unk1c;
        dest[i].unk20 = src[i].unk20;
        dest[i].unk28 = src[i].unk28;
        ++i;
        --remaining;
    } while (remaining != 0);
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_copyElements

// @f4 0x1428e91c0
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_copyElements {
// src: reasoned names from the record's copy layout
#pragma pack(push, 4)
struct CopyRecord
{
    uint32_t header;
    uint32_t prefix;
    uint64_t payloadLow;
    uint64_t payloadHigh;
    uint32_t suffix;
};
#pragma pack(pop)

// src: reasoned parameter names from the direction and count of the copies
void Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_copyElements(CopyRecord* destination, const CopyRecord* source, int count)
{
    for (int index = 0; index < count; ++index)
    {
        // Q14: Address selected fields from the end of the current record.
        CopyRecord* const next = destination + (index + 1);
        const CopyRecord* const sourceNext = source + (index + 1);
        destination[index].header = source[index].header;
        destination[index].prefix = source[index].prefix;
        destination[index].payloadLow = source[index].payloadLow;
        next[-1].payloadHigh = sourceNext[-1].payloadHigh;
        destination[index].suffix = source[index].suffix;
    }
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_copyElements

// @f4 0x1428e9210
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_copyElements {
struct Element {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
    uint64_t f;
};

// Copies count 48-byte elements.
void Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_copyElements(Element* destination, const Element* source, int count)
{
    for (int i = 0; i < count; ++i) {
        destination[i] = source[i];
    }
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_copyElements

// @f4 0x1428e9260
namespace ns_Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_copyElements {
struct Element {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

// Copies count 24-byte elements.
void Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_copyElements(Element* destination, const Element* source, int count)
{
    for (int i = 0; i < count; ++i) {
        destination[i] = source[i];
    }
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_copyElements

// @f4 0x1428e92a0
void Umbra_Array_copyElements_KDSplit(void* destination,const void* source,int count) { const unsigned __int64* s=static_cast<const unsigned __int64*>(source); unsigned __int64* d=static_cast<unsigned __int64*>(destination); for(int i=0;i<count;++i) d[i]=s[i]; }

// @f4 0x1428e92d0
void Umbra_Array_copyElements_Node(void* destination,const void* source,int count) { const unsigned __int64* s=static_cast<const unsigned __int64*>(source); unsigned __int64* d=static_cast<unsigned __int64*>(destination); for(int i=0;i<count;++i) d[i]=s[i]; }

// @f4 0x1428e9300
// Reasoned: copies count 32-bit values.
void Umbra_Array_Umbra_DataPtr_copyElements(uint32_t* dst, const uint32_t* src, int32_t count)
{
    for (int32_t i = 0; i < count; ++i)
        dst[i] = src[i];
}

// @f4 0x1428e9330
namespace ns_Umbra_Array_Umbra_Portal_copyElements {
struct Element {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

// Copies count 16-byte elements.
void Umbra_Array_Umbra_Portal_copyElements(Element* destination, const Element* source, int count)
{
    for (int i = 0; i < count; ++i) {
        destination[i] = source[i];
    }
}
}   // namespace ns_Umbra_Array_Umbra_Portal_copyElements

// @f4 0x1428f1d80
namespace ns_Umbra_Array_int_pushBack {
// Appends one element to an Umbra array of integers, growing it (doubled, at least 16) when full;
// throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool pushBack(const T& element);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f1d80
template <class T> bool Array<T>::pushBack(const T& element)
{
    int index = m_size;
    update(m_size + 1, true, false, false);
    m_data[index] = element;
    return true;
}

template bool Array<int>::pushBack(const int& element);
}
}   // namespace ns_Umbra_Array_int_pushBack

// @f4 0x1428f1ea0
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_pushBack {
namespace Umbra { class OutOfMemoryException {}; }

struct BoundsRecord {
    uint32_t a[8];
    uint64_t b;
    uint64_t c;
    BoundsRecord& operator=(const BoundsRecord& o)
    {
        a[0] = o.a[0]; a[1] = o.a[1]; a[2] = o.a[2]; a[3] = o.a[3];
        a[4] = o.a[4]; a[5] = o.a[5]; a[6] = o.a[6]; a[7] = o.a[7];
        const uint64_t* tail = (const uint64_t*)((const char*)&o + 0x20);
        b = tail[0]; c = tail[1];
        return *this;
    }
};

class IAllocator {
public:
    virtual void* Reserved();
    virtual void* Allocate(size_t size, size_t align);
    virtual void Free(void* p);
};

struct BoundsRecordArray {
    IAllocator* mAllocator;
    BoundsRecord* mData;
    int mCapacity;
    int mSize;
    bool pushBack(BoundsRecord& rec);
};

BoundsRecord* ConstructBoundsRecords(void* arr, void* mem, int n);
void Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_copyElements(BoundsRecord* dst, BoundsRecord* src, int count);

template <class T> const T& Min(const T& a, const T& b) { return a <= b ? a : b; }
template <class T> const T& Max(const T& a, const T& b) { return !(a < b) ? a : b; }

// pushBack on the record array // src: PDB 1.10.155
bool BoundsRecordArray::pushBack(BoundsRecord& rec)
{
    int* pSize = &mSize;
    int oldSize = *pSize;
    int newSize = oldSize + 1;
    if (newSize > mCapacity) {
        int cap = Max(16, newSize * 2);
        void* mem = mAllocator->Allocate((size_t)cap * 48 + 16, 0);
        if (!mem) {
            throw Umbra::OutOfMemoryException();
        }
        BoundsRecord* fresh = ConstructBoundsRecords(this, mem, cap);
        mCapacity = cap;
        if (fresh) {
            if (mData) {
                if (*pSize)
                    Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_copyElements(fresh, mData, Min(*pSize, newSize));
                if (mData)
                    mAllocator->Free((char*)mData - 16);
            }
            mData = fresh;
        }
    }
    *pSize = newSize;
    mData[oldSize] = rec;
    return true;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_pushBack

// @f4 0x1428f3060
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_reset {
// Resets an Umbra array of empty tiles to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

struct BoundsRecord;
BoundsRecord* ConstructBoundsRecords(void* array, void* memory, int count);

namespace Umbra
{
class RuntimeTomeGenerator
{
public:
    struct EmptyTile
    {
        int x[12];
    };
    struct ExternalPortal
    {
        ExternalPortal() : minX(0x7fffffff), minY(0x7fffffff), maxX(-0x7fffffff), maxY(-0x7fffffff) {}

        int tile;
        int target;
        int minX;
        int minY;
        int maxX;
        int maxY;
        int flags;
    };
    struct GeneratorTile
    {
        GeneratorTile() : tome(0), x(0), y(0), index(-1), minLevel(63), maxLevel(63), result(0), extra(0) {}

        void* tome;
        int x;
        int y;
        int index;
        int minLevel;
        int maxLevel;
        void* result;
        void* extra;
    };
};

void Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_copyElements(RuntimeTomeGenerator::EmptyTile* destination, const RuntimeTomeGenerator::EmptyTile* source, int count);

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool reset(int newSize);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)ConstructBoundsRecords(this, memory, capacity);
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_copyElements(data, m_data, min2(m_size, newSize));
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f3060
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<RuntimeTomeGenerator::EmptyTile>::reset(int newSize);
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_reset

// @f4 0x1428f3100
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_reset {
// Resets an Umbra array of external portals to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

namespace Umbra
{
class RuntimeTomeGenerator
{
public:
    struct EmptyTile
    {
        int x[12];
    };
    struct ExternalPortal
    {
        ExternalPortal() : minX(0x7fffffff), minY(0x7fffffff), maxX(-0x7fffffff), maxY(-0x7fffffff) {}

        int tile;
        int target;
        int minX;
        int minY;
        int maxX;
        int maxY;
        int flags;
    };
    struct GeneratorTile
    {
        GeneratorTile() : tome(0), x(0), y(0), index(-1), minLevel(63), maxLevel(63), result(0), extra(0) {}

        void* tome;
        int x;
        int y;
        int index;
        int minLevel;
        int maxLevel;
        void* result;
        void* extra;
    };
};

void Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_copyElements(RuntimeTomeGenerator::ExternalPortal* destination, const RuntimeTomeGenerator::ExternalPortal* source, int count);

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool reset(int newSize);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        *(int*)memory = capacity;
        T* data = (T*)((char*)memory + 16);
        for (int i = 0; i < capacity; i++)
            new (&data[i]) T();
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_copyElements(data, m_data, min2(m_size, newSize));
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f3100
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<RuntimeTomeGenerator::ExternalPortal>::reset(int newSize);
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_reset

// @f4 0x1428f31e0
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_reset {
// Resets an Umbra array of generator tiles to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

namespace Umbra
{
class RuntimeTomeGenerator
{
public:
    struct EmptyTile
    {
        int x[12];
    };
    struct ExternalPortal
    {
        ExternalPortal() : minX(0x7fffffff), minY(0x7fffffff), maxX(-0x7fffffff), maxY(-0x7fffffff) {}

        int tile;
        int target;
        int minX;
        int minY;
        int maxX;
        int maxY;
        int flags;
    };
    struct GeneratorTile
    {
        GeneratorTile() : tome(0), x(0), y(0), index(-1), minLevel(63), maxLevel(63), result(0), extra(0) {}

        void* tome;
        int x;
        int y;
        int index;
        int minLevel;
        int maxLevel;
        void* result;
        void* extra;
    };
};

void Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_copyElements(RuntimeTomeGenerator::GeneratorTile* destination, const RuntimeTomeGenerator::GeneratorTile* source, int count);

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool reset(int newSize);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        *(int*)memory = capacity;
        T* data = (T*)((char*)memory + 16);
        for (int i = 0; i < capacity; i++)
            new (&data[i]) T();
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_copyElements(data, m_data, min2(m_size, newSize));
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f31e0
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<RuntimeTomeGenerator::GeneratorTile>::reset(int newSize);
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_reset

// @f4 0x1428f32c0
namespace ns_Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_reset {
namespace Umbra {

class OutOfMemoryException {
};

class Allocator {
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* ptr);
};

struct Element {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

// The block header in front of an array allocation.
struct ArrayHeader {
    int count;        // 00
    int unk04;        // 04
    uint64_t unk08;   // 08
};

class ElementArray {
public:
    bool Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_reset(int count);

    Allocator* m_allocator;   // 00
    Element* m_data;          // 08
    int m_capacity;           // 10
    int m_size;               // 14
};

// Grows the storage to hold count elements (keeping no contents) and sets the size.
bool ElementArray::Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_reset(int count) {
    if (count > m_capacity) {
        ArrayHeader* header = static_cast<ArrayHeader*>(m_allocator->allocate(count * sizeof(Element) + sizeof(ArrayHeader), 0));
        if (!header)
            throw OutOfMemoryException();
        header->count = count;
        m_capacity = count;
        Element* newData = reinterpret_cast<Element*>(header + 1);
        if (newData) {
            if (m_data)
                m_allocator->deallocate(reinterpret_cast<ArrayHeader*>(m_data) - 1);
            m_data = newData;
        }
    }
    m_size = count;
    return true;
}

}
}   // namespace ns_Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_reset

// @f4 0x1428f3350
namespace ns_Umbra_Array_reset {
// Resets an Umbra array of k-d tree splits to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

namespace Umbra
{
class Allocator;

template <class A> class RuntimeSpatialSubdivision
{
public:
    struct KDSplit
    {
        int axis;
        float position;
    };
    struct Node
    {
        unsigned int left;
        unsigned int right;
    };
};

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool reset(int newSize);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f3350
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<RuntimeSpatialSubdivision<Allocator>::KDSplit>::reset(int newSize);
}
}   // namespace ns_Umbra_Array_reset

// @f4 0x1428f33e0
namespace ns_Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_reset {
// Resets an Umbra array of k-d tree nodes to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

namespace Umbra
{
class Allocator;

template <class A> class RuntimeSpatialSubdivision
{
public:
    struct KDSplit
    {
        int axis;
        float position;
    };
    struct Node
    {
        unsigned int left;
        unsigned int right;
    };
};

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool reset(int newSize);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f33e0
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<RuntimeSpatialSubdivision<Allocator>::Node>::reset(int newSize);
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_reset

// @f4 0x1428f3470
namespace ns_Umbra_Array_Umbra_DataPtr_reset {
// Resets an Umbra array of data offsets to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

namespace Umbra
{
class DataPtr
{
public:
    DataPtr();

    unsigned int m_offset;
};

inline DataPtr::DataPtr() : m_offset(0)
{
}

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool reset(int newSize);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        *(int*)memory = capacity;
        T* data = (T*)((char*)memory + 16);
        for (int i = 0; i < capacity; i++)
            new (&data[i]) T();
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f3470
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<DataPtr>::reset(int newSize);
}
}   // namespace ns_Umbra_Array_Umbra_DataPtr_reset

// @f4 0x1428f3530
namespace ns_Umbra_Array_Umbra_Portal_reset {
// Resets an Umbra array of portals to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

namespace Umbra
{
class Portal
{
public:
    Portal();

    int a;
    int b;
    int c;
    int d;
};

inline Portal::Portal() : a(0), b(0), c(0), d(0)
{
}

void Umbra_Array_Umbra_Portal_copyElements(Portal* destination, const Portal* source, int count);

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool reset(int newSize);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        *(int*)memory = capacity;
        T* data = (T*)((char*)memory + 16);
        for (int i = 0; i < capacity; i++)
            new (&data[i]) T();
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    Umbra_Array_Umbra_Portal_copyElements(data, m_data, min2(m_size, newSize));
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f3530
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<Portal>::reset(int newSize);
}
}   // namespace ns_Umbra_Array_Umbra_Portal_reset

// @f4 0x1428f35f0
namespace ns_Umbra_Array_int_resize {
// Grows an Umbra array of integers to a new size, keeping its contents (capacity doubled, at least 16);
// throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool resize(int newSize);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f35f0
template <class T> bool Array<T>::resize(int newSize)
{
    return update(newSize, true, false, false);
}

template bool Array<int>::resize(int newSize);
}
}   // namespace ns_Umbra_Array_int_resize

// @f4 0x1428f36f0
namespace ns_Umbra_Array_unsigned_int_resize {
// Grows an Umbra array of unsigned integers to a new size, keeping its contents (capacity doubled, at least 16);
// throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool resize(int newSize);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f36f0
template <class T> bool Array<T>::resize(int newSize)
{
    return update(newSize, true, false, false);
}

template bool Array<unsigned int>::resize(int newSize);
}
}   // namespace ns_Umbra_Array_unsigned_int_resize

// @f4 0x1428f37f0
namespace ns_Umbra_Array_int_resize_2 {
// Grows an Umbra array of integer pointers to a new size, keeping its contents (capacity doubled, at least 16);
// throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool resize(int newSize);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f37f0
template <class T> bool Array<T>::resize(int newSize)
{
    return update(newSize, true, false, false);
}

template bool Array<int*>::resize(int newSize);
}
}   // namespace ns_Umbra_Array_int_resize_2

// @f4 0x1428f38f0
namespace ns_Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_resize {
// Grows an Umbra array of k-d tree nodes to a new size, keeping its contents (capacity doubled, at least 16);
// throws when out of memory.

namespace Umbra
{
class Allocator;

template <class A> class RuntimeSpatialSubdivision
{
public:
    struct KDSplit
    {
        int axis;
        float position;
    };
    struct Node
    {
        unsigned int left;
        unsigned int right;
    };
};

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool resize(int newSize);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f38f0
template <class T> bool Array<T>::resize(int newSize)
{
    return update(newSize, true, false, false);
}

template bool Array<RuntimeSpatialSubdivision<Allocator>::Node>::resize(int newSize);
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_resize

// @f4 0x1428f39f0
namespace ns_Umbra_Array_Umbra_Portal_resize {
// Grows an Umbra array of portals to a new size, keeping its contents (capacity doubled, at least 16);
// throws when out of memory.

namespace Umbra
{
class Portal
{
public:
    Portal();

    int a;
    int b;
    int c;
    int d;
};

inline Portal::Portal() : a(0), b(0), c(0), d(0)
{
}

void Umbra_Array_Umbra_Portal_copyElements(Portal* destination, const Portal* source, int count);

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool resize(int newSize);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        *(int*)memory = capacity;
        T* data = (T*)((char*)memory + 16);
        for (int i = 0; i < capacity; i++)
            new (&data[i]) T();
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    Umbra_Array_Umbra_Portal_copyElements(data, m_data, min2(m_size, newSize));
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f39f0
template <class T> bool Array<T>::resize(int newSize)
{
    return update(newSize, true, false, false);
}

template bool Array<Portal>::resize(int newSize);
}
}   // namespace ns_Umbra_Array_Umbra_Portal_resize

// @f4 0x1428f50a0
namespace ns_Umbra_Array_int_update {
// Resizes an Umbra array of integers: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f50a0
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<int>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace ns_Umbra_Array_int_update

// @f4 0x1428f5200
namespace ns_Umbra_Array_unsigned_int_update {
// Resizes an Umbra array of unsigned integers: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f5200
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<unsigned int>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace ns_Umbra_Array_unsigned_int_update

// @f4 0x1428f5360
namespace ns_Umbra_Array_int_update_2 {
// Resizes an Umbra array of integer pointers: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f5360
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<int*>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace ns_Umbra_Array_int_update_2

// @f4 0x1428f54c0
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_update {
namespace Umbra
{

// src: reasoned
class ArrayAllocator
{
public:
    virtual ~ArrayAllocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

// src: reasoned
class OutOfMemoryException
{
public:
    char m_pad;
};

namespace RuntimeTomeGenerator
{

// src: reasoned
struct EmptyTile
{
    unsigned char data[0x30];
};

} // namespace RuntimeTomeGenerator

using RuntimeTomeGenerator::EmptyTile;

class Array;

extern const unsigned char TI1_AVOutOfMemoryException_Umbra[];
// Raises the exception without returning to the caller.
__declspec(noreturn) void CxxThrowException(void* exceptionObject, const void* throwInfo);

// Writes the block header and constructs count records behind it.
EmptyTile* Umbra_Base_newArray_Umbra_RuntimeTomeGenerator_EmptyTile(Array* owner, void* memory, int count);
// Copies count records from source to destination.
void Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_copyElements(EmptyTile* destination, const EmptyTile* source, int count);

// Resizable array of 0x30-byte records kept behind a 16-byte block header.
class Array
{
public:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

private:
    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    ArrayAllocator* m_allocator; // 0x00
    EmptyTile* m_data;           // 0x08
    int m_capacity;              // 0x10
    int m_size;                  // 0x14
};

// src: reasoned
bool Array::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data != 0)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }

    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        OutOfMemoryException exception;

        int capacity = exact ? newSize : max2(16, newSize * 2);

        void* memory = m_allocator->allocate(capacity * sizeof(EmptyTile) + 16, 0);
        if (memory == 0)
        {
            exception = OutOfMemoryException();
            CxxThrowException(&exception, TI1_AVOutOfMemoryException_Umbra);
        }

        EmptyTile* data = Umbra_Base_newArray_Umbra_RuntimeTomeGenerator_EmptyTile(this, memory, capacity);
        m_capacity = capacity;

        if (data != 0)
        {
            if (m_data != 0)
            {
                if (keepContents && m_size != 0)
                    Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_copyElements(data, m_data, min2(m_size, newSize));
                if (m_data != 0)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }

    m_size = newSize;
    return true;
}

} // namespace Umbra
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_update

// @f4 0x1428f5610
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_update {
// Resizes an Umbra array of external portals: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class RuntimeTomeGenerator
{
public:
    struct EmptyTile
    {
        int x[12];
    };
    struct ExternalPortal
    {
        ExternalPortal() : minX(0x7fffffff), minY(0x7fffffff), maxX(-0x7fffffff), maxY(-0x7fffffff) {}

        int tile;
        int target;
        int minX;
        int minY;
        int maxX;
        int maxY;
        int flags;
    };
    struct GeneratorTile
    {
        GeneratorTile() : tome(0), x(0), y(0), index(-1), minLevel(63), maxLevel(63), result(0), extra(0) {}

        void* tome;
        int x;
        int y;
        int index;
        int minLevel;
        int maxLevel;
        void* result;
        void* extra;
    };
};

void Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_copyElements(RuntimeTomeGenerator::ExternalPortal* destination, const RuntimeTomeGenerator::ExternalPortal* source, int count);

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f5610
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        *(int*)memory = capacity;
        T* data = (T*)((char*)memory + 16);
        for (int i = 0; i < capacity; i++)
            new (&data[i]) T();
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_copyElements(data, m_data, min2(m_size, newSize));
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<RuntimeTomeGenerator::ExternalPortal>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_update

// @f4 0x1428f57a0
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_update {
// Resizes an Umbra array of generator tiles: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class RuntimeTomeGenerator
{
public:
    struct EmptyTile
    {
        int x[12];
    };
    struct ExternalPortal
    {
        ExternalPortal() : minX(0x7fffffff), minY(0x7fffffff), maxX(-0x7fffffff), maxY(-0x7fffffff) {}

        int tile;
        int target;
        int minX;
        int minY;
        int maxX;
        int maxY;
        int flags;
    };
    struct GeneratorTile
    {
        GeneratorTile() : tome(0), x(0), y(0), index(-1), minLevel(63), maxLevel(63), result(0), extra(0) {}

        void* tome;
        int x;
        int y;
        int index;
        int minLevel;
        int maxLevel;
        void* result;
        void* extra;
    };
};

void Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_copyElements(RuntimeTomeGenerator::GeneratorTile* destination, const RuntimeTomeGenerator::GeneratorTile* source, int count);

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f57a0
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        *(int*)memory = capacity;
        T* data = (T*)((char*)memory + 16);
        for (int i = 0; i < capacity; i++)
            new (&data[i]) T();
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_copyElements(data, m_data, min2(m_size, newSize));
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<RuntimeTomeGenerator::GeneratorTile>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_update

// @f4 0x1428f5930
namespace ns_Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_update {
// Resizes an Umbra array of heap blocks: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class RuntimeStructBuilder
{
public:
    struct HeapBlock
    {
        void* memory;
        int size;
        int used;
        void* next;
    };
};

void Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_copyElements(RuntimeStructBuilder::HeapBlock* destination, const RuntimeStructBuilder::HeapBlock* source, int count);

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f5930
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_copyElements(data, m_data, min2(m_size, newSize));
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<RuntimeStructBuilder::HeapBlock>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_update

// @f4 0x1428f5a70
namespace ns_Umbra_Array_update {
// Resizes an Umbra array of k-d tree splits: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class Allocator;

template <class A> class RuntimeSpatialSubdivision
{
public:
    struct KDSplit
    {
        int axis;
        float position;
    };
    struct Node
    {
        unsigned int left;
        unsigned int right;
    };
};

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f5a70
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<RuntimeSpatialSubdivision<Allocator>::KDSplit>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace ns_Umbra_Array_update

// @f4 0x1428f5bd0
namespace ns_Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_update {
// Resizes an Umbra array of k-d tree nodes: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class Allocator;

template <class A> class RuntimeSpatialSubdivision
{
public:
    struct KDSplit
    {
        int axis;
        float position;
    };
    struct Node
    {
        unsigned int left;
        unsigned int right;
    };
};

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f5bd0
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<RuntimeSpatialSubdivision<Allocator>::Node>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_update

// @f4 0x1428f5d30
namespace ns_Umbra_Array_Umbra_DataPtr_update {
// Resizes an Umbra array of data offsets: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class DataPtr
{
public:
    DataPtr() : m_offset(0) {}

    unsigned int m_offset;
};

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f5d30
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        *(int*)memory = capacity;
        T* data = (T*)((char*)memory + 16);
        for (int i = 0; i < capacity; i++)
            new (&data[i]) T();
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<DataPtr>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace ns_Umbra_Array_Umbra_DataPtr_update

// @f4 0x1428f5eb0
namespace ns_Umbra_Array_Umbra_Portal_update {
// Resizes an Umbra array of portals (four-integer cells) (kept contents copied by the copy helper): frees it on a shrink to zero,
// otherwise reallocates (exact or doubled, at least 16) when growing or when shrinking is allowed; throws when out of memory.

namespace Umbra
{
class Portal
{
public:
    Portal() : a(0), b(0), c(0), d(0) {}

    int a;
    int b;
    int c;
    int d;
};

void Umbra_Array_Umbra_Portal_copyElements(Portal* destination, const Portal* source, int count);

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> inline const T& max2(const T& a, const T& b)
{
    return a >= b ? a : b;
}

template <class T> inline const T& min2(const T& a, const T& b)
{
    return a <= b ? a : b;
}

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f5eb0 (Umbra::Array<Umbra::Portal>::update; layout from CK recipe umb-resize12_360b)
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        *(int*)memory = capacity;
        T* data = (T*)((char*)memory + 16);
        for (int i = 0; i < capacity; i++)
            new (&data[i]) T();
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    Umbra_Array_Umbra_Portal_copyElements(data, m_data, min2(m_size, newSize));
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<Portal>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace ns_Umbra_Array_Umbra_Portal_update

// @f4 0x1428f6d90
namespace ns_Umbra_Array_char_pushBack {
// Appends one element to an Umbra array of characters, growing it (doubled, at least 16) when full;
// throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool pushBack(const T& element);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate(m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate(m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f6d90
template <class T> bool Array<T>::pushBack(const T& element)
{
    int index = m_size;
    update(m_size + 1, true, false, false);
    m_data[index] = element;
    return true;
}

template bool Array<char>::pushBack(const char& element);
}
}   // namespace ns_Umbra_Array_char_pushBack

// @f4 0x1428f7030
namespace ns_Umbra_Array_char_release {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_char_release

// @f4 0x1428f70f0
namespace ns_Umbra_Array_char_update {
// Resizes an Umbra array of characters: frees it on a shrink to zero, otherwise reallocates (exact or doubled,
// at least 16) when growing or when shrinking is allowed, optionally keeping the old contents; throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

// src: PDB 1.10.155 0x1428f70f0
template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate(m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate(m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

template bool Array<char>::update(int newSize, bool keepContents, bool allowShrink, bool exact);
}
}   // namespace ns_Umbra_Array_char_update

namespace Umbra { class OutOfMemoryException {}; }

// @f4 0x1428f2000
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_pushBack {
namespace Umbra
{
// src: RTTI
class OutOfMemoryException {};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t bytes, const char* info);
    virtual void deallocate(void* memory);
};

class RuntimeTomeGenerator
{
public:
    struct PortalCoordinatePair
    {
        int x;
        int y;
    };

    struct PortalBounds
    {
        PortalBounds& operator=(const PortalBounds& other)
        {
            minCoord = other.minCoord;
            maxCoord = other.maxCoord;
            return *this;
        }

        PortalCoordinatePair minCoord;
        PortalCoordinatePair maxCoord;
    };

    struct ExternalPortal
    {
        ExternalPortal()
        {
            bounds.minCoord.x = 0x7fffffff;
            bounds.minCoord.y = 0x7fffffff;
            bounds.maxCoord.x = -0x7fffffff;
            bounds.maxCoord.y = -0x7fffffff;
        }

        int uiUnknown00;
        int uiUnknown04;
        PortalBounds bounds;
        int uiUnknown18;
    };
};

template <class T>
class Array
{
public:
    bool pushBack(const T& item);

private:
    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};
}

void Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_copyElements(Umbra::RuntimeTomeGenerator::ExternalPortal* destination,
                   const Umbra::RuntimeTomeGenerator::ExternalPortal* source, int count);

// src: reasoned (Umbra::Array<T>::pushBack, appending an ExternalPortal element)
template <>
bool Umbra::Array<Umbra::RuntimeTomeGenerator::ExternalPortal>::pushBack(
    const Umbra::RuntimeTomeGenerator::ExternalPortal& item)
{
    typedef Umbra::RuntimeTomeGenerator::ExternalPortal Portal;
    const int newSize = m_size + 1;
    const int oldSize = m_size;
    if (newSize > m_capacity)
    {
        const int doubled = newSize * 2;
        int minimum = 16;
        const int& capacity = minimum >= doubled ? minimum : doubled;
        const int newCapacity = capacity;
        const size_t headerSize = 16;
        char* block = static_cast<char*>(m_allocator->allocate(
            newCapacity * sizeof(Portal) + headerSize, 0));
        if (!block)
            throw Umbra::OutOfMemoryException();

        *reinterpret_cast<int*>(block) = newCapacity;
        Portal* replacement = reinterpret_cast<Portal*>(block + headerSize);
        for (int i = 0; i < newCapacity; ++i)
            new (replacement + i) Portal;

        m_capacity = newCapacity;
        if (replacement)
        {
            if (m_data)
            {
                if (m_size)
                {
                    const int& count = m_size <= newSize ? m_size : newSize;
                    Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_copyElements(replacement, m_data, count);
                }
                if (m_data)
                    m_allocator->deallocate(reinterpret_cast<char*>(m_data) - headerSize);
            }
            m_data = replacement;
        }
    }

    m_size = newSize;
    m_data[oldSize] = item;
    return true;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_pushBack

// @f4 0x1428f2170
struct ValueRecord48_1428f2170
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct RecordArray_1428f2170
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    int32_t count;
};

bool Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_update(RecordArray_1428f2170* array, int32_t newCount, uint8_t flag, int32_t extra, uint8_t init);

bool Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_pushBack(RecordArray_1428f2170* array, const ValueRecord48_1428f2170* value)
{
    int32_t index = array->count;
    Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_update(array, index + 1, 1, 0, 0);
    ValueRecord48_1428f2170* slot = (ValueRecord48_1428f2170*)((char*)0 + 0);
    slot = reinterpret_cast<ValueRecord48_1428f2170*>(array->unk08) + index;
    slot->unk00 = value->unk00;
    slot->unk08 = value->unk08;
    slot->unk10 = value->unk10;
    slot->unk18 = value->unk18;
    slot->unk20 = value->unk20;
    slot->unk28 = value->unk28;
    return true;
}

// @f4 0x1428f21f0
namespace ns_Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_pushBack {
// Appends one element to an Umbra array of heap blocks, growing it (doubled, at least 16) when full;
// throws when out of memory.

namespace Umbra
{
class RuntimeStructBuilder
{
public:
    struct HeapBlock
    {
        void* memory;
        int size;
        int used;
        void* next;
    };
};

void Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_copyElements(RuntimeStructBuilder::HeapBlock* destination, const RuntimeStructBuilder::HeapBlock* source, int count);

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool pushBack(const T& element);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_copyElements(data, m_data, min2(m_size, newSize));
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f21f0
template <class T> bool Array<T>::pushBack(const T& element)
{
    int index = m_size;
    update(m_size + 1, true, false, false);
    m_data[index] = element;
    return true;
}

template bool Array<RuntimeStructBuilder::HeapBlock>::pushBack(const RuntimeStructBuilder::HeapBlock& element);
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_pushBack

// @f4 0x1428f2310
namespace ns_Umbra_Array_pushBack {
// Appends one element to an Umbra array of k-d tree splits, growing it (doubled, at least 16) when full;
// throws when out of memory.

namespace Umbra
{
class Allocator;

template <class A> class RuntimeSpatialSubdivision
{
public:
    struct KDSplit
    {
        int axis;
        float position;
    };
    struct Node
    {
        unsigned int left;
        unsigned int right;
    };
};

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool pushBack(const T& element);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f2310
template <class T> bool Array<T>::pushBack(const T& element)
{
    int index = m_size;
    update(m_size + 1, true, false, false);
    m_data[index] = element;
    return true;
}

template bool Array<RuntimeSpatialSubdivision<Allocator>::KDSplit>::pushBack(const RuntimeSpatialSubdivision<Allocator>::KDSplit& element);
}
}   // namespace ns_Umbra_Array_pushBack

// @f4 0x1428f2430
namespace ns_Umbra_Array_Umbra_Portal_pushBack {
namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t bytes, const char* info);
    virtual void deallocate(void* allocation);
};

class Portal
{
public:
    Portal()
        : m_unk00(0)
        , m_unk04(0)
        , m_unk08(0)
        , m_unk0C(0)
    {
    }

    uint32_t m_unk00;
    uint32_t m_unk04;
    uint32_t m_unk08;
    uint32_t m_unk0C;
};

template <class T>
inline const T& min(const T& a, const T& b)
{
    return a <= b ? a : b;
}

template <class T>
inline const T& max(const T& a, const T& b)
{
    return a <= b ? b : a;
}

class Base
{
protected:
    template <class T>
    T* newArray(void* mem, int count)
    {
        const size_t headerSize = 16;
        *reinterpret_cast<int*>(mem) = count;
        T* ptr = reinterpret_cast<T*>(reinterpret_cast<char*>(mem) + headerSize);
        // Q14: Guarding the signed count in a ptrdiff_t local before the != 0 countdown loop keeps
        // the signed jle entry check and dec/jne back-edge while matching the rbx/rdi/rbp/r12 assignment.
        ptrdiff_t remaining = count;
        if (remaining > 0)
        {
            for (T* slot = ptr; remaining != 0; --remaining, ++slot)
                new (slot) T;
        }
        return ptr;
    }

    template <class T>
    void deleteArray(T* ptr)
    {
        const size_t headerSize = 16;
        if (ptr)
            m_allocator->deallocate(reinterpret_cast<char*>(ptr) - headerSize);
    }

    Allocator* m_allocator;
};
}

void Umbra_Array_Umbra_Portal_copyElements(Umbra::Portal* destination, const Umbra::Portal* source, int count);

namespace Umbra
{
template <class T>
class Array : public Base
{
public:
    bool pushBack(const T& elem);

private:
    bool update(int newSize, bool copy, bool shrink, bool exact)
    {
        if (newSize == 0 && shrink)
        {
            deleteArray(m_data);
            m_data = 0;
            m_capacity = 0;
            m_size = 0;
            return true;
        }
        if (newSize > m_capacity || (shrink && newSize < m_capacity))
        {
            int newCap;
            if (exact)
            {
                newCap = newSize;
            }
            else
            {
                int dblCap = newSize * 2;
                int minCap = 16;
                newCap = max(dblCap, minCap);
            }
            const size_t headerSize = 16;
            void* mem = m_allocator->allocate(newCap * sizeof(T) + headerSize, 0);
            if (!mem)
                throw OutOfMemoryException();
            T* newData = newArray<T>(mem, newCap);
            m_capacity = newCap;
            if (newData)
            {
                if (m_data)
                {
                    if (copy && m_size)
                        Umbra_Array_Umbra_Portal_copyElements(newData, m_data, min(m_size, newSize));
                    deleteArray(m_data);
                }
                m_data = newData;
            }
        }
        m_size = newSize;
        return true;
    }

    T* m_data;
    int m_capacity;
    int m_size;
};

// src: reasoned (alphabetical sibling of Umbra::Array<Portal>::reset/resize/update at 0x1428f3530/0x1428f39f0/0x1428f5eb0)
template <>
bool Array<Portal>::pushBack(const Portal& elem)
{
    int oldSize = m_size;
    if (update(m_size + 1, true, false, false))
    {
        m_data[oldSize] = elem;
        return true;
    }
    return false;
}
}
}   // namespace ns_Umbra_Array_Umbra_Portal_pushBack

// @f4 0x1428f2ba0
struct BlockAllocator {
    virtual bool Allocate(uint32_t, uint32_t) = 0;
    virtual bool Reallocate(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) = 0;
    virtual void Deallocate(void* block) = 0;
};
struct BlockHolder {
    BlockAllocator* allocator;
    void* block;
    uint64_t field10;
    void Umbra_Array_int_release();
};
void BlockHolder::Umbra_Array_int_release() {
    if (block) allocator->Deallocate((char*)block - 0x10);
    memset(&block, 0, sizeof(void*) + sizeof(uint64_t));
}

// @f4 0x1428f2bd0
// The managed block carries a 0x10-byte header before the data pointer handed out to callers.
struct IReleaseFunctor {
    virtual void allocate() = 0;
    virtual void reallocate() = 0;
    virtual void release(char* block) = 0;   // vtable slot +0x10
};

struct OwnedBlock {
    IReleaseFunctor* functor;   // +0x00
    char* data;                 // +0x08
    void* tail;                 // +0x10
};

// Umbra_Array_unsigned_int_release: release the owned block if present, then clear both bookkeeping fields.
void Umbra_Array_unsigned_int_release(OwnedBlock* self)
{
    if (self->data) {
        self->functor->release(self->data - 0x10);
    }
    memset(static_cast<char*>(static_cast<void*>(self)) + 8, 0, 16);
}

// @f4 0x1428f2c00
namespace ns_Umbra_Array_int_release_2 {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2c00(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_int_release_2

// @f4 0x1428f2c30
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_release {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2c30(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_release

// @f4 0x1428f2c60
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_release {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2c60(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_release

// @f4 0x1428f2c90
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_release {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2c90(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_release

// @f4 0x1428f2cc0
namespace ns_Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_release {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2cc0(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_release

// @f4 0x1428f2cf0
namespace ns_Umbra_Array_release {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2cf0(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_release

// @f4 0x1428f2d20
namespace ns_Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_release {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2d20(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_release

// @f4 0x1428f2d50
namespace ns_Umbra_Array_Umbra_DataPtr_release {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2d50(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_DataPtr_release

// @f4 0x1428f2d80
namespace ns_Umbra_Array_Umbra_Portal_release {
// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2d80(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_Portal_release

// @f4 0x1428f2f40
namespace ns_Umbra_Array_int_reset {
// Resets an Umbra array of integers to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool reset(int newSize);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f2f40
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<int>::reset(int newSize);
}
}   // namespace ns_Umbra_Array_int_reset

// @f4 0x1428f2fd0
namespace ns_Umbra_Array_unsigned_int_reset {
class Allocator {
public:
    virtual void Unk00();
    virtual void* Allocate(size_t size, uint32_t flags);
    virtual void Free(void* memory);
};

struct CountedHeader {
    int32_t count;
    int32_t unk04;
    uint64_t unk08;
};

struct IntBuffer {
    bool Umbra_Array_unsigned_int_reset(int32_t count);

    Allocator* allocator;
    int32_t* data;
    int32_t capacity;
    int32_t size;
};

namespace Umbra {
class OutOfMemoryException {
};
}

// Grows the buffer to hold count values and sets the size.
bool IntBuffer::Umbra_Array_unsigned_int_reset(int32_t count) {
    if (count > capacity) {
        CountedHeader* header = static_cast<CountedHeader*>(allocator->Allocate(count * sizeof(int32_t) + sizeof(CountedHeader), 0));
        if (!header) {
            throw Umbra::OutOfMemoryException();
        }
        header->count = count;
        capacity = count;
        int32_t* values = reinterpret_cast<int32_t*>(header + 1);
        if (values) {
            if (data) {
                allocator->Free(reinterpret_cast<CountedHeader*>(data) - 1);
            }
            data = values;
        }
    }
    size = count;
    return true;
}
}   // namespace ns_Umbra_Array_unsigned_int_reset
