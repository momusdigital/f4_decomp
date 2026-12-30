// Functions of Havok/physics/physics/dynamics/simulation/multithreaded/hknpSolverTask in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/StackAlloc.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hkTask.h"
#include "types/hknpSolverSchedulerTaskData.h"
#include "types/hknpSpaceSplitterData.h"
#include "types/hkbEventPayload.h"

// @f4 0x1418fe7b0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpSolverTask.cpp:291
void hknpSolverTask_process()
{
}

// @f4 0x1418fe7c0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpSolverTask.cpp:308
struct Obj
{
    int hknpSolverTask_getSpuElf();
};

int Obj::hknpSolverTask_getSpuElf()
{
    return 0x65;
}

// @f4 0x1418fe7d0  Havok/common/base/container/array/hkArrayUtil.inl:15
void hkArrayUtil_construct_hknpIdxRange()
{
}

// @f4 0x1418fe7e0  Havok/common/base/container/array/hkArrayUtil.inl:66
void hkArrayUtil_destruct_hknpIdxRange()
{
}

// @f4 0x1418fe7f0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hknpSolverSchedulerTask {


class hknpSolverStepInfo;


struct __declspec(align(16)) hknpSolverSchedulerTask : hkTask
{
    virtual ~hknpSolverSchedulerTask();

    hknpSolverStepInfo* m_solverStepInfo;
    hknpSolverSchedulerTaskData m_data;
    unsigned char m_subStep;
    unsigned char m_microStep;
};
namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* elements, int count, hkTrait::TraitBool<0>);

    template <class Type>
    static void constructWithCopy(Type* elements, int count, const Type& value, hkTrait::TraitBool<0>);
};


// src: PC_PDB_2019 0x1418fe7f0
template <>
void hkArrayUtil::destruct<hknpSolverSchedulerTask>(
    hknpSolverSchedulerTask* elements, int count, hkTrait::TraitBool<0>)
{
    for (int index = count - 1; index >= 0; --index)
        elements[index].~hknpSolverSchedulerTask();
}
}   // namespace ns_hkArrayUtil_destruct_hknpSolverSchedulerTask

// @f4 0x1418fe850  Havok/common/base/memory/router/hkMemoryRouter.h:320
namespace ns_hkAllocateChunk_unsigned_int {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual int* blockAlloc(int size);
};

struct ThreadLocalStorage
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* Pool_staminaPair_pPrev;
};

int* hkAllocateChunk_unsigned_int(int numberOfObjects, int cl)
{
    ThreadLocalStorage* storage = (ThreadLocalStorage*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return storage->Pool_staminaPair_pPrev->blockAlloc(numberOfObjects * 4);
}
}   // namespace ns_hkAllocateChunk_unsigned_int

// @f4 0x1418fe880  Havok/common/base/memory/router/hkMemoryRouter.h:320
namespace ns_hkAllocateChunk_hknpSpaceSplitterData {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

template <typename T>
T* hkAllocateChunk(int numberOfObjects, int cl) {
    (void)cl;
    return static_cast<T*>(hkMemoryRouter::getInstance().heap().blockAlloc(numberOfObjects * static_cast<int>(sizeof(T))));
}

// src: PC_PDB_2019 0x1418fe880
template hknpSpaceSplitterData* hkAllocateChunk<hknpSpaceSplitterData>(int numberOfObjects, int cl);
}   // namespace ns_hkAllocateChunk_hknpSpaceSplitterData

// @f4 0x1418fe8b0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_ushort {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1418fe8b0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_ushort(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 2 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_ushort

// @f4 0x1418fe900  Havok/common/base/memory/router/hkMemoryRouter.h:327
namespace ns_hkDeallocateChunk_unsigned_int {
extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree(int* address, uint32_t size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* allocator;
};

void hkDeallocateChunk_unsigned_int(int* ptr, int numberOfObjects, int cl)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* allocator = data->allocator;
    allocator->blockFree(ptr, numberOfObjects * 4);
}
}   // namespace ns_hkDeallocateChunk_unsigned_int

