// Functions of bscore/IMemoryStore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <windows.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "shared/DispatchObject.h"

// @f4 0x141b1df80  bscore/IMemoryStore.cpp:17
extern const char IMemoryStoreBase_vftable[];

DispatchObject* IMemoryStoreBase_ctor(DispatchObject* self)
{
    self->dispatch = IMemoryStoreBase_vftable;
    return self;
}

// @f4 0x141b1dfa0  bscore/IMemoryStore.cpp:19
namespace ns_IMemoryStoreBase_dtor {
// The destructor of IMemoryStoreBase: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IMemoryStoreBase {
public:
    virtual ~IMemoryStoreBase();
};

IMemoryStoreBase::~IMemoryStoreBase()
{
}
}   // namespace ns_IMemoryStoreBase_dtor

// @f4 0x141b1dfc0  bscore/IMemoryStore.cpp:23
extern const char IMemoryStore_vftable[];

DispatchObject* IMemoryStore_ctor(DispatchObject* self)
{
    self->dispatch = IMemoryStore_vftable;
    return self;
}

// @f4 0x141b1dfe0  bscore/IMemoryStore.cpp:28
namespace ns_IMemoryStore_dtor {
// src: RTTI
class IMemoryStoreBase
{
public:
    IMemoryStoreBase() {}
    virtual ~IMemoryStoreBase();

    void IMemoryStore_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IMemoryStoreBase::IMemoryStore_dtor()
{
    this->IMemoryStoreBase::IMemoryStoreBase();
}
}   // namespace ns_IMemoryStore_dtor

// @f4 0x141b1e000  bscore/IMemoryStore.cpp:36
class ScrapHeap;

int IMemoryStore_TryAllocateImpl(const ScrapHeap*)
{
    return 0;
}

// @f4 0x141b1e010
namespace ns_IMemoryStore_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIMemoryStoreBase@@)
class IMemoryStoreBase {
public:
    virtual ~IMemoryStoreBase() {}
};

// src: RTTI (.?AVIMemoryStore@@)
class IMemoryStore : public IMemoryStoreBase {
public:
    virtual ~IMemoryStore() {}
};

// src: RTTI (slot 0 of IMemoryStore's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMemoryStore* object, unsigned int flags)
{
    object->IMemoryStore::~IMemoryStore();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IMemoryStore_scalar_deleting_dtor

// @f4 0x141b1e060
namespace ns_IMemoryStoreBase_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIMemoryStoreBase@@)
class IMemoryStoreBase {
public:
    virtual ~IMemoryStoreBase() {}
};

// src: RTTI (slot 0 of IMemoryStoreBase's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMemoryStoreBase* object, unsigned int flags)
{
    object->IMemoryStoreBase::~IMemoryStoreBase();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IMemoryStoreBase_scalar_deleting_dtor
