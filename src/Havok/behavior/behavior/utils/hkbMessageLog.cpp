// Functions of Havok/behavior/behavior/utils/hkbMessageLog in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f2b040  Havok/behavior/behavior/utils/hkbMessageLog.cpp:13
namespace ns_hkbMessageLog_ctor {
extern DWORD hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void* blockAlloc(uint32_t size);
};

struct TlsData {
    uint8_t unk00[0x58];
    hkMemoryAllocator* allocator;
};

struct hkbMessageLog {
    void* m_messages;
    uint32_t m_maxMessages;
    uint32_t capacity;
};

hkbMessageLog* hkbMessageLog_ctor(hkbMessageLog* result)
{
    result->m_maxMessages = 0x7fffffff;

    TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* block = tls->allocator->blockAlloc(0x10);

    if (block != 0) {
        hkbMessageLog* obj = (hkbMessageLog*)block;
        obj->m_messages = 0;
        obj->m_maxMessages = 0;
        obj->capacity = 0x80000000;
        result->m_messages = obj;
    } else {
        result->m_messages = 0;
    }

    return result;
}
}   // namespace ns_hkbMessageLog_ctor

// @f4 0x141f2b0a0  Havok/behavior/behavior/utils/hkbMessageLog.cpp:21
extern void hkArray_hkStringPtr_hkContainerHeapAllocator_scalar_deleting_dtor(uint64_t, uint64_t);

void hkbMessageLog_dtor(int64_t *self)
{
  if (*self == 0) {
    return;
  }
  hkArray_hkStringPtr_hkContainerHeapAllocator_scalar_deleting_dtor((uint64_t)(*self), (uint64_t)(1));
  return;
}

// @f4 0x141f2b0c0  Havok/behavior/behavior/utils/hkbMessageLog.cpp:26
struct Node
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int value;
};
struct Record
{
    Node* target;
};
unsigned int hkbMessageLog_getNumMessages(const Record* record)
{
    return record->target->value;
}

// @f4 0x141f2b0d0  Havok/behavior/behavior/utils/hkbMessageLog.cpp:31
uint64_t hkbMessageLog_getMessage(uint64_t *self,int i)
{
  return *(uint64_t *)(*(int64_t *)*self + (int64_t)i * 8) & 0xfffffffffffffffe;
}

// @f4 0x141f2b180  Havok/behavior/behavior/utils/hkbMessageLog.cpp:44
namespace ns_hkbMessageLog_clearMessages {
// hkbMessageLog_clearMessages: 74 bytes.
// src: PC_PDB_2019 0x141f2b180

extern void hkStringPtr_dtor(void*);

struct Array
{
    void* m_data;
    int m_size;
    int m_capacity;
};

struct hkbMessageLog
{
    Array* m_messages;
    int m_maxMessages;
    void clearMessages();
};

void hkbMessageLog::clearMessages()
{
    Array* a = m_messages;
    int i = a->m_size;
    void* base = a->m_data;
    while (--i >= 0)
    {
        void** p = (void**)base + i;
        hkStringPtr_dtor(p);
    }
    a->m_size = 0;
}
}   // namespace ns_hkbMessageLog_clearMessages

// @f4 0x141f2b1e0  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_hkStringPtr_operator_new {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




void* hkArrayBase_hkStringPtr_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkArrayBase_hkStringPtr_operator_new

// @f4 0x141f2b210  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_hkStringPtr_operator_delete {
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

void hkArrayBase_hkStringPtr_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_hkStringPtr_operator_delete

// @f4 0x141f2b250
namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_scalar_deleting_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

class FreeSink {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* block, uint32_t size);
};

struct TlsBlock {
    uint64_t unk00;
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
    FreeSink* sink;
};

struct PtrArray {
    void** data;
    uint32_t size;
    uint32_t capacity;
};

extern void* hkContainerHeapAllocator_s_alloc;
extern DWORD hkMemoryRouter_s_memoryRouter;

void hkStringPtr_dtor(void** slot);

void* hkArray_hkStringPtr_hkContainerHeapAllocator_scalar_deleting_dtor(PtrArray* array, int flags)
{
    void** items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index)
        hkStringPtr_dtor(&items[index]);

    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0) {
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->bufFree(array->data, (capacity & 0x3fffffff) * 8);
    }
    array->data = 0;
    array->capacity = 0x80000000;

    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->sink->blockFree(array, 0x10);
    }

    return array;
}
}   // namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_scalar_deleting_dtor
