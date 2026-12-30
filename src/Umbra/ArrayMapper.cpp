// Functions of Umbra/ArrayMapper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include <math.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1428a6d40
namespace ns_Umbra_ArrayMapper_ctor_DataArray {
namespace Umbra
{
class StackAlloc
{
 private:
    unsigned char m_data[0x28];
};

class TagManager
{
 public:
    int push()
    {
        return m_current++;
    }

    int m_first;
    int m_current;
};

class QueryContext
{
 public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

    TagManager* getTagManager()
    {
        return &m_tagManager;
    }

 private:
    void* m_state;
    StackAlloc m_allocator;
    unsigned char m_pad30[0x20];
    TagManager m_tagManager;
};

class TagScope
{
 public:
    TagScope(TagManager* manager) : m_manager(manager), m_tag(manager->push())
    {
    }

    ~TagScope()
    {
        if (m_manager)
            m_manager->m_current = m_tag;
    }

 private:
    TagManager* m_manager;
    int m_tag;
};

class DataArray
{
 public:
    const void* getPtr() const
    {
        return !m_offset ? 0 : (const char*)m_base + m_offset;
    }

    const void* m_base;
    unsigned int m_offset;
    int m_elemSize;
    int m_count;
};

class ArrayMapper;
void Umbra_ArrayMapper_init(ArrayMapper* mapper, size_t elemSize, size_t count);

class ArrayMapper
{
 public:
    ArrayMapper(QueryContext* context, const DataArray& array, size_t count);

 private:
    StackAlloc* m_allocator;
    void* m_data;
    void* m_mapped;
    TagScope m_scope;
    int m_elemSize;
    int m_pad2c;
    int m_pad30;
    int m_count;
};

// src: PDB 1.10.155 0x1428a6d40 (Umbra::ArrayMapper::ArrayMapper(QueryContext*, const DataArray&, size_t))
ArrayMapper::ArrayMapper(QueryContext* context, const DataArray& array, size_t count)
    : m_allocator(context->getAllocator()), m_scope(context->getTagManager())
{
    Umbra_ArrayMapper_init(this, array.m_elemSize, count);
    void* data = (void*)array.getPtr();
    m_count = array.m_count;
    m_data = data;
}
}
}   // namespace ns_Umbra_ArrayMapper_ctor_DataArray

// @f4 0x1428a6db0
namespace ns_Umbra_ArrayMapper_ctor {
namespace Umbra
{
class StackAlloc
{
 private:
    unsigned char m_data[0x28];
};

class TagManager
{
 public:
    int push()
    {
        return m_current++;
    }

    int m_first;
    int m_current;
};

class QueryContext
{
 public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

    TagManager* getTagManager()
    {
        return &m_tagManager;
    }

 private:
    void* m_state;
    StackAlloc m_allocator;
    unsigned char m_pad30[0x20];
    TagManager m_tagManager;
};

class TagScope
{
 public:
    TagScope(TagManager* manager) : m_manager(manager), m_tag(manager->push())
    {
    }

    ~TagScope()
    {
        if (m_manager)
            m_manager->m_current = m_tag;
    }

 private:
    TagManager* m_manager;
    int m_tag;
};

class ArrayMapper;
void Umbra_ArrayMapper_init(ArrayMapper* mapper, size_t elemSize, size_t count);

class ArrayMapper
{
 public:
    ArrayMapper(QueryContext* context, size_t elemSize, size_t count);

 private:
    StackAlloc* m_allocator;
    void* m_data;
    void* m_mapped;
    TagScope m_scope;
    int m_elemSize;
    int m_pad2c;
    int m_pad30;
    int m_count;
};

// src: PDB 1.10.155 0x1428a6db0 (Umbra::ArrayMapper::ArrayMapper(QueryContext*, size_t, size_t))
ArrayMapper::ArrayMapper(QueryContext* context, size_t elemSize, size_t count)
    : m_allocator(context->getAllocator()), m_scope(context->getTagManager())
{
    Umbra_ArrayMapper_init(this, elemSize, count);
}
}
}   // namespace ns_Umbra_ArrayMapper_ctor

// @f4 0x142902bd0
namespace ns_Umbra_ArrayMapper_dtor {
namespace Umbra {

// The array an ArrayMapper fills (only the field it writes).
struct MappedArray {
    uint32_t capacity;
    uint32_t count;
};

// ArrayMapper: maps the elements of an array while they are built.
class ArrayMapper {
public:
    ~ArrayMapper();  // src: modding community (Buffout 4 PDB)

private:
    void* base;
    void* elements;
    size_t elementSize;
    MappedArray* target;  // 0x18
    uint32_t count;       // 0x20
};

// Writes the final element count back to the target array.
ArrayMapper::~ArrayMapper()
{
    if (target) {
        target->count = count;
    }
}

}  // namespace Umbra
}   // namespace ns_Umbra_ArrayMapper_dtor

// @f4 0x142903830
namespace ns_Umbra_ArrayMapper_fetch {
// The import thunk that forwards to memcpy.
void* memcpy_2(void* destination, const void* source, size_t count);

namespace Umbra
{
// ArrayMapper // src: PDB 1.10.155
struct ArrayMapper
{
    char padding00[8];          // 0x00
    void* destination;          // 0x08
    void* source;               // 0x10
    char padding18[0x10];       // 0x18
    unsigned int elementSize;   // 0x28
    unsigned int itemsPerPage;  // 0x2c
    unsigned int currentIndex;  // 0x30
    unsigned int pageCount;     // 0x34

    void* fetch(int pageIndex); // src: PDB 1.10.155
};
} // namespace Umbra

// Copies one page of mapped elements into the destination buffer and records the page index.
// Umbra::ArrayMapper::fetch(int) // src: PDB 1.10.155
void* Umbra::ArrayMapper::fetch(int pageIndex)
{
    unsigned int bufferCapacity = (pageCount * elementSize + 15u) & 0xFFFFFFF0u;
    unsigned int pageBytes = itemsPerPage * elementSize;
    unsigned int sourceOffset = pageBytes * pageIndex;
    unsigned int capacityLimit = bufferCapacity;
    unsigned int pageEnd = sourceOffset + pageBytes;
    const unsigned int& copyLimit = (capacityLimit <= pageEnd) ? capacityLimit : pageEnd;
    unsigned int copyCount = copyLimit - sourceOffset;
    void* copiedData = memcpy_2(destination, static_cast<const char*>(source) + sourceOffset, copyCount);
    currentIndex = pageIndex;
    return copiedData;
}
}   // namespace ns_Umbra_ArrayMapper_fetch

// @f4 0x142904c20
namespace ns_Umbra_ArrayMapper_init {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    int unk28;
};

void Umbra_ArrayMapper_init(UnkObject* self, int value) {
    self->unk28 = value;
}
}   // namespace ns_Umbra_ArrayMapper_init
