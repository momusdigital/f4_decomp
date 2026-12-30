// Functions of Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include "havok_base.h"
#include "shared/Output.h"
#include "shared/StackBlock.h"
#include "shared/TimerBuffer.h"
#include "shared/TimerEntry.h"
#include "shared/Worker.h"
#include "types/hclVectorBuffer.h"
#include "types/hclTransformSet.h"

// @f4 0x141e89420  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNOperatorCpu.cpp:22
extern "C" {
    extern void* hclObjectSpaceSkinPNOperator_vftable[];
    void __fastcall hclObjectSpaceSkinOperator_ctor(void* p, uint32_t id);
    void __fastcall hkStringPtr_operator_assign_char(void* dst, const char* s);
}

struct Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x90];
    Base(uint32_t id) { hclObjectSpaceSkinOperator_ctor(this, id); }
};

struct Mid : public Base {
    Mid(uint32_t id) : Base(id) {
        vtbl = hclObjectSpaceSkinPNOperator_vftable;
    }
};

struct LocalOp : public Mid {
    Arr a1;
    Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    LocalOp();
};

LocalOp::LocalOp() : Mid(0x17) {
    hkStringPtr_operator_assign_char(nameSlot, "Object-Space Skin Operator (PN)");
}

// @f4 0x141e89490  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNOperatorCpu.cpp:27
namespace ns_hclObjectSpaceSkinPNOperator_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* hclObjectSpaceSkinPNOperator_vftable[];
struct hclObjectSpaceSkinPNOperator {void* vtable;unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088; unsigned long long unk090; unsigned long long unk098;ArrayStorage first,second;void hclObjectSpaceSkinOperator_dtor();void hclObjectSpaceSkinPNOperator_dtor();};
void hclObjectSpaceSkinPNOperator::hclObjectSpaceSkinPNOperator_dtor(){vtable=hclObjectSpaceSkinPNOperator_vftable;second.release(512);first.release(256);hclObjectSpaceSkinOperator_dtor();}
}   // namespace ns_hclObjectSpaceSkinPNOperator_dtor

// @f4 0x141e89550  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNOperatorCpu.cpp:32
class hclObjectSpaceSkinPNOperator;

unsigned int hclObjectSpaceSkinPNOperator_spuElfsSupported(const hclObjectSpaceSkinPNOperator*)
{
    return 0x1u;
}

// @f4 0x141e89560  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNOperatorCpu.cpp:37
unsigned char* hclObjectSpaceSkinPNOperator_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141e89570  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNOperatorCpu.cpp:87
struct Object;

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	unsigned int u40;
	char pad44[0x4];
	Member48_Object k48;
};

void hclObjectSpaceDeformer_flagVerticesWritten(void*, unsigned __int64, unsigned int, unsigned int);

void hclObjectSpaceSkinPNOperator_getBufferUsage(Object* apThis, unsigned __int64 auiArg1)
{
	hclObjectSpaceDeformer_flagVerticesWritten(&apThis->k48, auiArg1, apThis->u40, 0);
	hclObjectSpaceDeformer_flagVerticesWritten(&apThis->k48, auiArg1, apThis->u40, 1);
}

// @f4 0x141e895c0  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNOperatorCpu.cpp:42
namespace ns_hclObjectSpaceSkinPNOperator_executeCpu {
extern "C" DWORD hkMonitorStream_m_instance;
extern "C" const char str_Et[];

struct TimerEntry
{
    const char* m_name;
    unsigned int m_time;
    unsigned int m_pad;
};

struct TimerBuffer
{
    char m_pad0[8];
    TimerEntry* m_current;
    char m_pad1[8];
    TimerEntry* m_end;
};

static __forceinline void timerBegin(TimerBuffer* tls, const char* name)
{
    TimerEntry*& current = tls->m_current;
    if (current < tls->m_end)
    {
        current->m_name = name;
        unsigned long long stamp = __rdtsc();
        current->m_time = (unsigned int)stamp;
        current = current + 1;
    }
}

namespace hclObjectSpaceDeformer { struct LocalBlockPN; struct LocalBlockUnpackedPN; }
namespace hclNSObjectSpaceDeformer {
    struct PackedBlockData; struct UnpackedBlockData;
    struct FloatComponent; struct SIMDComponent; struct IgnoreComponent;
}

class hclBuffer;

template <class T>
struct BlockArray
{
    T* m_data;
    int m_size;
    int m_capacity;
};

class hclObjectSpaceSkinOperator
{
protected:
    char m_baseData[160];

    template<class A, class B, class C, class D, class E, class F>
    void _executeCpu(A const*, hclTransformSet const&, hclBuffer const&) const;
};

class hclObjectSpaceSkinPNOperator : public hclObjectSpaceSkinOperator
{
public:
    BlockArray<hclObjectSpaceDeformer::LocalBlockPN> m_localPNs;
    BlockArray<hclObjectSpaceDeformer::LocalBlockUnpackedPN> m_localUnpackedPNs;

    void executeCpu(hclTransformSet const& transformSetIn,
                    hclBuffer const& bufferOut) const;
};

class hclBuffer { char m_data[272]; };

// src: PC_PDB_2019 0x141e895c0
void hclObjectSpaceSkinPNOperator::executeCpu(
    hclTransformSet const& transformSetIn, hclBuffer const& bufferOut) const
{
    TimerBuffer* __restrict tls = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    timerBegin(tls, "TtObject-Space Skin (PN)");

    int component = ((const char*)&bufferOut)[0x20];
    component &= 1;
    int normal = ((const char*)&bufferOut)[0x48];
    normal &= 1;
    component = (component << 4) + normal;

    if (m_localPNs.m_size > 0)
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localPNs.m_data, transformSetIn, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localPNs.m_data, transformSetIn, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPN,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localPNs.m_data, transformSetIn, bufferOut);
            break;
        }
    }
    else
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localUnpackedPNs.m_data, transformSetIn, bufferOut);
            break;
        case 0x10:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localUnpackedPNs.m_data, transformSetIn, bufferOut);
            break;
        case 0x11:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPN,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent,
                        hclNSObjectSpaceDeformer::IgnoreComponent>(
                            m_localUnpackedPNs.m_data, transformSetIn, bufferOut);
            break;
        }
    }

    timerBegin(tls, str_Et);
}
}   // namespace ns_hclObjectSpaceSkinPNOperator_executeCpu

// @f4 0x141e89890  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cxx:18
namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockPN_PackedBlockData_FloatComponent_IgnoreComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

