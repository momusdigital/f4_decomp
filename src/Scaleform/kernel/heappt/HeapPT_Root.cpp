// Functions of Scaleform/kernel/heappt/HeapPT_Root in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1422f36e0  Scaleform/kernel/heappt/HeapPT_Root.cpp:291
namespace ns_Scaleform_HeapPT_HeapRoot_ctor {
struct HeapRoot;
struct Object2;

struct HeapRoot
{
    uint8_t pad0[0x168];
    unsigned char m168; // +0x168
    uint8_t pad169[0xc7];
    unsigned char m230; // +0x230
    uint8_t pad231[0x657];
    unsigned char m888; // +0x888
    uint8_t pad889[0x27];
    void* pArenas; // +0x8b0
    void* NumArenas; // +0x8b8
};

struct Object2
{
    void* m0; // +0x0
};

extern Object2* Scaleform_HeapPT_GlobalPageTable;
extern void* Scaleform_HeapPT_GlobalRoot;
void Scaleform_Lock_ctor(void*, int);
void Scaleform_HeapPT_SysAllocWrapper_ctor(void*);
void Scaleform_HeapPT_Starter_ctor(void*, void*, int, int);
void Scaleform_HeapPT_Bookkeeper_ctor(void*, void*, int);

void* Scaleform_HeapPT_HeapRoot_ctor(HeapRoot* apArg1)
{
    Scaleform_HeapPT_SysAllocWrapper_ctor(apArg1);
    Scaleform_HeapPT_Starter_ctor(&apArg1->m168, apArg1, 0x8000, 0x2000);
    Scaleform_HeapPT_Bookkeeper_ctor(&apArg1->m230, apArg1, 0x8000);
    Scaleform_Lock_ctor(&apArg1->m888, 0);
    apArg1->pArenas = 0;
    apArg1->NumArenas = 0;
    Scaleform_HeapPT_GlobalPageTable->m0 = &apArg1->m168;
    Scaleform_HeapPT_GlobalRoot = apArg1;
    return apArg1;
}
}   // namespace ns_Scaleform_HeapPT_HeapRoot_ctor

