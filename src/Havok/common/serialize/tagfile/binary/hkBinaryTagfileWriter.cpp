// Functions of Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "shared/ByteBuffer.h"
#include "shared/HashSlot.h"
#include "shared/ValueBuffer.h"
#include "shared/hkDataObject_Handle.h"
#include "shared/hkStringMapOperations.h"
#include "types/hkDataObjectImpl.h"
#include "types/hkDataClassImpl.h"

// @f4 0x1417e81b0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:1158
namespace ns_hkBinaryTagfileWriter_save {
typedef void (*Callback1V)(uint64_t);
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern void Writer_ctor(uint64_t, uint64_t, uint64_t, uint64_t);
extern void Writer_dtor(uint64_t);
extern void Writer_writeObjectTree(uint64_t, uint64_t, uint64_t);

uint32_t * hkBinaryTagfileWriter_save(uint64_t argument1,uint32_t *argument2,uint64_t obj,int64_t *stream, uint64_t userListener,uint64_t options)
{
  char *value1;
  uint8_t buffer10 [8];
  uint8_t writer [192];

  Writer_ctor((uint64_t)(writer), (uint64_t)(stream), (uint64_t)(userListener), (uint64_t)(options));
  Writer_writeObjectTree((uint64_t)(writer), (uint64_t)(buffer10), (uint64_t)(obj));
  ((Callback1V)(*(uint64_t *)(*stream + 0x30)))((uint64_t)(stream));
  value1 = (char *)((Callback2R)(*(uint64_t *)(*stream + 0x20)))((uint64_t)(stream), (uint64_t)(buffer10));
  *argument2 = (uint32_t)(*value1 == '\0');
  Writer_dtor((uint64_t)(writer));
  return argument2;
}
}   // namespace ns_hkBinaryTagfileWriter_save

// @f4 0x1417e86a0  Havok/common/base/container/pointermap/hkMap.h:215
namespace ns_hkMap_ctor_hkDataObject_Handle_Writer_HandleOps_hkBinaryTagfileWriter {
extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_reserve(void* self, const char* name, uint32_t length);

struct State
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State* hkMap_ctor_hkDataObject_Handle_Writer_HandleOps_hkBinaryTagfileWriter(State* self, uint32_t nelem)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (nelem != 0)
        hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_reserve(self, &hkContainerHeapAllocator_s_alloc, nelem);

    return self;
}
}   // namespace ns_hkMap_ctor_hkDataObject_Handle_Writer_HandleOps_hkBinaryTagfileWriter

// @f4 0x1417e86e0  Havok/common/base/container/pointermap/hkMap.h:220
namespace ns_hkMap_ctor_hkDataObject_Handle_Writer_HandleOps_hkBinaryTagfileWriter_2 {
void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_ctor(void*);

void* hkMap_ctor_hkDataObject_Handle_Writer_HandleOps_hkBinaryTagfileWriter_2(void* apArg1)
{
    hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_ctor(apArg1);
    return apArg1;
}
}   // namespace ns_hkMap_ctor_hkDataObject_Handle_Writer_HandleOps_hkBinaryTagfileWriter_2

// @f4 0x1417e8720  Havok/common/base/container/pointermap/hkMap.cxx:33
void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_init(void*);

void* hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_ctor(void* apArg1)
{
    hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_init(apArg1);
    return apArg1;
}

// @f4 0x1417e8a70  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataObject_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417e8a70)


extern "C" void* hkContainerTempAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkDataObject_hkContainerTempAllocator_dtor

// @f4 0x1417e8ad0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_Writer_ObjectDetails_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417e8ad0)


extern "C" void* hkContainerTempAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_Writer_ObjectDetails_hkContainerTempAllocator_dtor

// @f4 0x1417e8b30  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_Writer_TodoItem_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417e8b30)


extern "C" void* hkContainerTempAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_Writer_TodoItem_hkContainerTempAllocator_dtor

// @f4 0x1417e8cd0
namespace ns_Writer_MemberWriteFlags_dtor {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

void Writer_MemberWriteFlags_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_Writer_MemberWriteFlags_dtor

// @f4 0x1417e8d30  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:125
namespace ns_Writer_dtor {
struct Allocator
{
    virtual void vf0() {}
    virtual void vf1() {}
    virtual void vf2() {}
    virtual void vf3() {}
    virtual void Free(void*, int) {}
};

extern "C" void* hkContainerTempAllocator_s_alloc;
extern "C" void* hkContainerHeapAllocator_s_alloc;
extern "C" void hkOArchive_dtor(void*);
extern "C" void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
extern "C" void Writer_ListenerCache_dtor(void*);
extern "C" void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clearAndDeallocate(void*, void*);


struct Elem24
{
    uint8_t pad[0x18];
};

struct Writer
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x17];
    unsigned char m38;
    uint8_t pad39[0x1f];
    unsigned char m58;
    uint8_t pad59[0xf];
    hkArray<uint8_t> m68;
    hkArray<Elem24> m78;
    unsigned char m88;
};

void Writer_dtor(Writer* apArg1)
{
    Writer_ListenerCache_dtor(&apArg1->m88);
    apArg1->m78.~hkArray();
    apArg1->m68.~hkArray();
    hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clearAndDeallocate(&apArg1->m58, &hkContainerHeapAllocator_s_alloc);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m38);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m20);
    hkOArchive_dtor(apArg1);
}
}   // namespace ns_Writer_dtor

// @f4 0x1417e8e00  Havok/common/base/container/pointermap/hkMap.h:208
namespace ns_hkMap_operator_new_Writer {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




void* hkMap_operator_new_Writer()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMap_operator_new_Writer

// @f4 0x1417e8e40  Havok/common/base/container/pointermap/hkMap.h:57
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_operator_new {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




void* hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_operator_new

// @f4 0x1417e8e80  Havok/common/serialize/data/hkDataObject.h:111
namespace ns_hkDataObject_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkDataObject_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(8));
  return;
}
}   // namespace ns_hkDataObject_operator_new

