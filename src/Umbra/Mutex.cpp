// Functions of Umbra/Mutex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <stdint.h>
#include <process.h>

// @f4 0x14291c020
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

Allocator* Umbra_getAllocator();

class Mutex
{
 public:
    Mutex(Allocator* allocator);

 private:
    Allocator* m_allocator;
    HANDLE* m_imp;
};

// src: PDB 1.10.155 0x14291c020 (Umbra::Mutex::Mutex)
Mutex::Mutex(Allocator* allocator) : m_allocator(allocator)
{
    if (!m_allocator)
        m_allocator = Umbra_getAllocator();
    HANDLE* imp = (HANDLE*)m_allocator->allocate(sizeof(HANDLE), 0);
    if (!imp)
        throw OutOfMemoryException();
    *imp = CreateMutexA(0, FALSE, 0);
    m_imp = imp;
}
}

// @f4 0x14291c300
namespace ns_Umbra_Mutex_dtor {
class Allocator {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Free(void* block);  // slot 2
};
struct Object {
    Allocator* allocator;  // 00
    HANDLE* handle;                  // 08
};

// Closes the handle (when there is one) and frees its block through the allocator.
void Umbra_Mutex_dtor(Object* object)
{
    if (object->handle) {
        CloseHandle(*object->handle);
        object->allocator->Free(object->handle);
    }
}
}   // namespace ns_Umbra_Mutex_dtor

// @f4 0x14291ccc0
namespace ns_Umbra_Mutex_tryLock {
struct Object {
    char pad00[8];
    HANDLE* event;  // 08
};

// True when the object's event is signalled (waits for it).
bool Umbra_Mutex_tryLock(Object* object, DWORD timeout)
{
    return WaitForSingleObject(*object->event, timeout) == WAIT_OBJECT_0;
}
}   // namespace ns_Umbra_Mutex_tryLock