// @f4 0x1422f3770  Scaleform/kernel/heappt/HeapPT_Root.cpp:45
namespace ns_Scaleform_HeapPT_SysAllocGranulator_ctor {
struct SysAllocGranulator;

struct SysAllocGranulator
{
    void* m0; // +0x0
    void* pGranulator; // +0x8
    void* SysDirectThreshold; // +0x10
    void* MaxHeapGranularity; // +0x18
    void* MinAlign; // +0x20
    void* MaxAlign; // +0x28
    void* SysDirectFootprint; // +0x30
};

extern unsigned char Scaleform_HeapPT_SysAllocGranulator_vftable[];
void Scaleform_HeapPT_SysAllocGranulator_Init(SysAllocGranulator*);

void* Scaleform_HeapPT_SysAllocGranulator_ctor(SysAllocGranulator* apArg1)
{
    apArg1->m0 = Scaleform_HeapPT_SysAllocGranulator_vftable;
    apArg1->pGranulator = 0;
    apArg1->SysDirectThreshold = 0;
    apArg1->MaxHeapGranularity = 0;
    apArg1->MinAlign = 0;
    apArg1->MaxAlign = 0;
    apArg1->SysDirectFootprint = 0;
    Scaleform_HeapPT_SysAllocGranulator_Init(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_HeapPT_SysAllocGranulator_ctor

// @f4 0x1422f38e0  Scaleform/kernel/heappt/HeapPT_Root.cpp:297
namespace ns_Scaleform_HeapPT_HeapRoot_dtor {
struct HeapRoot;

struct HeapRoot
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x878];
    unsigned char m888; // +0x888
};

extern unsigned char Scaleform_SysAllocBase_vftable[];
void Scaleform_Lock_dtor(void*);

void* Scaleform_HeapPT_HeapRoot_dtor(HeapRoot* apArg1)
{
    Scaleform_Lock_dtor(&apArg1->m888);
    apArg1->m8 = Scaleform_SysAllocBase_vftable;
    apArg1->m0 = Scaleform_SysAllocBase_vftable;
    return Scaleform_SysAllocBase_vftable;
}
}   // namespace ns_Scaleform_HeapPT_HeapRoot_dtor

// @f4 0x1422f3930
namespace ns_Scaleform_HeapPT_SysAllocGranulator_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_SysAllocBase_vftable;

struct SysAllocGranulator {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
SysAllocGranulator *Scaleform_HeapPT_SysAllocGranulator_scalar_deleting_dtor(SysAllocGranulator *object, unsigned char flags)
{
    object->vftable = &Scaleform_SysAllocBase_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_HeapPT_SysAllocGranulator_scalar_deleting_dtor

// @f4 0x1422f3960
namespace ns_Scaleform_HeapPT_SysAllocWrapper_scalar_deleting_dtor {
struct SysAllocWrapper;

struct SysAllocWrapper
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char Scaleform_SysAllocBase_vftable[];
void operator_delete_BGSAIWorldLocation(SysAllocWrapper*, unsigned char);

void* Scaleform_HeapPT_SysAllocWrapper_scalar_deleting_dtor(SysAllocWrapper* apArg1, unsigned char apArg2)
{
    apArg1->m8 = Scaleform_SysAllocBase_vftable;
    apArg1->m0 = Scaleform_SysAllocBase_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_HeapPT_SysAllocWrapper_scalar_deleting_dtor

// @f4 0x1422f3990  Scaleform/kernel/heappt/HeapPT_Root.cpp:89
namespace ns_Scaleform_HeapPT_SysAllocGranulator_Alloc {
struct SysAllocGranulator;

struct SysAllocGranulator
{
    uint8_t pad0[0x8];
    void* pGranulator; // +0x8
};

void Scaleform_HeapPT_Granulator_Alloc(void*);

void Scaleform_HeapPT_SysAllocGranulator_Alloc(SysAllocGranulator* apArg1)
{
    Scaleform_HeapPT_Granulator_Alloc(apArg1->pGranulator);
}
}   // namespace ns_Scaleform_HeapPT_SysAllocGranulator_Alloc

// @f4 0x1422f39a0  Scaleform/kernel/heappt/HeapPT_Root.cpp:210
struct Counter
{
    uint8_t unk000[0x148];
    void* listener;
    uint8_t unk150[0x10];
    uint64_t counter;
};

struct Listener
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
};

void Scaleform_HeapPT_SysAllocWrapper_Alloc(Counter* self, uint64_t amount)
{
    self->counter += amount;
    Listener* listener = (Listener*)self->listener;
    listener->unk20();
}

// @f4 0x1422f3a40  Scaleform/kernel/heappt/HeapPT_Root.cpp:127
namespace ns_Scaleform_HeapPT_SysAllocGranulator_AllocSysDirect {
struct SysAllocGranulator
{
    uint64_t unk00;
    void** pGranulator;
    uint64_t SysDirectThreshold;
    uint64_t MaxHeapGranularity;
    uint64_t MinAlign;
    uint64_t MaxAlign;
    uint64_t SysDirectFootprint;
};

struct SysAllocPaged
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* ptr, uint64_t size);
};

void Scaleform_HeapPT_SysAllocGranulator_AllocSysDirect(SysAllocGranulator* allocator, uint64_t size, uint64_t alignment,
                   uint64_t* actualSize, uint64_t* actualAlign)
{
    uint64_t minSize = alignment;
    uint64_t threshold = 0x1000;
    if (minSize < threshold)
        minSize = threshold;

    uint64_t clamped = alignment;
    if (clamped < allocator->MinAlign)
        clamped = allocator->MinAlign;
    if (clamped > allocator->MaxAlign)
        clamped = allocator->MaxAlign;

    if (clamped < minSize)
        size += minSize;

    *actualSize = size;
    *actualAlign = clamped;

    void** innerPtr = allocator->pGranulator;
    allocator->SysDirectFootprint += size;
    SysAllocPaged* inner = (SysAllocPaged*)*innerPtr;
    inner->unk20((void*)size, clamped);
}
}   // namespace ns_Scaleform_HeapPT_SysAllocGranulator_AllocSysDirect

// @f4 0x1422f3a90  Scaleform/kernel/heappt/HeapPT_Root.cpp:253
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void Scaleform_HeapPT_SysAllocWrapper_AllocSysDirect(int64_t self,int64_t size)
{
  uint64_t value1;
  int64_t value2;

  value1 = *(uint64_t *)(self + 0x150);
  value2 = ((size + -1 + value1) / value1) * value1;
  *(int64_t *)(self + 0x160) = *(int64_t *)(self + 0x160) + value2;
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(self + 0x140) + 0x20)))((uint64_t)(*(int64_t **)(self + 0x140)), (uint64_t)(value2), (uint64_t)(*(uint64_t *)(self + 0x158)));
  return;
}

