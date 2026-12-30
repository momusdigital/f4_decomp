// Functions of Havok/common/serialize/data/util/hkDataObjectToNative in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "shared/hkDataObject_Handle.h"
#include "havok_base.h"
#include "types/hkClassEnum.h"
#include "types/hkCustomAttributes.h"
#include "types/hkClass.h"
#include "types/hkDataObjectImpl.h"

// @f4 0x141939870  Havok/common/serialize/data/util/hkDataObjectToNative.cpp:50
namespace ns_hkDataObjectToNative_findClassOf {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkClass;

class hkDataObjectImpl
{
public:
    virtual void unknown000();
    virtual void getHandle();
    virtual const hkClass* getClass();
};

class hkDataObject
{
public:
    hkDataObjectImpl* m_impl;
};

class hkClass
{
public:
    virtual void unknown000();
    virtual void getWorld();
    virtual const char* getName() const;
};

class hkClassNameRegistry
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getName();
    virtual const hkClass* getClassByName(const char* name) const;
};

class hkDataObjectToNative
{
public:
    const hkClassNameRegistry* classReg;
    uint32_t allocatedOnHeap;
    uint8_t unknown00c[0x4];

    const hkClass* findClassOf(const hkDataObject& obj);
};

const hkClass* hkDataObjectToNative_findClassOf(hkDataObjectToNative* object, const hkDataObject& obj)
{
    const hkClass* dataClass = obj.m_impl->getClass();
    const char* className = dataClass->getName();
    return object->classReg->getClassByName(className);
}
}   // namespace ns_hkDataObjectToNative_findClassOf

// @f4 0x14193b260  Havok/common/serialize/data/util/hkDataObjectToNative.cpp:649
namespace ns_hkDataObjectToNative_fillNativeEnumMember {
struct hkResult
{
    int m_enum;
};

struct hkDataObjectImpl;
struct _hkDataObject_MemberHandle;


struct hkClassMember
{
    const char* m_name;
    const hkClass* m_class;
    const hkClassEnum* m_enum;
    uint8_t m_type;
    uint8_t m_subtype;
    uint16_t m_cArraySize;
    uint16_t m_flags;
    uint16_t m_offset;
    const hkCustomAttributes* m_attributes;
};

struct hkDataObject_Value
{
    hkDataObjectImpl* m_impl;
    const _hkDataObject_MemberHandle* m_handle;
};

struct hkDataObjectImplVtbl
{
    uint8_t pad0[0x60];
    int (*vf60)(const hkDataObjectImpl* impl, const _hkDataObject_MemberHandle* handle);
};

struct hkDataObjectImpl
{
    const hkDataObjectImplVtbl* m_vtbl;
};

void hkClassMember_setEnumValue(const hkClassMember* member, void* address, int value);

class hkDataObjectToNative
{
public:
    hkResult fillNativeEnumMember(void* address, hkClassMember const& member, hkDataObject_Value const& value, hkClass const& klass);
};

// src: PC_PDB_2019 0x14193b260
hkResult hkDataObjectToNative::fillNativeEnumMember(void* address, hkClassMember const& member, hkDataObject_Value const& value, hkClass const& klass)
{
    unsigned int type = member.m_type;
    if (type != 0x18 && type != 0x1f)
    {
        hkResult result;
        result.m_enum = 1;
        return result;
    }
    if (member.m_enum != 0)
    {
        int enumValue = value.m_impl->m_vtbl->vf60(value.m_impl, value.m_handle);
        hkClassMember_setEnumValue(&member, address, enumValue);
    }
    hkResult result;
    result.m_enum = 0;
    return result;
}
}   // namespace ns_hkDataObjectToNative_fillNativeEnumMember

// @f4 0x14193b3f0  Havok/common/serialize/data/util/hkDataObjectToNative.cpp:91
// src: PDB 1.10.155 (names and layouts of this function and its classes)

uint32_t canFastCopy(uint32_t type)
{
    uint32_t value = type - 1;
    if (value <= 0x11 || type == 0x1e)
        return 1;
    return 0;
}

