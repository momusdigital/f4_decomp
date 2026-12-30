// Functions of Umbra/FIFOQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <string.h>
#include <new>
#include <float.h>
#include <stddef.h>

// @f4 0x1428e4f30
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

extern const unsigned char TI1_AVOutOfMemoryException_Umbra[];
// Raises the exception without returning to the caller.
__declspec(noreturn) void CxxThrowException(void* exceptionObject, const void* throwInfo);
// The allocator used when none is given.
ArrayAllocator* Umbra_getAllocator();

// src: reasoned
struct Vector3
{
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}

    float x;
    float y;
    float z;
};

// An axis-aligned box that starts out empty.  src: reasoned
struct AABB
{
    AABB() : mn(3.402823466e+38f, 3.402823466e+38f, 3.402823466e+38f), mx(-3.402823466e+38f, -3.402823466e+38f, -3.402823466e+38f) {}

    Vector3 mn;
    Vector3 mx;
};

// An id with a bounding box.  src: reasoned
struct Element
{
    int id;
    AABB bounds;
};

// A fixed-capacity array of records kept behind a 16-byte block header.  src: reasoned
class Array
{
public:
    Array(ArrayAllocator* allocator, int capacity);

private:
    ArrayAllocator* m_allocator;    // 0x00
    Element* m_data;      // 0x08
    void* m_unk10;                  // 0x10
    int m_size;                     // 0x18
    int m_capacity;                 // 0x1c
};

// src: reasoned
Array::Array(ArrayAllocator* allocator, int capacity)
{
    OutOfMemoryException exception;

    m_allocator = allocator;
    if (!allocator)
        m_allocator = Umbra_getAllocator();
    m_capacity = capacity;
    m_unk10 = 0;
    m_size = 0;

    void* memory = m_allocator->allocate(capacity * sizeof(Element) + 16, 0);
    if (memory == 0)
    {
        exception = OutOfMemoryException();
        CxxThrowException(&exception, TI1_AVOutOfMemoryException_Umbra);
    }

    *(int*)memory = capacity;
    Element* data = (Element*)((char*)memory + 16);
    for (int i = 0; i < capacity; i++)
        new (&data[i]) Element;
    m_data = data;
}

} // namespace Umbra

// @f4 0x1428e6190
class Allocator {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Deallocate(void* block);  // slot 2
};
struct Buffer {
    Allocator* allocator;  // 00
    char* data;                      // 08
};

// Frees the data's block (16 bytes before it) through the allocator, if there is data.
void Umbra_FIFOQueue_dtor(Buffer* buffer)
{
    char* data = buffer->data;
    if (data) {
        buffer->allocator->Deallocate(data - 0x10);
    }
}