// @f4 0x1422f3ad0  Scaleform/kernel/heappt/HeapPT_Root.cpp:229
namespace ns_Scaleform_HeapPT_SysAllocWrapper_AllocSysDirect_HeapPT_Root_2 {
// src: PC_PDB_2019 0x1422f3ad0

namespace Scaleform {
    namespace HeapPT {
        class Allocator {
        public:
            virtual void Method0();
            virtual void Method1();
            virtual void Method2();
            virtual void Method3();
            virtual void Method4();
            virtual void Method5();
            virtual void Method6();
            virtual void* Alloc(unsigned long long size, unsigned long long align,
                unsigned long long* param1, unsigned long long* param2);
        };

        class SysAllocWrapper {
        public:
            virtual void* AllocSysDirect(unsigned long long size, unsigned long long align,
                unsigned long long* param1, unsigned long long* param2);

        private:
            char m_pad[0x140];
            Allocator* m_allocator;
            char m_pad2[0x160 - 0x150];
            unsigned long long m_totalSize;
        };
    }
}

void* Scaleform::HeapPT::SysAllocWrapper::AllocSysDirect(unsigned long long size,
    unsigned long long alignment, unsigned long long* actualSize, unsigned long long* actualAlign) {
    m_totalSize += size;
    return m_allocator->Alloc(size, alignment, actualSize, actualAlign);
}
}   // namespace ns_Scaleform_HeapPT_SysAllocWrapper_AllocSysDirect_HeapPT_Root_2

// @f4 0x1422f4090  Scaleform/kernel/heappt/HeapPT_Root.cpp:483
namespace ns_Scaleform_HeapPT_HeapRoot_DestroyHeap {
struct MemoryHeapPT;
struct HeapRoot;

struct MemoryHeapPT
{
    virtual void vf0(int);
    uint8_t pad8[0x10];
    void* SelfSize; // +0x18
    uint8_t pad20[0xa8];
    void* pEngine; // +0xc8
};

struct HeapRoot
{
    uint8_t pad0[0x230];
    unsigned char m230; // +0x230
    void DestroyHeap(MemoryHeapPT* apArg2);
};

void Scaleform_HeapPT_AllocEngine_FreeAll(void*, MemoryHeapPT*);
void Scaleform_HeapPT_Bookkeeper_Free(void*, MemoryHeapPT*, void*);

void HeapRoot::DestroyHeap(MemoryHeapPT* heap)
{
    Scaleform_HeapPT_AllocEngine_FreeAll(heap->pEngine, heap);
    heap->vf0(0);
    Scaleform_HeapPT_Bookkeeper_Free(&m230, heap, heap->SelfSize);
}
}   // namespace ns_Scaleform_HeapPT_HeapRoot_DestroyHeap

// @f4 0x1422f40e0  Scaleform/kernel/heappt/HeapPT_Root.cpp:111
namespace ns_Scaleform_HeapPT_SysAllocGranulator_Free {
struct SysAllocGranulator;

struct SysAllocGranulator
{
    uint8_t pad0[0x8];
    void* pGranulator; // +0x8
};

void Scaleform_HeapPT_Granulator_Free(void*);

void Scaleform_HeapPT_SysAllocGranulator_Free(SysAllocGranulator* apArg1)
{
    Scaleform_HeapPT_Granulator_Free(apArg1->pGranulator);
}
}   // namespace ns_Scaleform_HeapPT_SysAllocGranulator_Free

// @f4 0x1422f40f0  Scaleform/kernel/heappt/HeapPT_Root.cpp:216
namespace ns_Scaleform_HeapPT_SysAllocWrapper_Free {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform
{
    class SysAllocPaged
    {
    public:
        virtual void unknown000();
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual bool unknown028(void* ptr, uint64_t size, uint64_t align);
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void unknown050();
        virtual void unknown058();
        virtual void unknown060();
        virtual void unknown068();
        virtual void unknown070();
    };

