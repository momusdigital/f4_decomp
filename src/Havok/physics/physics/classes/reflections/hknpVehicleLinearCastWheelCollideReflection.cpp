// Functions of Havok/physics/physics/classes/reflections/hknpVehicleLinearCastWheelCollideReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "fields/hknpVehicleLinearCastWheelCollide.h"
#include "fields/hknpVehicleWheelCollide.h"

// @f4 0x141e09b80  Havok/physics/physics/classes/reflections/hknpVehicleLinearCastWheelCollideReflection.cpp:73
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpVehicleLinearCastWheelCollideWheelState() {
}

// @f4 0x141e09b90  Havok/physics/physics/classes/reflections/hknpVehicleLinearCastWheelCollideReflection.cpp:124
namespace ns_finishLoadedObjecthknpVehicleLinearCastWheelCollide {
extern uint8_t hknpVehicleWheelCollide_vftable[];
extern uint8_t hknpVehicleLinearCastWheelCollide_vftable[];

void finishLoadedObjecthknpVehicleLinearCastWheelCollide(uint64_t *p,int finishing)
{
  if (p != (uint64_t *)0x0) {
    *p = reinterpret_cast<uint64_t>(hknpVehicleWheelCollide_vftable);
    if (finishing != 0) {
      *(uint8_t *)((int64_t)p + 0x11) = 0;
    }
    *p = reinterpret_cast<uint64_t>(hknpVehicleLinearCastWheelCollide_vftable);
    if (finishing != 0) {
      *(uint8_t *)((int64_t)p + 0x11) = 2;
    }
  }
  return;
}
}   // namespace ns_finishLoadedObjecthknpVehicleLinearCastWheelCollide

