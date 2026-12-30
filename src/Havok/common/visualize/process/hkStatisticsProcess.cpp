// Functions of Havok/common/visualize/process/hkStatisticsProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkSignal.h"
#include "havok_base.h"

// @f4 0x141a8f8a0  Havok/common/visualize/process/hkStatisticsProcess.cpp:25
namespace ns_hkStatisticsProcess_create {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkStatisticsProcess_ctor(uint64_t, uint64_t);

int64_t hkStatisticsProcess_create(uint64_t contexts)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x70));
  if (value1 != 0) {
    value1 = hkStatisticsProcess_ctor((uint64_t)(value1), (uint64_t)(contexts));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace ns_hkStatisticsProcess_create

// @f4 0x141a8f900  Havok/common/visualize/process/hkStatisticsProcess.cpp:30
namespace ns_hkStatisticsProcess_registerProcess {
extern int hkStatisticsProcess_m_tag;
extern void* hkSingleton_hkProcessFactory_s_instance;
int hkProcessFactory_registerProcess(void*, const char*, void (*)());
void hkStatisticsProcess_create();

void hkStatisticsProcess_registerProcess()
{
    hkStatisticsProcess_m_tag = hkProcessFactory_registerProcess(hkSingleton_hkProcessFactory_s_instance, "Statistics", hkStatisticsProcess_create);
}
}   // namespace ns_hkStatisticsProcess_registerProcess

// @f4 0x141a903b0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_char_hkStatisticsProcess {
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_char_hkStatisticsProcess(hkMemoryAllocator* allocator, uint32_t* reqNumInOut)
{
    uint32_t bytes = *reqNumInOut << 3;
    void* result = allocator->allocate(&bytes);
    *reqNumInOut = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_char_hkStatisticsProcess

// @f4 0x141a90400  Havok/common/base/container/array/hkArrayUtil.inl:15
namespace ns_hkArrayUtil_construct_hkMonitorStreamStringMap_StringMap {
struct StringMap
{
    uint8_t unk00[0x10];
};

void hkMonitorStreamStringMap_StringMap_ctor_hkMonitorStreamAnalyzer(StringMap* item);

void hkArrayUtil_construct_hkMonitorStreamStringMap_StringMap(StringMap* t, int n)
{
    if (n <= 0)
        return;

    uint64_t remaining = (uint32_t)n;
    StringMap* current = t;
    do
    {
        if (current != 0)
            hkMonitorStreamStringMap_StringMap_ctor_hkMonitorStreamAnalyzer(current);
        current = (StringMap*)((uint8_t*)current + 0x10);
        --remaining;
    } while (remaining != 0);
}
}   // namespace ns_hkArrayUtil_construct_hkMonitorStreamStringMap_StringMap

// @f4 0x141a90450  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkMonitorStreamStringMap_StringMap {
void hkStringPtr_dtor(void* entry);

struct hkStringPtr {
    char unk00[0x10];
};

struct StringMap {
    uint64_t unk00;
    hkStringPtr entries[1];
};

void hkArrayUtil_destruct_hkMonitorStreamStringMap_StringMap(StringMap* t, int n)
{
    for (int index = n - 1; index >= 0; --index)
    {
        hkStringPtr_dtor(&t->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkMonitorStreamStringMap_StringMap

// @f4 0x141a904d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkObjectSerialize_GlobalFixup_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a904d0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkObjectSerialize_GlobalFixup_hkContainerHeapAllocator_dtor

// @f4 0x141a90530  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkMonitorStreamStringMap_StringMap_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141a90530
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


namespace hkMonitorStreamStringMap
{
	struct StringMap
	{
	public:
		char m_head[8];
		hkStringPtr m_member;

		~StringMap() {}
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

// src: PC_PDB_2019 0x141a90530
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

template hkArray<hkMonitorStreamStringMap::StringMap, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkMonitorStreamStringMap_StringMap_hkContainerHeapAllocator_dtor

// @f4 0x141a90600
namespace ns_hkMonitorStreamStringMap_dtor {
// src: PC_PDB_2019 0x141a90600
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


struct Elem
{
public:
	char m_head[8];
	hkStringPtr m_member;

	~Elem() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141a90600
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

template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkMonitorStreamStringMap_dtor

// @f4 0x141a90690  Havok/common/visualize/process/hkStatisticsProcess.h:22
namespace ns_hkStatisticsProcess_operator_new {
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

void hkStatisticsProcess_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkStatisticsProcess_operator_new

// @f4 0x141a906c0  Havok/common/base/monitor/monitorstreamanalyzer/hkMonitorStreamAnalyzer.h:33
namespace ns_hkMonitorStreamStringMap_StringMap_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMonitorStreamStringMap_StringMap_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMonitorStreamStringMap_StringMap_operator_delete

// @f4 0x141a90700  Havok/common/visualize/process/hkStatisticsProcess.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkStatisticsProcess_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a90750  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_char_hkContainerHeapAllocator_operator_assign {

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141a90750
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_operator_assign

// @f4 0x141a90810
namespace ns_hkMonitorStreamStringMap_StringMap_scalar_deleting_dtor {
struct StringMap;
struct Object2;
struct hkMemoryAllocator;

struct StringMap
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkMonitorStreamStringMap_StringMap_scalar_deleting_dtor(StringMap* apArg1, int apArg2)
{
    hkStringPtr_dtor(&apArg1->m8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (apArg1 != 0)
        {
            TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->blockFree(apArg1, 0x10);
        }
    }
    return apArg1;
}
}   // namespace ns_hkMonitorStreamStringMap_StringMap_scalar_deleting_dtor

// @f4 0x141a90860
namespace ns_hkStatisticsProcess_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStatisticsProcess_dtor(void* self);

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
    hkStatisticsProcess_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkStatisticsProcess_scalar_deleting_dtor

// @f4 0x141a908c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkObjectSerialize_GlobalFixup_clearAndDeallocate {
// src: PC_PDB_2019 0x141a908c0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkObjectSerialize_GlobalFixup_clearAndDeallocate

// @f4 0x141a90910  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkMonitorStreamStringMap_StringMap_clearAndDeallocate {
// src: PC_PDB_2019 0x141a90910
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};



namespace hkMonitorStreamStringMap
{
	struct StringMap
	{
	public:
		char m_head[8];
		hkStringPtr m_name;
		};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141a90910
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkMonitorStreamStringMap::StringMap>;
}   // namespace ns_hkArrayBase_hkMonitorStreamStringMap_StringMap_clearAndDeallocate

// @f4 0x141a909a0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkMonitorStreamStringMap_StringMap_expandOne {
struct Item16;

struct StringMap
{
    uint64_t unk00;
    uint64_t unk08;
};

struct EntryArray
{
    StringMap* data;
    int32_t size;
    uint32_t flags;
};

void hkArrayUtil_reserveMore(void* lock, EntryArray* array, uint32_t count);
void hkMonitorStreamStringMap_StringMap_ctor_hkMonitorStreamAnalyzer(Item16*);

StringMap* hkArrayBase_hkMonitorStreamStringMap_StringMap_expandOne(EntryArray* array, void* alloc)
{
    uint32_t limit = array->flags & 0x3fffffff;
    if (array->size == (int32_t)limit)
        hkArrayUtil_reserveMore(alloc, array, 0x10);

    StringMap* entry = array->data + array->size;
    if (entry != 0)
        hkMonitorStreamStringMap_StringMap_ctor_hkMonitorStreamAnalyzer((Item16*)entry);

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hkMonitorStreamStringMap_StringMap_expandOne

// @f4 0x141a90a10  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkMonitorStreamStringMap_StringMap_clear {

// One entry of the monitor stream string map: a key and its display string.
struct hkMonitorStreamStringMap
{
    struct StringMap
    {
        const char* m_name;
        hkStringPtr m_value;
    };
};

// Fixed-capacity array: element pointer, live count and capacity/flags word.
template <typename T>
class hkArrayBase
{
public:
    void clear();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys the live elements from the last one down to the first, then marks the array empty.
// src: PC_PDB_2019 0x141a90a10
template <typename T>
void hkArrayBase<T>::clear()
{
    T* elements = m_data;
    for (int i = m_size - 1; i >= 0; --i)
    {
        elements[i].~T();
    }
    m_size = 0;
}

template void hkArrayBase<hkMonitorStreamStringMap::StringMap>::clear();
}   // namespace ns_hkArrayBase_hkMonitorStreamStringMap_StringMap_clear

// @f4 0x141a90a70  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_GlobalFixup {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a90a70)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_clearAndDeallocate_GlobalFixup

// @f4 0x141a90ad0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkMonitorStreamStringMap {
// src: PC_PDB_2019 0x141a90ad0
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


class Elem
{
public:
	char m_head[8];
	hkStringPtr m_member;

	~Elem() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141a90ad0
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

template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_hkMonitorStreamStringMap

// @f4 0x141a90b90  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_char_copyFromArray_hkStatisticsProcess {
// src: PC_PDB_2019 0x141a90b90

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase* target(hkArrayBase* self, hkMemoryAllocator& alloc, const hkArrayBase& a) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < a.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = a.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = a.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = a.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace ns_hkArrayBase_char_copyFromArray_hkStatisticsProcess

// @f4 0x141a90c50  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkMonitorStreamStringMap {
struct EntryArray;
struct Item16;

struct StringMap
{
    uint64_t m_id;
    uint64_t m_string;
};

struct LocalEntryArray
{
    StringMap* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,EntryArray*,uint32_t);
void hkMonitorStreamStringMap_StringMap_ctor_hkMonitorStreamAnalyzer(Item16*);

StringMap* hkArray_expandOne_hkMonitorStreamStringMap(LocalEntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (EntryArray*)array, 0x10);

    StringMap* entry = array->data + array->size;
    if (entry != 0)
        hkMonitorStreamStringMap_StringMap_ctor_hkMonitorStreamAnalyzer((Item16*)entry);

    return array->data + array->size++;
}
}   // namespace ns_hkArray_expandOne_hkMonitorStreamStringMap

// @f4 0x141a90ce0  Havok/common/visualize/process/hkStatisticsProcess.h:31
namespace ns_hkStatisticsProcess_getProcessTag {
extern unsigned int hkStatisticsProcess_m_tag;
unsigned int hkStatisticsProcess_getProcessTag()
{
    return hkStatisticsProcess_m_tag;
}
}   // namespace ns_hkStatisticsProcess_getProcessTag