    namespace HeapPT
    {
        class SysAllocWrapper : public SysAllocPaged
        {
        public:
            bool Free(void* ptr, uint64_t size, uint64_t align);

            uint8_t unknown008[0x138];
            SysAllocPaged* pSrcAlloc;
            SysAllocPaged* pSysAlloc;
            uint64_t SysGranularity;
            uint64_t MinAlign;
            uint64_t UsedSpace;
        };
    }
}

bool Scaleform::HeapPT::SysAllocWrapper::Free(void* ptr, uint64_t size, uint64_t align)
{
    UsedSpace -= size;
    return pSysAlloc->unknown028(ptr, size, align);
}
}   // namespace ns_Scaleform_HeapPT_SysAllocWrapper_Free

// @f4 0x1422f41a0  Scaleform/kernel/heappt/HeapPT_Root.cpp:150
typedef void (*Callback0V)(void);

void Scaleform_HeapPT_SysAllocGranulator_FreeSysDirect(int64_t self,uint64_t ptr,int64_t size)
{
  *(int64_t *)(self + 0x30) = *(int64_t *)(self + 0x30) - size;
                     ((Callback0V)(*(uint64_t *)(*(int64_t *)**(uint64_t **)(self + 8) + 0x28)))();
  return;
}

// @f4 0x1422f41c0  Scaleform/kernel/heappt/HeapPT_Root.cpp:261
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HeapPT_SysAllocWrapper_FreeSysDirect(int64_t self,uint64_t ptr,int64_t size)
{
  uint64_t value1;
  int64_t value2;

  value1 = *(uint64_t *)(self + 0x150);
  value2 = ((size + -1 + value1) / value1) * value1;
  *(int64_t *)(self + 0x160) = *(int64_t *)(self + 0x160) - value2;
                     ((Callback4V)(*(uint64_t *)(**(int64_t **)(self + 0x140) + 0x28)))((uint64_t)(*(int64_t **)(self + 0x140)), (uint64_t)(ptr), (uint64_t)(value2), (uint64_t)(*(uint64_t *)(self + 0x158)));
  return;
}

// @f4 0x1422f4200  Scaleform/kernel/heappt/HeapPT_Root.cpp:235
namespace ns_Scaleform_HeapPT_SysAllocWrapper_FreeSysDirect_HeapPT_Root_2 {
namespace Scaleform {
class SysAllocPaged {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool FreeSysDirect(void* ptr, size_t size, size_t alignment);
};
namespace HeapPT {
class SysAllocWrapper : public SysAllocPaged {
public:
    virtual bool FreeSysDirect(void* ptr, size_t size, size_t alignment);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    SysAllocPaged* pSrcAlloc;      // 148
    uint64_t unk150;
    uint64_t unk158;
    size_t SysDirectFootprint;     // 160
};
}}

// src: PC_PDB_2019 0x1422f4200
bool Scaleform::HeapPT::SysAllocWrapper::FreeSysDirect(void* ptr, size_t size, size_t alignment) {
    SysDirectFootprint -= size;
    return pSrcAlloc->FreeSysDirect(ptr, size, alignment);
}
}   // namespace ns_Scaleform_HeapPT_SysAllocWrapper_FreeSysDirect_HeapPT_Root_2

// @f4 0x1422f4220  Scaleform/kernel/heappt/HeapPT_Granulator.h:128
namespace ns_Scaleform_HeapPT_Granulator_GetBase {
struct Granulator;
struct SysAllocPaged;

struct Granulator
{
    SysAllocPaged* pSysAlloc; // +0x0
    void GetBase();
};

struct SysAllocPaged
{
    virtual void vf0();
    virtual void initHeapEngine();
    virtual void shutdownHeapEngine();
    virtual void GetInfo();
    virtual void Alloc();
    virtual void Free();
    virtual void ReallocInPlace();
    virtual void AllocSysDirect();
    virtual void FreeSysDirect();
    virtual void GetBase();
};


void Granulator::GetBase()
{
    pSysAlloc->GetBase();
}
}   // namespace ns_Scaleform_HeapPT_Granulator_GetBase