// @f4 0x14193b410  Havok/common/base/memory/allocator/hkMemoryAllocator.h:217
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void hkMemoryAllocator_blockAlloc_char(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s1();
    return;
}

// @f4 0x14193b420  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_signed_char {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual signed char* bufAlloc(int& count);
};

signed char* hkMemoryAllocator_bufAlloc_signed_char(hkMemoryAllocator* object, int& reqNumInOut)
{
    int count = reqNumInOut;
    signed char* result = object->bufAlloc(count);
    reqNumInOut = count;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_signed_char

// @f4 0x14193b450  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_char_hkDataObjectToNative {
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_char_hkDataObjectToNative(hkMemoryAllocator* allocator, uint32_t* reqNumInOut)
{
    uint32_t bytes = *reqNumInOut << 3;
    void* result = allocator->allocate(&bytes);
    *reqNumInOut = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_char_hkDataObjectToNative

// @f4 0x14193b490  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_void {
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_void(hkMemoryAllocator* allocator, uint32_t* reqNumInOut)
{
    uint32_t bytes = *reqNumInOut << 3;
    void* result = allocator->allocate(&bytes);
    *reqNumInOut = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_void

// @f4 0x14193b4d0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
// src: PC_PDB_2019 0x14193b4d0
// hkMemoryAllocator::_bufAlloc<hkVariant>: asks the allocator's virtual slot 3 for room for the requested number of
// 16-byte elements and writes back how many fit.
void* hkMemoryAllocator_bufAlloc_hkVariant(void* self, int& reqNumInOut)
{
    int n = reqNumInOut * 16;
    void** vtbl = *(void***)self;
    void* p = ((void* (*)(void*, int&))vtbl[3])(self, n);
    reqNumInOut = n / 16;
    return p;
}

// @f4 0x14193b510  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkBool {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual signed char* bufAlloc(int& count);
};

signed char* hkMemoryAllocator_bufAlloc_hkBool(hkMemoryAllocator* object, int& reqNumInOut)
{
    int count = reqNumInOut;
    signed char* result = object->bufAlloc(count);
    reqNumInOut = count;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkBool

// @f4 0x14193b540  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
// src: PDB 1.10.155 (names and layouts of this function and its classes)


unsigned short* hkMemoryAllocator_bufAlloc_hkHalf(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut + reqNumInOut;
    void* result = object->bufAlloc(n);
    reqNumInOut = n / 2;
    return (unsigned short*)result;
}

// @f4 0x14193b580  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)



hkMatrix3f* hkMemoryAllocator_bufAlloc_hkMatrix3f(hkMemoryAllocator* object, int& size)
{
    int bytes = size * 3;
    bytes <<= 4;
    void* memory = object->bufAlloc(bytes);
    int divisor = 0x2aaaaaab;
    int count = bytes / divisor;
    count = (count >> 3) + ((count >> 3) >> 31);
    size = bytes / 48;
    return static_cast<hkMatrix3f*>(memory);
}

// @f4 0x14193b5d0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkMatrix4f {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkaSkeletonMapperData {
    struct SimpleMapping {
        uint8_t unknown000[1];
    };
};


hkaSkeletonMapperData::SimpleMapping* hkMemoryAllocator_bufAlloc_hkMatrix4f(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut * 64;
    void* memory = object->bufAlloc(n);
    reqNumInOut = n / 64;
    return (hkaSkeletonMapperData::SimpleMapping*)memory;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkMatrix4f

// @f4 0x14193b610  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkQuaternionf {
class hkMemoryAllocator {
public:
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& reqNumBytesInOut);   // src: reasoned (slot 3)

    template <class T> T* _bufAlloc(int& numElemsInOut);
};


// src: PC_PDB_2019 0x14193b610
template <class T>
T* hkMemoryAllocator::_bufAlloc(int& reqNumInOut)
{
    int n = reqNumInOut * (int)sizeof(T);
    T* p = (T*)bufAlloc(n);
    reqNumInOut = n / (int)sizeof(T);
    return p;
}

template hkQuaternionf* hkMemoryAllocator::_bufAlloc<hkQuaternionf>(int&);
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkQuaternionf

// @f4 0x14193b650  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)



hkMatrix3f* hkMemoryAllocator_bufAlloc_hkRotationf(hkMemoryAllocator* object, int& size)
{
    int bytes = size * 3;
    bytes <<= 4;
    void* memory = object->bufAlloc(bytes);
    int divisor = 0x2aaaaaab;
    int count = bytes / divisor;
    count = (count >> 3) + ((count >> 3) >> 31);
    size = bytes / 48;
    return static_cast<hkMatrix3f*>(memory);
}

// @f4 0x14193b6a0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkStringPtr {
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkStringPtr(hkMemoryAllocator* allocator, uint32_t* reqNumInOut)
{
    uint32_t bytes = *reqNumInOut << 3;
    void* result = allocator->allocate(&bytes);
    *reqNumInOut = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkStringPtr

// @f4 0x14193b6e0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkTransformf {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkaSkeletonMapperData {
    struct SimpleMapping {
        uint8_t unknown000[1];
    };
};


hkaSkeletonMapperData::SimpleMapping* hkMemoryAllocator_bufAlloc_hkTransformf(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut * 64;
    void* memory = object->bufAlloc(n);
    reqNumInOut = n / 64;
    return (hkaSkeletonMapperData::SimpleMapping*)memory;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkTransformf

// @f4 0x14193b720  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_int64 {
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_int64(hkMemoryAllocator* allocator, uint32_t* reqNumInOut)
{
    uint32_t bytes = *reqNumInOut << 3;
    void* result = allocator->allocate(&bytes);
    *reqNumInOut = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_int64

// @f4 0x14193c090  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBlockAlloc_char {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMemHeapBlockAlloc_char(uint32_t n)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(n));
  return;
}
}   // namespace ns_hkMemHeapBlockAlloc_char

// @f4 0x14193c0c0  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_signed_char {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(uint32_t index);

struct hkMemoryAllocator
{
    virtual void unk00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual uint32_t bufAlloc(uint32_t* value) = 0;
};

struct ThreadLocalData
{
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
    hkMemoryAllocator* context;
};

uint32_t hkMemHeapBufAlloc_signed_char(uint32_t* value)
{
    ThreadLocalData* tls = (ThreadLocalData*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* context = tls->context;

    uint32_t local = *value;
    uint32_t result = context->bufAlloc(&local);
    *value = local;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_signed_char

// @f4 0x14193c100  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_char_hkDataObjectToNative {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(uint32_t index);

struct hkMemoryAllocator
{
    virtual void unk00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual uint32_t bufAlloc(uint32_t* value) = 0;
};

struct ThreadLocalData
{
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
    hkMemoryAllocator* context;
};

uint32_t hkMemHeapBufAlloc_char_hkDataObjectToNative(uint32_t* value)
{
    ThreadLocalData* tls = (ThreadLocalData*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* context = tls->context;

    uint32_t local = *value;
    uint32_t result = context->bufAlloc(&local);
    *value = local;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_char_hkDataObjectToNative

// @f4 0x14193c140  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_unsigned_char {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(uint32_t index);

struct hkMemoryAllocator
{
    virtual void unk00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual uint32_t bufAlloc(uint32_t* value) = 0;
};

struct ThreadLocalData
{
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
    hkMemoryAllocator* context;
};

uint32_t hkMemHeapBufAlloc_unsigned_char(uint32_t* value)
{
    ThreadLocalData* tls = (ThreadLocalData*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* context = tls->context;

    uint32_t local = *value;
    uint32_t result = context->bufAlloc(&local);
    *value = local;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_unsigned_char

// @f4 0x14193c180  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_short {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* heap;
};

short* hkMemHeapBufAlloc_short(int& count)
{
    int size;
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int* sizePtr = &size;
    hkMemoryAllocator* heap = threadData->heap;
    size = count + count;
    void* result = heap->bufAlloc(sizePtr);
    count = size / 2;
    return (short*)result;
}
}   // namespace ns_hkMemHeapBufAlloc_short

// @f4 0x14193c1d0  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_unsigned_short {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* heap;
};

short* hkMemHeapBufAlloc_unsigned_short(int& count)
{
    int size;
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int* sizePtr = &size;
    hkMemoryAllocator* heap = threadData->heap;
    size = count + count;
    void* result = heap->bufAlloc(sizePtr);
    count = size / 2;
    return (short*)result;
}
}   // namespace ns_hkMemHeapBufAlloc_unsigned_short

// @f4 0x14193c220  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_int {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(uint32_t index);

struct Object
{
    int32_t count;
};

struct hkMemoryAllocator
{
    virtual void* unk00() = 0;
    virtual void* blockAlloc() = 0;
    virtual void* blockFree() = 0;
    virtual void* bufAlloc(int32_t& size) = 0;
};

struct ThreadStorage
{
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
    hkMemoryAllocator* allocator;
};

void* hkMemHeapBufAlloc_int(Object* buffer)
{
    ThreadStorage* storage = (ThreadStorage*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t byteSize;
    int32_t* sizePtr = &byteSize;
    hkMemoryAllocator* allocator = storage->allocator;
    *sizePtr = buffer->count * 4;
    void* memory = allocator->bufAlloc(byteSize);
    buffer->count = byteSize / 4;
    return memory;
}
}   // namespace ns_hkMemHeapBufAlloc_int

// @f4 0x14193c270  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_unsigned_int {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern int hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    void* m_unknown00;
    void* m_unknown08;
    int m_slabSize;
    char m_pad14[4];
    char* m_cur;
    char* m_end;
};


class hkThreadMemory
{
public:
    hkLifoAllocator m_stack;
    void* m_unknown28;
    void* m_unknown30;
    void* m_unknown38;
    void* m_unknown40;
    void* m_unknown48;
    void* m_unknown50;
    hkMemoryAllocator* m_heapAllocator;
};

template <typename T>
T* hkMemHeapBufAlloc(int& reqInOut);

// src: PC_PDB_2019 0x14193c270
template <>
unsigned int* hkMemHeapBufAlloc<unsigned int>(int& reqInOut)
{
    hkThreadMemory* threadMemory = (hkThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* allocator = threadMemory->m_heapAllocator;
    int numBytes = reqInOut * (int)sizeof(unsigned int);
    unsigned int* buffer = (unsigned int*)allocator->bufAlloc(numBytes);
    reqInOut = numBytes / (int)sizeof(unsigned int);
    return buffer;
}
}   // namespace ns_hkMemHeapBufAlloc_unsigned_int

// @f4 0x14193c2c0  Havok/common/base/memory/router/hkMemoryRouter.h:415
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)



// src: PC_PDB_2019 0x14193c2c0
template <typename T>
T* hkMemHeapBufAlloc(int& reqInOut);

template <>
float* hkMemHeapBufAlloc<float>(int& reqInOut)
{
    hkMemoryAllocator& heap = hkMemoryRouter::getInstance().heap();
    int numBytes = reqInOut * (int)sizeof(float);
    void* p = heap.bufAlloc(numBytes);
    reqInOut = numBytes / (int)sizeof(float);
    return (float*)p;
}

// @f4 0x14193c310  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_char_hkDataObjectToNative_2 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData {
    uint8_t unknown000[0x58];
    void* heap;
};

struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* size);
};