class hkMatrix4f;
struct hclTransformSet {
    uint64_t field_00;
    uint64_t field_08;
    hkMatrix4f* m_transforms_m_data;
    int32_t count;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t hkMonitorStream_m_instance;
extern char str_Et;
extern Heap hkContainerHeapAllocator_s_alloc;

char* hkLifoAllocator_allocateFromNewSlab(StackBlock* block, int32_t byteCount);
void hkLifoAllocator_slowBlockFree(StackBlock* block, char* memory, int32_t byteCount);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPN_PackedBlockData_FloatComponent(void* target, void* argument, char* memory, Output* output);
void hclObjectSpaceDeformer_buildCompositeMatricesCpu(void* target, void* input, void* first, uint32_t count, char* memory);
void hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        hkLifoAllocator_slowBlockFree(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void hclObjectSpaceSkinOperator_executeCpu_LocalBlockPN_PackedBlockData_FloatComponent_IgnoreComponent(Worker* worker, void* currentBlendValues, hclTransformSet* transformSetIn, Output* bufferOut)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = transformSetIn->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = transformSetIn->m_transforms_m_data;
    if (useWorker)
        hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(bufferOut->field_c0, input, worker->field_30, first, count, memory);
    else
        hclObjectSpaceDeformer_buildCompositeMatricesCpu(bufferOut->field_c0, input, first, count, memory);

    RecordTimer(timers, &str_Et);
    hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPN_PackedBlockData_FloatComponent(worker->field_48, currentBlendValues, memory, bufferOut);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockPN_PackedBlockData_FloatComponent_IgnoreComponent

// @f4 0x141e89a50  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cxx:18
namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockPN_PackedBlockData_SIMDComponent_IgnoreComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

class hkMatrix4f;
struct hclTransformSet {
    uint64_t field_00;
    uint64_t field_08;
    hkMatrix4f* m_transforms_m_data;
    int32_t count;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t hkMonitorStream_m_instance;
extern char str_Et;
extern Heap hkContainerHeapAllocator_s_alloc;

char* hkLifoAllocator_allocateFromNewSlab(StackBlock* block, int32_t byteCount);
void hkLifoAllocator_slowBlockFree(StackBlock* block, char* memory, int32_t byteCount);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPN_PackedBlockData_SIMDComponent_IgnoreComponent(void* target, void* argument, char* memory, Output* output);
void hclObjectSpaceDeformer_buildCompositeMatricesCpu(void* target, void* input, void* first, uint32_t count, char* memory);
void hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        hkLifoAllocator_slowBlockFree(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void hclObjectSpaceSkinOperator_executeCpu_LocalBlockPN_PackedBlockData_SIMDComponent_IgnoreComponent(Worker* worker, void* currentBlendValues, hclTransformSet* transformSetIn, Output* bufferOut)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = transformSetIn->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = transformSetIn->m_transforms_m_data;
    if (useWorker)
        hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(bufferOut->field_c0, input, worker->field_30, first, count, memory);
    else
        hclObjectSpaceDeformer_buildCompositeMatricesCpu(bufferOut->field_c0, input, first, count, memory);

    RecordTimer(timers, &str_Et);
    hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPN_PackedBlockData_SIMDComponent_IgnoreComponent(worker->field_48, currentBlendValues, memory, bufferOut);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockPN_PackedBlockData_SIMDComponent_IgnoreComponent

// @f4 0x141e89c10  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cxx:18
namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockPN_PackedBlockData_SIMDComponent_FloatComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

class hkMatrix4f;
struct hclTransformSet {
    uint64_t field_00;
    uint64_t field_08;
    hkMatrix4f* m_transforms_m_data;
    int32_t count;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t hkMonitorStream_m_instance;
extern char str_Et;
extern Heap hkContainerHeapAllocator_s_alloc;

char* hkLifoAllocator_allocateFromNewSlab(StackBlock* block, int32_t byteCount);
void hkLifoAllocator_slowBlockFree(StackBlock* block, char* memory, int32_t byteCount);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPN_PackedBlockData_SIMDComponent_FloatComponent(void* target, void* argument, char* memory, Output* output);
void hclObjectSpaceDeformer_buildCompositeMatricesCpu(void* target, void* input, void* first, uint32_t count, char* memory);
void hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        hkLifoAllocator_slowBlockFree(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void hclObjectSpaceSkinOperator_executeCpu_LocalBlockPN_PackedBlockData_SIMDComponent_FloatComponent(Worker* worker, void* currentBlendValues, hclTransformSet* transformSetIn, Output* bufferOut)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = transformSetIn->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = transformSetIn->m_transforms_m_data;
    if (useWorker)
        hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(bufferOut->field_c0, input, worker->field_30, first, count, memory);
    else
        hclObjectSpaceDeformer_buildCompositeMatricesCpu(bufferOut->field_c0, input, first, count, memory);

    RecordTimer(timers, &str_Et);
    hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPN_PackedBlockData_SIMDComponent_FloatComponent(worker->field_48, currentBlendValues, memory, bufferOut);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockPN_PackedBlockData_SIMDComponent_FloatComponent

// @f4 0x141e89dd0  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cxx:18
namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockUnpackedPN_UnpackedBlockData_FloatComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

class hkMatrix4f;
struct hclTransformSet {
    uint64_t field_00;
    uint64_t field_08;
    hkMatrix4f* m_transforms_m_data;
    int32_t count;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t hkMonitorStream_m_instance;
extern char str_Et;
extern Heap hkContainerHeapAllocator_s_alloc;

char* hkLifoAllocator_allocateFromNewSlab(StackBlock* block, int32_t byteCount);
void hkLifoAllocator_slowBlockFree(StackBlock* block, char* memory, int32_t byteCount);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPN_UnpackedBlockData_FloatComponent(void* target, void* argument, char* memory, Output* output);
void hclObjectSpaceDeformer_buildCompositeMatricesCpu(void* target, void* input, void* first, uint32_t count, char* memory);
void hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        hkLifoAllocator_slowBlockFree(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void hclObjectSpaceSkinOperator_executeCpu_LocalBlockUnpackedPN_UnpackedBlockData_FloatComponent(Worker* worker, void* currentBlendValues, hclTransformSet* transformSetIn, Output* bufferOut)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = transformSetIn->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = transformSetIn->m_transforms_m_data;
    if (useWorker)
        hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(bufferOut->field_c0, input, worker->field_30, first, count, memory);
    else
        hclObjectSpaceDeformer_buildCompositeMatricesCpu(bufferOut->field_c0, input, first, count, memory);

    RecordTimer(timers, &str_Et);
    hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPN_UnpackedBlockData_FloatComponent(worker->field_48, currentBlendValues, memory, bufferOut);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockUnpackedPN_UnpackedBlockData_FloatComponent

// @f4 0x141e89f90  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cxx:18
namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockUnpackedPN_UnpackedBlockData_SIMDComponent_IgnoreComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

class hkMatrix4f;
struct hclTransformSet {
    uint64_t field_00;
    uint64_t field_08;
    hkMatrix4f* m_transforms_m_data;
    int32_t count;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t hkMonitorStream_m_instance;
extern char str_Et;
extern Heap hkContainerHeapAllocator_s_alloc;

char* hkLifoAllocator_allocateFromNewSlab(StackBlock* block, int32_t byteCount);
void hkLifoAllocator_slowBlockFree(StackBlock* block, char* memory, int32_t byteCount);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPN_UnpackedBlockData_SIMDComponent_IgnoreComponent(void* target, void* argument, char* memory, Output* output);
void hclObjectSpaceDeformer_buildCompositeMatricesCpu(void* target, void* input, void* first, uint32_t count, char* memory);
void hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        hkLifoAllocator_slowBlockFree(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void hclObjectSpaceSkinOperator_executeCpu_LocalBlockUnpackedPN_UnpackedBlockData_SIMDComponent_IgnoreComponent(Worker* worker, void* currentBlendValues, hclTransformSet* transformSetIn, Output* bufferOut)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = transformSetIn->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = transformSetIn->m_transforms_m_data;
    if (useWorker)
        hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(bufferOut->field_c0, input, worker->field_30, first, count, memory);
    else
        hclObjectSpaceDeformer_buildCompositeMatricesCpu(bufferOut->field_c0, input, first, count, memory);

    RecordTimer(timers, &str_Et);
    hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPN_UnpackedBlockData_SIMDComponent_IgnoreComponent(worker->field_48, currentBlendValues, memory, bufferOut);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockUnpackedPN_UnpackedBlockData_SIMDComponent_IgnoreComponent

// @f4 0x141e8a150  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cxx:18
namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockUnpackedPN_UnpackedBlockData_SIMDComponent_FloatComponent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct HeapTable;
struct Heap {
    HeapTable* table;
};
struct HeapTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void (*release)(Heap* heap, void* memory, uint32_t size);
};

class hkMatrix4f;
struct hclTransformSet {
    uint64_t field_00;
    uint64_t field_08;
    hkMatrix4f* m_transforms_m_data;
    int32_t count;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint32_t hkMonitorStream_m_instance;
extern char str_Et;
extern Heap hkContainerHeapAllocator_s_alloc;

char* hkLifoAllocator_allocateFromNewSlab(StackBlock* block, int32_t byteCount);
void hkLifoAllocator_slowBlockFree(StackBlock* block, char* memory, int32_t byteCount);
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPN_UnpackedBlockData_SIMDComponent_FloatComponent(void* target, void* argument, char* memory, Output* output);
void hclObjectSpaceDeformer_buildCompositeMatricesCpu(void* target, void* input, void* first, uint32_t count, char* memory);
void hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(void* target, void* input, void* second, void* first, int32_t count, char* memory);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

inline char* AllocateStack(int32_t count)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t size = (count * 64 + 127) & 0xffffff80;
    char* start = block->cursor;
    char* next = start + size;
    if (size <= block->limit && next <= block->end) {
        block->cursor = next;
        return start;
    }
    return hkLifoAllocator_allocateFromNewSlab(block, size);
}

inline void ReleaseStack(char* memory, int32_t size)
{
    StackBlock* block = (StackBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t rounded = (size + 15) & 0xfffffff0;
    if (size > block->limit || memory + rounded != block->cursor || block->previous == memory)
        hkLifoAllocator_slowBlockFree(block, memory, rounded);
    else
        block->cursor = memory;
}
// Reserves scratch space on the thread's stack allocator, runs two stages over it and releases it.
void hclObjectSpaceSkinOperator_executeCpu_LocalBlockUnpackedPN_UnpackedBlockData_SIMDComponent_FloatComponent(Worker* worker, void* currentBlendValues, hclTransformSet* transformSetIn, Output* bufferOut)
{
    int32_t count = worker->count;
    bool useWorker = count > 0;
    if (!useWorker)
        count = transformSetIn->count;

    char* memory;
    if (count != 0)
        memory = AllocateStack(count);
    else
        memory = 0;

    int32_t flags = count | (int32_t)0x80000000;
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    RecordTimer(timers, "TtPrepare Matrices");

    void* first = worker->field_20;
    void* input = transformSetIn->m_transforms_m_data;
    if (useWorker)
        hclObjectSpaceDeformer_buildCompositeMatricesSubsetCpu(bufferOut->field_c0, input, worker->field_30, first, count, memory);
    else
        hclObjectSpaceDeformer_buildCompositeMatricesCpu(bufferOut->field_c0, input, first, count, memory);

    RecordTimer(timers, &str_Et);
    hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPN_UnpackedBlockData_SIMDComponent_FloatComponent(worker->field_48, currentBlendValues, memory, bufferOut);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockUnpackedPN_UnpackedBlockData_SIMDComponent_FloatComponent

// @f4 0x141e8a310  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_FloatComponent_hclObjectSpaceSkinPN {
// src: PC_PDB_2019 0x141e8a310
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkUint32 m_flags;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				m.transformPosition(m_component, m_component);
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vIndex * m_vectorBuffer.m_stride);
			blendData.m_component.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

	};

	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, hkUint16, hkUint16) {}
		__forceinline void store(hkUint16, BlendData&) const {}
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
	};

}

class hclObjectSpaceDeformer
{
public:
	struct FourBlendEntryBlock
	{
		enum { NUM_BONES = 4 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[64];
		hkUint8 m_boneWeights[64];
	};

	struct LocalBlockPN
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPN* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPN*) { return 0; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPN*) { return 0; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
	static void __cdecl _objectSpaceDeformBlock(
		const LocalBlock* currentBlendValues,
		const BlendBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
void __cdecl hclObjectSpaceDeformer::_objectSpaceDeformBlock(
	const LocalBlock* currentBlendValues,
	const BlendBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(BlendBlock)>(currentBlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	hkVector4f oneOver255;
	oneOver255.setAll(1.0f / 255.0f);

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];
		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;

		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		hkMatrix4f blendMatrix;
		if (BlendBlock::NUM_BONES == 2)
		{
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
		}
		else if (BlendBlock::NUM_BONES == 4)
		{
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			hkMatrix4f tmp3;
			tmp3.setMul(weights.getComponent<3>(), c3);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
			blendMatrix._add(tmp3);
		}

		boneIndices += BlendBlock::NUM_BONES;
		boneWeights += BlendBlock::NUM_BONES;

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
	hclObjectSpaceDeformer::LocalBlockPN,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent,
	hclObjectSpaceDeformer::FourBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPN*,
	const hclObjectSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::IgnoreComponent&,
	const hclNSObjectSpaceDeformer::IgnoreComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_FloatComponent_hclObjectSpaceSkinPN
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e8a640  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_FloatComponent_hclObjectSpaceSkinPN_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSObjectSpaceDeformer {
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(int vertexIndex, const hkVector4f &value) const {
        const hclVectorBuffer *buffer = m_buffer;
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(buffer->m_bufferStart + vertexIndex * buffer->m_stride));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUlong, const hkVector4f &) const {}
};
// Cursor over one packed local block of sixteen positions.
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    void getPosition(hkVector4f &positionOut) const { m_current[0].unpack(positionOut); }
    void getNormal(hkVector4f &normalOut) const { m_current[16].unpack(normalOut); }
    void next() { ++m_current; }
};
} // namespace hclNSObjectSpaceDeformer

extern const hkVector4f xmm_3b8080813b8080813b8080813b808081;

class hclObjectSpaceDeformer {
  public:
    struct LocalBlockPN {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
        hkUint8 m_boneWeights[NUM_VERTICES * NUM_BLENDS];

        static __forceinline void unpackWeights(const hkUint8 *boneWeight, hkVector4fParameter scale,
                                                hkVector4f &weightsOut) {
            weightsOut.set(hkFloat32(boneWeight[0]), hkFloat32(boneWeight[1]), hkFloat32(boneWeight[2]), 1.0f);
            weightsOut.mul(scale);
        }
        static __forceinline void blend(hkVector4fParameter weights, const hkMatrix4f &first, const hkMatrix4f &second,
                                        const hkMatrix4f &third, hkMatrix4f &blendedOut) {
            hkMatrix4f scaledSecond, scaledThird;
            blendedOut.getColumn(0) = first.getColumn<0>();
            blendedOut.getColumn(0).mul(weights.getComponent<0>());
            blendedOut.getColumn(1) = first.getColumn<1>();
            blendedOut.getColumn(1).mul(weights.getComponent<0>());
            blendedOut.getColumn(2) = first.getColumn<2>();
            blendedOut.getColumn(2).mul(weights.getComponent<0>());
            blendedOut.getColumn(3) = first.getColumn<3>();
            blendedOut.getColumn(3).mul(weights.getComponent<0>());
            scaledSecond.getColumn(0).setMul(weights.getComponent<1>(), second.getColumn<0>());
            scaledSecond.getColumn(1).setMul(weights.getComponent<1>(), second.getColumn<1>());
            scaledSecond.getColumn(2).setMul(weights.getComponent<1>(), second.getColumn<2>());
            scaledSecond.getColumn(3).setMul(weights.getComponent<1>(), second.getColumn<3>());
            scaledThird.getColumn(0).setMul(weights.getComponent<2>(), third.getColumn<0>());
            scaledThird.getColumn(1).setMul(weights.getComponent<2>(), third.getColumn<1>());
            scaledThird.getColumn(2).setMul(weights.getComponent<2>(), third.getColumn<2>());
            scaledThird.getColumn(3).setMul(weights.getComponent<2>(), third.getColumn<3>());
            blendedOut._add(scaledSecond);
            blendedOut._add(scaledThird);
        }
    };
    struct DeformedPN {
        hkVector4f m_position;
        hkVector4f m_normal;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _objectSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                        const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                        const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                        const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e8a640
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                     const EntryBlock *currentBlendBlock,
                                                     const hkMatrix4f *compositeMatrices,
                                                     const PositionAccess &positionAccess,
                                                     const NormalAccess &normalAccess,
                                                     const TangentAccess &tangentAccess,
                                                     const BiTangentAccess &biTangentAccess) {
    hkMath::forcePrefetch<sizeof(EntryBlock)>(currentBlendBlock);
    BlockData localValues = {currentBlendValues->m_localPosition};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    const hkUint8 *boneWeight = currentBlendBlock->m_boneWeights;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f localPosition;
        localValues.getPosition(localPosition);
        hkVector4f localNormal;
        localValues.getNormal(localNormal);
        const hkMatrix4f &first = compositeMatrices[boneIndex[0]];
        const hkMatrix4f &second = compositeMatrices[boneIndex[1]];
        const hkMatrix4f &third = compositeMatrices[boneIndex[2]];
        boneIndex += EntryBlock::NUM_BLENDS;
        hkVector4f weights;
        EntryBlock::unpackWeights(boneWeight, xmm_3b8080813b8080813b8080813b808081, weights);
        boneWeight += EntryBlock::NUM_BLENDS;
        hkMatrix4f blended;
        EntryBlock::blend(weights, first, second, third, blended);
        DeformedPN deformed;
        blended.transformPosition(localPosition, deformed.m_position);
        blended.transformDirection(localNormal, deformed.m_normal);
        positionAccess.set(vertexIndex, deformed.m_position);
        normalAccess.set(vertexIndex, deformed.m_normal);
        localValues.next();
    }
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockPN, hclNSObjectSpaceDeformer::PackedBlockData,
    hclNSObjectSpaceDeformer::FloatComponent, hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent, hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
    const hclObjectSpaceDeformer::LocalBlockPN *, const hclObjectSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSObjectSpaceDeformer::FloatComponent &,
    const hclNSObjectSpaceDeformer::FloatComponent &,
    const hclNSObjectSpaceDeformer::IgnoreComponent &, const hclNSObjectSpaceDeformer::IgnoreComponent &);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_FloatComponent_hclObjectSpaceSkinPN_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e8a900  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_FloatComponent_hclObjectSpaceSkinPN_3 {
extern "C" {
    extern __declspec(align(16)) const uint32_t hkIntVector_convertU32ToF32_two16[4];
}


static __forceinline void Prefetch128(const void* p)
{
    _mm_prefetch(static_cast<const char*>(p), _MM_HINT_NTA);
}

class hclObjectSpaceDeformer {
public:
    struct FourBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[64];
        uint8_t m_boneWeights[64];
    };
    struct ThreeBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[48];
        uint8_t m_boneWeights[48];
    };
    struct TwoBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[32];
        uint8_t m_boneWeights[32];
    };
    struct OneBlendEntryBlock {
        uint16_t m_vertexIndices[16];
        uint16_t m_boneIndices[16];
    };
    struct LocalBlockP {
        hkPackedVector3 m_localPosition[16];
    };
    struct LocalBlockPN {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct LocalBlockPNT {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
    };
    struct LocalBlockPNTB {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
        hkPackedVector3 m_localTangent[16];
        hkPackedVector3 m_localBiTangent[16];
    };
    struct LocalBlockUnpackedP {
        hkVector4f m_localPosition[16];
    };
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct LocalBlockUnpackedPNT {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
    };
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT, class ENTRY>
    static void _objectSpaceDeformBlock(
        const BLOCK* currentBlendValues,
        const ENTRY* currentBlendBlock,
        const hkMatrix4f* compositeMatrices,
        const POS& positionAccess,
        const NRM& normalAccess,
        const TAN& tangentAccess,
        const BIT& biTangentAccess);

    hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
    hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
    hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
    hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
    hkArray<uint8_t, hkContainerHeapAllocator> m_controlBytes;
    uint16_t m_startVertexIndex;
    uint16_t m_endVertexIndex;
    uint16_t m_batchSizeSpu;
    hkBool m_partialWrite;
};

namespace hclNSObjectSpaceDeformer {
    struct IgnoreComponent {};
    struct BaseComponent {};

    struct PackedBlockData {
        const hkPackedVector3* m_currentPacked;
        __forceinline explicit PackedBlockData(const hkPackedVector3* p = nullptr)
        {
            m_currentPacked = p;
        }
        __forceinline void unpack(hkVector4f& vOut) const { m_currentPacked->unpack(vOut); }
        __forceinline void next() { m_currentPacked++; }
    };

    struct UnpackedBlockData {
        const hkVector4f* m_currentUnpacked;
        __forceinline explicit UnpackedBlockData(const hkVector4f* p = nullptr)
        {
            m_currentUnpacked = p;
        }
        __forceinline void unpack(hkVector4f& vOut) const { vOut = *m_currentUnpacked; }
        __forceinline void next() { m_currentUnpacked++; }
    };

    struct FloatComponent : public BaseComponent {
        const hclVectorBuffer& m_vectorBuffer;
        __forceinline void store(uint16_t vertexIndex, hkVector4fParameter v) const
        {
            hkFloat32* p = reinterpret_cast<hkFloat32*>(static_cast<uint8_t*>(m_vectorBuffer.m_bufferStart) +
                                                        m_vectorBuffer.m_stride * vertexIndex);
            v.store<3, HK_IO_BYTE_ALIGNED>(p);
        }
    };
}
// src: PC_PDB_2019 0x141e8a900
template <>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockPN,
    hclNSObjectSpaceDeformer::PackedBlockData,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::TwoBlendEntryBlock>(
    const LocalBlockPN* currentBlendValues,
    const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSObjectSpaceDeformer::FloatComponent& positionAccess,
    const hclNSObjectSpaceDeformer::FloatComponent& normalAccess,
    const hclNSObjectSpaceDeformer::IgnoreComponent&,
    const hclNSObjectSpaceDeformer::IgnoreComponent&)
{
    const char* pf = reinterpret_cast<const char*>(currentBlendBlock);
    Prefetch128(pf);
    Prefetch128(pf + 64);
    hclNSObjectSpaceDeformer::PackedBlockData posData(currentBlendValues->m_localPosition);
    hclNSObjectSpaceDeformer::PackedBlockData normalData(currentBlendValues->m_localNormal);
    const uint16_t* bones = currentBlendBlock->m_boneIndices;
    const uint8_t* weights = currentBlendBlock->m_boneWeights;
    hkSimdFloat32 inv255; inv255.m_real = _mm_set1_ps(1.0f / 255.0f);
    for (int v = 0; v < 16; v++) {
        uint16_t vertexIndex = currentBlendBlock->m_vertexIndices[v];
        hkVector4f pIn; posData.unpack(pIn);
        hkVector4f nIn; normalData.unpack(nIn);
        const hkMatrix4f& m0 = compositeMatrices[bones[0]];
        const hkMatrix4f& m1 = compositeMatrices[bones[1]];
        hkIntVector wInt;
        wInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(weights));
        wInt.setSplit8To32(wInt);
        hkVector4f wVec;
        hkQuadUint hi = _mm_srli_epi32(wInt.m_quad, 16);
        hkQuadUint lo = _mm_srli_epi32(_mm_slli_epi32(wInt.m_quad, 16), 16);
        wVec.m_quad = _mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(hi), *reinterpret_cast<const __m128*>(hkIntVector_convertU32ToF32_two16)), _mm_cvtepi32_ps(lo));
        wVec.mul(inv255);
        hkMatrix4f mBlend;
        mBlend.setMul(wVec.getComponent<0>(), m0);
        hkMatrix4f t1; t1.setMul(wVec.getComponent<1>(), m1);
        mBlend._add(t1);
        hkVector4f pOut; mBlend.transformPosition(pIn, pOut);
        hkVector4f nOut; mBlend.transformDirection(nIn, nOut);
        bones += 2;
        weights += 2;
        posData.next();
        normalData.next();
        positionAccess.store(vertexIndex, pOut);
        normalAccess.store(vertexIndex, nOut);
    }
}
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_FloatComponent_hclObjectSpaceSkinPN_3

// @f4 0x141e8ab40  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNO {
// src: PC_PDB_2019 0x141e8ab40
#define HK_DISABLE_MATH_CONSTRUCTORS


namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				m.transformPosition(m_component, m_component);
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(
				reinterpret_cast<char*>(m_vectorBuffer.m_bufferStart) + static_cast<hkUlong>(vIndex) * m_vectorBuffer.m_stride);
			*ptr = blendData.m_component;
		}

	};

	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, hkUint16, hkUint16) {}
		__forceinline void store(hkUint16, BlendData&) const {}
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
	};

}

