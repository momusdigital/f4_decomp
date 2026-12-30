// Functions of Umbra/CriticalSection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <new>
#include <process.h>

// @f4 0x14291beb0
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

Allocator* getAllocator();

class CriticalSection
{
 public:
    CriticalSection(Allocator* allocator);

 private:
    struct Imp
    {
        CRITICAL_SECTION m_cs;
        int m_lockCount;
    };

    Allocator* m_allocator;
    Imp* m_imp;
};

// src: reasoned name (Umbra mutex-style wrapper: InitializeCriticalSection on memory from the Umbra allocator)
CriticalSection::CriticalSection(Allocator* allocator) : m_allocator(allocator)
{
    if (!m_allocator)
        m_allocator = getAllocator();
    Imp* imp = (Imp*)m_allocator->allocate(sizeof(Imp), 0);
    if (!imp)
        throw OutOfMemoryException();
    InitializeCriticalSection(&imp->m_cs);
    imp->m_lockCount = 0;
    m_imp = imp;
}
}

// @f4 0x14291c240
namespace ns_Umbra_CriticalSection_dtor {
class Allocator {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Free(void* block);  // slot 2
};
struct Object {
    Allocator* allocator;  // 00
    CRITICAL_SECTION* lock;          // 08
};

// Destroys the lock (when there is one) and frees it through the allocator.
void Umbra_CriticalSection_dtor(Object* object)
{
    if (object->lock) {
        DeleteCriticalSection(object->lock);
        object->allocator->Free(object->lock);
    }
}
}   // namespace ns_Umbra_CriticalSection_dtor
