// Functions of Havok/common/base/system/error/hkDefaultError in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419971f0  Havok/common/base/system/error/hkDefaultError.cpp:17
namespace ns_hkDefaultError_ctor {
// addr: 0x1419971f0
// src: reasoned name

class function;

class Err
{
public:
    Err() : unk08((uint32_t)0xffff0001) // init
    {}
    virtual ~Err();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

struct Map
{
    Map() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff)
    // init
    {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct Arr
{
    Arr() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000)
    // init
    {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct Msg
{
    Msg() : unk00(0)
    // init
    {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
};

class hkDefaultError : public Err
{
public:
    hkDefaultError(void (__cdecl* errorReportFunction)(char const*,void*), void* errorReportObject)
        : m_disabledAssertIds(), m_sectionIds(), m_errorFunction((function*)errorReportFunction)
    // init
    {
        m_errorObject = errorReportObject;
        m_minimumMessageLevel.unk00 = 0;
    }

    Map m_disabledAssertIds;   // 10 hkPointerMap<int,int,hkContainerHeapAllocator>
    Arr m_sectionIds;   // 20 hkArray<int,hkContainerHeapAllocator>
    function* m_errorFunction;   // 30
    void* m_errorObject;   // 38
    Msg m_minimumMessageLevel;   // 40 hkError::Message
};

hkDefaultError* hkDefaultError_ctor(hkDefaultError* self, void (__cdecl* errorReportFunction)(char const*,void*), void* errorReportObject)
{
    self->hkDefaultError::hkDefaultError(errorReportFunction, errorReportObject);
    return self;
}
}   // namespace ns_hkDefaultError_ctor

// @f4 0x141997240  Havok/common/base/system/error/hkDefaultError.cpp:29
namespace ns_hkDefaultError_setEnabled {
struct hkDefaultError;

struct hkDefaultError
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_uint64(void*, void*, __int64, int);
void hkMapBase_remove_uint64_hkMapOperations(void*, void*, __int64);

void hkDefaultError_setEnabled(hkDefaultError* apArg1, int id, unsigned char enabled)
{
    __int64 tmp;
    if (enabled != 0)
    {
        hkMapBase_remove_uint64_hkMapOperations(&apArg1->m10, &tmp, (__int64)id);
        return;
    }
    hkMapBase_insert_uint64(&apArg1->m10, hkContainerHeapAllocator_s_alloc, (__int64)id, 1);
}
}   // namespace ns_hkDefaultError_setEnabled

// @f4 0x141997280  Havok/common/base/system/error/hkDefaultError.cpp:41
namespace ns_hkDefaultError_isEnabled {
struct hkBool {
    unsigned char value;
};

extern "C" int hkMapBase_getWithDefault_uint64(void* map, __int64 key, int flags);

// src: PC_PDB_2019 0x141997280
class hkDefaultError {
public:
    virtual hkBool isEnabled(int id);

private:
    void* unk08;
    void* m_disabledAssertIds;
};

hkBool hkDefaultError::isEnabled(int id)
{
    hkBool result;
    result.value = hkMapBase_getWithDefault_uint64(&m_disabledAssertIds, id, 0) == 0;
    return result;
}
}   // namespace ns_hkDefaultError_isEnabled

// @f4 0x1419972b0  Havok/common/base/system/error/hkDefaultError.cpp:46
namespace ns_hkDefaultError_enableAll {
struct hkDefaultError;

struct hkDefaultError
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x2f];
    int m_minimumMessageLevel; // +0x40
};

void hkMapBase_clear_uint64(void*);

void hkDefaultError_enableAll(hkDefaultError* apArg1)
{
    apArg1->m_minimumMessageLevel = hkError::MESSAGE_ALL;
    hkMapBase_clear_uint64(&apArg1->m10);
}
}   // namespace ns_hkDefaultError_enableAll

// @f4 0x1419972d0  Havok/common/base/system/error/hkDefaultError.cpp:53
// src: PC_PDB_2019 0x1419972d0  virtual hkError::Message hkDefaultError::getMinimumMessageLevel()
struct hkDefaultError_setMinimumMessageLevel
{
    uint8_t pad0[0x40];   // 0x00
    int value;                // 0x40
    void set(int v);
};

void hkDefaultError_setMinimumMessageLevel::set(int v)
{
    value = v;
}

// @f4 0x1419972e0  Havok/common/base/system/error/hkDefaultError.cpp:59
// src: PC_PDB_2019 0x1419972e0  virtual hkError::Message hkDefaultError::getMinimumMessageLevel()
struct hkDefaultError_getMinimumMessageLevel
{
    uint8_t pad0[0x40];   // 0x00
    int value;                // 0x40
    int get() const;
};

int hkDefaultError_getMinimumMessageLevel::get() const
{
    return value;
}

// @f4 0x1419972f0  Havok/common/base/system/error/hkDefaultError.cpp:117
namespace ns_hkDefaultError_message {

struct hkArrayInt
{
    int getSize() const { return m_size; }
    int& back() { return m_data[m_size - 1]; }
    int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkError
{
public:
    enum Message
    {
        MESSAGE_REPORT = 0,
        MESSAGE_WARNING = 1,
        MESSAGE_ASSERT = 2,
        MESSAGE_ERROR = 3
    };

    virtual ~hkError();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int message(Message msg, int id, const char* description, const char* file, int line) = 0;
    virtual void setEnabled();
    virtual hkBool isEnabled(int id) = 0;
    virtual void setMinimumMessageLevel();
    virtual Message getMinimumMessageLevel() = 0;

    char reserved[8];
};

class hkDefaultError : public hkError
{
public:
    virtual int message(Message msg, int id, const char* description, const char* file, int line);
    virtual hkBool isEnabled(int id);
    virtual Message getMinimumMessageLevel();
    virtual void enableAll();
    virtual void sectionBegin();
    virtual void sectionEnd();
    virtual void showMessage(const char* what, int id, const char* description, const char* file, int line, hkBool stackTrace);