class hclObjectSpaceDeformer
{
public:
	struct FourBlendEntryBlock
	{
		enum { NUM_BONES = 4 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[64];
		hkUint8 m_boneWeights[64];
	};

	struct LocalBlockPN
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPN* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPN*) { return 0; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPN*) { return 0; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
	static void __cdecl _objectSpaceDeformBlock(
		const LocalBlock* currentBlendValues,
		const BlendBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
void __cdecl hclObjectSpaceDeformer::_objectSpaceDeformBlock(
	const LocalBlock* currentBlendValues,
	const BlendBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(BlendBlock)>(currentBlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	hkVector4f oneOver255;
	oneOver255.setAll(1.0f / 255.0f);

	for (int v = 0; v < 16; ++v)
	{
		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;

		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkMatrix4f blendMatrix;
		if (BlendBlock::NUM_BONES == 2)
		{
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
		}
		else if (BlendBlock::NUM_BONES == 4)
		{
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			hkMatrix4f tmp3;
			tmp3.setMul(weights.getComponent<3>(), c3);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
			blendMatrix._add(tmp3);
		}

		boneIndices += BlendBlock::NUM_BONES;
		boneWeights += BlendBlock::NUM_BONES;

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
	hclObjectSpaceDeformer::LocalBlockPN,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent,
	hclObjectSpaceDeformer::FourBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPN*,
	const hclObjectSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::IgnoreComponent&,
	const hclNSObjectSpaceDeformer::IgnoreComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNO
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e8ae50  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNO_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSObjectSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUlong vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUlong, const hkVector4f &) const {}
};
// Cursor over one packed local block of sixteen positions.
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    void getPosition(hkVector4f &positionOut) const { m_current[0].unpack(positionOut); }
    void getNormal(hkVector4f &normalOut) const { m_current[16].unpack(normalOut); }
    void next() { ++m_current; }
};
} // namespace hclNSObjectSpaceDeformer

class hclObjectSpaceDeformer {
  public:
    struct LocalBlockPN {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
        hkUint8 m_boneWeights[NUM_VERTICES * NUM_BLENDS];

        static __forceinline void unpackWeights(const hkUint8 *boneWeight, hkVector4fParameter scale,
                                                hkVector4f &weightsOut) {
            weightsOut.set(hkFloat32(boneWeight[0]), hkFloat32(boneWeight[1]), hkFloat32(boneWeight[2]), 1.0f);
            weightsOut.mul(scale);
        }
        static __forceinline void blend(hkVector4fParameter weights, const hkMatrix4f &first, const hkMatrix4f &second,
                                        const hkMatrix4f &third, hkMatrix4f &blendedOut) {
            hkMatrix4f scaledSecond, scaledThird;
            blendedOut.getColumn(0) = first.getColumn<0>();
            blendedOut.getColumn(0).mul(weights.getComponent<0>());
            blendedOut.getColumn(1) = first.getColumn<1>();
            blendedOut.getColumn(1).mul(weights.getComponent<0>());
            blendedOut.getColumn(2) = first.getColumn<2>();
            blendedOut.getColumn(2).mul(weights.getComponent<0>());
            blendedOut.getColumn(3) = first.getColumn<3>();
            blendedOut.getColumn(3).mul(weights.getComponent<0>());
            scaledSecond.setMul(weights.getComponent<1>(), second);
            scaledThird.setMul(weights.getComponent<2>(), third);
            blendedOut._add(scaledSecond);
            blendedOut._add(scaledThird);
        }
    };
    struct DeformedPN {
        hkVector4f m_position;
        hkVector4f m_normal;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _objectSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                        const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                        const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                        const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e8ae50
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                     const EntryBlock *currentBlendBlock,
                                                     const hkMatrix4f *compositeMatrices,
                                                     const PositionAccess &positionAccess,
                                                     const NormalAccess &normalAccess,
                                                     const TangentAccess &tangentAccess,
                                                     const BiTangentAccess &biTangentAccess) {
    hkMath::forcePrefetch<sizeof(EntryBlock)>(currentBlendBlock);
    BlockData localValues = {currentBlendValues->m_localPosition};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    const hkUint8 *boneWeight = currentBlendBlock->m_boneWeights;
    hkVector4f scale;
    scale.m_quad = _mm_set1_ps(1.0f / 255.0f);
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f localPosition;
        localValues.getPosition(localPosition);
        hkVector4f localNormal;
        localValues.getNormal(localNormal);
        const hkMatrix4f &first = compositeMatrices[boneIndex[0]];
        const hkMatrix4f &second = compositeMatrices[boneIndex[1]];
        const hkMatrix4f &third = compositeMatrices[boneIndex[2]];
        boneIndex += EntryBlock::NUM_BLENDS;
        hkVector4f weights;
        EntryBlock::unpackWeights(boneWeight, scale, weights);
        boneWeight += EntryBlock::NUM_BLENDS;
        hkMatrix4f blended;
        EntryBlock::blend(weights, first, second, third, blended);
        DeformedPN deformed;
        blended.transformPosition(localPosition, deformed.m_position);
        blended.transformDirection(localNormal, deformed.m_normal);
        positionAccess.set(vertexIndex, deformed.m_position);
        normalAccess.set(vertexIndex, deformed.m_normal);
        localValues.next();
    }
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockPN, hclNSObjectSpaceDeformer::PackedBlockData,
    hclNSObjectSpaceDeformer::SIMDComponent, hclNSObjectSpaceDeformer::SIMDComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent, hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
    const hclObjectSpaceDeformer::LocalBlockPN *, const hclObjectSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSObjectSpaceDeformer::SIMDComponent &,
    const hclNSObjectSpaceDeformer::SIMDComponent &,
    const hclNSObjectSpaceDeformer::IgnoreComponent &, const hclNSObjectSpaceDeformer::IgnoreComponent &);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNO_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e8b100  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNO_3 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSObjectSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUlong vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUlong, const hkVector4f &) const {}
};
// Cursor over one packed local block: sixteen positions followed by sixteen normals.
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    void getPosition(hkVector4f &positionOut) const { m_current[0].unpack(positionOut); }
    void getNormal(hkVector4f &normalOut) const { m_current[16].unpack(normalOut); }
    void next() { ++m_current; }
};
} // namespace hclNSObjectSpaceDeformer

class hclObjectSpaceDeformer {
  public:
    struct LocalBlockPN {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 2 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
        hkUint8 m_boneWeights[NUM_VERTICES * NUM_BLENDS];

        static __forceinline void unpackWeights(const hkUint8 *boneWeight, hkVector4f &weightsOut) {
            hkIntVector packedWeights;
            packedWeights.loadNotAligned<1>(reinterpret_cast<const hkUint32 *>(boneWeight));
            hkIntVector zero;
            zero.setZero();
            packedWeights.setMergeHead8(packedWeights, zero);
            packedWeights.setMergeHead16(packedWeights, zero);
            packedWeights.convertU32ToF32(weightsOut);
            hkVector4f scale;
            scale.m_quad = _mm_set1_ps(1.0f / 255.0f);
            weightsOut.mul(scale);
        }
        static __forceinline void blend(hkVector4fParameter weights, const hkMatrix4f &first, const hkMatrix4f &second,
                                        hkMatrix4f &blendedOut) {
            hkMatrix4f scaled;
            blendedOut.setMul(weights.getComponent<0>(), first);
            scaled.setMul(weights.getComponent<1>(), second);
            blendedOut._add(scaled);
        }
    };
    struct DeformedPN {
        hkVector4f m_position;
        hkVector4f m_normal;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _objectSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                        const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                        const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                        const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e8b100
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                     const EntryBlock *currentBlendBlock,
                                                     const hkMatrix4f *compositeMatrices,
                                                     const PositionAccess &positionAccess,
                                                     const NormalAccess &normalAccess,
                                                     const TangentAccess &tangentAccess,
                                                     const BiTangentAccess &biTangentAccess) {
    hkMath::forcePrefetch<sizeof(EntryBlock)>(currentBlendBlock);
    BlockData localValues = {currentBlendValues->m_localPosition};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    const hkUint8 *boneWeight = currentBlendBlock->m_boneWeights;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        hkVector4f localPosition;
        localValues.getPosition(localPosition);
        const hkMatrix4f &first = compositeMatrices[boneIndex[0]];
        const hkMatrix4f &second = compositeMatrices[boneIndex[1]];
        boneIndex += EntryBlock::NUM_BLENDS;
        hkVector4f localNormal;
        localValues.getNormal(localNormal);
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f weights;
        EntryBlock::unpackWeights(boneWeight, weights);
        boneWeight += EntryBlock::NUM_BLENDS;
        localValues.next();
        hkMatrix4f blended;
        EntryBlock::blend(weights, first, second, blended);
        DeformedPN deformed;
        blended.transformPosition(localPosition, deformed.m_position);
        blended.transformDirection(localNormal, deformed.m_normal);
        positionAccess.set(vertexIndex, deformed.m_position);
        normalAccess.set(vertexIndex, deformed.m_normal);
    }
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockPN, hclNSObjectSpaceDeformer::PackedBlockData,
    hclNSObjectSpaceDeformer::SIMDComponent, hclNSObjectSpaceDeformer::SIMDComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent, hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::TwoBlendEntryBlock>(
    const hclObjectSpaceDeformer::LocalBlockPN *, const hclObjectSpaceDeformer::TwoBlendEntryBlock *,
    const hkMatrix4f *, const hclNSObjectSpaceDeformer::SIMDComponent &,
    const hclNSObjectSpaceDeformer::SIMDComponent &, const hclNSObjectSpaceDeformer::IgnoreComponent &,
    const hclNSObjectSpaceDeformer::IgnoreComponent &);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNO_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e8b310  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNO_4 {
// src: PC_PDB_2019 0x141e8b310
#define HK_DISABLE_MATH_CONSTRUCTORS


namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				m.transformPosition(m_component, m_component);
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(
				reinterpret_cast<char*>(m_vectorBuffer.m_bufferStart) + static_cast<hkUlong>(vIndex) * m_vectorBuffer.m_stride);
			*ptr = blendData.m_component;
		}

	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vIndex * m_vectorBuffer.m_stride);
			blendData.m_component.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

	};

	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, hkUint16, hkUint16) {}
		__forceinline void store(hkUint16, BlendData&) const {}
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
	};

}

