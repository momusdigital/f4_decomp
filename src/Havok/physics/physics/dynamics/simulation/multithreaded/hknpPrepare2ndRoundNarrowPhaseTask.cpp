// Functions of Havok/physics/physics/dynamics/simulation/multithreaded/hknpPrepare2ndRoundNarrowPhaseTask in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkObj.h"

// @f4 0x1418fc910  Havok/physics/physics/dynamics/simulation/multithreaded/hknpPrepare2ndRoundNarrowPhaseTask.cpp:30
namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_ctor {
struct hknpPrepare2ndRoundNarrowPhaseTask;

class hknpNarrowPhaseTask;
struct hknpPrepare2ndRoundNarrowPhaseTask
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    void* m_simulationContext; // +0x10
    void* m_newBodyPairsStream; // +0x18
    void* m_constraintStates; // +0x20
    hknpNarrowPhaseTask* m_2ndRoundNarrowPhaseTask; // +0x28
    uint8_t pad30[0xc];
    int m_commandRange_m_numElements; // +0x3c
    void* m_commandRange_m_next; // +0x40
    uint8_t pad48[0x8];
    void* m_reactivatedConstraintGroups; // +0x50
    unsigned char m_runningInParallelWithFirstRound; // +0x58
};

extern unsigned char hknpPrepare2ndRoundNarrowPhaseTask_vftable[];

hknpPrepare2ndRoundNarrowPhaseTask* hknpPrepare2ndRoundNarrowPhaseTask_ctor(hknpPrepare2ndRoundNarrowPhaseTask* apArg1, void* simulationContext, void* newPairsStream, void* constraintStates, void* reactivatedConstraintGroups)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m_simulationContext = simulationContext;
    apArg1->m0 = hknpPrepare2ndRoundNarrowPhaseTask_vftable;
    apArg1->m_newBodyPairsStream = newPairsStream;
    apArg1->m_2ndRoundNarrowPhaseTask = 0;
    (&apArg1->m_constraintStates)[0] = constraintStates;
    apArg1->m_commandRange_m_numElements = 0;
    apArg1->m_commandRange_m_next = 0;
    apArg1->m_runningInParallelWithFirstRound = 1;
    apArg1->m_reactivatedConstraintGroups = reactivatedConstraintGroups;
    return apArg1;
}
}   // namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_ctor

// @f4 0x1418fc960  Havok/physics/physics/dynamics/simulation/multithreaded/hknpPrepare2ndRoundNarrowPhaseTask.cpp:36
namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_setOutputTasks {
// src: PC_PDB_2019 0x1418fc960
class hknpNarrowPhaseTask;
class hknpPrepare2ndRoundNarrowPhaseTask {
public:
    void setOutputTasks(class hknpNarrowPhaseTask *, class hknpNarrowPhaseTask *);
};

void hknpPrepare2ndRoundNarrowPhaseTask::setOutputTasks(class hknpNarrowPhaseTask * secondRoundNarrowPhaseTask, class hknpNarrowPhaseTask *)
{
    *reinterpret_cast<class hknpNarrowPhaseTask **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x28) = secondRoundNarrowPhaseTask;
}
}   // namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_setOutputTasks

// @f4 0x1418fd100  Havok/physics/physics/dynamics/simulation/multithreaded/hknpPrepare2ndRoundNarrowPhaseTask.cpp:42
void hkStringBuf_operator_assign_char(void*, const char*);

void hknpPrepare2ndRoundNarrowPhaseTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_operator_assign_char(apArg2, "Prepare Narrow Phase 2");
}

// @f4 0x1418fd110  Havok/common/base/container/array/hkArrayUtil.inl:15
namespace ns_hkArrayUtil_construct_hknpNarrowPhaseTask_NewPairSubTask {
struct Inner
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
};

struct NewPairSubTask
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    Inner inner;
};

void hkArrayUtil_construct_hknpNarrowPhaseTask_NewPairSubTask(NewPairSubTask* t, int n)
{
    int64_t remaining = n;
    if (n <= 0)
        return;

    NewPairSubTask* entry = t;
    do {
        if (entry) {
            entry->unk0c = 0;
            entry->inner.unk00 = 0;
            *(uint64_t*)&entry->inner.unk04 = 0;
            entry->inner.unk14 = 0;
            entry->inner.unk30 = 0;
            entry->inner.unk34 = 0;
            entry->inner.unk38 = 0;
            entry->inner.unk50 = 0;
            *(uint64_t*)&entry->inner.unk54 = 0;
        }
        ++entry;
    } while (--remaining != 0);
}
}   // namespace ns_hkArrayUtil_construct_hknpNarrowPhaseTask_NewPairSubTask