// @f4 0x1418fe940  Havok/common/base/memory/router/hkMemoryRouter.h:327
namespace ns_hkDeallocateChunk_hknpSpaceSplitterData {
extern DWORD hkMemoryRouter_s_memoryRouter;

struct ThreadState
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* table;
};

struct Vtable
{
    void* unk00;
    void* unk08;
    void (*handler)(void* table, void* arg, uint32_t size);
};

void hkDeallocateChunk_hknpSpaceSplitterData(void* ptr, uint32_t numberOfObjects)
{
    ThreadState* state = (ThreadState*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    uint32_t size = numberOfObjects << 9;
    Vtable* vtable = *(Vtable**)state->table;
    vtable->handler(state->table, ptr, size);
}
}   // namespace ns_hkDeallocateChunk_hknpSpaceSplitterData

// @f4 0x1418fe980  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_ushort {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1418fe980)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocator {
    uint64_t f0[2];
    int m_slabSize;
    int f14;
    char* m_cur;
    char* m_end;
    void* m_firstNonLifoEnd;
};

extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* ptr, int size);

void hkDeallocateStack_ushort(void* ptr, int n) {
    int sz = (n * 2 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_ushort

// @f4 0x1418fea80  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_ctor_ushort {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkLocalArray {
    uint16_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint16_t* m_localMemory;
    int32_t m_initialCapacity;

    hkLocalArray(int32_t capacity);
};

// Constructs a Havok LIFO-backed local array with the requested initial capacity.
// src: PC_PDB_2019 0x1418fea80
hkLocalArray::hkLocalArray(int32_t capacity)
    : m_data(nullptr)
    , m_size(0)
    , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
    , m_initialCapacity(capacity)
{
    uint16_t* mem = nullptr;
    if (capacity != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint16_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint16_t*>(cur);
        } else {
            mem = static_cast<uint16_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkLocalArray_ctor_ushort

// @f4 0x1418feb40  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpIdxRange_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418feb40)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpIdxRange_hkContainerHeapAllocator_dtor

// @f4 0x1418feba0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpSolverSchedulerTask_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1418feba0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hknpSolver
{
	struct SolverTask
	{
		virtual ~SolverTask();

		char m_pad[40];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x1418feba0
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hknpSolver::SolverTask, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_hknpSolverSchedulerTask_hkContainerHeapAllocator_dtor

// @f4 0x1418fec60  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_dtor_ushort {
template <typename T> class hkLocalArray;

class hkLifoAllocator
{
protected:
    void slowBlockFree(void* block, int numBytes);
    template <typename T> friend class hkLocalArray;
public:
    char pad[0x10];
    int slabSize;               // 0x10
    int pad14;
    char* current;              // 0x18
    char* end;                  // 0x20
    char* firstNonLifoEnd;      // 0x28
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

namespace hkTaskGraph { struct TaskIdDiscriminant; }


template <typename T>
class hkLocalArray
{
public:
    ~hkLocalArray();

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
    T* m_localMemory;           // 0x10
    int m_initialCapacity;      // 0x18
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

// src: PC_PDB_2019 0x1418fec60
template <>
hkLocalArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> >::~hkLocalArray()
{
    hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>* local = m_localMemory;
    if (local == m_data)
        m_size = 0;
    int bytes = (m_initialCapacity * (int)sizeof(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>) + 127) & 0xffffff80;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (bytes + 15) & 0xfffffff0;
    if (bytes > allocator->slabSize || (char*)local + aligned != allocator->current || allocator->firstNonLifoEnd == (char*)local)
        allocator->slowBlockFree(local, aligned);
    else
        allocator->current = (char*)local;
    int flags = m_capacityAndFlags;
    m_size = 0;
    if (flags >= 0)
    {
        hkMemoryAllocator& container = hkContainerHeapAllocator_s_alloc;
        container.bufFree(m_data, (flags & 0x3fffffff) * (int)sizeof(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkLocalArray_dtor_ushort

// @f4 0x1418fed20
namespace ns_hknpGrid_hknpIdxRange_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hknpIdxRange { int m_start; int m_numElements; };
template <class T>
class hknpGrid {
public:
    ~hknpGrid();
    hkArray<T, hkContainerHeapAllocator> m_entries;   // 00
};

// src: PC_PDB_2019 0x1418fed20
template <>
hknpGrid<hknpIdxRange>::~hknpGrid() {
}
}   // namespace ns_hknpGrid_hknpIdxRange_dtor

// @f4 0x1418fed80  Havok/physics/physics/dynamics/solver/hknpSolverStepInfo.h:43
namespace ns_hknpSolverStepInfo_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpSolverStepInfo_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xd0));
  return;
}
}   // namespace ns_hknpSolverStepInfo_operator_new

// @f4 0x1418fedb0  Havok/physics/physics/dynamics/solver/hknpSolverStepInfo.h:43
namespace ns_hknpSolverStepInfo_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpSolverStepInfo_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0xd0));
  }
  return;
}
}   // namespace ns_hknpSolverStepInfo_operator_delete

// @f4 0x1418fedf0  Havok/physics/physics/dynamics/simulation/multithreaded/hknpSolverTask.h:44
namespace ns_hknpSolverTask_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpSolverTask_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hknpSolverTask_operator_delete

// @f4 0x1418feeb0
namespace ns_hknpSolverTask_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpSolverTask_dtor(void* self);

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
    hknpSolverTask_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpSolverTask_scalar_deleting_dtor

// @f4 0x1418fef10  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpIdxRange_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hknpIdxRange_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hknpIdxRange_clearAndDeallocate

// @f4 0x1418fef70  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpSolverSchedulerTask_clearAndDeallocate {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;





namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1418fef70
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};