class hclObjectSpaceDeformer
{
public:
	struct FourBlendEntryBlock
	{
		enum { NUM_BONES = 4 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[64];
		hkUint8 m_boneWeights[64];
	};

	struct LocalBlockPN
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPN* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPN*) { return 0; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPN*) { return 0; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
	static void __cdecl _objectSpaceDeformBlock(
		const LocalBlock* currentBlendValues,
		const BlendBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
void __cdecl hclObjectSpaceDeformer::_objectSpaceDeformBlock(
	const LocalBlock* currentBlendValues,
	const BlendBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(BlendBlock)>(currentBlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	hkVector4f oneOver255;
	oneOver255.setAll(1.0f / 255.0f);

	for (int v = 0; v < 16; ++v)
	{
		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;

		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkMatrix4f blendMatrix;
		if (BlendBlock::NUM_BONES == 2)
		{
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
		}
		else if (BlendBlock::NUM_BONES == 4)
		{
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			hkMatrix4f tmp3;
			tmp3.setMul(weights.getComponent<3>(), c3);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
			blendMatrix._add(tmp3);
		}

		boneIndices += BlendBlock::NUM_BONES;
		boneWeights += BlendBlock::NUM_BONES;

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
	hclObjectSpaceDeformer::LocalBlockPN,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent,
	hclObjectSpaceDeformer::FourBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPN*,
	const hclObjectSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::IgnoreComponent&,
	const hclNSObjectSpaceDeformer::IgnoreComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNO_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e8b630  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNO_5 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSObjectSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUlong vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(int vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + vertexIndex * m_buffer->m_stride));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUlong, const hkVector4f &) const {}
};
// Cursor over one packed local block of sixteen positions.
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    void getPosition(hkVector4f &positionOut) const { m_current[0].unpack(positionOut); }
    void getNormal(hkVector4f &normalOut) const { m_current[16].unpack(normalOut); }
    void next() { ++m_current; }
};
} // namespace hclNSObjectSpaceDeformer

class hclObjectSpaceDeformer {
  public:
    struct LocalBlockPN {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
        hkUint8 m_boneWeights[NUM_VERTICES * NUM_BLENDS];

        static __forceinline void unpackWeights(const hkUint8 *boneWeight, hkVector4fParameter scale,
                                                hkVector4f &weightsOut) {
            weightsOut.set(hkFloat32(boneWeight[0]), hkFloat32(boneWeight[1]), hkFloat32(boneWeight[2]), 1.0f);
            weightsOut.mul(scale);
        }
        static __forceinline void blend(hkVector4fParameter weights, const hkMatrix4f &first, const hkMatrix4f &second,
                                        const hkMatrix4f &third, hkMatrix4f &blendedOut) {
            hkMatrix4f scaledSecond, scaledThird;
            blendedOut.getColumn(0) = first.getColumn<0>();
            blendedOut.getColumn(0).mul(weights.getComponent<0>());
            blendedOut.getColumn(1) = first.getColumn<1>();
            blendedOut.getColumn(1).mul(weights.getComponent<0>());
            blendedOut.getColumn(2) = first.getColumn<2>();
            blendedOut.getColumn(2).mul(weights.getComponent<0>());
            blendedOut.getColumn(3) = first.getColumn<3>();
            blendedOut.getColumn(3).mul(weights.getComponent<0>());
            scaledSecond.setMul(weights.getComponent<1>(), second);
            scaledThird.setMul(weights.getComponent<2>(), third);
            blendedOut._add(scaledSecond);
            blendedOut._add(scaledThird);
        }
    };
    struct DeformedPN {
        hkVector4f m_position;
        hkVector4f m_normal;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _objectSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                        const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                        const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                        const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e8b630
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                     const EntryBlock *currentBlendBlock,
                                                     const hkMatrix4f *compositeMatrices,
                                                     const PositionAccess &positionAccess,
                                                     const NormalAccess &normalAccess,
                                                     const TangentAccess &tangentAccess,
                                                     const BiTangentAccess &biTangentAccess) {
    hkMath::forcePrefetch<sizeof(EntryBlock)>(currentBlendBlock);
    BlockData localValues = {currentBlendValues->m_localPosition};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    const hkUint8 *boneWeight = currentBlendBlock->m_boneWeights;
    hkVector4f scale;
    scale.m_quad = _mm_set1_ps(1.0f / 255.0f);
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f localPosition;
        localValues.getPosition(localPosition);
        hkVector4f localNormal;
        localValues.getNormal(localNormal);
        const hkMatrix4f &first = compositeMatrices[boneIndex[0]];
        const hkMatrix4f &second = compositeMatrices[boneIndex[1]];
        const hkMatrix4f &third = compositeMatrices[boneIndex[2]];
        boneIndex += EntryBlock::NUM_BLENDS;
        hkVector4f weights;
        EntryBlock::unpackWeights(boneWeight, scale, weights);
        boneWeight += EntryBlock::NUM_BLENDS;
        hkMatrix4f blended;
        EntryBlock::blend(weights, first, second, third, blended);
        DeformedPN deformed;
        blended.transformPosition(localPosition, deformed.m_position);
        blended.transformDirection(localNormal, deformed.m_normal);
        positionAccess.set(vertexIndex, deformed.m_position);
        normalAccess.set(vertexIndex, deformed.m_normal);
        localValues.next();
    }
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockPN, hclNSObjectSpaceDeformer::PackedBlockData,
    hclNSObjectSpaceDeformer::SIMDComponent, hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent, hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
    const hclObjectSpaceDeformer::LocalBlockPN *, const hclObjectSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSObjectSpaceDeformer::SIMDComponent &,
    const hclNSObjectSpaceDeformer::FloatComponent &,
    const hclNSObjectSpaceDeformer::IgnoreComponent &, const hclNSObjectSpaceDeformer::IgnoreComponent &);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNO_5
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e8b8e0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNO_6 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSObjectSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUlong vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(int vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + vertexIndex * m_buffer->m_stride));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUlong, const hkVector4f &) const {}
};
// Cursor over one packed local block: sixteen positions followed by sixteen normals.
struct PackedBlockData {
    const hkPackedVector3 *m_current;
    void getPosition(hkVector4f &positionOut) const { m_current[0].unpack(positionOut); }
    void getNormal(hkVector4f &normalOut) const { m_current[16].unpack(normalOut); }
    void next() { ++m_current; }
};
} // namespace hclNSObjectSpaceDeformer

class hclObjectSpaceDeformer {
  public:
    struct LocalBlockPN {
        hkPackedVector3 m_localPosition[16];
        hkPackedVector3 m_localNormal[16];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 2 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
        hkUint8 m_boneWeights[NUM_VERTICES * NUM_BLENDS];

        static __forceinline void unpackWeights(const hkUint8 *boneWeight, hkVector4f &weightsOut) {
            hkIntVector packedWeights;
            packedWeights.loadNotAligned<1>(reinterpret_cast<const hkUint32 *>(boneWeight));
            hkIntVector zero;
            zero.setZero();
            packedWeights.setMergeHead8(packedWeights, zero);
            packedWeights.setMergeHead16(packedWeights, zero);
            packedWeights.convertU32ToF32(weightsOut);
            hkVector4f scale;
            scale.m_quad = _mm_set1_ps(1.0f / 255.0f);
            weightsOut.mul(scale);
        }
        static __forceinline void blend(hkVector4fParameter weights, const hkMatrix4f &first, const hkMatrix4f &second,
                                        hkMatrix4f &blendedOut) {
            hkMatrix4f scaled;
            blendedOut.setMul(weights.getComponent<0>(), first);
            scaled.setMul(weights.getComponent<1>(), second);
            blendedOut._add(scaled);
        }
    };
    struct DeformedPN {
        hkVector4f m_position;
        hkVector4f m_normal;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _objectSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                        const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                        const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                        const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e8b8e0
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                     const EntryBlock *currentBlendBlock,
                                                     const hkMatrix4f *compositeMatrices,
                                                     const PositionAccess &positionAccess,
                                                     const NormalAccess &normalAccess,
                                                     const TangentAccess &tangentAccess,
                                                     const BiTangentAccess &biTangentAccess) {
    hkMath::forcePrefetch<sizeof(EntryBlock)>(currentBlendBlock);
    BlockData localValues = {currentBlendValues->m_localPosition};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    const hkUint8 *boneWeight = currentBlendBlock->m_boneWeights;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        hkVector4f localPosition;
        localValues.getPosition(localPosition);
        const hkMatrix4f &first = compositeMatrices[boneIndex[0]];
        const hkMatrix4f &second = compositeMatrices[boneIndex[1]];
        boneIndex += EntryBlock::NUM_BLENDS;
        hkVector4f localNormal;
        localValues.getNormal(localNormal);
        const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f weights;
        EntryBlock::unpackWeights(boneWeight, weights);
        boneWeight += EntryBlock::NUM_BLENDS;
        localValues.next();
        hkMatrix4f blended;
        EntryBlock::blend(weights, first, second, blended);
        DeformedPN deformed;
        blended.transformPosition(localPosition, deformed.m_position);
        blended.transformDirection(localNormal, deformed.m_normal);
        positionAccess.set(vertexIndex, deformed.m_position);
        normalAccess.set(vertexIndex, deformed.m_normal);
    }
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockPN, hclNSObjectSpaceDeformer::PackedBlockData,
    hclNSObjectSpaceDeformer::SIMDComponent, hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent, hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::TwoBlendEntryBlock>(
    const hclObjectSpaceDeformer::LocalBlockPN *, const hclObjectSpaceDeformer::TwoBlendEntryBlock *,
    const hkMatrix4f *, const hclNSObjectSpaceDeformer::SIMDComponent &,
    const hclNSObjectSpaceDeformer::FloatComponent &, const hclNSObjectSpaceDeformer::IgnoreComponent &,
    const hclNSObjectSpaceDeformer::IgnoreComponent &);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPN_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNO_6
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e8bb10  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNOperatorCpu {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSObjectSpaceDeformer {
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(int vertexIndex, const hkVector4f &value) const {
        const hclVectorBuffer *buffer = m_buffer;
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(buffer->m_bufferStart + vertexIndex * buffer->m_stride));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUlong, const hkVector4f &) const {}
};
// Cursor over one unpacked local block: sixteen positions followed by sixteen normals.
struct UnpackedBlockData {
    const hkVector4f *m_current;
    void getPosition(hkVector4f &positionOut) const { positionOut = m_current[0]; }
    void getNormal(hkVector4f &normalOut) const { normalOut = m_current[16]; }
    void next() { ++m_current; }
};
} // namespace hclNSObjectSpaceDeformer

class hclObjectSpaceDeformer {
  public:
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 4 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
        hkUint8 m_boneWeights[NUM_VERTICES * NUM_BLENDS];

        static __forceinline void unpackWeights(const hkUint8 *boneWeight, hkVector4f &weightsOut) {
            hkIntVector packedWeights;
            packedWeights.loadNotAligned<1>(reinterpret_cast<const hkUint32 *>(boneWeight));
            hkIntVector zero;
            zero.setZero();
            packedWeights.setMergeHead8(packedWeights, zero);
            packedWeights.setMergeHead16(packedWeights, zero);
            packedWeights.convertU32ToF32(weightsOut);
            hkVector4f scale;
            scale.m_quad = _mm_set1_ps(1.0f / 255.0f);
            weightsOut.mul(scale);
        }
        static __forceinline void blend(hkVector4fParameter weights, const hkMatrix4f &first, const hkMatrix4f &second,
                                        const hkMatrix4f &third, const hkMatrix4f &fourth, hkMatrix4f &blendedOut) {
            hkMatrix4f scaledSecond, scaledThird, scaledFourth;
            blendedOut.setMul(weights.getComponent<0>(), first);
            scaledSecond.setMul(weights.getComponent<1>(), second);
            scaledThird.setMul(weights.getComponent<2>(), third);
            scaledFourth.setMul(weights.getComponent<3>(), fourth);
            blendedOut._add(scaledSecond);
            blendedOut._add(scaledThird);
            blendedOut._add(scaledFourth);
        }
    };
    struct DeformedPN {
        hkVector4f m_position;
        hkVector4f m_normal;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _objectSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                        const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                        const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                        const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e8bb10
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                     const EntryBlock *currentBlendBlock,
                                                     const hkMatrix4f *compositeMatrices,
                                                     const PositionAccess &positionAccess,
                                                     const NormalAccess &normalAccess,
                                                     const TangentAccess &tangentAccess,
                                                     const BiTangentAccess &biTangentAccess) {
    hkMath::forcePrefetch<sizeof(EntryBlock)>(currentBlendBlock);
    BlockData localValues = {currentBlendValues->m_localPosition};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    const hkUint8 *boneWeight = currentBlendBlock->m_boneWeights;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        hkVector4f localPosition;
        localValues.getPosition(localPosition);
        hkVector4f localNormal;
        localValues.getNormal(localNormal);
        const hkMatrix4f &first = compositeMatrices[boneIndex[0]];
        const hkMatrix4f &second = compositeMatrices[boneIndex[1]];
        const hkMatrix4f &third = compositeMatrices[boneIndex[2]];
        const hkMatrix4f &fourth = compositeMatrices[boneIndex[3]];
        boneIndex += EntryBlock::NUM_BLENDS;
        const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f weights;
        EntryBlock::unpackWeights(boneWeight, weights);
        boneWeight += EntryBlock::NUM_BLENDS;
        hkMatrix4f blended;
        EntryBlock::blend(weights, first, second, third, fourth, blended);
        DeformedPN deformed;
        blended.transformPosition(localPosition, deformed.m_position);
        blended.transformDirection(localNormal, deformed.m_normal);
        positionAccess.set(vertexIndex, deformed.m_position);
        normalAccess.set(vertexIndex, deformed.m_normal);
        localValues.next();
    }
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN, hclNSObjectSpaceDeformer::UnpackedBlockData,
    hclNSObjectSpaceDeformer::FloatComponent, hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent, hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::FourBlendEntryBlock>(
    const hclObjectSpaceDeformer::LocalBlockUnpackedPN *, const hclObjectSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSObjectSpaceDeformer::FloatComponent &,
    const hclNSObjectSpaceDeformer::FloatComponent &, const hclNSObjectSpaceDeformer::IgnoreComponent &,
    const hclNSObjectSpaceDeformer::IgnoreComponent &);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNOperatorCpu
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e8bdf0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNOperatorCpu_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSObjectSpaceDeformer {
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(int vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + vertexIndex * m_buffer->m_stride));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUlong, const hkVector4f &) const {}
};
// Cursor over one unpacked local block: sixteen positions followed by sixteen normals.
struct UnpackedBlockData {
    const hkVector4f *m_current;
    void getPosition(hkVector4f &positionOut) const { positionOut = m_current[0]; }
    void getNormal(hkVector4f &normalOut) const { normalOut = m_current[16]; }
    void next() { ++m_current; }
};
} // namespace hclNSObjectSpaceDeformer