char** hkMemHeapBufAlloc_char_hkDataObjectToNative_2(int& reqInOut)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* allocator = (hkMemoryAllocator*)data->heap;
    int bytes = reqInOut << 3;
    void* block = allocator->bufAlloc(&bytes);
    reqInOut = bytes / 8;
    return (char**)block;
}
}   // namespace ns_hkMemHeapBufAlloc_char_hkDataObjectToNative_2

// @f4 0x14193c360  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_void {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData {
    uint8_t unknown000[0x58];
    void* heap;
};

struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* size);
};

char** hkMemHeapBufAlloc_void(int& reqInOut)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* allocator = (hkMemoryAllocator*)data->heap;
    int bytes = reqInOut << 3;
    void* block = allocator->bufAlloc(&bytes);
    reqInOut = bytes / 8;
    return (char**)block;
}
}   // namespace ns_hkMemHeapBufAlloc_void

// @f4 0x14193c3b0  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_hkVariant {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& size);
};

struct TlsData
{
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
    hkMemoryAllocator* allocator;
};

struct CountHolder
{
    int count;
};

void* hkMemHeapBufAlloc_hkVariant(CountHolder* holder)
{
    TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* allocator = tls->allocator;
    int size = holder->count * 16;
    void* result = allocator->bufAlloc(size);
    holder->count = size / 16;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkVariant

// @f4 0x14193c400  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_hkBool {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(uint32_t index);

struct hkMemoryAllocator
{
    virtual void unk00() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual uint32_t bufAlloc(uint32_t* value) = 0;
};

struct ThreadLocalData
{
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
    hkMemoryAllocator* context;
};

uint32_t hkMemHeapBufAlloc_hkBool(uint32_t* value)
{
    ThreadLocalData* tls = (ThreadLocalData*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* context = tls->context;

    uint32_t local = *value;
    uint32_t result = context->bufAlloc(&local);
    *value = local;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkBool

// @f4 0x14193c440  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_hkHalf {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* heap;
};

short* hkMemHeapBufAlloc_hkHalf(int& count)
{
    int size;
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int* sizePtr = &size;
    hkMemoryAllocator* heap = threadData->heap;
    size = count + count;
    void* result = heap->bufAlloc(sizePtr);
    count = size / 2;
    return (short*)result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkHalf

// @f4 0x14193c490  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_hkMatrix3f {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(uint32_t index);

struct hkMemoryAllocator
{
    virtual void* unk00();
    virtual void* blockAlloc();
    virtual void* blockFree();
    virtual void* bufAlloc(int* count);
};

struct ThreadLocalData
{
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
    hkMemoryAllocator* manager;
};

void* hkMemHeapBufAlloc_hkMatrix3f(int* value)
{
    void* tls = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadLocalData* data = static_cast<ThreadLocalData*>(tls);
    hkMemoryAllocator* __restrict manager = data->manager;
    int count = *value * 48;
    void* result = manager->bufAlloc(&count);
    *value = count / 48;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkMatrix3f

// @f4 0x14193c4f0  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_hkMatrix4f {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;


class hkMemoryAllocator
{
public:
    virtual void unknown000() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual hkMatrix4f* bufAlloc(int* bytes) = 0;
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* allocator;
};

hkMatrix4f* hkMemHeapBufAlloc_hkMatrix4f(int& reqInOut)
{
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes;
    int* size = &bytes;
    hkMemoryAllocator* allocator = threadData->allocator;
    bytes = reqInOut * 64;
    hkMatrix4f* result = allocator->bufAlloc(size);
    reqInOut = bytes / 64;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkMatrix4f

// @f4 0x14193c540  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_hkQsTransformf {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(uint32_t index);

struct hkMemoryAllocator
{
    virtual void* unk00();
    virtual void* blockAlloc();
    virtual void* blockFree();
    virtual void* bufAlloc(int* count);
};

struct ThreadLocalData
{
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
    hkMemoryAllocator* manager;
};

void* hkMemHeapBufAlloc_hkQsTransformf(int* value)
{
    void* tls = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadLocalData* data = static_cast<ThreadLocalData*>(tls);
    hkMemoryAllocator* __restrict manager = data->manager;
    int count = *value * 48;
    void* result = manager->bufAlloc(&count);
    *value = count / 48;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkQsTransformf

// @f4 0x14193c5a0  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_hkQuaternionf {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* Allocate(int& size);
};

struct TlsData
{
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
    hkMemoryAllocator* allocator;
};

struct CountHolder
{
    int count;
};

void* hkMemHeapBufAlloc_hkQuaternionf(CountHolder* holder)
{
    TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* allocator = tls->allocator;
    int size = holder->count * 16;
    void* result = allocator->Allocate(size);
    holder->count = size / 16;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkQuaternionf

// @f4 0x14193c5f0  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_hkRotationf {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (*imp_TlsGetValue)(uint32_t index);

struct hkMemoryAllocator
{
    virtual void* unk00();
    virtual void* blockAlloc();
    virtual void* blockFree();
    virtual void* bufAlloc(int* count);
};

struct ThreadLocalData
{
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
    hkMemoryAllocator* manager;
};

void* hkMemHeapBufAlloc_hkRotationf(int* value)
{
    void* tls = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadLocalData* data = static_cast<ThreadLocalData*>(tls);
    hkMemoryAllocator* __restrict manager = data->manager;
    int count = *value * 48;
    void* result = manager->bufAlloc(&count);
    *value = count / 48;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkRotationf

// @f4 0x14193c650  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_hkStringPtr {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData {
    uint8_t unknown000[0x58];
    void* heap;
};

struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* size);
};

char** hkMemHeapBufAlloc_hkStringPtr(int& reqInOut)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* allocator = (hkMemoryAllocator*)data->heap;
    int bytes = reqInOut << 3;
    void* block = allocator->bufAlloc(&bytes);
    reqInOut = bytes / 8;
    return (char**)block;
}
}   // namespace ns_hkMemHeapBufAlloc_hkStringPtr

// @f4 0x14193c6a0  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_hkTransformf {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;


class hkMemoryAllocator
{
public:
    virtual void unknown000() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual hkMatrix4f* bufAlloc(int* bytes) = 0;
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* allocator;
};

hkMatrix4f* hkMemHeapBufAlloc_hkTransformf(int& reqInOut)
{
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes;
    int* size = &bytes;
    hkMemoryAllocator* allocator = threadData->allocator;
    bytes = reqInOut * 64;
    hkMatrix4f* result = allocator->bufAlloc(size);
    reqInOut = bytes / 64;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkTransformf

// @f4 0x14193c6f0  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_hkVector4f {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* Allocate(int& size);
};

struct TlsData
{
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
    hkMemoryAllocator* allocator;
};

struct CountHolder
{
    int count;
};

void* hkMemHeapBufAlloc_hkVector4f(CountHolder* holder)
{
    TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* allocator = tls->allocator;
    int size = holder->count * 16;
    void* result = allocator->Allocate(size);
    holder->count = size / 16;
    return result;
}
}   // namespace ns_hkMemHeapBufAlloc_hkVector4f

// @f4 0x14193c740  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_int64 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData {
    uint8_t unknown000[0x58];
    void* heap;
};

struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* size);
};

char** hkMemHeapBufAlloc_int64(int& reqInOut)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* allocator = (hkMemoryAllocator*)data->heap;
    int bytes = reqInOut << 3;
    void* block = allocator->bufAlloc(&bytes);
    reqInOut = bytes / 8;
    return (char**)block;
}
}   // namespace ns_hkMemHeapBufAlloc_int64

// @f4 0x14193c790  Havok/common/base/memory/router/hkMemoryRouter.h:415
namespace ns_hkMemHeapBufAlloc_unsigned_int64 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData {
    uint8_t unknown000[0x58];
    void* heap;
};

struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* size);
};

char** hkMemHeapBufAlloc_unsigned_int64(int& reqInOut)
{
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* allocator = (hkMemoryAllocator*)data->heap;
    int bytes = reqInOut << 3;
    void* block = allocator->bufAlloc(&bytes);
    reqInOut = bytes / 8;
    return (char**)block;
}
}   // namespace ns_hkMemHeapBufAlloc_unsigned_int64

// @f4 0x14193c810  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkDataObjectToNative_Alloc_expandOne {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type


// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);


struct hkArrayBase {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f& hkArrayBase_hkDataObjectToNative_Alloc_expandOne(hkArrayBase* array, hkMemoryAllocator& alloc)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(alloc, array, sizeof(hkVector4f));
    }
    return array->m_data[array->m_size++];
}
}   // namespace ns_hkArrayBase_hkDataObjectToNative_Alloc_expandOne

