// Functions of Umbra/SystemAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stdlib.h>
#include <new>

// @f4 0x1428e38d0

uint32_t Umbra_Thread_allocTls();

struct Lock
{
    Lock() {}
    virtual ~Lock();
};

struct Object : Lock
{
    __forceinline Object() { value = Umbra_Thread_allocTls(); }
    virtual ~Object();

    uint32_t value;
};

// addr: 0x1428e38d0
// src: reasoned
Object* Umbra_SystemAllocator_ctor(Object* object)
{
    object->Object::Object();
    return object;
}


// @f4 0x1428e3910
namespace Umbra
{
class Thread
{
 public:
    static void freeTls(int index);
};

class Allocator
{
 public:
    virtual ~Allocator() {}
    virtual void* allocate(size_t size, const char* info) = 0;
    virtual void deallocate(void* memory) = 0;
};

class SystemAllocator : public Allocator
{
 public:
    virtual ~SystemAllocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);

 private:
    int m_tlsIndex;
};

// src: PDB 1.10.155 0x1428e3910 (Umbra::SystemAllocator::~SystemAllocator)
SystemAllocator::~SystemAllocator()
{
    Thread::freeTls(m_tlsIndex);
}
}

// @f4 0x1428e39b0
// src: reasoned - allocates the requested number of bytes through malloc.
void* AllocateBytes(const void*, size_t size)
{
    return malloc(size);
}

// @f4 0x1428e39c0
// src: reasoned - releases the supplied allocation through free.
void FreeAllocation(const void*, void* allocation)
{
    free(allocation);
}