// @f4 0x1422f4230  Scaleform/kernel/heappt/HeapPT_Root.cpp:175
namespace ns_Scaleform_HeapPT_SysAllocGranulator_GetBase {
struct SysAllocGranulator;
struct Granulator;
struct SysAllocPaged;

struct SysAllocGranulator
{
    uint8_t pad0[0x8];
    Granulator* pGranulator; // +0x8
};

struct Granulator
{
    SysAllocPaged* pSysAlloc; // +0x0
};

struct SysAllocPaged
{
    virtual void vf0();
    virtual void initHeapEngine();
    virtual void shutdownHeapEngine();
    virtual void GetInfo();
    virtual void Alloc();
    virtual void Free();
    virtual void ReallocInPlace();
    virtual void AllocSysDirect();
    virtual void FreeSysDirect();
    virtual void GetBase();
};


void Scaleform_HeapPT_SysAllocGranulator_GetBase(SysAllocGranulator* apArg1)
{
    apArg1->pGranulator->pSysAlloc->GetBase();
}
}   // namespace ns_Scaleform_HeapPT_SysAllocGranulator_GetBase

// @f4 0x1422f4240  Scaleform/kernel/heappt/HeapPT_Bookkeeper.h:57
namespace ns_Scaleform_HeapPT_Bookkeeper_GetFootprint {
struct Bookkeeper;

struct Bookkeeper
{
    uint8_t pad0[0x650];
    void* Footprint; // +0x650
    void* GetFootprint();
};


void* Bookkeeper::GetFootprint()
{
    return Footprint;
}
}   // namespace ns_Scaleform_HeapPT_Bookkeeper_GetFootprint

// @f4 0x1422f4250  Scaleform/kernel/heappt/HeapPT_Granulator.h:125
namespace ns_Scaleform_HeapPT_Granulator_GetFootprint {
struct Granulator;

struct Granulator
{
    uint8_t pad0[0x90];
    void* Footprint; // +0x90
    void* GetFootprint();
};


void* Granulator::GetFootprint()
{
    return Footprint;
}
}   // namespace ns_Scaleform_HeapPT_Granulator_GetFootprint

// @f4 0x1422f4260  Scaleform/kernel/heappt/HeapPT_Starter.h:73
namespace ns_Scaleform_HeapPT_Starter_GetFootprint {
struct Starter;

struct Starter
{
    uint8_t pad0[0x90];
    void* Allocator_Footprint; // +0x90
    void* GetFootprint();
};


void* Starter::GetFootprint()
{
    return Allocator_Footprint;
}
}   // namespace ns_Scaleform_HeapPT_Starter_GetFootprint

// @f4 0x1422f4270  Scaleform/kernel/heappt/HeapPT_Root.cpp:171
namespace ns_Scaleform_HeapPT_SysAllocGranulator_GetFootprint {
struct Granulator
{
    uint8_t unk00[0x90];
    uint64_t Footprint;
};

struct SysAllocGranulator
{
    uint64_t unk00;
    Granulator* pGranulator;
    uint8_t unk10[0x20];
    uint64_t SysDirectFootprint;
};

uint64_t Scaleform_HeapPT_SysAllocGranulator_GetFootprint(SysAllocGranulator* self)
{
    return self->pGranulator->Footprint + self->SysDirectFootprint;
}
}   // namespace ns_Scaleform_HeapPT_SysAllocGranulator_GetFootprint

// @f4 0x1422f4280  Scaleform/kernel/heappt/HeapPT_Root.cpp:268
namespace ns_Scaleform_HeapPT_SysAllocWrapper_GetFootprint {
struct SysAllocWrapper;
struct SysAllocPaged;

struct SysAllocWrapper
{
    uint8_t pad0[0x148];
    SysAllocPaged* pSysAlloc; // +0x148
};

struct SysAllocPaged
{
    virtual void vf0();
    virtual void initHeapEngine();
    virtual void shutdownHeapEngine();
    virtual void GetInfo();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
};


void Scaleform_HeapPT_SysAllocWrapper_GetFootprint(SysAllocWrapper* apArg1)
{
    apArg1->pSysAlloc->vf11();
}
}   // namespace ns_Scaleform_HeapPT_SysAllocWrapper_GetFootprint