// @f4 0x14193c860  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkDataObjectToNative_PointerInfo_expandOne {
struct PointerInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EntryArray
{
    PointerInfo* data;
    int32_t size;
    uint32_t flags;
};

void hkArrayUtil_reserveMore(void* lock, EntryArray* array, uint32_t itemSize);

PointerInfo* hkArrayBase_hkDataObjectToNative_PointerInfo_expandOne(EntryArray* array, void* alloc)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x20);

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hkDataObjectToNative_PointerInfo_expandOne

// @f4 0x14193c8b0  Havok/common/serialize/data/util/hkDataObjectToNative.h:88
namespace ns_hkDataObjectToNative_CopyInfoOut_addAlloc {
struct EntryArray;

struct Alloc
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct LocalEntryArray
{
    Alloc* data;
    int32_t size;
    uint32_t flags;
};

struct CopyInfoOut
{
    uint64_t unk00;
    uint64_t unk08;
    LocalEntryArray array;
    void addAlloc(void* ptr, int value);
};

extern uint8_t hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*, EntryArray*, uint32_t);

void CopyInfoOut::addAlloc(void* p, int value)
{
    LocalEntryArray* array = &this->array;

    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, reinterpret_cast<EntryArray*>(array), 0x10);

    Alloc* entry = array->data + array->size;
    array->size++;
    entry->unk00 = p;
    entry->unk08 = value;
}
}   // namespace ns_hkDataObjectToNative_CopyInfoOut_addAlloc

