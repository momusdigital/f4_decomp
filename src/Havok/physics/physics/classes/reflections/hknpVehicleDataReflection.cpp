// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>
#include "shared/ByteBuffer.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"

// @f4 0x141e077e0  Havok/physics/physics/classes/reflections/hknpVehicleDataReflection.cpp:77
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpVehicleDataWheelComponentParams() {
}

// @f4 0x141e077f0  Havok/physics/physics/classes/reflections/hknpVehicleDataReflection.cpp:164
extern uint8_t hkpVehicleFrictionDescription_vftable[];
extern uint8_t hknpVehicleData_vftable[];

void finishLoadedObjecthknpVehicleData(uint64_t *p)
{
  if (p != (uint64_t *)0x0) {
    *p = reinterpret_cast<uint64_t>(hknpVehicleData_vftable);
    p[0x16] = reinterpret_cast<uint64_t>(hkpVehicleFrictionDescription_vftable);
  }
  return;
}

// @f4 0x141e07820  Havok/physics/physics/classes/reflections/hknpVehicleDataReflection.cpp:170
namespace ns_cleanupLoadedObjecthknpVehicleData {
struct hknpVehicleData;

struct hknpVehicleData
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleData(hknpVehicleData* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleData

// @f4 0x141e07830  Havok/physics/physics/classes/reflections/hknpVehicleDataReflection.cpp:174
extern unsigned char hknpVehicleData_vftable[];

void* getVtablehknpVehicleData()
{
    return hknpVehicleData_vftable;
}

// @f4 0x141e07840  Havok/common/base/container/array/hkArrayUtil.inl:61
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_signed_char() {
}

// @f4 0x141e07850  Havok/common/base/container/array/hkArrayUtil.inl:66
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hknpVehicleData_WheelComponentParams() {
}

// @f4 0x141e07860  Havok/common/base/container/array/hkarray.h:327
namespace ns_hkArray_signed_char_hkContainerHeapAllocator_ctor {
struct Obj
{
    void* hkArray_signed_char_hkContainerHeapAllocator_ctor();
};

void* Obj::hkArray_signed_char_hkContainerHeapAllocator_ctor()
{
    return this;
}
}   // namespace ns_hkArray_signed_char_hkContainerHeapAllocator_ctor

// @f4 0x141e07870  Havok/common/base/container/array/hkarray.h:327
namespace ns_hkArray_ctor_hknpVehicleData {
struct Obj
{
    void* hkArray_ctor_hknpVehicleData();
};

void* Obj::hkArray_ctor_hknpVehicleData()
{
    return this;
}
}   // namespace ns_hkArray_ctor_hknpVehicleData

// @f4 0x141e07880  Havok/common/base/container/array/hkarray.h:291
namespace ns_hkArrayBase_signed_char_ctor {
struct Obj
{
    void* hkArrayBase_signed_char_ctor();
};

void* Obj::hkArrayBase_signed_char_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_signed_char_ctor

// @f4 0x141e07890  Havok/common/base/container/array/hkarray.h:291
namespace ns_hkArrayBase_hknpVehicleData_WheelComponentParams_ctor {
struct Obj
{
    void* hkArrayBase_hknpVehicleData_WheelComponentParams_ctor();
};

void* Obj::hkArrayBase_hknpVehicleData_WheelComponentParams_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hknpVehicleData_WheelComponentParams_ctor

// @f4 0x141e078a0  Havok/physics/physics/extensions/vehicle/hknpVehicleData.h:82
namespace ns_hknpVehicleData_ctor {
struct hknpVehicleData;

struct hknpVehicleData
{
    void* m0; // +0x0
    uint8_t pad8[0xa8];
    void* mb0; // +0xb0
};

extern unsigned char hkpVehicleFrictionDescription_vftable[];
extern unsigned char hknpVehicleData_vftable[];

hknpVehicleData* hknpVehicleData_ctor(hknpVehicleData* apArg1)
{
    apArg1->m0 = hknpVehicleData_vftable;
    apArg1->mb0 = hkpVehicleFrictionDescription_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleData_ctor

// @f4 0x141e078c0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_signed_char_hkContainerHeapAllocator_dtor {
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

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkArray_signed_char_hkContainerHeapAllocator_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_signed_char_hkContainerHeapAllocator_dtor

// @f4 0x141e07920  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpVehicleData {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e07920)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[5];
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
}   // namespace ns_hkArray_dtor_hknpVehicleData

// @f4 0x141e07a70  Havok/physics/physics/extensions/vehicle/hknpVehicleData.h:75
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e07ac0
namespace ns_hknpVehicleData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpVehicleData_dtor(void* self);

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
    hknpVehicleData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x1b0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpVehicleData_scalar_deleting_dtor

// @f4 0x141e07b20  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_signed_char_clearAndDeallocate {
// src: PC_PDB_2019 0x141e07b20
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

struct FlagByte
{
	char m_pad[1];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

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

template class hkArrayBase<FlagByte>;
}   // namespace ns_hkArrayBase_signed_char_clearAndDeallocate

// @f4 0x141e07b80  Havok/common/base/container/array/hkarray.inl:169

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_hknpVehicleData_WheelComponentParams_clearAndDeallocate(Buffer* buffer, hkMemoryAllocator* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        allocator->bufFree(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    void** dataSlot = &buffer->data;
    *countSlot = static_cast<int32_t>(0x80000000u);
    *dataSlot = 0;
}

// @f4 0x141e07bf0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_signed_char_hkContainerHeapAllocator_clearAndDeallocate {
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

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkArray_signed_char_hkContainerHeapAllocator_clearAndDeallocate(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_signed_char_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141e07c50  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpVehicleData {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e07c50)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[5];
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
}   // namespace ns_hkArray_clearAndDeallocate_hknpVehicleData

// @f4 0x142b11d60  Havok/physics/physics/classes/reflections/hknpVehicleDataReflection.cpp:154
extern unsigned char hknpVehicleDataClass_Members[];
extern unsigned char hknpVehicleData_Default[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpVehicleDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hknpVehicleDataClass()
{
    hkClass_ctor(hknpVehicleDataClass, "hknpVehicleData", hkReferencedObjectClass_2, 432, 0, 0, 0, 0, hknpVehicleDataClass_Members, 19, hknpVehicleData_Default, 0, 0, 0);
}

// @f4 0x142b11dd0  Havok/physics/physics/classes/reflections/hknpVehicleDataReflection.cpp:196
namespace ns_init_hknpVehicleDataTypeInfo {
// Havok's description of a serializable class.  src: Havok SDK naming (reasoned from the fields this code fills)
struct hkTypeInfo {
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void* object, int finishing);
    void (*m_cleanupLoadedObjectFunction)(void* object);
    const void* m_vtable;
    size_t m_size;
};

extern hkTypeInfo hknpVehicleDataTypeInfo;

void finishLoadedObjecthknpVehicleData(void* object, int finishing);
void cleanupLoadedObjecthknpVehicleData(void* object);
const void* getVtablehknpVehicleData();

// Start-up construction of the type description of hknpVehicleData.
// src: STRING "hknpVehicleData"
void init_hknpVehicleDataTypeInfo()
{
    const void* vtable = getVtablehknpVehicleData();
    hknpVehicleDataTypeInfo.m_typeName = "hknpVehicleData";
    hknpVehicleDataTypeInfo.m_scopedName = "!hknpVehicleData";
    hknpVehicleDataTypeInfo.m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleData;
    hknpVehicleDataTypeInfo.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleData;
    hknpVehicleDataTypeInfo.m_vtable = vtable;
    hknpVehicleDataTypeInfo.m_size = 0x1B0;
}
}   // namespace ns_init_hknpVehicleDataTypeInfo

// @f4 0x142b11e30  Havok/physics/physics/classes/reflections/hknpVehicleDataReflection.cpp:67
extern unsigned char hknpVehicleData_WheelComponentParamsClass_Members[];
extern unsigned char hknpVehicleDataWheelComponentParamsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDataWheelComponentParamsClass()
{
    hkClass_ctor(hknpVehicleDataWheelComponentParamsClass, "hknpVehicleDataWheelComponentParams", 0, 40, 0, 0, 0, 0, hknpVehicleData_WheelComponentParamsClass_Members, 10, 0, 0, 0, 0);
}