// @f4 0x1422f4290  Scaleform/kernel/heappt/HeapPT_Root.cpp:77
namespace ns_Scaleform_HeapPT_SysAllocGranulator_GetInfo {
struct Info;
struct SysAllocGranulator;

struct Info
{
    void* MinAlign; // +0x0
    void* MaxAlign; // +0x8
    void* Granularity; // +0x10
    void* SysDirectThreshold; // +0x18
    void* MaxHeapGranularity; // +0x20
    unsigned char HasRealloc; // +0x28
};

struct SysAllocGranulator
{
    uint8_t pad0[0x10];
    void* SysDirectThreshold; // +0x10
    void* MaxHeapGranularity; // +0x18
};


void* Scaleform_HeapPT_SysAllocGranulator_GetInfo(SysAllocGranulator* apArg1, Info* i)
{
    i->MinAlign = 0;
    i->MaxAlign = 0;
    i->Granularity = 0;
    i->SysDirectThreshold = apArg1->SysDirectThreshold;
    void* value = apArg1->MaxHeapGranularity;
    i->HasRealloc = 1;
    i->MaxHeapGranularity = value;
    return value;
}
}   // namespace ns_Scaleform_HeapPT_SysAllocGranulator_GetInfo

// @f4 0x1422f42c0  Scaleform/kernel/heappt/HeapPT_Root.cpp:204
namespace ns_Scaleform_HeapPT_SysAllocWrapper_GetInfo {
struct Info;
struct SysAllocWrapper;
struct SysAllocPaged;

struct Info
{
    void* MinAlign; // +0x0
    void* MaxAlign; // +0x8
    void* Granularity; // +0x10
    void* SysDirectThreshold; // +0x18
    void* MaxHeapGranularity; // +0x20
    void* m28; // +0x28
};

struct SysAllocWrapper
{
    uint8_t pad0[0x148];
    SysAllocPaged* m148; // +0x148
};

struct SysAllocPaged
{
    virtual void vf0();
    virtual void initHeapEngine();
    virtual void shutdownHeapEngine();
    virtual void GetInfo(Info*);
};


void Scaleform_HeapPT_SysAllocWrapper_GetInfo(SysAllocWrapper* apArg1, Info* i)
{
    i->MinAlign = 0;
    i->MaxAlign = 0;
    i->Granularity = 0;
    i->SysDirectThreshold = 0;
    i->MaxHeapGranularity = 0;
    i->m28 = 0;
    apArg1->m148->GetInfo(i);
}
}   // namespace ns_Scaleform_HeapPT_SysAllocWrapper_GetInfo

// @f4 0x1422f42f0  Scaleform/kernel/heappt/HeapPT_Granulator.h:129
namespace ns_Scaleform_HeapPT_Granulator_GetSize {
struct Granulator;
struct SysAllocPaged;

struct Granulator
{
    SysAllocPaged* pSysAlloc; // +0x0
    void GetSize();
};

struct SysAllocPaged
{
    virtual void vf0();
    virtual void initHeapEngine();
    virtual void shutdownHeapEngine();
    virtual void GetInfo();
    virtual void Alloc();
    virtual void Free();
    virtual void ReallocInPlace();
    virtual void AllocSysDirect();
    virtual void FreeSysDirect();
    virtual void GetBase();
    virtual void GetSize();
};


void Granulator::GetSize()
{
    pSysAlloc->GetSize();
}
}   // namespace ns_Scaleform_HeapPT_Granulator_GetSize

// @f4 0x1422f4300  Scaleform/kernel/heappt/HeapPT_Root.cpp:176
namespace ns_Scaleform_HeapPT_SysAllocGranulator_GetSize {
struct SysAllocGranulator;
struct Granulator;
struct SysAllocPaged;

struct SysAllocGranulator
{
    uint8_t pad0[0x8];
    Granulator* pGranulator; // +0x8
};

struct Granulator
{
    SysAllocPaged* pSysAlloc; // +0x0
};

struct SysAllocPaged
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
};


void Scaleform_HeapPT_SysAllocGranulator_GetSize(SysAllocGranulator* apArg1)
{
    apArg1->pGranulator->pSysAlloc->vf10();
}
}   // namespace ns_Scaleform_HeapPT_SysAllocGranulator_GetSize

// @f4 0x1422f43e0  Scaleform/kernel/heappt/HeapPT_Root.cpp:380
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

uint8_t * Scaleform_HeapPT_HeapRoot_GetSysAlloc(uint8_t *self,uint64_t arena)
{
    struct { uint8_t * v; } w_lpCriticalSection;

    w_lpCriticalSection.v = (uint8_t *)(self + 0x888);
    EnterCriticalSection(w_lpCriticalSection.v);
    if (arena != 0) {
        self = *(uint8_t **)(*(int64_t *)(self + 0x8b0) + -8 + arena * 8);
    }
    LeaveCriticalSection(w_lpCriticalSection.v);
    return self;
}