    char m_disabledAssertIds[16];       // 0x10
    hkArrayInt m_sectionIds;            // 0x20
};

// src: PC_PDB_2019 0x1419972f0
int hkDefaultError::message(Message msg, int id, const char* description, const char* file, int line)
{
    if (id == -1 && m_sectionIds.getSize())
        id = m_sectionIds.back();
    if (msg < getMinimumMessageLevel())
        return 0;
    if (!isEnabled(id))
        return 0;
    const char* what = "";
    hkBool stackTrace = false;
    switch (msg)
    {
    case MESSAGE_REPORT:
        what = "Report";
        break;
    case MESSAGE_WARNING:
        what = "Warning";
        break;
    case MESSAGE_ASSERT:
        what = "Assert";
        stackTrace = true;
        break;
    case MESSAGE_ERROR:
        what = "Error";
        stackTrace = true;
        break;
    }
    showMessage(what, id, description, file, line, stackTrace);
    return msg == MESSAGE_ASSERT || msg == MESSAGE_ERROR;
}
}   // namespace ns_hkDefaultError_message

// @f4 0x1419973e0  Havok/common/base/system/error/hkDefaultError.cpp:162
namespace ns_hkDefaultError_sectionBegin {
struct IntArray {
    int32_t* data;
    uint32_t unk08;
    uint32_t unk0c;
};

struct hkDefaultError {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t m_memSizeAndRefCount;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t m_disabledAssertIds_m_map_m_numElems;
    uint32_t m_disabledAssertIds_m_map_m_hashMod;
    IntArray m_sectionIds;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray* array, uint32_t allocatorTag);

void hkDefaultError_sectionBegin(hkDefaultError* owner, int32_t id)
{
    IntArray* array = &owner->m_sectionIds;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = id;
    array->unk08++;
}
}   // namespace ns_hkDefaultError_sectionBegin

// @f4 0x141997430  Havok/common/base/system/error/hkDefaultError.cpp:167
// src: PC_PDB_2019 0x141997430  virtual void hkDefaultError::sectionEnd()
struct hkDefaultError_sectionEnd
{
    uint8_t pad0[0x28];   // 0x00
    int value;                // 0x28
    void dec();
};

void hkDefaultError_sectionEnd::dec()
{
    --value;
}

// @f4 0x1419975a0
namespace ns_hkDefaultError_dtor {
struct hkDefaultError;
struct hkMemoryAllocator;

struct hkDefaultError
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    void* m_sectionIds_m_data; // +0x20
    int m_sectionIds_m_size; // +0x28
    int m_sectionIds_m_capacityAndFlags; // +0x2c
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void* hkDefaultError_dtor(hkDefaultError* apArg1)
{
    int value = apArg1->m_sectionIds_m_capacityAndFlags;
    apArg1->m_sectionIds_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_sectionIds_m_data, (value & 0x3fffffff) * 4);
    }
    apArg1->m_sectionIds_m_data = 0;
    apArg1->m_sectionIds_m_capacityAndFlags = 0x80000000;
    hkMapBase_clearAndDeallocate_uint64(&apArg1->m10, &hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkDefaultError_dtor

// @f4 0x141997620  Havok/common/base/system/error/hkDefaultError.h:23
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkDefaultError_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141997670
namespace ns_hkDefaultError_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDefaultError_dtor(void* self);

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
    hkDefaultError_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDefaultError_scalar_deleting_dtor
