// Functions of Havok/common/visualize/hkProcessFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/ThreadData.h"
#include "shared/hkSignal.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "fields/hkProcessFactory.h"

// @f4 0x1419d1020  Havok/common/visualize/hkProcessFactory.cpp:59
struct Element
{
    uint64_t value;
    uint64_t unk08;
    uint64_t unk10;
};

struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Element* elements;
    uint64_t unk20;
    CRITICAL_SECTION* criticalSection;
};

uint64_t hkProcessFactory_getProcessName(Container* container, int index)
{
    EnterCriticalSection(container->criticalSection);
    uint64_t result = container->elements[index].value & ~1ULL;
    LeaveCriticalSection(container->criticalSection);
    return result;
}

// @f4 0x1419d1070  Havok/common/visualize/hkProcessFactory.cpp:67
namespace ns_hkProcessFactory_getProcessId {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* criticalSection);

int hkString_strCmp(const char* a, const char* b);

struct ProcessIdPair
{
    uint64_t name;
    uint64_t field08;
    uint64_t field10;
};


class hkCriticalSection;
class hkProcessFactory
{
public:
    int getProcessId(char const* name);

    hkReferencedObject base;
    int m_freeTag;
    int pad14;
    ProcessIdPair* m_name2creationFunctionData;
    int m_name2creationFunctionCount;
    int pad24;
    hkCriticalSection* m_criticalSection;
};

// src: PC_PDB_2019 0x1419d1070
int hkProcessFactory::getProcessId(char const* name)
{
    EnterCriticalSection(m_criticalSection);
    int index = 0;
    if (m_name2creationFunctionCount > 0)
    {
        uint64_t offset = 0;
        do
        {
            uint64_t storedName = *(uint64_t*)((uint8_t*)m_name2creationFunctionData + offset) & 0xfffffffffffffffeULL;
            int result;
            if (storedName != 0)
            {
                if (name == 0)
                {
                    result = -1;
                }
                else
                {
                    result = hkString_strCmp((const char*)storedName, name);
                }
            }
            else
            {
                result = name == 0 ? 0 : -1;
            }
            if (result == 0)
            {
                LeaveCriticalSection(m_criticalSection);
                return index;
            }
            ++index;
            offset += 0x18;
        } while (index < m_name2creationFunctionCount);
    }
    LeaveCriticalSection(m_criticalSection);
    return -1;
}
}   // namespace ns_hkProcessFactory_getProcessId

// @f4 0x1419d1110  Havok/common/visualize/hkProcessFactory.cpp:95
namespace ns_hkProcessFactory_createProcess_char {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern uint64_t hkProcessFactory_getProcessId(uint64_t, uint64_t);
extern uint64_t hkProcessFactory_createProcess_int(uint64_t, uint32_t, uint64_t);

uint64_t hkProcessFactory_createProcess_char(int64_t self,uint64_t processName,uint64_t contexts)
{
  uint64_t criticalSection;
  int processId;
  uint64_t value3;

  criticalSection = *(uint64_t *)&((fields::hkProcessFactory *)self)->m_criticalSection;
  EnterCriticalSection((void *)(criticalSection));
  processId = (int)hkProcessFactory_getProcessId((uint64_t)(self), (uint64_t)(processName));
  if (processId < 0) {
    value3 = 0;
  }
  else {
    value3 = hkProcessFactory_createProcess_int((uint64_t)(self), (uint32_t)(processId), (uint64_t)(contexts));
  }
  LeaveCriticalSection((void *)(criticalSection));
  return value3;
}
}   // namespace ns_hkProcessFactory_createProcess_char

// @f4 0x1419d1190  Havok/common/visualize/hkProcessFactory.cpp:83
namespace ns_hkProcessFactory_createProcess_int {
typedef uint64_t (*Callback1R)(uint64_t);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

uint64_t hkProcessFactory_createProcess_int(int64_t self,int tag,uint64_t contexts)
{
  uint64_t criticalSection;
  uint64_t value2;

  criticalSection = *(uint64_t *)&((fields::hkProcessFactory *)self)->m_criticalSection;
  EnterCriticalSection((void *)(criticalSection));
  value2 = ((Callback1R)(*(uint64_t *)(*(int64_t *)&((fields::hkProcessFactory *)self)->m_name2creationFunction_m_data + 8 + (int64_t)tag * 0x18)))((uint64_t)(contexts));
  LeaveCriticalSection((void *)(criticalSection));
  return value2;
}
}   // namespace ns_hkProcessFactory_createProcess_int

// @f4 0x1419d1200  Havok/common/visualize/hkProcessFactory.cpp:105
namespace ns_hkProcessFactorycreate {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkProcessFactory_ctor(uint64_t);

void hkProcessFactorycreate(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  if (value1 == 0) {
    return;
  }
  hkProcessFactory_ctor((uint64_t)(value1));
  return;
}
}   // namespace ns_hkProcessFactorycreate

// @f4 0x1419d1240  Havok/common/base/container/array/hkArrayUtil.inl:15
namespace ns_hkArrayUtil_construct_hkProcessFactory_ProcessIdPair {
struct ProcessIdPair
{
    uint8_t unk00[0x18];
};

void hkStringPtr_ctor(ProcessIdPair* item);

void hkArrayUtil_construct_hkProcessFactory_ProcessIdPair(ProcessIdPair* t, int n)
{
    if (n <= 0)
        return;

    uint64_t remaining = (uint32_t)n;
    ProcessIdPair* current = t;
    do
    {
        if (current != 0)
            hkStringPtr_ctor(current);
        current = (ProcessIdPair*)((uint8_t*)current + 0x18);
        --remaining;
    } while (remaining != 0);
}
}   // namespace ns_hkArrayUtil_construct_hkProcessFactory_ProcessIdPair