// @f4 0x141e09bd0  Havok/physics/physics/classes/reflections/hknpVehicleLinearCastWheelCollideReflection.cpp:130
namespace ns_cleanupLoadedObjecthknpVehicleLinearCastWheelCollide {
struct hknpVehicleLinearCastWheelCollide;

struct hknpVehicleLinearCastWheelCollide
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleLinearCastWheelCollide(hknpVehicleLinearCastWheelCollide* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleLinearCastWheelCollide

// @f4 0x141e09be0  Havok/physics/physics/classes/reflections/hknpVehicleLinearCastWheelCollideReflection.cpp:134
namespace ns_getVtablehknpVehicleLinearCastWheelCollide {
extern unsigned char hknpVehicleLinearCastWheelCollide_vftable[];

void* getVtablehknpVehicleLinearCastWheelCollide()
{
    return hknpVehicleLinearCastWheelCollide_vftable;
}
}   // namespace ns_getVtablehknpVehicleLinearCastWheelCollide

// @f4 0x141e09bf0  Havok/common/base/container/array/hkArrayUtil.inl:66
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hknpVehicleLinearCastWheelCollide_WheelState() {
}

// @f4 0x141e09c00  Havok/common/base/container/array/hkarray.h:327
namespace ns_hkArray_ctor_hknpVehicleLinearCastWheelCollide {
struct Obj
{
    void* hkArray_ctor_hknpVehicleLinearCastWheelCollide();
};

void* Obj::hkArray_ctor_hknpVehicleLinearCastWheelCollide()
{
    return this;
}
}   // namespace ns_hkArray_ctor_hknpVehicleLinearCastWheelCollide

// @f4 0x141e09c10  Havok/common/base/container/array/hkarray.h:291
namespace ns_hkArrayBase_hknpVehicleLinearCastWheelCollide_WheelState_ctor {
struct Obj
{
    void* hkArrayBase_hknpVehicleLinearCastWheelCollide_WheelState_ctor();
};

void* Obj::hkArrayBase_hknpVehicleLinearCastWheelCollide_WheelState_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hknpVehicleLinearCastWheelCollide_WheelState_ctor

// @f4 0x141e09c20  Havok/common/base/types/hkBaseTypes.h:749
namespace ns_hkEnum_hknpVehicleWheelCollide_WheelCollideType_unsigned_char_ctor {
struct Obj
{
    void* hkEnum_hknpVehicleWheelCollide_WheelCollideType_unsigned_char_ctor();
};

void* Obj::hkEnum_hknpVehicleWheelCollide_WheelCollideType_unsigned_char_ctor()
{
    return this;
}
}   // namespace ns_hkEnum_hknpVehicleWheelCollide_WheelCollideType_unsigned_char_ctor

// @f4 0x141e09c30  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.h:51
namespace ns_hknpVehicleLinearCastWheelCollide_ctor {
extern uint8_t hknpVehicleWheelCollide_vftable[];
extern uint8_t hknpVehicleLinearCastWheelCollide_vftable[];

uint64_t * hknpVehicleLinearCastWheelCollide_ctor(uint64_t *self,int f)
{
  *self = reinterpret_cast<uint64_t>(hknpVehicleWheelCollide_vftable);
  if (f != 0) {
    ((fields::hknpVehicleLinearCastWheelCollide *)self)->m_type_m_storage = 0;
  }
  *self = reinterpret_cast<uint64_t>(hknpVehicleLinearCastWheelCollide_vftable);
  if (f != 0) {
    ((fields::hknpVehicleLinearCastWheelCollide *)self)->m_type_m_storage = 2;
  }
  return self;
}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_ctor

// @f4 0x141e09c60  Havok/physics/physics/extensions/vehicle/wheelcollide/hknpVehicleWheelCollide.h:75
extern uint8_t hknpVehicleWheelCollide_vftable[];

uint64_t * hknpVehicleWheelCollide_ctor(uint64_t *self,int f)
{
  *self = reinterpret_cast<uint64_t>(hknpVehicleWheelCollide_vftable);
  if (f != 0) {
    ((fields::hknpVehicleWheelCollide *)self)->m_type_m_storage = 0;
  }
  return self;
}

// @f4 0x141e09c80  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpVehicleLinearCastWheelCollide {
// src: PC_PDB_2019 0x140060630 (twin 0x141e09c80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[16];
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
}   // namespace ns_hkArray_dtor_hknpVehicleLinearCastWheelCollide

// @f4 0x141e09d10  Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide.h:43
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleLinearCastWheelCollide_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e09d60  Havok/physics/physics/extensions/vehicle/wheelcollide/hknpVehicleWheelCollide.h:70
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleWheelCollide_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e09dc0
namespace ns_hknpVehicleLinearCastWheelCollide_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpVehicleLinearCastWheelCollide_dtor(void* self);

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
    hknpVehicleLinearCastWheelCollide_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_scalar_deleting_dtor

// @f4 0x141e09e20
namespace ns_hknpVehicleWheelCollide_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpVehicleWheelCollide_scalar_deleting_dtor

// @f4 0x141e09e80  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleLinearCastWheelCollide {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141e09e80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[16];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleLinearCastWheelCollide

// @f4 0x141e09ef0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpVehicleLinearCastWheelCollide {
// src: PC_PDB_2019 0x140060630 (twin 0x141e09ef0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[16];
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
}   // namespace ns_hkArray_clearAndDeallocate_hknpVehicleLinearCastWheelCollide

// @f4 0x141e09f60  Havok/physics/physics/extensions/vehicle/wheelcollide/hknpVehicleWheelCollide.h:113
// Empty stub: returns immediately without touching any state.
void hknpVehicleWheelCollide_wheelCollideCallback() {
}

// @f4 0x142b12cc0  Havok/physics/physics/classes/reflections/hknpVehicleLinearCastWheelCollideReflection.cpp:114
extern unsigned char hknpVehicleLinearCastWheelCollideClass_Members[];
extern unsigned char hknpVehicleWheelCollideClass[];
extern unsigned char hknpVehicleLinearCastWheelCollideClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleLinearCastWheelCollideClass()
{
    hkClass_ctor(hknpVehicleLinearCastWheelCollideClass, "hknpVehicleLinearCastWheelCollide", hknpVehicleWheelCollideClass, 56, 0, 0, 0, 0, hknpVehicleLinearCastWheelCollideClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b12d30  Havok/physics/physics/classes/reflections/hknpVehicleLinearCastWheelCollideReflection.cpp:156
namespace ns_init_hknpVehicleLinearCastWheelCollideTypeInfo {
extern const void* hknpVehicleLinearCastWheelCollideTypeInfo;
extern const void* hknpVehicleLinearCastWheelCollideTypeInfo_m_scopedName;
extern void (*hknpVehicleLinearCastWheelCollideTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpVehicleLinearCastWheelCollideTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpVehicleLinearCastWheelCollideTypeInfo_m_vtable;
extern unsigned __int64 hknpVehicleLinearCastWheelCollideTypeInfo_m_size;
extern char str_hknpVehicleLinearCastWheelCollide[];
extern char str_hknpVehicleLinearCastWheelCollide_2[];
void* getVtablehknpVehicleLinearCastWheelCollide();
void finishLoadedObjecthknpVehicleLinearCastWheelCollide();
void cleanupLoadedObjecthknpVehicleLinearCastWheelCollide();

void init_hknpVehicleLinearCastWheelCollideTypeInfo()
{
	void* pResult = getVtablehknpVehicleLinearCastWheelCollide();
	hknpVehicleLinearCastWheelCollideTypeInfo = str_hknpVehicleLinearCastWheelCollide;
	hknpVehicleLinearCastWheelCollideTypeInfo_m_scopedName = str_hknpVehicleLinearCastWheelCollide_2;
	hknpVehicleLinearCastWheelCollideTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleLinearCastWheelCollide;
	hknpVehicleLinearCastWheelCollideTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleLinearCastWheelCollide;
	hknpVehicleLinearCastWheelCollideTypeInfo_m_vtable = pResult;
	hknpVehicleLinearCastWheelCollideTypeInfo_m_size = 0x38;
}
}   // namespace ns_init_hknpVehicleLinearCastWheelCollideTypeInfo

// @f4 0x142b12d90  Havok/physics/physics/classes/reflections/hknpVehicleLinearCastWheelCollideReflection.cpp:63
extern unsigned char hknpVehicleLinearCastWheelCollide_WheelStateClass_Members[];
extern unsigned char hknpVehicleLinearCastWheelCollideWheelStateClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleLinearCastWheelCollideWheelStateClass()
{
    hkClass_ctor(hknpVehicleLinearCastWheelCollideWheelStateClass, "hknpVehicleLinearCastWheelCollideWheelState", 0, 128, 0, 0, 0, 0, hknpVehicleLinearCastWheelCollide_WheelStateClass_Members, 4, 0, 0, 0, 0);
}