// @f4 0x1417e8ec0  Havok/common/base/container/pointermap/hkMap.h:208
namespace ns_hkMap_operator_delete_Writer {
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

void hkMap_operator_delete_Writer(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMap_operator_delete_Writer

// @f4 0x1417e8f10  Havok/common/base/container/pointermap/hkMap.h:57
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_operator_delete {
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

void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_operator_delete

// @f4 0x1417e8f50  Havok/common/serialize/data/hkDataObject.h:111
namespace ns_hkDataObject_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkDataObject_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkDataObject_operator_delete

// @f4 0x1417e8f90  Havok/common/serialize/data/hkDataObject.inl:117
namespace ns_hkDataObject_operator_eq {
inline bool operator==(const hkDataObject_Handle& a, const hkDataObject_Handle& b)
{
    return b.p0 == a.p0 && b.p1 == a.p1;
}


class hkDataObject
{
public:
    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }

    bool operator==(const hkDataObject& o);

    bool operator!=(const hkDataObject& o);

    hkDataObjectImpl* m_impl;
};

// src: PC_PDB_2019 0x1417e8f90
bool hkDataObject::operator==(const hkDataObject& o)
{
    hkDataObject_Handle h = getHandle();
    return o.getHandle() == h;
}
}   // namespace ns_hkDataObject_operator_eq

// @f4 0x1417e9040  Havok/common/serialize/data/hkDataObject.inl:124
namespace ns_hkDataObject_operator_ne {
inline bool operator==(const hkDataObject_Handle& a, const hkDataObject_Handle& b)
{
    return b.p0 == a.p0 && b.p1 == a.p1;
}


class hkDataObject
{
public:
    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }

    bool operator==(const hkDataObject& o)
    {
        return getHandle() == o.getHandle();
    }

    bool operator!=(const hkDataObject& o);

    hkDataObjectImpl* m_impl;
};

// src: PC_PDB_2019 0x1417e9040
bool hkDataObject::operator!=(const hkDataObject& o)
{
    return !(o.getHandle() == getHandle());
}
}   // namespace ns_hkDataObject_operator_ne

// @f4 0x1417e9120
namespace ns_hkDataObject_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)



class hkDataObjectImpl
{
public:
    virtual ~hkDataObjectImpl() throw() {}

    void removeReference() throw()
    {
        m_refFlags--;
        if (--m_refCount == 0)
            delete this;
    }

    uint16_t m_refFlags;    // 0x08
    uint16_t pad0a;
    int m_refCount;         // 0x0c
};

class hkDataObject
{
public:
    ~hkDataObject() throw()
    {
        if (m_impl)
            m_impl->removeReference();
    }

    void operator delete(void* p, size_t nbytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    // src: PC_PDB_2019 0x1417e9120
    void* hkDataObject_scalar_deleting_dtor(uint32_t flags);

    hkDataObjectImpl* m_impl;   // 0x00
};

void* hkDataObject::hkDataObject_scalar_deleting_dtor(uint32_t flags)
{
    this->hkDataObject::~hkDataObject();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkDataObject_scalar_deleting_dtor

// @f4 0x1417e91d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataObject_clearAndDeallocate_hkBinaryTagfileWriter {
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

void hkArrayBase_hkDataObject_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkDataObject_clearAndDeallocate_hkBinaryTagfileWriter

// @f4 0x1417e9230  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_Writer_ObjectDetails_clearAndDeallocate {
// src: PC_PDB_2019 0x1417e9230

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
}   // namespace ns_hkArrayBase_Writer_ObjectDetails_clearAndDeallocate

// @f4 0x1417e9280  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_Writer_TodoItem_clearAndDeallocate {
// src: PC_PDB_2019 0x1417e9280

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
}   // namespace ns_hkArrayBase_Writer_TodoItem_clearAndDeallocate

// @f4 0x1417e92d0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkDataObject_expandOne_hkBinaryTagfileWriter {
// src: PC_PDB_2019 0x1417e92d0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417e92d0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed>;
}   // namespace ns_hkArrayBase_hkDataObject_expandOne_hkBinaryTagfileWriter

// @f4 0x1417e9320  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_Writer_ObjectDetails_expandOne {
// src: PC_PDB_2019 0x1417e9320
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed
{
	char m_pad[24];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417e9320
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed>;
}   // namespace ns_hkArrayBase_Writer_ObjectDetails_expandOne

// @f4 0x1417e9370  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_Writer_TodoItem_expandOne {
// src: PC_PDB_2019 0x1417e9370
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed
{
	char m_pad[24];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417e9370
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed>;
}   // namespace ns_hkArrayBase_Writer_TodoItem_expandOne

// @f4 0x1417e93c0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_Writer_ObjectDetails_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArrayBase_Writer_ObjectDetails_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, alloc, (LocalHashTable*)table, n, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_Writer_ObjectDetails_reserve

// @f4 0x1417e9410  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_Writer_TodoItem_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*, void*, LocalHashTable*, int, int);

HashSlot* hkArrayBase_Writer_TodoItem_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(reinterpret_cast<LocalHashSlot*>(slot), alloc, reinterpret_cast<LocalHashTable*>(table), n, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_Writer_TodoItem_reserve

// @f4 0x1417e9e40  Havok/common/serialize/data/hkDataObject.inl:407
namespace ns_hkDataArray_Value_asObject {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * hkDataArray_Value_asObject(uint64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0xa8)))((uint64_t)((int64_t *)*argument1), (uint64_t)(*(uint32_t *)(argument1 + 1)));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace ns_hkDataArray_Value_asObject

// @f4 0x1417e9e70  Havok/common/serialize/data/hkDataObject.inl:233
namespace ns_hkDataObject_Value_asObject {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

int64_t * hkDataObject_Value_asObject(uint64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*(int64_t *)*argument1 + 0x68)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument1[1]));
  *argument2 = value1;
  if (value1 != 0) {
    *(short *)(value1 + 8) = *(short *)(value1 + 8) + 1;
    *(int *)(value1 + 0xc) = *(int *)(value1 + 0xc) + 1;
  }
  return argument2;
}
}   // namespace ns_hkDataObject_Value_asObject

// @f4 0x1417ea1a0  Havok/common/base/container/pointermap/hkMap.cxx:56
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clear {
void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clear(int64_t *self)
{
  int value1;
  int64_t index;
  int64_t value3;

  value1 = *(int *)((int64_t)self + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    index = 0;
    do {
      *(uint64_t *)(index + *self) = 0xffffffffffffffff;
      value3 = value3 + -1;
      index = index + 0x18;
    } while (value3 != 0);
  }
  *(uint32_t *)(self + 1) = *(uint32_t *)(self + 1) & 0x80000000;
  return;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clear

// @f4 0x1417ea1d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkDataObject_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417ea1d0)


extern "C" void* hkContainerTempAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkDataObject_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1417ea230  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_Writer_ObjectDetails_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417ea230)


extern "C" void* hkContainerTempAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_Writer_ObjectDetails_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1417ea290  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_Writer_TodoItem_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1417ea290)