class hknpSolverSchedulerTask : public hkTask
{
public:
    virtual ~hknpSolverSchedulerTask();

    uint64_t m_solverStepInfo;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

template void hkArrayBase<hknpSolverSchedulerTask>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hknpSolverSchedulerTask_clearAndDeallocate

// @f4 0x1418ff020  Havok/common/base/container/array/hkarray.inl:76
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

LocalHashSlot* hkArrayBase_hknpIdxRange_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x1418ff070  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hknpSolverSchedulerTask_reserve {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hknpSolverSchedulerTask { public: uint64_t m_data[6]; };

// src: PC_PDB_2019 0x1418ff070
template <>
hkResult hkArrayBase<hknpSolverSchedulerTask>::_reserve(hkMemoryAllocator& alloc, int n) {
    const int cap = getCapacity();
    if (cap < n) {
        int cc = (n < 2 * cap) ? 2 * cap : n;
        return hkArrayUtil::_reserve(alloc, this, cc, sizeof(hknpSolverSchedulerTask));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hknpSolverSchedulerTask_reserve

// @f4 0x1418ff0c0  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_setSize_hknpSolverTask {

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x1418ff0c0
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
};

typedef hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> TaskId;

template void hkArrayBase<TaskId>::_setSize(hkMemoryAllocator& alloc, int n, TaskId const& fill);
}   // namespace ns_hkArrayBase_setSize_hknpSolverTask

// @f4 0x1418ff150  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpIdxRange_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418ff150
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hknpIdxRange_setSize

// @f4 0x1418ff1e0  Havok/common/base/container/array/hkarray.inl:90
struct Element {
    virtual void unk00(int flags);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct ElementArray {
    Element* data;
    uint32_t size;
    uint32_t capacity;
};

void hkArrayBase_hknpSolverSchedulerTask_clear(ElementArray* array)
{
    Element* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        items[index].unk00(0);
    }
    array->size = 0;
}

// @f4 0x1418ff250  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpIdxRange_hkContainerHeapAllocator_clearAndDeallocate {
struct hknpIdxRange {
    uint32_t m_start;
    uint32_t m_numElements;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator {
    struct Allocator : hkMemoryAllocator {
        virtual void* blockAlloc(int numBytes);
    };

    static hkMemoryAllocator& get(const void*);
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*) {
    return hkContainerHeapAllocator_s_alloc;
}


template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1418ff250
template <>
void hkArray<hknpIdxRange, hkContainerHeapAllocator>::clearAndDeallocate() {
    static const int CAPACITY_MASK = 0x3FFFFFFF;
    static const int DONT_DEALLOCATE_FLAG = static_cast<int>(0x80000000);

    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        hkContainerHeapAllocator::get(this).bufFree(
            m_data,
            (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hknpIdxRange)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_hknpIdxRange_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418ff2b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpSolverSchedulerTask {
// src: PC_PDB_2019 0x1418ff2b0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hknpSolver
{
	struct SolverTaskB
	{
		virtual ~SolverTaskB();

		char m_pad[40];
	};
}

template <typename T, typename A>
class hkArrayOutB
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOutB();
};

// src: PC_PDB_2019 0x1418ff2b0
template <typename T, typename A>
hkArrayOutB<T, A>::~hkArrayOutB()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOutB<hknpSolver::SolverTaskB, hkContainerHeapAllocator>::~hkArrayOutB();
}   // namespace ns_hkArray_clearAndDeallocate_hknpSolverSchedulerTask

// @f4 0x1418ff3d0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hknpSolverSchedulerTask_hkContainerHeapAllocator_reserve {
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
    uint8_t unk00[48];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1418ff3d0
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
}   // namespace ns_hkArray_hknpSolverSchedulerTask_hkContainerHeapAllocator_reserve

// @f4 0x1418ff460  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_setSize_hknpSolverTask {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
};

typedef hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> TaskId;

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1418ff460
    void setSize(int size, const T& fill)
    {
        this->_setSize(Allocator::get(this), size, fill);
    }
};

template void hkArray<TaskId, hkContainerHeapAllocator>::setSize(int n, TaskId const& fill);
}   // namespace ns_hkArray_setSize_hknpSolverTask