class hclObjectSpaceDeformer {
  public:
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
        hkUint8 m_boneWeights[NUM_VERTICES * NUM_BLENDS];

        static __forceinline void unpackWeights(const hkUint8 *boneWeight, hkVector4f &weightsOut) {
            weightsOut.set(hkFloat32(boneWeight[0]), hkFloat32(boneWeight[1]), hkFloat32(boneWeight[2]), 1.0f);
            hkVector4f scale;
            scale.m_quad = _mm_set1_ps(1.0f / 255.0f);
            weightsOut.mul(scale);
        }
        static __forceinline void blend(hkVector4fParameter weights, const hkMatrix4f &first, const hkMatrix4f &second,
                                        const hkMatrix4f &third, hkMatrix4f &blendedOut) {
            hkMatrix4f scaledSecond, scaledThird;
            blendedOut.getColumn(0) = first.getColumn<0>();
            blendedOut.getColumn(0).mul(weights.getComponent<0>());
            blendedOut.getColumn(1) = first.getColumn<1>();
            blendedOut.getColumn(1).mul(weights.getComponent<0>());
            blendedOut.getColumn(2) = first.getColumn<2>();
            blendedOut.getColumn(2).mul(weights.getComponent<0>());
            blendedOut.getColumn(3) = first.getColumn<3>();
            blendedOut.getColumn(3).mul(weights.getComponent<0>());
            scaledSecond.getColumn(0).setMul(weights.getComponent<1>(), second.getColumn<0>());
            scaledSecond.getColumn(1).setMul(weights.getComponent<1>(), second.getColumn<1>());
            scaledSecond.getColumn(2).setMul(weights.getComponent<1>(), second.getColumn<2>());
            scaledSecond.getColumn(3).setMul(weights.getComponent<1>(), second.getColumn<3>());
            scaledThird.getColumn(0).setMul(weights.getComponent<2>(), third.getColumn<0>());
            scaledThird.getColumn(1).setMul(weights.getComponent<2>(), third.getColumn<1>());
            scaledThird.getColumn(2).setMul(weights.getComponent<2>(), third.getColumn<2>());
            scaledThird.getColumn(3).setMul(weights.getComponent<2>(), third.getColumn<3>());
            blendedOut._add(scaledSecond);
            blendedOut._add(scaledThird);
        }
    };
    struct DeformedPN {
        hkVector4f m_position;
        hkVector4f m_normal;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _objectSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                        const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                        const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                        const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e8bdf0
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                     const EntryBlock *currentBlendBlock,
                                                     const hkMatrix4f *compositeMatrices,
                                                     const PositionAccess &positionAccess,
                                                     const NormalAccess &normalAccess,
                                                     const TangentAccess &tangentAccess,
                                                     const BiTangentAccess &biTangentAccess) {
    hkMath::forcePrefetch<sizeof(EntryBlock)>(currentBlendBlock);
    BlockData localValues = {currentBlendValues->m_localPosition};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    const hkUint8 *boneWeight = currentBlendBlock->m_boneWeights;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        hkVector4f localPosition;
        localValues.getPosition(localPosition);
        hkVector4f localNormal;
        localValues.getNormal(localNormal);
        const hkMatrix4f &first = compositeMatrices[boneIndex[0]];
        const hkMatrix4f &second = compositeMatrices[boneIndex[1]];
        const hkMatrix4f &third = compositeMatrices[boneIndex[2]];
        boneIndex += EntryBlock::NUM_BLENDS;
        const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f weights;
        EntryBlock::unpackWeights(boneWeight, weights);
        boneWeight += EntryBlock::NUM_BLENDS;
        hkMatrix4f blended;
        EntryBlock::blend(weights, first, second, third, blended);
        DeformedPN deformed;
        blended.transformPosition(localPosition, deformed.m_position);
        blended.transformDirection(localNormal, deformed.m_normal);
        positionAccess.set(vertexIndex, deformed.m_position);
        normalAccess.set(vertexIndex, deformed.m_normal);
        localValues.next();
    }
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN, hclNSObjectSpaceDeformer::UnpackedBlockData,
    hclNSObjectSpaceDeformer::FloatComponent, hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent, hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
    const hclObjectSpaceDeformer::LocalBlockUnpackedPN *, const hclObjectSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSObjectSpaceDeformer::FloatComponent &,
    const hclNSObjectSpaceDeformer::FloatComponent &, const hclNSObjectSpaceDeformer::IgnoreComponent &,
    const hclNSObjectSpaceDeformer::IgnoreComponent &);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNOperatorCpu_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e8c290  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNOperatorCpu_4 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSObjectSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUlong vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(int vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + vertexIndex * m_buffer->m_stride));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUlong, const hkVector4f &) const {}
};
// Cursor over one unpacked local block: sixteen positions followed by sixteen normals.
struct UnpackedBlockData {
    const hkVector4f *m_current;
    void getPosition(hkVector4f &positionOut) const { positionOut = m_current[0]; }
    void getNormal(hkVector4f &normalOut) const { normalOut = m_current[16]; }
    void next() { ++m_current; }
};
} // namespace hclNSObjectSpaceDeformer

class hclObjectSpaceDeformer {
  public:
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 4 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
        hkUint8 m_boneWeights[NUM_VERTICES * NUM_BLENDS];

        static __forceinline void unpackWeights(const hkUint8 *boneWeight, hkVector4f &weightsOut) {
            hkIntVector packedWeights;
            packedWeights.loadNotAligned<1>(reinterpret_cast<const hkUint32 *>(boneWeight));
            hkIntVector zero;
            zero.setZero();
            packedWeights.setMergeHead8(packedWeights, zero);
            packedWeights.setMergeHead16(packedWeights, zero);
            packedWeights.convertU32ToF32(weightsOut);
            hkVector4f scale;
            scale.m_quad = _mm_set1_ps(1.0f / 255.0f);
            weightsOut.mul(scale);
        }
        static __forceinline void blend(hkVector4fParameter weights, const hkMatrix4f &first, const hkMatrix4f &second,
                                        const hkMatrix4f &third, const hkMatrix4f &fourth, hkMatrix4f &blendedOut) {
            hkMatrix4f scaledSecond, scaledThird, scaledFourth;
            blendedOut.setMul(weights.getComponent<0>(), first);
            scaledSecond.setMul(weights.getComponent<1>(), second);
            scaledThird.setMul(weights.getComponent<2>(), third);
            scaledFourth.setMul(weights.getComponent<3>(), fourth);
            blendedOut._add(scaledSecond);
            blendedOut._add(scaledThird);
            blendedOut._add(scaledFourth);
        }
    };
    struct DeformedPN {
        hkVector4f m_position;
        hkVector4f m_normal;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _objectSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                        const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                        const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                        const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e8c290
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                     const EntryBlock *currentBlendBlock,
                                                     const hkMatrix4f *compositeMatrices,
                                                     const PositionAccess &positionAccess,
                                                     const NormalAccess &normalAccess,
                                                     const TangentAccess &tangentAccess,
                                                     const BiTangentAccess &biTangentAccess) {
    hkMath::forcePrefetch<sizeof(EntryBlock)>(currentBlendBlock);
    BlockData localValues = {currentBlendValues->m_localPosition};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    const hkUint8 *boneWeight = currentBlendBlock->m_boneWeights;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        hkVector4f localPosition;
        localValues.getPosition(localPosition);
        hkVector4f localNormal;
        localValues.getNormal(localNormal);
        const hkMatrix4f &first = compositeMatrices[boneIndex[0]];
        const hkMatrix4f &second = compositeMatrices[boneIndex[1]];
        const hkMatrix4f &third = compositeMatrices[boneIndex[2]];
        const hkMatrix4f &fourth = compositeMatrices[boneIndex[3]];
        boneIndex += EntryBlock::NUM_BLENDS;
        const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f weights;
        EntryBlock::unpackWeights(boneWeight, weights);
        boneWeight += EntryBlock::NUM_BLENDS;
        hkMatrix4f blended;
        EntryBlock::blend(weights, first, second, third, fourth, blended);
        DeformedPN deformed;
        blended.transformPosition(localPosition, deformed.m_position);
        blended.transformDirection(localNormal, deformed.m_normal);
        positionAccess.set(vertexIndex, deformed.m_position);
        normalAccess.set(vertexIndex, deformed.m_normal);
        localValues.next();
    }
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN, hclNSObjectSpaceDeformer::UnpackedBlockData,
    hclNSObjectSpaceDeformer::SIMDComponent, hclNSObjectSpaceDeformer::SIMDComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent, hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::FourBlendEntryBlock>(
    const hclObjectSpaceDeformer::LocalBlockUnpackedPN *, const hclObjectSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSObjectSpaceDeformer::SIMDComponent &,
    const hclNSObjectSpaceDeformer::SIMDComponent &, const hclNSObjectSpaceDeformer::IgnoreComponent &,
    const hclNSObjectSpaceDeformer::IgnoreComponent &);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNOperatorCpu_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e8c560  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNOperatorCpu_5 {
struct hclVectorBuffer
{
    unsigned char* m_buffer;
    unsigned int m_numVectors;
    unsigned char m_stride;
};

namespace hclNSObjectSpaceDeformer
{
    struct SIMDComponent
    {
        const hclVectorBuffer& m_vectorBuffer;
        void store(unsigned int vertexIndex, const hkVector4f& value) const
        {
            const size_t offset = m_vectorBuffer.m_stride * size_t(vertexIndex);
            *reinterpret_cast<hkVector4f*>(offset + m_vectorBuffer.m_buffer) = value;
        }
    };
    struct IgnoreComponent;
    struct UnpackedBlockData;
}
class hclObjectSpaceDeformer
{
public:
    struct LocalBlockUnpackedPN
    {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };

    struct ThreeBlendEntryBlock
    {
        hkUint16 m_vertexIndices[16];
        hkUint16 m_boneIndices[48];
        hkUint8 m_boneWeights[48];
    };

    template<class Local, class Data, class Position, class Normal, class Tangent, class BiTangent, class Block>
    static void _objectSpaceDeformBlock(const Local*, const Block*, const hkMatrix4f*,
        const Position&, const Normal&, const Tangent&, const BiTangent&);
};

using namespace hclNSObjectSpaceDeformer;
extern const hkVector4f xmm_3b8080813b8080813b8080813b808081; // Four copies of 1/255 for byte weights.
// Walking reader over the block's unpacked local positions. Keeping the pointer inside a small struct gives the
// game's registers (the pointer stays in rcx and compositeMatrices moves to rsi); a plain pointer local does not.
struct LocalPositionReader
{
    const hkVector4f* m_position;
};

// src: PC_PDB_2019 0x141e8c560
// Position+normal port of the matched position-only three-blend sibling 0x141e86850 (which builds on earlier
// contributors' analysis of the two-blend version). The normal is rotated by the same blended matrix right after
// the position, through an out pointer like the position; the vertex index is read once as hkUint16 for both stores.
template<>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN, UnpackedBlockData, SIMDComponent, SIMDComponent,
    IgnoreComponent, IgnoreComponent, hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
    const LocalBlockUnpackedPN* currentBlendValues, const ThreeBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const SIMDComponent& normalAccess, const IgnoreComponent& tangentAccess,
    const IgnoreComponent& biTangentAccess)
{
    const ThreeBlendEntryBlock* const& block = currentBlendBlock;
    hkMath::forcePrefetch<sizeof(ThreeBlendEntryBlock)>(block);
    const hkUint16* bones = currentBlendBlock->m_boneIndices;
    const hkUint16* vertexIndices = currentBlendBlock->m_vertexIndices;
    const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
    const hkVector4f weightScale = xmm_3b8080813b8080813b8080813b808081;
    LocalPositionReader reader;
    reader.m_position = currentBlendValues->m_localPosition;
    for (int i = 0; i < 16; ++i)
    {
        const hkMatrix4f& first = compositeMatrices[bones[0]];
        hkVector4f weights;
        const hkMatrix4f& second = compositeMatrices[bones[1]];
        const hkMatrix4f& third = compositeMatrices[bones[2]];
        const hkVector4f position = *reader.m_position;
        const hkVector4f normal = reader.m_position[16]; // m_localNormal follows the 16 positions
        const hkUint16 vertexIndex = vertexIndices[i];
        hkMatrix4f blend, contribution, contribution2;
        weights.set(hkFloat32(boneWeights[0]), hkFloat32(boneWeights[1]), hkFloat32(boneWeights[2]), 1.0f);
        weights.mul(weightScale);
        blend.setMul(weights.getComponent<0>(), first);
        contribution.setMul(weights.getComponent<1>(), second);
        contribution2.setMul(weights.getComponent<2>(), third);
        blend._add(contribution);
        blend._add(contribution2);
        hkVector4f result;
        hkVector4f* out = &result;
        bones += 3;
        blend.transformPosition(position, *out);
        boneWeights += 3;
        hkVector4f resultNormal;
        hkVector4f* outN = &resultNormal;
        blend.transformDirection(normal, *outN);
        ++reader.m_position;
        positionAccess.store(vertexIndex, result);
        normalAccess.store(vertexIndex, resultNormal);
    }
}
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNOperatorCpu_5