extern "C" void* hkContainerTempAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_Writer_TodoItem_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1417ea2f0  Havok/common/base/container/pointermap/hkMap.cxx:67
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clearAndDeallocate {
struct Object;
struct Entry;

struct Object
{
    uint64_t unknown000;
    uint32_t unknown008;
    int unknown00c;
};

struct Entry
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(uint64_t, int);
};

void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clear();

void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clearAndDeallocate(Object* object, Entry* alloc)
{
    hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clear();
    if ((object->unknown008 & 0x80000000) == 0)
    {
        alloc->unknown010(object->unknown000, (object->unknown00c + 1) * 0x18);
    }
    object->unknown00c = 0xffffffff;
    object->unknown000 = 0;
    object->unknown008 = 0;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_clearAndDeallocate

// @f4 0x1417ea370  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_expandBy {
extern unsigned char hkContainerTempAllocator_s_alloc[];

extern "C" void hkArrayUtil_reserve(int* result, void* alloc, void* data, int newCapacity, int elemSize);


template <typename T, typename ALLOC>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* expandBy(int n);
};

unsigned char* hkArray<unsigned char, hkContainerTempAllocator>::expandBy(int n) // src: PC_PDB_2019 0x1417ea370
{
    int m_size = this->m_size;
    int newCapacity = m_size + n;
    int capacity = this->m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < newCapacity)
    {
        int doubled = 2 * capacity;
        if (newCapacity < doubled)
            newCapacity = doubled;
        int result;
        hkArrayUtil_reserve(&result, hkContainerTempAllocator_s_alloc, (void*)&this->m_data, newCapacity, 1);
    }
    this->m_size += n;
    return &this->m_data[m_size];
}
}   // namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_expandBy

// @f4 0x1417ea3e0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkDataObject_hkContainerTempAllocator_expandOne {
struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerTempAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray* array, uint32_t itemSize);

uint64_t* hkArray_hkDataObject_hkContainerTempAllocator_expandOne(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_hkDataObject_hkContainerTempAllocator_expandOne

// @f4 0x1417ea430  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_Writer_ObjectDetails_hkContainerTempAllocator_expandOne {
// Havok's container allocator interface (only passed through here).
struct hkMemoryAllocator;

// hkArrayUtil::_reserveMore: grows an array's storage by one step.
void hkArrayUtil_reserveMore(hkMemoryAllocator* a_allocator, void* a_array, int a_elementSize);

// The allocator used by this Havok container.
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// A 24-byte element appended by expandOne.
struct ObjectDetails
{
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
};

// Havok's dynamic array.
struct ObjectDetailsArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    ObjectDetails* hkArray_Writer_ObjectDetails_hkContainerTempAllocator_expandOne();

    ObjectDetails* m_data;  // 00
    int m_size;                       // 08
    int m_capacityAndFlags;           // 0C
};

// src: PC_PDB_2019 0x1417ea430
ObjectDetails* ObjectDetailsArray::hkArray_Writer_ObjectDetails_hkContainerTempAllocator_expandOne()
{
    if (m_size == getCapacity()) {
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, this, sizeof(ObjectDetails));
    }
    ObjectDetails& result = m_data[m_size++];
    return &result;
}
}   // namespace ns_hkArray_Writer_ObjectDetails_hkContainerTempAllocator_expandOne

// @f4 0x1417ea480  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_Writer_TodoItem_hkContainerTempAllocator_expandOne {
// Havok's container allocator interface (only passed through here).
struct hkMemoryAllocator;

// hkArrayUtil::_reserveMore: grows an array's storage by one step.
void hkArrayUtil_reserveMore(hkMemoryAllocator* a_allocator, void* a_array, int a_elementSize);

// The allocator used by this Havok container.
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// A 24-byte element appended by expandOne.
struct TodoItem
{
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
};

// Havok's dynamic array.
struct TodoItemArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    TodoItem* hkArray_Writer_TodoItem_hkContainerTempAllocator_expandOne();

    TodoItem* m_data;  // 00
    int m_size;                  // 08
    int m_capacityAndFlags;      // 0C
};

// src: PC_PDB_2019 0x1417ea480
TodoItem* TodoItemArray::hkArray_Writer_TodoItem_hkContainerTempAllocator_expandOne()
{
    if (m_size == getCapacity()) {
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, this, sizeof(TodoItem));
    }
    TodoItem& result = m_data[m_size++];
    return &result;
}
}   // namespace ns_hkArray_Writer_TodoItem_hkContainerTempAllocator_expandOne