// @f4 0x1422f44c0  Scaleform/kernel/heappt/HeapPT_Root.cpp:172
namespace ns_Scaleform_HeapPT_SysAllocGranulator_GetUsedSpace {
struct Granulator {
    uint8_t unk00[0x90];
    uint64_t Footprint;
    uint64_t Allocator_MinShift;
    uint8_t unkA0[0x20];
    uint64_t Allocator_FreeBlocks;
};

struct SysAllocGranulator {
    uint64_t unk00;
    Granulator* pGranulator;
    uint8_t unk10[0x20];
    uint64_t SysDirectFootprint;
};

uint64_t Scaleform_HeapPT_SysAllocGranulator_GetUsedSpace(SysAllocGranulator* obj)
{
    Granulator* inner = obj->pGranulator;
    uint64_t shift = inner->Allocator_MinShift;
    uint64_t scaled = inner->Allocator_FreeBlocks << shift;
    return inner->Footprint - scaled + obj->SysDirectFootprint;
}
}   // namespace ns_Scaleform_HeapPT_SysAllocGranulator_GetUsedSpace

// @f4 0x1422f44f0  Scaleform/kernel/heappt/HeapPT_Root.cpp:269
namespace ns_Scaleform_HeapPT_SysAllocWrapper_GetUsedSpace {
struct SysAllocWrapper;

struct SysAllocWrapper
{
    uint8_t pad0[0x160];
    void* m160; // +0x160
};


void* Scaleform_HeapPT_SysAllocWrapper_GetUsedSpace(SysAllocWrapper* apArg1)
{
    return apArg1->m160;
}
}   // namespace ns_Scaleform_HeapPT_SysAllocWrapper_GetUsedSpace

// @f4 0x1422f45e0  Scaleform/kernel/heappt/HeapPT_Root.cpp:104
namespace ns_Scaleform_HeapPT_SysAllocGranulator_ReallocInPlace {
struct SysAllocGranulator;

struct SysAllocGranulator
{
    uint8_t pad0[0x8];
    void* pGranulator; // +0x8
};

void Scaleform_HeapPT_Granulator_ReallocInPlace(void*);

void Scaleform_HeapPT_SysAllocGranulator_ReallocInPlace(SysAllocGranulator* apArg1)
{
    Scaleform_HeapPT_Granulator_ReallocInPlace(apArg1->pGranulator);
}
}   // namespace ns_Scaleform_HeapPT_SysAllocGranulator_ReallocInPlace

// @f4 0x1422f45f0  Scaleform/kernel/heappt/HeapPT_Root.cpp:222
namespace ns_Scaleform_HeapPT_SysAllocWrapper_ReallocInPlace {
// src: PC_PDB_2019 0x1422f45f0
// Scaleform::HeapPT::SysAllocWrapper::ReallocInPlace

namespace Scaleform { namespace HeapPT {

class SysAllocPaged
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual bool ReallocInPlace(void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 align);    // slot 6 (0x30)
};

class SysAllocWrapper : public SysAllocPaged
{
public:
    virtual void reservedSlot();
    virtual bool ReallocInPlace(void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 align);

private:
    unsigned char m_state[0x140];       // 0x08
    SysAllocPaged* m_pagedAlloc;        // 0x148
    unsigned char m_gap[0x10];          // 0x150
    unsigned __int64 m_allocated;       // 0x160
};

bool SysAllocWrapper::ReallocInPlace(void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 align)
{
    m_allocated += newSize - oldSize;
    return m_pagedAlloc->ReallocInPlace(oldPtr, oldSize, newSize, align);
}

} } // namespace Scaleform::HeapPT
}   // namespace ns_Scaleform_HeapPT_SysAllocWrapper_ReallocInPlace