// @f4 0x14193c920  Havok/common/serialize/data/util/hkDataObjectToNative.h:64
namespace ns_hkDataObjectToNative_CopyInfoOut_addPointer {
// Reflected-data types from the Havok serialization runtime, laid out as in the game
// (src: PDB 1.10.155, Havok 2013 hkDataObject.h / hkDataObjectImpl.h / hkArray).

typedef unsigned int hkUint32;
typedef hkUint32 hkBool32;


class hkDataObject
{
public:
    typedef hkDataObject_Handle Handle;

    Handle getHandle() const
    {
        Handle h = {0, 0};
        return m_impl ? m_impl->getHandle() : h;
    }

private:
    hkDataObjectImpl* m_impl;
};


class hkMemoryAllocator
{
};

extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::Allocator::s_alloc  // src: PDB 1.10.155




class hkDataObjectToNative
{
public:
    struct PointerInfo
    {
        hkDataObject::Handle m_handle;
        void* m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };

    struct Alloc
    {
        void* m_addr;
        int m_size;

        void set(void* addr, int size)
        {
            m_addr = addr;
            m_size = size;
        }
    };

    struct CopyInfoOut
    {
        void addPointer(const hkDataObject& obj, void* addr, hkBool32 isOwning);

        hkArray<PointerInfo> pointersOut;
        hkArray<Alloc> allocs;
    };
};

void hkDataObjectToNative::CopyInfoOut::addPointer(const hkDataObject& obj, void* addr, hkBool32 isOwning)  // src: PC_PDB_2019 0x14193c920
{
    hkDataObject::Handle handle = obj.getHandle();
    if (handle.p0 || handle.p1)
    {
        PointerInfo& info = pointersOut.expandOne();
        info.m_handle = handle;
        info.m_addr = addr;
        info.m_isOwning = isOwning;
        info.m_isVariant = false;
    }
}
}   // namespace ns_hkDataObjectToNative_CopyInfoOut_addPointer