// @f4 0x1419d1280  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkProcessFactory_ProcessIdPair {
void hkStringPtr_dtor(void* entry);

struct hkStringPtr {
    char unk00[0x18];
};

struct ProcessIdPair {
    hkStringPtr entries[1];
};

void hkArrayUtil_destruct_hkProcessFactory_ProcessIdPair(ProcessIdPair* t, int n)
{
    for (int index = n - 1; index >= 0; --index)
    {
        hkStringPtr_dtor(&t->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkProcessFactory_ProcessIdPair

// @f4 0x1419d1310
void hkStringPtr_ctor(void*);

void* hkProcessFactory_ProcessIdPair_ctor(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}

// @f4 0x1419d1330  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkProcessFactory_ProcessIdPair_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1419d1330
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


namespace hkProcessFactory
{
	struct ProcessIdPair
	{
	public:
		hkStringPtr m_member;
		char m_tail[16];

		~ProcessIdPair() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1419d1330
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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

template hkArray<hkProcessFactory::ProcessIdPair, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkProcessFactory_ProcessIdPair_hkContainerHeapAllocator_dtor

// @f4 0x1419d13d0  Havok/common/visualize/hkProcessFactory.h:28
namespace ns_hkProcessFactory_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkProcessFactory_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkProcessFactory_operator_new

// @f4 0x1419d1400  Havok/common/visualize/hkProcessFactory.h:54
namespace ns_hkProcessFactory_ProcessIdPair_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkProcessFactory_ProcessIdPair_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkProcessFactory_ProcessIdPair_operator_delete

// @f4 0x1419d1440  Havok/common/visualize/hkProcessFactory.h:28
namespace ns_hkProcessFactory_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkProcessFactory_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkProcessFactory_operator_delete

// @f4 0x1419d14a0
namespace ns_hkProcessFactory_ProcessIdPair_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStringPtr_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkStringPtr_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkProcessFactory_ProcessIdPair_scalar_deleting_dtor

// @f4 0x1419d14f0
namespace ns_hkProcessFactory_scalar_deleting_dtor {
extern "C" void* (__stdcall* imp_TlsGetValue)(unsigned long dwTlsIndex);   // __imp_TlsGetValue
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
template <class T> class hkSingleton { public: virtual ~hkSingleton(); };
class hkProcessFactory : public hkReferencedObject, public hkSingleton<hkProcessFactory> {
public:
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    virtual ~hkProcessFactory();
    void* hkProcessFactory_scalar_deleting_dtor(unsigned flags);   // scalar deleting destructor
    uint64_t m_name2creationFunction[2];
    uint64_t m_unk28;
};

// src: PC_PDB_2019 0x1419d14f0
void* hkProcessFactory::hkProcessFactory_scalar_deleting_dtor(unsigned flags) {
    this->hkProcessFactory::~hkProcessFactory();
    if (flags & 1)
        hkProcessFactory::operator delete(this, sizeof(hkProcessFactory));
    return this;
}
}   // namespace ns_hkProcessFactory_scalar_deleting_dtor

// @f4 0x1419d1550  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkProcessFactory_ProcessIdPair_clearAndDeallocate {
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
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };
class hkProcessFactory { public: struct ProcessIdPair { hkStringPtr m_name; int m_id; void* m_func; }; };
typedef hkProcessFactory::ProcessIdPair DynNodeCtx;
template <class T> __forceinline void hkArrayDestruct(T* p, int n) {
    for (int i = n - 1; i >= 0; --i)
        p[i].~T();
}

// src: PC_PDB_2019 0x1419d1550
template <>
void hkArrayBase<DynNodeCtx>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkArrayDestruct(m_data, m_size);
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(DynNodeCtx));
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    m_data = 0;
}
}   // namespace ns_hkArrayBase_hkProcessFactory_ProcessIdPair_clearAndDeallocate

// @f4 0x1419d1680  Havok/common/base/container/array/hkarray.inl:76
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkProcessFactory_ProcessIdPair_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x1419d16d0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkProcessFactory_ProcessIdPair_clear {

class hkProcessFactory
{
public:
    struct ProcessIdPair
    {
        hkStringPtr m_processName;
        unsigned __int64 m_processId;
        unsigned __int64 m_flags;
    };
};

template<typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x1419d16d0
template<>
void hkArrayBase<hkProcessFactory::ProcessIdPair>::clear()
{
    hkProcessFactory::ProcessIdPair* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
    {
        data[i].m_processName.~hkStringPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkProcessFactory_ProcessIdPair_clear

// @f4 0x1419d1720  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkProcessFactory {
extern "C" void hkStringPtr_dtor(void* a) throw();

struct ProcessIdPair {
    uint8_t data[0x18];
};

struct hkMemoryAllocator {
    virtual void f0() {}
    virtual void blockAlloc() {}
    virtual void blockFree() {}
    virtual void bufAlloc() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Array {
    ProcessIdPair* data;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArray_clearAndDeallocate_hkProcessFactory();
};

void Array::hkArray_clearAndDeallocate_hkProcessFactory()
{
    ProcessIdPair* arr = data;
    for (int i = size - 1; i >= 0; --i) {
        hkStringPtr_dtor(&arr[i]);
    }
    size = 0;
    if (capacityAndFlags >= 0) {
        ((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->Free(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(ProcessIdPair));
    }
    data = 0;
    capacityAndFlags = (int32_t)0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkProcessFactory

// @f4 0x142ae68b0  Havok/common/visualize/hkProcessFactory.cpp:105
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkProcessFactory_m_next;
    extern float hkSingletonRegisterhkProcessFactory;
}

void init_hkSingletonRegisterhkProcessFactory() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkProcessFactory_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkProcessFactory;
}