// @f4 0x1422f4610  Scaleform/kernel/heappt/HeapPT_PageTable.h:189
namespace ns_Scaleform_HeapPT_PageTable_SetStarter {
// src: PC_PDB_2019 0x1422f4610
namespace Scaleform { namespace HeapPT { class Starter; } }
namespace Scaleform {
namespace HeapPT {
class PageTable {
public:
    void SetStarter(class Scaleform::HeapPT::Starter *);
};
}
}

void Scaleform::HeapPT::PageTable::SetStarter(class Scaleform::HeapPT::Starter * s)
{
    *reinterpret_cast<class Scaleform::HeapPT::Starter **>(const_cast<char*>(reinterpret_cast<const char*>(this))) = s;
}
}   // namespace ns_Scaleform_HeapPT_PageTable_SetStarter

// @f4 0x1422f4620  Scaleform/kernel/heappt/HeapPT_Root.cpp:158
namespace ns_Scaleform_HeapPT_SysAllocGranulator_VisitMem {
struct SysAllocGranulator;

struct SysAllocGranulator
{
    uint8_t pad0[0x8];
    void* pGranulator; // +0x8
};

void Scaleform_HeapPT_Granulator_VisitMem(void*, void*, int, int);

void Scaleform_HeapPT_SysAllocGranulator_VisitMem(SysAllocGranulator* apArg1, void* visitor)
{
    Scaleform_HeapPT_Granulator_VisitMem(apArg1->pGranulator, visitor, 0, 1);
}
}   // namespace ns_Scaleform_HeapPT_SysAllocGranulator_VisitMem

// @f4 0x1422f4640  Scaleform/kernel/heappt/HeapPT_Root.cpp:241
namespace ns_Scaleform_HeapPT_SysAllocWrapper_VisitMem {
struct SysAllocWrapper;
struct SysAllocPaged;

struct SysAllocWrapper
{
    uint8_t pad0[0x148];
    SysAllocPaged* pSysAlloc; // +0x148
};

struct SysAllocPaged
{
    virtual void vf0();
    virtual void initHeapEngine();
    virtual void shutdownHeapEngine();
    virtual void GetInfo();
    virtual void Alloc();
    virtual void Free();
    virtual void ReallocInPlace();
    virtual void AllocSysDirect();
    virtual void FreeSysDirect();
    virtual void GetBase();
    virtual void GetSize();
    virtual void GetFootprint();
    virtual void GetUsedSpace();
    virtual void VisitMem();
};


void Scaleform_HeapPT_SysAllocWrapper_VisitMem(SysAllocWrapper* apArg1)
{
    apArg1->pSysAlloc->VisitMem();
}
}   // namespace ns_Scaleform_HeapPT_SysAllocWrapper_VisitMem

// @f4 0x1422f46d0  Scaleform/kernel/heappt/HeapPT_Root.cpp:166
namespace ns_Scaleform_HeapPT_SysAllocGranulator_VisitSegments {
struct SysAllocGranulator;

struct SysAllocGranulator
{
    uint8_t pad0[0x8];
    void* pGranulator; // +0x8
};

void Scaleform_HeapPT_Granulator_VisitSegments(void*);

void Scaleform_HeapPT_SysAllocGranulator_VisitSegments(SysAllocGranulator* apArg1)
{
    Scaleform_HeapPT_Granulator_VisitSegments(apArg1->pGranulator);
}
}   // namespace ns_Scaleform_HeapPT_SysAllocGranulator_VisitSegments

// @f4 0x1422f46e0  Scaleform/kernel/heappt/HeapPT_Root.cpp:247
namespace ns_Scaleform_HeapPT_SysAllocWrapper_VisitSegments {
struct SysAllocWrapper;
struct SysAllocPaged;

struct SysAllocWrapper
{
    uint8_t pad0[0x148];
    SysAllocPaged* pSysAlloc; // +0x148
};

struct SysAllocPaged
{
    virtual void vf0();
    virtual void initHeapEngine();
    virtual void shutdownHeapEngine();
    virtual void GetInfo();
    virtual void Alloc();
    virtual void Free();
    virtual void ReallocInPlace();
    virtual void AllocSysDirect();
    virtual void FreeSysDirect();
    virtual void GetBase();
    virtual void GetSize();
    virtual void GetFootprint();
    virtual void GetUsedSpace();
    virtual void VisitMem();
    virtual void VisitSegments();
};


void Scaleform_HeapPT_SysAllocWrapper_VisitSegments(SysAllocWrapper* apArg1)
{
    apArg1->pSysAlloc->VisitSegments();
}
}   // namespace ns_Scaleform_HeapPT_SysAllocWrapper_VisitSegments