// @f4 0x14193c9f0  Havok/common/serialize/data/util/hkDataObjectToNative.h:76
namespace ns_hkDataObjectToNative_CopyInfoOut_addVariant {
struct hkVariant;
struct Object;

extern unsigned char hkContainerTempAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);


struct hkDataObjectImpl
{
    virtual void vf0();
    virtual hkDataObject_Handle getVariant();
};

struct hkDataObject
{
    hkDataObjectImpl* m_impl;
};

struct PointerInfo
{
    hkDataObject_Handle var;
    void* addr;
    hkBool isVariant;
    hkBool isOwning;
};

struct CopyInfoOut
{
    PointerInfo* m_data;
    int m_size;
    int m_capacityAndFlags;

    void addVariant(const hkDataObject& obj, hkVariant* addr, unsigned int isOwning);
};

void CopyInfoOut::addVariant(const hkDataObject& obj, hkVariant* addr, unsigned int isOwning)
{
    hkDataObject_Handle v = { 0, 0 };
    hkDataObject_Handle res = (obj.m_impl != 0) ? obj.m_impl->getVariant() : v;
    if (res.p0 != 0 || res.p1 != 0)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
        {
            hkArrayUtil_reserveMore(hkContainerTempAllocator_s_alloc, (Object*)this, 0x20);
        }
        PointerInfo& info = m_data[m_size++];
        info.var = res;
        info.addr = addr;
        info.isOwning = (isOwning != 0);
        info.isVariant = true;
    }
}
}   // namespace ns_hkDataObjectToNative_CopyInfoOut_addVariant

// @f4 0x14193cc10  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkDataObjectToNative_Alloc_hkContainerTempAllocator_expandOne {
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;


struct hkDataObjectToNative
{
    struct Alloc
    {
        void* m_addr;
        int m_size;
    };
};

template <typename T, typename A>
class hkArray
{
public:
    T& expandOne();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x14193cc10
template <>
hkDataObjectToNative::Alloc& hkArray<hkDataObjectToNative::Alloc, hkContainerTempAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(*(hkMemoryAllocator*)&hkContainerTempAllocator_s_alloc, this, sizeof(hkDataObjectToNative::Alloc));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkDataObjectToNative_Alloc_hkContainerTempAllocator_expandOne

// @f4 0x14193cc60  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkDataObjectToNative {
struct EntryArray;

struct PointerInfo
{
    uint64_t m_handle_p0;
    uint64_t m_handle_p1;
    uint64_t m_addr;
    uint64_t unk18;
};

struct LocalEntryArray
{
    PointerInfo* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,EntryArray*,uint32_t);

PointerInfo* hkArray_expandOne_hkDataObjectToNative(LocalEntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, (EntryArray*)array, 0x20);

    return array->data + array->size++;
}
}   // namespace ns_hkArray_expandOne_hkDataObjectToNative

// @f4 0x14193cce0  Havok/common/serialize/data/hkDataObject.inl:297
namespace ns_hkDataObject_Value_isSet {
struct hkDataObject_Value;
struct hkDataObjectImpl;

struct hkDataObject_Value
{
    hkDataObjectImpl* m_impl; // +0x0
    void* m_handle; // +0x8
    int isSet();
};

struct hkDataObjectImpl
{
    virtual void vf0();
    virtual void getHandle();
    virtual void getClass();
    virtual void accessByName();
    virtual void hasMember();
    virtual void getMemberIterator();
    virtual void isValid();
    virtual void getNextMember();
    virtual void getMemberName();
    virtual void getMemberValue();
    virtual void asArray();
    virtual void asString();
    virtual void asInt();
    virtual void asObject();
    virtual void asVec();
    virtual void asReal();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void getMemberInfo();
    virtual int isSet(void*);
};


int hkDataObject_Value::isSet()
{
    if (m_impl != 0)
    {
        if (m_impl->isSet(m_handle) != 0)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkDataObject_Value_isSet
