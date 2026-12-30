// Functions of gamebryo/corelibs/nisystem/NiInitOptions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "shared/DispatchObject.h"

// @f4 0x141b3f8c0  gamebryo/corelibs/nisystem/NiInitOptions.cpp:21
namespace ns_NiInitOptions_ctor {
// src: PC_PDB_2019 0x141b3f8c0
struct NiAllocator {
    virtual ~NiAllocator();
    virtual void* Allocate(unsigned long long& rstSize);
    virtual void Deallocate(void* pvMem);
};

struct NiStandardAllocator : public NiAllocator {
    NiStandardAllocator() {}
    virtual ~NiStandardAllocator();
    virtual void* Allocate(unsigned long long& rstSize);
    virtual void Deallocate(void* pvMem);
};

struct MemoryManager {
protected:
    static void UpdateInitState(char* apName, unsigned int* apState);
    friend struct NiInitOptions;
public:
    void* Allocate(unsigned long long aSize, unsigned int aAlign, bool abAlignedAlloc);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

struct NiInitOptions {
    NiAllocator* m_pkAllocator;
    bool m_bAllocatedInternally;

    NiInitOptions();
};

NiInitOptions::NiInitOptions()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* pMem = MemoryManager_Instance_cbuffer.Allocate(8, 0, false);
    m_pkAllocator = new (pMem) NiStandardAllocator();
    m_bAllocatedInternally = true;
}
}   // namespace ns_NiInitOptions_ctor

// @f4 0x141b3f930  gamebryo/corelibs/nisystem/NiInitOptions.cpp:30
namespace ns_NiInitOptions_ctor_NiAllocator {
// src: reasoned; a pointer with an ownership flag
class NiAllocator;
struct NiInitOptions {
    void* m_pkAllocator;  // 00
    bool m_bAllocatedInternally;     // 08
};

// src: reasoned; holds the object without owning it and returns the holder. Name unknown.
NiInitOptions* NiInitOptions_ctor(NiInitOptions* holder, NiAllocator* pkAllocator)
{
    holder->m_pkAllocator = pkAllocator;
    holder->m_bAllocatedInternally = false;
    return holder;
}
}   // namespace ns_NiInitOptions_ctor_NiAllocator

// @f4 0x141b3f950  gamebryo/corelibs/nisystem/NiInitOptions.cpp:35
namespace ns_NiInitOptions_dtor {
class NiAllocator {
public:
    virtual void DeletingDestructor(unsigned int flags);
};

// src: reasoned; a pointer with an ownership flag
struct NiInitOptions {
    NiAllocator* m_pkAllocator;  // 00
    bool m_bAllocatedInternally;                 // 08
};

// src: reasoned; deletes the held object when the holder owns it. Name unknown.
void NiInitOptions_dtor(const NiInitOptions* holder)
{
    if (holder->m_bAllocatedInternally) {
        NiAllocator* object = holder->m_pkAllocator;
        if (object) {
            object->DeletingDestructor(1);
        }
    }
}
}   // namespace ns_NiInitOptions_dtor

// @f4 0x141b3f980  gamebryo/corelibs/nisystem/NiInitOptions.cpp:41
__int64 NiInitOptions_GetAllocator(const __int64* value)
{
    return *value;
}

// @f4 0x141b3f990
extern const char NiStandardAllocator_vftable[];

DispatchObject* NiStandardAllocator_ctor(DispatchObject* self)
{
    self->dispatch = NiStandardAllocator_vftable;
    return self;
}

// @f4 0x141b3f9a0
namespace ns_NiStandardAllocator_dtor {
// src: RTTI
class NiAllocator
{
public:
    NiAllocator() {}
    virtual ~NiAllocator();

    void NiStandardAllocator_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void NiAllocator::NiStandardAllocator_dtor()
{
    this->NiAllocator::NiAllocator();
}
}   // namespace ns_NiStandardAllocator_dtor

// @f4 0x141b3f9b0
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVNiAllocator@@)
class NiAllocator {
public:
    virtual ~NiAllocator() {}
};

// src: RTTI (.?AVNiStandardAllocator@@)
class NiStandardAllocator : public NiAllocator {
public:
    virtual ~NiStandardAllocator() {}
};

// src: RTTI (slot 0 of NiStandardAllocator's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiStandardAllocator* object, unsigned int flags)
{
    object->NiStandardAllocator::~NiStandardAllocator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
