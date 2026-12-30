// Functions of Umbra/UserCallbackAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>

// @f4 0x1428a3220
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char Umbra_Allocator_vftable[];
}

void Umbra_UserCallbackAllocator_dtor(void* self)
{
    *(void**)self = Umbra_Allocator_vftable;
}

// @f4 0x1428a34a0
namespace ns_Umbra_UserCallbackAllocator_allocate {
// Umbra_UserCallbackAllocator_allocate: calls virtual function 1 of the object held at +0x08.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object {
    uint64_t unk00;  // 00
    Inner* inner;  // 08

    void Umbra_UserCallbackAllocator_allocate();
};

void Object::Umbra_UserCallbackAllocator_allocate()
{
    inner->Unk01();
}
}   // namespace ns_Umbra_UserCallbackAllocator_allocate

// @f4 0x1428a37d0
namespace ns_Umbra_UserCallbackAllocator_deallocate {
// Umbra_UserCallbackAllocator_deallocate: calls virtual function 2 of the object held at +0x08.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object {
    uint64_t unk00;  // 00
    Inner* inner;  // 08

    void Umbra_UserCallbackAllocator_deallocate();
};

void Object::Umbra_UserCallbackAllocator_deallocate()
{
    inner->Unk02();
}
}   // namespace ns_Umbra_UserCallbackAllocator_deallocate
