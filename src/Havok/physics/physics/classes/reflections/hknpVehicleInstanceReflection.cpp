// Functions of Havok/physics/physics/classes/reflections/hknpVehicleInstanceReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141e098a0  Havok/physics/physics/classes/reflections/hknpVehicleInstanceReflection.cpp:101
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpVehicleInstanceWheelInfo() {
}

// @f4 0x141e098b0  Havok/physics/physics/classes/reflections/hknpVehicleInstanceReflection.cpp:175
namespace ns_finishLoadedObjecthknpVehicleInstance {
extern uint8_t hknpVehicleInstance_vftable[];

void finishLoadedObjecthknpVehicleInstance(uint64_t *p)
{
  if (p != (uint64_t *)0x0) {
    p[4] = 0;
    *p = reinterpret_cast<uint64_t>(hknpVehicleInstance_vftable);
  }
  return;
}
}   // namespace ns_finishLoadedObjecthknpVehicleInstance

// @f4 0x141e098d0  Havok/physics/physics/classes/reflections/hknpVehicleInstanceReflection.cpp:181
namespace ns_cleanupLoadedObjecthknpVehicleInstance {
struct hknpVehicleInstance;

struct hknpVehicleInstance
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleInstance(hknpVehicleInstance* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleInstance

// @f4 0x141e098e0  Havok/physics/physics/classes/reflections/hknpVehicleInstanceReflection.cpp:185
namespace ns_getVtablehknpVehicleInstance {
extern unsigned char hknpVehicleInstance_vftable[];

void* getVtablehknpVehicleInstance()
{
    return hknpVehicleInstance_vftable;
}
}   // namespace ns_getVtablehknpVehicleInstance

// @f4 0x141e098f0  Havok/common/base/container/array/hkArrayUtil.inl:66
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hknpVehicleInstance_WheelInfo() {
}

// @f4 0x141e09900  Havok/common/base/container/array/hkarray.h:327
namespace ns_hkArray_hknpVehicleInstance_WheelInfo_hkContainerHeapAllocator_ctor {
struct Obj
{
    void* hkArray_hknpVehicleInstance_WheelInfo_hkContainerHeapAllocator_ctor();
};

void* Obj::hkArray_hknpVehicleInstance_WheelInfo_hkContainerHeapAllocator_ctor()
{
    return this;
}
}   // namespace ns_hkArray_hknpVehicleInstance_WheelInfo_hkContainerHeapAllocator_ctor

// @f4 0x141e09910  Havok/common/base/container/array/hkarray.h:291
namespace ns_hkArrayBase_hknpVehicleInstance_WheelInfo_ctor {
struct Obj
{
    void* hkArrayBase_hknpVehicleInstance_WheelInfo_ctor();
};

void* Obj::hkArrayBase_hknpVehicleInstance_WheelInfo_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hknpVehicleInstance_WheelInfo_ctor

// @f4 0x141e09920  Havok/physics/physics/extensions/actions/hknpAction.h:40
struct hknpAction;

struct hknpAction
{
    void* m0; // +0x0
};

extern unsigned char hknpAction_vftable[];

hknpAction* hknpAction_ctor(hknpAction* apArg1)
{
    apArg1->m0 = hknpAction_vftable;
    return apArg1;
}

// @f4 0x141e09930  Havok/physics/physics/extensions/actions/hknpAction.h:88
struct hknpUnaryAction;

struct hknpUnaryAction
{
    void* m0; // +0x0
};

extern unsigned char hknpUnaryAction_vftable[];

hknpUnaryAction* hknpUnaryAction_ctor(hknpUnaryAction* apArg1)
{
    apArg1->m0 = hknpUnaryAction_vftable;
    return apArg1;
}

// @f4 0x141e09940  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.h:135
namespace ns_hknpVehicleInstance_ctor_hkFinishLoadedObjectFlag {
struct hknpVehicleInstance;

class hknpWorld;
struct hknpVehicleInstance
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    hknpWorld* m_world; // +0x20
};

extern unsigned char hknpVehicleInstance_vftable[];

hknpVehicleInstance* hknpVehicleInstance_ctor(hknpVehicleInstance* apArg1)
{
    apArg1->m_world = 0;
    apArg1->m0 = hknpVehicleInstance_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleInstance_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e09960  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpVehicleInstance_WheelInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e09960)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[24];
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
}   // namespace ns_hkArray_hknpVehicleInstance_WheelInfo_hkContainerHeapAllocator_dtor

// @f4 0x141e099e0  Havok/physics/physics/extensions/vehicle/hknpVehicleInstance.h:128
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleInstance_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e09a30
namespace ns_hknpVehicleInstance_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpVehicleInstance_dtor(void* self);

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
    hknpVehicleInstance_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x120 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpVehicleInstance_scalar_deleting_dtor

// @f4 0x141e09a90  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpVehicleInstance_WheelInfo_clearAndDeallocate {
// src: PC_PDB_2019 0x141e09a90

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
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 192u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hknpVehicleInstance_WheelInfo_clearAndDeallocate

// @f4 0x141e09af0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpVehicleInstance {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e09af0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[24];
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
}   // namespace ns_hkArray_clearAndDeallocate_hknpVehicleInstance

// @f4 0x142b12b90  Havok/physics/physics/classes/reflections/hknpVehicleInstanceReflection.cpp:165
extern unsigned char hknpVehicleInstanceClass_Members[];
extern unsigned char hknpUnaryActionClass[];
extern unsigned char hknpVehicleInstanceClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleInstanceClass()
{
    hkClass_ctor(hknpVehicleInstanceClass, "hknpVehicleInstance", hknpUnaryActionClass, 288, 0, 0, 0, 0, hknpVehicleInstanceClass_Members, 27, 0, 0, 0, 0);
}

// @f4 0x142b12c00  Havok/physics/physics/classes/reflections/hknpVehicleInstanceReflection.cpp:207
namespace ns_init_hknpVehicleInstanceTypeInfo {
extern const void* hknpVehicleInstanceTypeInfo;
extern const void* hknpVehicleInstanceTypeInfo_m_scopedName;
extern void (*hknpVehicleInstanceTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpVehicleInstanceTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpVehicleInstanceTypeInfo_m_vtable;
extern unsigned __int64 hknpVehicleInstanceTypeInfo_m_size;
extern char str_hknpVehicleInstance[];
extern char str_hknpVehicleInstance_2[];
void* getVtablehknpVehicleInstance();
void finishLoadedObjecthknpVehicleInstance();
void cleanupLoadedObjecthknpVehicleInstance();

void init_hknpVehicleInstanceTypeInfo()
{
	void* pResult = getVtablehknpVehicleInstance();
	hknpVehicleInstanceTypeInfo = str_hknpVehicleInstance;
	hknpVehicleInstanceTypeInfo_m_scopedName = str_hknpVehicleInstance_2;
	hknpVehicleInstanceTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleInstance;
	hknpVehicleInstanceTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleInstance;
	hknpVehicleInstanceTypeInfo_m_vtable = pResult;
	hknpVehicleInstanceTypeInfo_m_size = 0x120;
}
}   // namespace ns_init_hknpVehicleInstanceTypeInfo

// @f4 0x142b12c60  Havok/physics/physics/classes/reflections/hknpVehicleInstanceReflection.cpp:91
extern unsigned char hknpVehicleInstance_WheelInfoClass_Members[];
extern unsigned char hknpVehicleInstanceWheelInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleInstanceWheelInfoClass()
{
    hkClass_ctor(hknpVehicleInstanceWheelInfoClass, "hknpVehicleInstanceWheelInfo", 0, 192, 0, 0, 0, 0, hknpVehicleInstance_WheelInfoClass_Members, 18, 0, 0, 0, 0);
}