// @f4 0x1418ff500  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hknpIdxRange_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator;
extern char hkContainerHeapAllocator_s_alloc[];   // hkContainerHeapAllocator::s_alloc
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc); }
};
struct hknpIdxRange {
    int m_start;
    int m_numElements;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void reserve(int n) {
        const int capacity = this->getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    void setSize(int size);
};

// src: PC_PDB_2019 0x1418ff500
template <>
void hkArray<hknpIdxRange, hkContainerHeapAllocator>::setSize(int size) {
    reserve(size);
    m_size = size;
}
}   // namespace ns_hkArray_hknpIdxRange_hkContainerHeapAllocator_setSize

// @f4 0x1418ff560  Havok/physics/physics/dynamics/world/grid/hknpgrid.inl:29
namespace ns_hknpGrid_hknpIdxRange_setSize {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int size)
    {
        const int capacity = m_capacityAndFlags & CAPACITY_MASK;
        if (capacity < size)
        {
            const int doubledCapacity = capacity * 2;
            hkArrayUtil::_reserve(Allocator::get(), this, size < doubledCapacity ? doubledCapacity : size, sizeof(T));
        }
        m_size = size;
    }

    int getSize() const { return m_size; }
    T& operator[](int index) { return m_data[index]; }
};

struct hknpIdxRange
{
    int m_start;
    int m_count;

    void clear()
    {
        m_start = -1;
        m_count = 0;
    }
};

template <class T>
class hknpGrid
{
public:
    void setSize(int size);

private:
    hkArray<T, hkContainerHeapAllocator> m_entries;
};

// src: PC_PDB_2019 0x1418ff560
template <>
void hknpGrid<hknpIdxRange>::setSize(int size)
{
    m_entries.setSize(size);
    for (int index = 0; index < m_entries.getSize(); ++index)
        m_entries[index].clear();
}
}   // namespace ns_hknpGrid_hknpIdxRange_setSize