// @f4 0x1418fd150
namespace ns_hknpNarrowPhaseTask_NewPairSubTask_ctor {
// src: PC_PDB_2019 0x1418fd150 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hknpCollisionCacheRange
{
    hknpCollisionCacheRange() : unk0C(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
};

struct hknpCsContactJacRange
{
    hknpCsContactJacRange() : unk0C(0), unk10(0), unk20(0), unk3C(0), unk40(0), unk44(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint64_t unk10;   // 10
    uint8_t pad18[0x8];
    uint8_t unk20;   // 20
    uint8_t pad21[0x1b];
    uint32_t unk3C;   // 3C
    uint32_t unk40;   // 40
    uint32_t unk44;   // 44
    uint8_t pad48[0x8];
};

struct hkBlockStreamBase_LinkedRange
{
    hkBlockStreamBase_LinkedRange() : unk0C(0), unk10(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint64_t unk10;   // 10
    uint8_t pad18[0x8];
};

namespace hknpNarrowPhaseTask {
class NewPairSubTask
{
public:
    NewPairSubTask();

    hknpCollisionCacheRange m_cacheRange;   // 00 hknpCollisionCacheRange
    hknpCsContactJacRange m_jacobianRange;   // 10 hknpCsContactJacRange
    hkBlockStreamBase_LinkedRange m_commandRange;   // 60 hkBlockStreamBase::LinkedRange
};
}


hknpNarrowPhaseTask::NewPairSubTask::NewPairSubTask()
    : m_cacheRange(), m_jacobianRange(), m_commandRange()
{
}
}   // namespace ns_hknpNarrowPhaseTask_NewPairSubTask_ctor

// @f4 0x1418fd180
namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_dtor {
struct hknpPrepare2ndRoundNarrowPhaseTask;

struct hknpPrepare2ndRoundNarrowPhaseTask
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpPrepare2ndRoundNarrowPhaseTask_dtor(hknpPrepare2ndRoundNarrowPhaseTask* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_dtor

// @f4 0x1418fd190  Havok/physics/physics/dynamics/simulation/multithreaded/hknpPrepare2ndRoundNarrowPhaseTask.h:26
namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_operator_delete {
// src: PC_PDB_2019 0x1418fd190

// The thread's memory allocator: the free entry is the third virtual function of the interface.
class hkMemoryAllocator
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Free(void* pData, int numBytes);
};

// The thread-local memory state; the thread's allocator sits at offset 0x58.
struct HkThreadMemory
{
    uint8_t m_reserved[0x58];
    hkMemoryAllocator* m_allocator;
};

// The size of a heap block is kept in a 16-bit field at offset 0xa.
struct HkAllocatedBlock
{
    uint8_t m_prefix[0xa];
    uint16_t m_size;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hknpPrepare2ndRoundNarrowPhaseTask
{
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x1418fd190
void hknpPrepare2ndRoundNarrowPhaseTask::operator delete(void* p, size_t nbytes)
{
    size_t size = nbytes;
    uint16_t storedSize = static_cast<HkAllocatedBlock*>(p)->m_size;
    if (storedSize != 0xffff)
        size = storedSize;

    HkThreadMemory* pThreadMemory = static_cast<HkThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    pThreadMemory->m_allocator->Free(p, static_cast<int>(size));
}
}   // namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_operator_delete

// @f4 0x1418fd1e0
namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpPrepare2ndRoundNarrowPhaseTask_scalar_deleting_dtor

// @f4 0x1418fd240  Havok/common/base/container/array/hkarray.inl:76
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hknpNarrowPhaseTask_NewPairSubTask_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 0x80);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x1418fd290  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpCollisionCacheRange_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418fd290
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hknpCollisionCacheRange_reserve

// @f4 0x1418fd380  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_NewPairSubTask {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[128];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1418fd380
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_reserve_NewPairSubTask

// @f4 0x1418fd3e0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hknpCollisionCacheRange_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1418fd3e0
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hknpCollisionCacheRange_hkContainerHeapAllocator_reserve