// @f4 0x141e8c7e0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNOperatorCpu_6 {
struct hclVectorBuffer
{
    unsigned char* m_buffer;
    unsigned int m_numVectors;
    unsigned char m_stride;
};

namespace hclNSObjectSpaceDeformer
{
    struct SIMDComponent
    {
        const hclVectorBuffer& m_vectorBuffer;
        void store(unsigned int vertexIndex, const hkVector4f& value) const
        {
            const size_t offset = m_vectorBuffer.m_stride * size_t(vertexIndex);
            *reinterpret_cast<hkVector4f*>(offset + m_vectorBuffer.m_buffer) = value;
        }
    };
    struct IgnoreComponent;
    struct UnpackedBlockData;
}
class hclObjectSpaceDeformer
{
public:
    struct LocalBlockUnpackedPN
    {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };

    struct TwoBlendEntryBlock
    {
        hkUint16 m_vertexIndices[16];
        hkUint16 m_boneIndices[32];
        hkUint8 m_boneWeights[32];
    };

    template<class Local, class Data, class Position, class Normal, class Tangent, class BiTangent, class Block>
    static void _objectSpaceDeformBlock(const Local*, const Block*, const hkMatrix4f*,
        const Position&, const Normal&, const Tangent&, const BiTangent&);
};

using namespace hclNSObjectSpaceDeformer;
extern const hkVector4f xmm_3b8080813b8080813b8080813b808081; // Four copies of 1/255 for byte weights.
// Walking reader over the block's unpacked local positions. Keeping the pointer inside a small struct gives the
// game's registers (the pointer stays in rcx and compositeMatrices moves to rsi); a plain pointer local does not.
struct LocalPositionReader
{
    const hkVector4f* m_position;
};

// src: PC_PDB_2019 0x141e8c7e0
// Builds on the matched position-only TwoBlend version (earlier contributors' walking pointers, int counter and
// struct-wrapped position pointer). The normal is rotated by the same blended matrix right after the position,
// through an out pointer like the position, and the vertex index is read once per vertex for both stores.
template<>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN, UnpackedBlockData, SIMDComponent, SIMDComponent,
    IgnoreComponent, IgnoreComponent, hclObjectSpaceDeformer::TwoBlendEntryBlock>(
    const LocalBlockUnpackedPN* currentBlendValues, const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const SIMDComponent& normalAccess, const IgnoreComponent& tangentAccess,
    const IgnoreComponent& biTangentAccess)
{
    const TwoBlendEntryBlock* const& block = currentBlendBlock;
    hkMath::forcePrefetch<sizeof(TwoBlendEntryBlock)>(block);
    const hkUint16* bones = currentBlendBlock->m_boneIndices;
    const hkUint16* vertexIndices = currentBlendBlock->m_vertexIndices;
    const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
    const hkVector4f weightScale = xmm_3b8080813b8080813b8080813b808081;
    LocalPositionReader reader;
    reader.m_position = currentBlendValues->m_localPosition;
    for (int i = 0; i < 16; ++i)
    {
        hkVector4f weights;
        const hkMatrix4f& first = compositeMatrices[bones[0]];
        const hkMatrix4f& second = compositeMatrices[bones[1]];
        const hkVector4f position = *reader.m_position;
        const hkVector4f normal = reader.m_position[16]; // m_localNormal follows the 16 positions
        const unsigned int vertexIndex = vertexIndices[i];
        hkIntVector packed, unpacked;
        hkMatrix4f blend, contribution;
        packed.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
        unpacked.setSplit8To32(packed);
        unpacked.convertU32ToF32(weights);
        weights.mul(weightScale);
        blend.setMul(weights.getComponent<0>(), first);
        contribution.setMul(weights.getComponent<1>(), second);
        blend._add(contribution);
        hkVector4f result;
        hkVector4f* out = &result;
        bones += 2;
        blend.transformPosition(position, *out);
        boneWeights += 2;
        hkVector4f resultNormal;
        hkVector4f* outN = &resultNormal;
        blend.transformDirection(normal, *outN);
        ++reader.m_position;
        positionAccess.store(vertexIndex, result);
        normalAccess.store(vertexIndex, resultNormal);
    }
}
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNOperatorCpu_6

// @f4 0x141e8c9d0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNOperatorCpu_7 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSObjectSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUlong vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(int vertexIndex, const hkVector4f &value) const {
        const hclVectorBuffer *buffer = m_buffer;
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(buffer->m_bufferStart + vertexIndex * buffer->m_stride));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUlong, const hkVector4f &) const {}
};
// Cursor over one unpacked local block: sixteen positions followed by sixteen normals.
struct UnpackedBlockData {
    const hkVector4f *m_current;
    void getPosition(hkVector4f &positionOut) const { positionOut = m_current[0]; }
    void getNormal(hkVector4f &normalOut) const { normalOut = m_current[16]; }
    void next() { ++m_current; }
};
} // namespace hclNSObjectSpaceDeformer

class hclObjectSpaceDeformer {
  public:
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct FourBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 4 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
        hkUint8 m_boneWeights[NUM_VERTICES * NUM_BLENDS];

        static __forceinline void unpackWeights(const hkUint8 *boneWeight, hkVector4f &weightsOut) {
            hkIntVector packedWeights;
            packedWeights.loadNotAligned<1>(reinterpret_cast<const hkUint32 *>(boneWeight));
            hkIntVector zero;
            zero.setZero();
            packedWeights.setMergeHead8(packedWeights, zero);
            packedWeights.setMergeHead16(packedWeights, zero);
            packedWeights.convertU32ToF32(weightsOut);
            hkVector4f scale;
            scale.m_quad = _mm_set1_ps(1.0f / 255.0f);
            weightsOut.mul(scale);
        }
        static __forceinline void blend(hkVector4fParameter weights, const hkMatrix4f &first, const hkMatrix4f &second,
                                        const hkMatrix4f &third, const hkMatrix4f &fourth, hkMatrix4f &blendedOut) {
            hkMatrix4f scaledSecond, scaledThird, scaledFourth;
            blendedOut.setMul(weights.getComponent<0>(), first);
            scaledSecond.setMul(weights.getComponent<1>(), second);
            scaledThird.setMul(weights.getComponent<2>(), third);
            scaledFourth.setMul(weights.getComponent<3>(), fourth);
            blendedOut._add(scaledSecond);
            blendedOut._add(scaledThird);
            blendedOut._add(scaledFourth);
        }
    };
    struct DeformedPN {
        hkVector4f m_position;
        hkVector4f m_normal;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _objectSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                        const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                        const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                        const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e8c9d0
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                     const EntryBlock *currentBlendBlock,
                                                     const hkMatrix4f *compositeMatrices,
                                                     const PositionAccess &positionAccess,
                                                     const NormalAccess &normalAccess,
                                                     const TangentAccess &tangentAccess,
                                                     const BiTangentAccess &biTangentAccess) {
    hkMath::forcePrefetch<sizeof(EntryBlock)>(currentBlendBlock);
    BlockData localValues = {currentBlendValues->m_localPosition};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    const hkUint8 *boneWeight = currentBlendBlock->m_boneWeights;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        hkVector4f localPosition;
        localValues.getPosition(localPosition);
        hkVector4f localNormal;
        localValues.getNormal(localNormal);
        const hkMatrix4f &first = compositeMatrices[boneIndex[0]];
        const hkMatrix4f &second = compositeMatrices[boneIndex[1]];
        const hkMatrix4f &third = compositeMatrices[boneIndex[2]];
        const hkMatrix4f &fourth = compositeMatrices[boneIndex[3]];
        boneIndex += EntryBlock::NUM_BLENDS;
        const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f weights;
        EntryBlock::unpackWeights(boneWeight, weights);
        boneWeight += EntryBlock::NUM_BLENDS;
        hkMatrix4f blended;
        EntryBlock::blend(weights, first, second, third, fourth, blended);
        DeformedPN deformed;
        blended.transformPosition(localPosition, deformed.m_position);
        blended.transformDirection(localNormal, deformed.m_normal);
        positionAccess.set(vertexIndex, deformed.m_position);
        normalAccess.set(vertexIndex, deformed.m_normal);
        localValues.next();
    }
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN, hclNSObjectSpaceDeformer::UnpackedBlockData,
    hclNSObjectSpaceDeformer::SIMDComponent, hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent, hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::FourBlendEntryBlock>(
    const hclObjectSpaceDeformer::LocalBlockUnpackedPN *, const hclObjectSpaceDeformer::FourBlendEntryBlock *,
    const hkMatrix4f *, const hclNSObjectSpaceDeformer::SIMDComponent &,
    const hclNSObjectSpaceDeformer::FloatComponent &, const hclNSObjectSpaceDeformer::IgnoreComponent &,
    const hclNSObjectSpaceDeformer::IgnoreComponent &);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNOperatorCpu_7
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e8ccb0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNOperatorCpu_8 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSObjectSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUlong vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(int vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + vertexIndex * m_buffer->m_stride));
    }
};
struct IgnoreComponent {
    __forceinline void set(hkUlong, const hkVector4f &) const {}
};
// Cursor over one unpacked local block: sixteen positions followed by sixteen normals.
struct UnpackedBlockData {
    const hkVector4f *m_current;
    void getPosition(hkVector4f &positionOut) const { positionOut = m_current[0]; }
    void getNormal(hkVector4f &normalOut) const { normalOut = m_current[16]; }
    void next() { ++m_current; }
};
} // namespace hclNSObjectSpaceDeformer

class hclObjectSpaceDeformer {
  public:
    struct LocalBlockUnpackedPN {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };
    struct ThreeBlendEntryBlock {
        enum { NUM_VERTICES = 16, NUM_BLENDS = 3 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
        hkUint8 m_boneWeights[NUM_VERTICES * NUM_BLENDS];

        static __forceinline void unpackWeights(const hkUint8 *boneWeight, hkVector4f &weightsOut) {
            weightsOut.set(hkFloat32(boneWeight[0]), hkFloat32(boneWeight[1]), hkFloat32(boneWeight[2]), 1.0f);
            hkVector4f scale;
            scale.m_quad = _mm_set1_ps(1.0f / 255.0f);
            weightsOut.mul(scale);
        }
        static __forceinline void blend(hkVector4fParameter weights, const hkMatrix4f &first, const hkMatrix4f &second,
                                        const hkMatrix4f &third, hkMatrix4f &blendedOut) {
            hkMatrix4f scaledSecond, scaledThird;
            blendedOut.getColumn(0) = first.getColumn<0>();
            blendedOut.getColumn(0).mul(weights.getComponent<0>());
            blendedOut.getColumn(1) = first.getColumn<1>();
            blendedOut.getColumn(1).mul(weights.getComponent<0>());
            blendedOut.getColumn(2) = first.getColumn<2>();
            blendedOut.getColumn(2).mul(weights.getComponent<0>());
            blendedOut.getColumn(3) = first.getColumn<3>();
            blendedOut.getColumn(3).mul(weights.getComponent<0>());
            scaledSecond.getColumn(0).setMul(weights.getComponent<1>(), second.getColumn<0>());
            scaledSecond.getColumn(1).setMul(weights.getComponent<1>(), second.getColumn<1>());
            scaledSecond.getColumn(2).setMul(weights.getComponent<1>(), second.getColumn<2>());
            scaledSecond.getColumn(3).setMul(weights.getComponent<1>(), second.getColumn<3>());
            scaledThird.getColumn(0).setMul(weights.getComponent<2>(), third.getColumn<0>());
            scaledThird.getColumn(1).setMul(weights.getComponent<2>(), third.getColumn<1>());
            scaledThird.getColumn(2).setMul(weights.getComponent<2>(), third.getColumn<2>());
            scaledThird.getColumn(3).setMul(weights.getComponent<2>(), third.getColumn<3>());
            blendedOut._add(scaledSecond);
            blendedOut._add(scaledThird);
        }
    };
    struct DeformedPN {
        hkVector4f m_position;
        hkVector4f m_normal;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _objectSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                        const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                        const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                        const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e8ccb0
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                     const EntryBlock *currentBlendBlock,
                                                     const hkMatrix4f *compositeMatrices,
                                                     const PositionAccess &positionAccess,
                                                     const NormalAccess &normalAccess,
                                                     const TangentAccess &tangentAccess,
                                                     const BiTangentAccess &biTangentAccess) {
    hkMath::forcePrefetch<sizeof(EntryBlock)>(currentBlendBlock);
    BlockData localValues = {currentBlendValues->m_localPosition};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    const hkUint8 *boneWeight = currentBlendBlock->m_boneWeights;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        hkVector4f localPosition;
        localValues.getPosition(localPosition);
        hkVector4f localNormal;
        localValues.getNormal(localNormal);
        const hkMatrix4f &first = compositeMatrices[boneIndex[0]];
        const hkMatrix4f &second = compositeMatrices[boneIndex[1]];
        const hkMatrix4f &third = compositeMatrices[boneIndex[2]];
        boneIndex += EntryBlock::NUM_BLENDS;
        const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f weights;
        EntryBlock::unpackWeights(boneWeight, weights);
        boneWeight += EntryBlock::NUM_BLENDS;
        hkMatrix4f blended;
        EntryBlock::blend(weights, first, second, third, blended);
        DeformedPN deformed;
        blended.transformPosition(localPosition, deformed.m_position);
        blended.transformDirection(localNormal, deformed.m_normal);
        positionAccess.set(vertexIndex, deformed.m_position);
        normalAccess.set(vertexIndex, deformed.m_normal);
        localValues.next();
    }
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN, hclNSObjectSpaceDeformer::UnpackedBlockData,
    hclNSObjectSpaceDeformer::SIMDComponent, hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::IgnoreComponent, hclNSObjectSpaceDeformer::IgnoreComponent,
    hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
    const hclObjectSpaceDeformer::LocalBlockUnpackedPN *, const hclObjectSpaceDeformer::ThreeBlendEntryBlock *,
    const hkMatrix4f *, const hclNSObjectSpaceDeformer::SIMDComponent &,
    const hclNSObjectSpaceDeformer::FloatComponent &, const hclNSObjectSpaceDeformer::IgnoreComponent &,
    const hclNSObjectSpaceDeformer::IgnoreComponent &);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNOperatorCpu_8
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e8cf30  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNOperatorCpu_9 {
struct hclVectorBuffer
{
    unsigned char* m_buffer;
    unsigned int m_numVectors;
    unsigned char m_stride;
};

namespace hclNSObjectSpaceDeformer
{
    struct SIMDComponent
    {
        const hclVectorBuffer& m_vectorBuffer;
        void store(unsigned int vertexIndex, const hkVector4f& value) const
        {
            const size_t offset = m_vectorBuffer.m_stride * size_t(vertexIndex);
            *reinterpret_cast<hkVector4f*>(offset + m_vectorBuffer.m_buffer) = value;
        }
    };
    struct FloatComponent
    {
        const hclVectorBuffer& m_vectorBuffer;
        void store(int vertexIndex, const hkVector4f& value) const
        {
            value.store<3>(reinterpret_cast<hkFloat32*>(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * vertexIndex));
        }
    };
    struct IgnoreComponent;
    struct UnpackedBlockData;
}
class hclObjectSpaceDeformer
{
public:
    struct LocalBlockUnpackedPN
    {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
    };

    struct TwoBlendEntryBlock
    {
        hkUint16 m_vertexIndices[16];
        hkUint16 m_boneIndices[32];
        hkUint8 m_boneWeights[32];
    };

    template<class Local, class Data, class Position, class Normal, class Tangent, class BiTangent, class Block>
    static void _objectSpaceDeformBlock(const Local*, const Block*, const hkMatrix4f*,
        const Position&, const Normal&, const Tangent&, const BiTangent&);
};

using namespace hclNSObjectSpaceDeformer;
extern const hkVector4f xmm_3b8080813b8080813b8080813b808081; // Four copies of 1/255 for byte weights.
// Walking reader over the block's unpacked local positions. Keeping the pointer inside a small struct gives the
// game's registers (the pointer stays in rcx and compositeMatrices moves to rsi); a plain pointer local does not.
struct LocalPositionReader
{
    const hkVector4f* m_position;
};

// src: PC_PDB_2019 0x141e8cf30
// Position (SIMD store) + normal (three-float store) port of the matched position-only two-blend sibling
// 0x141e86a80 (which builds on earlier contributors' analysis). The normal is rotated by the same blended matrix
// right after the position, through an out pointer like the position; the vertex index is read once as hkUint16.
template<>
void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
    hclObjectSpaceDeformer::LocalBlockUnpackedPN, UnpackedBlockData, SIMDComponent, FloatComponent,
    IgnoreComponent, IgnoreComponent, hclObjectSpaceDeformer::TwoBlendEntryBlock>(
    const LocalBlockUnpackedPN* currentBlendValues, const TwoBlendEntryBlock* currentBlendBlock,
    const hkMatrix4f* compositeMatrices, const SIMDComponent& positionAccess,
    const FloatComponent& normalAccess, const IgnoreComponent& tangentAccess,
    const IgnoreComponent& biTangentAccess)
{
    const TwoBlendEntryBlock* const& block = currentBlendBlock;
    hkMath::forcePrefetch<sizeof(TwoBlendEntryBlock)>(block);
    const hkUint16* bones = currentBlendBlock->m_boneIndices;
    const hkUint16* vertexIndices = currentBlendBlock->m_vertexIndices;
    const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
    const hkVector4f weightScale = xmm_3b8080813b8080813b8080813b808081;
    LocalPositionReader reader;
    reader.m_position = currentBlendValues->m_localPosition;
    for (int i = 0; i < 16; ++i)
    {
        hkVector4f weights;
        const hkMatrix4f& first = compositeMatrices[bones[0]];
        const hkMatrix4f& second = compositeMatrices[bones[1]];
        const hkVector4f position = *reader.m_position;
        const hkVector4f normal = reader.m_position[16]; // m_localNormal follows the 16 positions
        const hkUint16 vertexIndex = vertexIndices[i];
        hkIntVector packed, unpacked;
        hkMatrix4f blend, contribution;
        packed.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
        unpacked.setSplit8To32(packed);
        unpacked.convertU32ToF32(weights);
        weights.mul(weightScale);
        blend.setMul(weights.getComponent<0>(), first);
        contribution.setMul(weights.getComponent<1>(), second);
        blend._add(contribution);
        hkVector4f result;
        hkVector4f* out = &result;
        bones += 2;
        blend.transformPosition(position, *out);
        boneWeights += 2;
        hkVector4f resultNormal;
        hkVector4f* outN = &resultNormal;
        blend.transformDirection(normal, *outN);
        ++reader.m_position;
        positionAccess.store(vertexIndex, result);
        normalAccess.store(vertexIndex, resultNormal);
    }
}
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNOperatorCpu_9

// @f4 0x141e8f1e0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformercpu.cxx:18
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPN_UnpackedBlockData_FloatComponent {
// src: PC_PDB_2019 0x141e8f1e0
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
	virtual unsigned int _getRuntimeBufferSize();
	virtual void* _prepareRuntimeBuffers(void*);
	virtual hkResult notifyBeginAccess(const struct hclBufferUsage&);
	virtual hkResult notifyEndAccess();
	virtual hkResult notifyActive();
	virtual hkResult notifyInactive();

	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	hkUint32 m_currentShadowIndex;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				m.transformPosition(m_component, m_component);
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;
		};
	};


	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vertexIndex, BaseComponent::BlendData& data) const
		{
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride);
			data.m_component.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

		__forceinline void nextBatch() {}
	};

	struct IgnoreComponent
	{
		struct BlockData
		{
			__forceinline BlockData(const hkPackedVector3*) {}
			__forceinline BlockData(const hkVector4f*) {}
			__forceinline void next() {}
		};

		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		struct VertexData {};

		__forceinline IgnoreComponent(const hclVectorBuffer&, hkUint16, hkUint16) {}
		__forceinline void store(hkUint16, BlendData&) const {}
		__forceinline void nextBatch() {}
	};


	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { m_currentUnpacked++; }
		__forceinline void unpack(BaseComponent::BlendData& data) { data.m_component = *m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
	};

}

class hclObjectSpaceDeformer
{
public:
	enum ControlByte
	{
		FOUR_BLEND = 0,
		THREE_BLEND = 1,
		TWO_BLEND = 2,
		ONE_BLEND = 3
	};

	struct FourBlendEntryBlock
	{
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[64];
		hkUint8 m_boneWeights[64];
	};

	struct ThreeBlendEntryBlock
	{
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct TwoBlendEntryBlock
	{
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct OneBlendEntryBlock
	{
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPN* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPN*) { return 0; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPN*) { return 0; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	static __forceinline void _objectSpaceDeformOneBlendBlock(
		const LocalBlock* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
	static __forceinline void _objectSpaceDeformBlock(
		const LocalBlock* currentBlendValues,
		const BlendBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	void _objectSpaceDeformCpu(
		const LocalBlock* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<hkUint8, hkContainerHeapAllocator> m_controlBytes;
	hkUint16 m_startVertexIndex;
	hkUint16 m_endVertexIndex;
	hkUint16 m_batchSizeSpu;
	hkBool m_partialWrite;
};

namespace hclNSObjectSpaceDeformer
{
	template <typename BlendBlock>
	struct BlendTraits;

	template <>
	struct BlendTraits<hclObjectSpaceDeformer::OneBlendEntryBlock>
	{
		static __forceinline const hkMatrix4f& getMatrix(
			const hkUint16*& boneIndices,
			const hkUint8*&,
			const hkMatrix4f* compositeMatrices,
			hkMatrix4f&)
		{
			return compositeMatrices[*boneIndices];
		}
		static __forceinline const hkUint16* initBones(const hclObjectSpaceDeformer::OneBlendEntryBlock* b) { return b->m_boneIndices; }
		static __forceinline const hkUint8* initWeights(const hclObjectSpaceDeformer::OneBlendEntryBlock*) { return 0; }
		static __forceinline void advance(const hkUint16*& boneIndices, const hkUint8*&) { boneIndices += 1; }
	};

	template <>
	struct BlendTraits<hclObjectSpaceDeformer::TwoBlendEntryBlock>
	{
		static __forceinline const hkMatrix4f& getMatrix(
			const hkUint16*& boneIndices,
			const hkUint8*& boneWeights,
			const hkMatrix4f* compositeMatrices,
			hkMatrix4f& blendMatrix)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];

			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			hkVector4f scale;
			scale.setAll(1.0f / 255.0f);
			weights.mul(scale);

			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp;
			tmp.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp);
			return blendMatrix;
		}
		static __forceinline const hkUint16* initBones(const hclObjectSpaceDeformer::TwoBlendEntryBlock* b) { return b->m_boneIndices; }
		static __forceinline const hkUint8* initWeights(const hclObjectSpaceDeformer::TwoBlendEntryBlock* b) { return b->m_boneWeights; }
		static __forceinline void advance(const hkUint16*& boneIndices, const hkUint8*& boneWeights) { boneIndices += 2; boneWeights += 2; }
	};

	template <>
	struct BlendTraits<hclObjectSpaceDeformer::ThreeBlendEntryBlock>
	{
		static __forceinline const hkMatrix4f& getMatrix(
			const hkUint16*& boneIndices,
			const hkUint8*& boneWeights,
			const hkMatrix4f* compositeMatrices,
			hkMatrix4f& blendMatrix)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];

			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			hkVector4f scale;
			scale.setAll(1.0f / 255.0f);
			weights.mul(scale);

			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
			return blendMatrix;
		}
		static __forceinline const hkUint16* initBones(const hclObjectSpaceDeformer::ThreeBlendEntryBlock* b) { return b->m_boneIndices; }
		static __forceinline const hkUint8* initWeights(const hclObjectSpaceDeformer::ThreeBlendEntryBlock* b) { return b->m_boneWeights; }
		static __forceinline void advance(const hkUint16*& boneIndices, const hkUint8*& boneWeights) { boneIndices += 3; boneWeights += 3; }
	};

	template <>
	struct BlendTraits<hclObjectSpaceDeformer::FourBlendEntryBlock>
	{
		static __forceinline const hkMatrix4f& getMatrix(
			const hkUint16*& boneIndices,
			const hkUint8*& boneWeights,
			const hkMatrix4f* compositeMatrices,
			hkMatrix4f& blendMatrix)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];

			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			hkVector4f scale;
			scale.setAll(1.0f / 255.0f);
			weights.mul(scale);

			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			hkMatrix4f tmp3;
			tmp3.setMul(weights.getComponent<3>(), c3);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
			blendMatrix._add(tmp3);
			return blendMatrix;
		}
		static __forceinline const hkUint16* initBones(const hclObjectSpaceDeformer::FourBlendEntryBlock* b) { return b->m_boneIndices; }
		static __forceinline const hkUint8* initWeights(const hclObjectSpaceDeformer::FourBlendEntryBlock* b) { return b->m_boneWeights; }
		static __forceinline void advance(const hkUint16*& boneIndices, const hkUint8*& boneWeights) { boneIndices += 4; boneWeights += 4; }
	};
}

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock(
	const LocalBlock* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(OneBlendEntryBlock)>(current1BlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));

	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = current1BlendBlock->m_vertexIndices[v];
		const hkMatrix4f& blendMatrix = compositeMatrices[*boneIndices];

		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		boneIndices++;

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformBlock(
	const LocalBlock* currentBlendValues,
	const BlendBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(BlendBlock)>(currentBlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));

	const hkUint16* boneIndices = hclNSObjectSpaceDeformer::BlendTraits<BlendBlock>::initBones(currentBlendBlock);
	const hkUint8* boneWeights = hclNSObjectSpaceDeformer::BlendTraits<BlendBlock>::initWeights(currentBlendBlock);

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];

		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;

		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		hkMatrix4f tempMatrix;
		const hkMatrix4f& blendMatrix = hclNSObjectSpaceDeformer::BlendTraits<BlendBlock>::getMatrix(
			boneIndices, boneWeights, compositeMatrices, tempMatrix);
		hclNSObjectSpaceDeformer::BlendTraits<BlendBlock>::advance(boneIndices, boneWeights);

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
void hclObjectSpaceDeformer::_objectSpaceDeformCpu(
	const LocalBlock* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "TtObject Space Deform";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}

	const hkUint8* controlBytes = m_controlBytes.begin();
	const FourBlendEntryBlock* fourBlendEntries = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* threeBlendEntries = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* twoBlendEntries = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* oneBlendEntries = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	PositionComponent positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NormalComponent normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TangentComponent tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BiTangentComponent biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);

		switch (*controlBytes)
		{
		case FOUR_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, fourBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			fourBlendEntries++;
			hkMath::forcePrefetch<256>(fourBlendEntries);
			break;

		case THREE_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, threeBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			threeBlendEntries++;
			hkMath::forcePrefetch<256>(threeBlendEntries);
			break;

		case TWO_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, twoBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			twoBlendEntries++;
			hkMath::forcePrefetch<256>(twoBlendEntries);
			break;

		case ONE_BLEND:
			_objectSpaceDeformOneBlendBlock<LocalBlock, BlockData>(
				currentBlendValues, oneBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			oneBlendEntries++;
			hkMath::forcePrefetch<256>(oneBlendEntries);
			break;
		}

		controlBytes++;
	}

	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "Et";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformCpu<
	hclObjectSpaceDeformer::LocalBlockUnpackedPN,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPN*,
	const hkMatrix4f*,
	const hclBuffer&) const;
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPN_UnpackedBlockData_FloatComponent
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e8fbd0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformercpu.cxx:18
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPN_UnpackedBlockData_SIMDComponent_IgnoreComponent {
// src: PC_PDB_2019 0x141e8fbd0
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};


struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

class hclBuffer : public hkReferencedObject
{
public:
	virtual unsigned int _getRuntimeBufferSize();
	virtual void* _prepareRuntimeBuffers(void*);
	virtual hkResult notifyBeginAccess(const struct hclBufferUsage&);
	virtual hkResult notifyEndAccess();
	virtual hkResult notifyActive();
	virtual hkResult notifyInactive();

	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	hkUint32 m_currentShadowIndex;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				m.transformPosition(m_component, m_component);
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;
		};
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vertexIndex, BaseComponent::BlendData& data) const
		{
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(
				reinterpret_cast<char*>(m_vectorBuffer.m_bufferStart) + static_cast<hkUlong>(vertexIndex) * m_vectorBuffer.m_stride);
			*ptr = data.m_component;
		}

		__forceinline void nextBatch() {}
	};


	struct IgnoreComponent
	{
		struct BlockData
		{
			__forceinline BlockData(const hkPackedVector3*) {}
			__forceinline BlockData(const hkVector4f*) {}
			__forceinline void next() {}
		};

		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		struct VertexData {};

		__forceinline IgnoreComponent(const hclVectorBuffer&, hkUint16, hkUint16) {}
		__forceinline void store(hkUint16, BlendData&) const {}
		__forceinline void nextBatch() {}
	};


	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { m_currentUnpacked++; }
		__forceinline void unpack(BaseComponent::BlendData& data) { data.m_component = *m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
	};

}

class hclObjectSpaceDeformer
{
public:
	enum ControlByte
	{
		FOUR_BLEND = 0,
		THREE_BLEND = 1,
		TWO_BLEND = 2,
		ONE_BLEND = 3
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_BLENDS = 4 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[64];
		hkUint8 m_boneWeights[64];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_BLENDS = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_BLENDS = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct OneBlendEntryBlock
	{
		enum { NUM_BLENDS = 1 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPN* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPN*) { return 0; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPN*) { return 0; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	static __forceinline void _objectSpaceDeformOneBlendBlock(
		const LocalBlock* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
	static __forceinline void _objectSpaceDeformBlock(
		const LocalBlock* currentBlendValues,
		const BlendBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	void _objectSpaceDeformCpu(
		const LocalBlock* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<hkUint8, hkContainerHeapAllocator> m_controlBytes;
	hkUint16 m_startVertexIndex;
	hkUint16 m_endVertexIndex;
	hkUint16 m_batchSizeSpu;
	hkBool m_partialWrite;
};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock(
	const LocalBlock* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(OneBlendEntryBlock)>(current1BlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));

	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = current1BlendBlock->m_vertexIndices[v];
		const hkMatrix4f& blendMatrix = compositeMatrices[*boneIndices];

		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		boneIndices++;

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
__forceinline void hclObjectSpaceDeformer::_objectSpaceDeformBlock(
	const LocalBlock* currentBlendValues,
	const BlendBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(BlendBlock)>(currentBlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));

	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	hkVector4f scale;
	scale.setAll(1.0f / 255.0f);

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];
		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);
		hkMatrix4f blendMatrix;
		switch (BlendBlock::NUM_BLENDS)
		{
		case 2:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		hkIntVector weightsInt;
		weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
		weightsInt.setSplit8To32(weightsInt);
		hkVector4f weights;
		weightsInt.convertU32ToF32(weights);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp;
		tmp.setMul(weights.getComponent<1>(), c1);
		blendMatrix._add(tmp);
			break;
		}
		case 3:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
		hkVector4f weights;
		weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp1;
		tmp1.setMul(weights.getComponent<1>(), c1);
		hkMatrix4f tmp2;
		tmp2.setMul(weights.getComponent<2>(), c2);
		blendMatrix._add(tmp1);
		blendMatrix._add(tmp2);
			break;
		}
		case 4:
		{
		const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
		const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
		const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
		const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
		hkIntVector weightsInt;
		weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
		weightsInt.setSplit8To32(weightsInt);
		hkVector4f weights;
		weightsInt.convertU32ToF32(weights);
		weights.mul(scale);
		blendMatrix.setMul(weights.getComponent<0>(), c0);
		hkMatrix4f tmp1;
		tmp1.setMul(weights.getComponent<1>(), c1);
		hkMatrix4f tmp2;
		tmp2.setMul(weights.getComponent<2>(), c2);
		hkMatrix4f tmp3;
		tmp3.setMul(weights.getComponent<3>(), c3);
		blendMatrix._add(tmp1);
		blendMatrix._add(tmp2);
		blendMatrix._add(tmp3);
			break;
		}
		}
		boneIndices += BlendBlock::NUM_BLENDS;
		boneWeights += BlendBlock::NUM_BLENDS;
		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);
		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}
template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
void hclObjectSpaceDeformer::_objectSpaceDeformCpu(
	const LocalBlock* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "TtObject Space Deform";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}

	const hkUint8* controlBytes = m_controlBytes.begin();
	const FourBlendEntryBlock* fourBlendEntries = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* threeBlendEntries = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* twoBlendEntries = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* oneBlendEntries = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	PositionComponent positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NormalComponent normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TangentComponent tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BiTangentComponent biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);

		switch (*controlBytes)
		{
		case FOUR_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, fourBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			fourBlendEntries++;
			hkMath::forcePrefetch<256>(fourBlendEntries);
			break;

		case THREE_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, threeBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			threeBlendEntries++;
			hkMath::forcePrefetch<256>(threeBlendEntries);
			break;

		case TWO_BLEND:
			_objectSpaceDeformBlock<LocalBlock, BlockData>(
				currentBlendValues, twoBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			twoBlendEntries++;
			hkMath::forcePrefetch<256>(twoBlendEntries);
			break;

		case ONE_BLEND:
			_objectSpaceDeformOneBlendBlock<LocalBlock, BlockData>(
				currentBlendValues, oneBlendEntries, compositeMatrices,
				positionAccess, normalAccess, tangentAccess, biTangentAccess);
			currentBlendValues++;
			oneBlendEntries++;
			hkMath::forcePrefetch<256>(oneBlendEntries);
			break;
		}

		controlBytes++;
	}

	if (monitorStream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
		h->m_commandAndMonitor = "Et";
		h->setTime();
		monitorStream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformCpu<
	hclObjectSpaceDeformer::LocalBlockUnpackedPN,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPN*,
	const hkMatrix4f*,
	const hclBuffer&) const;
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPN_UnpackedBlockData_SIMDComponent_IgnoreComponent
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e910a0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:494
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockPN_PackedBlockData_SIMDComponent_IgnoreComponent {
// src: PC_PDB_2019 0x141e910a0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkUint32 m_flags;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				m.transformPosition(m_component, m_component);
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(
				reinterpret_cast<char*>(m_vectorBuffer.m_bufferStart) + static_cast<hkUlong>(vIndex) * m_vectorBuffer.m_stride);
			*ptr = blendData.m_component;
		}

	};

	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, hkUint16, hkUint16) {}
		__forceinline void store(hkUint16, BlendData&) const {}
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
	};

}

class hclObjectSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_BONES = 1 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockPN
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPN* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPN*) { return 0; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPN*) { return 0; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	static void __cdecl _objectSpaceDeformOneBlendBlock(
		const LocalBlock* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);
};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
void __cdecl hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock(
	const LocalBlock* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(OneBlendEntryBlock)>(current1BlendBlock);
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = current1BlendBlock->m_vertexIndices[v];
		const hkMatrix4f& blendMatrix = compositeMatrices[*boneIndices];

		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;

		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();

		++boneIndices;

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock<
	hclObjectSpaceDeformer::LocalBlockPN,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent>(
	const hclObjectSpaceDeformer::LocalBlockPN*,
	const hclObjectSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::IgnoreComponent&,
	const hclNSObjectSpaceDeformer::IgnoreComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockPN_PackedBlockData_SIMDComponent_IgnoreComponent
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e911b0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:494
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockPN_PackedBlockData_SIMDComponent_FloatComponent {
// src: PC_PDB_2019 0x141e911b0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkUint32 m_flags;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				m.transformPosition(m_component, m_component);
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				hkVector4f tmp;
				m.transformDirection(m_component, tmp);
				m_component = tmp;
			}
		};

	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(
				reinterpret_cast<char*>(m_vectorBuffer.m_bufferStart) + static_cast<hkUlong>(vIndex) * m_vectorBuffer.m_stride);
			*ptr = blendData.m_component;
		}

	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vIndex * m_vectorBuffer.m_stride);
			blendData.m_component.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

	};

	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, hkUint16, hkUint16) {}
		__forceinline void store(hkUint16, BlendData&) const {}
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
	};

}

class hclObjectSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_BONES = 1 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockPN
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPN* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPN*) { return 0; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPN*) { return 0; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	static void __cdecl _objectSpaceDeformOneBlendBlock(
		const LocalBlock* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);
};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
void __cdecl hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock(
	const LocalBlock* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(OneBlendEntryBlock)>(current1BlendBlock);
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = current1BlendBlock->m_vertexIndices[v];
		const hkMatrix4f& blendMatrix = compositeMatrices[*boneIndices];

		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;

		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();

		++boneIndices;

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock<
	hclObjectSpaceDeformer::LocalBlockPN,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent>(
	const hclObjectSpaceDeformer::LocalBlockPN*,
	const hclObjectSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::IgnoreComponent&,
	const hclNSObjectSpaceDeformer::IgnoreComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockPN_PackedBlockData_SIMDComponent_FloatComponent
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e913f0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:494
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_hclObjectSpaceSkinPNOperatorCpu {
// src: PC_PDB_2019 0x141e913f0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkUint32 m_flags;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				m.transformPosition(m_component, m_component);
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(
				reinterpret_cast<char*>(m_vectorBuffer.m_bufferStart) + static_cast<hkUlong>(vIndex) * m_vectorBuffer.m_stride);
			*ptr = blendData.m_component;
		}

	};

	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, hkUint16, hkUint16) {}
		__forceinline void store(hkUint16, BlendData&) const {}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
	};
}

class hclObjectSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_BONES = 1 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPN* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPN*) { return 0; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPN*) { return 0; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	static void __cdecl _objectSpaceDeformOneBlendBlock(
		const LocalBlock* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);
};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
void __cdecl hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock(
	const LocalBlock* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(OneBlendEntryBlock)>(current1BlendBlock);
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = current1BlendBlock->m_vertexIndices[v];
		const hkMatrix4f& blendMatrix = compositeMatrices[*boneIndices];

		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;

		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();

		++boneIndices;

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock<
	hclObjectSpaceDeformer::LocalBlockUnpackedPN,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPN*,
	const hclObjectSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::IgnoreComponent&,
	const hclNSObjectSpaceDeformer::IgnoreComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_hclObjectSpaceSkinPNOperatorCpu
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e914d0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:494
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_hclObjectSpaceSkinPNOperatorCpu_2 {
// src: PC_PDB_2019 0x141e914d0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkUint32 m_flags;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				m.transformPosition(m_component, m_component);
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(
				reinterpret_cast<char*>(m_vectorBuffer.m_bufferStart) + static_cast<hkUlong>(vIndex) * m_vectorBuffer.m_stride);
			*ptr = blendData.m_component;
		}

	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vIndex * m_vectorBuffer.m_stride);
			blendData.m_component.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

	};

	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, hkUint16, hkUint16) {}
		__forceinline void store(hkUint16, BlendData&) const {}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
	};
}

class hclObjectSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_BONES = 1 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPN* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPN*) { return 0; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPN*) { return 0; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	static void __cdecl _objectSpaceDeformOneBlendBlock(
		const LocalBlock* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);
};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
void __cdecl hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock(
	const LocalBlock* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(OneBlendEntryBlock)>(current1BlendBlock);
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = current1BlendBlock->m_vertexIndices[v];
		const hkMatrix4f& blendMatrix = compositeMatrices[*boneIndices];

		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;

		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();

		++boneIndices;

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock<
	hclObjectSpaceDeformer::LocalBlockUnpackedPN,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPN*,
	const hclObjectSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::IgnoreComponent&,
	const hclNSObjectSpaceDeformer::IgnoreComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_hclObjectSpaceSkinPNOperatorCpu_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
