// Functions of Havok/physics/constraint/classes/reflections/hkpPositionConstraintMotorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"

// @f4 0x141ddf580  Havok/physics/constraint/classes/reflections/hkpPositionConstraintMotorReflection.cpp:63
namespace ns_hkpPositionConstraintMotor_staticClass {
extern unsigned char hkpPositionConstraintMotorClass[];

void* hkpPositionConstraintMotor_staticClass()
{
    return hkpPositionConstraintMotorClass;
}
}   // namespace ns_hkpPositionConstraintMotor_staticClass

// @f4 0x141ddf590  Havok/physics/constraint/classes/reflections/hkpPositionConstraintMotorReflection.cpp:70
extern uint8_t hkpPositionConstraintMotor_vftable;

void finishLoadedObjecthkpPositionConstraintMotor(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkpPositionConstraintMotor_vftable;
    }
}

// @f4 0x141ddf5b0  Havok/physics/constraint/classes/reflections/hkpPositionConstraintMotorReflection.cpp:76
namespace ns_cleanupLoadedObjecthkpPositionConstraintMotor {
struct hkpPositionConstraintMotor;

struct hkpPositionConstraintMotor
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkpPositionConstraintMotor(hkpPositionConstraintMotor* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpPositionConstraintMotor

// @f4 0x141ddf5c0  Havok/physics/constraint/classes/reflections/hkpPositionConstraintMotorReflection.cpp:80
namespace ns_getVtablehkpPositionConstraintMotor {
extern unsigned char hkpPositionConstraintMotor_vftable[];

void* getVtablehkpPositionConstraintMotor()
{
    return hkpPositionConstraintMotor_vftable;
}
}   // namespace ns_getVtablehkpPositionConstraintMotor

// @f4 0x141ddf5d0  Havok/common/base/types/hkBaseTypes.h:749
// src: PC_PDB_2019 0x141ddf5d0  hkEnum<hkpConstraintMotor::MotorType,signed char>::hkEnum<hkpConstraintMotor::MotorType,signed char>()
struct hkEnum_hkpConstraintMotor_MotorType_signed_char_ctor
{
    hkEnum_hkpConstraintMotor_MotorType_signed_char_ctor();
};

hkEnum_hkpConstraintMotor_MotorType_signed_char_ctor::hkEnum_hkpConstraintMotor_MotorType_signed_char_ctor()
{
}

// @f4 0x141ddf5e0  Havok/physics/constraint/motor/hkpConstraintMotor.h:41
namespace ns_hkpConstraintMotor_ctor {
struct hkpConstraintMotor;

struct hkpConstraintMotor
{
    void* m0; // +0x0
};

extern unsigned char hkpConstraintMotor_vftable[];

hkpConstraintMotor* hkpConstraintMotor_ctor(hkpConstraintMotor* apArg1)
{
    apArg1->m0 = hkpConstraintMotor_vftable;
    return apArg1;
}
}   // namespace ns_hkpConstraintMotor_ctor

// @f4 0x141ddf5f0  Havok/physics/constraint/motor/limitedforce/hkpLimitedForceConstraintMotor.h:35
namespace ns_hkpLimitedForceConstraintMotor_ctor {
struct hkpLimitedForceConstraintMotor;

struct hkpLimitedForceConstraintMotor
{
    void* m0; // +0x0
};

extern unsigned char hkpLimitedForceConstraintMotor_vftable[];

hkpLimitedForceConstraintMotor* hkpLimitedForceConstraintMotor_ctor(hkpLimitedForceConstraintMotor* apArg1)
{
    apArg1->m0 = hkpLimitedForceConstraintMotor_vftable;
    return apArg1;
}
}   // namespace ns_hkpLimitedForceConstraintMotor_ctor

// @f4 0x141ddf600  Havok/physics/constraint/motor/position/hkpPositionConstraintMotor.h:35
namespace ns_hkpPositionConstraintMotor_ctor {
struct hkpPositionConstraintMotor;

struct hkpPositionConstraintMotor
{
    void* m0; // +0x0
};

extern unsigned char hkpPositionConstraintMotor_vftable[];

hkpPositionConstraintMotor* hkpPositionConstraintMotor_ctor(hkpPositionConstraintMotor* apArg1)
{
    apArg1->m0 = hkpPositionConstraintMotor_vftable;
    return apArg1;
}
}   // namespace ns_hkpPositionConstraintMotor_ctor

// @f4 0x141ddf610
namespace ns_hkpConstraintMotor_dtor {
struct hkpConstraintMotor;

struct hkpConstraintMotor
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkpConstraintMotor_dtor(hkpConstraintMotor* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkpConstraintMotor_dtor

// @f4 0x141ddf620
namespace ns_hkpLimitedForceConstraintMotor_dtor {
struct hkpLimitedForceConstraintMotor;

struct hkpLimitedForceConstraintMotor
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkpLimitedForceConstraintMotor_dtor(hkpLimitedForceConstraintMotor* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkpLimitedForceConstraintMotor_dtor

// @f4 0x141ddf630
namespace ns_hkpPositionConstraintMotor_dtor {
struct hkpPositionConstraintMotor;

struct hkpPositionConstraintMotor
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkpPositionConstraintMotor_dtor(hkpPositionConstraintMotor* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkpPositionConstraintMotor_dtor

// @f4 0x141ddf640  Havok/physics/constraint/motor/position/hkpPositionConstraintMotor.h:28
// src: PC_PDB_2019 0x141ddf640  static void* hkpPositionConstraintMotor::operator new(unsigned __int64, void* p)
void* hkpPositionConstraintMotor_operator_new_hkpPositionConstraintMotorReflection(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x141ddf650  Havok/physics/constraint/motor/hkpConstraintMotor.h:34
namespace ns_hkpConstraintMotor_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkpConstraintMotor_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkpConstraintMotor_operator_delete

// @f4 0x141ddf6a0  Havok/physics/constraint/motor/limitedforce/hkpLimitedForceConstraintMotor.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkpLimitedForceConstraintMotor_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ddf6f0  Havok/physics/constraint/motor/position/hkpPositionConstraintMotor.h:28
namespace ns_hkpPositionConstraintMotor_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkpPositionConstraintMotor_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkpPositionConstraintMotor_operator_delete

// @f4 0x141ddf740
namespace ns_hkpConstraintMotor_scalar_deleting_dtor {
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
}   // namespace ns_hkpConstraintMotor_scalar_deleting_dtor

// @f4 0x141ddf7a0
namespace ns_hkpLimitedForceConstraintMotor_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern void* hkBaseObject_vftable;


struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};


class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_unk08;
    uint16_t m_memSizeAndFlags;
    uint32_t m_unk0C;
};

class hkpConstraintMotor : public hkReferencedObject {
public:
    uint64_t m_unk10;
};

class hkpLimitedForceConstraintMotor : public hkpConstraintMotor {
public:
    float m_minForce;
    float m_maxForce;
};

// src: PC_PDB_2019 0x141ddf7a0
void* hkpLimitedForceConstraintMotor_scalar_deleting_dtor(hkpLimitedForceConstraintMotor* self, unsigned int flags) {
    *reinterpret_cast<void**>(self) = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t memSize = self->m_memSizeAndFlags;
        int size = (memSize == 0xFFFF) ? static_cast<int>(sizeof(hkpLimitedForceConstraintMotor)) : static_cast<int>(memSize);
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hkpLimitedForceConstraintMotor_scalar_deleting_dtor

// @f4 0x141ddf800
namespace ns_hkpPositionConstraintMotor_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpPositionConstraintMotor_scalar_deleting_dtor

// @f4 0x142af95c0  Havok/physics/constraint/classes/reflections/hkpPositionConstraintMotorReflection.cpp:60
extern unsigned char hkpPositionConstraintMotorClass_Members[];
extern unsigned char hkpLimitedForceConstraintMotorClass[];
extern unsigned char hkpPositionConstraintMotorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPositionConstraintMotorClass()
{
    hkClass_ctor(hkpPositionConstraintMotorClass, "hkpPositionConstraintMotor", hkpLimitedForceConstraintMotorClass, 48, 0, 0, 0, 0, hkpPositionConstraintMotorClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142af9630  Havok/physics/constraint/classes/reflections/hkpPositionConstraintMotorReflection.cpp:102
namespace ns_init_hkpPositionConstraintMotorTypeInfo {
extern const char* hkpPositionConstraintMotorTypeInfo;
extern const char* hkpPositionConstraintMotorTypeInfo_m_scopedName;
extern void* hkpPositionConstraintMotorTypeInfo_m_finishLoadedObjectFunction;
extern void* hkpPositionConstraintMotorTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkpPositionConstraintMotorTypeInfo_m_vtable;
extern unsigned __int64 hkpPositionConstraintMotorTypeInfo_m_size;
void* getVtablehkpPositionConstraintMotor();
void finishLoadedObjecthkpPositionConstraintMotor(void* apObject);
void cleanupLoadedObjecthkpPositionConstraintMotor(void* apObject);

void init_hkpPositionConstraintMotorTypeInfo()
{
	void* pType = getVtablehkpPositionConstraintMotor();
	hkpPositionConstraintMotorTypeInfo = "hkpPositionConstraintMotor";
	hkpPositionConstraintMotorTypeInfo_m_scopedName = "!hkpPositionConstraintMotor";
	hkpPositionConstraintMotorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpPositionConstraintMotor;
	hkpPositionConstraintMotorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpPositionConstraintMotor;
	hkpPositionConstraintMotorTypeInfo_m_vtable = pType;
	hkpPositionConstraintMotorTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkpPositionConstraintMotorTypeInfo
