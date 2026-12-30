// Functions of Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNTBOperatorCpu in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/Output.h"
#include "shared/StackBlock.h"
#include "shared/TimerBuffer.h"
#include "shared/TimerEntry.h"
#include "shared/Worker.h"
#include "types/hclVectorBuffer.h"
#include "types/hclTransformSet.h"
#include "enums/hclOperatorType.h"

// @f4 0x141e9e380  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNTBOperatorCpu.cpp:22
namespace ns_hclObjectSpaceSkinPNTBOperator_ctor_hclObjectSpaceSkinPNTBOperatorCpu {
// hclObjectSpaceSkinPNTBOperator::`vftable'  // src: PDB 1.10.155
extern const unsigned char hclObjectSpaceSkinPNTBOperator_vftable[];
extern const char str_Object_Space_Skin_Operator_PNTB[];  // "Object-Space Skin Operator (PNTB)"

// hkStringPtr::operator=  // src: PDB 1.10.155
void hkStringPtr_operator_assign_char(void* apString, const char* apValue);

// hclObjectSpaceSkinOperator::hclObjectSpaceSkinOperator  // src: PDB 1.10.155
void hclObjectSpaceSkinOperator_ctor(void* apThis, unsigned int auiType);

struct LocalBlockPNTB;
struct LocalBlockUnpackedPNTB;

// src: PDB 1.10.155
template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void Init()
    {
        m_capacityAndFlags = (int)0x80000000;
        m_data = nullptr;
        m_size = 0;
    }
};

// src: PDB 1.10.155
template <typename T>
struct hkUnpackedArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void Init()
    {
        m_data = nullptr;
        m_size = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};


// src: PDB 1.10.155
struct hclObjectSpaceSkinPNTBOperator
{
    const void* __vftable;                                // 0x000
    unsigned char _pad0[0x10 - 0x08];                     // 0x008
    hkStringPtr m_name;                                   // 0x010
    unsigned char _pad1[0xa0 - 0x18];                     // 0x018
    hkArray<LocalBlockPNTB> m_localPNTBs;                 // 0x0a0
    hkUnpackedArray<LocalBlockUnpackedPNTB> m_localUnpackedPNTBs; // 0x0b0
};

// hclObjectSpaceSkinPNTBOperator::hclObjectSpaceSkinPNTBOperator  // src: PDB 1.10.155
hclObjectSpaceSkinPNTBOperator* hclObjectSpaceSkinPNTBOperator_ctor(hclObjectSpaceSkinPNTBOperator* apThis)
{
    hclObjectSpaceSkinOperator_ctor(apThis, HCL_OPERATOR_OBJECTSPACE_SKIN_PNTB);
    apThis->__vftable = hclObjectSpaceSkinPNTBOperator_vftable;
    apThis->m_localPNTBs.Init();
    apThis->m_localUnpackedPNTBs.Init();
    hkStringPtr_operator_assign_char(&apThis->m_name, str_Object_Space_Skin_Operator_PNTB);
    return apThis;
}
}   // namespace ns_hclObjectSpaceSkinPNTBOperator_ctor_hclObjectSpaceSkinPNTBOperatorCpu

// @f4 0x141e9e4b0  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNTBOperatorCpu.cpp:32
class hclObjectSpaceSkinPNTBOperator;

unsigned int hclObjectSpaceSkinPNTBOperator_spuElfsSupported(const hclObjectSpaceSkinPNTBOperator*)
{
    return 1u;
}

// @f4 0x141e9e4c0  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNTBOperatorCpu.cpp:37
unsigned char* hclObjectSpaceSkinPNTBOperator_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}

// @f4 0x141e9e4d0  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNTBOperatorCpu.cpp:102
struct SkinAccessTracker;
template<class Entry>
struct ClothArray
{
    Entry* entries;
    int32_t count;
    uint32_t capacityAndFlags;
};

struct ClothBufferAccess;
struct ClothTransformAccess;
struct SkinBatch;
struct SkinBatchLists
{
    ClothArray<SkinBatch> fourInfluences;
    ClothArray<SkinBatch> threeInfluences;
    ClothArray<SkinBatch> twoInfluences;
    ClothArray<SkinBatch> oneInfluence;
};

struct ObjectSpaceSkinOperator
{
    const void* dispatch;
    uint32_t referenceState;
    uint32_t operatorId;
    const char* name;
    ClothArray<ClothBufferAccess> bufferAccess;
    ClothArray<ClothTransformAccess> transformAccess;
    uint64_t executionFlags;
    int32_t transformSetIndex;
    SkinBatchLists batches;
};

void hclObjectSpaceDeformer_flagVerticesWritten(const SkinBatchLists* batches, SkinAccessTracker* tracker,
                  int32_t transformSetIndex, uint32_t channel);

void hclObjectSpaceSkinPNTBOperator_getBufferUsage(const ObjectSpaceSkinOperator* skin, SkinAccessTracker* tracker)
{
    hclObjectSpaceDeformer_flagVerticesWritten(&skin->batches, tracker, skin->transformSetIndex, 0);
    hclObjectSpaceDeformer_flagVerticesWritten(&skin->batches, tracker, skin->transformSetIndex, 1);
    hclObjectSpaceDeformer_flagVerticesWritten(&skin->batches, tracker, skin->transformSetIndex, 2);
    hclObjectSpaceDeformer_flagVerticesWritten(&skin->batches, tracker, skin->transformSetIndex, 3);
}

// @f4 0x141e9e550  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPNTBOperatorCpu.cpp:42
namespace ns_hclObjectSpaceSkinPNTBOperator_executeCpu {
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

namespace hclObjectSpaceDeformer {
struct LocalBlockPNTB;
struct LocalBlockUnpackedPNTB;
}
namespace hclNSObjectSpaceDeformer {
struct PackedBlockData;
struct UnpackedBlockData;
struct FloatComponent;
struct SIMDComponent;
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

class hclObjectSpaceSkinPNTBOperator : public hclObjectSpaceSkinOperator
{
public:
    BlockArray<hclObjectSpaceDeformer::LocalBlockPNTB> m_localPNTBs;
    BlockArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB> m_localUnpackedPNTBs;

    void executeCpu(hclTransformSet const& transformSetIn,
                    hclBuffer const& bufferOut) const;
};

class hclBuffer { char m_data[272]; };

// src: PC_PDB_2019 0x141e9e550
void hclObjectSpaceSkinPNTBOperator::executeCpu(
    hclTransformSet const& transformSetIn, hclBuffer const& bufferOut) const
{
    TimerBuffer* __restrict tls = (TimerBuffer*)TlsGetValue(hkMonitorStream_m_instance);
    timerBegin(tls, "TtObject-Space Skin (PNTB)");

    int t = ((const char*)&bufferOut)[0x60] & 1;
    int n = ((const char*)&bufferOut)[0x48] & 1;
    int p = ((const char*)&bufferOut)[0x20] & 1;
    int b = ((const char*)&bufferOut)[0x78] & 1;
    int component = (t ? 16 : 0) + (n ? 256 : 0) + (p ? 4096 : 0) + b;
    if (m_localPNTBs.m_size > 0)
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPNTB,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent>(
                            m_localPNTBs.m_data, transformSetIn, bufferOut);
            break;
        case 0x1111:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPNTB,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent>(
                            m_localPNTBs.m_data, transformSetIn, bufferOut);
            break;
        case 0x1110:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPNTB,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent>(
                            m_localPNTBs.m_data, transformSetIn, bufferOut);
            break;
        case 0x1100:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPNTB,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent>(
                            m_localPNTBs.m_data, transformSetIn, bufferOut);
            break;
        case 0x1000:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockPNTB,
                        hclNSObjectSpaceDeformer::PackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent>(
                            m_localPNTBs.m_data, transformSetIn, bufferOut);
            break;
        }
    }
    else
    {
        switch (component)
        {
        default:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent>(
                            m_localUnpackedPNTBs.m_data, transformSetIn, bufferOut);
            break;
        case 0x1111:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent>(
                            m_localUnpackedPNTBs.m_data, transformSetIn, bufferOut);
            break;
        case 0x1110:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent>(
                            m_localUnpackedPNTBs.m_data, transformSetIn, bufferOut);
            break;
        case 0x1100:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent>(
                            m_localUnpackedPNTBs.m_data, transformSetIn, bufferOut);
            break;
        case 0x1000:
            this->_executeCpu<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
                        hclNSObjectSpaceDeformer::UnpackedBlockData,
                        hclNSObjectSpaceDeformer::SIMDComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent,
                        hclNSObjectSpaceDeformer::FloatComponent>(
                            m_localUnpackedPNTBs.m_data, transformSetIn, bufferOut);
            break;
        }
    }

    timerBegin(tls, str_Et);
}
}   // namespace ns_hclObjectSpaceSkinPNTBOperator_executeCpu

// @f4 0x141e9e880  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cxx:18
namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_FloatComponent {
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
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_FloatComponent(void* target, void* argument, char* memory, Output* output);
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
void hclObjectSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_FloatComponent(Worker* worker, void* currentBlendValues, hclTransformSet* transformSetIn, Output* bufferOut)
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
    hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_FloatComponent(worker->field_48, currentBlendValues, memory, bufferOut);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_FloatComponent

// @f4 0x141e9ea40  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cxx:18
namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNTBOpera {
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
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT(void* target, void* argument, char* memory, Output* output);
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
void hclObjectSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNTBOpera(Worker* worker, void* currentBlendValues, hclTransformSet* transformSetIn, Output* bufferOut)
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
    hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT(worker->field_48, currentBlendValues, memory, bufferOut);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNTBOpera

// @f4 0x141e9ec00  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cxx:18
namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNTBOpera_2 {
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
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT_2(void* target, void* argument, char* memory, Output* output);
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
void hclObjectSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNTBOpera_2(Worker* worker, void* currentBlendValues, hclTransformSet* transformSetIn, Output* bufferOut)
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
    hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT_2(worker->field_48, currentBlendValues, memory, bufferOut);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNTBOpera_2

// @f4 0x141e9edc0  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cxx:18
namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNTBOpera_3 {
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
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT_3(void* target, void* argument, char* memory, Output* output);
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
void hclObjectSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNTBOpera_3(Worker* worker, void* currentBlendValues, hclTransformSet* transformSetIn, Output* bufferOut)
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
    hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT_3(worker->field_48, currentBlendValues, memory, bufferOut);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNTBOpera_3

// @f4 0x141e9ef80  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cxx:18
namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNTBOpera_4 {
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
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT_4(void* target, void* argument, char* memory, Output* output);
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
void hclObjectSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNTBOpera_4(Worker* worker, void* currentBlendValues, hclTransformSet* transformSetIn, Output* bufferOut)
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
    hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT_4(worker->field_48, currentBlendValues, memory, bufferOut);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNTBOpera_4

// @f4 0x141e9f140  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cxx:18
namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent {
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
void hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent(void* target, void* argument, char* memory, Output* output);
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
void hclObjectSpaceSkinOperator_executeCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent(Worker* worker, void* currentBlendValues, hclTransformSet* transformSetIn, Output* bufferOut)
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
    hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent(worker->field_48, currentBlendValues, memory, bufferOut);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}
}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent

// @f4 0x141e9f300  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cxx:18
namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTBOperatorCpu {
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
void hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu(void* target, void* argument, char* memory, Output* output);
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
void hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTBOperatorCpu(Worker* worker, void* currentBlendValues, hclTransformSet* transformSetIn, Output* bufferOut)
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
    hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu(worker->field_48, currentBlendValues, memory, bufferOut);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}

}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTBOperatorCpu

// @f4 0x141e9f4c0  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cxx:18
namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTBOperatorCpu_2 {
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
void hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_2(void* target, void* argument, char* memory, Output* output);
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
void hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTBOperatorCpu_2(Worker* worker, void* currentBlendValues, hclTransformSet* transformSetIn, Output* bufferOut)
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
    hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_2(worker->field_48, currentBlendValues, memory, bufferOut);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}

}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTBOperatorCpu_2

// @f4 0x141e9f680  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cxx:18
namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTBOperatorCpu_3 {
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
void hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_3(void* target, void* argument, char* memory, Output* output);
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
void hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTBOperatorCpu_3(Worker* worker, void* currentBlendValues, hclTransformSet* transformSetIn, Output* bufferOut)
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
    hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_3(worker->field_48, currentBlendValues, memory, bufferOut);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}

}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTBOperatorCpu_3

// @f4 0x141e9f840  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cxx:18
namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTBOperatorCpu_4 {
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
void hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_4(void* target, void* argument, char* memory, Output* output);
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
void hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTBOperatorCpu_4(Worker* worker, void* currentBlendValues, hclTransformSet* transformSetIn, Output* bufferOut)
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
    hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_4(worker->field_48, currentBlendValues, memory, bufferOut);

    ReleaseStack(memory, (count * 64 + 127) & 0xffffff80);

    if ((int32_t)flags >= 0)
        hkContainerHeapAllocator_s_alloc.table->release(&hkContainerHeapAllocator_s_alloc, memory, (flags & 0x3fffffff) * 64);
}

}   // namespace ns_hclObjectSpaceSkinOperator_executeCpu_hclObjectSpaceSkinPNTBOperatorCpu_4

// @f4 0x141e9fa00  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_FloatComponent_FourBlendEntryBlock {
// src: PC_PDB_2019 0x141e9fa00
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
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

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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

		hkMatrix4f blendMatrix;
		if (BlendBlock::NUM_BONES == 2)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			hkVector4f oneOver255;
			oneOver255.setAll(1.0f / 255.0f);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			hkVector4f oneOver255;
			oneOver255.setAll(1.0f / 255.0f);
			weights.mul(oneOver255);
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			hkVector4f oneOver255;
			oneOver255.setAll(1.0f / 255.0f);
			weights.mul(oneOver255);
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

		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];
		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::FourBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_FloatComponent_FourBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e9fe10  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_FloatComponent_ThreeBlendEntryBlock {
// src: PC_PDB_2019 0x141e9fe10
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
	};

}

class hclObjectSpaceDeformer
{
public:
	struct ThreeBlendEntryBlock
	{
		enum { NUM_BONES = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
	hkIntVector zero;
	zero.setZero();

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

		hkMatrix4f blendMatrix;
		if (BlendBlock::NUM_BONES == 2)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			hkIntVector i16;
			i16.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, i16);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			hkIntVector i16;
			i16.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, i16);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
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

		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];
		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::ThreeBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_FloatComponent_ThreeBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea01c0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_FloatComponent_TwoBlendEntryBlock {
// src: PC_PDB_2019 0x141ea01c0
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
	};

}

class hclObjectSpaceDeformer
{
public:
	struct TwoBlendEntryBlock
	{
		enum { NUM_BONES = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::TwoBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::TwoBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_FloatComponent_TwoBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea0500  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_FourBlendEntryBlock {
// src: PC_PDB_2019 0x141ea0500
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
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

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			hkVector4f oneOver255;
			oneOver255.setAll(1.0f / 255.0f);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			hkVector4f oneOver255;
			oneOver255.setAll(1.0f / 255.0f);
			weights.mul(oneOver255);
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			hkVector4f oneOver255;
			oneOver255.setAll(1.0f / 255.0f);
			weights.mul(oneOver255);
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclObjectSpaceDeformer::FourBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_FourBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea08e0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_ThreeBlendEntryBlock {
// src: PC_PDB_2019 0x141ea08e0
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
	};

}

class hclObjectSpaceDeformer
{
public:
	struct ThreeBlendEntryBlock
	{
		enum { NUM_BONES = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::ThreeBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_ThreeBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea0c60  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_TwoBlendEntryBlock {
// src: PC_PDB_2019 0x141ea0c60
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
	};

}

class hclObjectSpaceDeformer
{
public:
	struct TwoBlendEntryBlock
	{
		enum { NUM_BONES = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclObjectSpaceDeformer::TwoBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::TwoBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_TwoBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea0f70  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP {
// src: PC_PDB_2019 0x141ea0f70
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

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(
				reinterpret_cast<char*>(m_vectorBuffer.m_bufferStart) + static_cast<hkUlong>(vIndex) * m_vectorBuffer.m_stride);
			*ptr = blendData.m_component;
		}

		__forceinline void nextBatch() {}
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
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
	struct FourBlendEntryBlock
	{
		enum { NUM_BONES = 4 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[64];
		hkUint8 m_boneWeights[64];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_BONES = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_BONES = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct OneBlendEntryBlock
	{
		enum { NUM_BONES = 1 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockP
	{
		hkPackedVector3 m_localPosition[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockP*) { return 0; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockP*) { return 0; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockP*) { return 0; }
	};

	struct LocalBlockPN
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPN* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPN*) { return 0; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPN*) { return 0; }
	};

	struct LocalBlockPNT
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNT* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNT* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNT*) { return 0; }
	};

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
	};

	struct LocalBlockUnpackedP
	{
		hkVector4f m_localPosition[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedP*) { return 0; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedP*) { return 0; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedP*) { return 0; }
	};

	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPN* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPN*) { return 0; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPN*) { return 0; }
	};

	struct LocalBlockUnpackedPNT
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNT* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNT* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNT*) { return 0; }
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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

namespace hclNSObjectSpaceDeformer
{
	template <typename BlendBlock>
	struct BlendTraits;

	template <>
	struct BlendTraits<hclObjectSpaceDeformer::TwoBlendEntryBlock>
	{
		static __forceinline const hkMatrix4f& getMatrix(
			const hkUint16*& boneIndices,
			const hkUint8*& boneWeights,
			const hkMatrix4f* compositeMatrices,
			hkMatrix4f& blendMatrix,
			hkVector4fParameter oneOver255)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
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
			hkMatrix4f& blendMatrix,
			hkVector4fParameter oneOver255)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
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
			hkMatrix4f& blendMatrix,
			hkVector4fParameter oneOver255)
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
			weights.mul(oneOver255);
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
	const hkUint16* boneIndices = hclNSObjectSpaceDeformer::BlendTraits<BlendBlock>::initBones(currentBlendBlock);
	const hkUint8* boneWeights = hclNSObjectSpaceDeformer::BlendTraits<BlendBlock>::initWeights(currentBlendBlock);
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
		hkMatrix4f tempMatrix;
		const hkMatrix4f& blendMatrix = hclNSObjectSpaceDeformer::BlendTraits<BlendBlock>::getMatrix(boneIndices, boneWeights, compositeMatrices, tempMatrix, oneOver255);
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

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::FourBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea1360  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP_2 {
// src: PC_PDB_2019 0x141ea1360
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
	};

}

class hclObjectSpaceDeformer
{
public:
	struct ThreeBlendEntryBlock
	{
		enum { NUM_BONES = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
	hkIntVector zero;
	zero.setZero();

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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			hkIntVector i16;
			i16.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, i16);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			hkIntVector i16;
			i16.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, i16);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::ThreeBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea16f0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP_3 {
// src: PC_PDB_2019 0x141ea16f0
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
	};

}

class hclObjectSpaceDeformer
{
public:
	struct TwoBlendEntryBlock
	{
		enum { NUM_BONES = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::TwoBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::TwoBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea1a10  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP_4 {
// src: PC_PDB_2019 0x141ea1a10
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

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(
				reinterpret_cast<char*>(m_vectorBuffer.m_bufferStart) + static_cast<hkUlong>(vIndex) * m_vectorBuffer.m_stride);
			*ptr = blendData.m_component;
		}

		__forceinline void nextBatch() {}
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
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
	struct FourBlendEntryBlock
	{
		enum { NUM_BONES = 4 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[64];
		hkUint8 m_boneWeights[64];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_BONES = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_BONES = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct OneBlendEntryBlock
	{
		enum { NUM_BONES = 1 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockP
	{
		hkPackedVector3 m_localPosition[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockP*) { return 0; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockP*) { return 0; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockP*) { return 0; }
	};

	struct LocalBlockPN
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPN* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPN*) { return 0; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPN*) { return 0; }
	};

	struct LocalBlockPNT
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNT* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNT* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNT*) { return 0; }
	};

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
	};

	struct LocalBlockUnpackedP
	{
		hkVector4f m_localPosition[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedP*) { return 0; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedP*) { return 0; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedP*) { return 0; }
	};

	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPN* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPN*) { return 0; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPN*) { return 0; }
	};

	struct LocalBlockUnpackedPNT
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNT* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNT* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNT*) { return 0; }
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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

namespace hclNSObjectSpaceDeformer
{
	template <typename BlendBlock>
	struct BlendTraits;

	template <>
	struct BlendTraits<hclObjectSpaceDeformer::TwoBlendEntryBlock>
	{
		static __forceinline const hkMatrix4f& getMatrix(
			const hkUint16*& boneIndices,
			const hkUint8*& boneWeights,
			const hkMatrix4f* compositeMatrices,
			hkMatrix4f& blendMatrix,
			hkVector4fParameter oneOver255)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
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
			hkMatrix4f& blendMatrix,
			hkVector4fParameter oneOver255)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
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
			hkMatrix4f& blendMatrix,
			hkVector4fParameter oneOver255)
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
			weights.mul(oneOver255);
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
	const hkUint16* boneIndices = hclNSObjectSpaceDeformer::BlendTraits<BlendBlock>::initBones(currentBlendBlock);
	const hkUint8* boneWeights = hclNSObjectSpaceDeformer::BlendTraits<BlendBlock>::initWeights(currentBlendBlock);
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
		hkMatrix4f tempMatrix;
		const hkMatrix4f& blendMatrix = hclNSObjectSpaceDeformer::BlendTraits<BlendBlock>::getMatrix(boneIndices, boneWeights, compositeMatrices, tempMatrix, oneOver255);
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

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::FourBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea1e10  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP_5 {
// src: PC_PDB_2019 0x141ea1e10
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
	};

}

class hclObjectSpaceDeformer
{
public:
	struct ThreeBlendEntryBlock
	{
		enum { NUM_BONES = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
	hkIntVector zero;
	zero.setZero();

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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			hkVector4f oneOver255;
			oneOver255.setAll(1.0f / 255.0f);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			hkVector4f oneOver255;
			oneOver255.setAll(1.0f / 255.0f);
			weights.mul(oneOver255);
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			hkVector4f oneOver255;
			oneOver255.setAll(1.0f / 255.0f);
			weights.mul(oneOver255);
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::ThreeBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP_5
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea21b0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP_6 {
// src: PC_PDB_2019 0x141ea21b0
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
	};

}

class hclObjectSpaceDeformer
{
public:
	struct TwoBlendEntryBlock
	{
		enum { NUM_BONES = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::TwoBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::TwoBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP_6
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea24e0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP_7 {
// src: PC_PDB_2019 0x141ea24e0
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

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(
				reinterpret_cast<char*>(m_vectorBuffer.m_bufferStart) + static_cast<hkUlong>(vIndex) * m_vectorBuffer.m_stride);
			*ptr = blendData.m_component;
		}

		__forceinline void nextBatch() {}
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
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
	struct FourBlendEntryBlock
	{
		enum { NUM_BONES = 4 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[64];
		hkUint8 m_boneWeights[64];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_BONES = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_BONES = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct OneBlendEntryBlock
	{
		enum { NUM_BONES = 1 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockP
	{
		hkPackedVector3 m_localPosition[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockP*) { return 0; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockP*) { return 0; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockP*) { return 0; }
	};

	struct LocalBlockPN
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPN* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPN*) { return 0; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPN*) { return 0; }
	};

	struct LocalBlockPNT
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNT* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNT* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNT*) { return 0; }
	};

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
	};

	struct LocalBlockUnpackedP
	{
		hkVector4f m_localPosition[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedP*) { return 0; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedP*) { return 0; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedP*) { return 0; }
	};

	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPN* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPN*) { return 0; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPN*) { return 0; }
	};

	struct LocalBlockUnpackedPNT
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNT* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNT* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNT*) { return 0; }
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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

namespace hclNSObjectSpaceDeformer
{
	template <typename BlendBlock>
	struct BlendTraits;

	template <>
	struct BlendTraits<hclObjectSpaceDeformer::TwoBlendEntryBlock>
	{
		static __forceinline const hkMatrix4f& getMatrix(
			const hkUint16*& boneIndices,
			const hkUint8*& boneWeights,
			const hkMatrix4f* compositeMatrices,
			hkMatrix4f& blendMatrix,
			hkVector4fParameter oneOver255)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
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
			hkMatrix4f& blendMatrix,
			hkVector4fParameter oneOver255)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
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
			hkMatrix4f& blendMatrix,
			hkVector4fParameter oneOver255)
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
			weights.mul(oneOver255);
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
	const hkUint16* boneIndices = hclNSObjectSpaceDeformer::BlendTraits<BlendBlock>::initBones(currentBlendBlock);
	const hkUint8* boneWeights = hclNSObjectSpaceDeformer::BlendTraits<BlendBlock>::initWeights(currentBlendBlock);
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
		hkMatrix4f tempMatrix;
		const hkMatrix4f& blendMatrix = hclNSObjectSpaceDeformer::BlendTraits<BlendBlock>::getMatrix(boneIndices, boneWeights, compositeMatrices, tempMatrix, oneOver255);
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

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::FourBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP_7
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea28f0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP_8 {
// src: PC_PDB_2019 0x141ea28f0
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
	};

}

class hclObjectSpaceDeformer
{
public:
	struct ThreeBlendEntryBlock
	{
		enum { NUM_BONES = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
	hkIntVector zero;
	zero.setZero();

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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::ThreeBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP_8
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea2ca0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP_9 {
// src: PC_PDB_2019 0x141ea2ca0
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
	};

}

class hclObjectSpaceDeformer
{
public:
	struct TwoBlendEntryBlock
	{
		enum { NUM_BONES = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			hkVector4f oneOver255;
			oneOver255.setAll(1.0f / 255.0f);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			hkVector4f oneOver255;
			oneOver255.setAll(1.0f / 255.0f);
			weights.mul(oneOver255);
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			hkVector4f oneOver255;
			oneOver255.setAll(1.0f / 255.0f);
			weights.mul(oneOver255);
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::TwoBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::TwoBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinP_9
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea2fe0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu {
// src: PC_PDB_2019 0x141ea2fe0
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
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

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::FourBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea3390  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_2 {
// src: PC_PDB_2019 0x141ea3390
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
	};
}

class hclObjectSpaceDeformer
{
public:
	struct ThreeBlendEntryBlock
	{
		enum { NUM_BONES = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hkIntVector zero;
	zero.setZero();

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

		hkMatrix4f blendMatrix;
		if (BlendBlock::NUM_BONES == 2)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			hkIntVector i16;
			i16.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, i16);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			hkIntVector i16;
			i16.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, i16);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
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

		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];
		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::ThreeBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea36e0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent_TwoBlendEntryBlock {
// src: PC_PDB_2019 0x141ea36e0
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
	};
}

class hclObjectSpaceDeformer
{
public:
	struct TwoBlendEntryBlock
	{
		enum { NUM_BONES = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::TwoBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::TwoBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent_TwoBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea39d0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_SIMDComponent_FourBlendEntryBlock {
// src: PC_PDB_2019 0x141ea39d0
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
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

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclObjectSpaceDeformer::FourBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_SIMDComponent_FourBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea3d50  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_3 {
// src: PC_PDB_2019 0x141ea3d50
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
	};
}

class hclObjectSpaceDeformer
{
public:
	struct ThreeBlendEntryBlock
	{
		enum { NUM_BONES = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hkIntVector zero;
	zero.setZero();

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

		hkMatrix4f blendMatrix;
		if (BlendBlock::NUM_BONES == 2)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			hkIntVector i16;
			i16.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, i16);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			hkIntVector i16;
			i16.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, i16);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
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

		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];
		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::ThreeBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea4070  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_SIMDComponent_TwoBlendEntryBlock {
// src: PC_PDB_2019 0x141ea4070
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
	};
}

class hclObjectSpaceDeformer
{
public:
	struct TwoBlendEntryBlock
	{
		enum { NUM_BONES = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclObjectSpaceDeformer::TwoBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::TwoBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_SIMDComponent_TwoBlendEntryBlock
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea4320  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_4 {
// src: PC_PDB_2019 0x141ea4320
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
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

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::FourBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea46a0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_5 {
// src: PC_PDB_2019 0x141ea46a0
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
	};
}

class hclObjectSpaceDeformer
{
public:
	struct ThreeBlendEntryBlock
	{
		enum { NUM_BONES = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hkIntVector zero;
	zero.setZero();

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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::ThreeBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_5
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea49c0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_6 {
// src: PC_PDB_2019 0x141ea49c0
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
	};
}

class hclObjectSpaceDeformer
{
public:
	struct TwoBlendEntryBlock
	{
		enum { NUM_BONES = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::TwoBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::TwoBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_6
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea4c80  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_7 {
// src: PC_PDB_2019 0x141ea4c80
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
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

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::FourBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_7
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea5010  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_8 {
// src: PC_PDB_2019 0x141ea5010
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
	};
}

class hclObjectSpaceDeformer
{
public:
	struct ThreeBlendEntryBlock
	{
		enum { NUM_BONES = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hkIntVector zero;
	zero.setZero();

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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::ThreeBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_8
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea5340  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_9 {
// src: PC_PDB_2019 0x141ea5340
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
	};
}

class hclObjectSpaceDeformer
{
public:
	struct TwoBlendEntryBlock
	{
		enum { NUM_BONES = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::TwoBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::TwoBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_9
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea5610  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_10 {
// src: PC_PDB_2019 0x141ea5610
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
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

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::FourBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea59b0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_11 {
// src: PC_PDB_2019 0x141ea59b0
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
	};
}

class hclObjectSpaceDeformer
{
public:
	struct ThreeBlendEntryBlock
	{
		enum { NUM_BONES = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hkIntVector zero;
	zero.setZero();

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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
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
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::ThreeBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_11
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea5cf0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:366
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_12 {
// src: PC_PDB_2019 0x141ea5cf0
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
	};
}

class hclObjectSpaceDeformer
{
public:
	struct TwoBlendEntryBlock
	{
		enum { NUM_BONES = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::TwoBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::TwoBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformBlock_hclObjectSpaceSkinPNTBOperatorCpu_12
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea5fd0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformercpu.cxx:18
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_FloatComponent {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
// src: PC_PDB_2019 0x141ea5fd0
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
				const hkSimdFloat32 xb = m_component.getComponent<0>();
				const hkSimdFloat32 yb = m_component.getComponent<1>();
				const hkSimdFloat32 zb = m_component.getComponent<2>();
				hkVector4f t0;
				t0.setMul(xb, m.getColumn<0>());
				t0.addMul(yb, m.getColumn<1>());
				m_component.setAddMul(t0, m.getColumn<2>(), zb);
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


	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { m_currentPacked++; }
		__forceinline void unpack(BaseComponent::BlendData& data) { m_currentPacked->unpack(data.m_component); }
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

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hkMatrix4f*,
	const hclBuffer&) const;
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_FloatComponent
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea6ea0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformercpu.cxx:18
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
// src: PC_PDB_2019 0x141ea6ea0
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
				const hkSimdFloat32 xb = m_component.getComponent<0>();
				const hkSimdFloat32 yb = m_component.getComponent<1>();
				const hkSimdFloat32 zb = m_component.getComponent<2>();
				hkVector4f t0;
				t0.setAddMul(m.getColumn<3>(), m.getColumn<0>(), xb);
				t0.addMul(yb, m.getColumn<1>());
				t0.addMul(zb, m.getColumn<2>());
				m_component = t0;
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				const hkSimdFloat32 xb = m_component.getComponent<0>();
				const hkSimdFloat32 yb = m_component.getComponent<1>();
				const hkSimdFloat32 zb = m_component.getComponent<2>();
				hkVector4f t0;
				t0.setMul(xb, m.getColumn<0>());
				t0.addMul(yb, m.getColumn<1>());
				t0.addMul(zb, m.getColumn<2>());
				m_component = t0;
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


	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { m_currentPacked++; }
		__forceinline void unpack(BaseComponent::BlendData& data) { m_currentPacked->unpack(data.m_component); }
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

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hkMatrix4f*,
	const hclBuffer&) const;
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea7cc0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformercpu.cxx:18
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT_2 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
// src: PC_PDB_2019 0x141ea7cc0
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
				hkVector4f result;
				m.transformDirection(m_component, result);
				m_component = result;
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


	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { m_currentPacked++; }
		__forceinline void unpack(BaseComponent::BlendData& data)
		{
			hkVector4f v;
			m_currentPacked->unpack(v);
			data.m_component = v;
		}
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

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hkMatrix4f*,
	const hclBuffer&) const;
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea8b40  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformercpu.cxx:18
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT_3 {
// src: PC_PDB_2019 0x141ea8b40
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


	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { m_currentPacked++; }
		__forceinline void unpack(BaseComponent::BlendData& data) { m_currentPacked->unpack(data.m_component); }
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

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hkMatrix4f*,
	const hclBuffer&) const;
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSpaceSkinPNT_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141eab620  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformercpu.cxx:18
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
// src: PC_PDB_2019 0x141eab620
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
				const hkSimdFloat32 xb = m_component.getComponent<0>();
				const hkSimdFloat32 yb = m_component.getComponent<1>();
				const hkSimdFloat32 zb = m_component.getComponent<2>();
				hkVector4f t0;
				t0.setAddMul(m.getColumn<3>(), m.getColumn<0>(), xb);
				t0.addMul(yb, m.getColumn<1>());
				t0.addMul(zb, m.getColumn<2>());
				m_component = t0;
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
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const hkUlong offset = static_cast<hkUlong>(vertexIndex) * buffer.m_stride;
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(buffer.m_bufferStart) + offset);
			*ptr = data.m_component;
		}

		__forceinline void nextBatch() {}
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
			hkVector4f v = data.m_component;
			v.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

		__forceinline void nextBatch() {}
	};


	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { m_currentUnpacked++; }
		__forceinline void unpack(BaseComponent::BlendData& data) { data.m_component = *m_currentUnpacked; }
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

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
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
	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	hkVector4f scale;
	scale.setAll(1.0f / 255.0f);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hkMatrix4f*,
	const hclBuffer&) const;
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141eac2c0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformercpu.cxx:18
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_2 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
// src: PC_PDB_2019 0x141eac2c0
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
				const hkSimdFloat32 xb = m_component.getComponent<0>();
				const hkSimdFloat32 yb = m_component.getComponent<1>();
				const hkSimdFloat32 zb = m_component.getComponent<2>();
				hkVector4f t0;
				t0.setAddMul(m.getColumn<3>(), m.getColumn<0>(), xb);
				t0.addMul(yb, m.getColumn<1>());
				t0.addMul(zb, m.getColumn<2>());
				m_component = t0;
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
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const hkUlong offset = static_cast<hkUlong>(vertexIndex) * buffer.m_stride;
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(buffer.m_bufferStart) + offset);
			*ptr = data.m_component;
		}

		__forceinline void nextBatch() {}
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
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const int offset = vertexIndex * buffer.m_stride;
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(buffer.m_bufferStart), offset);
			hkVector4f v = data.m_component;
			v.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

		__forceinline void nextBatch() {}
	};


	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& data) { data.m_component = *m_currentUnpacked; }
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

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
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
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	hkVector4f scale;
	scale.setAll(1.0f / 255.0f);
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hkMatrix4f*,
	const hclBuffer&) const;
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141eacfe0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformercpu.cxx:18
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_3 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
// src: PC_PDB_2019 0x141eacfe0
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
				const hkSimdFloat32 xb = m_component.getComponent<0>();
				const hkSimdFloat32 yb = m_component.getComponent<1>();
				const hkSimdFloat32 zb = m_component.getComponent<2>();
				hkVector4f t0;
				t0.setAddMul(m.getColumn<3>(), m.getColumn<0>(), xb);
				t0.addMul(yb, m.getColumn<1>());
				t0.addMul(zb, m.getColumn<2>());
				m_component = t0;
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
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const hkUlong offset = static_cast<hkUlong>(vertexIndex) * buffer.m_stride;
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(buffer.m_bufferStart) + offset);
			*ptr = data.m_component;
		}

		__forceinline void nextBatch() {}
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
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const int offset = vertexIndex * buffer.m_stride;
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(buffer.m_bufferStart), offset);
			hkVector4f v = data.m_component;
			v.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

		__forceinline void nextBatch() {}
	};


	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& data) { data.m_component = *m_currentUnpacked; }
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

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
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
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	hkVector4f scale;
	scale.setAll(1.0f / 255.0f);
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hkMatrix4f*,
	const hclBuffer&) const;
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141eadd00  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformercpu.cxx:18
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_4 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
// src: PC_PDB_2019 0x141eadd00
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
				const hkSimdFloat32 xb = m_component.getComponent<0>();
				const hkSimdFloat32 yb = m_component.getComponent<1>();
				const hkSimdFloat32 zb = m_component.getComponent<2>();
				hkVector4f t0;
				t0.setAddMul(m.getColumn<3>(), m.getColumn<0>(), xb);
				t0.addMul(yb, m.getColumn<1>());
				t0.addMul(zb, m.getColumn<2>());
				m_component = t0;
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
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const hkUlong offset = static_cast<hkUlong>(vertexIndex) * buffer.m_stride;
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(reinterpret_cast<char*>(buffer.m_bufferStart) + offset);
			*ptr = data.m_component;
		}

		__forceinline void nextBatch() {}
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
			const hclVectorBuffer& buffer = m_vectorBuffer;
			const int offset = vertexIndex * buffer.m_stride;
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(buffer.m_bufferStart), offset);
			data.m_component.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

		__forceinline void nextBatch() {}
	};


	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& data) { data.m_component = *m_currentUnpacked; }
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

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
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
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	hkVector4f scale;
	scale.setAll(1.0f / 255.0f);
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hkMatrix4f*,
	const hclBuffer&) const;
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformCpu_hclObjectSpaceSkinPNTBOperatorCpu_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141eaea60  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:494
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_FloatComponent {
struct hclVectorBuffer {
    void* m_bufferStart;
    uint32_t m_numElements;
    uint8_t m_stride;
    uint32_t m_flags;
};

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

    template <class BLOCK, class DATA, class POS, class NRM, class TAN, class BIT>
    static void _objectSpaceDeformOneBlendBlock(
        const BLOCK* currentBlendValues,
        const OneBlendEntryBlock* current1BlendBlock,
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
// src: PC_PDB_2019 0x141eaea60
template <>
void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock<
    hclObjectSpaceDeformer::LocalBlockPNTB,
    hclNSObjectSpaceDeformer::PackedBlockData,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::FloatComponent,
    hclNSObjectSpaceDeformer::FloatComponent>(
    const LocalBlockPNTB* currentBlendValues,
    const OneBlendEntryBlock* current1BlendBlock,
    const hkMatrix4f* compositeMatrices,
    const hclNSObjectSpaceDeformer::FloatComponent& positionAccess,
    const hclNSObjectSpaceDeformer::FloatComponent& normalAccess,
    const hclNSObjectSpaceDeformer::FloatComponent& tangentAccess,
    const hclNSObjectSpaceDeformer::FloatComponent& biTangentAccess)
{
    Prefetch128(current1BlendBlock);
    hclNSObjectSpaceDeformer::PackedBlockData posData(currentBlendValues->m_localPosition);
    hclNSObjectSpaceDeformer::PackedBlockData normalData(currentBlendValues->m_localNormal);
    hclNSObjectSpaceDeformer::PackedBlockData tangentData(currentBlendValues->m_localTangent);
    hclNSObjectSpaceDeformer::PackedBlockData biTangentData(currentBlendValues->m_localBiTangent);
    const uint16_t* bones = current1BlendBlock->m_boneIndices;
    for (int v = 0; v < 16; v++) {
        uint16_t vertexIndex = current1BlendBlock->m_vertexIndices[v];
        const hkMatrix4f& m = compositeMatrices[*bones];
        hkVector4f pIn; posData.unpack(pIn);
        hkVector4f nIn; normalData.unpack(nIn);
        hkVector4f tIn; tangentData.unpack(tIn);
        hkVector4f bIn; biTangentData.unpack(bIn);
        hkVector4f pOut; m.transformPosition(pIn, pOut);
        hkVector4f nOut; m.transformDirection(nIn, nOut);
        hkVector4f tOut; m.transformDirection(tIn, tOut);
        hkVector4f bOut; m.transformDirection(bIn, bOut);
        posData.next();
        normalData.next();
        tangentData.next();
        biTangentData.next();
        bones++;
        positionAccess.store(vertexIndex, pOut);
        normalAccess.store(vertexIndex, nOut);
        tangentAccess.store(vertexIndex, tOut);
        biTangentAccess.store(vertexIndex, bOut);
    }
}
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_FloatComponent

// @f4 0x141eaecc0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:494
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSp {
// src: PC_PDB_2019 0x141eaecc0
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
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

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSp
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141eaeef0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:494
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSp_2 {
// src: PC_PDB_2019 0x141eaeef0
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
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

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSp_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141eaf140  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:494
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSp_3 {
// src: PC_PDB_2019 0x141eaf140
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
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

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSp_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141eaf3a0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:494
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSp_4 {
// src: PC_PDB_2019 0x141eaf3a0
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

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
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

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockPNTB_PackedBlockData_SIMDComponent_hclObjectSp_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141eaf610  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:494
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent {
// src: PC_PDB_2019 0x141eaf610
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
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

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_LocalBlockUnpackedPNTB_UnpackedBlockData_FloatComponent
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141eaf810  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:494
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_hclObjectSpaceSkinPNTBOperatorCpu {
// src: PC_PDB_2019 0x141eaf810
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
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

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_hclObjectSpaceSkinPNTBOperatorCpu
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141eaf9e0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:494
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_hclObjectSpaceSkinPNTBOperatorCpu_2 {
// src: PC_PDB_2019 0x141eaf9e0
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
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

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_hclObjectSpaceSkinPNTBOperatorCpu_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141eafbc0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:494
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_hclObjectSpaceSkinPNTBOperatorCpu_3 {
// src: PC_PDB_2019 0x141eafbc0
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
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

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_hclObjectSpaceSkinPNTBOperatorCpu_3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141eafdb0  Havok/cloth/cloth/operator/deformer/objectspacedeformer/hclObjectSpaceDeformer.cxx:494
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_hclObjectSpaceSkinPNTBOperatorCpu_4 {
// src: PC_PDB_2019 0x141eafdb0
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

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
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

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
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
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace ns_hclObjectSpaceDeformer_objectSpaceDeformOneBlendBlock_hclObjectSpaceSkinPNTBOperatorCpu_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