// @f4 0x1417ea4d0  Havok/common/base/container/pointermap/hkMap.cxx:149
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findKey {
struct Pair {
    hkDataObject_Handle key;
    int value;
};

struct Dummy { };

struct hkMapBase {
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;

    Dummy* findKey(hkDataObject_Handle key) const;
};

Dummy* hkMapBase::findKey(hkDataObject_Handle key) const
{
    int mod = m_hashMod;
    if (mod > 0) {
        unsigned __int64 h = (unsigned __int64)key.p0 >> 4;
        unsigned int idx = (unsigned int)(h * 0x9e3779b1ULL) & (unsigned int)mod;
        while (m_elem[idx].key.p0 != (void*)-1) {
            Pair* elem = &m_elem[idx];
            if (elem->key.p0 == key.p0 && elem->key.p1 == key.p1)
                return (Dummy*)(unsigned __int64)idx;
            idx = (idx + 1) & (unsigned int)mod;
        }
    }
    return (Dummy*)(__int64)(mod + 1);
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findKey

// @f4 0x1417ea530  Havok/common/base/container/pointermap/hkMap.h:248
namespace ns_hkMap_findOrInsertKey_Writer {

// The shared object the map inserts through (the shared symbols do not name it).
class MapGlobal
{
public:
    unsigned char Data[8];
};

extern MapGlobal hkContainerHeapAllocator_s_alloc;

// The storage every map type shares; the insert does the actual work.
class MapBase
{
public:
    void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findOrInsertKey(MapGlobal& global, hkDataObject_Handle key, int value);
};

// A map of one key type.
class Map : public MapBase
{
public:
    void hkMap_findOrInsertKey_Writer(hkDataObject_Handle key, int value);
};

// src: PC_PDB_2019 0x1417ea530

// src: PC_PDB_2019 0x1417ea530
void Map::hkMap_findOrInsertKey_Writer(hkDataObject_Handle key, int def)
{
    hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findOrInsertKey(hkContainerHeapAllocator_s_alloc, key, def);
}
}   // namespace ns_hkMap_findOrInsertKey_Writer

// @f4 0x1417ea560  Havok/common/base/container/pointermap/hkMap.cxx:167
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findOrInsertKey {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

// hkMapBase::resizeTable returns an hkResult through a hidden pointer; only its slot address is modelled here.
struct ResultSlot
{
    hkUint32 m_enum;
};

extern "C" void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_resizeTable(void* self, ResultSlot* pResult, hkMemoryAllocator& alloc, int newcap);


template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

// hkMapBase<KEY, VAL, OPS> (the shared header's type, spelled with a unit-local name so this unit defines only
// the target).  src: Havok hkMapBase
template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class MapBase
{
public:
    struct Entry
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x1417ea560
    Iterator findOrInsertKey(hkMemoryAllocator& alloc, KEY key, VAL def)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                ResultSlot result;
                hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_resizeTable(this, &result, alloc, m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); true; i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                return reinterpret_cast<Iterator>(hkUlong(i));
            }
            if (!OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }

        m_elem[i].key = key;
        m_elem[i].val = def;
        m_numElems++;
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Entry* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template MapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::Iterator
MapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::findOrInsertKey(
    hkMemoryAllocator& alloc, hkDataObject_Handle key, int def);
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findOrInsertKey

// @f4 0x1417ea620  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:390
namespace ns_Writer_MemberWriteFlags_fromBytes {
namespace
{
    struct Writer
    {
        struct MemberWriteFlags
        {
            void fromBytes(const unsigned char* inb, int numBytes);

            hkArray<hkUint8>::Temp m_flags;
        };
    };
}

// src: PC_PDB_2019 0x1417ea620
void Writer::MemberWriteFlags::fromBytes(const unsigned char* inb, int numBytes)
{
    int oldSize = m_flags.getSize();
    m_flags.setSize((oldSize + 7) & ~7, 0);
    int flagIndex = 0;
    for (int byteIndex = 0; byteIndex < numBytes; ++byteIndex)
    {
        unsigned char bits = inb[byteIndex];
        for (int bit = 0; bit < 8; ++bit)
        {
            m_flags[flagIndex++] = bits & 1;
            bits >>= 1;
        }
    }
    m_flags.setSize(oldSize);
}
}   // namespace ns_Writer_MemberWriteFlags_fromBytes

// @f4 0x1417ea810  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:1098
namespace ns_Writer_ListenerCache_getCachedDataObject {
struct Key {
    __m128 value;
};

struct hkDataObjectImpl {
    virtual void unk00() = 0;
    virtual Key* getHandle(Key* out) = 0;
    uint16_t weakRefCount;
    uint32_t m_count;
};

struct Object {
    hkDataObjectImpl* object;
};

struct Container {
    void* unk00;
    uint8_t getHandle[0x10];
    Object** valueArray;
};

int32_t hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(void* table, Key* key, int32_t start);

hkDataObjectImpl** Writer_ListenerCache_getCachedDataObject(Container* container, hkDataObjectImpl** out, hkDataObjectImpl** defaultHolder)
{
    hkDataObjectImpl* result;
    if (container->unk00 == 0 || *defaultHolder == 0)
        goto fallback;
    {
        Key key;
        Key* keyPtr = (*defaultHolder)->getHandle(&key);
        key.value = _mm_loadu_ps(reinterpret_cast<const float*>(keyPtr));
        int32_t index = hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(&container->getHandle, &key, -1);
        if (index == -1)
            goto fallback;
        result = container->valueArray[index]->object;
    }
    goto store;
fallback:
    result = *defaultHolder;
store:
    *out = result;
    if (result != 0)
    {
        ++result->weakRefCount;
        ++result->m_count;
    }
    return out;
}
}   // namespace ns_Writer_ListenerCache_getCachedDataObject

// @f4 0x1417ea9a0  Havok/common/serialize/data/hkDataObject.inl:175
namespace ns_hkDataObject_getMemberValue {
struct hkDataObject;
struct hkDataObjectImpl;

struct hkDataObject
{
    hkDataObjectImpl* m_impl; // +0x0
    void* getMemberValue(void* apArg2);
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
    virtual void getMemberValue(void*);
};


void* hkDataObject::getMemberValue(void* apArg2)
{
    m_impl->getMemberValue(apArg2);
    return apArg2;
}
}   // namespace ns_hkDataObject_getMemberValue

// @f4 0x1417eaac0  Havok/common/base/container/pointermap/hkMap.cxx:212
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault {
struct HandleMapPair
{
    hkDataObject_Handle key;
    int value;
};

class HandleMap
{
public:
    int hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(hkDataObject_Handle key, int def) const;

    HandleMapPair* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline bool IsEmpty(const hkDataObject_Handle& k) { return k.p0 == (void*)-1; }
static inline bool Equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b) { return a.p0 == b.p0 && a.p1 == b.p1; }
int HandleMap::hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(hkDataObject_Handle key, int def) const
{
    int mask = m_hashMod;
    if (mask > 0)
    {
        uint32_t i = (((uint32_t)((uint64_t)key.p0 >> 4)) * 0x9e3779b1u) & mask;
        while (!IsEmpty(m_elem[i].key))
        {
            if (Equal(m_elem[i].key, key))
                return m_elem[i].value;
            i = (i + 1) & mask;
        }
    }
    return def;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault

// @f4 0x1417eab50  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:215
namespace ns_Writer_getWrittenClassId {
struct hkDataClassImpl
{
    virtual void unk00();
    virtual void getWorld();
    virtual long long getName();
};

struct Writer
{
    char unk00[0x38];
    long long unk38;
    long long getWrittenClassId(hkDataClassImpl** source);
};

long long hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(long long* slot, long long key, long long notFound);

long long Writer::getWrittenClassId(hkDataClassImpl** klass)
{
    hkDataClassImpl* provider = *klass;
    if (provider == 0)
        return 0;

    long long key = provider->getName();
    return hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&unk38, key, -1);
}
}   // namespace ns_Writer_getWrittenClassId

// @f4 0x1417eab90  Havok/common/base/container/pointermap/hkMap.h:125

// hkMapBase<hkDataObject_Handle, int, Writer::HandleOps> from the packfile writer; its operations class lives in an
// anonymous namespace, so the members keep their placeholder names.
class HandleIndexMap {
public:
    struct Pair {
        hkDataObject_Handle key;
        int val;
    };

    int hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findKey(hkDataObject_Handle key) const;
    hkBool hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_hasKey(hkDataObject_Handle key) const;

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1417eab90 (hkMapBase<...>::hasKey)
hkBool HandleIndexMap::hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_hasKey(hkDataObject_Handle key) const {
    return hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findKey(key) <= m_hashMod;
}

// @f4 0x1417eabe0  Havok/common/base/container/pointermap/hkMap.cxx:39
// One entry of the map: an object handle and the value stored with it.
struct hkMapPair
{
    uint64_t key;
    uint64_t value;
    uint64_t reserved;
};

class hkWriterMap
{
public:
    void init(void* ptr, int sizeInBytes);

    hkMapPair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1417eabe0
void hkWriterMap::init(void* ptr, int sizeInBytes)
{
    m_numElems = (int)0x80000000u;

    int numElems = (int)((unsigned)sizeInBytes / sizeof(hkMapPair));
    m_elem = (hkMapPair*)ptr;
    m_hashMod = numElems - 1;

    for (int i = 0; i < numElems; ++i)
        m_elem[i].key = 0xFFFFFFFFFFFFFFFF;
}

// @f4 0x1417eac40  Havok/common/base/container/pointermap/hkMap.h:237
namespace ns_hkMap_insert_Writer {
// The interface of a Havok memory allocator.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// hkMapBase<hkDataObject_Handle,int,Writer::HandleOps>::insert(hkMemoryAllocator&, key, val)
unsigned int hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert(void* map, hkMemoryAllocator& alloc, hkDataObject_Handle key, int val);

// src: PC_PDB_2019 0x1417eac40
// hkMap<hkDataObject_Handle,int,Writer::HandleOps,hkContainerHeapAllocator>::insert:
// inserts through the map base with the container heap allocator.
unsigned int hkMap_insert_Writer(void* map, hkDataObject_Handle key, int val)
{
    return hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert(map, hkContainerHeapAllocator_s_alloc, key, val);
}
}   // namespace ns_hkMap_insert_Writer

// @f4 0x1417eac70  Havok/common/base/container/pointermap/hkMap.cxx:87
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert {


namespace {
struct Writer { struct HandleOps {}; };
}

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V value;
    };
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

protected:
    hkResult hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_resizeTable(hkMemoryAllocator& alloc, int numElems);

public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline bool IsEmpty(const hkDataObject_Handle& k) { return k.p0 == (void*)-1; }
static inline bool Equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b) { return a.p0 == b.p0 && a.p1 == b.p1; }

// src: PC_PDB_2019 0x1417eac70
template <>
unsigned int hkMapBase<hkDataObject_Handle, int, Writer::HandleOps>::insert(hkMemoryAllocator& alloc, hkDataObject_Handle key, int val)
{
    if (((m_numElems & 0x7fffffff) * 2) > m_hashMod)
        hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_resizeTable(alloc, m_hashMod * 2 + 2);
    uint32_t i = (((uint32_t)((uint64_t)key.p0 >> 4)) * 0x9e3779b1u) & m_hashMod;
    unsigned int isNew = 1;
    while (!IsEmpty(m_elem[i].key))
    {
        if (Equal(m_elem[i].key, key))
        {
            isNew = 0;
            break;
        }
        i = (i + 1) & m_hashMod;
    }
    m_numElems += isNew;
    m_elem[i].key = key;
    m_elem[i].value = val;
    return isNew;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert

// @f4 0x1417ead60  Havok/common/base/container/pointermap/hkMap.cxx:371
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_isOk {
struct hkPair
{
    unsigned __int64 m_key;
    unsigned __int64 m_value;
    unsigned __int64 m_other;
};

struct hkMap
{
    hkPair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1417ead60
void* hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_isOk(const hkMap* self, unsigned char* valid)
{
    unsigned char* out = valid;
    int mod = self->m_hashMod;
    if (mod >= 0)
    {
        unsigned __int64* table = (unsigned __int64*)self->m_elem;
        hkPair* pairs = self->m_elem;
        unsigned __int64 left = (unsigned __int64)mod + 1;
        do
        {
            unsigned __int64 key = pairs->m_key;
            if (key != (unsigned __int64)-1)
            {
                unsigned int slot = (unsigned int)(key >> 4) * 0x9e3779b1u & (unsigned int)mod;
                for (;;)
                {
                    unsigned __int64 idx = (unsigned __int64)slot * 3;
                    if (table[idx] == key && table[idx + 1] == pairs->m_value)
                        break;
                    slot = (slot + 1) & (unsigned int)mod;
                }
            }
            ++pairs;
        } while (--left != 0);
        *out = 1;
        return out;
    }
    *valid = 1;
    return out;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_isOk

// @f4 0x1417eae10  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:461
class hkTypeManager {
public:
    enum SubType { SUB_TYPE_POINTER = 6 };
    struct Type {
        Type* findTerminal();
        SubType m_subType;
        Type* m_parent;
        uint64_t m_extra;
    };
};

// (anonymous namespace)::Writer::mayContainPointers(hkTypeManager::Type* t)
unsigned int Writer_mayContainPointers(void* apWriter, hkTypeManager::Type* t) {
    return t->findTerminal()->m_subType == hkTypeManager::SUB_TYPE_POINTER;
}

// @f4 0x1417eae50  Havok/common/base/container/pointermap/hkMap.cxx:304
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_hkBinaryTagfileWriter {
struct hkResult { int res; };
class HandleMap
{
public:
    char unk00[0xc];
    int m_hashMod;
    unsigned long long hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findKey(hkDataObject_Handle key) const;
    void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_Dummy(unsigned long long idx);
    hkResult hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_hkBinaryTagfileWriter(hkDataObject_Handle key);
};
// src: PC_PDB_2019 0x1417eae50
hkResult HandleMap::hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_hkBinaryTagfileWriter(hkDataObject_Handle key)
{
    unsigned long long idx = hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_findKey(key);
    hkResult r;
    if ((int)idx <= m_hashMod)
    {
        hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_Dummy(idx);
        r.res = 0;
        return r;
    }
    r.res = 1;
    return r;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_hkBinaryTagfileWriter

// @f4 0x1417eaeb0  Havok/common/base/container/pointermap/hkMap.cxx:236
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_Dummy {
struct Handle
{
    void* p0;
    void* p1;
};

struct Entry
{
    Handle key;
    int val;
};

struct Map
{
    void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_Dummy(void* it);

    Entry* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline uint32_t hashHandle(const Handle& key, uint32_t mod)
{
    return (uint32_t)((uint64_t)key.p0 >> 4) * 2654435761U & mod;
}

static inline void invalidateHandle(Handle& key)
{
    key.p0 = (void*)(uint64_t)-1;
}

static inline int isValidHandle(const Handle& key)
{
    return key.p0 != (void*)(uint64_t)-1;
}

void Map::hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_Dummy(void* it)
{
    uint32_t i = (uint32_t)(uint64_t)it;

    --m_numElems;
    invalidateHandle(m_elem[i].key);

    uint32_t lo = (i + m_hashMod) & m_hashMod;
    while (isValidHandle(m_elem[lo].key))
    {
        lo = (lo + m_hashMod) & m_hashMod;
    }
    lo = (lo + 1) & m_hashMod;

    uint32_t empty = i;

    for (i = (i + 1) & m_hashMod; isValidHandle(m_elem[i].key); i = (i + 1) & m_hashMod)
    {
        uint32_t hash = hashHandle(m_elem[i].key, m_hashMod);
        if ((i >= lo) && (hash > empty))
        {
            continue;
        }
        else if ((i < empty) && (hash > empty || hash <= i))
        {
            continue;
        }
        else if (hash > empty && hash < lo)
        {
            continue;
        }
        m_elem[empty].key = m_elem[i].key;
        m_elem[empty].val = m_elem[i].val;
        invalidateHandle(m_elem[i].key);
        empty = i;
    }
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_remove_Dummy

// @f4 0x1417eafd0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_Writer_ObjectDetails_hkContainerTempAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[24];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1417eafd0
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
}   // namespace ns_hkArray_Writer_ObjectDetails_hkContainerTempAllocator_reserve

// @f4 0x1417eb030  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_Writer_TodoItem_hkContainerTempAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[24];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1417eb030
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
}   // namespace ns_hkArray_Writer_TodoItem_hkContainerTempAllocator_reserve

// @f4 0x1417eb0a0  Havok/common/base/container/pointermap/hkMap.cxx:316
void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_resizeTable(void* owner, uint32_t* result, void* arg, int32_t capacity);

void hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_reserve(void* owner, void* arg, int32_t count)
{
    int32_t doubled = count + count;
    int32_t capacity = 8;
    while (capacity < doubled)
        capacity += capacity;

    uint32_t result;
    hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_resizeTable(owner, &result, arg, capacity);
}

// @f4 0x1417ebea0  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_setSize_hkBinaryTagfileWriter {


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


struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerTempAllocator::s_alloc
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return hkContainerTempAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417ebea0
    void setSize(int size, const T& fill)
    {
        this->_setSize(Allocator::get(this), size, fill);
    }
};

template void hkArray<unsigned char, hkContainerTempAllocator>::setSize(int n, unsigned char const& fill);
}   // namespace ns_hkArray_unsigned_char_hkContainerTempAllocator_setSize_hkBinaryTagfileWriter

// @f4 0x1417ebf70  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:410
namespace ns_Writer_MemberWriteFlags_toBytes {
// src: PC_PDB_2019 0x1417ebf70
extern "C" hkContainerHeapAllocator::Allocator hkContainerTempAllocator_s_alloc;
namespace {
class Writer { public: class MemberWriteFlags : public hkArray<unsigned char> {
public: void toBytes(unsigned char* out); }; };
static __forceinline void zfill(unsigned char* d, int n) {
    for (int k = 0; k < n; ++k) d[k] = 0;
}
void Writer::MemberWriteFlags::toBytes(unsigned char* out)
{
    const int numFlags = m_size;
    const int numPadded = (numFlags + 7) & ~7;
    if (getCapacity() < numPadded) {
        int cap2 = getCapacity() + getCapacity();
        int newSize = (numPadded < cap2) ? cap2 : numPadded;
        hkArrayUtil::_reserve(hkContainerTempAllocator_s_alloc, this, newSize, 1);
    }
    int extra = numPadded - m_size;
    zfill(m_data + m_size, extra);
    m_size = numPadded;
    for (int i = 0; i < m_size; i += 8) {
        unsigned char* d = m_data + i;
        unsigned char packed = d[7];
        packed = (unsigned char)((packed << 1) | d[6]);
        packed = (unsigned char)((packed << 1) | d[5]);
        packed = (unsigned char)((packed << 1) | d[4]);
        packed = (unsigned char)((packed << 1) | d[3]);
        packed = (unsigned char)((packed << 1) | d[2]);
        packed = (unsigned char)((packed << 1) | d[1]);
        packed = (unsigned char)((packed << 1) | d[0]);
        *out++ = packed;
    }
    if (getCapacity() < numFlags) {
        int cap2 = getCapacity() + getCapacity();
        int newSize = (numFlags < cap2) ? cap2 : numFlags;
        hkArrayUtil::_reserve(hkContainerTempAllocator_s_alloc, this, newSize, 1);
    }
    m_size = numFlags;
}
}
}   // namespace ns_Writer_MemberWriteFlags_toBytes

// @f4 0x1417ec080  Havok/common/base/container/pointermap/hkMap.h:243
namespace ns_hkMap_tryInsert_Writer {

// The shared object the map operations go through (the shared symbols do not name it).
class MapGlobal
{
public:
    unsigned char Data[8];
};

// What a failed insert reports.
class hkResult
{
public:
    int m_enum;          // 0x00
};

extern MapGlobal hkContainerHeapAllocator_s_alloc;

// The storage every map type shares; the insert does the actual work.
class MapBase
{
public:
    unsigned int hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_tryInsert(MapGlobal& global, hkDataObject_Handle key, int value, hkResult& result);
};

// A map of one key type.
class Map : public MapBase
{
public:
    unsigned int hkMap_tryInsert_Writer(hkDataObject_Handle key, int value, hkResult& result);
};

// src: PC_PDB_2019 0x1417ec080
unsigned int Map::hkMap_tryInsert_Writer(hkDataObject_Handle key, int val, hkResult& res)
{
    return hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_tryInsert(hkContainerHeapAllocator_s_alloc, key, val, res);
}
}   // namespace ns_hkMap_tryInsert_Writer

// @f4 0x1417ec0b0  Havok/common/base/container/pointermap/hkMap.cxx:124
namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_tryInsert {
struct Container
{
    uint64_t unk00;
    uint32_t countAndFlag;
    uint32_t capacity;
};

struct GrowContext
{
    uint64_t unk00;
};

struct GrowResult
{
    uint32_t status;
};

struct ValuePair
{
    uint64_t unk00;
    uint64_t unk08;
};

GrowResult* hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_resizeTable(Container* container, GrowContext* context, void* key, uint32_t newCapacity);
uint32_t hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert(Container* container, void* key, ValuePair value, uint32_t arg4);

uint32_t hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_tryInsert(Container* container, void* alloc, const ValuePair* key, uint32_t val, uint32_t* res)
{
    int32_t doubled = static_cast<int32_t>(container->countAndFlag & 0x7fffffff) * 2;
    int32_t capacity = static_cast<int32_t>(container->capacity);

    if (doubled > capacity)
    {
        GrowContext context;
        uint32_t status = hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_resizeTable(container, &context, alloc, capacity * 2 + 2)->status;
        *res = status;
        if (status != 0)
            return 0;
    }
    else
        *res = 0;

    return hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_insert(container, alloc, *key, val);
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_tryInsert

// @f4 0x1417ec7d0  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:1017
namespace ns_Writer_writeHeader {
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write16u(uint64_t, uint64_t);
extern void hkOArchive_write32(uint64_t, uint64_t);
extern void Writer_writeString(uint64_t, uint64_t);

void Writer_writeHeader(int64_t self)
{
  int64_t value1;
  int index;
  int64_t index2;

  hkOArchive_write32((uint64_t)(self), (uint64_t)(0xcab00d1e));
  hkOArchive_write32((uint64_t)(self), (uint64_t)(0xd011face));
  hkOArchive_write8u((uint64_t)(self), (uint8_t)(2));
  hkOArchive_write8u((uint64_t)(self), (uint8_t)(10));
  Writer_writeString((uint64_t)(self), (uint64_t)("hk_2014.1.0-r1"));
  hkOArchive_write16u((uint64_t)(self), (uint64_t)(0x15));
  hkOArchive_write16u((uint64_t)(self), (uint64_t)(*(uint16_t *)(*(int64_t *)(self + 0xb8) + 0x10)));
  value1 = *(int64_t *)(self + 0xb8);
  index = 0;
  if (0 < *(int *)(value1 + 0x10)) {
    index2 = 0;
    do {
      hkOArchive_write16u((uint64_t)(self), (uint64_t)(*(uint16_t *)(*(int64_t *)(value1 + 8) + index2)));
      value1 = *(int64_t *)(self + 0xb8);
      index = index + 1;
      index2 = index2 + 2;
    } while (index < *(int *)(value1 + 0x10));
  }
  return;
}
}   // namespace ns_Writer_writeHeader

// @f4 0x1417ec890  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:130
void hkOArchive_write8u(void* writer, uint8_t byte);

void Writer_writeInt(void* writer, int64_t value)
{
    uint64_t encoded;
    if (value == INT64_MIN) {
        hkOArchive_write8u(writer, 0x81);
        encoded = 0x200000000000000ULL;
    } else if (value < 0) {
        encoded = (uint64_t)(-value);
        encoded = (encoded << 1) | 1;
    } else {
        encoded = (uint64_t)value << 1;
    }

    uint8_t byte = (uint8_t)encoded;
    encoded >>= 7;
    byte &= 0x7f;
    while (encoded != 0) {
        byte |= 0x80;
        hkOArchive_write8u(writer, byte);
        byte = (uint8_t)encoded;
        encoded >>= 7;
        byte &= 0x7f;
    }
    hkOArchive_write8u(writer, byte);
}

// @f4 0x1417ec920  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:958
namespace ns_Writer_writeObjectReal {
// src: PC_PDB_2019 0x1417ec920

class hkDataObjectImpl;

class hkOArchive {
public:
    void* m_vftable;                    // 00
    hkUint32 m_memSizeAndExternalCount; // 08
    int m_count;                        // 0c
    hkStreamWriter* m_writer;           // 10
    unsigned char m_byteSwap;           // 18
    unsigned char m_unused[7];          // 19
};


class hkCachedHashMap {
public:
    struct Elem {
        unsigned __int64 hash;
        unsigned __int64 key;
        unsigned __int64 value;
    };

    Elem* m_elem;                // 00
    int m_numElems;              // 08
    int m_hashMod;               // 0c
    hkStringMapOperations m_ops; // 10
};

template <typename V>
struct hkStringMap {
    hkCachedHashMap m_map;
};

class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted() {}

    void addExternalReference() {
        ++m_externalCount;
        ++m_count;
    }

    void removeExternalReference() {
        --m_externalCount;
        if (--m_count == 0) {
            delete this;
        }
    }

protected:
    union {
        hkUint32 m_memSizeAndExternalCount;
        struct {
            hkUint16 m_externalCount;
            hkUint16 m_memSize;
        };
    };
    int m_count;
};


class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual hkDataObject_Handle getHandle() const;
    virtual const hkDataClassImpl* getClass();
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;

    inline hkDataObject_Handle getHandle() const {
        hkDataObject_Handle nullHandle;
        nullHandle.p0 = 0;
        nullHandle.p1 = 0;
        return m_impl != 0 ? m_impl->getHandle() : nullHandle;
    }
};

namespace {
class Writer {
public:
    struct HandleOps {};

    struct ObjectDetails {
        hkDataObject_Handle handle; // 00
        int bitfieldStartIndex;     // 10
        int objectRememberTag;      // 14
    };

    class ListenerCache {
    public:
        void* m_listener;                                                  // 00
        hkMap<hkDataObject_Handle, int, HandleOps> m_indexFromHandle;      // 08
        hkArray<hkDataObject*, hkContainerTempAllocator> m_cachedObjects;  // 18
    };

    hkOArchive m_oa;                                                     // 00
    hkStringMap<int> m_writtenStrings;                                   // 20
    hkStringMap<int> m_doneClasses;                                      // 38
    int m_currentRememberTag;                                            // 50
    hkMap<hkDataObject_Handle, int, HandleOps> m_detailIndexFromObject;  // 58
    hkArray<unsigned char, hkContainerTempAllocator> m_bitfieldBuf;      // 68
    hkArray<ObjectDetails, hkContainerTempAllocator> m_details;          // 78
    ListenerCache m_listenerCache;                                       // 88
    void* m_log;                                                         // b0
    const void* m_options;                                               // b8

    void writeObjectReal(const hkDataObject& obj);
};
}

void hkOArchive_write8u(hkOArchive* archive, hkUchar value);
int hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(hkCachedHashMap* map, const char* key, __int64 defaultValue);
void Writer_writeMembersCommon(Writer* writer, const hkDataObject* obj, const Writer::ObjectDetails* details);
int hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(hkMap<hkDataObject_Handle, int, Writer::HandleOps>* map, hkDataObject_Handle key, int defaultValue);
void Writer_writeInt(Writer* writer, __int64 value);

// src: PC_PDB_2019 0x1417ec920
void Writer::writeObjectReal(const hkDataObject& obj) {
    hkDataObject resolvedObj;
    int index;
    if (m_listenerCache.m_listener != 0 && obj.m_impl != 0 &&
        (index = hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(&m_listenerCache.m_indexFromHandle, obj.getHandle(), -1)) != -1) {
        resolvedObj.m_impl = m_listenerCache.m_cachedObjects[index]->m_impl;
    } else {
        resolvedObj.m_impl = obj.m_impl;
    }

    if (resolvedObj.m_impl != 0) {
        resolvedObj.m_impl->addExternalReference();
    }

    int classIndex = 0;

    const ObjectDetails* details = &m_details[hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(&m_detailIndexFromObject, resolvedObj.getHandle(), -1)];

    hkOArchive_write8u(&m_oa, 8);

    const hkDataClassImpl* dataClass = resolvedObj.m_impl->getClass();
    if (dataClass != 0) {
        classIndex = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&m_doneClasses.m_map, dataClass->getName(), -1);
    }

    Writer_writeInt(this, classIndex);
    Writer_writeMembersCommon(this, &obj, details);

    resolvedObj.m_impl->removeExternalReference();
}
}   // namespace ns_Writer_writeObjectReal

// @f4 0x1417ecb80  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:1057
namespace ns_Writer_writeObjectTree {
struct Entry { char pad[20]; int id; };          // 24-byte entries
struct hkDataRefCounted {
    virtual void Release(int);
    unsigned short uses;                          // +0x08
    short pad;
    int m_count;                                     // +0x0c
};
struct hkDataWorld {
    virtual void v0(); virtual void v1(); virtual void getClassType(); virtual void deleteThisReferencedObject();
    virtual void newClass(); virtual void newObject(); virtual void newArray(); virtual void getType();
    virtual void getContents(); virtual void findAllClasses(); virtual void findClass();
    virtual void Lookup(hkDataRefCounted** out, Entry* e);     // +0x58
};
struct hkDataClassImpl { virtual void v0(); virtual hkDataWorld* GetTable(); };
struct hkDataObjectImpl { virtual void v0(); virtual void getHandle(); virtual hkDataClassImpl* GetInner(); };
struct Owner { char pad[120]; Entry* entries; int count; };   // +0x78, +0x80

void hkOArchive_write8u(Owner*, unsigned char);
__int64 Writer_scanObjectTree(Owner*, hkDataWorld*, hkDataObjectImpl**, int);
void Writer_writeHeader(Owner*);
void Writer_writeObjectReal(Owner*, hkDataRefCounted**);

int* Writer_writeObjectTree(Owner* self, int* result, hkDataObjectImpl** topObj)
{
    hkDataWorld* table = (*topObj)->GetInner()->GetTable();
    Writer_writeHeader(self);
    Writer_scanObjectTree(self, table, topObj, 0);
    for (int i = 1; i < self->count; ++i) {
        Entry* e = &self->entries[i];
        if (e->id != -1) {
            hkDataRefCounted* ref;
            table->Lookup(&ref, e);
            Writer_writeObjectReal(self, &ref);
            hkDataRefCounted* r = ref;
            if (r) {
                --r->uses;
                if (--r->m_count == 0)
                    r->Release(1);
            }
        }
    }
    hkOArchive_write8u(self, 14);
    *result = 0;
    return result;
}
}   // namespace ns_Writer_writeObjectTree

// @f4 0x1417ecc80  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:175
namespace ns_Writer_writeString {
// src: PC_PDB_2019 0x1417ecc80 (declaration types; members are read and written at byte offsets)

int32_t hkString_strLen(uint8_t*);
int32_t hkOArchive_writeRaw(uint8_t*, uint8_t*, int32_t);
uint64_t hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(uint8_t*, uint64_t, uint64_t);
void hkOArchive_write8u(uint64_t, uint8_t);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(uint8_t*, uint64_t, uint64_t);
void Writer_writeInt(uint64_t, int64_t);

void Writer_writeString(uint64_t self, uint64_t s, uint64_t a2)
{
    uint64_t hkContainerHeapAllocator;
    int32_t strLen;
    if ((s != (uint64_t)0)) {
        hkContainerHeapAllocator = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator((uint8_t*)(self + (uint64_t)0x20), s, (a2 | 0xffffffffffffffffull));
        if (((uint32_t)hkContainerHeapAllocator == 0xffffffffu)) {
            strLen = hkString_strLen((uint8_t*)s);
            Writer_writeInt(self, (int64_t)strLen);
            hkOArchive_writeRaw((uint8_t*)self, (uint8_t*)s, (int32_t)strLen);
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((uint8_t*)(self + (uint64_t)0x20), s, (uint64_t)(int64_t)(int32_t)(*(uint32_t*)((uint8_t*)(uint8_t*)self + 0x28) + 1));
            return;
        } else {
            Writer_writeInt(self, (int64_t)(int32_t)((0 - (uint32_t)hkContainerHeapAllocator)));
            return;
        }
    } else {
        hkOArchive_write8u(self, (uint8_t)0x3);
        return;
    }
}
}   // namespace ns_Writer_writeString

// @f4 0x1417ecd30  Havok/common/serialize/tagfile/binary/hkBinaryTagfileWriter.cpp:971
namespace ns_Writer_writeStructReal {

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;

    hkDataObject_Handle getHandle() const {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }
};

struct ObjectDetails {
    uint64_t handle_p0;
    uint64_t handle_p1;
    uint64_t f10;
};

class Writer;

extern int hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(const void* apMap, hkDataObject_Handle aKey, int aDefault);
extern void Writer_writeMembersCommon(Writer* apSelf, const hkDataObject& arObj, const ObjectDetails& arRemembered);

class Writer {
public:
    uint8_t pad00[0x58];
    uint8_t m_objectMap[0x20];
    ObjectDetails* m_rememberedObjects;

    void writeStructReal(const hkDataObject& obj);
};

// src: PC_PDB_2019 0x1417ecd30
void Writer::writeStructReal(const hkDataObject& obj) {
    int idx = hkMapBase_hkDataObject_Handle_int_Writer_HandleOps_getWithDefault(&m_objectMap, obj.getHandle(), -1);
    Writer_writeMembersCommon(this, obj, m_rememberedObjects[idx]);
}
}   // namespace ns_Writer_writeStructReal
