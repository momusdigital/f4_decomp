// Functions of Havok/common/base/memory/system/hkMemorySystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "types/hkMemorySystem.h"

// @f4 0x141a7ea00  Havok/common/base/memory/system/hkMemorySystem.cpp:14
unsigned int* hkMemorySystem_FrameInfo_ctor(unsigned int* destination, unsigned int value)
{
    *destination = value;
    return destination;
}

// @f4 0x141a7ea10  Havok/common/base/memory/system/hkMemorySystem.cpp:35
namespace ns_hkMemorySystem_dtor {
struct hkMemorySystem;

struct hkMemorySystem
{
    void* m0; // +0x0
};

extern unsigned char hkMemorySystem_vftable[];

void* hkMemorySystem_dtor(hkMemorySystem* apArg1)
{
    apArg1->m0 = hkMemorySystem_vftable;
    return hkMemorySystem_vftable;
}
}   // namespace ns_hkMemorySystem_dtor

// @f4 0x141a7ea30  Havok/common/base/memory/system/hkMemorySystem.cpp:84
namespace ns_hkMemorySystem_setHeapSoftLimit {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMemorySystem_setHeapSoftLimit(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkMemorySystem_setHeapSoftLimit

// @f4 0x141a7ea40  Havok/common/base/memory/system/hkMemorySystem.cpp:89
// src: PC_PDB_2019 0x141a7ea40  virtual int hkMemorySystem::getHeapSoftLimit() const
int hkMemorySystem_getHeapSoftLimit()
{
    return -1;
}

// @f4 0x141a7ea50  Havok/common/base/memory/system/hkMemorySystem.cpp:94
bool hkMemorySystem_solverCanAllocSingleBlock()
{
    return true;
}

// @f4 0x141a7ea60  Havok/common/base/memory/system/hkMemorySystem.cpp:99
namespace ns_hkMemorySystem_heapCanAllocTotal {
struct hkMemorySystem
{
    bool hkMemorySystem_heapCanAllocTotal();
};

bool hkMemorySystem::hkMemorySystem_heapCanAllocTotal()
{
    return true;
}
}   // namespace ns_hkMemorySystem_heapCanAllocTotal

// @f4 0x141a7ea70  Havok/common/base/memory/system/hkMemorySystem.cpp:70

// src: PC_PDB_2019 0x141a7ea70
void hkMemorySystem::garbageCollectShared()
{
}

// @f4 0x141a7ea80  Havok/common/base/memory/system/hkMemorySystem.cpp:74
namespace ns_hkMemorySystem_garbageCollectShared {
struct hkMemorySystem
{
    void hkMemorySystem_garbageCollectShared();
};

void hkMemorySystem::hkMemorySystem_garbageCollectShared()
{
}
}   // namespace ns_hkMemorySystem_garbageCollectShared

// @f4 0x141a7ea90  Havok/common/base/memory/system/hkMemorySystem.cpp:78
// addr: 0x141a7ea90
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct DispatchObject
{
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf0a() = 0;
    virtual void vf0b() = 0;
    virtual void first(void* value) = 0;
    virtual void second() = 0;
};

void hkMemorySystem_garbageCollect(DispatchObject* self)
{
    void* value = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    self->first(value);
    self->second();
}

// @f4 0x141a7ead0  Havok/common/base/memory/system/hkMemorySystem.cpp:20
extern void* hkMemorySystem_s_instance;

void hkMemorySystem_replaceInstance(void* apArg1)
{
    hkMemorySystem_s_instance = apArg1;
}

// @f4 0x141a7eae0  Havok/common/base/memory/system/hkMemorySystem.cpp:25
extern void* hkMemorySystem_s_instance;

void* hkMemorySystem_getInstance()
{
    return hkMemorySystem_s_instance;
}

// @f4 0x141a7eaf0  Havok/common/base/memory/system/hkMemorySystem.cpp:30
extern void* hkMemorySystem_s_instance;

void* hkMemorySystem_getInstancePtr()
{
    return hkMemorySystem_s_instance;
}

// @f4 0x141a7eb00  Havok/common/base/memory/system/hkMemorySystem.h:33
struct Obj
{
    void hkMemorySystem_operator_delete();
};

void Obj::hkMemorySystem_operator_delete()
{
}

// @f4 0x141a7eb10
void hkMemorySystem_dtor(void*);

void* hkMemorySystem_scalar_deleting_dtor(void* apArg1)
{
    hkMemorySystem_dtor(apArg1);
    return apArg1;
}

// @f4 0x141a7eb30  Havok/common/base/memory/system/hkMemorySystem.h:142
void hkMemorySystem_advanceFrame()
{
}

// @f4 0x141a7eb40  Havok/common/base/memory/system/hkMemorySystem.h:156
namespace ns_hkMemorySystem_getAllocationCallStack {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkMemorySystem_getAllocationCallStack(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkMemorySystem_getAllocationCallStack

// @f4 0x141a7eb50  Havok/common/base/memory/system/hkMemorySystem.h:147
// hkMemorySystem virtual function 16.
int hkMemorySystem_getDebugInterface()
{
    return 0;
}

// @f4 0x141a7eb60  Havok/common/base/memory/system/hkMemorySystem.h:150
struct hkMemorySnapshot;

struct hkMemorySnapshot
{
    int m0; // +0x0
};


hkMemorySnapshot* hkMemorySystem_getMemorySnapshot(void* apArg1, hkMemorySnapshot* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}

// @f4 0x141a7eb70  Havok/common/base/memory/system/hkMemorySystem.h:168
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hkMemorySystem_isOk()
{
    return 1;
}

// @f4 0x141a7eb80  Havok/common/base/memory/system/hkMemorySystem.h:165
namespace ns_hkMemorySystem_setHeapScrubValues {
struct hkMemorySystem
{
    void hkMemorySystem_setHeapScrubValues();
};

void hkMemorySystem::hkMemorySystem_setHeapScrubValues()
{
}
}   // namespace ns_hkMemorySystem_setHeapScrubValues
